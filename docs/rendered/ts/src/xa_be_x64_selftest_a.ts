// [Alien pure view (ts) | 61 fns, 0 structs | 3 effectful]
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

/** Re-run the post-emission IR checker across every compiled function in a selftest module. */
export function xaBeX64CheckAllFnsIr(fnIrs: unknown, fns: unknown): unknown {
  if ((fnIrs === null)) {
    return true;
  } else {
    const f = head(fns);
    const counted = ((!(xaAirFnAttrs(f) === null)) ? null : null);
    const noguardP = xaAirVHasAttrP(xaAirFnAttrs(f), "noguard");
    const ir = head(fnIrs);
    const hasPushI = xaBeX64IrHasPushiP(ir);
    const c = xaBeX64CheckIrOpts(ir, hasPushI, 0n, noguardP);
    if (al_truthy(head(c))) {
      return xaBeX64CheckAllFnsIr(tail(fnIrs), tail(fns));
    } else {
      return null;
    }
  }
}

/** Selftest helper: check whether an IR list emits a counted-frame `push imm` (opcode 20). */
export function xaBeX64IrHasPushiP(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) && (head(head(ir)) === 20n))) {
    return true;
  } else {
    return xaBeX64IrHasPushiP(tail(ir));
  }
}

/** Selftest helper: check whether an IR list contains any instruction with the given opcode number. */
export function xaBeX64IrHasOpP(ir: unknown, op: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) && (head(head(ir)) === op))) {
    return true;
  } else {
    return xaBeX64IrHasOpP(tail(ir), op);
  }
}

/** Selftest helper: check whether an IR list contains an instruction matching an exact tuple. */
export function xaBeX64IrHasExactOpP(ir: unknown, pat: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if (al_equal(head(ir), pat)) {
    return true;
  } else {
    return xaBeX64IrHasExactOpP(tail(ir), pat);
  }
}

/** Selftest helper: return the 0-based index of the first IR instruction matching `pat`, or -1 if absent. */
export function xaBeX64IrIndexExact(ir: unknown, pat: unknown, idx: unknown): unknown {
  if ((ir === null)) {
    return -1n;
  } else if (al_equal(head(ir), pat)) {
    return idx;
  } else {
    return xaBeX64IrIndexExact(tail(ir), pat, al_wrap((idx + 1n)));
  }
}

/** Selftest helper: verify that an IR list copies closure-self out of entry register r10 (id 10). */
export function xaBeX64IrHasR10CopyP(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) &&
    al_truthy((() => {
      const ins = head(ir);
      return (
        (al_bool((head(ins) === 1n)) && al_bool((nth(2n, ins) === 10n))) ||
        (al_bool((head(ins) === 3n)) && al_bool((nth(3n, ins) === 10n)))
      );
    })()))) {
    return true;
  } else {
    return xaBeX64IrHasR10CopyP(tail(ir));
  }
}

/** Selftest helper: check whether an IR list references a given RIP-relative symbol label. */
export function xaBeX64IrHasLblRefP(ir: unknown, lbl: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) &&
    al_truthy((() => {
      const ins = head(ir);
      return (
        ((al_bool((head(ins) === 16n)) || al_bool((head(ins) === 15n))) && al_equal(nth(2n, ins), lbl)) ||
        (al_bool((head(ins) === 17n)) && al_equal(nth(1n, ins), lbl))
      );
    })()))) {
    return true;
  } else {
    return xaBeX64IrHasLblRefP(tail(ir), lbl);
  }
}

/** Selftest helper: check whether an IR list defines a given assembly label (opcode 0). */
export function xaBeX64IrHasLblDefP(ir: unknown, lbl: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) && (head(head(ir)) === 0n) && al_equal(nth(1n, head(ir)), lbl))) {
    return true;
  } else {
    return xaBeX64IrHasLblDefP(tail(ir), lbl);
  }
}

/**
 * Selftest helper: check whether an IR list moves from or into a specific GPR id (e.g. hp=r12, hl=r13).
 * Selftest helper: check whether an IR list references a specific GPR id in a mov/load/store/lea/alu op.
 */
export function xaBeX64IrHasMovRegP(ir: unknown, reg: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) &&
    al_truthy((() => {
      const ins = head(ir);
      const op = head(ins);
      return (
        (al_bool((op === 1n)) && (al_bool((nth(1n, ins) === reg)) || al_bool((nth(2n, ins) === reg)))) ||
        (
          (al_bool((op === 2n)) && (al_bool((nth(1n, ins) === reg)) || al_bool((nth(2n, ins) === reg)))) ||
          (
            (al_bool((op === 3n)) && al_bool((nth(3n, ins) === reg))) ||
            (
              (al_bool((op === 14n)) && al_bool((nth(2n, ins) === reg))) ||
              (
                (al_bool((op === 148n)) && (al_bool((nth(2n, ins) === reg)) || al_bool((nth(3n, ins) === reg)))) ||
                (
                  (al_bool((op === 23n)) || al_bool((op === 24n))) &&
                  (al_bool((nth(1n, ins) === reg)) || al_bool((nth(2n, ins) === reg)))
                )
              )
            )
          )
        )
      );
    })()))) {
    return true;
  } else {
    return xaBeX64IrHasMovRegP(tail(ir), reg);
  }
}

/** Selftest helper: check whether an IR list reads a specific GPR id as a move/store source. */
export function xaBeX64IrHasSrcRegP(ir: unknown, reg: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) &&
    al_truthy((() => {
      const ins = head(ir);
      const op = head(ins);
      return (
        (al_bool((op === 1n)) && al_bool((nth(2n, ins) === reg))) ||
        (al_bool((op === 3n)) && al_bool((nth(3n, ins) === reg)))
      );
    })()))) {
    return true;
  } else {
    return xaBeX64IrHasSrcRegP(tail(ir), reg);
  }
}

/** Selftest helper: count occurrences of a specific numeric opcode in an IR list. */
export function xaBeX64IrCountOp(ir: unknown, op: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return acc;
  } else if ((pairp(head(ir)) && (head(head(ir)) === op))) {
    return xaBeX64IrCountOp(tail(ir), op, al_wrap((acc + 1n)));
  } else {
    return xaBeX64IrCountOp(tail(ir), op, acc);
  }
}

/** Verify tailcall frame-retention and safepoint invariants across fixture functions for x64 or a64. */
export function xaBeX64TailFrameTestLoop(fns: unknown, target: unknown, a64P: unknown, fastP: unknown): unknown {
  if ((fns === null)) {
    return true;
  } else {
    const f = head(fns);
    const name = xaAirFnName(f);
    const retains = (
      al_equal(name, "closure_zero") ||
      (al_equal(name, "variadic_zero") || al_equal(name, "variadic_one"))
    );
    const counted = (al_truthy(retains) ? retains : al_equal(name, "normal_call"));
    const pr = (al_truthy(a64P) ? xaBeA64BuildMir(f, target) : xaBeX64BuildMir(f, target));
    const mfn = nth(0n, pr);
    const minsts = xaAirRaMblkMinsts(al_vec_ref(xaAirRaMfnBlks(mfn), 0n));
    const flags = xaAirRaMinstFlags(al_vec_ref(minsts, al_wrap((al_len(minsts) - 1n))));
    const ra = (al_truthy(fastP) ? xaAirRaAllocateFast(mfn, target) : xaAirRaAllocate(mfn, target));
    const fr = (
      al_truthy(a64P)
        ? xaBeA64BuildFrame(f, mfn, ra, nth(2n, pr))
        : xaBeX64BuildFrame(f, mfn, ra, nth(2n, pr))
    );
    const frCounted = (al_truthy(a64P) ? xaBeA64FrCountedP(fr) : xaBeX64FrCountedP(fr));
    const stage = (al_truthy(a64P) ? xaBeA64FrMaxStage(fr) : xaBeX64FrMaxStage(fr));
    const rawRoots = (al_truthy(a64P) ? xaBeA64FrSavedRawOffs(fr) : xaBeX64FrSavedRawOffs(fr));
    if ((al_equal(al_bool((!(xaAirRaMfnHasSafepoint(mfn) === null))), counted) &&
      al_equal(al_bool((!(xaAirRaResCountedP(ra) === null))), counted) &&
      al_equal(al_bool((!(frCounted === null))), counted) &&
      al_truthy((al_truthy(retains) ? al_bool(((flags & 3n) === 3n)) : al_bool(((flags & 1n) === 0n)))) &&
      (stage === (al_equal(name, "variadic_one") ? 1n : 0n)) &&
      ((!al_truthy(counted)) || (rawRoots === null)) &&
      al_truthy(head(xaAirRaCheckResult(mfn, target, ra))))) {
      return xaBeX64TailFrameTestLoop(tail(fns), target, a64P, fastP);
    } else {
      throw new Error(("tail frame layout mismatch in " + xaAirRaTgtName(target) + " " + name));
    }
  }
}

/** Selftest helper: dense switch arm text `(k (blk))` for keys lo..hi-1. */
export function xaBeX64JtblArmsText(k: unknown, hi: unknown, blk: unknown, acc: unknown): unknown {
  if ((k >= hi)) {
    return stringJoin(reverse(acc), " ");
  } else {
    return xaBeX64JtblArmsText(al_wrap((k + 1n)), hi, blk, cons(("(" + (al_str(k) + (" (" + (blk + "))")))), acc));
  }
}

/** Selftest helper: true when an IR list compares some register against immediate `imm` (op 10). */
export function xaBeX64IrHasCmpImmP(ir: unknown, imm: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) && (head(head(ir)) === 10n) && al_equal(nth(2n, head(ir)), imm))) {
    return true;
  } else {
    return xaBeX64IrHasCmpImmP(tail(ir), imm);
  }
}

/**
 * Edge-copy adjacency regression: a block param holding its source's register from their shared boundary must not be
 * evicted by another interval starting there (it would touch that source in the same register). Compiles the
 * triggering program through the checked AIR dump pipeline (post-RA checker on), which raises on an overlap.
 */
/** @caps (!jit !io !try) */
export function xaBeX64AdjEvictSelftest(): unknown {
  const src = "(def opaque (x n) (if (<= n 0) x (opaque x (- n 1))))\n              (def trigger (c a b)\n                (mv-let (p1 p2)\n                  (if c\n                    (let* ((x1 (opaque a 0)) (y1 (opaque b 0))) (values x1 y1))\n                    (let* ((x2 (opaque a 0)) (y2 (opaque b 0))) (values x2 y2)))\n                  (opaque p2 1) (opaque p2 2) (opaque p2 3) (opaque p2 4) (opaque p2 5)\n                  (opaque a 1) (opaque a 2) (opaque a 3) (opaque a 4) (opaque a 5)\n                  (opaque b 1) (opaque b 2) (opaque b 3) (opaque b 4) (opaque b 5)\n                  (opaque a 6) (opaque b 6)\n                  (if (null p1) 1 2)))\n              (print (list (trigger t 10 20) (trigger nil 30 40)))";
  return stringp(xaDumpAirMirSexpCore(xaStdParseLisp(src), null, null));
}

/**
 * Jump-table bounds regression: a masked switch index elides its bounds check only when the mask also clears the
 * result type's sign bit (an i8 `l.and` with mask 128 is sign-extended negative and must keep `cmp idx, span`); an
 * i64 index masked below the span drops it. Raises on failure.
 */
export function xaBeX64JtblMaskSelftest(): unknown {
  const src = stringJoin(
    [
      "(air-module jtbl_mask (func sw_i8 ((a i8)) -> (i64) (block entry ((a i8))",
      "(= (x i8) (l.and a (i 128))) (switch x",
      xaBeX64JtblArmsText(0n, 64n, "b0", null),
      "(128 (b1)) (default (bd)))) (block b0 () (ret (i 10))) (block b1 () (ret (i 128)))",
      "(block bd () (ret (i 42)))) (func sw_i64 ((a i64)) -> (i64) (block entry ((a i64))",
      "(= (x i64) (l.and a (i 7))) (switch x",
      xaBeX64JtblArmsText(0n, 8n, "b0", null),
      "(default (bd)))) (block b0 () (ret (i 1))) (block bd () (ret (i 2)))))"
    ],
    " "
  );
  const pr = xaAirParseStr(src);
  const res = (
    al_truthy(head(pr))
      ? xaBeX64CompileMod(tail(pr), new Map(), xaCmodNew(), null)
      : xaAirErr("jtbl fixture parse")
  );
  const irs = (al_truthy(xaAirErrP(res)) ? null : nth(0n, tail(res)));
  if ((pairp(irs) &&
    pairp(tail(irs)) &&
    al_truthy(xaBeX64IrHasOpP(head(irs), 60n)) &&
    al_truthy(xaBeX64IrHasCmpImmP(head(irs), 129n)) &&
    al_truthy(xaBeX64IrHasOpP(nth(1n, irs), 60n)) &&
    (!(al_truthy(xaBeX64IrHasCmpImmP(nth(1n, irs), 8n)))))) {
    return true;
  } else {
    throw new Error("x64 selftest: jump-table mask bounds check regression");
  }
}

/** Run tailcall frame-layout regression checks under both full and fast RA on x64 or a64. */
export function xaBeX64TailFrameSelftest(a64P: unknown): unknown {
  const src = "(air-module tail_frame\n             (func closure_zero ((c val)) -> (val)\n               (block entry ((c val)) (tailcall.clo c)))\n             (func variadic_zero () -> (val)\n               (block entry () (tailcall.rt (sym rt_b_vec))))\n             (func variadic_one ((v val)) -> (val)\n               (block entry ((v val)) (tailcall.rt (sym rt_b_vec) v)))\n             (func normal_call () -> (val)\n               (block entry ()\n                 (= (v val) (call.rt (sym rt_b_vec)))\n                 (ret v)))\n             (func fixed_jump ((v val)) -> (val)\n               (block entry ((v val)) (tailcall.rt (sym rt_b_car) v)))\n             (func user_jump () -> (val)\n               (block entry () (tailcall variadic_zero))))";
  const parsed = xaAirParseStr(src);
  const fns = (
    al_truthy(head(parsed))
      ? xaAirModFuncs(tail(parsed))
      : (() => { throw new Error(("tail frame fixture: " + tail(parsed))); })()
  );
  const target = (al_truthy(a64P) ? xaAirRaTargetA64() : xaAirRaTargetX64());
  return (
    al_truthy(xaBeX64TailFrameTestLoop(fns, target, a64P, null))
      ? xaBeX64TailFrameTestLoop(fns, target, a64P, true)
      : null
  );
}

/** Normal successor lists (xa-air-ra-mblk-norm-succs) of MIR blocks `blks` from index `i` down to 0, in block order. */
export function xaBeX64NormSuccsLoop(blks: unknown, i: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    return xaBeX64NormSuccsLoop(blks, al_wrap((i - 1n)), cons(xaAirRaMblkNormSuccs(al_vec_ref(blks, i)), acc));
  }
}

/**
 * Arena-edge shape `m1` .. `m5` of xa-air-ra-arena-edge-air built by the x86-64 (`x64-`) or AArch64 (`a64-`) backend's
 * own MIR builder, then allocated by linear scan or, under a leading `fast-`, the fast allocator. Each block must get
 * the normal successors the AIR-to-MIR bridge derives (a lost normal edge would escape the arena region checks), so
 * the allocator refuses m3 .. m5 naming the handler and the post-RA checker's `(ok errs)` accepts m1/m2.
 */
export function xaBeX64ArenaEdgeRefusal(which: unknown): unknown {
  const fastP = ((al_len(which) > 5n) ? stringEqAt(which, 0n, "fast-") : null);
  const n0 = (al_truthy(fastP) ? al_sub(which, 5n, al_len(which)) : which);
  const a64P = ((al_len(n0) > 4n) ? stringEqAt(n0, 0n, "a64-") : null);
  const x64P = ((al_len(n0) > 4n) ? stringEqAt(n0, 0n, "x64-") : null);
  const _pok = (
    (al_truthy(a64P) || al_truthy(x64P))
      ? true
      : (() => { throw new Error(("be-arena-edge: expected an x64- or a64- shape, got " + which)); })()
  );
  const tgt = (al_truthy(a64P) ? xaAirRaTargetA64() : xaAirRaTargetX64());
  const f = tail(xaAirParseFunc(head(xaStdParseLisp(xaAirRaArenaEdgeAir(al_sub(n0, 4n, al_len(n0)))))));
  const mfn = head((al_truthy(a64P) ? xaBeA64BuildMir(f, tgt) : xaBeX64BuildMir(f, tgt)));
  const blks = xaAirRaMfnBlks(mfn);
  const bblks = xaAirRaMfnBlks(xaAirRaFromAirFn(f, tgt));
  if (al_equal(xaBeX64NormSuccsLoop(blks, al_wrap((al_len(blks) - 1n)), null), xaBeX64NormSuccsLoop(bblks, al_wrap((al_len(bblks) - 1n)), null))) {
    return xaAirRaCheckResult(
      mfn,
      tgt,
      (al_truthy(fastP) ? xaAirRaAllocateFast(mfn, tgt) : xaAirRaAllocate(mfn, tgt))
    );
  } else {
    throw new Error(("be-arena-edge: backend MIR normal successors differ from the AIR-to-MIR bridge for " + which));
  }
}

/** Selftest helper: collect the `jl` targets of every contiguous sandbox fuel tick (gs:[328] load, `sub 1`, store, `jl`). */
export function xaBeX64IrFuelTickTgts(ir: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else if ((al_equal(head(ir), [70n, 11n, 328n]) &&
    al_equal(nth(1n, ir), [12n, 11n, 1n]) &&
    al_equal(nth(2n, ir), [71n, 328n, 11n]) &&
    pairp(nth(3n, ir)) &&
    (head(nth(3n, ir)) === 5n) &&
    al_equal(nth(1n, nth(3n, ir)), "l"))) {
    return xaBeX64IrFuelTickTgts(tail(ir), cons(nth(2n, nth(3n, ir)), acc));
  } else {
    return xaBeX64IrFuelTickTgts(tail(ir), acc);
  }
}

/** Selftest helper: true iff `ir` defines label `lbl` immediately followed by `call rt_sandbox_fuel_err; pause`. */
export function xaBeX64IrHasFuelStubP(ir: unknown, lbl: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((al_equal(head(ir), [0n, lbl]) &&
    al_equal(nth(1n, ir), [9n, "rt_sandbox_fuel_err"]) &&
    al_equal(nth(2n, ir), [75n]))) {
    return true;
  } else {
    return xaBeX64IrHasFuelStubP(tail(ir), lbl);
  }
}

/**
 * Selftest helper: every loop-header tick target is a direct `rt_sandbox_fuel_err` (`cold-p` nil) or a local label
 * whose cold stub CALLs it (`cold-p` t).
 */
export function xaBeX64FuelLoopTgtsOkP(ir: unknown, tgts: unknown, coldP: unknown): unknown {
  if ((tgts === null)) {
    return true;
  } else if (al_truthy((
    al_truthy(coldP)
      ? (numberp(head(tgts)) ? xaBeX64IrHasFuelStubP(ir, head(tgts)) : null)
      : al_equal(head(tgts), "rt_sandbox_fuel_err")
  ))) {
    return xaBeX64FuelLoopTgtsOkP(ir, tail(tgts), coldP);
  } else {
    return null;
  }
}

/**
 * Selftest helper: true iff `ir` carries exactly one direct prologue fuel tick followed by `n-loop` loop-header ticks
 * of the expected kind (direct `jl` when frameless, cold CALL stub when framed).
 */
export function xaBeX64FuelTicksOkP(ir: unknown, nLoop: unknown, coldP: unknown): unknown {
  const tgts = xaBeX64IrFuelTickTgts(ir, null);
  return (
    (xaListLen(tgts) === al_wrap((1n + nLoop)))
      ? (
        al_equal(head(tgts), "rt_sandbox_fuel_err")
          ? xaBeX64FuelLoopTgtsOkP(ir, tail(tgts), coldP)
          : null
      )
      : null
  );
}

/** Selftest helper: true iff `ir` references the sandbox fuel trap anywhere (it must not in non-sandbox code). */
export function xaBeX64IrRefsFuelP(ir: unknown): unknown {
  return al_or(
    xaBeX64IrHasExactOpP(ir, [5n, "l", "rt_sandbox_fuel_err"]),
    () => al_or(
      xaBeX64IrHasExactOpP(ir, [9n, "rt_sandbox_fuel_err"]),
      () => al_bool((!(xaBeX64IrFuelTickTgts(ir, null) === null)))
    )
  );
}

/**
 * Selftest for the M6 x86-64 AIR JIT: sandbox prologue/loop-header fuel ticks (direct `jl` in frameless bodies,
 * cold CALL stub in framed ones) that survive both peepholes and stay out of non-sandbox code, plus near/far
 * external-reference rewriting, data relocation, and shadow-safe seeding. Returns t or a diagnostic list.
 */
export function xaBeX64JitSelftest(cmod0: unknown): unknown {
  const pr = xaAirParseStr("(air-module jit_sb_x64\n                  (func jsb_framed ((n i64) (f f64)) -> (i64)\n                    (attrs (effects read write alloc move hp trap div) (caps))\n                    (block entry ((n i64) (f f64))\n                      (jump (lh n)))\n                    (block lh ((k i64)) (attrs loop-header)\n                      (= (s val) (call.rt (sym rt_f64_to_str_raw) f))\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (= (done b1) (l.eq k1 (i 0)))\n                      (br done (ex k1) (lh k1)))\n                    (block ex ((res i64))\n                      (ret res)))\n                  (func jsb_leaf ((x i64)) -> (i64)\n                    (attrs (effects div) (caps))\n                    (block entry ((x i64))\n                      (jump (lh2 x)))\n                    (block lh2 ((k i64)) (attrs loop-header)\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (= (done b1) (l.eq k1 (i 0)))\n                      (br done (ex2 k1) (lh2 k1)))\n                    (block ex2 ((res i64))\n                      (ret res))))");
  const amod = (al_truthy(head(pr)) ? tail(pr) : null);
  const sbCmod = xaBeX64CmodSetPureO2(cmod0, [null, null, null, [null, null, true]]);
  const faRes = ((amod === null) ? xaAirErr("jit parse") : xaBeX64CompileMod(amod, new Map(), sbCmod, true));
  const fuRes = ((amod === null) ? xaAirErr("jit parse") : xaBeX64CompileMod(amod, new Map(), sbCmod, null));
  const plRes = ((amod === null) ? xaAirErr("jit parse") : xaBeX64CompileMod(amod, new Map(), cmod0, null));
  const faIrs = (al_truthy(xaAirErrP(faRes)) ? null : nth(0n, tail(faRes)));
  const fuIrs = (al_truthy(xaAirErrP(fuRes)) ? null : nth(0n, tail(fuRes)));
  const plIrs = (al_truthy(xaAirErrP(plRes)) ? null : nth(0n, tail(plRes)));
  const frIr = nth(0n, faIrs);
  const lfIr = nth(1n, fuIrs);
  const fuelOk = (
    (!al_truthy(xaAirErrP(faRes)))
      ? (
        (!al_truthy(xaAirErrP(fuRes)))
          ? (
            (!al_truthy(xaAirErrP(plRes)))
              ? (
                al_truthy(xaBeX64IrHasExactOpP(frIr, [18n, 5n]))
                  ? (
                    al_truthy(xaBeX64FuelTicksOkP(frIr, 1n, true))
                      ? (
                        al_truthy(xaBeX64FuelTicksOkP(xaPeepholeForMod(frIr, sbCmod), 1n, true))
                          ? (
                            al_truthy(xaBeX64FuelTicksOkP(xaPeepholeO2(frIr), 1n, true))
                              ? (
                                (!(al_truthy(xaBeX64IrHasExactOpP(lfIr, [18n, 5n]))))
                                  ? (
                                    al_truthy(xaBeX64FuelTicksOkP(lfIr, 1n, null))
                                      ? (
                                        al_truthy(xaBeX64FuelTicksOkP(xaPeepholeForMod(lfIr, sbCmod), 1n, null))
                                          ? (
                                            al_truthy(xaBeX64FuelTicksOkP(xaPeepholeO2(lfIr), 1n, null))
                                              ? (
                                                al_bool((!(al_truthy(xaBeX64IrHasExactOpP(lfIr, [9n, "rt_sandbox_fuel_err"]))))) &&
                                                (
                                                  al_bool((!(al_truthy(xaBeX64IrRefsFuelP(nth(0n, plIrs)))))) &&
                                                  al_bool((!(al_truthy(xaBeX64IrRefsFuelP(nth(1n, plIrs))))))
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
  );
  const ext = xaBeX64JitExtTbl(
    [cons("rt_alloc", 4200000n), cons("rt_val_t", 4204096n), cons("rt_clo_x", 4208192n)],
    new Map()
  );
  const lcl = mapPut(new Map(), "xfn_f", true);
  const src = [
    [0n, "xfn_f"],
    [9n, "rt_alloc"],
    [6n, "e", "rt_alloc"],
    [8n, "rt_alloc"],
    [16n, 0n, "rt_val_t"],
    [15n, 1n, "rt_clo_x"],
    [17n, "rt_val_t", 2n],
    [9n, "xfn_f"],
    [21n]
  ];
  const far = xaBeX64JitRwLoop(src, [lcl, ext, 139637976727552n], 0n, new Map(), null, null);
  const near = xaBeX64JitRwLoop(src, [lcl, ext, 134217728n], 0n, new Map(), null, null);
  const rwOk = (
    al_equal(nth(0n, far), [
      [0n, "xfn_f"],
      [9n, ".Ljit_ven_0"],
      [5n, "e", ".Ljit_ven_0"],
      [7n, ".Ljit_ven_0"],
      [4n, 0n, 4204096n],
      [2n, 0n, 0n, 0n],
      [4n, 1n, 4208192n],
      [4n, 11n, 4204096n],
      [3n, 11n, 0n, 2n],
      [9n, "xfn_f"],
      [21n]
    ])
      ? (
        (nth(1n, far) === 1n)
          ? (
            al_equal(reverse(nth(3n, far)), [[0n, ".Ljit_ven_0"], [46n, 796855659068007935n], [46n, 4200000n]])
              ? (
                al_equal(nth(0n, near), [
                  [0n, "xfn_f"],
                  [9n, "rt_alloc"],
                  [5n, "e", "rt_alloc"],
                  [7n, "rt_alloc"],
                  [16n, 0n, "rt_val_t"],
                  [15n, 1n, "rt_clo_x"],
                  [17n, "rt_val_t", 2n],
                  [9n, "xfn_f"],
                  [21n]
                ])
                  ? (
                    (nth(3n, near) === null)
                      ? (
                        al_equal(xaBeX64JitRewriteData([[47n, "rt_clo_x"], [47n, "xfn_f"], [46n, 5n]], lcl, ext, null), [[46n, 4208192n], [47n, "xfn_f"], [46n, 5n]])
                          ? (
                            al_truthy((() => {
                              const seed = xaBeX64JitSeedTbl([cons("xfn_f", 1n), cons("rt_alloc", 4200000n)], lcl, null);
                              return (al_equal((seed.get("rt_alloc") ?? null), 4200000n) && al_bool((!seed.has("xfn_f"))));
                            })())
                              ? (
                                al_truthy((() => {
                                  const cv = xaBeX64JitRwLoop(
                                    [[9n, "rt_alloc"], [9n, ".Ljit_ven_0"]],
                                    [mapPut(lcl, ".Ljit_ven_0", true), ext, 139637976727552n],
                                    0n,
                                    new Map(),
                                    null,
                                    null
                                  );
                                  return (
                                    al_equal(nth(0n, cv), [[9n, ".Ljit_ven_1"], [9n, ".Ljit_ven_0"]]) &&
                                    (
                                      al_bool((nth(1n, cv) === 2n)) &&
                                      al_equal(reverse(nth(3n, cv)), [[0n, ".Ljit_ven_1"], [46n, 796855659068007935n], [46n, 4200000n]])
                                    )
                                  );
                                })())
                                  ? (
                                    al_truthy(xaBeX64JitRel32SafeP((134217728n + 2147483647n), 134217728n))
                                      ? (
                                        (!(al_truthy(xaBeX64JitRel32SafeP((134217728n + 2147483648n), 134217728n))))
                                          ? (
                                            al_truthy(xaBeX64JitRel32SafeP(((134217728n + 33619968n) - 2147483648n), 134217728n))
                                              ? al_bool((!(al_truthy(xaBeX64JitRel32SafeP(((134217728n + 33619968n) - 2147483649n), 134217728n)))))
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
  if ((al_truthy(fuelOk) && al_truthy(rwOk))) {
    return true;
  } else {
    return [
      sym("fuel"),
      fuelOk,
      sym("errs"),
      [
        (al_truthy(xaAirErrP(faRes)) ? tail(faRes) : true),
        (al_truthy(xaAirErrP(fuRes)) ? tail(fuRes) : true),
        (al_truthy(xaAirErrP(plRes)) ? tail(plRes) : true)
      ],
      sym("framed"),
      xaBeX64IrFuelTickTgts(frIr, null),
      sym("leaf"),
      [xaBeX64IrHasExactOpP(lfIr, [18n, 5n]), xaBeX64IrFuelTickTgts(lfIr, null)],
      sym("rw"),
      rwOk,
      sym("far"),
      nth(0n, far)
    ];
  }
}

/**
 * Regression checks for the AIR SIMD backend fixes: memory-staged v.or/v.widen/v.extract, vfmadd213 aliasing,
 * the post-emission opcode range, fail-closed 256-bit function boundaries and operands, and the AVX2 dual-width loop
 * lowering (xa-be-x64-avx2-dual-selftest). Returns t or failures.
 */
export function xaBeX64SimdSelftest(): unknown {
  const posSrc = "(air-module simd_pos (attrs privileged)\n              (func t_vz ((p ptr)) -> ()\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (z (vec f32 4)) (v.broadcast (type (vec f32 4)) (f 0.0)))\n                  (v.store (type (vec f32 4)) p (i 0) z)\n                  (ret)))\n              (func t_or ((p ptr)) -> ()\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (v0 (vec i8 16)) (v.load (type (vec i8 16)) p (i 0)))\n                  (= (v1 (vec i8 16)) (v.load (type (vec i8 16)) p (i 16)))\n                  (= (v2 (vec i8 16)) (v.load (type (vec i8 16)) p (i 32)))\n                  (= (v3 (vec i8 16)) (v.load (type (vec i8 16)) p (i 48)))\n                  (= (v4 (vec i8 16)) (v.load (type (vec i8 16)) p (i 64)))\n                  (= (v5 (vec i8 16)) (v.load (type (vec i8 16)) p (i 80)))\n                  (= (v6 (vec i8 16)) (v.load (type (vec i8 16)) p (i 96)))\n                  (= (v7 (vec i8 16)) (v.load (type (vec i8 16)) p (i 112)))\n                  (= (v8 (vec i8 16)) (v.load (type (vec i8 16)) p (i 128)))\n                  (= (v9 (vec i8 16)) (v.load (type (vec i8 16)) p (i 144)))\n                  (= (v10 (vec i8 16)) (v.load (type (vec i8 16)) p (i 160)))\n                  (= (v11 (vec i8 16)) (v.load (type (vec i8 16)) p (i 176)))\n                  (= (v12 (vec i8 16)) (v.load (type (vec i8 16)) p (i 192)))\n                  (= (v13 (vec i8 16)) (v.load (type (vec i8 16)) p (i 208)))\n                  (= (v14 (vec i8 16)) (v.load (type (vec i8 16)) p (i 224)))\n                  (= (v15 (vec i8 16)) (v.load (type (vec i8 16)) p (i 240)))\n                  (= (v16 (vec i8 16)) (v.load (type (vec i8 16)) p (i 256)))\n                  (= (v17 (vec i8 16)) (v.load (type (vec i8 16)) p (i 272)))\n                  (= (o1 (vec i8 16)) (v.or v17 v16))\n                  (= (o2 (vec i8 16)) (v.or o1 v15))\n                  (= (o3 (vec i8 16)) (v.or o2 v14))\n                  (= (o4 (vec i8 16)) (v.or o3 v13))\n                  (= (o5 (vec i8 16)) (v.or o4 v12))\n                  (= (o6 (vec i8 16)) (v.or o5 v11))\n                  (= (o7 (vec i8 16)) (v.or o6 v10))\n                  (= (o8 (vec i8 16)) (v.or o7 v9))\n                  (= (o9 (vec i8 16)) (v.or o8 v8))\n                  (= (o10 (vec i8 16)) (v.or o9 v7))\n                  (= (o11 (vec i8 16)) (v.or o10 v6))\n                  (= (o12 (vec i8 16)) (v.or o11 v5))\n                  (= (o13 (vec i8 16)) (v.or o12 v4))\n                  (= (o14 (vec i8 16)) (v.or o13 v3))\n                  (= (o15 (vec i8 16)) (v.or o14 v2))\n                  (= (o16 (vec i8 16)) (v.or o15 v1))\n                  (= (o17 (vec i8 16)) (v.or o16 v0))\n                  (v.store (type (vec i8 16)) p (i 0) o17)\n                  (ret)))\n              (func t_we ((p ptr)) -> (i64)\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (a (vec f32 4)) (v.load (type (vec f32 4)) p (i 0)))\n                  (= (w (vec f64 2)) (v.widen (type (vec f64 2)) a))\n                  (v.store (type (vec f64 2)) p (i 16) w)\n                  (= (b (vec i32 4)) (v.load (type (vec i32 4)) p (i 32)))\n                  (= (wi (vec i64 2)) (v.widen (type (vec i64 2)) b))\n                  (v.store (type (vec i64 2)) p (i 48) wi)\n                  (= (h (vec f64 2)) (v.extract (type (vec f64 2)) w (i 0)))\n                  (v.store (type (vec f64 2)) p (i 64) h)\n                  (= (e i32) (v.extract (type i32) b (i 2)))\n                  (= (r i64) (l.sext (type i64) e))\n                  (ret r)))\n              (func t_fma ((p ptr)) -> ()\n                (attrs (effects read write sync) noguard)\n                (block b0 ((p ptr))\n                  (= (has b1) (l.cpu.has (sym avx2-fma)))\n                  (br has (b1 p) (b2)))\n                (block b1 ((p1 ptr))\n                  (= (a (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 0)))\n                  (= (b (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 32)))\n                  (= (c (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 64)))\n                  (= (d (vec f64 4)) (v.fma a b c))\n                  (= (e (vec f64 4)) (v.add d c))\n                  (v.store (type (vec f64 4)) p1 (i 96) e)\n                  (v.zeroupper)\n                  (ret))\n                (block b2 ()\n                  (ret))))";
  const negSrc = "(air-module simd_neg (attrs privileged)\n              (func t_p256 ((v (vec f64 4))) -> ()\n                (attrs noguard)\n                (block b0 ((v (vec f64 4)))\n                  (ret))))";
  const posPr = xaAirParseStr(posSrc);
  const negPr = xaAirParseStr(negSrc);
  const posRes = (
    al_truthy(head(posPr))
      ? xaBeX64CompileModFullOpts(tail(posPr), new Map(), xaCmodNew(), null, true, true, true)
      : xaAirErr(("parse: " + al_str(tail(posPr))))
  );
  const negRes = (
    al_truthy(head(negPr))
      ? xaBeX64CompileModFullOpts(tail(negPr), new Map(), xaCmodNew(), null, true, true, true)
      : xaAirErr(("parse: " + al_str(tail(negPr))))
  );
  const negMsg = (al_truthy(xaAirErrP(negRes)) ? al_str(tail(negRes)) : "");
  const v4 = [sym("vec"), "f64", 4n];
  const v2 = [sym("vec"), "f64", 2n];
  const vt = mapPut(mapPut(new Map(), "n", ["n", v2]), "w", ["w", v4]);
  const redWide = xaBeX64VWideInstP("v.reduce", [[sym("imm-sym"), "add"], [sym("var"), "w"]], "f64", vt);
  const redNarrow = xaBeX64VWideInstP("v.reduce", [[sym("imm-sym"), "add"], [sym("var"), "n"]], "f64", vt);
  const lgIr = reverse(nth(0n, xaBeX64LoadGpr(cons(sym("mem-ymm"), -64n), 0n, [null, null, xaCmodNew()])));
  const sgIr = reverse(nth(0n, xaBeX64StoreGpr(cons(sym("mem-simd"), -48n), 2n, [null, null, xaCmodNew()])));
  const fails = (() => {
    const __th_1 = null;
    const __th_2 = cons((al_truthy(xaAirErrP(posRes)) ? [sym("pos"), tail(posRes)] : null), __th_1);
    const __th_3 = cons(
      (
        (al_truthy(xaAirErrP(negRes)) &&
          al_truthy(stringFind(negMsg, "crosses a function boundary", 0n)))
          ? null
          : [sym("neg-abi"), negMsg]
      ),
      __th_2
    );
    const __th_4 = cons(
      (
        (al_truthy(redWide) && (!al_truthy(redNarrow)))
          ? null
          : [sym("wide-reduce"), redWide, redNarrow]
      ),
      __th_3
    );
    const __th_5 = cons(
      (
        (al_truthy(xaBeA64VWideTyP(v4)) && (!al_truthy(xaBeA64VWideTyP(v2))))
          ? null
          : [sym("a64-wide")]
      ),
      __th_4
    );
    return cons(
      (
        (al_equal(lgIr, [[2n, 0n, 5n, -64n]]) && al_equal(sgIr, [[3n, 5n, -48n, 2n]]))
          ? null
          : [sym("gpr-slot-moves"), lgIr, sgIr]
      ),
      __th_5
    );
  })();
  const bad = xaBeX64SimdStNonnil(append(fails, xaBeX64Avx2DualSelftest()), null);
  if ((bad === null)) {
    return true;
  } else {
    return bad;
  }
}

/** Collects the non-nil entries of a failure list. */
export function xaBeX64SimdStNonnil(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((head(xs) === null)) {
    return xaBeX64SimdStNonnil(tail(xs), acc);
  } else {
    return xaBeX64SimdStNonnil(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Regression tests for Round 2 peepholes, Rev-NeonPerf3 fixes (stale copy-m on `add d, d` and `jmp-s` edge
 * recording), `imul->lea-sib`, dead-dst `and->test`, `setcc+cmovcc` collapse, and callee-saved frameless recovery.
 */
export function xaBeX64R2Selftest(): unknown {
  const fr0 = [
    sym("x64-frame"),
    null,
    null,
    0n,
    0n,
    0n,
    0n,
    null,
    null,
    new Map(),
    -32n,
    -48n,
    -64n,
    -80n,
    96n,
    96n,
    new Map(),
    null,
    new Map(),
    null,
    0n,
    0n,
    new Map(),
    0n,
    0n,
    new Map()
  ];
  const frCs = [
    sym("x64-frame"),
    null,
    null,
    0n,
    0n,
    0n,
    0n,
    null,
    [cons("rbx", -16n)],
    new Map(),
    -32n,
    -48n,
    -64n,
    -80n,
    32n,
    32n,
    new Map(),
    null,
    new Map(),
    null,
    0n,
    0n,
    new Map(),
    0n,
    0n,
    new Map()
  ];
  const rev1Mov = xaBeX64Peephole(
    [[0n, "xfn_rev1m"], [1n, 1n, 7n], [1n, 1n, 0n], [23n, 1n, 1n], [1n, 0n, 1n], [21n]],
    fr0,
    null,
    null
  );
  const rev1Lea = xaBeX64Peephole(
    [[0n, "xfn_rev1l"], [1n, 1n, 7n], [14n, 1n, 0n, 8n], [23n, 1n, 1n], [1n, 0n, 1n], [21n]],
    fr0,
    null,
    null
  );
  const rev2Jmps = xaBeX64Peephole(
    [
      [0n, "xfn_rev2"],
      [1n, 1n, 7n],
      [8n, 10n],
      [0n, 11n],
      [4n, 0n, 0n],
      [21n],
      [0n, 10n],
      [10n, 1n, 7n],
      [5n, "e", 11n],
      [1n, 0n, 7n],
      [21n]
    ],
    fr0,
    null,
    null
  );
  const w2Ir = xaBeX64Peephole(
    [
      [0n, "xfn_w2"],
      [77n, 0n, 7n, 5n],
      [1n, 2n, 6n],
      [34n, 2n, 1n],
      [1n, 1n, 0n],
      [31n, 1n, 7n],
      [5n, "e", 30n],
      [22n, 0n, 2n],
      [140n, "l", 8n],
      [141n, 8n],
      [28n, 8n, 8n],
      [76n, "ne", 0n, 2n],
      [0n, 30n],
      [21n]
    ],
    fr0,
    null,
    null
  );
  const w3Ir = xaBeX64RemapCalleeSaved(
    [
      [0n, "xfn_w3"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [12n, 4n, 8n],
      [3n, 5n, -16n, 3n],
      [1n, 3n, 7n],
      [11n, 3n, 1n],
      [1n, 0n, 3n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ],
    frCs,
    null,
    null,
    null
  );
  const checks = [
    cons(
      sym("rev1m-1"),
      al_bool((!(al_truthy(xaBeX64IrHasExactOpP(rev1Mov, [148n, 1n, 0n, 7n, 0n, 0n])))))
    ),
    cons(
      sym("rev1m-2"),
      al_bool((!(al_truthy(xaBeX64IrHasExactOpP(rev1Mov, [148n, 0n, 0n, 7n, 0n, 0n])))))
    ),
    cons(
      sym("rev1l-1"),
      al_bool((!(al_truthy(xaBeX64IrHasExactOpP(rev1Lea, [148n, 1n, 0n, 7n, 0n, 8n])))))
    ),
    cons(
      sym("rev1l-2"),
      al_bool((!(al_truthy(xaBeX64IrHasExactOpP(rev1Lea, [148n, 0n, 0n, 7n, 0n, 8n])))))
    ),
    cons(sym("rev2-jmps"), xaBeX64IrHasExactOpP(rev2Jmps, [10n, 7n, 7n])),
    cons(sym("w2-mul5"), xaBeX64IrHasExactOpP(w2Ir, [148n, 0n, 7n, 7n, 2n, 0n])),
    cons(sym("w2-shl1"), xaBeX64IrHasExactOpP(w2Ir, [148n, 2n, 6n, 6n, 0n, 0n])),
    cons(sym("w2-test"), xaBeX64IrHasExactOpP(w2Ir, [13n, 0n, 7n])),
    cons(sym("w2-no-setcc"), al_bool((!(al_truthy(xaBeX64IrHasOpP(w2Ir, 140n)))))),
    cons(sym("w2-cmov"), xaBeX64IrHasExactOpP(w2Ir, [76n, "l", 0n, 2n])),
    cons(sym("w3-no-push"), al_bool((!(al_truthy(xaBeX64IrHasOpP(w3Ir, 18n)))))),
    cons(sym("w3-no-pop"), al_bool((!(al_truthy(xaBeX64IrHasOpP(w3Ir, 19n))))))
  ];
  if (al_truthy(xaBeX64AllPairsT(checks))) {
    return true;
  } else {
    return checks;
  }
}

/** Selftest helper: true when some instruction of `ir` has opcode `op` and operand `val` at index `idx`. */
export function xaBeX64IrHasOpAtP(ir: unknown, op: unknown, idx: unknown, val: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) && (head(head(ir)) === op) && al_equal(nth(idx, head(ir)), val))) {
    return true;
  } else {
    return xaBeX64IrHasOpAtP(tail(ir), op, idx, val);
  }
}

/**
 * Round-3 codegen regressions: fused `lea`+`test` tag checks (and the multi-use mutant that must keep `and`),
 * loop rotation of an aligned loop, back-edge test duplication of an unaligned loop, alignment dropped for a loop
 * that calls, small return-block duplication, redundant-lea elimination and branch-free ctz/clz.
 */
export function xaBeX64Cg3Selftest(): unknown {
  const fr0 = [
    sym("x64-frame"),
    null,
    null,
    0n,
    0n,
    0n,
    0n,
    null,
    null,
    new Map(),
    -32n,
    -48n,
    -64n,
    -80n,
    96n,
    96n,
    new Map(),
    null,
    new Map(),
    null,
    0n,
    0n,
    new Map(),
    0n,
    0n,
    new Map()
  ];
  const cmod0 = xaCmodNew();
  const src = "(air-module cg3_mod\n                 (func cg3_tag ((x val)) -> (val)\n                   (attrs (effects read) (caps))\n                   (block entry ((x val))\n                     (= (l0 i64) (l.val.bits x))\n                     (= (l1 i64) (l.and l0 (i 7)))\n                     (= (c b1) (l.eq l1 (i 1)))\n                     (br c yes no))\n                   (block yes () (ret x))\n                   (block no () (= (v val) (h.const nil)) (ret v)))\n                 (func cg3_tag2 ((x val)) -> (i64)\n                   (attrs (effects read) (caps))\n                   (block entry ((x val))\n                     (= (l0 i64) (l.val.bits x))\n                     (= (l1 i64) (l.and l0 (i 7)))\n                     (= (c b1) (l.eq l1 (i 1)))\n                     (br c yes no))\n                   (block yes () (ret l1))\n                   (block no () (ret l1)))\n                 (func cg3_ctz ((x i64)) -> (i64)\n                   (attrs (effects) (caps))\n                   (block entry ((x i64))\n                     (= (tz i64) (l.ctz x))\n                     (= (lz i64) (l.clz x))\n                     (= (sm i64) (l.add tz lz))\n                     (ret sm))))";
  const pr = xaAirParseStr(src);
  const md = (al_truthy(head(pr)) ? tail(pr) : null);
  const res = ((md === null) ? xaAirErr("cg3 parse") : xaBeX64CompileMod(md, new Map(), cmod0, null));
  const irs = (al_truthy(xaAirErrP(res)) ? null : nth(0n, tail(res)));
  const tagIr = ((irs === null) ? null : nth(0n, irs));
  const tag2Ir = ((irs === null) ? null : nth(1n, irs));
  const ctzIr = ((irs === null) ? null : nth(2n, irs));
  const rotIr = xaBeX64Peephole(
    [
      [0n, "xfn_cg3r"],
      [4n, 0n, 0n],
      [4n, 1n, 10n],
      [51n],
      [0n, 20n],
      [22n, 0n, 1n],
      [5n, "ge", 30n],
      [0n, 21n],
      [11n, 0n, 1n],
      [7n, 20n],
      [0n, 30n],
      [21n]
    ],
    fr0,
    null,
    null
  );
  const invIr = xaBeX64Peephole(
    [
      [0n, "xfn_cg3i"],
      [4n, 0n, 0n],
      [0n, 20n],
      [10n, 0n, 100n],
      [5n, "ge", 30n],
      [0n, 21n],
      [11n, 0n, 1n],
      [7n, 20n],
      [0n, 30n],
      [21n]
    ],
    fr0,
    null,
    null
  );
  const callIr = xaBeX64Peephole(
    [
      [0n, "xfn_cg3c"],
      [4n, 3n, 0n],
      [51n],
      [0n, 20n],
      [10n, 3n, 100n],
      [5n, "ge", 30n],
      [0n, 21n],
      [9n, "rt_cg3_probe"],
      [11n, 3n, 1n],
      [7n, 20n],
      [0n, 30n],
      [1n, 0n, 3n],
      [21n]
    ],
    fr0,
    null,
    null
  );
  const leaIr = xaBeX64Peephole(
    [
      [0n, "xfn_cg3l"],
      [14n, 0n, 7n, -1n],
      [13n, 0n, 7n],
      [5n, "ne", 30n],
      [0n, 21n],
      [14n, 0n, 7n, -1n],
      [2n, 1n, 0n, 16n],
      [23n, 1n, 0n],
      [1n, 0n, 1n],
      [21n],
      [0n, 30n],
      [4n, 0n, 7n],
      [21n]
    ],
    fr0,
    null,
    null
  );
  const checks = [
    cons(sym("parse"), al_bool((!(md === null)))),
    cons(sym("compile"), al_bool((!al_truthy(xaAirErrP(res))))),
    cons(sym("ir-check"), ((!(irs === null)) ? xaBeX64CheckAllFnsIr(irs, xaAirModFuncs(md)) : null)),
    cons(sym("tag-test"), xaBeX64IrHasOpAtP(tagIr, 13n, 2n, 7n)),
    cons(sym("tag-lea"), xaBeX64IrHasOpAtP(tagIr, 14n, 3n, -1n)),
    cons(sym("tag-no-and"), al_bool((!(al_truthy(xaBeX64IrHasOpP(tagIr, 31n)))))),
    cons(sym("tag-no-cmp1"), al_bool((!(al_truthy(xaBeX64IrHasCmpImmP(tagIr, 1n)))))),
    cons(sym("tag2-keeps-and"), xaBeX64IrHasOpP(tag2Ir, 31n)),
    cons(sym("ctz-bsf"), xaBeX64IrHasOpP(ctzIr, 78n)),
    cons(sym("clz-bsr"), xaBeX64IrHasOpP(ctzIr, 139n)),
    cons(sym("ctz-cmov"), al_bool((xaBeX64IrCountOp(ctzIr, 76n, 0n) >= 2n))),
    cons(sym("rot-inv"), xaBeX64IrHasExactOpP(rotIr, [5n, "l", 21n])),
    cons(sym("rot-no-exit"), al_bool((!(al_truthy(xaBeX64IrHasExactOpP(rotIr, [5n, "ge", 30n])))))),
    cons(sym("rot-entry"), xaBeX64IrHasExactOpP(rotIr, [7n, 20n])),
    cons(sym("rot-align"), xaBeX64IrHasOpP(rotIr, 51n)),
    cons(
      sym("rot-order"),
      al_bool((xaBeX64IrIndexExact(rotIr, [0n, 21n], 0n) < xaBeX64IrIndexExact(rotIr, [0n, 20n], 0n)))
    ),
    cons(sym("inv-copy"), xaBeX64IrHasExactOpP(invIr, [5n, "l", 21n])),
    cons(sym("inv-ret-dup"), al_bool((xaBeX64IrCountOp(invIr, 21n, 0n) === 2n))),
    cons(sym("call-no-align"), al_bool((!(al_truthy(xaBeX64IrHasOpP(callIr, 51n)))))),
    cons(sym("lea-cse"), al_bool((xaBeX64IrCountOp(leaIr, 14n, 0n) === 1n)))
  ];
  if (al_truthy(xaBeX64AllPairsT(checks))) {
    return true;
  } else {
    return checks;
  }
}

/** Return true if every `(name . ok)` pair in `xs` has a truthy `cdr`. */
export function xaBeX64AllPairsT(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!al_truthy(tail(head(xs))))) {
    return null;
  } else {
    return xaBeX64AllPairsT(tail(xs));
  }
}

/**
 * Self-test the steady-state -O2 machine passes on hand-built IR: branch-site stub hoisting (and its refusal when the
 * destination stays live around a `pause` spin loop), join-reload forwarding, runtime tail-call conversion, and
 * stack-guard sinking onto trap frames (refused when a call is reachable before any frame push). Returns t or the
 * name of the failing check.
 */
export function xaBeX64SteadySelftest(cmod0: unknown): unknown {
  const pro = [[0n, "xfn_sst"], [18n, 5n], [1n, 5n, 4n], [20n, 0n], [12n, 4n, 16n]];
  const hoistIn = xaAppendFast(
    pro,
    [
      [0n, ".L1"],
      [10n, 0n, 7n],
      [5n, "ne", ".Ls"],
      [4n, 1n, 5n],
      [7n, ".Lt"],
      [0n, ".Ls"],
      [1n, 1n, 0n],
      [7n, ".Lt"],
      [0n, ".Lt"],
      [1n, 0n, 1n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const hoistOut = xaBeX64StubHoist(hoistIn, null, null, -1000000000n);
  const hoistOk = (
    (xaBeX64IrIndexExact(hoistOut, [1n, 1n, 0n], 0n) === 6n)
      ? xaBeX64IrHasExactOpP(hoistOut, [5n, "ne", ".Lt"])
      : null
  );
  const spinIn = xaAppendFast(
    pro,
    [
      [4n, 0n, 0n],
      [4n, 1n, 0n],
      [0n, ".Lloop"],
      [16n, 2n, "xd_spin_flag"],
      [28n, 2n, 2n],
      [5n, "ne", ".Ls"],
      [75n],
      [11n, 1n, 1n],
      [10n, 1n, 256n],
      [5n, "l", ".Lloop"],
      [7n, ".Lexit"],
      [0n, ".Ls"],
      [4n, 0n, 1n],
      [7n, ".Lexit"],
      [0n, ".Lexit"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const spinOut = xaBeX64StubHoist(spinIn, null, null, -1000000000n);
  const spinOk = al_equal(spinOut, spinIn);
  const jrfOut = xaBeX64JoinReloadFwd(
    xaAppendFast(
      pro,
      [
        [0n, ".L1"],
        [3n, 5n, -24n, 6n],
        [10n, 2n, 32n],
        [5n, "g", ".Lj"],
        [11n, 6n, 8n],
        [3n, 5n, -24n, 6n],
        [0n, ".Lj"],
        [2n, 0n, 5n, -24n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]
    )
  );
  const jrfOk = (
    al_truthy(xaBeX64IrHasExactOpP(jrfOut, [1n, 0n, 6n]))
      ? al_bool((!(al_truthy(xaBeX64IrHasExactOpP(jrfOut, [2n, 0n, 5n, -24n])))))
      : null
  );
  const rtcIn = [
    [0n, "xfn_rtc"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [18n, 3n],
    [9n, "rt_b_cons"],
    [2n, 3n, 5n, -16n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const rtcOut = xaBeX64RtTailcall(rtcIn, null);
  const rtcOk = (
    al_equal(head(reverse(rtcOut)), [7n, "rt_b_cons"]) &&
    (
      al_bool((!(al_truthy(xaBeX64IrHasOpP(rtcOut, 9n))))) &&
      (
        al_equal(xaBeX64RtTailcall([[9n, "rt_b_vec_ref"], [1n, 4n, 5n], [19n, 5n], [21n]], null), [[9n, "rt_b_vec_ref"], [1n, 4n, 5n], [19n, 5n], [21n]]) &&
        (
          al_equal(xaBeX64RtTailcall([[9n, "rt_b_custom_unknown"], [1n, 4n, 5n], [19n, 5n], [21n]], null), [[9n, "rt_b_custom_unknown"], [1n, 4n, 5n], [19n, 5n], [21n]]) &&
          (
            al_bool(((xaBeX64SteadyPrescan(rtcIn, null, null, null, 0n) & 10n) === 2n)) &&
            al_bool(((xaBeX64SteadyPrescan(cons([14n, 7n, 5n, -40n], rtcIn), null, null, null, 0n) & 8n) === 8n))
          )
        )
      )
    )
  );
  const gsIn = [
    [0n, "xfn_gs"],
    [70n, 11n, 504n],
    [22n, 4n, 11n],
    [5n, "be", "rt_sb_stack_err"],
    [28n, 7n, 7n],
    [5n, "e", ".Ltrap"],
    [1n, 0n, 7n],
    [21n],
    [0n, ".Ltrap"],
    [18n, 5n],
    [1n, 5n, 4n],
    [9n, "rt_err_type"],
    [75n]
  ];
  const gsOut = xaBeX64GuardSink(gsIn, cmod0);
  const gsOk = (
    al_bool((xaBeX64IrIndexExact(gsOut, [70n, 11n, 504n], 0n) === 6n)) &&
    al_equal(nth(9n, gsOut), [18n, 5n])
  );
  const gsCallIn = [
    [0n, "xfn_gs2"],
    [70n, 11n, 504n],
    [22n, 4n, 11n],
    [5n, "be", "rt_sb_stack_err"],
    [28n, 7n, 7n],
    [5n, "e", ".Ltrap"],
    [9n, "rt_b_cons"],
    [21n],
    [0n, ".Ltrap"],
    [18n, 5n],
    [1n, 5n, 4n],
    [9n, "rt_err_type"],
    [75n]
  ];
  const gsCallOk = al_equal(xaBeX64GuardSink(gsCallIn, cmod0), gsCallIn);
  const gcPro = [[0n, "xfn_gc_hoist2"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [12n, 4n, 32n]];
  const gcIn = xaAppendFast(
    gcPro,
    [
      [0n, ".L1"],
      [10n, 0n, 7n],
      [5n, "ne", ".Ls"],
      [9n, "rt_alloc"],
      [3n, 5n, -16n, 0n],
      [7n, ".Lt"],
      [0n, ".Ls"],
      [3n, 5n, -16n, 1n],
      [7n, ".Lt"],
      [0n, ".Lt"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const gcOk = al_equal(xaBeX64StubHoist(gcIn, null, null, -1000000000n), gcIn);
  const rawIn = xaAppendFast(
    gcPro,
    [
      [0n, ".L1"],
      [10n, 0n, 7n],
      [5n, "ne", ".Ls"],
      [9n, "rt_alloc"],
      [3n, 5n, -40n, 0n],
      [7n, ".Lt"],
      [0n, ".Ls"],
      [3n, 5n, -40n, 1n],
      [7n, ".Lt"],
      [0n, ".Lt"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const rawOk = xaBeX64IrHasExactOpP(xaBeX64StubHoist(rawIn, null, null, -1000000000n), [5n, "ne", ".Lt"]);
  const sibOk = (
    al_eq(xaBeX64ShSlotTouch([44n, 0n, 7n, 5n], -16n, null), sym("use")) &&
    (
      al_eq(xaBeX64ShSlotTouch([45n, 7n, 5n, 0n], -16n, null), sym("use")) &&
      (
        al_eq(xaBeX64ShSlotTouch([1n, 4n, 5n], -16n, null), sym("kill")) &&
        (
          al_eq(xaBeX64ShSlotTouch([9n, "rt_alloc"], -16n, true), sym("use")) &&
          al_bool((xaBeX64ShSlotTouch([9n, "rt_alloc"], -40n, null) === null))
        )
      )
    )
  );
  const growOk = (
    al_truthy(xaBeX64GsGrowP([11n, 4n, -8n]))
      ? (
        al_truthy(xaBeX64GsGrowP([24n, 4n, 0n]))
          ? (
            al_truthy(xaBeX64GsGrowP([14n, 4n, 4n, -64n]))
              ? (
                al_truthy(xaBeX64GsGrowP([72n, 5n, -16n, 4n]))
                  ? (
                    al_truthy(xaBeX64GsGrowP([73n, 5n, -16n, 4n]))
                      ? (
                        al_truthy(xaBeX64GsGrowP([177n, 4n]))
                          ? (
                            al_truthy(xaBeX64ShRbpEscapeP([71n, 70056n, 5n]))
                              ? al_bool((!(al_truthy(xaBeX64GsGrowP([11n, 4n, 8n])))))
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
  const nlSlotIn = [
    [0n, "xfn_nl_slot"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 48n],
    [3n, 5n, -40n, 7n],
    [0n, ".L1"],
    [10n, 6n, 0n],
    [5n, "ne", ".Ls"],
    [10n, 2n, 10n],
    [5n, "ae", "xjtd_0"],
    [3n, 5n, -40n, 1n],
    [15n, 11n, "xjtbl_0"],
    [44n, 11n, 11n, 2n],
    [60n, 11n],
    [0n, ".Ls"],
    [3n, 5n, -40n, 8n],
    [7n, ".Lt"],
    [0n, "xjtd_0"],
    [2n, 0n, 5n, -40n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n],
    [0n, ".Lt"],
    [2n, 0n, 5n, -40n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const nlSlotOk = al_equal(xaBeX64StubHoist(nlSlotIn, null, null, -1000000000n), nlSlotIn);
  const nlR11In = [
    [0n, "xfn_nl_r11"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 16n],
    [0n, ".L1"],
    [10n, 6n, 0n],
    [5n, "ne", ".Ls"],
    [7n, "xjtd_0"],
    [0n, ".Ls"],
    [4n, 11n, 999n],
    [7n, ".Lt"],
    [0n, "xjtd_0"],
    [1n, 0n, 11n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n],
    [0n, ".Lt"],
    [1n, 0n, 11n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const nlR11Ok = al_equal(xaBeX64StubHoist(nlR11In, null, null, -1000000000n), nlR11In);
  const nlGsCallIn = [
    [0n, "xfn_nl_gsc"],
    [70n, 11n, 504n],
    [22n, 4n, 11n],
    [5n, "be", "rt_sb_stack_err"],
    [10n, 2n, 10n],
    [5n, "ae", "xjtd_0"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 16n],
    [9n, "rt_b_cons"],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n],
    [0n, "xjtd_0"],
    [9n, "rt_b_cons"],
    [21n]
  ];
  const nlGsCallOk = al_equal(xaBeX64GuardSink(nlGsCallIn, cmod0), nlGsCallIn);
  const nlGsFlIn = [
    [0n, "xfn_nl_gsf"],
    [70n, 11n, 504n],
    [22n, 4n, 11n],
    [5n, "be", "rt_sb_stack_err"],
    [10n, 7n, 0n],
    [5n, "e", ".Lret"],
    [10n, 6n, 5n],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [7n, "xjtd_0"],
    [0n, "xjtd_0"],
    [76n, "g", 0n, 7n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n],
    [0n, ".Lret"],
    [4n, 0n, 0n],
    [21n]
  ];
  const nlGsFlOk = al_equal(xaBeX64GuardSink(nlGsFlIn, cmod0), nlGsFlIn);
  const fxOks = xaBeX64SteadySelftestFx(cmod0, gcPro);
  const fxGuardOk = nth(0n, fxOks);
  const fxSeteOk = nth(1n, fxOks);
  const xtOk = nth(2n, fxOks);
  const fxGrootIn = null;
  if ((!al_truthy(hoistOk))) {
    return sym("stub-hoist");
  } else if ((!al_truthy(spinOk))) {
    return sym("stub-hoist-spin-pause");
  } else if ((!al_truthy(jrfOk))) {
    return sym("join-reload-fwd");
  } else if ((!al_truthy(rtcOk))) {
    return sym("rt-tailcall");
  } else if ((!al_truthy(gsOk))) {
    return sym("guard-sink");
  } else if ((!al_truthy(gsCallOk))) {
    return sym("guard-sink-call-reach");
  } else if ((!al_truthy(gcOk))) {
    return sym("stub-hoist-gc-root-slot");
  } else if ((!al_truthy(rawOk))) {
    return sym("stub-hoist-raw-slot");
  } else if ((!al_truthy(sibOk))) {
    return sym("slot-touch-sib-rbp");
  } else if ((!al_truthy(growOk))) {
    return sym("guard-sink-rsp-write");
  } else if ((!al_truthy(nlSlotOk))) {
    return sym("stub-hoist-nonlocal-slot");
  } else if ((!al_truthy(nlR11Ok))) {
    return sym("stub-hoist-nonlocal-r11");
  } else if ((!al_truthy(nlGsCallOk))) {
    return sym("guard-sink-nonlocal-call");
  } else if ((!al_truthy(nlGsFlOk))) {
    return sym("guard-sink-nonlocal-flags");
  } else if ((!al_truthy(fxGuardOk))) {
    return sym("stub-hoist-fx-guard-r1");
  } else if ((!al_truthy(fxSeteOk))) {
    return sym("stub-hoist-sete-narrow");
  } else if ((!al_truthy(xtOk))) {
    return sym("fix-ext-jcc-stripped-frame");
  } else if ((!al_truthy(xaBeX64SteadyOvfR11OkP()))) {
    return sym("tc-ovf-r11-dead-cfg");
  } else {
    return true;
  }
}

/**
 * Verify `xa-be-x64-tc-ovf-leaf-fwd` drops trailing dead `(70 11 600)` across `test`/`jcc`, keeps live `r11`,
 * and never treats `bsr`/`bsf` (ops 78/139, destination unchanged on zero source on AMD) as killing `r11`.
 */
// local
function xaBeX64SteadyOvfR11OkP(): unknown {
  const irDead = [
    [0n, "xfn_d"],
    [70n, 11n, 600n],
    [3n, 5n, -96n, 11n],
    [150n, 200n, 0n],
    [29n, 7n, 7n],
    [5n, "ne", ".Lt"],
    [2n, 0n, 5n, -96n],
    [21n],
    [0n, ".Lt"],
    [1n, 6n, 7n],
    [9n, "rt_err_i64_val"]
  ];
  const outDead = xaBeX64TcOvfLeafFwd(irDead);
  const irLive = [
    [0n, "xfn_l"],
    [70n, 11n, 600n],
    [3n, 5n, -96n, 11n],
    [150n, 200n, 0n],
    [29n, 7n, 7n],
    [5n, "ne", ".Lt"],
    [2n, 0n, 5n, -96n],
    [21n],
    [0n, ".Lt"],
    [1n, 0n, 11n],
    [21n]
  ];
  const outLive = xaBeX64TcOvfLeafFwd(irLive);
  const irBsr = [[0n, "xfn_b"], [70n, 11n, 600n], [3n, 5n, -96n, 11n], [78n, 11n, 7n], [1n, 0n, 11n], [21n]];
  const outBsr = xaBeX64TcOvfLeafFwd(irBsr);
  return (
    (!(al_truthy(xaBeX64IrHasExactOpP(outDead, [70n, 11n, 600n]))))
      ? (
        al_truthy(xaBeX64IrHasExactOpP(outDead, [70n, 0n, 600n]))
          ? (
            al_truthy(xaBeX64IrHasExactOpP(outLive, [70n, 11n, 600n]))
              ? (
                al_truthy(xaBeX64IrHasExactOpP(outLive, [70n, 0n, 600n]))
                  ? (
                    al_truthy(xaBeX64IrHasExactOpP(outBsr, [70n, 11n, 600n]))
                      ? al_bool((!(al_truthy(xaBeX64R11DeadCfgP([[1n, 0n, 7n]], new Map(), null)))))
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
 * Fixnum-guard R1 preservation, sete-narrow refusal, and `xa-be-x64-fix-ext-jcc` stripped-frame xt tests; returns
 * `(fx-guard-ok fx-sete-ok xt-ok)` for `xa-be-x64-steady-selftest`.
 */
export function xaBeX64SteadySelftestFx(cmod0: unknown, gcPro: unknown): unknown {
  const fxGrootIn = xaAppendFast(
    gcPro,
    [
      [0n, ".L1"],
      [1n, 0n, 7n],
      [4n, 11n, 3n],
      [37n, 0n, 11n],
      [13n, 0n, 7n],
      [5n, "e", ".Ls"],
      [142n, 5n, -24n, 7n],
      [9n, "rt_b_cons"],
      [7n, ".Lt"],
      [0n, ".Ls"],
      [3n, 5n, -24n, 0n],
      [7n, ".Lt"],
      [0n, ".Lt"],
      [9n, "rt_b_cons"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const fxOrIn = xaAppendFast(
    gcPro,
    [
      [0n, ".L1"],
      [1n, 0n, 7n],
      [25n, 0n, 6n],
      [13n, 0n, 7n],
      [5n, "e", ".Ls"],
      [4n, 8n, 7n],
      [9n, "rt_b_cons"],
      [7n, ".Lend"],
      [0n, ".Ls"],
      [4n, 8n, 16n],
      [7n, ".Lt"],
      [0n, ".Lt"],
      [3n, 5n, -24n, 6n],
      [9n, "rt_b_cons"],
      [0n, ".Lend"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const fxAndIn = xaAppendFast(
    gcPro,
    [
      [0n, ".L1"],
      [1n, 0n, 7n],
      [31n, 0n, 7n],
      [28n, 0n, 0n],
      [5n, "ne", ".Ls"],
      [4n, 8n, 7n],
      [9n, "rt_b_cons"],
      [7n, ".Lend"],
      [0n, ".Ls"],
      [4n, 8n, 16n],
      [7n, ".Lend"],
      [0n, ".Lend"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const fxRldIn = xaAppendFast(
    gcPro,
    [
      [0n, ".L1"],
      [3n, 5n, -56n, 7n],
      [2n, 1n, 5n, -56n],
      [13n, 1n, 7n],
      [5n, "e", ".Ls"],
      [4n, 8n, 7n],
      [9n, "rt_b_cons"],
      [7n, ".Lend"],
      [0n, ".Ls"],
      [4n, 8n, 16n],
      [7n, ".Lt"],
      [0n, ".Lt"],
      [2n, 0n, 5n, -56n],
      [9n, "rt_b_cons"],
      [0n, ".Lend"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const fxImplIn = xaAppendFast(
    gcPro,
    [
      [0n, ".L1"],
      [1n, 0n, 7n],
      [1n, 1n, 0n],
      [31n, 1n, 7n],
      [140n, "e", 2n],
      [141n, 2n],
      [28n, 2n, 2n],
      [5n, "ne", ".Ls"],
      [4n, 3n, 7n],
      [7n, ".Lend"],
      [0n, ".Ls"],
      [1n, 3n, 0n],
      [7n, ".Lt"],
      [0n, ".Lt"],
      [9n, "rt_b_cons"],
      [0n, ".Lend"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const fxImpl2In = xaAppendFast(
    gcPro,
    [
      [0n, ".L1"],
      [1n, 6n, 7n],
      [4n, 11n, 3n],
      [37n, 6n, 11n],
      [1n, 1n, 6n],
      [31n, 1n, 7n],
      [140n, "e", 2n],
      [141n, 2n],
      [7n, ".L2"],
      [0n, ".L2"],
      [28n, 2n, 2n],
      [5n, "ne", ".Ls"],
      [4n, 8n, 7n],
      [7n, ".Lend"],
      [0n, ".Ls"],
      [1n, 8n, 6n],
      [7n, ".Lt"],
      [0n, ".Lt"],
      [3n, 5n, -24n, 8n],
      [9n, "rt_b_cons"],
      [0n, ".Lend"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const fxRawslotIn = [
    [0n, "xfn_p"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 4n],
    [20n, 7n],
    [20n, 7n],
    [20n, 7n],
    [20n, 7n],
    [12n, 4n, 16n],
    [0n, ".L1"],
    [1n, 0n, 7n],
    [4n, 11n, 3n],
    [37n, 0n, 11n],
    [13n, 0n, 7n],
    [5n, "e", ".Ls"],
    [3n, 5n, -56n, 6n],
    [9n, "rt_b_cons"],
    [7n, ".Lend"],
    [0n, ".Ls"],
    [3n, 5n, -56n, 0n],
    [7n, ".Lt"],
    [0n, ".Lt"],
    [4n, 2n, 8n],
    [2n, 1n, 5n, -56n],
    [3n, 5n, -40n, 1n],
    [9n, "rt_b_cons"],
    [0n, ".Lend"],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const fxGuardOk = (
    al_equal(xaBeX64StubHoist(fxGrootIn, null, null, -1000000000n), fxGrootIn) &&
    (
      al_equal(xaBeX64StubHoist(fxOrIn, null, null, -1000000000n), fxOrIn) &&
      (
        al_equal(xaBeX64StubHoist(fxAndIn, null, null, -1000000000n), fxAndIn) &&
        (
          al_equal(xaBeX64StubHoist(fxRldIn, null, null, -1000000000n), fxRldIn) &&
          (
            al_equal(xaBeX64StubHoist(fxImplIn, null, null, -1000000000n), fxImplIn) &&
            (
              al_equal(xaBeX64StubHoist(fxImpl2In, null, null, -1000000000n), fxImpl2In) &&
              al_equal(xaBeX64StubHoist(fxRawslotIn, null, null, -1000000000n), fxRawslotIn)
            )
          )
        )
      )
    )
  );
  const fxSeteGIn = xaAppendFast(
    gcPro,
    [
      [0n, ".L1"],
      [1n, 0n, 7n],
      [1n, 1n, 0n],
      [31n, 1n, 7n],
      [140n, "e", 2n],
      [141n, 2n],
      [28n, 2n, 2n],
      [5n, "g", ".Ls"],
      [4n, 3n, 7n],
      [7n, ".Lend"],
      [0n, ".Ls"],
      [1n, 3n, 0n],
      [7n, ".Lt"],
      [0n, ".Lt"],
      [9n, "rt_b_cons"],
      [0n, ".Lend"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const fxSeteLdIn = xaAppendFast(
    gcPro,
    [
      [0n, ".L1"],
      [1n, 0n, 7n],
      [1n, 1n, 0n],
      [31n, 1n, 7n],
      [140n, "e", 2n],
      [141n, 2n],
      [28n, 2n, 2n],
      [5n, "ne", ".Ls"],
      [4n, 3n, 7n],
      [7n, ".Lend"],
      [0n, ".Ls"],
      [2n, 3n, 5n, -24n],
      [7n, ".Lt"],
      [0n, ".Lt"],
      [9n, "rt_b_cons"],
      [0n, ".Lend"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const fxSeteCmovIn = xaAppendFast(
    gcPro,
    [
      [0n, ".L1"],
      [1n, 0n, 7n],
      [1n, 1n, 0n],
      [31n, 1n, 7n],
      [140n, "e", 2n],
      [141n, 2n],
      [7n, ".L2"],
      [0n, ".L2"],
      [76n, "ne", 2n, 6n],
      [28n, 2n, 2n],
      [5n, "ne", ".Ls"],
      [4n, 3n, 7n],
      [7n, ".Lend"],
      [0n, ".Ls"],
      [1n, 3n, 0n],
      [7n, ".Lt"],
      [0n, ".Lt"],
      [9n, "rt_b_cons"],
      [0n, ".Lend"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const fxSeteWkIn = xaAppendFast(
    gcPro,
    [
      [0n, ".L1"],
      [1n, 0n, 7n],
      [1n, 1n, 0n],
      [31n, 1n, 7n],
      [140n, "e", 2n],
      [141n, 2n],
      [7n, ".L2"],
      [0n, ".L2"],
      [2n, 0n, 5n, -24n],
      [28n, 2n, 2n],
      [5n, "ne", ".Ls"],
      [4n, 3n, 7n],
      [7n, ".Lend"],
      [0n, ".Ls"],
      [1n, 3n, 0n],
      [7n, ".Lt"],
      [0n, ".Lt"],
      [9n, "rt_b_cons"],
      [0n, ".Lend"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  );
  const fxSeteOk = (
    al_truthy(xaBeX64IrHasExactOpP(xaBeX64StubHoist(fxSeteGIn, null, null, -1000000000n), [5n, "g", ".Lt"]))
      ? (
        al_truthy(xaBeX64IrHasExactOpP(xaBeX64StubHoist(fxSeteLdIn, null, null, -1000000000n), [5n, "ne", ".Lt"]))
          ? (
            al_truthy(xaBeX64IrHasExactOpP(xaBeX64StubHoist(fxSeteCmovIn, null, null, -1000000000n), [5n, "ne", ".Lt"]))
              ? xaBeX64IrHasExactOpP(xaBeX64StubHoist(fxSeteWkIn, null, null, -1000000000n), [5n, "ne", ".Lt"])
              : null
          )
          : null
      )
      : null
  );
  const xtIn = [
    [0n, "xfn_xt"],
    [28n, 7n, 7n],
    [5n, "e", ".Ltail"],
    [4n, 0n, 7n],
    [21n],
    [0n, ".Ltail"],
    [7n, "rt_b_map_get"]
  ];
  const xtFr = [
    sym("x64-frame"),
    null,
    null,
    0n,
    0n,
    0n,
    0n,
    null,
    null,
    new Map(),
    -32n,
    -48n,
    -64n,
    -80n,
    96n,
    96n,
    new Map(),
    null,
    new Map(),
    null,
    0n,
    0n,
    new Map(),
    0n,
    0n,
    new Map()
  ];
  const xtOk = (
    al_equal(head(xaBeX64FixExtJcc(xtIn, xtFr, cmod0, null)), xtIn) &&
    al_bool((!(al_truthy(xaBeX64IrHasExactOpP(head(xaBeX64FixExtJcc(xtIn, xtFr, cmod0, true)), [5n, "e", ".Ltail"])))))
  );
  return [fxGuardOk, fxSeteOk, xtOk];
}

/**
 * Self-test the x86-64 >4 KiB frame-sized stack guard emission (plus <=4 KiB 3-inst fast guard preservation)
 * and strict guard-checker enforcement of minimum frame size and skip-target matching.
 */
export function xaBeX64GuardSelftest(cmod0: unknown): unknown {
  const pr = xaAirParseStr("(air-module x64_sg_mod (attrs privileged)\n                  (func bigf_alloca ((x i64)) -> (i64)\n                    (attrs (effects read write) (caps))\n                    (block entry ((x i64))\n                      (= (buf ptr) (l.alloca (i 8192)))\n                      (l.store (type i64) buf (i 0) x)\n                      (= (v i64) (l.load (type i64) buf (i 0)))\n                      (ret v)))\n                  (func smallf_alloca ((x i64)) -> (i64)\n                    (attrs (effects read write) (caps))\n                    (block entry ((x i64))\n                      (= (buf ptr) (l.alloca (i 64)))\n                      (l.store (type i64) buf (i 0) x)\n                      (= (v i64) (l.load (type i64) buf (i 0)))\n                      (ret v))))");
  const m = (al_truthy(head(pr)) ? tail(pr) : null);
  const fmap = mapPut(mapPut(new Map(), "bigf_alloca", ["xfn_bigf_alloca", "xclo_bigf_alloca", 1n]), "smallf_alloca", ["xfn_smallf_alloca", "xclo_smallf_alloca", 1n]);
  const cr = ((m === null) ? xaAirErr("parse") : xaBeX64CompileModOpts(m, fmap, cmod0, null, true));
  const irs = (al_truthy(xaAirErrP(cr)) ? null : nth(0n, tail(cr)));
  const bigIr = (pairp(irs) ? nth(0n, irs) : null);
  const smlIr = ((pairp(irs) && pairp(tail(irs))) ? nth(1n, irs) : null);
  const badFast = xaBeX64CheckIrFull(
    [[0n, "xfn_bf"], [70n, 11n, 504n], [22n, 4n, 11n], [5n, "be", "rt_sb_stack_err"], [21n]],
    null,
    0n,
    null,
    8208n
  );
  const badSmall = xaBeX64CheckIrFull(
    [
      [0n, "xfn_bs"],
      [70n, 11n, 504n],
      [28n, 11n, 11n],
      [5n, "e", ".Lsg_0"],
      [11n, 11n, 4112n],
      [5n, "b", "rt_sb_stack_err"],
      [22n, 4n, 11n],
      [5n, "be", "rt_sb_stack_err"],
      [0n, ".Lsg_0"],
      [21n]
    ],
    null,
    0n,
    null,
    8208n
  );
  const badSkip = xaBeX64CheckIrFull(
    [
      [0n, "xfn_bk"],
      [70n, 11n, 504n],
      [28n, 11n, 11n],
      [5n, "e", ".Lwrong"],
      [11n, 11n, 8208n],
      [5n, "b", "rt_sb_stack_err"],
      [22n, 4n, 11n],
      [5n, "be", "rt_sb_stack_err"],
      [0n, ".Lsg_0"],
      [21n]
    ],
    null,
    0n,
    null,
    8208n
  );
  const okBig = xaBeX64CheckIrFull(
    [
      [0n, "xfn_ok"],
      [70n, 11n, 504n],
      [28n, 11n, 11n],
      [5n, "e", ".Lsg_0"],
      [11n, 11n, 8208n],
      [5n, "b", "rt_sb_stack_err"],
      [22n, 4n, 11n],
      [5n, "be", "rt_sb_stack_err"],
      [0n, ".Lsg_0"],
      [21n]
    ],
    null,
    0n,
    null,
    8208n
  );
  const okAl16 = xaBeX64CheckIrFull([[51n], [0n, "rt_al16"], [21n]], null, 0n, true, 0n);
  const okAl32 = xaBeX64CheckIrFull([[191n], [0n, "rt_al32"], [21n]], null, 0n, true, 0n);
  const badAl = xaBeX64CheckIrFull([[51n], [21n]], null, 0n, true, 0n);
  const ok = (
    (!al_truthy(xaAirErrP(cr)))
      ? (
        pairp(bigIr)
          ? (
            al_truthy(xaBeX64ChkGuardAtP(tail(bigIr), 8208n))
              ? (
                al_truthy(xaBeX64IrHasExactOpP(bigIr, [28n, 11n, 11n]))
                  ? (
                    al_truthy(xaBeX64IrHasExactOpP(bigIr, [5n, "b", "rt_sb_stack_err"]))
                      ? (
                        pairp(smlIr)
                          ? (
                            al_truthy(xaBeX64ChkGuardAtP(tail(smlIr), 0n))
                              ? (
                                (!(al_truthy(xaBeX64IrHasExactOpP(smlIr, [28n, 11n, 11n]))))
                                  ? (
                                    (!(al_truthy(xaBeX64IrHasExactOpP(smlIr, [5n, "b", "rt_sb_stack_err"]))))
                                      ? (
                                        (head(badFast) === null)
                                          ? (
                                            (head(badSmall) === null)
                                              ? (
                                                (head(badSkip) === null)
                                                  ? (
                                                    al_truthy(head(okBig))
                                                      ? (
                                                        al_truthy(head(okAl16))
                                                          ? (al_truthy(head(okAl32)) ? al_bool((head(badAl) === null)) : null)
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
  if (al_truthy(ok)) {
    return true;
  } else {
    return [
      sym("cr"),
      al_bool((!al_truthy(xaAirErrP(cr)))),
      sym("big"),
      (pairp(bigIr) ? xaBeX64ChkGuardAtP(tail(bigIr), 8208n) : null),
      sym("sml"),
      (pairp(smlIr) ? xaBeX64ChkGuardAtP(tail(smlIr), 0n) : null),
      sym("bf"),
      head(badFast),
      sym("bs"),
      head(badSmall),
      sym("bk"),
      head(badSkip),
      sym("ok"),
      head(okBig)
    ];
  }
}

/** Count post-prologue nil-scrub stores `(142 5 off 7)` (`off < -8`) appearing after the first local label. */
// local
function xaBeX64CountBodyNilScrubs(xs: unknown, seenLbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const sl = (al_truthy(seenLbl) ? seenLbl : ((op === 0n) ? xaBeX64PeepLocalLblP(nth(1n, ins)) : null));
    const hit = (
      al_truthy(sl)
        ? (
          al_bool((op === 142n)) &&
          (
            al_bool((nth(1n, ins) === 5n)) &&
            (al_bool((nth(2n, ins) < -8n)) && al_equal(nth(3n, ins), 7n))
          )
        )
        : null
    );
    return xaBeX64CountBodyNilScrubs(tail(xs), sl, (al_truthy(hit) ? al_wrap((acc + 1n)) : acc));
  }
}

/**
 * Verify loop-header dead GC-slot scrubbing declines fast RA (no backward liveness) and safepoint-free loops,
 * while still scrubbing dead assigned GC slots on allocating loops. Raises on failure.
 */
export function xaBeX64BackedgeScrubSelftest(): unknown {
  const src = "(air-module bs_scrub\n              (func f_pure_lp ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (= (a val) (call.rt (sym rt_b_cons) x x))\n                  (= (b val) (call.rt (sym rt_b_cons) a x))\n                  (= (c val) (call.rt (sym rt_b_cons) b a))\n                  (= (d val) (call.rt (sym rt_b_cons) c b))\n                  (= (e val) (call.rt (sym rt_b_cons) d c))\n                  (= (f1 val) (call.rt (sym rt_b_cons) e a))\n                  (= (f2 val) (call.rt (sym rt_b_cons) f1 b))\n                  (= (f3 val) (call.rt (sym rt_b_cons) f2 c))\n                  (= (f4 val) (call.rt (sym rt_b_cons) f3 d))\n                  (jump (lh (i 0) (i 0))))\n                (block lh ((i i64) (acc i64)) (attrs loop-header)\n                  (= (c0 b1) (l.ge i n))\n                  (br c0 exit body))\n                (block body ()\n                  (= (ni i64) (l.add i (i 1)))\n                  (= (na i64) (l.xor acc ni))\n                  (jump (lh ni na)))\n                (block exit ()\n                  (= (r val) (call.rt (sym rt_b_cons) x x))\n                  (ret r)))\n              (func f_fast_edge ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (= (k val) (call.rt (sym rt_b_cons) x x))\n                  (jump (lh (i 0) x)))\n                (block lh ((i i64) (acc val)) (attrs loop-header)\n                  (= (c b1) (l.ge i n))\n                  (br c exit body))\n                (block body ()\n                  (= (u val) (call.rt (sym rt_b_cons) acc acc))\n                  (= (ni i64) (l.add i (i 1)))\n                  (= (eq2 b1) (l.eq i (i 2)))\n                  (br eq2 (lh ni k) (lh ni u)))\n                (block exit ()\n                  (ret acc)))\n              (func f_alloc_lp ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (jump (lh (i 0) x)))\n                (block lh ((i i64) (acc val)) (attrs loop-header)\n                  (= (c b1) (l.ge i n))\n                  (br c exit body))\n                (block body ()\n                  (= (t1 val) (call.rt (sym rt_b_cons) acc acc))\n                  (= (t2 val) (call.rt (sym rt_b_cons) t1 acc))\n                  (= (t3 val) (call.rt (sym rt_b_cons) t2 acc))\n                  (= (t4 val) (call.rt (sym rt_b_cons) t3 acc))\n                  (= (t5 val) (call.rt (sym rt_b_cons) t4 acc))\n                  (= (t6 val) (call.rt (sym rt_b_cons) t5 t1))\n                  (= (t7 val) (call.rt (sym rt_b_cons) t6 t2))\n                  (= (t8 val) (call.rt (sym rt_b_cons) t7 t3))\n                  (= (t9 val) (call.rt (sym rt_b_cons) t8 t4))\n                  (= (ni i64) (l.add i (i 1)))\n                  (jump (lh ni t9)))\n                (block exit ()\n                  (ret acc))))";
  const pr = xaAirParseStr(src);
  const rFull = (
    al_truthy(head(pr))
      ? xaBeX64CompileMod(tail(pr), new Map(), xaCmodNew(), null)
      : xaAirErr("bs parse")
  );
  const rFast = (
    al_truthy(head(pr))
      ? xaBeX64CompileMod(tail(pr), new Map(), xaCmodNew(), true)
      : xaAirErr("bs parse")
  );
  const irsFull = (al_truthy(xaAirErrP(rFull)) ? null : nth(0n, tail(rFull)));
  const irsFast = (al_truthy(xaAirErrP(rFast)) ? null : nth(0n, tail(rFast)));
  if ((pairp(irsFull) &&
    pairp(irsFast) &&
    (xaBeX64CountBodyNilScrubs(nth(0n, irsFull), null, 0n) === 0n) &&
    (xaBeX64CountBodyNilScrubs(nth(1n, irsFast), null, 0n) === 0n) &&
    (xaBeX64CountBodyNilScrubs(nth(2n, irsFull), null, 0n) > 0n))) {
    return true;
  } else {
    throw new Error(("x64 selftest: backedge scrub: " + al_str([
  (al_truthy(xaAirErrP(rFull)) ? rFull : sym("ok")),
  (al_truthy(xaAirErrP(rFast)) ? rFast : sym("ok")),
  (pairp(irsFull) ? xaBeX64CountBodyNilScrubs(nth(0n, irsFull), null, 0n) : -1n),
  (pairp(irsFast) ? xaBeX64CountBodyNilScrubs(nth(1n, irsFast), null, 0n) : -1n),
  (pairp(irsFull) ? xaBeX64CountBodyNilScrubs(nth(2n, irsFull), null, 0n) : -1n)
])));
  }
}

/**
 * Comprehensive built-in self-test covering runtime ABIs, full/fast RA codegen, SIMD/FP/atomics,
 * arenas/catches, privileged ops, SIB addressing, branch fusion, jump tables, and frameless retry.
 * Main entry point of x86-64 backend selftest: parses an AIR-L test module and cascades check batches.
 */
export function xaBeX64Selftest(): unknown {
  const _jtblMaskCheck = xaBeX64JtblMaskSelftest();
  const _bsScrubCheck = xaBeX64BackedgeScrubSelftest();
  const _peepSextCheck = xaBeX64PeepSextSelftest();
  const _peepCtzCheck = xaBeX64PeepCtzSelftest();
  const _rotateCheck = xaBeX64RotateSelftest();
  const _mmioCheck = xaBeX64MmioSelftest();
  const _crfDemoteCheck = xaBeX64CrfDemoteSelftest();
  const _nhrHardenCheck = xaBeX64NhrHardenSelftest();
  const _dssNhrCheck = xaBeX64DssNhrSelftest();
  const _vsibCheck = xaBeX64VsibSelftest();
  const _rawMvPeepCheck = xaBeX64RawMvPeepSelftest();
  const _noopTmpsaveCheck = xaBeX64NoopTmpsaveSelftest();
  const _wordAbiCheck = xaWordAbiSelftest();
  const abiVec = xaBeX64RtAbi("rt_b_vec");
  const abiCons = xaBeX64RtAbi("rt_b_cons");
  const abiFxadd = xaBeX64RtAbi("rt_b_fx_add");
  const abiVsum = xaBeX64RtAbi("rt_b_i64_vec_sum");
  const abiAuw = xaBeX64RtAbi("rt_arena_unwind_to");
  const abiSelf = xaBeX64RtAbi("rt_b_self");
  const abiUnk = xaBeX64RtAbi("rt_b_custom_unknown");
  const abiSchk = xaBeX64RtAbi("rt_slice_chk");
  const abiSrstr = xaBeX64RtAbi("rt_str_range_to_str");
  const abiSrsym = xaBeX64RtAbi("rt_str_range_to_sym");
  const abiMgsr = xaBeX64RtAbi("rt_map_get_str_range");
  const abiSreq = xaBeX64RtAbi("rt_str_range_eq");
  const abiNump = xaBeX64RtAbi("rt_b_numberp");
  const abiV2i = xaBeX64RtAbi("rt_val_to_i64");
  const abiI2v = xaBeX64RtAbi("rt_i64_to_val");
  const abiFbox = xaBeX64RtAbi("rt_f64_box_slow");
  const abiRst = xaBeX64RtAbi("rt_b_recv_stash_take");
  const abiRsp = xaBeX64RtAbi("rt_b_recv_stash_put");
  const abiRdl = xaBeX64RtAbi("rt_b_recv_deadline");
  const abiRmb = xaBeX64RtAbi("rt_b_recv_mbox_raw");
  const abiPar = xaBeX64RtAbi("rt_b_par_run");
  const abiFut = xaBeX64RtAbi("rt_b_future");
  const abiFrc = xaBeX64RtAbi("rt_b_force");
  const abiSpw = xaBeX64RtAbi("rt_b_spawn");
  const abiSnd = xaBeX64RtAbi("rt_b_send");
  const abiRcv = xaBeX64RtAbi("rt_b_recv");
  const abiRtm = xaBeX64RtAbi("rt_b_recv_timeout");
  const abiMon = xaBeX64RtAbi("rt_b_monitor");
  const abiPmp = xaBeX64RtAbi("rt_b_pmap");
  const abiPmv = xaBeX64RtAbi("rt_b_pmap_vec");
  const abiPfd = xaBeX64RtAbi("rt_b_pfold");
  const abiHmc = xaBeX64RtAbi("rt_b_hmac_sha256");
  const hijackFm = mapPut(mapPut(new Map(), "__xa_b_bogus", ["xfn_evil2", "xclo_evil2", 1n]), "__xa_b_car", ["xfn_evil", "xclo_evil", 1n]);
  return xaBeX64SelftestC2([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm
  ]);
}

/** Continuation #1 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC2(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = (
    al_equal(nth(2n, abiVec), true) &&
    (
      al_eq(nth(5n, abiVec), sym("variadic")) &&
      (
        al_equal(nth(3n, abiVec), true) &&
        (
          al_bool((nth(2n, abiCons) === null)) &&
          (
            al_eq(nth(5n, abiCons), sym("fixed")) &&
            (
              al_equal(nth(1n, abiCons), 2n) &&
              (
                al_bool((nth(2n, abiFxadd) === null)) &&
                (
                  al_bool((nth(3n, abiFxadd) === null)) &&
                  (
                    al_equal(nth(3n, abiVsum), true) &&
                    (
                      al_equal(nth(3n, abiSelf), true) &&
                      (
                        al_bool((nth(3n, abiAuw) === null)) &&
                        (
                          al_bool((nth(2n, abiUnk) === null)) &&
                          (
                            al_equal(nth(3n, abiUnk), true) &&
                            (
                              al_bool((xaListLen(nth(4n, abiUnk)) === 25n)) &&
                              (
                                al_equal(nth(1n, abiSchk), 3n) &&
                                (
                                  al_bool((nth(2n, abiSchk) === null)) &&
                                  (
                                    al_bool((nth(3n, abiSchk) === null)) &&
                                    (
                                      al_equal(nth(1n, abiSrstr), 3n) &&
                                      (
                                        al_bool((nth(2n, abiSrstr) === null)) &&
                                        (
                                          al_equal(nth(3n, abiSrstr), true) &&
                                          (
                                            al_equal(nth(1n, abiSrsym), 3n) &&
                                            (
                                              al_bool((nth(2n, abiSrsym) === null)) &&
                                              (
                                                al_equal(nth(3n, abiSrsym), true) &&
                                                (
                                                  al_equal(nth(1n, abiMgsr), 4n) &&
                                                  (
                                                    al_bool((nth(2n, abiMgsr) === null)) &&
                                                    (
                                                      al_bool((nth(3n, abiMgsr) === null)) &&
                                                      (
                                                        al_equal(nth(1n, abiSreq), 4n) &&
                                                        (
                                                          al_bool((nth(2n, abiSreq) === null)) &&
                                                          (
                                                            al_bool((nth(3n, abiSreq) === null)) &&
                                                            (
                                                              al_equal(nth(1n, abiNump), 1n) &&
                                                              (
                                                                al_bool((nth(2n, abiNump) === null)) &&
                                                                (
                                                                  al_bool((nth(3n, abiNump) === null)) &&
                                                                  (
                                                                    al_equal(nth(1n, abiV2i), 1n) &&
                                                                    (
                                                                      al_bool((nth(2n, abiV2i) === null)) &&
                                                                      (
                                                                        al_bool((nth(3n, abiV2i) === null)) &&
                                                                        (
                                                                          al_equal(nth(1n, abiI2v), 1n) &&
                                                                          (
                                                                            al_bool((nth(2n, abiI2v) === null)) &&
                                                                            (
                                                                              al_equal(nth(3n, abiI2v), true) &&
                                                                              (
                                                                                al_equal(nth(1n, abiFbox), 1n) &&
                                                                                (
                                                                                  al_bool((nth(2n, abiFbox) === null)) &&
                                                                                  (
                                                                                    al_equal(nth(3n, abiFbox), true) &&
                                                                                    (
                                                                                      al_equal(nth(1n, abiRst), 0n) &&
                                                                                      (
                                                                                        al_bool((nth(2n, abiRst) === null)) &&
                                                                                        (
                                                                                          al_bool((nth(3n, abiRst) === null)) &&
                                                                                          (
                                                                                            al_equal(nth(1n, abiRsp), 1n) &&
                                                                                            (
                                                                                              al_bool((nth(2n, abiRsp) === null)) &&
                                                                                              (
                                                                                                al_bool((nth(3n, abiRsp) === null)) &&
                                                                                                (
                                                                                                  al_equal(nth(1n, abiRdl), 1n) &&
                                                                                                  (
                                                                                                    al_bool((nth(2n, abiRdl) === null)) &&
                                                                                                    (
                                                                                                      al_bool((nth(3n, abiRdl) === null)) &&
                                                                                                      (
                                                                                                        al_equal(nth(1n, abiRmb), 1n) &&
                                                                                                        (
                                                                                                          al_bool((nth(2n, abiRmb) === null)) &&
                                                                                                          (
                                                                                                            al_equal(nth(3n, abiRmb), true) &&
                                                                                                            (
                                                                                                              al_equal(nth(1n, abiPar), 1n) &&
                                                                                                              (
                                                                                                                al_bool((nth(2n, abiPar) === null)) &&
                                                                                                                (
                                                                                                                  al_equal(nth(3n, abiPar), true) &&
                                                                                                                  (
                                                                                                                    al_equal(nth(1n, abiFut), 1n) &&
                                                                                                                    (
                                                                                                                      al_bool((nth(2n, abiFut) === null)) &&
                                                                                                                      (
                                                                                                                        al_equal(nth(3n, abiFut), true) &&
                                                                                                                        (
                                                                                                                          al_equal(nth(1n, abiFrc), 1n) &&
                                                                                                                          (
                                                                                                                            al_bool((nth(2n, abiFrc) === null)) &&
                                                                                                                            (
                                                                                                                              al_equal(nth(3n, abiFrc), true) &&
                                                                                                                              (
                                                                                                                                al_equal(nth(1n, abiSpw), 2n) &&
                                                                                                                                (
                                                                                                                                  al_bool((nth(2n, abiSpw) === null)) &&
                                                                                                                                  (
                                                                                                                                    al_equal(nth(3n, abiSpw), true) &&
                                                                                                                                    (
                                                                                                                                      al_equal(nth(1n, abiSnd), 2n) &&
                                                                                                                                      (
                                                                                                                                        al_bool((nth(2n, abiSnd) === null)) &&
                                                                                                                                        (
                                                                                                                                          al_equal(nth(3n, abiSnd), true) &&
                                                                                                                                          (
                                                                                                                                            al_equal(nth(1n, abiRcv), 0n) &&
                                                                                                                                            (
                                                                                                                                              al_bool((nth(2n, abiRcv) === null)) &&
                                                                                                                                              (
                                                                                                                                                al_equal(nth(3n, abiRcv), true) &&
                                                                                                                                                (
                                                                                                                                                  al_equal(nth(1n, abiRtm), 1n) &&
                                                                                                                                                  (
                                                                                                                                                    al_bool((nth(2n, abiRtm) === null)) &&
                                                                                                                                                    (
                                                                                                                                                      al_equal(nth(3n, abiRtm), true) &&
                                                                                                                                                      (
                                                                                                                                                        al_equal(nth(1n, abiMon), 1n) &&
                                                                                                                                                        (
                                                                                                                                                          al_bool((nth(2n, abiMon) === null)) &&
                                                                                                                                                          (
                                                                                                                                                            al_equal(nth(3n, abiMon), true) &&
                                                                                                                                                            (
                                                                                                                                                              al_equal(nth(1n, abiPmp), 2n) &&
                                                                                                                                                              (
                                                                                                                                                                al_bool((nth(2n, abiPmp) === null)) &&
                                                                                                                                                                (
                                                                                                                                                                  al_equal(nth(3n, abiPmp), true) &&
                                                                                                                                                                  (
                                                                                                                                                                    al_equal(nth(1n, abiPmv), 2n) &&
                                                                                                                                                                    (
                                                                                                                                                                      al_bool((nth(2n, abiPmv) === null)) &&
                                                                                                                                                                      (
                                                                                                                                                                        al_equal(nth(3n, abiPmv), true) &&
                                                                                                                                                                        (
                                                                                                                                                                          al_equal(nth(1n, abiPfd), 4n) &&
                                                                                                                                                                          (
                                                                                                                                                                            al_bool((nth(2n, abiPfd) === null)) &&
                                                                                                                                                                            (
                                                                                                                                                                              al_equal(nth(3n, abiPfd), true) &&
                                                                                                                                                                              (
                                                                                                                                                                                al_equal(nth(1n, abiHmc), 2n) &&
                                                                                                                                                                                (
                                                                                                                                                                                  al_bool((nth(2n, abiHmc) === null)) &&
                                                                                                                                                                                  (
                                                                                                                                                                                    al_equal(nth(3n, abiHmc), true) &&
                                                                                                                                                                                    (
                                                                                                                                                                                      al_equal(xaBeX64CloLbl("__xa_b_car", hijackFm), "rt_clo_car") &&
                                                                                                                                                                                      al_bool((xaBeX64CloLbl("__xa_b_bogus", hijackFm) === null))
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
  const airSrc = xaBeX64SelftestAirSrc();
  const pr = xaAirParseStr(airSrc);
  const parsedOk = head(pr);
  const modIr = (al_truthy(parsedOk) ? tail(pr) : null);
  const fnLblMap = (() => {
    const m = new Map();
    const m_2 = mapPut(m, "helper", ["xfn_helper", "xclo_helper", 7n]);
    const m_3 = mapPut(m_2, "arith_ops", ["xfn_arith_ops", "xclo_arith_ops", 4n]);
    const m_4 = mapPut(m_3, "fp10_mix", ["xfn_fp10_mix", "xclo_fp10_mix", 11n]);
    const m_5 = mapPut(m_4, "simd_mem", ["xfn_simd_mem", "xclo_simd_mem", 2n]);
    const m_6 = mapPut(m_5, "arena_catch_mv", ["xfn_arena_catch_mv", "xclo_arena_catch_mv", 2n]);
    const m_7 = mapPut(m_6, "tc_catch", ["xfn_tc_catch", "xclo_tc_catch", 3n]);
    const m_8 = mapPut(m_7, "tail_fp_target", ["xfn_tail_fp_target", "xclo_tail_fp_target", 2n]);
    const m_9 = mapPut(m_8, "tail_fp_swap", ["xfn_tail_fp_swap", "xclo_tail_fp_swap", 2n]);
    const m_10 = mapPut(m_9, "tail_leaf", ["xfn_tail_leaf", "xclo_tail_leaf", 2n]);
    const m_11 = mapPut(m_10, "self_gc", ["xfn_self_gc", "xclo_self_gc", 1n]);
    const m_12 = mapPut(m_11, "m3_features", ["xfn_m3_features", "xclo_m3_features", 4n]);
    return m_12;
  })();
  const cmod0 = xaCmodNew();
  const resFull = (
    al_truthy(parsedOk)
      ? xaBeX64CompileMod(modIr, fnLblMap, cmod0, null)
      : xaAirErr("parse failed")
  );
  const resFast = (
    al_truthy(parsedOk)
      ? xaBeX64CompileMod(modIr, fnLblMap, cmod0, true)
      : xaAirErr("parse failed")
  );
  const fullOk = (
    (!al_truthy(xaAirErrP(resFull)))
      ? xaBeX64CheckAllFnsIr(nth(0n, tail(resFull)), xaAirModFuncs(modIr))
      : null
  );
  const fastOk = (
    (!al_truthy(xaAirErrP(resFast)))
      ? xaBeX64CheckAllFnsIr(nth(0n, tail(resFast)), xaAirModFuncs(modIr))
      : null
  );
  const m3Ir = (al_truthy(fullOk) ? head(reverse(nth(0n, tail(resFull)))) : null);
  const arithIr = (al_truthy(fullOk) ? nth(1n, nth(0n, tail(resFull))) : null);
  const simdIr = (al_truthy(fullOk) ? nth(3n, nth(0n, tail(resFull))) : null);
  const leafIr = (al_truthy(fullOk) ? nth(8n, nth(0n, tail(resFull))) : null);
  const selfGcIr = (al_truthy(fullOk) ? nth(9n, nth(0n, tail(resFull))) : null);
  return xaBeX64SelftestC3([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr
  ]);
}

/** Continuation #2 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC3(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = (
    al_truthy(fullOk)
      ? (
        al_truthy(xaBeX64IrHasOpP(arithIr, 161n))
          ? (
            al_truthy(xaBeX64IrHasOpP(arithIr, 162n))
              ? (
                (!(al_truthy(xaBeX64IrHasOpP(arithIr, 105n))))
                  ? (
                    al_truthy(xaBeX64IrHasOpP(simdIr, 110n))
                      ? (
                        (!(al_truthy(xaBeX64IrHasOpP(simdIr, 105n))))
                          ? (
                            (!(al_truthy(xaBeX64IrHasOpP(leafIr, 76n))))
                              ? (
                                (!(al_truthy(xaBeX64IrHasOpP(leafIr, 28n))))
                                  ? (
                                    al_truthy(xaBeX64IrHasOpP(m3Ir, 44n))
                                      ? (
                                        al_truthy(xaBeX64IrHasOpP(m3Ir, 60n))
                                          ? (
                                            al_truthy(xaBeX64IrHasOpP(m3Ir, 68n))
                                              ? (
                                                al_truthy(xaBeX64IrHasLblRefP(m3Ir, "xpc_42_c"))
                                                  ? xaBeX64IrHasLblRefP(m3Ir, "xpc_42_t")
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
  const peepOk = (
    al_truthy(fullOk)
      ? (() => {
        const p0 = xaPeepholeForMod(head(nth(0n, tail(resFull))), nth(1n, tail(resFull)));
        return (pairp(p0) && al_equal(head(p0), [0n, "xfn_helper"]));
      })()
      : null
  );
  const vbSrc = "(air-module vb_mod\n              (func vb_test ((x val)) -> (val)\n                (attrs (effects) (caps))\n                (block entry ((x val))\n                  (= (w i64) (l.val.bits x))\n                  (= (y val) (l.fix.word w) (attr tag0 t))\n                  (ret y))))";
  const vbPr = xaAirParseStr(vbSrc);
  const vbRes = (
    al_truthy(head(vbPr))
      ? xaBeX64CompileFn(head(xaAirModFuncs(tail(vbPr))), fnLblMap, new Map(), cmod0, null)
      : xaAirErr("vb parse failed")
  );
  const vbOk = (
    (!al_truthy(xaAirErrP(vbRes)))
      ? (
        al_truthy(head(xaBeX64CheckIr(nth(0n, tail(vbRes)), null, 0n)))
          ? al_bool((!(al_truthy(xaBeX64IrHasOpP(nth(0n, tail(vbRes)), 31n)))))
          : null
      )
      : null
  );
  const csSrc = "(air-module cs_mod\n              (func cs_fn ((x val)) -> (val)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((x val))\n                  (= (me val) (h.const nil))\n                  (= (p val) (call.rt (sym rt_b_cons) me x))\n                  (= (r val) (call.rt (sym rt_b_cons) p me))\n                  (ret r))))";
  const csPr = xaAirParseStr(csSrc);
  const csFn0 = (al_truthy(head(csPr)) ? head(xaAirModFuncs(tail(csPr))) : null);
  const csBlk0 = ((csFn0 === null) ? null : xaAirVBlkAt(xaAirFnBlocks(csFn0), 0n));
  const csInsts = (
    (csBlk0 === null)
      ? null
      : xaAirListToVec(
        [
          xaAirMkInst([["me", "val"]], "l.clo.self", null, null, null, null),
          xaAirVInstAt(xaAirBlkInsts(csBlk0), 1n),
          xaAirVInstAt(xaAirBlkInsts(csBlk0), 2n)
        ]
      )
  );
  const csFn1 = (
    (csFn0 === null)
      ? null
      : xaAirMkFn(
        xaAirFnName(csFn0),
        xaAirFnParams(csFn0),
        xaAirFnRets(csFn0),
        xaAirFnEffects(csFn0),
        xaAirFnCaps(csFn0),
        xaAirListToVec(
          [
            xaAirMkBlk(
              0n,
              "entry",
              xaAirBlkParams(csBlk0),
              csInsts,
              xaAirBlkTerm(csBlk0),
              xaAirBlkAttrs(csBlk0)
            )
          ]
        ),
        xaAirFnValtbl(csFn0),
        xaAirFnValord(csFn0),
        xaAirFnBlkidx(csFn0),
        xaAirFnAttrs(csFn0)
      )
  );
  const csResFull = (
    (csFn1 === null)
      ? xaAirErr("cs parse")
      : xaBeX64CompileFn(csFn1, fnLblMap, new Map(), cmod0, null)
  );
  const csResFast = (
    (csFn1 === null)
      ? xaAirErr("cs parse")
      : xaBeX64CompileFn(csFn1, fnLblMap, new Map(), cmod0, true)
  );
  return xaBeX64SelftestC4([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast
  ]);
}

/** Continuation #3 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC4(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = (
    (!al_truthy(xaAirErrP(csResFull)))
      ? (
        (!al_truthy(xaAirErrP(csResFast)))
          ? (
            al_truthy(xaBeX64IrHasPushiP(nth(0n, tail(csResFull))))
              ? (
                al_truthy(xaBeX64IrHasPushiP(nth(0n, tail(csResFast))))
                  ? (
                    al_truthy(xaBeX64IrHasR10CopyP(nth(0n, tail(csResFull))))
                      ? xaBeX64IrHasR10CopyP(nth(0n, tail(csResFast)))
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
  const parCmod = makeXaCmod(
    xaCmodXcmcode(cmod0),
    xaCmodXcmcold(cmod0),
    xaCmodXcmid(cmod0),
    xaCmodXcmfuns(cmod0),
    xaCmodXcmfunord(cmod0),
    xaCmodXcmglobs(cmod0),
    xaCmodXcmglobord(cmod0),
    xaCmodXcmtops(cmod0),
    xaCmodXcmlams(cmod0),
    xaCmodXcmsyms(cmod0),
    xaCmodXcmsymord(cmod0),
    xaCmodXcmstrs(cmod0),
    xaCmodXcmstrord(cmod0),
    xaCmodXcmbigs(cmod0),
    xaCmodXcmbigord(cmod0),
    xaCmodXcmquos(cmod0),
    xaCmodXcmdata(cmod0),
    xaCmodXcminline(cmod0),
    xaCmodXcmlocals(cmod0),
    xaCmodXcmexports(cmod0),
    xaCmodXcmfixparams(cmod0),
    xaCmodXcmprof(cmod0),
    "_p2_",
    xaCmodXcmpure(cmod0),
    xaCmodXcmo2(cmod0),
    xaCmodXcmqlbls(cmod0),
    null
  );
  const parLblOk = al_equal(head(xaBeX64NewDataLbl("xjtbl_", [null, null, parCmod])), "_p2_xjtbl_1");
  const negChk = xaBeX64CheckIr([[0n, "xfn_bad"], [21n]], true, 2n);
  const negOk = al_bool((head(negChk) === null));
  const h2Src = "(air-module h2_mod\n              (func h2_fn ((x val)) -> (val)\n                (attrs (effects) (caps))\n                (block entry ((x val))\n                  (= (c val) (h.const 576460752303423488))\n                  (= (w i64) (l.val.bits c))\n                  (= (s i64) (l.shl (i 1) w))\n                  (= (r i64) (l.rotr32 (i 305419896) w))\n                  (= (sm i64) (l.add s r))\n                  (= (sh i64) (l.shl sm (i 3)))\n                  (= (out val) (l.fix.word sh) (attr tag0 t))\n                  (ret out))))";
  const h2Pr = xaAirParseStr(h2Src);
  const h2Opt = (al_truthy(head(h2Pr)) ? xaAirOptLFn(head(xaAirModFuncs(tail(h2Pr)))) : null);
  const h2Res = (
    (h2Opt === null)
      ? xaAirErr("h2 parse failed")
      : xaBeX64CompileFn(h2Opt, fnLblMap, new Map(), cmod0, null)
  );
  const h2Ok = ((!al_truthy(xaAirErrP(h2Res))) ? head(xaBeX64CheckIr(nth(0n, tail(h2Res)), null, 0n)) : null);
  const selfCountedOk = (al_truthy(fullOk) ? xaBeX64IrHasPushiP(selfGcIr) : null);
  const privSrc = "(air-module priv_mod\n              (attrs privileged)\n              (func rt_priv_test ((x i64)) -> (val)\n                (attrs (effects read hp) noguard (entry \"rt_alias_test\"))\n                (block entry ((x i64))\n                  (= (hp i64) (l.hp.get))\n                  (= (hl i64) (l.hl.get))\n                  (= (fp i64) (l.fp.get))\n                  (= (p0 ptr) (l.i64.to.ptr hp))\n                  (= (p1 ptr) (l.ptr.add p0 (i 16)))\n                  (= (p2 ptr) (l.ptr.add p1 x))\n                  (= (a0 i64) (l.ptr.to.i64 p2))\n                  (= (sa i64) (l.sym.addr (sym rt_val_t)))\n                  (= (sum0 i64) (l.add a0 hl))\n                  (= (sum1 i64) (l.add sum0 fp))\n                  (= (sum2 i64) (l.add sum1 sa))\n                  (l.hp.set hp)\n                  (l.hl.set hl)\n                  (= (out val) (l.val.from.i64 sum2))\n                  (ret out))))";
  const privPr = xaAirParseStr(privSrc);
  const privMod = (al_truthy(head(privPr)) ? tail(privPr) : null);
  const privNoprivErr = ((privMod === null) ? null : xaAirErrP(xaBeX64CompileMod(privMod, fnLblMap, cmod0, null)));
  const privResFull = (
    (privMod === null)
      ? xaAirErr("priv parse")
      : xaBeX64CompileModOpts(privMod, fnLblMap, cmod0, null, true)
  );
  return xaBeX64SelftestC5([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull
  ]);
}

/** Continuation #4 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC5(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = (
    (privMod === null)
      ? xaAirErr("priv parse")
      : xaBeX64CompileModOpts(privMod, fnLblMap, cmod0, true, true)
  );
  const privIrFull = (al_truthy(xaAirErrP(privResFull)) ? null : head(nth(0n, tail(privResFull))));
  const privIrFast = (al_truthy(xaAirErrP(privResFast)) ? null : head(nth(0n, tail(privResFast))));
  const privOk = (
    (!(privMod === null))
      ? (
        al_truthy(privNoprivErr)
          ? (
            (!al_truthy(xaAirErrP(privResFull)))
              ? (
                (!al_truthy(xaAirErrP(privResFast)))
                  ? (
                    al_truthy(xaBeX64IrHasLblDefP(privIrFull, "xfn_rt_priv_test"))
                      ? (
                        al_truthy(xaBeX64IrHasLblDefP(privIrFull, "rt_alias_test"))
                          ? (
                            al_truthy(xaBeX64IrHasLblDefP(privIrFast, "xfn_rt_priv_test"))
                              ? (
                                al_truthy(xaBeX64IrHasLblDefP(privIrFast, "rt_alias_test"))
                                  ? (
                                    (!(al_truthy(xaBeX64IrHasOpP(privIrFull, 70n))))
                                      ? (
                                        (!(al_truthy(xaBeX64IrHasOpP(privIrFast, 70n))))
                                          ? (
                                            al_truthy(xaBeX64IrHasLblRefP(privIrFull, "rt_val_t"))
                                              ? (
                                                al_truthy(xaBeX64IrHasLblRefP(privIrFast, "rt_val_t"))
                                                  ? (
                                                    al_truthy(al_or(
                                                      xaBeX64IrHasOpP(privIrFull, 11n),
                                                      () => al_or(xaBeX64IrHasOpP(privIrFull, 14n), () => xaBeX64IrHasOpP(privIrFull, 148n))
                                                    ))
                                                      ? (
                                                        al_truthy(al_or(
                                                          xaBeX64IrHasOpP(privIrFast, 11n),
                                                          () => al_or(xaBeX64IrHasOpP(privIrFast, 14n), () => xaBeX64IrHasOpP(privIrFast, 148n))
                                                        ))
                                                          ? (
                                                            al_truthy(al_or(xaBeX64IrHasOpP(privIrFull, 23n), () => xaBeX64IrHasOpP(privIrFull, 148n)))
                                                              ? (
                                                                al_truthy(al_or(xaBeX64IrHasOpP(privIrFast, 23n), () => xaBeX64IrHasOpP(privIrFast, 148n)))
                                                                  ? (
                                                                    al_truthy(xaBeX64IrHasMovRegP(privIrFull, 12n))
                                                                      ? (
                                                                        al_truthy(xaBeX64IrHasMovRegP(privIrFast, 12n))
                                                                          ? (
                                                                            al_truthy(xaBeX64IrHasMovRegP(privIrFull, 13n))
                                                                              ? (
                                                                                al_truthy(xaBeX64IrHasMovRegP(privIrFast, 13n))
                                                                                  ? (
                                                                                    al_truthy(xaBeX64IrHasSrcRegP(privIrFull, 5n))
                                                                                      ? (
                                                                                        al_truthy(xaBeX64IrHasSrcRegP(privIrFast, 5n))
                                                                                          ? (
                                                                                            al_truthy(head(xaBeX64CheckIrOpts(privIrFull, null, 0n, true)))
                                                                                              ? head(xaBeX64CheckIrOpts(privIrFast, null, 0n, true))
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
  const m4bSysOk = (
    al_equal(xaBeX64SysNum("fchmod"), 91n) &&
    (
      al_equal(xaBeX64SysNum("prctl"), 157n) &&
      (
        al_equal(xaBeX64SysNum("accept4"), 288n) &&
        (
          al_equal(xaBeX64SysNum("prlimit64"), 302n) &&
          (
            al_equal(xaBeX64SysNum("seccomp"), 317n) &&
            (al_equal(xaBeX64SysNum("statx"), 332n) && al_equal(xaBeX64SysNum("close_range"), 436n))
          )
        )
      )
    )
  );
  const m4bSrc = "(air-module m4b_x64_mod (attrs privileged)\n              (func m4b_alloca_only ((n i64)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((n i64))\n                  (= (buf0 ptr) (l.alloca (i 24)))\n                  (= (buf1 ptr) (l.alloca (i 16)))\n                  (l.store (type i64) buf0 (i 0) n)\n                  (l.store (type i64) buf1 (i 0) (i 7))\n                  (= (v0 i64) (l.load (type i64) buf0 (i 0)))\n                  (= (v1 i64) (l.load (type i64) buf1 (i 0)))\n                  (= (a0 i64) (l.ptr.to.i64 buf0))\n                  (= (a1 i64) (l.ptr.to.i64 buf1))\n                  (= (s0 i64) (l.add v0 v1))\n                  (= (s1 i64) (l.xor a0 a1))\n                  (= (out i64) (l.add s0 s1))\n                  (ret out)))\n              (func m4b_flush_only ((p i64) (n i64)) -> (i64)\n                (attrs (effects sync) (caps))\n                (block entry ((p i64) (n i64))\n                  (l.icache.flush p n)\n                  (ret n)))\n              (func m4b_sys ((p i64)) -> (i64)\n                (attrs (effects read write trap div sync) (caps io))\n                (block entry ((p i64))\n                  (= (buf ptr) (l.alloca (i 256)))\n                  (= (bi i64) (l.ptr.to.i64 buf))\n                  (= (s0 i64) (l.sys (sym prctl) (i 0) (i 0) (i 0) (i 0) (i 0)))\n                  (= (s1 i64) (l.sys (sym statx) (i -100) p (i 0) (i 0) bi))\n                  (= (s2 i64) (l.sys (sym seccomp) (i 0) (i 0) (i 0)))\n                  (= (r0 i64) (l.add s0 s1))\n                  (= (out i64) (l.add r0 s2))\n                  (ret out))))";
  return xaBeX64SelftestC6([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc
  ]);
}

/** Continuation #5 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC6(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = xaAirParseStr(m4bSrc);
  const m4bMod = (al_truthy(head(m4bPr)) ? tail(m4bPr) : null);
  const m4bRes = (
    (m4bMod === null)
      ? xaAirErr("m4b parse")
      : xaBeX64CompileModOpts(m4bMod, fnLblMap, cmod0, null, true)
  );
  const m4bIrs = (al_truthy(xaAirErrP(m4bRes)) ? null : nth(0n, tail(m4bRes)));
  const m4bAlIr = ((m4bIrs === null) ? null : nth(0n, m4bIrs));
  const m4bFlIr = ((m4bIrs === null) ? null : nth(1n, m4bIrs));
  const m4bSyIr = ((m4bIrs === null) ? null : nth(2n, m4bIrs));
  const m4bOk = (
    al_truthy(m4bSysOk)
      ? (
        (!(m4bMod === null))
          ? (
            (!al_truthy(xaAirErrP(m4bRes)))
              ? (
                al_truthy(xaBeX64IrHasOpP(m4bAlIr, 18n))
                  ? (
                    al_truthy(xaBeX64IrHasOpP(m4bAlIr, 14n))
                      ? (
                        al_truthy(head(xaBeX64CheckIrOpts(m4bAlIr, null, 0n, true)))
                          ? (
                            (!(al_truthy(xaBeX64IrHasOpP(m4bFlIr, 18n))))
                              ? (
                                al_truthy(head(xaBeX64CheckIrOpts(m4bFlIr, null, 0n, true)))
                                  ? (
                                    al_truthy(xaBeX64IrHasOpP(m4bSyIr, 53n))
                                      ? head(xaBeX64CheckIrOpts(m4bSyIr, null, 0n, true))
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
  const shFr = [
    sym("x64-frame"),
    null,
    null,
    0n,
    0n,
    0n,
    0n,
    null,
    null,
    new Map(),
    -16n,
    -24n,
    -32n,
    -40n,
    48n,
    48n,
    new Map(),
    null,
    new Map(),
    null,
    0n,
    0n,
    new Map(),
    0n,
    0n,
    new Map()
  ];
  const shVm = mapPut(mapPut(new Map(), "b", 1n), "a", 0n);
  const shLm = mapPut(mapPut(new Map(), 1n, "rax"), 0n, "rcx");
  const shIr = reverse(
    nth(
      0n,
      xaBeX64EmitShift(
        57n,
        57n,
        "shl",
        "i64",
        cons(sym("gpr"), 0n),
        [sym("var"), "a"],
        [sym("var"), "b"],
        shLm,
        shVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const shOk = (
    al_truthy(xaBeX64IrHasExactOpP(shIr, [1n, 11n, 0n]))
      ? (
        al_truthy(xaBeX64IrHasExactOpP(shIr, [1n, 0n, 1n]))
          ? xaBeX64IrHasExactOpP(shIr, [1n, 1n, 11n])
          : null
      )
      : null
  );
  const limOk = (
    al_truthy(xaBeX64MvOffOkP(7n))
      ? (
        (!al_truthy(xaBeX64MvOffOkP(8n)))
          ? (
            al_truthy(xaBeX64FpRetCountOkP(8n))
              ? (
                (!al_truthy(xaBeX64FpRetCountOkP(9n)))
                  ? (
                    al_truthy(xaBeX64ExtraArgSlotOkP(1023n, sym("gpr")))
                      ? (
                        (!(al_truthy(xaBeX64ExtraArgSlotOkP(1024n, sym("gpr")))))
                          ? (
                            al_truthy(xaBeX64ExtraArgSlotOkP(1022n, sym("simd")))
                              ? al_bool((!(al_truthy(xaBeX64ExtraArgSlotOkP(1023n, sym("simd"))))))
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
  const sxVm = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(new Map(), "r12", 6n), "sp", 5n), "r13", 4n), "bp", 3n), "v", 2n), "i", 1n), "b", 0n);
  const sxLm = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(new Map(), 6n, "r12"), 5n, "rsp"), 4n, "r13"), 3n, "rbp"), 2n, "rdx"), 1n, "rcx"), 0n, "rax");
  const sxL64 = reverse(
    nth(
      0n,
      xaBeX64EmitLoadx(
        cons(sym("gpr"), 2n),
        [
          [sym("imm-type"), "i64"],
          [sym("var"), "b"],
          [sym("var"), "i"],
          [sym("imm-i"), 8n],
          [sym("imm-i"), 0n]
        ],
        "i64",
        sxLm,
        sxVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const sxL32 = reverse(
    nth(
      0n,
      xaBeX64EmitLoadx(
        cons(sym("gpr"), 2n),
        [
          [sym("imm-type"), "i32"],
          [sym("var"), "b"],
          [sym("var"), "i"],
          [sym("imm-i"), 4n],
          [sym("imm-i"), 0n]
        ],
        "i32",
        sxLm,
        sxVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const sxL8 = reverse(
    nth(
      0n,
      xaBeX64EmitLoadx(
        cons(sym("gpr"), 2n),
        [
          [sym("imm-type"), "i8"],
          [sym("var"), "b"],
          [sym("var"), "i"],
          [sym("imm-i"), 1n],
          [sym("imm-i"), 0n]
        ],
        "i8",
        sxLm,
        sxVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const sxS64 = reverse(
    nth(
      0n,
      xaBeX64EmitStorex(
        [
          [sym("imm-type"), "i64"],
          [sym("var"), "b"],
          [sym("var"), "i"],
          [sym("imm-i"), 8n],
          [sym("imm-i"), 0n],
          [sym("var"), "v"]
        ],
        new Map(),
        sxLm,
        sxVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const sxS32 = reverse(
    nth(
      0n,
      xaBeX64EmitStorex(
        [
          [sym("imm-type"), "i32"],
          [sym("var"), "b"],
          [sym("var"), "i"],
          [sym("imm-i"), 4n],
          [sym("imm-i"), 0n],
          [sym("var"), "v"]
        ],
        new Map(),
        sxLm,
        sxVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const sxS8 = reverse(
    nth(
      0n,
      xaBeX64EmitStorex(
        [
          [sym("imm-type"), "i8"],
          [sym("var"), "b"],
          [sym("var"), "i"],
          [sym("imm-i"), 1n],
          [sym("imm-i"), 0n],
          [sym("var"), "v"]
        ],
        new Map(),
        sxLm,
        sxVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const sxRbp = reverse(
    nth(
      0n,
      xaBeX64EmitLoadx(
        cons(sym("gpr"), 2n),
        [
          [sym("imm-type"), "i64"],
          [sym("var"), "bp"],
          [sym("var"), "i"],
          [sym("imm-i"), 8n],
          [sym("imm-i"), 0n]
        ],
        "i64",
        sxLm,
        sxVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const sxR13 = reverse(
    nth(
      0n,
      xaBeX64EmitLoadx(
        cons(sym("gpr"), 2n),
        [
          [sym("imm-type"), "i64"],
          [sym("var"), "r13"],
          [sym("var"), "i"],
          [sym("imm-i"), 8n],
          [sym("imm-i"), 0n]
        ],
        "i64",
        sxLm,
        sxVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const sxRsp = reverse(
    nth(
      0n,
      xaBeX64EmitLoadx(
        cons(sym("gpr"), 2n),
        [
          [sym("imm-type"), "i64"],
          [sym("var"), "b"],
          [sym("var"), "sp"],
          [sym("imm-i"), 8n],
          [sym("imm-i"), 0n]
        ],
        "i64",
        sxLm,
        sxVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const sxR12 = reverse(
    nth(
      0n,
      xaBeX64EmitLoadx(
        cons(sym("gpr"), 2n),
        [
          [sym("imm-type"), "i64"],
          [sym("var"), "b"],
          [sym("var"), "r12"],
          [sym("imm-i"), 8n],
          [sym("imm-i"), 0n]
        ],
        "i64",
        sxLm,
        sxVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const sxD16 = reverse(
    nth(
      0n,
      xaBeX64EmitLoadx(
        cons(sym("gpr"), 2n),
        [
          [sym("imm-type"), "i64"],
          [sym("var"), "b"],
          [sym("var"), "i"],
          [sym("imm-i"), 8n],
          [sym("imm-i"), 16n]
        ],
        "i64",
        sxLm,
        sxVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const sxSd16 = reverse(
    nth(
      0n,
      xaBeX64EmitStorex(
        [
          [sym("imm-type"), "i64"],
          [sym("var"), "b"],
          [sym("var"), "i"],
          [sym("imm-i"), 8n],
          [sym("imm-i"), 16n],
          [sym("var"), "v"]
        ],
        new Map(),
        sxLm,
        sxVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  return xaBeX64SelftestC7([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc,
    m4bPr,
    m4bMod,
    m4bRes,
    m4bIrs,
    m4bAlIr,
    m4bFlIr,
    m4bSyIr,
    m4bOk,
    shFr,
    shVm,
    shLm,
    shIr,
    shOk,
    limOk,
    sxVm,
    sxLm,
    sxL64,
    sxL32,
    sxL8,
    sxS64,
    sxS32,
    sxS8,
    sxRbp,
    sxR13,
    sxRsp,
    sxR12,
    sxD16,
    sxSd16
  ]);
}

/** Continuation #6 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC7(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = al_vec_ref(s, 86n);
  const m4bMod = al_vec_ref(s, 87n);
  const m4bRes = al_vec_ref(s, 88n);
  const m4bIrs = al_vec_ref(s, 89n);
  const m4bAlIr = al_vec_ref(s, 90n);
  const m4bFlIr = al_vec_ref(s, 91n);
  const m4bSyIr = al_vec_ref(s, 92n);
  const m4bOk = al_vec_ref(s, 93n);
  const shFr = al_vec_ref(s, 94n);
  const shVm = al_vec_ref(s, 95n);
  const shLm = al_vec_ref(s, 96n);
  const shIr = al_vec_ref(s, 97n);
  const shOk = al_vec_ref(s, 98n);
  const limOk = al_vec_ref(s, 99n);
  const sxVm = al_vec_ref(s, 100n);
  const sxLm = al_vec_ref(s, 101n);
  const sxL64 = al_vec_ref(s, 102n);
  const sxL32 = al_vec_ref(s, 103n);
  const sxL8 = al_vec_ref(s, 104n);
  const sxS64 = al_vec_ref(s, 105n);
  const sxS32 = al_vec_ref(s, 106n);
  const sxS8 = al_vec_ref(s, 107n);
  const sxRbp = al_vec_ref(s, 108n);
  const sxR13 = al_vec_ref(s, 109n);
  const sxRsp = al_vec_ref(s, 110n);
  const sxR12 = al_vec_ref(s, 111n);
  const sxD16 = al_vec_ref(s, 112n);
  const sxSd16 = al_vec_ref(s, 113n);
  const sxOk = (
    al_truthy(xaBeX64IrHasExactOpP(sxL64, [44n, 2n, 0n, 1n]))
      ? (
        (xaListLen(sxL64) === 1n)
          ? (
            al_truthy(xaBeX64IrHasExactOpP(sxL32, [120n, 2n, 0n, 1n]))
              ? (
                (xaBeX64IrCountOp(sxL32, 34n, 0n) === 0n)
                  ? (
                    (xaBeX64IrCountOp(sxL32, 36n, 0n) === 0n)
                      ? (
                        al_truthy(xaBeX64IrHasExactOpP(sxL8, [40n, 2n, 0n, 1n]))
                          ? (
                            al_truthy(xaBeX64IrHasExactOpP(sxS64, [45n, 0n, 1n, 2n]))
                              ? (
                                (xaListLen(sxS64) === 1n)
                                  ? (
                                    al_truthy(xaBeX64IrHasExactOpP(sxS32, [43n, 0n, 1n, 2n]))
                                      ? (
                                        (xaListLen(sxS32) === 1n)
                                          ? (
                                            al_truthy(xaBeX64IrHasExactOpP(sxS8, [41n, 0n, 1n, 2n]))
                                              ? (
                                                (xaListLen(sxS8) === 1n)
                                                  ? (
                                                    al_truthy(xaBeX64IrHasExactOpP(sxRbp, [44n, 2n, 5n, 1n]))
                                                      ? (
                                                        al_truthy(xaBeX64IrHasExactOpP(sxR13, [44n, 2n, 13n, 1n]))
                                                          ? (
                                                            (!(al_truthy(xaBeX64IrHasOpP(sxRsp, 44n))))
                                                              ? (
                                                                al_truthy(xaBeX64IrHasExactOpP(sxRsp, [148n, 11n, 0n, 11n, 3n, 0n]))
                                                                  ? (
                                                                    al_truthy(head(xaBeX64CheckIrOpts(cons([0n, "xfn_sx"], xaAppendFast(sxRsp, [[21n]])), null, 0n, true)))
                                                                      ? (
                                                                        al_truthy(xaBeX64IrHasExactOpP(sxR12, [44n, 2n, 0n, 12n]))
                                                                          ? (
                                                                            (xaListLen(sxR12) === 1n)
                                                                              ? (
                                                                                al_truthy(xaBeX64IrHasExactOpP(sxD16, [44n, 2n, 0n, 1n, 16n]))
                                                                                  ? (
                                                                                    al_truthy(xaBeX64IrHasExactOpP(sxSd16, [45n, 0n, 1n, 2n, 16n]))
                                                                                      ? (
                                                                                        al_truthy(head(xaBeX64CheckIrOpts(cons([0n, "xfn_sx"], xaAppendFast(sxRbp, [[21n]])), null, 0n, true)))
                                                                                          ? head(xaBeX64CheckIrOpts(cons([0n, "xfn_sx"], xaAppendFast(sxR13, [[21n]])), null, 0n, true))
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
  const r3NogcOk = (
    al_bool((nth(3n, xaBeX64RtAbi("rt_b_lt")) === null)) &&
    (
      al_bool((nth(3n, xaBeX64RtAbi("rt_b_gt")) === null)) &&
      (
        al_bool((nth(3n, xaBeX64RtAbi("rt_b_le")) === null)) &&
        (
          al_bool((nth(3n, xaBeX64RtAbi("rt_b_ge")) === null)) &&
          (
            al_bool((nth(3n, xaBeX64RtAbi("rt_b_num_eq")) === null)) &&
            (
              al_bool((nth(3n, xaBeX64RtAbi("rt_b_nth")) === null)) &&
              (
                al_bool((nth(3n, xaBeX64RtAbi("rt_f64_both")) === null)) &&
                (
                  al_bool((nth(3n, xaBeX64RtAbi("rt_big_cmp_abs")) === null)) &&
                  (
                    al_bool((nth(3n, xaBeX64RtAbi("rt_el_core")) === null)) &&
                    (
                      al_bool((nth(3n, xaBeX64RtAbi("rt_ryu_ent_mv")) === null)) &&
                      (
                        al_equal(nth(3n, xaBeX64RtAbi("rt_b_int")), true) &&
                        (
                          al_equal(nth(3n, xaBeX64RtAbi("rt_b_f64_to_int")), true) &&
                          (
                            al_equal(nth(3n, xaBeX64RtAbi("rt_b_string_to_number")), true) &&
                            (
                              al_equal(nth(3n, xaBeX64RtAbi("rt_b_string_ref")), true) &&
                              al_equal(nth(3n, xaBeX64RtAbi("rt_b_elt")), true)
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
  const r3Src = "(air-module r3_mod\n              (func r3_clz_leaf ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (z i64) (l.clz x))\n                  (ret z)))\n              (func r3_sel_leaf ((c b1) (a i64) (b i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((c b1) (a i64) (b i64))\n                  (= (s i64) (l.select c a b))\n                  (ret s)))\n              (func r3_load_leaf ((p ptr)) -> (i64)\n                (attrs (effects read) (caps))\n                (block entry ((p ptr))\n                  (= (v i64) (l.load (type i64) p (i 8)))\n                  (= (w i64) (l.shl v (i 2)))\n                  (ret w)))\n              (func r3_bswap_fallback ((x i64)) -> (i64)\n                (attrs (effects trap) (caps))\n                (block entry ((x i64))\n                  (= (y i64) (l.bswap x))\n                  (= (z i64) (call r3_clz_leaf y))\n                  (ret z)))\n              (func r3_mem_ops ((d ptr) (s ptr) (n i64)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((d ptr) (s ptr) (n i64))\n                  (l.memset d (i 65) n)\n                  (l.memcpy d s n)\n                  (ret n))))";
  const r3Pr = xaAirParseStr(r3Src);
  return xaBeX64SelftestC8([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc,
    m4bPr,
    m4bMod,
    m4bRes,
    m4bIrs,
    m4bAlIr,
    m4bFlIr,
    m4bSyIr,
    m4bOk,
    shFr,
    shVm,
    shLm,
    shIr,
    shOk,
    limOk,
    sxVm,
    sxLm,
    sxL64,
    sxL32,
    sxL8,
    sxS64,
    sxS32,
    sxS8,
    sxRbp,
    sxR13,
    sxRsp,
    sxR12,
    sxD16,
    sxSd16,
    sxOk,
    r3NogcOk,
    r3Src,
    r3Pr
  ]);
}

/** Continuation #7 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC8(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = al_vec_ref(s, 86n);
  const m4bMod = al_vec_ref(s, 87n);
  const m4bRes = al_vec_ref(s, 88n);
  const m4bIrs = al_vec_ref(s, 89n);
  const m4bAlIr = al_vec_ref(s, 90n);
  const m4bFlIr = al_vec_ref(s, 91n);
  const m4bSyIr = al_vec_ref(s, 92n);
  const m4bOk = al_vec_ref(s, 93n);
  const shFr = al_vec_ref(s, 94n);
  const shVm = al_vec_ref(s, 95n);
  const shLm = al_vec_ref(s, 96n);
  const shIr = al_vec_ref(s, 97n);
  const shOk = al_vec_ref(s, 98n);
  const limOk = al_vec_ref(s, 99n);
  const sxVm = al_vec_ref(s, 100n);
  const sxLm = al_vec_ref(s, 101n);
  const sxL64 = al_vec_ref(s, 102n);
  const sxL32 = al_vec_ref(s, 103n);
  const sxL8 = al_vec_ref(s, 104n);
  const sxS64 = al_vec_ref(s, 105n);
  const sxS32 = al_vec_ref(s, 106n);
  const sxS8 = al_vec_ref(s, 107n);
  const sxRbp = al_vec_ref(s, 108n);
  const sxR13 = al_vec_ref(s, 109n);
  const sxRsp = al_vec_ref(s, 110n);
  const sxR12 = al_vec_ref(s, 111n);
  const sxD16 = al_vec_ref(s, 112n);
  const sxSd16 = al_vec_ref(s, 113n);
  const sxOk = al_vec_ref(s, 114n);
  const r3NogcOk = al_vec_ref(s, 115n);
  const r3Src = al_vec_ref(s, 116n);
  const r3Pr = al_vec_ref(s, 117n);
  const r3Mod = (al_truthy(head(r3Pr)) ? tail(r3Pr) : null);
  const r3FnMap = (() => {
    const m = new Map();
    const m_2 = mapPut(m, "r3_clz_leaf", ["xfn_r3_clz", "xclo_r3_clz", 1n]);
    const m_3 = mapPut(m_2, "r3_sel_leaf", ["xfn_r3_sel", "xclo_r3_sel", 3n]);
    const m_4 = mapPut(m_3, "r3_load_leaf", ["xfn_r3_load", "xclo_r3_load", 1n]);
    const m_5 = mapPut(m_4, "r3_bswap_fallback", ["xfn_r3_bswap", "xclo_r3_bswap", 1n]);
    const m_6 = mapPut(m_5, "r3_mem_ops", ["xfn_r3_mem", "xclo_r3_mem", 3n]);
    return m_6;
  })();
  const r3Res = ((r3Mod === null) ? xaAirErr("r3 parse") : xaBeX64CompileMod(r3Mod, r3FnMap, cmod0, null));
  const r3Irs = (al_truthy(xaAirErrP(r3Res)) ? null : nth(0n, tail(r3Res)));
  const r3ClzIr = ((r3Irs === null) ? null : nth(0n, r3Irs));
  const r3SelIr = ((r3Irs === null) ? null : nth(1n, r3Irs));
  const r3LoadIr = ((r3Irs === null) ? null : nth(2n, r3Irs));
  const r3BswIr = ((r3Irs === null) ? null : nth(3n, r3Irs));
  const r3MemIr = ((r3Irs === null) ? null : nth(4n, r3Irs));
  const selVm = mapPut(mapPut(mapPut(new Map(), "f", 2n), "t", 1n), "c", 0n);
  const selLmC = mapPut(mapPut(mapPut(new Map(), 2n, "rdx"), 1n, "rcx"), 0n, "rax");
  const selCAlias = reverse(
    nth(
      0n,
      xaBeX64EmitSelect(
        cons(sym("gpr"), 0n),
        [sym("var"), "c"],
        [sym("var"), "t"],
        [sym("imm-i"), 9n],
        selLmC,
        selVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const selTAlias = reverse(
    nth(
      0n,
      xaBeX64EmitSelect(
        cons(sym("gpr"), 1n),
        [sym("var"), "c"],
        [sym("var"), "t"],
        [sym("imm-i"), 9n],
        selLmC,
        selVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const selFAlias = reverse(
    nth(
      0n,
      xaBeX64EmitSelect(
        cons(sym("gpr"), 2n),
        [sym("var"), "c"],
        [sym("imm-i"), 4n],
        [sym("var"), "f"],
        selLmC,
        selVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const selStrC = reverse(
    nth(
      0n,
      xaBeX64EmitSelect(
        cons(sym("gpr"), 0n),
        [sym("var"), "c"],
        [sym("imm-str"), "hi"],
        [sym("imm-nil")],
        selLmC,
        selVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const clzAlias = reverse(
    nth(
      0n,
      xaBeX64EmitClzClean(
        cons(sym("gpr"), 0n),
        [sym("var"), "c"],
        selLmC,
        selVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const r3Ok = (
    al_truthy(r3NogcOk)
      ? (
        (!(r3Mod === null))
          ? (
            (!al_truthy(xaAirErrP(r3Res)))
              ? (
                al_truthy(xaBeX64CheckAllFnsIr(r3Irs, xaAirModFuncs(r3Mod)))
                  ? (
                    al_truthy(xaBeX64IrHasOpP(r3ClzIr, 139n))
                      ? (
                        al_truthy(xaBeX64IrHasOpP(r3ClzIr, 33n))
                          ? (
                            (!(al_truthy(xaBeX64IrHasOpP(r3ClzIr, 18n))))
                              ? (
                                al_truthy(xaBeX64IrHasExactOpP(clzAlias, [1n, 11n, 0n]))
                                  ? (
                                    al_truthy(xaBeX64IrHasExactOpP(clzAlias, [4n, 0n, 127n]))
                                      ? (
                                        al_truthy(xaBeX64IrHasExactOpP(clzAlias, [139n, 11n, 11n]))
                                          ? (
                                            al_truthy(xaBeX64IrHasExactOpP(clzAlias, [76n, "ne", 0n, 11n]))
                                              ? (
                                                al_truthy(xaBeX64IrHasExactOpP(r3MemIr, [4n, 0n, 72340172838076673n]))
                                                  ? (
                                                    al_truthy(xaBeX64IrHasOpP(r3MemIr, 37n))
                                                      ? (
                                                        al_truthy(xaBeX64IrHasExactOpP(r3MemIr, [3n, 7n, 0n, 0n]))
                                                          ? (
                                                            al_truthy(xaBeX64IrHasOpP(r3MemIr, 39n))
                                                              ? (
                                                                al_truthy(xaBeX64IrHasOpP(r3MemIr, 55n))
                                                                  ? (
                                                                    al_truthy(xaBeX64IrHasOpP(r3MemIr, 54n))
                                                                      ? (
                                                                        al_truthy(xaBeX64IrHasOpP(r3SelIr, 76n))
                                                                          ? (
                                                                            (xaBeX64IrCountOp(r3SelIr, 5n, 0n) === 1n)
                                                                              ? (
                                                                                (!(al_truthy(xaBeX64IrHasOpP(r3SelIr, 7n))))
                                                                                  ? (
                                                                                    (!(al_truthy(xaBeX64IrHasOpP(r3SelIr, 18n))))
                                                                                      ? (
                                                                                        al_truthy(xaBeX64IrHasExactOpP(selCAlias, [28n, 0n, 0n]))
                                                                                          ? (
                                                                                            al_truthy(xaBeX64IrHasExactOpP(selCAlias, [76n, "ne", 0n, 1n]))
                                                                                              ? (
                                                                                                al_truthy(xaBeX64IrHasExactOpP(selTAlias, [76n, "e", 1n, 11n]))
                                                                                                  ? (
                                                                                                    al_truthy(xaBeX64IrHasExactOpP(selFAlias, [76n, "ne", 2n, 11n]))
                                                                                                      ? (
                                                                                                        al_truthy(xaBeX64IrHasOpP(selStrC, 5n))
                                                                                                          ? ((!(al_truthy(xaBeX64IrHasOpP(r3LoadIr, 18n)))) ? xaBeX64IrHasOpP(r3BswIr, 18n) : null)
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
              )
              : null
          )
          : null
      )
      : null
  );
  const r4eSrc = "(air-module r4e_mod\n              (func r4e_mcp_imm ((d ptr) (s ptr)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((d ptr) (s ptr))\n                  (l.memcpy d s (i 15))\n                  (ret (i 15))))\n              (func r4e_call_clo_fast ((c val) (a val)) -> (val)\n                (attrs (effects read write alloc move hp trap div sync) (caps dyn))\n                (block entry ((c val) (a val))\n                  (= (r val) (call.clo c c a))\n                  (ret r))))";
  return xaBeX64SelftestC9([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc,
    m4bPr,
    m4bMod,
    m4bRes,
    m4bIrs,
    m4bAlIr,
    m4bFlIr,
    m4bSyIr,
    m4bOk,
    shFr,
    shVm,
    shLm,
    shIr,
    shOk,
    limOk,
    sxVm,
    sxLm,
    sxL64,
    sxL32,
    sxL8,
    sxS64,
    sxS32,
    sxS8,
    sxRbp,
    sxR13,
    sxRsp,
    sxR12,
    sxD16,
    sxSd16,
    sxOk,
    r3NogcOk,
    r3Src,
    r3Pr,
    r3Mod,
    r3FnMap,
    r3Res,
    r3Irs,
    r3ClzIr,
    r3SelIr,
    r3LoadIr,
    r3BswIr,
    r3MemIr,
    selVm,
    selLmC,
    selCAlias,
    selTAlias,
    selFAlias,
    selStrC,
    clzAlias,
    r3Ok,
    r4eSrc
  ]);
}

/** Continuation #8 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC9(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = al_vec_ref(s, 86n);
  const m4bMod = al_vec_ref(s, 87n);
  const m4bRes = al_vec_ref(s, 88n);
  const m4bIrs = al_vec_ref(s, 89n);
  const m4bAlIr = al_vec_ref(s, 90n);
  const m4bFlIr = al_vec_ref(s, 91n);
  const m4bSyIr = al_vec_ref(s, 92n);
  const m4bOk = al_vec_ref(s, 93n);
  const shFr = al_vec_ref(s, 94n);
  const shVm = al_vec_ref(s, 95n);
  const shLm = al_vec_ref(s, 96n);
  const shIr = al_vec_ref(s, 97n);
  const shOk = al_vec_ref(s, 98n);
  const limOk = al_vec_ref(s, 99n);
  const sxVm = al_vec_ref(s, 100n);
  const sxLm = al_vec_ref(s, 101n);
  const sxL64 = al_vec_ref(s, 102n);
  const sxL32 = al_vec_ref(s, 103n);
  const sxL8 = al_vec_ref(s, 104n);
  const sxS64 = al_vec_ref(s, 105n);
  const sxS32 = al_vec_ref(s, 106n);
  const sxS8 = al_vec_ref(s, 107n);
  const sxRbp = al_vec_ref(s, 108n);
  const sxR13 = al_vec_ref(s, 109n);
  const sxRsp = al_vec_ref(s, 110n);
  const sxR12 = al_vec_ref(s, 111n);
  const sxD16 = al_vec_ref(s, 112n);
  const sxSd16 = al_vec_ref(s, 113n);
  const sxOk = al_vec_ref(s, 114n);
  const r3NogcOk = al_vec_ref(s, 115n);
  const r3Src = al_vec_ref(s, 116n);
  const r3Pr = al_vec_ref(s, 117n);
  const r3Mod = al_vec_ref(s, 118n);
  const r3FnMap = al_vec_ref(s, 119n);
  const r3Res = al_vec_ref(s, 120n);
  const r3Irs = al_vec_ref(s, 121n);
  const r3ClzIr = al_vec_ref(s, 122n);
  const r3SelIr = al_vec_ref(s, 123n);
  const r3LoadIr = al_vec_ref(s, 124n);
  const r3BswIr = al_vec_ref(s, 125n);
  const r3MemIr = al_vec_ref(s, 126n);
  const selVm = al_vec_ref(s, 127n);
  const selLmC = al_vec_ref(s, 128n);
  const selCAlias = al_vec_ref(s, 129n);
  const selTAlias = al_vec_ref(s, 130n);
  const selFAlias = al_vec_ref(s, 131n);
  const selStrC = al_vec_ref(s, 132n);
  const clzAlias = al_vec_ref(s, 133n);
  const r3Ok = al_vec_ref(s, 134n);
  const r4eSrc = al_vec_ref(s, 135n);
  const r4ePr = xaAirParseStr(r4eSrc);
  const r4eMod = (al_truthy(head(r4ePr)) ? tail(r4ePr) : null);
  const r4eRes = ((r4eMod === null) ? xaAirErr("r4e parse") : xaBeX64CompileMod(r4eMod, new Map(), cmod0, null));
  const r4eIrs = (al_truthy(xaAirErrP(r4eRes)) ? null : nth(0n, tail(r4eRes)));
  const r4eMcpIr = ((r4eIrs === null) ? null : nth(0n, r4eIrs));
  const r4eCloIr = ((r4eIrs === null) ? null : nth(1n, r4eIrs));
  const r4eOk = (
    (!(r4eMod === null))
      ? (
        (!al_truthy(xaAirErrP(r4eRes)))
          ? (
            al_truthy(xaBeX64CheckAllFnsIr(r4eIrs, xaAirModFuncs(r4eMod)))
              ? (
                (!(al_truthy(xaBeX64IrHasOpP(r4eMcpIr, 55n))))
                  ? (
                    (!(al_truthy(xaBeX64IrHasOpP(r4eMcpIr, 54n))))
                      ? (
                        al_truthy(xaBeX64IrHasExactOpP(r4eMcpIr, [2n, 11n, 6n, 0n]))
                          ? (
                            al_truthy(xaBeX64IrHasExactOpP(r4eMcpIr, [2n, 1n, 6n, 7n]))
                              ? (
                                al_truthy(xaBeX64IrHasExactOpP(r4eMcpIr, [3n, 7n, 0n, 11n]))
                                  ? (
                                    al_truthy(xaBeX64IrHasExactOpP(r4eMcpIr, [3n, 7n, 7n, 1n]))
                                      ? (
                                        al_truthy(xaBeX64IrHasCmpImmP(r3MemIr, 64n))
                                          ? (
                                            al_truthy(xaBeX64IrHasOpP(r3MemIr, 38n))
                                              ? (
                                                al_truthy(xaBeX64IrHasExactOpP(r4eCloIr, [59n, 11n]))
                                                  ? xaBeX64IrHasExactOpP(r4eCloIr, [9n, "rt_call_clo"])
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
  const abiF64str = xaBeX64RtAbi("rt_f64_to_str_raw");
  const r5Src = "(air-module r5_mod\n              (func r5_ops ((p ptr) (x i64) (y i64)) -> (i64)\n                (attrs (effects read write div) (caps))\n                (block entry ((p ptr) (x i64) (y i64))\n                  (l.store (type i64) p (i 8) (i 0))\n                  (= (w16 i16) (l.load (type i16) p (i 16)))\n                  (l.store (type i16) p (i 16) w16)\n                  (= (w32 i32) (l.trunc x))\n                  (= (w32e i64) (l.sext w32))\n                  (= (m5 i64) (l.mul x (i 5)))\n                  (= (a3 i64) (l.add y w32e))\n                  (= (negp b1) (l.lt x (i 0)))\n                  (= (neg64 i64) (l.zext negp))\n                  (= (s0 i64) (l.add m5 a3))\n                  (= (s1 i64) (l.add s0 neg64))\n                  (jump (loop_hdr s1)))\n                (block loop_hdr ((k i64)) (attrs loop-header)\n                  (= (k1 i64) (l.sub k (i 1)))\n                  (= (done b1) (l.eq k1 (i 0)))\n                  (br done (exit_b k1) (loop_hdr k1)))\n                (block exit_b ((res i64))\n                  (ret res)))\n              (func r5_f64_str ((f f64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((f f64))\n                  (= (s val) (call.rt (sym rt_f64_to_str_raw) f))\n                  (ret s)))\n              (func r5_cret ((a0 val) (a1 val)) -> (val)\n                (attrs (effects read write move hp trap noreturn) (caps))\n                (block entry ((a0 val) (a1 val))\n                  (h.catch-ret a0 a1))))";
  const r5Pr = xaAirParseStr(r5Src);
  const r5Mod = (al_truthy(head(r5Pr)) ? tail(r5Pr) : null);
  const r5Res = ((r5Mod === null) ? xaAirErr("r5 parse") : xaBeX64CompileMod(r5Mod, new Map(), cmod0, null));
  const r5Irs = (al_truthy(xaAirErrP(r5Res)) ? null : nth(0n, tail(r5Res)));
  const r5OpsIr = ((r5Irs === null) ? null : nth(0n, r5Irs));
  const r5F64Ir = ((r5Irs === null) ? null : nth(1n, r5Irs));
  const r5CrIr = ((r5Irs === null) ? null : nth(2n, r5Irs));
  const tcAuwIdx = xaBeX64IrIndexExact(r5CrIr, [9n, "rt_arena_unwind_to"], 0n);
  const tcMvcIdx = xaBeX64IrIndexExact(r5CrIr, [71n, 216n, 11n], 0n);
  const tcMvmIdx = xaBeX64IrIndexExact(r5CrIr, [71n, 224n, 10n], 0n);
  return xaBeX64SelftestC10([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc,
    m4bPr,
    m4bMod,
    m4bRes,
    m4bIrs,
    m4bAlIr,
    m4bFlIr,
    m4bSyIr,
    m4bOk,
    shFr,
    shVm,
    shLm,
    shIr,
    shOk,
    limOk,
    sxVm,
    sxLm,
    sxL64,
    sxL32,
    sxL8,
    sxS64,
    sxS32,
    sxS8,
    sxRbp,
    sxR13,
    sxRsp,
    sxR12,
    sxD16,
    sxSd16,
    sxOk,
    r3NogcOk,
    r3Src,
    r3Pr,
    r3Mod,
    r3FnMap,
    r3Res,
    r3Irs,
    r3ClzIr,
    r3SelIr,
    r3LoadIr,
    r3BswIr,
    r3MemIr,
    selVm,
    selLmC,
    selCAlias,
    selTAlias,
    selFAlias,
    selStrC,
    clzAlias,
    r3Ok,
    r4eSrc,
    r4ePr,
    r4eMod,
    r4eRes,
    r4eIrs,
    r4eMcpIr,
    r4eCloIr,
    r4eOk,
    abiF64str,
    r5Src,
    r5Pr,
    r5Mod,
    r5Res,
    r5Irs,
    r5OpsIr,
    r5F64Ir,
    r5CrIr,
    tcAuwIdx,
    tcMvcIdx,
    tcMvmIdx
  ]);
}

/** Continuation #9 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC10(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = al_vec_ref(s, 86n);
  const m4bMod = al_vec_ref(s, 87n);
  const m4bRes = al_vec_ref(s, 88n);
  const m4bIrs = al_vec_ref(s, 89n);
  const m4bAlIr = al_vec_ref(s, 90n);
  const m4bFlIr = al_vec_ref(s, 91n);
  const m4bSyIr = al_vec_ref(s, 92n);
  const m4bOk = al_vec_ref(s, 93n);
  const shFr = al_vec_ref(s, 94n);
  const shVm = al_vec_ref(s, 95n);
  const shLm = al_vec_ref(s, 96n);
  const shIr = al_vec_ref(s, 97n);
  const shOk = al_vec_ref(s, 98n);
  const limOk = al_vec_ref(s, 99n);
  const sxVm = al_vec_ref(s, 100n);
  const sxLm = al_vec_ref(s, 101n);
  const sxL64 = al_vec_ref(s, 102n);
  const sxL32 = al_vec_ref(s, 103n);
  const sxL8 = al_vec_ref(s, 104n);
  const sxS64 = al_vec_ref(s, 105n);
  const sxS32 = al_vec_ref(s, 106n);
  const sxS8 = al_vec_ref(s, 107n);
  const sxRbp = al_vec_ref(s, 108n);
  const sxR13 = al_vec_ref(s, 109n);
  const sxRsp = al_vec_ref(s, 110n);
  const sxR12 = al_vec_ref(s, 111n);
  const sxD16 = al_vec_ref(s, 112n);
  const sxSd16 = al_vec_ref(s, 113n);
  const sxOk = al_vec_ref(s, 114n);
  const r3NogcOk = al_vec_ref(s, 115n);
  const r3Src = al_vec_ref(s, 116n);
  const r3Pr = al_vec_ref(s, 117n);
  const r3Mod = al_vec_ref(s, 118n);
  const r3FnMap = al_vec_ref(s, 119n);
  const r3Res = al_vec_ref(s, 120n);
  const r3Irs = al_vec_ref(s, 121n);
  const r3ClzIr = al_vec_ref(s, 122n);
  const r3SelIr = al_vec_ref(s, 123n);
  const r3LoadIr = al_vec_ref(s, 124n);
  const r3BswIr = al_vec_ref(s, 125n);
  const r3MemIr = al_vec_ref(s, 126n);
  const selVm = al_vec_ref(s, 127n);
  const selLmC = al_vec_ref(s, 128n);
  const selCAlias = al_vec_ref(s, 129n);
  const selTAlias = al_vec_ref(s, 130n);
  const selFAlias = al_vec_ref(s, 131n);
  const selStrC = al_vec_ref(s, 132n);
  const clzAlias = al_vec_ref(s, 133n);
  const r3Ok = al_vec_ref(s, 134n);
  const r4eSrc = al_vec_ref(s, 135n);
  const r4ePr = al_vec_ref(s, 136n);
  const r4eMod = al_vec_ref(s, 137n);
  const r4eRes = al_vec_ref(s, 138n);
  const r4eIrs = al_vec_ref(s, 139n);
  const r4eMcpIr = al_vec_ref(s, 140n);
  const r4eCloIr = al_vec_ref(s, 141n);
  const r4eOk = al_vec_ref(s, 142n);
  const abiF64str = al_vec_ref(s, 143n);
  const r5Src = al_vec_ref(s, 144n);
  const r5Pr = al_vec_ref(s, 145n);
  const r5Mod = al_vec_ref(s, 146n);
  const r5Res = al_vec_ref(s, 147n);
  const r5Irs = al_vec_ref(s, 148n);
  const r5OpsIr = al_vec_ref(s, 149n);
  const r5F64Ir = al_vec_ref(s, 150n);
  const r5CrIr = al_vec_ref(s, 151n);
  const tcAuwIdx = al_vec_ref(s, 152n);
  const tcMvcIdx = al_vec_ref(s, 153n);
  const tcMvmIdx = al_vec_ref(s, 154n);
  const wbOnlyPr = xaAirParseStr("(air-module wb_only_x64\n                (func wb ((p val) (v val)) -> (val)\n                  (attrs (effects write) (caps))\n                  (block entry ((p val) (v val))\n                    (l.store.wb (type val) p (i 7) v)\n                    (ret p))))");
  const wbOnlyRefs = (al_truthy(head(wbOnlyPr)) ? xaAirRtShakeScanModFns(xaAirModFuncs(tail(wbOnlyPr)), null) : null);
  const r5Cmp0 = reverse(
    nth(
      0n,
      xaBeX64EmitCmpB1(
        "l",
        cons(sym("gpr"), 0n),
        [sym("var"), "b"],
        [sym("imm-i"), 0n],
        sxLm,
        sxVm,
        shFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const r5Ok = (
    al_equal(nth(1n, abiF64str), 1n)
      ? (
        (nth(2n, abiF64str) === null)
          ? (
            al_equal(nth(3n, abiF64str), true)
              ? (
                (!(r5Mod === null))
                  ? (
                    (!al_truthy(xaAirErrP(r5Res)))
                      ? (
                        al_truthy(xaBeX64CheckAllFnsIr(r5Irs, xaAirModFuncs(r5Mod)))
                          ? (
                            (tcAuwIdx >= 0n)
                              ? (
                                (tcAuwIdx < tcMvcIdx)
                                  ? (
                                    (tcAuwIdx < tcMvmIdx)
                                      ? (
                                        al_truthy(xaAirRtInListP("rt_rem_slot", wbOnlyRefs))
                                          ? (
                                            al_truthy(xaBeX64IrHasExactOpP(r5Cmp0, [28n, 0n, 0n]))
                                              ? (
                                                al_truthy(xaBeX64IrHasExactOpP(r5Cmp0, [140n, "s", 0n]))
                                                  ? (
                                                    al_truthy(xaBeX64IrHasExactOpP(r5Cmp0, [141n, 0n]))
                                                      ? (
                                                        al_truthy(xaBeX64IrHasOpP(r5OpsIr, 140n))
                                                          ? (
                                                            al_truthy(xaBeX64IrHasOpP(r5OpsIr, 141n))
                                                              ? (
                                                                (!(al_truthy(xaBeX64IrHasOpP(r5OpsIr, 31n))))
                                                                  ? (
                                                                    al_truthy(xaBeX64IrHasOpP(r5OpsIr, 142n))
                                                                      ? (
                                                                        al_truthy(xaBeX64IrHasOpP(r5OpsIr, 143n))
                                                                          ? (
                                                                            al_truthy(xaBeX64IrHasOpP(r5OpsIr, 144n))
                                                                              ? (
                                                                                al_truthy(xaBeX64IrHasOpP(r5OpsIr, 145n))
                                                                                  ? (
                                                                                    al_truthy(xaBeX64IrHasOpP(r5OpsIr, 148n))
                                                                                      ? (
                                                                                        al_truthy(xaBeX64IrHasExactOpP(r5OpsIr, [150n, 224n, 0n]))
                                                                                          ? (
                                                                                            al_truthy(xaBeX64IrHasOpP(r5OpsIr, 51n))
                                                                                              ? (
                                                                                                al_truthy(xaBeX64IrHasExactOpP(r5F64Ir, [9n, "rt_f64_to_str_raw"]))
                                                                                                  ? (
                                                                                                    (!(al_truthy(xaBeX64IrHasOpP(r5F64Ir, 80n))))
                                                                                                      ? xaBeX64IrHasExactOpP(r5F64Ir, [150n, 224n, 0n])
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
          )
          : null
      )
      : null
  );
  const bjPr = xaAirParseStr("(air-module bj_mod (attrs privileged)\n                     (func bj_bug ((a i64) (b i64)) -> (i64)\n                       (attrs (effects div) (caps))\n                       (block entry ((a i64) (b i64))\n                         (= (c b1) (l.lt a b))\n                         (jump (j c)))\n                       (block j ((p b1))\n                         (br p (exit c) (retry)))\n                       (block retry ()\n                         (= (t1 b1) (l.eq a a))\n                         (jump (j t1)))\n                       (block exit ((res b1))\n                         (= (z i64) (l.zext res))\n                         (ret z))))");
  const bjMod = (
    al_truthy(head(bjPr))
      ? tail(bjPr)
      : (() => { throw new Error(("bj parse: " + tail(bjPr))); })()
  );
  const bjFmap = mapPut(new Map(), "bj_bug", ["xfn_bj_bug", "xclo_bj_bug", 2n]);
  const bjRes = xaBeX64CompileModOpts(bjMod, bjFmap, cmod0, null, true);
  const bjIr = (al_truthy(xaAirErrP(bjRes)) ? null : nth(0n, nth(0n, tail(bjRes))));
  const biAndOk = al_bool((xaBeX64AndTestInfo(
    xaAirMkInst([["t", "i64"]], "l.and", [[sym("var"), "x"], [sym("imm-i"), 7n]], null, null, null),
    xaAirMkInst(
      [["c", "b1"]],
      "l.eq",
      [[sym("var"), "t"], [sym("imm-i"), -9223372036854775808n]],
      null,
      null,
      null
    ),
    mapPut(new Map(), "t", 1n),
    new Map(),
    new Map(),
    null
  ) === null));
  return xaBeX64SelftestC11([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc,
    m4bPr,
    m4bMod,
    m4bRes,
    m4bIrs,
    m4bAlIr,
    m4bFlIr,
    m4bSyIr,
    m4bOk,
    shFr,
    shVm,
    shLm,
    shIr,
    shOk,
    limOk,
    sxVm,
    sxLm,
    sxL64,
    sxL32,
    sxL8,
    sxS64,
    sxS32,
    sxS8,
    sxRbp,
    sxR13,
    sxRsp,
    sxR12,
    sxD16,
    sxSd16,
    sxOk,
    r3NogcOk,
    r3Src,
    r3Pr,
    r3Mod,
    r3FnMap,
    r3Res,
    r3Irs,
    r3ClzIr,
    r3SelIr,
    r3LoadIr,
    r3BswIr,
    r3MemIr,
    selVm,
    selLmC,
    selCAlias,
    selTAlias,
    selFAlias,
    selStrC,
    clzAlias,
    r3Ok,
    r4eSrc,
    r4ePr,
    r4eMod,
    r4eRes,
    r4eIrs,
    r4eMcpIr,
    r4eCloIr,
    r4eOk,
    abiF64str,
    r5Src,
    r5Pr,
    r5Mod,
    r5Res,
    r5Irs,
    r5OpsIr,
    r5F64Ir,
    r5CrIr,
    tcAuwIdx,
    tcMvcIdx,
    tcMvmIdx,
    wbOnlyPr,
    wbOnlyRefs,
    r5Cmp0,
    r5Ok,
    bjPr,
    bjMod,
    bjFmap,
    bjRes,
    bjIr,
    biAndOk
  ]);
}

/** Continuation #10 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC11(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = al_vec_ref(s, 86n);
  const m4bMod = al_vec_ref(s, 87n);
  const m4bRes = al_vec_ref(s, 88n);
  const m4bIrs = al_vec_ref(s, 89n);
  const m4bAlIr = al_vec_ref(s, 90n);
  const m4bFlIr = al_vec_ref(s, 91n);
  const m4bSyIr = al_vec_ref(s, 92n);
  const m4bOk = al_vec_ref(s, 93n);
  const shFr = al_vec_ref(s, 94n);
  const shVm = al_vec_ref(s, 95n);
  const shLm = al_vec_ref(s, 96n);
  const shIr = al_vec_ref(s, 97n);
  const shOk = al_vec_ref(s, 98n);
  const limOk = al_vec_ref(s, 99n);
  const sxVm = al_vec_ref(s, 100n);
  const sxLm = al_vec_ref(s, 101n);
  const sxL64 = al_vec_ref(s, 102n);
  const sxL32 = al_vec_ref(s, 103n);
  const sxL8 = al_vec_ref(s, 104n);
  const sxS64 = al_vec_ref(s, 105n);
  const sxS32 = al_vec_ref(s, 106n);
  const sxS8 = al_vec_ref(s, 107n);
  const sxRbp = al_vec_ref(s, 108n);
  const sxR13 = al_vec_ref(s, 109n);
  const sxRsp = al_vec_ref(s, 110n);
  const sxR12 = al_vec_ref(s, 111n);
  const sxD16 = al_vec_ref(s, 112n);
  const sxSd16 = al_vec_ref(s, 113n);
  const sxOk = al_vec_ref(s, 114n);
  const r3NogcOk = al_vec_ref(s, 115n);
  const r3Src = al_vec_ref(s, 116n);
  const r3Pr = al_vec_ref(s, 117n);
  const r3Mod = al_vec_ref(s, 118n);
  const r3FnMap = al_vec_ref(s, 119n);
  const r3Res = al_vec_ref(s, 120n);
  const r3Irs = al_vec_ref(s, 121n);
  const r3ClzIr = al_vec_ref(s, 122n);
  const r3SelIr = al_vec_ref(s, 123n);
  const r3LoadIr = al_vec_ref(s, 124n);
  const r3BswIr = al_vec_ref(s, 125n);
  const r3MemIr = al_vec_ref(s, 126n);
  const selVm = al_vec_ref(s, 127n);
  const selLmC = al_vec_ref(s, 128n);
  const selCAlias = al_vec_ref(s, 129n);
  const selTAlias = al_vec_ref(s, 130n);
  const selFAlias = al_vec_ref(s, 131n);
  const selStrC = al_vec_ref(s, 132n);
  const clzAlias = al_vec_ref(s, 133n);
  const r3Ok = al_vec_ref(s, 134n);
  const r4eSrc = al_vec_ref(s, 135n);
  const r4ePr = al_vec_ref(s, 136n);
  const r4eMod = al_vec_ref(s, 137n);
  const r4eRes = al_vec_ref(s, 138n);
  const r4eIrs = al_vec_ref(s, 139n);
  const r4eMcpIr = al_vec_ref(s, 140n);
  const r4eCloIr = al_vec_ref(s, 141n);
  const r4eOk = al_vec_ref(s, 142n);
  const abiF64str = al_vec_ref(s, 143n);
  const r5Src = al_vec_ref(s, 144n);
  const r5Pr = al_vec_ref(s, 145n);
  const r5Mod = al_vec_ref(s, 146n);
  const r5Res = al_vec_ref(s, 147n);
  const r5Irs = al_vec_ref(s, 148n);
  const r5OpsIr = al_vec_ref(s, 149n);
  const r5F64Ir = al_vec_ref(s, 150n);
  const r5CrIr = al_vec_ref(s, 151n);
  const tcAuwIdx = al_vec_ref(s, 152n);
  const tcMvcIdx = al_vec_ref(s, 153n);
  const tcMvmIdx = al_vec_ref(s, 154n);
  const wbOnlyPr = al_vec_ref(s, 155n);
  const wbOnlyRefs = al_vec_ref(s, 156n);
  const r5Cmp0 = al_vec_ref(s, 157n);
  const r5Ok = al_vec_ref(s, 158n);
  const bjPr = al_vec_ref(s, 159n);
  const bjMod = al_vec_ref(s, 160n);
  const bjFmap = al_vec_ref(s, 161n);
  const bjRes = al_vec_ref(s, 162n);
  const bjIr = al_vec_ref(s, 163n);
  const biAndOk = al_vec_ref(s, 164n);
  const biBjOk = al_bool((xaBeX64BoolJoinInfo(
    [
      sym("air-blk"),
      1n,
      "j",
      [["p", "i64", null]],
      xaAirListToVec(
        [
          xaAirMkInst(
            [["q", "b1"]],
            "l.eq",
            [[sym("var"), "p"], [sym("imm-i"), -9223372036854775808n]],
            null,
            null,
            null
          )
        ]
      ),
      xaAirMkTerm(
        sym("br"),
        [[sym("var"), "q"], [sym("blk-ref"), "t", null], [sym("blk-ref"), "f", null]],
        null,
        null
      ),
      null
    ],
    1n,
    mapPut(mapPut(new Map(), "q", 1n), "p", 1n)
  ) === null));
  const flPeep = xaBeX64PeepRun(
    [[23n, 0n, 1n], [28n, 0n, 0n], [5n, "e", 10n], [10n, 3n, 0n], [0n, 10n], [76n, "o", 2n, 1n]],
    cons(mapPut(new Map(), 10n, true), new Map()),
    -1000000000n,
    true,
    null,
    null,
    null,
    null,
    null
  );
  const liveFlags = [[22n, 2n, 3n], [4n, 8n, 0n], [7n, 10n], [0n, 9n], [21n], [0n, 10n], [76n, "b", 8n, 9n]];
  const zeroLive = xaBeX64PeepRun(
    liveFlags,
    xaBeX64PeepLabelInfo(liveFlags, new Map(), new Map()),
    -1000000000n,
    null,
    null,
    null,
    null,
    null,
    null
  );
  const jumpDead = [[4n, 8n, 0n], [7n, 10n], [0n, 9n], [21n], [0n, 10n], [22n, 2n, 3n], [21n]];
  const zeroJump = xaBeX64PeepRun(
    jumpDead,
    xaBeX64PeepLabelInfo(jumpDead, new Map(), new Map()),
    -1000000000n,
    null,
    null,
    null,
    null,
    null,
    null
  );
  const zeroDead = xaBeX64PeepRun(
    [[4n, 8n, 0n], [1n, 3n, 2n], [28n, 8n, 8n], [21n]],
    cons(new Map(), new Map()),
    -1000000000n,
    null,
    null,
    null,
    null,
    null,
    null
  );
  const removedSink = [
    [10n, 7n, 0n],
    [4n, 11n, 0n],
    [1n, 8n, 9n],
    [1n, 10n, 12n],
    [32n, 6n, 0n],
    [5n, "e", 9n],
    [4n, 0n, 7n],
    [0n, 9n],
    [21n]
  ];
  const zeroThroughO2 = xaPeepholeO2(
    xaBeX64PeepRun(
      removedSink,
      xaBeX64PeepLabelInfo(removedSink, new Map(), new Map()),
      -1000000000n,
      null,
      null,
      null,
      null,
      null,
      null
    )
  );
  const testAfterNop = [[32n, 6n, 0n], [28n, 6n, 6n], [5n, "e", 9n], [4n, 0n, 1n], [0n, 9n], [21n]];
  const testThroughO2 = xaPeepholeO2(
    xaBeX64PeepRun(
      testAfterNop,
      cons(new Map(), new Map()),
      -1000000000n,
      null,
      null,
      null,
      null,
      null,
      null
    )
  );
  const testO2Tail = [[5n, "e", 9n], [4n, 0n, 1n], [0n, 9n], [21n]];
  const leaCopy = xaBeX64PeepRun(
    [[14n, 11n, 2n, 8n], [1n, 2n, 11n], [14n, 11n, 2n, 8n], [21n]],
    cons(new Map(), new Map()),
    -1000000000n,
    null,
    null,
    null,
    null,
    null,
    null
  );
  const leaLive = [[14n, 11n, 2n, 8n], [1n, 2n, 11n], [14n, 11n, 11n, 8n], [21n]];
  const pInv = xaBeX64PeepRun(
    [[5n, "e", 10n], [7n, 20n], [51n], [0n, 9n], [0n, 10n], [7n, 11n], [0n, 11n], [0n, 20n]],
    cons(mapPut(mapPut(mapPut(new Map(), 20n, true), 11n, true), 10n, true), new Map()),
    -1000000000n,
    true,
    null,
    null,
    null,
    null,
    null
  );
  const pDmv = xaBeX64PeepRun(
    [[1n, 3n, 11n], [1n, 3n, 10n], [4n, 1n, 0n], [51n], [0n, 10n], [14n, 2n, 3n, 8n], [22n, 2n, 1n]],
    cons(mapPut(new Map(), 10n, true), new Map()),
    -1000000000n,
    true,
    null,
    null,
    null,
    null,
    null
  );
  const pAdd = xaBeX64PeepRun(
    [[11n, 0n, 16n], [11n, 0n, 7n], [1n, 1n, 3n], [12n, 1n, 5n], [2n, 1n, 1n, 16n], [21n]],
    cons(new Map(), new Map()),
    -1000000000n,
    true,
    null,
    null,
    null,
    null,
    null
  );
  const sxSpVm = mapPut(mapPut(mapPut(new Map(), "v", 2n), "i", 1n), "b", 0n);
  const sxSpLm = mapPut(mapPut(mapPut(new Map(), 2n, "rdx"), 1n, [sym("raw-slot"), 0n]), 0n, "rax");
  const sxSpFr = [
    sym("x64-frame"),
    null,
    null,
    0n,
    0n,
    0n,
    0n,
    null,
    null,
    mapPut(new Map(), 0n, -16n),
    -32n,
    -48n,
    -64n,
    -80n,
    96n,
    96n,
    new Map(),
    null,
    new Map(),
    null,
    0n,
    0n,
    new Map(),
    0n,
    0n,
    new Map()
  ];
  const sxSpSt = reverse(
    nth(
      0n,
      xaBeX64EmitStorex(
        [
          [sym("imm-type"), "i32"],
          [sym("var"), "b"],
          [sym("var"), "i"],
          [sym("imm-i"), 4n],
          [sym("imm-i"), 16n],
          [sym("var"), "v"]
        ],
        new Map(),
        sxSpLm,
        sxSpVm,
        sxSpFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  const sxSpLd = reverse(
    nth(
      0n,
      xaBeX64EmitLoadx(
        cons(sym("gpr"), 2n),
        [
          [sym("imm-type"), "i64"],
          [sym("var"), "b"],
          [sym("var"), "i"],
          [sym("imm-i"), 8n],
          [sym("imm-i"), 16n]
        ],
        "i64",
        sxSpLm,
        sxSpVm,
        sxSpFr,
        new Map(),
        [null, null, cmod0]
      )
    )
  );
  return xaBeX64SelftestC12([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc,
    m4bPr,
    m4bMod,
    m4bRes,
    m4bIrs,
    m4bAlIr,
    m4bFlIr,
    m4bSyIr,
    m4bOk,
    shFr,
    shVm,
    shLm,
    shIr,
    shOk,
    limOk,
    sxVm,
    sxLm,
    sxL64,
    sxL32,
    sxL8,
    sxS64,
    sxS32,
    sxS8,
    sxRbp,
    sxR13,
    sxRsp,
    sxR12,
    sxD16,
    sxSd16,
    sxOk,
    r3NogcOk,
    r3Src,
    r3Pr,
    r3Mod,
    r3FnMap,
    r3Res,
    r3Irs,
    r3ClzIr,
    r3SelIr,
    r3LoadIr,
    r3BswIr,
    r3MemIr,
    selVm,
    selLmC,
    selCAlias,
    selTAlias,
    selFAlias,
    selStrC,
    clzAlias,
    r3Ok,
    r4eSrc,
    r4ePr,
    r4eMod,
    r4eRes,
    r4eIrs,
    r4eMcpIr,
    r4eCloIr,
    r4eOk,
    abiF64str,
    r5Src,
    r5Pr,
    r5Mod,
    r5Res,
    r5Irs,
    r5OpsIr,
    r5F64Ir,
    r5CrIr,
    tcAuwIdx,
    tcMvcIdx,
    tcMvmIdx,
    wbOnlyPr,
    wbOnlyRefs,
    r5Cmp0,
    r5Ok,
    bjPr,
    bjMod,
    bjFmap,
    bjRes,
    bjIr,
    biAndOk,
    biBjOk,
    flPeep,
    liveFlags,
    zeroLive,
    jumpDead,
    zeroJump,
    zeroDead,
    removedSink,
    zeroThroughO2,
    testAfterNop,
    testThroughO2,
    testO2Tail,
    leaCopy,
    leaLive,
    pInv,
    pDmv,
    pAdd,
    sxSpVm,
    sxSpLm,
    sxSpFr,
    sxSpSt,
    sxSpLd
  ]);
}

/** Continuation #11 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC12(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = al_vec_ref(s, 86n);
  const m4bMod = al_vec_ref(s, 87n);
  const m4bRes = al_vec_ref(s, 88n);
  const m4bIrs = al_vec_ref(s, 89n);
  const m4bAlIr = al_vec_ref(s, 90n);
  const m4bFlIr = al_vec_ref(s, 91n);
  const m4bSyIr = al_vec_ref(s, 92n);
  const m4bOk = al_vec_ref(s, 93n);
  const shFr = al_vec_ref(s, 94n);
  const shVm = al_vec_ref(s, 95n);
  const shLm = al_vec_ref(s, 96n);
  const shIr = al_vec_ref(s, 97n);
  const shOk = al_vec_ref(s, 98n);
  const limOk = al_vec_ref(s, 99n);
  const sxVm = al_vec_ref(s, 100n);
  const sxLm = al_vec_ref(s, 101n);
  const sxL64 = al_vec_ref(s, 102n);
  const sxL32 = al_vec_ref(s, 103n);
  const sxL8 = al_vec_ref(s, 104n);
  const sxS64 = al_vec_ref(s, 105n);
  const sxS32 = al_vec_ref(s, 106n);
  const sxS8 = al_vec_ref(s, 107n);
  const sxRbp = al_vec_ref(s, 108n);
  const sxR13 = al_vec_ref(s, 109n);
  const sxRsp = al_vec_ref(s, 110n);
  const sxR12 = al_vec_ref(s, 111n);
  const sxD16 = al_vec_ref(s, 112n);
  const sxSd16 = al_vec_ref(s, 113n);
  const sxOk = al_vec_ref(s, 114n);
  const r3NogcOk = al_vec_ref(s, 115n);
  const r3Src = al_vec_ref(s, 116n);
  const r3Pr = al_vec_ref(s, 117n);
  const r3Mod = al_vec_ref(s, 118n);
  const r3FnMap = al_vec_ref(s, 119n);
  const r3Res = al_vec_ref(s, 120n);
  const r3Irs = al_vec_ref(s, 121n);
  const r3ClzIr = al_vec_ref(s, 122n);
  const r3SelIr = al_vec_ref(s, 123n);
  const r3LoadIr = al_vec_ref(s, 124n);
  const r3BswIr = al_vec_ref(s, 125n);
  const r3MemIr = al_vec_ref(s, 126n);
  const selVm = al_vec_ref(s, 127n);
  const selLmC = al_vec_ref(s, 128n);
  const selCAlias = al_vec_ref(s, 129n);
  const selTAlias = al_vec_ref(s, 130n);
  const selFAlias = al_vec_ref(s, 131n);
  const selStrC = al_vec_ref(s, 132n);
  const clzAlias = al_vec_ref(s, 133n);
  const r3Ok = al_vec_ref(s, 134n);
  const r4eSrc = al_vec_ref(s, 135n);
  const r4ePr = al_vec_ref(s, 136n);
  const r4eMod = al_vec_ref(s, 137n);
  const r4eRes = al_vec_ref(s, 138n);
  const r4eIrs = al_vec_ref(s, 139n);
  const r4eMcpIr = al_vec_ref(s, 140n);
  const r4eCloIr = al_vec_ref(s, 141n);
  const r4eOk = al_vec_ref(s, 142n);
  const abiF64str = al_vec_ref(s, 143n);
  const r5Src = al_vec_ref(s, 144n);
  const r5Pr = al_vec_ref(s, 145n);
  const r5Mod = al_vec_ref(s, 146n);
  const r5Res = al_vec_ref(s, 147n);
  const r5Irs = al_vec_ref(s, 148n);
  const r5OpsIr = al_vec_ref(s, 149n);
  const r5F64Ir = al_vec_ref(s, 150n);
  const r5CrIr = al_vec_ref(s, 151n);
  const tcAuwIdx = al_vec_ref(s, 152n);
  const tcMvcIdx = al_vec_ref(s, 153n);
  const tcMvmIdx = al_vec_ref(s, 154n);
  const wbOnlyPr = al_vec_ref(s, 155n);
  const wbOnlyRefs = al_vec_ref(s, 156n);
  const r5Cmp0 = al_vec_ref(s, 157n);
  const r5Ok = al_vec_ref(s, 158n);
  const bjPr = al_vec_ref(s, 159n);
  const bjMod = al_vec_ref(s, 160n);
  const bjFmap = al_vec_ref(s, 161n);
  const bjRes = al_vec_ref(s, 162n);
  const bjIr = al_vec_ref(s, 163n);
  const biAndOk = al_vec_ref(s, 164n);
  const biBjOk = al_vec_ref(s, 165n);
  const flPeep = al_vec_ref(s, 166n);
  const liveFlags = al_vec_ref(s, 167n);
  const zeroLive = al_vec_ref(s, 168n);
  const jumpDead = al_vec_ref(s, 169n);
  const zeroJump = al_vec_ref(s, 170n);
  const zeroDead = al_vec_ref(s, 171n);
  const removedSink = al_vec_ref(s, 172n);
  const zeroThroughO2 = al_vec_ref(s, 173n);
  const testAfterNop = al_vec_ref(s, 174n);
  const testThroughO2 = al_vec_ref(s, 175n);
  const testO2Tail = al_vec_ref(s, 176n);
  const leaCopy = al_vec_ref(s, 177n);
  const leaLive = al_vec_ref(s, 178n);
  const pInv = al_vec_ref(s, 179n);
  const pDmv = al_vec_ref(s, 180n);
  const pAdd = al_vec_ref(s, 181n);
  const sxSpVm = al_vec_ref(s, 182n);
  const sxSpLm = al_vec_ref(s, 183n);
  const sxSpFr = al_vec_ref(s, 184n);
  const sxSpSt = al_vec_ref(s, 185n);
  const sxSpLd = al_vec_ref(s, 186n);
  const advOk = (
    (!al_truthy(xaAirErrP(bjRes)))
      ? (
        al_truthy(xaBeX64IrHasOpP(bjIr, 140n))
          ? (
            al_truthy(biAndOk)
              ? (
                al_truthy(biBjOk)
                  ? (
                    al_equal(zeroLive, liveFlags)
                      ? (
                        al_equal(zeroJump, cons([163n, 8n, 8n], tail(jumpDead)))
                          ? (
                            al_equal(zeroDead, [[163n, 8n, 8n], [1n, 3n, 2n], [28n, 8n, 8n], [21n]])
                              ? (
                                al_truthy(xaBeX64IrHasExactOpP(zeroThroughO2, [32n, 6n, 0n]))
                                  ? (
                                    al_truthy(al_or(
                                      xaBeX64IrHasExactOpP(zeroThroughO2, [4n, 11n, 0n]),
                                      () => xaBeX64IrHasExactOpP(zeroThroughO2, [163n, 11n, 11n])
                                    ))
                                      ? (
                                        (al_equal(testThroughO2, cons([32n, 6n, 0n], testO2Tail)) ||
                                          al_equal(testThroughO2, cons([28n, 6n, 6n], testO2Tail)) ||
                                          al_equal(testThroughO2, cons([32n, 6n, 0n], cons([28n, 6n, 6n], testO2Tail))))
                                          ? (
                                            al_equal(leaCopy, [[14n, 2n, 2n, 8n], [14n, 11n, 2n, 8n], [21n]])
                                              ? (
                                                al_equal(leaLive, xaBeX64PeepRun(
                                                  leaLive,
                                                  cons(new Map(), new Map()),
                                                  -1000000000n,
                                                  null,
                                                  null,
                                                  null,
                                                  null,
                                                  null,
                                                  null
                                                ))
                                                  ? (
                                                    al_truthy(xaBeX64IrHasExactOpP(flPeep, [28n, 0n, 0n]))
                                                      ? (
                                                        al_truthy(xaBeX64IrHasExactOpP(pInv, [5n, "ne", 20n]))
                                                          ? (
                                                            (!(al_truthy(xaBeX64IrHasOpP(pInv, 7n))))
                                                              ? (
                                                                (!(al_truthy(xaBeX64IrHasExactOpP(pDmv, [1n, 3n, 11n]))))
                                                                  ? (
                                                                    al_truthy(xaBeX64IrHasExactOpP(pDmv, [163n, 1n, 1n]))
                                                                      ? (
                                                                        al_truthy(xaBeX64IrHasExactOpP(pAdd, [11n, 0n, 23n]))
                                                                          ? (
                                                                            al_truthy(xaBeX64IrHasExactOpP(pAdd, [2n, 1n, 3n, 11n]))
                                                                              ? (
                                                                                al_truthy(xaBeX64IrHasExactOpP(sxSpSt, [2n, 11n, 5n, -16n]))
                                                                                  ? (
                                                                                    al_truthy(xaBeX64IrHasExactOpP(sxSpSt, [43n, 0n, 11n, 2n, 16n]))
                                                                                      ? (
                                                                                        (xaListLen(sxSpSt) === 2n)
                                                                                          ? (
                                                                                            al_truthy(xaBeX64IrHasExactOpP(sxSpLd, [2n, 11n, 5n, -16n]))
                                                                                              ? (
                                                                                                al_truthy(xaBeX64IrHasExactOpP(sxSpLd, [44n, 2n, 0n, 11n, 16n]))
                                                                                                  ? al_bool((xaListLen(sxSpLd) === 2n))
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
      )
      : null
  );
  const p2Src = "(air-module p2_opt_mod (attrs privileged)\n              (func p2_cmp_sel ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (c b1) (l.ult x (i 4)))\n                  (= (r i64) (l.select c x (i 4)))\n                  (ret r)))\n              (func p2_sib_ld ((b ptr) (i i64)) -> (i64)\n                (attrs (effects read) (caps))\n                (block entry ((b ptr) (i i64))\n                  (= (s i64) (l.shl i (i 3)))\n                  (= (p ptr) (l.ptr.add b s))\n                  (= (v i64) (l.load (type i64) p (i 0)))\n                  (ret v)))\n              (func p2_neg ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (r i64) (l.sub (i 0) x))\n                  (ret r))))";
  const p2Pr = xaAirParseStr(p2Src);
  const p2Mod = (al_truthy(head(p2Pr)) ? tail(p2Pr) : null);
  const p2Res = (
    (p2Mod === null)
      ? xaAirErr("p2 parse")
      : xaBeX64CompileModOpts(p2Mod, new Map(), cmod0, null, true)
  );
  const p2Irs = (al_truthy(xaAirErrP(p2Res)) ? null : nth(0n, tail(p2Res)));
  const p2Cs = ((p2Irs === null) ? null : nth(0n, p2Irs));
  const p2Sl = ((p2Irs === null) ? null : nth(1n, p2Irs));
  const p2Ng = ((p2Irs === null) ? null : nth(2n, p2Irs));
  const p2DupCmp = xaBeX64PeepRun(
    [
      [10n, 0n, 10n],
      [5n, "g", 1n],
      [10n, 0n, 10n],
      [5n, "e", 2n],
      [21n],
      [0n, 1n],
      [21n],
      [0n, 2n],
      [21n]
    ],
    cons(mapPut(mapPut(new Map(), 1n, true), 2n, true), new Map()),
    -1000000000n,
    null,
    null,
    null,
    null,
    null,
    null
  );
  const p2Lr = xaBeX64PeepRun(
    [[15n, 0n, "g_sym"], [2n, 0n, 0n, 0n], [148n, 1n, 2n, 3n, 3n, 0n], [2n, 1n, 1n, 8n], [21n]],
    cons(new Map(), new Map()),
    -1000000000n,
    null,
    null,
    null,
    null,
    null,
    null
  );
  return xaBeX64SelftestC13([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc,
    m4bPr,
    m4bMod,
    m4bRes,
    m4bIrs,
    m4bAlIr,
    m4bFlIr,
    m4bSyIr,
    m4bOk,
    shFr,
    shVm,
    shLm,
    shIr,
    shOk,
    limOk,
    sxVm,
    sxLm,
    sxL64,
    sxL32,
    sxL8,
    sxS64,
    sxS32,
    sxS8,
    sxRbp,
    sxR13,
    sxRsp,
    sxR12,
    sxD16,
    sxSd16,
    sxOk,
    r3NogcOk,
    r3Src,
    r3Pr,
    r3Mod,
    r3FnMap,
    r3Res,
    r3Irs,
    r3ClzIr,
    r3SelIr,
    r3LoadIr,
    r3BswIr,
    r3MemIr,
    selVm,
    selLmC,
    selCAlias,
    selTAlias,
    selFAlias,
    selStrC,
    clzAlias,
    r3Ok,
    r4eSrc,
    r4ePr,
    r4eMod,
    r4eRes,
    r4eIrs,
    r4eMcpIr,
    r4eCloIr,
    r4eOk,
    abiF64str,
    r5Src,
    r5Pr,
    r5Mod,
    r5Res,
    r5Irs,
    r5OpsIr,
    r5F64Ir,
    r5CrIr,
    tcAuwIdx,
    tcMvcIdx,
    tcMvmIdx,
    wbOnlyPr,
    wbOnlyRefs,
    r5Cmp0,
    r5Ok,
    bjPr,
    bjMod,
    bjFmap,
    bjRes,
    bjIr,
    biAndOk,
    biBjOk,
    flPeep,
    liveFlags,
    zeroLive,
    jumpDead,
    zeroJump,
    zeroDead,
    removedSink,
    zeroThroughO2,
    testAfterNop,
    testThroughO2,
    testO2Tail,
    leaCopy,
    leaLive,
    pInv,
    pDmv,
    pAdd,
    sxSpVm,
    sxSpLm,
    sxSpFr,
    sxSpSt,
    sxSpLd,
    advOk,
    p2Src,
    p2Pr,
    p2Mod,
    p2Res,
    p2Irs,
    p2Cs,
    p2Sl,
    p2Ng,
    p2DupCmp,
    p2Lr
  ]);
}

/** Continuation #12 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC13(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = al_vec_ref(s, 86n);
  const m4bMod = al_vec_ref(s, 87n);
  const m4bRes = al_vec_ref(s, 88n);
  const m4bIrs = al_vec_ref(s, 89n);
  const m4bAlIr = al_vec_ref(s, 90n);
  const m4bFlIr = al_vec_ref(s, 91n);
  const m4bSyIr = al_vec_ref(s, 92n);
  const m4bOk = al_vec_ref(s, 93n);
  const shFr = al_vec_ref(s, 94n);
  const shVm = al_vec_ref(s, 95n);
  const shLm = al_vec_ref(s, 96n);
  const shIr = al_vec_ref(s, 97n);
  const shOk = al_vec_ref(s, 98n);
  const limOk = al_vec_ref(s, 99n);
  const sxVm = al_vec_ref(s, 100n);
  const sxLm = al_vec_ref(s, 101n);
  const sxL64 = al_vec_ref(s, 102n);
  const sxL32 = al_vec_ref(s, 103n);
  const sxL8 = al_vec_ref(s, 104n);
  const sxS64 = al_vec_ref(s, 105n);
  const sxS32 = al_vec_ref(s, 106n);
  const sxS8 = al_vec_ref(s, 107n);
  const sxRbp = al_vec_ref(s, 108n);
  const sxR13 = al_vec_ref(s, 109n);
  const sxRsp = al_vec_ref(s, 110n);
  const sxR12 = al_vec_ref(s, 111n);
  const sxD16 = al_vec_ref(s, 112n);
  const sxSd16 = al_vec_ref(s, 113n);
  const sxOk = al_vec_ref(s, 114n);
  const r3NogcOk = al_vec_ref(s, 115n);
  const r3Src = al_vec_ref(s, 116n);
  const r3Pr = al_vec_ref(s, 117n);
  const r3Mod = al_vec_ref(s, 118n);
  const r3FnMap = al_vec_ref(s, 119n);
  const r3Res = al_vec_ref(s, 120n);
  const r3Irs = al_vec_ref(s, 121n);
  const r3ClzIr = al_vec_ref(s, 122n);
  const r3SelIr = al_vec_ref(s, 123n);
  const r3LoadIr = al_vec_ref(s, 124n);
  const r3BswIr = al_vec_ref(s, 125n);
  const r3MemIr = al_vec_ref(s, 126n);
  const selVm = al_vec_ref(s, 127n);
  const selLmC = al_vec_ref(s, 128n);
  const selCAlias = al_vec_ref(s, 129n);
  const selTAlias = al_vec_ref(s, 130n);
  const selFAlias = al_vec_ref(s, 131n);
  const selStrC = al_vec_ref(s, 132n);
  const clzAlias = al_vec_ref(s, 133n);
  const r3Ok = al_vec_ref(s, 134n);
  const r4eSrc = al_vec_ref(s, 135n);
  const r4ePr = al_vec_ref(s, 136n);
  const r4eMod = al_vec_ref(s, 137n);
  const r4eRes = al_vec_ref(s, 138n);
  const r4eIrs = al_vec_ref(s, 139n);
  const r4eMcpIr = al_vec_ref(s, 140n);
  const r4eCloIr = al_vec_ref(s, 141n);
  const r4eOk = al_vec_ref(s, 142n);
  const abiF64str = al_vec_ref(s, 143n);
  const r5Src = al_vec_ref(s, 144n);
  const r5Pr = al_vec_ref(s, 145n);
  const r5Mod = al_vec_ref(s, 146n);
  const r5Res = al_vec_ref(s, 147n);
  const r5Irs = al_vec_ref(s, 148n);
  const r5OpsIr = al_vec_ref(s, 149n);
  const r5F64Ir = al_vec_ref(s, 150n);
  const r5CrIr = al_vec_ref(s, 151n);
  const tcAuwIdx = al_vec_ref(s, 152n);
  const tcMvcIdx = al_vec_ref(s, 153n);
  const tcMvmIdx = al_vec_ref(s, 154n);
  const wbOnlyPr = al_vec_ref(s, 155n);
  const wbOnlyRefs = al_vec_ref(s, 156n);
  const r5Cmp0 = al_vec_ref(s, 157n);
  const r5Ok = al_vec_ref(s, 158n);
  const bjPr = al_vec_ref(s, 159n);
  const bjMod = al_vec_ref(s, 160n);
  const bjFmap = al_vec_ref(s, 161n);
  const bjRes = al_vec_ref(s, 162n);
  const bjIr = al_vec_ref(s, 163n);
  const biAndOk = al_vec_ref(s, 164n);
  const biBjOk = al_vec_ref(s, 165n);
  const flPeep = al_vec_ref(s, 166n);
  const liveFlags = al_vec_ref(s, 167n);
  const zeroLive = al_vec_ref(s, 168n);
  const jumpDead = al_vec_ref(s, 169n);
  const zeroJump = al_vec_ref(s, 170n);
  const zeroDead = al_vec_ref(s, 171n);
  const removedSink = al_vec_ref(s, 172n);
  const zeroThroughO2 = al_vec_ref(s, 173n);
  const testAfterNop = al_vec_ref(s, 174n);
  const testThroughO2 = al_vec_ref(s, 175n);
  const testO2Tail = al_vec_ref(s, 176n);
  const leaCopy = al_vec_ref(s, 177n);
  const leaLive = al_vec_ref(s, 178n);
  const pInv = al_vec_ref(s, 179n);
  const pDmv = al_vec_ref(s, 180n);
  const pAdd = al_vec_ref(s, 181n);
  const sxSpVm = al_vec_ref(s, 182n);
  const sxSpLm = al_vec_ref(s, 183n);
  const sxSpFr = al_vec_ref(s, 184n);
  const sxSpSt = al_vec_ref(s, 185n);
  const sxSpLd = al_vec_ref(s, 186n);
  const advOk = al_vec_ref(s, 187n);
  const p2Src = al_vec_ref(s, 188n);
  const p2Pr = al_vec_ref(s, 189n);
  const p2Mod = al_vec_ref(s, 190n);
  const p2Res = al_vec_ref(s, 191n);
  const p2Irs = al_vec_ref(s, 192n);
  const p2Cs = al_vec_ref(s, 193n);
  const p2Sl = al_vec_ref(s, 194n);
  const p2Ng = al_vec_ref(s, 195n);
  const p2DupCmp = al_vec_ref(s, 196n);
  const p2Lr = al_vec_ref(s, 197n);
  const p2Lv = xaBeX64LivenessOpt(
    [
      [0n, "xfn_lv"],
      [1n, 8n, 7n],
      [10n, 7n, 4n],
      [140n, "b", 9n],
      [141n, 9n],
      [28n, 9n, 9n],
      [5n, "ne", 1n],
      [14n, 10n, 7n, 8n],
      [1n, 0n, 10n],
      [21n],
      [0n, 1n],
      [4n, 0n, 0n],
      [21n]
    ]
  );
  const p2FwdIr = xaBeX64Peephole(
    [
      [0n, "xfn_fwd"],
      [1n, 1n, 7n],
      [10n, 6n, 0n],
      [5n, "e", 10n],
      [10n, 6n, 1n],
      [5n, "e", 10n],
      [4n, 0n, 1n],
      [21n],
      [0n, 10n],
      [10n, 1n, 7n],
      [1n, 0n, 1n],
      [21n]
    ],
    sxSpFr,
    null,
    null
  );
  const p2LoopIr = xaBeX64Peephole(
    [
      [0n, "xfn_lp"],
      [1n, 1n, 7n],
      [0n, 20n],
      [10n, 1n, 0n],
      [5n, "e", 21n],
      [12n, 1n, 1n],
      [7n, 20n],
      [0n, 21n],
      [1n, 0n, 1n],
      [21n]
    ],
    sxSpFr,
    null,
    null
  );
  const p2DblMov = xaBeX64Peephole(
    [[0n, "xfn_dm"], [1n, 8n, 9n], [3n, 6n, 0n, 8n], [1n, 8n, 7n], [23n, 8n, 8n], [1n, 0n, 8n], [21n]],
    sxSpFr,
    null,
    null
  );
  const p2DblLea = xaBeX64Peephole(
    [
      [0n, "xfn_dl"],
      [1n, 8n, 9n],
      [3n, 6n, 0n, 8n],
      [14n, 8n, 7n, 5n],
      [23n, 8n, 8n],
      [1n, 0n, 8n],
      [21n]
    ],
    sxSpFr,
    null,
    null
  );
  const p2Boom5 = xaBeX64Peephole(
    [[0n, "xfn_b5"], [1n, 8n, 7n], [3n, 6n, 0n, 8n], [11n, 8n, 5n], [23n, 8n, 8n], [1n, 0n, 8n], [21n]],
    sxSpFr,
    null,
    null
  );
  const p2Jmps = xaBeX64Peephole(
    [
      [0n, "xfn_js"],
      [1n, 1n, 7n],
      [10n, 6n, 0n],
      [5n, "e", 30n],
      [1n, 1n, 2n],
      [8n, 30n],
      [0n, 30n],
      [1n, 0n, 1n],
      [21n]
    ],
    sxSpFr,
    null,
    null
  );
  return xaBeX64SelftestC14([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc,
    m4bPr,
    m4bMod,
    m4bRes,
    m4bIrs,
    m4bAlIr,
    m4bFlIr,
    m4bSyIr,
    m4bOk,
    shFr,
    shVm,
    shLm,
    shIr,
    shOk,
    limOk,
    sxVm,
    sxLm,
    sxL64,
    sxL32,
    sxL8,
    sxS64,
    sxS32,
    sxS8,
    sxRbp,
    sxR13,
    sxRsp,
    sxR12,
    sxD16,
    sxSd16,
    sxOk,
    r3NogcOk,
    r3Src,
    r3Pr,
    r3Mod,
    r3FnMap,
    r3Res,
    r3Irs,
    r3ClzIr,
    r3SelIr,
    r3LoadIr,
    r3BswIr,
    r3MemIr,
    selVm,
    selLmC,
    selCAlias,
    selTAlias,
    selFAlias,
    selStrC,
    clzAlias,
    r3Ok,
    r4eSrc,
    r4ePr,
    r4eMod,
    r4eRes,
    r4eIrs,
    r4eMcpIr,
    r4eCloIr,
    r4eOk,
    abiF64str,
    r5Src,
    r5Pr,
    r5Mod,
    r5Res,
    r5Irs,
    r5OpsIr,
    r5F64Ir,
    r5CrIr,
    tcAuwIdx,
    tcMvcIdx,
    tcMvmIdx,
    wbOnlyPr,
    wbOnlyRefs,
    r5Cmp0,
    r5Ok,
    bjPr,
    bjMod,
    bjFmap,
    bjRes,
    bjIr,
    biAndOk,
    biBjOk,
    flPeep,
    liveFlags,
    zeroLive,
    jumpDead,
    zeroJump,
    zeroDead,
    removedSink,
    zeroThroughO2,
    testAfterNop,
    testThroughO2,
    testO2Tail,
    leaCopy,
    leaLive,
    pInv,
    pDmv,
    pAdd,
    sxSpVm,
    sxSpLm,
    sxSpFr,
    sxSpSt,
    sxSpLd,
    advOk,
    p2Src,
    p2Pr,
    p2Mod,
    p2Res,
    p2Irs,
    p2Cs,
    p2Sl,
    p2Ng,
    p2DupCmp,
    p2Lr,
    p2Lv,
    p2FwdIr,
    p2LoopIr,
    p2DblMov,
    p2DblLea,
    p2Boom5,
    p2Jmps
  ]);
}

/** Continuation #13 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC14(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = al_vec_ref(s, 86n);
  const m4bMod = al_vec_ref(s, 87n);
  const m4bRes = al_vec_ref(s, 88n);
  const m4bIrs = al_vec_ref(s, 89n);
  const m4bAlIr = al_vec_ref(s, 90n);
  const m4bFlIr = al_vec_ref(s, 91n);
  const m4bSyIr = al_vec_ref(s, 92n);
  const m4bOk = al_vec_ref(s, 93n);
  const shFr = al_vec_ref(s, 94n);
  const shVm = al_vec_ref(s, 95n);
  const shLm = al_vec_ref(s, 96n);
  const shIr = al_vec_ref(s, 97n);
  const shOk = al_vec_ref(s, 98n);
  const limOk = al_vec_ref(s, 99n);
  const sxVm = al_vec_ref(s, 100n);
  const sxLm = al_vec_ref(s, 101n);
  const sxL64 = al_vec_ref(s, 102n);
  const sxL32 = al_vec_ref(s, 103n);
  const sxL8 = al_vec_ref(s, 104n);
  const sxS64 = al_vec_ref(s, 105n);
  const sxS32 = al_vec_ref(s, 106n);
  const sxS8 = al_vec_ref(s, 107n);
  const sxRbp = al_vec_ref(s, 108n);
  const sxR13 = al_vec_ref(s, 109n);
  const sxRsp = al_vec_ref(s, 110n);
  const sxR12 = al_vec_ref(s, 111n);
  const sxD16 = al_vec_ref(s, 112n);
  const sxSd16 = al_vec_ref(s, 113n);
  const sxOk = al_vec_ref(s, 114n);
  const r3NogcOk = al_vec_ref(s, 115n);
  const r3Src = al_vec_ref(s, 116n);
  const r3Pr = al_vec_ref(s, 117n);
  const r3Mod = al_vec_ref(s, 118n);
  const r3FnMap = al_vec_ref(s, 119n);
  const r3Res = al_vec_ref(s, 120n);
  const r3Irs = al_vec_ref(s, 121n);
  const r3ClzIr = al_vec_ref(s, 122n);
  const r3SelIr = al_vec_ref(s, 123n);
  const r3LoadIr = al_vec_ref(s, 124n);
  const r3BswIr = al_vec_ref(s, 125n);
  const r3MemIr = al_vec_ref(s, 126n);
  const selVm = al_vec_ref(s, 127n);
  const selLmC = al_vec_ref(s, 128n);
  const selCAlias = al_vec_ref(s, 129n);
  const selTAlias = al_vec_ref(s, 130n);
  const selFAlias = al_vec_ref(s, 131n);
  const selStrC = al_vec_ref(s, 132n);
  const clzAlias = al_vec_ref(s, 133n);
  const r3Ok = al_vec_ref(s, 134n);
  const r4eSrc = al_vec_ref(s, 135n);
  const r4ePr = al_vec_ref(s, 136n);
  const r4eMod = al_vec_ref(s, 137n);
  const r4eRes = al_vec_ref(s, 138n);
  const r4eIrs = al_vec_ref(s, 139n);
  const r4eMcpIr = al_vec_ref(s, 140n);
  const r4eCloIr = al_vec_ref(s, 141n);
  const r4eOk = al_vec_ref(s, 142n);
  const abiF64str = al_vec_ref(s, 143n);
  const r5Src = al_vec_ref(s, 144n);
  const r5Pr = al_vec_ref(s, 145n);
  const r5Mod = al_vec_ref(s, 146n);
  const r5Res = al_vec_ref(s, 147n);
  const r5Irs = al_vec_ref(s, 148n);
  const r5OpsIr = al_vec_ref(s, 149n);
  const r5F64Ir = al_vec_ref(s, 150n);
  const r5CrIr = al_vec_ref(s, 151n);
  const tcAuwIdx = al_vec_ref(s, 152n);
  const tcMvcIdx = al_vec_ref(s, 153n);
  const tcMvmIdx = al_vec_ref(s, 154n);
  const wbOnlyPr = al_vec_ref(s, 155n);
  const wbOnlyRefs = al_vec_ref(s, 156n);
  const r5Cmp0 = al_vec_ref(s, 157n);
  const r5Ok = al_vec_ref(s, 158n);
  const bjPr = al_vec_ref(s, 159n);
  const bjMod = al_vec_ref(s, 160n);
  const bjFmap = al_vec_ref(s, 161n);
  const bjRes = al_vec_ref(s, 162n);
  const bjIr = al_vec_ref(s, 163n);
  const biAndOk = al_vec_ref(s, 164n);
  const biBjOk = al_vec_ref(s, 165n);
  const flPeep = al_vec_ref(s, 166n);
  const liveFlags = al_vec_ref(s, 167n);
  const zeroLive = al_vec_ref(s, 168n);
  const jumpDead = al_vec_ref(s, 169n);
  const zeroJump = al_vec_ref(s, 170n);
  const zeroDead = al_vec_ref(s, 171n);
  const removedSink = al_vec_ref(s, 172n);
  const zeroThroughO2 = al_vec_ref(s, 173n);
  const testAfterNop = al_vec_ref(s, 174n);
  const testThroughO2 = al_vec_ref(s, 175n);
  const testO2Tail = al_vec_ref(s, 176n);
  const leaCopy = al_vec_ref(s, 177n);
  const leaLive = al_vec_ref(s, 178n);
  const pInv = al_vec_ref(s, 179n);
  const pDmv = al_vec_ref(s, 180n);
  const pAdd = al_vec_ref(s, 181n);
  const sxSpVm = al_vec_ref(s, 182n);
  const sxSpLm = al_vec_ref(s, 183n);
  const sxSpFr = al_vec_ref(s, 184n);
  const sxSpSt = al_vec_ref(s, 185n);
  const sxSpLd = al_vec_ref(s, 186n);
  const advOk = al_vec_ref(s, 187n);
  const p2Src = al_vec_ref(s, 188n);
  const p2Pr = al_vec_ref(s, 189n);
  const p2Mod = al_vec_ref(s, 190n);
  const p2Res = al_vec_ref(s, 191n);
  const p2Irs = al_vec_ref(s, 192n);
  const p2Cs = al_vec_ref(s, 193n);
  const p2Sl = al_vec_ref(s, 194n);
  const p2Ng = al_vec_ref(s, 195n);
  const p2DupCmp = al_vec_ref(s, 196n);
  const p2Lr = al_vec_ref(s, 197n);
  const p2Lv = al_vec_ref(s, 198n);
  const p2FwdIr = al_vec_ref(s, 199n);
  const p2LoopIr = al_vec_ref(s, 200n);
  const p2DblMov = al_vec_ref(s, 201n);
  const p2DblLea = al_vec_ref(s, 202n);
  const p2Boom5 = al_vec_ref(s, 203n);
  const p2Jmps = al_vec_ref(s, 204n);
  const p2RiprR11 = xaBeX64LivenessOpt([[0n, "xfn_ripr_r11"], [4n, 11n, 99n], [15n, 8n, "ext_g"], [3n, 8n, 0n, 7n], [1n, 0n, 11n], [21n]]);
  const p2RiprMv11 = xaBeX64LivenessOpt([[0n, "xfn_ripr_mv11"], [4n, 11n, 42n], [1n, 8n, 11n], [17n, "ext_g", 8n], [21n]]);
  const p2RiprChain11 = xaBeX64LivenessOpt(
    [
      [0n, "xfn_ripr_chain11"],
      [4n, 11n, 42n],
      [1n, 9n, 11n],
      [15n, 10n, "ext_g"],
      [3n, 10n, 0n, 9n],
      [21n]
    ]
  );
  const p2RiprJc = [
    mapPut(mapPut(new Map(), "xfn_ripr_mv11", true), "xfn_ripr_chain11", true),
    mapPut(new Map(), "ext_g", 140737488355328n),
    4194304n
  ];
  const p2RiprJitMv = xaBeX64JitRwLoop(p2RiprMv11, p2RiprJc, 0n, new Map(), null, null);
  const p2RiprJitCh = xaBeX64JitRwLoop(p2RiprChain11, p2RiprJc, 0n, new Map(), null, null);
  const p2SetccLive = xaBeX64LivenessOpt(
    [
      [0n, "xfn_setcc_live"],
      [22n, 7n, 6n],
      [140n, "l", 8n],
      [141n, 8n],
      [10n, 8n, 0n],
      [6n, "e", 10n],
      [1n, 0n, 8n],
      [21n],
      [0n, 10n],
      [14n, 0n, 8n, 5n],
      [21n]
    ]
  );
  const p2SibSt = xaBeX64Peephole(
    [[0n, "xfn_sib_st"], [3n, 5n, -16n, 7n], [45n, 5n, 8n, 6n, -16n], [2n, 0n, 5n, -16n], [21n]],
    sxSpFr,
    null,
    null
  );
  const p2OvlSt = xaBeX64Peephole(
    [[0n, "xfn_ovl_st"], [3n, 5n, -16n, 7n], [3n, 5n, -20n, 6n], [2n, 0n, 5n, -16n], [21n]],
    sxSpFr,
    null,
    null
  );
  return xaBeX64SelftestC15([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc,
    m4bPr,
    m4bMod,
    m4bRes,
    m4bIrs,
    m4bAlIr,
    m4bFlIr,
    m4bSyIr,
    m4bOk,
    shFr,
    shVm,
    shLm,
    shIr,
    shOk,
    limOk,
    sxVm,
    sxLm,
    sxL64,
    sxL32,
    sxL8,
    sxS64,
    sxS32,
    sxS8,
    sxRbp,
    sxR13,
    sxRsp,
    sxR12,
    sxD16,
    sxSd16,
    sxOk,
    r3NogcOk,
    r3Src,
    r3Pr,
    r3Mod,
    r3FnMap,
    r3Res,
    r3Irs,
    r3ClzIr,
    r3SelIr,
    r3LoadIr,
    r3BswIr,
    r3MemIr,
    selVm,
    selLmC,
    selCAlias,
    selTAlias,
    selFAlias,
    selStrC,
    clzAlias,
    r3Ok,
    r4eSrc,
    r4ePr,
    r4eMod,
    r4eRes,
    r4eIrs,
    r4eMcpIr,
    r4eCloIr,
    r4eOk,
    abiF64str,
    r5Src,
    r5Pr,
    r5Mod,
    r5Res,
    r5Irs,
    r5OpsIr,
    r5F64Ir,
    r5CrIr,
    tcAuwIdx,
    tcMvcIdx,
    tcMvmIdx,
    wbOnlyPr,
    wbOnlyRefs,
    r5Cmp0,
    r5Ok,
    bjPr,
    bjMod,
    bjFmap,
    bjRes,
    bjIr,
    biAndOk,
    biBjOk,
    flPeep,
    liveFlags,
    zeroLive,
    jumpDead,
    zeroJump,
    zeroDead,
    removedSink,
    zeroThroughO2,
    testAfterNop,
    testThroughO2,
    testO2Tail,
    leaCopy,
    leaLive,
    pInv,
    pDmv,
    pAdd,
    sxSpVm,
    sxSpLm,
    sxSpFr,
    sxSpSt,
    sxSpLd,
    advOk,
    p2Src,
    p2Pr,
    p2Mod,
    p2Res,
    p2Irs,
    p2Cs,
    p2Sl,
    p2Ng,
    p2DupCmp,
    p2Lr,
    p2Lv,
    p2FwdIr,
    p2LoopIr,
    p2DblMov,
    p2DblLea,
    p2Boom5,
    p2Jmps,
    p2RiprR11,
    p2RiprMv11,
    p2RiprChain11,
    p2RiprJc,
    p2RiprJitMv,
    p2RiprJitCh,
    p2SetccLive,
    p2SibSt,
    p2OvlSt
  ]);
}

/** Continuation #14 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC15(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = al_vec_ref(s, 86n);
  const m4bMod = al_vec_ref(s, 87n);
  const m4bRes = al_vec_ref(s, 88n);
  const m4bIrs = al_vec_ref(s, 89n);
  const m4bAlIr = al_vec_ref(s, 90n);
  const m4bFlIr = al_vec_ref(s, 91n);
  const m4bSyIr = al_vec_ref(s, 92n);
  const m4bOk = al_vec_ref(s, 93n);
  const shFr = al_vec_ref(s, 94n);
  const shVm = al_vec_ref(s, 95n);
  const shLm = al_vec_ref(s, 96n);
  const shIr = al_vec_ref(s, 97n);
  const shOk = al_vec_ref(s, 98n);
  const limOk = al_vec_ref(s, 99n);
  const sxVm = al_vec_ref(s, 100n);
  const sxLm = al_vec_ref(s, 101n);
  const sxL64 = al_vec_ref(s, 102n);
  const sxL32 = al_vec_ref(s, 103n);
  const sxL8 = al_vec_ref(s, 104n);
  const sxS64 = al_vec_ref(s, 105n);
  const sxS32 = al_vec_ref(s, 106n);
  const sxS8 = al_vec_ref(s, 107n);
  const sxRbp = al_vec_ref(s, 108n);
  const sxR13 = al_vec_ref(s, 109n);
  const sxRsp = al_vec_ref(s, 110n);
  const sxR12 = al_vec_ref(s, 111n);
  const sxD16 = al_vec_ref(s, 112n);
  const sxSd16 = al_vec_ref(s, 113n);
  const sxOk = al_vec_ref(s, 114n);
  const r3NogcOk = al_vec_ref(s, 115n);
  const r3Src = al_vec_ref(s, 116n);
  const r3Pr = al_vec_ref(s, 117n);
  const r3Mod = al_vec_ref(s, 118n);
  const r3FnMap = al_vec_ref(s, 119n);
  const r3Res = al_vec_ref(s, 120n);
  const r3Irs = al_vec_ref(s, 121n);
  const r3ClzIr = al_vec_ref(s, 122n);
  const r3SelIr = al_vec_ref(s, 123n);
  const r3LoadIr = al_vec_ref(s, 124n);
  const r3BswIr = al_vec_ref(s, 125n);
  const r3MemIr = al_vec_ref(s, 126n);
  const selVm = al_vec_ref(s, 127n);
  const selLmC = al_vec_ref(s, 128n);
  const selCAlias = al_vec_ref(s, 129n);
  const selTAlias = al_vec_ref(s, 130n);
  const selFAlias = al_vec_ref(s, 131n);
  const selStrC = al_vec_ref(s, 132n);
  const clzAlias = al_vec_ref(s, 133n);
  const r3Ok = al_vec_ref(s, 134n);
  const r4eSrc = al_vec_ref(s, 135n);
  const r4ePr = al_vec_ref(s, 136n);
  const r4eMod = al_vec_ref(s, 137n);
  const r4eRes = al_vec_ref(s, 138n);
  const r4eIrs = al_vec_ref(s, 139n);
  const r4eMcpIr = al_vec_ref(s, 140n);
  const r4eCloIr = al_vec_ref(s, 141n);
  const r4eOk = al_vec_ref(s, 142n);
  const abiF64str = al_vec_ref(s, 143n);
  const r5Src = al_vec_ref(s, 144n);
  const r5Pr = al_vec_ref(s, 145n);
  const r5Mod = al_vec_ref(s, 146n);
  const r5Res = al_vec_ref(s, 147n);
  const r5Irs = al_vec_ref(s, 148n);
  const r5OpsIr = al_vec_ref(s, 149n);
  const r5F64Ir = al_vec_ref(s, 150n);
  const r5CrIr = al_vec_ref(s, 151n);
  const tcAuwIdx = al_vec_ref(s, 152n);
  const tcMvcIdx = al_vec_ref(s, 153n);
  const tcMvmIdx = al_vec_ref(s, 154n);
  const wbOnlyPr = al_vec_ref(s, 155n);
  const wbOnlyRefs = al_vec_ref(s, 156n);
  const r5Cmp0 = al_vec_ref(s, 157n);
  const r5Ok = al_vec_ref(s, 158n);
  const bjPr = al_vec_ref(s, 159n);
  const bjMod = al_vec_ref(s, 160n);
  const bjFmap = al_vec_ref(s, 161n);
  const bjRes = al_vec_ref(s, 162n);
  const bjIr = al_vec_ref(s, 163n);
  const biAndOk = al_vec_ref(s, 164n);
  const biBjOk = al_vec_ref(s, 165n);
  const flPeep = al_vec_ref(s, 166n);
  const liveFlags = al_vec_ref(s, 167n);
  const zeroLive = al_vec_ref(s, 168n);
  const jumpDead = al_vec_ref(s, 169n);
  const zeroJump = al_vec_ref(s, 170n);
  const zeroDead = al_vec_ref(s, 171n);
  const removedSink = al_vec_ref(s, 172n);
  const zeroThroughO2 = al_vec_ref(s, 173n);
  const testAfterNop = al_vec_ref(s, 174n);
  const testThroughO2 = al_vec_ref(s, 175n);
  const testO2Tail = al_vec_ref(s, 176n);
  const leaCopy = al_vec_ref(s, 177n);
  const leaLive = al_vec_ref(s, 178n);
  const pInv = al_vec_ref(s, 179n);
  const pDmv = al_vec_ref(s, 180n);
  const pAdd = al_vec_ref(s, 181n);
  const sxSpVm = al_vec_ref(s, 182n);
  const sxSpLm = al_vec_ref(s, 183n);
  const sxSpFr = al_vec_ref(s, 184n);
  const sxSpSt = al_vec_ref(s, 185n);
  const sxSpLd = al_vec_ref(s, 186n);
  const advOk = al_vec_ref(s, 187n);
  const p2Src = al_vec_ref(s, 188n);
  const p2Pr = al_vec_ref(s, 189n);
  const p2Mod = al_vec_ref(s, 190n);
  const p2Res = al_vec_ref(s, 191n);
  const p2Irs = al_vec_ref(s, 192n);
  const p2Cs = al_vec_ref(s, 193n);
  const p2Sl = al_vec_ref(s, 194n);
  const p2Ng = al_vec_ref(s, 195n);
  const p2DupCmp = al_vec_ref(s, 196n);
  const p2Lr = al_vec_ref(s, 197n);
  const p2Lv = al_vec_ref(s, 198n);
  const p2FwdIr = al_vec_ref(s, 199n);
  const p2LoopIr = al_vec_ref(s, 200n);
  const p2DblMov = al_vec_ref(s, 201n);
  const p2DblLea = al_vec_ref(s, 202n);
  const p2Boom5 = al_vec_ref(s, 203n);
  const p2Jmps = al_vec_ref(s, 204n);
  const p2RiprR11 = al_vec_ref(s, 205n);
  const p2RiprMv11 = al_vec_ref(s, 206n);
  const p2RiprChain11 = al_vec_ref(s, 207n);
  const p2RiprJc = al_vec_ref(s, 208n);
  const p2RiprJitMv = al_vec_ref(s, 209n);
  const p2RiprJitCh = al_vec_ref(s, 210n);
  const p2SetccLive = al_vec_ref(s, 211n);
  const p2SibSt = al_vec_ref(s, 212n);
  const p2OvlSt = al_vec_ref(s, 213n);
  const p2SibEsc = xaBeX64Peephole(
    [
      [0n, "xfn_sib_esc"],
      [3n, 5n, -16n, 7n],
      [148n, 8n, 5n, 9n, 0n, -16n],
      [3n, 8n, 0n, 6n],
      [2n, 0n, 5n, -16n],
      [21n]
    ],
    sxSpFr,
    null,
    null
  );
  const p2MvTcst = xaBeX64Peephole(
    [[0n, "xfn_mv_tcst"], [9n, "rt_add2"], [70n, 10n, 0n], [3n, 10n, 224n, 7n], [150n, 224n, 0n], [21n]],
    sxSpFr,
    null,
    null
  );
  const p2SwDropEt = xaBeX64SwBuildStub(
    cons(sym("direct"), cons([[1n, 7n, 3n]], [7n, "fn_other"])),
    mapPut(new Map(), 3n, 7n),
    61496n,
    null,
    null
  );
  const p2RiprPeep11 = xaBeX64Peephole(
    [[0n, "xfn_ripr_peep11"], [1n, 11n, 7n], [17n, "ext_g", 6n], [1n, 0n, 11n], [21n]],
    sxSpFr,
    null,
    null
  );
  const p2DropInv = xaBeX64Peephole(
    [[0n, "xfn_drop_inv"], [10n, 7n, 0n], [5n, "e", 10n], [7n, 10n], [0n, 10n], [1n, 0n, 7n], [21n]],
    sxSpFr,
    null,
    null
  );
  const p2SvOnlyM = mapPut(new Map(), "xfn_sv", true);
  const p2DdbRes = xaBeX64DropDeadBlks([[0n, "xfn_ddb"], [4n, 0n, 1n], [21n], [0n, 99n], [7n, "xfn_98"]], null);
  const p2DdbAddr = [
    [0n, "xfn_ddb_addr"],
    [5n, "e", 99n],
    [21n],
    [0n, 99n],
    [7n, 100n],
    [0n, 100n],
    [15n, 0n, 99n],
    [21n]
  ];
  const p2DdbRip17 = [
    [0n, "xfn_ddb_r17"],
    [5n, "e", 99n],
    [21n],
    [0n, 99n],
    [7n, 100n],
    [0n, 100n],
    [17n, 99n, 0n],
    [21n]
  ];
  const p2DdbQuad47 = [[0n, "xfn_ddb_q47"], [5n, "e", 99n], [21n], [0n, 99n], [7n, 100n], [0n, 100n], [47n, 99n], [21n]];
  const p2DdbCyc3 = xaBeX64DropDeadBlks(
    [
      [0n, "xfn_ddb_c3"],
      [5n, "e", 10n],
      [21n],
      [0n, 10n],
      [7n, 20n],
      [0n, 20n],
      [7n, 30n],
      [0n, 30n],
      [7n, 10n]
    ],
    null
  );
  const p2DdbAlign = xaBeX64DropDeadBlks(
    [
      [0n, "xfn_ddb_al"],
      [7n, 10n],
      [0n, 99n],
      [4n, 0n, 1n],
      [21n],
      [51n],
      [0n, 10n],
      [4n, 0n, 2n],
      [21n]
    ],
    null
  );
  return xaBeX64SelftestC16([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc,
    m4bPr,
    m4bMod,
    m4bRes,
    m4bIrs,
    m4bAlIr,
    m4bFlIr,
    m4bSyIr,
    m4bOk,
    shFr,
    shVm,
    shLm,
    shIr,
    shOk,
    limOk,
    sxVm,
    sxLm,
    sxL64,
    sxL32,
    sxL8,
    sxS64,
    sxS32,
    sxS8,
    sxRbp,
    sxR13,
    sxRsp,
    sxR12,
    sxD16,
    sxSd16,
    sxOk,
    r3NogcOk,
    r3Src,
    r3Pr,
    r3Mod,
    r3FnMap,
    r3Res,
    r3Irs,
    r3ClzIr,
    r3SelIr,
    r3LoadIr,
    r3BswIr,
    r3MemIr,
    selVm,
    selLmC,
    selCAlias,
    selTAlias,
    selFAlias,
    selStrC,
    clzAlias,
    r3Ok,
    r4eSrc,
    r4ePr,
    r4eMod,
    r4eRes,
    r4eIrs,
    r4eMcpIr,
    r4eCloIr,
    r4eOk,
    abiF64str,
    r5Src,
    r5Pr,
    r5Mod,
    r5Res,
    r5Irs,
    r5OpsIr,
    r5F64Ir,
    r5CrIr,
    tcAuwIdx,
    tcMvcIdx,
    tcMvmIdx,
    wbOnlyPr,
    wbOnlyRefs,
    r5Cmp0,
    r5Ok,
    bjPr,
    bjMod,
    bjFmap,
    bjRes,
    bjIr,
    biAndOk,
    biBjOk,
    flPeep,
    liveFlags,
    zeroLive,
    jumpDead,
    zeroJump,
    zeroDead,
    removedSink,
    zeroThroughO2,
    testAfterNop,
    testThroughO2,
    testO2Tail,
    leaCopy,
    leaLive,
    pInv,
    pDmv,
    pAdd,
    sxSpVm,
    sxSpLm,
    sxSpFr,
    sxSpSt,
    sxSpLd,
    advOk,
    p2Src,
    p2Pr,
    p2Mod,
    p2Res,
    p2Irs,
    p2Cs,
    p2Sl,
    p2Ng,
    p2DupCmp,
    p2Lr,
    p2Lv,
    p2FwdIr,
    p2LoopIr,
    p2DblMov,
    p2DblLea,
    p2Boom5,
    p2Jmps,
    p2RiprR11,
    p2RiprMv11,
    p2RiprChain11,
    p2RiprJc,
    p2RiprJitMv,
    p2RiprJitCh,
    p2SetccLive,
    p2SibSt,
    p2OvlSt,
    p2SibEsc,
    p2MvTcst,
    p2SwDropEt,
    p2RiprPeep11,
    p2DropInv,
    p2SvOnlyM,
    p2DdbRes,
    p2DdbAddr,
    p2DdbRip17,
    p2DdbQuad47,
    p2DdbCyc3,
    p2DdbAlign
  ]);
}

/** Continuation #15 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC16(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = al_vec_ref(s, 86n);
  const m4bMod = al_vec_ref(s, 87n);
  const m4bRes = al_vec_ref(s, 88n);
  const m4bIrs = al_vec_ref(s, 89n);
  const m4bAlIr = al_vec_ref(s, 90n);
  const m4bFlIr = al_vec_ref(s, 91n);
  const m4bSyIr = al_vec_ref(s, 92n);
  const m4bOk = al_vec_ref(s, 93n);
  const shFr = al_vec_ref(s, 94n);
  const shVm = al_vec_ref(s, 95n);
  const shLm = al_vec_ref(s, 96n);
  const shIr = al_vec_ref(s, 97n);
  const shOk = al_vec_ref(s, 98n);
  const limOk = al_vec_ref(s, 99n);
  const sxVm = al_vec_ref(s, 100n);
  const sxLm = al_vec_ref(s, 101n);
  const sxL64 = al_vec_ref(s, 102n);
  const sxL32 = al_vec_ref(s, 103n);
  const sxL8 = al_vec_ref(s, 104n);
  const sxS64 = al_vec_ref(s, 105n);
  const sxS32 = al_vec_ref(s, 106n);
  const sxS8 = al_vec_ref(s, 107n);
  const sxRbp = al_vec_ref(s, 108n);
  const sxR13 = al_vec_ref(s, 109n);
  const sxRsp = al_vec_ref(s, 110n);
  const sxR12 = al_vec_ref(s, 111n);
  const sxD16 = al_vec_ref(s, 112n);
  const sxSd16 = al_vec_ref(s, 113n);
  const sxOk = al_vec_ref(s, 114n);
  const r3NogcOk = al_vec_ref(s, 115n);
  const r3Src = al_vec_ref(s, 116n);
  const r3Pr = al_vec_ref(s, 117n);
  const r3Mod = al_vec_ref(s, 118n);
  const r3FnMap = al_vec_ref(s, 119n);
  const r3Res = al_vec_ref(s, 120n);
  const r3Irs = al_vec_ref(s, 121n);
  const r3ClzIr = al_vec_ref(s, 122n);
  const r3SelIr = al_vec_ref(s, 123n);
  const r3LoadIr = al_vec_ref(s, 124n);
  const r3BswIr = al_vec_ref(s, 125n);
  const r3MemIr = al_vec_ref(s, 126n);
  const selVm = al_vec_ref(s, 127n);
  const selLmC = al_vec_ref(s, 128n);
  const selCAlias = al_vec_ref(s, 129n);
  const selTAlias = al_vec_ref(s, 130n);
  const selFAlias = al_vec_ref(s, 131n);
  const selStrC = al_vec_ref(s, 132n);
  const clzAlias = al_vec_ref(s, 133n);
  const r3Ok = al_vec_ref(s, 134n);
  const r4eSrc = al_vec_ref(s, 135n);
  const r4ePr = al_vec_ref(s, 136n);
  const r4eMod = al_vec_ref(s, 137n);
  const r4eRes = al_vec_ref(s, 138n);
  const r4eIrs = al_vec_ref(s, 139n);
  const r4eMcpIr = al_vec_ref(s, 140n);
  const r4eCloIr = al_vec_ref(s, 141n);
  const r4eOk = al_vec_ref(s, 142n);
  const abiF64str = al_vec_ref(s, 143n);
  const r5Src = al_vec_ref(s, 144n);
  const r5Pr = al_vec_ref(s, 145n);
  const r5Mod = al_vec_ref(s, 146n);
  const r5Res = al_vec_ref(s, 147n);
  const r5Irs = al_vec_ref(s, 148n);
  const r5OpsIr = al_vec_ref(s, 149n);
  const r5F64Ir = al_vec_ref(s, 150n);
  const r5CrIr = al_vec_ref(s, 151n);
  const tcAuwIdx = al_vec_ref(s, 152n);
  const tcMvcIdx = al_vec_ref(s, 153n);
  const tcMvmIdx = al_vec_ref(s, 154n);
  const wbOnlyPr = al_vec_ref(s, 155n);
  const wbOnlyRefs = al_vec_ref(s, 156n);
  const r5Cmp0 = al_vec_ref(s, 157n);
  const r5Ok = al_vec_ref(s, 158n);
  const bjPr = al_vec_ref(s, 159n);
  const bjMod = al_vec_ref(s, 160n);
  const bjFmap = al_vec_ref(s, 161n);
  const bjRes = al_vec_ref(s, 162n);
  const bjIr = al_vec_ref(s, 163n);
  const biAndOk = al_vec_ref(s, 164n);
  const biBjOk = al_vec_ref(s, 165n);
  const flPeep = al_vec_ref(s, 166n);
  const liveFlags = al_vec_ref(s, 167n);
  const zeroLive = al_vec_ref(s, 168n);
  const jumpDead = al_vec_ref(s, 169n);
  const zeroJump = al_vec_ref(s, 170n);
  const zeroDead = al_vec_ref(s, 171n);
  const removedSink = al_vec_ref(s, 172n);
  const zeroThroughO2 = al_vec_ref(s, 173n);
  const testAfterNop = al_vec_ref(s, 174n);
  const testThroughO2 = al_vec_ref(s, 175n);
  const testO2Tail = al_vec_ref(s, 176n);
  const leaCopy = al_vec_ref(s, 177n);
  const leaLive = al_vec_ref(s, 178n);
  const pInv = al_vec_ref(s, 179n);
  const pDmv = al_vec_ref(s, 180n);
  const pAdd = al_vec_ref(s, 181n);
  const sxSpVm = al_vec_ref(s, 182n);
  const sxSpLm = al_vec_ref(s, 183n);
  const sxSpFr = al_vec_ref(s, 184n);
  const sxSpSt = al_vec_ref(s, 185n);
  const sxSpLd = al_vec_ref(s, 186n);
  const advOk = al_vec_ref(s, 187n);
  const p2Src = al_vec_ref(s, 188n);
  const p2Pr = al_vec_ref(s, 189n);
  const p2Mod = al_vec_ref(s, 190n);
  const p2Res = al_vec_ref(s, 191n);
  const p2Irs = al_vec_ref(s, 192n);
  const p2Cs = al_vec_ref(s, 193n);
  const p2Sl = al_vec_ref(s, 194n);
  const p2Ng = al_vec_ref(s, 195n);
  const p2DupCmp = al_vec_ref(s, 196n);
  const p2Lr = al_vec_ref(s, 197n);
  const p2Lv = al_vec_ref(s, 198n);
  const p2FwdIr = al_vec_ref(s, 199n);
  const p2LoopIr = al_vec_ref(s, 200n);
  const p2DblMov = al_vec_ref(s, 201n);
  const p2DblLea = al_vec_ref(s, 202n);
  const p2Boom5 = al_vec_ref(s, 203n);
  const p2Jmps = al_vec_ref(s, 204n);
  const p2RiprR11 = al_vec_ref(s, 205n);
  const p2RiprMv11 = al_vec_ref(s, 206n);
  const p2RiprChain11 = al_vec_ref(s, 207n);
  const p2RiprJc = al_vec_ref(s, 208n);
  const p2RiprJitMv = al_vec_ref(s, 209n);
  const p2RiprJitCh = al_vec_ref(s, 210n);
  const p2SetccLive = al_vec_ref(s, 211n);
  const p2SibSt = al_vec_ref(s, 212n);
  const p2OvlSt = al_vec_ref(s, 213n);
  const p2SibEsc = al_vec_ref(s, 214n);
  const p2MvTcst = al_vec_ref(s, 215n);
  const p2SwDropEt = al_vec_ref(s, 216n);
  const p2RiprPeep11 = al_vec_ref(s, 217n);
  const p2DropInv = al_vec_ref(s, 218n);
  const p2SvOnlyM = al_vec_ref(s, 219n);
  const p2DdbRes = al_vec_ref(s, 220n);
  const p2DdbAddr = al_vec_ref(s, 221n);
  const p2DdbRip17 = al_vec_ref(s, 222n);
  const p2DdbQuad47 = al_vec_ref(s, 223n);
  const p2DdbCyc3 = al_vec_ref(s, 224n);
  const p2DdbAlign = al_vec_ref(s, 225n);
  const p2JtblNostatic = xaBeX64PeepRunEx(
    [
      [0n, "xfn_jtbl_ns"],
      [4n, 7n, 0n],
      [10n, 7n, 1n],
      [5n, "e", 10n],
      [4n, 0n, 42n],
      [21n],
      [0n, 10n],
      [4n, 0n, 99n],
      [21n]
    ],
    cons(mapPut(new Map(), 10n, true), new Map()),
    -1000000000n,
    null,
    null,
    null,
    null,
    null,
    null,
    [new Map(), new Map(), mapPut(new Map(), "xjta_0", true), null, true],
    new Map(),
    null
  );
  const p2CcwRax = xaBeX64CcwScanHot(
    [[2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]],
    [cons(3n, -16n)],
    -16n,
    new Map(),
    new Map(),
    0n,
    new Map(),
    new Map()
  );
  const p2ExtTg = xaBeX64ExtTailLbls([[0n, 10n], [7n, "rt_tail_guard"], [0n, 20n], [7n, "xfn_other"]], new Map());
  const p2FxguardConst = xaBeX64PeepRunEx(
    [
      [0n, "xfn_fxg_c"],
      [10n, 2n, 7n],
      [5n, "ne", 10n],
      [1n, 1n, 2n],
      [25n, 1n, 0n],
      [13n, 1n, 7n],
      [5n, "ne", 20n],
      [148n, 6n, 2n, 0n, 0n, 0n],
      [0n, 10n],
      [21n],
      [0n, 20n],
      [75n]
    ],
    cons(mapPut(mapPut(new Map(), 10n, true), 20n, true), new Map()),
    -1000000000n,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    new Map(),
    null
  );
  const p2PredCopyConst = xaBeX64PeepRunEx(
    [
      [0n, "xfn_pcc"],
      [10n, 0n, 7n],
      [5n, "ne", 30n],
      [4n, 0n, 7n],
      [1n, 15n, 0n],
      [7n, 20n],
      [0n, 11n],
      [10n, 0n, 7n],
      [5n, "ne", 30n],
      [1n, 14n, 0n],
      [8n, 21n],
      [0n, 12n],
      [1n, 0n, 3n],
      [10n, 3n, 7n],
      [5n, "ne", 30n],
      [1n, 15n, 0n],
      [51n],
      [0n, 20n],
      [1n, 0n, 15n],
      [13n, 0n, 7n],
      [5n, "ne", 30n],
      [21n],
      [0n, 21n],
      [21n],
      [0n, 30n],
      [75n]
    ],
    cons(
      mapPut(mapPut(mapPut(mapPut(mapPut(new Map(), 11n, true), 12n, true), 20n, true), 21n, true), 30n, true),
      new Map()
    ),
    -1000000000n,
    null,
    null,
    null,
    null,
    null,
    null,
    [
      mapPut(mapPut(new Map(), 20n, true), 21n, true),
      mapPut(mapPut(new Map(), 20n, cons(sym("copy"), cons(15n, 0n))), 21n, cons(sym("copy"), cons(14n, 0n))),
      new Map(),
      null,
      null
    ],
    new Map(),
    null
  );
  return xaBeX64SelftestC17([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc,
    m4bPr,
    m4bMod,
    m4bRes,
    m4bIrs,
    m4bAlIr,
    m4bFlIr,
    m4bSyIr,
    m4bOk,
    shFr,
    shVm,
    shLm,
    shIr,
    shOk,
    limOk,
    sxVm,
    sxLm,
    sxL64,
    sxL32,
    sxL8,
    sxS64,
    sxS32,
    sxS8,
    sxRbp,
    sxR13,
    sxRsp,
    sxR12,
    sxD16,
    sxSd16,
    sxOk,
    r3NogcOk,
    r3Src,
    r3Pr,
    r3Mod,
    r3FnMap,
    r3Res,
    r3Irs,
    r3ClzIr,
    r3SelIr,
    r3LoadIr,
    r3BswIr,
    r3MemIr,
    selVm,
    selLmC,
    selCAlias,
    selTAlias,
    selFAlias,
    selStrC,
    clzAlias,
    r3Ok,
    r4eSrc,
    r4ePr,
    r4eMod,
    r4eRes,
    r4eIrs,
    r4eMcpIr,
    r4eCloIr,
    r4eOk,
    abiF64str,
    r5Src,
    r5Pr,
    r5Mod,
    r5Res,
    r5Irs,
    r5OpsIr,
    r5F64Ir,
    r5CrIr,
    tcAuwIdx,
    tcMvcIdx,
    tcMvmIdx,
    wbOnlyPr,
    wbOnlyRefs,
    r5Cmp0,
    r5Ok,
    bjPr,
    bjMod,
    bjFmap,
    bjRes,
    bjIr,
    biAndOk,
    biBjOk,
    flPeep,
    liveFlags,
    zeroLive,
    jumpDead,
    zeroJump,
    zeroDead,
    removedSink,
    zeroThroughO2,
    testAfterNop,
    testThroughO2,
    testO2Tail,
    leaCopy,
    leaLive,
    pInv,
    pDmv,
    pAdd,
    sxSpVm,
    sxSpLm,
    sxSpFr,
    sxSpSt,
    sxSpLd,
    advOk,
    p2Src,
    p2Pr,
    p2Mod,
    p2Res,
    p2Irs,
    p2Cs,
    p2Sl,
    p2Ng,
    p2DupCmp,
    p2Lr,
    p2Lv,
    p2FwdIr,
    p2LoopIr,
    p2DblMov,
    p2DblLea,
    p2Boom5,
    p2Jmps,
    p2RiprR11,
    p2RiprMv11,
    p2RiprChain11,
    p2RiprJc,
    p2RiprJitMv,
    p2RiprJitCh,
    p2SetccLive,
    p2SibSt,
    p2OvlSt,
    p2SibEsc,
    p2MvTcst,
    p2SwDropEt,
    p2RiprPeep11,
    p2DropInv,
    p2SvOnlyM,
    p2DdbRes,
    p2DdbAddr,
    p2DdbRip17,
    p2DdbQuad47,
    p2DdbCyc3,
    p2DdbAlign,
    p2JtblNostatic,
    p2CcwRax,
    p2ExtTg,
    p2FxguardConst,
    p2PredCopyConst
  ]);
}

/** Continuation #16 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC17(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = al_vec_ref(s, 86n);
  const m4bMod = al_vec_ref(s, 87n);
  const m4bRes = al_vec_ref(s, 88n);
  const m4bIrs = al_vec_ref(s, 89n);
  const m4bAlIr = al_vec_ref(s, 90n);
  const m4bFlIr = al_vec_ref(s, 91n);
  const m4bSyIr = al_vec_ref(s, 92n);
  const m4bOk = al_vec_ref(s, 93n);
  const shFr = al_vec_ref(s, 94n);
  const shVm = al_vec_ref(s, 95n);
  const shLm = al_vec_ref(s, 96n);
  const shIr = al_vec_ref(s, 97n);
  const shOk = al_vec_ref(s, 98n);
  const limOk = al_vec_ref(s, 99n);
  const sxVm = al_vec_ref(s, 100n);
  const sxLm = al_vec_ref(s, 101n);
  const sxL64 = al_vec_ref(s, 102n);
  const sxL32 = al_vec_ref(s, 103n);
  const sxL8 = al_vec_ref(s, 104n);
  const sxS64 = al_vec_ref(s, 105n);
  const sxS32 = al_vec_ref(s, 106n);
  const sxS8 = al_vec_ref(s, 107n);
  const sxRbp = al_vec_ref(s, 108n);
  const sxR13 = al_vec_ref(s, 109n);
  const sxRsp = al_vec_ref(s, 110n);
  const sxR12 = al_vec_ref(s, 111n);
  const sxD16 = al_vec_ref(s, 112n);
  const sxSd16 = al_vec_ref(s, 113n);
  const sxOk = al_vec_ref(s, 114n);
  const r3NogcOk = al_vec_ref(s, 115n);
  const r3Src = al_vec_ref(s, 116n);
  const r3Pr = al_vec_ref(s, 117n);
  const r3Mod = al_vec_ref(s, 118n);
  const r3FnMap = al_vec_ref(s, 119n);
  const r3Res = al_vec_ref(s, 120n);
  const r3Irs = al_vec_ref(s, 121n);
  const r3ClzIr = al_vec_ref(s, 122n);
  const r3SelIr = al_vec_ref(s, 123n);
  const r3LoadIr = al_vec_ref(s, 124n);
  const r3BswIr = al_vec_ref(s, 125n);
  const r3MemIr = al_vec_ref(s, 126n);
  const selVm = al_vec_ref(s, 127n);
  const selLmC = al_vec_ref(s, 128n);
  const selCAlias = al_vec_ref(s, 129n);
  const selTAlias = al_vec_ref(s, 130n);
  const selFAlias = al_vec_ref(s, 131n);
  const selStrC = al_vec_ref(s, 132n);
  const clzAlias = al_vec_ref(s, 133n);
  const r3Ok = al_vec_ref(s, 134n);
  const r4eSrc = al_vec_ref(s, 135n);
  const r4ePr = al_vec_ref(s, 136n);
  const r4eMod = al_vec_ref(s, 137n);
  const r4eRes = al_vec_ref(s, 138n);
  const r4eIrs = al_vec_ref(s, 139n);
  const r4eMcpIr = al_vec_ref(s, 140n);
  const r4eCloIr = al_vec_ref(s, 141n);
  const r4eOk = al_vec_ref(s, 142n);
  const abiF64str = al_vec_ref(s, 143n);
  const r5Src = al_vec_ref(s, 144n);
  const r5Pr = al_vec_ref(s, 145n);
  const r5Mod = al_vec_ref(s, 146n);
  const r5Res = al_vec_ref(s, 147n);
  const r5Irs = al_vec_ref(s, 148n);
  const r5OpsIr = al_vec_ref(s, 149n);
  const r5F64Ir = al_vec_ref(s, 150n);
  const r5CrIr = al_vec_ref(s, 151n);
  const tcAuwIdx = al_vec_ref(s, 152n);
  const tcMvcIdx = al_vec_ref(s, 153n);
  const tcMvmIdx = al_vec_ref(s, 154n);
  const wbOnlyPr = al_vec_ref(s, 155n);
  const wbOnlyRefs = al_vec_ref(s, 156n);
  const r5Cmp0 = al_vec_ref(s, 157n);
  const r5Ok = al_vec_ref(s, 158n);
  const bjPr = al_vec_ref(s, 159n);
  const bjMod = al_vec_ref(s, 160n);
  const bjFmap = al_vec_ref(s, 161n);
  const bjRes = al_vec_ref(s, 162n);
  const bjIr = al_vec_ref(s, 163n);
  const biAndOk = al_vec_ref(s, 164n);
  const biBjOk = al_vec_ref(s, 165n);
  const flPeep = al_vec_ref(s, 166n);
  const liveFlags = al_vec_ref(s, 167n);
  const zeroLive = al_vec_ref(s, 168n);
  const jumpDead = al_vec_ref(s, 169n);
  const zeroJump = al_vec_ref(s, 170n);
  const zeroDead = al_vec_ref(s, 171n);
  const removedSink = al_vec_ref(s, 172n);
  const zeroThroughO2 = al_vec_ref(s, 173n);
  const testAfterNop = al_vec_ref(s, 174n);
  const testThroughO2 = al_vec_ref(s, 175n);
  const testO2Tail = al_vec_ref(s, 176n);
  const leaCopy = al_vec_ref(s, 177n);
  const leaLive = al_vec_ref(s, 178n);
  const pInv = al_vec_ref(s, 179n);
  const pDmv = al_vec_ref(s, 180n);
  const pAdd = al_vec_ref(s, 181n);
  const sxSpVm = al_vec_ref(s, 182n);
  const sxSpLm = al_vec_ref(s, 183n);
  const sxSpFr = al_vec_ref(s, 184n);
  const sxSpSt = al_vec_ref(s, 185n);
  const sxSpLd = al_vec_ref(s, 186n);
  const advOk = al_vec_ref(s, 187n);
  const p2Src = al_vec_ref(s, 188n);
  const p2Pr = al_vec_ref(s, 189n);
  const p2Mod = al_vec_ref(s, 190n);
  const p2Res = al_vec_ref(s, 191n);
  const p2Irs = al_vec_ref(s, 192n);
  const p2Cs = al_vec_ref(s, 193n);
  const p2Sl = al_vec_ref(s, 194n);
  const p2Ng = al_vec_ref(s, 195n);
  const p2DupCmp = al_vec_ref(s, 196n);
  const p2Lr = al_vec_ref(s, 197n);
  const p2Lv = al_vec_ref(s, 198n);
  const p2FwdIr = al_vec_ref(s, 199n);
  const p2LoopIr = al_vec_ref(s, 200n);
  const p2DblMov = al_vec_ref(s, 201n);
  const p2DblLea = al_vec_ref(s, 202n);
  const p2Boom5 = al_vec_ref(s, 203n);
  const p2Jmps = al_vec_ref(s, 204n);
  const p2RiprR11 = al_vec_ref(s, 205n);
  const p2RiprMv11 = al_vec_ref(s, 206n);
  const p2RiprChain11 = al_vec_ref(s, 207n);
  const p2RiprJc = al_vec_ref(s, 208n);
  const p2RiprJitMv = al_vec_ref(s, 209n);
  const p2RiprJitCh = al_vec_ref(s, 210n);
  const p2SetccLive = al_vec_ref(s, 211n);
  const p2SibSt = al_vec_ref(s, 212n);
  const p2OvlSt = al_vec_ref(s, 213n);
  const p2SibEsc = al_vec_ref(s, 214n);
  const p2MvTcst = al_vec_ref(s, 215n);
  const p2SwDropEt = al_vec_ref(s, 216n);
  const p2RiprPeep11 = al_vec_ref(s, 217n);
  const p2DropInv = al_vec_ref(s, 218n);
  const p2SvOnlyM = al_vec_ref(s, 219n);
  const p2DdbRes = al_vec_ref(s, 220n);
  const p2DdbAddr = al_vec_ref(s, 221n);
  const p2DdbRip17 = al_vec_ref(s, 222n);
  const p2DdbQuad47 = al_vec_ref(s, 223n);
  const p2DdbCyc3 = al_vec_ref(s, 224n);
  const p2DdbAlign = al_vec_ref(s, 225n);
  const p2JtblNostatic = al_vec_ref(s, 226n);
  const p2CcwRax = al_vec_ref(s, 227n);
  const p2ExtTg = al_vec_ref(s, 228n);
  const p2FxguardConst = al_vec_ref(s, 229n);
  const p2PredCopyConst = al_vec_ref(s, 230n);
  const peep2Ok = (
    (!(p2Mod === null))
      ? (
        (!al_truthy(xaAirErrP(p2Res)))
          ? (
            al_truthy(xaBeX64IrHasExactOpP(p2FxguardConst, [1n, 1n, 2n]))
              ? (
                (!(al_truthy(xaBeX64IrHasExactOpP(p2FxguardConst, [4n, 1n, 7n]))))
                  ? (
                    al_truthy(xaBeX64IrHasExactOpP(p2PredCopyConst, [1n, 15n, 0n]))
                      ? (
                        al_truthy(xaBeX64IrHasExactOpP(p2PredCopyConst, [1n, 14n, 0n]))
                          ? (
                            al_truthy(xaBeX64IrHasExactOpP(p2PredCopyConst, [1n, 15n, 3n]))
                              ? (
                                (!(al_truthy(xaBeX64IrHasExactOpP(p2PredCopyConst, [4n, 15n, 7n]))))
                                  ? (
                                    (!(al_truthy(xaBeX64IrHasExactOpP(p2PredCopyConst, [4n, 14n, 7n]))))
                                      ? (
                                        al_truthy(xaBeX64IrHasExactOpP(p2MvTcst, [150n, 224n, 0n]))
                                          ? (
                                            (p2SwDropEt === null)
                                              ? (
                                                al_truthy(xaBeX64IrHasExactOpP(p2RiprPeep11, [1n, 0n, 11n]))
                                                  ? (
                                                    al_truthy(xaBeX64IrHasExactOpP(p2DropInv, [1n, 0n, 7n]))
                                                      ? (
                                                        (!(al_truthy(xaBeX64IrHasExactOpP(p2DropInv, [4n, 0n, 0n]))))
                                                          ? (
                                                            (!(al_truthy(xaBeX64IrHasExactOpP(p2DropInv, [163n, 0n, 0n]))))
                                                              ? (
                                                                al_truthy(xaBeX64SwFcCalleeOkP("xfn_sv", p2SvOnlyM, null))
                                                                  ? (
                                                                    (!(al_truthy(xaBeX64SwFcCalleeOkP("xfn_mv", p2SvOnlyM, null))))
                                                                      ? (
                                                                        al_truthy(xaBeX64SwFcCalleeOkP("xfn_mv", p2SvOnlyM, true))
                                                                          ? (
                                                                            (!(al_truthy(xaBeX64SwFcCalleeOkP("rt_cmp", p2SvOnlyM, true))))
                                                                              ? (
                                                                                al_truthy(xaBeX64SwFcCalleeOkP("rt_b_vec_ref", p2SvOnlyM, null))
                                                                                  ? (
                                                                                    (!(al_truthy(xaBeX64IrHasExactOpP(p2DdbRes, [0n, 99n]))))
                                                                                      ? (
                                                                                        al_equal(xaBeX64DropDeadBlks(p2DdbAddr, null), p2DdbAddr)
                                                                                          ? (
                                                                                            al_equal(xaBeX64DropDeadBlks(p2DdbRip17, null), p2DdbRip17)
                                                                                              ? (
                                                                                                al_equal(xaBeX64DropDeadBlks(p2DdbQuad47, null), p2DdbQuad47)
                                                                                                  ? (
                                                                                                    (!(al_truthy(xaBeX64IrHasExactOpP(p2DdbCyc3, [0n, 10n]))))
                                                                                                      ? (
                                                                                                        (!(al_truthy(xaBeX64IrHasExactOpP(p2DdbCyc3, [0n, 20n]))))
                                                                                                          ? (
                                                                                                            al_truthy(xaBeX64IrHasExactOpP(p2DdbCyc3, [0n, 30n]))
                                                                                                              ? (
                                                                                                                al_truthy(xaBeX64IrHasExactOpP(p2DdbCyc3, [7n, 30n]))
                                                                                                                  ? (
                                                                                                                    (!(al_truthy(xaBeX64IrHasExactOpP(p2DdbAlign, [0n, 99n]))))
                                                                                                                      ? (
                                                                                                                        al_truthy(xaBeX64IrHasExactOpP(p2DdbAlign, [51n]))
                                                                                                                          ? (
                                                                                                                            al_truthy(xaBeX64IrHasExactOpP(p2DdbAlign, [0n, 10n]))
                                                                                                                              ? (
                                                                                                                                al_truthy(xaBeX64IrHasExactOpP(p2JtblNostatic, [5n, "e", 10n]))
                                                                                                                                  ? (
                                                                                                                                    (!(p2CcwRax === null))
                                                                                                                                      ? (
                                                                                                                                        (!((nth(0n, p2CcwRax) & 1n) === 0n))
                                                                                                                                          ? (
                                                                                                                                            (!p2ExtTg.has(10n))
                                                                                                                                              ? (
                                                                                                                                                p2ExtTg.has(20n)
                                                                                                                                                  ? (
                                                                                                                                                    al_truthy(xaBeX64IrHasOpP(p2Cs, 76n))
                                                                                                                                                      ? (
                                                                                                                                                        (!(al_truthy(xaBeX64IrHasOpP(p2Cs, 140n))))
                                                                                                                                                          ? (
                                                                                                                                                            (!(al_truthy(xaBeX64IrHasOpP(p2Cs, 141n))))
                                                                                                                                                              ? (
                                                                                                                                                                al_truthy(xaBeX64IrHasOpP(p2Sl, 44n))
                                                                                                                                                                  ? (
                                                                                                                                                                    (!(al_truthy(xaBeX64IrHasOpP(p2Sl, 34n))))
                                                                                                                                                                      ? (
                                                                                                                                                                        al_truthy(xaBeX64IrHasOpP(p2Ng, 61n))
                                                                                                                                                                          ? (
                                                                                                                                                                            (xaBeX64IrCountOp(p2DupCmp, 10n, 0n) === 1n)
                                                                                                                                                                              ? (
                                                                                                                                                                                al_truthy(xaBeX64IrHasExactOpP(p2Lr, [16n, 0n, "g_sym"]))
                                                                                                                                                                                  ? (
                                                                                                                                                                                    al_truthy(xaBeX64IrHasExactOpP(p2Lr, [44n, 1n, 2n, 3n, 8n]))
                                                                                                                                                                                      ? (
                                                                                                                                                                                        (!(al_truthy(xaBeX64IrHasExactOpP(p2Lv, [1n, 8n, 7n]))))
                                                                                                                                                                                          ? (
                                                                                                                                                                                            (!(al_truthy(xaBeX64IrHasOpP(p2Lv, 140n))))
                                                                                                                                                                                              ? (
                                                                                                                                                                                                al_truthy(xaBeX64IrHasExactOpP(p2Lv, [5n, "b", 1n]))
                                                                                                                                                                                                  ? (
                                                                                                                                                                                                    al_truthy(xaBeX64IrHasExactOpP(p2Lv, [14n, 0n, 7n, 8n]))
                                                                                                                                                                                                      ? (
                                                                                                                                                                                                        al_truthy(xaBeX64IrHasExactOpP(p2Lv, [163n, 0n, 0n]))
                                                                                                                                                                                                          ? (
                                                                                                                                                                                                            al_truthy(xaBeX64IrHasExactOpP(p2FwdIr, [10n, 7n, 7n]))
                                                                                                                                                                                                              ? (
                                                                                                                                                                                                                (!(al_truthy(xaBeX64IrHasExactOpP(p2FwdIr, [1n, 1n, 7n]))))
                                                                                                                                                                                                                  ? (
                                                                                                                                                                                                                    al_truthy(xaBeX64IrHasExactOpP(p2LoopIr, [10n, 1n, 0n]))
                                                                                                                                                                                                                      ? (
                                                                                                                                                                                                                        al_truthy(xaBeX64IrHasExactOpP(p2LoopIr, [1n, 1n, 7n]))
                                                                                                                                                                                                                          ? (
                                                                                                                                                                                                                            al_truthy(xaBeX64IrHasExactOpP(p2DblMov, [148n, 0n, 7n, 7n, 0n, 0n]))
                                                                                                                                                                                                                              ? (
                                                                                                                                                                                                                                al_truthy(xaBeX64IrHasExactOpP(p2DblLea, [148n, 0n, 8n, 8n, 0n, 0n]))
                                                                                                                                                                                                                                  ? (
                                                                                                                                                                                                                                    al_truthy(xaBeX64IrHasExactOpP(p2Boom5, [148n, 0n, 8n, 8n, 0n, 0n]))
                                                                                                                                                                                                                                      ? (
                                                                                                                                                                                                                                        al_truthy(xaBeX64IrHasExactOpP(p2Jmps, [1n, 0n, 1n]))
                                                                                                                                                                                                                                          ? (
                                                                                                                                                                                                                                            (!(al_truthy(xaBeX64IrHasOpP(p2RiprR11, 17n))))
                                                                                                                                                                                                                                              ? (
                                                                                                                                                                                                                                                (!(al_truthy(xaBeX64IrHasExactOpP(p2RiprMv11, [17n, "ext_g", 11n]))))
                                                                                                                                                                                                                                                  ? (
                                                                                                                                                                                                                                                    (!(al_truthy(xaBeX64IrHasExactOpP(p2RiprChain11, [17n, "ext_g", 11n]))))
                                                                                                                                                                                                                                                      ? (
                                                                                                                                                                                                                                                        pairp(nth(0n, p2RiprJitMv))
                                                                                                                                                                                                                                                          ? (
                                                                                                                                                                                                                                                            pairp(nth(0n, p2RiprJitCh))
                                                                                                                                                                                                                                                              ? (
                                                                                                                                                                                                                                                                (!(al_truthy(xaBeX64IrHasOpP(p2SetccLive, 140n))))
                                                                                                                                                                                                                                                                  ? (
                                                                                                                                                                                                                                                                    (!(al_truthy(xaBeX64IrHasOpP(p2SetccLive, 141n))))
                                                                                                                                                                                                                                                                      ? (
                                                                                                                                                                                                                                                                        al_truthy(xaBeX64IrHasExactOpP(p2SetccLive, [5n, "ge", 10n]))
                                                                                                                                                                                                                                                                          ? (
                                                                                                                                                                                                                                                                            al_truthy(xaBeX64IrHasExactOpP(p2SetccLive, [4n, 8n, 1n]))
                                                                                                                                                                                                                                                                              ? (
                                                                                                                                                                                                                                                                                al_truthy(xaBeX64IrHasExactOpP(p2SetccLive, [4n, 8n, 0n]))
                                                                                                                                                                                                                                                                                  ? (
                                                                                                                                                                                                                                                                                    (!(al_truthy(xaBeX64IrHasOpP(p2SetccLive, 10n))))
                                                                                                                                                                                                                                                                                      ? (
                                                                                                                                                                                                                                                                                        al_truthy((() => {
                                                                                                                                                                                                                                                                                          const mp = xaBeX64LivenessOpt(
                                                                                                                                                                                                                                                                                            [
                                                                                                                                                                                                                                                                                              [0n, "xfn_setcc_mp"],
                                                                                                                                                                                                                                                                                              [22n, 7n, 6n],
                                                                                                                                                                                                                                                                                              [140n, "l", 8n],
                                                                                                                                                                                                                                                                                              [141n, 8n],
                                                                                                                                                                                                                                                                                              [10n, 8n, 0n],
                                                                                                                                                                                                                                                                                              [6n, "e", 10n],
                                                                                                                                                                                                                                                                                              [1n, 0n, 8n],
                                                                                                                                                                                                                                                                                              [21n],
                                                                                                                                                                                                                                                                                              [0n, 11n],
                                                                                                                                                                                                                                                                                              [4n, 8n, 3n],
                                                                                                                                                                                                                                                                                              [7n, 10n],
                                                                                                                                                                                                                                                                                              [0n, 10n],
                                                                                                                                                                                                                                                                                              [14n, 0n, 8n, 5n],
                                                                                                                                                                                                                                                                                              [21n]
                                                                                                                                                                                                                                                                                            ]
                                                                                                                                                                                                                                                                                          );
                                                                                                                                                                                                                                                                                          return (
                                                                                                                                                                                                                                                                                            al_truthy(xaBeX64IrHasExactOpP(mp, [140n, "l", 8n]))
                                                                                                                                                                                                                                                                                              ? (
                                                                                                                                                                                                                                                                                                al_truthy(xaBeX64IrHasExactOpP(mp, [141n, 8n]))
                                                                                                                                                                                                                                                                                                  ? (
                                                                                                                                                                                                                                                                                                    al_truthy(xaBeX64IrHasExactOpP(mp, [6n, "ge", 10n]))
                                                                                                                                                                                                                                                                                                      ? al_bool((!(al_truthy(xaBeX64IrHasOpP(mp, 10n)))))
                                                                                                                                                                                                                                                                                                      : null
                                                                                                                                                                                                                                                                                                  )
                                                                                                                                                                                                                                                                                                  : null
                                                                                                                                                                                                                                                                                              )
                                                                                                                                                                                                                                                                                              : null
                                                                                                                                                                                                                                                                                          );
                                                                                                                                                                                                                                                                                        })())
                                                                                                                                                                                                                                                                                          ? (
                                                                                                                                                                                                                                                                                            al_truthy((() => {
                                                                                                                                                                                                                                                                                              const p2SetccMp = xaBeX64LivenessOpt(
                                                                                                                                                                                                                                                                                                [
                                                                                                                                                                                                                                                                                                  [0n, "xfn_setcc_mp2"],
                                                                                                                                                                                                                                                                                                  [10n, 9n, 0n],
                                                                                                                                                                                                                                                                                                  [5n, "e", 10n],
                                                                                                                                                                                                                                                                                                  [22n, 7n, 6n],
                                                                                                                                                                                                                                                                                                  [140n, "l", 8n],
                                                                                                                                                                                                                                                                                                  [141n, 8n],
                                                                                                                                                                                                                                                                                                  [10n, 8n, 0n],
                                                                                                                                                                                                                                                                                                  [6n, "e", 10n],
                                                                                                                                                                                                                                                                                                  [1n, 0n, 8n],
                                                                                                                                                                                                                                                                                                  [21n],
                                                                                                                                                                                                                                                                                                  [0n, 10n],
                                                                                                                                                                                                                                                                                                  [14n, 0n, 8n, 5n],
                                                                                                                                                                                                                                                                                                  [21n]
                                                                                                                                                                                                                                                                                                ]
                                                                                                                                                                                                                                                                                              );
                                                                                                                                                                                                                                                                                              return (
                                                                                                                                                                                                                                                                                                al_truthy(xaBeX64IrHasExactOpP(p2SetccMp, [140n, "l", 8n]))
                                                                                                                                                                                                                                                                                                  ? (
                                                                                                                                                                                                                                                                                                    al_truthy(xaBeX64IrHasExactOpP(p2SetccMp, [141n, 8n]))
                                                                                                                                                                                                                                                                                                      ? xaBeX64IrHasExactOpP(p2SetccMp, [6n, "ge", 10n])
                                                                                                                                                                                                                                                                                                      : null
                                                                                                                                                                                                                                                                                                  )
                                                                                                                                                                                                                                                                                                  : null
                                                                                                                                                                                                                                                                                              );
                                                                                                                                                                                                                                                                                            })())
                                                                                                                                                                                                                                                                                              ? (
                                                                                                                                                                                                                                                                                                al_truthy(xaBeX64IrHasExactOpP(p2SibSt, [2n, 0n, 5n, -16n]))
                                                                                                                                                                                                                                                                                                  ? (
                                                                                                                                                                                                                                                                                                    al_truthy(xaBeX64IrHasExactOpP(p2OvlSt, [2n, 0n, 5n, -16n]))
                                                                                                                                                                                                                                                                                                      ? (
                                                                                                                                                                                                                                                                                                        al_truthy(xaBeX64IrHasExactOpP(p2SibEsc, [2n, 0n, 5n, -16n]))
                                                                                                                                                                                                                                                                                                          ? (
                                                                                                                                                                                                                                                                                                            (xaBeX64PeepFoldLeaLoad([14n, 8n, 5n, -16n], [148n, 8n, 7n, 8n, 0n, 0n]) === null)
                                                                                                                                                                                                                                                                                                              ? xaBeX64InsRbpBelowP([148n, 8n, 7n, 5n, 0n, -16n], -8n)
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
  return xaBeX64SelftestC18([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc,
    m4bPr,
    m4bMod,
    m4bRes,
    m4bIrs,
    m4bAlIr,
    m4bFlIr,
    m4bSyIr,
    m4bOk,
    shFr,
    shVm,
    shLm,
    shIr,
    shOk,
    limOk,
    sxVm,
    sxLm,
    sxL64,
    sxL32,
    sxL8,
    sxS64,
    sxS32,
    sxS8,
    sxRbp,
    sxR13,
    sxRsp,
    sxR12,
    sxD16,
    sxSd16,
    sxOk,
    r3NogcOk,
    r3Src,
    r3Pr,
    r3Mod,
    r3FnMap,
    r3Res,
    r3Irs,
    r3ClzIr,
    r3SelIr,
    r3LoadIr,
    r3BswIr,
    r3MemIr,
    selVm,
    selLmC,
    selCAlias,
    selTAlias,
    selFAlias,
    selStrC,
    clzAlias,
    r3Ok,
    r4eSrc,
    r4ePr,
    r4eMod,
    r4eRes,
    r4eIrs,
    r4eMcpIr,
    r4eCloIr,
    r4eOk,
    abiF64str,
    r5Src,
    r5Pr,
    r5Mod,
    r5Res,
    r5Irs,
    r5OpsIr,
    r5F64Ir,
    r5CrIr,
    tcAuwIdx,
    tcMvcIdx,
    tcMvmIdx,
    wbOnlyPr,
    wbOnlyRefs,
    r5Cmp0,
    r5Ok,
    bjPr,
    bjMod,
    bjFmap,
    bjRes,
    bjIr,
    biAndOk,
    biBjOk,
    flPeep,
    liveFlags,
    zeroLive,
    jumpDead,
    zeroJump,
    zeroDead,
    removedSink,
    zeroThroughO2,
    testAfterNop,
    testThroughO2,
    testO2Tail,
    leaCopy,
    leaLive,
    pInv,
    pDmv,
    pAdd,
    sxSpVm,
    sxSpLm,
    sxSpFr,
    sxSpSt,
    sxSpLd,
    advOk,
    p2Src,
    p2Pr,
    p2Mod,
    p2Res,
    p2Irs,
    p2Cs,
    p2Sl,
    p2Ng,
    p2DupCmp,
    p2Lr,
    p2Lv,
    p2FwdIr,
    p2LoopIr,
    p2DblMov,
    p2DblLea,
    p2Boom5,
    p2Jmps,
    p2RiprR11,
    p2RiprMv11,
    p2RiprChain11,
    p2RiprJc,
    p2RiprJitMv,
    p2RiprJitCh,
    p2SetccLive,
    p2SibSt,
    p2OvlSt,
    p2SibEsc,
    p2MvTcst,
    p2SwDropEt,
    p2RiprPeep11,
    p2DropInv,
    p2SvOnlyM,
    p2DdbRes,
    p2DdbAddr,
    p2DdbRip17,
    p2DdbQuad47,
    p2DdbCyc3,
    p2DdbAlign,
    p2JtblNostatic,
    p2CcwRax,
    p2ExtTg,
    p2FxguardConst,
    peep2Ok
  ]);
}

/** Continuation #17 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks. */
export function xaBeX64SelftestC18(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = al_vec_ref(s, 86n);
  const m4bMod = al_vec_ref(s, 87n);
  const m4bRes = al_vec_ref(s, 88n);
  const m4bIrs = al_vec_ref(s, 89n);
  const m4bAlIr = al_vec_ref(s, 90n);
  const m4bFlIr = al_vec_ref(s, 91n);
  const m4bSyIr = al_vec_ref(s, 92n);
  const m4bOk = al_vec_ref(s, 93n);
  const shFr = al_vec_ref(s, 94n);
  const shVm = al_vec_ref(s, 95n);
  const shLm = al_vec_ref(s, 96n);
  const shIr = al_vec_ref(s, 97n);
  const shOk = al_vec_ref(s, 98n);
  const limOk = al_vec_ref(s, 99n);
  const sxVm = al_vec_ref(s, 100n);
  const sxLm = al_vec_ref(s, 101n);
  const sxL64 = al_vec_ref(s, 102n);
  const sxL32 = al_vec_ref(s, 103n);
  const sxL8 = al_vec_ref(s, 104n);
  const sxS64 = al_vec_ref(s, 105n);
  const sxS32 = al_vec_ref(s, 106n);
  const sxS8 = al_vec_ref(s, 107n);
  const sxRbp = al_vec_ref(s, 108n);
  const sxR13 = al_vec_ref(s, 109n);
  const sxRsp = al_vec_ref(s, 110n);
  const sxR12 = al_vec_ref(s, 111n);
  const sxD16 = al_vec_ref(s, 112n);
  const sxSd16 = al_vec_ref(s, 113n);
  const sxOk = al_vec_ref(s, 114n);
  const r3NogcOk = al_vec_ref(s, 115n);
  const r3Src = al_vec_ref(s, 116n);
  const r3Pr = al_vec_ref(s, 117n);
  const r3Mod = al_vec_ref(s, 118n);
  const r3FnMap = al_vec_ref(s, 119n);
  const r3Res = al_vec_ref(s, 120n);
  const r3Irs = al_vec_ref(s, 121n);
  const r3ClzIr = al_vec_ref(s, 122n);
  const r3SelIr = al_vec_ref(s, 123n);
  const r3LoadIr = al_vec_ref(s, 124n);
  const r3BswIr = al_vec_ref(s, 125n);
  const r3MemIr = al_vec_ref(s, 126n);
  const selVm = al_vec_ref(s, 127n);
  const selLmC = al_vec_ref(s, 128n);
  const selCAlias = al_vec_ref(s, 129n);
  const selTAlias = al_vec_ref(s, 130n);
  const selFAlias = al_vec_ref(s, 131n);
  const selStrC = al_vec_ref(s, 132n);
  const clzAlias = al_vec_ref(s, 133n);
  const r3Ok = al_vec_ref(s, 134n);
  const r4eSrc = al_vec_ref(s, 135n);
  const r4ePr = al_vec_ref(s, 136n);
  const r4eMod = al_vec_ref(s, 137n);
  const r4eRes = al_vec_ref(s, 138n);
  const r4eIrs = al_vec_ref(s, 139n);
  const r4eMcpIr = al_vec_ref(s, 140n);
  const r4eCloIr = al_vec_ref(s, 141n);
  const r4eOk = al_vec_ref(s, 142n);
  const abiF64str = al_vec_ref(s, 143n);
  const r5Src = al_vec_ref(s, 144n);
  const r5Pr = al_vec_ref(s, 145n);
  const r5Mod = al_vec_ref(s, 146n);
  const r5Res = al_vec_ref(s, 147n);
  const r5Irs = al_vec_ref(s, 148n);
  const r5OpsIr = al_vec_ref(s, 149n);
  const r5F64Ir = al_vec_ref(s, 150n);
  const r5CrIr = al_vec_ref(s, 151n);
  const tcAuwIdx = al_vec_ref(s, 152n);
  const tcMvcIdx = al_vec_ref(s, 153n);
  const tcMvmIdx = al_vec_ref(s, 154n);
  const wbOnlyPr = al_vec_ref(s, 155n);
  const wbOnlyRefs = al_vec_ref(s, 156n);
  const r5Cmp0 = al_vec_ref(s, 157n);
  const r5Ok = al_vec_ref(s, 158n);
  const bjPr = al_vec_ref(s, 159n);
  const bjMod = al_vec_ref(s, 160n);
  const bjFmap = al_vec_ref(s, 161n);
  const bjRes = al_vec_ref(s, 162n);
  const bjIr = al_vec_ref(s, 163n);
  const biAndOk = al_vec_ref(s, 164n);
  const biBjOk = al_vec_ref(s, 165n);
  const flPeep = al_vec_ref(s, 166n);
  const liveFlags = al_vec_ref(s, 167n);
  const zeroLive = al_vec_ref(s, 168n);
  const jumpDead = al_vec_ref(s, 169n);
  const zeroJump = al_vec_ref(s, 170n);
  const zeroDead = al_vec_ref(s, 171n);
  const removedSink = al_vec_ref(s, 172n);
  const zeroThroughO2 = al_vec_ref(s, 173n);
  const testAfterNop = al_vec_ref(s, 174n);
  const testThroughO2 = al_vec_ref(s, 175n);
  const testO2Tail = al_vec_ref(s, 176n);
  const leaCopy = al_vec_ref(s, 177n);
  const leaLive = al_vec_ref(s, 178n);
  const pInv = al_vec_ref(s, 179n);
  const pDmv = al_vec_ref(s, 180n);
  const pAdd = al_vec_ref(s, 181n);
  const sxSpVm = al_vec_ref(s, 182n);
  const sxSpLm = al_vec_ref(s, 183n);
  const sxSpFr = al_vec_ref(s, 184n);
  const sxSpSt = al_vec_ref(s, 185n);
  const sxSpLd = al_vec_ref(s, 186n);
  const advOk = al_vec_ref(s, 187n);
  const p2Src = al_vec_ref(s, 188n);
  const p2Pr = al_vec_ref(s, 189n);
  const p2Mod = al_vec_ref(s, 190n);
  const p2Res = al_vec_ref(s, 191n);
  const p2Irs = al_vec_ref(s, 192n);
  const p2Cs = al_vec_ref(s, 193n);
  const p2Sl = al_vec_ref(s, 194n);
  const p2Ng = al_vec_ref(s, 195n);
  const p2DupCmp = al_vec_ref(s, 196n);
  const p2Lr = al_vec_ref(s, 197n);
  const p2Lv = al_vec_ref(s, 198n);
  const p2FwdIr = al_vec_ref(s, 199n);
  const p2LoopIr = al_vec_ref(s, 200n);
  const p2DblMov = al_vec_ref(s, 201n);
  const p2DblLea = al_vec_ref(s, 202n);
  const p2Boom5 = al_vec_ref(s, 203n);
  const p2Jmps = al_vec_ref(s, 204n);
  const p2RiprR11 = al_vec_ref(s, 205n);
  const p2RiprMv11 = al_vec_ref(s, 206n);
  const p2RiprChain11 = al_vec_ref(s, 207n);
  const p2RiprJc = al_vec_ref(s, 208n);
  const p2RiprJitMv = al_vec_ref(s, 209n);
  const p2RiprJitCh = al_vec_ref(s, 210n);
  const p2SetccLive = al_vec_ref(s, 211n);
  const p2SibSt = al_vec_ref(s, 212n);
  const p2OvlSt = al_vec_ref(s, 213n);
  const p2SibEsc = al_vec_ref(s, 214n);
  const p2MvTcst = al_vec_ref(s, 215n);
  const p2SwDropEt = al_vec_ref(s, 216n);
  const p2RiprPeep11 = al_vec_ref(s, 217n);
  const p2DropInv = al_vec_ref(s, 218n);
  const p2SvOnlyM = al_vec_ref(s, 219n);
  const p2DdbRes = al_vec_ref(s, 220n);
  const p2DdbAddr = al_vec_ref(s, 221n);
  const p2DdbRip17 = al_vec_ref(s, 222n);
  const p2DdbQuad47 = al_vec_ref(s, 223n);
  const p2DdbCyc3 = al_vec_ref(s, 224n);
  const p2DdbAlign = al_vec_ref(s, 225n);
  const p2JtblNostatic = al_vec_ref(s, 226n);
  const p2CcwRax = al_vec_ref(s, 227n);
  const p2ExtTg = al_vec_ref(s, 228n);
  const p2FxguardConst = al_vec_ref(s, 229n);
  const peep2Ok = al_vec_ref(s, 230n);
  const r2St = xaBeX64R2Selftest();
  const r2Ok = al_eq(r2St, true);
  const cg3St = xaBeX64Cg3Selftest();
  const cg3Ok = al_eq(cg3St, true);
  const lepSt = xaBeX64LoadExtraParams(true, null, sxSpFr, [null, null, cmod0]);
  const lepOk = xaBeX64IrHasExactOpP(nth(0n, lepSt), [150n, 200n, 0n]);
  const rawOk = (
    al_truthy(lepOk)
      ? (al_truthy(xaBeX64RawStrAlignOkP(24n)) ? xaBeX64BcloAlignOkP() : null)
      : null
  );
  const jitRes = xaBeX64JitSelftest(cmod0);
  const jitOk = al_eq(jitRes, true);
  const simdSt = xaBeX64SimdSelftest();
  const simdOk = al_eq(simdSt, true);
  const sgSt = xaBeX64GuardSelftest(cmod0);
  const sgOk = al_eq(sgSt, true);
  const ssSt = xaBeX64SteadySelftest(cmod0);
  const ssOk = al_eq(ssSt, true);
  const allOk = (
    al_truthy(abiOk)
      ? (
        al_truthy(parsedOk)
          ? (
            al_truthy(fullOk)
              ? (
                al_truthy(fastOk)
                  ? (
                    al_truthy(m3Checks)
                      ? (
                        al_truthy(peepOk)
                          ? (
                            al_truthy(vbOk)
                              ? (
                                al_truthy(csOk)
                                  ? (
                                    al_truthy(parLblOk)
                                      ? (
                                        al_truthy(negOk)
                                          ? (
                                            al_truthy(h2Ok)
                                              ? (
                                                al_truthy(selfCountedOk)
                                                  ? (
                                                    al_truthy(privOk)
                                                      ? (
                                                        al_truthy(m4bOk)
                                                          ? (
                                                            al_truthy(shOk)
                                                              ? (
                                                                al_truthy(limOk)
                                                                  ? (
                                                                    al_truthy(sxOk)
                                                                      ? (
                                                                        al_truthy(r3Ok)
                                                                          ? (
                                                                            al_truthy(r4eOk)
                                                                              ? (
                                                                                al_truthy(r5Ok)
                                                                                  ? (
                                                                                    al_truthy(advOk)
                                                                                      ? (
                                                                                        al_truthy(peep2Ok)
                                                                                          ? (
                                                                                            al_truthy(r2Ok)
                                                                                              ? (
                                                                                                al_truthy(cg3Ok)
                                                                                                  ? (
                                                                                                    al_truthy(rawOk)
                                                                                                      ? (al_truthy(jitOk) ? (al_truthy(simdOk) ? (al_truthy(sgOk) ? ssOk : null) : null) : null)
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
          )
          : null
      )
      : null
  );
  return xaBeX64SelftestC19([
    _jtblMaskCheck,
    abiVec,
    abiCons,
    abiFxadd,
    abiVsum,
    abiAuw,
    abiSelf,
    abiUnk,
    abiSchk,
    abiSrstr,
    abiSrsym,
    abiMgsr,
    abiSreq,
    abiNump,
    abiV2i,
    abiI2v,
    abiFbox,
    abiRst,
    abiRsp,
    abiRdl,
    abiRmb,
    abiPar,
    abiFut,
    abiFrc,
    abiSpw,
    abiSnd,
    abiRcv,
    abiRtm,
    abiMon,
    abiPmp,
    abiPmv,
    abiPfd,
    abiHmc,
    hijackFm,
    abiOk,
    airSrc,
    pr,
    parsedOk,
    modIr,
    fnLblMap,
    cmod0,
    resFull,
    resFast,
    fullOk,
    fastOk,
    m3Ir,
    arithIr,
    simdIr,
    leafIr,
    selfGcIr,
    m3Checks,
    peepOk,
    vbSrc,
    vbPr,
    vbRes,
    vbOk,
    csSrc,
    csPr,
    csFn0,
    csBlk0,
    csInsts,
    csFn1,
    csResFull,
    csResFast,
    csOk,
    parCmod,
    parLblOk,
    negChk,
    negOk,
    h2Src,
    h2Pr,
    h2Opt,
    h2Res,
    h2Ok,
    selfCountedOk,
    privSrc,
    privPr,
    privMod,
    privNoprivErr,
    privResFull,
    privResFast,
    privIrFull,
    privIrFast,
    privOk,
    m4bSysOk,
    m4bSrc,
    m4bPr,
    m4bMod,
    m4bRes,
    m4bIrs,
    m4bAlIr,
    m4bFlIr,
    m4bSyIr,
    m4bOk,
    shFr,
    shVm,
    shLm,
    shIr,
    shOk,
    limOk,
    sxVm,
    sxLm,
    sxL64,
    sxL32,
    sxL8,
    sxS64,
    sxS32,
    sxS8,
    sxRbp,
    sxR13,
    sxRsp,
    sxR12,
    sxD16,
    sxSd16,
    sxOk,
    r3NogcOk,
    r3Src,
    r3Pr,
    r3Mod,
    r3FnMap,
    r3Res,
    r3Irs,
    r3ClzIr,
    r3SelIr,
    r3LoadIr,
    r3BswIr,
    r3MemIr,
    selVm,
    selLmC,
    selCAlias,
    selTAlias,
    selFAlias,
    selStrC,
    clzAlias,
    r3Ok,
    r4eSrc,
    r4ePr,
    r4eMod,
    r4eRes,
    r4eIrs,
    r4eMcpIr,
    r4eCloIr,
    r4eOk,
    abiF64str,
    r5Src,
    r5Pr,
    r5Mod,
    r5Res,
    r5Irs,
    r5OpsIr,
    r5F64Ir,
    r5CrIr,
    tcAuwIdx,
    tcMvcIdx,
    tcMvmIdx,
    wbOnlyPr,
    wbOnlyRefs,
    r5Cmp0,
    r5Ok,
    bjPr,
    bjMod,
    bjFmap,
    bjRes,
    bjIr,
    biAndOk,
    biBjOk,
    flPeep,
    liveFlags,
    zeroLive,
    jumpDead,
    zeroJump,
    zeroDead,
    removedSink,
    zeroThroughO2,
    testAfterNop,
    testThroughO2,
    testO2Tail,
    leaCopy,
    leaLive,
    pInv,
    pDmv,
    pAdd,
    sxSpVm,
    sxSpLm,
    sxSpFr,
    sxSpSt,
    sxSpLd,
    advOk,
    p2Src,
    p2Pr,
    p2Mod,
    p2Res,
    p2Irs,
    p2Cs,
    p2Sl,
    p2Ng,
    p2DupCmp,
    p2Lr,
    p2Lv,
    p2FwdIr,
    p2LoopIr,
    p2DblMov,
    p2DblLea,
    p2Boom5,
    p2Jmps,
    p2RiprR11,
    p2RiprMv11,
    p2RiprChain11,
    p2RiprJc,
    p2RiprJitMv,
    p2RiprJitCh,
    p2SetccLive,
    p2SibSt,
    p2OvlSt,
    p2SibEsc,
    p2MvTcst,
    p2SwDropEt,
    p2RiprPeep11,
    p2DropInv,
    p2SvOnlyM,
    p2DdbRes,
    p2DdbAddr,
    p2DdbRip17,
    p2DdbQuad47,
    p2DdbCyc3,
    p2DdbAlign,
    p2JtblNostatic,
    p2CcwRax,
    p2ExtTg,
    p2FxguardConst,
    peep2Ok,
    r2St,
    r2Ok,
    cg3St,
    cg3Ok,
    lepSt,
    lepOk,
    rawOk,
    jitRes,
    jitOk,
    simdSt,
    simdOk,
    sgSt,
    sgOk,
    ssSt,
    ssOk,
    allOk
  ]);
}

/** Final continuation of `xa-be-x64-selftest`: unpacks the full state vec and returns the combined check report. */
export function xaBeX64SelftestC19(s: unknown): unknown {
  const _jtblMaskCheck = al_vec_ref(s, 0n);
  const abiVec = al_vec_ref(s, 1n);
  const abiCons = al_vec_ref(s, 2n);
  const abiFxadd = al_vec_ref(s, 3n);
  const abiVsum = al_vec_ref(s, 4n);
  const abiAuw = al_vec_ref(s, 5n);
  const abiSelf = al_vec_ref(s, 6n);
  const abiUnk = al_vec_ref(s, 7n);
  const abiSchk = al_vec_ref(s, 8n);
  const abiSrstr = al_vec_ref(s, 9n);
  const abiSrsym = al_vec_ref(s, 10n);
  const abiMgsr = al_vec_ref(s, 11n);
  const abiSreq = al_vec_ref(s, 12n);
  const abiNump = al_vec_ref(s, 13n);
  const abiV2i = al_vec_ref(s, 14n);
  const abiI2v = al_vec_ref(s, 15n);
  const abiFbox = al_vec_ref(s, 16n);
  const abiRst = al_vec_ref(s, 17n);
  const abiRsp = al_vec_ref(s, 18n);
  const abiRdl = al_vec_ref(s, 19n);
  const abiRmb = al_vec_ref(s, 20n);
  const abiPar = al_vec_ref(s, 21n);
  const abiFut = al_vec_ref(s, 22n);
  const abiFrc = al_vec_ref(s, 23n);
  const abiSpw = al_vec_ref(s, 24n);
  const abiSnd = al_vec_ref(s, 25n);
  const abiRcv = al_vec_ref(s, 26n);
  const abiRtm = al_vec_ref(s, 27n);
  const abiMon = al_vec_ref(s, 28n);
  const abiPmp = al_vec_ref(s, 29n);
  const abiPmv = al_vec_ref(s, 30n);
  const abiPfd = al_vec_ref(s, 31n);
  const abiHmc = al_vec_ref(s, 32n);
  const hijackFm = al_vec_ref(s, 33n);
  const abiOk = al_vec_ref(s, 34n);
  const airSrc = al_vec_ref(s, 35n);
  const pr = al_vec_ref(s, 36n);
  const parsedOk = al_vec_ref(s, 37n);
  const modIr = al_vec_ref(s, 38n);
  const fnLblMap = al_vec_ref(s, 39n);
  const cmod0 = al_vec_ref(s, 40n);
  const resFull = al_vec_ref(s, 41n);
  const resFast = al_vec_ref(s, 42n);
  const fullOk = al_vec_ref(s, 43n);
  const fastOk = al_vec_ref(s, 44n);
  const m3Ir = al_vec_ref(s, 45n);
  const arithIr = al_vec_ref(s, 46n);
  const simdIr = al_vec_ref(s, 47n);
  const leafIr = al_vec_ref(s, 48n);
  const selfGcIr = al_vec_ref(s, 49n);
  const m3Checks = al_vec_ref(s, 50n);
  const peepOk = al_vec_ref(s, 51n);
  const vbSrc = al_vec_ref(s, 52n);
  const vbPr = al_vec_ref(s, 53n);
  const vbRes = al_vec_ref(s, 54n);
  const vbOk = al_vec_ref(s, 55n);
  const csSrc = al_vec_ref(s, 56n);
  const csPr = al_vec_ref(s, 57n);
  const csFn0 = al_vec_ref(s, 58n);
  const csBlk0 = al_vec_ref(s, 59n);
  const csInsts = al_vec_ref(s, 60n);
  const csFn1 = al_vec_ref(s, 61n);
  const csResFull = al_vec_ref(s, 62n);
  const csResFast = al_vec_ref(s, 63n);
  const csOk = al_vec_ref(s, 64n);
  const parCmod = al_vec_ref(s, 65n);
  const parLblOk = al_vec_ref(s, 66n);
  const negChk = al_vec_ref(s, 67n);
  const negOk = al_vec_ref(s, 68n);
  const h2Src = al_vec_ref(s, 69n);
  const h2Pr = al_vec_ref(s, 70n);
  const h2Opt = al_vec_ref(s, 71n);
  const h2Res = al_vec_ref(s, 72n);
  const h2Ok = al_vec_ref(s, 73n);
  const selfCountedOk = al_vec_ref(s, 74n);
  const privSrc = al_vec_ref(s, 75n);
  const privPr = al_vec_ref(s, 76n);
  const privMod = al_vec_ref(s, 77n);
  const privNoprivErr = al_vec_ref(s, 78n);
  const privResFull = al_vec_ref(s, 79n);
  const privResFast = al_vec_ref(s, 80n);
  const privIrFull = al_vec_ref(s, 81n);
  const privIrFast = al_vec_ref(s, 82n);
  const privOk = al_vec_ref(s, 83n);
  const m4bSysOk = al_vec_ref(s, 84n);
  const m4bSrc = al_vec_ref(s, 85n);
  const m4bPr = al_vec_ref(s, 86n);
  const m4bMod = al_vec_ref(s, 87n);
  const m4bRes = al_vec_ref(s, 88n);
  const m4bIrs = al_vec_ref(s, 89n);
  const m4bAlIr = al_vec_ref(s, 90n);
  const m4bFlIr = al_vec_ref(s, 91n);
  const m4bSyIr = al_vec_ref(s, 92n);
  const m4bOk = al_vec_ref(s, 93n);
  const shFr = al_vec_ref(s, 94n);
  const shVm = al_vec_ref(s, 95n);
  const shLm = al_vec_ref(s, 96n);
  const shIr = al_vec_ref(s, 97n);
  const shOk = al_vec_ref(s, 98n);
  const limOk = al_vec_ref(s, 99n);
  const sxVm = al_vec_ref(s, 100n);
  const sxLm = al_vec_ref(s, 101n);
  const sxL64 = al_vec_ref(s, 102n);
  const sxL32 = al_vec_ref(s, 103n);
  const sxL8 = al_vec_ref(s, 104n);
  const sxS64 = al_vec_ref(s, 105n);
  const sxS32 = al_vec_ref(s, 106n);
  const sxS8 = al_vec_ref(s, 107n);
  const sxRbp = al_vec_ref(s, 108n);
  const sxR13 = al_vec_ref(s, 109n);
  const sxRsp = al_vec_ref(s, 110n);
  const sxR12 = al_vec_ref(s, 111n);
  const sxD16 = al_vec_ref(s, 112n);
  const sxSd16 = al_vec_ref(s, 113n);
  const sxOk = al_vec_ref(s, 114n);
  const r3NogcOk = al_vec_ref(s, 115n);
  const r3Src = al_vec_ref(s, 116n);
  const r3Pr = al_vec_ref(s, 117n);
  const r3Mod = al_vec_ref(s, 118n);
  const r3FnMap = al_vec_ref(s, 119n);
  const r3Res = al_vec_ref(s, 120n);
  const r3Irs = al_vec_ref(s, 121n);
  const r3ClzIr = al_vec_ref(s, 122n);
  const r3SelIr = al_vec_ref(s, 123n);
  const r3LoadIr = al_vec_ref(s, 124n);
  const r3BswIr = al_vec_ref(s, 125n);
  const r3MemIr = al_vec_ref(s, 126n);
  const selVm = al_vec_ref(s, 127n);
  const selLmC = al_vec_ref(s, 128n);
  const selCAlias = al_vec_ref(s, 129n);
  const selTAlias = al_vec_ref(s, 130n);
  const selFAlias = al_vec_ref(s, 131n);
  const selStrC = al_vec_ref(s, 132n);
  const clzAlias = al_vec_ref(s, 133n);
  const r3Ok = al_vec_ref(s, 134n);
  const r4eSrc = al_vec_ref(s, 135n);
  const r4ePr = al_vec_ref(s, 136n);
  const r4eMod = al_vec_ref(s, 137n);
  const r4eRes = al_vec_ref(s, 138n);
  const r4eIrs = al_vec_ref(s, 139n);
  const r4eMcpIr = al_vec_ref(s, 140n);
  const r4eCloIr = al_vec_ref(s, 141n);
  const r4eOk = al_vec_ref(s, 142n);
  const abiF64str = al_vec_ref(s, 143n);
  const r5Src = al_vec_ref(s, 144n);
  const r5Pr = al_vec_ref(s, 145n);
  const r5Mod = al_vec_ref(s, 146n);
  const r5Res = al_vec_ref(s, 147n);
  const r5Irs = al_vec_ref(s, 148n);
  const r5OpsIr = al_vec_ref(s, 149n);
  const r5F64Ir = al_vec_ref(s, 150n);
  const r5CrIr = al_vec_ref(s, 151n);
  const tcAuwIdx = al_vec_ref(s, 152n);
  const tcMvcIdx = al_vec_ref(s, 153n);
  const tcMvmIdx = al_vec_ref(s, 154n);
  const wbOnlyPr = al_vec_ref(s, 155n);
  const wbOnlyRefs = al_vec_ref(s, 156n);
  const r5Cmp0 = al_vec_ref(s, 157n);
  const r5Ok = al_vec_ref(s, 158n);
  const bjPr = al_vec_ref(s, 159n);
  const bjMod = al_vec_ref(s, 160n);
  const bjFmap = al_vec_ref(s, 161n);
  const bjRes = al_vec_ref(s, 162n);
  const bjIr = al_vec_ref(s, 163n);
  const biAndOk = al_vec_ref(s, 164n);
  const biBjOk = al_vec_ref(s, 165n);
  const flPeep = al_vec_ref(s, 166n);
  const liveFlags = al_vec_ref(s, 167n);
  const zeroLive = al_vec_ref(s, 168n);
  const jumpDead = al_vec_ref(s, 169n);
  const zeroJump = al_vec_ref(s, 170n);
  const zeroDead = al_vec_ref(s, 171n);
  const removedSink = al_vec_ref(s, 172n);
  const zeroThroughO2 = al_vec_ref(s, 173n);
  const testAfterNop = al_vec_ref(s, 174n);
  const testThroughO2 = al_vec_ref(s, 175n);
  const testO2Tail = al_vec_ref(s, 176n);
  const leaCopy = al_vec_ref(s, 177n);
  const leaLive = al_vec_ref(s, 178n);
  const pInv = al_vec_ref(s, 179n);
  const pDmv = al_vec_ref(s, 180n);
  const pAdd = al_vec_ref(s, 181n);
  const sxSpVm = al_vec_ref(s, 182n);
  const sxSpLm = al_vec_ref(s, 183n);
  const sxSpFr = al_vec_ref(s, 184n);
  const sxSpSt = al_vec_ref(s, 185n);
  const sxSpLd = al_vec_ref(s, 186n);
  const advOk = al_vec_ref(s, 187n);
  const p2Src = al_vec_ref(s, 188n);
  const p2Pr = al_vec_ref(s, 189n);
  const p2Mod = al_vec_ref(s, 190n);
  const p2Res = al_vec_ref(s, 191n);
  const p2Irs = al_vec_ref(s, 192n);
  const p2Cs = al_vec_ref(s, 193n);
  const p2Sl = al_vec_ref(s, 194n);
  const p2Ng = al_vec_ref(s, 195n);
  const p2DupCmp = al_vec_ref(s, 196n);
  const p2Lr = al_vec_ref(s, 197n);
  const p2Lv = al_vec_ref(s, 198n);
  const p2FwdIr = al_vec_ref(s, 199n);
  const p2LoopIr = al_vec_ref(s, 200n);
  const p2DblMov = al_vec_ref(s, 201n);
  const p2DblLea = al_vec_ref(s, 202n);
  const p2Boom5 = al_vec_ref(s, 203n);
  const p2Jmps = al_vec_ref(s, 204n);
  const p2RiprR11 = al_vec_ref(s, 205n);
  const p2RiprMv11 = al_vec_ref(s, 206n);
  const p2RiprChain11 = al_vec_ref(s, 207n);
  const p2RiprJc = al_vec_ref(s, 208n);
  const p2RiprJitMv = al_vec_ref(s, 209n);
  const p2RiprJitCh = al_vec_ref(s, 210n);
  const p2SetccLive = al_vec_ref(s, 211n);
  const p2SibSt = al_vec_ref(s, 212n);
  const p2OvlSt = al_vec_ref(s, 213n);
  const p2SibEsc = al_vec_ref(s, 214n);
  const p2MvTcst = al_vec_ref(s, 215n);
  const p2SwDropEt = al_vec_ref(s, 216n);
  const p2RiprPeep11 = al_vec_ref(s, 217n);
  const p2DropInv = al_vec_ref(s, 218n);
  const p2SvOnlyM = al_vec_ref(s, 219n);
  const p2DdbRes = al_vec_ref(s, 220n);
  const p2DdbAddr = al_vec_ref(s, 221n);
  const p2DdbRip17 = al_vec_ref(s, 222n);
  const p2DdbQuad47 = al_vec_ref(s, 223n);
  const p2DdbCyc3 = al_vec_ref(s, 224n);
  const p2DdbAlign = al_vec_ref(s, 225n);
  const p2JtblNostatic = al_vec_ref(s, 226n);
  const p2CcwRax = al_vec_ref(s, 227n);
  const p2ExtTg = al_vec_ref(s, 228n);
  const p2FxguardConst = al_vec_ref(s, 229n);
  const peep2Ok = al_vec_ref(s, 230n);
  const r2St = al_vec_ref(s, 231n);
  const r2Ok = al_vec_ref(s, 232n);
  const cg3St = al_vec_ref(s, 233n);
  const cg3Ok = al_vec_ref(s, 234n);
  const lepSt = al_vec_ref(s, 235n);
  const lepOk = al_vec_ref(s, 236n);
  const rawOk = al_vec_ref(s, 237n);
  const jitRes = al_vec_ref(s, 238n);
  const jitOk = al_vec_ref(s, 239n);
  const simdSt = al_vec_ref(s, 240n);
  const simdOk = al_vec_ref(s, 241n);
  const sgSt = al_vec_ref(s, 242n);
  const sgOk = al_vec_ref(s, 243n);
  const ssSt = al_vec_ref(s, 244n);
  const ssOk = al_vec_ref(s, 245n);
  const allOk = al_vec_ref(s, 246n);
  if (al_truthy(allOk)) {
    return xaAirOk(
      [
        sym("abi"),
        abiOk,
        sym("full"),
        fullOk,
        sym("fast"),
        fastOk,
        sym("m3"),
        m3Checks,
        sym("peephole"),
        peepOk,
        sym("val-bits"),
        vbOk,
        sym("clo-self"),
        csOk,
        sym("par-lbl"),
        parLblOk,
        sym("neg-caught"),
        negOk,
        sym("h2-big-shift"),
        h2Ok,
        sym("priv"),
        privOk,
        sym("m4b"),
        m4bOk,
        sym("shift-clobber"),
        shOk,
        sym("limits"),
        limOk,
        sym("sib-loadx-storex"),
        sxOk,
        sym("r3"),
        r3Ok,
        sym("r4e"),
        r4eOk,
        sym("r5"),
        r5Ok,
        sym("peep2"),
        peep2Ok,
        sym("r2"),
        r2Ok,
        sym("cg3"),
        cg3Ok,
        sym("raw-data"),
        rawOk,
        sym("jit"),
        jitOk,
        sym("simd"),
        simdOk,
        sym("stack-guard"),
        sgOk,
        sym("steady"),
        ssOk,
        sym("n-funcs"),
        (al_truthy(fullOk) ? xaListLen(nth(0n, tail(resFull))) : 0n)
      ]
    );
  } else {
    return xaAirErr(
      [
        sym("abi"),
        abiOk,
        sym("parsed"),
        (al_truthy(parsedOk) ? true : tail(pr)),
        sym("full"),
        (al_truthy(xaAirErrP(resFull)) ? tail(resFull) : fullOk),
        sym("fast"),
        (al_truthy(xaAirErrP(resFast)) ? tail(resFast) : fastOk),
        sym("m3"),
        m3Checks,
        sym("peephole"),
        peepOk,
        sym("val-bits"),
        (al_truthy(xaAirErrP(vbRes)) ? tail(vbRes) : vbOk),
        sym("clo-self"),
        (al_truthy(xaAirErrP(csResFull)) ? tail(csResFull) : csOk),
        sym("par-lbl"),
        parLblOk,
        sym("neg-caught"),
        negOk,
        sym("h2-big-shift"),
        (al_truthy(xaAirErrP(h2Res)) ? tail(h2Res) : h2Ok),
        sym("priv"),
        (al_truthy(xaAirErrP(privResFull)) ? tail(privResFull) : privOk),
        sym("m4b"),
        (al_truthy(xaAirErrP(m4bRes)) ? tail(m4bRes) : (al_truthy(m4bOk) ? true : [
          sym("sys"),
          m4bSysOk,
          sym("al18"),
          xaBeX64IrHasOpP(m4bAlIr, 18n),
          sym("al14"),
          xaBeX64IrHasOpP(m4bAlIr, 14n),
          sym("alchk"),
          xaBeX64CheckIrOpts(m4bAlIr, null, 0n, true),
          sym("fl18"),
          xaBeX64IrHasOpP(m4bFlIr, 18n),
          sym("flchk"),
          xaBeX64CheckIrOpts(m4bFlIr, null, 0n, true),
          sym("sy53"),
          xaBeX64IrHasOpP(m4bSyIr, 53n),
          sym("sychk"),
          xaBeX64CheckIrOpts(m4bSyIr, null, 0n, true)
        ])),
        sym("shift-clobber"),
        shOk,
        sym("limits"),
        limOk,
        sym("sib-loadx-storex"),
        [
          sym("l64"),
          xaBeX64IrHasExactOpP(sxL64, [44n, 2n, 0n, 1n]),
          sym("l64len"),
          xaListLen(sxL64),
          sym("l32"),
          xaBeX64IrHasExactOpP(sxL32, [120n, 2n, 0n, 1n]),
          sym("l32sh"),
          xaBeX64IrCountOp(sxL32, 34n, 0n),
          sym("l32sa"),
          xaBeX64IrCountOp(sxL32, 36n, 0n),
          sym("l8"),
          xaBeX64IrHasExactOpP(sxL8, [40n, 2n, 0n, 1n]),
          sym("s64"),
          xaBeX64IrHasExactOpP(sxS64, [45n, 0n, 1n, 2n]),
          sym("s32"),
          xaBeX64IrHasExactOpP(sxS32, [43n, 0n, 1n, 2n]),
          sym("s8"),
          xaBeX64IrHasExactOpP(sxS8, [41n, 0n, 1n, 2n]),
          sym("rbp"),
          xaBeX64IrHasExactOpP(sxRbp, [44n, 2n, 5n, 1n]),
          sym("r13"),
          xaBeX64IrHasExactOpP(sxR13, [44n, 2n, 13n, 1n]),
          sym("rsp"),
          [
            al_bool((!(al_truthy(xaBeX64IrHasOpP(sxRsp, 44n))))),
            xaBeX64IrHasExactOpP(sxRsp, [148n, 11n, 0n, 11n, 3n, 0n])
          ],
          sym("r12"),
          [xaBeX64IrHasExactOpP(sxR12, [44n, 2n, 0n, 12n]), xaListLen(sxR12)],
          sym("d16"),
          xaBeX64IrHasExactOpP(sxD16, [44n, 2n, 0n, 1n, 16n]),
          sym("sd16"),
          xaBeX64IrHasExactOpP(sxSd16, [45n, 0n, 1n, 2n, 16n]),
          sym("chk1"),
          xaBeX64CheckIrOpts(cons([0n, "xfn_sx"], xaAppendFast(sxRbp, [[21n]])), null, 0n, true),
          sym("chk2"),
          xaBeX64CheckIrOpts(cons([0n, "xfn_sx"], xaAppendFast(sxR13, [[21n]])), null, 0n, true)
        ],
        sym("r3"),
        (al_truthy(xaAirErrP(r3Res)) ? tail(r3Res) : (al_truthy(r3Ok) ? true : [
          sym("nogc"),
          r3NogcOk,
          sym("chk"),
          xaBeX64CheckAllFnsIr(r3Irs, xaAirModFuncs(r3Mod)),
          sym("clz"),
          [xaBeX64IrHasOpP(r3ClzIr, 139n), al_bool((!(al_truthy(xaBeX64IrHasOpP(r3ClzIr, 18n)))))],
          sym("mem"),
          [
            xaBeX64IrHasExactOpP(r3MemIr, [4n, 0n, 72340172838076673n]),
            xaBeX64IrHasOpP(r3MemIr, 37n),
            xaBeX64IrHasExactOpP(r3MemIr, [3n, 7n, 0n, 0n]),
            xaBeX64IrHasOpP(r3MemIr, 39n),
            xaBeX64IrHasOpP(r3MemIr, 55n),
            xaBeX64IrHasOpP(r3MemIr, 54n)
          ],
          sym("sel"),
          [
            xaBeX64IrHasOpP(r3SelIr, 76n),
            xaBeX64IrCountOp(r3SelIr, 5n, 0n),
            al_bool((!(al_truthy(xaBeX64IrHasOpP(r3SelIr, 7n))))),
            al_bool((!(al_truthy(xaBeX64IrHasOpP(r3SelIr, 18n))))),
            xaBeX64IrHasExactOpP(selCAlias, [28n, 0n, 0n]),
            xaBeX64IrHasExactOpP(selCAlias, [76n, "ne", 0n, 1n]),
            xaBeX64IrHasExactOpP(selTAlias, [76n, "e", 1n, 11n]),
            xaBeX64IrHasExactOpP(selFAlias, [76n, "ne", 2n, 11n]),
            xaBeX64IrHasOpP(selStrC, 5n)
          ],
          sym("frameless"),
          [al_bool((!(al_truthy(xaBeX64IrHasOpP(r3LoadIr, 18n))))), xaBeX64IrHasOpP(r3BswIr, 18n)]
        ])),
        sym("r4e"),
        (al_truthy(xaAirErrP(r4eRes)) ? tail(r4eRes) : r4eOk),
        sym("r5"),
        (al_truthy(xaAirErrP(r5Res)) ? tail(r5Res) : r5Ok),
        sym("adv"),
        advOk,
        sym("self-counted"),
        selfCountedOk,
        sym("peep2"),
        (al_truthy(xaAirErrP(p2Res)) ? tail(p2Res) : peep2Ok),
        sym("r2"),
        r2St,
        sym("cg3"),
        cg3St,
        sym("raw-data"),
        rawOk,
        sym("jit"),
        jitRes,
        sym("simd"),
        simdSt,
        sym("stack-guard"),
        sgSt,
        sym("steady"),
        ssSt
      ]
    );
  }
}

/** Alien-S AIR-L test module source (part a) consumed by `xa-be-x64-selftest`. */
export function xaBeX64SelftestAirSrcA(): unknown {
  return "(air-module be_x64_test\n              (data d_str string \"hello\")\n              (data d_big bigint 123456789012345678901234567890)\n              (data d_f64 f64 3.5)\n              (data d_pair pair (1 . 2))\n              (func helper ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val val)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))\n                  (= (p ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p (i 8) a)\n                  (l.store (type val) p (i 16) g)\n                  (= (pv val) (l.tag p (i 1)))\n                  (l.store.wb (type val) pv (i 7) b)\n                  (ret pv g)))\n              (func arith_ops ((x i64) (y i64) (fx f64) (fy f64)) -> (i64)\n                (attrs (effects div trap) (caps))\n                (block entry ((x i64) (y i64) (fx f64) (fy f64))\n                  (= ((s i64) (ovf b1)) (l.add.ovf x y))\n                  (= (q i64) (l.sdiv s y))\n                  (= (r i64) (l.srem x y))\n                  (= (sh i64) (l.shl q r))\n                  (= (rt i32) (l.trunc q))\n                  (= (r32 i32) (l.trunc r))\n                  (= (rr i32) (l.rotr32 rt r32))\n                  (= (pc i64) (l.popcnt sh))\n                  (= (lz i64) (l.clz pc))\n                  (= (tz i64) (l.ctz lz))\n                  (= (has_sse2 b1) (l.cpu.has (sym sse2)))\n                  (= (fz f64) (l.fadd fx fy))\n                  (= (fm f64) (l.fma fx fy fz))\n                  (= (fs f64) (l.fsqrt fm))\n                  (= (fc b1) (l.fcmp (sym ult) fx fs))\n                  (= (f32a f32) (l.cvt.f32.f64 fx))\n                  (= (f32b f32) (l.cvt.f32.f64 fy))\n                  (= (f32m f32) (l.fma f32a f32b f32a))\n                  (= (f32s f32) (l.fsqrt f32m))\n                  (= (f32c b1) (l.fcmp (sym oeq) f32a f32s))\n                  (= (fc64 i64) (l.zext fc))\n                  (= (f32c64 i64) (l.zext f32c))\n                  (= (cboth i64) (l.or fc64 f32c64))\n                  (= (tzc i64) (l.add tz cboth))\n                  (= (rri i64) (l.zext rr))\n                  (= (tzi i64) (l.add tzc rri))\n                  (= (fi i64) (l.cvt.i64.f64 fm))\n                  (= (sel i64) (l.select ovf fi tzi))\n                  (switch sel ((i 0) (b0 sel)) ((i 1) (b1 sel)) (default (bdef sel))))\n                (block b0 ((v0 i64))\n                  (= (b0v i64) (l.add v0 (i 10)))\n                  (ret b0v))\n                (block b1 ((v1 i64))\n                  (= (b1v i64) (l.sub v1 (i 1)))\n                  (ret b1v))\n                (block bdef ((vd i64))\n                  (ret vd)))\n              (func fp10_mix ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val)) -> (val f64)\n                (attrs (effects) (caps))\n                (block entry ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val))\n                  (= (s89 f64) (l.fadd a8 a9))\n                  (= (s f64) (l.fadd a0 s89))\n                  (= (cinf val) (h.const (f inf)))\n                  (ret cinf s)))\n              (func simd_mem ((p ptr) (n i64)) -> (i64)\n                (attrs (effects read write alloc move hp sync) (caps))\n                (block entry ((p ptr) (n i64))\n                  (l.storex (type i64) p n (i 8) (i 0) (i 42))\n                  (= (lv i64) (l.loadx (type i64) p n (i 8) (i 0)))\n                  (= (c1 i32) (l.trunc (i 1)))\n                  (= (c2 i32) (l.trunc (i 2)))\n                  (= ((old32 i32) (ok b1)) (l.cas (type i32) p (i 0) c1 c2) (ord sc))\n                  (= (cnil val) (h.const nil))\n                  (= (dynp ptr) (l.alloc.fill (i 24) (i 6152) cnil))\n                  (= (dynt val) (l.tag dynp (i 1)))\n                  (= (va (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 1.5)))\n                  (= (vb (vec f64 2)) (v.load (type (vec f64 2)) dynp (i 0)))\n                  (= (vc (vec f64 2)) (v.fma va vb va))\n                  (v.store (type (vec f64 2)) dynp (i 0) vc)\n                  (= (rsum f64) (v.reduce vc))\n                  (= (c7 i32) (l.trunc (i 7)))\n                  (= (vi (vec i32 4)) (v.broadcast (type (vec i32 4)) c7))\n                  (= (vj (vec i32 4)) (v.add vi vi))\n                  (= (vceq (vec i32 4)) (v.cmpeq vj vi))\n                  (= (vcgt (vec i32 4)) (v.cmpgt vj vi))\n                  (= (msk i64) (v.movemask vceq))\n                  (= (mskg i64) (v.movemask vcgt))\n                  (= (vb32 (vec i8 16)) (v.broadcast (type (vec i8 16)) (i 32)))\n                  (= (vb0 (vec i8 16)) (v.broadcast (type (vec i8 16)) (i 0)))\n                  (= (vbg (vec i8 16)) (v.cmpgt vb32 vb0))\n                  (= (mskb i64) (v.movemask vbg))\n                  (= (ri i64) (l.cvt.i64.f64 rsum))\n                  (= (s0 i64) (l.add msk mskg))\n                  (= (s0b i64) (l.add s0 mskb))\n                  (= (s1 i64) (l.add s0b ri))\n                  (= (s2 i64) (l.add lv s1))\n                  (ret s2)))\n              (func arena_catch_mv ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps dyn))\n                (block entry ((x val) (n i64))\n                  (= cnil (h.const nil))\n                  (= ct (h.const t))\n";
}

/** Alien-S AIR-L test module source (part b) consumed by `xa-be-x64-selftest`. */
export function xaBeX64SelftestAirSrcB(): unknown {
  return "                  (= csym (h.const (sym foo)))\n                  (= cstr (h.const \"hi\"))\n                  (= cs (h.const (data d_str)))\n                  (= cb (h.const (data d_big)))\n                  (= cf (h.const (data d_f64)))\n                  (= cp (h.const (data d_pair)))\n                  (= clo0 (h.clo.new (sym helper)))\n                  (= ((r0 val) (r1 val)) (call helper cnil ct csym cstr cs cb cf))\n                  (h.arena.enter)\n                  (= (p ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p (i 8) r0)\n                  (l.store (type val) p (i 16) r1)\n                  (= (av val) (l.tag p (i 1)))\n                  (= ((e0 val) (e1 val)) (h.arena.exit av cp))\n                  (= (vv val) (call.rt (sym rt_b_vec) e0 e1))\n                  (h.catch.enter (blk hblk))\n                  (= (cv val) (call.clo clo0 e0 vv cnil ct csym cstr cs))\n                  (h.catch.exit)\n                  (ret cv))\n                (block hblk ((hv0 val) (unused1 val) (unused2 val)) (attrs handler)\n                  (ret hv0)))\n              (func tc_catch ((c val) (a0 val) (a1 val)) -> (val)\n                (attrs (effects read write alloc move hp trap div sync noreturn) (caps dyn))\n                (block entry ((c val) (a0 val) (a1 val))\n                  (= (x0 i64) (l.tc.load (type i64) (sym extra-argc)))\n                  (l.tc.store (sym mv-roots) (i 1) a0)\n                  (l.tc.store (type i64) (sym mv-count) x0)\n                  (h.catch.enter (blk hblk))\n                  (h.catch-ret a0 a1))\n                (block hblk ((hv0 val) (hv1 val)) (attrs handler)\n                  (tailcall.clo c hv0 hv1 c c c c c)))\n              (func tail_fp_target ((a f64) (b f64)) -> (f64)\n                (attrs (effects) (caps))\n                (block entry ((a f64) (b f64))\n                  (= (s f64) (l.fadd a b))\n                  (ret s)))\n              (func tail_fp_swap ((a f64) (b f64)) -> (f64)\n                (attrs (effects) (caps))\n                (block entry ((a f64) (b f64))\n                  (tailcall tail_fp_target b a)))\n              (func tail_leaf ((x i64) (y i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64) (y i64))\n                  (= (c b1) (l.lt x y))\n                  (br c tblk fblk))\n                (block tblk ()\n                  (ret x))\n                (block fblk ()\n                  (ret y)))\n              (func self_gc ((x val)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val))\n                  (= (me val) (call.rt (sym rt_b_self)))\n                  (l.store.wb (type val) x (i 7) me)\n                  (ret x)))\n              (func m3_features ((x val) (y i64) (fx f64) (fy f64)) -> (val)\n                (attrs (effects read write alloc move hp) (caps) (prof-fid 42))\n                (block entry ((x val) (y i64) (fx f64) (fy f64))\n                  (= (p1 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-total 48))\n                  (l.store (type val) p1 (i 8) x)\n                  (l.store (type val) p1 (i 16) x)\n                  (= (t1 val) (l.tag p1 (i 1)))\n                  (= (p2 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-member t))\n                  (l.store (type val) p2 (i 8) t1)\n                  (l.store (type val) p2 (i 16) t1)\n                  (= (t2 val) (l.tag p2 (i 1)))\n                  (= (clo1 val) (h.clo.new (sym tail_leaf) t1 t2))\n                  (= (w1 i64) (l.shl y (i 3)))\n                  (= (v1 val) (l.fix.word w1) (attr tag0 t))\n                  (= ((s i64) (ovf b1)) (l.add.ovf y (i 1)))\n                  (br ovf (bovf s) (bfcmp s)))\n                (block bovf ((sv i64))\n                  (= (fv val) (l.fix.word sv))\n                  (ret fv))\n                (block bfcmp ((sv2 i64))\n                  (= (fc2 b1) (l.fcmp (sym oeq) fx fy))\n                  (br fc2 (bsw x) (bdef x)))\n                (block bsw ((k val))\n                  (switch k\n                    ((i 10) (barm0 k))\n                    ((i 11) (barm1 k))\n                    ((i 12) (barm0 k))\n                    ((i 13) (barm1 k))\n                    ((i 14) (barm0 k))\n                    (default (bdef k))))\n                (block barm0 ((a0 val))\n                  (ret a0))\n                (block barm1 ((a1 val))\n                  (ret a1))\n                (block bdef ((ad val))\n                  (ret ad))))";
}

/** Concatenated AIR-L test source used by `xa-be-x64-selftest`. */
export function xaBeX64SelftestAirSrc(): unknown {
  return (xaBeX64SelftestAirSrcA() + xaBeX64SelftestAirSrcB());
}

/**
 * Compile a standalone privileged AIR-L module with `main () -> (i64)` to a Linux x86-64 ELF64 executable
 * whose `_start` calls `xfn_main` and exits with its return code (for multi-target regression tests).
 */
/** @caps (!io !fs-rw) */
export function xaBeX64AirElfCli(): unknown {
  const args = xaObjCliAfterDd(sysArgv());
  const inPath = nth(0n, args);
  const outPath = nth(1n, args);
  const pr = xaAirParseStr(readFile(inPath));
  const m = (
    al_truthy(head(pr))
      ? tail(pr)
      : (() => { throw new Error(("x64 AIR-L parse failed: " + al_str(tail(pr)))); })()
  );
  const res = xaBeX64CompileModOpts(m, new Map(), xaCmodNew(), null, true);
  const irs = (al_truthy(xaAirErrP(res)) ? (() => { throw new Error(al_str(tail(res))); })() : nth(1n, res));
  const fnIr = xaObjFlattenIrsRev(irs, null);
  const cmodOut = nth(2n, res);
  const startIr = [
    [0n, "_start"],
    [4n, 0n, 158n],
    [4n, 7n, 4097n],
    [15n, 6n, "tc_stub"],
    [53n],
    [9n, "xfn_main"],
    [1n, 7n, 0n],
    [4n, 0n, 231n],
    [53n]
  ];
  const sst = xaStreamAddIr(xaAppendFast(startIr, fnIr), 4194304n, xaStreamNew(xaElfCodeOff(), null));
  const udata = xaAppendFast(reverse(xaCmodXcmdata(cmodOut)), [[50n], [0n, "tc_stub"], [49n, 4096n]]);
  const elf = xaStreamFinishElfOpts(sst, null, udata, 0n, null);
  xaObjWriteFile(outPath, xaChunksToBytes(tail(elf)));
  return 0n;
}

/**
 * Lower a standalone verified AIR-L module to `(xa-air-mir-dump-v2 "air" nil <air-l> <mir-fns>)`
 * for standalone `alien-ir-verify --air-file` regression checks.
 */
/** @caps (!io !fs-rw) */
export function xaBeX64AirlMirDumpCli(): unknown {
  const args = xaObjCliAfterDd(sysArgv());
  const inPath = nth(0n, args);
  const outPath = nth(1n, args);
  const pr = xaAirParseStr(readFile(inPath));
  const m = (
    al_truthy(head(pr))
      ? tail(pr)
      : (() => { throw new Error(("x64 AIR-L parse failed: " + al_str(tail(pr)))); })()
  );
  const vr = xaAirVerifyModOpts(m, true);
  const _ = (al_truthy(head(vr)) ? true : (() => { throw new Error(xaAirDrvJoinErrs(nth(1n, vr), "")); })());
  const funcs = xaAirModFuncs(m);
  const dm = xaAirBuildDataMapLoop(xaAirModData(m), new Map());
  const sl = xaAirPrintMod(m);
  const smir = xaDumpAirMirFnsLoop(funcs, new Map(), dm, xaCmodNew(), null, null, cons("(\n", null));
  xaDumpAirA64Write(
    outPath,
    [xaCat3("(", xaBeX64MirDumpRoot(), " \"air\"\nnil\n"), sl, "\n", smir, ")\n"]
  );
  return 0n;
}

