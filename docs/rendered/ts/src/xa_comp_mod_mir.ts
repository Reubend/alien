// [Alien pure view (ts) | 180 fns, 0 structs | 10 effectful]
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Compile each AIR-L function through the x86-64 backend as the shipped build does (peephole, normalize), returning
 * the reversed list of per-function instruction chunks.
 */
export function xaAirLeanCodeLoop(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return acc;
  } else {
    const afn = head(funcs);
    const res = xaBeX64CompileFnOpts(afn, fnLblMap, dataMap, cmod, null, true);
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const newCmod = nth(1n, payload);
      const opt = xaPeepholeForMod(nth(0n, payload), newCmod);
      return xaAirLeanCodeLoop(tail(funcs), fnLblMap, dataMap, newCmod, cons(xaNormInsts(opt), acc));
    }
  }
}

/** Concatenate reversed per-function chunks into one forward instruction stream. */
export function xaAirLeanConcatRev(chunks: unknown, acc: unknown): unknown {
  if ((chunks === null)) {
    return acc;
  } else {
    return xaAirLeanConcatRev(tail(chunks), xaAppendFast(head(chunks), acc));
  }
}

/**
 * Record every string operand of insts as a referenced name and every `(0 lbl)` as a defined label, returning
 * `(refs . defs)` sets (non-label strings such as condition codes are harmless extra references).
 */
export function xaAirLeanLabelSets(insts: unknown, refs: unknown, defs: unknown): unknown {
  if ((insts === null)) {
    return cons(refs, defs);
  } else {
    const ins = head(insts);
    if (((head(ins) === 0n) && stringp(nth(1n, ins)))) {
      return xaAirLeanLabelSets(tail(insts), refs, xaSbPut(nth(1n, ins), true, defs));
    } else {
      return xaAirLeanLabelSets(tail(insts), xaAirLeanStrOps(tail(ins), refs), defs);
    }
  }
}

/** Add the string operands of one instruction to the reference set. */
export function xaAirLeanStrOps(ops: unknown, refs: unknown): unknown {
  if ((ops === null)) {
    return refs;
  } else if (stringp(head(ops))) {
    return xaAirLeanStrOps(tail(ops), xaSbPut(head(ops), true, refs));
  } else {
    return xaAirLeanStrOps(tail(ops), refs);
  }
}

/**
 * Seed the label table with a distinct 16-byte-spaced address past the code region for every referenced name the
 * stream does not define (runtime routines, data and runtime-template labels), so external branches stay rel32.
 */
export function xaAirLeanSeedExt(names: unknown, defs: unknown, va: unknown, tbl: unknown): unknown {
  if ((names === null)) {
    return tbl;
  } else if (al_truthy(xaSbHasP(head(names), defs))) {
    return xaAirLeanSeedExt(tail(names), defs, va, tbl);
  } else {
    return xaAirLeanSeedExt(tail(names), defs, al_wrap((va + 16n)), xaLblPut(head(names), va, tbl));
  }
}

/**
 * Lower forms through the shaken `air-m4b` x86-64 pipeline (`-O1` or `-O2`), relax the user code exactly like the
 * ELF writer, and render every MIR instruction as a Lean 4 `RawEncCheck` obligation (`.invalidOp` fails closed for
 * any opcode the model does not cover).
 */
/** @caps (!jit !io !try) */
export function xaDumpAirLeanCore(forms: unknown, o2: unknown): unknown {
  const cmod0 = xaAirPrepCmodOpts(forms, "all", true, null, true, o2, null, null, true);
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0n);
  const fnLblMap0 = xaAirBuildFnLblMap(cmod0, topFn);
  const lr = xaAirLLowerModCmodOpts(cmod0, topFn, ["module", true, null]);
  const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
  const dataMap = xaAirBuildDataMapLoop(xaAirModData(hmod), new Map());
  const lmod = xaAirOptCompileHmod(null, hmod);
  const lfuncs = xaAirModFuncs(lmod);
  const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0n);
  const cmod0b = xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0);
  const code = xaAirLeanConcatRev(xaAirLeanCodeLoop(lfuncs, fnLblMap, dataMap, cmod0b, null), null);
  const sets = xaAirLeanLabelSets(code, new Map(), new Map());
  const seed = xaAirLeanSeedExt(mapKeys(head(sets)), tail(sets), 71303168n, null);
  const rel = xaRelaxCodeChunk(code, xaElfCodeOff(), 4194304n, seed);
  const tbl = nth(1n, rel);
  const __th_1 = null;
  const __th_2 = xaLeanCollectIrRaw(nth(2n, rel), xaElfCodeOff(), 4194304n, tbl, __th_1);
  const __th_3 = reverse(__th_2);
  return xaLeanFormatLiveIr(__th_3);
}

/** Compile forms through AIR at `-O1` and write the generated Lean 4 live-IR verification module to `out-path`. */
/** @caps (!fs-rw !jit !io !try) */
export function xaDumpAirLeanTo(forms: unknown, outPath: unknown): unknown {
  const src = xaDumpAirLeanCore(forms, null);
  const _ = writeFile(outPath, src);
  return "OK";
}

/** Compile forms through AIR at `-O2` and write the generated Lean 4 live-IR verification module to `out-path`. */
/** @caps (!fs-rw !jit !io !try) */
export function xaDumpAirLeanO2To(forms: unknown, outPath: unknown): unknown {
  const src = xaDumpAirLeanCore(forms, true);
  const _ = writeFile(outPath, src);
  return "OK";
}

/** Sequentially compile AIR-L functions with hoisted GC and no-heap-regs facts, peephole-optimize, and stream into `sst`. */
// local
function xaAirCompileFnsTgtFactsLoop(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, sst: unknown, target: unknown, nogcFns: unknown, nhrCtx: unknown): unknown {
  if ((funcs === null)) {
    return cons(cmod, sst);
  } else {
    const afn = head(funcs);
    const res = xaBeX64CompileFnWithFactsNhr(
      afn,
      fnLblMap,
      dataMap,
      cmod,
      fastRaP,
      al_bool((!(xaCmodSandboxP(cmod) === null))),
      target,
      null,
      nogcFns,
      nhrCtx
    );
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const irList = nth(0n, payload);
      const newCmod = nth(1n, payload);
      const opt = xaPeepholeForMod(irList, newCmod);
      const nsst = xaStreamAddFnIr(opt, 4194304n, sst);
      return xaAirCompileFnsTgtFactsLoop(tail(funcs), fnLblMap, dataMap, newCmod, fastRaP, nsst, target, nogcFns, nhrCtx);
    }
  }
}

/** Sequentially compile AIR-L functions through the x86-64 AIR backend, peephole-optimize, and stream into `sst`. */
export function xaAirCompileFnsTgtLoop(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, sst: unknown, target: unknown): unknown {
  return xaAirCompileFnsTgtFactsLoop(funcs, fnLblMap, dataMap, cmod, fastRaP, sst, target, xaBeX64ComputeNogcFns(funcs), xaBeX64MkNhrCtx(funcs, target));
}

/** Sequentially compile AIR-L functions using the default x86-64 RA target. */
export function xaAirCompileFnsLoop(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, sst: unknown): unknown {
  return xaAirCompileFnsTgtLoop(funcs, fnLblMap, dataMap, cmod, fastRaP, sst, xaAirRaTargetX64());
}

/** Worker inner loop compiling one slice of AIR-L functions into a chunk-relative x86-64 byte stream and label list. */
export function xaAirParCompileChunkLoop(funcs: unknown, fnLblMap: unknown, dataMap: unknown, mod: unknown, fastRaP: unknown, sst: unknown, sdefs: unknown, target: unknown, nogcFns: unknown, nhrCtx: unknown): unknown {
  if ((funcs === null)) {
    return [mod, sst, sdefs];
  } else {
    const afn = head(funcs);
    const res = xaBeX64CompileFnWithFactsNhr(
      afn,
      fnLblMap,
      dataMap,
      mod,
      fastRaP,
      al_bool((!(xaCmodSandboxP(mod) === null))),
      target,
      null,
      nogcFns,
      nhrCtx
    );
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const irList = nth(0n, payload);
      const newMod = nth(1n, payload);
      const opt = (al_truthy(xaCmodSandboxP(newMod)) ? xaPeepholeForMod(irList, newMod) : xaPeepholeO2(irList));
      const streamed = xaParStreamFn(opt, sst, sdefs);
      const nsst = head(streamed);
      const nsdefs = tail(streamed);
      return xaAirParCompileChunkLoop(tail(funcs), fnLblMap, dataMap, xaParResetCode(newMod), fastRaP, nsst, nsdefs, target, nogcFns, nhrCtx);
    }
  }
}

/** Parallel x86-64 AIR codegen worker producing a 16-byte-aligned packed `i64-vec` chunk, relocations, and interned literals. */
export function xaAirParCompileChunk(task: unknown): unknown {
  const baseId = nth(0n, task);
  const chunkFuncs = nth(1n, task);
  const mod1b = nth(2n, task);
  const fnLblMap = nth(3n, task);
  const dataMap = nth(4n, task);
  const fastRaP = nth(5n, task);
  const facts = nth(6n, task);
  const nogcFns = (pairp(facts) ? head(facts) : null);
  const nhrCtx = (pairp(facts) ? tail(facts) : sym("local"));
  const m0 = xaCmodUpd(
    mod1b,
    _code,
    null,
    _cold,
    null,
    _id,
    baseId,
    _lams,
    null,
    _symord,
    null,
    _strord,
    null,
    _bigord,
    null,
    _quos,
    null,
    _data,
    null,
    _dbg,
    xaDwsDbgWorker(xaCmodXcmdbg(mod1b), baseId)
  );
  const target = xaAirRaTargetX64();
  const res = xaAirParCompileChunkLoop(chunkFuncs, fnLblMap, dataMap, m0, fastRaP, xaStreamNew(0n, null), null, target, nogcFns, nhrCtx);
  const mf = head(res);
  const csst = nth(1n, res);
  const sdefs = nth(2n, res);
  const cpos0 = head(csst);
  const cpad = (al_truthy(xaCmodO2P(mf)) ? xaAlign32Pad(cpos0) : 0n);
  const cpos = al_wrap((cpos0 + cpad));
  const cacc = xaPushNops(cpad, nth(2n, csst));
  const packed = xaParPackCacc(cacc, 0n, null, null);
  return [
    cpos,
    nth(0n, packed),
    nth(1n, packed),
    nth(2n, packed),
    sdefs,
    xaCmodXcmcold(mf),
    xaCmodXcmsymord(mf),
    xaCmodXcmstrord(mf),
    xaCmodXcmbigord(mf),
    xaCmodXcmquos(mf),
    xaCmodXcmdata(mf),
    xaCmodXcmdbg(mf)
  ];
}

/** Deterministic round-robin bucket distributor for balanced parallel compilation chunks */
export function xaAirRrDealLoop(items: unknown, k: unknown, nworkers: unknown, bmap: unknown): unknown {
  if ((items === null)) {
    return bmap;
  } else {
    const cur = xaSbGetVal(k, bmap);
    const nbmap = xaSbPut(k, cons(head(items), cur), bmap);
    const nk = al_wrap((k + 1n));
    const nk2 = ((nk >= nworkers) ? 0n : nk);
    return xaAirRrDealLoop(tail(items), nk2, nworkers, nbmap);
  }
}

/** Pack round-robin dealt worker buckets into a vector of parallel compile tasks with disjoint label-ID ranges. */
export function xaAirRrBuildChunksLoop(bmap: unknown, k: unknown, nworkers: unknown, id0: unknown, idStep: unknown, a1: unknown, a2: unknown, a3: unknown, a4: unknown, a5: unknown, acc: unknown): unknown {
  if ((k >= nworkers)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const task = [(id0 + ((k + 1n) * idStep)), reverse(xaSbGetVal(k, bmap)), a1, a2, a3, a4, a5];
    return xaAirRrBuildChunksLoop(bmap, al_wrap((k + 1n)), nworkers, id0, idStep, a1, a2, a3, a4, a5, cons(task, acc));
  }
}

/** Split a worklist round-robin across `nworkers` parallel compile tasks with non-overlapping label-ID blocks. */
export function xaAirSplitChunksRr(items: unknown, nworkers: unknown, id0: unknown, idStep: unknown, a1: unknown, a2: unknown, a3: unknown, a4: unknown, a5: unknown): unknown {
  const bmap = xaAirRrDealLoop(items, 0n, nworkers, new Map());
  return xaAirRrBuildChunksLoop(bmap, 0n, nworkers, id0, idStep, a1, a2, a3, a4, a5, null);
}

/** Drop bulky `funs`, `tops`, and `typtbl` payloads from `cmod` before cloning it to parallel workers (when profiling is off). */
export function xaAirStripCmodWorker(cmodp: unknown, prof: unknown): unknown {
  if ((prof === null)) {
    const m1 = xaCmodUpd(cmodp, _funs, null, _tops, null);
    if ((xaCmodTyptbl(m1) === null)) {
      return m1;
    } else {
      return xaCmodSetTyptbl(m1, null);
    }
  } else {
    return cmodp;
  }
}

/** Compile AIR-L functions via 8-way `pmap-vec` parallelism when `>= 48` non-sandbox functions exist, else sequentially. */
export function xaAirParCompileFns(funcs: unknown, modData: unknown, labels: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, sst0: unknown): unknown {
  const nAirFns = xaListLen(funcs);
  const fnLblMap = xaBeX64FpxLabelMap(labels);
  if (((nAirFns >= 48n) && (xaCmodSandboxP(cmod) === null))) {
    const cmodp = xaCmodPreregQuoteDm(dataMap, xaAirPreinternDataLoop(modData, cmod));
    const cmodw = xaAirStripCmodWorker(cmodp, xaCmodXcmprof(cmodp));
    const nworkers = 8n;
    const id0 = xaCmodXcmid(cmodp);
    const tgt0 = xaAirRaTargetX64();
    const facts = cons(xaBeX64ComputeNogcFns(funcs), xaBeX64MkNhrCtx(funcs, tgt0));
    const tasks = xaAirSplitChunksRr(funcs, nworkers, id0, 10000000n, cmodw, fnLblMap, dataMap, fastRaP, facts);
    const resVec = pmapVec(xaAirParCompileChunk, tasks);
    const pos0 = head(sst0);
    const pad0 = xaAlign32Pad(pos0);
    const pos0a = al_wrap((pos0 + pad0));
    const acc0a = xaPushNops(pad0, nth(2n, sst0));
    return xaParMergeChunksOpts(
      resVec,
      0n,
      cmodp,
      4194304n,
      pos0a,
      nth(1n, sst0),
      acc0a,
      xaCmodXcmcold(cmodp),
      xaCmodXcmsyms(cmodp),
      xaCmodXcmsymord(cmodp),
      xaCmodXcmstrs(cmodp),
      xaCmodXcmstrord(cmodp),
      xaCmodXcmbigs(cmodp),
      xaCmodXcmbigord(cmodp),
      xaCmodXcmquos(cmodp),
      xaCmodXcmdata(cmodp),
      true
    );
  } else {
    return xaAirCompileFnsLoop(funcs, fnLblMap, dataMap, cmod, fastRaP, sst0);
  }
}

/**
 * Compile one native runtime routine on the live path, keeping the module data it emits. It compiles against an empty
 * data list, then stacks its items on `mod`'s, so FP pool reuse stays routine-local and matches its runtime template.
 */
export function xaAirParRtCompileOne(form: unknown, targetS: unknown, sigs: unknown, fnLblMap: unknown, dataMap: unknown, mod: unknown, target: unknown, fpre: unknown): unknown {
  const afn = xaBeX64LegalizeFpx(xaAirRtLowerRoutineSigs(form, targetS, sigs), fpre, true);
  const oldData = xaCmodXcmdata(mod);
  const wide = xaBeX64WideAbiSite(afn);
  const res = (
    al_truthy(wide)
      ? xaAirErr(("x64 runtime 256-bit vector crosses a function boundary: " + wide))
      : xaBeX64CompileFnLegalized(
        afn,
        fnLblMap,
        dataMap,
        xaCmodUpd(mod, _data, null),
        null,
        al_bool((!(xaCmodSandboxP(mod) === null))),
        target,
        null,
        null,
        null,
        sym("local"),
        null
      )
  );
  if (al_truthy(xaAirErrP(res))) {
    throw new Error(tail(res));
  } else {
    const payload = tail(res);
    const fnMod = nth(1n, payload);
    const newMod = xaCmodUpd(fnMod, _data, xaAppendFast(xaCmodXcmdata(fnMod), oldData));
    const ir = head(payload);
    const opt = (al_truthy(xaCmodSandboxP(newMod)) ? xaPeepholeForMod(ir, newMod) : xaPeepholeO2(ir));
    return [opt, xaParResetCode(newMod), afn];
  }
}

/**
 * Emit one runtime chunk in the original round-robin order, linking the preassembled template of each routine that
 * has one (index from `xa-air-m4b-tmpl-index`). Both paths start routines with alignment directives on a 16-byte
 * boundary, so a single template layout reproduces the live bytes at any chunk position.
 */
export function xaAirParRtLowerCompileLoop(rforms: unknown, targetS: unknown, sigs: unknown, bcloTbl: unknown, fnLblMap: unknown, dataMap: unknown, mod: unknown, sst: unknown, sdefs: unknown, target: unknown, bacc: unknown, tmpl: unknown): unknown {
  return xaAirParRtLowerCompileLoopFpre(rforms, targetS, sigs, bcloTbl, fnLblMap, dataMap, mod, sst, sdefs, target, bacc, tmpl, xaAirRtFpreTable());
}

/** Share one precondition table across all routines in the worker rather than deriving it from a shard. */
// local
function xaAirParRtLowerCompileLoopFpre(rforms: unknown, targetS: unknown, sigs: unknown, bcloTbl: unknown, fnLblMap: unknown, dataMap: unknown, mod: unknown, sst: unknown, sdefs: unknown, target: unknown, bacc: unknown, tmpl: unknown, fpre: unknown): unknown {
  if ((rforms === null)) {
    return [mod, sst, sdefs, reverse(bacc)];
  } else {
    const form = head(rforms);
    const start = (al_truthy(tmpl) ? xaAirM4bTmplFind(tmpl, xaAirRtRoutineName(form), mod) : null);
    if ((start === null)) {
      const res = xaAirParRtCompileOne(form, targetS, sigs, fnLblMap, dataMap, mod, target, fpre);
      const opt = head(res);
      const sst1 = xaAirM4bTmplAlignAk(sst, xaAirM4bTmplAlignKind(opt), mod);
      const nsst = xaStreamAddFnIr(opt, 0n, sst1);
      const nsdefs = xaParCollectStrDefs(opt, nth(1n, nsst), sdefs);
      const nbacc = ((bcloTbl === null) ? bacc : cons(xaAirRtFnBcloList(nth(2n, res), bcloTbl), bacc));
      return xaAirParRtLowerCompileLoopFpre(tail(rforms), targetS, sigs, bcloTbl, fnLblMap, dataMap, nth(1n, res), nsst, nsdefs, target, nbacc, tmpl, fpre);
    } else {
      const res = xaAirM4bTmplLink(tmpl, start, mod, sst, sdefs);
      return xaAirParRtLowerCompileLoopFpre(tail(rforms), targetS, sigs, bcloTbl, fnLblMap, dataMap, head(res), nth(1n, res), nth(2n, res), target, ((bcloTbl === null) ? bacc : cons(nth(3n, res), bacc)), tmpl, fpre);
    }
  }
}

/**
 * Parallel worker fusing runtime routine lowering with x86-64 codegen; returns the `xa-air-par-compile-chunk`
 * record plus a 12th element: the chunk's per-routine builtin-closure label lists (nil when not collected).
 */
export function xaAirParRtLowerCompileChunk(task: unknown): unknown {
  const baseId = nth(0n, task);
  const chunkRforms = nth(1n, task);
  const mod1b = nth(2n, task);
  const fnLblMap = nth(3n, task);
  const dataMap = nth(4n, task);
  const sigs = nth(5n, task);
  const opts = nth(6n, task);
  const m0 = xaCmodUpd(
    mod1b,
    _code,
    null,
    _cold,
    null,
    _id,
    baseId,
    _lams,
    null,
    _symord,
    null,
    _strord,
    null,
    _bigord,
    null,
    _quos,
    null,
    _data,
    null
  );
  const target = xaAirRaTargetX64();
  const res = xaAirParRtLowerCompileLoopFpre(chunkRforms, nth(0n, opts), sigs, nth(1n, opts), fnLblMap, dataMap, m0, xaStreamNew(0n, null), null, target, null, nth(2n, opts), nth(3n, opts));
  const mf = nth(0n, res);
  const csst = nth(1n, res);
  const cpos0 = head(csst);
  const cpad = xaAlign32Pad(cpos0);
  const cpos = al_wrap((cpos0 + cpad));
  const cacc = xaPushNops(cpad, nth(2n, csst));
  const packed = xaParPackCacc(cacc, 0n, null, null);
  return [
    cpos,
    nth(0n, packed),
    nth(1n, packed),
    nth(2n, packed),
    nth(2n, res),
    xaCmodXcmcold(mf),
    xaCmodXcmsymord(mf),
    xaCmodXcmstrord(mf),
    xaCmodXcmbigord(mf),
    xaCmodXcmquos(mf),
    xaCmodXcmdata(mf),
    nth(3n, res)
  ];
}

/** Re-interleaves the per-chunk lists (element 11 of each round-robin worker result) back into module order. */
export function xaAirRrUnchunkLoop(cvecs: unknown, j: unknown, n: unknown, nworkers: unknown, acc: unknown): unknown {
  if ((j >= n)) {
    return reverse(acc);
  } else {
    return xaAirRrUnchunkLoop(cvecs, al_wrap((j + 1n)), n, nworkers, cons(al_at(al_at(cvecs, al_mod(j, nworkers)), al_div(j, nworkers)), acc));
  }
}

/** Collects element 11 of every worker result as a vector per chunk (index = round-robin position). */
export function xaAirRrChunkVecsLoop(resVec: unknown, idx: unknown, acc: unknown): unknown {
  if ((idx >= al_len(resVec))) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirRrChunkVecsLoop(resVec, al_wrap((idx + 1n)), cons(xaAirListToVec(nth(11n, al_at(resVec, idx))), acc));
  }
}

/** Scan forward to the next space delimiter (byte 32) or `end` without calling `string-find`. */
export function xaCompTmplSkipToSp(s: unknown, i: unknown, end: unknown): unknown {
  if (((i >= end) || (al_at(s, i) === 32n))) {
    return i;
  } else {
    return xaCompTmplSkipToSp(s, al_wrap((i + 1n)), end);
  }
}

/** Split line 0 of the template table into a label dictionary vector using inline byte scanning. */
export function xaCompTmplWords(s: unknown, i: unknown, end: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const j = xaCompTmplSkipToSp(s, i, end);
    return xaCompTmplWords(s, al_wrap((j + 1n)), end, cons(al_sub(s, i, j), acc));
  }
}

/** Decode the final 0..7 bytes `[i, j)` of a template base64 code run, enforcing identical corruption checks. */
export function xaCompTmplRunTail(lut: unknown, s: unknown, i: unknown, j: unknown, acc: unknown): unknown {
  const nc = al_wrap((j - i));
  if ((nc === 0n)) {
    return cons(0n, acc);
  } else {
    const nb = (al_wrap((nc * 3n)) >> 2n);
    const w = xaAirM4bTmplWpart(lut, s, i, j, 0n, 0n);
    if (((nb === (al_wrap((al_wrap((nc - 1n)) * 3n)) >> 2n)) ||
      (w >= al_wrap((1n << (al_wrap((nb * 8n)) & 63n)))))) {
      return xaAirM4bTmplCorrupt();
    } else {
      return cons(nb, cons((al_wrap((nb << 56n)) | w), acc));
    }
  }
}

/** Single-pass base64 code-run decoder consuming 8 chars per step directly from `s` without pre-scanning for space. */
export function xaCompTmplRunDirect(lut: unknown, s: unknown, i: unknown, end: unknown, pos: unknown, acc: unknown): unknown {
  if ((al_wrap((i + 8n)) <= end)) {
    const v0 = al_at(lut, al_at(s, i));
    const v1 = al_at(lut, al_at(s, al_wrap((i + 1n))));
    const v2 = al_at(lut, al_at(s, al_wrap((i + 2n))));
    const v3 = al_at(lut, al_at(s, al_wrap((i + 3n))));
    const v4 = al_at(lut, al_at(s, al_wrap((i + 4n))));
    const v5 = al_at(lut, al_at(s, al_wrap((i + 5n))));
    const v6 = al_at(lut, al_at(s, al_wrap((i + 6n))));
    const v7 = al_at(lut, al_at(s, al_wrap((i + 7n))));
    if (((v0 | (v1 | (v2 | (v3 | (v4 | (v5 | (v6 | v7))))))) <= 63n)) {
      const w = (432345564227567616n | (v0 | (al_wrap((v1 << 6n)) | (al_wrap((v2 << 12n)) | (al_wrap((v3 << 18n)) | (al_wrap((v4 << 24n)) | (al_wrap((v5 << 30n)) | (al_wrap((v6 << 36n)) | al_wrap((v7 << 42n))))))))));
      return xaCompTmplRunDirect(lut, s, al_wrap((i + 8n)), end, al_wrap((pos + 6n)), cons(w, acc));
    } else {
      const j = xaCompTmplSkipToSp(s, i, al_wrap((i + 8n)));
      const rt = xaCompTmplRunTail(lut, s, i, j, acc);
      return [al_wrap((j + 1n)), al_wrap((pos + head(rt))), tail(rt)];
    }
  } else {
    const j = xaCompTmplSkipToSp(s, i, end);
    const rt = xaCompTmplRunTail(lut, s, i, j, acc);
    return [al_wrap((j + 1n)), al_wrap((pos + head(rt))), tail(rt)];
  }
}

/** Decode line 1 reusable pool pieces in a single pass per piece into `(byte-len . fwd-words-list)` entries. */
export function xaCompTmplPieces(lut: unknown, s: unknown, i: unknown, end: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const r = xaCompTmplRunDirect(lut, s, i, end, 0n, null);
    return xaCompTmplPieces(lut, s, nth(0n, r), end, cons(cons(nth(1n, r), reverse(nth(2n, r))), acc));
  }
}

/** Fast two-character base64 dictionary/pool index decoder with inline LUT checks. */
// local
function xaCompTmplIdx2(lut: unknown, s: unknown, i: unknown): unknown {
  const a = al_at(lut, al_at(s, i));
  const b = al_at(lut, al_at(s, al_wrap((i + 1n))));
  if (((a | b) > 63n)) {
    return xaAirM4bTmplCorrupt();
  } else {
    return (a | al_wrap((b << 6n)));
  }
}

/** Map each routine name in shard `shard` to its packed start, skipping `*` -O2 variant lines when `o2-p` is nil. */
// local
function xaCompTmplRecords(lut: unknown, s: unknown, i: unknown, n: unknown, dict_2: unknown, shard: unknown, o2P: unknown, acc: unknown, acc2: unknown): unknown {
  if ((i >= n)) {
    return cons(acc, acc2);
  } else {
    const eol = stringFind(s, "\n", i);
    const o2 = al_bool((al_at(s, i) === 42n));
    if ((al_truthy(o2) && (!al_truthy(o2P)))) {
      if ((eol < al_wrap((i + 4n)))) {
        return xaAirM4bTmplCorrupt();
      } else {
        return xaCompTmplRecords(lut, s, al_wrap((eol + 1n)), n, dict_2, shard, o2P, acc, acc2);
      }
    } else {
      const st = (al_truthy(o2) ? al_wrap((i + 1n)) : i);
      if ((eol < al_wrap((st + 3n)))) {
        return xaAirM4bTmplCorrupt();
      } else {
        const name = al_at(dict_2, xaCompTmplIdx2(lut, s, st));
        const start = al_wrap((al_wrap((st << 4n)) + shard));
        if (al_truthy(o2)) {
          return xaCompTmplRecords(lut, s, al_wrap((eol + 1n)), n, dict_2, shard, o2P, acc, mapPut(acc2, name, start));
        } else {
          return xaCompTmplRecords(lut, s, al_wrap((eol + 1n)), n, dict_2, shard, o2P, mapPut(acc, name, start), acc2);
        }
      }
    }
  }
}

/** Fast template shard decoder supporting optional -O2 skipping (`o2-p`) and deferred pool decoding (`lazy-p`). */
// local
function xaCompTmplShardOpts(lut: unknown, text: unknown, shard: unknown, o1: unknown, o2: unknown, fpre: unknown, o2P: unknown, lazyP: unknown): unknown {
  const n = al_len(text);
  if ((n === 0n)) {
    return [[text, [], [], -1n], o1, o2, fpre];
  } else {
    const e1 = stringFind(text, "\n", 0n);
    const e2 = ((e1 < 0n) ? -1n : stringFind(text, "\n", al_wrap((e1 + 1n))));
    if (((e2 < 0n) || (!(al_at(text, al_wrap((n - 1n))) === 10n)))) {
      return xaAirM4bTmplCorrupt();
    } else {
      const lk = xaAirM4bTmplLinkAt(text, al_wrap((e2 + 1n)), n);
      const r0 = ((lk < 0n) ? al_wrap((e2 + 1n)) : al_wrap((stringFind(text, "\n", lk) + 1n)));
      const dict_2 = xaCompTmplWords(text, 0n, e1, null);
      const features = xaAirM4bTmplReadFpre(text, r0, n, fpre);
      const recs = xaCompTmplRecords(lut, text, head(features), n, dict_2, shard, o2P, o1, o2);
      const pcs = (
        al_truthy(lazyP)
          ? cons(al_wrap((e1 + 1n)), e2)
          : xaCompTmplPieces(lut, text, al_wrap((e1 + 1n)), e2, null)
      );
      return [[text, dict_2, pcs, lk], head(recs), tail(recs), tail(features)];
    }
  }
}

/** Fast template shard decoder with the same record and feature metadata as the reference decoder. */
export function xaCompTmplShard(lut: unknown, text: unknown, shard: unknown, o1: unknown, o2: unknown, fpre: unknown): unknown {
  return xaCompTmplShardOpts(lut, text, shard, o1, o2, fpre, true, null);
}

/** Parse shard tables in order using `o2-p` and `lazy-p` flags. */
// local
function xaCompTmplIndexOpts(lut: unknown, texts: unknown, shard: unknown, subs: unknown, o1: unknown, o2: unknown, fpre: unknown, o2P: unknown, lazyP: unknown): unknown {
  if ((texts === null)) {
    return [xaAirListToVec(reverse(subs)), null, null, o1, lut, o2, fpre];
  } else if ((shard >= xaAirM4bTmplMaxShards())) {
    return xaAirM4bTmplCorrupt();
  } else {
    const r = xaCompTmplShardOpts(lut, head(texts), shard, o1, o2, fpre, o2P, lazyP);
    return xaCompTmplIndexOpts(lut, tail(texts), al_wrap((shard + 1n)), cons(head(r), subs), nth(1n, r), nth(2n, r), nth(3n, r), o2P, lazyP);
  }
}

/** Parse the shard tables in order with the single-pass decoders, numbering them as the record starts encode them. */
export function xaCompTmplIndexLoop(lut: unknown, texts: unknown, shard: unknown, subs: unknown, o1: unknown, o2: unknown, fpre: unknown): unknown {
  return xaCompTmplIndexOpts(lut, texts, shard, subs, o1, o2, fpre, true, null);
}

/** Fast drop-in replacement for `xa-air-m4b-tmpl-index`, including the computed feature precondition set. */
export function xaCompTmplIndex(texts: unknown): unknown {
  return xaCompTmplIndexOpts(xaAirM4bTmplLut(255n, null), texts, 0n, null, new Map(), new Map(), new Map(), true, null);
}

/** Lazy template index skipping -O2 variant indexing when `o2-p` is nil and deferring pool decoding until link time. */
export function xaCompTmplIndexFast(texts: unknown, o2P: unknown): unknown {
  return xaCompTmplIndexOpts(xaAirM4bTmplLut(255n, null), texts, 0n, null, new Map(), new Map(), new Map(), o2P, true);
}

/** Collect `#XX` pool piece indices referenced in one template record `[i, end)` into `need` (or `'all` on malformed token). */
// local
function xaCompTmplScanRecPieces(lut: unknown, s: unknown, i: unknown, end: unknown, need: unknown): unknown {
  if ((al_eq(need, sym("all")) || (i >= end))) {
    return need;
  } else {
    const p = stringFind(s, " #", i);
    if (((p < 0n) || (p >= end))) {
      return need;
    } else {
      const j = al_wrap((p + 4n));
      if (((j <= end) && ((j === end) || (al_at(s, j) === 32n)))) {
        const a = al_at(lut, al_at(s, al_wrap((p + 2n))));
        const b = al_at(lut, al_at(s, al_wrap((p + 3n))));
        if (((a | b) > 63n)) {
          return sym("all");
        } else {
          return xaCompTmplScanRecPieces(lut, s, j, end, mapPut(need, (a | al_wrap((b << 6n))), true));
        }
      } else {
        return sym("all");
      }
    }
  }
}

/** Scan all selected routine starts to build `shard -> piece-idx-set` of pool pieces actually referenced by this link. */
// local
function xaCompTmplScanStartsPieces(starts: unknown, subs: unknown, lut: unknown, needM: unknown): unknown {
  if ((starts === null)) {
    return needM;
  } else {
    const st = head(starts);
    const sh = (st & 15n);
    const sub = al_at(subs, sh);
    const pcs = al_at(sub, 2n);
    if (vecp(pcs)) {
      return xaCompTmplScanStartsPieces(tail(starts), subs, lut, needM);
    } else {
      const s = al_at(sub, 0n);
      const off = (st >> 4n);
      const end = stringFind(s, "\n", off);
      const cur0 = (needM.get(sh) ?? null);
      const cur = ((cur0 === null) ? new Map() : cur0);
      const nxt = xaCompTmplScanRecPieces(lut, s, off, end, cur);
      return xaCompTmplScanStartsPieces(tail(starts), subs, lut, mapPut(needM, sh, nxt));
    }
  }
}

/** Decode only pool pieces whose indices appear in `need` (or all when `need` is `'all`), skipping unused tokens in place. */
// local
function xaCompTmplPiecesSel(lut: unknown, s: unknown, i: unknown, end: unknown, need: unknown, idx: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return xaAirListToVec(reverse(acc));
  } else if ((al_eq(need, sym("all")) || need.has(idx))) {
    const r = xaCompTmplRunDirect(lut, s, i, end, 0n, null);
    return xaCompTmplPiecesSel(lut, s, nth(0n, r), end, need, al_wrap((idx + 1n)), cons(cons(nth(1n, r), reverse(nth(2n, r))), acc));
  } else {
    const j = xaCompTmplSkipToSp(s, i, end);
    return xaCompTmplPiecesSel(lut, s, al_wrap((j + 1n)), end, need, al_wrap((idx + 1n)), cons(null, acc));
  }
}

/** Materialize deferred pool vectors across shards `k..n-1`, decoding only pieces needed by `need-m` (or all pieces when `need-m` is `'all`). */
// local
function xaCompTmplMatSubs(subs: unknown, k: unknown, n: unknown, lut: unknown, needM: unknown, acc: unknown): unknown {
  if ((k >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const sub = al_at(subs, k);
    const pcs = al_at(sub, 2n);
    if (vecp(pcs)) {
      return xaCompTmplMatSubs(subs, al_wrap((k + 1n)), n, lut, needM, cons(sub, acc));
    } else {
      const need = (al_eq(needM, sym("all")) ? sym("all") : (needM.get(k) ?? null));
      const pv = (
        ((need === null) || ((!(al_eq(need, sym("all")))) && (al_len(need) === 0n)))
          ? []
          : xaCompTmplPiecesSel(lut, al_at(sub, 0n), head(pcs), tail(pcs), need, 0n, null)
      );
      return xaCompTmplMatSubs(subs, al_wrap((k + 1n)), n, lut, needM, cons([al_at(sub, 0n), al_at(sub, 1n), pv, al_at(sub, 3n)], acc));
    }
  }
}

/** Materialize every deferred pool shard eagerly so fallback paths calling `xa-air-m4b-tmpl-code` always see pool vectors. */
// local
function xaCompTmplMaterializeAll(index: unknown): unknown {
  const subs = al_at(index, 0n);
  const n = al_len(subs);
  const lut = al_at(index, 4n);
  if (((n > 0n) && vecp(al_at(al_at(subs, 0n), 2n)))) {
    return index;
  } else {
    return [
      xaCompTmplMatSubs(subs, 0n, n, lut, sym("all"), null),
      al_at(index, 1n),
      al_at(index, 2n),
      al_at(index, 3n),
      lut,
      al_at(index, 5n),
      al_at(index, 6n)
    ];
  }
}

/** Materialize only the pool pieces referenced by `starts` into `index`, returning `index` unchanged when already eager. */
export function xaCompTmplMaterializePieces(index: unknown, starts: unknown): unknown {
  const subs = al_at(index, 0n);
  const n = al_len(subs);
  const lut = al_at(index, 4n);
  const needM = xaCompTmplScanStartsPieces(starts, subs, lut, new Map());
  if ((al_len(needM) === 0n)) {
    if (((n > 0n) && vecp(al_at(al_at(subs, 0n), 2n)))) {
      return index;
    } else {
      return [
        xaCompTmplMatSubs(subs, 0n, n, lut, needM, null),
        al_at(index, 1n),
        al_at(index, 2n),
        al_at(index, 3n),
        lut,
        al_at(index, 5n),
        al_at(index, 6n)
      ];
    }
  } else {
    return [
      xaCompTmplMatSubs(subs, 0n, n, lut, needM, null),
      al_at(index, 1n),
      al_at(index, 2n),
      al_at(index, 3n),
      lut,
      al_at(index, 5n),
      al_at(index, 6n)
    ];
  }
}

/**
 * Direct-streaming template label decoder inserting `(label -> vbase + pos + off)` straight into `gtbl`
 * (preserving first-definition precedence identically to `xa-par-shift-defs`).
 */
// local
function xaCompTmplDefsDirect(lut: unknown, s: unknown, i: unknown, end: unknown, dict_2: unknown, labels: unknown, vbase: unknown, pos: unknown, gtbl: unknown): unknown {
  if (((i >= end) || (!(al_at(s, i) === 33n)))) {
    return cons(i, gtbl);
  } else if ((al_wrap((i + 3n)) > end)) {
    return xaAirM4bTmplCorrupt();
  } else {
    const j = xaCompTmplSkipToSp(s, al_wrap((i + 3n)), end);
    const g = al_at(dict_2, xaCompTmplIdx2(lut, s, al_wrap((i + 1n))));
    const label = (
      (labels === null)
        ? g
        : (() => {
          const h = xaSbGetVal(g, labels);
          if ((h === null)) {
            return g;
          } else {
            return h;
          }
        })()
    );
    const addr = al_wrap((vbase + al_wrap((pos + xaAirM4bTmplNum(s, al_wrap((i + 3n)), j)))));
    const gtbl1 = ((xaLblGetVal(label, gtbl) === null) ? xaLblPut(label, addr, gtbl) : gtbl);
    return xaCompTmplDefsDirect(lut, s, al_wrap((j + 1n)), end, dict_2, labels, vbase, pos, gtbl1);
  }
}

/** Direct-streaming template code decoder emitting relocations `(label . vbase + next)` and packed bytes straight onto `acc`. */
// local
function xaCompTmplCodeDirect(lut: unknown, s: unknown, i: unknown, end: unknown, sdict: unknown, pieces: unknown, vbase: unknown, pos: unknown, labels: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return cons(pos, acc);
  } else {
    const c = al_at(s, i);
    if ((c === 64n)) {
      const j = al_wrap((i + 3n));
      if (((j <= end) && ((j === end) || (al_at(s, j) === 32n)))) {
        const g = al_at(sdict, xaCompTmplIdx2(lut, s, al_wrap((i + 1n))));
        const label = (
          (labels === null)
            ? g
            : (() => {
              const h = xaSbGetVal(g, labels);
              if ((h === null)) {
                return g;
              } else {
                return h;
              }
            })()
        );
        const next = al_wrap((pos + 4n));
        return xaCompTmplCodeDirect(lut, s, al_wrap((j + 1n)), end, sdict, pieces, vbase, next, labels, cons(cons(label, al_wrap((vbase + next))), acc));
      } else {
        return xaAirM4bTmplCorrupt();
      }
    } else if ((c === 35n)) {
      const j = al_wrap((i + 3n));
      if (((j <= end) && ((j === end) || (al_at(s, j) === 32n)))) {
        const piece = al_at(pieces, xaCompTmplIdx2(lut, s, al_wrap((i + 1n))));
        return xaCompTmplCodeDirect(lut, s, al_wrap((j + 1n)), end, sdict, pieces, vbase, al_wrap((pos + head(piece))), labels, xaRevPrepend(tail(piece), acc));
      } else {
        return xaAirM4bTmplCorrupt();
      }
    } else {
      const r = xaCompTmplRunDirect(lut, s, i, end, pos, acc);
      return xaCompTmplCodeDirect(lut, s, nth(0n, r), end, sdict, pieces, vbase, nth(1n, r), labels, nth(2n, r));
    }
  }
}

/** Direct-streaming template linker writing labels into `gtbl` and code directly onto `acc` (zero `xa-par-pack-cacc`). */
// local
function xaCompTmplLinkDirect(index: unknown, start: unknown, curId: unknown, mod: unknown, vbase: unknown, pos: unknown, acc: unknown, gtbl: unknown): unknown {
  const sub = al_at(al_at(index, 0n), (start & 15n));
  const s = al_at(sub, 0n);
  const dict_2 = al_at(sub, 1n);
  const pieces = al_at(sub, 2n);
  const lut = al_at(index, 4n);
  const off = (start >> 4n);
  const end = stringFind(s, "\n", off);
  const h = al_wrap((off + 3n));
  const hend = xaCompTmplSkipToSp(s, h, end);
  const kind = al_at(s, h);
  const i0 = xaAirM4bTmplSkipDeps(s, al_wrap((hend + 1n)), end);
  const c0 = ((i0 < end) ? al_at(s, i0) : 0n);
  const hasEv = (al_bool((c0 === 36n)) || (al_bool((c0 === 39n)) || al_bool((c0 === 38n))));
  const ev = (
    al_truthy(hasEv)
      ? xaAirM4bTmplEvents(lut, s, i0, end, dict_2, 1n, xaAirM4bCmodSetId(mod, curId), null)
      : null
  );
  const i1 = (al_truthy(hasEv) ? head(ev) : i0);
  const m0 = (al_truthy(hasEv) ? nth(1n, ev) : mod);
  const id1 = (al_truthy(hasEv) ? xaCmodXcmid(m0) : curId);
  const labels = (al_truthy(hasEv) ? nth(2n, ev) : null);
  const nextId = (al_truthy(hasEv) ? nth(3n, ev) : 1n);
  const hasBc = (al_bool((i1 < end)) && al_bool((al_at(s, i1) === 37n)));
  const bc = (al_truthy(hasBc) ? xaAirM4bTmplBclos(lut, s, i1, end, dict_2, null) : null);
  const i2 = (al_truthy(hasBc) ? head(bc) : i1);
  const bclos = (al_truthy(hasBc) ? tail(bc) : null);
  const pad = xaAirM4bRtAlignPad(kind, mod, pos);
  const pos1 = al_wrap((pos + pad));
  const acc1 = ((pad === 0n) ? acc : xaPushNopsRaw(pad, acc));
  const df = xaCompTmplDefsDirect(lut, s, i2, end, dict_2, labels, vbase, pos1, gtbl);
  const i3 = head(df);
  const hasDt = (al_bool((i3 < end)) && al_bool((al_at(s, i3) === 46n)));
  const dt = (al_truthy(hasDt) ? xaAirM4bTmplData(lut, s, i3, end, dict_2, labels, m0) : null);
  const i4 = (al_truthy(hasDt) ? head(dt) : i3);
  const m1 = (al_truthy(hasDt) ? tail(dt) : m0);
  const code = xaCompTmplCodeDirect(lut, s, i4, end, dict_2, pieces, vbase, pos1, labels, acc1);
  const gap = al_wrap((xaAirM4bTmplNum(s, al_wrap((h + 1n)), hend) - nextId));
  if ((gap < 0n)) {
    return xaAirM4bTmplCorrupt();
  } else {
    return [al_wrap((id1 + gap)), m1, head(code), tail(code), tail(df), bclos];
  }
}

/** Link one bucket of template start offsets straight into `(pos acc gtbl)` without intermediate packing. */
// local
function xaCompRtStreamChunkLoop(starts: unknown, curId: unknown, mod: unknown, vbase: unknown, pos: unknown, acc: unknown, gtbl: unknown, collectBcP: unknown, bacc: unknown, tmpl: unknown): unknown {
  if ((starts === null)) {
    return [mod, pos, acc, gtbl, (al_truthy(collectBcP) ? xaAirListToVec(reverse(bacc)) : null)];
  } else {
    const res = xaCompTmplLinkDirect(tmpl, head(starts), curId, mod, vbase, pos, acc, gtbl);
    return xaCompRtStreamChunkLoop(tail(starts), nth(0n, res), nth(1n, res), vbase, nth(2n, res), nth(3n, res), nth(4n, res), collectBcP, (al_truthy(collectBcP) ? cons(nth(5n, res), bacc) : bacc), tmpl);
  }
}

/**
 * Stream all `nworkers` round-robin template buckets directly into `(cmodp sst0)` in exact chunk order `0..nworkers-1`,
 * preserving bit-identical 16-byte chunk padding, label IDs, and module metadata with zero `xa-par-pack-cacc` copies.
 */
// local
function xaCompRtStreamBuckets(bmap: unknown, k: unknown, nworkers: unknown, id0: unknown, cmodp: unknown, cmodEmpty: unknown, tmpl: unknown, vbase: unknown, pos: unknown, gtbl: unknown, acc: unknown, cold: unknown, syms: unknown, symord: unknown, strs: unknown, strord: unknown, bigs: unknown, bigord: unknown, quos: unknown, data: unknown, collectBcP: unknown, bvecs: unknown): unknown {
  if ((k >= nworkers)) {
    const mod2 = xaCmodUpd(
      cmodp,
      _code,
      null,
      _cold,
      cold,
      _id,
      (id0 + ((nworkers + 1n) * 10000000n)),
      _lams,
      null,
      _syms,
      syms,
      _symord,
      symord,
      _strs,
      strs,
      _strord,
      strord,
      _bigs,
      bigs,
      _bigord,
      bigord,
      _quos,
      quos,
      _data,
      data
    );
    return [mod2, [pos, gtbl, acc], (al_truthy(collectBcP) ? xaAirListToVec(reverse(bvecs)) : null)];
  } else {
    const baseId = (id0 + ((k + 1n) * 10000000n));
    const st = reverse(xaSbGetVal(k, bmap));
    const r = xaCompRtStreamChunkLoop(st, baseId, xaAirM4bCmodSetId(cmodEmpty, baseId), vbase, pos, acc, gtbl, collectBcP, null, tmpl);
    const mf = nth(0n, r);
    const pos1 = nth(1n, r);
    const cpad = xaAlign32Pad(pos1);
    const pos2 = al_wrap((pos1 + cpad));
    const acc2 = xaPushNops(cpad, nth(2n, r));
    const csyms = xaCmodXcmsymord(mf);
    const cstrs = xaCmodXcmstrord(mf);
    const cbigs = xaCmodXcmbigord(mf);
    return xaCompRtStreamBuckets(bmap, al_wrap((k + 1n)), nworkers, id0, cmodp, cmodEmpty, tmpl, vbase, pos2, nth(3n, r), acc2, xaAppendFast(xaCmodXcmcold(mf), cold), ((csyms === null) ? syms : xaParMergeInternMap(csyms, syms)), xaAppendFast(csyms, symord), ((cstrs === null) ? strs : xaParMergeInternMap(cstrs, strs)), xaAppendFast(cstrs, strord), ((cbigs === null) ? bigs : xaParMergeInternMap(cbigs, bigs)), xaAppendFast(cbigs, bigord), xaAppendFast(xaCmodXcmquos(mf), quos), xaAppendFast(xaCmodXcmdata(mf), data), collectBcP, (al_truthy(collectBcP) ? cons(nth(4n, r), bvecs) : bvecs));
  }
}

/** Fast template string-label definition decoder appending `(label . addr)` directly to `sdefs` (workers do not use `gtbl`). */
export function xaCompTmplDefs(lut: unknown, s: unknown, i: unknown, end: unknown, dict_2: unknown, labels: unknown, pos: unknown, sdefs: unknown): unknown {
  if (((i >= end) || (!(al_at(s, i) === 33n)))) {
    return cons(i, sdefs);
  } else if ((al_wrap((i + 3n)) > end)) {
    return xaAirM4bTmplCorrupt();
  } else {
    const j = xaCompTmplSkipToSp(s, al_wrap((i + 3n)), end);
    const g = al_at(dict_2, xaCompTmplIdx2(lut, s, al_wrap((i + 1n))));
    const label = (
      (labels === null)
        ? g
        : (() => {
          const h = xaSbGetVal(g, labels);
          if ((h === null)) {
            return g;
          } else {
            return h;
          }
        })()
    );
    const addr = al_wrap((pos + xaAirM4bTmplNum(s, al_wrap((i + 3n)), j)));
    return xaCompTmplDefs(lut, s, al_wrap((j + 1n)), end, dict_2, labels, pos, cons(cons(label, addr), sdefs));
  }
}

/** Fast template code decoder handling fixed-width `@XX`/`#XX` tokens and single-pass base64 runs with zero `string-find` calls. */
export function xaCompTmplCode(lut: unknown, s: unknown, i: unknown, end: unknown, sdict: unknown, pieces: unknown, pos: unknown, labels: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return cons(pos, acc);
  } else {
    const c = al_at(s, i);
    if ((c === 64n)) {
      const j = al_wrap((i + 3n));
      if (((j <= end) && ((j === end) || (al_at(s, j) === 32n)))) {
        const g = al_at(sdict, xaCompTmplIdx2(lut, s, al_wrap((i + 1n))));
        const label = (
          (labels === null)
            ? g
            : (() => {
              const h = xaSbGetVal(g, labels);
              if ((h === null)) {
                return g;
              } else {
                return h;
              }
            })()
        );
        const next = al_wrap((pos + 4n));
        return xaCompTmplCode(lut, s, al_wrap((j + 1n)), end, sdict, pieces, next, labels, cons(cons(label, next), acc));
      } else {
        return xaAirM4bTmplCorrupt();
      }
    } else if ((c === 35n)) {
      const j = al_wrap((i + 3n));
      if (((j <= end) && ((j === end) || (al_at(s, j) === 32n)))) {
        const piece = al_at(pieces, xaCompTmplIdx2(lut, s, al_wrap((i + 1n))));
        return xaCompTmplCode(lut, s, al_wrap((j + 1n)), end, sdict, pieces, al_wrap((pos + head(piece))), labels, xaRevPrepend(tail(piece), acc));
      } else {
        return xaAirM4bTmplCorrupt();
      }
    } else {
      const r = xaCompTmplRunDirect(lut, s, i, end, pos, acc);
      return xaCompTmplCode(lut, s, nth(0n, r), end, sdict, pieces, nth(1n, r), labels, nth(2n, r));
    }
  }
}

/** Fast bit-identical template linker for RT chunks, threading `cur-id`, `pos`, and `acc` directly without dead `gtbl` updates. */
export function xaCompTmplLinkFast(index: unknown, start: unknown, curId: unknown, mod: unknown, pos: unknown, acc: unknown, sdefs: unknown): unknown {
  const sub = al_at(al_at(index, 0n), (start & 15n));
  const s = al_at(sub, 0n);
  const dict_2 = al_at(sub, 1n);
  const pieces = al_at(sub, 2n);
  const lut = al_at(index, 4n);
  const off = (start >> 4n);
  const end = stringFind(s, "\n", off);
  const h = al_wrap((off + 3n));
  const hend = xaCompTmplSkipToSp(s, h, end);
  const kind = al_at(s, h);
  const i0 = xaAirM4bTmplSkipDeps(s, al_wrap((hend + 1n)), end);
  const c0 = ((i0 < end) ? al_at(s, i0) : 0n);
  const hasEv = (al_bool((c0 === 36n)) || (al_bool((c0 === 39n)) || al_bool((c0 === 38n))));
  const ev = (
    al_truthy(hasEv)
      ? xaAirM4bTmplEvents(lut, s, i0, end, dict_2, 1n, xaAirM4bCmodSetId(mod, curId), null)
      : null
  );
  const i1 = (al_truthy(hasEv) ? head(ev) : i0);
  const m0 = (al_truthy(hasEv) ? nth(1n, ev) : mod);
  const id1 = (al_truthy(hasEv) ? xaCmodXcmid(m0) : curId);
  const labels = (al_truthy(hasEv) ? nth(2n, ev) : null);
  const nextId = (al_truthy(hasEv) ? nth(3n, ev) : 1n);
  const hasBc = (al_bool((i1 < end)) && al_bool((al_at(s, i1) === 37n)));
  const bc = (al_truthy(hasBc) ? xaAirM4bTmplBclos(lut, s, i1, end, dict_2, null) : null);
  const i2 = (al_truthy(hasBc) ? head(bc) : i1);
  const bclos = (al_truthy(hasBc) ? tail(bc) : null);
  const pad = xaAirM4bRtAlignPad(kind, mod, pos);
  const pos1 = al_wrap((pos + pad));
  const acc1 = ((pad === 0n) ? acc : xaPushNopsRaw(pad, acc));
  const df = xaCompTmplDefs(lut, s, i2, end, dict_2, labels, pos1, sdefs);
  const i3 = head(df);
  const hasDt = (al_bool((i3 < end)) && al_bool((al_at(s, i3) === 46n)));
  const dt = (al_truthy(hasDt) ? xaAirM4bTmplData(lut, s, i3, end, dict_2, labels, m0) : null);
  const i4 = (al_truthy(hasDt) ? head(dt) : i3);
  const m1 = (al_truthy(hasDt) ? tail(dt) : m0);
  const code = xaCompTmplCode(lut, s, i4, end, dict_2, pieces, pos1, labels, acc1);
  const gap = al_wrap((xaAirM4bTmplNum(s, al_wrap((h + 1n)), hend) - nextId));
  if ((gap < 0n)) {
    return xaAirM4bTmplCorrupt();
  } else {
    return [al_wrap((id1 + gap)), m1, head(code), tail(code), tail(df), bclos];
  }
}

/** Insert every alternate entry-point symbol from an `(entry name ...)` attribute into `acc`. */
export function xaCompRtRegEntryKeyNames(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaCompRtRegEntryKeyNames(tail(names), xaSbPut(al_str(head(names)), true, acc));
  }
}

/** Record alternate `(entry name ...)` labels from routine attributes as `name -> t` keys without allocating descriptor tuples. */
export function xaCompRtRegAliasKeys(attrs: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return acc;
  } else {
    const it = head(attrs);
    if ((pairp(it) && al_equal(al_str(head(it)), "entry"))) {
      return xaCompRtRegAliasKeys(tail(attrs), xaCompRtRegEntryKeyNames(tail(it), acc));
    } else {
      return xaCompRtRegAliasKeys(tail(attrs), acc);
    }
  }
}

/** Single-pass walk over `xa-air-rt-full-merged-forms` extracting `(data rforms key-map)` without scanning `sigs` or arities. */
export function xaCompRtFullFastLoop(forms: unknown, dataRev: unknown, rformsRev: unknown, keyM: unknown): unknown {
  if ((forms === null)) {
    return [reverse(dataRev), reverse(rformsRev), xaAirRtAddTrampLbls(keyM)];
  } else {
    const f = head(forms);
    if ((pairp(f) && al_equal(xaAirRtKwStr(head(f)), "data"))) {
      const dr = xaAirParseData(f);
      if (al_truthy(xaAirErrP(dr))) {
        throw new Error(tail(dr));
      } else {
        return xaCompRtFullFastLoop(tail(forms), cons(tail(dr), dataRev), rformsRev, keyM);
      }
    } else if ((pairp(f) && al_equal(xaAirRtKwStr(head(f)), "routine"))) {
      const hdr = xaAirRtParseRoutineHdr(f);
      const nm = nth(0n, hdr);
      const km1 = xaCompRtRegAliasKeys(nth(3n, hdr), xaSbPut(nm, true, keyM));
      return xaCompRtFullFastLoop(tail(forms), dataRev, cons(f, rformsRev), km1);
    } else {
      throw new Error("xa-air-rt: unknown module form");
    }
  }
}

/** Fast replacement for `xa-air-rt-full-raw-and-lbl-map` returning `(data rforms nil key-map)` in one pass (sigs lazy). */
export function xaCompRtFullFast(): unknown {
  const r = xaCompRtFullFastLoop(xaAirRtFullMergedForms(), null, null, new Map());
  return [nth(0n, r), nth(1n, r), null, nth(2n, r)];
}

/**
 * Resolve every routine (a raw form, or the name a template-selected runtime carries) to its template byte offset;
 * returns nil if any routine lacks a template.
 */
export function xaCompRtTmplStarts(rforms: unknown, tmpl: unknown, mod: unknown, acc: unknown): unknown {
  if ((rforms === null)) {
    return reverse(acc);
  } else {
    const f = head(rforms);
    const st = xaAirM4bTmplFind(tmpl, (stringp(f) ? f : xaAirRtRoutineName(f)), mod);
    if ((st === null)) {
      return null;
    } else {
      return xaCompRtTmplStarts(tail(rforms), tmpl, mod, cons(st, acc));
    }
  }
}

/** Link one slice of pre-resolved template start offsets into `(mod (pos nil acc) sdefs bclos)` without dead `gtbl` work. */
export function xaCompRtTmplChunkLoop(starts: unknown, curId: unknown, mod: unknown, pos: unknown, acc: unknown, sdefs: unknown, collectBcP: unknown, bacc: unknown, tmpl: unknown): unknown {
  if ((starts === null)) {
    return [
      xaAirM4bCmodSetId(mod, curId),
      [pos, null, acc],
      sdefs,
      (al_truthy(collectBcP) ? reverse(bacc) : null)
    ];
  } else {
    const res = xaCompTmplLinkFast(tmpl, head(starts), curId, mod, pos, acc, sdefs);
    return xaCompRtTmplChunkLoop(tail(starts), nth(0n, res), nth(1n, res), nth(2n, res), nth(3n, res), nth(4n, res), collectBcP, (al_truthy(collectBcP) ? cons(nth(5n, res), bacc) : bacc), tmpl);
  }
}

/** Lean parallel worker linking a chunk of pre-resolved runtime template offsets into a packed 12-element chunk record. */
export function xaCompRtParTmplChunk(task: unknown): unknown {
  const baseId = nth(0n, task);
  const chunkStarts = nth(1n, task);
  const mod1b = nth(2n, task);
  const tmpl = nth(3n, task);
  const collectBcP = nth(4n, task);
  const m0 = xaCmodUpd(
    mod1b,
    _code,
    null,
    _cold,
    null,
    _id,
    baseId,
    _lams,
    null,
    _symord,
    null,
    _strord,
    null,
    _bigord,
    null,
    _quos,
    null,
    _data,
    null
  );
  const res = xaCompRtTmplChunkLoop(chunkStarts, baseId, m0, 0n, null, null, collectBcP, null, tmpl);
  const mf = nth(0n, res);
  const csst = nth(1n, res);
  const cpos0 = head(csst);
  const cpad = xaAlign32Pad(cpos0);
  const cpos = al_wrap((cpos0 + cpad));
  const cacc = xaPushNops(cpad, nth(2n, csst));
  const packed = xaParPackCacc(cacc, 0n, null, null);
  return [
    cpos,
    nth(0n, packed),
    nth(1n, packed),
    nth(2n, packed),
    nth(2n, res),
    xaCmodXcmcold(mf),
    xaCmodXcmsymord(mf),
    xaCmodXcmstrord(mf),
    xaCmodXcmbigord(mf),
    xaCmodXcmquos(mf),
    xaCmodXcmdata(mf),
    nth(3n, res)
  ];
}

/** Filter raw `(data lbl kind payload)` forms against `visited` (and optional `pal-m`), parsing only live records. */
// local
function xaCompRtLiveFromForms(forms: unknown, palM: unknown, visited: unknown, checkFfiP: unknown, acc: unknown, em: unknown): unknown {
  if ((forms === null)) {
    return cons(acc, em);
  } else {
    const f = head(forms);
    const lbl = ((pairp(f) && pairp(tail(f))) ? head(tail(f)) : null);
    if ((stringp(lbl) &&
      visited.has(lbl) &&
      ((palM === null) || (!palM.has(lbl))) &&
      ((!al_truthy(checkFfiP)) ||
        (!al_truthy(xaAirRtPalFfiStrP(lbl))) ||
        visited.has("rt_ffi_trap_msg")))) {
      const dr = xaAirParseData(f);
      if (al_truthy(xaAirErrP(dr))) {
        throw new Error(tail(dr));
      } else {
        return xaCompRtLiveFromForms(tail(forms), palM, visited, checkFfiP, cons(tail(dr), acc), mapPut(em, lbl, true));
      }
    } else {
      return xaCompRtLiveFromForms(tail(forms), palM, visited, checkFfiP, acc, em);
    }
  }
}

/** Append a parsed `(lbl kind payload)` record onto `(acc . em)` when `lbl` is live in `visited`. */
// local
function xaCompRtAddRaw(lbl: unknown, payload: unknown, visited: unknown, acc: unknown, em: unknown): unknown {
  if (visited.has(lbl)) {
    const dr = xaAirParseData([sym("data"), lbl, "raw", payload]);
    if (al_truthy(xaAirErrP(dr))) {
      throw new Error(tail(dr));
    } else {
      return cons(cons(tail(dr), acc), mapPut(em, lbl, true));
    }
  } else {
    return cons(acc, em);
  }
}

/** Scan `visited` keys once to collect `rt_d_*` labels and compute a bitmask of active optional runtime data groups. */
// local
function xaCompRtScanVisited(ks: unknown, gmask: unknown, rtds: unknown): unknown {
  if ((ks === null)) {
    return cons(gmask, rtds);
  } else {
    const k = head(ks);
    if ((!stringp(k))) {
      return xaCompRtScanVisited(tail(ks), gmask, rtds);
    } else if (al_equal(k, "rt_ffi_trap_msg")) {
      return xaCompRtScanVisited(tail(ks), (gmask | 32n), rtds);
    } else if (al_truthy(stringEqAt(k, 0n, "rt_d_"))) {
      const m1 = ((al_truthy(stringEqAt(k, 5n, "w1n_")) ||
        al_truthy(stringEqAt(k, 5n, "ryu_")) ||
        al_equal(k, "rt_d_digits100") ||
        al_equal(k, "rt_d_f64_pow10") ||
        al_equal(k, "rt_d_zero_str") ||
        al_equal(k, "rt_d_nan") ||
        al_equal(k, "rt_d_inf") ||
        al_equal(k, "rt_d_neg_inf") ||
        al_equal(k, "rt_d_pos_zero") ||
        al_equal(k, "rt_d_neg_zero") ||
        al_equal(k, "rt_d_msg_f64_int") ||
        al_equal(k, "rt_d_msg_bits_f64")) ? (gmask | 1n) : (al_truthy(stringEqAt(k, 5n, "w1s_")) ? (gmask | 2n) : (al_truthy(stringEqAt(k, 5n, "w1f_")) ? (gmask | 4n) : (al_truthy(stringEqAt(k, 5n, "w1u_")) ? (gmask | 8n) : (al_truthy(stringEqAt(k, 5n, "w2p_")) ? (gmask | 16n) : gmask)))));
      return xaCompRtScanVisited(tail(ks), m1, cons(k, rtds));
    } else {
      return xaCompRtScanVisited(tail(ks), gmask, rtds);
    }
  }
}

/** Materialize only the live `w1n` numeric runtime data records in exact `xa-air-rt-w1n-data` order. */
// local
function xaCompRtLiveW1n(visited: unknown, acc: unknown, em: unknown): unknown {
  const s0 = xaCompRtLiveFromForms([
    [
      sym("data"),
      "rt_d_msg_f64_int",
      "string",
      "f64->int: value is NaN, infinite, or outside the 64-bit integer range\n"
    ],
    [
      sym("data"),
      "rt_d_msg_bits_f64",
      "string",
      "bits->f64 expects an integer from 0 to 18446744073709551615\n"
    ],
    [sym("data"), "rt_d_nan", "string", "nan"],
    [sym("data"), "rt_d_inf", "string", "inf"],
    [sym("data"), "rt_d_neg_inf", "string", "-inf"],
    [sym("data"), "rt_d_pos_zero", "string", "0.0"],
    [sym("data"), "rt_d_neg_zero", "string", "-0.0"],
    [sym("data"), "rt_d_zero_str", "string", "0"],
    [sym("data"), "rt_d_w1n_sb_mem", "string", "Sandbox memory limit exceeded"],
    [
      sym("data"),
      "rt_d_digits100",
      "string",
      "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
    ]
  ], null, visited, null, acc, em);
  const s1 = (
    visited.has("rt_d_w1n_i100_strs")
      ? xaCompRtAddRaw("rt_d_w1n_i100_strs", xaAirRtW1nI100StrsRev(99n, null), visited, head(s0), tail(s0))
      : s0
  );
  const s2 = (
    visited.has("rt_d_f64_pow10")
      ? xaCompRtAddRaw("rt_d_f64_pow10", xaAirRtW1nU64sBytes(xaAirRtW1nF64Pow10List(), null), visited, head(s1), tail(s1))
      : s1
  );
  const s3 = (
    visited.has("rt_d_w1n_ryu_hot_pos")
      ? xaCompRtAddRaw("rt_d_w1n_ryu_hot_pos", xaAirRtW1nU64sBytes(xaAirRtW1nRyuHot(0n, 1n, 1n, null, null), null), visited, head(s2), tail(s2))
      : s2
  );
  const s4 = (
    visited.has("rt_d_w1n_ryu_hot_inv")
      ? xaCompRtAddRaw("rt_d_w1n_ryu_hot_inv", xaAirRtW1nU64sBytes(xaAirRtW1nRyuHot(0n, 1n, 1n, true, null), null), visited, head(s3), tail(s3))
      : s3
  );
  const s5 = (
    visited.has("rt_d_ryu_pow10_u64")
      ? xaCompRtAddRaw("rt_d_ryu_pow10_u64", xaAirRtW1nU64sBytes(xaAirRtW1nPow10U64List(), null), visited, head(s4), tail(s4))
      : s4
  );
  const s6 = (
    visited.has("rt_d_w1n_p5div")
      ? xaCompRtAddRaw("rt_d_w1n_p5div", xaAirRtW1nU64sBytes(xaAirRtW1nP5divList(0n, 1n, 1n, null), null), visited, head(s5), tail(s5))
      : s5
  );
  const s7 = (
    visited.has("rt_d_ryu_p5")
      ? xaCompRtAddRaw("rt_d_ryu_p5", xaAirRtW1nU64sBytes(xaAirRtW1nP5ListLoop(26n, 1n, null), null), visited, head(s6), tail(s6))
      : s6
  );
  const s8 = (
    visited.has("rt_d_ryu_bsp")
      ? xaCompRtAddRaw("rt_d_ryu_bsp", xaAirRtW1nU64sBytes(xaAirRtW1nRyuBspList(), null), visited, head(s7), tail(s7))
      : s7
  );
  const s9 = (
    visited.has("rt_d_ryu_binv")
      ? xaCompRtAddRaw("rt_d_ryu_binv", xaAirRtW1nU64sBytes(xaAirRtW1nRyuBinvList(), null), visited, head(s8), tail(s8))
      : s8
  );
  const s10 = (
    visited.has("rt_d_ryu_csp")
      ? xaCompRtAddRaw("rt_d_ryu_csp", xaAirRtW1nU64sBytes(xaAirRtW1nRyuCspList(), null), visited, head(s9), tail(s9))
      : s9
  );
  if (visited.has("rt_d_ryu_cinv")) {
    return xaCompRtAddRaw("rt_d_ryu_cinv", xaAirRtW1nU64sBytes(xaAirRtW1nRyuCinvList(), null), visited, head(s10), tail(s10));
  } else {
    return s10;
  }
}

/** Materialize only the live `w1d` primary raw tables in exact `xa-air-rt-w1d-data` order. */
// local
function xaCompRtLiveW1dRaws(visited: unknown, acc: unknown, em: unknown): unknown {
  const s0 = (
    visited.has("rt_d_empty_map_raw")
      ? xaCompRtAddRaw("rt_d_empty_map_raw", [168n, 24n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 7n, 0n, 0n, 0n, 0n, 0n, 0n, 0n], visited, acc, em)
      : cons(acc, em)
  );
  const s1 = (
    visited.has("rt_d_byte_strs")
      ? xaCompRtAddRaw("rt_d_byte_strs", xaAirRtW1dByteStrsRev(255n, null), visited, head(s0), tail(s0))
      : s0
  );
  const s2 = (
    visited.has("rt_d_sha_h0")
      ? xaCompRtAddRaw("rt_d_sha_h0", xaAirRtW1dU32sToLe(
        [
          1779033703n,
          3144134277n,
          1013904242n,
          2773480762n,
          1359893119n,
          2600822924n,
          528734635n,
          1541459225n
        ]
      ), visited, head(s1), tail(s1))
      : s1
  );
  const s3 = (
    visited.has("rt_d_sha_k")
      ? xaCompRtAddRaw("rt_d_sha_k", xaAirRtW1dU32sToLe(xaRtActShaKList()), visited, head(s2), tail(s2))
      : s2
  );
  const s4 = (
    visited.has("rt_d_sha_k64")
      ? xaCompRtAddRaw("rt_d_sha_k64", xaAirRtW1dU32sToU64Le(xaRtActShaKList()), visited, head(s3), tail(s3))
      : s3
  );
  const s5 = (
    visited.has("rt_d_lut_ws")
      ? xaCompRtAddRaw("rt_d_lut_ws", xaAirRtW1dLut256Rev(255n, [9n, 10n, 13n, 32n], null), visited, head(s4), tail(s4))
      : s4
  );
  const s6 = (
    visited.has("rt_d_lut_delim")
      ? xaCompRtAddRaw("rt_d_lut_delim", xaAirRtW1dLut256Rev(255n, [9n, 10n, 13n, 32n, 34n, 39n, 40n, 41n, 44n, 59n, 96n], null), visited, head(s5), tail(s5))
      : s5
  );
  const s7 = (
    visited.has("rt_d_simd_ws")
      ? xaCompRtAddRaw("rt_d_simd_ws", xaAirRtW1dSplats32Rev([32n, 13n, 10n, 9n], null), visited, head(s6), tail(s6))
      : s6
  );
  const s8 = (
    visited.has("rt_d_simd_hmask")
      ? xaCompRtAddRaw("rt_d_simd_hmask", xaAirRtW1dHmaskRev(32n, null), visited, head(s7), tail(s7))
      : s7
  );
  const s9 = (
    visited.has("rt_d_simd_delim")
      ? xaCompRtAddRaw("rt_d_simd_delim", xaAirRtW1dSplats32Rev([96n, 59n, 44n, 41n, 40n, 39n, 34n, 32n, 13n, 10n, 9n], null), visited, head(s8), tail(s8))
      : s8
  );
  const s10 = (
    visited.has("rt_d_simd_atom_k")
      ? xaCompRtAddRaw("rt_d_simd_atom_k", xaAirRtW1dSplats32Rev([96n, 59n, 211n], null), visited, head(s9), tail(s9))
      : s9
  );
  const s11 = (
    visited.has("rt_d_bit32")
      ? xaCompRtAddRaw("rt_d_bit32", xaAirRtW1dU32sToLe(
        [
          1n,
          2n,
          4n,
          8n,
          16n,
          32n,
          64n,
          128n,
          256n,
          512n,
          1024n,
          2048n,
          4096n,
          8192n,
          16384n,
          32768n,
          65536n,
          131072n,
          262144n,
          524288n,
          1048576n,
          2097152n,
          4194304n,
          8388608n,
          16777216n,
          33554432n,
          67108864n,
          134217728n,
          268435456n,
          536870912n,
          1073741824n,
          2147483648n
        ]
      ), visited, head(s10), tail(s10))
      : s10
  );
  const s12 = (
    visited.has("rt_d_hmac_consts")
      ? xaCompRtAddRaw("rt_d_hmac_consts", [
        54n,
        54n,
        54n,
        54n,
        54n,
        54n,
        54n,
        54n,
        54n,
        54n,
        54n,
        54n,
        54n,
        54n,
        54n,
        54n,
        92n,
        92n,
        92n,
        92n,
        92n,
        92n,
        92n,
        92n,
        92n,
        92n,
        92n,
        92n,
        92n,
        92n,
        92n,
        92n,
        128n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        3n,
        0n
      ], visited, head(s11), tail(s11))
      : s11
  );
  const s13 = (
    visited.has("rt_d_crc32c_s8")
      ? xaCompRtAddRaw("rt_d_crc32c_s8", xaAirRtW1dCrc32cS8Bytes(), visited, head(s12), tail(s12))
      : s12
  );
  if (visited.has("rt_d_mask8_idx")) {
    return xaCompRtAddRaw("rt_d_mask8_idx", xaAirRtW1dMask8Bytes(), visited, head(s13), tail(s13));
  } else {
    return s13;
  }
}

/** Materialize only the live `w1d` crypto/html sub-group data records in exact `xa-air-rt-w1d-data` order. */
// local
function xaCompRtLiveW1dSubs(visited: unknown, acc: unknown, em: unknown): unknown {
  const s0 = (
    visited.has("rt_d_simd_html")
      ? xaCompRtLiveFromForms(xaAirRtW1dHtmlData(), null, visited, null, acc, em)
      : cons(acc, em)
  );
  const s1 = xaCompRtLiveFromForms([
    [sym("data"), "rt_d_aead_hw_flags", "raw", [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]],
    [sym("data"), "rt_d_aead_bad_key", "string", "AEAD: invalid key length\n"],
    [sym("data"), "rt_d_aead_bad_nonce", "string", "AEAD: invalid nonce length\n"],
    [sym("data"), "rt_d_aead_bad_blk", "string", "AES-128-ECB: block must be 16 bytes\n"],
    [sym("data"), "rt_d_aes256_ecb_bad_key", "string", "AES-256-ECB: key must be 32 bytes\n"],
    [sym("data"), "rt_d_aes256_ecb_bad_blk", "string", "AES-256-ECB: block must be 16 bytes\n"],
    [sym("data"), "rt_d_aes128_dec_bad_key", "string", "AES-128-ECB-decrypt: key must be 16 bytes\n"],
    [sym("data"), "rt_d_aes128_dec_bad_blk", "string", "AES-128-ECB-decrypt: block must be 16 bytes\n"],
    [sym("data"), "rt_d_aes256_dec_bad_key", "string", "AES-256-ECB-decrypt: key must be 32 bytes\n"],
    [sym("data"), "rt_d_aes256_dec_bad_blk", "string", "AES-256-ECB-decrypt: block must be 16 bytes\n"],
    [sym("data"), "rt_d_aes128_cbc_bad_key", "string", "AES-128-CBC-MAC: key must be 16 bytes\n"],
    [sym("data"), "rt_d_aes128_cbc_bad_iv", "string", "AES-128-CBC-MAC: iv must be 16 bytes\n"],
    [
      sym("data"),
      "rt_d_aes128_cbc_bad_blks",
      "string",
      "AES-128-CBC-MAC: blocks length must be a multiple of 16 bytes\n"
    ],
    [sym("data"), "rt_d_aes128_ctr_bad_key", "string", "AES-128-CTR32BE: key must be 16 bytes\n"],
    [sym("data"), "rt_d_aes128_ctr_bad_iv", "string", "AES-128-CTR32BE: iv must be 16 bytes\n"],
    [
      sym("data"),
      "rt_d_aead_too_long",
      "string",
      "AEAD: plaintext exceeds the per-nonce length limit\n"
    ],
    [
      sym("data"),
      "rt_d_aes_rcon",
      "raw",
      [1n, 2n, 4n, 8n, 16n, 32n, 64n, 128n, 27n, 54n, 0n, 0n, 0n, 0n, 0n, 0n]
    ]
  ], null, visited, null, head(s0), tail(s0));
  const s2 = (
    (visited.has("rt_d_keccak_rc") ||
      visited.has("rt_d_keccak_bad") ||
      visited.has("rt_d_pqc_hw_flags"))
      ? xaCompRtLiveFromForms(xaAirRtW1dKeccakData(), null, visited, null, head(s1), tail(s1))
      : s1
  );
  const s3 = (
    (visited.has("rt_d_mldsa_zeta") ||
      visited.has("rt_d_mlkem_zeta") ||
      visited.has("rt_d_pq_ntt_aux") ||
      visited.has("rt_d_pq_mul_zeta") ||
      visited.has("rt_d_pq_ntt_bad") ||
      visited.has("rt_d_pq_mul_bad"))
      ? xaCompRtLiveFromForms(xaAirRtW1dPqData(), null, visited, null, head(s2), tail(s2))
      : s2
  );
  const s4 = (
    (visited.has("rt_d_sha512_k") ||
      visited.has("rt_d_sha512_iv") ||
      visited.has("rt_d_sha384_iv") ||
      visited.has("rt_d_sha512_hw_flags"))
      ? xaCompRtLiveFromForms(xaAirRtW1dSha512Data(), null, visited, null, head(s3), tail(s3))
      : s3
  );
  const s5 = (
    (visited.has("rt_d_ecc_hw_flags") || visited.has("rt_d_ecc_bad"))
      ? xaCompRtLiveFromForms(xaAirRtW1dEccData(), null, visited, null, head(s4), tail(s4))
      : s4
  );
  const s6 = (
    (visited.has("rt_d_blake2b_iv") || visited.has("rt_d_blake2b_bad"))
      ? xaCompRtLiveFromForms(xaAirRtW1dBlake2bData(), null, visited, null, head(s5), tail(s5))
      : s5
  );
  const s7 = (
    visited.has("rt_d_sha1_iv")
      ? xaCompRtLiveFromForms(xaAirRtW1dSha1Data(), null, visited, null, head(s6), tail(s6))
      : s6
  );
  const s8 = (
    visited.has("rt_d_hmac_sha256_bad_st")
      ? xaCompRtLiveFromForms(xaAirRtW1dHmacData(), null, visited, null, head(s7), tail(s7))
      : s7
  );
  const s9 = (
    (visited.has("rt_d_modexp_hw_flags") || visited.has("rt_d_modexp_bad"))
      ? xaCompRtLiveFromForms(xaAirRtW1dModexpData(), null, visited, null, head(s8), tail(s8))
      : s8
  );
  if ((visited.has("rt_d_sslot_hdr") || visited.has("rt_d_sslot_bad"))) {
    return xaCompRtLiveFromForms(xaAirRtW1dSivData(), null, visited, null, head(s9), tail(s9));
  } else {
    return s9;
  }
}

/** Materialize only the live `w1d` data records in exact `xa-air-rt-w1d-data` order. */
// local
function xaCompRtLiveW1d(visited: unknown, acc: unknown, em: unknown): unknown {
  const s0 = xaCompRtLiveW1dRaws(visited, acc, em);
  const s1 = xaCompRtLiveFromForms([
    [sym("data"), "rt_d_msg_not_map", "string", "Expected map\n"],
    [sym("data"), "rt_d_msg_not_slice", "string", "Expected slice\n"],
    [sym("data"), "rt_d_msg_depth", "string", "Maximum recursion depth exceeded\n"],
    [
      sym("data"),
      "rt_d_msg_i32_rng",
      "string",
      "i32 element out of range (expected -2147483648..2147483647)\n"
    ],
    [sym("data"), "rt_d_msg_u8_rng", "string", "u8 element out of range (expected 0..255)\n"],
    [sym("data"), "rt_d_msg_f32add_len", "string", "f32-vec-add length mismatch\n"],
    [sym("data"), "rt_d_msg_i32add_len", "string", "i32-vec-add length mismatch\n"],
    [sym("data"), "rt_d_msg_nul", "string", "Path contains interior NUL byte\n"],
    [sym("data"), "rt_d_msg_map_odd", "string", "map expects even number of key/value arguments\n"],
    [sym("data"), "rt_d_fmt_map_pfx", "string", "#<map:"],
    [sym("data"), "rt_d_fmt_pid_pfx", "string", "#<pid:"],
    [sym("data"), "rt_d_fmt_fut", "string", "#<future>"],
    [sym("data"), "rt_d_fmt_f64v_pfx", "string", "#<f64-vec:"],
    [sym("data"), "rt_d_fmt_i64v_pfx", "string", "#<i64-vec:"],
    [sym("data"), "rt_d_fmt_f32v_pfx", "string", "#<f32-vec:"],
    [sym("data"), "rt_d_fmt_i32v_pfx", "string", "#<i32-vec:"],
    [sym("data"), "rt_d_fmt_u8v_pfx", "string", "#<u8-vec:"],
    [sym("data"), "rt_d_ef_strbuf", "string", "strbuf: expected builder, got "],
    [sym("data"), "rt_d_fmt_gt", "string", ">"],
    [sym("data"), "rt_d_fmt_squote", "string", "'"],
    [sym("data"), "rt_d_fmt_dotch", "string", "."],
    [sym("data"), "rt_d_fmt_bar", "string", "|"],
    [sym("data"), "rt_d_fmt_esc_nl", "string", "\\n"],
    [sym("data"), "rt_d_fmt_esc_tab", "string", "\\t"],
    [sym("data"), "rt_d_fmt_esc_cr", "string", "\\r"],
    [sym("data"), "rt_d_w1d_io", "string", "File I/O error\n"]
  ], null, visited, null, head(s0), tail(s0));
  return xaCompRtLiveW1dSubs(visited, head(s1), tail(s1));
}

/** Verify every visited `rt_d_*` label (excluding static-dropped PAL labels) was accounted for by the lazy selector. */
// local
function xaCompRtRtdsCompleteP(rtds: unknown, em: unknown, hasFfiP: unknown): unknown {
  if ((rtds === null)) {
    return true;
  } else {
    const lbl = head(rtds);
    if ((em.has(lbl) ||
      al_equal(lbl, "rt_d_sym_t") ||
      al_truthy(stringEqAt(lbl, 0n, "rt_d_lib_")) ||
      ((!al_truthy(hasFfiP)) && al_truthy(xaAirRtPalFfiStrP(lbl))))) {
      return xaCompRtRtdsCompleteP(tail(rtds), em, hasFfiP);
    } else {
      return null;
    }
  }
}

/**
 * Lazily materialize live static x86-64 portable data records in exact merged order, skipping dead Ryu/PQ/AEAD/CRC/PAL
 * table generators and falling back automatically to the full walk if any unrecognized `rt_d_*` label appears.
 */
export function xaCompRtLiveDataSelect(visited: unknown): unknown {
  const sc = xaCompRtScanVisited(mapKeys(visited), 0n, null);
  const gm = head(sc);
  const rtds = tail(sc);
  const s0 = xaCompRtLiveFromForms(xaAirRtCoreData(), null, visited, null, null, new Map());
  const s1 = (((gm & 1n) === 0n) ? s0 : xaCompRtLiveW1n(visited, head(s0), tail(s0)));
  const s2 = xaCompRtLiveW1d(visited, head(s1), tail(s1));
  const s3 = (
    ((gm & 2n) === 0n)
      ? s2
      : xaCompRtLiveFromForms(xaAirRtW1sData(), null, visited, null, head(s2), tail(s2))
  );
  const s4 = (
    ((gm & 4n) === 0n)
      ? s3
      : xaCompRtLiveFromForms(xaAirRtW1fData(), null, visited, null, head(s3), tail(s3))
  );
  const s5 = (
    ((gm & 8n) === 0n)
      ? s4
      : xaCompRtLiveFromForms(xaAirRtW1uData(), null, visited, null, head(s4), tail(s4))
  );
  const s6 = xaCompRtLiveFromForms(xaAirRtW2sData(), null, visited, null, head(s5), tail(s5));
  const s7 = (
    ((gm & 16n) === 0n)
      ? s6
      : xaCompRtLiveFromForms(xaAirRtW2pData(), null, visited, null, head(s6), tail(s6))
  );
  const hasFfiP = al_bool((!((gm & 32n) === 0n)));
  const s8 = (
    al_truthy(hasFfiP)
      ? (() => {
        const pal = xaAirRtPalData();
        const palM = xaAirM4bStaticPalLabels(pal);
        return xaCompRtLiveFromForms(pal, palM, visited, true, head(s7), tail(s7));
      })()
      : s7
  );
  if (al_truthy(xaCompRtRtdsCompleteP(rtds, tail(s8), hasFfiP))) {
    return reverse(head(s8));
  } else {
    const pal = xaAirRtPalData();
    return xaAirRtLiveDataForms(xaAirRtFullDataFormsPal(pal), xaAirM4bStaticPalLabels(pal), visited, null);
  }
}

/** Build a vector of lean template-only RT worker tasks from round-robin buckets of start offsets. */
export function xaCompRtBuildTmplTasks(bmap: unknown, k: unknown, nworkers: unknown, id0: unknown, idStep: unknown, cmodw: unknown, tmpl: unknown, collectBcP: unknown, acc: unknown): unknown {
  if ((k >= nworkers)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const task = [(id0 + ((k + 1n) * idStep)), reverse(xaSbGetVal(k, bmap)), cmodw, tmpl, collectBcP];
    return xaCompRtBuildTmplTasks(bmap, al_wrap((k + 1n)), nworkers, id0, idStep, cmodw, tmpl, collectBcP, cons(task, acc));
  }
}

/**
 * Lower raw runtime routines and compile them like `xa-air-par-compile-fns` (identical code, IDs and chunking),
 * preferring fast template-only workers when every routine hits the template table and falling back lazily otherwise.
 * `rforms` holds raw forms or, from the template-only selection, routine names (mapped back to forms before lowering).
 * Returns (cmod sst per-routine-bclo-lists-in-module-order); the lists are nil when `bclo-tbl` is nil.
 */
export function xaAirParLowerCompileRt(rforms: unknown, targetS: unknown, sigs: unknown, bcloTbl: unknown, modData: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, sst0: unknown, tmpl: unknown): unknown {
  const n = xaListLen(rforms);
  if (((n >= 1n) && (xaCmodSandboxP(cmod) === null))) {
    const cmodp = xaAirPreinternDataLoop(modData, cmod);
    const nworkers = ((n >= 48n) ? 8n : 1n);
    const id0 = xaCmodXcmid(cmodp);
    const starts = xaCompRtTmplStarts(rforms, tmpl, cmodp, null);
    if ((!(starts === null))) {
      const tmpl1 = xaCompTmplMaterializePieces(tmpl, starts);
      const bmap = xaAirRrDealLoop(starts, 0n, nworkers, new Map());
      const pos0 = head(sst0);
      const pad0 = xaAlign32Pad(pos0);
      const pos0a = al_wrap((pos0 + pad0));
      const acc0a = xaPushNops(pad0, nth(2n, sst0));
      const cmodEmpty = xaCmodUpd(
        cmodp,
        _code,
        null,
        _cold,
        null,
        _lams,
        null,
        _symord,
        null,
        _strord,
        null,
        _bigord,
        null,
        _quos,
        null,
        _data,
        null
      );
      const collectBcP = al_bool((!(bcloTbl === null)));
      const sr = xaCompRtStreamBuckets(bmap, 0n, nworkers, id0, cmodp, cmodEmpty, tmpl1, 4194304n, pos0a, nth(1n, sst0), acc0a, xaCmodXcmcold(cmodp), xaCmodXcmsyms(cmodp), xaCmodXcmsymord(cmodp), xaCmodXcmstrs(cmodp), xaCmodXcmstrord(cmodp), xaCmodXcmbigs(cmodp), xaCmodXcmbigord(cmodp), xaCmodXcmquos(cmodp), xaCmodXcmdata(cmodp), collectBcP, null);
      return [
        nth(0n, sr),
        nth(1n, sr),
        (al_truthy(collectBcP) ? xaAirRrUnchunkLoop(nth(2n, sr), 0n, n, nworkers, null) : null)
      ];
    } else {
      const cmodw = xaAirStripCmodWorker(cmodp, xaCmodXcmprof(cmodp));
      const tmplFull = ((tmpl === null) ? null : xaCompTmplMaterializeAll(tmpl));
      const fullForms = xaAirRtFullMergedForms();
      const sigs1 = ((sigs === null) ? xaAirRtScanModSigs(fullForms, xaAirRtDefaultSigs()) : sigs);
      const flm1 = ((sigs === null) ? xaAirRtAddTrampLbls(xaAirRtHdrLblLoop(fullForms, new Map())) : fnLblMap);
      const dm1 = ((dataMap === null) ? xaBeX64BuildDataMapLoop(modData, new Map()) : dataMap);
      const tasks = xaAirSplitChunksRr(xaAirRtNamedForms(rforms), nworkers, id0, 10000000n, cmodw, flm1, dm1, sigs1, [targetS, bcloTbl, tmplFull, xaAirRtFpreTable()]);
      const resVec = (
        (nworkers === 1n)
          ? [xaAirParRtLowerCompileChunk(al_at(tasks, 0n))]
          : pmapVec(xaAirParRtLowerCompileChunk, tasks)
      );
      const pos0 = head(sst0);
      const pad0 = xaAlign32Pad(pos0);
      const pos0a = al_wrap((pos0 + pad0));
      const acc0a = xaPushNops(pad0, nth(2n, sst0));
      const mpr = xaParMergeChunksOpts(
        resVec,
        0n,
        cmodp,
        4194304n,
        pos0a,
        nth(1n, sst0),
        acc0a,
        xaCmodXcmcold(cmodp),
        xaCmodXcmsyms(cmodp),
        xaCmodXcmsymord(cmodp),
        xaCmodXcmstrs(cmodp),
        xaCmodXcmstrord(cmodp),
        xaCmodXcmbigs(cmodp),
        xaCmodXcmbigord(cmodp),
        xaCmodXcmquos(cmodp),
        xaCmodXcmdata(cmodp),
        true
      );
      return [
        head(mpr),
        tail(mpr),
        (
          (bcloTbl === null)
            ? null
            : xaAirRrUnchunkLoop(xaAirRrChunkVecsLoop(resVec, 0n, null), 0n, n, nworkers, null)
        )
      ];
    }
  } else {
    const fullForms = ((sigs === null) ? xaAirRtFullMergedForms() : null);
    const sigs1 = ((sigs === null) ? xaAirRtScanModSigs(fullForms, xaAirRtDefaultSigs()) : sigs);
    const flm1 = ((sigs === null) ? xaAirRtAddTrampLbls(xaAirRtHdrLblLoop(fullForms, new Map())) : fnLblMap);
    const dm1 = ((dataMap === null) ? xaBeX64BuildDataMapLoop(modData, new Map()) : dataMap);
    const res = xaAirParRtLowerCompileLoop(xaAirRtNamedForms(rforms), targetS, sigs1, bcloTbl, flm1, dm1, cmod, sst0, null, xaAirRaTargetX64(), null, null);
    return [head(res), nth(1n, res), nth(3n, res)];
  }
}

/** Run AIR-H opt, optional AIR-H verification, H-to-L lowering, and AIR-L opt over one chunk of functions. */
export function xaAirParVhlList(fns: unknown, dataKinds: unknown, vctx: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const afn1 = xaAirOptHFnDk(head(fns), dataKinds);
    const _vr1 = (
      (vctx === null)
        ? null
        : (() => {
          const vr = xaAirVVerifyFnOpts(afn1, nth(0n, vctx), nth(1n, vctx), nth(2n, vctx), null);
          if ((head(vr) === null)) {
            throw new Error(xaAirDrvJoinErrs(nth(1n, vr), ""));
          } else {
            return null;
          }
        })()
    );
    const afn2 = xaAirH2lFnWithData(afn1, dataKinds);
    const afn3 = xaAirOptLFn(afn2);
    return xaAirParVhlList(tail(fns), dataKinds, vctx, cons(afn3, acc));
  }
}

/** Partition `items` evenly across `nworkers` tasks with disjoint base IDs for `pmap-vec` execution. */
export function xaAirSplitChunksLoop(items: unknown, k: unknown, nworkers: unknown, q: unknown, r: unknown, id0: unknown, idStep: unknown, a1: unknown, a2: unknown, a3: unknown, a4: unknown, a5: unknown, acc: unknown): unknown {
  if ((k >= nworkers)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ck = (q + ((k < r) ? 1n : 0n));
    const pr = xaTakeDrop(items, ck, null);
    const task = [(id0 + ((k + 1n) * idStep)), head(pr), a1, a2, a3, a4, a5];
    return xaAirSplitChunksLoop(tail(pr), (k + 1n), nworkers, q, r, id0, idStep, a1, a2, a3, a4, a5, cons(task, acc));
  }
}

/** Parallel worker lowering one slice of scanned top-level definitions into AIR-H functions and module data. */
export function xaAirParLowerChunk(task: unknown): unknown {
  const baseDid = nth(0n, task);
  const chunkDefs = nth(1n, task);
  const fnSigs = nth(2n, task);
  const topFn = nth(3n, task);
  const pureCloP = nth(4n, task);
  const st0 = xaAirLMkSt(fnSigs, new Map(), null, baseDid);
  const st0a = xaAirLStSetOpts(st0, pureCloP, null, null, topFn);
  return xaAirLLowerDefsLoop(chunkDefs, st0a, null);
}

/** Merge parallel lowering worker results into flat `(funcs . data)` lists, propagating any worker error. */
export function xaAirMergeLowerChunks(resVec: unknown, idx: unknown, faccRev: unknown, daccRev: unknown): unknown {
  if ((idx >= al_len(resVec))) {
    return cons(reverse(faccRev), reverse(daccRev));
  } else {
    const cr = al_at(resVec, idx);
    if (al_truthy(xaAirErrP(cr))) {
      throw new Error(tail(cr));
    } else {
      const payload = tail(cr);
      return xaAirMergeLowerChunks(resVec, al_wrap((idx + 1n)), xaRevPrepend(head(payload), faccRev), xaRevPrepend(tail(payload), daccRev));
    }
  }
}

/** Predicate recognizing the synthetic `top-fn` or its non-user-defined lifted lambdas so they emit after `xa_init_program`. */
export function xaAirTopFnP(fname: unknown, topFn: unknown, funs: unknown): unknown {
  return (
    al_equal(fname, topFn)
      ? true
      : (
        (xaSbGet(fname, funs) === null)
          ? (() => {
            const pfx = ("__air_lam_" + (topFn + "_"));
            const pl = al_len(pfx);
            return (al_bool((al_len(fname) >= pl)) && al_equal(al_sub(fname, 0n, pl), pfx));
          })()
          : null
      )
  );
}

/** Partition lowered AIR functions into `(non-top . top)` lists so top-level init code sits past `xa_init_program`. */
export function xaAirSplitTopFn(funcs: unknown, topFn: unknown, funs: unknown, nonAcc: unknown, topAcc: unknown): unknown {
  if ((funcs === null)) {
    return cons(reverse(nonAcc), reverse(topAcc));
  } else {
    const afn = head(funcs);
    if ((al_truthy(xaAirTopFnP(xaAirFnName(afn), topFn, funs)) ||
      al_equal(xaAirFnBtOwner(afn, funs), topFn))) {
      return xaAirSplitTopFn(tail(funcs), topFn, funs, nonAcc, cons(afn, topAcc));
    } else {
      return xaAirSplitTopFn(tail(funcs), topFn, funs, cons(afn, nonAcc), topAcc);
    }
  }
}

/** Partition scanned user def records into `(non-top . top)` for fused parallel AIR compilation. */
export function xaAirSplitTopDefs(defs: unknown, topFn: unknown, nonAcc: unknown, topAcc: unknown): unknown {
  if ((defs === null)) {
    return cons(reverse(nonAcc), reverse(topAcc));
  } else {
    const d = head(defs);
    if (al_equal(nth(0n, d), topFn)) {
      return xaAirSplitTopDefs(tail(defs), topFn, nonAcc, cons(d, topAcc));
    } else {
      return xaAirSplitTopDefs(tail(defs), topFn, cons(d, nonAcc), topAcc);
    }
  }
}

/** Compile separated top-init AIR functions to peepholed x86-64 IR while accumulating their interned constants in `cmod`. */
export function xaAirCompileTopIrs(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return cons(cmod, reverse(acc));
  } else {
    const res = xaBeX64CompileFnOpts(
      head(funcs),
      fnLblMap,
      dataMap,
      cmod,
      fastRaP,
      al_bool((!(xaCmodSandboxP(cmod) === null)))
    );
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const irList = nth(0n, payload);
      const newCmod = nth(1n, payload);
      return xaAirCompileTopIrs(tail(funcs), fnLblMap, dataMap, xaCmodUpd(newCmod, _code, null), fastRaP, cons(xaPeepholeForMod(irList, newCmod), acc));
    }
  }
}

/** Stream a list of compiled x86-64 IR functions into the ELF stream state `sst`. */
export function xaAirStreamIrs(irs: unknown, sst: unknown): unknown {
  if ((irs === null)) {
    return sst;
  } else {
    return xaAirStreamIrs(tail(irs), xaStreamAddFnIr(head(irs), 4194304n, sst));
  }
}

/** Merge a fused worker chunk's interned symbols, strings, bigints, quotes, and cold/data items into `mod`. */
export function xaAirMergeChunkCmod(cres: unknown, mod: unknown): unknown {
  const csyms = nth(6n, cres);
  const cstrs = nth(7n, cres);
  const cbigs = nth(8n, cres);
  return xaCmodUpd(
    mod,
    _code,
    null,
    _cold,
    xaAppendFast(nth(5n, cres), xaCmodXcmcold(mod)),
    _id,
    (xaCmodXcmid(mod) + 10000000n),
    _syms,
    xaParMergeInternMap(csyms, xaCmodXcmsyms(mod)),
    _symord,
    xaAppendFast(csyms, xaCmodXcmsymord(mod)),
    _strs,
    xaParMergeInternMap(cstrs, xaCmodXcmstrs(mod)),
    _strord,
    xaAppendFast(cstrs, xaCmodXcmstrord(mod)),
    _bigs,
    xaParMergeInternMap(cbigs, xaCmodXcmbigs(mod)),
    _bigord,
    xaAppendFast(cbigs, xaCmodXcmbigord(mod)),
    _quos,
    xaAppendFast(nth(9n, cres), xaCmodXcmquos(mod)),
    _data,
    xaAppendFast(nth(10n, cres), xaCmodXcmdata(mod)),
    _dbg,
    xaDwsMergeDbg(xaCmodXcmdbg(mod), ((xaListLen(cres) > 11n) ? nth(11n, cres) : null))
  );
}

/** Append a compiled worker chunk's aligned machine bytes and shifted symbol definitions onto `sst`. */
export function xaAirAppendChunkCode(cres: unknown, vbase: unknown, sst: unknown): unknown {
  const pos0 = head(sst);
  const pad0 = xaAlign32Pad(pos0);
  const pos0a = al_wrap((pos0 + pad0));
  const acc0a = xaPushNops(pad0, nth(2n, sst));
  const cpos = nth(0n, cres);
  const plen = nth(1n, cres);
  const pvec = nth(2n, cres);
  const rels = nth(3n, cres);
  const sdefs = nth(4n, cres);
  const cvbase = al_wrap((vbase + pos0a));
  const gtbl1 = xaParShiftDefs(sdefs, cvbase, nth(1n, sst));
  const acc1 = ((plen === 0n) ? acc0a : cons([pvec, plen, rels, cvbase], acc0a));
  return [al_wrap((pos0a + cpos)), gtbl1, acc1];
}

/** Compile forms through the AIR AArch64 backend with full flags plus `--profile`, `--check-contracts`, and `--trace`. */
/** @caps (!jit !io !try) */
export function xaCompileAirA64ToElfFullProf(forms: unknown, capsStr: unknown, shk: unknown, prof: unknown, pure: unknown, o2: unknown, contracts: unknown, traceFn: unknown): unknown {
  return xaBeA64BuildElfFromAirOpts(forms, capsStr, shk, prof, pure, o2, contracts, traceFn);
}

/** Compile forms through the AIR AArch64 backend into an AArch64 ELF64 binary with full option flags. */
/** @caps (!jit !io !try) */
export function xaCompileAirA64ToElfFull(forms: unknown, capsStr: unknown, shk: unknown, pure: unknown, o2: unknown): unknown {
  return xaBeA64BuildElfFromAir(forms, capsStr, shk, pure, o2);
}

/** Compile forms at `-O0` (fast dev compile: skips AIR-H/AIR-L optimization passes) into a packed AArch64 ELF64 binary. */
/** @caps (!jit !io !try) */
export function xaCompileAirA64ToElfO0(forms: unknown): unknown {
  return xaBeA64BuildElfFromCmod(
    xaAirPrepCmodOpts(forms, "all", true, null, true, null, null, null, true),
    sym("o0")
  );
}

/** Compile forms through the AIR AArch64 backend into a packed AArch64 ELF64 binary. */
/** @caps (!jit !io !try) */
export function xaCompileAirA64ToElfPacked(forms: unknown): unknown {
  return xaBeA64CompileElfPacked(forms);
}

/** Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed AArch64 ELF64 binary with actor stash ops admitted. */
/** @caps (!jit !io !try) */
export function xaCompileAirA64ToElfEval(forms: unknown): unknown {
  return xaBeA64CompileElfEval(forms);
}

/** Compile forms at `-O2` through the AIR AArch64 backend into a packed shaken AArch64 ELF64 binary. */
/** @caps (!jit !io !try) */
export function xaCompileAirA64ToElfO2(forms: unknown): unknown {
  return xaCompileAirA64ToElfFull(forms, "all", true, true, true);
}

/** Compile forms through the AIR AArch64 backend and serialize the ELF64 binary to hex (string or chunk list). */
/** @caps (!jit !io !try) */
export function xaCompileAirA64ToElf(forms: unknown): unknown {
  const packed = xaCompileAirA64ToElfPacked(forms);
  return xaChunksToHexSafe(tail(packed));
}

/** Emit an 8-byte-aligned tagged static heap string object (header tag 16) for M4b runtime diagnostic messages. */
export function xaAirM4bDataTstr(lbl: unknown, sval: unknown, acc: unknown): unknown {
  const slen = al_len(sval);
  const rawlen = (17n + slen);
  const pad8 = xaAlign8Pad(rawlen);
  const aligned = (rawlen + pad8);
  const hdr = ((aligned * 256n) + 16n);
  const zpad = (1n + pad8);
  return xaAsm(acc, align8(), label(lbl), quadData(hdr), quadData(slen), ascii(sval), zeroBytes(zpad));
}

/** Emit static builtin closure objects (`rt_clo_*`) referenced by the program or runtime in M4b `.data`. */
export function xaAirM4bDataBclos(refs: unknown, tbl: unknown, acc: unknown): unknown {
  if ((refs === null)) {
    return acc;
  } else {
    const clbl = head(refs);
    const hit = xaSbGet(clbl, tbl);
    if ((hit === null)) {
      return xaAirM4bDataBclos(tail(refs), tbl, acc);
    } else {
      const spec = tail(hit);
      const flbl = nth(0n, spec);
      const arity = nth(1n, spec);
      return xaAirM4bDataBclos(tail(refs), tbl, xaRtDataBclo(clbl, flbl, arity, acc));
    }
  }
}

/** Emit a labeled 128-byte statically initialized default ExtBytesRegistry (abi_version=1, va_cap=512 MiB). */
// local
function xaAirM4bDataEbReg(acc: unknown): unknown {
  return xaAsm(
    acc,
    align8(),
    label("rt_ext_bytes_default_reg"),
    ascii("TYBTXE2R"),
    quadData(549755813889n),
    quadData(0n),
    quadData(1n),
    quadData(1n),
    quadData(536870912n),
    quadData(0n),
    zeroBytes(24n),
    quadData(1n),
    zeroBytes(40n)
  );
}

/** Emit a labeled zero-initialized byte block of size `n` in M4b `.data`. */
export function xaAirM4bDataZ(lbl: unknown, n: unknown, acc: unknown): unknown {
  return xaAsm(acc, label(lbl), zeroBytes(n));
}

/** True when the kept runtime routine set `rt-names` retains any SHA-256 routine that calls `rt_sha256_blocks_shani`. */
export function xaAirM4bRtShaniNeededP(rtNames: unknown): unknown {
  return (
    al_bool((!(xaSbHasP("rt_w1d_sha256_block", rtNames) === null))) ||
    (
      al_bool((!(xaSbHasP("rt_w1d_sha_update", rtNames) === null))) ||
      (
        al_bool((!(xaSbHasP("rt_sha256_raw", rtNames) === null))) ||
        (
          al_bool((!(xaSbHasP("rt_hmac_sha256_raw", rtNames) === null))) ||
          (
            al_bool((!(xaSbHasP("rt_w1d_hmac_sha256_init_raw", rtNames) === null))) ||
            (
              al_bool((!(xaSbHasP("rt_w1d_hmac_sha256_mac_raw", rtNames) === null))) ||
              (
                al_bool((!(xaSbHasP("rt_w1d_sha256_midstate_raw", rtNames) === null))) ||
                al_bool((!(xaSbHasP("rt_w1d_sha256_from_mid_raw", rtNames) === null)))
              )
            )
          )
        )
      )
    )
  );
}

/** Emit all mutable runtime global scalars, spinlocks, actor/pool/networking state, and CLI option slots for M4b. */
export function xaAirM4bRtDataScalars(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaRtDataQ("rt_cli_argc", 0n, __th_1);
  const __th_3 = xaRtDataQ("rt_cli_argv", 0n, __th_2);
  const __th_4 = xaRtDataQ("rt_cli_envp", 0n, __th_3);
  const __th_5 = xaRtDataQ("rt_main_stk_limit", 0n, __th_4);
  const __th_6 = xaRtDataQ("rt_const_frozen", 0n, __th_5);
  const __th_7 = xaRtDataQ("rt_perm_lock", 0n, __th_6);
  const __th_8 = xaRtDataQ("rt_perm_ptr", 0n, __th_7);
  const __th_9 = xaRtDataQ("rt_perm_end", 0n, __th_8);
  const __th_10 = xaRtDataQ("rt_sym_lock", 0n, __th_9);
  const __th_11 = xaRtDataQ("rt_hash_seed", 0n, __th_10);
  const __th_12 = xaRtDataQ("rt_semi_size", 33554432n, __th_11);
  const __th_13 = xaRtDataQ("rt_multicore_active", 0n, __th_12);
  const __th_14 = xaRtDataQ("rt_weak_swept", 0n, __th_13);
  const __th_15 = xaRtDataQ("rt_node_id", 0n, __th_14);
  const __th_16 = xaRtDataQ("rt_next_local_id", 2n, __th_15);
  const __th_17 = xaRtDataQ("rt_ffi_handle_next_gen", 0n, __th_16);
  const __th_18 = xaRtDataQ("rt_actor_lock", 0n, __th_17);
  const __th_19 = xaRtDataQ("rt_mon_fl_lock", 0n, __th_18);
  const __th_20 = xaRtDataQ("rt_mon_freelist", 0n, __th_19);
  const __th_21 = xaRtDataQ("rt_msg_slab_lock", 0n, __th_20);
  const __th_22 = xaRtDataQ("rt_msg_slab_head", 0n, __th_21);
  const __th_23 = xaRtDataQ("rt_msg_slab_cnt", 0n, __th_22);
  const __th_24 = xaRtDataQ("rt_xf_blk_lock", 0n, __th_23);
  const __th_25 = xaAirM4bDataZ("rt_xf_blk_head", 40n, __th_24);
  const __th_26 = xaAirM4bDataZ("rt_xf_blk_cnt", 40n, __th_25);
  const __th_27 = xaRtDataQ("rt_dead_thr_lock", 0n, __th_26);
  const __th_28 = xaRtDataQ("rt_dead_thr_head", 0n, __th_27);
  const __th_29 = xaRtDataQ("rt_pool_lock", 0n, __th_28);
  const __th_30 = xaRtDataQ("rt_pool_inited", 0n, __th_29);
  const __th_31 = xaRtDataQ("rt_pool_nworkers", 0n, __th_30);
  const __th_32 = xaRtDataQ("rt_pool_wake_seq", 0n, __th_31);
  const __th_33 = xaRtDataQ("rt_pool_l0_lock", 0n, __th_32);
  const __th_34 = xaRtDataQ("rt_pool_l0_job", 0n, __th_33);
  const __th_35 = xaRtDataQ("rt_pool_l0_gen", 0n, __th_34);
  const __th_36 = xaRtDataQ("rt_pool_l0_done", 0n, __th_35);
  const __th_37 = xaRtDataQ("rt_pool_l0_scratch", 0n, __th_36);
  const __th_38 = xaRtDataQ("rt_pool_l1_lock", 0n, __th_37);
  const __th_39 = xaRtDataQ("rt_pool_l1_job", 0n, __th_38);
  const __th_40 = xaRtDataQ("rt_pool_l1_done", 0n, __th_39);
  const __th_41 = xaRtDataQ("rt_pool_l1_helpers", 0n, __th_40);
  const __th_42 = xaRtDataQ("rt_pool_fut_lock", 0n, __th_41);
  const __th_43 = xaRtDataQ("rt_pool_fut_ring", 0n, __th_42);
  const __th_44 = xaRtDataQ("rt_pool_fut_head", 0n, __th_43);
  const __th_45 = xaRtDataQ("rt_pool_fut_tail", 0n, __th_44);
  const __th_46 = xaRtDataQ("rt_peer_lock", 0n, __th_45);
  const __th_47 = xaRtDataQ("rt_listen_fd", -1n, __th_46);
  const __th_48 = xaAirM4bDataEbReg(__th_47);
  const __th_49 = xaRtDataQ("rt_ext_bytes_reg_ptr", 0n, __th_48);
  const __th_50 = xaRtDataQ("rt_ext_bytes_state", 0n, __th_49);
  const __th_51 = xaRtDataQ("rt_mut_bytes_gen", 0n, __th_50);
  const __th_52 = xaRtDataQ("rt_listen_port", 0n, __th_51);
  const __th_53 = xaRtDataQ("rt_tcp_conn_cnt", 0n, __th_52);
  const __th_54 = xaRtDataQ("rt_remote_pend", 0n, __th_53);
  const __th_55 = xaRtDataQ("rt_cpend_next", 0n, __th_54);
  const __th_56 = xaRtDataQ("rt_hs_next", 0n, __th_55);
  const __th_57 = xaRtDataQ("rt_ux_fd_lock", 0n, __th_56);
  const __th_58 = xaRtDataQ("rt_ux_fd_generation", 0n, __th_57);
  const __th_59 = xaRtDataQ("rt_shm_generation", 0n, __th_58);
  const __th_60 = xaRtDataQ("rt_proc_lock", 0n, __th_59);
  const __th_61 = xaRtDataQ("rt_proc_generation", 0n, __th_60);
  const __th_62 = xaRtDataQ("rt_rl_stdin_poison", 0n, __th_61);
  const __th_63 = xaRtDataQ("rt_media_hw_flags", 0n, __th_62);
  const __th_64 = xaRtDataQ("rt_opt_sbworker", 0n, __th_63);
  const __th_65 = xaRtDataQ("m4b_opt_call_cstr", 0n, __th_64);
  const __th_66 = xaRtDataQ("m4b_opt_out_cstr", 0n, __th_65);
  const __th_67 = xaRtDataQ("m4b_opt_outelf_cstr", 0n, __th_66);
  const __th_68 = xaRtDataQ("m4b_opt_outelfhex_cstr", 0n, __th_67);
  const __th_69 = xaRtDataQ("m4b_opt_jit_cstr", 0n, __th_68);
  const __th_70 = xaRtDataQ("m4b_opt_bench", 0n, __th_69);
  const __th_71 = xaRtDataQ("m4b_opt_gcstats", 0n, __th_70);
  const __th_72 = xaRtDataQ("m4b_opt_raw", 0n, __th_71);
  const __th_73 = xaRtDataQ("m4b_opt_fmtprog", 0n, __th_72);
  const __th_74 = xaRtDataQ("m4b_opt_profile", 0n, __th_73);
  const __th_75 = xaRtDataQ("m4b_opt_profjson", 0n, __th_74);
  const __th_76 = xaRtDataQ("m4b_opt_compd", 0n, __th_75);
  const __th_77 = xaRtDataQ("m4b_opt_rinit", 0n, __th_76);
  const __th_78 = xaRtDataQ("m4b_opt_rstep", 0n, __th_77);
  const __th_79 = xaRtDataQ("m4b_opt_rreply", 0n, __th_78);
  const __th_80 = xaRtDataQ("m4b_opt_tsep", 0n, __th_79);
  const __th_81 = xaRtDataQ("m4b_opt_sfile", 0n, __th_80);
  const __th_82 = xaAirM4bRtDataFpxFlags(__th_81);
  const __th_83 = xaRtDataQ("rt_has_sha_ni", 0n, __th_82);
  const __th_84 = xaRtDataQ("rt_has_sse42", 0n, __th_83);
  const __th_85 = xaRtDataQ("rt_nur_rsv_base", 0n, __th_84);
  const __th_86 = xaRtDataQ("rt_nur_rsv_end", 0n, __th_85);
  return xaRtDataQ("rt_arena_epoch_gen", 0n, __th_86);
}

/** Pack byte-addressed CLI C strings without inter-string padding; tagged diagnostics still self-align. */
export function xaAirM4bRtDataCstrs(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaRtDataPackedCstr("m4b_str_t_raw", "t", __th_1);
  const __th_3 = xaRtDataPackedCstr("m4b_str_ok_raw", "ok", __th_2);
  const __th_4 = xaRtDataPackedCstr("m4b_str_err_raw", "err", __th_3);
  const __th_5 = xaRtDataPackedCstr("m4b_cstr_xa_cli_main", "xa-cli-main", __th_4);
  const __th_6 = xaRtDataPackedCstr(
    "m4b_msg_init_oom",
    "Out of memory: cannot map the GC heap (try a smaller --gc-size)\n",
    __th_5
  );
  const __th_7 = xaRtDataPackedCstr("m4b_fl_dashdash", "--", __th_6);
  const __th_8 = xaRtDataPackedCstr("m4b_fl_gcsize", "--gc-size", __th_7);
  const __th_9 = xaRtDataPackedCstr("m4b_fl_gcthresh", "--gc-thresh", __th_8);
  const __th_10 = xaRtDataPackedCstr("m4b_fl_gcs", "-s", __th_9);
  const __th_11 = xaRtDataPackedCstr("m4b_fl_sbworker", "--sandbox-worker", __th_10);
  const __th_12 = xaRtDataPackedCstr("m4b_fl_call", "--call", __th_11);
  const __th_13 = xaRtDataPackedCstr("m4b_fl_arg", "--arg", __th_12);
  const __th_14 = xaRtDataPackedCstr("m4b_fl_intarg", "--int-arg", __th_13);
  const __th_15 = xaRtDataPackedCstr("m4b_fl_args", "--args", __th_14);
  const __th_16 = xaRtDataPackedCstr("m4b_fl_filearg", "--file-arg", __th_15);
  const __th_17 = xaRtDataPackedCstr("m4b_fl_filearg2", "--file-arg2", __th_16);
  const __th_18 = xaRtDataPackedCstr("m4b_fl_alnfilearg", "--aln-file-arg", __th_17);
  const __th_19 = xaRtDataPackedCstr("m4b_fl_alnmanifest", "--aln-manifest", __th_18);
  const __th_20 = xaRtDataPackedCstr("m4b_fl_out", "--out", __th_19);
  const __th_21 = xaRtDataPackedCstr("m4b_fl_outelf", "--out-elf", __th_20);
  const __th_22 = xaRtDataPackedCstr("m4b_fl_outelfhex", "--out-elf-hex", __th_21);
  const __th_23 = xaRtDataPackedCstr("m4b_fl_jitaln", "--jit-aln", __th_22);
  const __th_24 = xaRtDataPackedCstr("m4b_fl_bench", "--bench", __th_23);
  const __th_25 = xaRtDataPackedCstr("m4b_fl_gcstats", "--gc-stats", __th_24);
  const __th_26 = xaRtDataPackedCstr("m4b_fl_raw", "--raw", __th_25);
  const __th_27 = xaRtDataPackedCstr("m4b_fl_fmtprog", "--format-program", __th_26);
  const __th_28 = xaRtDataPackedCstr("m4b_fl_profile", "--profile", __th_27);
  const __th_29 = xaRtDataPackedCstr("m4b_fl_profjson", "--profile-json", __th_28);
  const __th_30 = xaRtDataPackedCstr("m4b_fl_compd", "--compile-daemon", __th_29);
  const __th_31 = xaRtDataPackedCstr("m4b_fl_rinit", "--repl-init", __th_30);
  const __th_32 = xaRtDataPackedCstr("m4b_fl_rstep", "--repl-step", __th_31);
  const __th_33 = xaRtDataPackedCstr("m4b_fl_rreply", "--repl-reply", __th_32);
  const __th_34 = xaRtDataPackedCstr("m4b_fl_tsep", "--turn-sep", __th_33);
  const __th_35 = xaRtDataPackedCstr("m4b_fl_sfile", "--script-file", __th_34);
  const __th_36 = xaRtDataPackedCstr("m4b_env_no_shani", "ALIEN_NO_SHA_NI=", __th_35);
  const __th_37 = xaRtDataPackedCstr("m4b_env_force_no_fma3", "ALIEN_FORCE_NO_FMA3=1", __th_36);
  const __th_38 = xaRtDataPackedCstr("m4b_env_force_no_f16c", "ALIEN_FORCE_NO_F16C=1", __th_37);
  const __th_39 = xaRtDataPackedCstr("m4b_env_no_avx2", "ALIEN_NO_AVX2=1", __th_38);
  const __th_40 = xaRtDataPackedCstr("m4b_env_no_sse41", "ALIEN_NO_SSE41=1", __th_39);
  const __th_41 = xaRtDataPackedCstr("m4b_env_no_avx512", "ALIEN_NO_AVX512=1", __th_40);
  const __th_42 = xaAirM4bDataTstr("m4b_msg_bad_try", "xa-try expects a 0-arg function\n", __th_41);
  const __th_43 = xaAirM4bDataTstr("m4b_msg_sb_try", "xa-try is not available inside a sandbox", __th_42);
  const __th_44 = xaAirM4bDataTstr("m4b_msg_bad_ret", "return-val outside catch-return\n", __th_43);
  const __th_45 = xaAirM4bDataTstr("m4b_msg_bad_call", "Unknown exported function\n", __th_44);
  const __th_46 = xaAirM4bDataTstr("m4b_msg_bad_cli", "Invalid CLI option\n", __th_45);
  const __th_47 = xaAirM4bDataTstr("m4b_msg_nl", "\n", __th_46);
  const __th_48 = xaAirM4bDataTstr("m4b_msg_dot", ".", __th_47);
  const __th_49 = xaAirM4bDataTstr("m4b_msg_bench_pfx", "BENCH_MS=", __th_48);
  const __th_50 = xaAirM4bDataTstr("m4b_msg_gc_pfx", "GC_COLLECTIONS=", __th_49);
  const __th_51 = xaAirM4bDataTstr("m4b_msg_gc_peak", " PEAK_LIVE=", __th_50);
  const __th_52 = xaAirM4bDataTstr("m4b_msg_gc_alloc", " ALLOC_BYTES=", __th_51);
  const __th_53 = xaAirM4bDataTstr("m4b_msg_gc_minor", " MINOR=", __th_52);
  const __th_54 = xaAirM4bDataTstr("m4b_msg_gc_major", " MAJOR=", __th_53);
  return xaAirM4bDataTstr("m4b_msg_gc_wswept", " WEAK_SWEPT=", __th_54);
}

/** Reserve adjacent, independently addressable, file-backed feature flag words. */
// local
function xaAirM4bRtDataFpxFlags(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaRtDataQ("rt_has_avx2_fma", 0n, __th_1);
  const __th_3 = xaRtDataQ("rt_has_f16c", 0n, __th_2);
  const __th_4 = xaRtDataQ("rt_has_sse41", 0n, __th_3);
  return xaRtDataQ("rt_has_avx512vl_dq", 0n, __th_4);
}

/**
 * Emit `m4b_detect_avx512vl_dq()`: sets `rt_has_avx512vl_dq` to 1 when `rt_has_avx2_fma != 0`, OSXSAVE+XGETBV(0)
 * enables XMM/YMM/opmask/ZMM state (`0xE6`), CPUID.7.0:EBX has AVX512F+DQ+VL, and `ALIEN_NO_AVX512=1` is absent.
 */
export function xaRtDetectAvx512Onto(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("m4b_detect_avx512vl_dq"),
    movRrip(0n, "rt_has_avx2_fma"),
    cmpRi(0n, 0n),
    jccS("e", ".Lm4b_a512_dn"),
    push(3n),
    xorRr(1n, 1n),
    xgetbv(),
    andRi(0n, 230n),
    cmpRi(0n, 230n),
    jccS("ne", ".Lm4b_a512_pop"),
    movRi(0n, 7n),
    xorRr(1n, 1n),
    cpuid(),
    shrRi(3n, 16n),
    andRi(3n, 32771n),
    cmpRi(3n, 32771n),
    jccS("ne", ".Lm4b_a512_pop"),
    pop(3n),
    movRrip(8n, "rt_cli_envp"),
    cmpRi(8n, 0n),
    jccS("e", ".Lm4b_a512_ok"),
    label(".Lm4b_a512_lp"),
    movRm(7n, 8n, 0n),
    cmpRi(7n, 0n),
    jccS("e", ".Lm4b_a512_ok"),
    addRi(8n, 8n),
    leaRip(6n, "m4b_env_no_avx512"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jccS("e", ".Lm4b_a512_lp"),
    ret(),
    label(".Lm4b_a512_pop"),
    pop(3n),
    ret(),
    label(".Lm4b_a512_ok"),
    movRi(0n, 1n),
    movRipr("rt_has_avx512vl_dq", 0n),
    label(".Lm4b_a512_dn"),
    ret()
  );
}

/** Emit optional startup feature-detector calls encoded in `det-m` (bit 0 = SSE4.1, bit 1 = AVX-512VL+DQ; `t` -> 3). */
export function xaRtDetectCallsOnto(detM: unknown, acc: unknown): unknown {
  const m = (al_eq(detM, true) ? 3n : (numberp(detM) ? detM : 0n));
  const a1 = ((!((m & 1n) === 0n)) ? xaAsm(acc, call("m4b_detect_sse41")) : acc);
  if ((!((m & 2n) === 0n))) {
    return xaAsm(a1, call("m4b_detect_avx512vl_dq"));
  } else {
    return a1;
  }
}

/** Emit optional startup feature-detector helper bodies encoded in `det-m` (bit 0 = SSE4.1, bit 1 = AVX-512VL+DQ; `t` -> 3). */
export function xaRtDetectDefsOnto(detM: unknown, acc: unknown): unknown {
  const m = (al_eq(detM, true) ? 3n : (numberp(detM) ? detM : 0n));
  const a1 = ((!((m & 1n) === 0n)) ? xaRtDetectSse41Onto(acc) : acc);
  if ((!((m & 2n) === 0n))) {
    return xaRtDetectAvx512Onto(a1);
  } else {
    return a1;
  }
}

/**
 * Emit `m4b_detect_sse41()`: sets `rt_has_sse41` to 1 when CPUID.1:ECX bit 19 (SSE4.1) is set and
 * `ALIEN_NO_SSE41=1` is absent from `rt_cli_envp`, else leaves 0 (SSE2 fallback). Preserves rbx.
 */
export function xaRtDetectSse41Onto(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("m4b_detect_sse41"),
    push(3n),
    movRi(0n, 1n),
    cpuid(),
    pop(3n),
    testRi(1n, 524288n),
    jccS("e", ".Lm4b_s41_dn"),
    movRrip(8n, "rt_cli_envp"),
    cmpRi(8n, 0n),
    jccS("e", ".Lm4b_s41_ok"),
    label(".Lm4b_s41_lp"),
    movRm(7n, 8n, 0n),
    cmpRi(7n, 0n),
    jccS("e", ".Lm4b_s41_ok"),
    addRi(8n, 8n),
    leaRip(6n, "m4b_env_no_sse41"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jccS("e", ".Lm4b_s41_lp"),
    ret(),
    label(".Lm4b_s41_ok"),
    movRi(0n, 1n),
    movRipr("rt_has_sse41", 0n),
    label(".Lm4b_s41_dn"),
    ret()
  );
}

/**
 * Emit `rt_x64_detect_sse41()`: probe CPUID.1:ECX bit 19 (SSE4.1) for C-hosted `--out-obj`/`--lib` binaries, plus
 * `rt_x64_detect_sha_ni()`: store 1 into `rt_has_sha_ni` when SSSE3 + SSE4.1 (CPUID.1:ECX bits 9, 19) and SHA
 * (CPUID.7.0:EBX bit 29) are all set, the static-ELF `m4b_detect_cpu_features` test. Both preserve rbx.
 */
export function xaRtX64DetectSse41Onto(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_x64_detect_sse41"),
    push(3n),
    movRi(0n, 0n),
    cpuid(),
    cmpRi(0n, 1n),
    jcc("b", ".Lrt_det_sse41_done"),
    movRi(0n, 1n),
    cpuid(),
    testRi(1n, 524288n),
    jcc("e", ".Lrt_det_sse41_done"),
    movRi(0n, 1n),
    movRipr("rt_has_sse41", 0n),
    label(".Lrt_det_sse41_done"),
    pop(3n),
    ret(),
    label("rt_x64_detect_sha_ni"),
    push(3n),
    movRi(0n, 0n),
    cpuid(),
    cmpRi(0n, 7n),
    jcc("b", ".Lrt_det_shani_done"),
    movRi(0n, 1n),
    cpuid(),
    andRi(1n, 524800n),
    cmpRi(1n, 524800n),
    jcc("ne", ".Lrt_det_shani_done"),
    movRi(0n, 7n),
    xorRr(1n, 1n),
    cpuid(),
    testRi(3n, 536870912n),
    jcc("e", ".Lrt_det_shani_done"),
    movRi(0n, 1n),
    movRipr("rt_has_sha_ni", 0n),
    label(".Lrt_det_shani_done"),
    pop(3n),
    ret()
  );
}

/** Emit NUL-terminated symbol-name C-strings (`rt_js_<idx>`) for the M4b W^X JIT symbol table. */
export function xaAirM4bRtJsymStrs(syms: unknown, idx: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    return xaAirM4bRtJsymStrs(tail(syms), (idx + 1n), xaRtDataCstr(("rt_js_" + al_str(idx)), head(syms), acc));
  }
}

/** Emit `(name-ptr, symbol-addr)` entries terminated by `(0, 0)` for `rt_jit_symtab`. */
export function xaAirM4bRtJsymEnts(syms: unknown, idx: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return xaAsm(acc, quadData(0n), quadData(0n));
  } else {
    const lbl = ("rt_js_" + al_str(idx));
    return xaAsm(acc, quadLabel(lbl), quadLabel(head(syms)), xaAirM4bRtJsymEnts(tail(syms), (idx + 1n)));
  }
}

/**
 * Emit the `rt_jit_symtab` lookup table: an `__xa_arch_x64_air` sentinel entry (routing `xa-jit-compile` to the
 * AIR x86-64 JIT) then `(name-ptr, addr)` entries for every linkable M4b runtime symbol.
 */
export function xaAirM4bRtSymtabOnto(jitSyms: unknown, acc: unknown): unknown {
  if ((jitSyms === null)) {
    return xaAsm(acc, align8(), label("rt_jit_symtab"), quadData(0n), quadData(0n));
  } else {
    const acc1 = xaAsm(acc, label("rt_js_arch"), ascii("__xa_arch_x64_air"), zeroBytes(1n), align8());
    const __th_1 = acc1;
    const __th_2 = xaAirM4bRtJsymStrs(jitSyms, 0n, __th_1);
    const __th_3 = xaAsmLbl("rt_jit_symtab", __th_2);
    const __th_4 = xaOp1("quad-label", "rt_js_arch", __th_3);
    const __th_5 = xaOp1("quad-data", 1n, __th_4);
    return xaAirM4bRtJsymEnts(jitSyms, 0n, __th_5);
  }
}

/** Emit a bare label pseudo-instruction `(0 nm)` onto an IR accumulator (pipeline helper). */
export function xaAsmLbl(nm: unknown, acc: unknown): unknown {
  return cons([0n, nm], acc);
}

/** Record all string-named label definitions from an IR data list into an assembler label table. */
export function xaAirM4bCollectDataLbls(xs: unknown, tbl: unknown): unknown {
  if ((xs === null)) {
    return tbl;
  } else {
    const f = head(xs);
    if ((pairp(f) && al_equal(head(f), 0n) && stringp(nth(1n, f)))) {
      return xaAirM4bCollectDataLbls(tail(xs), xaLblPut(nth(1n, f), true, tbl));
    } else {
      return xaAirM4bCollectDataLbls(tail(xs), tbl);
    }
  }
}

/** Collect target label names from a packed chunk's deferred relocation list `rels` into map `m`. */
// local
function xaAirM4bCollectRelsLbls(rels: unknown, m: unknown): unknown {
  if ((rels === null)) {
    return m;
  } else {
    const lbl = head(tail(head(rels)));
    return xaAirM4bCollectRelsLbls(tail(rels), (stringp(lbl) ? xaSbPut(lbl, true, m) : m));
  }
}

/** Collect all label names referenced by streaming x86-64 code accumulator `codeacc` into map `m`. */
export function xaAirM4bCollectCodeaccLbls(codeacc: unknown, m: unknown): unknown {
  if ((codeacc === null)) {
    return m;
  } else {
    const el = head(codeacc);
    if (pairp(el)) {
      const lbl = head(el);
      return xaAirM4bCollectCodeaccLbls(tail(codeacc), (stringp(lbl) ? xaSbPut(lbl, true, m) : m));
    } else if (vecp(el)) {
      return xaAirM4bCollectCodeaccLbls(tail(codeacc), xaAirM4bCollectRelsLbls(al_at(el, 2n), m));
    } else {
      return xaAirM4bCollectCodeaccLbls(tail(codeacc), m);
    }
  }
}

/** Collect all label names referenced by user data quad-label entries in `udata` into map `m`. */
export function xaAirM4bCollectUdataLbls(udata: unknown, m: unknown): unknown {
  if ((udata === null)) {
    return m;
  } else {
    const it = head(udata);
    if ((pairp(it) &&
      (al_equal(head(it), 47n) || al_equal(head(it), "quad-label")) &&
      stringp(nth(1n, it)))) {
      return xaAirM4bCollectUdataLbls(tail(udata), xaSbPut(nth(1n, it), true, m));
    } else {
      return xaAirM4bCollectUdataLbls(tail(udata), m);
    }
  }
}

/**
 * True when runtime `.data` label `nm` must be retained for `live-lbls` (referenced, zero-file-byte BSS buffer,
 * `rt_clo_*`, or `rt_jit_symtab`).
 */
// local
function xaAirM4bRtDataKeepLblP(nm: unknown, liveLbls: unknown): unknown {
  return al_or(
    xaSbHasP(nm, liveLbls),
    () => al_or(
      xaRtBssBufferP(nm),
      () => (
        al_equal(nm, "rt_jit_symtab") ||
        (al_bool((al_len(nm) >= 7n)) && al_equal(al_sub(nm, 0n, 7n), "rt_clo_"))
      )
    )
  );
}

/** Merge an incoming alignment directive `it` onto `pend-align`, keeping the stricter alignment (`51` > `50`). */
// local
function xaAirM4bMergeAlign(pendAlign: unknown, it: unknown): unknown {
  if (((!(pendAlign === null)) && al_equal(head(pendAlign), 51n))) {
    return pendAlign;
  } else {
    return it;
  }
}

/**
 * Shake canonical M4b runtime `.data` directives `xs` against referenced label map `live-lbls`, always preserving
 * the GC root range (`rt_static_roots_start..rt_static_roots_end`), the 416-byte `--gc-size` anchor block
 * (`rt_cli_argc..rt_peer_lock`), `rt_clo_*` closures, and `rt_jit_symtab`.
 */
// local
function xaAirM4bShakeRtDataLoop(xs: unknown, liveLbls: unknown, pin: unknown, keep: unknown, pendAlign: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const it = head(xs);
    const op = (pairp(it) ? head(it) : null);
    if ((al_equal(op, 50n) || al_equal(op, 51n))) {
      if ((!(pin === null))) {
        return xaAirM4bShakeRtDataLoop(tail(xs), liveLbls, pin, keep, null, cons(it, acc));
      } else {
        return xaAirM4bShakeRtDataLoop(tail(xs), liveLbls, null, keep, xaAirM4bMergeAlign(pendAlign, it), acc);
      }
    } else if (al_equal(op, 0n)) {
      const nm = nth(1n, it);
      const accA = ((pendAlign === null) ? acc : cons(pendAlign, acc));
      if (al_eq(pin, sym("roots"))) {
        if (al_equal(nm, "rt_static_roots_end")) {
          return xaAirM4bShakeRtDataLoop(tail(xs), liveLbls, null, null, null, cons(it, accA));
        } else {
          return xaAirM4bShakeRtDataLoop(tail(xs), liveLbls, sym("roots"), true, null, cons(it, accA));
        }
      } else if (al_eq(pin, sym("semi"))) {
        if (al_equal(nm, "rt_peer_lock")) {
          return xaAirM4bShakeRtDataLoop(tail(xs), liveLbls, null, true, null, cons(it, accA));
        } else {
          return xaAirM4bShakeRtDataLoop(tail(xs), liveLbls, sym("semi"), true, null, cons(it, accA));
        }
      } else if (al_equal(nm, "rt_static_roots_start")) {
        return xaAirM4bShakeRtDataLoop(tail(xs), liveLbls, sym("roots"), true, null, cons(it, accA));
      } else if (al_equal(nm, "rt_cli_argc")) {
        return xaAirM4bShakeRtDataLoop(tail(xs), liveLbls, sym("semi"), true, null, cons(it, accA));
      } else if (al_truthy(xaAirM4bRtDataKeepLblP(nm, liveLbls))) {
        return xaAirM4bShakeRtDataLoop(tail(xs), liveLbls, null, true, null, cons(it, accA));
      } else {
        return xaAirM4bShakeRtDataLoop(tail(xs), liveLbls, null, null, null, acc);
      }
    } else if (al_truthy(keep)) {
      return xaAirM4bShakeRtDataLoop(tail(xs), liveLbls, pin, true, pendAlign, cons(it, acc));
    } else {
      return xaAirM4bShakeRtDataLoop(tail(xs), liveLbls, pin, null, pendAlign, acc);
    }
  }
}

/** Assemble the complete M4b runtime `.data` section using a pre-built `bclo-tbl` (avoids rebuilding the closure table). */
export function xaAirM4bRtDataOptsTbl(bcloRefs: unknown, jitSyms: unknown, bcloTbl: unknown): unknown {
  const __th_1 = xaAsm(
    null,
    align8(),
    label("rt_static_roots_start"),
    label("rt_val_t"),
    quadData(7n),
    label("rt_val_empty_str"),
    quadData(7n),
    label("rt_user_cli_list"),
    quadData(7n),
    label("rt_cli_call_args"),
    quadData(7n),
    label("rt_ffi_state_root"),
    quadData(7n),
    label("rt_static_roots_end"),
    label("rt_str_empty"),
    quadData(6160n),
    quadData(0n),
    quadData(0n),
    label("m4b_bench_ts0"),
    zeroBytes(16n),
    label("m4b_bench_ts1"),
    zeroBytes(16n),
    label("rt_sym_buckets"),
    zeroBytes(8n),
    label("rt_actor_buckets"),
    zeroBytes(8192n),
    label("rt_pool_l0_inline_job"),
    zeroBytes(2112n),
    label("rt_pool_l1_inline_job"),
    zeroBytes(320n),
    label("rt_peer_buckets"),
    zeroBytes(2048n),
    label("rt_conn_pend"),
    zeroBytes(2048n),
    label("rt_hs_slots"),
    zeroBytes(256n),
    label("rt_unix_fd_tab"),
    zeroBytes(32768n),
    label("rt_shm_tab"),
    zeroBytes(2048n),
    label("rt_proc_tab"),
    zeroBytes(2048n),
    label("rt_mmap_tab"),
    zeroBytes(8208n),
    label("rt_uring_tab"),
    zeroBytes(8208n),
    label("rt_slab_pool"),
    zeroBytes(536n),
    align16(),
    label("m4b_shani_shuf"),
    xaRtActEmitU32sOnto([66051n, 67438087n, 134810123n, 202182159n]),
    align16(),
    label("m4b_shani_k32"),
    xaRtActEmitU32sOnto(xaRtActShaKList()),
    align8()
  );
  const __th_2 = xaAirM4bRtDataScalars(__th_1);
  const __th_3 = xaAirM4bRtDataCstrs(__th_2);
  const __th_4 = xaAirM4bDataBclos(bcloRefs, ((bcloTbl === null) ? xaAirRtBcloTable() : bcloTbl), __th_3);
  const __th_5 = xaAirM4bRtSymtabOnto(jitSyms, __th_4);
  return reverse(__th_5);
}

/** Assemble the complete M4b runtime `.data` section: GC root ranges, hash buckets, scalars, strings, builtin closures, and JIT symtab. */
export function xaAirM4bRtDataOpts(bcloRefs: unknown, jitSyms: unknown): unknown {
  return xaAirM4bRtDataOptsTbl(bcloRefs, jitSyms, null);
}

/** Assemble M4b runtime `.data` shaken directly by `live-lbls` using a pre-built `bclo-tbl`. */
export function xaAirM4bRtDataShakenTbl(bcloRefs: unknown, jitSyms: unknown, liveLbls: unknown, bcloTbl: unknown): unknown {
  const base = xaAirM4bRtDataOptsTbl(bcloRefs, jitSyms, bcloTbl);
  if (((!(jitSyms === null)) || (liveLbls === null))) {
    return base;
  } else {
    return xaAirM4bShakeRtDataLoop(base, liveLbls, null, null, null, null);
  }
}

/**
 * Assemble M4b runtime `.data` shaken directly by referenced label map `live-lbls` (full unshaken layout for JIT
 * hosts or when `live-lbls` is nil). Both the ELF linker and `xa-m4b-verify-grounding` feed identical label sets.
 */
export function xaAirM4bRtDataShaken(bcloRefs: unknown, jitSyms: unknown, liveLbls: unknown): unknown {
  return xaAirM4bRtDataShakenTbl(bcloRefs, jitSyms, liveLbls, null);
}

/**
 * Emit the PAL-only `.data` globals (tracked perm slabs, --lib lifecycle and library-thread state, pool worker
 * handle table, init error buffer) appended only to relocatable x86-64-linux objects: static zero-libc ELF binaries
 * never reference them, and the 8 KiB Darwin futex table is never needed on Linux.
 */
export function xaAirM4bRtDataPal(): unknown {
  return reverse(
    (() => {
      const __th_1 = xaAsm(null, align8());
      const __th_2 = xaRtDataQ("rt_perm_chunk_head", 0n, __th_1);
      const __th_3 = xaRtDataQ("rt_lib_lifecycle_lock", 0n, __th_2);
      const __th_4 = xaRtDataQ("rt_lib_init_state", 0n, __th_3);
      const __th_5 = xaRtDataQ("rt_lib_err_active", 0n, __th_4);
      const __th_6 = xaRtDataQ("rt_lib_init_owner", 0n, __th_5);
      const __th_7 = xaRtDataQ("rt_lib_tc_count", 0n, __th_6);
      const __th_8 = xaRtDataQ("rt_lib_tc_key", 0n, __th_7);
      const __th_9 = xaRtDataQ("rt_lib_thr_live", 0n, __th_8);
      const __th_10 = xaRtDataQ("rt_lib_stopping", 0n, __th_9);
      const __th_11 = xaRtDataQ("rt_pool_stop", 0n, __th_10);
      const __th_12 = xaRtDataQ("rt_lib_orphan_msgs", 0n, __th_11);
      const __th_13 = xaRtDataQ("rt_has_fsgsbase", 0n, __th_12);
      const __th_14 = xaAirM4bDataZ("rt_lib_pool_thr", 128n, __th_13);
      return xaAirM4bDataZ("rt_lib_init_errbuf", 256n, __th_14);
    })()
  );
}

/**
 * PAL-only `.data` globals of a relocatable x86-64 object for target descriptor td: xa-air-m4b-rt-data-pal plus, on
 * Windows, the 8 KiB rt_pal_futex_table that holds all Win32 PAL state (SRW locks, condition variables, fd table).
 */
export function xaAirM4bRtDataPalFor(td: unknown): unknown {
  if (((!(td === null)) && al_truthy(xaAirRtTargetWindowsP(td)))) {
    return xaAppendFast(
      xaAirM4bRtDataPal(),
      reverse(xaAirM4bDataZ("rt_pal_futex_table", 8192n, xaAsm(null, align8())))
    );
  } else {
    return xaAirM4bRtDataPal();
  }
}

/** Advance offset over one normalized data directive, returning the new byte offset. */
// local
function xaM4bDataDirNext(ins: unknown, pos: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 0n:
    {
      return pos;
    }
    case 46n:
    case 47n:
    {
      return al_wrap((pos + 8n));
    }
    case 48n:
    {
      return al_wrap((pos + al_len(head(tail(ins)))));
    }
    case 49n:
    {
      return al_wrap((pos + head(tail(ins))));
    }
    case 50n:
    {
      return al_wrap((pos + xaAlign8Pad(pos)));
    }
    default:
    {
      if (numberp(op)) {
        return al_wrap((pos + xaInstSize(ins, pos)));
      } else {
        return pos;
      }
    }
  }
}

/** Walk normalized file-backed data directives and collect (sym start-va size) entries in reverse order. */
// local
function xaM4bDataObjsWalk(insts: unknown, pos: unknown, vaddr: unknown, curSym: unknown, curStart: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    if ((curSym === null)) {
      return acc;
    } else {
      return cons([curSym, al_wrap((vaddr + curStart)), al_wrap((pos - curStart))], acc);
    }
  } else {
    const ins = head(insts);
    const op = head(ins);
    if (al_eq(op, 0n)) {
      const acc1 = (
        (curSym === null)
          ? acc
          : cons([curSym, al_wrap((vaddr + curStart)), al_wrap((pos - curStart))], acc)
      );
      return xaM4bDataObjsWalk(tail(insts), pos, vaddr, nth(1n, ins), pos, acc1);
    } else {
      return xaM4bDataObjsWalk(tail(insts), xaM4bDataDirNext(ins, pos), vaddr, curSym, curStart, acc);
    }
  }
}

/** Collect (sym base-va size) entries for relocated runtime BSS buffers from xa-rt-bss-split's (lbl . off) list. */
// local
function xaM4bRtBssObjs(lbls: unknown, base: unknown, tot: unknown, acc: unknown): unknown {
  if ((lbls === null)) {
    return acc;
  } else {
    const e = head(lbls);
    const nxt = tail(lbls);
    const off = tail(e);
    const end = ((nxt === null) ? tot : tail(head(nxt)));
    return xaM4bRtBssObjs(nxt, base, tot, cons([head(e), al_wrap((base + off)), al_wrap((end - off))], acc));
  }
}

/**
 * Derive the complete static RW (data-objs ...) list in VA coordinates: file-backed runtime+user objects, user BSS
 * (`xa_bss_base`), and every relocated runtime and user BSS buffer (e.g. `rt_mmap_tab`, `xa_qs_cells`).
 */
export function xaM4bDataObjsFromParts(rtdata: unknown, udata: unknown, bsssize: unknown, datavaddr: unknown): unknown {
  const rtSplit = xaRtBssSplit(rtdata, 0n, 49n);
  const uSplit = xaRtBssSplit(udata, 0n, 49n);
  const prd = xaPass1Data(head(rtSplit), 0n, datavaddr, new Map());
  const rtdsz = head(tail(prd));
  const pud = xaPass1Data(head(uSplit), rtdsz, datavaddr, tail(tail(prd)));
  const datasz = head(tail(pud));
  const bssbase = al_wrap((datasz + xaAlign8Pad(datasz)));
  const bssend = al_wrap((bssbase + bsssize));
  const rtBssSize = head(tail(rtSplit));
  const rtBssBase = ((rtBssSize === 0n) ? bssend : al_wrap((bssend + xaAlign16Pad(bssend))));
  const uBssSize = head(tail(uSplit));
  const uBssBase = (() => {
    const e = al_wrap((rtBssBase + rtBssSize));
    if ((uBssSize === 0n)) {
      return e;
    } else {
      return al_wrap((e + xaAlign16Pad(e)));
    }
  })();
  const __th_1 = xaM4bDataObjsWalk(head(prd), 0n, datavaddr, null, 0n, null);
  const __th_2 = xaM4bDataObjsWalk(head(pud), rtdsz, datavaddr, null, rtdsz, __th_1);
  const __th_3 = cons(["xa_bss_base", al_wrap((datavaddr + bssbase)), bsssize], __th_2);
  const __th_4 = xaM4bRtBssObjs(tail(tail(rtSplit)), al_wrap((datavaddr + rtBssBase)), rtBssSize, __th_3);
  const __th_5 = xaM4bRtBssObjs(tail(tail(uSplit)), al_wrap((datavaddr + uBssBase)), uBssSize, __th_4);
  return reverse(__th_5);
}

/** Read a little-endian 64-bit unsigned word from byte string `s` at `off`. */
// local
function xaM4bU64At(s: unknown, off: unknown, i: unknown, acc: unknown): unknown {
  if ((i === 8n)) {
    return acc;
  } else {
    return xaM4bU64At(s, off, al_wrap((i + 1n)), (acc + (al_at(s, al_wrap((off + i))) * al_wrap((1n << (al_wrap((8n * i)) & 63n))))));
  }
}

/** Find the tiled code item `(name kind start end ...)` whose `[start, end)` contains `va`, or nil. */
// local
function xaM4bFindItemVa(itemsV: unknown, lo: unknown, hi: unknown, va: unknown): unknown {
  if ((lo >= hi)) {
    return null;
  } else {
    const mid = (al_wrap((lo + hi)) >> 1n);
    const it = al_vec_ref(itemsV, mid);
    const st = nth(2n, it);
    const en = nth(3n, it);
    if ((va < st)) {
      return xaM4bFindItemVa(itemsV, lo, mid, va);
    } else if ((va >= en)) {
      return xaM4bFindItemVa(itemsV, al_wrap((mid + 1n)), hi, va);
    } else {
      return it;
    }
  }
}

/** Scan every 8-byte-aligned file-backed RW data word for pointers into `[vbase + 192, vbase + code-end)`. */
// local
function xaM4bScanDrefsLoop(elf: unknown, dataOff: unknown, dataVaddr: unknown, j: unknown, end: unknown, itemsV: unknown, nitems: unknown, vbase: unknown, codeEnd: unknown, acc: unknown): unknown {
  if ((j >= end)) {
    return reverse(acc);
  } else {
    const w = xaM4bU64At(elf, al_wrap((dataOff + j)), 0n, 0n);
    if (((w >= al_wrap((vbase + 192n))) && (w < al_wrap((vbase + codeEnd))))) {
      const it = xaM4bFindItemVa(itemsV, 0n, nitems, w);
      return xaM4bScanDrefsLoop(elf, dataOff, dataVaddr, al_wrap((j + 8n)), end, itemsV, nitems, vbase, codeEnd, ((it === null) ? acc : cons([al_wrap((dataVaddr + j)), nth(0n, it), w], acc)));
    } else {
      return xaM4bScanDrefsLoop(elf, dataOff, dataVaddr, al_wrap((j + 8n)), end, itemsV, nitems, vbase, codeEnd, acc);
    }
  }
}

/** Collect top-level non-dot labels from an x86-64 IR list into a list of `(name . kind)` pairs. */
export function xaM4bIrTopLabels(ir: unknown, kind: unknown, seen: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return cons(seen, acc);
  } else {
    const ins = head(ir);
    const op = head(ins);
    if (((al_eq(op, 0n) || al_eq(op, sym("label"))) &&
      pairp(tail(ins)) &&
      stringp(nth(1n, ins)) &&
      (al_len(nth(1n, ins)) > 0n) &&
      (!(al_at(nth(1n, ins), 0n) === 46n)) &&
      (!(seen.has(nth(1n, ins)))))) {
      return xaM4bIrTopLabels(tail(ir), kind, mapPut(seen, nth(1n, ins), true), cons(cons(nth(1n, ins), kind), acc));
    } else {
      return xaM4bIrTopLabels(tail(ir), kind, seen, acc);
    }
  }
}

/** Tail-recursively insert `x` into ascending `start-va` list `sorted`, prepending reversed prefix `pre`. */
// local
function xaM4bInsItem(x: unknown, sorted: unknown, pre: unknown): unknown {
  if ((sorted === null)) {
    return xaRevPrepend(pre, [x]);
  } else if ((nth(2n, x) <= nth(2n, head(sorted)))) {
    return xaRevPrepend(pre, cons(x, sorted));
  } else {
    return xaM4bInsItem(x, tail(sorted), cons(head(sorted), pre));
  }
}

/** Sort a list of `(name kind start-va extra)` entries by ascending `start-va`. */
// local
function xaM4bSortItems(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaM4bSortItems(tail(xs), xaM4bInsItem(head(xs), acc, null));
  }
}

/** 32-bit unsigned right-rotate of `x` by `n` bits. */
// local
function xaM4bRotr32(x: unknown, n: unknown): unknown {
  return (((x >> (n & 63n)) | al_wrap((x << (al_wrap((32n - n)) & 63n)))) & 4294967295n);
}

/** Read one byte of the FIPS 180-4 SHA-256 padded message `s` (length `n`, total padded length `tot`) at index `i`. */
// local
function xaM4bShaPadByte(s: unknown, n: unknown, tot: unknown, i: unknown): unknown {
  if ((i < n)) {
    return al_at(s, i);
  } else if ((i === n)) {
    return 128n;
  } else if ((i < al_wrap((tot - 8n)))) {
    return 0n;
  } else {
    return ((al_wrap((n * 8n)) >> (al_wrap((al_wrap((al_wrap((tot - 1n)) - i)) * 8n)) & 63n)) & 255n);
  }
}

/** Read big-endian u32 word `j` (0..15) of the 64-byte block starting at `blk` in padded `s`. */
// local
function xaM4bShaBlkW(s: unknown, n: unknown, tot: unknown, blk: unknown, j: unknown): unknown {
  const p = al_wrap((blk + al_wrap((j * 4n))));
  return (al_wrap((xaM4bShaPadByte(s, n, tot, p) << 24n)) | (al_wrap((xaM4bShaPadByte(s, n, tot, al_wrap((p + 1n))) << 16n)) | (al_wrap((xaM4bShaPadByte(s, n, tot, al_wrap((p + 2n))) << 8n)) | xaM4bShaPadByte(s, n, tot, al_wrap((p + 3n))))));
}

/** Expand the 64-word SHA-256 message schedule `w` (vector of 64 u32s) for block at `blk`. */
// local
function xaM4bShaSched(s: unknown, n: unknown, tot: unknown, blk: unknown, w: unknown, i: unknown): unknown {
  if ((i >= 64n)) {
    return w;
  } else if ((i < 16n)) {
    return xaM4bShaSched(s, n, tot, blk, vecSet(w, i, xaM4bShaBlkW(s, n, tot, blk, i)), al_wrap((i + 1n)));
  } else {
    const w15 = al_vec_ref(w, al_wrap((i - 15n)));
    const w2 = al_vec_ref(w, al_wrap((i - 2n)));
    const s0 = (xaM4bRotr32(w15, 7n) ^ (xaM4bRotr32(w15, 18n) ^ (w15 >> 3n)));
    const s1 = (xaM4bRotr32(w2, 17n) ^ (xaM4bRotr32(w2, 19n) ^ (w2 >> 10n)));
    const nv = (al_wrap((al_wrap((al_vec_ref(w, al_wrap((i - 16n))) + s0)) + al_wrap((al_vec_ref(w, al_wrap((i - 7n))) + s1)))) & 4294967295n);
    return xaM4bShaSched(s, n, tot, blk, vecSet(w, i, nv), al_wrap((i + 1n)));
  }
}

/** Run the 64 SHA-256 compression rounds on `(a b c d e f g h)` using schedule `w` and constants `kv`. */
// local
function xaM4bShaRounds(i: unknown, w: unknown, kv: unknown, a: unknown, b: unknown, c: unknown, d: unknown, e: unknown, f: unknown, g: unknown, h: unknown): unknown {
  if ((i >= 64n)) {
    return [a, b, c, d, e, f, g, h];
  } else {
    const s1 = (xaM4bRotr32(e, 6n) ^ (xaM4bRotr32(e, 11n) ^ xaM4bRotr32(e, 25n)));
    const ch = ((e & f) ^ (((e ^ 4294967295n) & 4294967295n) & g));
    const t1 = (al_wrap((al_wrap((al_wrap((h + s1)) + ch)) + al_wrap((al_vec_ref(kv, i) + al_vec_ref(w, i))))) & 4294967295n);
    const s0 = (xaM4bRotr32(a, 2n) ^ (xaM4bRotr32(a, 13n) ^ xaM4bRotr32(a, 22n)));
    const maj = ((a & b) ^ ((a & c) ^ (b & c)));
    const t2 = (al_wrap((s0 + maj)) & 4294967295n);
    return xaM4bShaRounds(al_wrap((i + 1n)), w, kv, (al_wrap((t1 + t2)) & 4294967295n), a, b, c, (al_wrap((d + t1)) & 4294967295n), e, f, g);
  }
}

/** Process all 64-byte padded blocks of `s` into the 8-word SHA-256 state `st`. */
// local
function xaM4bShaBlocks(s: unknown, n: unknown, tot: unknown, blk: unknown, kv: unknown, w: unknown, st: unknown): unknown {
  if ((blk >= tot)) {
    return st;
  } else {
    const w1 = xaM4bShaSched(s, n, tot, blk, w, 0n);
    const r = xaM4bShaRounds(0n, w1, kv, al_vec_ref(st, 0n), al_vec_ref(st, 1n), al_vec_ref(st, 2n), al_vec_ref(st, 3n), al_vec_ref(st, 4n), al_vec_ref(st, 5n), al_vec_ref(st, 6n), al_vec_ref(st, 7n));
    const st1 = [
      (al_wrap((al_vec_ref(st, 0n) + al_vec_ref(r, 0n))) & 4294967295n),
      (al_wrap((al_vec_ref(st, 1n) + al_vec_ref(r, 1n))) & 4294967295n),
      (al_wrap((al_vec_ref(st, 2n) + al_vec_ref(r, 2n))) & 4294967295n),
      (al_wrap((al_vec_ref(st, 3n) + al_vec_ref(r, 3n))) & 4294967295n),
      (al_wrap((al_vec_ref(st, 4n) + al_vec_ref(r, 4n))) & 4294967295n),
      (al_wrap((al_vec_ref(st, 5n) + al_vec_ref(r, 5n))) & 4294967295n),
      (al_wrap((al_vec_ref(st, 6n) + al_vec_ref(r, 6n))) & 4294967295n),
      (al_wrap((al_vec_ref(st, 7n) + al_vec_ref(r, 7n))) & 4294967295n)
    ];
    return xaM4bShaBlocks(s, n, tot, al_wrap((blk + 64n)), kv, w1, st1);
  }
}

/** Format one 32-bit unsigned integer `u` as 8 lowercase hex digits. */
// local
function xaM4bU32Hex(u: unknown, sh: unknown, acc: unknown): unknown {
  if ((sh < 0n)) {
    return xaJoinRev(acc);
  } else {
    const nib = ((u >> (sh & 63n)) & 15n);
    const dig = "0123456789abcdef";
    return xaM4bU32Hex(u, al_wrap((sh - 4n)), cons(al_sub(dig, nib, al_wrap((nib + 1n))), acc));
  }
}

/** Format the 8-word SHA-256 state vector `st` into a 64-character lowercase hex digest. */
// local
function xaM4bShaStHex(st: unknown, i: unknown, acc: unknown): unknown {
  if ((i >= 8n)) {
    return xaJoinRev(acc);
  } else {
    return xaM4bShaStHex(st, al_wrap((i + 1n)), cons(xaM4bU32Hex(al_vec_ref(st, i), 28n, null), acc));
  }
}

/** Pure Stage-0 FIPS 180-4 SHA-256 lowercase 64-char hex digest of raw bytes `s` for MACH-SHA item binding. */
export function xaM4bSha256Hex(s: unknown): unknown {
  const n = al_len(s);
  const rem = (al_wrap((n + 9n)) & 63n);
  const tot = ((rem === 0n) ? al_wrap((n + 9n)) : al_wrap((al_wrap((n + 9n)) + al_wrap((64n - rem)))));
  const kv = xaAirListToVec(xaRtActShaKList());
  const st0 = [
    1779033703n,
    3144134277n,
    1013904242n,
    2773480762n,
    1359893119n,
    2600822924n,
    528734635n,
    1541459225n
  ];
  const st1 = xaM4bShaBlocks(s, n, tot, 0n, kv, xaAirListToVec(xaRtActShaKList()), st0);
  return xaM4bShaStHex(st1, 0n, null);
}

/** Assign `[start-va, end-va)` and SHA-256 byte digest to each sorted code item up to `code-end-va`. */
// local
function xaM4bFinalizeItems(xs: unknown, elf: unknown, vbase: unknown, codeEndVa: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const it = head(xs);
    const nxt = tail(xs);
    const st = nth(2n, it);
    const en = ((nxt === null) ? codeEndVa : nth(2n, head(nxt)));
    const bs = ((en > st) ? al_sub(elf, al_wrap((st - vbase)), al_wrap((en - vbase))) : "");
    const sh = xaM4bSha256Hex(bs);
    return xaM4bFinalizeItems(nxt, elf, vbase, codeEndVa, cons([nth(0n, it), nth(1n, it), st, en, nth(3n, it), sh], acc));
  }
}

/** Classify one rel32 relocation `(lbl . next-va)` into `(kind callee)` and insert into `em` keyed by source item name. */
// local
function xaM4bAddRelEdge(lbl: unknown, nextVa: unknown, elf: unknown, vbase: unknown, itemsV: unknown, nitems: unknown, tbl: unknown, em: unknown): unknown {
  const relVa = al_wrap((nextVa - 4n));
  const srcIt = xaM4bFindItemVa(itemsV, 0n, nitems, relVa);
  const tgtVa = ((srcIt === null) ? null : xaLblGetVal(lbl, tbl));
  const tgtIt = (numberp(tgtVa) ? xaM4bFindItemVa(itemsV, 0n, nitems, tgtVa) : null);
  if (((srcIt === null) || (tgtIt === null))) {
    return em;
  } else {
    const fo = al_wrap((relVa - vbase));
    const b1 = ((fo >= 1n) ? al_at(elf, al_wrap((fo - 1n))) : 0n);
    const b2 = ((fo >= 2n) ? al_at(elf, al_wrap((fo - 2n))) : 0n);
    const snm = nth(0n, srcIt);
    const tnm = nth(0n, tgtIt);
    const sameP = al_equal(snm, tnm);
    const kd = ((b1 === 232n) ? sym("call") : ((b1 === 233n) ? (al_truthy(sameP) ? null : sym("tail")) : (((b2 === 15n) && (b1 >= 128n) && (b1 <= 143n)) ? (al_truthy(sameP) ? null : sym("cjmp")) : sym("addr"))));
    if ((kd === null)) {
      return em;
    } else {
      const cur = (em.get(snm) ?? null);
      const ek = cons(kd, tnm);
      if (al_truthy(member(ek, cur))) {
        return em;
      } else {
        return mapPut(em, snm, cons(ek, cur));
      }
    }
  }
}

/** Walk a chunk vector's relocation list `(idx . (lbl . next-off))` and record code edges in `em`. */
// local
function xaM4bChunkEdgesLoop(rels: unknown, cvbase: unknown, elf: unknown, vbase: unknown, itemsV: unknown, nitems: unknown, tbl: unknown, em: unknown): unknown {
  if ((rels === null)) {
    return em;
  } else {
    const r = head(rels);
    const el = tail(r);
    const lbl = head(el);
    const nxt = al_wrap((cvbase + tail(el)));
    return xaM4bChunkEdgesLoop(tail(rels), cvbase, elf, vbase, itemsV, nitems, tbl, xaM4bAddRelEdge(lbl, nxt, elf, vbase, itemsV, nitems, tbl, em));
  }
}

/** Walk streaming `codeacc` (scalar `(lbl . next-va)` pairs and chunk vectors) to build `item-name -> ((kind . callee) ...)`. */
// local
function xaM4bCollectCodeEdges(codeacc: unknown, elf: unknown, vbase: unknown, itemsV: unknown, nitems: unknown, tbl: unknown, em: unknown): unknown {
  if ((codeacc === null)) {
    return em;
  } else {
    const el = head(codeacc);
    if (pairp(el)) {
      return xaM4bCollectCodeEdges(tail(codeacc), elf, vbase, itemsV, nitems, tbl, xaM4bAddRelEdge(head(el), tail(el), elf, vbase, itemsV, nitems, tbl, em));
    } else if (vecp(el)) {
      return xaM4bCollectCodeEdges(tail(codeacc), elf, vbase, itemsV, nitems, tbl, xaM4bChunkEdgesLoop(al_at(el, 2n), al_at(el, 3n), elf, vbase, itemsV, nitems, tbl, em));
    } else {
      return xaM4bCollectCodeEdges(tail(codeacc), elf, vbase, itemsV, nitems, tbl, em);
    }
  }
}

/** Compute max GC slot count from `(142 5 -8 c)` running-count stores in `insts` (0 if none). */
// local
function xaM4bIrMaxGcSlots(insts: unknown, mx: unknown): unknown {
  if ((insts === null)) {
    return mx;
  } else {
    const ins = head(insts);
    if ((pairp(ins) &&
      (head(ins) === 142n) &&
      (nth(1n, ins) === 5n) &&
      (nth(2n, ins) === -8n) &&
      numberp(nth(3n, ins)))) {
      return xaM4bIrMaxGcSlots(tail(insts), ((nth(3n, ins) > mx) ? nth(3n, ins) : mx));
    } else {
      return xaM4bIrMaxGcSlots(tail(insts), mx);
    }
  }
}

/** Index extracted jump-table entries `((jtbl-lbl tgt0 tgt1 ...) ...)` into a map keyed by `jtbl-lbl`. */
export function xaM4bJtblsToMap(jtbls: unknown, m: unknown): unknown {
  if ((jtbls === null)) {
    return m;
  } else {
    const jt = head(jtbls);
    return xaM4bJtblsToMap(tail(jtbls), mapPut(m, head(jt), jt));
  }
}

/** Collect jump-table metadata entries referenced by `(15 _ jtbl-lbl)` in `insts` (deduplicated, in order). */
// local
function xaM4bFnJtbls(insts: unknown, jtblM: unknown, seen: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return reverse(acc);
  } else {
    const ins = head(insts);
    if ((pairp(ins) &&
      (head(ins) === 15n) &&
      stringp(nth(2n, ins)) &&
      jtblM.has(nth(2n, ins)) &&
      (!(seen.has(nth(2n, ins)))))) {
      const lbl = nth(2n, ins);
      return xaM4bFnJtbls(tail(insts), jtblM, mapPut(seen, lbl, true), cons((jtblM.get(lbl) ?? null), acc));
    } else {
      return xaM4bFnJtbls(tail(insts), jtblM, seen, acc);
    }
  }
}

/** Build `fn-lbl -> normalized-insts` map across streamed `user-irs` for 1-to-1 `lfuncs`-ordered `--image` dumps. */
// local
function xaM4bIrsByLbl(irs: unknown, acc: unknown): unknown {
  if ((irs === null)) {
    return acc;
  } else {
    const ninsts = xaNormInsts(head(irs));
    const flbl = (
      (pairp(ninsts) &&
        pairp(head(ninsts)) &&
        (head(head(ninsts)) === 0n) &&
        stringp(nth(1n, head(ninsts))))
        ? nth(1n, head(ninsts))
        : ""
    );
    return xaM4bIrsByLbl(tail(irs), (al_equal(flbl, "") ? acc : mapPut(acc, flbl, ninsts)));
  }
}

/** Tail loop formatting `lfuncs` in AIR-L order using `ir-m` (`fn-lbl -> ninsts`) and `jtbl-m` with `(ev 1 ...)` evidence. */
// local
function xaM4bFmtLfuncsMir(lfuncs: unknown, fnLblMap: unknown, irM: unknown, jtblM: unknown, mdata: unknown, acc: unknown): unknown {
  if ((lfuncs === null)) {
    return xaJoinRev(cons(")\n", acc));
  } else {
    const afn = head(lfuncs);
    const flbl = xaBeX64FnLbl(xaAirFnName(afn), fnLblMap);
    const ninsts = (irM.has(flbl) ? (irM.get(flbl) ?? null) : null);
    return xaM4bFmtLfuncsMir(tail(lfuncs), fnLblMap, irM, jtblM, mdata, (
      (ninsts === null)
        ? acc
        : (() => {
          const ngc = xaM4bIrMaxGcSlots(ninsts, 0n);
          const jts = xaM4bFnJtbls(ninsts, jtblM, new Map(), null);
          const evS = xaBeX64Tier2DumpEvData(afn, ninsts, mdata);
          return cons(
            xaCat5(
              "(",
              xaIrSexpEsc(flbl),
              xaCat3(" ", al_str(ngc), " 0 nil\n"),
              xaIrSexpList(ninsts),
              xaCat4(" ", xaDumpAirMirJtblsSexp(jts), evS, ")\n")
            ),
            acc
          );
        })()
    ));
  }
}

/** Format exact streamed user IR lists `user-irs` in `lfuncs` order as `USER-MIR` entries `(flbl meta-ngc 0 nil ninsts jtbls ev)`. */
export function xaM4bFmtUserMirIrs(irs: unknown, lfuncs: unknown, fnLblMap: unknown, jtblM: unknown, mdata: unknown, acc: unknown): unknown {
  return xaM4bFmtLfuncsMir(lfuncs, fnLblMap, xaM4bIrsByLbl(irs, new Map()), jtblM, mdata, acc);
}

/** Record one code edge `(kd . tnm)` from `snm` into `em` if `lbl` resolves to a tiled code item in `items-v`. */
// local
function xaM4bAddIrEdge(snm: unknown, kd: unknown, lbl: unknown, itemsV: unknown, nitems: unknown, tbl: unknown, em: unknown): unknown {
  const va = (stringp(lbl) ? xaLblGetVal(lbl, tbl) : null);
  const tit = (numberp(va) ? xaM4bFindItemVa(itemsV, 0n, nitems, va) : null);
  if ((tit === null)) {
    return em;
  } else {
    const tnm = nth(0n, tit);
    const sameP = al_equal(snm, tnm);
    const k1 = (al_eq(kd, sym("call")) ? sym("call") : (al_eq(kd, sym("tail")) ? (al_truthy(sameP) ? null : sym("tail")) : (al_eq(kd, sym("cjmp")) ? (al_truthy(sameP) ? null : sym("cjmp")) : sym("addr"))));
    if ((k1 === null)) {
      return em;
    } else {
      const cur = (em.get(snm) ?? null);
      const ek = cons(k1, tnm);
      if (al_truthy(member(ek, cur))) {
        return em;
      } else {
        return mapPut(em, snm, cons(ek, cur));
      }
    }
  }
}

/** Walk normalized MIR instructions of user item `snm` and record all code edges (including backward calls) in `em`. */
// local
function xaM4bUserIrEdges(snm: unknown, insts: unknown, itemsV: unknown, nitems: unknown, tbl: unknown, em: unknown): unknown {
  if ((insts === null)) {
    return em;
  } else {
    const ins = head(insts);
    const op = head(ins);
    const em1 = ((op === 9n) ? xaM4bAddIrEdge(snm, sym("call"), nth(1n, ins), itemsV, nitems, tbl, em) : (((op === 7n) || (op === 8n)) ? xaM4bAddIrEdge(snm, sym("tail"), nth(1n, ins), itemsV, nitems, tbl, em) : (((op === 5n) || (op === 6n)) ? xaM4bAddIrEdge(snm, sym("cjmp"), nth(2n, ins), itemsV, nitems, tbl, em) : ((op === 15n) ? xaM4bAddIrEdge(snm, sym("addr"), nth(2n, ins), itemsV, nitems, tbl, em) : em))));
    return xaM4bUserIrEdges(snm, tail(insts), itemsV, nitems, tbl, em1);
  }
}

/** Walk all streamed user IR lists and record every user item's code edges in `em`. */
// local
function xaM4bCollectUserEdges(irs: unknown, itemsV: unknown, nitems: unknown, tbl: unknown, em: unknown): unknown {
  if ((irs === null)) {
    return em;
  } else {
    const ninsts = xaNormInsts(head(irs));
    const flbl = (
      (pairp(ninsts) &&
        pairp(head(ninsts)) &&
        (head(head(ninsts)) === 0n) &&
        stringp(nth(1n, head(ninsts))))
        ? nth(1n, head(ninsts))
        : ""
    );
    return xaM4bCollectUserEdges(tail(irs), itemsV, nitems, tbl, (al_equal(flbl, "") ? em : xaM4bUserIrEdges(flbl, ninsts, itemsV, nitems, tbl, em)));
  }
}

/** Scan an `rt` item's bytes `[fo, fe)` for a pre-resolved template self-call `e8 <rel32>` targeting `fo`. */
// local
function xaM4bRtHasSelfCallP(elf: unknown, fo: unknown, p: unknown, fe: unknown): unknown {
  if ((al_wrap((p + 5n)) > fe)) {
    return null;
  } else if (((al_at(elf, p) === 232n) &&
    al_truthy((() => {
      const u = (al_at(elf, al_wrap((p + 1n))) | (al_wrap((al_at(elf, al_wrap((p + 2n))) << 8n)) | (al_wrap((al_at(elf, al_wrap((p + 3n))) << 16n)) | al_wrap((al_at(elf, al_wrap((p + 4n))) << 24n)))));
      const rel = ((u >= 2147483648n) ? al_wrap((u - 4294967296n)) : u);
      return al_bool((al_wrap((al_wrap((p + 5n)) + rel)) === fo));
    })()))) {
    return true;
  } else {
    return xaM4bRtHasSelfCallP(elf, fo, al_wrap((p + 1n)), fe);
  }
}

/** Record template-resolved self-call edges `(call . nm)` for every `rt` item in `items`. */
// local
function xaM4bCollectRtSelfCalls(items: unknown, elf: unknown, vbase: unknown, em: unknown): unknown {
  if ((items === null)) {
    return em;
  } else {
    const it = head(items);
    const nm = nth(0n, it);
    const kd = nth(1n, it);
    const fo = al_wrap((nth(2n, it) - vbase));
    const fe = al_wrap((nth(3n, it) - vbase));
    return xaM4bCollectRtSelfCalls(tail(items), elf, vbase, (
      (al_eq(kd, sym("rt")) && al_truthy(xaM4bRtHasSelfCallP(elf, fo, fo, fe)))
        ? (() => {
          const cur = (em.get(nm) ?? null);
          const ek = cons(sym("call"), nm);
          if (al_truthy(member(ek, cur))) {
            return em;
          } else {
            return mapPut(em, nm, cons(ek, cur));
          }
        })()
        : em
    ));
  }
}

/** Format `(edges (kind "callee") ...)` for one item. */
// local
function xaM4bFmtEdges(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return xaJoinRev(cons(")", acc));
  } else {
    const e = head(es);
    return xaM4bFmtEdges(tail(es), cons(xaCat5(" (", al_str(head(e)), " \"", xaJsonEscStr(tail(e)), "\")"), acc));
  }
}

/** Format a list of strings as quoted S-expression atoms separated by spaces. */
// local
function xaM4bFmtStrs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaJoinRev(acc);
  } else {
    return xaM4bFmtStrs(tail(xs), cons(xaCat3(" \"", xaJsonEscStr(head(xs)), "\""), acc));
  }
}

/** Format `(data-objs ("sym" base size) ...)` as S-expression text. */
// local
function xaM4bFmtDataObjs(objs: unknown, acc: unknown): unknown {
  if ((objs === null)) {
    return xaJoinRev(cons(")\n", acc));
  } else {
    const o = head(objs);
    return xaM4bFmtDataObjs(tail(objs), cons(
      xaCat5(
        " (\"",
        xaJsonEscStr(nth(0n, o)),
        "\" ",
        al_str(nth(1n, o)),
        xaCat3(" ", al_str(nth(2n, o)), ")")
      ),
      acc
    ));
  }
}

/** Format `(drefs (data-va "item" target-va) ...)` as S-expression text. */
// local
function xaM4bFmtDrefs(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return xaJoinRev(cons(")\n", acc));
  } else {
    const d = head(ds);
    return xaM4bFmtDrefs(tail(ds), cons(
      xaCat5(
        " (",
        al_str(nth(0n, d)),
        " \"",
        xaJsonEscStr(nth(1n, d)),
        xaCat3("\" ", al_str(nth(2n, d)), ")")
      ),
      acc
    ));
  }
}

/** Format `(items ...)` entries for stubs, runtime routines, and user functions (with recorded edges for T3). */
// local
function xaM4bFmtItems(items: unknown, edgesM: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return xaJoinRev(cons("  )\n", acc));
  } else {
    const it = head(items);
    const nm = nth(0n, it);
    const kd = nth(1n, it);
    const st = nth(2n, it);
    const en = nth(3n, it);
    const ex = nth(4n, it);
    const sh = nth(5n, it);
    const es = xaM4bFmtEdges(reverse((edgesM.get(nm) ?? null)), [" (edges"]);
    const line = (al_eq(kd, sym("stub")) ? xaCat5(
      "    (stub \"",
      xaJsonEscStr(nm),
      "\" tramp ",
      al_str(st),
      xaCat5(" ", al_str(en), " \"", sh, "\")\n")
    ) : (al_eq(kd, sym("rt")) ? xaCat5(
      "    (rt \"",
      xaJsonEscStr(nm),
      "\" tmpl ",
      al_str(st),
      xaCat5(" ", al_str(en), (al_truthy(ex) ? " t \"" : " nil \""), sh, xaCat3("\"", es, ")\n"))
    ) : xaCat5(
      "    (user \"",
      xaJsonEscStr(nm),
      "\" \"",
      xaJsonEscStr((stringp(ex) ? ex : nm)),
      xaCat5("\" ", al_str(st), " ", al_str(en), xaCat5(" \"", sh, "\"", es, ")\n"))
    )));
    return xaM4bFmtItems(tail(items), edgesM, cons(line, acc));
  }
}

/**
 * Format the complete `(rt-air-v1 ...)` section from a linked-image context vector:
 * `#('rt-air-ctx elf tbl codeend dataoff datasz dmemsz bclo-refs jit-syms rtdata udata bsssize raw-items core-roots err-roots static-roots codeacc)`.
 */
export function xaM4bBuildRtAirV1(ctx: unknown): unknown {
  const vbase = 4194304n;
  const elf = al_at(ctx, 1n);
  const tbl = al_at(ctx, 2n);
  const codeend = al_at(ctx, 3n);
  const dataoff = al_at(ctx, 4n);
  const datasz = al_at(ctx, 5n);
  const dmemsz = al_at(ctx, 6n);
  const bcloRefs = al_at(ctx, 7n);
  const jitSyms = al_at(ctx, 8n);
  const rtdata = al_at(ctx, 9n);
  const udata = al_at(ctx, 10n);
  const bsssize = al_at(ctx, 11n);
  const rawItems = al_at(ctx, 12n);
  const coreRoots = al_at(ctx, 13n);
  const errRoots = al_at(ctx, 14n);
  const staticRoots = al_at(ctx, 15n);
  const codeacc = ((al_len(ctx) > 16n) ? al_at(ctx, 16n) : null);
  const userIrs = ((al_len(ctx) > 17n) ? al_at(ctx, 17n) : null);
  const initArgs = ((al_len(ctx) > 18n) ? al_at(ctx, 18n) : null);
  const datavaddr = al_wrap((vbase + dataoff));
  const entry = xaLookupLabel("_start", tbl);
  const sorted = xaM4bSortItems(rawItems, null);
  const items = xaM4bFinalizeItems(sorted, elf, vbase, al_wrap((vbase + codeend)), null);
  const itemsV = xaAirListToVec(items);
  const edgesM0 = xaM4bCollectCodeEdges(codeacc, elf, vbase, itemsV, al_len(itemsV), tbl, new Map());
  const edgesM1 = xaM4bCollectUserEdges(userIrs, itemsV, al_len(itemsV), tbl, edgesM0);
  const edgesM = xaM4bCollectRtSelfCalls(items, elf, vbase, edgesM1);
  const dobjs = xaM4bDataObjsFromParts(rtdata, udata, bsssize, datavaddr);
  const drefs = xaM4bScanDrefsLoop(elf, dataoff, datavaddr, 0n, (datasz & -8n), itemsV, al_len(itemsV), vbase, codeend, null);
  return xaCat5(
    xaCat5(
      "\n(rt-air-v1\n  (vbase 4194304)\n  (code-end ",
      al_str(codeend),
      ")\n  (data-off ",
      al_str(dataoff),
      xaCat5(
        ")\n  (data-filesz ",
        al_str(datasz),
        ")\n  (data-memsz ",
        al_str(dmemsz),
        xaCat3(")\n  (entry ", al_str(entry), ")\n")
      )
    ),
    xaCat5(
      "  (data-args (",
      xaM4bFmtStrs(bcloRefs, null),
      ") (",
      xaM4bFmtStrs(jitSyms, null),
      xaCat3("))\n  ", formatSexp(cons(sym("init-args"), initArgs)), "\n")
    ),
    xaCat3(
      "  (data-objs",
      xaM4bFmtDataObjs(dobjs, null),
      xaCat5(
        "  (roots (core",
        xaM4bFmtStrs(coreRoots, null),
        ") (err",
        xaM4bFmtStrs(errRoots, null),
        xaCat3(") (static", xaM4bFmtStrs(staticRoots, null), "))\n")
      )
    ),
    xaCat3("  (drefs", xaM4bFmtDrefs(drefs, null), "  (items\n"),
    xaCat3(xaM4bFmtItems(items, edgesM, null), ")\n", "")
  );
}

/** Add zero-byte label aliases `(orig -> alt-va)` to `tbl` for any compact alternative kept in place of `orig`. */
export function xaM4bApplyZeroStubLbls(alts: unknown, tbl: unknown): unknown {
  if ((alts === null)) {
    return tbl;
  } else {
    const edge = head(alts);
    const orig = head(edge);
    const alt = tail(edge);
    const va = (numberp(xaLblGetVal(orig, tbl)) ? null : xaLblGetVal(alt, tbl));
    return xaM4bApplyZeroStubLbls(tail(alts), (numberp(va) ? xaLblPut(orig, va, tbl) : tbl));
  }
}

/** Populate label table `tbl` from a list of `(name va)` pairs, rejecting duplicate names. */
// local
function xaM4bLblPairsToTbl(ps: unknown, tbl: unknown): unknown {
  if ((ps === null)) {
    return xaM4bApplyZeroStubLbls(xaAirRtZeroStubAlts(), tbl);
  } else {
    const p = head(ps);
    const nm = nth(0n, p);
    if (numberp(xaLblGetVal(nm, tbl))) {
      throw new Error(("duplicate label in grounding table: " + nm));
    } else {
      return xaM4bLblPairsToTbl(tail(ps), xaLblPut(nm, nth(1n, p), tbl));
    }
  }
}

/**
 * Reject raw-byte/data emission ops (`46..50`) or malformed alignment/instruction forms in USER-MIR before re-encoding.
 * Allows pure canonical NOP alignment ops `51` (`(51)`) and `191` (`(191)` or `(191 n)` with `0 <= n <= 31`).
 */
// local
function xaM4bUserIrSafeP(insts: unknown): unknown {
  if ((insts === null)) {
    return true;
  } else if ((!pairp(insts))) {
    return null;
  } else {
    const ins = head(insts);
    if ((!(pairp(ins) && numberp(head(ins))))) {
      return null;
    } else {
      const op = head(ins);
      if (((op >= 46n) && (op <= 50n))) {
        return null;
      } else if ((op === 51n)) {
        if ((tail(ins) === null)) {
          return xaM4bUserIrSafeP(tail(insts));
        } else {
          return null;
        }
      } else if ((op === 191n)) {
        if (((tail(ins) === null) ||
          (pairp(tail(ins)) &&
            (tail(tail(ins)) === null) &&
            numberp(nth(1n, ins)) &&
            (!(f64p(nth(1n, ins)))) &&
            (nth(1n, ins) >= 0n) &&
            (nth(1n, ins) <= 31n)))) {
          return xaM4bUserIrSafeP(tail(insts));
        } else {
          return null;
        }
      } else {
        return xaM4bUserIrSafeP(tail(insts));
      }
    }
  }
}

/** Merge local/re-encoded label entries from `src` over `dst` without mutating `dst`. */
// local
function xaM4bMergeTblLoop(ks: unknown, src: unknown, dst: unknown): unknown {
  if ((ks === null)) {
    return dst;
  } else {
    const k = head(ks);
    return xaM4bMergeTblLoop(tail(ks), src, xaLblPut(k, (src.get(k) ?? null), dst));
  }
}

/** Merge all label bindings in `src` onto `dst`. */
// local
function xaM4bMergeTbl(src: unknown, dst: unknown): unknown {
  return xaM4bMergeTblLoop(mapKeys(src), src, dst);
}

/**
 * Re-encode each `(flbl insts)` user function using the trusted encoder at its VA from `tbl`,
 * rejecting raw-emission ops and returning `((flbl start-va reenc-len reenc-sha256) ... . ref-m)`.
 */
// local
function xaM4bReencodeUserLoop(ufns: unknown, vbase: unknown, tbl: unknown, refM: unknown, acc: unknown): unknown {
  if ((ufns === null)) {
    return cons(reverse(acc), refM);
  } else {
    const u = head(ufns);
    const flbl = nth(0n, u);
    const insts = nth(1n, u);
    const st = xaLblGetVal(flbl, tbl);
    if ((!numberp(st))) {
      throw new Error(("unknown user function label in re-encode: " + flbl));
    } else if ((!al_truthy(xaM4bUserIrSafeP(insts)))) {
      throw new Error(("forbidden raw-byte/align op in USER-MIR: " + flbl));
    } else {
      const pos0 = al_wrap((st - vbase));
      const st1 = xaStreamAddFnIr(insts, vbase, [pos0, new Map(), null]);
      const endOff = nth(0n, st1);
      const tbl1 = xaM4bMergeTbl(nth(1n, st1), tbl);
      const refM1 = xaAirM4bCollectCodeaccLbls(nth(2n, st1), refM);
      const chunks = xaStreamResolveLoop(nth(2n, st1), tbl1, null);
      const bs = xaChunksToBytes(chunks);
      const sh = xaM4bSha256Hex(bs);
      return xaM4bReencodeUserLoop(tail(ufns), vbase, tbl, refM1, cons([flbl, st, al_wrap((endOff - pos0)), sh], acc));
    }
  }
}

/** Collect generator event label names (`$ID:STR` -> `xstr_ID`, `'ID:F64` -> `xq_ID`, `&ID:PFX` -> `PFX<id>`) into `ev`. */
// local
function xaM4bTmplScanEvents(lut: unknown, s: unknown, i: unknown, end: unknown, dict_2: unknown, ev: unknown): unknown {
  const c = ((i < end) ? al_at(s, i) : 0n);
  if ((!((c === 36n) || (c === 39n) || (c === 38n)))) {
    return cons(i, ev);
  } else {
    const j = xaAirM4bTmplTokEnd(s, i, end);
    const colon = stringFind(s, ":", i);
    const idS = (((colon > i) && (colon < j)) ? al_sub(s, al_wrap((i + 1n)), colon) : "");
    const pfx = ((c === 36n) ? "xstr_" : ((c === 39n) ? "xq_" : ((al_wrap((j - colon)) === 3n) ? al_at(dict_2, xaAirM4bTmplIdx(lut, s, al_wrap((colon + 1n)))) : xaAirM4bTmplCorrupt())));
    return xaM4bTmplScanEvents(lut, s, al_wrap((j + 1n)), end, dict_2, mapPut(ev, (pfx + idS), true));
  }
}

/** Skip all consecutive space-delimited tokens starting with byte `ch` (used for `%` bclos and `.` static data). */
// local
function xaM4bTmplSkipKind(s: unknown, i: unknown, end: unknown, ch: unknown): unknown {
  if (((i >= end) || (!(al_at(s, i) === ch)))) {
    return i;
  } else {
    return xaM4bTmplSkipKind(s, al_wrap((xaAirM4bTmplTokEnd(s, i, end) + 1n)), end, ch);
  }
}

/** Scan `!LBLOFF` routine-local label definitions into `ltbl` (`lbl -> st + off`). */
// local
function xaM4bTmplScanDefs(lut: unknown, s: unknown, i: unknown, end: unknown, dict_2: unknown, st: unknown, ltbl: unknown): unknown {
  if (((i >= end) || (!(al_at(s, i) === 33n)))) {
    return cons(i, ltbl);
  } else {
    const j = xaAirM4bTmplTokEnd(s, i, end);
    const lbl = al_at(dict_2, xaAirM4bTmplIdx(lut, s, al_wrap((i + 1n))));
    const off = xaAirM4bTmplNum(s, al_wrap((i + 3n)), j);
    return xaM4bTmplScanDefs(lut, s, al_wrap((j + 1n)), end, dict_2, st, mapPut(ltbl, lbl, al_wrap((st + off))));
  }
}

/**
 * Re-encode a template record's `CODE` tokens at `st`, resolving local and global `@LBL` rel32s against `ltbl`/`tbl`,
 * recording open 4-byte offsets (zeroed in the hash) for event-allocated data labels, and collecting global label refs.
 */
// local
function xaM4bTmplReencCode(lut: unknown, s: unknown, i: unknown, end: unknown, sub: unknown, st: unknown, pos: unknown, ltbl: unknown, ev: unknown, tbl: unknown, refM: unknown, acc: unknown, opens: unknown): unknown {
  if ((i >= end)) {
    return [pos, acc, opens, refM];
  } else {
    const j = xaAirM4bTmplTokEnd(s, i, end);
    const c = al_at(s, i);
    if ((c === 64n)) {
      if ((!(al_wrap((j - i)) === 3n))) {
        return xaAirM4bTmplCorrupt();
      } else {
        const lbl = al_at(al_at(sub, 1n), xaAirM4bTmplIdx(lut, s, al_wrap((i + 1n))));
        const next = al_wrap((pos + 4n));
        const lva = (ltbl.get(lbl) ?? null);
        if (numberp(lva)) {
          const rel = al_wrap((lva - al_wrap((st + next))));
          return xaM4bTmplReencCode(lut, s, al_wrap((j + 1n)), end, sub, st, next, ltbl, ev, tbl, refM, cons((288230376151711744n | (rel & 4294967295n)), acc), opens);
        } else if ((!ev.has(lbl))) {
          const gva = xaLblGetVal(lbl, tbl);
          if ((!numberp(gva))) {
            throw new Error(("unknown label in rt template re-encode: " + lbl));
          } else {
            const rel = al_wrap((gva - al_wrap((st + next))));
            return xaM4bTmplReencCode(lut, s, al_wrap((j + 1n)), end, sub, st, next, ltbl, ev, tbl, xaSbPut(lbl, true, refM), cons((288230376151711744n | (rel & 4294967295n)), acc), opens);
          }
        } else {
          return xaM4bTmplReencCode(lut, s, al_wrap((j + 1n)), end, sub, st, next, ltbl, ev, tbl, refM, cons(288230376151711744n, acc), cons(pos, opens));
        }
      }
    } else if ((c === 35n)) {
      if ((!(al_wrap((j - i)) === 3n))) {
        return xaAirM4bTmplCorrupt();
      } else {
        const piece = al_at(al_at(sub, 2n), xaAirM4bTmplIdx(lut, s, al_wrap((i + 1n))));
        return xaM4bTmplReencCode(lut, s, al_wrap((j + 1n)), end, sub, st, al_wrap((pos + head(piece))), ltbl, ev, tbl, refM, xaRevPrepend(tail(piece), acc), opens);
      }
    } else {
      return xaM4bTmplReencCode(lut, s, al_wrap((j + 1n)), end, sub, st, al_wrap((pos + xaAirM4bTmplRunLen(i, j))), ltbl, ev, tbl, refM, xaAirM4bTmplRun(lut, s, i, j, acc), opens);
    }
  }
}

/** Re-encode one `rt` item `(nm st)` from the trusted x86-64 template shards, returning `((nm len sha256 open-offs) . ref-m)`. */
// local
function xaM4bReencodeRtOne(index: unknown, o2P: unknown, nm: unknown, st: unknown, tbl: unknown, refM: unknown): unknown {
  const o1 = xaSbGetVal(nm, al_at(index, 3n));
  const o2 = (al_truthy(o2P) ? xaSbGetVal(nm, al_at(index, 5n)) : null);
  const start = ((o2 === null) ? o1 : o2);
  if ((start === null)) {
    throw new Error(("rt item missing from trusted x86-64 template shards: " + nm));
  } else {
    const sub = al_at(al_at(index, 0n), (start & 15n));
    const s = al_at(sub, 0n);
    const dict_2 = al_at(sub, 1n);
    const lut = al_at(index, 4n);
    const off = (start >> 4n);
    const end = stringFind(s, "\n", off);
    const hend = xaAirM4bTmplTokEnd(s, al_wrap((off + 3n)), end);
    const i1 = xaAirM4bTmplSkipDeps(s, al_wrap((hend + 1n)), end);
    const evr = xaM4bTmplScanEvents(lut, s, i1, end, dict_2, new Map());
    const i3 = xaM4bTmplSkipKind(s, head(evr), end, 37n);
    const dfr = xaM4bTmplScanDefs(lut, s, i3, end, dict_2, st, new Map());
    const i5 = xaM4bTmplSkipKind(s, head(dfr), end, 46n);
    const cr = xaM4bTmplReencCode(lut, s, i5, end, sub, st, 0n, tail(dfr), tail(evr), tbl, refM, null, null);
    const bs = xaChunksToBytes(reverse(nth(1n, cr)));
    return cons([nm, nth(0n, cr), xaM4bSha256Hex(bs), reverse(nth(2n, cr))], nth(3n, cr));
  }
}

/** Re-encode every `rt` item `(nm st)` from the trusted template shards, returning `(entries . ref-m)`. */
// local
function xaM4bReencodeRtLoop(rtItems: unknown, index: unknown, o2P: unknown, tbl: unknown, refM: unknown, acc: unknown): unknown {
  if ((rtItems === null)) {
    return cons(reverse(acc), refM);
  } else {
    const it = head(rtItems);
    const pr = xaM4bReencodeRtOne(index, o2P, nth(0n, it), nth(1n, it), tbl, refM);
    return xaM4bReencodeRtLoop(tail(rtItems), index, o2P, tbl, tail(pr), cons(head(pr), acc));
  }
}

/** Build kept runtime routine name set map from `rt-items` (`((nm st) ...)`). */
// local
function xaM4bRtKeptMap(rtItems: unknown, m: unknown): unknown {
  if ((rtItems === null)) {
    return m;
  } else {
    return xaM4bRtKeptMap(tail(rtItems), mapPut(m, nth(0n, head(rtItems)), true));
  }
}

/** Extract `(stub-name stub-va)` pairs for every top-level label in `ir` from `tbl1`. */
// local
function xaM4bCollectStubVas(ir: unknown, tbl1: unknown, seen: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else {
    const ins = head(ir);
    if ((pairp(ins) && (head(ins) === 0n) && stringp(nth(1n, ins)))) {
      const nm = nth(1n, ins);
      if ((seen.has(nm) || al_truthy(stringEqAt(nm, 0n, ".")))) {
        return xaM4bCollectStubVas(tail(ir), tbl1, seen, acc);
      } else {
        const va = xaLblGetVal(nm, tbl1);
        return xaM4bCollectStubVas(tail(ir), tbl1, mapPut(seen, nm, true), (numberp(va) ? cons([nm, va], acc) : acc));
      }
    } else {
      return xaM4bCollectStubVas(tail(ir), tbl1, seen, acc);
    }
  }
}

/** Reconstruct the shaken x86-64 trampoline bitmask directly from `cli-main-p` and defined stub labels in `tbl`. */
// local
function xaM4bPinTrampMask(cliMainP: unknown, tbl: unknown): unknown {
  const m0 = (al_truthy(cliMainP) ? 1n : 0n);
  const m1 = (numberp(xaLblGetVal("rt_gc_entry", tbl)) ? (m0 | 2n) : m0);
  const hasTry = numberp(xaLblGetVal("rt_b_xa_try", tbl));
  const m2 = (al_truthy(hasTry) ? (m1 | 4n) : (numberp(xaLblGetVal("rt_catch_barrier", tbl)) ? (m1 | 1024n) : m1));
  const m3 = (numberp(xaLblGetVal("rt_clone_thread", tbl)) ? (m2 | 8n) : m2);
  const m4 = (numberp(xaLblGetVal("rt_sb_catch", tbl)) ? (m3 | 16n) : m3);
  const m5 = (numberp(xaLblGetVal("rt_tail_guard", tbl)) ? (m4 | 32n) : m4);
  const m6 = (numberp(xaLblGetVal("rt_call_clo_vec", tbl)) ? (m5 | 64n) : m5);
  const m7 = (numberp(xaLblGetVal("m4b_parse_cli_dashdash", tbl)) ? (m6 | 128n) : m6);
  const m8 = (numberp(xaLblGetVal("rt_sb_longjmp", tbl)) ? (m7 | 256n) : m7);
  const m9 = (numberp(xaLblGetVal("rt_crc32c_hw", tbl)) ? (m8 | 512n) : m8);
  const m10 = (numberp(xaLblGetVal("rt_x64_wr_slow", tbl)) ? (m9 | 2048n) : m9);
  const m11 = (numberp(xaLblGetVal("m4b_detect_sse41", tbl)) ? (m10 | 4096n) : m10);
  if (numberp(xaLblGetVal("m4b_detect_avx512vl_dq", tbl))) {
    return (m11 | 8192n);
  } else {
    return m11;
  }
}

/**
 * Regenerate the contiguous trampoline + non-JIT stub prefix from `(xa-elf-code-off)` using the trusted generators
 * and resolve against `tbl`, returning `((tramp-len tramp-sha256 stub-vas) . ref-m)`.
 */
// local
function xaM4bPinStubs(cliMainP: unknown, rtItems: unknown, tbl: unknown, vbase: unknown, refM: unknown): unknown {
  const rtKept = xaM4bRtKeptMap(rtItems, new Map());
  const trampIr = xaAirM4bTrampolineIrMask(xaM4bPinTrampMask(cliMainP, tbl));
  const stubIr = xaAirM4bNonjitStubsIr(rtKept);
  const code0 = xaElfCodeOff();
  const sst0 = [code0, new Map(), null];
  const sst1a = xaStreamAddIr(trampIr, vbase, sst0);
  const sst1 = ((stubIr === null) ? sst1a : xaStreamAddIr(stubIr, vbase, sst1a));
  const tbl1 = xaM4bMergeTbl(nth(1n, sst1), tbl);
  const refM1 = xaAirM4bCollectCodeaccLbls(nth(2n, sst1), refM);
  const chunks = xaStreamResolveLoop(nth(2n, sst1), tbl1, null);
  const bs = xaChunksToBytes(chunks);
  const s0 = xaM4bCollectStubVas(trampIr, tbl1, new Map(), null);
  const s1 = xaM4bCollectStubVas(stubIr, tbl1, new Map(), null);
  return cons([al_wrap((nth(0n, sst1) - code0)), xaM4bSha256Hex(bs), xaAppendFast(s0, s1)], refM1);
}

/** Convert `(lbl . off)` pairs from `xa-rt-bss-split` into `(lbl off)` lists for S-expression serialization. */
// local
function xaM4bBssPairsToLists(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaM4bBssPairsToLists(tail(ps), cons([head(head(ps)), tail(head(ps))], acc));
  }
}

/** Validate that `ps` is a proper list of `(id . str)` pairs with non-negative integer ids and string values. */
// local
function xaM4bInitPairsOkP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((!pairp(ps))) {
    return null;
  } else if ((pairp(head(ps)) &&
    numberp(head(head(ps))) &&
    (head(head(ps)) >= 0n) &&
    stringp(tail(head(ps))))) {
    return xaM4bInitPairsOkP(tail(ps));
  } else {
    return null;
  }
}

/** Validate that `qs` is a proper list of `(qid . qval)` pairs with non-negative integer ids. */
// local
function xaM4bInitQuosOkP(qs: unknown): unknown {
  if ((qs === null)) {
    return true;
  } else if ((!pairp(qs))) {
    return null;
  } else if ((pairp(head(qs)) && numberp(head(head(qs))) && (head(head(qs)) >= 0n))) {
    return xaM4bInitQuosOkP(tail(qs));
  } else {
    return null;
  }
}

/** Build a `str -> id` lookup map from validated `(id . str)` pairs. */
// local
function xaM4bInitPairsToMap(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaM4bInitPairsToMap(tail(ps), mapPut(m, tail(head(ps)), head(head(ps))));
  }
}

/** True when `ufns` contains a verified user function with label `flbl`. */
// local
function xaM4bUfnHasP(ufns: unknown, flbl: unknown): unknown {
  if ((ufns === null)) {
    return null;
  } else if (al_equal(nth(0n, head(ufns)), flbl)) {
    return true;
  } else {
    return xaM4bUfnHasP(tail(ufns), flbl);
  }
}

/**
 * Regenerate `xa_init_program` bytes from validated `init-args` using the trusted init generator and resolve against `tbl`.
 * Returns `((init-va init-len init-sha256) . ref-m)`.
 */
// local
function xaM4bPinInit(initArgs: unknown, ufns: unknown, o2P: unknown, tbl: unknown, vbase: unknown, refM: unknown): unknown {
  if ((!(pairp(initArgs) && (xaListLen(initArgs) === 7n)))) {
    throw new Error("malformed init-args for xa_init_program regeneration");
  } else {
    const xcmid = nth(0n, initArgs);
    const topFn = nth(1n, initArgs);
    const hasTop = nth(2n, initArgs);
    const symord = nth(3n, initArgs);
    const bigord = nth(4n, initArgs);
    const strord = nth(5n, initArgs);
    const quos = nth(6n, initArgs);
    const initVa = xaLblGetVal("xa_init_program", tbl);
    if ((!numberp(initVa))) {
      throw new Error("missing xa_init_program label in grounding table");
    } else if ((!(numberp(xcmid) &&
      (xcmid >= 0n) &&
      stringp(topFn) &&
      ((hasTop === null) || al_eq(hasTop, true))))) {
      throw new Error("invalid init-args header fields");
    } else if ((al_truthy(hasTop) && (!(al_truthy(xaM4bUfnHasP(ufns, ("xfn_" + topFn))))))) {
      throw new Error(("init-args top-fn is not a verified user function: " + topFn));
    } else if ((!(al_truthy(xaM4bInitPairsOkP(symord)) &&
      al_truthy(xaM4bInitPairsOkP(bigord)) &&
      al_truthy(xaM4bInitPairsOkP(strord)) &&
      al_truthy(xaM4bInitQuosOkP(quos))))) {
      throw new Error("malformed init-args literal/quote tables");
    } else {
      const cmodInit = makeXaCmod(
        null,
        null,
        xcmid,
        new Map(),
        null,
        new Map(),
        null,
        (al_truthy(hasTop) ? [true] : null),
        new Map(),
        xaM4bInitPairsToMap(symord, new Map()),
        reverse(symord),
        xaM4bInitPairsToMap(strord, new Map()),
        reverse(strord),
        xaM4bInitPairsToMap(bigord, new Map()),
        reverse(bigord),
        reverse(quos),
        null,
        new Map(),
        new Map(),
        null,
        new Map(),
        null,
        "",
        null,
        o2P,
        null,
        null
      );
      const pos0 = al_wrap((initVa - vbase));
      const res = xaAirM4bCompileInitProgram(cmodInit, topFn, [pos0, new Map(), null]);
      const sst1 = tail(res);
      const tbl1 = xaM4bMergeTbl(nth(1n, sst1), tbl);
      const refM1 = xaAirM4bCollectCodeaccLbls(nth(2n, sst1), refM);
      const chunks = xaStreamResolveLoop(nth(2n, sst1), tbl1, null);
      const bs = xaChunksToBytes(chunks);
      return cons([initVa, al_wrap((nth(0n, sst1) - pos0)), xaM4bSha256Hex(bs)], refM1);
    }
  }
}

/**
 * Trusted verifier grounding entrypoint: independently rebuilds runtime `data-objs`, file-backed runtime data bytes,
 * relocated BSS, trampoline/stub prefix, `xa_init_program`, template-backed `rt` items, roots/fpre, and user `MACH-INSTS`.
 */
export function xaM4bVerifyGrounding(req: unknown): unknown {
  const bcloRefs = nth(0n, req);
  const jitSyms = nth(1n, req);
  const datavaddr = nth(2n, req);
  const vbase = nth(3n, req);
  const lblPairs = nth(4n, req);
  const ufns = nth(5n, req);
  const rtItems = nth(6n, req);
  const opts = nth(7n, req);
  const initArgs = nth(8n, req);
  const o2P = nth(0n, opts);
  const cliMainP = nth(1n, opts);
  const coreRoots = xaAirRtCompactCoreRoots();
  const errRoots = xaAirM4bTmplErrRoots(coreRoots, null);
  const fpreNames = mapKeys(xaBeX64FpxUserTable());
  const tbl = xaM4bLblPairsToTbl(lblPairs, new Map());
  const stubPr = xaM4bPinStubs(cliMainP, rtItems, tbl, vbase, new Map());
  const stubPin = head(stubPr);
  const index = xaCompTmplIndex(xaAirM4bTmplTexts());
  const rtPr = xaM4bReencodeRtLoop(rtItems, index, o2P, tbl, tail(stubPr), null);
  const rtReenc = head(rtPr);
  const uPr = xaM4bReencodeUserLoop(ufns, vbase, tbl, tail(rtPr), null);
  const reenc = head(uPr);
  const initPr = xaM4bPinInit(initArgs, ufns, o2P, tbl, vbase, tail(uPr));
  const initPin = head(initPr);
  const liveLbls = tail(initPr);
  const rtdata = xaAirM4bRtDataShaken(bcloRefs, jitSyms, liveLbls);
  const rtSplit = xaRtBssSplit(rtdata, 0n, 49n);
  const prd = xaPass1Data(head(rtSplit), 0n, datavaddr, new Map());
  const rtdsz = head(tail(prd));
  const rtFbObjs = reverse(xaM4bDataObjsWalk(head(prd), 0n, datavaddr, null, 0n, null));
  const rtBssSize = head(tail(rtSplit));
  const rtBssLbls = xaM4bBssPairsToLists(tail(tail(rtSplit)), null);
  const rtFbBytes = xaChunksToBytes(reverse(xaPass2RawLoop(head(rtSplit), 0n, datavaddr, tbl, null)));
  const rtFbSha = xaM4bSha256Hex(rtFbBytes);
  return [
    rtFbObjs,
    rtdsz,
    rtBssSize,
    rtBssLbls,
    coreRoots,
    errRoots,
    fpreNames,
    reenc,
    rtFbSha,
    stubPin,
    rtReenc,
    initPin
  ];
}

