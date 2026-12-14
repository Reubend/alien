// [Alien pure view (ts) | 95 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Parse AIR module text src and return its function named fname (or the first function when fname is ""). */
export function xaBeLeafStFn(src: unknown, fname: unknown): unknown {
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    throw new Error(("xa-be-leaf-st-fn: AIR parse failed: " + al_str(tail(pr))));
  } else {
    return xaBeLeafStPick(xaAirModFuncs(tail(pr)), fname);
  }
}

export function xaBeLeafStPick(fs: unknown, fname: unknown): unknown {
  if ((fs === null)) {
    throw new Error(("xa-be-leaf-st-fn: no function " + fname));
  } else if ((al_equal(fname, "") || al_equal(al_str(xaAirFnName(head(fs))), fname))) {
    return head(fs);
  } else {
    return xaBeLeafStPick(tail(fs), fname);
  }
}

/** Seeds map from an alist `((pname . tag) ...)`. */
export function xaBeLeafStSeeds(al: unknown, m: unknown): unknown {
  if ((al === null)) {
    return m;
  } else {
    return xaBeLeafStSeeds(tail(al), mapPut(m, head(head(al)), xaBeLeafIvSeed(tail(head(al)))));
  }
}

/**
 * Development probe: analyze function fname of AIR text src under seeds alist; returns one row per block
 * `(name reached decision)` followed by the AV of every key in keys.
 */
export function xaBeLeafStIvProbe(src: unknown, fname: unknown, seeds: unknown, keys: unknown): unknown {
  const fn = xaBeLeafStFn(src, fname);
  const st = xaBeLeafIvAnalyze(fn, xaBeLeafStSeeds(seeds, new Map()));
  if (al_eq(st, sym("fail"))) {
    return sym("fail");
  } else {
    return [
      xaBeLeafStRows(st, ((st.get("cfg") ?? null).get("blks") ?? null), 0n, null),
      xaBeLeafStKeys(st, keys, null)
    ];
  }
}

export function xaBeLeafStRows(st: unknown, blks: unknown, b: unknown, acc: unknown): unknown {
  if ((b >= xaAirVNblks(blks))) {
    return reverse(acc);
  } else {
    return xaBeLeafStRows(st, blks, al_wrap((b + 1n)), cons(
      [xaAirBlkName(xaAirVBlkAt(blks, b)), xaBeLeafIvReachedP(st, b), xaBeLeafIvDecision(st, b)],
      acc
    ));
  }
}

export function xaBeLeafStKeys(st: unknown, ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafStKeys(st, tail(ks), cons(cons(head(ks), xaBeLeafIvBase(st, head(ks))), acc));
  }
}

/** Check each case `(name actual expected)`, raising on the first mismatch; returns the number checked. */
export function xaBeLeafStLoop(who: unknown, cases: unknown, n: unknown): unknown {
  if ((cases === null)) {
    return n;
  } else if (al_equal(nth(1n, head(cases)), nth(2n, head(cases)))) {
    return xaBeLeafStLoop(who, tail(cases), al_wrap((n + 1n)));
  } else {
    throw new Error((who + ": case " + nth(0n, head(cases)) + " got " + al_str(nth(1n, head(cases))) + " want " + al_str(nth(2n, head(cases)))));
  }
}

/** Run the unified pipeline on fixture text src (first function) for C params cps and C return cret. */
export function xaBeLeafStUnify(src: unknown, cps: unknown, cret: unknown): unknown {
  return xaBeLeafUnify(xaBeLeafStFn(src, ""), cps, cret);
}

/** Number of `(trap "leaf_bail")` blocks of AIR function f. */
export function xaBeLeafStNbail(f: unknown): unknown {
  return xaBeLeafStNbailB(xaAirFnBlocks(f), 0n, 0n);
}

export function xaBeLeafStNbailB(bs: unknown, i: unknown, n: unknown): unknown {
  if ((i >= xaAirVNblks(bs))) {
    return n;
  } else {
    return xaBeLeafStNbailB(bs, al_wrap((i + 1n)), (al_truthy(xaBeLeafRwBailTermP(xaAirBlkTerm(xaAirVBlkAt(bs, i)))) ? al_wrap((n + 1n)) : n));
  }
}

/** True when AIR function f contains opcode op (and, when attr is non-nil, carrying that instruction attribute). */
export function xaBeLeafStHasOpP(f: unknown, op: unknown, attr: unknown): unknown {
  return xaBeLeafStHasOpB(xaAirFnBlocks(f), 0n, op, attr);
}

export function xaBeLeafStHasOpB(bs: unknown, i: unknown, op: unknown, attr: unknown): unknown {
  if ((i >= xaAirVNblks(bs))) {
    return null;
  } else if (al_truthy(xaBeLeafStHasOpIs(xaAirBlkInsts(xaAirVBlkAt(bs, i)), 0n, op, attr))) {
    return true;
  } else {
    return xaBeLeafStHasOpB(bs, al_wrap((i + 1n)), op, attr);
  }
}

export function xaBeLeafStHasOpIs(is: unknown, k: unknown, op: unknown, attr: unknown): unknown {
  if ((k >= xaAirVNinsts(is))) {
    return null;
  } else if (al_truthy((() => {
    const x = xaAirVInstAt(is, k);
    return (
      al_equal(al_str(xaAirInstOp(x)), op) &&
      (al_bool((attr === null)) || al_bool((!(xaAirVGetAttr(xaAirInstAttrs(x), attr) === null))))
    );
  })())) {
    return true;
  } else {
    return xaBeLeafStHasOpIs(is, al_wrap((k + 1n)), op, attr);
  }
}

/** Rules of a script, in order. */
export function xaBeLeafStRules(sc: unknown): unknown {
  return xaBeLeafStRulesAcc(sc, null);
}

export function xaBeLeafStRulesAcc(sc: unknown, acc: unknown): unknown {
  if ((sc === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafStRulesAcc(tail(sc), cons(al_str(nth(1n, head(sc))), acc));
  }
}

/** Summary of a unified result: `(tags rets nbail)` or 'decline. */
export function xaBeLeafStSum(r: unknown): unknown {
  if ((r === null)) {
    return sym("decline");
  } else {
    return [
      xaBeLeafUbTagList(xaAirFnParams(nth(1n, r)), nth(3n, r)),
      xaAirFnRets(nth(1n, r)),
      xaBeLeafStNbail(nth(1n, r))
    ];
  }
}

/** Fixture text with every occurrence of old replaced by new (exactly one occurrence required). */
export function xaBeLeafStMut(src: unknown, old: unknown, new_: unknown): unknown {
  const k = stringFind(src, old, 0n);
  if (((k < 0n) || (stringFind(src, old, al_wrap((k + 1n))) >= 0n))) {
    throw new Error(("xa-be-leaf-st-mut: pattern not unique: " + old));
  } else {
    return (al_sub(src, 0n, k) + new_ + al_sub(src, al_wrap((k + al_len(old))), al_len(src)));
  }
}

/**
 * Loop fixture: header hd with val word x from init (h.const k0), step (i 8), bound (l.lt w (i 800)), and an `i64`
 * lockstep parameter q from (i 0) stepping (i 32).
 */
export function xaBeLeafStLoopSrc(k0: unknown): unknown {
  return ("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i " + al_str(k0) + ")))" + " (jump hd z (i 0))) (block hd ((x val) (q i64)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 800)))" + " (br c body done)) (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2))" + " (= (q2 i64) (l.add q (i 32))) (= (qq i64) (l.add q (i 1))) (jump hd x2 q2)) (block done () (ret x))))");
}

/** Self-tail loop into the entry block (synthetic entry edge): parameter x enters from the C call and steps by 8. */
export function xaBeLeafStEntryLoopSrc(): unknown {
  return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" + " (= (c b1) (l.lt w (i 800))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 8)))" + " (= (x2 val) (l.fix.word w2)) (jump entry x2)) (block done () (ret x))))");
}

/** Decreasing counted loop: x from 800 stepping -8 while `(l.gt w 0)`. */
export function xaBeLeafStDecLoopSrc(): unknown {
  return ("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 100))) (jump hd z))" + " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.gt w (i 0))) (br c body done))" + " (block body () (= (w2 i64) (l.add w (i -8))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))");
}

/** Unmatched loop (multiplicative step): the header parameter widens to top under the budget. */
export function xaBeLeafStMulLoopSrc(): unknown {
  return ("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (jump hd (i 1)))" + " (block hd ((x i64)) (= (c b1) (l.lt x (i 800))) (br c body done))" + " (block body () (= (x2 i64) (l.mul x (i 3))) (jump hd x2)) (block done () (ret n))))");
}

/** Irreducible CFG: two blocks a/b each entered from entry and from each other. */
export function xaBeLeafStIrredSrc(): unknown {
  return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" + " (= (c b1) (l.eq w (i 0))) (br c a b)) (block a () (= (c2 b1) (l.eq w (i 8))) (br c2 b out))" + " (block b () (= (c3 b1) (l.eq w (i 16))) (br c3 a out)) (block out () (ret x))))");
}

/** AV of key k at block named bn of analysis st, as `(lo hi z)`. */
export function xaBeLeafStAv(st: unknown, bn: unknown, k: unknown): unknown {
  const v = xaBeLeafIvAt(st, xaBeLeafIvBidx(st, bn), [sym("var"), k]);
  return [xaBeLeafIvLo(v), xaBeLeafIvHi(v), xaBeLeafIvZ(v)];
}

/** Analyze AIR text src with seeds alist. */
export function xaBeLeafStAn(src: unknown, seeds: unknown): unknown {
  return xaBeLeafIvAnalyze(xaBeLeafStFn(src, ""), xaBeLeafStSeeds(seeds, new Map()));
}

/** Interval-domain unit cases. */
export function xaBeLeafStIvCasesA(): unknown {
  const two63 = 9223372036854775808n;
  const two64 = 18446744073709551616n;
  const top = xaBeLeafIvTop();
  return [
    ["4k-imm-2^63-s", xaBeLeafIvLo(xaBeLeafIvConst(two63)), (0n - two63)],
    ["4k-imm-2^63-u", xaBeLeafIvUlo(xaBeLeafIvConst(two63)), two63],
    [
      "4k-imm-2^64-zero-word",
      [xaBeLeafIvLo(xaBeLeafIvConst(two64)), xaBeLeafIvZ(xaBeLeafIvConst(two64))],
      [0n, true]
    ],
    [
      "4k-raw-lt-2^63-0-folds-true",
      xaBeLeafIvCmpEval("l.lt", xaBeLeafIvConst(two63), xaBeLeafIvConst(0n)),
      sym("true")
    ],
    [
      "4k-ult-2^63-0-folds-false",
      xaBeLeafIvCmpEval("l.ult", xaBeLeafIvConst(two63), xaBeLeafIvConst(0n)),
      sym("false")
    ],
    [
      "4h-shl-count-64-top",
      xaBeLeafIvTopP(xaBeLeafIvXfer("l.shl", xaBeLeafIvConst(1n), null, [sym("var"), "x"], [sym("imm-i"), 64n], "i64")),
      true
    ],
    [
      "4h-shl-count-65-top",
      xaBeLeafIvTopP(xaBeLeafIvXfer("l.shl", xaBeLeafIvConst(1n), null, [sym("var"), "x"], [sym("imm-i"), 65n], "i64")),
      true
    ],
    [
      "4h-shr-count-neg64-top",
      xaBeLeafIvTopP(xaBeLeafIvXfer("l.shr", xaBeLeafIvConst(8n), null, [sym("var"), "x"], [sym("imm-i"), -64n], "i64")),
      true
    ],
    [
      "shl-3-low3-zero",
      xaBeLeafIvZ(xaBeLeafIvXfer("l.shl", xaBeLeafIvConst(5n), null, [sym("var"), "x"], [sym("imm-i"), 3n], "i64")),
      true
    ],
    [
      "shl-2-no-z",
      xaBeLeafIvZ(xaBeLeafIvXfer("l.shl", xaBeLeafIvConst(5n), null, [sym("var"), "x"], [sym("imm-i"), 2n], "i64")),
      null
    ],
    [
      "hconst-2^60-bigint-top",
      xaBeLeafIvTopP(xaBeLeafIvHconst([sym("imm-i"), 1152921504606846976n], "val")),
      true
    ],
    ["hconst-in-range-8n", xaBeLeafIvLo(xaBeLeafIvHconst([sym("imm-i"), -5n], "val")), -40n],
    ["hconst-imm-t-sym-t", xaBeLeafIvTopP(xaBeLeafIvHconst([sym("imm-t")], "val")), true],
    ["hconst-nil-word-7", xaBeLeafIvLo(xaBeLeafIvHconst([sym("imm-nil")], "val")), 7n],
    [
      "add-signed-wrap-top",
      xaBeLeafIvHi(
        xaBeLeafIvXfer(
          "l.add",
          xaBeLeafIvConst((two63 - 1n)),
          xaBeLeafIvConst(1n),
          [sym("var"), "a"],
          [sym("var"), "b"],
          "i64"
        )
      ),
      (two63 - 1n)
    ],
    [
      "add-unsigned-exact",
      xaBeLeafIvUhi(
        xaBeLeafIvXfer(
          "l.add",
          xaBeLeafIvConst((two63 - 1n)),
          xaBeLeafIvConst(1n),
          [sym("var"), "a"],
          [sym("var"), "b"],
          "i64"
        )
      ),
      two63
    ],
    [
      "and-z-mask-7-zero",
      xaBeLeafIvHi(
        xaBeLeafIvXfer(
          "l.and",
          xaBeLeafIvSeed("tagged-61-signed"),
          xaBeLeafIvConst(7n),
          [sym("var"), "a"],
          [sym("imm-i"), 7n],
          "i64"
        )
      ),
      0n
    ],
    [
      "mul-const-range",
      [
        xaBeLeafIvLo(
          xaBeLeafIvMul(
            xaBeLeafIvNorm(1n, 3n, 1n, 3n, null),
            xaBeLeafIvConst(8n),
            [sym("var"), "x"],
            [sym("imm-i"), 8n]
          )
        ),
        xaBeLeafIvHi(
          xaBeLeafIvMul(
            xaBeLeafIvNorm(1n, 3n, 1n, 3n, null),
            xaBeLeafIvConst(8n),
            [sym("var"), "x"],
            [sym("imm-i"), 8n]
          )
        )
      ],
      [8n, 24n]
    ],
    [
      "ovf-fits-flag-false",
      xaBeLeafIvOvfFitsP(
        "l.add.ovf",
        xaBeLeafIvNorm(0n, 2040n, 0n, 2040n, true),
        xaBeLeafIvNorm(0n, (xaBeLeafIvPow2(35n) - 8n), 0n, (xaBeLeafIvPow2(35n) - 8n), true)
      ),
      true
    ],
    [
      "ovf-tagged-61-plus-8-unknown",
      xaBeLeafIvOvfFitsP("l.add.ovf", xaBeLeafIvSeed("tagged-61-signed"), xaBeLeafIvConst(8n)),
      null
    ],
    [
      "sar-floor-negative",
      xaBeLeafIvLo(
        xaBeLeafIvXfer(
          "l.sar",
          xaBeLeafIvNorm(-9n, -1n, 0n, xaBeLeafIvUmax(), null),
          null,
          [sym("var"), "x"],
          [sym("imm-i"), 3n],
          "i64"
        )
      ),
      -2n
    ],
    ["bridge-signed-nonneg-to-u", xaBeLeafIvUhi(xaBeLeafIvNorm(0n, 5n, 0n, xaBeLeafIvUmax(), null)), 5n],
    [
      "bridge-unsigned-small-to-s",
      xaBeLeafIvLo(xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), 3n, 9n, null)),
      3n
    ],
    [
      "z-eq-6-folds-false",
      xaBeLeafIvCmpEval("l.eq", xaBeLeafIvSeed("tagged-56-ptr"), xaBeLeafIvConst(6n)),
      sym("false")
    ],
    ["seed-raw-u64-mod-no-z", xaBeLeafIvZ(xaBeLeafIvSeed("raw-u64-mod")), null],
    [
      "umulh-bound",
      xaBeLeafIvUhi(
        xaBeLeafIvXfer(
          "l.umulh",
          xaBeLeafIvNorm(0n, 3n, 0n, 3n, null),
          xaBeLeafIvNorm(0n, 5n, 0n, 5n, null),
          [sym("var"), "a"],
          [sym("var"), "b"],
          "i64"
        )
      ),
      0n
    ],
    ["zext-i8", xaBeLeafIvHi(xaBeLeafIvXfer("l.zext", top, null, [sym("var"), "b"], null, "i8")), 255n],
    [
      "sext-i32",
      xaBeLeafIvLo(xaBeLeafIvXfer("l.sext", top, null, [sym("var"), "b"], null, "i32")),
      (0n - xaBeLeafIvPow2(31n))
    ]
  ];
}

/**
 * Interval-domain CFG cases: counted loop (f), lockstep (g), zero-trip guard, synthetic entry edge, reducibility,
 * and the containment-checked post-fixpoint against forged states.
 */
export function xaBeLeafStIvCasesB(): unknown {
  const st = xaBeLeafStAn(xaBeLeafStLoopSrc(0n), [cons("n", "tagged-61-signed")]);
  const zt = xaBeLeafStAn(xaBeLeafStLoopSrc(1000n), [cons("n", "tagged-61-signed")]);
  const se = xaBeLeafStAn(xaBeLeafStEntryLoopSrc(), [cons("x", "tagged-61-signed")]);
  const hd = xaBeLeafIvBidx(st, "hd");
  return [
    ["f-header-word", xaBeLeafStAv(st, "hd", "x"), [0n, 800n, true]],
    ["f-continuation-edge", xaBeLeafStAv(st, "body", "w"), [0n, 792n, true]],
    ["g-lockstep-header", xaBeLeafStAv(st, "hd", "q"), [0n, 3200n, true]],
    ["g-lockstep-continuation", xaBeLeafStAv(st, "body", "q"), [0n, 3168n, true]],
    ["g-step-1-derived", xaBeLeafStAv(st, "body", "qq"), [1n, 3169n, null]],
    ["f-exit-refined", xaBeLeafStAv(st, "done", "x"), [800n, 800n, true]],
    ["zero-trip-decision-exit", xaBeLeafIvDecision(zt, xaBeLeafIvBidx(zt, "hd")), sym("false")],
    ["zero-trip-body-unreachable", xaBeLeafIvReachedP(zt, xaBeLeafIvBidx(zt, "body")), null],
    ["zero-trip-header-entry-hull", xaBeLeafStAv(zt, "hd", "x"), [8000n, 8000n, true]],
    ["zero-trip-q-entry-hull", xaBeLeafStAv(zt, "hd", "q"), [0n, 0n, true]],
    [
      "synthetic-entry-edge-header",
      xaBeLeafStAv(se, "entry", "x"),
      [xaBeLeafIvSmin(), (xaBeLeafIvP63() - 8n), true]
    ],
    [
      "synthetic-entry-edge-cont",
      xaBeLeafIvHi(xaBeLeafIvAt(se, xaBeLeafIvBidx(se, "body"), [sym("var"), "w"])),
      792n
    ],
    [
      "irreducible-declines",
      xaBeLeafStAn(xaBeLeafStIrredSrc(), [cons("x", "tagged-61-signed")]),
      sym("fail")
    ],
    ["post-fixpoint-accepts-converged", xaBeLeafIvChkAll(st, (st.get("rpo") ?? null)), true],
    [
      "post-fixpoint-rejects-narrowed-header",
      xaBeLeafIvChkAll(
        mapPut(st, "vals", mapPut((st.get("vals") ?? null), "x", xaBeLeafIvNorm(0n, 792n, 0n, 792n, true))),
        (st.get("rpo") ?? null)
      ),
      null
    ],
    [
      "post-fixpoint-rejects-missing-latch",
      xaBeLeafIvChkAll(
        mapPut(st, "vals", mapPut((st.get("vals") ?? null), "q", xaBeLeafIvNorm(0n, 0n, 0n, 0n, true))),
        (st.get("rpo") ?? null)
      ),
      null
    ],
    [
      "post-fixpoint-rejects-bot-header",
      xaBeLeafIvChkAll(
        mapPut(st, "vals", mapPut((st.get("vals") ?? null), "x", sym("bot"))),
        (st.get("rpo") ?? null)
      ),
      null
    ],
    ["norm-never-forms-inverted", xaBeLeafIvNorm(9n, 3n, 0n, xaBeLeafIvUmax(), null), sym("bot")],
    ["reach-header", xaBeLeafIvReachedP(st, hd), true],
    [
      "f-decreasing-header",
      xaBeLeafStAv(xaBeLeafStAn(xaBeLeafStDecLoopSrc(), [cons("n", "tagged-61-signed")]), "hd", "x"),
      [0n, 800n, true]
    ],
    [
      "f-decreasing-continuation",
      xaBeLeafStAv(xaBeLeafStAn(xaBeLeafStDecLoopSrc(), [cons("n", "tagged-61-signed")]), "body", "w"),
      [8n, 800n, true]
    ],
    [
      "unmatched-loop-widens-top-s",
      xaBeLeafIvHi(xaBeLeafIvBase(xaBeLeafStAn(xaBeLeafStMulLoopSrc(), [cons("n", "tagged-61-signed")]), "x")),
      xaBeLeafIvSmax()
    ]
  ];
}

/** Item 1 (ctz/clz/popcnt bounds) and Item 2 (l.sar/l.shr 3 back-propagation under Z=true) unit cases. */
export function xaBeLeafStP2bIvCases(): unknown {
  const top = xaBeLeafIvTop();
  const z0 = xaBeLeafIvConst(0n);
  const pos = xaBeLeafIvNorm(1n, 100n, 1n, 100n, null);
  const neg = xaBeLeafIvNorm(-10n, -1n, 0n, xaBeLeafIvUmax(), null);
  const sarSrc = ("(air-module m (func f ((p val)) -> (val)" + " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (s i64) (l.sar w (i 3))) (jump j s))" + " (block j ((u i64)) (= (c b1) (l.eq u (i 0))) (br c tz nz))" + " (block tz () (ret p)) (block nz () (ret p))))");
  const shrSrc = ("(air-module m (func f ((p val)) -> (val)" + " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (s i64) (l.shr w (i 3)))" + " (= (c b1) (l.eq s (i 0))) (br c tz nz))" + " (block tz () (ret p)) (block nz () (ret p))))");
  const nozSrc = ("(air-module m (func f ((w i64)) -> (i64)" + " (block entry ((w i64)) (= (s i64) (l.sar w (i 3))) (= (c b1) (l.eq s (i 0))) (br c tz nz))" + " (block tz () (ret w)) (block nz () (ret w))))");
  const stSar = xaBeLeafStAn(sarSrc, [cons("p", "tagged-56-ptr")]);
  const stShr = xaBeLeafStAn(shrSrc, [cons("p", "tagged-56-ptr")]);
  const stNoz = xaBeLeafStAn(nozSrc, [cons("w", "raw-u64-mod")]);
  const ctzTop = xaBeLeafIvXfer("l.ctz", top, null, [sym("var"), "x"], null, "i64");
  const ctzZ0 = xaBeLeafIvXfer("l.ctz", z0, null, [sym("var"), "x"], null, "i64");
  const ctzPos = xaBeLeafIvXfer("l.ctz", pos, null, [sym("var"), "x"], null, "i64");
  const ctzNeg = xaBeLeafIvXfer("l.ctz", neg, null, [sym("var"), "x"], null, "i64");
  const clzTop = xaBeLeafIvXfer("l.clz", top, null, [sym("var"), "x"], null, "i64");
  const clzZ0 = xaBeLeafIvXfer("l.clz", z0, null, [sym("var"), "x"], null, "i64");
  const clzPos = xaBeLeafIvXfer("l.clz", pos, null, [sym("var"), "x"], null, "i64");
  const popTop = xaBeLeafIvXfer("l.popcnt", top, null, [sym("var"), "x"], null, "i64");
  const popZ0 = xaBeLeafIvXfer("l.popcnt", z0, null, [sym("var"), "x"], null, "i64");
  const popPos = xaBeLeafIvXfer("l.popcnt", pos, null, [sym("var"), "x"], null, "i64");
  const popNeg = xaBeLeafIvXfer("l.popcnt", neg, null, [sym("var"), "x"], null, "i64");
  return [
    [
      "ctz-top-0-64",
      [xaBeLeafIvLo(ctzTop), xaBeLeafIvHi(ctzTop), xaBeLeafIvUhi(ctzTop)],
      [0n, 64n, 64n]
    ],
    ["ctz-zero-64", [xaBeLeafIvLo(ctzZ0), xaBeLeafIvHi(ctzZ0), xaBeLeafIvZ(ctzZ0)], [64n, 64n, true]],
    ["ctz-pos-0-63", [xaBeLeafIvLo(ctzPos), xaBeLeafIvHi(ctzPos)], [0n, 63n]],
    ["ctz-neg-0-63", [xaBeLeafIvLo(ctzNeg), xaBeLeafIvHi(ctzNeg)], [0n, 63n]],
    [
      "ctz-i32-top",
      xaBeLeafIvTopP(xaBeLeafIvXfer("l.ctz", top, null, [sym("var"), "x"], null, "i32")),
      true
    ],
    ["clz-top-0-64", [xaBeLeafIvLo(clzTop), xaBeLeafIvHi(clzTop)], [0n, 64n]],
    ["clz-zero-64", [xaBeLeafIvLo(clzZ0), xaBeLeafIvHi(clzZ0)], [64n, 64n]],
    ["clz-pos-0-63", [xaBeLeafIvLo(clzPos), xaBeLeafIvHi(clzPos)], [0n, 63n]],
    [
      "clz-i32-top",
      xaBeLeafIvTopP(xaBeLeafIvXfer("l.clz", top, null, [sym("var"), "x"], null, "i32")),
      true
    ],
    ["popcnt-top-0-64", [xaBeLeafIvLo(popTop), xaBeLeafIvHi(popTop)], [0n, 64n]],
    ["popcnt-zero-0", [xaBeLeafIvLo(popZ0), xaBeLeafIvHi(popZ0)], [0n, 0n]],
    ["popcnt-pos-1-64", [xaBeLeafIvLo(popPos), xaBeLeafIvHi(popPos)], [1n, 64n]],
    ["popcnt-neg-1-64", [xaBeLeafIvLo(popNeg), xaBeLeafIvHi(popNeg)], [1n, 64n]],
    [
      "popcnt-i32-top",
      xaBeLeafIvTopP(xaBeLeafIvXfer("l.popcnt", top, null, [sym("var"), "x"], null, "i32")),
      true
    ],
    [
      "sar3-join-nz-refines-ptr",
      xaBeLeafIvLo(xaBeLeafIvAt(stSar, xaBeLeafIvBidx(stSar, "nz"), [sym("var"), "p"])),
      8n
    ],
    ["sar3-join-tz-refines-zero", xaBeLeafStAv(stSar, "tz", "p"), [0n, 0n, true]],
    [
      "shr3-nz-refines-ptr",
      xaBeLeafIvLo(xaBeLeafIvAt(stShr, xaBeLeafIvBidx(stShr, "nz"), [sym("var"), "p"])),
      8n
    ],
    [
      "sar3-without-z-does-not-refine",
      xaBeLeafIvTopP(xaBeLeafIvAt(stNoz, xaBeLeafIvBidx(stNoz, "tz"), [sym("var"), "w"])),
      true
    ]
  ];
}

/** Interval-domain self-test entry: "OK <n>" or raises. */
export function xaBeLeafIvSelftest(): unknown {
  return ("OK " + al_str(xaBeLeafStLoop("xa-be-leaf-iv-selftest", xaAppendFast(
    xaBeLeafStIvCasesA(),
    xaAppendFast(xaBeLeafStIvCasesB(), xaAppendFast(xaBeLeafStR2IvCases(), xaBeLeafStP2bIvCases()))
  ), 0n)));
}

/** C parameter lists of the fixtures. */
export function xaBeLeafStPp(): unknown {
  return [cons("p", "c-ptr"), cons("out", "c-ptr")];
}

export function xaBeLeafStUu(): unknown {
  return [cons("a", "u64"), cons("b", "u64")];
}

export function xaBeLeafStFf(): unknown {
  return [cons("a", "f64"), cons("b", "f64")];
}

/** Unified-pipeline positive cases (tier, tags, uniform return, collapsed builtins, witnesses). */
export function xaBeLeafStUnifyCasesA(): unknown {
  const pkt = xaBeLeafStUnify(xaBeLeafFxPkt(), xaBeLeafStPp(), "int");
  const mix = xaBeLeafStUnify(xaBeLeafFxU64mix(), xaBeLeafStUu(), "u64");
  const add1 = xaBeLeafStUnify(xaBeLeafFxAdd1(), [cons("x", "i64")], "i64");
  const rd8 = xaBeLeafStUnify(xaBeLeafFxReadu8(), [cons("p", "c-ptr")], "i64");
  const wr32 = xaBeLeafStUnify(xaBeLeafFxWritei32(), [cons("p", "c-ptr"), cons("v", "i64")], "i64");
  const rd64 = xaBeLeafStUnify(xaBeLeafFxRdi64(), [cons("p", "c-ptr")], "int");
  const rdbe = xaBeLeafStUnify(xaBeLeafFxRdu64be(), [cons("p", "c-ptr")], "u64");
  return [
    ["pkt-parse-tier1", xaBeLeafStSum(pkt), [["tagged-56-ptr", "tagged-56-ptr"], ["i64"], 0n]],
    ["pkt-parse-store-kept", xaBeLeafStHasOpP(nth(1n, pkt), "l.store", null), true],
    ["pkt-parse-no-tc-load", xaBeLeafStHasOpP(nth(1n, pkt), "l.tc.load", null), null],
    [
      "pkt-parse-lfn-attrs",
      (
        al_truthy(xaAirVHasAttrP(xaAirFnAttrs(nth(0n, pkt)), "no-tc"))
          ? xaAirVHasAttrP(xaAirFnAttrs(nth(0n, pkt)), "noguard")
          : null
      ),
      true
    ],
    [
      "pkt-parse-unpriv-attrs",
      al_or(
        xaAirVHasAttrP(xaAirFnAttrs(nth(1n, pkt)), "no-tc"),
        () => xaAirVHasAttrP(xaAirFnAttrs(nth(1n, pkt)), "noguard")
      ),
      null
    ],
    ["u64-mix-raw-carriers", xaBeLeafStSum(mix), [["raw-u64-mod", "raw-u64-mod"], ["i64"], 0n]],
    ["u64-mix-script", xaBeLeafStRules(nth(2n, mix)), ["r11u", "r11u", "r5", "r6", "r6final"]],
    ["add1-tier2-one-bail", xaBeLeafStSum(add1), [["tagged-61-signed"], ["i64"], 1n]],
    ["read-u8-tier1", xaBeLeafStSum(rd8), [["tagged-56-ptr"], ["i64"], 0n]],
    [
      "write-i32-tier2-two-bails",
      xaBeLeafStSum(wr32),
      [["tagged-56-ptr", "tagged-61-signed"], ["i64"], 2n]
    ],
    ["read-i64-collapsed-tier1", xaBeLeafStSum(rd64), [["tagged-56-ptr"], ["i64"], 0n]],
    ["read-i64-r3", al_bool((!(member("r3", xaBeLeafStRules(nth(2n, rd64))) === null))), true],
    ["read-i64-no-cold-call", xaBeLeafStHasOpP(nth(1n, rd64), "call.rt", null), null],
    [
      "read-u64-be-r3-unsigned",
      al_bool((!(member("r3", xaBeLeafStRules(nth(2n, rdbe))) === null))),
      true
    ],
    ["read-u64-be-neg-ret-pre-check", xaBeLeafStSum(rdbe), [["tagged-56-ptr"], ["i64"], 1n]]
  ];
}

/** Second batch: division witnesses, `f64`/`bool` carriers, controls that must decline. */
export function xaBeLeafStUnifyCasesB(): unknown {
  const divs = xaBeLeafStUnify(xaBeLeafFxDivs(), [cons("a", "i64"), cons("b", "i64")], "i64");
  const divg = xaBeLeafStUnify(xaBeLeafFxDivg(), xaBeLeafStUu(), "u64");
  const fadd = xaBeLeafStUnify(xaBeLeafFxF64add(), xaBeLeafStFf(), "f64");
  const flt = xaBeLeafStUnify(xaBeLeafFxF64lt(), xaBeLeafStFf(), "bool");
  const fmax = xaBeLeafStUnify(xaBeLeafFxF64max(), xaBeLeafStFf(), "f64");
  const mix4 = xaBeLeafStUnify(xaBeLeafFxMix4(), [cons("a", "f64"), cons("n", "i64"), cons("b", "f64"), cons("c", "bool")], "f64");
  const mri = xaBeLeafStUnify(xaBeLeafFxMixreti64(), [cons("a", "f64"), cons("b", "f64"), cons("n", "i64")], "i64");
  return [
    ["div-s-w2-nz", xaBeLeafStHasOpP(nth(1n, divs), "l.sdiv", "nz"), true],
    ["div-u64-w2-nz-through-param", xaBeLeafStHasOpP(nth(1n, divg), "l.udiv", "nz"), true],
    ["div-u64-no-u32", xaBeLeafStHasOpP(nth(1n, divg), "l.udiv", "u32"), null],
    ["f64-add-raw", xaBeLeafStSum(fadd), [["raw-f64", "raw-f64"], ["f64"], 0n]],
    ["f64-add-box-gone", xaBeLeafStHasOpP(nth(1n, fadd), "l.alloc", null), null],
    ["f64-add-fadd-kept", xaBeLeafStHasOpP(nth(1n, fadd), "l.fadd", null), true],
    ["f64-lt-bool-ret", xaBeLeafStSum(flt), [["raw-f64", "raw-f64"], ["i64"], 0n]],
    ["f64-max-select-promoted", xaBeLeafStSum(fmax), [["raw-f64", "raw-f64"], ["f64"], 0n]],
    [
      "mix-4-carriers",
      xaBeLeafStSum(mix4),
      [["raw-f64", "tagged-61-signed", "raw-f64", "raw-bool"], ["f64"], 0n]
    ],
    ["mix-ret-i64", xaBeLeafStSum(mri), [["raw-f64", "raw-f64", "tagged-61-signed"], ["i64"], 0n]],
    ["e-s3-f64-truthiness-declines", xaBeLeafStUnify(xaBeLeafFxS3(), [cons("x", "f64")], "i64"), null],
    ["noop-alloc-declines", xaBeLeafStUnify(xaBeLeafFxNoop(), [cons("x", "i64")], "i64"), null],
    [
      "read-i64-fx-never-collapses",
      xaBeLeafStUnify(xaBeLeafFxRdi64fx(), [cons("p", "c-ptr")], "i64"),
      null
    ],
    [
      "f32-param-declines",
      xaBeLeafStUnify(xaBeLeafFxF64add(), [cons("a", "f32"), cons("b", "f32")], "f32"),
      null
    ]
  ];
}

/** Unified-pipeline self-test entry: "OK <n>" or raises. */
export function xaBeLeafUnifySelftest(): unknown {
  return ("OK " + al_str(xaBeLeafStLoop("xa-be-leaf-unify-selftest", xaAppendFast(xaBeLeafStUnifyCasesA(), xaBeLeafStUnifyCasesB()), 0n)));
}

/** Rebuild AIR function f with function attributes attrs. */
export function xaBeLeafStWithAttrs(f: unknown, attrs: unknown): unknown {
  return xaAirMkFn(
    xaAirFnName(f),
    xaAirFnParams(f),
    xaAirFnRets(f),
    xaAirFnEffects(f),
    xaAirFnCaps(f),
    xaAirFnBlocks(f),
    xaAirFnValtbl(f),
    xaAirFnValord(f),
    xaAirFnBlkidx(f),
    attrs
  );
}

/** A forged clone from replay-state ref keeping f's effect mask (only the mutation differs). */
export function xaBeLeafStForge(f: unknown, ref: unknown): unknown {
  const g = xaBeLeafRwToFn(ref);
  return xaAirMkFn(
    xaAirFnName(g),
    xaAirFnParams(g),
    xaAirFnRets(g),
    xaAirFnEffects(f),
    xaAirFnCaps(g),
    xaAirFnBlocks(g),
    xaAirFnValtbl(g),
    xaAirFnValord(g),
    xaAirFnBlkidx(g),
    xaAirFnAttrs(g)
  );
}

/** Clone f with the first instruction of opcode op in block bn deleted. */
export function xaBeLeafStDropOp(f: unknown, bn: unknown, op: unknown): unknown {
  const ref = xaBeLeafRwOfFn(f, null, null);
  const b = xaBeLeafRwBlk(ref, bn);
  return xaBeLeafStForge(f, xaBeLeafRwPutBlk(
    ref,
    xaBeLeafRbMk(
      bn,
      xaBeLeafRbParams(b),
      xaBeLeafStRmOp(xaBeLeafRbInsts(b), op),
      xaBeLeafRbTerm(b),
      xaBeLeafRbAttrs(b)
    )
  ));
}

export function xaBeLeafStRmOp(is: unknown, op: unknown): unknown {
  return xaBeLeafStRmOpAcc(is, op, null);
}

export function xaBeLeafStRmOpAcc(is: unknown, op: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return reverse(acc);
  } else if (al_equal(xaBeLeafRwOp(head(is)), op)) {
    return xaRevPrepend(acc, tail(is));
  } else {
    return xaBeLeafStRmOpAcc(tail(is), op, cons(head(is), acc));
  }
}

/** Clone f with the instructions k and k+1 of block bn swapped. */
export function xaBeLeafStSwap2(f: unknown, bn: unknown, k: unknown): unknown {
  const ref = xaBeLeafRwOfFn(f, null, null);
  const b = xaBeLeafRwBlk(ref, bn);
  return xaBeLeafStForge(f, xaBeLeafRwPutBlk(
    ref,
    xaBeLeafRbMk(
      bn,
      xaBeLeafRbParams(b),
      xaBeLeafStSwapAt(xaBeLeafRbInsts(b), k),
      xaBeLeafRbTerm(b),
      xaBeLeafRbAttrs(b)
    )
  ));
}

export function xaBeLeafStSwapAt(is: unknown, k: unknown): unknown {
  return xaBeLeafStSwapAtAcc(is, k, null);
}

export function xaBeLeafStSwapAtAcc(is: unknown, k: unknown, acc: unknown): unknown {
  if ((k === 0n)) {
    return xaRevPrepend(acc, cons(nth(1n, is), cons(head(is), tail(tail(is)))));
  } else {
    return xaBeLeafStSwapAtAcc(tail(is), al_wrap((k - 1n)), cons(head(is), acc));
  }
}

/** Clone f with block bn's terminator replaced by tm, or its parameters dropped. */
export function xaBeLeafStSetTerm(f: unknown, bn: unknown, tm: unknown): unknown {
  return xaBeLeafStForge(f, xaBeLeafRwSetTerm(xaBeLeafRwOfFn(f, null, null), bn, tm));
}

export function xaBeLeafStDropParams(f: unknown, bn: unknown): unknown {
  const ref = xaBeLeafRwOfFn(f, null, null);
  const b = xaBeLeafRwBlk(ref, bn);
  return xaBeLeafStForge(f, xaBeLeafRwPutBlk(
    ref,
    xaBeLeafRbMk(bn, null, xaBeLeafRbInsts(b), xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b))
  ));
}

/** Validator verdict on fixture src with clone u and script sc. */
export function xaBeLeafStVal(src: unknown, cps: unknown, cret: unknown, u: unknown, sc: unknown): unknown {
  return xaBeLeafUbVerifyFn(xaBeLeafStFn(src, ""), u, cps, cret, sc);
}

/** Script without its k-th step / with its last two steps swapped / with an extra step. */
export function xaBeLeafStDropNth(xs: unknown, k: unknown): unknown {
  return xaBeLeafRwDropNth(xs, k);
}

export function xaBeLeafStSwapLast2(xs: unknown): unknown {
  const r = reverse(xs);
  return reverse(cons(nth(1n, r), cons(head(r), tail(tail(r)))));
}

/** Forged-clone and forged-script rejections on real kernels. */
export function xaBeLeafStReplayCasesA(): unknown {
  const pk = xaBeLeafFxPkt();
  const pp = xaBeLeafStPp();
  const r = xaBeLeafStUnify(pk, pp, "int");
  const u = nth(1n, r);
  const sc = nth(2n, r);
  const fm = xaBeLeafFxMix4();
  const fcp = [cons("a", "f64"), cons("n", "i64"), cons("b", "f64"), cons("c", "bool")];
  const rm = xaBeLeafStUnify(fm, fcp, "f64");
  const fpre = xaBeLeafStFn(fm, "");
  return [
    ["sanity-pkt-validates", xaBeLeafStVal(pk, pp, "int", u, sc), true],
    ["sanity-mix4-validates", xaBeLeafStVal(fm, fcp, "f64", nth(1n, rm), nth(2n, rm)), true],
    ["missing-step-rejects", xaBeLeafStVal(pk, pp, "int", u, xaBeLeafStDropNth(sc, 4n)), null],
    [
      "reordered-steps-reject",
      xaBeLeafStVal(pk, pp, "int", u, xaAppendFast(tail(sc), [head(sc)])),
      null
    ],
    [
      "commuting-r10-steps-still-validate",
      xaBeLeafStVal(pk, pp, "int", u, xaBeLeafStSwapLast2(sc)),
      true
    ],
    [
      "extra-step-rejects",
      xaBeLeafStVal(pk, pp, "int", u, xaAppendFast(sc, [[99n, sym("r1"), "entry"]])),
      null
    ],
    [
      "unproven-fold-rejects",
      xaBeLeafStVal(pk, pp, "int", u, cons([1n, sym("r1"), "lb_0"], tail(tail(tail(tail(sc)))))),
      null
    ],
    [
      "no-tc-on-unpriv-rejects",
      xaBeLeafStVal(pk, pp, "int", xaBeLeafStWithAttrs(u, cons("no-tc", xaAirFnAttrs(u))), sc),
      null
    ],
    [
      "noguard-on-unpriv-rejects",
      xaBeLeafStVal(pk, pp, "int", xaBeLeafStWithAttrs(u, cons("noguard", xaAirFnAttrs(u))), sc),
      null
    ],
    [
      "deleted-store-rejects",
      xaBeLeafStVal(pk, pp, "int", xaBeLeafStDropOp(u, "ffv_34", "l.store"), sc),
      null
    ],
    [
      "deleted-store-effects-check",
      xaBeLeafUbEffectsOkP(
        xaBeLeafStFn(pk, ""),
        xaBeLeafStDropOp(u, "ffv_34", "l.store"),
        ((xaBeLeafUbReplay(xaBeLeafRwOfFn(xaBeLeafStFn(pk, ""), pp, "int"), sc)).get("log") ?? null)
      ),
      null
    ],
    [
      "reordered-fp-effects-check",
      xaBeLeafUbEffectsOkP(
        fpre,
        xaBeLeafStSwap2(nth(1n, rm), "thn_0", 1n),
        ((xaBeLeafUbReplay(xaBeLeafRwOfFn(fpre, fcp, "f64"), nth(2n, rm))).get("log") ?? null)
      ),
      null
    ],
    [
      "reordered-fp-rejects",
      xaBeLeafStVal(fm, fcp, "f64", xaBeLeafStSwap2(nth(1n, rm), "thn_0", 1n), nth(2n, rm)),
      null
    ],
    [
      "dropped-ret-for-bail-rejects",
      xaBeLeafStVal(pk, pp, "int", xaBeLeafStSetTerm(u, "els_11", xaBeLeafRwBailTerm()), sc),
      null
    ],
    [
      "dropped-ret-exits-check",
      xaBeLeafUbExitsOkP(
        xaBeLeafStFn(pk, ""),
        xaBeLeafStSetTerm(u, "els_11", xaBeLeafRwBailTerm()),
        ((xaBeLeafUbReplay(xaBeLeafRwOfFn(xaBeLeafStFn(pk, ""), pp, "int"), sc)).get("log") ?? null)
      ),
      null
    ],
    [
      "exits-check-accepts-real-clone",
      xaBeLeafUbExitsOkP(
        xaBeLeafStFn(pk, ""),
        u,
        ((xaBeLeafUbReplay(xaBeLeafRwOfFn(xaBeLeafStFn(pk, ""), pp, "int"), sc)).get("log") ?? null)
      ),
      true
    ],
    [
      "param-pruned-arg-kept-rejects",
      xaBeLeafStVal(pk, pp, "int", xaBeLeafStDropParams(u, "ffjn_14"), sc),
      null
    ]
  ];
}

/**
 * Hostile reference IR: each mutation removes a proof obligation, so the transaction rejects and cloning declines (or
 * the carrier falls back to its tagged tag).
 */
export function xaBeLeafStReplayCasesB(): unknown {
  const rd = xaBeLeafFxRdi64();
  const p1 = [cons("p", "c-ptr")];
  const mx = xaBeLeafFxU64mix();
  const uu = xaBeLeafStUu();
  const fa = xaBeLeafFxF64add();
  return [
    [
      "r3-wrong-offset-declines",
      xaBeLeafStUnify(xaBeLeafStMut(rd, "(= (v8 val) (h.const (i 0)) (facts fix))", "(= (v8 val) (h.const (i 1)) (facts fix))"), p1, "int"),
      null
    ],
    [
      "r3-other-builtin-fits-declines",
      xaBeLeafStUnify(xaBeLeafStMut(rd, "rt_ffi_read_i64", "rt_ffi_read_u64_be"), p1, "int"),
      null
    ],
    [
      "r3-missing-base-positive-declines",
      xaBeLeafStUnify(xaBeLeafStMut(xaBeLeafStMut(rd, "(br l_7 thn_5 orfx_20)", "(jump thn_5)"), "(= (fpp14 b1) (l.gt fpw11 (i 0)))", "(= (fpp14 b1) (l.ge fpw11 (i 0)))"), p1, "int"),
      null
    ],
    [
      "r3-ffok-store-declines",
      xaBeLeafStUnify(xaBeLeafStMut(rd, "(jump ffjn_8 ffx27)", "(l.store (type i64) ffp21 (i 8) ffv23) (jump ffjn_8 ffx27)"), p1, "int"),
      null
    ],
    [
      "r3-narrow-ret-guard-declines",
      xaBeLeafStUnify(xaBeLeafStMut(rd, "(br mgk31 orok_18 orn_16)", "(br mgk31 orok_18 ortr_19)"), p1, "int"),
      null
    ],
    ["r3-u64-ret-of-signed-post-effect-declines", xaBeLeafStUnify(rd, p1, "u64"), null],
    [
      "r3-cold-sunk-offset-const-collapses",
      (() => {
        const sunk = xaBeLeafStMut(xaBeLeafStMut(rd, "(= (v8 val) (h.const (i 0)) (facts fix))", ""), "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))", "(= (v8 val) (h.const (i 0)) (facts fix)) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))");
        return xaBeLeafStSum(xaBeLeafStUnify(sunk, p1, "int"));
      })(),
      [["tagged-56-ptr"], ["i64"], 0n]
    ],
    [
      "r3-cold-sunk-extra-store-declines",
      (() => {
        const bad = xaBeLeafStMut(rd, "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))", "(l.store (type i64) ffp21 (i 8) ffv23) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))");
        return xaBeLeafStUnify(bad, p1, "int");
      })(),
      null
    ],
    [
      "r3-cold-sunk-wrong-offset-declines",
      (() => {
        const bad = xaBeLeafStMut(xaBeLeafStMut(rd, "(= (v8 val) (h.const (i 0)) (facts fix))", ""), "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))", "(= (v8 val) (h.const (i 8)) (facts fix)) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))");
        return xaBeLeafStUnify(bad, p1, "int");
      })(),
      null
    ],
    [
      "r4-shr-fast-arm-no-raw",
      head(head(xaBeLeafStSum(xaBeLeafStUnify(xaBeLeafStMut(mx, "(l.sar l_0 (i 3))", "(l.shr l_0 (i 3))"), uu, "u64")))),
      "tagged-60-unsigned"
    ],
    [
      "r4-swapped-polarity-no-raw",
      xaBeLeafStRawAP(xaBeLeafStUnify(xaBeLeafStMut(mx, "(br l_11 lb_0 lb_1)", "(br l_11 lb_1 lb_0)"), uu, "u64")),
      null
    ],
    [
      "r11-leftover-use-no-raw",
      xaBeLeafStRawAP(xaBeLeafStUnify(xaBeLeafStMut(mx, "(l.add l_8 l_14)", "(l.add l_0 l_14)"), uu, "u64")),
      null
    ],
    [
      "r5f-box-escapes-declines",
      xaBeLeafStUnify(xaBeLeafStMut(fa, "(ret r4)", "(= (esc val) (call.rt (sym rt_b_cons) r4 r4)) (ret r4)"), xaBeLeafStFf(), "f64"),
      null
    ],
    [
      "hconst-out-of-range-declines",
      xaBeLeafStUnify("(air-module m (func f ((x val)) -> (val) (attrs (effects trap)) (block entry ((x val)) (= (v val) (h.const (i 1152921504606846976))) (ret v))))", [cons("x", "i64")], "i64"),
      null
    ]
  ];
}

export function xaBeLeafStRawAP(r: unknown): unknown {
  return (pairp(r) && al_equal(head(head(xaBeLeafStSum(r))), "raw-u64-mod"));
}

/** Replay-validator self-test entry: "OK <n>" or raises. */
export function xaBeLeafReplaySelftest(): unknown {
  return ("OK " + al_str(xaBeLeafStLoop("xa-be-leaf-replay-selftest", xaAppendFast(
    xaBeLeafStReplayCasesA(),
    xaAppendFast(xaBeLeafStReplayCasesB(), xaBeLeafStR2RwCases())
  ), 0n)));
}

/**
 * `(ok . joined-errors)` of the compiler verifier on the first function of AIR text src through the 5-argument
 * `xa-air-v-verify-fn-opts` (unprivileged) or `xa-air-v-verify-fn-opts2` with allow-leaf-bail-p.
 */
export function xaBeLeafStV5(src: unknown): unknown {
  const f = xaBeLeafStFn(src, "");
  const r = xaAirVVerifyFnOpts(f, null, mapPut(new Map(), xaAirFnName(f), f), new Map(), null);
  return cons(head(r), xaBeLeafStJoin(nth(1n, r), ""));
}

export function xaBeLeafStV6(src: unknown, lb: unknown): unknown {
  const f = xaBeLeafStFn(src, "");
  const r = xaAirVVerifyFnOpts2(f, null, mapPut(new Map(), xaAirFnName(f), f), new Map(), null, lb);
  return cons(head(r), xaBeLeafStJoin(nth(1n, r), ""));
}

export function xaBeLeafStJoin(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaBeLeafStJoin(tail(xs), (acc + al_str(head(xs)) + "; "));
  }
}

export function xaBeLeafStSaysP(r: unknown, needle: unknown): unknown {
  return (al_bool((!al_truthy(head(r)))) && al_bool((stringFind(tail(r), needle, 0n) >= 0n)));
}

/** Number of errors the trap-kind checker pushes for terminator operands targs under allow-leaf-bail-p. */
export function xaBeLeafStTrapErrs(targs: unknown, lb: unknown): unknown {
  return xaListLen(xaAirVCheckTrapTerm(targs, "f", "b", null, lb, null));
}

/**
 * Verifier rejection cases: separate unprivileged `"noguard"` and `"no-tc"` fixtures, and the normalized `leaf_bail`
 * deny rule through the public parse path and injected at the checker for spellings the parser cannot express.
 */
export function xaBeLeafStVerifyCases(): unknown {
  const ng = "(air-module m (func f ((x val)) -> (val) (attrs noguard) (block entry ((x val)) (ret x))))";
  const nt = "(air-module m (func f ((x val)) -> (val) (attrs no-tc) (block entry ((x val)) (ret x))))";
  const lb = "(air-module m (func f ((x val)) -> (val) (attrs (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\"))))";
  const lbx = "(air-module m (func f ((x val)) -> (val) (attrs (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\" x))))";
  const ok = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))";
  return [
    ["noguard-only-opts", xaBeLeafStSaysP(xaBeLeafStV5(ng), "noguard requires privileged module"), true],
    [
      "noguard-only-opts2",
      xaBeLeafStSaysP(xaBeLeafStV6(ng, true), "noguard requires privileged module"),
      true
    ],
    ["no-tc-only-opts", xaBeLeafStSaysP(xaBeLeafStV5(nt), "no-tc requires privileged module"), true],
    [
      "no-tc-only-opts2",
      xaBeLeafStSaysP(xaBeLeafStV6(nt, true), "no-tc requires privileged module"),
      true
    ],
    ["no-tc-only-no-noguard-msg", xaBeLeafStSaysP(xaBeLeafStV5(nt), "noguard"), null],
    ["plain-fn-accepted", head(xaBeLeafStV5(ok)), true],
    ["leaf-bail-opts-5arg-rejects", xaBeLeafStSaysP(xaBeLeafStV5(lb), "leaf_bail is reserved"), true],
    [
      "leaf-bail-opts2-nil-rejects",
      xaBeLeafStSaysP(xaBeLeafStV6(lb, null), "leaf_bail is reserved"),
      true
    ],
    ["leaf-bail-opts2-t-accepts", head(xaBeLeafStV6(lb, true)), true],
    [
      "leaf-bail-extra-operand-rejects",
      xaBeLeafStSaysP(xaBeLeafStV6(lbx, true), "takes no extra operands"),
      true
    ],
    ["inject-imm-kind", xaBeLeafStTrapErrs([[sym("imm-kind"), "leaf_bail"]], null), 1n],
    ["inject-imm-sym", xaBeLeafStTrapErrs([[sym("imm-sym"), "leaf_bail"]], null), 1n],
    ["inject-imm-str", xaBeLeafStTrapErrs([[sym("imm-str"), "leaf_bail"]], null), 1n],
    ["inject-bare-string", xaBeLeafStTrapErrs(["leaf_bail"], null), 1n],
    ["inject-bare-symbol", xaBeLeafStTrapErrs([sym("leaf_bail")], null), 1n],
    ["inject-allowed-imm-str", xaBeLeafStTrapErrs([[sym("imm-str"), "leaf_bail"]], true), 0n],
    ["inject-allowed-bare-symbol", xaBeLeafStTrapErrs([sym("leaf_bail")], true), 0n],
    ["inject-type-trap-unchanged", xaBeLeafStTrapErrs([[sym("imm-sym"), "type"]], null), 0n]
  ];
}

/** Verifier self-test entry: "OK <n>" or raises. */
export function xaBeLeafVerifySelftest(): unknown {
  return ("OK " + al_str(xaBeLeafStLoop("xa-be-leaf-verify-selftest", xaBeLeafStVerifyCases(), 0n)));
}

/** A `no-tc` function holding `(trap "leaf_bail")` (the attribute alone is never a clone context). */
export function xaBeLeafStBailFn(): unknown {
  return xaBeLeafStFn("(air-module m (func f ((x val)) -> (val) (attrs no-tc (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\"))))", "");
}

/** Compile it for x86-64 (must raise the hard compiler error). */
export function xaBeLeafStBailLowerX64(): unknown {
  const f = xaBeLeafStBailFn();
  return xaBeX64CompileFnRaSvTdNhr(
    f,
    mapPut(new Map(), xaAirFnName(f), ["f", ""]),
    new Map(),
    xaCmodNew(),
    null,
    true,
    xaBeX64LeafRaTgtSysv(),
    new Map(),
    null,
    null,
    null
  );
}

/** Compile it for AArch64 (must raise the hard compiler error). */
export function xaBeLeafStBailLowerA64(): unknown {
  const f = xaBeLeafStBailFn();
  return xaBeA64CompileFnWithTgtSvNhr(
    f,
    mapPut(new Map(), xaAirFnName(f), ["f", ""]),
    new Map(),
    xaCmodNew(),
    null,
    true,
    xaBeA64LeafRaTgt(),
    new Map(),
    null
  );
}

/**
 * Neon R1 CRITICAL-1: `x != y` against a COMPUTED negative singleton (`l.sub 0 8` on a c-ptr word, `l.neg 8` on a
 * non-negative int word) keeps `U(y) = top_u`, so the stripped unsigned point must be the word of the signed singleton.
 */
export function xaBeLeafStNePtrSrc(): unknown {
  return ("(air-module m (func f ((p val)) -> (val) (block entry ((p val)) (= (w i64) (l.val.bits p))" + " (= (n1 i64) (l.sub (i 0) (i 8))) (= (c b1) (l.eq w n1)) (br c yes no)) (block yes () (ret p))" + " (block no () (= (c2 b1) (l.eq w (i 0))) (br c2 z nz)) (block z () (ret p)) (block nz () (ret p))))");
}

export function xaBeLeafStNeIntSrc(): unknown {
  return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" + " (= (g b1) (l.ge w (i 0))) (br g pos out)) (block pos () (= (n1 i64) (l.neg (i 8))) (= (c b1) (l.ne w n1))" + " (br c yes out)) (block yes () (= (c2 b1) (l.eq w (i 0))) (br c2 z nz)) (block z () (ret x)) (block nz () (ret x))" + " (block out () (ret x))))");
}

/** Neon R1 CRITICAL-2 / Sol R1 A1: a high product with bit 63 set takes the negative edge; the clone keeps the -2 return. */
export function xaBeLeafStUmulhSrc(): unknown {
  return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (h i64) (l.umulh (i -1) (i -1)))" + " (= (c b1) (l.lt h (i 0))) (br c neg pos)) (block neg () (= (m val) (h.const (i -2))) (ret m))" + " (block pos () (= (z val) (h.const (i 0))) (ret z))))");
}

/**
 * Neon R1 CRITICAL-3: a self-comparison `(l.le x x)` is never a loop bound, and a nested inner loop whose invariant
 * bound widens from -1 to top loses its stale zero-trip `bottom` continuation fact.
 */
export function xaBeLeafStLeSelfSrc(): unknown {
  return ("(air-module m (func f ((n val)) -> (val) (block b0 ((n val)) (jump h (i 0)))" + " (block h ((x i64)) (= (c b1) (l.le x x)) (br c body exit)) (block body () (= (c2 b1) (l.lt x (i 10))) (br c2 step exit))" + " (block step () (= (x1 i64) (l.add x (i 1))) (jump h x1)) (block exit () (ret n))))");
}

export function xaBeLeafStNestedSrc(): unknown {
  return ("(air-module m (func f ((n val)) -> (val) (block b0 ((n val)) (= (w i64) (l.val.bits n)) (jump oh (i -1)))" + " (block oh ((m i64)) (= (oc b1) (l.lt w (i 800))) (br oc obody exit)) (block obody () (= (nv i64) (l.add m (i 0))) (jump ih (i 0)))" + " (block ih ((i i64)) (= (ic b1) (l.lt i nv)) (br ic ibody ostep)) (block ibody () (= (i2 i64) (l.add i (i 3))) (jump ih i2))" + " (block ostep () (= (m2 i64) (l.mul m (i 2))) (jump oh m2)) (block exit () (ret n))))");
}

/** Neon R1 LOW-1: a narrow `l.select` over immediates is opaque top at its declared width. */
export function xaBeLeafStSel32Src(): unknown {
  return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0)))" + " (= (s i32) (l.select c (i 1) (i 2))) (ret x))))");
}

/** Values `(imm-i v)` returned by the `ret` terminators of AIR function f. */
export function xaBeLeafStRetImms(f: unknown): unknown {
  return xaBeLeafStRetImmsB(xaAirFnBlocks(f), 0n, null);
}

export function xaBeLeafStRetImmsB(bs: unknown, i: unknown, acc: unknown): unknown {
  if ((i >= xaAirVNblks(bs))) {
    return reverse(acc);
  } else {
    const tm = xaAirBlkTerm(xaAirVBlkAt(bs, i));
    const a = xaAirTermArgs(tm);
    return xaBeLeafStRetImmsB(bs, al_wrap((i + 1n)), (
      (al_equal(al_str(xaAirTermOp(tm)), "ret") &&
        pairp(a) &&
        pairp(head(a)) &&
        al_eq(head(head(a)), sym("imm-i")))
        ? cons(nth(1n, head(a)), acc)
        : acc
    ));
  }
}

/** Round-2 interval-domain cases. */
export function xaBeLeafStR2IvCases(): unknown {
  const top = xaBeLeafIvTop();
  const umax = xaBeLeafIvUmax();
  const np = xaBeLeafStAn(xaBeLeafStNePtrSrc(), [cons("p", "tagged-56-ptr")]);
  const ni = xaBeLeafStAn(xaBeLeafStNeIntSrc(), [cons("x", "tagged-61-signed")]);
  const ls = xaBeLeafStAn(xaBeLeafStLeSelfSrc(), [cons("n", "tagged-61-signed")]);
  const ns = xaBeLeafStAn(xaBeLeafStNestedSrc(), [cons("n", "tagged-61-signed")]);
  const sl = xaBeLeafStAn(xaBeLeafStSel32Src(), [cons("x", "tagged-61-signed")]);
  const mh = xaBeLeafIvXfer("l.umulh", top, top, [sym("var"), "a"], [sym("var"), "b"], "i64");
  const mm = xaBeLeafIvXfer(
    "l.umulh",
    xaBeLeafIvConst(-1n),
    xaBeLeafIvConst(-1n),
    [sym("imm-i"), -1n],
    [sym("imm-i"), -1n],
    "i64"
  );
  const rf = xaBeLeafIvRefine(
    "l.ne",
    xaBeLeafIvNorm(0n, 576460752303423480n, 0n, 576460752303423480n, true),
    xaBeLeafIvNorm(-8n, -8n, 0n, umax, true),
    true
  );
  const ru = xaBeLeafIvRefine(
    "l.ne",
    xaBeLeafIvNorm(-1n, 10n, 0n, umax, null),
    xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), umax, umax, null),
    true
  );
  const ub = xaBeLeafStUnify(xaBeLeafStUmulhSrc(), [cons("x", "i64")], "i64");
  return [
    ["r2-ne-computed-neg-singleton-keeps-zero", xaBeLeafIvLo(head(rf)), 0n],
    [
      "r2-ne-unsigned-singleton-strips-its-signed-word",
      [xaBeLeafIvLo(head(ru)), xaBeLeafIvUhi(head(ru))],
      [0n, 10n]
    ],
    ["r2-ne-cptr-l-sub-neg-branch-undecided", xaBeLeafIvDecision(np, xaBeLeafIvBidx(np, "no")), null],
    ["r2-ne-cptr-zero-arm-reachable", xaBeLeafIvReachedP(np, xaBeLeafIvBidx(np, "z")), true],
    ["r2-ne-int-l-neg-branch-undecided", xaBeLeafIvDecision(ni, xaBeLeafIvBidx(ni, "yes")), null],
    ["r2-ne-int-zero-arm-reachable", xaBeLeafIvReachedP(ni, xaBeLeafIvBidx(ni, "z")), true],
    [
      "r2-umulh-top-top-s-full",
      [xaBeLeafIvLo(mh), xaBeLeafIvHi(mh)],
      [xaBeLeafIvSmin(), xaBeLeafIvSmax()]
    ],
    ["r2-umulh-top-top-u", [xaBeLeafIvUlo(mh), xaBeLeafIvUhi(mh)], [0n, (umax - 1n)]],
    [
      "r2-umulh-max-max-not-nonneg",
      [xaBeLeafIvLo(mm), xaBeLeafIvUhi(mm)],
      [xaBeLeafIvSmin(), (umax - 1n)]
    ],
    [
      "r2-umulh-small-bridges-to-s",
      xaBeLeafIvHi(
        xaBeLeafIvXfer(
          "l.umulh",
          xaBeLeafIvNorm(0n, 3n, 0n, 3n, null),
          xaBeLeafIvNorm(0n, 5n, 0n, 5n, null),
          [sym("var"), "a"],
          [sym("var"), "b"],
          "i64"
        )
      ),
      0n
    ],
    [
      "r2-umulh-negative-branch-replay-keeps-minus-2",
      (pairp(ub) && al_bool((!(member(-2n, xaBeLeafStRetImms(nth(1n, ub))) === null)))),
      true
    ],
    [
      "r2-le-self-not-a-loop-bound",
      (((ls.get("loops") ?? null).get(xaBeLeafIvBidx(ls, "h")) ?? null).get("f") ?? null),
      null
    ],
    ["r2-le-self-body-undecided", xaBeLeafIvDecision(ls, xaBeLeafIvBidx(ls, "body")), null],
    ["r2-le-self-step-reachable", xaBeLeafIvReachedP(ls, xaBeLeafIvBidx(ls, "step")), true],
    ["r2-nested-inner-body-reachable", xaBeLeafIvReachedP(ns, xaBeLeafIvBidx(ns, "ibody")), true],
    ["r2-nested-inner-header-undecided", xaBeLeafIvDecision(ns, xaBeLeafIvBidx(ns, "ih")), null],
    [
      "r2-nested-no-stale-ef",
      xaBeLeafIvEfStale((ns.get("ef") ?? null), xaBeLeafIvBidx(ns, "ih"), null),
      null
    ],
    [
      "r2-chk-rejects-stale-bot-ef",
      xaBeLeafIvChkAll(
        mapPut(ns, "ef", mapPut((ns.get("ef") ?? null), (al_str(xaBeLeafIvBidx(ns, "ih")) + ":1"), sym("bot"))),
        (ns.get("rpo") ?? null)
      ),
      null
    ],
    ["r2-select-i32-top", xaBeLeafIvTopP(xaBeLeafIvBase(sl, "s")), true]
  ];
}

/**
 * Neon R1 CRITICAL-4: P4C reads `p + off` on the `off <= 0` arm while the only `wp + wo` sum (with `S lo = 16`) lives
 * in the sibling `off > 0` arm, which does not dominate the load; R3 must decline. `p4` (the real `-O2` shape with its
 * dominating `(l.gt sum 0)` guard) stays a positive control.
 */
export function xaBeLeafStP4Head(): unknown {
  return [
    "  (func p4c ((p val) (o val)) -> (val)",
    "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
    "    (block entry ((p val) (o val)) (= (l_0 i64) (l.val.bits p)) (= (l_1 i64) (l.and l_0 (i 7))) (= (mgk1 b1) (l.eq l_1 (i 0)))",
    "      (br mgk1 orok_3 orn_1))",
    "    (block orn_1 () (= (mgk3 b1) (l.eq l_1 (i 6))) (br mgk3 orok_3 ortr_4))",
    "    (block ortr_4 () (attrs cold) (trap (sym type)))",
    "    (block orok_3 () (= (l_4 i64) (l.val.bits o)) (= (l_5 i64) (l.and l_4 (i 7))) (= (mgk6 b1) (l.eq l_5 (i 0))) (br mgk6 orok_8 orn_6))",
    "    (block orn_6 () (= (mgk8 b1) (l.eq l_5 (i 6))) (br mgk8 orok_8 ortr_9))",
    "    (block ortr_9 () (attrs cold) (trap (sym type)))",
    "    (block orok_8 () (= (v12 val) (h.const (i 0)) (facts fix)) (= (l_10 b1) (l.eq l_1 (i 0))) (br l_10 lb_0 lb_1))",
    "    (block lb_0 () (= (l_11 b1) (l.gt l_0 (i 0))) (br l_11 thn_10 orfx_25))",
    "    (block lb_1 () (attrs cold) (= (l_12 val) (call.rt (sym rt_b_gt) p v12)) (= (l_13 i64) (l.val.bits l_12))",
    "      (= (l_14 b1) (l.ne l_13 (i 7))) (br l_14 thn_10 orfx_25))",
    "    (block thn_10 () (= (sbm14 i64) (l.tc.load (type i64) (sym sandbox))) (= (sbc15 b1) (l.eq sbm14 (i 2))) (br sbc15 ffcl_12 sbo_14))",
    "    (block sbo_14 () (= (fpw16 i64) (l.val.bits p)) (= (fpt17 i64) (l.and fpw16 (i 7))) (= (fpf18 b1) (l.eq fpt17 (i 0)))",
    "      (br fpf18 ffp_15 ffcl_12))",
    "    (block ffp_15 () (= (fpp19 b1) (l.gt fpw16 (i 0))) (br fpp19 ffo_16 ffcl_12))",
    "    (block ffo_16 () (= (fow20 i64) (l.val.bits o)) (= (fot21 i64) (l.and fow20 (i 7))) (= (fof22 b1) (l.eq fot21 (i 0)))"
  ];
}

export function xaBeLeafStP4Tail(): unknown {
  return [
    "    (block fff_18 () (= (ffb25 i64) (l.shr fpw16 (i 3))) (= (ffp26 ptr) (l.i64.to.ptr ffb25) (cap ffi)) (= (ffo27 i64) (l.sar fow20 (i 3)))",
    "      (= (ffv28 i64) (l.loadx (type i64) ffp26 ffo27 (i 1) (i 0))) (= (ffh29 i64) (l.shl ffv28 (i 3))) (= (ffk30 i64) (l.sar ffh29 (i 3)))",
    "      (= (ffq31 b1) (l.eq ffk30 ffv28)) (br ffq31 ffok_19 ffcl_12))",
    "    (block ffok_19 () (= (ffx32 val) (l.fix.word ffh29) (attr tag0 t)) (jump ffjn_13 ffx32))",
    "    (block ffcl_12 () (attrs cold) (= (ffc33 val) (call.rt (sym rt_ffi_read_i64) p o) (cap ffi)) (jump ffjn_13 ffc33))",
    "    (block ffjn_13 ((ffr_34 val)) (= (l_15 i64) (l.val.bits ffr_34)) (= (l_16 i64) (l.and l_15 (i 7))) (= (mgk36 b1) (l.eq l_16 (i 0)))",
    "      (br mgk36 orok_23 orn_21))",
    "    (block orn_21 () (= (mgk38 b1) (l.eq l_16 (i 6))) (br mgk38 orok_23 ortr_24))",
    "    (block ortr_24 () (attrs cold) (trap (sym type)))",
    "    (block orok_23 () (ret ffr_34))",
    "    (block orfx_25 () (= (rfx43 val) (h.const (i -1)) (facts fix)) (ret rfx43)))"
  ];
}

export function xaBeLeafStP4cSrc(): unknown {
  return xaBeLeafFxMod(
    xaAppendFast(
      xaBeLeafStP4Head(),
      xaAppendFast(
        [
          "      (br fof22 okp ffcl_12))",
          "    (block okp () (= (opos b1) (l.gt fow20 (i 0))) (br opos sib fff_18))",
          "    (block sib () (= (fsu23 i64) (l.add fpw16 fow20)) (= (r5 val) (h.const (i 5)) (facts fix)) (ret r5))"
        ],
        xaBeLeafStP4Tail()
      )
    )
  );
}

export function xaBeLeafStP4Src(): unknown {
  return xaBeLeafFxMod(
    xaAppendFast(
      xaBeLeafStP4Head(),
      xaAppendFast(
        [
          "      (br fof22 ffs_17 ffcl_12))",
          "    (block ffs_17 () (= (fsu23 i64) (l.add fpw16 fow20)) (= (fsk24 b1) (l.gt fsu23 (i 0))) (br fsk24 fff_18 ffcl_12))"
        ],
        xaBeLeafStP4Tail()
      )
    )
  );
}

/** Sol R1 A2: unused effectful AIR-L results that R10 must never delete and the replay must never let a clone drop. */
export function xaBeLeafStEffSrc(inst: unknown): unknown {
  return ("(air-module m (func f ((p val)) -> (val) (attrs (effects read write alloc trap sync) (caps ffi))" + " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (b i64) (l.shr w (i 3))) (= (cp ptr) (l.i64.to.ptr b) (cap ffi))" + " " + inst + " (= (r val) (h.const (i 1)) (facts fix)) (ret r))))");
}

export function xaBeLeafStEffInsts(): unknown {
  return [
    ["o", "l.xadd", "(= (o i64) (l.xadd (type i64) cp (i 0) (i 1)) (ord sc))"],
    ["q", "l.alloc.fill", "(= (q ptr) (l.alloc.fill (i 24) (i 6152) (i 1)))"],
    ["o", "l.cas", "(= (o i64) (l.cas (type i64) cp (i 8) (i 0) (i 1)) (ord sc))"],
    ["s", "l.sys", "(= (s i64) (l.sys getpid))"]
  ];
}

/** Per effectful fixture: R10 refuses the dead result, and a clone with the instruction dropped fails effect accounting. */
export function xaBeLeafStEffCases(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    const f = xaBeLeafStFn(xaBeLeafStEffSrc(nth(2n, x)), "");
    const ref = xaBeLeafRwOfFn(f, [cons("p", "c-ptr")], "i64");
    return xaBeLeafStEffCases(tail(xs), cons(
      [
        ("r2-replay-rejects-dropped-unused-" + nth(1n, x)),
        xaBeLeafUbEffectsOkP(f, xaBeLeafStDropOp(f, "entry", nth(1n, x)), null),
        null
      ],
      cons(
        [("r2-r10-refuses-unused-" + nth(1n, x)), xaBeLeafRwR10(ref, nth(0n, x)), sym("fail")],
        cons([("r2-effect-class-" + nth(1n, x)), xaBeLeafRwEffectOpP(nth(1n, x)), true], acc)
      )
    ));
  }
}

/**
 * Sol R1 A3 / Sol R2-M1: R8 cold-block footprints; positive dead boxing and negatives (an effect after a non-terminal
 * call, a PURE instruction after the call, a second call, a box stored as a VALUE into a non-box destination, a box
 * escaping through the terminator). The single slow call must be the block's last instruction (Sections 3.4-3.5).
 */
export function xaBeLeafStR8Src(coldBody: unknown): unknown {
  return ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc trap) (caps ffi))" + " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0))) (br c ok cl)) (block ok () (ret x))" + " (block cl () (attrs cold) " + coldBody + ") (block sink ((v val)) (ret v))))");
}

export function xaBeLeafStR8(coldBody: unknown): unknown {
  return xaBeLeafRwR8(
    xaBeLeafRwOfFn(xaBeLeafStFn(xaBeLeafStR8Src(coldBody), ""), [cons("x", "i64")], "i64"),
    "cl"
  );
}

export function xaBeLeafStR8Cases(): unknown {
  const box = "(= (p ptr) (l.alloc (i 16) (i 4312))) (l.store (type i64) p (i 8) w) (= (b val) (l.tag p (i 5)))";
  const q = "(= (qb i64) (l.shr w (i 3))) (= (q ptr) (l.i64.to.ptr qb) (cap ffi))";
  return [
    [
      "r2-r8-dead-boxing-accepted",
      al_eq(xaBeLeafStR8((box + " (= (r val) (call.rt (sym rt_ffi_write_f64) x b)) (ret r)")), sym("fail")),
      null
    ],
    [
      "r2-r8-trap-block-accepted",
      al_eq(xaBeLeafStR8("(= (k i64) (l.add w (i 8))) (trap (sym type))"), sym("fail")),
      null
    ],
    [
      "r2-r8-effect-after-call-declines",
      xaBeLeafStR8((q + " (= (r val) (call.rt (sym rt_b_gt) x x)) (l.store (type i64) q (i 0) w) (ret r)")),
      sym("fail")
    ],
    [
      "r2-r8-second-call-declines",
      xaBeLeafStR8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (r2 val) (call.rt (sym rt_b_gt) r x)) (ret r2)"),
      sym("fail")
    ],
    [
      "r2-r8-box-stored-as-value-declines",
      xaBeLeafStR8((box + " " + q + " (l.store (type i64) q (i 0) b) (= (r val) (call.rt (sym rt_b_gt) x x)) (ret r)")),
      sym("fail")
    ],
    [
      "r2-r8-box-escapes-terminator-declines",
      xaBeLeafStR8((box + " (= (r val) (call.rt (sym rt_b_gt) x b)) (jump sink b)")),
      sym("fail")
    ],
    [
      "r2-r8-no-call-no-trap-declines",
      xaBeLeafStR8("(= (k i64) (l.add w (i 8))) (jump ok)"),
      sym("fail")
    ],
    [
      "r3-r8-pure-add-after-call-declines",
      xaBeLeafStR8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (k i64) (l.add w (i 8))) (ret r)"),
      sym("fail")
    ],
    [
      "r3-r8-pure-after-call-then-jump-declines",
      xaBeLeafStR8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (k i64) (l.shr w (i 3))) (jump sink r)"),
      sym("fail")
    ],
    [
      "r3-r8-pure-before-terminal-call-accepted",
      al_eq(xaBeLeafStR8("(= (k i64) (l.add w (i 8))) (= (r val) (call.rt (sym rt_b_gt) x x)) (ret r)"), sym("fail")),
      null
    ],
    [
      "r3-r8-terminal-call-then-jump-accepted",
      al_eq(xaBeLeafStR8("(= (r val) (call.rt (sym rt_b_gt) x x)) (jump sink r)"), sym("fail")),
      null
    ]
  ];
}

/**
 * Sol R1 C4: a chain of nb blocks whose entry holds ni dead pure instructions and whose last block returns a constant
 * (ni + 1 AIR-L instructions in all).
 */
export function xaBeLeafStChainSrc(nb: unknown, ni: unknown): unknown {
  return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val))" + xaBeLeafStDeadInsts(ni, 0n, "") + ((nb > 1n) ? " (jump c1))" : " (= (r val) (h.const (i 1))) (ret r))") + xaBeLeafStChainBlks(1n, nb, "") + "))");
}

export function xaBeLeafStDeadInsts(n: unknown, k: unknown, acc: unknown): unknown {
  if ((k >= n)) {
    return acc;
  } else {
    return xaBeLeafStDeadInsts(n, al_wrap((k + 1n)), (acc + " (= (d" + al_str(k) + " i64) (l.add (i " + al_str(k) + ") (i 1)))"));
  }
}

export function xaBeLeafStChainBlks(k: unknown, nb: unknown, acc: unknown): unknown {
  if ((k >= nb)) {
    return acc;
  } else if ((k === al_wrap((nb - 1n)))) {
    return (acc + " (block c" + al_str(k) + " () (= (r val) (h.const (i 1))) (ret r))");
  } else {
    return xaBeLeafStChainBlks(al_wrap((k + 1n)), nb, (acc + " (block c" + al_str(k) + " () (jump c" + al_str(al_wrap((k + 1n))) + "))"));
  }
}

export function xaBeLeafStChain(nb: unknown, ni: unknown): unknown {
  return xaBeLeafStUnify(xaBeLeafStChainSrc(nb, ni), [cons("x", "i64")], "i64");
}

/**
 * Wave 4C post-unbox size-cap helpers: `k` data-dependent non-collapsible `br` steps (`2k + 1` live blocks) and
 * `n` live chained `l.add` instructions (`n + 2` live AIR-L insts in 1 block).
 */
export function xaBeLeafStBrchainSrc(k: unknown): unknown {
  return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" + " (jump b0))" + xaBeLeafStBrchainBlks(0n, k, "") + "))");
}

export function xaBeLeafStBrchainBlks(i: unknown, k: unknown, acc: unknown): unknown {
  if ((i >= k)) {
    return (acc + " (block b" + al_str(i) + " () (ret x))");
  } else {
    return xaBeLeafStBrchainBlks(al_wrap((i + 1n)), k, (acc + " (block b" + al_str(i) + " () (= (c" + al_str(i) + " b1) (l.eq w (i " + al_str(al_wrap((al_wrap((i + 1n)) * 8n))) + ")))" + " (br c" + al_str(i) + " t" + al_str(i) + " b" + al_str(al_wrap((i + 1n))) + "))" + " (block t" + al_str(i) + " () (= (r" + al_str(i) + " val) (h.const (i " + al_str(i) + "))) (ret r" + al_str(i) + "))"));
  }
}

export function xaBeLeafStLiveinstSrc(n: unknown): unknown {
  return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (a0 i64) (l.val.bits x))" + xaBeLeafStLiveAdds(1n, n, "") + " (= (r val) (l.fix.word a" + al_str(n) + ")) (ret r))))");
}

export function xaBeLeafStLiveAdds(i: unknown, n: unknown, acc: unknown): unknown {
  if ((i > n)) {
    return acc;
  } else {
    return xaBeLeafStLiveAdds(al_wrap((i + 1n)), n, (acc + " (= (a" + al_str(i) + " i64) (l.add a" + al_str(al_wrap((i - 1n))) + " (i 8)))"));
  }
}

export function xaBeLeafStSizeCases(): unknown {
  const c96 = xaBeLeafStChain(96n, 0n);
  const f385 = xaBeLeafStFn(xaBeLeafStChainSrc(385n, 0n), "");
  const f769 = xaBeLeafStFn(xaBeLeafStChainSrc(769n, 0n), "");
  const mdStrMod = tail(xaAirParseStr("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block entry ((x val)) (= (k val) (h.const (data s0))) (ret x))))"));
  const mdStrFn = head(xaAirModFuncs(mdStrMod));
  const mdStrMd = xaBeLeafModDataPack(xaAirModData(mdStrMod));
  const mdLiveMod = tail(xaAirParseStr("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block entry ((x val)) (= (k val) (h.const (data s0))) (ret k))))"));
  const mdLiveFn = head(xaAirModFuncs(mdLiveMod));
  const mdLiveMd = xaBeLeafModDataPack(xaAirModData(mdLiveMod));
  const c512 = xaBeLeafStChain(512n, 0n);
  const mref = (
    pairp(c512)
      ? xaBeLeafUbReplay(
        xaBeLeafRwOfFn(xaBeLeafStFn(xaBeLeafStChainSrc(512n, 0n), ""), [cons("x", "i64")], "i64"),
        nth(2n, c512)
      )
      : null
  );
  return [
    ["r2-cap-96-blocks-accepted", pairp(c96), true],
    ["w4c-cap-pre-512-blocks-collapses-accepted", pairp(c512), true],
    [
      "w4c-cap-pre-512-idx-clean",
      (
        mapp(mref) &&
        (
          al_bool((xaListLen((mref.get("order") ?? null)) === 1n)) &&
          al_bool((al_len((mref.get("pc") ?? null)) === 0n))
        )
      ),
      true
    ],
    ["w4e-cap-pre-768-blocks-collapses-accepted", pairp(xaBeLeafStChain(768n, 0n)), true],
    ["w4e-cap-pre-769-blocks-declines", xaBeLeafStChain(769n, 0n), null],
    ["w4e-cap-pre-4096-insts-dce-accepted", pairp(xaBeLeafStChain(2n, 4095n)), true],
    ["w4e-cap-pre-4097-insts-declines", xaBeLeafStChain(2n, 4096n), null],
    [
      "w4d-cap-post-383-live-blocks-accepted",
      pairp(xaBeLeafStUnify(xaBeLeafStBrchainSrc(191n), [cons("x", "i64")], "i64")),
      true
    ],
    [
      "w4d-cap-post-385-live-blocks-declines",
      xaBeLeafStUnify(xaBeLeafStBrchainSrc(192n), [cons("x", "i64")], "i64"),
      null
    ],
    [
      "w4d-cap-post-3000-live-insts-accepted",
      pairp(xaBeLeafStUnify(xaBeLeafStLiveinstSrc(3000n), [cons("x", "i64")], "i64")),
      true
    ],
    [
      "w4d-cap-post-3073-live-insts-declines",
      xaBeLeafStUnify(xaBeLeafStLiveinstSrc(3073n), [cons("x", "i64")], "i64"),
      null
    ],
    [
      "w4c-r3-dead-nonbigint-data-accepted",
      pairp(xaBeLeafUnifyData(mdStrFn, [cons("x", "i64")], "i64", mdStrMd)),
      true
    ],
    [
      "w4c-r3-live-nonbigint-data-declines",
      xaBeLeafUnifyData(mdLiveFn, [cons("x", "i64")], "i64", mdLiveMd),
      null
    ],
    ["r2-cap-size-ok-385-blocks", xaBeLeafUbSizeOkP(f385), null],
    ["w4e-cap-pre-size-ok-769-blocks", xaBeLeafUbPreSizeOkP(f769), null],
    [
      "r2-cap-validator-rejects-oversize-fn-pre",
      (
        pairp(c96)
          ? xaBeLeafUbVerifyFn(f769, nth(1n, c96), [cons("x", "i64")], "i64", nth(2n, c96))
          : sym("no-clone")
      ),
      null
    ],
    [
      "w4c-cap-validator-rejects-oversize-lfn",
      (
        pairp(c96)
          ? xaBeLeafUbVerifyFn(
            xaBeLeafStFn(xaBeLeafStChainSrc(96n, 0n), ""),
            f385,
            [cons("x", "i64")],
            "i64",
            nth(2n, c96)
          )
          : sym("no-clone")
      ),
      null
    ],
    [
      "r2-cap-validator-accepts-96",
      (
        pairp(c96)
          ? xaBeLeafUbVerifyFn(
            xaBeLeafStFn(xaBeLeafStChainSrc(96n, 0n), ""),
            nth(1n, c96),
            [cons("x", "i64")],
            "i64",
            nth(2n, c96)
          )
          : sym("no-clone")
      ),
      true
    ]
  ];
}

/** Scaling guards: linear iv visits on a 301-block multi-`l.val.bits` DAG, and `"r6-an"` invalidation on non-R6 steps. */
export function xaBeLeafStAliasDagBlks(i: unknown, k: unknown, acc: unknown): unknown {
  if ((i >= k)) {
    return (acc + " (block b" + al_str(i) + " () (ret x))");
  } else {
    return xaBeLeafStAliasDagBlks(al_wrap((i + 1n)), k, (acc + " (block b" + al_str(i) + " () (= (w" + al_str(i) + " i64) (l.val.bits x)) (= (c" + al_str(i) + " b1) (l.eq w" + al_str(i) + " (i " + al_str(al_wrap((al_wrap((i + 1n)) * 8n))) + ")))" + " (br c" + al_str(i) + " t" + al_str(i) + " b" + al_str(al_wrap((i + 1n))) + "))" + " (block t" + al_str(i) + " () (= (r" + al_str(i) + " val) (h.const (i " + al_str(i) + "))) (ret r" + al_str(i) + "))"));
  }
}

export function xaBeLeafStScaleCases(): unknown {
  const dagSrc = ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b0))" + xaBeLeafStAliasDagBlks(0n, 150n, "") + "))");
  const dagFn = xaBeLeafStFn(dagSrc, "");
  const dagAn = xaBeLeafIvAnalyze(dagFn, mapPut(new Map(), "x", xaBeLeafIvSeed("tagged-61-signed")));
  const r6Src = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (dead i64) (l.add w (i 8))) (= (c b1) (l.eq w (i 8))) (br c t0 b1)) (block t0 () (= (r0 val) (h.const (i 1))) (ret r0)) (block b1 () (ret x))))";
  const r0 = xaBeLeafRwOfFn(xaBeLeafStFn(r6Src, ""), [cons("x", "i64")], "i64");
  const r1 = xaBeLeafUbStep(r0, [1n, sym("r6"), "t0"]);
  const r2 = (al_eq(r1, sym("fail")) ? sym("fail") : xaBeLeafUbStep(r1, [1n, sym("r10"), "dead"]));
  const r3 = (al_eq(r2, sym("fail")) ? sym("fail") : xaBeLeafUbStep(r2, [1n, sym("r6"), "b1"]));
  return [
    [
      "iv-dependents-ck-301-lvalbits-dag-succeeds",
      (al_bool((!(al_eq(dagAn, sym("fail"))))) && mapp(dagAn)),
      true
    ],
    [
      "r6-an-cached-after-inplace-r6",
      (al_bool((!(al_eq(r1, sym("fail"))))) && al_bool((!((r1.get("r6-an") ?? null) === null)))),
      true
    ],
    [
      "r6-an-cleared-by-non-r6-step",
      (al_bool((!(al_eq(r2, sym("fail"))))) && al_bool(((r2.get("r6-an") ?? null) === null))),
      true
    ],
    [
      "r6-after-non-r6-step-reproves",
      (al_bool((!(al_eq(r3, sym("fail"))))) && al_bool((!((r3.get("r6-an") ?? null) === null)))),
      true
    ]
  ];
}

/** Self-compare rf-map 'bot normalization (l.lt x x on [0, 1]) and R6 post-effect block rejection. */
export function xaBeLeafStR735Cases(): unknown {
  const scSrc = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (y i64) (l.and w (i 1))) (= (c b1) (l.lt y y)) (br c bad ok)) (block bad () (ret x)) (block ok () (= (r val) (h.const (i 1))) (ret r))))";
  const scFn = xaBeLeafStFn(scSrc, "");
  const scAn = xaBeLeafIvAnalyze(scFn, mapPut(new Map(), "x", xaBeLeafIvSeed("tagged-61-signed")));
  const scBi = (al_eq(scAn, sym("fail")) ? null : xaBeLeafIvBrInfo(scAn, 0n));
  const r6Src = "(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects write) (caps ffi)) (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p)) (= (b i64) (l.shr wp (i 3))) (= (q ptr) (l.i64.to.ptr b) (cap ffi)) (l.store (type i32) q (i 0) wp) (ret x))))";
  const r6Ref = xaBeLeafRwOfFn(xaBeLeafStFn(r6Src, ""), [cons("p", "c-ptr"), cons("x", "i64")], "u32");
  return [
    ["rf-map-same-key-bot-normalized", (pairp(scBi) && al_eq(nth(1n, scBi), sym("bot"))), true],
    ["rf-map-same-key-proves-false", (pairp(scBi) && al_eq(nth(0n, scBi), sym("false"))), true],
    ["r6-rejects-chk-bail-after-own-block-store", xaBeLeafRwR6(r6Ref, "entry"), sym("fail")]
  ];
}

/**
 * Wave 4E adversarial regression pins (R5u64a fake head / unchecked fast-arm / nc==4 side effect / maybe-rebox cm /
 * non-deleted head l.select; R5s aliased mutable subtag-104 vector).
 */
export function xaBeLeafStW4eRtCases(): unknown {
  const md = xaBeLeafModDataPack([["bg_u64max", "bigint", 18446744073709551615n], ["bg_smin", "bigint", -9223372036854775808n]]);
  const pFa = ("(air-module m (data bg_u64max bigint 18446744073709551615) (data bg_smin bigint -9223372036854775808)" + " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))" + "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (ks val) (h.const (data bg_smin)))" + "   (= (u val) (call.rt (sym rt_div2) ku n)) (= (xw i64) (l.val.bits x)) (= (xs i64) (l.sar xw (i 3)))" + "   (= (xt i64) (l.and xs (i 7))) (= (xc b1) (l.eq xt (i 0))) (br xc fn cn))" + "  (block fn () (= (k0 val) (h.const (i 0))) (jump jn k0))" + "  (block cn () (attrs cold) (= (ad val) (call.rt (sym rt_add2) ks u)) (jump jn ad))" + "  (block jn ((rv val)) (= (rw i64) (l.val.bits rv)) (= (rt i64) (l.and rw (i 7))) (= (rc b1) (l.eq rt (i 0))) (br rc cf cc))" + "  (block cf () (= (fc b1) (l.lt rw (i 0))) (br fc r1 r0))" + "  (block cc () (attrs cold) (= (z1 val) (h.const (i 0))) (= (cr val) (call.rt (sym rt_b_lt) rv z1))" + "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))" + "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))" + "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
  const pFc = ("(air-module m (data bg_u64max bigint 18446744073709551615)" + " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))" + "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))" + "   (= (xw i64) (l.val.bits x)) (= (xs i64) (l.sar xw (i 3))) (= (xt i64) (l.and xs (i 7))) (= (xc b1) (l.eq xt (i 0))) (br xc cf cc))" + "  (block cf () (= (fc b1) (l.eq xw (i 80))) (br fc r1 r0))" + "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_lt) u n))" + "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))" + "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))" + "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
  const pRc = ("(air-module m (data bg_u64max bigint 18446744073709551615)" + " (func f ((n val) (m val) (b val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block entry ((n val) (m val) (b val)) (= (nw i64) (l.val.bits n)) (= (mw i64) (l.val.bits m))" + "   (= (bw i64) (l.val.bits b)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b0 bad))" + "  (block b0 () (= (c1 b1) (l.gt mw (i 0))) (br c1 b0b bad))" + "  (block b0b () (= (c2 b1) (l.ge bw (i 0))) (br c2 b1 bad))" + "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u1 val) (call.rt (sym rt_div2) ku n)) (jump b2))" + "  (block b2 () (= (u2 val) (call.rt (sym rt_div2) ku m)) (= (uw i64) (l.val.bits u1)) (= (orw i64) (l.or uw bw))" + "   (= (tg i64) (l.and orw (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))" + "  (block cf () (= (fc b1) (l.lt uw bw)) (br fc (jn u1) (jn u2)))" + "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_lt) u1 b)) (= (cw i64) (l.val.bits cr))" + "   (= (cc0 b1) (l.ne cw (i 7))) (br cc0 (jn u1) (jn u2)))" + "  (block jn ((c val)) (= (cw2 i64) (l.val.bits c)) (= (orw2 i64) (l.or cw2 bw)) (= (tg2 i64) (l.and orw2 (i 7)))" + "   (= (tc2 b1) (l.eq tg2 (i 0))) (br tc2 cf2 cc2))" + "  (block cf2 () (= (fc2 b1) (l.lt cw2 bw)) (br fc2 r1 r0))" + "  (block cc2 () (attrs cold) (= (cr2 val) (call.rt (sym rt_b_lt) c b)) (= (cw3 i64) (l.val.bits cr2))" + "   (= (cc20 b1) (l.ne cw3 (i 7))) (br cc20 r1 r0))" + "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))" + "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
  const pHs = ("(air-module m (data bg_u64max bigint 18446744073709551615)" + " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))" + "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))" + "   (= (s val) (l.select c0 u x)) (ret s))" + "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
  const pVm = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + " (block entry ((x val)) (= (p ptr) (l.alloc (i 32) (i 8296))) (l.store (type i64) p (i 8) (i 2))" + "  (l.store (type val) p (i 16) x) (l.store (type val) p (i 24) x) (= (b val) (l.tag p (i 5))) (jump b1 b))" + " (block b1 ((al val)) (= (k99 val) (h.const (i 99))) (l.store (type val) al (i 11) k99)" + "  (= (v val) (l.load (type val) b (i 11))) (ret v))))");
  const pNc4 = ("(air-module m (data bg_u64max bigint 18446744073709551615)" + " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))" + "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))" + "   (= (uw i64) (l.val.bits u)) (= (ow i64) (l.or uw nw)) (= (tg i64) (l.and ow (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))" + "  (block cf () (= (fc b1) (l.lt uw nw)) (br fc r1 r0))" + "  (block cc () (attrs cold) (= (sd val) (call.rt (sym rt_b_println) x)) (= (cr val) (call.rt (sym rt_b_lt) u n))" + "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))" + "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))" + "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
  const pGe = ("(air-module m (data bg_u64max bigint 18446744073709551615)" + " (func f ((n val) (b val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block entry ((n val) (b val)) (= (nw i64) (l.val.bits n)) (= (bw i64) (l.val.bits b))" + "   (= (c0 b1) (l.gt nw (i 0))) (br c0 b0 bad))" + "  (block b0 () (= (c1 b1) (l.ge bw (i 0))) (br c1 b1 bad))" + "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))" + "   (= (uw i64) (l.val.bits u)) (= (ow i64) (l.or uw bw)) (= (tg i64) (l.and ow (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))" + "  (block cf () (= (fc b1) (l.ge uw bw)) (br fc (jn u) (jn b)))" + "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_ge) u b)) (= (cw i64) (l.val.bits cr))" + "   (= (cc0 b1) (l.ne cw (i 7))) (br cc0 (jn u) (jn b)))" + "  (block jn ((rv val)) (ret rv)) (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
  return [
    [
      "w4e-rt-r5u64a-fake-head-arith-declines",
      xaBeLeafRwR5u64a(
        xaBeLeafRwOfFnEx(
          xaBeLeafStFn(pFa, ""),
          [cons("n", "int"), cons("x", "int")],
          "i64",
          xaBeLeafMdBigs(md)
        )
      ),
      sym("fail")
    ],
    [
      "w4e-rt-r5u64a-fake-head-cmp-declines",
      xaBeLeafRwR5u64a(
        xaBeLeafRwOfFnEx(
          xaBeLeafStFn(pFc, ""),
          [cons("n", "int"), cons("x", "int")],
          "i64",
          xaBeLeafMdBigs(md)
        )
      ),
      sym("fail")
    ],
    [
      "w4e-rt-r5u64a-cmp-nc4-sideeff-declines",
      xaBeLeafRwR5u64a(
        xaBeLeafRwOfFnEx(
          xaBeLeafStFn(pNc4, ""),
          [cons("n", "int"), cons("x", "int")],
          "i64",
          xaBeLeafMdBigs(md)
        )
      ),
      sym("fail")
    ],
    [
      "w4e-rt-r5u64a-cmp-nonrebox-arm-escape-declines",
      xaBeLeafRwR5u64a(
        xaBeLeafRwOfFnEx(
          xaBeLeafStFn(pGe, ""),
          [cons("n", "int"), cons("b", "int")],
          "i64",
          xaBeLeafMdBigs(md)
        )
      ),
      sym("fail")
    ],
    [
      "w4e-rt-r5u64a-rebox-cm-param-accepts-clean",
      pairp(
        xaBeLeafUnifyData(
          xaBeLeafStFn(pRc, ""),
          [cons("n", "int"), cons("m", "int"), cons("b", "int")],
          "i64",
          md
        )
      ),
      true
    ],
    [
      "w4e-rt-r5u64a-head-select-escape-declines",
      xaBeLeafRwR5u64a(
        xaBeLeafRwOfFnEx(
          xaBeLeafStFn(pHs, ""),
          [cons("n", "int"), cons("x", "int")],
          "i64",
          xaBeLeafMdBigs(md)
        )
      ),
      sym("fail")
    ],
    [
      "w4e-rt-r5s-aliased-vec-mut-declines",
      xaBeLeafRwR5s(xaBeLeafRwOfFnEx(xaBeLeafStFn(pVm, ""), [cons("x", "int")], "i64", new Map()), "p"),
      sym("fail")
    ]
  ];
}

/** Round-2 rewrite / replay / admission cases. */
export function xaBeLeafStR2RwCases(): unknown {
  const p4 = xaBeLeafStUnify(xaBeLeafStP4Src(), [cons("p", "c-ptr"), cons("o", "i32")], "int");
  const p4c = xaBeLeafStUnify(xaBeLeafStP4cSrc(), [cons("p", "c-ptr"), cons("o", "i32")], "int");
  const xadd = xaBeLeafStUnify(xaBeLeafStEffSrc(nth(2n, head(xaBeLeafStEffInsts()))), [cons("p", "c-ptr")], "i64");
  return xaAppendFast(
    [
      [
        "r2-p4-dominating-sum-guard-r3",
        (pairp(p4) && al_bool((!(member("r3", xaBeLeafStRules(nth(2n, p4))) === null)))),
        true
      ],
      ["r2-p4c-sibling-sum-declines", p4c, null],
      ["r2-live-unused-xadd-declines", xadd, null],
      [
        "r2-effects-ok-identity",
        (() => {
          const f = xaBeLeafStFn(xaBeLeafStEffSrc(nth(2n, head(xaBeLeafStEffInsts()))), "");
          return xaBeLeafUbEffectsOkP(f, f, null);
        })(),
        true
      ],
      ["r2-pure-op-whitelist-l-add", xaBeLeafRwPureOpP("l.add"), true],
      ["r2-unknown-op-effectful", xaBeLeafRwEffectOpP("l.future.op"), true],
      ["r2-fp-op-effectful", xaBeLeafRwEffectOpP("l.fadd"), true]
    ],
    xaAppendFast(
      xaBeLeafStEffCases(xaBeLeafStEffInsts(), null),
      xaAppendFast(
        xaBeLeafStR8Cases(),
        xaAppendFast(
          xaBeLeafStSizeCases(),
          xaAppendFast(xaBeLeafStScaleCases(), xaAppendFast(xaBeLeafStR735Cases(), xaBeLeafStW4eRtCases()))
        )
      )
    )
  );
}

/** All Part A and Part B self-tests: "OK <n>" or raises. */
export function xaBeLeafSelftestAll(): unknown {
  const a = xaBeLeafIvSelftest();
  const b = xaBeLeafUnifySelftest();
  const c = xaBeLeafReplaySelftest();
  const d = xaBeLeafVerifySelftest();
  const e = xaBeLeafBackendSelftest();
  const f = xaBeLeafPartcSelftest();
  return ("OK iv=" + a + " unify=" + b + " replay=" + c + " verify=" + d + " backend=" + e + " partc=" + f);
}

