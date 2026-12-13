// [Alien pure view (ts) | 190 fns, 0 structs | 2 effectful]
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
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Keep the scaffolding readiness query until all SIMD128 lowering has moved to this shard. */
export function xaBeWasmVecReadyP(): unknown {
  return null;
}

/** Select the exact fused helper at the AIR precision; subtraction is a distinct operation, not a negation. */
// local
function xaBeWasmFmaHelper(f32p: unknown, subP: unknown): unknown {
  if (al_truthy(subP)) {
    if (al_truthy(f32p)) {
      return "rt_fmsub_soft_f32";
    } else {
      return "rt_fmsub_soft_f64";
    }
  } else if (al_truthy(f32p)) {
    return "rt_fma_soft_f32";
  } else {
    return "rt_fma_soft_f64";
  }
}

/** Lower scalar fused add or c - a*b without an intermediate floating-point operation or width change. */
export function xaBeWasmEmitFma(ins: unknown, subP: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const d = head(xaAirInstDsts(ins));
  const f32p = al_equal(xaBeWasmTyname(xaAirVDstType(d)), "f32");
  const vt = (al_truthy(f32p) ? 125n : 124n);
  const r = xaBeWasmOps(xaAirInstArgs(ins), [vt, vt, vt], fx, mc, acc);
  const a = xaObjWasmCall(xaBeWasmFidx(xaBeWasmFmaHelper(f32p, subP), tail(r)), head(r));
  return cons(xaBeWasmSet(xaAirVDstName(d), vt, fx, a), tail(r));
}

/** Map both FP16 shapes to the same exact bit-conversion ABI. */
// local
function xaBeWasmF16Helper(widenP: unknown): unknown {
  if (al_truthy(widenP)) {
    return "rt_f16_to_f32";
  } else {
    return "rt_f32_to_f16";
  }
}

/** Convert a raw half word or a binary32 value without routing through binary64. */
export function xaBeWasmEmitF16(ins: unknown, widenP: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const d = xaAirVDstName(head(xaAirInstDsts(ins)));
  const r = xaBeWasmOp(head(xaAirInstArgs(ins)), (al_truthy(widenP) ? 126n : 125n), null, fx, mc, acc);
  const a = xaObjWasmCall(xaBeWasmFidx(xaBeWasmF16Helper(widenP), tail(r)), head(r));
  return cons(xaBeWasmSet(d, (al_truthy(widenP) ? 125n : 126n), fx, a), tail(r));
}

/** Push one native-width lane without promoting f32 or altering its bit pattern. */
// local
function xaBeWasmLane(op: unknown, code: unknown, k: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const r = xaBeWasmOp(op, 123n, null, fx, mc, acc);
  return cons(xaObjWasmSimdLane(code, k, head(r)), tail(r));
}

/** Rebuild a fused float vector by applying the exact scalar helper independently to each lane. */
// local
function xaBeWasmVfmaLanes(args: unknown, f32p: unknown, k: unknown, n: unknown, callIdx: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  if ((k >= n)) {
    return cons(acc, mc);
  } else {
    const code = (al_truthy(f32p) ? 31n : 33n);
    const ra = xaBeWasmLane(nth(0n, args), code, k, fx, mc, acc);
    const rb = xaBeWasmLane(nth(1n, args), code, k, fx, tail(ra), head(ra));
    const rc = xaBeWasmLane(nth(2n, args), code, k, fx, tail(rb), head(rb));
    const a = xaObjWasmSimdLane((al_truthy(f32p) ? 32n : 34n), k, xaObjWasmCall(callIdx, head(rc)));
    return xaBeWasmVfmaLanes(args, f32p, al_wrap((k + 1n)), n, callIdx, fx, tail(rc), a);
  }
}

/** Lower integer v.fma lanes as a wrapping product and wrapping sum. */
// local
function xaBeWasmVfmaInt(args: unknown, ety: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const a = nth(0n, args);
  const b = nth(1n, args);
  const r0 = (
    al_equal(ety, "i8")
      ? xaBeWasmEmitVI8mul(a, b, fx, mc, acc)
      : xaBeWasmVpush2(a, b, xaBeWasmVbinCode("v.mul", ety), fx, mc, acc)
  );
  const r1 = xaBeWasmOp(nth(2n, args), 123n, null, fx, tail(r0), head(r0));
  return cons(xaObjWasmSimd(xaBeWasmVbinCode("v.add", ety), head(r1)), tail(r1));
}

/** Select lane-wise exact float fusion or the existing wrapping integer behavior for v.fma. */
export function xaBeWasmEmitVfma(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const d = xaAirVDstName(head(xaAirInstDsts(ins)));
  const vi = xaBeWasmVinfo(xaBeWasmVopTy(head(args), fx));
  const ety = head(vi);
  const r = (
    al_truthy(xaBeWasmVflP(ety))
      ? (() => {
        const f32p = al_equal(ety, "f32");
        const idx = xaBeWasmFidx(xaBeWasmFmaHelper(f32p, null), mc);
        const r0 = xaBeWasmOp(head(args), 123n, null, fx, mc, acc);
        return xaBeWasmVfmaLanes(args, f32p, 0n, nth(1n, vi), idx, fx, tail(r0), head(r0));
      })()
      : xaBeWasmVfmaInt(args, ety, fx, mc, acc)
  );
  return cons(xaBeWasmSet(d, 123n, fx, head(r)), tail(r));
}

/** Widen four unsigned half-word patterns from the selected half of the source vector. */
// local
function xaBeWasmVf16Widen(src: unknown, base: unknown, k: unknown, idx: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  if ((k >= 4n)) {
    return cons(acc, mc);
  } else {
    const r = xaBeWasmLane(src, 25n, al_wrap((base + k)), fx, mc, acc);
    const a = xaObjWasmSimdLane(32n, k, xaObjWasmCall(idx, cons(173n, head(r))));
    return xaBeWasmVf16Widen(src, base, al_wrap((k + 1n)), idx, fx, tail(r), a);
  }
}

/** Round four binary32 lanes and insert the returned half words at the given result offset. */
// local
function xaBeWasmVf16Narrow(src: unknown, base: unknown, k: unknown, idx: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  if ((k >= 4n)) {
    return cons(acc, mc);
  } else {
    const r = xaBeWasmLane(src, 31n, k, fx, mc, acc);
    const a = xaObjWasmSimdLane(26n, al_wrap((base + k)), cons(167n, xaObjWasmCall(idx, head(r))));
    return xaBeWasmVf16Narrow(src, base, al_wrap((k + 1n)), idx, fx, tail(r), a);
  }
}

/** Build the FP16 SIMD result entirely on the operand stack, without raw shadow-stack scratch. */
export function xaBeWasmEmitVf16(ins: unknown, widenP: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const d = xaAirVDstName(head(xaAirInstDsts(ins)));
  const idx = xaBeWasmFidx(xaBeWasmF16Helper(widenP), mc);
  const a0 = xaObjWasmSimdBytes(12n, xaBeWasmVconstRep(0n, 8n, 2n, null), acc);
  const r = (
    al_truthy(widenP)
      ? xaBeWasmVf16Widen(head(args), al_wrap((4n * xaAirVOpArg1(nth(1n, args)))), 0n, idx, fx, mc, a0)
      : (() => {
        const lo = xaBeWasmVf16Narrow(head(args), 0n, 0n, idx, fx, mc, a0);
        return xaBeWasmVf16Narrow(nth(1n, args), 4n, 0n, idx, fx, tail(lo), head(lo));
      })()
  );
  return cons(xaBeWasmSet(d, 123n, fx, head(r)), tail(r));
}

/** True when reversed local-type list `lts` contains at least one `v128` (123) local. */
export function xaBeWasmHasV128LocalP(lts: unknown): unknown {
  if ((lts === null)) {
    return null;
  } else if ((head(lts) === 123n)) {
    return true;
  } else {
    return xaBeWasmHasV128LocalP(tail(lts));
  }
}

/** Push a signed byte dot's four pair sums from the selected half of both inputs. */
// local
function xaBeWasmSdotByteHalf(a: unknown, b: unknown, extend: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const ra = xaBeWasmOp(a, 123n, null, fx, mc, acc);
  const rb = xaBeWasmOp(b, 123n, null, fx, tail(ra), xaObjWasmSimd(extend, head(ra)));
  return cons(xaObjWasmSimd(186n, xaObjWasmSimd(extend, head(rb))), tail(rb));
}

/** True when any instruction in block `insts` is `v.sdot` (needs `tv0`/`tv1` v128 scratch locals). */
// local
function xaBeWasmInstsHasSdotP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_equal(al_str(xaAirInstOp(xaAirVInstAt(insts, i))), "v.sdot")) {
    return true;
  } else {
    return xaBeWasmInstsHasSdotP(insts, al_wrap((i + 1n)), n);
  }
}

/** True when any block in `blks` contains a `v.sdot` instruction. */
export function xaBeWasmFnHasSdotP(blks: unknown, bi: unknown, nb: unknown): unknown {
  if ((bi >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, bi));
    if (al_truthy(xaBeWasmInstsHasSdotP(insts, 0n, xaAirVNinsts(insts)))) {
      return true;
    } else {
      return xaBeWasmFnHasSdotP(blks, al_wrap((bi + 1n)), nb);
    }
  }
}

/** Combine cached low/high pair-sum locals (`tv0`, `tv1`) via an `i8x16.shuffle` mask. */
// local
function xaBeWasmSdotShufLocals(tv0: unknown, tv1: unknown, mask: unknown, acc: unknown): unknown {
  return xaObjWasmSimdBytes(13n, mask, xaObjWasmLocalGet(tv1, xaObjWasmLocalGet(tv0, acc)));
}

/** Lower signed dot and add the i32x4 accumulator with wrapping SIMD128 addition; caches each i8 half once in tv0/tv1. */
export function xaBeWasmEmitVsdot(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const a = nth(1n, args);
  const b = nth(2n, args);
  const d0 = xaAirVDstName(head(xaAirInstDsts(ins)));
  const ety = head(xaBeWasmVinfo(xaBeWasmVopTy(a, fx)));
  if (al_equal(ety, "i16")) {
    const r0 = xaBeWasmOp(head(args), 123n, null, fx, mc, acc);
    const r = xaBeWasmVpush2(a, b, 186n, fx, tail(r0), head(r0));
    return cons(xaBeWasmSet(d0, 123n, fx, xaObjWasmSimd(174n, head(r))), tail(r));
  } else {
    const tv0 = (fx.get("tv0") ?? null);
    const tv1 = (fx.get("tv1") ?? null);
    const lo = xaBeWasmSdotByteHalf(a, b, 135n, fx, mc, acc);
    const hi = xaBeWasmSdotByteHalf(a, b, 136n, fx, tail(lo), xaObjWasmLocalSet(tv0, head(lo)));
    const r0 = xaBeWasmOp(head(args), 123n, null, fx, tail(hi), xaObjWasmLocalSet(tv1, head(hi)));
    const ev = xaBeWasmSdotShufLocals(tv0, tv1, [0n, 1n, 2n, 3n, 8n, 9n, 10n, 11n, 16n, 17n, 18n, 19n, 24n, 25n, 26n, 27n], head(r0));
    const od = xaBeWasmSdotShufLocals(tv0, tv1, [4n, 5n, 6n, 7n, 12n, 13n, 14n, 15n, 20n, 21n, 22n, 23n, 28n, 29n, 30n, 31n], ev);
    return cons(xaBeWasmSet(d0, 123n, fx, xaObjWasmSimd(174n, xaObjWasmSimd(174n, od))), tail(r0));
  }
}

/** Lower one zero-argument AIR-L SIMD test body with the ordinary function encoder and memory-check stub. */
export function xaBeWasmSdotFixtureBytes(src: unknown): unknown {
  const parsed = xaAirParseStr(src);
  const m = (al_truthy(xaAirErrP(parsed)) ? (() => { throw new Error(tail(parsed)); })() : tail(parsed));
  const ok = xaAirVerifyModOpts(m, true);
  const fns = (
    al_truthy(head(ok))
      ? xaAirModFuncs(m)
      : (() => { throw new Error(xaAirDrvJoinErrs(nth(1n, ok), "")); })()
  );
  const infos = mapPut(mapPut(mapPut(new Map(), "rt_wasm_oob_trap", [0n]), "rt_wasm_stack_trap", [0n]), "__wasm_chk16_off", [2n]);
  const mc = mapPut(mapPut(new Map(), "nogc", new Map()), "fns", infos);
  const chk = nth(1n, xaBeWasmStubBody("__wasm_chk16_off", mc));
  return xaObjWasmEmit(
    [
      cons(sym("types"), [[null, [126n]], [null, null], [[126n, 126n], [127n]]]),
      cons(sym("imports"), [["host", "trap", 1n], ["host", "unused", 1n]]),
      cons(sym("funcs"), [[2n, null, reverse(chk)], xaBeWasmSimdFn(head(fns), 0n, 0n, mc)]),
      cons(sym("memory"), [19n, 19n]),
      cons(sym("globals"), xaBeWasmGlobals(1245184n, 0n, 0n, mc)),
      cons(sym("exports"), [["check", 0n, 3n], ["memory", 2n, 0n]])
    ]
  );
}

/** Use the production shaker and emitter for raw SIMD tests that require exact runtime fallbacks. */
// local
/** @caps (!io !fs-ro !exec !try !jit) */
function xaBeWasmFpxFixtureBytes(src: unknown): unknown {
  const parsed = xaAirParseStr(src);
  const raw = (al_truthy(xaAirErrP(parsed)) ? (() => { throw new Error(tail(parsed)); })() : tail(parsed));
  const verified = xaAirM4bRequireVerified(xaAirVerifyModOpts(raw, true));
  const td = xaTgtLookup("wasm32-unknown-unknown");
  const p = xaObjPrepLmod(
    [
      [sym("extern-c"), sym("dummy"), "dummy", null, sym("->"), sym("i64")],
      [sym("def"), sym("noop"), null, sym("!ffi"), [sym("dummy")]]
    ],
    td,
    null,
    "",
    null,
    null,
    "all",
    true,
    null,
    null,
    null,
    null
  );
  const prepared = nth(1n, p);
  const m = xaAirMkMod(
    "fixture",
    xaAirModData(prepared),
    xaAppendFast(xaAirModFuncs(raw), xaAirModFuncs(prepared)),
    cons("privileged", xaAirModAttrs(prepared))
  );
  return xaBeWasmCompileMod(
    nth(0n, p),
    m,
    nth(2n, p),
    nth(3n, p),
    nth(4n, p),
    null,
    "",
    null,
    nth(6n, p),
    td,
    65536n
  );
}

/** Write the signed-dot encoding fixture or a full-runtime FP regression fixture. */
/** @caps (!io !fs !exec !try !jit) */
export function xaBeWasmSdotFixtureCli(): unknown {
  const args = xaObjCliAfterDd(sysArgv());
  const src = readFile(head(args));
  xaObjWriteFile(
    nth(1n, args),
    (al_truthy(nth(2n, args)) ? xaBeWasmFpxFixtureBytes(src) : xaBeWasmSdotFixtureBytes(src))
  );
  return 0n;
}

/**
 * Resolve and validate wasm32 linear-memory limits and import mode, returning `(list init-pages max-pages import-p)`.
 * The maximum must hold the static image plus the startup heap (xa-be-wasm-init-heap-pages), and an imported memory
 * owns the `env.memory` import name, which no function import of `imports` may reuse (the module could never link).
 * Placed in this shard to keep xa_be_wasm.aln below the 3,000-line file cap.
 */
export function xaBeWasmMemPlan(imagePages: unknown, wasi: unknown, imports: unknown, mc: unknown): unknown {
  const rawMax = xaBeWasmO(mc, "max-pages");
  const maxPages = (numberp(rawMax) ? rawMax : xaBeWasmMaxPages());
  const _mchk = (
    ((maxPages < 1n) || (maxPages > 65536n))
      ? (() => { throw new Error(("xa-be-wasm: invalid max-pages " + al_str(maxPages) + " (expected 1..65536)")); })()
      : true
  );
  const impMem = al_bool((!(xaBeWasmO(mc, "import-memory") === null)));
  const _ichk = (
    (al_truthy(impMem) && al_truthy(wasi))
      ? (() => { throw new Error("xa-be-wasm: --wasm-import-memory is only supported on wasm32-web (wasm32-unknown-unknown)"); })()
      : true
  );
  const _cchk = (
    (al_truthy(impMem) && al_truthy(xaBeWasmEnvImportP(imports, "memory")))
      ? (() => { throw new Error(("xa-be-wasm: --wasm-import-memory reserves the env.memory import, but extern-c symbol " + "\"memory\" also imports env.memory (rename the extern-c symbol)")); })()
      : true
  );
  const rawMin = xaBeWasmO(mc, "min-pages");
  const minPages = (numberp(rawMin) ? rawMin : ((maxPages < 128n) ? maxPages : 128n));
  const _nchk = (
    ((minPages < 1n) || (minPages > maxPages))
      ? (() => { throw new Error(("xa-be-wasm: min-pages (" + al_str(minPages) + ") exceeds max-pages (" + al_str(maxPages) + ")")); })()
      : true
  );
  const initPages = ((imagePages > minPages) ? imagePages : minPages);
  const heapPages = xaBeWasmInitHeapPages(mc);
  const needPages = al_wrap((imagePages + heapPages));
  if (al_truthy(((heapPages === 0n) ? al_bool((imagePages > maxPages)) : al_bool((imagePages >= maxPages))))) {
    throw new Error(("xa-be-wasm: static image (" + al_str(imagePages) + " pages) meets or exceeds wasm32 memory maximum (" + al_str(maxPages) + " pages)"));
  } else if ((needPages > maxPages)) {
    throw new Error(("xa-be-wasm: wasm32 memory maximum (" + al_str(maxPages) + " pages) cannot hold the static image (" + al_str(imagePages) + " pages) plus the runtime startup heap; it needs at least " + al_str(needPages) + " pages"));
  } else {
    return [initPages, maxPages, impMem];
  }
}

/**
 * Whole 64 KiB pages the runtime maps above the static image while it starts (rt_init_main_tc): the --gc-size
 * nursery and the 135168-byte symbol table (0 when proven zero-heap & zero-syms).
 */
export function xaBeWasmInitHeapPages(mc: unknown): unknown {
  const caps = (mc.get("caps") ?? null);
  if (((!(caps === null)) &&
    ((caps.get("uses-heap") ?? null) === null) &&
    ((caps.get("uses-syms") ?? null) === null))) {
    return 0n;
  } else {
    const nb = xaBeWasmMg(mc, "nursery");
    return al_div(al_wrap((al_wrap(((numberp(nb) ? nb : 4194304n) + 135168n)) + 65535n)), 65536n);
  }
}

/** True when an import entry of `imps` (`(module field ...)`) is `env.<field>`. */
export function xaBeWasmEnvImportP(imps: unknown, field: unknown): unknown {
  if ((imps === null)) {
    return null;
  } else if ((al_equal(nth(0n, head(imps)), "env") && al_equal(nth(1n, head(imps)), field))) {
    return true;
  } else {
    return xaBeWasmEnvImportP(tail(imps), field);
  }
}

/**
 * Scan one forward unresolved Wasm body for direct call/ref targets (`call`/`return_call`/`ref.func`/`tbr`),
 * data-label placeholders (`a32`/`a64`), and lazy thunk-slot placeholders (`tslot`).
 */
export function xaBeWasmScanRecBody(xs: unknown, oobFidx: unknown, tgs: unknown, refs: unknown, tns: unknown): unknown {
  if ((xs === null)) {
    return [tgs, refs, tns];
  } else if (pairp(head(xs))) {
    const h = head(head(xs));
    if ((al_eq(h, sym("a32")) || al_eq(h, sym("a64")))) {
      return xaBeWasmScanRecBody(tail(xs), oobFidx, tgs, cons(nth(1n, head(xs)), refs), tns);
    } else if (al_eq(h, sym("tslot"))) {
      return xaBeWasmScanRecBody(tail(xs), oobFidx, tgs, refs, cons(nth(1n, head(xs)), tns));
    } else if (al_eq(h, sym("tbr"))) {
      return xaBeWasmScanRecBody(tail(xs), oobFidx, cons(oobFidx, tgs), refs, tns);
    } else {
      return xaBeWasmScanRecBody(tail(xs), oobFidx, tgs, refs, tns);
    }
  } else if (((head(xs) === 16n) || (head(xs) === 18n) || (head(xs) === 210n))) {
    const r = xaObjWasmPpUleb(tail(xs), 0n, 1n);
    return xaBeWasmScanRecBody(tail(r), oobFidx, cons(head(r), tgs), refs, tns);
  } else {
    return xaBeWasmScanRecBody(head(xaObjWasmPpCopyImm(head(xs), tail(xs), null)), oobFidx, tgs, refs, tns);
  }
}

/** Scan all pre-finished records starting at index `idx`, building `(list callmap refmap tslotmap)`. */
export function xaBeWasmScanRecs(recs: unknown, idx: unknown, oobFidx: unknown, cmap: unknown, rmap: unknown, tmap: unknown): unknown {
  if ((recs === null)) {
    return [cmap, rmap, tmap];
  } else {
    const sr = xaBeWasmScanRecBody(reverse(nth(4n, head(recs))), oobFidx, null, null, null);
    return xaBeWasmScanRecs(tail(recs), al_wrap((idx + 1n)), oobFidx, mapPut(cmap, idx, nth(0n, sr)), mapPut(rmap, idx, nth(1n, sr)), mapPut(tmap, idx, nth(2n, sr)));
  }
}

/** First non-label opcode in a forward data block, or -1 if none. */
// local
function xaBeWasmBlkFirstOp(ins: unknown): unknown {
  if ((ins === null)) {
    return -1n;
  } else if ((head(head(ins)) === 0n)) {
    return xaBeWasmBlkFirstOp(tail(ins));
  } else {
    return head(head(ins));
  }
}

/** Finalize one reversed data block with its leading align directives, enforcing align8 before quad/zero payloads. */
// local
function xaBeWasmFinalizeBlk(alRev: unknown, bodyRev: unknown): unknown {
  const body = reverse(bodyRev);
  const fop = xaBeWasmBlkFirstOp(body);
  if (pairp(alRev)) {
    return xaAppendFast(reverse(alRev), body);
  } else if (((fop === 46n) || (fop === 47n) || (fop === 49n))) {
    return cons([50n], body);
  } else {
    return body;
  }
}

/** True when reversed block body `body` contains any data payload op (anything other than label/align8/align16). */
// local
function xaBeWasmBodyHasPayloadP(body: unknown): unknown {
  if ((body === null)) {
    return null;
  } else {
    const op = head(head(body));
    if (((op === 0n) || (op === 50n) || (op === 51n))) {
      return xaBeWasmBodyHasPayloadP(tail(body));
    } else {
      return true;
    }
  }
}

/**
 * Split normalized data IR into atomic `(list labels insts)` blocks, keeping `rt_static_roots_start..end` contiguous.
 * Fails closed if any data payload appears without a preceding label.
 */
export function xaBeWasmSplitDataBlocks(ins: unknown, al: unknown, lbls: unknown, body: unknown, inRoots: unknown, acc: unknown): unknown {
  if ((ins === null)) {
    if ((pairp(body) && (lbls === null))) {
      throw new Error("xa-be-wasm-split-data-blocks: unlabeled data item");
    } else {
      return reverse((pairp(lbls) ? cons([lbls, xaBeWasmFinalizeBlk(al, body)], acc) : acc));
    }
  } else {
    const x = head(ins);
    const op = head(x);
    if (al_truthy(inRoots)) {
      const lbls1 = ((op === 0n) ? cons(nth(1n, x), lbls) : lbls);
      const body1 = cons(x, body);
      if (((op === 0n) && al_equal(nth(1n, x), "rt_static_roots_end"))) {
        return xaBeWasmSplitDataBlocks(tail(ins), null, null, null, null, cons([lbls1, xaBeWasmFinalizeBlk(al, body1)], acc));
      } else {
        return xaBeWasmSplitDataBlocks(tail(ins), al, lbls1, body1, true, acc);
      }
    } else if (((op === 50n) || (op === 51n))) {
      if (al_truthy(xaBeWasmBodyHasPayloadP(body))) {
        if ((lbls === null)) {
          throw new Error("xa-be-wasm-split-data-blocks: unlabeled data item");
        } else {
          return xaBeWasmSplitDataBlocks(tail(ins), [x], null, null, null, cons([lbls, xaBeWasmFinalizeBlk(al, body)], acc));
        }
      } else if (pairp(body)) {
        return xaBeWasmSplitDataBlocks(tail(ins), al, lbls, cons(x, body), null, acc);
      } else {
        return xaBeWasmSplitDataBlocks(tail(ins), cons(x, al), lbls, body, null, acc);
      }
    } else if ((op === 0n)) {
      const nm = nth(1n, x);
      if (al_equal(nm, "rt_static_roots_start")) {
        if ((pairp(body) && (lbls === null))) {
          throw new Error("xa-be-wasm-split-data-blocks: unlabeled data item");
        } else {
          const acc1 = (pairp(lbls) ? cons([lbls, xaBeWasmFinalizeBlk(al, body)], acc) : acc);
          return xaBeWasmSplitDataBlocks(tail(ins), (pairp(body) ? null : al), [nm], [x], true, acc1);
        }
      } else if (al_truthy(xaBeWasmBodyHasPayloadP(body))) {
        if ((lbls === null)) {
          throw new Error("xa-be-wasm-split-data-blocks: unlabeled data item");
        } else {
          return xaBeWasmSplitDataBlocks(tail(ins), null, [nm], [x], null, cons([lbls, xaBeWasmFinalizeBlk(al, body)], acc));
        }
      } else {
        return xaBeWasmSplitDataBlocks(tail(ins), al, cons(nm, lbls), cons(x, body), null, acc);
      }
    } else if ((lbls === null)) {
      throw new Error(("xa-be-wasm-split-data-blocks: unlabeled data item op " + al_str(op)));
    } else {
      return xaBeWasmSplitDataBlocks(tail(ins), al, lbls, cons(x, body), null, acc);
    }
  }
}

/** True when any label in `lbls` is present in `ref`. */
// local
function xaBeWasmBlkLiveP(lbls: unknown, ref: unknown): unknown {
  if ((lbls === null)) {
    return null;
  } else if ((!((ref.get(head(lbls)) ?? null) === null))) {
    return true;
  } else {
    return xaBeWasmBlkLiveP(tail(lbls), ref);
  }
}

/** Collect quad-label references from every block in `blks` that is currently live in `ref`. */
// local
function xaBeWasmFilterBlksRefs(blks: unknown, ref: unknown): unknown {
  if ((blks === null)) {
    return ref;
  } else {
    const b = head(blks);
    return xaBeWasmFilterBlksRefs(tail(blks), (al_truthy(xaBeWasmBlkLiveP(head(b), ref)) ? xaBeWasmCollectDataRefs(nth(1n, b), ref) : ref));
  }
}

/** Flatten instructions of all live blocks in `blks` in original emission order. */
export function xaBeWasmFlattenLiveBlks(blks: unknown, ref: unknown, acc: unknown): unknown {
  if ((blks === null)) {
    return reverse(acc);
  } else {
    const b = head(blks);
    return xaBeWasmFlattenLiveBlks(tail(blks), ref, (al_truthy(xaBeWasmBlkLiveP(head(b), ref)) ? xaRevPrepend(nth(1n, b), acc) : acc));
  }
}

/** Insert every string in `xs` into label-set map `m`. */
// local
function xaBeWasmPutLbls(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    return xaBeWasmPutLbls(tail(xs), mapPut(m, head(xs), true));
  }
}

/** Add all data-label references of reachable function indices `ks` from `rmap` into `ref`. */
// local
function xaBeWasmAddFidxRefs(ks: unknown, rmap: unknown, ref: unknown): unknown {
  if ((ks === null)) {
    return ref;
  } else {
    return xaBeWasmAddFidxRefs(tail(ks), rmap, xaBeWasmPutLbls((rmap.get(head(ks)) ?? null), ref));
  }
}

/** Compute least-fixpoint data reachability across `rt-blks`, `raw-blks`, `fnclos`, and `strs`. */
// local
function xaBeWasmDataFix(mod: unknown, funord: unknown, strord: unknown, rtBlks: unknown, rawBlks: unknown, ref: unknown): unknown {
  const ref1 = xaBeWasmFilterBlksRefs(rtBlks, ref);
  const ref2 = xaBeWasmFilterBlksRefs(rawBlks, ref1);
  const usedClos = xaBeWasmUsedFnclos(funord, mod, ref2, null);
  const usedStrs = xaBeWasmUsedStrs(strord, mod, ref2, null);
  const ref3 = xaBeWasmCollectDataRefs(xaNormInsts(reverse(xaEmitDataFnclos(usedClos, mod, null))), ref2);
  const ref4 = xaBeWasmCollectDataRefs(xaNormInsts(reverse(xaEmitDataStrs(usedStrs, mod, null))), ref3);
  if ((al_len(ref4) > al_len(ref))) {
    return xaBeWasmDataFix(mod, funord, strord, rtBlks, rawBlks, ref4);
  } else {
    return [ref4, usedStrs, usedClos];
  }
}

/** Collect all lazy thunk-slot function names referenced by reachable function indices `ks` via `tmap`. */
// local
function xaBeWasmAddFidxThunks(ks: unknown, tmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaBeWasmAddFidxThunks(tail(ks), tmap, xaRevPrepend((tmap.get(head(ks)) ?? null), acc));
  }
}

/** Scan closure-thunk bodies for newly reached function names `fnms`, threading `(list seen-th ord-rev tgs refs)`. */
// local
function xaBeWasmScanThunksList(fnms: unknown, mc3: unknown, oobFidx: unknown, seenTh: unknown, ordRev: unknown, tgs: unknown, refs: unknown): unknown {
  if ((fnms === null)) {
    return [seenTh, ordRev, tgs, refs];
  } else {
    const fnm = head(fnms);
    if (((fnm === null) || (!((seenTh.get(fnm) ?? null) === null)))) {
      return xaBeWasmScanThunksList(tail(fnms), mc3, oobFidx, seenTh, ordRev, tgs, refs);
    } else {
      const sr = xaBeWasmScanRecBody(reverse(xaBeWasmThunkBody(fnm, mc3)), oobFidx, tgs, refs, null);
      return xaBeWasmScanThunksList(xaAppendFast(nth(2n, sr), tail(fnms)), mc3, oobFidx, mapPut(seenTh, fnm, true), cons(fnm, ordRev), nth(0n, sr), nth(1n, sr));
    }
  }
}

/** Map reachable data labels `ks` that name code labels to their AIR function names onto `acc`. */
// local
function xaBeWasmCodeLblsToFnms(ks: unknown, mc3: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const fnm = xaBeWasmCodeLblName(head(ks), mc3);
    return xaBeWasmCodeLblsToFnms(tail(ks), mc3, ((fnm === null) ? acc : cons(fnm, acc)));
  }
}

/** Filter `tgs` to function indices not yet present in `seen`. */
// local
function xaBeWasmUnseenTgs(tgs: unknown, seen: unknown, acc: unknown): unknown {
  if ((tgs === null)) {
    return acc;
  } else if ((!((seen.get(head(tgs)) ?? null) === null))) {
    return xaBeWasmUnseenTgs(tail(tgs), seen, acc);
  } else {
    return xaBeWasmUnseenTgs(tail(tgs), seen, cons(head(tgs), acc));
  }
}

/** Iterate joint function + data + lazy closure-thunk reachability to a fixed point. */
// local
function xaBeWasmJointLoop(roots: unknown, seen: unknown, seenTh: unknown, ordRev: unknown, ref: unknown, cmap: unknown, rmap: unknown, tmap: unknown, mod: unknown, funord: unknown, strord: unknown, rtBlks: unknown, rawBlks: unknown, mc3: unknown, oobFidx: unknown): unknown {
  const seen1 = xaObjWasmPpReach(roots, cmap, seen);
  const ks = mapKeys(seen1);
  const ref1 = xaBeWasmAddFidxRefs(ks, rmap, ref);
  const df = xaBeWasmDataFix(mod, funord, strord, rtBlks, rawBlks, ref1);
  const ref2 = nth(0n, df);
  const thCands = xaBeWasmCodeLblsToFnms(mapKeys(ref2), mc3, xaBeWasmAddFidxThunks(ks, tmap, null));
  const tr = xaBeWasmScanThunksList(thCands, mc3, oobFidx, seenTh, ordRev, null, null);
  const seenTh2 = nth(0n, tr);
  const ordRev2 = nth(1n, tr);
  const newTgs = xaBeWasmUnseenTgs(nth(2n, tr), seen1, null);
  const ref3 = xaBeWasmPutLbls(nth(3n, tr), ref2);
  if ((pairp(newTgs) || (al_len(ref3) > al_len(ref2)) || (al_len(seenTh2) > al_len(seenTh)))) {
    return xaBeWasmJointLoop(newTgs, seen1, seenTh2, ordRev2, ref3, cmap, rmap, tmap, mod, funord, strord, rtBlks, rawBlks, mc3, oobFidx);
  } else {
    return [seen1, ref3, nth(1n, df), nth(2n, df), reverse(ordRev2)];
  }
}

/** Allocate final closure table slots 1..N in deterministic order for all surviving reached thunks. */
// local
function xaBeWasmAllocThunks(fnms: unknown, mc: unknown): unknown {
  if ((fnms === null)) {
    return mc;
  } else {
    return xaBeWasmAllocThunks(tail(fnms), tail(xaBeWasmThunkSlot(head(fnms), mc)));
  }
}

/** Filter public export names to functions whose static closure label is already live in `ref-final`. */
// local
function xaBeWasmFilterLiveExports(names: unknown, mod: unknown, refFinal: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const clbl = xaCloLblOf(head(frec), fname, mod);
    return xaBeWasmFilterLiveExports(tail(names), mod, refFinal, ((!((refFinal.get(clbl) ?? null) === null)) ? cons(fname, acc) : acc));
  }
}

/** Emit zero-initialized 8-byte slots for `xsym_*` / `xq_*` so the active data segment skips the zero run. */
// local
function xaBeWasmEmitZeroSlots(ents: unknown, pfx: unknown, mod: unknown, acc: unknown): unknown {
  if ((ents === null)) {
    return acc;
  } else {
    return xaBeWasmEmitZeroSlots(tail(ents), pfx, mod, xaAsm(acc, label(xaObjSym(pfx, head(head(ents)), mod)), quadData(0n)));
  }
}

/** Emit a packed byte blob of `(u32-le len, raw bytes)` entries for startup symbol or BigInt loops. */
// local
function xaBeWasmEmitPackedBlob(ents: unknown, acc: unknown): unknown {
  if ((ents === null)) {
    return acc;
  } else {
    const s = tail(head(ents));
    const n = al_len(s);
    const b0 = (n & 255n);
    const b1 = ((n >> 8n) & 255n);
    const b2 = ((n >> 16n) & 255n);
    const b3 = ((n >> 24n) & 255n);
    const hdr = bytesConcat([bytesByte(b0), bytesByte(b1), bytesByte(b2), bytesByte(b3)]);
    return xaBeWasmEmitPackedBlob(tail(ents), cons([48n, s], cons([48n, hdr], acc)));
  }
}

/** Build the globals/slots/blobs prefix `d7` for live BigInts, quotes, symbols, static-quote DAGs, and mutable globals. */
// local
function xaBeWasmBuildD7(mod: unknown, lbigs: unknown, lquos: unknown, lsyms: unknown, qbss: unknown, qdata: unknown): unknown {
  const d0a = (() => {
    const __th_1 = xaAsm(null, label("xa_user_globals_start"), label("xa_const_globals_start"));
    const __th_2 = xaAsmLbl("xa_wasm_big_slots_start", __th_1);
    const __th_3 = xaBeWasmEmitZeroSlots(lbigs, "xbig_", mod, __th_2);
    const __th_4 = xaBeWasmEmitZeroSlots(lquos, "xq_", mod, __th_3);
    const __th_5 = xaAsmLbl("xa_wasm_sym_slots_start", __th_4);
    return xaBeWasmEmitZeroSlots(lsyms, "xsym_", mod, __th_5);
  })();
  const d0b = ((qbss === null) ? d0a : xaAppendFast(qbss, d0a));
  const d0 = (() => {
    const __th_1 = d0b;
    const __th_2 = xaAsmLbl("xa_const_globals_end", __th_1);
    const __th_3 = xaAsmLbl("xa_mut_globals_start", __th_2);
    const __th_4 = xaEmitDataGlobs(reverse(xaCmodXcmglobord(mod)), mod, __th_3);
    const __th_5 = xaAsmLbl("xa_mut_globals_end", __th_4);
    return xaAsmLbl("xa_user_globals_end", __th_5);
  })();
  const d1 = (
    (lsyms === null)
      ? d0
      : cons([50n], xaBeWasmEmitPackedBlob(lsyms, xaAsm(d0, label("xa_wasm_sym_blob"))))
  );
  const d2 = (
    (lbigs === null)
      ? d1
      : cons([50n], xaBeWasmEmitPackedBlob(lbigs, xaAsm(d1, label("xa_wasm_big_blob"))))
  );
  if ((qdata === null)) {
    return d2;
  } else {
    return xaAppendFast(qdata, d2);
  }
}

/** Build `xa_exports_table` (only for live static closures) and `xa_prof_table` strictly when referenced in `ref-final`. */
// local
function xaBeWasmBuildTailRev(mod: unknown, refFinal: unknown): unknown {
  const t0 = (
    ((refFinal.get("xa_exports_table") ?? null) === null)
      ? null
      : (() => {
        const __th_1 = xaAsm(null, label("xa_exports_table"));
        const __th_2 = xaEmitDataExportsBody(
          xaBeWasmFilterLiveExports(xaExportNamesFor(mod), mod, refFinal, null),
          mod,
          __th_1
        );
        return xaEmitExportsTermOnto(__th_2);
      })()
  );
  if (((refFinal.get("xa_prof_table") ?? null) === null)) {
    return t0;
  } else {
    return xaEmitDataProfTable(mod, t0);
  }
}

/** True when data label `nm` belongs to a strictly immutable, read-only static constant family safe to deduplicate. */
// local
function xaBeWasmImmLblP(nm: unknown): unknown {
  return (
    stringp(nm)
      ? al_or(
        stringEqAt(nm, 0n, "xstr_"),
        () => al_or(
          stringEqAt(nm, 0n, "xsymn_"),
          () => al_or(
            stringEqAt(nm, 0n, "xbign_"),
            () => al_or(
              stringEqAt(nm, 0n, "xen_"),
              () => al_or(
                stringEqAt(nm, 0n, "xbw_df64_"),
                () => al_or(stringEqAt(nm, 0n, "xbw_qsf64_"), () => stringEqAt(nm, 0n, "xbw_dtv_"))
              )
            )
          )
        )
      )
      : null
  );
}

/** Collect pure payload ops (`46`/`48`/`49`) immediately following an immutable label, returning `(list ok? payload rest)`. */
// local
function xaBeWasmDedupTake(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [al_bool((!(acc === null))), reverse(acc), null];
  } else {
    const op = head(head(xs));
    if (((op === 0n) || (op === 50n) || (op === 51n))) {
      return [al_bool((!(acc === null))), reverse(acc), xs];
    } else if (((op === 46n) || (op === 48n) || (op === 49n))) {
      return xaBeWasmDedupTake(tail(xs), cons(head(xs), acc));
    } else {
      return [null, null, xs];
    }
  }
}

/** Deduplicate identical immutable static data blobs in normalized forward data IR `xs`, returning `(cons new-xs aliases)`. */
export function xaBeWasmDedupLoop(xs: unknown, pendAl: unknown, seen: unknown, aliases: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), aliases);
  } else {
    const x = head(xs);
    const op = head(x);
    if (((op === 50n) || (op === 51n))) {
      return xaBeWasmDedupLoop(tail(xs), op, seen, aliases, cons(x, acc));
    } else if (((op === 0n) && al_truthy(xaBeWasmImmLblP(nth(1n, x))))) {
      const lbl = nth(1n, x);
      const tk = xaBeWasmDedupTake(tail(xs), null);
      if ((!(al_truthy(nth(0n, tk))))) {
        return xaBeWasmDedupLoop(tail(xs), 0n, seen, aliases, cons(x, acc));
      } else {
        const al = ((pendAl > 0n) ? pendAl : (al_truthy(stringEqAt(lbl, 0n, "xstr_")) ? 50n : 0n));
        const key = formatSexp(cons(al, nth(1n, tk)));
        const canon = (seen.get(key) ?? null);
        if ((canon === null)) {
          return xaBeWasmDedupLoop(nth(2n, tk), 0n, mapPut(seen, key, lbl), aliases, xaRevPrepend(nth(1n, tk), cons(x, acc)));
        } else {
          return xaBeWasmDedupLoop(nth(2n, tk), 0n, seen, mapPut(aliases, lbl, canon), acc);
        }
      }
    } else {
      return xaBeWasmDedupLoop(tail(xs), 0n, seen, aliases, cons(x, acc));
    }
  }
}

/** Bind deduplicated alias labels in `aliases` to their canonical label addresses in `amap`. */
// local
function xaBeWasmApplyAliases(ks: unknown, aliases: unknown, amap: unknown): unknown {
  if ((ks === null)) {
    return amap;
  } else {
    const lbl = head(ks);
    const a = (amap.get((aliases.get(lbl) ?? null)) ?? null);
    return xaBeWasmApplyAliases(tail(ks), aliases, ((a === null) ? amap : mapPut(amap, lbl, a)));
  }
}

/**
 * Jointly shake wasm32 functions, runtime `.data`, pooled raw data, static closures, and interned strings.
 * Deduplicates identical immutable static data blobs and returns `(list segs amap ffi-base ffi-limit mmap-base mc4 live-seen)`.
 */
export function xaBeWasmLayoutDataShaken(preRecs: unknown, nimp: unknown, exportFidxs: unknown, bcloRefs: unknown, mc3: unknown): unknown {
  const mod = (mc3.get("cmod") ?? null);
  const oobFidx = xaBeWasmFidx("rt_wasm_oob_trap", mc3);
  const sr = xaBeWasmScanRecs(preRecs, nimp, oobFidx, new Map(), new Map(), new Map());
  const rtBlks = xaBeWasmSplitDataBlocks(xaNormInsts(xaBeWasmRtData(bcloRefs)), null, null, null, null, null);
  const owndata = xaBeWasmOwnData();
  const d7 = xaBeWasmBuildD7(mod, (mc3.get("live-bigs") ?? null), (mc3.get("live-quos") ?? null), (mc3.get("live-syms") ?? null), (mc3.get("qs-bss") ?? null), (mc3.get("qs-data") ?? null));
  const rawBlks = xaBeWasmSplitDataBlocks(xaNormInsts(xaAirPoolRawData(xaCmodXcmdata(mod))), null, null, null, null, null);
  const baseRef = (() => {
    const __th_1 = mapPut(mapPut(mapPut(new Map(), "rt_static_roots_start", true), "rt_str_empty", true), "rt_semi_size", true);
    const __th_2 = xaBeWasmCollectDataRefs(owndata, __th_1);
    return xaBeWasmCollectDataRefs(xaNormInsts(reverse(d7)), __th_2);
  })();
  const jf = xaBeWasmJointLoop(exportFidxs, new Map(), new Map(), null, baseRef, nth(0n, sr), nth(1n, sr), nth(2n, sr), mod, xaCmodXcmfunord(mod), reverse(xaCmodXcmstrord(mod)), rtBlks, rawBlks, mc3, oobFidx);
  const liveSeen = nth(0n, jf);
  const refFinal = nth(1n, jf);
  const mc3b = xaBeWasmAllocThunks(nth(4n, jf), mc3);
  const tailRev = xaBeWasmBuildTailRev(mod, refFinal);
  const rtdata = xaBeWasmFlattenLiveBlks(rtBlks, refFinal, null);
  const rawKept = xaBeWasmFlattenLiveBlks(rawBlks, refFinal, null);
  const ownKept = (
    al_truthy((mc3b.get("mcu-nogc") ?? null))
      ? xaBeWasmShakeOwnData(owndata, refFinal, pairp((mc3b.get("thunk-ord") ?? null)), null)
      : owndata
  );
  const udata = (() => {
    const __th_1 = d7;
    const __th_2 = xaEmitDataStrs(nth(2n, jf), mod, __th_1);
    const __th_3 = xaRevPrepend(rawKept, __th_2);
    const __th_4 = xaEmitDataFnclos(nth(3n, jf), mod, __th_3);
    const __th_5 = xaRevPrepend(reverse(tailRev), __th_4);
    const __th_6 = reverse(__th_5);
    return xaNormInsts(__th_6);
  })();
  const dataRaw = xaAppendFast(rtdata, xaAppendFast(udata, ownKept));
  const dd = xaBeWasmDedupLoop(dataRaw, 0n, new Map(), new Map(), null);
  const dataAll = head(dd);
  const daliases = tail(dd);
  const base = xaBeWasmDataBase(mc3b);
  const p1 = xaBeWasmDataPass1(dataAll, base, new Map());
  const ffiBase = xaBeWasmAlign(
    (al_truthy((mc3b.get("mcu-nogc") ?? null)) ? al_wrap((head(p1) + 4096n)) : head(p1)),
    65536n
  );
  const ffiLimit = (ffiBase + xaBeWasmFfiSize(mc3b));
  const mmapBase = ffiLimit;
  const amap0 = xaBeWasmApplyAliases(mapKeys(daliases), daliases, tail(p1));
  const amap = (() => {
    const __th_1 = amap0;
    const __th_2 = xaBeWasmMput("rt_wasm_scratch_cells", xaBeWasmScratch(mc3b), __th_1);
    const __th_3 = xaBeWasmMput("rt_wasm_mmap_base", mmapBase, __th_2);
    const __th_4 = xaBeWasmMput("rt_wasm_ffi_base", ffiBase, __th_3);
    return xaBeWasmMput("rt_wasm_ffi_limit", ffiLimit, __th_4);
  })();
  const p2 = xaBeWasmDataPass2(dataAll, base, amap, mc3b, null);
  const segs = xaBeWasmSegments(reverse(head(p2)), base);
  return [segs, amap, ffiBase, ffiLimit, mmapBase, tail(p2), liveSeen];
}

/** Map every user function label (flbl and clbl) in `fn-lbl-map` back to its AIR function name. */
// local
function xaBeWasmUfnLblRev(flm: unknown, ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    const nm = head(ks);
    const h = (flm.get(nm) ?? null);
    if ((h === null)) {
      return xaBeWasmUfnLblRev(flm, tail(ks), m);
    } else {
      const m1 = (stringp(nth(0n, h)) ? mapPut(m, nth(0n, h), nm) : m);
      const m2 = (stringp(nth(1n, h)) ? mapPut(m1, nth(1n, h), nm) : m1);
      return xaBeWasmUfnLblRev(flm, tail(ks), m2);
    }
  }
}

/** Resolve an AIR callee or label string `s` to a user function name in `ufn-set`, or nil. */
// local
function xaBeWasmUfnResolve(s: unknown, ufnSet: unknown, lblRev: unknown): unknown {
  if ((!stringp(s))) {
    return null;
  } else if ((!((ufnSet.get(s) ?? null) === null))) {
    return s;
  } else {
    const hit = (lblRev.get(s) ?? null);
    if ((stringp(hit) && (!((ufnSet.get(hit) ?? null) === null)))) {
      return hit;
    } else {
      return null;
    }
  }
}

/** Collect user function names referenced by instructions `i..n-1` of a block. */
// local
function xaBeWasmUfnScanInsts(insts: unknown, i: unknown, n: unknown, ufnSet: unknown, lblRev: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const cand = ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "h.clo.new")) ? xaAirVCalleeName(args) : (al_equal(op, "l.sym.addr") ? al_str(xaAirVOpArg1(head(args))) : null));
    const hit = ((cand === null) ? null : xaBeWasmUfnResolve(cand, ufnSet, lblRev));
    return xaBeWasmUfnScanInsts(insts, al_wrap((i + 1n)), n, ufnSet, lblRev, ((hit === null) ? acc : cons(hit, acc)));
  }
}

/** Collect user function names referenced by blocks `bi..nb-1` (instructions and terminators). */
// local
function xaBeWasmUfnScanBlks(blks: unknown, bi: unknown, nb: unknown, ufnSet: unknown, lblRev: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    return acc;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const insts = xaAirBlkInsts(b);
    const a1 = xaBeWasmUfnScanInsts(insts, 0n, xaAirVNinsts(insts), ufnSet, lblRev, acc);
    const tm = xaAirBlkTerm(b);
    const op = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const hit = (
      (al_equal(op, "tailcall") || al_equal(op, "tailcall.u"))
        ? xaBeWasmUfnResolve(xaAirVCalleeName(xaAirTermArgs(tm)), ufnSet, lblRev)
        : null
    );
    return xaBeWasmUfnScanBlks(blks, al_wrap((bi + 1n)), nb, ufnSet, lblRev, ((hit === null) ? a1 : cons(hit, a1)));
  }
}

/** Worklist DFS marking every user function transitively reachable from `wl`. */
// local
function xaBeWasmUfnReach(wl: unknown, seen: unknown, fnMap: unknown, ufnSet: unknown, lblRev: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else if ((!((seen.get(head(wl)) ?? null) === null))) {
    return xaBeWasmUfnReach(tail(wl), seen, fnMap, ufnSet, lblRev);
  } else {
    const nm = head(wl);
    const f = (fnMap.get(nm) ?? null);
    const blks = ((f === null) ? null : xaAirFnBlocks(f));
    const refs = (
      (blks === null)
        ? null
        : xaBeWasmUfnScanBlks(blks, 0n, xaAirVNblks(blks), ufnSet, lblRev, null)
    );
    return xaBeWasmUfnReach(xaRevPrepend(refs, tail(wl)), mapPut(seen, nm, true), fnMap, ufnSet, lblRev);
  }
}

/** Index AIR functions by name into `(cons name->fn name->t)`. */
// local
function xaBeWasmIndexFns(fns: unknown, fnM: unknown, setM: unknown): unknown {
  if ((fns === null)) {
    return cons(fnM, setM);
  } else {
    const f = head(fns);
    const nm = xaAirFnName(f);
    return xaBeWasmIndexFns(tail(fns), mapPut(fnM, nm, f), mapPut(setM, nm, true));
  }
}

/** Collect export-c Alien target names into root list `acc`. */
// local
function xaBeWasmExpTargets(exps: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return acc;
  } else {
    return xaBeWasmExpTargets(tail(exps), cons(xaFfiExpAlienFn(head(exps)), acc));
  }
}

/** Filter AIR functions to those marked in `seen`, preserving module order. */
// local
function xaBeWasmFilterAirFns(fns: unknown, seen: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const f = head(fns);
    return xaBeWasmFilterAirFns(tail(fns), seen, (((seen.get(xaAirFnName(f)) ?? null) === null) ? acc : cons(f, acc)));
  }
}

/** Collect callback Alien target names from `cbs` into root list `acc`. */
// local
function xaBeWasmCbTargets(cbs: unknown, acc: unknown): unknown {
  if ((cbs === null)) {
    return acc;
  } else {
    return xaBeWasmCbTargets(tail(cbs), cons(nth(1n, head(cbs)), acc));
  }
}

/** Map every live AIR function name in `kept` to its function code label `flbl` via `fn-lbl-map`. */
// local
function xaObjKeptFlbls(kept: unknown, flm: unknown, m: unknown): unknown {
  if ((kept === null)) {
    return m;
  } else {
    const nm = xaAirFnName(head(kept));
    const h = (flm.get(nm) ?? null);
    return xaObjKeptFlbls(tail(kept), flm, ((pairp(h) && stringp(nth(0n, h))) ? mapPut(m, nth(0n, h), true) : m));
  }
}

/**
 * Shake dead user AIR functions from entry roots (`main`/`xa-cli-main`, `top-fn`, `export-c` and `ffi-callback`
 * targets) before codegen & runtime lowering. Returns `(list shaken-lmod kept-fn-map kept-flbl-map)`.
 */
export function xaObjShakeUserLmodPair(lmod: unknown, cmod: unknown, topFn: unknown, fnLblMap: unknown, libP: unknown, exps: unknown, cbs: unknown): unknown {
  const ufns = xaAirModFuncs(lmod);
  const idx = xaBeWasmIndexFns(ufns, new Map(), new Map());
  const fnM = head(idx);
  const ufnSet = tail(idx);
  const lblRev = xaBeWasmUfnLblRev(fnLblMap, mapKeys(fnLblMap), new Map());
  const r0 = xaBeWasmCbTargets(cbs, xaBeWasmExpTargets(exps, null));
  const r1 = ((stringp(topFn) && (!((ufnSet.get(topFn) ?? null) === null))) ? cons(topFn, r0) : r0);
  const r2 = (
    al_truthy(libP)
      ? r1
      : (() => {
        const ra = ((!((ufnSet.get("xa-cli-main") ?? null) === null)) ? cons("xa-cli-main", r1) : r1);
        if ((!((ufnSet.get("main") ?? null) === null))) {
          return cons("main", ra);
        } else {
          return ra;
        }
      })()
  );
  const seen = xaBeWasmUfnReach(r2, new Map(), fnM, ufnSet, lblRev);
  const kept = xaBeWasmFilterAirFns(ufns, seen, null);
  const kflbls = xaObjKeptFlbls(kept, fnLblMap, new Map());
  return [xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), kept, xaAirModAttrs(lmod)), seen, kflbls];
}

/**
 * Shake dead user AIR functions from Wasm32 entry roots (`main`/`xa-cli-main`, `top-fn`, `export-c` targets) before
 * runtime lowering so dead user modules never pull in runtime routines, symbols, or quotes.
 */
export function xaBeWasmShakeUserLmod(lmod: unknown, cmod: unknown, topFn: unknown, fnLblMap: unknown, libP: unknown, exps: unknown): unknown {
  const ufns = xaAirModFuncs(lmod);
  const idx = xaBeWasmIndexFns(ufns, new Map(), new Map());
  const fnM = head(idx);
  const ufnSet = tail(idx);
  const lblRev = xaBeWasmUfnLblRev(fnLblMap, mapKeys(fnLblMap), new Map());
  const r0 = xaBeWasmExpTargets(exps, null);
  const r1 = (
    ((!(xaCmodXcmtops(cmod) === null)) &&
      stringp(topFn) &&
      (!((ufnSet.get(topFn) ?? null) === null)))
      ? cons(topFn, r0)
      : r0
  );
  const r2 = (al_truthy(libP) ? r1 : ((!((ufnSet.get("xa-cli-main") ?? null) === null)) ? cons("xa-cli-main", r1) : ((!((ufnSet.get("main") ?? null) === null)) ? cons("main", r1) : r1)));
  const seen = xaBeWasmUfnReach(r2, new Map(), fnM, ufnSet, lblRev);
  const kept = xaBeWasmFilterAirFns(ufns, seen, null);
  return xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), kept, xaAirModAttrs(lmod));
}

/** True when string `s` contains substring `needle`. */
// local
function xaBeWasmStrHasP(s: unknown, needle: unknown): unknown {
  return (stringp(s) && al_bool((stringFind(s, needle, 0n) >= 0n)));
}

/** Mark all optional subtypes conservatively present (used when a dynamic allocation header is seen). */
// local
function xaBeWasmCapsAllSubtypes(m: unknown): unknown {
  const __th_1 = m;
  const __th_2 = xaBeWasmMput("uses-heap", true, __th_1);
  const __th_3 = xaBeWasmMput("has-f64", true, __th_2);
  const __th_4 = xaBeWasmMput("has-f32v", true, __th_3);
  const __th_5 = xaBeWasmMput("has-f64v", true, __th_4);
  const __th_6 = xaBeWasmMput("has-i32v", true, __th_5);
  const __th_7 = xaBeWasmMput("has-i64v", true, __th_6);
  const __th_8 = xaBeWasmMput("has-u8v", true, __th_7);
  const __th_9 = xaBeWasmMput("has-f64s", true, __th_8);
  const __th_10 = xaBeWasmMput("has-i64s", true, __th_9);
  const __th_11 = xaBeWasmMput("has-slice", true, __th_10);
  const __th_12 = xaBeWasmMput("has-map", true, __th_11);
  const __th_13 = xaBeWasmMput("has-vec", true, __th_12);
  const __th_14 = xaBeWasmMput("has-big", true, __th_13);
  const __th_15 = xaBeWasmMput("has-pid", true, __th_14);
  const __th_16 = xaBeWasmMput("has-ext-bytes", true, __th_15);
  return xaBeWasmMput("has-mut-bytes", true, __th_16);
}

/** Update capability flags from an immediate `l.alloc` / `l.alloc.fill` header word. */
// local
function xaBeWasmCapsAllocHdr(opH: unknown, m: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opH), sym("imm-i"))))) {
    return xaBeWasmCapsAllSubtypes(m);
  } else {
    const sub = (xaAirVOpArg1(opH) & 248n);
    if ((sub === 24n)) {
      return mapPut(mapPut(m, "uses-heap", true), "uses-syms", true);
    } else if ((sub === 48n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-big", true);
    } else if ((sub === 56n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-f64v", true);
    } else if ((sub === 72n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-pid", true);
    } else if ((sub === 88n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-f32v", true);
    } else if ((sub === 104n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-vec", true);
    } else if ((sub === 120n)) {
      return mapPut(mapPut(mapPut(m, "uses-heap", true), "has-f64s", true), "has-f64", true);
    } else if ((sub === 136n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-i64v", true);
    } else if ((sub === 64n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-ext-bytes", true);
    } else if ((sub === 96n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-mut-bytes", true);
    } else if ((sub === 152n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-i64s", true);
    } else if ((sub === 168n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-map", true);
    } else if ((sub === 184n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-i32v", true);
    } else if ((sub === 200n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-slice", true);
    } else if ((sub === 216n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-f64", true);
    } else if ((sub === 248n)) {
      return mapPut(mapPut(m, "uses-heap", true), "has-u8v", true);
    } else {
      return mapPut(m, "uses-heap", true);
    }
  }
}

/** Update capability flags from a runtime callee or builtin-closure target name `nm`. */
// local
function xaBeWasmCapsRtName(nm: unknown, m: unknown): unknown {
  if (((!stringp(nm)) || (!(al_truthy(stringEqAt(nm, 0n, "rt_")))))) {
    return m;
  } else {
    const m0 = (
      (al_truthy(xaBeWasmRtNogcP(nm)) ||
        al_truthy(stringEqAt(nm, 0n, "rt_err_")) ||
        al_equal(nm, "rt_fatal_str") ||
        al_equal(nm, "rt_div_zero") ||
        al_equal(nm, "rt_prim_oob") ||
        al_equal(nm, "rt_sb_stack_err"))
        ? m
        : mapPut(m, "uses-heap", true)
    );
    const m1 = (
      (al_equal(nm, "rt_intern_buf") ||
        al_equal(nm, "rt_intern_buf_ptr") ||
        al_equal(nm, "rt_b_string_to_symbol") ||
        al_equal(nm, "rt_b_sym") ||
        al_equal(nm, "rt_str_range_to_sym") ||
        al_equal(nm, "rt_b_slice_to_symbol") ||
        al_truthy(xaBeWasmStrHasP(nm, "parse_lisp")) ||
        al_equal(nm, "rt_b_format_program") ||
        al_truthy(xaBeWasmStrHasP(nm, "wire_dec")))
        ? mapPut(m0, "uses-syms", true)
        : m0
    );
    const m2 = (
      (al_truthy(stringEqAt(nm, 0n, "rt_arena_")) ||
        al_equal(nm, "rt_b_pmap_vec") ||
        al_equal(nm, "rt_b_pfold") ||
        al_equal(nm, "rt_b_par_run") ||
        al_equal(nm, "rt_b_future") ||
        al_equal(nm, "rt_b_force"))
        ? mapPut(m1, "uses-arena", true)
        : m1
    );
    const m3 = (
      (al_truthy(xaBeWasmStrHasP(nm, "ffi_cleanup")) || al_truthy(xaBeWasmStrHasP(nm, "val_to_cstr")))
        ? mapPut(m2, "uses-ffi-cleanup", true)
        : m2
    );
    const m4 = (
      (al_truthy(xaBeWasmStrHasP(nm, "f64")) ||
        al_truthy(xaBeWasmStrHasP(nm, "f32")) ||
        al_truthy(xaBeWasmStrHasP(nm, "f16")) ||
        al_equal(nm, "rt_b_sys_wall_seconds") ||
        al_truthy(xaBeWasmStrHasP(nm, "parse_lisp")) ||
        al_truthy(xaBeWasmStrHasP(nm, "wire_dec")))
        ? mapPut(m3, "has-f64", true)
        : m3
    );
    const m5 = (
      (al_truthy(xaBeWasmStrHasP(nm, "f32_vec")) || al_truthy(xaBeWasmStrHasP(nm, "ext_bytes_f32")))
        ? mapPut(m4, "has-f32v", true)
        : m4
    );
    const m6 = (
      (al_truthy(xaBeWasmStrHasP(nm, "f64_vec")) ||
        al_truthy(xaBeWasmStrHasP(nm, "ext_bytes_f32_dot_batch")) ||
        al_truthy(xaBeWasmStrHasP(nm, "ext_bytes_f32_beam_search")) ||
        al_equal(nm, "rt_b_f32_vec_dot_batch") ||
        al_equal(nm, "rt_b_f32_vec_dot_rows"))
        ? mapPut(m5, "has-f64v", true)
        : m5
    );
    const m7 = (
      (al_truthy(xaBeWasmStrHasP(nm, "i32_vec")) ||
        al_truthy(xaBeWasmStrHasP(nm, "ext_bytes_f32_dot_batch")))
        ? mapPut(m6, "has-i32v", true)
        : m6
    );
    const m8 = (
      (al_truthy(xaBeWasmStrHasP(nm, "i64_vec")) ||
        al_truthy(xaBeWasmStrHasP(nm, "ext_bytes_f32_beam_search")))
        ? mapPut(m7, "has-i64v", true)
        : m7
    );
    const m9 = (
      (al_truthy(xaBeWasmStrHasP(nm, "u8_vec")) ||
        al_equal(nm, "rt_b_bytes_from_tvec") ||
        al_equal(nm, "rt_b_fd_pread_u8"))
        ? mapPut(m8, "has-u8v", true)
        : m8
    );
    const m10 = (al_truthy(xaBeWasmStrHasP(nm, "slice")) ? mapPut(m9, "has-slice", true) : m9);
    const m10b = (al_truthy(xaBeWasmStrHasP(nm, "ext_bytes")) ? mapPut(m10, "has-ext-bytes", true) : m10);
    const m10c = (al_truthy(xaBeWasmStrHasP(nm, "mut_bytes")) ? mapPut(m10b, "has-mut-bytes", true) : m10b);
    const m11 = (
      (al_truthy(xaBeWasmStrHasP(nm, "_map")) ||
        al_equal(nm, "rt_b_make_map") ||
        al_truthy(xaBeWasmStrHasP(nm, "parse_lisp")) ||
        al_truthy(xaBeWasmStrHasP(nm, "wire_dec")))
        ? mapPut(m10c, "has-map", true)
        : m10c
    );
    const m12 = (
      (al_truthy(xaBeWasmStrHasP(nm, "_vec")) ||
        al_truthy(xaBeWasmStrHasP(nm, "vecx")) ||
        al_truthy(xaBeWasmStrHasP(nm, "parse_lisp")) ||
        al_truthy(xaBeWasmStrHasP(nm, "wire_dec")))
        ? mapPut(m11, "has-vec", true)
        : m11
    );
    const m12b = (
      (al_equal(nm, "rt_b_spawn") || al_equal(nm, "rt_b_self") || al_equal(nm, "rt_b_make_pid"))
        ? mapPut(m12, "has-pid", true)
        : m12
    );
    const m13 = (al_truthy(xaBeWasmStrHasP(nm, "wire_dec")) ? xaBeWasmCapsAllSubtypes(m12b) : m12b);
    if ((al_truthy(xaBeWasmStrHasP(nm, "big")) ||
      al_equal(nm, "rt_cstr_to_num") ||
      al_equal(nm, "rt_i64_to_val") ||
      al_equal(nm, "rt_u64_to_val") ||
      al_equal(nm, "rt_w1d_u64_to_val") ||
      al_equal(nm, "rt_w1d_i64_to_val") ||
      al_equal(nm, "rt_w1d_i128_to_val") ||
      al_truthy(xaBeWasmStrHasP(nm, "rt_b_u64")) ||
      al_equal(nm, "rt_w1d_raws_at") ||
      al_equal(nm, "rt_add2") ||
      al_equal(nm, "rt_sub2") ||
      al_equal(nm, "rt_mul2") ||
      al_equal(nm, "rt_div2") ||
      al_equal(nm, "rt_mod2") ||
      al_equal(nm, "rt_add2_fold") ||
      al_equal(nm, "rt_sub2_fold") ||
      al_equal(nm, "rt_mul2_fold") ||
      al_equal(nm, "rt_neg") ||
      al_equal(nm, "rt_b_add") ||
      al_equal(nm, "rt_b_sub") ||
      al_equal(nm, "rt_b_mul") ||
      al_equal(nm, "rt_b_int") ||
      al_equal(nm, "rt_b_string_to_number") ||
      al_equal(nm, "rt_b_f64_to_int") ||
      al_equal(nm, "rt_b_f64_to_bits") ||
      al_equal(nm, "rt_b_sys_time_ns") ||
      al_equal(nm, "rt_b_bytes_u64_at") ||
      al_equal(nm, "rt_b_bytes_i64_at") ||
      al_equal(nm, "rt_b_bytes_xxh64") ||
      al_equal(nm, "rt_b_i32_vec_sum") ||
      al_equal(nm, "rt_b_i32_vec_dot") ||
      al_equal(nm, "rt_vref_i64s") ||
      al_equal(nm, "rt_ext_bytes_u64_at") ||
      al_equal(nm, "rt_ext_bytes_i64_at") ||
      al_truthy(xaBeWasmStrHasP(nm, "parse_lisp")) ||
      al_truthy(xaBeWasmStrHasP(nm, "wire_dec")) ||
      al_equal(nm, "rt_ffi_i64_to_val") ||
      al_equal(nm, "rt_ffi_u64_to_val") ||
      al_equal(nm, "rt_ffi_read_i64") ||
      al_equal(nm, "rt_ffi_read_u64_be") ||
      al_truthy(xaBeWasmStrHasP(nm, "i64_vec")))) {
      return mapPut(m13, "has-big", true);
    } else {
      return m13;
    }
  }
}

/** Push vector elements `0..i` of `v` onto worklist `wl`. */
// local
function xaBeWasmCapsPushVec(v: unknown, i: unknown, wl: unknown): unknown {
  if ((i < 0n)) {
    return wl;
  } else {
    return xaBeWasmCapsPushVec(v, al_wrap((i - 1n)), cons(al_vec_ref(v, i), wl));
  }
}

/** Push map keys and values of `mp` onto worklist `wl`. */
// local
function xaBeWasmCapsPushMap(ks: unknown, mp: unknown, wl: unknown): unknown {
  if ((ks === null)) {
    return wl;
  } else {
    const k = head(ks);
    return xaBeWasmCapsPushMap(tail(ks), mp, cons(k, cons((mp.get(k) ?? null), wl)));
  }
}

/** Recursively scan quoted/data constant payloads on worklist `wl` for floats, BigInts, symbols, vecs, and maps. */
// local
function xaBeWasmCapsScanQval(wl: unknown, m: unknown): unknown {
  if ((wl === null)) {
    return m;
  } else {
    const x = head(wl);
    const rem = tail(wl);
    if ((x === null)) {
      return xaBeWasmCapsScanQval(rem, m);
    } else if (f64p(x)) {
      return xaBeWasmCapsScanQval(rem, mapPut(m, "has-f64", true));
    } else if (numberp(x)) {
      return xaBeWasmCapsScanQval(rem, (al_truthy(xaBeA64FixnumFits(x)) ? m : mapPut(mapPut(m, "has-big", true), "uses-heap", true)));
    } else if (symbolp(x)) {
      return xaBeWasmCapsScanQval(rem, (
        al_equal(stringDowncase(al_str(x)), "t")
          ? m
          : mapPut(mapPut(m, "uses-syms", true), "uses-heap", true)
      ));
    } else if ((pairp(x) && al_eq(head(x), sym("__xa_vec_lit")))) {
      return xaBeWasmCapsScanQval(cons(tail(x), rem), mapPut(mapPut(m, "has-vec", true), "uses-heap", true));
    } else if ((pairp(x) && al_eq(head(x), sym("__xa_map_lit")))) {
      return xaBeWasmCapsScanQval(cons(tail(x), rem), mapPut(mapPut(m, "has-map", true), "uses-heap", true));
    } else if (pairp(x)) {
      return xaBeWasmCapsScanQval(cons(head(x), cons(tail(x), rem)), mapPut(m, "uses-heap", true));
    } else if (vecp(x)) {
      return xaBeWasmCapsScanQval(xaBeWasmCapsPushVec(x, al_wrap((al_len(x) - 1n)), rem), mapPut(mapPut(mapPut(m, "has-vec", true), "uses-syms", true), "uses-heap", true));
    } else if (mapp(x)) {
      return xaBeWasmCapsScanQval(xaBeWasmCapsPushMap(mapKeys(x), x, rem), mapPut(mapPut(mapPut(m, "has-map", true), "uses-syms", true), "uses-heap", true));
    } else {
      return xaBeWasmCapsScanQval(rem, m);
    }
  }
}

/** Update capability flags from an `imm-data` label looked up in `dm` (scanning vector/map/pair payloads recursively). */
// local
function xaBeWasmCapsDataLbl(lbl: unknown, dm: unknown, m: unknown): unknown {
  const e = ((dm === null) ? null : (dm.get(lbl) ?? null));
  if ((e === null)) {
    return m;
  } else {
    const kd = nth(0n, e);
    const pl = nth(1n, e);
    if (al_equal(kd, "symbol")) {
      return mapPut(mapPut(m, "uses-syms", true), "uses-heap", true);
    } else if (al_equal(kd, "bigint")) {
      return mapPut(mapPut(m, "has-big", true), "uses-heap", true);
    } else if (al_equal(kd, "f64")) {
      return mapPut(m, "has-f64", true);
    } else if (al_equal(kd, "u8-vec")) {
      return mapPut(m, "has-u8v", true);
    } else if (al_equal(kd, "i32-vec")) {
      return mapPut(m, "has-i32v", true);
    } else if (al_equal(kd, "i64-vec")) {
      return mapPut(m, "has-i64v", true);
    } else if (al_equal(kd, "map")) {
      return xaBeWasmCapsScanQval([pl], mapPut(mapPut(mapPut(m, "has-map", true), "uses-syms", true), "uses-heap", true));
    } else if (al_equal(kd, "vec")) {
      return xaBeWasmCapsScanQval([pl], mapPut(mapPut(mapPut(m, "has-vec", true), "uses-syms", true), "uses-heap", true));
    } else if (al_equal(kd, "pair")) {
      return xaBeWasmCapsScanQval([pl], mapPut(m, "uses-heap", true));
    } else {
      return m;
    }
  }
}

/** Update capability flags from one operand list `ops` (`const-p` true only for `h.const` where `imm-sym`/`imm-i` are values). */
// local
function xaBeWasmCapsOps(ops: unknown, dm: unknown, constP: unknown, m: unknown): unknown {
  if ((ops === null)) {
    return m;
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    const a1 = xaAirVOpArg1(op);
    const m1 = ((al_truthy(constP) && al_eq(tg, sym("imm-sym"))) ? (
      al_equal(stringDowncase(al_str(a1)), "t")
        ? m
        : mapPut(mapPut(m, "uses-syms", true), "uses-heap", true)
    ) : (al_eq(tg, sym("imm-f")) ? mapPut(m, "has-f64", true) : ((al_truthy(constP) &&
      al_eq(tg, sym("imm-i")) &&
      numberp(a1) &&
      (!f64p(a1)) &&
      (!al_truthy(xaBeA64FixnumFits(a1)))) ? mapPut(mapPut(m, "has-big", true), "uses-heap", true) : (al_eq(tg, sym("imm-data")) ? xaBeWasmCapsDataLbl(a1, dm, m) : m))));
    return xaBeWasmCapsOps(tail(ops), dm, constP, m1);
  }
}

/** Scan instructions `i..n-1` of a user AIR block updating capability flags `m`. */
// local
function xaBeWasmCapsInsts(insts: unknown, i: unknown, n: unknown, dm: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const m1 = xaBeWasmCapsOps(args, dm, al_equal(op, "h.const"), m);
    const m2 = ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) ? xaBeWasmCapsRtName(xaAirVCalleeName(args), m1) : ((al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill")) ? xaBeWasmCapsAllocHdr(nth(1n, args), m1) : (al_equal(op, "h.clo.new") ? (() => {
      const m1b = ((xaListLen(args) > 1n) ? mapPut(m1, "uses-heap", true) : m1);
      const bi = xaBuiltinInfo(xaAirVCalleeName(args));
      if ((bi === null)) {
        return m1b;
      } else {
        return xaBeWasmCapsRtName(nth(1n, bi), m1b);
      }
    })() : ((al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit")) ? mapPut(mapPut(m1, "uses-arena", true), "uses-heap", true) : ((al_equal(op, "call.clo") || al_equal(op, "h.mv.call")) ? mapPut(m1, "uses-heap", true) : m1)))));
    return xaBeWasmCapsInsts(insts, al_wrap((i + 1n)), n, dm, m2);
  }
}

/** Scan all blocks and terminators of one user AIR function updating capability flags `m`. */
// local
function xaBeWasmCapsBlks(blks: unknown, bi: unknown, nb: unknown, dm: unknown, m: unknown): unknown {
  if ((bi >= nb)) {
    return m;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const insts = xaAirBlkInsts(b);
    const m1 = xaBeWasmCapsInsts(insts, 0n, xaAirVNinsts(insts), dm, m);
    const tm = xaAirBlkTerm(b);
    const op = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const args = ((tm === null) ? null : xaAirTermArgs(tm));
    const m2 = xaBeWasmCapsOps(args, dm, null, m1);
    const m3 = (
      (al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt"))
        ? xaBeWasmCapsRtName(xaAirVCalleeName(args), m2)
        : m2
    );
    return xaBeWasmCapsBlks(blks, al_wrap((bi + 1n)), nb, dm, m3);
  }
}

/** Scan all user functions `fns` for capability flags. */
// local
function xaBeWasmCapsFns(fns: unknown, dm: unknown, m: unknown): unknown {
  if ((fns === null)) {
    return m;
  } else {
    const blks = xaAirFnBlocks(head(fns));
    return xaBeWasmCapsFns(tail(fns), dm, xaBeWasmCapsBlks(blks, 0n, xaAirVNblks(blks), dm, m));
  }
}

/** Update capability flags from export-c parameter types (which allocate strings/f64/BigInts on entry). */
// local
function xaBeWasmCapsExpParams(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const ty = al_str(tail(head(ps)));
    const m1 = ((al_equal(ty, "f64") || al_equal(ty, "f32")) ? mapPut(mapPut(m, "has-f64", true), "uses-heap", true) : ((al_equal(ty, "i64") || al_equal(ty, "u64") || al_equal(ty, "int")) ? mapPut(mapPut(m, "has-big", true), "uses-heap", true) : ((al_equal(ty, "c-str") || al_equal(ty, "c-bytes")) ? mapPut(m, "uses-heap", true) : (al_equal(ty, "c-mut-bytes") ? mapPut(mapPut(mapPut(m, "uses-heap", true), "uses-ffi-cleanup", true), "has-mut-bytes", true) : m))));
    return xaBeWasmCapsExpParams(tail(ps), m1);
  }
}

/** Update capability flags across all export-c descriptors `exps`. */
// local
function xaBeWasmCapsExps(exps: unknown, m: unknown): unknown {
  if ((exps === null)) {
    return m;
  } else {
    return xaBeWasmCapsExps(tail(exps), xaBeWasmCapsExpParams(xaFfiExpParams(head(exps)), m));
  }
}

/** Update capability flags from all referenced builtin-closure target names `flbls`. */
// local
function xaBeWasmCapsFlbls(flbls: unknown, m: unknown): unknown {
  if ((flbls === null)) {
    return m;
  } else {
    return xaBeWasmCapsFlbls(tail(flbls), xaBeWasmCapsRtName(head(flbls), m));
  }
}

/** Update capability flags from extern-c return types (host imports returning f64/f32/i64/u64 can introduce floats/BigInts). */
// local
function xaBeWasmCapsExts(exts: unknown, m: unknown): unknown {
  if ((exts === null)) {
    return m;
  } else {
    const rt = al_str(xaFfiExtRet(head(exts)));
    const m1 = ((al_equal(rt, "f64") || al_equal(rt, "f32")) ? mapPut(mapPut(m, "has-f64", true), "uses-heap", true) : ((al_equal(rt, "i64") || al_equal(rt, "u64") || al_equal(rt, "int")) ? mapPut(mapPut(m, "has-big", true), "uses-heap", true) : m));
    return xaBeWasmCapsExts(tail(exts), m1);
  }
}

/** Compute closed-world capability and constructible-subtype flags for a shaken wasm32 user module. */
export function xaBeWasmAnalyzeCaps(lmod: unknown, dm: unknown, exps: unknown, exts: unknown, bcloFlbls: unknown): unknown {
  const m0 = (pairp(exts) ? xaBeWasmCapsExts(exts, mapPut(new Map(), "uses-ffi-cleanup", true)) : new Map());
  const m1 = xaBeWasmCapsExps(exps, m0);
  const m2 = xaBeWasmCapsFlbls(bcloFlbls, m1);
  const m3 = xaBeWasmCapsFns(xaAirModFuncs(lmod), dm, m2);
  if (al_truthy((m3.get("uses-syms") ?? null))) {
    return mapPut(m3, "uses-heap", true);
  } else {
    return m3;
  }
}

/** Scan compiled record bodies for referenced `xsym_*`, `xbig_*`, and `xq_*` data labels into set `m`. */
// local
function xaBeWasmRecDataLbls(rev: unknown, m: unknown): unknown {
  if ((rev === null)) {
    return m;
  } else {
    const x = head(rev);
    return xaBeWasmRecDataLbls(tail(rev), (
      (pairp(x) && (al_eq(head(x), sym("a32")) || al_eq(head(x), sym("a64"))))
        ? mapPut(m, nth(1n, x), true)
        : m
    ));
  }
}

/** Collect referenced data labels across a list of compiled function records. */
// local
function xaBeWasmRecsDataLbls(recs: unknown, m: unknown): unknown {
  if ((recs === null)) {
    return m;
  } else {
    return xaBeWasmRecsDataLbls(tail(recs), xaBeWasmRecDataLbls(nth(4n, head(recs)), m));
  }
}

/** Filter `(id . val)` entries to those whose `<pfx><id>` label appears in `ref`. */
// local
function xaBeWasmFilterIdEnts(ents: unknown, pfx: unknown, mod: unknown, ref: unknown, acc: unknown): unknown {
  if ((ents === null)) {
    return reverse(acc);
  } else {
    const ent = head(ents);
    const lbl = xaObjSym(pfx, head(ent), mod);
    return xaBeWasmFilterIdEnts(tail(ents), pfx, mod, ref, (((ref.get(lbl) ?? null) === null) ? acc : cons(ent, acc)));
  }
}

/** Collect symbol and BigInt labels needed by quoted literal `qv` onto set `ref`. */
// local
function xaBeWasmQuoteRefs(qv: unknown, mod: unknown, ref: unknown): unknown {
  if ((qv === null)) {
    return ref;
  } else if (symbolp(qv)) {
    const low = stringDowncase(al_str(qv));
    if (al_equal(low, "t")) {
      return ref;
    } else {
      const hit = xaSbGet(low, xaCmodXcmsyms(mod));
      if ((hit === null)) {
        return ref;
      } else {
        return mapPut(ref, xaObjSym("xsym_", tail(hit), mod), true);
      }
    }
  } else if ((numberp(qv) && (!f64p(qv)) && (!al_truthy(xaBeA64FixnumFits(qv))))) {
    const hit = xaSbGet(numberToString(qv), xaCmodXcmbigs(mod));
    if ((hit === null)) {
      return ref;
    } else {
      return mapPut(ref, xaObjSym("xbig_", tail(hit), mod), true);
    }
  } else if (pairp(qv)) {
    return xaBeWasmQuoteRefsList(qv, mod, ref);
  } else {
    return ref;
  }
}

/** Collect symbol and BigInt labels across a quoted list spine (including dotted tails). */
// local
function xaBeWasmQuoteRefsList(xs: unknown, mod: unknown, ref: unknown): unknown {
  if ((xs === null)) {
    return ref;
  } else if (pairp(xs)) {
    return xaBeWasmQuoteRefsList(tail(xs), mod, xaBeWasmQuoteRefs(head(xs), mod, ref));
  } else {
    return xaBeWasmQuoteRefs(xs, mod, ref);
  }
}

/** Collect symbol and BigInt labels across all live quotes `quos`. */
// local
function xaBeWasmQuotesRefs(quos: unknown, mod: unknown, ref: unknown): unknown {
  if ((quos === null)) {
    return ref;
  } else {
    return xaBeWasmQuotesRefs(tail(quos), mod, xaBeWasmQuoteRefs(tail(head(quos)), mod, ref));
  }
}

/**
 * Generate compact `xa_init_program`: loops over packed symbol/BigInt blobs and initializes only live quotes/tops.
 * Records `(live-syms live-bigs live-quos has-init)` in `mc3`; returns `(cons record mc3)`.
 */
export function xaBeWasmGenInitProgramDiet(topFn: unknown, recs: unknown, mc0: unknown): unknown {
  const ref0 = xaBeWasmRecsDataLbls(recs, new Map());
  const cm0 = (mc0.get("cmod") ?? null);
  const lquos = xaBeWasmFilterIdEnts(reverse(xaCmodXcmquos(cm0)), "xq_", cm0, ref0, null);
  const mc = xaBeWasmQInternAll(lquos, mc0);
  const cm = (mc.get("cmod") ?? null);
  const ref1 = xaBeWasmQuotesRefs(lquos, cm, ref0);
  const lsyms = xaBeWasmFilterIdEnts(reverse(xaCmodXcmsymord(cm)), "xsym_", cm, ref1, null);
  const lbigs = xaBeWasmFilterIdEnts(reverse(xaCmodXcmbigord(cm)), "xbig_", cm, ref1, null);
  const hasTop = (al_bool((!(xaCmodXcmtops(cm) === null))) && al_bool((!(xaBeWasmFnInfo(topFn, mc) === null))));
  const nsyms = xaListLen(lsyms);
  const nbigs = xaListLen(lbigs);
  const emptyP = (
    al_bool((nsyms === 0n)) &&
    (al_bool((nbigs === 0n)) && (al_bool((lquos === null)) && al_bool((!al_truthy(hasTop)))))
  );
  if (al_truthy(emptyP)) {
    return cons(
      ["xa_init_program", null, null, null, null],
      (() => {
        const __th_1 = mc;
        const __th_2 = xaBeWasmMput("live-syms", null, __th_1);
        const __th_3 = xaBeWasmMput("live-bigs", null, __th_2);
        const __th_4 = xaBeWasmMput("live-quos", null, __th_3);
        return xaBeWasmMput("has-init", null, __th_4);
      })()
    );
  } else {
    const qsr = xaBeWasmQsBuild(lquos, mc);
    const equos = nth(0n, qsr);
    const qbss = nth(1n, qsr);
    const qdata = nth(2n, qsr);
    const qnc = nth(3n, qsr);
    const qnr = nth(4n, qsr);
    const mc1 = nth(5n, qsr);
    const needQ = pairp(equos);
    const nslots = (al_truthy(needQ) ? xaBeWasmQNeedSlots(equos) : 0n);
    const _chk = (al_truthy(needQ) ? xaBeWasmQCheckCap(nslots, mc1) : true);
    const fx = (al_truthy(needQ) ? xaBeWasmGenFx(0n, nslots) : null);
    const a0 = (al_truthy(needQ) ? xaBeWasmPro(fx, mc1, null) : null);
    const a1 = (
      (nsyms === 0n)
        ? a0
        : (() => {
          const __th_1 = a0;
          const __th_2 = xaBeWasmAddr64("xa_wasm_sym_slots_start", 0n, __th_1);
          const __th_3 = xaObjWasmI64Const(nsyms, __th_2);
          const __th_4 = xaBeWasmAddr64("xa_wasm_sym_blob", 0n, __th_3);
          return xaObjWasmCall(xaBeWasmFidx("rt_init_syms_wasm", mc1), __th_4);
        })()
    );
    const a2 = (
      (nbigs === 0n)
        ? a1
        : (() => {
          const __th_1 = a1;
          const __th_2 = xaBeWasmAddr64("xa_wasm_big_slots_start", 0n, __th_1);
          const __th_3 = xaObjWasmI64Const(nbigs, __th_2);
          const __th_4 = xaBeWasmAddr64("xa_wasm_big_blob", 0n, __th_3);
          return xaObjWasmCall(xaBeWasmFidx("rt_init_bigs_wasm", mc1), __th_4);
        })()
    );
    const a2q = (
      (qnc === 0n)
        ? a2
        : (() => {
          const __th_1 = a2;
          const __th_2 = xaBeWasmAddr32("xa_qs_cells", 0n, __th_1);
          const __th_3 = xaBeWasmAddr32("xqp_all", 0n, __th_2);
          const __th_4 = xaObjWasmI32Const(qnc, __th_3);
          const __th_5 = xaBeWasmAddr32("xa_qs_src", 0n, __th_4);
          const __th_6 = xaBeWasmAddr32("xa_qs_roots", 0n, __th_5);
          const __th_7 = xaObjWasmI32Const(qnr, __th_6);
          return xaObjWasmCall(xaBeWasmFidx("rt_wasm_qs_unpack", mc1), __th_7);
        })()
    );
    const r3 = (al_truthy(needQ) ? xaBeWasmInitQuotes(equos, fx, mc1, a2q) : cons(a2q, mc1));
    const mc3 = tail(r3);
    const a4 = (
      al_truthy(hasTop)
        ? (() => {
          const a = xaObjWasmCall(xaBeWasmFidx(topFn, mc3), head(r3));
          const info = xaBeWasmFnInfo(topFn, mc3);
          if ((xaBeWasmInfoRvt(info) === null)) {
            return a;
          } else {
            return xaObjWasmDrop(xaBeWasmCallLegacy(info, a));
          }
        })()
        : head(r3)
    );
    const a5 = (al_truthy(needQ) ? xaBeWasmEpi(fx, mc3, a4) : a4);
    return cons(
      ["xa_init_program", null, null, (al_truthy(needQ) ? xaBeWasmGenLocals() : null), a5],
      (() => {
        const __th_1 = mc3;
        const __th_2 = xaBeWasmMput("live-syms", lsyms, __th_1);
        const __th_3 = xaBeWasmMput("live-bigs", lbigs, __th_2);
        const __th_4 = xaBeWasmMput("live-quos", lquos, __th_3);
        const __th_5 = xaBeWasmMput("qs-bss", qbss, __th_4);
        const __th_6 = xaBeWasmMput("qs-data", qdata, __th_5);
        return xaBeWasmMput("has-init", true, __th_6);
      })()
    );
  }
}

/** Wrap integer `v` to signed two's-complement width of AIR type `ty` (`0`/`1` for `b1`), or nil for other types. */
// local
function xaBeWasmPconstWrap(v: unknown, ty: unknown): unknown {
  if (al_equal(ty, "b1")) {
    if ((al_mod(v, 2n) === 0n)) {
      return 0n;
    } else {
      return 1n;
    }
  } else if (al_equal(ty, "i8")) {
    const u = al_mod(v, 256n);
    if ((u >= 128n)) {
      return (u - 256n);
    } else {
      return u;
    }
  } else if (al_equal(ty, "i16")) {
    const u = al_mod(v, 65536n);
    if ((u >= 32768n)) {
      return (u - 65536n);
    } else {
      return u;
    }
  } else if (al_equal(ty, "i32")) {
    const u = al_mod(v, 4294967296n);
    if ((u >= 2147483648n)) {
      return (u - 4294967296n);
    } else {
      return u;
    }
  } else if ((al_equal(ty, "i64") || al_equal(ty, "ptr") || al_equal(ty, "val"))) {
    return xaObjWasmNormI64(v);
  } else {
    return null;
  }
}

/** AIR type name of operand `op` using function value table `valtbl`. */
// local
function xaBeWasmPconstOpty(op: unknown, valtbl: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    return xaBeWasmVty(xaAirVOpArg1(op), valtbl);
  } else {
    return xaBeWasmTyname(xaAirVOpType(op, null));
  }
}

/** Look up signed 64-bit integer constant value of operand `op` under known-constant map `cm`, or nil. */
// local
function xaBeWasmPconstOf(op: unknown, cm: unknown): unknown {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("imm-i"))) {
    const v = xaAirVOpArg1(op);
    if (numberp(v)) {
      return xaObjWasmNormI64(v);
    } else {
      return null;
    }
  } else if (al_eq(tg, sym("var"))) {
    return (cm.get(xaAirVOpArg1(op)) ?? null);
  } else {
    return null;
  }
}

/** Constant-fold binary integer ALU (width-wrapped) and full signed i64 compare ops under Wasm32/AIR semantics. */
// local
function xaBeWasmPconstBin(op: unknown, ins: unknown, args: unknown, cm: unknown): unknown {
  const a = xaBeWasmPconstOf(nth(0n, args), cm);
  const b = xaBeWasmPconstOf(nth(1n, args), cm);
  const dt = xaBeWasmTyname(xaAirVDstType(head(xaAirInstDsts(ins))));
  const cmpP = (
    al_equal(op, "l.eq") ||
    (
      al_equal(op, "l.ne") ||
      (
        al_equal(op, "l.lt") ||
        (al_equal(op, "l.le") || (al_equal(op, "l.gt") || al_equal(op, "l.ge")))
      )
    )
  );
  if ((al_equal(op, "l.and") && ((numberp(a) && (a === 0n)) || (numberp(b) && (b === 0n))))) {
    return 0n;
  } else if ((al_equal(op, "l.or") &&
    al_equal(dt, "b1") &&
    ((numberp(a) && (!(xaObjWasmNormI32(a) === 0n))) ||
      (numberp(b) && (!(xaObjWasmNormI32(b) === 0n)))))) {
    return 1n;
  } else if (((!numberp(a)) || (!numberp(b)))) {
    return null;
  } else if (al_truthy(cmpP)) {
    const wa = xaObjWasmNormI64(a);
    const wb = xaObjWasmNormI64(b);
    if (al_equal(op, "l.eq")) {
      if ((wa === wb)) {
        return 1n;
      } else {
        return 0n;
      }
    } else if (al_equal(op, "l.ne")) {
      if ((!(wa === wb))) {
        return 1n;
      } else {
        return 0n;
      }
    } else if (al_equal(op, "l.lt")) {
      if ((wa < wb)) {
        return 1n;
      } else {
        return 0n;
      }
    } else if (al_equal(op, "l.le")) {
      if ((wa <= wb)) {
        return 1n;
      } else {
        return 0n;
      }
    } else if (al_equal(op, "l.gt")) {
      if ((wa > wb)) {
        return 1n;
      } else {
        return 0n;
      }
    } else {
      if ((wa >= wb)) {
        return 1n;
      } else {
        return 0n;
      }
    }
  } else if (al_equal(dt, "b1")) {
    const ba = xaObjWasmNormI32(a);
    const bb = xaObjWasmNormI32(b);
    if (al_equal(op, "l.and")) {
      return xaObjWasmNormI32((ba & bb));
    } else if (al_equal(op, "l.or")) {
      return xaObjWasmNormI32((ba | bb));
    } else if (al_equal(op, "l.xor")) {
      return xaObjWasmNormI32((ba ^ bb));
    } else {
      return null;
    }
  } else {
    const wa = xaBeWasmPconstWrap(a, dt);
    const wb = xaBeWasmPconstWrap(b, dt);
    if (((wa === null) || (wb === null))) {
      return null;
    } else if (al_equal(op, "l.add")) {
      return xaBeWasmPconstWrap((wa + wb), dt);
    } else if (al_equal(op, "l.sub")) {
      return xaBeWasmPconstWrap((wa - wb), dt);
    } else if ((al_equal(op, "l.and") && al_truthy(xaBeA64FixnumFits(wa)) && al_truthy(xaBeA64FixnumFits(wb)))) {
      return xaBeWasmPconstWrap((wa & wb), dt);
    } else if ((al_equal(op, "l.or") && al_truthy(xaBeA64FixnumFits(wa)) && al_truthy(xaBeA64FixnumFits(wb)))) {
      return xaBeWasmPconstWrap((wa | wb), dt);
    } else if ((al_equal(op, "l.xor") && al_truthy(xaBeA64FixnumFits(wa)) && al_truthy(xaBeA64FixnumFits(wb)))) {
      return xaBeWasmPconstWrap((wa ^ wb), dt);
    } else {
      return null;
    }
  }
}

/** Evaluate a constant-foldable Wasm32 instruction under `cm` (TC[base]=4096, TC[sandbox]=0, cpu.has=0); returns int or nil. */
// local
function xaBeWasmPconstInst(ins: unknown, cm: unknown, valtbl: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  if (al_equal(op, "l.tc.load")) {
    const ty = xaBeWasmImmType(args);
    const rem = ((ty === null) ? args : tail(args));
    const sn = xaAirVTcSlotName(head(rem));
    if (pairp(tail(rem))) {
      return null;
    } else if (al_equal(sn, "base")) {
      return 4096n;
    } else if (al_equal(sn, "sandbox")) {
      return 0n;
    } else {
      return null;
    }
  } else if (al_equal(op, "l.cpu.has")) {
    return 0n;
  } else if ((al_equal(op, "l.load") ||
    al_equal(op, "l.load.imm") ||
    al_equal(op, "l.load.acq") ||
    al_equal(op, "l.load.sc"))) {
    const ty = xaBeWasmImmType(args);
    const rem = ((ty === null) ? args : tail(args));
    const ba = xaBeWasmPconstOf(nth(0n, rem), cm);
    const oa = (pairp(tail(rem)) ? xaBeWasmPconstOf(nth(1n, rem), cm) : 0n);
    if ((numberp(ba) && numberp(oa) && (xaObjWasmNormI64((ba + oa)) === 4416n))) {
      return 0n;
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.i64.to.ptr") || al_equal(op, "l.ptr.to.i64") || al_equal(op, "h.refine"))) {
    return xaBeWasmPconstOf(head(args), cm);
  } else if ((al_equal(op, "l.zext") || al_equal(op, "l.sext") || al_equal(op, "l.trunc"))) {
    const ty = xaBeWasmImmType(args);
    const src = ((ty === null) ? head(args) : nth(1n, args));
    const v = xaBeWasmPconstOf(src, cm);
    const dt = xaBeWasmTyname(xaAirVDstType(head(xaAirInstDsts(ins))));
    const sty = xaBeWasmPconstOpty(src, valtbl);
    if ((!numberp(v))) {
      return null;
    } else if ((v === 0n)) {
      return 0n;
    } else if ((al_equal(op, "l.sext") && al_equal(sty, "b1"))) {
      if ((v === 1n)) {
        return -1n;
      } else {
        return null;
      }
    } else if ((v === 1n)) {
      return xaBeWasmPconstWrap(1n, dt);
    } else {
      return null;
    }
  } else if (al_equal(op, "l.not")) {
    const d = head(xaAirInstDsts(ins));
    const dt = xaBeWasmTyname(xaAirVDstType(d));
    const v = xaBeWasmPconstOf(head(args), cm);
    if ((al_equal(dt, "b1") && numberp(v))) {
      if ((v === 0n)) {
        return 1n;
      } else {
        return 0n;
      }
    } else {
      return null;
    }
  } else if (al_equal(op, "l.select")) {
    const c = xaBeWasmPconstOf(nth(0n, args), cm);
    if (numberp(c)) {
      const v = xaBeWasmPconstOf(((c === 0n) ? nth(2n, args) : nth(1n, args)), cm);
      if (numberp(v)) {
        return xaBeWasmPconstWrap(v, xaBeWasmTyname(xaAirVDstType(head(xaAirInstDsts(ins)))));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge"))) {
    return xaBeWasmPconstBin(op, ins, args, cm);
  } else {
    return null;
  }
}

/** Scan instructions `i..n-1` of a block, recording constant results into `cm`. */
// local
function xaBeWasmPconstInsts(insts: unknown, i: unknown, n: unknown, cm: unknown, valtbl: unknown): unknown {
  if ((i >= n)) {
    return cm;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const ds = xaAirInstDsts(ins);
    const v = ((pairp(ds) && (tail(ds) === null)) ? xaBeWasmPconstInst(ins, cm, valtbl) : null);
    return xaBeWasmPconstInsts(insts, al_wrap((i + 1n)), n, ((v === null) ? cm : mapPut(cm, xaAirVDstName(head(ds)), v)), valtbl);
  }
}

/** Collect known Wasm32 constants across all blocks of a function (instruction defs only, never block params). */
// local
function xaBeWasmPconstBlks(blks: unknown, bi: unknown, nb: unknown, cm: unknown, valtbl: unknown): unknown {
  if ((bi >= nb)) {
    return cm;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, bi));
    return xaBeWasmPconstBlks(blks, al_wrap((bi + 1n)), nb, xaBeWasmPconstInsts(insts, 0n, xaAirVNinsts(insts), cm, valtbl), valtbl);
  }
}

/** Fold constant `br` terminators to `jump` across blocks `bi..nb-1`; returns `(cons blocks-rev folded-p)`. */
// local
function xaBeWasmPruneFoldBlks(blks: unknown, bi: unknown, nb: unknown, cm: unknown, acc: unknown, folded: unknown): unknown {
  if ((bi >= nb)) {
    return cons(acc, folded);
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const tm = xaAirBlkTerm(b);
    if (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "br"))) {
      const args = xaAirTermArgs(tm);
      const cv = xaBeWasmPconstOf(nth(0n, args), cm);
      if (numberp(cv)) {
        const tgt = ((cv === 0n) ? nth(2n, args) : nth(1n, args));
        const ntm = xaAirMkTerm("jump", [tgt], null, xaAirTermAttrs(tm));
        const nb1 = xaAirMkBlk(
          xaAirBlkId(b),
          xaAirBlkName(b),
          xaAirBlkParams(b),
          xaAirBlkInsts(b),
          ntm,
          xaAirBlkAttrs(b)
        );
        return xaBeWasmPruneFoldBlks(blks, al_wrap((bi + 1n)), nb, cm, cons(nb1, acc), true);
      } else {
        return xaBeWasmPruneFoldBlks(blks, al_wrap((bi + 1n)), nb, cm, cons(b, acc), folded);
      }
    } else {
      return xaBeWasmPruneFoldBlks(blks, al_wrap((bi + 1n)), nb, cm, cons(b, acc), folded);
    }
  }
}

/** Index block list by block name. */
// local
function xaBeWasmPruneBlkMap(blks: unknown, m: unknown): unknown {
  if ((blks === null)) {
    return m;
  } else {
    return xaBeWasmPruneBlkMap(tail(blks), mapPut(m, xaAirBlkName(head(blks)), head(blks)));
  }
}

/** BFS marking every block name reachable from `wl`. */
// local
function xaBeWasmPruneReach(wl: unknown, seen: unknown, bmap: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else if ((!((seen.get(head(wl)) ?? null) === null))) {
    return xaBeWasmPruneReach(tail(wl), seen, bmap);
  } else {
    const b = (bmap.get(head(wl)) ?? null);
    const succs = ((b === null) ? null : xaBeWasmTermSuccs(xaAirBlkTerm(b)));
    return xaBeWasmPruneReach(xaRevPrepend(succs, tail(wl)), mapPut(seen, head(wl), true), bmap);
  }
}

/** Filter block list to those present in `seen`, preserving original order. */
// local
function xaBeWasmPruneKeepBlks(blks: unknown, seen: unknown, acc: unknown): unknown {
  if ((blks === null)) {
    return reverse(acc);
  } else {
    const b = head(blks);
    return xaBeWasmPruneKeepBlks(tail(blks), seen, (((seen.get(xaAirBlkName(b)) ?? null) === null) ? acc : cons(b, acc)));
  }
}

/** True when an instruction is pure and safe to delete if its single result has zero uses. */
// local
function xaBeWasmPruneDceOpP(ins: unknown, cm: unknown, valtbl: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  if ((al_equal(op, "l.tc.load") ||
    al_equal(op, "l.cpu.has") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge") ||
    al_equal(op, "l.not") ||
    al_equal(op, "l.neg") ||
    al_equal(op, "l.select") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.i64.to.ptr") ||
    al_equal(op, "l.ptr.to.i64") ||
    al_equal(op, "l.val.bits") ||
    al_equal(op, "l.val.from.i64") ||
    al_equal(op, "h.refine") ||
    al_equal(op, "h.const"))) {
    return true;
  } else if ((al_equal(op, "l.load") ||
    al_equal(op, "l.load.imm") ||
    al_equal(op, "l.load.acq") ||
    al_equal(op, "l.load.sc"))) {
    return al_bool((!(xaBeWasmPconstInst(ins, cm, valtbl) === null)));
  } else {
    return null;
  }
}

/** Drop dead pure instructions in one block whose single destination has zero uses in `uses`. */
// local
function xaBeWasmPruneDceInsts(insts: unknown, i: unknown, n: unknown, uses: unknown, cm: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const ds = xaAirInstDsts(ins);
    const dropP = (
      pairp(ds)
        ? (
          (tail(ds) === null)
            ? (
              ((uses.get(xaAirVDstName(head(ds))) ?? null) === null)
                ? xaBeWasmPruneDceOpP(ins, cm, valtbl)
                : null
            )
            : null
        )
        : null
    );
    return xaBeWasmPruneDceInsts(insts, al_wrap((i + 1n)), n, uses, cm, valtbl, (al_truthy(dropP) ? acc : cons(ins, acc)));
  }
}

/** Run one DCE sweep across block list `blks`. */
// local
function xaBeWasmPruneDcePass(blks: unknown, uses: unknown, cm: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((blks === null)) {
    return reverse(acc);
  } else {
    const b = head(blks);
    const insts = xaAirBlkInsts(b);
    const ni = xaBeWasmPruneDceInsts(insts, 0n, xaAirVNinsts(insts), uses, cm, valtbl, null);
    const nb1 = xaAirMkBlk(
      xaAirBlkId(b),
      xaAirBlkName(b),
      xaAirBlkParams(b),
      xaAirListToVec(ni),
      xaAirBlkTerm(b),
      xaAirBlkAttrs(b)
    );
    return xaBeWasmPruneDcePass(tail(blks), uses, cm, valtbl, cons(nb1, acc));
  }
}

/** Prune Wasm32 dead sandbox (`TC[320] == 0`) and CPU-feature (`l.cpu.has == 0`) branches and unreachable blocks. */
export function xaBeWasmPruneFn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blks);
  const valtbl = xaAirFnValtbl(fn);
  if ((nb <= 0n)) {
    return fn;
  } else {
    const cm = xaBeWasmPconstBlks(blks, 0n, nb, new Map(), valtbl);
    const fr = ((al_len(cm) === 0n) ? cons(null, null) : xaBeWasmPruneFoldBlks(blks, 0n, nb, cm, null, null));
    if ((!al_truthy(tail(fr)))) {
      return fn;
    } else {
      const blks1 = reverse(head(fr));
      const bmap = xaBeWasmPruneBlkMap(blks1, new Map());
      const seen = xaBeWasmPruneReach([xaAirBlkName(head(blks1))], new Map(), bmap);
      const kept = xaBeWasmPruneKeepBlks(blks1, seen, null);
      const v1 = xaAirListToVec(kept);
      const u1 = xaBeWasmKconstUses(v1, 0n, xaAirVNblks(v1), new Map());
      const k2 = xaBeWasmPruneDcePass(kept, u1, cm, valtbl, null);
      const v2 = xaAirListToVec(k2);
      const u2 = xaBeWasmKconstUses(v2, 0n, xaAirVNblks(v2), new Map());
      const k3 = xaBeWasmPruneDcePass(k2, u2, cm, valtbl, null);
      return xaAirMkFn(
        xaAirFnName(fn),
        xaAirFnParams(fn),
        xaAirFnRets(fn),
        xaAirFnEffects(fn),
        xaAirFnCaps(fn),
        xaAirListToVec(k3),
        valtbl,
        xaAirFnValord(fn),
        xaAirFnBlkidx(fn),
        xaAirFnAttrs(fn)
      );
    }
  }
}

/** True when `ins` is a zero-temp, pure, non-trapping single-result op safe to tree inline at its sole same-block use. */
// local
function xaBeWasmTreeableOpP(op: unknown): unknown {
  return xaBeWasmStrCase(
    op,
    ("l.add"(
      "l.sub",
      "l.mul",
      "l.and",
      "l.or",
      "l.xor",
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
      "l.shl",
      "l.shr",
      "l.sar",
      "l.not",
      "l.neg",
      "l.clz",
      "l.ctz",
      "l.popcnt",
      "l.zext",
      "l.sext",
      "l.trunc",
      "l.bitcast",
      "l.fadd",
      "l.fsub",
      "l.fmul",
      "l.fdiv",
      "l.fsqrt",
      "l.ffloor",
      "l.fceil",
      "l.ftrunc",
      "l.cvt.f64.i64",
      "l.cvt.f32.f64",
      "l.cvt.f64.f32",
      "l.tag",
      "l.addr",
      "l.fix.word",
      "l.val.bits",
      "l.ptr.to.i64",
      "l.i64.to.ptr",
      "l.val.from.i64",
      "h.refine",
      "l.select",
      "l.rotr32",
      "l.alloca",
      "l.sym.addr",
      "v.add",
      "v.sub",
      "v.mul",
      "v.div",
      "v.sqrt",
      "v.min",
      "v.max",
      "v.and",
      "v.or",
      "v.xor",
      "v.cmpeq",
      "v.cmpgt"
    ))(true),
    else_(null)
  );
}

/** Exclude multi-eval SIMD expansions (`v.mul` on `i8`, `v.min`/`v.max` on `i64`) from expression treeing. */
// local
function xaBeWasmTreeableInstP(op: unknown, dty: unknown): unknown {
  return (
    al_truthy(xaBeWasmTreeableOpP(op))
      ? (
        al_bool((!(al_equal(op, "v.mul") && pairp(dty) && al_equal(al_str(nth(1n, dty)), "i8")))) &&
        al_bool((!((al_equal(op, "v.min") || al_equal(op, "v.max")) &&
          pairp(dty) &&
          al_equal(al_str(nth(1n, dty)), "i64"))))
      )
      : null
  );
}

/** True when an instruction is a safepoint barrier for expression treeing. */
// local
function xaBeWasmTreeBarrierP(op: unknown): unknown {
  return (
    al_equal(op, "call") ||
    (
      al_equal(op, "call.u") ||
      (
        al_equal(op, "call.rt") ||
        (
          al_equal(op, "call.clo") ||
          (
            al_equal(op, "h.mv.call") ||
            (
              al_equal(op, "call.ext") ||
              (
                al_equal(op, "call.ext.raw") ||
                (
                  al_equal(op, "h.clo.new") ||
                  (
                    al_equal(op, "l.alloc") ||
                    (
                      al_equal(op, "l.alloc.fill") ||
                      (al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit"))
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

/** True when an instruction evaluates operands AFTER an embedded safepoint (bump epoch before recording its uses). */
// local
function xaBeWasmTreePreBarrierP(op: unknown): unknown {
  return (
    al_equal(op, "l.alloc") ||
    (al_equal(op, "l.alloc.fill") || (al_equal(op, "h.clo.new") || al_equal(op, "h.arena.exit")))
  );
}

/** Record variable uses `vs` occurring in block `bi` at safepoint epoch `ep` onto `(list ucnt ublk uep)`. */
// local
function xaBeWasmTreeRecUses(vs: unknown, bi: unknown, ep: unknown, st: unknown): unknown {
  if ((vs === null)) {
    return st;
  } else {
    const v = head(vs);
    const uc = nth(0n, st);
    const c = (uc.get(v) ?? null);
    return xaBeWasmTreeRecUses(tail(vs), bi, ep, [
      mapPut(uc, v, ((c === null) ? 1n : al_wrap((c + 1n)))),
      mapPut(nth(1n, st), v, bi),
      mapPut(nth(2n, st), v, ep)
    ]);
  }
}

/** True when lowering evaluates `op`'s operands multiple times (disqualifying their producers from expression treeing). */
// local
function xaBeWasmTreeMultievalP(op: unknown): unknown {
  return (
    al_equal(op, "v.fma") ||
    (
      al_equal(op, "v.f16.widen") ||
      (
        al_equal(op, "v.f16.narrow") ||
        (
          al_equal(op, "v.sdot") ||
          (al_equal(op, "v.reduce") || (al_equal(op, "l.fmin") || al_equal(op, "l.fmax")))
        )
      )
    )
  );
}

/** Scan instructions `i..n-1` of block `bi`, recording treeable defs and safepoint-epoch uses. */
// local
function xaBeWasmTreeScanInsts(insts: unknown, i: unknown, n: unknown, bi: unknown, ep: unknown, ust: unknown, dst: unknown): unknown {
  if ((i >= n)) {
    return [ep, ust, dst];
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ep0 = (al_truthy(xaBeWasmTreePreBarrierP(op)) ? al_wrap((ep + 1n)) : ep);
    const avs = xaBeWasmOpsVars(xaAirInstArgs(ins), null);
    const ust0 = xaBeWasmTreeRecUses(avs, bi, ep0, ust);
    const ust1 = (al_truthy(xaBeWasmTreeMultievalP(op)) ? xaBeWasmTreeRecUses(avs, bi, ep0, ust0) : ust0);
    const ep1 = (al_truthy(xaBeWasmTreeBarrierP(op)) ? al_wrap((ep0 + 1n)) : ep0);
    const ds = xaAirInstDsts(ins);
    const dst1 = (
      (pairp(ds) &&
        (tail(ds) === null) &&
        al_truthy(xaBeWasmTreeableInstP(op, xaAirVDstType(head(ds)))) &&
        (!(al_equal(op, "l.fix.word") &&
          (!(xaAirVGetAttr(xaAirInstAttrs(ins), "tag0") === null)) &&
          (!(al_truthy(xaBeA64AttrFlagP(xaAirInstAttrs(ins), "tag0")))))))
        ? (() => {
          const nm = xaAirVDstName(head(ds));
          return [mapPut(nth(0n, dst), nm, bi), mapPut(nth(1n, dst), nm, ep1), mapPut(nth(2n, dst), nm, ins)];
        })()
        : dst
    );
    return xaBeWasmTreeScanInsts(insts, al_wrap((i + 1n)), n, bi, ep1, ust1, dst1);
  }
}

/** Scan all blocks for single-use same-block same-epoch treeable expressions. */
// local
function xaBeWasmTreeScanBlks(blks: unknown, bi: unknown, nb: unknown, ust: unknown, dst: unknown): unknown {
  if ((bi >= nb)) {
    return cons(ust, dst);
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const insts = xaAirBlkInsts(b);
    const r = xaBeWasmTreeScanInsts(insts, 0n, xaAirVNinsts(insts), bi, 0n, ust, dst);
    const tm = xaAirBlkTerm(b);
    const ep = nth(0n, r);
    const ust1 = (
      (tm === null)
        ? nth(1n, r)
        : (() => {
          const op = al_str(xaAirTermOp(tm));
          const args = xaAirTermArgs(tm);
          const u0 = xaBeWasmTreeRecUses(xaBeWasmOpsVars(args, null), bi, ep, nth(1n, r));
          if ((al_equal(op, "switch") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var")))) {
            return xaBeWasmTreeRecUses([xaAirVOpArg1(head(args))], bi, ep, u0);
          } else {
            return u0;
          }
        })()
    );
    return xaBeWasmTreeScanBlks(blks, al_wrap((bi + 1n)), nb, ust1, nth(2n, r));
  }
}

/** Filter candidate defs `ks` to valid treed instructions `(name -> ins)`. */
// local
function xaBeWasmTreeSelect(ks: unknown, ucnt: unknown, ublk: unknown, uep: unknown, dblk: unknown, dep: unknown, dins: unknown, kc: unknown, srm: unknown, slots: unknown, out: unknown): unknown {
  if ((ks === null)) {
    return out;
  } else {
    const k = head(ks);
    const ok = (
      al_equal((ucnt.get(k) ?? null), 1n) &&
      (
        al_equal((dblk.get(k) ?? null), (ublk.get(k) ?? null)) &&
        (
          al_equal((dep.get(k) ?? null), (uep.get(k) ?? null)) &&
          (
            al_bool(((kc.get(k) ?? null) === null)) &&
            (al_bool(((srm.get(k) ?? null) === null)) && al_bool(((slots.get(k) ?? null) === null)))
          )
        )
      )
    );
    return xaBeWasmTreeSelect(tail(ks), ucnt, ublk, uep, dblk, dep, dins, kc, srm, slots, (al_truthy(ok) ? mapPut(out, k, (dins.get(k) ?? null)) : out));
  }
}

/** Build intra-block single-use pure expression tree map `(ssa-name -> inst)` for `xa-be-wasm-mk-fx`. */
export function xaBeWasmBuildTrees(blks: unknown, nb: unknown, kc: unknown, srm: unknown, slots: unknown): unknown {
  const sc = xaBeWasmTreeScanBlks(blks, 0n, nb, [new Map(), new Map(), new Map()], [new Map(), new Map(), new Map()]);
  const ust = head(sc);
  const dst = tail(sc);
  return xaBeWasmTreeSelect(mapKeys(nth(2n, dst)), nth(0n, ust), nth(1n, ust), nth(2n, ust), nth(0n, dst), nth(1n, dst), nth(2n, dst), kc, srm, slots, new Map());
}

/** Return the treed defining instruction of SSA name `nm`, or nil. */
export function xaBeWasmTreeOf(nm: unknown, fx: unknown): unknown {
  const tm = (fx.get("tree") ?? null);
  if ((tm === null)) {
    return null;
  } else {
    return (tm.get(nm) ?? null);
  }
}

/** Match a treed `l.shl`/`l.shr` half of a 64-bit rotate (`(list kind x k)` with `1 <= k <= 63`), else nil. */
// local
function xaBeWasmRotHalf(opnd: unknown, fx: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const tr = xaBeWasmTreeOf(xaAirVOpArg1(opnd), fx);
    if ((tr === null)) {
      return null;
    } else {
      const op = al_str(xaAirInstOp(tr));
      const args = xaAirInstArgs(tr);
      const ds = xaAirInstDsts(tr);
      if (((al_equal(op, "l.shl") || al_equal(op, "l.shr")) &&
        pairp(ds) &&
        al_equal(xaBeWasmTyname(xaAirVDstType(head(ds))), "i64") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
        numberp(xaAirVOpArg1(nth(1n, args))) &&
        (xaAirVOpArg1(nth(1n, args)) >= 1n) &&
        (xaAirVOpArg1(nth(1n, args)) <= 63n))) {
        return [(al_equal(op, "l.shl") ? sym("shl") : sym("shr")), head(args), xaAirVOpArg1(nth(1n, args))];
      } else {
        return null;
      }
    }
  }
}

/** Match `(l.or|l.xor|l.add (l.shl x k) (l.shr x (64-k)))` over treed shift halves, returning `(x . k)` or nil. */
// local
function xaBeWasmRotlPair(op64: unknown, a0: unknown, a1: unknown, fx: unknown): unknown {
  if ((!((op64 === 132n) || (op64 === 133n) || (op64 === 124n)))) {
    return null;
  } else {
    const h0 = xaBeWasmRotHalf(a0, fx);
    const h1 = ((h0 === null) ? null : xaBeWasmRotHalf(a1, fx));
    if (((!(h1 === null)) &&
      (!(al_eq(head(h0), head(h1)))) &&
      al_equal(nth(1n, h0), nth(1n, h1)) &&
      (al_wrap((nth(2n, h0) + nth(2n, h1))) === 64n))) {
      return cons(nth(1n, h0), nth(2n, (al_eq(head(h0), sym("shl")) ? h0 : h1)));
    } else {
      return null;
    }
  }
}

/** Tail-recursively verify every leaf in worklist `wl` is a treed `l.zext (imm-type "i64") b1` over `l.and`. */
// local
function xaBeWasmZextB1WlP(wl: unknown, fx: unknown, rem: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else if ((rem <= 0n)) {
    return null;
  } else {
    const opnd = head(wl);
    const rest = tail(wl);
    if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
      return null;
    } else {
      const tr = xaBeWasmTreeOf(xaAirVOpArg1(opnd), fx);
      if ((tr === null)) {
        return null;
      } else {
        const op = al_str(xaAirInstOp(tr));
        const as = xaAirInstArgs(tr);
        if ((al_equal(op, "l.zext") &&
          (xaListLen(as) === 2n) &&
          al_equal(xaBeWasmOpty(nth(1n, as), fx), "b1"))) {
          return xaBeWasmZextB1WlP(rest, fx, al_wrap((rem - 1n)));
        } else if ((al_equal(op, "l.and") && (xaListLen(as) === 2n))) {
          return xaBeWasmZextB1WlP(cons(nth(0n, as), cons(nth(1n, as), rest)), fx, al_wrap((rem - 1n)));
        } else {
          return null;
        }
      }
    }
  }
}

/** Tail-recursively flatten treed `l.zext b1` / `l.and` conjunction into its `b1` leaf operands (left-to-right). */
// local
function xaBeWasmZextB1Leaves(wl: unknown, fx: unknown, acc: unknown): unknown {
  if ((wl === null)) {
    return reverse(acc);
  } else {
    const opnd = head(wl);
    const rest = tail(wl);
    const tr = xaBeWasmTreeOf(xaAirVOpArg1(opnd), fx);
    const op = al_str(xaAirInstOp(tr));
    const as = xaAirInstArgs(tr);
    if (al_equal(op, "l.zext")) {
      return xaBeWasmZextB1Leaves(rest, fx, cons(nth(1n, as), acc));
    } else {
      return xaBeWasmZextB1Leaves(cons(nth(0n, as), cons(nth(1n, as), rest)), fx, acc);
    }
  }
}

/** Emit `b1` leaf operands combined with `i32.and` onto `acc`, leaving an `i32` 0/1 result on stack. */
// local
function xaBeWasmEmitB1AndI32(bs: unknown, firstP: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return cons(acc, mc);
  } else {
    const r = xaBeWasmOp(head(bs), 127n, null, fx, mc, acc);
    const a1 = (al_truthy(firstP) ? head(r) : cons(113n, head(r)));
    return xaBeWasmEmitB1AndI32(tail(bs), null, fx, tail(r), a1);
  }
}

/** Push a binary integer ALU expression onto the Wasm stack (peepholes `i64.rotl`, `i32.and` of `zext b1`, `& 0xffffffff`, `+ 0`, `- 0`). */
export function xaBeWasmPushAlu(ins: unknown, op64: unknown, op32: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const d = head(xaAirInstDsts(ins));
  const dt = xaBeWasmTyname(xaAirVDstType(d));
  const b1p = al_equal(dt, "b1");
  const args = xaAirInstArgs(ins);
  const a0 = nth(0n, args);
  const a1 = nth(1n, args);
  const rot = (al_equal(dt, "i64") ? xaBeWasmRotlPair(op64, a0, a1, fx) : null);
  if (al_truthy(b1p)) {
    const r = xaBeWasmOp2(args, 127n, fx, mc, acc);
    return [cons(op32, head(r)), tail(r), 127n];
  } else if ((!(rot === null))) {
    const r = xaBeWasmOp(head(rot), 126n, null, fx, mc, acc);
    return [cons(137n, xaObjWasmI64Const(tail(rot), head(r))), tail(r), 126n];
  } else if ((al_equal(dt, "i64") && (op64 === 131n) && al_truthy(xaBeWasmZextB1WlP([a0, a1], fx, 16n)))) {
    const bs = xaBeWasmZextB1Leaves([a0, a1], fx, null);
    const r = xaBeWasmEmitB1AndI32(bs, true, fx, mc, acc);
    return [cons(173n, head(r)), tail(r), 126n];
  } else if (((op64 === 131n) && al_eq(xaAirVOpTag(a1), sym("imm-i")) && (xaAirVOpArg1(a1) === 4294967295n))) {
    const r = xaBeWasmOp(a0, 126n, null, fx, mc, acc);
    return [xaBeWasmWrap(dt, cons(173n, cons(167n, head(r)))), tail(r), 126n];
  } else if (((op64 === 131n) && al_eq(xaAirVOpTag(a0), sym("imm-i")) && (xaAirVOpArg1(a0) === 4294967295n))) {
    const r = xaBeWasmOp(a1, 126n, null, fx, mc, acc);
    return [xaBeWasmWrap(dt, cons(173n, cons(167n, head(r)))), tail(r), 126n];
  } else if ((al_equal(dt, "i64") &&
    ((op64 === 124n) || (op64 === 125n)) &&
    al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
    (xaAirVOpArg1(a1) === 0n))) {
    const r = xaBeWasmOp(a0, 126n, null, fx, mc, acc);
    return [head(r), tail(r), 126n];
  } else if ((al_equal(dt, "i64") &&
    (op64 === 124n) &&
    al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
    (xaAirVOpArg1(a0) === 0n))) {
    const r = xaBeWasmOp(a1, 126n, null, fx, mc, acc);
    return [head(r), tail(r), 126n];
  } else {
    const r = xaBeWasmOp2(args, 126n, fx, mc, acc);
    return [xaBeWasmWrap(dt, cons(op64, head(r))), tail(r), 126n];
  }
}

/**
 * Match a single 16-byte `v.load`/`v.store` whose offset is affine in `iv-nm` (`(l.add iv k)`), recording its
 * instruction key in `nth 5` (`skip`) so `xa-be-wasm-emit-vmem` emits an unchecked `v128.load`/`v128.store`.
 */
export function xaBeWasmLhMatchV128(ins: unknown, ii: unknown, bi: unknown, isBody: unknown, ivNm: unknown, defs: unknown, hpm: unknown, invMap: unknown, valtbl: unknown, aff: unknown, sar3: unknown, cands: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const v128Ok = (
    al_equal(op, "v.load")
      ? (pairp(xaAirInstDsts(ins)) ? xaBeWasmV128TyP(xaAirVDstType(head(xaAirInstDsts(ins)))) : null)
      : ((xaListLen(args) >= 4n) ? xaBeWasmV128TyP(xaAirVOpType(nth(3n, args), valtbl)) : null)
  );
  if (((!al_truthy(v128Ok)) || (xaListLen(args) < 3n))) {
    return null;
  } else {
    const bop = nth(1n, args);
    const oop = nth(2n, args);
    if ((!(al_eq(xaAirVOpTag(bop), sym("var")) && al_eq(xaAirVOpTag(oop), sym("var"))))) {
      return null;
    } else {
      const bsym = xaAirVOpArg1(bop);
      const bnm = al_str(bsym);
      const onm = al_str(xaAirVOpArg1(oop));
      const m0 = xaBeWasmLhMatchIdx(onm, 1n, 0n, ivNm, aff, sar3);
      if (((!(m0 === null)) && al_truthy(xaBeWasmLhInvP(bnm, defs, hpm, invMap)))) {
        const sh = head(m0);
        const k = tail(m0);
        const e = (k + 16n);
        const key = al_wrap((al_wrap((bi * 4294967296n)) + ii));
        const ck = (bnm + (bytesByte(0n) + ("1:" + al_str(sh))));
        const prev = (cands.get(ck) ?? null);
        const ent = (
          (prev === null)
            ? [bsym, 1n, sh, k, e, [key], isBody, null]
            : [
              bsym,
              1n,
              sh,
              ((k < nth(3n, prev)) ? k : nth(3n, prev)),
              ((e > nth(4n, prev)) ? e : nth(4n, prev)),
              cons(key, nth(5n, prev)),
              al_or(nth(6n, prev), () => isBody),
              nth(7n, prev)
            ]
        );
        return mapPut(cands, ck, ent);
      } else {
        return null;
      }
    }
  }
}

/** True when scalar-only FFI type `ty` is an unboxed integer/bool (never calls `rt_ffi_box_f64` heap allocator). */
// local
function xaBeWasmMcuIntTyP(ty: unknown): unknown {
  const s = al_str(ty);
  return (
    al_equal(s, "i64") ||
    (
      al_equal(s, "int") ||
      (al_equal(s, "u64") || (al_equal(s, "i32") || (al_equal(s, "u32") || al_equal(s, "bool"))))
    )
  );
}

/** True when every runtime FFI marshaler possibly called by `xa-be-wasm-gen-export-mcu` is itself proven `nogc` (zero heap allocation). */
export function xaBeWasmMcuMarshalsNogcP(nogc: unknown, mc: unknown): unknown {
  return (
    (
      al_bool((xaBeWasmFnInfo("rt_ffi_i64_to_val", mc) === null)) ||
      al_bool((!((nogc.get("rt_ffi_i64_to_val") ?? null) === null)))
    ) &&
    (
      (
        al_bool((xaBeWasmFnInfo("rt_ffi_u64_to_val", mc) === null)) ||
        al_bool((!((nogc.get("rt_ffi_u64_to_val") ?? null) === null)))
      ) &&
      (
        (
          al_bool((xaBeWasmFnInfo("rt_ffi_bool_to_val", mc) === null)) ||
          al_bool((!((nogc.get("rt_ffi_bool_to_val") ?? null) === null)))
        ) &&
        (
          al_bool((xaBeWasmFnInfo("rt_ffi_val_to_i64", mc) === null)) ||
          al_bool((!((nogc.get("rt_ffi_val_to_i64") ?? null) === null)))
        )
      )
    )
  );
}

/** True when export `d` has only non-allocating integer/bool params and scalar/void return. */
export function xaBeWasmExpNogcIntP(d: unknown): unknown {
  const rt = al_str(xaFfiExpRet(d));
  return (
    al_truthy(xaBeWasmMcuIntParamsOkP(xaFfiExpParams(d)))
      ? (al_equal(rt, "void") ? true : xaBeWasmMcuScalarTyP(rt))
      : null
  );
}

// local
function xaBeWasmMcuIntParamsOkP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(xaBeWasmMcuIntTyP(tail(head(ps))))) {
    return xaBeWasmMcuIntParamsOkP(tail(ps));
  } else {
    return null;
  }
}

/** True when scalar-only FFI type `ty` needs no host-memory exchange pointer (`alien_wasm_alloc`). */
// local
function xaBeWasmMcuScalarTyP(ty: unknown): unknown {
  const s = al_str(ty);
  return al_or(xaBeWasmMcuIntTyP(s), () => (al_equal(s, "f64") || al_equal(s, "f32")));
}

/** True when every export parameter in `ps` is pure scalar (no `c-ptr`, `c-str`, `c-bytes`). */
// local
function xaBeWasmMcuParamsOkP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(xaBeWasmMcuScalarTyP(tail(head(ps))))) {
    return xaBeWasmMcuParamsOkP(tail(ps));
  } else {
    return null;
  }
}

/** True when every export in `exps` uses only scalar params and scalar/void return. */
export function xaBeWasmExpsScalarOnlyP(exps: unknown): unknown {
  if ((exps === null)) {
    return true;
  } else {
    const d = head(exps);
    const rt = al_str(xaFfiExpRet(d));
    if ((al_truthy(xaBeWasmMcuParamsOkP(xaFfiExpParams(d))) &&
      (al_equal(rt, "void") || al_truthy(xaBeWasmMcuScalarTyP(rt))))) {
      return xaBeWasmExpsScalarOnlyP(tail(exps));
    } else {
      return null;
    }
  }
}

/** Verify all instructions `i..n-1` of a block never touch a TC slot >= 4096 nor `rt_wasm_ffi_*`. */
// local
function xaBeWasmMcuInstsOkP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if (al_equal(op, "l.tc.addr")) {
      return null;
    } else if ((al_equal(op, "l.tc.load") || al_equal(op, "l.tc.store"))) {
      const a0 = (pairp(args) ? head(args) : null);
      const sinfo = (
        ((!(a0 === null)) && al_eq(xaAirVOpTag(a0), sym("imm-sym")))
          ? xaAirTcSlotInfo(al_str(xaAirVOpArg1(a0)))
          : null
      );
      if ((pairp(sinfo) &&
        numberp(nth(0n, sinfo)) &&
        (nth(0n, sinfo) >= 0n) &&
        (al_wrap((nth(0n, sinfo) + 8n)) <= 4096n))) {
        return xaBeWasmMcuInstsOkP(insts, al_wrap((i + 1n)), n);
      } else {
        return null;
      }
    } else if (((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) &&
      al_truthy((() => {
        const cn = xaAirVCalleeName(args);
        return (
          stringp(cn) &&
          (
            al_equal(cn, "rt_wasm_ffi_alloc") ||
            (
              al_equal(cn, "rt_wasm_ffi_free") ||
              (al_equal(cn, "rt_wasm_ffi_grow") || al_equal(cn, "rt_wasm_ffi_take"))
            )
          )
        );
      })()))) {
      return null;
    } else {
      return xaBeWasmMcuInstsOkP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Verify all blocks `bi..nb-1` of a function obey the compact 4 KiB TC & zero-FFI-alloc invariant. */
// local
function xaBeWasmMcuBlksOkP(blks: unknown, bi: unknown, nb: unknown): unknown {
  if ((bi >= nb)) {
    return true;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, bi));
    if (al_truthy(xaBeWasmMcuInstsOkP(insts, 0n, xaAirVNinsts(insts)))) {
      return xaBeWasmMcuBlksOkP(blks, al_wrap((bi + 1n)), nb);
    } else {
      return null;
    }
  }
}

/** Verify every AIR-L function in `fns` never touches TC offset >= 4096 nor `rt_wasm_ffi_*`. */
export function xaBeWasmFnsNoHighTcP(fns: unknown): unknown {
  if ((fns === null)) {
    return true;
  } else {
    const blks = xaAirFnBlocks(head(fns));
    if (al_truthy(xaBeWasmMcuBlksOkP(blks, 0n, xaAirVNblks(blks)))) {
      return xaBeWasmFnsNoHighTcP(tail(fns));
    } else {
      return null;
    }
  }
}

/**
 * Pre-RT MCU candidate gate: explicit `--wasm-embedded` `--lib` module (keeps ordinary `--wasm-compact` FFI arena intact)
 * with zero heap/syms/arena/ffi-cleanup/imports and scalar-only exports.
 */
export function xaBeWasmMcuCandP(td: unknown, libP: unknown, caps: unknown, exps: unknown, exts: unknown, bcloFlbls: unknown, ufns: unknown): unknown {
  const wo = nth(8n, td);
  return (
    al_truthy(libP)
      ? (
        pairp(exps)
          ? (
            (!(wo === null))
              ? (
                (!((wo.get("compact") ?? null) === null))
                  ? (
                    (!((wo.get("no-eh") ?? null) === null))
                      ? (
                        (!((wo.get("no-simd") ?? null) === null))
                          ? (
                            (!((wo.get("no-tail-call") ?? null) === null))
                              ? (
                                (!((wo.get("strip") ?? null) === null))
                                  ? (
                                    al_equal((wo.get("min-pages") ?? null), 1n)
                                      ? (
                                        ((wo.get("stack-kib") ?? null) === null)
                                          ? (
                                            ((caps.get("uses-heap") ?? null) === null)
                                              ? (
                                                ((caps.get("uses-syms") ?? null) === null)
                                                  ? (
                                                    ((caps.get("uses-arena") ?? null) === null)
                                                      ? (
                                                        ((caps.get("uses-ffi-cleanup") ?? null) === null)
                                                          ? (
                                                            (exts === null)
                                                              ? (
                                                                (bcloFlbls === null)
                                                                  ? (al_truthy(xaBeWasmExpsScalarOnlyP(exps)) ? xaBeWasmFnsNoHighTcP(ufns) : null)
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
}

/** Context-aware lowest shadow-stack address (8 KiB in 1-page MCU zero-GC mode, 135168 otherwise). */
export function xaBeWasmShadowLoMc(mc: unknown): unknown {
  if (al_truthy((mc.get("mcu-nogc") ?? null))) {
    return 8192n;
  } else {
    return xaBeWasmShadowLo();
  }
}

/** Context-aware soft shadow-stack limit (12 KiB in 1-page MCU zero-GC mode, 200704 otherwise). */
export function xaBeWasmShadowSoftMc(mc: unknown): unknown {
  if (al_truthy((mc.get("mcu-nogc") ?? null))) {
    return 12288n;
  } else {
    return xaBeWasmShadowSoft();
  }
}

/** Inline 61-bit fixnum tagging for scalar MCU export-c params (zero call on the hot path; exact `rt_ffi_*` slow path on overflow). */
// local
function xaBeWasmMcuFfiInFast(i: unknown, ty: unknown, mc: unknown, acc: unknown): unknown {
  const s = al_str(ty);
  if ((al_equal(s, "i64") || al_equal(s, "int"))) {
    return xaBeWasmAsm(
      acc,
      lget(i),
      i64(1152921504606846976n),
      op(124n),
      i64(61n),
      op(136n),
      op(80n),
      if_(126n),
      lget(i),
      i64(3n),
      op(134n),
      else_(),
      lget(i),
      callFn("rt_ffi_i64_to_val", mc),
      end()
    );
  } else if (al_equal(s, "u64")) {
    return xaBeWasmAsm(
      acc,
      lget(i),
      i64(60n),
      op(136n),
      op(80n),
      if_(126n),
      lget(i),
      i64(3n),
      op(134n),
      else_(),
      lget(i),
      callFn("rt_ffi_u64_to_val", mc),
      end()
    );
  } else if (al_equal(s, "i32")) {
    return xaBeWasmAsm(acc, lget(i), op(172n), i64(3n), op(134n));
  } else if (al_equal(s, "u32")) {
    return xaBeWasmAsm(acc, lget(i), op(173n), i64(3n), op(134n));
  } else {
    return xaBeWasmFfiIn(ty, mc, xaObjWasmLocalGet(i, acc));
  }
}

/** Directly marshal scalar export-c params `i..` onto the Wasm operand stack (no shadow-stack frame, for nogc MCU exports). */
export function xaBeWasmMcuExpParams(ps: unknown, i: unknown, mc: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xaBeWasmMcuExpParams(tail(ps), al_wrap((i + 1n)), mc, xaBeWasmMcuFfiInFast(i, tail(head(ps)), mc, acc));
  }
}

/** Inline fixnum return unboxing for `i64`/`int` MCU exports using scratch i64 local `rloc` (falls back to `rt_ffi_val_to_i64`). */
// local
function xaBeWasmMcuFfiOutFast(ret: unknown, rloc: unknown, mc: unknown, acc: unknown): unknown {
  const s = al_str(ret);
  if ((al_equal(s, "i64") || al_equal(s, "int"))) {
    return xaBeWasmAsm(
      acc,
      ltee(rloc),
      i64(7n),
      op(131n),
      op(80n),
      if_(126n),
      lget(rloc),
      i64(3n),
      op(135n),
      else_(),
      lget(rloc),
      callFn("rt_ffi_val_to_i64", mc),
      end()
    );
  } else {
    return xaBeWasmFfiOut(ret, mc, acc);
  }
}

/** Refresh bounds-check globals during `__wasm_rt_init` in 1-page MCU mode so hot exports skip `memory.size`. */
export function xaBeWasmInitSyncMemlim(mc: unknown, acc: unknown): unknown {
  if (al_truthy((mc.get("mcu-nogc") ?? null))) {
    return xaBeWasmAsm(acc, callFn("rt_wasm_sync_memlim", mc));
  } else {
    return acc;
  }
}

/**
 * Emit a compact zero-frame export-c wrapper for `mcu-nogc` + `--wasm-no-eh` when `afn` is `nogc`.
 * Uses a single cold-path branch for init/reset/lasterr-clear and inline 61-bit fixnum marshaling (zero runtime calls on hot path).
 */
export function xaBeWasmGenExportMcu(csym: unknown, pvts: unknown, rvt: unknown, ps: unknown, info: unknown, ret: unknown, mc: unknown): unknown {
  const wlm = (mc.get("wleaf-map") ?? null);
  const wle = (
    ((!(wlm === null)) && (((mc.get("caps") ?? null).get("has-big") ?? null) === null))
      ? (wlm.get(csym) ?? null)
      : null
  );
  if ((!(wle === null))) {
    return xaBeWasmGenExportLeaf(csym, pvts, rvt, ps, wle, ret, mc);
  } else {
    const rloc = xaListLen(pvts);
    const needRloc = (() => {
      const s = al_str(ret);
      return (al_equal(s, "i64") || al_equal(s, "int"));
    })();
    const call0 = xaObjWasmCall(nth(0n, info), xaBeWasmMcuExpParams(ps, 0n, mc, null));
    const call = (
      (xaBeWasmInfoRvt(info) === null)
        ? xaObjWasmI64Const(7n, call0)
        : xaBeWasmConv(xaBeWasmInfoRvt(info), 126n, xaBeWasmCallLegacy(info, call0))
    );
    const wo = (mc.get("wo") ?? null);
    const fixed1P = (al_bool((!(wo === null))) && al_equal((wo.get("max-pages") ?? null), 1n));
    const le = xaBeWasmLasterr(mc);
    const scr24 = (xaBeWasmScratch(mc) + 24n);
    const a0 = xaBeWasmAsm(
      null,
      gget(xaBeWasmGInited()),
      i32(2n),
      op(115n),
      gget(xaBeWasmGAct()),
      op(114n),
      gget(xaBeWasmGLeafErr()),
      i64(0n),
      op(82n),
      op(114n),
      i32(le),
      mem(45n, 0n, 0n),
      op(114n),
      i32(scr24),
      mem(40n, 2n, 0n),
      op(114n),
      if_(64n),
      gget(xaBeWasmGAct()),
      if_(64n),
      callFn("rt_wasm_reset_state", mc),
      end(),
      i32(1n),
      gset(xaBeWasmGAct()),
      gget(xaBeWasmGInited()),
      i32(2n),
      op(72n),
      if_(64n),
      callFn("__wasm_rt_init", mc),
      end(),
      i32(le),
      i32(0n),
      mem(58n, 0n, 0n),
      i32(scr24),
      i32(0n),
      mem(54n, 2n, 0n),
      i32(2n),
      gset(xaBeWasmGInited()),
      i64(0n),
      gset(xaBeWasmGLeafErr()),
      end(),
      i32(1n),
      gset(xaBeWasmGAct())
    );
    const a1 = (al_truthy(fixed1P) ? a0 : xaBeWasmAsm(a0, callFn("rt_wasm_sync_memlim", mc)));
    const a2 = xaBeWasmAsm(a1, xaBeWasmAccAppend(call), xaBeWasmMcuFfiOutFast(ret, rloc, mc), xaBeWasmLeave());
    return [csym, pvts, ((rvt === null) ? null : [rvt]), (al_truthy(needRloc) ? [126n] : null), a2];
  }
}

/**
 * Match one pure 1-inst `l.lt`/`l.eq`/`l.ne` decision node on `scrut` (`i64`) in `blk`.
 * Returns `(list kind scrut key tref eref)` where `kind` is `'lt` or `'eq`, or nil.
 */
// local
function xaBeWasmDtMatchBlk(blk: unknown, b: unknown, scrut: unknown, fdef: unknown, valtbl: unknown, singleP: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const ni = al_len(insts);
  const tm = xaAirBlkTerm(blk);
  const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  const ta = ((tm === null) ? null : xaAirTermArgs(tm));
  if ((!(al_equal(top, "br") &&
    (xaListLen(ta) === 3n) &&
    al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, ta)), sym("blk-ref")) &&
    al_eq(xaAirVOpTag(nth(2n, ta)), sym("blk-ref")) &&
    al_truthy((al_truthy(singleP) ? al_bool((ni === 1n)) : al_bool((ni >= 1n))))))) {
    return null;
  } else {
    const cn = xaAirVOpArg1(nth(0n, ta));
    const ci = (al_truthy(singleP) ? al_vec_ref(insts, 0n) : (fdef.get(cn) ?? null));
    const ds = ((ci === null) ? null : xaAirInstDsts(ci));
    const dstOk = (
      al_bool((!al_truthy(singleP))) ||
      (pairp(ds) && (al_bool((tail(ds) === null)) && al_equal(xaAirVDstName(head(ds)), cn)))
    );
    const cop = (((ci === null) || (!al_truthy(dstOk))) ? "" : al_str(xaAirInstOp(ci)));
    const as = (((ci === null) || (!al_truthy(dstOk))) ? null : xaAirInstArgs(ci));
    if ((al_equal(cop, "l.lt") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      ((scrut === null) || al_equal(xaAirVOpArg1(nth(0n, as)), scrut)) &&
      al_truthy(xaAirOptLAfS60P(xaAirVOpArg1(nth(1n, as)))) &&
      al_equal(al_str(xaAirVOpType(nth(0n, as), valtbl)), "i64") &&
      (nth(2n, nth(1n, ta)) === null) &&
      (nth(2n, nth(2n, ta)) === null))) {
      return [sym("lt"), xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as)), nth(1n, ta), nth(2n, ta)];
    } else if (((al_equal(cop, "l.eq") || al_equal(cop, "l.ne")) &&
      (xaListLen(as) === 2n) &&
      (nth(2n, nth(1n, ta)) === null) &&
      (nth(2n, nth(2n, ta)) === null))) {
      const vi = xaAirOptLAfVarImm(as);
      if (((!(vi === null)) &&
        ((scrut === null) || al_equal(head(vi), scrut)) &&
        al_truthy(xaAirOptLAfS60P(tail(vi))) &&
        al_equal(al_str(xaAirVOpType([sym("var"), head(vi)], valtbl)), "i64"))) {
        if (al_equal(cop, "l.eq")) {
          return [sym("eq"), head(vi), tail(vi), nth(1n, ta), nth(2n, ta)];
        } else {
          return [sym("eq"), head(vi), tail(vi), nth(2n, ta), nth(1n, ta)];
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Tail-recursively walk internal single-pred decision-tree blocks `wl` (items `(list nid lo hi)`) on `scrut`,
 * enforcing that every `l.eq` arm key lies strictly within the `[lo, hi]` interval implied by dominating `l.lt` edges.
 */
// local
function xaBeWasmDtWalk(wl: unknown, scrut: unknown, blks: unknown, blkidx: unknown, ic: unknown, fdef: unknown, vt: unknown, ublk: unknown, dref: unknown, arms: unknown, keys: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    if ((dref === null)) {
      return null;
    } else {
      return [arms, dref, seen];
    }
  } else {
    const it = head(wl);
    const rest = tail(wl);
    const nid = nth(0n, it);
    const lo = nth(1n, it);
    const hi = nth(2n, it);
    if (((nid === 0n) ||
      seen.has(nid) ||
      (!((ic.get(nid) ?? null) === 1n)) ||
      ((!(lo === null)) && (!(hi === null)) && (lo > hi)))) {
      return null;
    } else {
      const blk = al_vec_ref(blks, nid);
      if ((!(xaAirBlkParams(blk) === null))) {
        return null;
      } else {
        const m = xaBeWasmDtMatchBlk(blk, nid, scrut, fdef, vt, true);
        if ((m === null)) {
          return null;
        } else {
          const ds = xaAirInstDsts(al_vec_ref(xaAirBlkInsts(blk), 0n));
          const cn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
          const u = ((cn === null) ? -1n : (ublk.get(cn) ?? null));
          if ((!((u === null) || (u === nid)))) {
            return null;
          } else {
            const seen1 = mapPut(seen, nid, true);
            if (al_eq(nth(0n, m), sym("lt"))) {
              const piv = nth(2n, m);
              const lid = (blkidx.get(nth(1n, nth(3n, m))) ?? null);
              const rid = (blkidx.get(nth(1n, nth(4n, m))) ?? null);
              const lHi = (((hi === null) || ((piv - 1n) < hi)) ? (piv - 1n) : hi);
              const rLo = (((lo === null) || (piv > lo)) ? piv : lo);
              if (((lid === null) || (rid === null))) {
                return null;
              } else {
                return xaBeWasmDtWalk(cons([lid, lo, lHi], cons([rid, rLo, hi], rest)), scrut, blks, blkidx, ic, fdef, vt, ublk, dref, arms, keys, seen1);
              }
            } else {
              const kv = nth(2n, m);
              const aref = nth(3n, m);
              const eref = nth(4n, m);
              if ((keys.has(kv) || ((!(lo === null)) && (kv < lo)) || ((!(hi === null)) && (kv > hi)))) {
                return null;
              } else {
                const arms1 = cons(cons(kv, aref), arms);
                const keys1 = mapPut(keys, kv, true);
                if (((nth(2n, eref) === null) &&
                  al_truthy((() => {
                    const eid = (blkidx.get(nth(1n, eref)) ?? null);
                    return (
                      al_bool((!(eid === null))) &&
                      (
                        al_bool(((ic.get(eid) ?? null) === 1n)) &&
                        (
                          al_bool((!seen1.has(eid))) &&
                          al_bool((!(xaBeWasmDtMatchBlk(al_vec_ref(blks, eid), eid, scrut, fdef, vt, true) === null)))
                        )
                      )
                    );
                  })()))) {
                  return xaBeWasmDtWalk(cons([(blkidx.get(nth(1n, eref)) ?? null), lo, hi], rest), scrut, blks, blkidx, ic, fdef, vt, ublk, dref, arms1, keys1, seen1);
                } else if (((dref === null) || al_equal(dref, eref))) {
                  return xaBeWasmDtWalk(rest, scrut, blks, blkidx, ic, fdef, vt, ublk, eref, arms1, keys1, seen1);
                } else {
                  return null;
                }
              }
            }
          }
        }
      }
    }
  }
}

/** Check whether all keys in `arms` are multiples of 8 (and find `lo, hi` bounds). */
// local
function xaBeWasmDtKeysInfo(arms: unknown, all8: unknown, lo: unknown, hi: unknown): unknown {
  if ((arms === null)) {
    return [all8, lo, hi];
  } else {
    const k = head(head(arms));
    const d8 = (al_truthy(all8) ? al_bool((al_mod(k, 8n) === 0n)) : null);
    return xaBeWasmDtKeysInfo(tail(arms), d8, (((lo === null) || (k < lo)) ? k : lo), (((hi === null) || (k > hi)) ? k : hi));
  }
}

/** Build `(sw-arm key bref)` list from `(key . bref)` pairs, optionally dividing keys by 8 for `val` switch. */
// local
function xaBeWasmDtMkArms(arms: unknown, div8: unknown, acc: unknown): unknown {
  if ((arms === null)) {
    return reverse(acc);
  } else {
    const p = head(arms);
    const k = (al_truthy(div8) ? al_div(head(p), 8n) : head(p));
    return xaBeWasmDtMkArms(tail(arms), div8, cons([sym("sw-arm"), k, tail(p)], acc));
  }
}

/** Scan blocks `b..nb-1` for a pure `l.lt`/`l.eq` decision tree convertible to a dense Wasm `switch` (`br_table`). */
// local
function xaBeWasmDtScan(blks: unknown, b: unknown, nb: unknown, blkidx: unknown, ic: unknown, fdef: unknown, vt: unknown, ublk: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const m = xaBeWasmDtMatchBlk(blk, b, null, fdef, vt, null);
    if ((m === null)) {
      return xaBeWasmDtScan(blks, al_wrap((b + 1n)), nb, blkidx, ic, fdef, vt, ublk);
    } else {
      const scrut = nth(1n, m);
      const wk = (
        al_eq(nth(0n, m), sym("lt"))
          ? (() => {
            const piv = nth(2n, m);
            const lid = (blkidx.get(nth(1n, nth(3n, m))) ?? null);
            const rid = (blkidx.get(nth(1n, nth(4n, m))) ?? null);
            if (((lid === null) || (rid === null))) {
              return null;
            } else {
              return xaBeWasmDtWalk([[lid, null, (piv - 1n)], [rid, piv, null]], scrut, blks, blkidx, ic, fdef, vt, ublk, null, null, new Map(), mapPut(new Map(), b, true));
            }
          })()
          : (() => {
            const eref = nth(4n, m);
            if ((!(nth(2n, eref) === null))) {
              return null;
            } else {
              const eid = (blkidx.get(nth(1n, eref)) ?? null);
              if ((eid === null)) {
                return null;
              } else {
                return xaBeWasmDtWalk([[eid, null, null]], scrut, blks, blkidx, ic, fdef, vt, ublk, null, [cons(nth(2n, m), nth(3n, m))], mapPut(new Map(), nth(2n, m), true), mapPut(new Map(), b, true));
              }
            }
          })()
      );
      if ((wk === null)) {
        return xaBeWasmDtScan(blks, al_wrap((b + 1n)), nb, blkidx, ic, fdef, vt, ublk);
      } else {
        const arms = nth(0n, wk);
        const dref = nth(1n, wk);
        const seen = nth(2n, wk);
        const narms = xaListLen(arms);
        if (((narms < 4n) || (!(al_truthy(xaAirOptLAfTargetsSafeP(arms, dref, seen, blkidx)))))) {
          return xaBeWasmDtScan(blks, al_wrap((b + 1n)), nb, blkidx, ic, fdef, vt, ublk);
        } else {
          const ki = xaBeWasmDtKeysInfo(arms, true, null, null);
          const si = (fdef.get(scrut) ?? null);
          const vScrut = (
            (al_truthy(nth(0n, ki)) &&
              (!(si === null)) &&
              al_equal(al_str(xaAirInstOp(si)), "l.val.bits") &&
              pairp(xaAirInstArgs(si)) &&
              al_eq(xaAirVOpTag(head(xaAirInstArgs(si))), sym("var")))
              ? head(xaAirInstArgs(si))
              : null
          );
          const div8 = al_bool((!(vScrut === null)));
          const lo = (al_truthy(div8) ? al_div(nth(1n, ki), 8n) : nth(1n, ki));
          const hi = (al_truthy(div8) ? al_div(nth(2n, ki), 8n) : nth(2n, ki));
          const span = (hi - lo);
          if (((span <= 255n) && (span <= al_wrap((3n * narms))))) {
            return [
              b,
              (al_truthy(div8) ? vScrut : [sym("var"), scrut]),
              xaBeWasmDtMkArms(xaAirOptLAfSortArms(arms, null), div8, null),
              dref
            ];
          } else {
            return xaBeWasmDtScan(blks, al_wrap((b + 1n)), nb, blkidx, ic, fdef, vt, ublk);
          }
        }
      }
    }
  }
}

/** Convert dense `l.lt`/`l.eq` decision trees in `fn` into O(1) `switch` (`br_table`) for Wasm32. */
export function xaBeWasmDtreeToSwitchFn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if (((nb < 5n) ||
    al_truthy(xaAirOptHasHandlerP(blks, 0n, nb)) ||
    al_truthy(xaAirOptLIcHasHcaseP(blks, 0n, nb)))) {
    return fn;
  } else {
    const bi = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const ic = xaAirOptLIcIncnts(blks, 0n, nb, bi, new Map());
    const fdef = xaAirOptLAfFdefBlks(blks, 0n, nb, new Map());
    const ub = xaAirOptLAfVarUblk(blks, 0n, nb, new Map());
    const hit = xaBeWasmDtScan(blks, 0n, nb, bi, ic, fdef, vt, ub);
    if ((hit === null)) {
      return fn;
    } else {
      const b0 = nth(0n, hit);
      const blk = al_vec_ref(blks, b0);
      const nterm = xaAirMkTerm(
        "switch",
        cons(nth(1n, hit), xaAppendFast(nth(2n, hit), [nth(3n, hit)])),
        xaAirTermSrc(xaAirBlkTerm(blk)),
        null
      );
      const nblk = xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirBlkInsts(blk),
        nterm,
        xaAirBlkAttrs(blk)
      );
      const nb2 = xaAirOptLFdRebuild(blks, 0n, nb, mapPut(new Map(), b0, nblk), null);
      return xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFnBi(fn, nb2, bi)));
    }
  }
}

/** Peel linear entry fixnum guards off pure-scalar leaf `fn` into a guard-free tagged clone named `cnm`, or nil. */
// local
function xaBeWasmPeelTaggedLeaf(fn: unknown, cnm: unknown, params: unknown, retTy: unknown): unknown {
  if ((!((al_equal(retTy, "i64") || al_equal(retTy, "int")) &&
    al_truthy(xaBeX64LeafAirOkP(fn, params, retTy))))) {
    return null;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const bi = xaAirFnBlkidx(fn);
    const ic = xaAirOptLIcIncnts(blks, 0n, nb, bi, new Map());
    const pl = xaBeLeafUtPeel(0n, blks, bi, ic, new Map(), 8n, null);
    const bodyBid = nth(0n, pl);
    const aliases = reverse(nth(1n, pl));
    const rc = xaBeLeafUtReach([bodyBid], blks, bi, new Map(), null);
    const ord = tail(rc);
    if (((bodyBid === 0n) || (!(al_truthy(xaBeLeafUtCfgOkP(ord, bodyBid, blks)))))) {
      return null;
    } else {
      const alI = xaBeWasmPeelBitsInsts(aliases, null);
      const nblks = xaBeWasmPeelRebuild(ord, 0n, blks, bodyBid, xaAirFnParams(fn), alI, null);
      const fn0 = xaAirMkFn(cnm, xaAirFnParams(fn), xaAirFnRets(fn), 0n, 0n, nblks, null, null, null, ["loop-opt"]);
      const fn1 = xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFn(fn0, nblks)));
      const chk = xaAirVerifyModOpts(xaAirMkMod("wlt_chk", null, [fn1], null), null);
      if (al_truthy(head(chk))) {
        return fn1;
      } else {
        return null;
      }
    }
  }
}

// local
function xaBeWasmPeelBitsInsts(aliases: unknown, acc: unknown): unknown {
  if ((aliases === null)) {
    return reverse(acc);
  } else {
    const a = head(aliases);
    return xaBeWasmPeelBitsInsts(tail(aliases), cons(xaAirMkInst([[head(a), "i64"]], "l.val.bits", [[sym("var"), tail(a)]], null, null, null), acc));
  }
}

// local
function xaBeWasmPeelRebuild(ord: unknown, idx: unknown, blks: unknown, bodyBid: unknown, fps: unknown, alI: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b = head(ord);
    const blk = al_vec_ref(blks, b);
    const isE = al_bool((b === bodyBid));
    const bi = xaAirBlkInsts(blk);
    const ni = (
      al_truthy(isE)
        ? xaAirListToVec(xaAppendFast(alI, reverse(xaAirOptLIcPushVec(bi, 0n, al_len(bi), null))))
        : bi
    );
    const nb = xaAirMkBlk(
      idx,
      xaAirBlkName(blk),
      (al_truthy(isE) ? fps : null),
      ni,
      xaAirBlkTerm(blk),
      xaAirBlkAttrs(blk)
    );
    return xaBeWasmPeelRebuild(tail(ord), al_wrap((idx + 1n)), blks, bodyBid, fps, null, cons(nb, acc));
  }
}

/** Map all user functions through `xa-be-wasm-dtree-to-switch-fn`. */
// local
function xaBeWasmDtreeFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmDtreeFns(tail(fns), cons(xaBeWasmDtreeToSwitchFn(head(fns)), acc));
  }
}

/** True when every param type in `ps` is an inline-checkable integer for `xa-be-wasm-gen-export-leaf`. */
// local
function xaBeWasmLeafPsOkP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (al_truthy((() => {
    const s = al_str(tail(head(ps)));
    return (
      al_equal(s, "i64") ||
      (al_equal(s, "int") || (al_equal(s, "u64") || (al_equal(s, "i32") || al_equal(s, "u32"))))
    );
  })())) {
    return xaBeWasmLeafPsOkP(tail(ps));
  } else {
    return null;
  }
}

/**
 * Global index of the pure-leaf error/init-state flag (`$g_leaf_err`, i64 with bit 60 set when dirty):
 * 0=clean, (1<<60)|1=i64/u64 ovf, (1<<60)|3=lasterr-buf, (1<<60)|4=init-bad.
 */
export function xaBeWasmGLeafErr(): unknown {
  return 27n;
}

/** Raw 61-bit overflow string matching `rt_d_msg_i64ovf` (reused at `xstr_<sid>+16` when already interned). */
// local
function xaBeWasmMsgI64ovfRaw(): unknown {
  return "i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\n";
}

/** Static NUL-terminated overflow message returned by `alien_last_error` when `rt_d_msg_i64ovf` was shaken out. */
export function xaBeWasmMsgI64ovf(): unknown {
  return ("LispError: " + xaBeWasmMsgI64ovfRaw());
}

/** Append bytes to the linear-memory `lasterr` buffer, resetting stale length if a zero-call leaf cleared `$g_leaf_err`. */
export function xaBeWasmLasterrAppendVec(lsrc: unknown, ln: unknown, lt: unknown, mc: unknown, acc: unknown): unknown {
  const scr24 = (xaBeWasmScratch(mc) + 24n);
  return xaBeWasmAsm(
    xaBeWasmBufAppend(
      xaBeWasmLasterr(mc),
      4095n,
      scr24,
      lsrc,
      ln,
      lt,
      true,
      xaBeWasmAsm(
        acc,
        gget(xaBeWasmGLeafErr()),
        i64(1152921504606846979n),
        op(82n),
        if_(64n),
        i32(scr24),
        i32(0n),
        mem(54n, 2n, 0n),
        end()
      )
    ),
    gget(xaBeWasmGInited()),
    i32(2n),
    op(70n),
    if_(64n),
    i32(3n),
    gset(xaBeWasmGInited()),
    end(),
    i64(1152921504606846979n),
    gset(xaBeWasmGLeafErr())
  );
}

/**
 * Build the Wasm body of `alien_last_error`, preserving the `"LispError: "` prefix on `$g_leaf_err == (1<<60)|1`:
 * when both `"LispError: "` and `rt_d_msg_i64ovf` are already interned, stitches them into `lasterr` via `memory.copy`
 * (avoiding duplicating the 107 B string); otherwise returns static `rt_wasm_msg_i64ovf` directly.
 */
export function xaBeWasmLastErrorBody(mc: unknown): unknown {
  const hasWl = pairp(mapKeys((mc.get("wleaf-map") ?? null)));
  const le = xaBeWasmLasterr(mc);
  const cm = (mc.get("cmod") ?? null);
  const ovfSid = (
    (al_truthy(hasWl) && (!(cm === null)))
      ? xaSbGetVal(xaBeWasmMsgI64ovfRaw(), xaCmodXcmstrs(cm))
      : null
  );
  const pfxSid = ((!(ovfSid === null)) ? xaSbGetVal("LispError: ", xaCmodXcmstrs(cm)) : null);
  const reuseP = (al_bool((!(ovfSid === null))) && al_bool((!(pfxSid === null))));
  const ovfArm = (
    al_truthy(reuseP)
      ? xaBeWasmAsm(
        null,
        i32(le),
        xaBeWasmAddr32(xaObjSym("xstr_", pfxSid, cm), 16n),
        i32(11n),
        mcopy(),
        i32((le + 11n)),
        xaBeWasmAddr32(xaObjSym("xstr_", ovfSid, cm), 16n),
        i32((al_len(xaBeWasmMsgI64ovfRaw()) + 1n)),
        mcopy(),
        i32(le)
      )
      : xaBeWasmAddr32("rt_wasm_msg_i64ovf", 0n, null)
  );
  if (al_truthy(hasWl)) {
    return xaBeWasmAsm(
      xaAppendFast(
        ovfArm,
        xaBeWasmAsm(null, gget(xaBeWasmGLeafErr()), i64(1152921504606846977n), op(81n), if_(127n))
      ),
      else_(),
      gget(xaBeWasmGLeafErr()),
      i64(1152921504606846979n),
      op(81n),
      if_(127n),
      i32(le),
      mem(45n, 0n, 0n),
      if_(127n),
      i32(le),
      else_(),
      i32(0n),
      end(),
      else_(),
      i32(0n),
      end(),
      end()
    );
  } else {
    return xaBeWasmAsm(null, i32(le), mem(45n, 0n, 0n), if_(127n), i32(le), else_(), i32(0n), end());
  }
}

/**
 * Build the shared outlined cold helper `rt_wasm_leaf_cold(ov: i32)` for non-inlined leaf exports.
 * Reports 61-bit overflow via `$g_leaf_err = (1<<60)|1` + `unreachable` so `rt_ffi_i64_to_val` / `rt_d_msg_i64ovf` can shake out.
 */
export function xaBeWasmLeafColdBody(mc: unknown): unknown {
  const le = xaBeWasmLasterr(mc);
  const scr24 = (xaBeWasmScratch(mc) + 24n);
  return xaBeWasmAsm(
    null,
    gget(xaBeWasmGAct()),
    if_(64n),
    callFn("rt_wasm_reset_state", mc),
    end(),
    i32(1n),
    gset(xaBeWasmGAct()),
    gget(xaBeWasmGInited()),
    i32(2n),
    op(72n),
    if_(64n),
    callFn("__wasm_rt_init", mc),
    end(),
    i32(le),
    i32(0n),
    mem(58n, 0n, 0n),
    i32(scr24),
    i32(0n),
    mem(54n, 2n, 0n),
    i32(2n),
    gset(xaBeWasmGInited()),
    i64(0n),
    gset(xaBeWasmGLeafErr()),
    lget(0n),
    if_(64n),
    i64(1152921504606846977n),
    gset(xaBeWasmGLeafErr()),
    unreach(),
    end(),
    i32(0n),
    gset(xaBeWasmGAct())
  );
}

/** Re-fold single-use `(l.add (l.shl x (i k)) x)` (`k in 4..16`) into 1-insn `(l.mul x (i (2^k+1)))` for compact Wasm32 leaves. */
// local
function xaBeWasmFoldMul2k1Insts(insts: unknown, i: unknown, n: unknown, shM: unknown, uc: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    if (((!(dn === null)) &&
      al_equal(op, "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      numberp(xaAirVOpArg1(nth(1n, as))) &&
      (xaAirVOpArg1(nth(1n, as)) >= 4n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 16n) &&
      al_equal((uc.get(dn) ?? null), 1n))) {
      return xaBeWasmFoldMul2k1Insts(insts, al_wrap((i + 1n)), n, mapPut(shM, dn, cons(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as)))), uc, cons(ins, acc));
    } else if (((!(dn === null)) &&
      al_equal(op, "l.add") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
      const v0 = xaAirVOpArg1(nth(0n, as));
      const v1 = xaAirVOpArg1(nth(1n, as));
      const h0 = (shM.get(v0) ?? null);
      const h1 = (shM.get(v1) ?? null);
      const hit = (((!(h0 === null)) && al_equal(head(h0), v1)) ? h0 : (((!(h1 === null)) && al_equal(head(h1), v0)) ? h1 : null));
      if ((hit === null)) {
        return xaBeWasmFoldMul2k1Insts(insts, al_wrap((i + 1n)), n, shM, uc, cons(ins, acc));
      } else {
        const ni = xaAirMkInst(
          ds,
          "l.mul",
          [[sym("var"), head(hit)], [sym("imm-i"), al_wrap((al_wrap((1n << (tail(hit) & 63n))) + 1n))]],
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
        return xaBeWasmFoldMul2k1Insts(insts, al_wrap((i + 1n)), n, shM, uc, cons(ni, acc));
      }
    } else {
      return xaBeWasmFoldMul2k1Insts(insts, al_wrap((i + 1n)), n, shM, uc, cons(ins, acc));
    }
  }
}

// local
function xaBeWasmFoldMul2k1Fn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  if ((!(al_len(blks) === 1n))) {
    return fn;
  } else {
    const blk = al_vec_ref(blks, 0n);
    const insts = xaAirBlkInsts(blk);
    const n = al_len(insts);
    const uc = tail(xaBeLeafUtScanInsts(insts, 0n, n, new Map(), new Map()));
    const ni = xaAirListToVec(xaBeWasmFoldMul2k1Insts(insts, 0n, n, new Map(), uc, null));
    const nblk = xaAirMkBlk(0n, xaAirBlkName(blk), xaAirBlkParams(blk), ni, xaAirBlkTerm(blk), xaAirBlkAttrs(blk));
    const nblks = xaAirListToVec([nblk]);
    return xaAirOptDceFn(xaAirOptRebuildFn(fn, nblks));
  }
}

/** True when every operand in `as` is a pure scalar (`var`, `imm-i`, `type`, or `blk-ref`) with zero data/global refs. */
// local
function xaBeWasmPureArgsP(as: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if (al_truthy((() => {
    const tg = xaAirVOpTag(head(as));
    return (
      al_eq(tg, sym("var")) ||
      (al_eq(tg, sym("imm-i")) || (al_eq(tg, sym("type")) || al_eq(tg, sym("blk-ref"))))
    );
  })())) {
    return xaBeWasmPureArgsP(tail(as));
  } else {
    return null;
  }
}

/** True when AIR-L op `op` is a pure total scalar ALU/compare/select/copy op reading zero memory, globals, or runtime state. */
// local
function xaBeWasmPureOpP(op: unknown): unknown {
  return (
    al_equal(op, "l.add") ||
    (
      al_equal(op, "l.sub") ||
      (
        al_equal(op, "l.mul") ||
        (
          al_equal(op, "l.and") ||
          (
            al_equal(op, "l.or") ||
            (
              al_equal(op, "l.xor") ||
              (
                al_equal(op, "l.shl") ||
                (
                  al_equal(op, "l.shr") ||
                  (
                    al_equal(op, "l.sar") ||
                    (
                      al_equal(op, "l.neg") ||
                      (
                        al_equal(op, "l.not") ||
                        (
                          al_equal(op, "l.eq") ||
                          (
                            al_equal(op, "l.ne") ||
                            (
                              al_equal(op, "l.lt") ||
                              (
                                al_equal(op, "l.le") ||
                                (
                                  al_equal(op, "l.gt") ||
                                  (
                                    al_equal(op, "l.ge") ||
                                    (
                                      al_equal(op, "l.ult") ||
                                      (
                                        al_equal(op, "l.ule") ||
                                        (
                                          al_equal(op, "l.ugt") ||
                                          (
                                            al_equal(op, "l.uge") ||
                                            (
                                              al_equal(op, "l.select") ||
                                              (
                                                al_equal(op, "l.zext") ||
                                                (
                                                  al_equal(op, "l.sext") ||
                                                  (
                                                    al_equal(op, "l.trunc") ||
                                                    (
                                                      al_equal(op, "l.copy") ||
                                                      (al_equal(op, "l.val.bits") || (al_equal(op, "l.fix.word") || al_equal(op, "h.refine")))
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

// local
function xaBeWasmBlkRtFreeP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    if ((al_truthy(xaBeWasmPureOpP(al_str(xaAirInstOp(ins)))) &&
      al_truthy(xaBeWasmPureArgsP(xaAirInstArgs(ins))))) {
      return xaBeWasmBlkRtFreeP(insts, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** True when every block in `fn` is a pure total scalar function reading zero memory/globals/rt_val_t/calls (safe pre-init). */
// local
function xaBeWasmFnRtFreeP(blks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    if ((al_truthy(xaBeWasmBlkRtFreeP(insts, 0n, al_len(insts))) &&
      (al_equal(top, "ret") ||
        al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "switch")) &&
      al_truthy(xaBeWasmPureArgsP(xaAirTermArgs(tm))))) {
      return xaBeWasmFnRtFreeP(blks, al_wrap((b + 1n)), nb);
    } else {
      return null;
    }
  }
}

/** Build pure-scalar leaf clones for qualifying `export-c` entries; returns `(cons extra-fns wleaf-map)`. */
// local
function xaBeWasmCollectLeafClones(exps: unknown, ufns: unknown, extra: unknown, wlm: unknown): unknown {
  if ((exps === null)) {
    return cons(reverse(extra), wlm);
  } else {
    const d = head(exps);
    const csym = xaFfiExpCSym(d);
    const afnNm = al_str(xaFfiExpAlienFn(d));
    const ps = xaFfiExpParams(d);
    const retTy = al_str(xaFfiExpRet(d));
    const fn = (
      ((al_equal(retTy, "i64") || al_equal(retTy, "int")) && al_truthy(xaBeWasmLeafPsOkP(ps)))
        ? xaBeWasmFindFn(afnNm, ufns)
        : null
    );
    if ((fn === null)) {
      return xaBeWasmCollectLeafClones(tail(exps), ufns, extra, wlm);
    } else {
      const ut = xaBeLeafUntagAir(fn, ps, retTy);
      if ((!(ut === null))) {
        const nnz = xaBeLeafUntagNnzAir(ut);
        const ut0 = ((nnz === null) ? ut : nnz);
        const ut1 = xaBeWasmFoldMul2k1Fn(ut0);
        const cnm = ("xa__wlu_" + csym);
        const cfn = xaBeWasmDtreeToSwitchFn(xaAirMkFn(
          cnm,
          xaAirFnParams(ut1),
          xaAirFnRets(ut1),
          xaAirFnEffects(ut1),
          xaAirFnCaps(ut1),
          xaAirFnBlocks(ut1),
          xaAirFnValtbl(ut1),
          xaAirFnValord(ut1),
          xaAirFnBlkidx(ut1),
          ["loop-opt"]
        ));
        const cblks = xaAirFnBlocks(cfn);
        const oneBlkP = al_bool((al_len(cblks) === 1n));
        return xaBeWasmCollectLeafClones(tail(exps), ufns, cons(cfn, extra), mapPut(wlm, csym, [sym("untagged"), cnm, al_bool((!(nnz === null))), oneBlkP, true]));
      } else {
        const tl = xaBeWasmPeelTaggedLeaf(fn, ("xa__wlt_" + csym), ps, retTy);
        if ((!(tl === null))) {
          const cfn = xaBeWasmDtreeToSwitchFn(tl);
          const cblks = xaAirFnBlocks(cfn);
          const rtfP = xaBeWasmFnRtFreeP(cblks, 0n, al_len(cblks));
          return xaBeWasmCollectLeafClones(tail(exps), ufns, cons(cfn, extra), mapPut(wlm, csym, [sym("tagged"), ("xa__wlt_" + csym), null, null, rtfP]));
        } else {
          return xaBeWasmCollectLeafClones(tail(exps), ufns, extra, wlm);
        }
      }
    }
  }
}

/**
 * Prepare Wasm32 user module before `spec-f64-mod`: attach pure-leaf export clones + convert decision trees to `switch`.
 * Returns `(cons lmod-out wleaf-map)`.
 */
export function xaBeWasmPrepLeafMod(lmod: unknown, exps: unknown, td: unknown): unknown {
  const ufns = xaAirModFuncs(lmod);
  const wo = ((td === null) ? null : nth(8n, td));
  const cl = (
    (pairp(exps) && (!(wo === null)) && (!((wo.get("no-eh") ?? null) === null)))
      ? xaBeWasmCollectLeafClones(exps, ufns, null, new Map())
      : cons(null, new Map())
  );
  const ufns2 = xaAppendFast(xaBeWasmDtreeFns(ufns, null), head(cl));
  return cons(xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), ufns2, xaAirModAttrs(lmod)), tail(cl));
}

/** Count `i64`/`int` params in `ps` (used to decide whether to share `1<<60` in one cold local). */
// local
function xaBeWasmLeafCntI64(ps: unknown, n: unknown): unknown {
  if ((ps === null)) {
    return n;
  } else {
    const s = al_str(tail(head(ps)));
    return xaBeWasmLeafCntI64(tail(ps), ((al_equal(s, "i64") || al_equal(s, "int")) ? al_wrap((n + 1n)) : n));
  }
}

/** Emit fast non-negative 60-bit filter `i32.wrap_i64((a0 | a1 | ...) >>> 60)` across `i64`/`int`/`u64` params. */
// local
function xaBeWasmLeafNnOr(ps: unknown, i: unknown, seen: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    if (al_truthy(seen)) {
      return cons(true, xaBeWasmAsm(acc, i64(60n), op(136n), op(167n)));
    } else {
      return cons(null, acc);
    }
  } else {
    const s = al_str(tail(head(ps)));
    if ((al_equal(s, "i64") || al_equal(s, "int") || al_equal(s, "u64"))) {
      const a1 = xaObjWasmLocalGet(i, acc);
      return xaBeWasmLeafNnOr(tail(ps), al_wrap((i + 1n)), true, (al_truthy(seen) ? cons(132n, a1) : a1));
    } else {
      return xaBeWasmLeafNnOr(tail(ps), al_wrap((i + 1n)), seen, acc);
    }
  }
}

/**
 * Emit combined `i32` 61-bit range-overflow check across `i64`/`int` params using `kloc` (`>= 0`) or inline `1<<60`;
 * uses direct `i32.wrap_i64` (`op 167`) after `i64.shr_u 61` (zero `i64.eqz; i32.eqz` double negation).
 */
// local
function xaBeWasmLeafI64OrK(ps: unknown, i: unknown, seen: unknown, kloc: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    if (al_truthy(seen)) {
      return cons(true, xaBeWasmAsm(acc, i64(61n), op(136n), op(167n)));
    } else {
      return cons(null, acc);
    }
  } else {
    const s = al_str(tail(head(ps)));
    if ((al_equal(s, "i64") || al_equal(s, "int"))) {
      const a1 = (
        (kloc >= 0n)
          ? xaBeWasmAsm(acc, lget(i), lget(kloc), op(124n))
          : xaBeWasmAsm(acc, lget(i), i64(1152921504606846976n), op(124n))
      );
      return xaBeWasmLeafI64OrK(tail(ps), al_wrap((i + 1n)), true, kloc, (al_truthy(seen) ? cons(132n, a1) : a1));
    } else {
      return xaBeWasmLeafI64OrK(tail(ps), al_wrap((i + 1n)), seen, kloc, acc);
    }
  }
}

/** Emit combined `i32` 61-bit range-overflow check across `i64`/`int` params onto `acc`; returns `(cons has-chk acc)`. */
// local
function xaBeWasmLeafI64Or(ps: unknown, i: unknown, seen: unknown, acc: unknown): unknown {
  return xaBeWasmLeafI64OrK(ps, i, seen, -1n, acc);
}

// local
function xaBeWasmLeafU64Or(ps: unknown, i: unknown, hasI32: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return cons(hasI32, acc);
  } else if (al_equal(al_str(tail(head(ps))), "u64")) {
    const a1 = xaBeWasmAsm(acc, lget(i), i64(60n), op(136n), op(167n));
    return xaBeWasmLeafU64Or(tail(ps), al_wrap((i + 1n)), true, (al_truthy(hasI32) ? cons(114n, a1) : a1));
  } else {
    return xaBeWasmLeafU64Or(tail(ps), al_wrap((i + 1n)), hasI32, acc);
  }
}

// local
function xaBeWasmLeafOvfI32K(ps: unknown, kloc: unknown, acc: unknown): unknown {
  const a0 = ((kloc >= 0n) ? xaBeWasmAsm(acc, i64(1152921504606846976n), lset(kloc)) : acc);
  const r1 = xaBeWasmLeafI64OrK(ps, 0n, null, kloc, a0);
  return xaBeWasmLeafU64Or(ps, 0n, head(r1), tail(r1));
}

// local
function xaBeWasmLeafOvfI32(ps: unknown, acc: unknown): unknown {
  return xaBeWasmLeafOvfI32K(ps, -1n, acc);
}

/** Push leaf-export args onto Wasm stack (`untagged`: raw `local.get`; `tagged`: `shl 3` directly, zero range re-check). */
// local
function xaBeWasmLeafPushArgs(ps: unknown, i: unknown, untagP: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const s = al_str(tail(head(ps)));
    if (al_truthy(untagP)) {
      return xaBeWasmLeafPushArgs(tail(ps), al_wrap((i + 1n)), true, xaObjWasmLocalGet(i, acc));
    } else if (al_equal(s, "i32")) {
      return xaBeWasmLeafPushArgs(tail(ps), al_wrap((i + 1n)), null, xaBeWasmAsm(acc, lget(i), op(172n), i64(3n), op(134n)));
    } else if (al_equal(s, "u32")) {
      return xaBeWasmLeafPushArgs(tail(ps), al_wrap((i + 1n)), null, xaBeWasmAsm(acc, lget(i), op(173n), i64(3n), op(134n)));
    } else {
      return xaBeWasmLeafPushArgs(tail(ps), al_wrap((i + 1n)), null, xaBeWasmAsm(acc, lget(i), i64(3n), op(134n)));
    }
  }
}

/** Index compiled `xa__wlu_*` untagged leaf function records by name for zero-call export-c inlining. */
export function xaBeWasmIndexWleafRecs(recs: unknown, m: unknown): unknown {
  if ((recs === null)) {
    return m;
  } else {
    const r = head(recs);
    const nm = head(r);
    return xaBeWasmIndexWleafRecs(tail(recs), (
      (stringp(nm) && (al_len(nm) >= 8n) && al_truthy(stringEqAt(nm, 0n, "xa__wlu_")))
        ? mapPut(m, nm, r)
        : m
    ));
  }
}

/** Emit fast non-negative 60-bit + `$g_leaf_err` filter `((g_leaf_err | a0 | ...) >>> 60) != 0` as a fused branch predicate. */
// local
function xaBeWasmLeafNnG64(ps: unknown, i: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return xaBeWasmAsm(acc, i64(60n), op(136n), i64(0n), op(82n));
  } else {
    const s = al_str(tail(head(ps)));
    if ((al_equal(s, "i64") || al_equal(s, "int") || al_equal(s, "u64"))) {
      return xaBeWasmLeafNnG64(tail(ps), al_wrap((i + 1n)), cons(132n, xaObjWasmLocalGet(i, acc)));
    } else {
      return xaBeWasmLeafNnG64(tail(ps), al_wrap((i + 1n)), acc);
    }
  }
}

/**
 * Emit the shared cold guard body (exact 61-bit range check, error clear, optional `nnz` return 0).
 * Safe without a `g_leaf_err == (1<<60)|4` check because callers have `has-init=nil` (init cannot trap).
 */
// local
function xaBeWasmLeafZeroCold(ps: unknown, has64: unknown, kloc: unknown, nnzP: unknown, acc: unknown): unknown {
  const c1 = (
    al_truthy(has64)
      ? (() => {
        const ov = xaBeWasmLeafOvfI32K(ps, kloc, acc);
        return xaBeWasmAsm(
          tail(ov),
          if_(64n),
          i64(1152921504606846977n),
          gset(xaBeWasmGLeafErr()),
          unreach(),
          end()
        );
      })()
      : acc
  );
  const c2 = xaBeWasmAsm(c1, i64(0n), gset(xaBeWasmGLeafErr()));
  if ((al_truthy(nnzP) && al_truthy(has64))) {
    const nn2 = xaBeWasmLeafNnOr(ps, 0n, null, c2);
    return xaBeWasmAsm(tail(nn2), if_(64n), i64(0n), ret(), end());
  } else {
    return c2;
  }
}

/**
 * Zero-call-guard, zero-memory Wasm32 export-c wrapper for pure-scalar leaves (`has-init=nil`).
 * Emits ZERO guard `call`s and ZERO memory ops so V8 TurboFan drops `sub rsp`, stack-limit checks, hot spills, and `memory_base` loads.
 */
// local
function xaBeWasmGenExportLeafZero(csym: unknown, pvts: unknown, rvt: unknown, ps: unknown, cLocs: unknown, bodyRev: unknown, nnzP: unknown, inlP: unknown, untagP: unknown, cinfo: unknown): unknown {
  const ni64 = xaBeWasmLeafCntI64(ps, 0n);
  const useKloc = al_bool((ni64 >= 2n));
  const kloc = (al_truthy(useKloc) ? al_wrap((xaListLen(pvts) + xaListLen(cLocs))) : -1n);
  const st0 = xaObjWasmGlobalGet(xaBeWasmGLeafErr(), null);
  const has64 = ((ni64 > 0n) ? true : head(xaBeWasmLeafU64Or(ps, 0n, null, null)));
  const a0 = (al_truthy(has64) ? xaBeWasmLeafNnG64(ps, 0n, st0) : xaBeWasmAsm(st0, i64(0n), op(82n)));
  const coldEnd = xaObjWasmEnd(xaBeWasmLeafZeroCold(ps, has64, kloc, nnzP, xaObjWasmIf(64n, a0)));
  const codeRev = (
    al_truthy(inlP)
      ? xaAppendFast(bodyRev, coldEnd)
      : (() => {
        const call0 = xaObjWasmCall(nth(0n, cinfo), xaBeWasmLeafPushArgs(ps, 0n, untagP, coldEnd));
        if (al_truthy(untagP)) {
          return call0;
        } else {
          return xaBeWasmAsm(call0, i64(3n), op(135n));
        }
      })()
  );
  const locsOut = (al_truthy(useKloc) ? xaAppendFast(cLocs, [126n]) : cLocs);
  return [csym, pvts, ((rvt === null) ? null : [rvt]), locsOut, codeRev];
}

/**
 * Ultra-fast zero-frame Wasm32 export-c wrapper for proven pure-scalar leaves (`--wasm-no-eh`, `uses-heap=nil`, `has-big=nil`).
 * Uses the zero-call-guard path when `has-init=nil`, else outlines cold init/reset/ovf into `rt_wasm_leaf_cold`.
 */
// local
function xaBeWasmGenExportLeaf(csym: unknown, pvts: unknown, rvt: unknown, ps: unknown, wle: unknown, ret: unknown, mc: unknown): unknown {
  const untagP = al_eq(head(wle), sym("untagged"));
  const cnm = nth(1n, wle);
  const nnzP = nth(2n, wle);
  const rtfP = nth(4n, wle);
  const cinfo = xaBeWasmFnInfo(cnm, mc);
  const wlr = (mc.get("wleaf-recs") ?? null);
  const crec = ((al_truthy(untagP) && (!(wlr === null))) ? (wlr.get(cnm) ?? null) : null);
  const inlP = (
    al_bool((!(crec === null))) &&
    (al_equal(nth(1n, crec), pvts) && al_equal(nth(2n, crec), ((rvt === null) ? null : [rvt])))
  );
  const cLocs = (al_truthy(inlP) ? nth(3n, crec) : null);
  if ((al_truthy(rtfP) && (!(al_truthy((mc.get("has-init") ?? null)))))) {
    return xaBeWasmGenExportLeafZero(csym, pvts, rvt, ps, cLocs, (al_truthy(inlP) ? nth(4n, crec) : null), nnzP, inlP, untagP, cinfo);
  } else {
    const ovloc = al_wrap((xaListLen(pvts) + xaListLen(cLocs)));
    const st0 = xaBeWasmAsm(
      null,
      gget(xaBeWasmGInited()),
      i32(2n),
      op(115n),
      gget(xaBeWasmGAct()),
      op(114n),
      gget(xaBeWasmGLeafErr()),
      i64(0n),
      op(82n),
      op(114n)
    );
    const ov = xaBeWasmLeafOvfI32(ps, st0);
    const hasOv = head(ov);
    const a0a = (al_truthy(hasOv) ? xaBeWasmAsm(tail(ov), ltee(ovloc), op(114n)) : tail(ov));
    const a0 = (
      (al_truthy(nnzP) && al_truthy(hasOv))
        ? cons(114n, tail(xaBeWasmLeafNnOr(ps, 0n, null, a0a)))
        : a0a
    );
    const cold0a = (() => {
      const cIf = xaObjWasmIf(64n, a0);
      if (al_truthy(hasOv)) {
        return xaObjWasmLocalGet(ovloc, cIf);
      } else {
        return xaObjWasmI32Const(0n, cIf);
      }
    })();
    const cold0 = xaBeWasmAsm(cold0a, callFn("rt_wasm_leaf_cold", mc));
    const cold1 = (
      (al_truthy(nnzP) && al_truthy(hasOv))
        ? xaBeWasmAsm(tail(xaBeWasmLeafNnOr(ps, 0n, null, cold0)), if_(64n), i64(0n), ret(), end())
        : cold0
    );
    const cold2 = xaObjWasmEnd(cold1);
    const a2 = (
      al_truthy(inlP)
        ? xaAppendFast(nth(4n, crec), cold2)
        : (() => {
          const call0 = xaObjWasmCall(nth(0n, cinfo), xaBeWasmLeafPushArgs(ps, 0n, untagP, cold2));
          if (al_truthy(untagP)) {
            return call0;
          } else {
            return xaBeWasmAsm(call0, i64(3n), op(135n));
          }
        })()
    );
    const locsOut = (al_truthy(hasOv) ? xaAppendFast(cLocs, [127n]) : cLocs);
    return [csym, pvts, ((rvt === null) ? null : [rvt]), locsOut, a2];
  }
}

/** Drop unreferenced large static buffers (`rt_wasm_crc32c_tab` 4 KiB, `rt_wasm_tail_argv` 8 KiB, `rt_wasm_msg_i64ovf`) from `owndata`. */
// local
function xaBeWasmShakeOwnData(xs: unknown, refFinal: unknown, hasThunks: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    if ((pairp(x) &&
      (head(x) === 0n) &&
      al_equal(nth(1n, x), "rt_wasm_crc32c_tab") &&
      (!refFinal.has("rt_wasm_crc32c_tab")) &&
      pairp(tail(xs)))) {
      return xaBeWasmShakeOwnData(tail(tail(xs)), refFinal, hasThunks, acc);
    } else if ((pairp(x) &&
      (head(x) === 0n) &&
      al_equal(nth(1n, x), "rt_wasm_tail_argv") &&
      (!al_truthy(hasThunks)) &&
      (!refFinal.has("rt_wasm_tail_argv")) &&
      pairp(tail(xs)))) {
      return xaBeWasmShakeOwnData(tail(tail(xs)), refFinal, hasThunks, acc);
    } else if ((pairp(x) &&
      (head(x) === 0n) &&
      al_equal(nth(1n, x), "rt_wasm_msg_i64ovf") &&
      (!refFinal.has("rt_wasm_msg_i64ovf")) &&
      pairp(tail(xs)) &&
      pairp(tail(tail(xs))))) {
      return xaBeWasmShakeOwnData(tail(tail(tail(xs))), refFinal, hasThunks, acc);
    } else {
      return xaBeWasmShakeOwnData(tail(xs), refFinal, hasThunks, cons(x, acc));
    }
  }
}

/** Initialize the host FFI free-list extent header (omitted in 1-page zero-pointer-FFI MCU mode). */
export function xaBeWasmInitFfiArena(mc: unknown, acc: unknown): unknown {
  if (al_truthy((mc.get("mcu-nogc") ?? null))) {
    return acc;
  } else {
    return xaBeWasmAsm(
      acc,
      xaBeWasmAddr32("rt_wasm_ffi_extent", 0n),
      xaBeWasmAddr64("rt_wasm_ffi_base", 0n),
      mem(55n, 3n, 0n),
      xaBeWasmAddr32("rt_wasm_ffi_base", 0n),
      xaBeWasmAddr64("rt_wasm_ffi_limit", 0n),
      mem(55n, 3n, 8n),
      xaBeWasmAddr32("rt_wasm_ffi_free_head", 0n),
      xaBeWasmAddr64("rt_wasm_ffi_base", 16n),
      mem(55n, 3n, 0n),
      xaBeWasmAddr32("rt_wasm_ffi_base", 16n),
      i64((xaBeWasmFfiSize(mc) - 16n)),
      mem(55n, 3n, 8n)
    );
  }
}

/** Save activation state into six i64 locals from sv (skips high-TC arena/ffi/cstr reads in MCU zero-GC mode). */
export function xaBeWasmSaveState(sv: unknown, mc: unknown, acc: unknown): unknown {
  if (al_truthy((mc.get("mcu-nogc") ?? null))) {
    return xaBeWasmAsm(
      acc,
      gget(xaBeWasmGSsp()),
      lset(sv),
      gget(xaBeWasmGFp()),
      lset(al_wrap((sv + 1n))),
      i64(0n),
      lset(al_wrap((sv + 2n))),
      i64(0n),
      lset(al_wrap((sv + 3n))),
      i64(0n),
      lset(al_wrap((sv + 4n))),
      gget(xaBeWasmGImpRec()),
      lset(al_wrap((sv + 5n)))
    );
  } else {
    return xaBeWasmAsm(
      acc,
      gget(xaBeWasmGSsp()),
      lset(sv),
      gget(xaBeWasmGFp()),
      lset(al_wrap((sv + 1n))),
      i32(xaBeWasmTcArenaDepth()),
      mem(41n, 3n, 0n),
      lset(al_wrap((sv + 2n))),
      i32(xaBeWasmTcFfiTop()),
      mem(41n, 3n, 0n),
      lset(al_wrap((sv + 3n))),
      i32(xaBeWasmTcCstrTop()),
      mem(41n, 3n, 0n),
      lset(al_wrap((sv + 4n))),
      gget(xaBeWasmGImpRec()),
      lset(al_wrap((sv + 5n)))
    );
  }
}

/** True when a Wasm module satisfies all MCU 1-page zero-heap / zero-FFI-arena constraints. */
// local
function xaBeWasmMcuOkP(rtBuilt: unknown, caps: unknown, rfns: unknown, ownFns: unknown): unknown {
  return (
    al_truthy(nth(7n, rtBuilt))
      ? (
        ((caps.get("uses-heap") ?? null) === null)
          ? (
            ((caps.get("uses-syms") ?? null) === null)
              ? (
                ((caps.get("uses-arena") ?? null) === null)
                  ? (
                    ((caps.get("uses-ffi-cleanup") ?? null) === null)
                      ? xaBeWasmFnsNoHighTcP(xaAppendFast(rfns, ownFns))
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

/** Build and verify the Wasm runtime, falling back cleanly to full non-MCU runtime if late MCU verification rejects. */
export function xaBeWasmBuildRtChecked(td: unknown, lmod2: unknown, cmod: unknown, dataMap: unknown, bcloFlbls: unknown, bcloRefs0: unknown, exps: unknown, exts: unknown, caps0: unknown, libP: unknown): unknown {
  const r0 = xaBeWasmBuildRtMode(td, lmod2, cmod, dataMap, bcloFlbls, bcloRefs0, exps, exts, caps0, libP, true);
  const ok0 = xaBeWasmMcuOkP(r0, nth(5n, r0), nth(0n, r0), nth(1n, r0));
  if ((al_truthy(nth(7n, r0)) && (!al_truthy(ok0)))) {
    return cons(
      xaBeWasmBuildRtMode(td, lmod2, cmod, dataMap, bcloFlbls, bcloRefs0, exps, exts, caps0, libP, null),
      null
    );
  } else {
    return cons(r0, ok0);
  }
}

/** Return the inter-procedural no-memory-growth set from `mc`, defaulting to empty (conservative) in unit fixtures. */
export function xaBeWasmMcNogrow(mc: unknown): unknown {
  const g = (mc.get("nogrow") ?? null);
  if ((g === null)) {
    return new Map();
  } else {
    return g;
  }
}

/** True for synthetic/external Wasm runtime helpers guaranteed neither to grow linear memory nor to resync `$memlim*`. */
// local
function xaBeWasmRtNogrowP(nm: unknown): unknown {
  return (
    al_equal(nm, "rt_wasm_host_write") ||
    (
      al_equal(nm, "rt_wasm_host_read") ||
      (
        al_equal(nm, "rt_wasm_host_exit") ||
        (
          al_equal(nm, "rt_wasm_clock_ns") ||
          (
            al_equal(nm, "rt_wasm_wall_ns") ||
            (
              al_equal(nm, "rt_wasm_oob_trap") ||
              (
                al_equal(nm, "rt_wasm_stack_trap") ||
                (
                  al_equal(nm, "rt_w1d_vec_writable") ||
                  (al_equal(nm, "rt_w1d_in_nursery") || al_equal(nm, "rt_w1d_hash_seed"))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Classify one direct call/tailcall for `xa-be-wasm-nogrow-set`, scanning known runtime bodies instead of trusting `nogc`. */
// local
function xaBeWasmGrowCall(nm: unknown, rtP: unknown, known: unknown, gr: unknown, cs: unknown): unknown {
  if ((!stringp(nm))) {
    return cons(true, cs);
  } else if ((!((known.get(nm) ?? null) === null))) {
    return cons(gr, cons(nm, cs));
  } else if ((al_truthy(rtP) && al_truthy(xaBeWasmRtNogrowP(nm)))) {
    return cons(gr, cs);
  } else {
    return cons(true, cs);
  }
}

/** Scan instructions `i..n-1` of a block for `xa-be-wasm-nogrow-set` (flagging `l.sys`, `l.store.wb`, `call.ext.raw`, GC). */
// local
function xaBeWasmGrowScanInsts(insts: unknown, i: unknown, n: unknown, known: unknown, gr: unknown, cs: unknown): unknown {
  if ((i >= n)) {
    return cons(gr, cs);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const r = ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) ? xaBeWasmGrowCall(xaAirVCalleeName(xaAirInstArgs(ins)), al_equal(op, "call.rt"), known, gr, cs) : ((al_equal(op, "l.sys") ||
      al_equal(op, "l.store.wb") ||
      al_equal(op, "call.ext.raw") ||
      al_truthy(xaBeWasmSafepointP(ins, new Map()))) ? cons(true, cs) : cons(gr, cs)));
    return xaBeWasmGrowScanInsts(insts, al_wrap((i + 1n)), n, known, head(r), tail(r));
  }
}

/** Classify a terminator for `xa-be-wasm-nogrow-set`. */
// local
function xaBeWasmGrowScanTerm(tm: unknown, known: unknown, gr: unknown, cs: unknown): unknown {
  const op = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  if ((al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt"))) {
    const r = xaBeWasmGrowCall(xaAirVCalleeName(xaAirTermArgs(tm)), al_equal(op, "tailcall.rt"), known, gr, cs);
    return cons(al_or(head(r), () => al_bool((!(xaBeWasmRetguard(xaAirTermAttrs(tm)) === null)))), tail(r));
  } else if ((al_equal(op, "jump") ||
    al_equal(op, "br") ||
    al_equal(op, "br.cond") ||
    al_equal(op, "switch") ||
    al_equal(op, "trap") ||
    al_equal(op, "unreachable"))) {
    return cons(gr, cs);
  } else if ((al_equal(op, "ret") || al_equal(op, "ret.u"))) {
    return cons((al_truthy(gr) ? gr : al_bool((!(xaBeWasmRetguard(xaAirTermAttrs(tm)) === null)))), cs);
  } else {
    return cons(true, cs);
  }
}

/** Scan blocks `i..n-1` of one AIR function for `xa-be-wasm-nogrow-set`. */
// local
function xaBeWasmGrowScanBlks(blks: unknown, i: unknown, n: unknown, known: unknown, gr: unknown, cs: unknown): unknown {
  if ((i >= n)) {
    return cons(gr, cs);
  } else {
    const b = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(b);
    const r = xaBeWasmGrowScanInsts(insts, 0n, xaAirVNinsts(insts), known, gr, cs);
    const tr = xaBeWasmGrowScanTerm(xaAirBlkTerm(b), known, head(r), tail(r));
    return xaBeWasmGrowScanBlks(blks, al_wrap((i + 1n)), n, known, head(tr), tail(tr));
  }
}

/** Scan every function for `xa-be-wasm-nogrow-set`, returning `(seed-grow-names . callee->callers)`. */
// local
function xaBeWasmGrowSummaries(fns: unknown, known: unknown, seeds: unknown, rev: unknown): unknown {
  if ((fns === null)) {
    return cons(seeds, rev);
  } else {
    const f = head(fns);
    const nm = xaAirFnName(f);
    const blks = xaAirFnBlocks(f);
    const r = xaBeWasmGrowScanBlks(blks, 0n, xaAirVNblks(blks), known, null, null);
    return xaBeWasmGrowSummaries(tail(fns), known, (al_truthy(head(r)) ? cons(nm, seeds) : seeds), xaBeWasmGcAddCallers(tail(r), nm, rev));
  }
}

/**
 * Inter-procedural no-memory-growth set (strict subset of `nogc`): excludes functions that can grow linear memory
 * (via GC, `l.sys`, `l.store.wb`/`rt_rem_slot`, `call.ext.raw`, or `rt_wasm_memory_grow`) so `$tlim8` and loop hoists stay sound.
 */
export function xaBeWasmNogrowSet(fns: unknown): unknown {
  const known = xaBeWasmFnNameSet(fns, new Map());
  const sm = xaBeWasmGrowSummaries(fns, known, null, new Map());
  return xaBeWasmGcComplement(fns, xaBeWasmGcClose(head(sm), tail(sm), new Map()), new Map());
}

