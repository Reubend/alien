// [Alien pure view (ts) | 36 fns, 0 structs | 1 effectful]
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
function al_idx(i: any): number { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True when instruction ins occurs in the list xs. */
export function xaBeLeafStHasInsP(xs: unknown, ins: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), ins)) {
    return true;
  } else {
    return xaBeLeafStHasInsP(tail(xs), ins);
  }
}

/**
 * Unify fixture src and run the x86-64 clone with every independent check, volatile target (Win64 when win64-p):
 * the tier (1 or 2), or 0 when declined.
 */
export function xaBeLeafStX64Tier(src: unknown, cps: unknown, cret: unknown, win64P: unknown): unknown {
  const u = xaBeLeafUnify(xaBeLeafStFn(src, ""), cps, cret);
  if ((u === null)) {
    return -1n;
  } else {
    const tags = nth(3n, u);
    const tl = xaBeLeafUbTagList(xaAirFnParams(xaBeLeafStFn(src, "")), tags);
    const ir = xaBeX64LeafUCompile(
      nth(0n, u),
      "f",
      "t",
      (al_truthy(win64P) ? xaBeX64LeafRaTgtWin64() : xaBeX64LeafRaTgtSysv()),
      null
    );
    const fixr = xaBeX64LeafFixRegsTags(
      xaBeLeafEntryParams(cps, tl),
      (al_truthy(win64P) ? [1n, 2n, 8n, 9n] : [7n, 6n, 2n, 1n, 8n, 9n]),
      0n,
      null
    );
    const r = xaBeX64LeafUCloneChecked(
      ir,
      "f",
      "t",
      fixr,
      win64P,
      null,
      xaBeLeafMemOkP(nth(0n, u), tl),
      null,
      nth(4n, u)
    );
    if ((r === null)) {
      return 0n;
    } else {
      return al_vec_ref(r, 1n);
    }
  }
}

/** Same on AArch64: the tier, 0 when declined, -1 when the unified pipeline declined. */
export function xaBeLeafStA64Tier(src: unknown, cps: unknown, cret: unknown): unknown {
  const u = xaBeLeafUnify(xaBeLeafStFn(src, ""), cps, cret);
  if ((u === null)) {
    return -1n;
  } else {
    const tl = xaBeLeafUbTagList(xaAirFnParams(xaBeLeafStFn(src, "")), nth(3n, u));
    const rc = xaBeLeafCountRegs(cps, 0n, 0n);
    const ir = xaBeA64LeafUCompile(nth(0n, u), "f", "t", xaBeA64LeafRaTgt());
    const r = xaBeA64LeafUCloneChecked(
      ir,
      "f",
      "t",
      xaBeA64LeafFixRegs(xaBeLeafEntryParams(cps, tl), 0n, null),
      head(rc),
      tail(rc),
      xaBeLeafCloneRetTy(nth(0n, u)),
      null,
      xaBeLeafMemOkP(nth(0n, u), tl),
      nth(4n, u)
    );
    if ((r === null)) {
      return 0n;
    } else {
      return al_vec_ref(r, 1n);
    }
  }
}

/** Compile the unified clone of fixture src for AArch64: the raw MIR list or nil (debug helper). */
export function xaBeLeafStA64Mir(src: unknown, cps: unknown, cret: unknown): unknown {
  const u = xaBeLeafUnify(xaBeLeafStFn(src, ""), cps, cret);
  if ((u === null)) {
    return null;
  } else {
    return xaBeA64LeafUCompile(nth(0n, u), "f", "t", xaBeA64LeafRaTgt());
  }
}

/**
 * Debug entry: unify function fname of the AIR-L module text in file path (C params cps, C return cret) and compile
 * its clone for x86-64 (win64-p, cs-p select the RA target): `(lfn-ok mir clone)`.
 */
/** @caps (!fs-ro) */
export function xaBeLeafStDbgX64(path: unknown, fname: unknown, cps: unknown, cret: unknown, win64P: unknown, csP: unknown): unknown {
  const f = xaBeLeafStFn(readFile(path), fname);
  const u = xaBeLeafUnify(f, cps, cret);
  if ((u === null)) {
    return [null, null, null];
  } else {
    const ir = xaBeX64LeafUCompile(
      nth(0n, u),
      "f",
      "t",
      (al_truthy(csP) ? xaBeX64LeafRaTgtCs(win64P) : (al_truthy(win64P) ? xaBeX64LeafRaTgtWin64() : xaBeX64LeafRaTgtSysv())),
      null
    );
    return [true, ir, ((ir === null) ? null : xaBeX64LeafCloneU(ir, "f", "t", null, win64P, csP, null, true))];
  }
}

export function xaBeLeafStCtxCases(): unknown {
  const f = xaBeLeafStBailFn();
  const fm = mapPut(new Map(), xaAirFnName(f), ["f", ""]);
  const x = xaBeX64CompileFnRaSvTdNhr(
    f,
    fm,
    xaBeLeafCtxDataMap("t", null),
    xaCmodNew(),
    null,
    true,
    xaBeX64LeafRaTgtSysv(),
    new Map(),
    null,
    null,
    null
  );
  const a = xaBeA64CompileFnWithTgtSvNhr(
    f,
    fm,
    xaBeLeafCtxDataMap("t", null),
    xaCmodNew(),
    null,
    true,
    xaBeA64LeafRaTgt(),
    new Map(),
    null
  );
  return [
    ["x64-ctx-lowers-to-jmp-bail", xaBeLeafStHasInsP(nth(0n, tail(x)), [7n, ".Lleaf_bail_t"]), true],
    ["a64-ctx-lowers-to-b-bail", xaBeLeafStHasInsP(nth(0n, tail(a)), [sym("b"), ".Lleaf_bail_t"]), true],
    ["ctx-of-plain-map", xaBeLeafCtxOf(new Map()), null],
    [
      "ctx-of-string-key",
      xaBeLeafCtxOf(mapPut(new Map(), "xa-leaf-clone-ctx", [sym("leaf-ctx"), "t", ".Lleaf_bail_t", null])),
      null
    ],
    [
      "ctx-of-forged-shape",
      xaBeLeafCtxOf(mapPut(new Map(), sym("xa-leaf-clone-ctx"), [sym("leaf-ctx"), "t"])),
      null
    ],
    [
      "ctx-of-forged-tag",
      xaBeLeafCtxOf(mapPut(new Map(), sym("xa-leaf-clone-ctx"), [sym("other"), "t", ".L", null])),
      null
    ],
    ["ctx-of-valid", al_vec_ref(xaBeLeafCtxOf(xaBeLeafCtxDataMap("k", null)), 2n), ".Lleaf_bail_k"],
    [
      "three-symbol-names",
      [xaBeLeafFastLbl("k"), xaBeLeafSlowLbl("k"), xaBeLeafBailLbl("k")],
      ["xa_lf_fast_k", "xa_lf_slow_k", ".Lleaf_bail_k"]
    ]
  ];
}

export function xaBeLeafStTierCases(): unknown {
  return [
    ["x64-pkt-parse-tier1", xaBeLeafStX64Tier(xaBeLeafFxPkt(), xaBeLeafStPp(), "int", null), 1n],
    ["x64-add1-tier2", xaBeLeafStX64Tier(xaBeLeafFxAdd1(), [cons("x", "i64")], "i64", null), 2n],
    ["x64-read-u8-tier1", xaBeLeafStX64Tier(xaBeLeafFxReadu8(), [cons("p", "c-ptr")], "i64", null), 1n],
    [
      "x64-write-i32-tier2",
      xaBeLeafStX64Tier(xaBeLeafFxWritei32(), [cons("p", "c-ptr"), cons("v", "i64")], "i64", null),
      2n
    ],
    ["x64-u64-mix-tier1", xaBeLeafStX64Tier(xaBeLeafFxU64mix(), xaBeLeafStUu(), "u64", null), 1n],
    ["x64-win64-pkt-parse-tier1", xaBeLeafStX64Tier(xaBeLeafFxPkt(), xaBeLeafStPp(), "int", true), 1n],
    ["x64-f64add-tier1", xaBeLeafStX64Tier(xaBeLeafFxF64add(), xaBeLeafStFf(), "f64", null), 1n],
    [
      "x64-noop-alloc-declined",
      xaBeLeafStX64Tier(xaBeLeafFxNoop(), [cons("x", "i64")], "i64", null),
      -1n
    ],
    ["a64-pkt-parse-tier1", xaBeLeafStA64Tier(xaBeLeafFxPkt(), xaBeLeafStPp(), "int"), 1n],
    ["a64-add1-tier2", xaBeLeafStA64Tier(xaBeLeafFxAdd1(), [cons("x", "i64")], "i64"), 2n],
    ["a64-read-u8-tier1", xaBeLeafStA64Tier(xaBeLeafFxReadu8(), [cons("p", "c-ptr")], "i64"), 1n],
    [
      "a64-write-i32-tier2",
      xaBeLeafStA64Tier(xaBeLeafFxWritei32(), [cons("p", "c-ptr"), cons("v", "i64")], "i64"),
      2n
    ],
    ["a64-u64-mix-tier1", xaBeLeafStA64Tier(xaBeLeafFxU64mix(), xaBeLeafStUu(), "u64"), 1n],
    ["a64-f64add-tier1", xaBeLeafStA64Tier(xaBeLeafFxF64add(), xaBeLeafStFf(), "f64"), 1n]
  ];
}

export function xaBeLeafStDescCases(): unknown {
  const d2 = xaBeX64LeafMkDesc("sysv", [3n, 12n], true, [cons(sym("g"), 7n), cons(sym("g"), 6n)], 0n);
  const d3 = xaBeX64LeafMkDesc("sysv", [3n, 12n, 13n], null, null, 16n);
  const a3 = xaBeA64LeafMkDesc([19n, 20n, 21n], true, [cons(sym("g"), 0n), cons(sym("f"), 0n)]);
  const bad = xaBeLeafStFramelessCsBad();
  return [
    ["x64-desc-k2-raw-ok", xaBeLeafDescOkP(d2, 2n), true],
    ["x64-desc-k2-raw-n16", xaBeLeafDescN(d2), 16n],
    ["x64-desc-k3-spill-align", (al_wrap((al_wrap((8n * 3n)) + xaBeLeafDescN(d3))) & 15n), 0n],
    ["x64-desc-k3-ok", xaBeLeafDescOkP(d3, 1n), true],
    ["a64-desc-odd-cs-ok", xaBeLeafDescOkP(a3, 2n), true],
    ["a64-desc-odd-cs-n", xaBeLeafDescN(a3), 48n],
    [
      "x64-desc-rejects-rbp-cs",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", true, null, [5n], 8n, null), 1n),
      null
    ],
    [
      "x64-desc-rejects-r11-cs",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", true, null, [11n], 8n, null), 1n),
      null
    ],
    [
      "x64-desc-rejects-dup-cs",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", true, null, [3n, 3n], 0n, null), 1n),
      null
    ],
    [
      "x64-desc-rejects-misaligned",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", true, null, [3n], 0n, null), 1n),
      null
    ],
    [
      "x64-desc-rejects-save-outside",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", true, true, null, 16n, [[sym("g"), 7n, -24n]]), 2n),
      null
    ],
    [
      "x64-desc-rejects-overlap",
      xaBeLeafDescOkP(
        xaBeLeafMkDesc("x86-64", "sysv", true, true, null, 16n, [[sym("g"), 7n, -8n], [sym("g"), 6n, -8n]]),
        2n
      ),
      null
    ],
    [
      "x64-desc-win64-tier2-cap",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, null, null, 4000n, null), 2n),
      null
    ],
    [
      "x64-desc-win64-tier1-4000",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, null, null, 4000n, null), 1n),
      true
    ],
    [
      "x64-desc-win64-tier2-1024",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, null, null, 1024n, null), 2n),
      true
    ],
    [
      "x64-desc-win64-tier2-1040",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, null, null, 1040n, null), 2n),
      null
    ],
    [
      "x64-desc-win64-tier2-1032-cs1",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, null, [3n], 1032n, null), 2n),
      null
    ],
    [
      "x64-desc-win64-tier1-1040",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, null, null, 1040n, null), 1n),
      true
    ],
    [
      "x64-desc-win64-tier1-3984",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "win64", true, null, null, 3984n, null), 1n),
      true
    ],
    [
      "x64-desc-rejects-4097",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", true, null, null, 4112n, null), 1n),
      null
    ],
    [
      "a64-desc-rejects-x18",
      xaBeLeafDescOkP(xaBeLeafMkDesc("aarch64", "aapcs64", true, null, [18n], 16n, null), 1n),
      null
    ],
    [
      "a64-desc-rejects-x28",
      xaBeLeafDescOkP(xaBeLeafMkDesc("aarch64", "aapcs64", true, null, [28n], 16n, null), 1n),
      null
    ],
    ["frameless-desc-ok", xaBeLeafDescOkP(xaBeLeafFramelessDesc("x86-64", "sysv"), 1n), true],
    ["frameless-desc-with-cs-bad", bad, null],
    [
      "x64-prologue",
      xaBeX64LeafPrologue(d2),
      [
        [18n, 5n],
        [1n, 5n, 4n],
        [18n, 3n],
        [18n, 12n],
        [12n, 4n, 16n],
        [3n, 5n, -24n, 7n],
        [3n, 5n, -32n, 6n]
      ]
    ],
    [
      "x64-epilogue-reverse-pops",
      xaBeX64LeafEpilogue(d2, [21n]),
      [[11n, 4n, 16n], [19n, 12n], [19n, 3n], [19n, 5n], [21n]]
    ],
    [
      "x64-bail-stub",
      xaBeX64LeafBailStub(d2, "k"),
      [
        [0n, ".Lleaf_bail_k"],
        [2n, 7n, 5n, -24n],
        [2n, 6n, 5n, -32n],
        [11n, 4n, 16n],
        [19n, 12n],
        [19n, 3n],
        [19n, 5n],
        [7n, "xa_lf_slow_k"]
      ]
    ],
    [
      "a64-prologue-xzr-pair",
      xaBeA64LeafPrologue(a3),
      [
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 48n],
        [sym("stp-off"), 19n, 20n, 29n, -2n],
        [sym("stp-off"), 21n, 31n, 29n, -4n],
        [sym("stur-x"), 0n, 29n, -40n],
        [sym("stur-d"), 0n, 29n, -48n]
      ]
    ],
    [
      "a64-epilogue",
      xaBeA64LeafEpilogue(a3, [sym("ret")]),
      [
        [sym("ldp-off"), 19n, 20n, 29n, -2n],
        [sym("ldp-off"), 21n, 31n, 29n, -4n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]
    ]
  ];
}

/** A frameless descriptor that nevertheless names a callee-saved register (must be rejected). */
export function xaBeLeafStFramelessCsBad(): unknown {
  return xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", null, null, [3n], 0n, null), 1n);
}

export function xaBeLeafStMirCases(): unknown {
  const lm = mapPut(new Map(), ".Lx", true);
  const sys = xaBeX64LeafRmask(null, null);
  const sysCs = xaBeX64LeafRmask(null, true);
  const w64 = xaBeX64LeafRmask(true, null);
  const s0 = [3n, 0n, 0n];
  const sCs = [524291n, 0n, 0n];
  return [
    [
      "x64-load-base-rdi-mem",
      al_bool((xaBeX64LeafMirRegs([2n, 0n, 7n, 8n], lm, sys, null, true) > 0n)),
      true
    ],
    ["x64-load-without-mem-p", xaBeX64LeafMirRegs([2n, 0n, 7n, 8n], lm, sys, null, null), -1n],
    ["x64-gs-load", xaBeX64LeafMirRegs([70n, 0n, 504n], lm, sys, null, true), -1n],
    ["x64-rsp-base", xaBeX64LeafMirRegs([2n, 0n, 4n, 8n], lm, sys, null, true), -1n],
    ["x64-rbp-base-no-spill", xaBeX64LeafMirRegs([2n, 0n, 5n, -8n], lm, sys, null, true), -1n],
    [
      "x64-rbp-spill-slot",
      al_bool((xaBeX64LeafMirRegs([2n, 0n, 5n, -16n], lm, sys, null, [true, -24n, -8n]) > 0n)),
      true
    ],
    [
      "x64-rbp-spill-out-of-range",
      xaBeX64LeafMirRegs([2n, 0n, 5n, -32n], lm, sys, null, [true, -24n, -8n]),
      -1n
    ],
    ["x64-win64-xmm6", xaBeX64LeafMirRegs([95n, 6n, 7n, 0n], lm, w64, true, true), -1n],
    ["x64-win64-rdi-forbidden", xaBeX64LeafMirRegs([1n, 0n, 7n], lm, w64, true, null), -1n],
    ["x64-div-r32-forbidden", xaBeX64LeafMirRegs([238n, 11n], lm, sys, null, true), -1n],
    ["x64-index-rsp-forbidden", xaBeX64LeafMirRegs([44n, 0n, 7n, 4n], lm, sys, null, true), -1n],
    [
      "x64-index-r12-allowed",
      al_bool((xaBeX64LeafMirRegs([44n, 0n, 7n, 12n], lm, sysCs, null, true) > 0n)),
      true
    ],
    ["x64-disp-over-int32", xaBeX64LeafMirRegs([2n, 0n, 7n, 4294967296n], lm, sys, null, true), -1n],
    ["x64-call-forbidden", xaBeX64LeafMirRegs([9n, "rt_div_zero"], lm, sys, null, true), -1n],
    ["x64-rbx-needs-cs", xaBeX64LeafMirRegs([1n, 3n, 0n], lm, sys, null, null), -1n],
    ["x64-rbx-with-cs", al_bool((xaBeX64LeafMirRegs([1n, 3n, 0n], lm, sysCs, null, null) > 0n)), true],
    ["x64-branch-outside", xaBeX64LeafMirRegs([7n, ".Lnope"], lm, sys, null, null), -1n],
    ["x64-div-r", xaBeX64LeafMirRegs([65n, 11n], lm, sys, null, null), 2055n],
    [
      "a64-x18-write",
      xaBeA64LeafUMins([sym("movz"), 18n, 0n, 0n], s0, xaBeA64LeafGmask(null), null),
      sym("fail")
    ],
    [
      "a64-x28-read",
      xaBeA64LeafUMins([sym("mov-rr"), 0n, 28n], s0, xaBeA64LeafGmask(true), null),
      sym("fail")
    ],
    [
      "a64-d8-write",
      xaBeA64LeafUMins([sym("fmov-dx"), 8n, 0n], s0, xaBeA64LeafGmask(null), null),
      sym("fail")
    ],
    [
      "a64-ldr-sp-base",
      xaBeA64LeafUMins([sym("ldr-x"), 0n, 31n, 0n], s0, xaBeA64LeafGmask(null), true),
      sym("fail")
    ],
    [
      "a64-ldr-x29-base",
      xaBeA64LeafUMins([sym("ldr-x"), 0n, 29n, 0n], s0, xaBeA64LeafGmask(null), true),
      sym("fail")
    ],
    [
      "a64-ldr-misaligned",
      xaBeA64LeafUMins([sym("ldr-x"), 0n, 1n, 4n], s0, xaBeA64LeafGmask(null), true),
      sym("fail")
    ],
    [
      "a64-ldr-ok",
      vecp(xaBeA64LeafUMins([sym("ldr-x"), 2n, 1n, 8n], s0, xaBeA64LeafGmask(null), true)),
      true
    ],
    [
      "a64-ldr-without-mem-p",
      xaBeA64LeafUMins([sym("ldr-x"), 2n, 1n, 8n], s0, xaBeA64LeafGmask(null), null),
      sym("fail")
    ],
    [
      "a64-x19-needs-cs",
      xaBeA64LeafUMins([sym("mov-rr"), 19n, 0n], s0, xaBeA64LeafGmask(null), null),
      sym("fail")
    ],
    [
      "a64-x19-with-cs-split-masks",
      al_vec_ref(xaBeA64LeafUMins([sym("add-r"), 0n, 19n, 1n], sCs, xaBeA64LeafGmask(true), null), 2n),
      0n
    ],
    [
      "a64-udiv32-forbidden",
      xaBeA64LeafUMins([sym("udiv32"), 0n, 0n, 1n], s0, xaBeA64LeafGmask(null), true),
      sym("fail")
    ],
    [
      "a64-bl-forbidden",
      xaBeA64LeafUMins([sym("bl"), "rt_div_zero"], s0, xaBeA64LeafGmask(null), true),
      sym("fail")
    ]
  ];
}

export function xaBeLeafStFlagCases(): unknown {
  return [
    ["x64-mov-no-write", xaBeX64LeafFlagsMayWriteP([1n, 0n, 1n]), null],
    ["x64-cqo-no-write", xaBeX64LeafFlagsMayWriteP([52n]), null],
    ["x64-setcc-no-write", xaBeX64LeafFlagsMayWriteP([140n, "e", 0n]), null],
    ["x64-shl-cl-writes", xaBeX64LeafFlagsMayWriteP([57n, 0n]), true],
    ["x64-shr-cl-writes", xaBeX64LeafFlagsMayWriteP([58n, 0n]), true],
    ["x64-sar-cl-writes", xaBeX64LeafFlagsMayWriteP([67n, 0n]), true],
    ["x64-shl-imm-writes", xaBeX64LeafFlagsMayWriteP([34n, 0n, 3n]), true],
    ["x64-ror-writes", xaBeX64LeafFlagsMayWriteP([183n, 0n, 5n]), true],
    ["x64-imul-writes", xaBeX64LeafFlagsMayWriteP([37n, 0n, 1n]), true],
    ["x64-div-writes", xaBeX64LeafFlagsMayWriteP([65n, 11n]), true],
    ["x64-unknown-writes", xaBeX64LeafFlagsMayWriteP([999n, 0n]), true],
    ["a64-csel-no-write", xaBeA64LeafNzcvMayWriteP([sym("csel"), 0n, 1n, 2n, "eq"]), null],
    ["a64-and-bm-no-write", xaBeA64LeafNzcvMayWriteP([sym("and-bm"), 0n, 1n, 1n, 0n, 7n]), null],
    ["a64-tst-bm-writes", xaBeA64LeafNzcvMayWriteP([sym("tst-bm"), 0n, 0n, 7n]), true],
    ["a64-tst-bm0-writes", xaBeA64LeafNzcvMayWriteP([sym("tst-bm0"), 0n, 0n, 7n]), true],
    ["a64-adds-writes", xaBeA64LeafNzcvMayWriteP([sym("adds-r"), 0n, 1n, 2n]), true],
    ["a64-cmp-writes", xaBeA64LeafNzcvMayWriteP([sym("cmp-i"), 0n, 0n]), true],
    ["a64-udiv-writes", xaBeA64LeafNzcvMayWriteP([sym("udiv"), 0n, 1n, 2n]), true],
    ["a64-unknown-writes", xaBeA64LeafNzcvMayWriteP([sym("frob"), 0n]), true]
  ];
}

export function xaBeLeafStPrefixOk(xs: unknown, isa: unknown): unknown {
  return xaBeLeafPrefixOkP(xaAirListToVec(xs), isa, ".Lb");
}

export function xaBeLeafStPrefixCases(): unknown {
  return [
    [
      "x64-pre-test-then-bail",
      xaBeLeafStPrefixOk([[0n, ".L0"], [28n, 7n, 7n], [5n, "e", ".Lb"], [2n, 0n, 7n, 0n], [21n]], "x86-64"),
      true
    ],
    [
      "x64-load-before-bail",
      xaBeLeafStPrefixOk([[0n, ".L0"], [2n, 0n, 7n, 0n], [28n, 0n, 0n], [5n, "e", ".Lb"], [21n]], "x86-64"),
      null
    ],
    [
      "x64-store-before-bail",
      xaBeLeafStPrefixOk([[0n, ".L0"], [3n, 7n, 0n, 6n], [7n, ".Lb"]], "x86-64"),
      null
    ],
    [
      "x64-fp-before-bail",
      xaBeLeafStPrefixOk([[0n, ".L0"], [86n, 0n, 1n], [7n, ".Lb"]], "x86-64"),
      null
    ],
    [
      "x64-div-before-bail",
      xaBeLeafStPrefixOk([[0n, ".L0"], [163n, 2n, 2n], [65n, 11n], [7n, ".Lb"]], "x86-64"),
      null
    ],
    [
      "x64-popcnt-before-bail",
      xaBeLeafStPrefixOk([[0n, ".L0"], [69n, 0n, 1n], [7n, ".Lb"]], "x86-64"),
      null
    ],
    [
      "x64-join-one-touched-path",
      xaBeLeafStPrefixOk([[0n, ".L0"], [28n, 7n, 7n], [5n, "e", ".L2"], [2n, 0n, 7n, 0n], [0n, ".L2"], [7n, ".Lb"]], "x86-64"),
      null
    ],
    [
      "x64-loop-back-touched",
      xaBeLeafStPrefixOk([[0n, ".L0"], [28n, 7n, 7n], [5n, "e", ".Lb"], [3n, 7n, 0n, 6n], [7n, ".L0"]], "x86-64"),
      null
    ],
    [
      "x64-spill-move-is-pre",
      xaBeLeafStPrefixOk([[0n, ".L0"], [3n, 5n, -16n, 7n], [2n, 7n, 5n, -16n], [7n, ".Lb"]], "x86-64"),
      true
    ],
    [
      "a64-load-before-bail",
      xaBeLeafStPrefixOk([[sym("lbl"), ".L0"], [sym("ldr-x"), 0n, 1n, 0n], [sym("b"), ".Lb"]], "aarch64"),
      null
    ],
    [
      "a64-fadd-before-bail",
      xaBeLeafStPrefixOk([[sym("lbl"), ".L0"], [sym("fadd-d"), 0n, 0n, 1n], [sym("cbz"), 0n, ".Lb"], [sym("ret")]], "aarch64"),
      null
    ],
    [
      "a64-alu-then-bail",
      xaBeLeafStPrefixOk([
        [sym("lbl"), ".L0"],
        [sym("adds-r"), 0n, 0n, 1n],
        [sym("bcond"), "vs", ".Lb"],
        [sym("ldr-x"), 0n, 1n, 0n],
        [sym("ret")]
      ], "aarch64"),
      true
    ]
  ];
}

/**
 * Synthetic MIR divisions carry the identity tag the selector attaches in a clone context: `(xa-div name aloc bloc)`
 * with the AIR division's SSA name and its dividend / divisor locations. The default fixture names AIR division "q",
 * its dividend in rax (x86-64) / x0 (AArch64) and its divisor in rsi / x1, under one W2 record; rsi, rdi / x0, x1 are
 * the tagged entry registers (zin).
 */
export function xaBeLeafStSdivBody(extra: unknown): unknown {
  return xaAppendFast(
    [
      [0n, ".L0"],
      [28n, 6n, 6n],
      [5n, "e", ".Lb"],
      [1n, 11n, 6n],
      [1n, 0n, 7n],
      [10n, 11n, -1n],
      [5n, "ne", ".Lok"],
      [4n, 2n, -9223372036854775808n],
      [22n, 0n, 2n],
      [5n, "ne", ".Lok"],
      [4n, 0n, -9223372036854775808n],
      [7n, ".Ldn"]
    ],
    xaAppendFast(
      extra,
      [
        [0n, ".Lok"],
        [52n],
        [66n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 7n), cons(sym("gpr"), 6n)]],
        [0n, ".Ldn"],
        [21n]
      ]
    )
  );
}

export function xaBeLeafStX64Div(body: unknown): unknown {
  return xaBeX64LeafDivOkP(body, [["q", sym("w2")]], [6n, 7n]);
}

export function xaBeLeafStA64Div(body: unknown): unknown {
  return xaBeA64LeafDivOkP(body, [["q", sym("w2")]], [0n, 1n]);
}

export function xaBeLeafStX64W1(body: unknown, u: unknown): unknown {
  return xaBeX64LeafDivOkP(body, [cons("q", cons(sym("w1"), u))], [6n, 7n]);
}

export function xaBeLeafStA64W1(body: unknown, u: unknown): unknown {
  return xaBeA64LeafDivOkP(body, [cons("q", cons(sym("w1"), u))], [0n, 1n]);
}

/**
 * Neon R1 HIGH-1 / Sol R1 B1 live probes: a `sar 3` / `asr #3` link is stepped only under the division's own `Z` witness,
 * a W1 chain is evaluated to its exact 64-bit word, and an exact W1 identity pins the materialized word.
 */
export function xaBeLeafStDivR2Cases(): unknown {
  const nx = [
    [0n, ".Lleaf_t"],
    [28n, 1n, 1n],
    [5n, "e", ".Lleaf_bail_t"],
    [36n, 1n, 3n],
    [163n, 2n, 2n],
    [65n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
    [21n]
  ];
  const na = [
    [sym("lbl"), ".Lleaf_a64_t"],
    [sym("cbz"), 1n, ".Lleaf_bail_t"],
    [sym("sbfm"), 1n, 1n, 3n, 63n],
    [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
    [sym("ret")]
  ];
  return [
    ["r2-x64-sar3-without-z-witness-rejected", xaBeX64LeafDivOkP(nx, [["q", sym("w2")]], [1n]), null],
    [
      "r2-x64-sar3-with-z-witness-accepted",
      xaBeX64LeafDivOkP(nx, [cons("q", cons(sym("w2"), true))], [1n]),
      true
    ],
    [
      "r2-x64-copy-sar3-without-z-rejected",
      xaBeX64LeafDivOkP(
        [
          [0n, ".L0"],
          [28n, 1n, 1n],
          [5n, "e", ".Lb"],
          [1n, 3n, 1n],
          [36n, 3n, 3n],
          [163n, 2n, 2n],
          [65n, 3n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 3n)]],
          [21n]
        ],
        [["q", sym("w2")]],
        [1n]
      ),
      null
    ],
    ["r2-x64-sar3-no-witnesses-rejected", xaBeX64LeafDivOkP(nx, null, [1n]), null],
    [
      "r2-x64-w1-identity-mismatch-rejected",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [21n]
      ], 9n),
      null
    ],
    [
      "r2-x64-w1-identity-exact-accepted",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [21n]
      ], 7n),
      true
    ],
    ["r2-a64-asr3-without-z-witness-rejected", xaBeA64LeafDivOkP(na, [["q", sym("w2")]], [1n]), null],
    [
      "r2-a64-asr3-with-z-witness-accepted",
      xaBeA64LeafDivOkP(na, [cons("q", cons(sym("w2"), true))], [1n]),
      true
    ],
    [
      "r2-a64-copy-asr3-without-z-rejected",
      xaBeA64LeafDivOkP(
        [
          [sym("lbl"), ".L0"],
          [sym("cbz"), 1n, ".Lb"],
          [sym("sbfm"), 2n, 1n, 3n, 63n],
          [sym("udiv"), 0n, 0n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 2n)]],
          [sym("ret")]
        ],
        [["q", sym("w2")]],
        [1n]
      ),
      null
    ],
    [
      "r2-a64-movz1-movk0-zero-word-rejected",
      xaBeLeafStA64W1([
        [sym("lbl"), ".L0"],
        [sym("movz"), 2n, 1n, 0n],
        [sym("movk"), 2n, 0n, 0n],
        [sym("udiv"), 0n, 0n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 1n)]],
        [sym("ret")]
      ], 1n),
      null
    ],
    [
      "r2-a64-movz1-movk0-zero-word-rejected-w2",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("movz"), 2n, 1n, 0n],
        [sym("movk"), 2n, 0n, 0n],
        [sym("udiv"), 0n, 0n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 0n)]],
        [sym("ret")]
      ]),
      null
    ],
    [
      "r2-a64-movn-movk-chain-zero-rejected",
      xaBeLeafStA64W1([
        [sym("lbl"), ".L0"],
        [sym("movn"), 2n, 0n, 0n],
        [sym("movk"), 2n, 0n, 0n],
        [sym("movk"), 2n, 0n, 1n],
        [sym("movk"), 2n, 0n, 2n],
        [sym("movk"), 2n, 0n, 3n],
        [sym("udiv"), 0n, 0n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 0n)]],
        [sym("ret")]
      ], 1n),
      null
    ],
    [
      "r2-a64-movz-movk-chain-exact-word",
      xaBeLeafStA64W1([
        [sym("lbl"), ".L0"],
        [sym("movz"), 2n, 26505n, 0n],
        [sym("movk"), 2n, 9029n, 1n],
        [sym("movk"), 2n, 1n, 2n],
        [sym("udiv"), 0n, 0n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 4886718345n)]],
        [sym("ret")]
      ], 4886718345n),
      true
    ],
    [
      "r2-a64-movk-chain-identity-mismatch",
      xaBeLeafStA64W1([
        [sym("lbl"), ".L0"],
        [sym("movz"), 2n, 26505n, 0n],
        [sym("movk"), 2n, 9029n, 1n],
        [sym("udiv"), 0n, 0n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 591751049n)]],
        [sym("ret")]
      ], 4886718345n),
      null
    ],
    [
      "r2-a64-movn-word",
      xaBeA64LeafImmWord(xaAirListToVec([[sym("movn"), 2n, 4660n, 0n]]), 0n, 2n, null),
      18446744073709546955n
    ],
    ["r2-a64-bitmask-decode", xaBeA64LeafBmWord(0n, 0n, 39n), 71777214294589695n],
    [
      "r2-a64-orr-bitmask-exact",
      xaBeLeafStA64W1([
        [sym("lbl"), ".L0"],
        [sym("orr-bm0"), 2n, 31n, 0n, 39n],
        [
          sym("udiv"),
          0n,
          0n,
          2n,
          [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 71777214294589695n)]
        ],
        [sym("ret")]
      ], 71777214294589695n),
      true
    ]
  ];
}

/**
 * Sol R2-H1: every MIR division is matched by its identity tag to its OWN AIR witness record (never a body-wide
 * authorization), `'none` and untagged / unknown / repeated identities fail, W1 is never satisfied by a zero test, the
 * `sar 3` / `asr #3` link needs a MIR low3-zero proof of its input from the tagged entry registers, and the dividend and
 * divisor registers are bound to the AIR operand locations of the tag. Each probe runs on both ISAs.
 */
export function xaBeLeafStDivR3Cases(): unknown {
  const x2 = [
    [0n, ".L0"],
    [4n, 11n, 11n],
    [163n, 2n, 2n],
    [65n, 11n, [sym("xa-div"), "q1", cons(sym("gpr"), 0n), cons(sym("imm"), 11n)]],
    [4n, 11n, 13n],
    [163n, 2n, 2n],
    [65n, 11n, [sym("xa-div"), "q2", cons(sym("gpr"), 0n), cons(sym("imm"), 13n)]],
    [21n]
  ];
  const a2 = [
    [sym("lbl"), ".L0"],
    [sym("movz"), 2n, 11n, 0n],
    [sym("udiv"), 0n, 0n, 2n, [sym("xa-div"), "q1", cons(sym("gpr"), 0n), cons(sym("imm"), 11n)]],
    [sym("movz"), 3n, 13n, 0n],
    [sym("udiv"), 0n, 0n, 3n, [sym("xa-div"), "q2", cons(sym("gpr"), 0n), cons(sym("imm"), 13n)]],
    [sym("ret")]
  ];
  const xz = [
    [0n, ".L0"],
    [28n, 6n, 6n],
    [5n, "e", ".Lb"],
    [1n, 1n, 6n],
    [36n, 1n, 3n],
    [1n, 11n, 1n],
    [163n, 2n, 2n],
    [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
    [21n]
  ];
  const az = [
    [sym("lbl"), ".L0"],
    [sym("cbz"), 1n, ".Lb"],
    [sym("sbfm"), 2n, 1n, 3n, 63n],
    [sym("udiv"), 0n, 0n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 2n)]],
    [sym("ret")]
  ];
  return [
    [
      "r3-x64-multi-w1-mismatch-rejected",
      xaBeX64LeafDivOkP(x2, [cons("q1", cons(sym("w1"), 3n)), cons("q2", cons(sym("w1"), 5n))], null),
      null
    ],
    [
      "r3-x64-multi-w1-exact-accepted",
      xaBeX64LeafDivOkP(x2, [cons("q1", cons(sym("w1"), 11n)), cons("q2", cons(sym("w1"), 13n))], null),
      true
    ],
    [
      "r3-x64-multi-w1-swapped-identity-rejected",
      xaBeX64LeafDivOkP(x2, [cons("q1", cons(sym("w1"), 13n)), cons("q2", cons(sym("w1"), 11n))], null),
      null
    ],
    [
      "r3-a64-multi-w1-mismatch-rejected",
      xaBeA64LeafDivOkP(a2, [cons("q1", cons(sym("w1"), 3n)), cons("q2", cons(sym("w1"), 5n))], null),
      null
    ],
    [
      "r3-a64-multi-w1-exact-accepted",
      xaBeA64LeafDivOkP(a2, [cons("q1", cons(sym("w1"), 11n)), cons("q2", cons(sym("w1"), 13n))], null),
      true
    ],
    [
      "r3-a64-multi-w1-swapped-identity-rejected",
      xaBeA64LeafDivOkP(a2, [cons("q1", cons(sym("w1"), 13n)), cons("q2", cons(sym("w1"), 11n))], null),
      null
    ],
    [
      "r3-x64-none-witness-rejected",
      xaBeX64LeafDivOkP(
        [
          [0n, ".L0"],
          [4n, 11n, 7n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
          [21n]
        ],
        [["q", sym("none")]],
        null
      ),
      null
    ],
    [
      "r3-x64-none-witness-zero-test-rejected",
      xaBeX64LeafDivOkP(
        [
          [0n, ".L0"],
          [28n, 6n, 6n],
          [5n, "e", ".Lb"],
          [1n, 11n, 6n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 6n)]],
          [21n]
        ],
        [["q", sym("none")]],
        [6n]
      ),
      null
    ],
    [
      "r3-a64-none-witness-rejected",
      xaBeA64LeafDivOkP(
        [
          [sym("lbl"), ".L0"],
          [sym("movz"), 1n, 7n, 0n],
          [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
          [sym("ret")]
        ],
        [["q", sym("none")]],
        null
      ),
      null
    ],
    [
      "r3-a64-none-witness-zero-test-rejected",
      xaBeA64LeafDivOkP(
        [
          [sym("lbl"), ".L0"],
          [sym("cbz"), 1n, ".Lb"],
          [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
          [sym("ret")]
        ],
        [["q", sym("none")]],
        [1n]
      ),
      null
    ],
    [
      "r3-x64-w1-bypass-by-je-zero-test-rejected",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 6n)]],
        [21n]
      ], 7n),
      null
    ],
    [
      "r3-x64-w1-bypass-by-jne-zero-test-rejected",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [5n, "ne", ".L1"],
        [7n, ".Lb"],
        [0n, ".L1"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 6n)]],
        [21n]
      ], 7n),
      null
    ],
    [
      "r3-a64-w1-bypass-by-cbz-rejected",
      xaBeLeafStA64W1([
        [sym("lbl"), ".L0"],
        [sym("cbz"), 1n, ".Lb"],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [sym("ret")]
      ], 7n),
      null
    ],
    [
      "r3-a64-w1-bypass-by-cbnz-rejected",
      xaBeLeafStA64W1([
        [sym("lbl"), ".L0"],
        [sym("cbnz"), 1n, ".L1"],
        [sym("b"), ".Lb"],
        [sym("lbl"), ".L1"],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [sym("ret")]
      ], 7n),
      null
    ],
    [
      "r3-x64-w2z-tagged-source-accepted",
      xaBeX64LeafDivOkP(xz, [cons("q", cons(sym("w2"), true))], [6n]),
      true
    ],
    [
      "r3-x64-w2z-unconstrained-source-rejected",
      xaBeX64LeafDivOkP(xz, [cons("q", cons(sym("w2"), true))], [7n]),
      null
    ],
    [
      "r3-x64-w2z-test-on-other-register-rejected",
      xaBeX64LeafDivOkP(
        [
          [0n, ".L0"],
          [28n, 7n, 7n],
          [5n, "e", ".Lb"],
          [1n, 1n, 6n],
          [36n, 1n, 3n],
          [1n, 11n, 1n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
          [21n]
        ],
        [cons("q", cons(sym("w2"), true))],
        [6n, 7n]
      ),
      null
    ],
    [
      "r3-x64-w2z-source-clobbered-rejected",
      xaBeX64LeafDivOkP(
        [
          [0n, ".L0"],
          [11n, 6n, 1n],
          [28n, 6n, 6n],
          [5n, "e", ".Lb"],
          [1n, 1n, 6n],
          [36n, 1n, 3n],
          [1n, 11n, 1n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
          [21n]
        ],
        [cons("q", cons(sym("w2"), true))],
        [6n]
      ),
      null
    ],
    [
      "r3-x64-w2z-other-division-witness-rejected",
      xaBeX64LeafDivOkP(xz, [["q", sym("w2")], cons("p", cons(sym("w2"), true))], [6n]),
      null
    ],
    [
      "r3-a64-w2z-tagged-source-accepted",
      xaBeA64LeafDivOkP(az, [cons("q", cons(sym("w2"), true))], [1n]),
      true
    ],
    [
      "r3-a64-w2z-unconstrained-source-rejected",
      xaBeA64LeafDivOkP(az, [cons("q", cons(sym("w2"), true))], [0n]),
      null
    ],
    [
      "r3-a64-w2z-test-on-other-register-rejected",
      xaBeA64LeafDivOkP(
        [
          [sym("lbl"), ".L0"],
          [sym("cbz"), 0n, ".Lb"],
          [sym("sbfm"), 2n, 1n, 3n, 63n],
          [sym("udiv"), 3n, 0n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 2n)]],
          [sym("ret")]
        ],
        [cons("q", cons(sym("w2"), true))],
        [0n, 1n]
      ),
      null
    ],
    [
      "r3-a64-w2z-source-clobbered-rejected",
      xaBeA64LeafDivOkP(
        [
          [sym("lbl"), ".L0"],
          [sym("add-i"), 1n, 1n, 1n],
          [sym("cbz"), 1n, ".Lb"],
          [sym("sbfm"), 2n, 1n, 3n, 63n],
          [sym("udiv"), 0n, 0n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 2n)]],
          [sym("ret")]
        ],
        [cons("q", cons(sym("w2"), true))],
        [1n]
      ),
      null
    ],
    [
      "r3-a64-w2z-other-division-witness-rejected",
      xaBeA64LeafDivOkP(az, [["q", sym("w2")], cons("p", cons(sym("w2"), true))], [1n]),
      null
    ],
    [
      "r3-x64-untagged-division-rejected",
      xaBeLeafStX64W1([[0n, ".L0"], [4n, 11n, 7n], [163n, 2n, 2n], [65n, 11n], [21n]], 7n),
      null
    ],
    [
      "r3-x64-repeated-identity-rejected",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [4n, 11n, 7n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [21n]
      ], 7n),
      null
    ],
    [
      "r3-a64-untagged-division-rejected",
      xaBeLeafStA64W1([[sym("lbl"), ".L0"], [sym("movz"), 1n, 7n, 0n], [sym("udiv"), 0n, 0n, 1n], [sym("ret")]], 7n),
      null
    ],
    [
      "r3-a64-repeated-identity-rejected",
      xaBeLeafStA64W1([
        [sym("lbl"), ".L0"],
        [sym("movz"), 1n, 7n, 0n],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [sym("ret")]
      ], 7n),
      null
    ],
    [
      "r3-x64-two-divs-own-witnesses-accepted",
      xaBeX64LeafDivOkP(
        [
          [0n, ".L0"],
          [28n, 6n, 6n],
          [5n, "e", ".Lb"],
          [1n, 1n, 6n],
          [36n, 1n, 3n],
          [1n, 11n, 1n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "a", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
          [4n, 11n, 7n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "b", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
          [21n]
        ],
        [cons("a", cons(sym("w2"), true)), cons("b", cons(sym("w1"), 7n))],
        [6n]
      ),
      true
    ],
    [
      "r3-x64-two-divs-crossed-witnesses-rejected",
      xaBeX64LeafDivOkP(
        [
          [0n, ".L0"],
          [28n, 6n, 6n],
          [5n, "e", ".Lb"],
          [1n, 1n, 6n],
          [36n, 1n, 3n],
          [1n, 11n, 1n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "a", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
          [4n, 11n, 7n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "b", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
          [21n]
        ],
        [cons("a", cons(sym("w1"), 7n)), cons("b", cons(sym("w2"), true))],
        [6n]
      ),
      null
    ],
    [
      "r3-x64-unsigned-dividend-bound",
      xaBeLeafStX64Div([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [1n, 0n, 7n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 7n), cons(sym("gpr"), 6n)]],
        [21n]
      ]),
      true
    ],
    [
      "r3-x64-unsigned-rax-not-the-air-dividend-rejected",
      xaBeLeafStX64Div([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [1n, 0n, 1n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 7n), cons(sym("gpr"), 6n)]],
        [21n]
      ]),
      null
    ],
    [
      "r3-x64-dividend-location-rewritten-rejected",
      xaBeLeafStX64Div([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [1n, 0n, 7n],
        [4n, 7n, 5n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 7n), cons(sym("gpr"), 6n)]],
        [21n]
      ]),
      null
    ],
    [
      "r3-x64-dividend-in-rdx-read-before-clobber",
      xaBeLeafStX64Div([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [1n, 0n, 2n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 2n), cons(sym("gpr"), 6n)]],
        [21n]
      ]),
      true
    ],
    [
      "r3-x64-divisor-not-the-air-divisor-rejected",
      xaBeLeafStX64Div([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 8n)]],
        [21n]
      ]),
      null
    ],
    ["r3-x64-signed-guard-bound-to-air-operands", xaBeLeafStX64Div(xaBeLeafStSdivBody(null)), true],
    [
      "r3-x64-signed-guard-other-air-dividend-rejected",
      xaBeX64LeafDivOkP(
        xaBeLeafStSubstTag(xaBeLeafStSdivBody(null), [sym("xa-div"), "q", cons(sym("gpr"), 1n), cons(sym("gpr"), 6n)]),
        [["q", sym("w2")]],
        [6n, 7n]
      ),
      null
    ],
    [
      "r3-x64-const-dividend-bound",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [4n, 0n, 5n],
        [52n],
        [66n, 11n, [sym("xa-div"), "q", cons(sym("imm"), 5n), cons(sym("imm"), 7n)]],
        [21n]
      ], 7n),
      true
    ],
    [
      "r3-x64-const-dividend-mismatch-rejected",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [4n, 0n, 5n],
        [52n],
        [66n, 11n, [sym("xa-div"), "q", cons(sym("imm"), 6n), cons(sym("imm"), 7n)]],
        [21n]
      ], 7n),
      null
    ],
    [
      "r3-a64-dividend-not-the-air-dividend-rejected",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("cbz"), 1n, ".Lb"],
        [sym("udiv"), 0n, 2n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [sym("ret")]
      ]),
      null
    ],
    [
      "r3-a64-dividend-copy-bound",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("cbz"), 1n, ".Lb"],
        [sym("mov-rr"), 2n, 0n],
        [sym("udiv"), 3n, 2n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [sym("ret")]
      ]),
      true
    ],
    [
      "r3-a64-dividend-location-rewritten-rejected",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("cbz"), 1n, ".Lb"],
        [sym("mov-rr"), 2n, 0n],
        [sym("movz"), 0n, 5n, 0n],
        [sym("udiv"), 3n, 2n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [sym("ret")]
      ]),
      null
    ],
    [
      "r3-a64-divisor-not-the-air-divisor-rejected",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("cbz"), 1n, ".Lb"],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 4n)]],
        [sym("ret")]
      ]),
      null
    ],
    [
      "r3-x64-divisor-location-copied-from-chain-bound",
      xaBeLeafStX64Div([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [5n, "e", ".Lb"],
        [1n, 1n, 6n],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [21n]
      ]),
      true
    ],
    [
      "r3-a64-divisor-location-copied-from-chain-bound",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("cbz"), 1n, ".Lb"],
        [sym("mov-rr"), 2n, 1n],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 2n)]],
        [sym("ret")]
      ]),
      true
    ],
    [
      "r3-a64-divisor-location-copied-then-rewritten-rejected",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("cbz"), 1n, ".Lb"],
        [sym("mov-rr"), 2n, 1n],
        [sym("movz"), 2n, 5n, 0n],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 2n)]],
        [sym("ret")]
      ]),
      null
    ],
    [
      "r3-a64-copy-prop-keeps-identity",
      xaBeLeafKeepDivTag(
        [sym("sdiv"), 0n, 2n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 2n), cons(sym("gpr"), 1n)]],
        [sym("sdiv"), 0n, 3n, 1n]
      ),
      [sym("sdiv"), 0n, 3n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 2n), cons(sym("gpr"), 1n)]]
    ],
    [
      "r3-strip-div-tags",
      xaBeLeafStripDivTags(
        [
          [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
          [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
          [1n, 0n, 7n]
        ],
        null
      ),
      [[65n, 11n], [sym("udiv"), 0n, 0n, 1n], [1n, 0n, 7n]]
    ],
    [
      "r4-x64-sol-r3-h1-unrelated-rdx-min-before-xor-rejected-by-driver",
      xaBeLeafStX64Drv(xaBeLeafStR4Udiv([[4n, 2n, -9223372036854775808n]]), [["q", sym("w2")]]),
      0n
    ],
    [
      "r4-x64-sol-r3-h1-unrelated-rdx-123-before-xor-rejected-by-driver",
      xaBeLeafStX64Drv(xaBeLeafStR4Udiv([[4n, 2n, 123n]]), [["q", sym("w2")]]),
      0n
    ],
    [
      "r4-x64-unsigned-dividend-in-rdx-read-before-xor-accepted-by-driver",
      xaBeLeafStX64Drv(xaBeLeafStR4Udiv(null), [["q", sym("w2")]]),
      2n
    ],
    [
      "r4-x64-unsigned-dividend-read-after-own-xor-rejected",
      xaBeLeafStX64Drv([
        [0n, "f"],
        [28n, 6n, 6n],
        [5n, "e", ".Lleaf_bail_t"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [1n, 0n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 2n), cons(sym("gpr"), 6n)]],
        [21n]
      ], [["q", sym("w2")]]),
      0n
    ],
    [
      "r4-x64-unsigned-divisor-in-rdx-read-after-own-xor-rejected",
      xaBeLeafStX64Drv([
        [0n, "f"],
        [28n, 2n, 2n],
        [5n, "e", ".Lleaf_bail_t"],
        [1n, 0n, 7n],
        [163n, 2n, 2n],
        [1n, 11n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 7n), cons(sym("gpr"), 2n)]],
        [21n]
      ], [["q", sym("w2")]]),
      0n
    ],
    [
      "r4-x64-unsigned-branch-inside-xor-shadow-rejected",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [163n, 2n, 2n],
        [28n, 11n, 11n],
        [5n, "e", ".Lb"],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [21n]
      ], 7n),
      null
    ],
    [
      "r4-x64-signed-guard-dividend-in-rdx-accepted-by-driver",
      xaBeLeafStX64Drv(xaBeLeafStR4Sdiv(null, null), [["q", sym("w2")]]),
      2n
    ],
    [
      "r4-x64-signed-guard-dividend-in-rdx-accepted",
      xaBeLeafStX64Div(xaBeLeafStR4Sdiv(null, null)),
      true
    ],
    [
      "r4-x64-signed-dividend-read-after-guard-min-rejected",
      xaBeLeafStX64Drv(xaBeLeafStR4Sdiv(null, [[1n, 0n, 2n]]), [["q", sym("w2")]]),
      0n
    ],
    [
      "r4-x64-signed-unrelated-rdx-min-before-guard-rejected",
      xaBeLeafStX64Drv(xaBeLeafStR4Sdiv([[4n, 2n, -9223372036854775808n]], null), [["q", sym("w2")]]),
      0n
    ],
    [
      "r5-x64-neon-r4-h1-probe-a-guard-min-first-rejected-by-driver",
      xaBeLeafStX64Drv(xaBeLeafStR5A(null), [["q", sym("w2")]]),
      0n
    ],
    [
      "r5-x64-neon-r4-h1-probe-b-jne-fallthrough-loops-back-rejected-by-driver",
      xaBeLeafStX64Drv([
        [0n, "f"],
        [28n, 2n, 2n],
        [5n, "e", ".Lleaf_bail_t"],
        [0n, ".Ltop"],
        [1n, 0n, 7n],
        [1n, 11n, 2n],
        [10n, 11n, -1n],
        [5n, "ne", ".Lok"],
        [4n, 2n, -9223372036854775808n],
        [22n, 0n, 2n],
        [5n, "ne", ".Lok"],
        [28n, 2n, 2n],
        [5n, "e", ".Lleaf_bail_t"],
        [7n, ".Ltop"],
        [0n, ".Lok"],
        [52n],
        [66n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 7n), cons(sym("gpr"), 2n)]],
        [21n]
      ], [["q", sym("w2")]]),
      0n
    ],
    [
      "r5-x64-rdx-min-kept-by-add-after-guard-rejected-by-driver",
      xaBeLeafStX64Drv(xaBeLeafStR5A([[11n, 2n, 0n]]), [["q", sym("w2")]]),
      0n
    ],
    [
      "r5-x64-rdx-min-kept-by-cmov-after-guard-rejected-by-driver",
      xaBeLeafStX64Drv(xaBeLeafStR5A([[76n, "ne", 2n, 1n]]), [["q", sym("w2")]]),
      0n
    ],
    [
      "r5-x64-signed-guard-divisor-in-rdx-accepted-by-driver",
      xaBeLeafStX64Drv([
        [0n, "f"],
        [28n, 2n, 2n],
        [5n, "e", ".Lleaf_bail_t"],
        [1n, 11n, 2n],
        [1n, 0n, 7n],
        [10n, 11n, -1n],
        [5n, "ne", ".Lok"],
        [4n, 2n, -9223372036854775808n],
        [22n, 0n, 2n],
        [5n, "ne", ".Lok"],
        [4n, 0n, -9223372036854775808n],
        [7n, ".Ldn"],
        [0n, ".Lok"],
        [52n],
        [66n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 7n), cons(sym("gpr"), 2n)]],
        [0n, ".Ldn"],
        [21n]
      ], [["q", sym("w2")]]),
      2n
    ],
    [
      "r5-x64-loop-rdx-redefined-before-read-accepted-by-driver",
      xaBeLeafStX64Drv(xaBeLeafStR5Loop([1n, 2n, 6n]), [["q", sym("w2")]]),
      2n
    ],
    [
      "r5-x64-loop-rdx-kept-by-add-rejected-by-driver",
      xaBeLeafStX64Drv(xaBeLeafStR5Loop([11n, 2n, 0n]), [["q", sym("w2")]]),
      0n
    ],
    [
      "r5-x64-min-shadow-follows-jne-fallthrough-stops-at-cqo",
      (() => {
        const v = xaAirListToVec(xaBeLeafStR5A(null));
        const m = xaBeX64LeafMinReach(v, xaBeLeafMirLabels(v, 0n, 0n, new Map()), 5n, 17n);
        return [
          al_bool(m.has(5n)),
          al_bool(m.has(7n)),
          al_bool(m.has(8n)),
          al_bool(m.has(10n)),
          al_bool(m.has(15n)),
          al_bool(m.has(16n)),
          al_bool(m.has(17n))
        ];
      })(),
      [true, true, true, true, true, null, null]
    ]
  ];
}

/**
 * Neon R4-H1 fixtures (synthetic final MIR for the full checked driver): Neon's probe A, the AIR divisor in rdx, its
 * guard's INT64_MIN compare and `jne ok` first, `mid` on the `jne` fallthrough, then a zero test of rdx and its copy into
 * r11 ahead of the `cmp r11, -1; jne ok` half; and a loop whose overflow path jumps back to a top `redef` of rdx ahead
 * of the same copy.
 */
export function xaBeLeafStR5A(mid: unknown): unknown {
  return xaAppendFast(
    [
      [0n, "f"],
      [1n, 0n, 7n],
      [1n, 11n, 2n],
      [28n, 11n, 11n],
      [5n, "e", ".Lleaf_bail_t"],
      [4n, 2n, -9223372036854775808n],
      [22n, 0n, 2n],
      [5n, "ne", ".Lok"]
    ],
    xaAppendFast(
      mid,
      [
        [28n, 2n, 2n],
        [5n, "e", ".Lleaf_bail_t"],
        [1n, 11n, 2n],
        [10n, 11n, -1n],
        [5n, "ne", ".Lok"],
        [4n, 0n, -9223372036854775808n],
        [7n, ".Ldn"],
        [0n, ".Lok"],
        [52n],
        [66n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 7n), cons(sym("gpr"), 2n)]],
        [0n, ".Ldn"],
        [21n]
      ]
    )
  );
}

export function xaBeLeafStR5Loop(redef: unknown): unknown {
  return [
    [0n, "f"],
    [0n, ".Ltop"],
    redef,
    [28n, 2n, 2n],
    [5n, "e", ".Lleaf_bail_t"],
    [1n, 0n, 7n],
    [1n, 11n, 2n],
    [10n, 11n, -1n],
    [5n, "ne", ".Lok"],
    [4n, 2n, -9223372036854775808n],
    [22n, 0n, 2n],
    [5n, "ne", ".Lok"],
    [4n, 0n, -9223372036854775808n],
    [7n, ".Ltop"],
    [0n, ".Lok"],
    [52n],
    [66n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 7n), cons(sym("gpr"), 2n)]],
    [21n]
  ];
}

/**
 * Sol R3-H1 fixtures (synthetic final MIR for the full checked driver; entry label "f", c-sym "t"): the AIR dividend in
 * rdx and the divisor in rsi, zero-tested, copied into r11 and rax, then `pre` before the division's own `xor edx, edx`
 * and the unsigned `div r11`; resp. the selector's signed INT64_MIN / -1 guard with `pre` before it and `mid` right after
 * its `mov rdx, INT64_MIN`.
 */
export function xaBeLeafStR4Udiv(pre: unknown): unknown {
  return xaAppendFast(
    [[0n, "f"], [28n, 6n, 6n], [5n, "e", ".Lleaf_bail_t"], [1n, 11n, 6n], [1n, 0n, 2n]],
    xaAppendFast(
      pre,
      [
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 2n), cons(sym("gpr"), 6n)]],
        [21n]
      ]
    )
  );
}

export function xaBeLeafStR4Sdiv(pre: unknown, mid: unknown): unknown {
  return xaAppendFast(
    [[0n, "f"], [28n, 6n, 6n], [5n, "e", ".Lleaf_bail_t"], [1n, 11n, 6n], [1n, 0n, 2n]],
    xaAppendFast(
      pre,
      xaAppendFast(
        [[10n, 11n, -1n], [5n, "ne", ".Lok"], [4n, 2n, -9223372036854775808n]],
        xaAppendFast(
          mid,
          [
            [22n, 0n, 2n],
            [5n, "ne", ".Lok"],
            [4n, 0n, -9223372036854775808n],
            [7n, ".Ldn"],
            [0n, ".Lok"],
            [52n],
            [66n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 2n), cons(sym("gpr"), 6n)]],
            [0n, ".Ldn"],
            [21n]
          ]
        )
      )
    )
  );
}

/**
 * Tier of the full checked x86-64 clone driver on synthetic final MIR ir (register-only volatile SysV target, tagged
 * entry registers rsi and rdi) under the per-division witness table wits: 1 or 2 when accepted with every division tag
 * stripped, 0 when declined, -1 when a tag survives.
 */
export function xaBeLeafStX64Drv(ir: unknown, wits: unknown): unknown {
  const r = xaBeX64LeafUCloneChecked(ir, "f", "t", [6n, 7n], null, null, null, null, wits);
  if ((r === null)) {
    return 0n;
  } else if (al_truthy(xaBeLeafStTaggedP(al_vec_ref(r, 0n)))) {
    return -1n;
  } else {
    return al_vec_ref(r, 1n);
  }
}

export function xaBeLeafStTaggedP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((pairp(head(xs)) && al_truthy(xaBeLeafDivTagP(xaBeLeafLast(head(xs)))))) {
    return true;
  } else {
    return xaBeLeafStTaggedP(tail(xs));
  }
}

/** Body xs with every division identity tag (and every `tq` placeholder) replaced by tag. */
export function xaBeLeafStSubstTag(xs: unknown, tag: unknown): unknown {
  return xaBeLeafStSubstTagAcc(xs, tag, null);
}

export function xaBeLeafStSubstTagAcc(xs: unknown, tag: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(head(xs)) &&
    al_truthy((() => {
      const z = xaBeLeafLast(head(xs));
      return (al_eq(z, sym("tq")) ? true : xaBeLeafDivTagP(z));
    })()))) {
    return xaBeLeafStSubstTagAcc(tail(xs), tag, cons(xaAppendFast(xaBeLeafButlast(head(xs)), [tag]), acc));
  } else {
    return xaBeLeafStSubstTagAcc(tail(xs), tag, cons(head(xs), acc));
  }
}

export function xaBeLeafStDivCases(): unknown {
  const tq = [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 6n)];
  return [
    [
      "x64-w2-unsigned-ok",
      xaBeLeafStX64Div([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 6n)]],
        [21n]
      ]),
      true
    ],
    [
      "x64-w2-zf-producer-sar",
      xaBeLeafStX64Div([
        [0n, ".L0"],
        [36n, 6n, 3n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 6n)]],
        [21n]
      ]),
      true
    ],
    [
      "x64-w2-sar-link-ok",
      xaBeX64LeafDivOkP(
        [
          [0n, ".L0"],
          [28n, 6n, 6n],
          [5n, "e", ".Lb"],
          [1n, 1n, 6n],
          [36n, 1n, 3n],
          [1n, 11n, 1n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
          [21n]
        ],
        [cons("q", cons(sym("w2"), true))],
        [6n]
      ),
      true
    ],
    [
      "x64-divisor-rewritten",
      xaBeLeafStX64Div(xaBeLeafStSubstTag([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [5n, "e", ".Lb"],
        [11n, 6n, 1n],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, sym("tq")],
        [21n]
      ], tq)),
      null
    ],
    [
      "x64-flag-clobber-add",
      xaBeLeafStX64Div(xaBeLeafStSubstTag([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [23n, 8n, 9n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, sym("tq")],
        [21n]
      ], tq)),
      null
    ],
    [
      "x64-flag-clobber-shl-cl",
      xaBeLeafStX64Div(xaBeLeafStSubstTag([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [57n, 8n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, sym("tq")],
        [21n]
      ], tq)),
      null
    ],
    [
      "x64-flag-clobber-unknown",
      xaBeLeafStX64Div(xaBeLeafStSubstTag([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [999n, 8n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, sym("tq")],
        [21n]
      ], tq)),
      null
    ],
    [
      "x64-label-between-test-and-je",
      xaBeLeafStX64Div(xaBeLeafStSubstTag([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [0n, ".Lm"],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, sym("tq")],
        [21n],
        [0n, ".Lz"],
        [10n, 6n, 1n],
        [7n, ".Lm"]
      ], tq)),
      null
    ],
    [
      "x64-zf-producer-imul",
      xaBeLeafStX64Div(xaBeLeafStSubstTag([
        [0n, ".L0"],
        [37n, 6n, 6n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, sym("tq")],
        [21n]
      ], tq)),
      null
    ],
    [
      "x64-zf-producer-shift-0",
      xaBeLeafStX64Div(xaBeLeafStSubstTag([
        [0n, ".L0"],
        [34n, 6n, 64n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, sym("tq")],
        [21n]
      ], tq)),
      null
    ],
    [
      "x64-test-other-reg",
      xaBeLeafStX64Div(xaBeLeafStSubstTag([
        [0n, ".L0"],
        [28n, 7n, 7n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, sym("tq")],
        [21n]
      ], tq)),
      null
    ],
    [
      "x64-jne-polarity",
      xaBeLeafStX64Div(xaBeLeafStSubstTag([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [5n, "ne", ".Lb"],
        [1n, 11n, 6n],
        [163n, 2n, 2n],
        [65n, 11n, sym("tq")],
        [21n]
      ], tq)),
      null
    ],
    [
      "x64-w1-nonzero",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [21n]
      ], 7n),
      true
    ],
    [
      "x64-w1-zero",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 0n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 0n)]],
        [21n]
      ], 0n),
      null
    ],
    [
      "x64-w1-2^64-normalizes-to-0",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 18446744073709551616n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 0n)]],
        [21n]
      ], 7n),
      null
    ],
    [
      "x64-w2-constant-divisor-rejected",
      xaBeLeafStX64Div([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [163n, 2n, 2n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [21n]
      ]),
      null
    ],
    [
      "x64-unsigned-no-rdx-zero",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [21n]
      ], 7n),
      null
    ],
    [
      "x64-unsigned-rdx-rewritten",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [163n, 2n, 2n],
        [4n, 2n, 5n],
        [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [21n]
      ], 7n),
      null
    ],
    [
      "x64-div-r32-rejected",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [163n, 2n, 2n],
        [238n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [21n]
      ], 7n),
      null
    ],
    ["x64-signed-guard-ok", xaBeLeafStX64Div(xaBeLeafStSdivBody(null)), true],
    [
      "x64-signed-write-after-cqo",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [4n, 0n, 5n],
        [52n],
        [4n, 2n, 0n],
        [66n, 11n, [sym("xa-div"), "q", cons(sym("imm"), 5n), cons(sym("imm"), 7n)]],
        [21n]
      ], 7n),
      null
    ],
    [
      "x64-signed-const-dividend",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [4n, 0n, 5n],
        [52n],
        [66n, 11n, [sym("xa-div"), "q", cons(sym("imm"), 5n), cons(sym("imm"), 7n)]],
        [21n]
      ], 7n),
      true
    ],
    [
      "x64-signed-const-int64-min",
      xaBeLeafStX64W1([
        [0n, ".L0"],
        [4n, 11n, 7n],
        [4n, 0n, -9223372036854775808n],
        [52n],
        [66n, 11n, [sym("xa-div"), "q", cons(sym("imm"), 9223372036854775808n), cons(sym("imm"), 7n)]],
        [21n]
      ], 7n),
      null
    ],
    [
      "x64-signed-extra-jump-into-ok",
      xaBeLeafStX64Div(cons(
        [0n, ".Lpre"],
        cons([28n, 6n, 6n], cons([5n, "e", ".Lb"], cons([5n, "s", ".Lok"], tail(xaBeLeafStSdivBody(null)))))
      )),
      null
    ],
    [
      "x64-signed-guard-other-divisor",
      xaBeLeafStX64Div([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [1n, 0n, 7n],
        [10n, 1n, -1n],
        [5n, "ne", ".Lok"],
        [4n, 2n, -9223372036854775808n],
        [22n, 0n, 2n],
        [5n, "ne", ".Lok"],
        [4n, 0n, -9223372036854775808n],
        [7n, ".Ldn"],
        [0n, ".Lok"],
        [52n],
        [66n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 7n), cons(sym("gpr"), 6n)]],
        [0n, ".Ldn"],
        [21n]
      ]),
      null
    ],
    [
      "x64-signed-rmin-rewritten",
      xaBeLeafStX64Div([
        [0n, ".L0"],
        [28n, 6n, 6n],
        [5n, "e", ".Lb"],
        [1n, 11n, 6n],
        [1n, 0n, 7n],
        [10n, 11n, -1n],
        [5n, "ne", ".Lok"],
        [4n, 2n, -9223372036854775808n],
        [11n, 2n, 1n],
        [22n, 0n, 2n],
        [5n, "ne", ".Lok"],
        [4n, 0n, -9223372036854775808n],
        [7n, ".Ldn"],
        [0n, ".Lok"],
        [52n],
        [66n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 7n), cons(sym("gpr"), 6n)]],
        [0n, ".Ldn"],
        [21n]
      ]),
      null
    ],
    [
      "a64-cbz-witness",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("cbz"), 1n, ".Lb"],
        [sym("sdiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [sym("ret")]
      ]),
      true
    ],
    [
      "a64-cmp-beq-witness",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("cmp-i"), 1n, 0n],
        [sym("bcond"), "eq", ".Lb"],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [sym("ret")]
      ]),
      true
    ],
    [
      "a64-cbnz-taken-witness",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("cbnz"), 1n, ".L1"],
        [sym("b"), ".Lb"],
        [sym("lbl"), ".L1"],
        [sym("sdiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [sym("ret")]
      ]),
      true
    ],
    [
      "a64-cbnz-fallthrough",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("cbnz"), 1n, ".Lb"],
        [sym("sdiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [sym("ret")]
      ]),
      null
    ],
    [
      "a64-divisor-rewritten-after-cbz",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("cbz"), 1n, ".Lb"],
        [sym("add-i"), 1n, 1n, 1n],
        [sym("sdiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [sym("ret")]
      ]),
      null
    ],
    [
      "a64-flag-clobber-adds",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("cmp-i"), 1n, 0n],
        [sym("adds-r"), 2n, 2n, 3n],
        [sym("bcond"), "eq", ".Lb"],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [sym("ret")]
      ]),
      null
    ],
    [
      "a64-flag-clobber-tst-bm",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("cmp-i"), 1n, 0n],
        [sym("tst-bm"), 2n, 0n, 7n],
        [sym("bcond"), "eq", ".Lb"],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [sym("ret")]
      ]),
      null
    ],
    [
      "a64-w1-movz",
      xaBeLeafStA64W1([
        [sym("lbl"), ".L0"],
        [sym("movz"), 1n, 7n, 0n],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [sym("ret")]
      ], 7n),
      true
    ],
    [
      "a64-w1-movz-zero",
      xaBeLeafStA64W1([
        [sym("lbl"), ".L0"],
        [sym("movz"), 1n, 0n, 0n],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 0n)]],
        [sym("ret")]
      ], 7n),
      null
    ],
    [
      "a64-w2-constant-divisor-rejected",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("movz"), 1n, 7n, 0n],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("imm"), 7n)]],
        [sym("ret")]
      ]),
      null
    ],
    [
      "a64-no-witness",
      xaBeLeafStA64Div([
        [sym("lbl"), ".L0"],
        [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
        [sym("ret")]
      ]),
      null
    ]
  ];
}

export function xaBeLeafStMiscCases(): unknown {
  const ops = [[sym("push-nonvol"), 2n, 3n], [sym("push-nonvol"), 1n, 5n]];
  const d = xaBeX64LeafMkDesc("sysv", [3n, 12n], null, null, 16n);
  const good = xaBeX64LeafFastBody("k", [[0n, ".Lleaf_k"], [1n, 0n, 7n], [21n]], d, 1n, null);
  const bad = xaAppendFast(
    xaBeLeafStTake(good, 6n),
    [[1n, 0n, 7n], [11n, 4n, 16n], [19n, 3n], [19n, 12n], [19n, 5n], [21n]]
  );
  const ta = xaBeLeafIvTop();
  const za = xaBeLeafIvNorm(0n, 800n, 0n, 800n, true);
  return [
    [
      "seh-leaf-alloc-no-fpreg",
      xaObjX64LeafUnwClose("xa_lf_fast_k", [12n, 4n, 24n], ops, 2n, 6n, 1n),
      cons(6n, cons([sym("alloc"), 6n, 24n], ops))
    ],
    [
      "seh-non-leaf-fpreg",
      head(head(tail(xaObjX64LeafUnwClose("f", [12n, 4n, 24n], ops, 2n, 6n, 1n)))),
      sym("set-fpreg")
    ],
    [
      "seh-leaf-with-push-imm-fpreg",
      head(head(tail(xaObjX64LeafUnwClose("xa_lf_fast_k", [12n, 4n, 24n], cons([sym("alloc"), 3n, 8n], ops), 3n, 7n, 2n)))),
      sym("set-fpreg")
    ],
    [
      "seh-leaf-n0-fpreg",
      head(head(tail(xaObjX64LeafUnwClose("xa_lf_fast_k", [1n, 0n, 7n], ops, 2n, 5n, 1n)))),
      sym("set-fpreg")
    ],
    ["shl-var-count-keeps-z", xaBeLeafIvZ(xaBeLeafIvShift("l.shl", za, [sym("var"), "n"])), true],
    ["shl-var-count-non-z-top", xaBeLeafIvTopP(xaBeLeafIvShift("l.shl", ta, [sym("var"), "n"])), true],
    ["shl-imm-1-keeps-z", xaBeLeafIvZ(xaBeLeafIvShift("l.shl", za, [sym("imm-i"), 1n])), true],
    ["shl-imm-64-no-z", xaBeLeafIvZ(xaBeLeafIvShift("l.shl", za, [sym("imm-i"), 64n])), null],
    ["final-ok-good", xaBeX64LeafFinalOkP(good, d, 1n, "k"), true],
    ["final-ok-wrong-pop-order", xaBeX64LeafFinalOkP(bad, d, 1n, "k"), null],
    [
      "final-ok-instr-after-pop",
      xaBeX64LeafFinalOkP(
        xaAppendFast(xaBeLeafStTake(good, 9n), [[1n, 0n, 7n], [19n, 5n], [21n]]),
        d,
        1n,
        "k"
      ),
      null
    ],
    ["final-ok-tier2-without-stub", xaBeX64LeafFinalOkP(good, d, 2n, "k"), null],
    [
      "md-decode-trunc-28",
      xaBeLeafMdDecode(bytesConcat([bytesU32(1n), bytesU32(1n), xaDwZeros(28n)])),
      null
    ],
    [
      "md-decode-trunc-29",
      xaBeLeafMdDecode(bytesConcat([bytesU32(1n), bytesU32(1n), xaDwZeros(29n)])),
      null
    ],
    [
      "md-decode-trunc-name",
      xaBeLeafMdDecode(bytesConcat([bytesU32(1n), bytesU32(1n), xaDwZeros(28n), bytesByte(50n), bytesByte(0n)])),
      null
    ],
    [
      "md-decode-trunc-epi-hdr",
      xaBeLeafMdDecode(bytesConcat([bytesU32(1n), bytesU32(1n), xaDwZeros(27n), bytesByte(1n), bytesByte(0n), bytesByte(0n)])),
      null
    ],
    [
      "md-decode-trunc-epi-ends",
      xaBeLeafMdDecode(
        bytesConcat(
          [
            bytesU32(1n),
            bytesU32(1n),
            xaDwZeros(27n),
            bytesByte(1n),
            bytesByte(0n),
            bytesByte(0n),
            bytesByte(0n),
            bytesByte(4n),
            bytesByte(0n),
            bytesByte(0n)
          ]
        )
      ),
      null
    ]
  ];
}

/** The first n elements of xs. */
export function xaBeLeafStTake(xs: unknown, n: unknown): unknown {
  return xaBeLeafStTakeAcc(xs, n, null);
}

export function xaBeLeafStTakeAcc(xs: unknown, n: unknown, acc: unknown): unknown {
  if (((xs === null) || (n <= 0n))) {
    return reverse(acc);
  } else {
    return xaBeLeafStTakeAcc(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/**
 * Sol R1 C4: the complete fast body after frame expansion holds at most 2048 MIR instructions (labels excluded), on
 * x86-64 and AArch64 alike: a frameless Tier-1 body of exactly 2048 instructions passes, one of 2049 declines.
 */
export function xaBeLeafStRep(x: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaBeLeafStRep(x, al_wrap((n - 1n)), cons(x, acc));
  }
}

export function xaBeLeafStCapCases(): unknown {
  const dx = xaBeLeafFramelessDesc("x86-64", "sysv");
  const da = xaBeLeafFramelessDesc("aarch64", "aapcs64");
  return [
    [
      "r2-x64-mir-cap-2048-accepted",
      xaBeX64LeafFinalOkP(
        cons([0n, "xa_lf_fast_f"], xaBeLeafStRep([1n, 0n, 0n], 2047n, [[21n]])),
        dx,
        1n,
        "f"
      ),
      true
    ],
    [
      "r2-x64-mir-cap-2049-declines",
      xaBeX64LeafFinalOkP(
        cons([0n, "xa_lf_fast_f"], xaBeLeafStRep([1n, 0n, 0n], 2048n, [[21n]])),
        dx,
        1n,
        "f"
      ),
      null
    ],
    [
      "r2-a64-mir-cap-2048-accepted",
      xaBeA64LeafFinalOkP(
        cons([sym("lbl"), "xa_lf_fast_f"], xaBeLeafStRep([sym("mov-rr"), 0n, 0n], 2047n, [[sym("ret")]])),
        da,
        1n,
        "f"
      ),
      true
    ],
    [
      "r2-a64-mir-cap-2049-declines",
      xaBeA64LeafFinalOkP(
        cons([sym("lbl"), "xa_lf_fast_f"], xaBeLeafStRep([sym("mov-rr"), 0n, 0n], 2048n, [[sym("ret")]])),
        da,
        1n,
        "f"
      ),
      null
    ],
    [
      "r2-mir-cap-labels-excluded",
      xaBeLeafMirCapOkP(cons([0n, "a"], cons([0n, "b"], xaBeLeafStRep([1n, 0n, 0n], 2048n, null))), 0n),
      true
    ]
  ];
}

/** Item 4: x86-64 constant spill store op 142 `(142 5 off imm32)` positive and negative checks. */
export function xaBeLeafStSpill142Cases(): unknown {
  const mo = [true, -32n, 0n];
  const rm = xaBeX64LeafRmask(null, null);
  const ok = [142n, 5n, -16n, 704n];
  const badPos = [142n, 5n, 16n, 704n];
  const badAlign = [142n, 5n, -12n, 704n];
  const badOob = [142n, 5n, -40n, 704n];
  const stkOk = xaBeLeafX64StkAt([ok], 0n, null, -32n, 0n, null, new Map());
  const stkPos = xaBeLeafX64StkAt([badPos], 0n, null, -32n, 0n, null, new Map());
  const stkAlign = xaBeLeafX64StkAt([badAlign], 0n, null, -32n, 0n, null, new Map());
  const stkOob = xaBeLeafX64StkAt([badOob], 0n, null, -32n, 0n, null, new Map());
  return [
    ["spill142-spill-p-ok", xaBeX64LeafSpillP(ok, mo), true],
    ["spill142-mir-regs-ok", xaBeX64LeafMirRegs(ok, new Map(), rm, null, mo), 0n],
    ["spill142-pre-ins-ok", xaBeX64LeafPreInsExP(ok, -32n, 0n), true],
    ["spill142-stk-at-ok", stkOk, 0n],
    ["spill142-remap-spills", xaBeX64LeafRemapSpills([ok], -16n, null), [[142n, 5n, -32n, 704n]]],
    ["spill142-min-neg-rbp", xaBeX64LeafMinNegRbp([ok], 0n), -16n],
    ["spill142-uses-rbp-off", xaBeX64LeafUsesRbpOffP([ok], -16n), true],
    ["spill142-rejects-pos-slot", xaBeX64LeafSpillP(badPos, mo), null],
    ["spill142-rejects-misaligned", xaBeX64LeafSpillP(badAlign, mo), null],
    ["spill142-rejects-oob", xaBeX64LeafSpillP(badOob, mo), null],
    ["spill142-stk-rejects-pos", stkPos, sym("bad")],
    ["spill142-stk-rejects-align", stkAlign, sym("bad")],
    ["spill142-stk-rejects-oob", stkOob, sym("bad")]
  ];
}

/** Part B backend self-test entry: "OK <n>" or raises. */
export function xaBeLeafBackendSelftest(): unknown {
  const n = xaBeLeafStLoop(
    "xa-be-leaf-backend-selftest",
    xaAppendFast(
      xaBeLeafStCtxCases(),
      xaAppendFast(
        xaBeLeafStTierCases(),
        xaAppendFast(
          xaBeLeafStDescCases(),
          xaAppendFast(
            xaBeLeafStMirCases(),
            xaAppendFast(
              xaBeLeafStFlagCases(),
              xaAppendFast(
                xaBeLeafStPrefixCases(),
                xaAppendFast(
                  xaBeLeafStDivCases(),
                  xaAppendFast(
                    xaBeLeafStDivR2Cases(),
                    xaAppendFast(
                      xaBeLeafStDivR3Cases(),
                      xaAppendFast(xaBeLeafStCapCases(), xaAppendFast(xaBeLeafStMiscCases(), xaBeLeafStSpill142Cases()))
                    )
                  )
                )
              )
            )
          )
        )
      )
    ),
    0n
  );
  return ("OK " + al_str(n));
}

