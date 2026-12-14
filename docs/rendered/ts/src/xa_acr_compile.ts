// [Alien pure view (ts) | 81 fns, 0 structs | 14 effectful]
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

/** Verify lowered SSA argument types match the exact expected native ABI parameter types. */
// local
function xaAcrCAsmArgsMatch(args: unknown, types: unknown, table: unknown): unknown {
  if ((args === null)) {
    return al_bool((types === null));
  } else if ((types === null)) {
    return null;
  } else if (al_equal(xaAirVOpType(head(args), table), head(types))) {
    return xaAcrCAsmArgsMatch(tail(args), tail(types), table);
  } else {
    return null;
  }
}

/** Check a lowered call or tailcall against the indexed handwritten ASM root signature map. */
// local
function xaAcrCAsmSigOk(args: unknown, rets: unknown, table: unknown, rootsM: unknown): unknown {
  const root = xaSbGetVal(xaAirVCalleeName(args), rootsM);
  return (
    (root === null)
      ? true
      : (al_equal(nth(2n, root), rets) ? xaAcrCAsmArgsMatch(tail(args), nth(1n, root), table) : null)
  );
}

/** Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch. */
// local
function xaAcrCCheckAsmInsts(is: unknown, i: unknown, n: unknown, table: unknown, rootsM: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = xaAirVInstAt(is, i);
    const op = xaAirInstOp(ins);
    if ((al_truthy(xaAirVAnyCallOpP(op)) &&
      (!(al_truthy(xaAcrCAsmSigOk(xaAirInstArgs(ins), xaAcrParamTypes(xaAirInstDsts(ins), null), table, rootsM)))))) {
      throw new Error(("acr-compile: ASM call signature mismatch: " + xaAirVCalleeName(xaAirInstArgs(ins))));
    } else {
      return xaAcrCCheckAsmInsts(is, al_wrap((i + 1n)), n, table, rootsM);
    }
  }
}

/** Walk all blocks and tailcall terminators of one AIR-L function to verify ASM root signatures. */
// local
function xaAcrCCheckAsmBlocks(bs: unknown, i: unknown, n: unknown, table: unknown, rets: unknown, rootsM: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const b = xaAirVBlkAt(bs, i);
    const is = xaAirBlkInsts(b);
    const term = xaAirBlkTerm(b);
    const op = xaAirTermOp(term);
    xaAcrCCheckAsmInsts(is, 0n, xaAirVNinsts(is), table, rootsM);
    if (((al_equal(op, "tailcall.rt") || al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) &&
      (!(al_truthy(xaAcrCAsmSigOk(xaAirTermArgs(term), rets, table, rootsM)))))) {
      throw new Error(("acr-compile: ASM tailcall signature mismatch: " + xaAirVCalleeName(xaAirTermArgs(term))));
    } else {
      return xaAcrCCheckAsmBlocks(bs, al_wrap((i + 1n)), n, table, rets, rootsM);
    }
  }
}

/** Walk every lowered optional runtime routine against the indexed handwritten ASM root map. */
// local
function xaAcrCCheckAsmCallsM(fs: unknown, rootsM: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else {
    const f = head(fs);
    const bs = xaAirFnBlocks(f);
    xaAcrCCheckAsmBlocks(bs, 0n, xaAirVNblks(bs), xaAirFnValtbl(f), xaAirFnRets(f), rootsM);
    return xaAcrCCheckAsmCallsM(tail(fs), rootsM);
  }
}

/** Check every lowered optional runtime routine against declared handwritten ASM root signatures. */
// local
function xaAcrCCheckAsmCalls(fs: unknown, roots: unknown): unknown {
  return xaAcrCCheckAsmCallsM(fs, xaAcrIndexAsmRoots(roots, new Map()));
}

/** Optimize one compiled x86-64 user function IR list, matching stock non-sandbox -O2 peephole quality. */
// local
function xaAcrCPeephole(irList: unknown, cmod: unknown, o2P: unknown): unknown {
  if ((al_truthy(o2P) || (xaCmodSandboxP(cmod) === null))) {
    return xaPeepholeO2(irList);
  } else {
    return xaPeepholeForMod(irList, cmod);
  }
}

/** Verify post-RA CFG directly on the numeric peephole output with exact TC-addressing mode r15-p. */
// local
function xaAcrCVerifyUserIr(fname: unknown, irList: unknown, jtblMap: unknown, preemptP: unknown, r15P: unknown): unknown {
  if ((preemptP === null)) {
    return true;
  } else {
    const vr = xaAcrVerifyPostRaCfgNorm(fname, irList, jtblMap, r15P);
    if ((pairp(vr) && al_truthy(head(vr)))) {
      return true;
    } else {
      throw new Error(("acr-compile: post-RA CFG verification failed in " + fname));
    }
  }
}

/**
 * Conservative upper bound on the stack bytes one compiled x86-64 function claims below its entry rsp: the return
 * address plus every push / push-i, `sub rsp, +k`, `add rsp, -k`, `lea rsp, [rsp - k]`, and 16 bytes for `and rsp`.
 * Sizes the green-stack guard margin so no guarded entry can step a frame over the guard page (rt_acr_ensure_sched).
 */
// local
function xaAcrCFrameBytes(irList: unknown, acc: unknown): unknown {
  if ((irList === null)) {
    return acc;
  } else {
    const ins = head(irList);
    const op = (pairp(ins) ? head(ins) : -1n);
    const add = (() => {
      switch (op) {
        case 18n:
        case 20n:
        {
          return 8n;
        }
        case 12n:
        {
          const k = nth(2n, ins);
          if ((al_equal(nth(1n, ins), 4n) && numberp(k) && (k > 0n))) {
            return k;
          } else {
            return 0n;
          }
        }
        case 11n:
        {
          const k = nth(2n, ins);
          if ((al_equal(nth(1n, ins), 4n) && numberp(k) && (k < 0n))) {
            return (0n - k);
          } else {
            return 0n;
          }
        }
        case 14n:
        {
          const k = nth(3n, ins);
          if ((al_equal(nth(1n, ins), 4n) && al_equal(nth(2n, ins), 4n) && numberp(k) && (k < 0n))) {
            return (0n - k);
          } else {
            return 0n;
          }
        }
        case 31n:
        {
          if (al_equal(nth(1n, ins), 4n)) {
            return 16n;
          } else {
            return 0n;
          }
        }
        default:
        {
          return 0n;
        }
      }
    })();
    return xaAcrCFrameBytes(tail(irList), (acc + add));
  }
}

/** Larger of the running maximum frame claim `mf` and the claim of one compiled function IR list. */
// local
function xaAcrCMaxFrame(mf: unknown, irList: unknown): unknown {
  const fb = xaAcrCFrameBytes(irList, 8n);
  if ((fb > mf)) {
    return fb;
  } else {
    return mf;
  }
}

/** Compile and check one function with a pre-allocated RA target before handing IR to either assembler path. */
// local
function xaAcrCCompileOne(afn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, o2P: unknown, preemptP: unknown, target: unknown): unknown {
  const oldData = xaCmodXcmdata(cmod);
  const res = xaBeX64CompileFnWithTgt(
    afn,
    fnLblMap,
    dataMap,
    cmod,
    null,
    al_bool((!(xaCmodSandboxP(cmod) === null))),
    target
  );
  if (al_truthy(xaAirErrP(res))) {
    throw new Error(tail(res));
  } else {
    const payload = tail(res);
    const newCmod = nth(1n, payload);
    const opt0 = xaAcrCPeephole(head(payload), newCmod, o2P);
    const opt = (al_truthy(preemptP) ? xaAcrInlinePollX64(opt0, xaAirFnName(afn), null) : opt0);
    const jtblMap = (
      al_truthy(preemptP)
        ? xaAcrExtractJtbls(xaCmodXcmdata(newCmod), oldData, null, new Map())
        : null
    );
    xaAcrCVerifyUserIr(xaAirFnName(afn), ((xaCmodXcmdbg(newCmod) === null) ? opt : xaAcrCDropDbgLbls(opt, null)), jtblMap, preemptP, null);
    return cons(opt, xaParResetCode(newCmod));
  }
}

/**
 * `-g` IR without its zero-size `xdbg_*` statement labels, which encode no bytes and no instruction targets, so the
 * post-RA CFG verifier checks exactly the machine code of the ordinary build instead of treating each one as an entry.
 */
// local
function xaAcrCDropDbgLbls(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    return xaAcrCDropDbgLbls(tail(xs), (
      (pairp(ins) &&
        al_equal(head(ins), 0n) &&
        stringp(nth(1n, ins)) &&
        (stringFind(nth(1n, ins), "xdbg_", 0n) === 0n))
        ? acc
        : cons(ins, acc)
    ));
  }
}

/** Stream checked non-top user definitions sequentially, retaining their maximum frame claim. */
// local
function xaAcrCCompileUserFnsSeq(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, o2P: unknown, preemptP: unknown, target: unknown, sst: unknown, mf: unknown): unknown {
  if ((funcs === null)) {
    return [cmod, sst, mf];
  } else {
    const r = xaAcrCCompileOne(head(funcs), fnLblMap, dataMap, cmod, o2P, preemptP, target);
    const ir = head(r);
    return xaAcrCCompileUserFnsSeq(tail(funcs), fnLblMap, dataMap, tail(r), o2P, preemptP, target, xaStreamAddFnIr(ir, 4194304n, sst), xaAcrCMaxFrame(mf, ir));
  }
}

/** Compile, verify post-RA CFG, and stream one parallel worker's chunk of ACR user functions. */
// local
function xaAcrCParCompileUserLoop(funcs: unknown, fnLblMap: unknown, dataMap: unknown, mod: unknown, o2P: unknown, preemptP: unknown, target: unknown, sst: unknown, sdefs: unknown, mf: unknown): unknown {
  if ((funcs === null)) {
    return [mod, sst, sdefs, mf];
  } else {
    const r = xaAcrCCompileOne(head(funcs), fnLblMap, dataMap, mod, o2P, preemptP, target);
    const opt = head(r);
    const nmod = tail(r);
    const streamed = xaParStreamFn(opt, sst, sdefs);
    return xaAcrCParCompileUserLoop(tail(funcs), fnLblMap, dataMap, nmod, o2P, preemptP, target, head(streamed), tail(streamed), xaAcrCMaxFrame(mf, opt));
  }
}

/** Push bytes s[0..i] in reverse order onto acc so reversing acc places the last byte first in reverse cacc order. */
// local
function xaAcrCPushStrPkRev(s: unknown, i: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    return xaAcrCPushStrPkRev(s, al_wrap((i - 1n)), cons(xaPk1(al_at(s, i)), acc));
  }
}

/**
 * Expand raw string chunks (opcode 48 ascii) in reverse code accumulator cacc into packed xa-pk1 fixnums
 * for xa-par-pack-cacc without modifying stock xa_comp_mod.
 */
// local
function xaAcrCNormCaccStrs(cacc: unknown, acc: unknown): unknown {
  if ((cacc === null)) {
    return reverse(acc);
  } else {
    const el = head(cacc);
    if (stringp(el)) {
      return xaAcrCNormCaccStrs(tail(cacc), xaAcrCPushStrPkRev(el, al_wrap((al_len(el) - 1n)), acc));
    } else {
      return xaAcrCNormCaccStrs(tail(cacc), cons(el, acc));
    }
  }
}

/** Parallel x86-64 ACR user codegen worker returning a 16-byte-aligned packed chunk plus its max frame claim. */
export function xaAcrCParCompileUserChunk(task: unknown): unknown {
  const baseId = nth(0n, task);
  const chunkFuncs = nth(1n, task);
  const mod1b = nth(2n, task);
  const fnLblMap = nth(3n, task);
  const dataMap = nth(4n, task);
  const o2P = nth(5n, task);
  const preemptP = nth(6n, task);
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
  const res = xaAcrCParCompileUserLoop(chunkFuncs, fnLblMap, dataMap, m0, o2P, preemptP, target, xaStreamNew(0n, null), null, 0n);
  const mfMod = nth(0n, res);
  const csst = nth(1n, res);
  const sdefs = nth(2n, res);
  const chunkMf = nth(3n, res);
  const cpos0 = head(csst);
  const cpad = xaAlign32Pad(cpos0);
  const cpos = al_wrap((cpos0 + cpad));
  const cacc = xaAcrCNormCaccStrs(xaPushNops(cpad, nth(2n, csst)), null);
  const packed = xaParPackCacc(cacc, 0n, null, null);
  return [
    cpos,
    nth(0n, packed),
    nth(1n, packed),
    nth(2n, packed),
    sdefs,
    xaCmodXcmcold(mfMod),
    xaCmodXcmsymord(mfMod),
    xaCmodXcmstrord(mfMod),
    xaCmodXcmbigord(mfMod),
    xaCmodXcmquos(mfMod),
    xaCmodXcmdata(mfMod),
    chunkMf
  ];
}

/** Fold the maximum frame byte claim across all parallel x86-64 worker chunk results. */
// local
function xaAcrCFoldChunkMf(resVec: unknown, i: unknown, n: unknown, mf: unknown): unknown {
  if ((i >= n)) {
    return mf;
  } else {
    const cmf = nth(11n, al_at(resVec, i));
    return xaAcrCFoldChunkMf(resVec, al_wrap((i + 1n)), n, ((cmf > mf) ? cmf : mf));
  }
}

/** Compile and post-RA verify non-top user functions using parallel pmap-vec workers when >= 16 functions exist. */
// local
function xaAcrCCompileUserFns(funcs: unknown, modData: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, o2P: unknown, preemptP: unknown, sst: unknown, mf: unknown): unknown {
  const nFns = xaListLen(funcs);
  if (((nFns >= 16n) && (xaCmodSandboxP(cmod) === null))) {
    const cmodp = xaAirPreinternDataLoop(modData, cmod);
    const cmodw = xaAirStripCmodWorker(cmodp, xaCmodXcmprof(cmodp));
    const nworkers = ((nFns >= 32n) ? 8n : 4n);
    const id0 = xaCmodXcmid(cmodp);
    const tasks = xaAirSplitChunksRr(funcs, nworkers, id0, 10000000n, cmodw, fnLblMap, dataMap, o2P, preemptP);
    const resVec = pmapVec(xaAcrCParCompileUserChunk, tasks);
    const mf1 = xaAcrCFoldChunkMf(resVec, 0n, al_len(resVec), mf);
    const pos0 = head(sst);
    const pad0 = xaAlign32Pad(pos0);
    const pos0a = al_wrap((pos0 + pad0));
    const acc0a = xaPushNops(pad0, nth(2n, sst));
    const merged = xaParMergeChunksOpts(
      resVec,
      0n,
      cmodp,
      4194304n,
      pos0a,
      nth(1n, sst),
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
    return [head(merged), tail(merged), mf1];
  } else {
    return xaAcrCCompileUserFnsSeq(funcs, fnLblMap, dataMap, cmod, o2P, preemptP, xaAirRaTargetX64(), sst, mf);
  }
}

/** Compile shaken optional ACR runtime routines in parallel via pmap-vec when >= 16 routines survive. */
// local
function xaAcrCCompileOptFns(optFns: unknown, optData: unknown, mergedLbls: unknown, optDm: unknown, cmod0d: unknown, sst2: unknown): unknown {
  const nOpt = xaListLen(optFns);
  if (((nOpt >= 16n) && (xaCmodSandboxP(cmod0d) === null))) {
    const cmodp = xaAirPreinternDataLoop(optData, cmod0d);
    const cmodw = xaAirStripCmodWorker(cmodp, xaCmodXcmprof(cmodp));
    const nworkers = ((nOpt >= 32n) ? 8n : 4n);
    const id0 = xaCmodXcmid(cmodp);
    const tasks = xaAirSplitChunksRr(optFns, nworkers, id0, 10000000n, cmodw, mergedLbls, optDm, null, null);
    const resVec = pmapVec(xaAirParCompileChunk, tasks);
    const pos0 = head(sst2);
    const pad0 = xaAlign32Pad(pos0);
    const pos0a = al_wrap((pos0 + pad0));
    const acc0a = xaPushNops(pad0, nth(2n, sst2));
    return xaParMergeChunksOpts(
      resVec,
      0n,
      cmodp,
      4194304n,
      pos0a,
      nth(1n, sst2),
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
    return xaAirCompileFnsLoop(optFns, mergedLbls, optDm, cmod0d, null, sst2);
  }
}

/** Collect sequential top-init IR while retaining its contribution to the frame guard. */
// local
function xaAcrCCompileTopFns(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, o2P: unknown, preemptP: unknown, target: unknown, acc: unknown, mf: unknown): unknown {
  if ((funcs === null)) {
    return [cmod, reverse(acc), mf];
  } else {
    const r = xaAcrCCompileOne(head(funcs), fnLblMap, dataMap, cmod, o2P, preemptP, target);
    const ir = head(r);
    return xaAcrCCompileTopFns(tail(funcs), fnLblMap, dataMap, tail(r), o2P, preemptP, target, cons(ir, acc), xaAcrCMaxFrame(mf, ir));
  }
}

/**
 * Rewrite the normalized ACR .data so the quad after (label "acr_max_frame") holds `mf`; fails closed when the
 * label or its quad is missing (the runtime would otherwise size the guard margin for a zero-byte frame).
 */
// local
function xaAcrCPatchMaxFrame(xs: unknown, mf: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    throw new Error("acr-compile: acr_max_frame missing from the ACR runtime .data");
  } else if ((pairp(head(xs)) &&
    al_equal(head(head(xs)), 0n) &&
    al_equal(nth(1n, head(xs)), "acr_max_frame"))) {
    if ((pairp(tail(xs)) && pairp(head(tail(xs))) && al_equal(head(head(tail(xs))), 46n))) {
      return xaAppendFast(reverse(acc), cons(head(xs), cons([46n, mf], tail(tail(xs)))));
    } else {
      throw new Error("acr-compile: acr_max_frame is not followed by a quad");
    }
  } else {
    return xaAcrCPatchMaxFrame(tail(xs), mf, cons(head(xs), acc));
  }
}

/**
 * Return the 13-byte x86-64 prefetch sequence warming incoming stack frame and TC lines behind wrgsbase:
 * prefetcht0 (%rsi) [0F 18 0E], prefetcht0 (%rdx) [0F 18 0A], prefetcht0 0x1e000(%rdx) [0F 18 8A 00 E0 01 00].
 */
// local
function xaAcrCSwitchPrefetchBytes(): unknown {
  return bytesConcat(
    [
      bytesByte(15n),
      bytesByte(24n),
      bytesByte(14n),
      bytesByte(15n),
      bytesByte(24n),
      bytesByte(10n),
      bytesByte(15n),
      bytesByte(24n),
      bytesByte(138n),
      bytesU32(122880n)
    ]
  );
}

/**
 * Inject prefetcht0 hints right before the first (push 5) inside rt_acr_ctx_switch (post-validation, pre-wrgsbase).
 * Matches both numeric (xa-op-id) and string opcodes; fails closed if rt_acr_ctx_switch or its prologue push is missing.
 */
// local
function xaAcrCPatchSwitchLoop(xs: unknown, inSw: unknown, done: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    if (al_truthy(done)) {
      return reverse(acc);
    } else {
      throw new Error("acr-compile: rt_acr_ctx_switch prologue missing for prefetch injection");
    }
  } else if (((!al_truthy(done)) &&
    (al_equal(head(xs), [xaOpId("label"), "rt_acr_ctx_switch"]) ||
      al_equal(head(xs), ["label", "rt_acr_ctx_switch"])))) {
    return xaAcrCPatchSwitchLoop(tail(xs), true, null, cons(head(xs), acc));
  } else if ((al_truthy(inSw) &&
    (!al_truthy(done)) &&
    (al_equal(head(xs), [xaOpId("push"), 5n]) || al_equal(head(xs), ["push", 5n])))) {
    return xaAcrCPatchSwitchLoop(tail(xs), null, true, cons(head(xs), cons([xaOpId("ascii"), xaAcrCSwitchPrefetchBytes()], acc)));
  } else {
    return xaAcrCPatchSwitchLoop(tail(xs), inSw, done, cons(head(xs), acc));
  }
}

/** Apply the x86-64 rt_acr_ctx_switch prefetch transform to an ACR handwritten ASM IR list. */
// local
function xaAcrCPatchSwitchIr(asmIr: unknown): unknown {
  return xaAcrCPatchSwitchLoop(asmIr, null, null, null);
}

/**
 * Build an Alien-S statement storing worker w's approximate stealable Split Chase-Lev deque length into out-sym
 * (max(0, load-acq(stc+128000 [CL_SPLIT]) - load-acq(stc+127936 [CL_TOP])); 0 when stc is null).
 */
export function xaAcrClLenSetForm(wSym: unknown, outSym: unknown): unknown {
  return [sym("let"), [[sym("cl_ls"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), wSym], 48n]]], [sym("if"), [sym("=="), sym("cl_ls"), 0n], [sym("set!"), outSym, 0n], [sym("let"), [[sym("cl_ld"), sym("i64"), [sym("-"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ls"), 128000n]], 0n], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ls"), 127936n]], 0n]]]], [sym("set!"), outSym, [sym("if"), [sym(">"), sym("cl_ld"), 0n], sym("cl_ld"), 0n]]]]];
}

/**
 * Build an Alien-S statement storing worker w's exact owner-side Split Chase-Lev depth (bottom - top) into out-sym.
 * Owner-only: reads CL_BOT (+128064) and refreshes CL_CTOP (+128072) only when non-empty.
 */
export function xaAcrClOwnerDepthForm(wSym: unknown, outSym: unknown): unknown {
  return [sym("let*"), [[sym("cl_ds"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), wSym], 48n]], [sym("cl_db"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ds"), 128064n]], 0n]], [sym("cl_dc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ds"), 128072n]], 0n]]], [sym("if"), [sym("<="), sym("cl_db"), sym("cl_dc")], [sym("set!"), outSym, 0n], [sym("let"), [[sym("cl_dt"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ds"), 127936n]], 0n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ds"), 128072n]], 0n, sym("cl_dt")], [sym("set!"), outSym, [sym("if"), [sym(">"), sym("cl_db"), sym("cl_dt")], [sym("-"), sym("cl_db"), sym("cl_dt")], 0n]]]]];
}

/**
 * Build an Alien-S form setting empty-sym to 1 iff owner worker w's Split Chase-Lev deque is empty.
 * Uses owner-private CL_BOT (+128064) and CL_CTOP (+128072) for a zero-atomic fast check.
 */
export function xaAcrClOwnerEmptyForm(wSym: unknown, emptySym: unknown): unknown {
  return [sym("let*"), [[sym("cl_es"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), wSym], 48n]], [sym("cl_eb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_es"), 128064n]], 0n]], [sym("cl_ec"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_es"), 128072n]], 0n]]], [sym("if"), [sym("<="), sym("cl_eb"), sym("cl_ec")], [sym("set!"), emptySym, 1n], [sym("if"), [sym(">"), sym("cl_eb"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_es"), 128000n]], 0n]], [sym("set!"), emptySym, 0n], [sym("let"), [[sym("cl_et"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_es"), 127936n]], 0n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_es"), 128072n]], 0n, sym("cl_et")], [sym("set!"), emptySym, [sym("if"), [sym("<="), sym("cl_eb"), sym("cl_et")], 1n, 0n]]]]]];
}

/**
 * Build an Alien-S owner push into worker w's 256-slot Split Chase-Lev deque (sched TC +127936 CL_TOP, +128000
 * CL_SPLIT, +128064 CL_BOT, +128072 CL_CTOP, +128128 CL_BUF[256]). When pub-all-p is set or any peer worker is
 * idle (acr_idle_sleepers/acr_idle_nappers != 0), publishes CL_SPLIT = CL_BOT immediately via store-rel; otherwise
 * keeps up to 8 items private for zero-fence pops. Spills to locked FIFO rt_acr_runq_push_locked when full (256).
 */
export function xaAcrClPushExForm(wSym: unknown, actSym: unknown, heldLockP: unknown, pubAllP: unknown): unknown {
  return [sym("let*"), [[sym("cl_ps"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), wSym], 48n]], [sym("cl_pb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128064n]], 0n]], [sym("cl_pt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128072n]], 0n]]], [sym("if"), [sym(">="), [sym("-"), sym("cl_pb"), sym("cl_pt")], 256n], [sym("progn"), [sym("set!"), sym("cl_pt"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 127936n]], 0n]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128072n]], 0n, sym("cl_pt")]]], [sym("if"), [sym("<"), [sym("-"), sym("cl_pb"), sym("cl_pt")], 256n], [sym("let"), [[sym("cl_nb"), sym("i64"), [sym("+"), sym("cl_pb"), 1n]], [sym("cl_sp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128000n]], 0n]]], [sym("storex"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128128n]], [sym("and"), sym("cl_pb"), 255n], 8n, 0n, actSym], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128064n]], 0n, sym("cl_nb")], (
    al_truthy(pubAllP)
      ? [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128000n]], 0n, sym("cl_nb")]
      : [sym("if"), [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n], 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0n], 0n]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128000n]], 0n, sym("cl_nb")], [sym("if"), [sym(">="), [sym("-"), sym("cl_nb"), sym("cl_sp")], 16n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128000n]], 0n, [sym("-"), sym("cl_nb"), 8n]]]]
  )], (
    al_truthy(heldLockP)
      ? [sym("call-void"), "rt_acr_runq_push_locked", wSym, actSym]
      : [sym("progn"), [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), wSym], 0n, 1n], 0n], [sym("call-void"), "rt_spin_lock", wSym]], [sym("call-void"), "rt_acr_runq_push_locked", wSym, actSym], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), wSym], 0n, 0n]]
  )]];
}

/** Build an Alien-S owner push into worker w's Split Chase-Lev deque (publishes immediately when any peer is idle). */
export function xaAcrClPushForm(wSym: unknown, actSym: unknown, heldLockP: unknown): unknown {
  return xaAcrClPushExForm(wSym, actSym, heldLockP, null);
}

/** Build an Alien-S owner push that unconditionally publishes CL_SPLIT = CL_BOT (delivery wakes & stolen remainders). */
export function xaAcrClPushPubForm(wSym: unknown, actSym: unknown, heldLockP: unknown): unknown {
  return xaAcrClPushExForm(wSym, actSym, heldLockP, true);
}

/**
 * Build an Alien-S Split Chase-Lev owner LIFO pop into out-sym (0 if empty).
 * Private fast path (CL_BOT > CL_SPLIT): zero fence, zero lock, zero CAS (~2 ns), publishing any remaining private
 * items immediately if an idle peer appeared. Split boundary (CL_BOT == CL_SPLIT): reclaims at most 1 item while
 * any peer is idle (leaving the rest public for thieves), or up to 8 items when all workers are busy.
 */
export function xaAcrClPopBottomForm(wSym: unknown, outSym: unknown): unknown {
  return [sym("let*"), [[sym("cl_bs"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), wSym], 48n]], [sym("cl_b0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128064n]], 0n]], [sym("cl_s0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128000n]], 0n]]], [sym("if"), [sym(">"), sym("cl_b0"), sym("cl_s0")], [sym("let"), [[sym("cl_b"), sym("i64"), [sym("-"), sym("cl_b0"), 1n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128064n]], 0n, sym("cl_b")], [sym("set!"), outSym, [sym("loadx"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128128n]], [sym("and"), sym("cl_b"), 255n], 8n, 0n]], [sym("if"), [sym("and"), [sym(">"), sym("cl_b"), sym("cl_s0")], [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n], 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0n], 0n]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128000n]], 0n, sym("cl_b")]]], [sym("if"), [sym(">"), sym("cl_s0"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128072n]], 0n]], [sym("let*"), [[sym("cl_av"), sym("i64"), [sym("-"), sym("cl_s0"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128072n]], 0n]]], [sym("cl_idle"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n], 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0n], 0n]], 1n, 0n]], [sym("cl_tk0"), sym("i64"), [sym("shr"), [sym("+"), sym("cl_av"), 1n], 1n]], [sym("cl_tk"), sym("i64"), [sym("if"), [sym("!="), sym("cl_idle"), 0n], 1n, [sym("if"), [sym("<"), sym("cl_tk0"), 1n], 1n, [sym("if"), [sym(">"), sym("cl_tk0"), 8n], 8n, sym("cl_tk0")]]]], [sym("cl_ns"), sym("i64"), [sym("-"), sym("cl_s0"), sym("cl_tk")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128000n]], 0n, sym("cl_ns")], [sym("fence")], [sym("let"), [[sym("cl_t"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 127936n]], 0n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128072n]], 0n, sym("cl_t")], [sym("if"), [sym("<"), sym("cl_t"), sym("cl_ns")], [sym("let"), [[sym("cl_p"), sym("i64"), [sym("-"), sym("cl_s0"), 1n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128064n]], 0n, sym("cl_p")], [sym("set!"), outSym, [sym("loadx"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128128n]], [sym("and"), sym("cl_p"), 255n], 8n, 0n]]], [sym("if"), [sym("<"), sym("cl_t"), [sym("-"), sym("cl_s0"), 1n]], [sym("let"), [[sym("cl_p"), sym("i64"), [sym("-"), sym("cl_s0"), 1n]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128000n]], 0n, [sym("+"), sym("cl_t"), 1n]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128064n]], 0n, sym("cl_p")], [sym("set!"), outSym, [sym("loadx"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128128n]], [sym("and"), sym("cl_p"), 255n], 8n, 0n]]], [sym("if"), [sym("=="), sym("cl_t"), [sym("-"), sym("cl_s0"), 1n]], [sym("let"), [[sym("cl_a"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128128n]], [sym("and"), sym("cl_t"), 255n], 8n, 0n]]], [sym("let-mv"), [[sym("_cl_o"), sym("i64")], [sym("cl_ok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 127936n]], 0n, sym("cl_t"), [sym("+"), sym("cl_t"), 1n]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128000n]], 0n, [sym("+"), sym("cl_t"), 1n]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128064n]], 0n, [sym("+"), sym("cl_t"), 1n]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128072n]], 0n, [sym("+"), sym("cl_t"), 1n]], [sym("if"), sym("cl_ok"), [sym("progn"), [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), wSym], 152n], 0n], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 130304n]], 0n], 0n]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), wSym], 160n, 1n]], [sym("set!"), outSym, sym("cl_a")]]]]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128000n]], 0n, sym("cl_t")], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128064n]], 0n, sym("cl_t")]]]]]]]]]];
}

/**
 * Build an Alien-S Split Chase-Lev owner FIFO pop from CL_TOP into out-sym (0 if empty).
 * Publishes any private items when public is empty so FIFO fairness never stalls behind private slots.
 */
export function xaAcrClPopTopForm(wSym: unknown, outSym: unknown): unknown {
  return [sym("let*"), [[sym("cl_ts"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), wSym], 48n]], [sym("cl_tb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128064n]], 0n]]], [sym("if"), [sym(">"), sym("cl_tb"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128072n]], 0n]], [sym("let"), [[sym("cl_sp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128000n]], 0n]]], [sym("if"), [sym("and"), [sym("<"), sym("cl_sp"), sym("cl_tb")], [sym("<="), sym("cl_sp"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 127936n]], 0n]]], [sym("progn"), [sym("set!"), sym("cl_sp"), sym("cl_tb")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128000n]], 0n, sym("cl_sp")]]], [sym("while"), [sym("=="), 1n, 1n], [sym("let"), [[sym("cl_tt"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 127936n]], 0n]]], [sym("if"), [sym(">="), sym("cl_tt"), sym("cl_sp")], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128072n]], 0n, sym("cl_tt")], [sym("if"), [sym("<"), sym("cl_sp"), sym("cl_tb")], [sym("progn"), [sym("set!"), sym("cl_sp"), sym("cl_tb")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128000n]], 0n, sym("cl_sp")], [sym("continue")]]], [sym("break")]]], [sym("let"), [[sym("cl_ta"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128128n]], [sym("and"), sym("cl_tt"), 255n], 8n, 0n]]], [sym("let-mv"), [[sym("_cl_to"), sym("i64")], [sym("cl_tok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 127936n]], 0n, sym("cl_tt"), [sym("+"), sym("cl_tt"), 1n]], [sym("if"), sym("cl_tok"), [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128072n]], 0n, [sym("+"), sym("cl_tt"), 1n]], [sym("if"), [sym("and"), [sym("=="), [sym("+"), sym("cl_tt"), 1n], sym("cl_tb")], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), wSym], 152n], 0n], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 130304n]], 0n], 0n]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), wSym], 160n, 1n]], [sym("set!"), outSym, sym("cl_ta")], [sym("break")]]]]]]]]]];
}

/**
 * Build an Alien-S form flushing worker w's batched load delta (tc+127576) and Chase-Lev stolen-out count
 * (tc+127944) into w+56 while holding w.lock.
 */
export function xaAcrClFlushLoadLockedForm(wSym: unknown, tcSym: unknown): unknown {
  return [sym("let"), [[sym("cl_ld"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 127576n]], 0n]], [sym("cl_so"), sym("i64"), [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 127944n]], 0n], 0n], [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 127944n]], 0n, 0n], 0n]]], [sym("if"), [sym("or"), [sym("!="), sym("cl_ld"), 0n], [sym("!="), sym("cl_so"), 0n]], [sym("progn"), [sym("if"), [sym("!="), sym("cl_ld"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 127576n]], 0n, 0n]], [sym("store"), sym("i64"), [sym("i64->ptr"), wSym], 56n, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), wSym], 56n], [sym("-"), sym("cl_ld"), sym("cl_so")]]]]]];
}

/**
 * Build an Alien-S form (caller holds w.lock and MUST release w.lock via this form!) that pops 1 FIFO actor
 * when servicing an I/O-woken batch (streak > 0 or cl_hd+128 != 0, keeping subsequent I/O actors in w+8 for
 * 1-atomic strict-FIFO park_wait_io handoffs), else detaches w+8 in O(1) when w+152 <= available Split Chase-Lev
 * room (~5 ns locked, zero actor cache misses inside w.lock) or unlinks a bounded 16-actor prefix otherwise.
 */
export function xaAcrClDrainOvfUnlockForm(wSym: unknown, tcSym: unknown, actSym: unknown): unknown {
  return [sym("let"), [[sym("cl_hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), wSym], 8n]], [sym("cl_ovf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), wSym], 152n]], [sym("cl_b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 128064n]], 0n]], [sym("cl_t"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 127936n]], 0n]], [sym("cl_batch"), sym("i64"), 0n]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 128072n]], 0n, sym("cl_t")], [sym("if"), [sym("!="), sym("cl_hd"), 0n], [sym("if"), [sym("or"), [sym(">"), sym("streak"), 0n], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 128n], 0n]], [sym("let"), [[sym("cl_nx0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 56n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 56n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), wSym], 8n, sym("cl_nx0")], [sym("if"), [sym("=="), sym("cl_nx0"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), wSym], 16n, 0n]], [sym("call-void"), "rt_acr_runq_dec_locked", wSym, 1n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), wSym], 0n, 0n], [sym("set!"), actSym, sym("cl_hd")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 16n, 1n]], [sym("let"), [[sym("cl_room"), sym("i64"), [sym("-"), 256n, [sym("-"), sym("cl_b"), sym("cl_t")]]]], [sym("if"), [sym("and"), [sym(">"), sym("cl_ovf"), 0n], [sym("<="), sym("cl_ovf"), sym("cl_room")]], [sym("progn"), [sym("set!"), sym("cl_batch"), sym("cl_hd")], [sym("store"), sym("i64"), [sym("i64->ptr"), wSym], 8n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), wSym], 16n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), wSym], 152n, 0n], [sym("if"), [sym("and"), [sym("=="), sym("cl_ovf"), 1n], [sym("<="), sym("cl_b"), sym("cl_t")], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 130304n]], 0n], 0n]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), wSym], 160n, 1n]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), wSym], 0n, 0n]], [sym("let"), [[sym("cl_lim"), sym("i64"), [sym("if"), [sym(">"), sym("cl_room"), 16n], 16n, sym("cl_room")]], [sym("cl_cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 56n]], [sym("cl_dr"), sym("i64"), 0n]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 56n, 0n], [sym("set!"), actSym, sym("cl_hd")], [sym("while"), [sym("and"), [sym("!="), sym("cl_cur"), 0n], [sym("<"), sym("cl_dr"), sym("cl_lim")]], [sym("let"), [[sym("cl_nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_cur")], 56n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_cur")], 56n, 0n], [sym("storex"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 128128n]], [sym("and"), [sym("+"), sym("cl_b"), sym("cl_dr")], 255n], 8n, 0n, sym("cl_cur")], [sym("set!"), sym("cl_dr"), [sym("+"), sym("cl_dr"), 1n]], [sym("set!"), sym("cl_cur"), sym("cl_nx")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), wSym], 8n, sym("cl_cur")], [sym("if"), [sym("=="), sym("cl_cur"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), wSym], 16n, 0n]], [sym("let"), [[sym("cl_rem"), sym("i64"), [sym("-"), sym("cl_ovf"), [sym("+"), sym("cl_dr"), 1n]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), wSym], 152n, [sym("if"), [sym(">"), sym("cl_rem"), 0n], sym("cl_rem"), 0n]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), wSym], 0n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 16n, 1n], [sym("if"), [sym(">"), sym("cl_dr"), 0n], [sym("let"), [[sym("cl_nb"), sym("i64"), [sym("+"), sym("cl_b"), sym("cl_dr")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 128064n]], 0n, sym("cl_nb")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 128000n]], 0n, sym("cl_nb")], [sym("fence")], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n], 0n], [sym("call-void"), "rt_acr_wake_sleeping_peer", wSym]]]]]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), wSym], 0n, 0n]], [sym("if"), [sym("!="), sym("cl_batch"), 0n], [sym("let"), [[sym("cl_cur2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_batch")], 56n]], [sym("cl_dr2"), sym("i64"), 0n]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_batch")], 56n, 0n], [sym("set!"), actSym, sym("cl_batch")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_batch")], 16n, 1n], [sym("while"), [sym("!="), sym("cl_cur2"), 0n], [sym("let"), [[sym("cl_nx2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_cur2")], 56n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_cur2")], 56n, 0n], [sym("storex"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 128128n]], [sym("and"), [sym("+"), sym("cl_b"), sym("cl_dr2")], 255n], 8n, 0n, sym("cl_cur2")], [sym("set!"), sym("cl_dr2"), [sym("+"), sym("cl_dr2"), 1n]], [sym("set!"), sym("cl_cur2"), sym("cl_nx2")]]], [sym("if"), [sym(">"), sym("cl_dr2"), 0n], [sym("let"), [[sym("cl_nb2"), sym("i64"), [sym("+"), sym("cl_b"), sym("cl_dr2")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 128064n]], 0n, sym("cl_nb2")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), tcSym, 128000n]], 0n, sym("cl_nb2")], [sym("fence")], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n], 0n], [sym("call-void"), "rt_acr_wake_sleeping_peer", wSym]]]]]]];
}

/**
 * Build an Alien-S lock-free Split Chase-Lev steal loop from victim's public [CL_TOP .. CL_SPLIT) into thief w
 * (zero victim.lock, zero w.lock). Steals up to clamp(v_cl / 2, 1, 16) actors via single-element cas(CL_TOP, t, t+1).
 */
export function xaAcrClStealVictimForm(wSym: unknown, widSym: unknown, victimSym: unknown, vStcSym: unknown, vClSym: unknown, snapSym: unknown): unknown {
  return [sym("let*"), [[sym("cl_want"), sym("i64"), [sym("shr"), vClSym, 1n]], [sym("cl_lim"), sym("i64"), [sym("if"), [sym("<"), sym("cl_want"), 1n], 1n, [sym("if"), [sym(">"), sym("cl_want"), 16n], 16n, sym("cl_want")]]], [sym("cl_got"), sym("i64"), 0n], [sym("cl_fail"), sym("i64"), 0n], [sym("cl_first"), sym("i64"), 0n]], [sym("while"), [sym("and"), [sym("<"), sym("cl_got"), sym("cl_lim")], [sym("<"), sym("cl_fail"), 3n]], [sym("let"), [[sym("cl_st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), vStcSym, 127936n]], 0n]]], [sym("fence")], [sym("let"), [[sym("cl_ss"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), vStcSym, 128000n]], 0n]]], [sym("if"), [sym(">="), sym("cl_st"), sym("cl_ss")], [sym("break")]], [sym("let"), [[sym("cl_sa"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), [sym("+"), vStcSym, 128128n]], [sym("and"), sym("cl_st"), 255n], 8n, 0n]]], [sym("let-mv"), [[sym("_cl_so"), sym("i64")], [sym("cl_sok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), [sym("+"), vStcSym, 127936n]], 0n, sym("cl_st"), [sym("+"), sym("cl_st"), 1n]], [sym("if"), sym("cl_sok"), [sym("progn"), [sym("set!"), sym("cl_fail"), 0n], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), vStcSym, 127944n]], 0n, 1n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cl_sa")], 8n, widSym], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_sa")], 56n, 0n], [sym("if"), [sym("=="), sym("cl_first"), 0n], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_sa")], 16n, 1n], [sym("set!"), sym("cl_first"), sym("cl_sa")]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_sa")], 16n, 0n], xaAcrClPushPubForm(wSym, sym("cl_sa"), null)]], [sym("set!"), sym("cl_got"), [sym("+"), sym("cl_got"), 1n]]], [sym("set!"), sym("cl_fail"), [sym("+"), sym("cl_fail"), 1n]]]]]]]], [sym("if"), [sym("!="), sym("cl_first"), 0n], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), snapSym], 8n, 0n], [sym("let"), [[sym("cl_ldp"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), wSym], 48n], 127576n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_ldp")], 0n, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_ldp")], 0n], sym("cl_got")]]], [sym("if"), [sym(">"), sym("cl_got"), 1n], [sym("call-void"), "rt_acr_wake_sleeping_peer", wSym], [sym("if"), [sym("and"), [sym(">"), vClSym, sym("cl_got")], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n], 0n]], [sym("call-void"), "rt_acr_signal_sleeping_peer", wSym]]], [sym("ret"), sym("cl_first")]]]];
}

/**
 * Build the direct act -> next switch body inside rt_acr_park_wait_io (caller holds w.lock and verified
 * next != 0, next != act, next+24 != 0, next+32 != 0, act+216 == 0). Releases w.lock on resume via w+96 = w - 64.
 */
export function xaAcrClParkIoSwitchForm(): unknown {
  return [
    sym("let"),
    [[sym("ntc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 32n]]],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n, 5n],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), sym("act")],
      120n,
      [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 120n], 1n]
    ],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122896n]], 0n, sym("w")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("next")], 16n, 1n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122912n]], 0n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122928n]], 0n, 0n],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), [sym("+"), sym("ntc"), 122880n]],
      0n,
      [
        sym("if"),
        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("next")], 192n], 2n],
        0n,
        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slice_budget"]], 0n]
      ]
    ],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 88n, sym("next")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 96n, [sym("-"), sym("w"), 64n]],
    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 120n, [sym("+"), sym("streak"), 1n]],
    [sym("set!"), sym("handed"), 1n],
    [
      sym("call-void"),
      "rt_acr_ctx_switch",
      [sym("+"), sym("act"), 24n],
      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 24n],
      sym("ntc")
    ],
    [
      sym("let"),
      [
        [
          sym("w2"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("w2"), 0n],
        [
          sym("let"),
          [[sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w2")], 96n]]],
          [
            sym("if"),
            [sym("!="), sym("prev"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w2")], 96n, 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("prev")], 64n, 0n]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Build the direct actor -> actor I/O handoff + empty-queue inline non-blocking epoll shard poll for rt_acr_park_wait_io.
 * Allows up to 63 consecutive direct handoffs when the worker has no active actor timers (15 when timers exist).
 * When local queues (w+8, w+80, Split Chase-Lev) are all empty, polls the own shard with take_first=1 so the first
 * woken actor switches directly without a push/pop round-trip on w+8 or a peer-wake fence on single-event batches.
 */
export function xaAcrClParkIoHandoffForm(): unknown {
  return [sym("let*"), [[sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n]], [sym("th0"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 24n]], [sym("slim"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126472n]], 0n], 0n], [sym("and"), [sym("!="), sym("th0"), 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("th0")], 0n], 0n]]], 15n, [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n], 0n], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 130304n]], 0n], 0n]], 127n, 63n]]]], [sym("if"), [sym("and"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 184n], 0n], [sym("<"), sym("streak"), sym("slim")], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 144n], 0n]], [sym("progn"), [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 8n], 0n], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n], 0n], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 130304n]], 0n], 0n], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 0n], [sym("<="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128064n]], 0n], [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128072n]], 0n]], [sym("!="), [sym("call"), "rt_acr_reactor_shard_has_waiters", sym("w")], 0n]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("oa_p")], 0n, 0n], [sym("call-void"), "rt_acr_reactor_poll_shard", sym("w"), 0n, 0n, 1n, sym("oa_p")], [sym("let"), [[sym("next"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oa_p")], 0n]]], [sym("if"), [sym("!="), sym("next"), 0n], [sym("if"), [sym("and"), [sym("!="), sym("next"), sym("act")], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n], 0n], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 24n], 0n], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 32n], 0n]], [sym("progn"), [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n, 1n], 0n], [sym("call-void"), "rt_spin_lock", sym("w")]], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n], 0n], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("next")], 16n, 0n], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("next")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n, 0n], [sym("continue")]]], xaAcrClParkIoSwitchForm()], [sym("progn"), [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n, 1n], 0n], [sym("call-void"), "rt_spin_lock", sym("w")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("next")], 16n, 0n], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("next")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n, 0n], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n], 0n], [sym("continue")]]]], [sym("progn"), [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n], 0n], [sym("continue")]], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 8n], 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128080n]], 0n, 1n]]]]]]]]], [sym("if"), [sym("and"), [sym("=="), sym("handed"), 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 8n], 0n]], [sym("progn"), [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n, 1n], 0n], [sym("call-void"), "rt_spin_lock", sym("w")]], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n], 0n], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n, 0n], [sym("continue")]]], [sym("let"), [[sym("next"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 8n]]], [sym("if"), [sym("and"), [sym("!="), sym("next"), 0n], [sym("!="), sym("next"), sym("act")], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 24n], 0n], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 32n], 0n]], [sym("let"), [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 56n]], [sym("ql_d"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 152n], 1n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("next")], 56n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 8n, sym("nxt")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 152n, sym("ql_d")], [sym("if"), [sym("=="), sym("ql_d"), 0n], [sym("if"), [sym("and"), [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128064n]], 0n], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127936n]], 0n]], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 130304n]], 0n], 0n]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("w")], 160n, 1n]]], [sym("if"), [sym("=="), sym("nxt"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 16n, 0n]], xaAcrClParkIoSwitchForm()], [sym("call-void"), "rt_spin_unlock", sym("w")]]]]], [sym("if"), [sym("and"), [sym("=="), sym("handed"), 0n], [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128064n]], 0n], [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128072n]], 0n]]], [sym("let"), [[sym("next"), sym("i64"), 0n]], xaAcrClPopTopForm(sym("w"), sym("next")), [sym("if"), [sym("!="), sym("next"), 0n], [sym("if"), [sym("and"), [sym("!="), sym("next"), sym("act")], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 24n], 0n], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 32n], 0n]], [sym("progn"), [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n, 1n], 0n], [sym("call-void"), "rt_spin_lock", sym("w")]], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n], 0n], [sym("progn"), xaAcrClPushForm(sym("w"), sym("next"), true), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n, 0n], [sym("continue")]]], xaAcrClParkIoSwitchForm()], xaAcrClPushForm(sym("w"), sym("next"), null)]]]]]]];
}

/** Construct the combined ACR runtime + dirty I/O + epoll reactor + par manifest for x86-64 compilation. */
// local
function xaAcrCFullManifest(): unknown {
  return xaAcrCFullManifestR15(null);
}

/**
 * Build the x86-64 ACR manifest; r15-p selects the tc-r15 (x86-64 Android) context switch and poll, which never
 * touch %gs, FSGSBASE or arch_prctl, in place of the GS-based Linux ones, and the Android reactor stubs (io_uring and
 * epoll_pwait2 return -ENOSYS without a syscall).
 */
// local
function xaAcrCFullManifestR15(r15P: unknown): unknown {
  const allForms = xaAppendFast(
    xaAcrRtForms(),
    xaAppendFast(
      xaAcrDioForms(),
      xaAppendFast(xaAcrReactorForms(), xaAppendFast(xaAcrParForms(), xaAcrLibForms()))
    )
  );
  const allSigs = xaAppendFast(
    xaAcrRtExpectedSigs(),
    xaAppendFast(
      xaAcrDioExpectedSigs(),
      xaAppendFast(
        xaAcrReactorExpectedSigs(),
        xaAppendFast(xaAcrParExpectedSigs(), xaAcrLibExpectedSigs())
      )
    )
  );
  const allAsm = xaAppendFast(
    xaAcrCPatchSwitchIr((al_truthy(r15P) ? xaAcrRtAsmIrR15() : xaAcrRtAsmIr())),
    (al_truthy(r15P) ? xaAcrReactorX64AsmIrAndroid() : xaAcrReactorX64AsmIr())
  );
  const allRoots = xaAppendFast(xaAcrRtAsmRoots(), xaAcrReactorAsmRoots(true));
  const allData = xaAppendFast(
    xaAcrRtDataIr(),
    xaAppendFast(
      xaAcrDioDataIr(),
      xaAppendFast(xaAcrReactorDataIr(), xaAppendFast(xaAcrParDataIr(), xaAcrUringDataIr()))
    )
  );
  const allDlbls = xaAppendFast(
    xaAcrRtDataLabels(),
    xaAppendFast(
      xaAcrDioDataLabels(),
      xaAppendFast(xaAcrReactorDataLabels(), xaAppendFast(xaAcrParDataLabels(), xaAcrUringDataLabels()))
    )
  );
  const allRelocs = xaAppendFast(
    xaAcrRtRelocTargets(),
    xaAppendFast(
      xaAcrDioRelocTargets(),
      xaAppendFast(xaAcrReactorRelocTargets(), xaAcrParRelocTargets())
    )
  );
  return xaAcrMkManifest(
    "xa_acr_runtime_dio_reactor_par",
    allForms,
    allSigs,
    null,
    allAsm,
    allRoots,
    allData,
    allDlbls,
    allRelocs
  );
}

/**
 * ACR front half honoring `--caps` (caps-str, "all" when unrestricted), `--check-contracts` and `-g` (dbg: the module's
 * `:dbg` value). Default options take `xa-acr-front` unchanged (byte-identical builds); otherwise the module is
 * prepared with the static capability check and contract flags, flagged `:dbg`, and runs the canonical front half.
 */
/** @caps (!jit !io !try) */
export function xaAcrFrontOpts(forms: unknown, o2P: unknown, preemptP: unknown, jitMsg: unknown, capsStr: unknown, contracts: unknown, dbg: unknown): unknown {
  if ((al_equal(capsStr, "all") && (contracts === null) && (dbg === null))) {
    return xaAcrFront(forms, o2P, preemptP, jitMsg);
  } else {
    const cmod00 = xaAirPrepCmodOpts(forms, capsStr, true, null, true, o2P, contracts, null, true);
    const cmod01 = ((dbg === null) ? cmod00 : xaCmodUpd(cmod00, _dbg, dbg));
    const cmod0 = (al_truthy(preemptP) ? xaCmodWithAcrPreempt(cmod01) : cmod01);
    const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0n);
    const nF0 = al_wrap((xaListLen(xaCmodXcmfunord(cmod0)) + xaListLen(xaCmodXcmtops(cmod0))));
    const parP = (
      al_bool((xaCmodSandboxP(cmod0) === null)) &&
      (
        al_bool((xaCmodCaps(cmod0) === null)) &&
        (al_bool((nF0 >= 160n)) && al_bool((xaAirWproofModuleProposalsP(cmod0) === null)))
      )
    );
    const lw = xaAcrCFrontLower(cmod0, topFn, xaAirBuildFnLblMap(cmod0, topFn), parP);
    const cmod0b = nth(1n, lw);
    const lmod = nth(3n, lw);
    if (al_truthy(xaAirRtModUsesJitP(lmod))) {
      throw new Error(jitMsg);
    } else {
      const pr = xaAcrAuditAndRewriteMod(lmod, cmod0b, xaAirRtCollectBcloRefs(lmod, cmod0b), preemptP);
      return [topFn, nth(0n, lw), cmod0b, nth(2n, lw), nth(0n, pr), nth(1n, pr), nth(2n, pr)];
    }
  }
}

/**
 * Lowering step of the canonical ACR front half (`xa-acr-front`'s replay path): the 8-chunk parallel lowering for
 * parallel-size programs (par-p) or whole-module lowering plus AIR optimization; returns (fn-lbl-map cmod0b data-map
 * lmod).
 */
// local
function xaAcrCFrontLower(cmod0: unknown, topFn: unknown, fnLblMap0: unknown, parP: unknown): unknown {
  if (al_truthy(parP)) {
    const sr = xaAirLScanCmod(cmod0, topFn, null);
    if (al_truthy(xaAirErrP(sr))) {
      throw new Error(tail(sr));
    } else {
      const defs = nth(1n, tail(sr));
      const nDefs = xaListLen(defs);
      const tasks = xaAirSplitChunksLoop(
        defs,
        0n,
        8n,
        al_div(nDefs, 8n),
        al_mod(nDefs, 8n),
        0n,
        1000000n,
        nth(0n, tail(sr)),
        topFn,
        xaAirLCmodPureCloP(cmod0, true),
        null,
        null,
        null
      );
      const mpr = xaAirMergeLowerChunks(pmapVec(xaAirM4bParVhlChunk, tasks), 0n, null, null);
      const lfuncs = head(mpr);
      const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0n);
      return [
        fnLblMap,
        xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0),
        xaAirBuildDataMapLoop(tail(mpr), new Map()),
        xaAirMkMod("module", tail(mpr), lfuncs, ["target-independent"])
      ];
    }
  } else {
    const lr = xaAirLLowerModCmodOpts(cmod0, topFn, ["module", true, null]);
    const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
    const lmod = xaAirOptCompileHmod(null, hmod);
    const lfuncs = xaAirModFuncs(lmod);
    const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0n);
    return [
      fnLblMap,
      xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0),
      xaAirBuildDataMapLoop(xaAirModData(hmod), new Map()),
      lmod
    ];
  }
}

/** Route rt_gc_entry's call from stock rt_gc_run to ACR's pooled rt_acr_gc_run (fails closed if missing). */
// local
function xaAcrCGcRunGateX64(ir: unknown, seen: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    if (al_truthy(seen)) {
      return reverse(acc);
    } else {
      throw new Error("acr-compile: rt_gc_entry call to rt_gc_run missing");
    }
  } else if ((al_equal(head(ir), [9n, "rt_gc_run"]) || al_equal(head(ir), ["call", "rt_gc_run"]))) {
    return xaAcrCGcRunGateX64(tail(ir), true, cons([head(head(ir)), "rt_acr_gc_run"], acc));
  } else {
    return xaAcrCGcRunGateX64(tail(ir), seen, cons(head(ir), acc));
  }
}

/** Link the shaken stock runtime for an x86-64 ACR ELF, routing rt_gc_entry to ACR's pooled rt_acr_gc_run. */
// local
function xaAcrCStage2Rt(uRefs: unknown, cmod0b: unknown, bcloRefs0: unknown): unknown {
  const bcloTbl = xaAirRtBcloTable();
  const index = xaCompTmplIndex(xaAirM4bTmplTexts());
  const raw = xaAirM4bSelectRtRawPrep(uRefs, cmod0b, null, bcloRefs0, null, bcloTbl, index, null, null);
  const rtData = nth(0n, raw);
  const rtRforms = nth(1n, raw);
  const rtFnLblMap = nth(3n, raw);
  const cliMainP = xaAirM4bMainExportP(cmod0b);
  const tramp = xaAcrCGcRunGateX64(xaAirM4bTrampolineIrOpts(cliMainP), null, null);
  const sst1a = xaStreamAddIr(tramp, 4194304n, xaStreamNew(xaElfCodeOff(), null));
  const stubs = xaAirM4bNonjitStubsIr(nth(4n, raw));
  const sst1 = ((stubs === null) ? sst1a : xaStreamAddIr(stubs, 4194304n, sst1a));
  const rpr = xaAirParLowerCompileRt(
    rtRforms,
    "x86-64",
    nth(2n, raw),
    bcloTbl,
    rtData,
    rtFnLblMap,
    null,
    cmod0b,
    sst1,
    index
  );
  const bcloRefs = xaAirM4bMergeBclos(bcloRefs0, xaAirRtBcloRefsFromFnLists(nth(2n, rpr), rtData, null, bcloTbl));
  return [nth(0n, rpr), nth(1n, rpr), bcloRefs];
}

/**
 * Compile user forms with the bundled ACR green-actor runtime into a packed static ELF64 binary.
 * Runs the shared ACR front half (stage 1, fail-closed JIT-host rejection, audit/rewrite + preemption poll pass),
 * live-lowers only the reachable routines of the validated ACR runtime manifest, tree-shakes stock runtime via
 * merged refs, verifies every user function post-RA CFG when preempt-p is truthy, and emits extended static .data.
 * caps-str/contracts/dbg are those of `xa-acr-front-opts`; a `:dbg` module returns the `xa-dwarf-finish-elf` capture.
 */
// local
/** @caps (!jit !io !try) */
function xaAcrCompileUserForms(forms: unknown, o2P: unknown, preemptP: unknown, capsStr: unknown, contracts: unknown, dbg: unknown): unknown {
  const fr = xaAcrFrontOpts(forms, o2P, preemptP, "acr-compile: JIT-host compilation is not supported by the ACR runtime", capsStr, contracts, dbg);
  const topFn = nth(0n, fr);
  const fnLblMap0 = nth(1n, fr);
  const cmod0b = nth(2n, fr);
  const dataMap = nth(3n, fr);
  const lmod1 = nth(4n, fr);
  const bcloRefs1 = nth(5n, fr);
  const fnLblMap = xaAcrParBcloFnLbls(xaAcrReactorBcloFnLbls(xaAcrDioBcloFnLbls(xaAcrRtBcloFnLbls(fnLblMap0))));
  const man = xaAcrCFullManifest();
  const manifest = xaAcrPrepareManifest(man);
  const stockRaw = tail(manifest);
  const vr = head(manifest);
  if ((!al_truthy(xaAcrOkP(vr)))) {
    throw new Error(tail(vr));
  } else if ((!(xaAcrManBridgeMap(man) === null))) {
    throw new Error("acr-compile: unexpected bridge-map in bundled ACR runtime manifest");
  } else {
    const vv = tail(vr);
    const optData = nth(0n, vv);
    const optRforms0 = nth(1n, vv);
    const optSigs = nth(2n, vv);
    const optLbls = nth(3n, vv);
    const asmNorm = nth(4n, vv);
    const dataNorm0 = nth(5n, vv);
    const userLfuncs = xaAirModFuncs(lmod1);
    const uRefs0 = xaAirRtShakeScanModFns(userLfuncs, null);
    const hasStPut = xaAcrRefsHasP("rt_b_recv_stash_put", uRefs0);
    const hasStTake = xaAcrRefsHasP("rt_b_recv_stash_take", uRefs0);
    const optUserRefs0 = xaAcrAddStashOptRefs(uRefs0, ((bcloRefs1 === null) ? uRefs0 : xaRevPrepend(bcloRefs1, uRefs0)));
    const optUserRefs1 = cons("rt_acr_gc_run", optUserRefs0);
    const optUserRefs = (al_truthy(preemptP) ? cons("rt_acr_poll_slow", optUserRefs1) : optUserRefs1);
    const asmOptRefs = xaAcrScanX64AsmRefs(asmNorm, null);
    const shaken = xaAcrShakeOptBundle(optRforms0, dataNorm0, asmOptRefs, optUserRefs, fnLblMap, "x86-64");
    const optRforms = nth(0n, shaken);
    const dataNorm = nth(1n, shaken);
    const mergedSigs = xaAcrMergeMap(optSigs, nth(2n, stockRaw));
    const mergedLbls = xaAcrMergeMap(optLbls, nth(3n, stockRaw));
    const optFns0 = xaAirRtLowerRoutines(optRforms, nth(3n, shaken), mergedSigs);
    const optFns = xaAirLFixEffectsOpts(optFns0, true);
    const _asmOk = xaAcrCCheckAsmCalls(optFns, xaAcrManAsmRoots(man));
    const optLmod = xaAirMkMod(xaAcrManName(man), optData, optFns, ["privileged"]);
    const ver = xaAcrVerifyModPar(optLmod, true);
    if ((nth(0n, ver) === null)) {
      throw new Error(("acr-compile: optional AIR verification failed: " + xaBeX64JoinErrs(nth(1n, ver))));
    } else {
      const uRefs1 = xaAcrDropStashRefs(xaAirRtShakeScanModFns(optFns, uRefs0), null);
      const asmRefs = xaAcrRtStockAsmRefs();
      const uRefs = ((asmRefs === null) ? uRefs1 : xaAppendFast(asmRefs, uRefs1));
      const s2 = xaAcrCStage2Rt(uRefs, cmod0b, bcloRefs1);
      const cmod0d = nth(0n, s2);
      const sst2 = nth(1n, s2);
      const bcloRefs = nth(2n, s2);
      const optDm = xaBeX64BuildDataMapLoop(optData, new Map());
      const opr = xaAcrCCompileOptFns(optFns, optData, mergedLbls, optDm, cmod0d, sst2);
      const cmodOpt = xaCmodUpd(head(opr), _code, null);
      const sstOpt0 = tail(opr);
      const stIr0 = (
        al_truthy(hasStPut)
          ? xaNormInsts([["label", "rt_b_recv_stash_put"], ["jmp", "rt_acr_recv_stash_put"]])
          : null
      );
      const stIr = (
        al_truthy(hasStTake)
          ? xaAppendFast(
            stIr0,
            xaNormInsts([["label", "rt_b_recv_stash_take"], ["jmp", "rt_acr_recv_stash_take"]])
          )
          : stIr0
      );
      const asmLive = xaAppendFast(stIr, xaAcrShakeAsm(asmNorm, 0n, shaken));
      const sstOpt = ((asmLive === null) ? sstOpt0 : xaStreamAddIr(asmLive, 4194304n, sstOpt0));
      const fSp = xaAirSplitTopFn(userLfuncs, topFn, xaCmodXcmfuns(cmodOpt), null, null);
      const fpr = xaAcrCCompileUserFns(head(fSp), xaAirModData(lmod1), fnLblMap, dataMap, cmodOpt, o2P, preemptP, sstOpt, 0n);
      const cmod1 = xaCmodUpd(nth(0n, fpr), _code, null);
      const sst3 = nth(1n, fpr);
      const tpr = xaAcrCCompileTopFns(tail(fSp), fnLblMap, dataMap, cmod1, o2P, preemptP, xaAirRaTargetX64(), null, nth(2n, fpr));
      const ipr = xaAirM4bCompileInitProgram(nth(0n, tpr), topFn, sst3);
      const modf = head(ipr);
      const sstf = xaAirStreamIrs(nth(1n, tpr), tail(ipr));
      const bcloRefsF = xaAirM4bMergeBclos(bcloRefs, xaAirRtCollectBcloRefs(null, modf));
      const rtdata0 = xaAirM4bRtDataOpts(bcloRefsF, null);
      const mf = nth(2n, tpr);
      const dataSplit = xaAcrUringSplitData(dataNorm);
      const rtdata = xaAppendFast(rtdata0, cons([xaOpId("align8")], xaAcrCPatchMaxFrame(head(dataSplit), mf, null)));
      const udata = xaAppendFast(xaBuildUserData(modf), tail(dataSplit));
      return xaDwarfFinishElf(modf, sstf, rtdata, udata, null);
    }
  }
}

/** Return the --acr --lib joinable-thread start wrapper and never-unmapped chunk ledger routines. */
// local
function xaAcrLibThreadRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_lib_spawn_tc",
      [
        [sym("entry"), sym("i64")],
        [sym("arg"), sym("i64")],
        [sym("tc"), sym("i64")],
        [sym("out_tid"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("acr-lib"),
          [
            sym("let"),
            [
              [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_lib_thr_lock"]],
              [sym("tp"), sym("i64"), [sym("sym-addr"), "acr_lib_thr_tab"]],
              [sym("np"), sym("i64"), [sym("sym-addr"), "acr_lib_thr_n"]]
            ],
            [sym("call-void"), "rt_spin_lock", sym("lk")],
            [
              sym("let"),
              [
                [sym("tab"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0n]],
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("np")], 0n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("tab"), 0n],
                [
                  sym("progn"),
                  [sym("set!"), sym("tab"), [sym("call"), "rt_pal_mmap_anon_raw", 8192n]],
                  [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("tab"), 0n], [sym("u>"), sym("tab"), -4096n]],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), -12n]]
                  ],
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0n, sym("tab")]
                ]
              ],
              [
                sym("if"),
                [sym(">="), sym("n"), 512n],
                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), -11n]]
              ],
              [
                sym("let"),
                [
                  [
                    sym("rc"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_pal_thread_spawn_tc_opts",
                      sym("entry"),
                      sym("arg"),
                      sym("tc"),
                      sym("out_tid"),
                      1n,
                      0n
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("rc"), 0n],
                  [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), sym("rc")]]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("n"), 4n]]],
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("out_tid")], 0n]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("n"), 4n]]],
                  8n,
                  sym("tc")
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("np")], 0n, [sym("+"), sym("n"), 1n]],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("ret"), 0n]
              ]
            ]
          ]
        ],
        [
          sym("portable"),
          [sym("tailcall"), "rt_pal_thread_spawn_tc", sym("entry"), sym("arg"), sym("tc"), sym("out_tid")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_lib_thr_forget",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("acr-lib"),
          [
            sym("let"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_lib_thr_lock"]],
              [
                sym("tab"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_tab"]], 0n]
              ],
              [sym("np"), sym("i64"), [sym("sym-addr"), "acr_lib_thr_n"]],
              [sym("i"), sym("i64"), 0n]
            ],
            [sym("call-void"), "rt_spin_lock", sym("lk")],
            [
              sym("let"),
              [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("np")], 0n]]],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("n")],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4n]]], 8n],
                    sym("tc")
                  ],
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4n]]],
                      0n,
                      [
                        sym("load"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), [sym("-"), sym("n"), 1n], 4n]]],
                        0n
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4n]]],
                      8n,
                      [
                        sym("load"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), [sym("-"), sym("n"), 1n], 4n]]],
                        8n
                      ]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("np")], 0n, [sym("-"), sym("n"), 1n]],
                    [sym("break")]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("lk")],
            [sym("call-ext-raw-void"), "pthread_detach", 0n, [sym("call-ext-raw"), "pthread_self", 0n]],
            [sym("ret")]
          ]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_lib_track",
      [[sym("addr"), sym("i64")], [sym("len"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("acr-lib"),
          [
            sym("let"),
            [
              [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_lib_thr_lock"]],
              [sym("hp"), sym("i64"), [sym("sym-addr"), "acr_lib_map_tab"]]
            ],
            [sym("call-void"), "rt_spin_lock", sym("lk")],
            [
              sym("let"),
              [[sym("pg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n]]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("pg"), 0n],
                  [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8n], 255n]
                ],
                [
                  sym("let"),
                  [[sym("nb"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 4096n]]],
                  [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("nb"), 0n], [sym("u>"), sym("nb"), -4096n]],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nb")], 0n, sym("pg")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n, sym("nb")],
                  [sym("set!"), sym("pg"), sym("nb")]
                ]
              ],
              [
                sym("let"),
                [[sym("c"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8n]]],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("pg"), [sym("shl"), sym("c"), 4n]]],
                  16n,
                  sym("addr")
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("pg"), [sym("shl"), sym("c"), 4n]]],
                  24n,
                  sym("len")
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8n, [sym("+"), sym("c"), 1n]]
              ]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("lk")],
            [sym("ret")]
          ]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ]
  ];
}

/** Return the --acr --lib wakeup and stop/join routines: kick every idle ACR thread, then stop, join and free them. */
// local
function xaAcrLibStopRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_lib_bump_wake",
      [[sym("addr"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("addr")], 0n, 1n],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("b"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("sym-addr"), "rt_pal_futex_table"],
                  [sym("shl"), [sym("and"), [sym("shr"), sym("addr"), 3n], 63n], 7n]
                ]
              ]
            ],
            [sym("call-ext-raw-void"), "pthread_mutex_lock", 0n, sym("b")],
            [sym("call-ext-raw-void"), "pthread_cond_broadcast", 0n, [sym("+"), sym("b"), 64n]],
            [sym("call-ext-raw-void"), "pthread_mutex_unlock", 0n, sym("b")]
          ]
        ],
        [sym("portable"), [sym("sys-void"), sym("futex"), sym("addr"), 129n, 2147483647n, 0n, 0n, 0n]]
      ],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_acr_lib_wake_all",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [
            sym("warr"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0n]
          ],
          [
            sym("nw"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]
          ],
          [
            sym("shs"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]
          ],
          [
            sym("nsh"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n]
          ],
          [
            sym("sbase"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]], 0n]
          ],
          [
            sym("ns"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0n]
          ],
          [sym("one"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]],
          [sym("i"), sym("i64"), 0n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("one")], 0n, 1n],
        [
          sym("if"),
          [sym("!="), sym("warr"), 0n],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("nw")],
            [
              sym("call-void"),
              "rt_acr_lib_bump_wake",
              [sym("+"), [sym("+"), sym("warr"), [sym("*"), sym("i"), 192n]], 32n]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("set!"), sym("i"), 0n],
        [
          sym("if"),
          [sym("!="), sym("shs"), 0n],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("nsh")],
            [
              sym("let"),
              [
                [
                  sym("ev"),
                  sym("i64"),
                  [
                    sym("load"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("shs"), [sym("shl"), sym("i"), 7n]]],
                    16n
                  ]
                ]
              ],
              [sym("if"), [sym(">="), sym("ev"), 0n], [sym("sys-void"), sym("write"), sym("ev"), sym("one"), 8n]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("set!"), sym("i"), 0n],
        [
          sym("if"),
          [sym("!="), sym("sbase"), 0n],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("ns")],
            [
              sym("let"),
              [[sym("sb"), sym("i64"), [sym("+"), sym("sbase"), [sym("shl"), sym("i"), 7n]]]],
              [
                sym("impl"),
                [
                  sym("apple"),
                  [
                    sym("let"),
                    [[sym("kp"), sym("ptr"), [sym("i64->ptr"), sym("one")]]],
                    [sym("store"), sym("i64"), sym("kp"), 0n, 1n],
                    [sym("store"), sym("i16"), sym("kp"), 8n, [sym("trunc"), sym("i16"), -10n]],
                    [sym("store"), sym("i16"), sym("kp"), 10n, [sym("trunc"), sym("i16"), 0n]],
                    [sym("store"), sym("i32"), sym("kp"), 12n, [sym("trunc"), sym("i32"), 16777216n]],
                    [sym("store"), sym("i64"), sym("kp"), 16n, 0n],
                    [sym("store"), sym("i64"), sym("kp"), 24n, 0n],
                    [
                      sym("call-ext-raw-void"),
                      "kevent",
                      0n,
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n],
                      sym("one"),
                      1n,
                      0n,
                      0n,
                      0n
                    ],
                    [sym("store"), sym("i64"), sym("kp"), 0n, 1n]
                  ]
                ],
                [
                  sym("portable"),
                  [
                    sym("let"),
                    [[sym("ev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 16n]]],
                    [sym("if"), [sym(">="), sym("ev"), 0n], [sym("sys-void"), sym("write"), sym("ev"), sym("one"), 8n]]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("call-void"), "rt_acr_lib_bump_wake", [sym("sym-addr"), "acr_ctrl_q_futex"]],
        [sym("call-void"), "rt_acr_lib_bump_wake", [sym("sym-addr"), "acr_dio_q_futex"]],
        [sym("call-void"), "rt_acr_lib_bump_wake", [sym("sym-addr"), "acr_dio_fast_q_futex"]],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_lib_stop_threads",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("acr-lib"),
          [
            sym("let"),
            [
              [
                sym("tab"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_tab"]], 0n]
              ],
              [
                sym("n"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_n"]], 0n]
              ],
              [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
              [sym("waited"), sym("i64"), 0n],
              [sym("i"), sym("i64"), 0n]
            ],
            [sym("if"), [sym("or"), [sym("=="), sym("tab"), 0n], [sym("=="), sym("n"), 0n]], [sym("ret"), 0n]],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_stopping"]], 0n, 1n],
            [sym("fence")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 1000000n],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let"),
                [[sym("live"), sym("i64"), 0n]],
                [sym("set!"), sym("i"), 0n],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("n")],
                  [
                    sym("if"),
                    [
                      sym("=="),
                      [
                        sym("load-acq"),
                        sym("i64"),
                        [
                          sym("i64->ptr"),
                          [
                            sym("+"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4n]]], 8n],
                            192n
                          ]
                        ],
                        0n
                      ],
                      0n
                    ],
                    [sym("set!"), sym("live"), [sym("+"), sym("live"), 1n]]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [sym("if"), [sym("=="), sym("live"), 0n], [sym("break")]],
                [sym("if"), [sym(">="), sym("waited"), 5000n], [sym("ret"), -1n]],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("waited"), 15n], 0n],
                  [sym("call-void"), "rt_acr_lib_wake_all"]
                ],
                [sym("sys-void"), sym("nanosleep"), sym("ts"), 0n],
                [sym("set!"), sym("waited"), [sym("+"), sym("waited"), 1n]]
              ]
            ],
            [sym("set!"), sym("i"), 0n],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("n")],
              [
                sym("let*"),
                [
                  [sym("ep"), sym("i64"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4n]]],
                  [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n]]
                ],
                [
                  sym("call-ext-raw-void"),
                  "pthread_join",
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n],
                  0n
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("etc"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 124104n]], 0n]
                    ]
                  ],
                  [
                    sym("call-void"),
                    "rt_acr_lib_drain_cap_list",
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127520n]], 0n]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127520n]], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127520n]], 8n, 0n],
                  [
                    sym("call-void"),
                    "rt_acr_lib_drain_cap_list",
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127600n]], 0n]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127600n]], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127600n]], 8n, 0n],
                  [sym("call-void"), "rt_acr_lib_drain_old_mags", sym("tc")],
                  [sym("call-void"), "rt_acr_lib_drain_nur_mags", sym("tc")],
                  [sym("call-void"), "rt_acr_lib_zero_words", [sym("+"), sym("tc"), 127616n], 22n],
                  [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                  [
                    sym("if"),
                    [sym("!="), sym("etc"), 0n],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("etc"), 131072n]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_n"]], 0n, 0n],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), -1n]]
      ]
    ]
  ];
}

/** Return the --acr --lib reactor teardown routines: shards, fd tables, scratch regions, hazard pins and staging slabs. */
// local
function xaAcrLibFreeReactorRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_lib_free_shards",
      [[sym("base"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n]],
        [sym("if"), [sym("=="), sym("base"), 0n], [sym("ret")]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let*"),
            [
              [sym("sb"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 7n]]],
              [sym("ep"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]],
              [sym("ev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 16n]],
              [sym("hp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 96n]],
              [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 112n]]
            ],
            [sym("if"), [sym(">="), sym("ep"), 0n], [sym("sys-void"), sym("close"), sym("ep")]],
            [sym("if"), [sym(">="), sym("ev"), 0n], [sym("sys-void"), sym("close"), sym("ev")]],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("hp"), 0n], [sym(">"), sym("cap"), 0n]],
              [sym("call-void"), "rt_pal_munmap_raw", sym("hp"), [sym("shl"), sym("cap"), 4n]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_lib_free_reactor",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [
            sym("sbase"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]], 0n]
          ],
          [
            sym("shs"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]
          ],
          [
            sym("nsh"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n]
          ],
          [
            sym("fst"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n]
          ],
          [
            sym("tbl"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n]
          ],
          [
            sym("rbufs"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_rbufs"]], 0n]
          ],
          [
            sym("pins"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]], 0n]
          ],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("call-void"),
          "rt_acr_lib_free_shards",
          sym("sbase"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0n]
        ],
        [
          sym("if"),
          [sym("!="), sym("sbase"), 0n],
          [sym("call-void"), "rt_pal_munmap_raw", sym("sbase"), 4096n]
        ],
        [sym("call-void"), "rt_acr_lib_free_shards", sym("shs"), sym("nsh")],
        [
          sym("if"),
          [sym("!="), sym("shs"), 0n],
          [
            sym("call-void"),
            "rt_pal_munmap_raw",
            sym("shs"),
            [sym("and"), [sym("+"), [sym("shl"), sym("nsh"), 7n], 4095n], -4096n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("fst"), 0n],
          [sym("call-void"), "rt_pal_munmap_raw", sym("fst"), 67108864n]
        ],
        [
          sym("if"),
          [sym("!="), sym("rbufs"), 0n],
          [sym("call-void"), "rt_pal_munmap_raw", sym("rbufs"), 50200576n]
        ],
        [
          sym("if"),
          [sym("!="), sym("pins"), 0n],
          [sym("call-void"), "rt_pal_munmap_raw", sym("pins"), 16384n]
        ],
        [
          sym("let"),
          [[sym("ub"), sym("i64"), [sym("sym-addr"), "acr_udp_batch_cache"]], [sym("us"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("us"), 4n],
            [
              sym("let"),
              [
                [
                  sym("up"),
                  sym("i64"),
                  [
                    sym("xchg"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("ub"), [sym("shl"), sym("us"), 3n]]],
                    0n,
                    0n
                  ]
                ]
              ],
              [sym("if"), [sym("!="), sym("up"), 0n], [sym("call-void"), "rt_pal_munmap_raw", sym("up"), 69632n]]
            ],
            [sym("set!"), sym("us"), [sym("+"), sym("us"), 1n]]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("tbl"), 0n],
          [
            sym("let*"),
            [
              [
                sym("hi0"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_hi"]], 0n]
              ],
              [sym("hi"), sym("i64"), [sym("if"), [sym("u>"), sym("hi0"), 1048576n], 1048576n, sym("hi0")]]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("hi")],
              [
                sym("let*"),
                [
                  [sym("slot"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), sym("i"), 6n]]],
                  [
                    sym("fd1"),
                    sym("i64"),
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8n], 2097151n]
                  ]
                ],
                [sym("call-void"), "rt_acr_upb_spill_drop", sym("slot")],
                [sym("if"), [sym(">"), sym("fd1"), 0n], [sym("sys-void"), sym("close"), [sym("-"), sym("fd1"), 1n]]]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("call-void"), "rt_pal_munmap_raw", sym("tbl"), 67108864n]
          ]
        ],
        [sym("call-void"), "rt_acr_upb_stg_drain"],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_upb_stg_cap"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_upb_stg_miss"]], 0n, 0n],
        [
          sym("store-rel"),
          sym("i64"),
          [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]],
          0n,
          0n
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_hi"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_rbufs"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_ctrl_inited"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_inited"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_nworkers"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_inited"]], 0n, 0n],
        [
          sym("store-rel"),
          sym("i64"),
          [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_nworkers"]],
          0n,
          0n
        ],
        [sym("ret")]
      ]
    ]
  ];
}

/** Return the --acr --lib scheduler and allocator teardown routines: word zeroer, magazine drains and sched free. */
// local
function xaAcrLibFreeSchedRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_lib_zero_words",
      [[sym("addr"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("addr"), [sym("shl"), sym("i"), 3n]]],
            0n,
            0n
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_lib_drain_cap_list",
      [[sym("hd"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("pgz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]]],
        [
          sym("while"),
          [sym("!="), sym("hd"), 0n],
          [
            sym("let"),
            [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]]],
            [sym("call-void"), "rt_pal_munmap_raw", sym("hd"), sym("pgz")],
            [sym("set!"), sym("hd"), sym("nx")]
          ]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_lib_drain_old_mags",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("b"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("b"), 6n],
          [
            sym("let*"),
            [
              [sym("mslot"), sym("i64"), [sym("+"), sym("tc"), [sym("+"), 127792n, [sym("shl"), sym("b"), 4n]]]],
              [sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n]],
              [sym("sz"), sym("i64"), [sym("shl"), 65536n, sym("b")]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n, 0n],
            [
              sym("while"),
              [sym("!="), sym("hd"), 0n],
              [
                sym("let"),
                [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]]],
                [sym("call-void"), "rt_pal_munmap_raw", sym("hd"), sym("sz")],
                [sym("set!"), sym("hd"), sym("nx")]
              ]
            ]
          ],
          [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_lib_drain_nur_mags",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("b"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("b"), 4n],
          [
            sym("let*"),
            [
              [sym("mslot"), sym("i64"), [sym("+"), sym("tc"), [sym("+"), 130176n, [sym("shl"), sym("b"), 4n]]]],
              [sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n]],
              [sym("sz"), sym("i64"), [sym("shl"), 32768n, sym("b")]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n, 0n],
            [
              sym("while"),
              [sym("!="), sym("hd"), 0n],
              [
                sym("let"),
                [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]]],
                [sym("call-void"), "rt_pal_munmap_raw", sym("hd"), sym("sz")],
                [sym("set!"), sym("hd"), sym("nx")]
              ]
            ]
          ],
          [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_lib_free_sched",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [
            sym("warr"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0n]
          ],
          [
            sym("nw"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]
          ],
          [
            sym("tbl"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tbl_ptr"]], 0n]
          ],
          [
            sym("cold"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_cold_pages"]], 0n]
          ],
          [
            sym("pg"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_map_tab"]], 0n]
          ],
          [
            sym("slab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0n]
          ],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), sym("warr"), 0n],
          [
            sym("progn"),
            [
              sym("while"),
              [sym("<"), sym("i"), sym("nw")],
              [
                sym("let"),
                [
                  [
                    sym("h"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), sym("warr"), [sym("*"), sym("i"), 192n]]],
                      24n
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("h"), 0n],
                  [
                    sym("call-void"),
                    "rt_pal_munmap_raw",
                    sym("h"),
                    [sym("shl"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 8n], 1n], 4n]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [
              sym("call-void"),
              "rt_pal_munmap_raw",
              sym("warr"),
              [sym("and"), [sym("+"), [sym("*"), sym("nw"), 192n], 4095n], -4096n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("tbl"), 0n],
          [sym("call-void"), "rt_pal_munmap_raw", sym("tbl"), 2113536n]
        ],
        [
          sym("while"),
          [sym("!="), sym("cold"), 0n],
          [
            sym("let"),
            [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cold")], 0n]]],
            [sym("call-void"), "rt_pal_munmap_raw", sym("cold"), 4096n],
            [sym("set!"), sym("cold"), sym("nx")]
          ]
        ],
        [
          sym("while"),
          [sym("!="), sym("pg"), 0n],
          [
            sym("let"),
            [
              [sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 0n]],
              [sym("c"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8n]]
            ],
            [sym("set!"), sym("i"), 0n],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("c")],
              [
                sym("let"),
                [
                  [
                    sym("len"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pg"), [sym("shl"), sym("i"), 4n]]], 24n]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("=="), [sym("and"), sym("len"), [sym("shl"), 1n, 62n]], 0n],
                    [sym("!="), sym("slab"), 0n]
                  ],
                  [
                    sym("call-void"),
                    "rt_pal_munmap_raw",
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pg"), [sym("shl"), sym("i"), 4n]]], 16n],
                    [sym("and"), sym("len"), 4294967295n]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("call-void"), "rt_pal_munmap_raw", sym("pg"), 4096n],
            [sym("set!"), sym("pg"), sym("nx")]
          ]
        ],
        [
          sym("call-void"),
          "rt_acr_lib_drain_cap_list",
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_free"]], 0n]
        ],
        [
          sym("let"),
          [
            [
              sym("tab"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_tab"]], 0n]
            ]
          ],
          [sym("if"), [sym("!="), sym("tab"), 0n], [sym("call-void"), "rt_pal_munmap_raw", sym("tab"), 8192n]]
        ],
        [sym("call-void"), "rt_acr_msg_pool_drain"],
        [sym("call-void"), "rt_acr_old_pool_drain"],
        [sym("call-void"), "rt_acr_nur_pool_drain"],
        [sym("tailcall"), "rt_acr_lib_reset_sched"]
      ]
    ]
  ];
}

/** Return the --acr --lib lifecycle routines: allocator reset and the shutdown preconditions. */
// local
function xaAcrLibGateRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_lib_reset_sched",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("call-void"), "rt_acr_lib_zero_words", [sym("sym-addr"), "acr_cblk_free"], 32n],
      [sym("call-void"), "rt_acr_lib_zero_words", [sym("sym-addr"), "acr_cblk_batches"], 32n],
      [sym("call-void"), "rt_acr_lib_zero_words", [sym("sym-addr"), "acr_dimg_hints"], 64n],
      [sym("call-void"), "rt_acr_lib_zero_words", [sym("sym-addr"), "acr_sleep_bits"], 32n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_tab"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_n"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_map_tab"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tbl_ptr"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_desc_ptr"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_desc_end"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_desc_free"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_desc_batches"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_main_act"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_free"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_cur"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_end"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_batches"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_cold_pages"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_warm_count"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_growing"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_growing"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_act"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_trim_seen"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_trim_ns"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_act"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_trim_seen"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_trim_ns"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_free"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_ptr"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_end"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_batches"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_free"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_cur"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_batches"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n, 1024n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_glane_any"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_ptr"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_end"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_ptr"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_end"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_bytes"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_cap"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_spinner"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_free"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_cnt"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_stopping"]], 0n, 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_inited"]], 0n, 0n],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_acr_lib_precheck",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [
          sym("!="),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]], 0n],
          0n
        ],
        [sym("ret"), -1n]
      ],
      [
        sym("let"),
        [
          [sym("bk"), sym("i64"), [sym("sym-addr"), "rt_peer_buckets"]],
          [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
          [sym("b"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("b"), 256n],
          [
            sym("if"),
            [
              sym("!="),
              [
                sym("load-acq"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("bk"), [sym("shl"), sym("b"), 3n]]],
                0n
              ],
              0n
            ],
            [sym("ret"), -1n]
          ],
          [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 1000000n],
        [sym("set!"), sym("b"), 0n],
        [
          sym("while"),
          [
            sym("!="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n],
            0n
          ],
          [sym("if"), [sym(">="), sym("b"), 2000n], [sym("ret"), -1n]],
          [sym("sys-void"), sym("nanosleep"), sym("ts"), 0n],
          [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
        ],
        [sym("ret"), 0n]
      ]
    ]
  ];
}

/** Return the --acr --lib teardown driver, liveness probe, failed-init rollback and the alien_lib_shutdown gate. */
// local
function xaAcrLibShutdownRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_lib_teardown",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("!="), [sym("call"), "rt_acr_lib_precheck"], 0n], [sym("ret"), -1n]],
      [sym("if"), [sym("!="), [sym("call"), "rt_acr_lib_stop_threads"], 0n], [sym("ret"), -1n]],
      [sym("if"), [sym("!="), [sym("call"), "rt_lib_stop_threads"], 0n], [sym("ret"), -1n]],
      [sym("call-void"), "rt_acr_lib_free_reactor"],
      [sym("call-void"), "rt_acr_lib_free_sched"],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_acr_lib_live_p",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("bk"), sym("i64"), [sym("sym-addr"), "rt_peer_buckets"]], [sym("b"), sym("i64"), 0n]],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_n"]], 0n],
            0n
          ],
          [sym("ret"), 1n]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_inited"]], 0n],
            0n
          ],
          [sym("ret"), 1n]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n],
            0n
          ],
          [sym("ret"), 1n]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_ctrl_inited"]], 0n],
            0n
          ],
          [sym("ret"), 1n]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_inited"]], 0n],
            0n
          ],
          [sym("ret"), 1n]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_inited"]], 0n],
            0n
          ],
          [sym("ret"), 1n]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]], 0n],
            0n
          ],
          [sym("ret"), 1n]
        ],
        [
          sym("while"),
          [sym("<"), sym("b"), 256n],
          [
            sym("if"),
            [
              sym("!="),
              [
                sym("load-acq"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("bk"), [sym("shl"), sym("b"), 3n]]],
                0n
              ],
              0n
            ],
            [sym("ret"), 1n]
          ],
          [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_lib_init_rollback",
      [[sym("itc"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("acr-lib"),
          [sym("if"), [sym("!="), [sym("call"), "rt_acr_lib_teardown"], 0n], [sym("ret"), -3n]],
          [sym("if"), [sym("!="), sym("itc"), 0n], [sym("call-void"), "rt_lib_tc_free", sym("itc")]],
          [sym("call-void"), "rt_lib_release_globals"],
          [sym("ret"), -1n]
        ],
        [sym("portable"), [sym("ret"), -1n]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_lib_shutdown_poisoned",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, 4n],
      [sym("call-void"), "rt_lib_lock_release"],
      [
        sym("let"),
        [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_lib_teardown"]]],
        [sym("call-void"), "rt_lib_lock_acquire"],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, -3n],
        [sym("call-void"), "rt_lib_lock_release"],
        [sym("if"), [sym("!="), sym("rc"), 0n], [sym("ret"), -1n]],
        [sym("tailcall"), "rt_lib_shutdown"]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_lib_shutdown",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("acr-lib"),
          [sym("call-void"), "rt_lib_lock_acquire"],
          [
            sym("let"),
            [
              [
                sym("st"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n]
              ]
            ],
            [sym("if"), [sym("=="), sym("st"), -3n], [sym("tailcall"), "rt_acr_lib_shutdown_poisoned"]],
            [
              sym("if"),
              [sym("!="), sym("st"), 1n],
              [
                sym("let"),
                [[sym("live"), sym("i64"), [sym("call"), "rt_acr_lib_live_p"]]],
                [sym("call-void"), "rt_lib_lock_release"],
                [sym("if"), [sym("!="), sym("live"), 0n], [sym("ret"), -1n]],
                [sym("tailcall"), "rt_lib_shutdown"]
              ]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]], 0n],
                0n
              ],
              [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1n]]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, 3n],
            [sym("call-void"), "rt_lib_lock_release"]
          ],
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_acr_lib_precheck"], 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_lib_lock_acquire"],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, 1n],
              [sym("call-void"), "rt_lib_lock_release"],
              [sym("ret"), -1n]
            ]
          ],
          [sym("if"), [sym("!="), [sym("call"), "rt_acr_lib_teardown"], 0n], [sym("ret"), -1n]],
          [sym("call-void"), "rt_lib_lock_acquire"],
          [
            sym("if"),
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]], 0n],
              0n
            ],
            [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1n]]
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, -2n],
          [
            sym("call-ext-raw-void"),
            "pthread_key_delete",
            0n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
          ],
          [sym("call-void"), "rt_lib_release_globals"],
          [sym("call-void"), "rt_lib_lock_release"],
          [sym("ret"), 0n]
        ],
        [sym("portable"), [sym("tailcall"), "rt_lib_shutdown"]]
      ]
    ]
  ];
}

/** Return every --acr --lib teardown routine (shaken out of non-library builds, which never reference them). */
export function xaAcrLibForms(): unknown {
  return xaAppendFast(
    xaAcrLibThreadRoutines(),
    xaAppendFast(
      xaAcrLibStopRoutines(),
      xaAppendFast(
        xaAcrLibFreeReactorRoutines(),
        xaAppendFast(
          xaAcrLibFreeSchedRoutines(),
          xaAppendFast(xaAcrLibGateRoutines(), xaAcrLibShutdownRoutines())
        )
      )
    )
  );
}

/** Return the exact signature allowlist matching xa-acr-lib-forms. */
export function xaAcrLibExpectedSigs(): unknown {
  return [
    ["rt_acr_lib_spawn_tc", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_lib_thr_forget", null, null],
    ["rt_acr_lib_track", ["i64", "i64"], null],
    ["rt_acr_lib_bump_wake", ["i64"], null],
    ["rt_acr_lib_wake_all", null, null],
    ["rt_acr_lib_stop_threads", null, ["i64"]],
    ["rt_acr_lib_free_shards", ["i64", "i64"], null],
    ["rt_acr_lib_free_reactor", null, null],
    ["rt_acr_lib_zero_words", ["i64", "i64"], null],
    ["rt_acr_lib_drain_cap_list", ["i64"], null],
    ["rt_acr_lib_drain_old_mags", ["i64"], null],
    ["rt_acr_lib_drain_nur_mags", ["i64"], null],
    ["rt_acr_lib_free_sched", null, null],
    ["rt_acr_lib_reset_sched", null, null],
    ["rt_acr_lib_precheck", null, ["i64"]],
    ["rt_acr_lib_teardown", null, ["i64"]],
    ["rt_acr_lib_live_p", null, ["i64"]],
    ["rt_acr_lib_init_rollback", ["i64"], ["i64"]],
    ["rt_acr_lib_shutdown_poisoned", null, ["i64"]],
    ["rt_acr_lib_shutdown", null, ["i64"]]
  ];
}

/** Object td: x86-64-linux and aarch64-linux ACR objects use the tc-r15/pthread runtime; library objects lead with "acr-lib". */
export function xaAcrLibTd(td: unknown, libP: unknown): unknown {
  const td0 = ((al_truthy(xaTgtLinuxP(td)) && al_truthy(xaTgtX64P(td))) ? xaTgtLookup("x86-64-linux-android") : ((al_truthy(libP) && al_truthy(xaTgtLinuxP(td))) ? xaTgtLookup("aarch64-linux-android") : td));
  if ((!al_truthy(libP))) {
    return td0;
  } else {
    return [
      nth(0n, td0),
      nth(1n, td0),
      nth(2n, td0),
      nth(3n, td0),
      nth(4n, td0),
      nth(5n, td0),
      nth(6n, td0),
      cons("acr-lib", xaTgtImplChain(td0))
    ];
  }
}

/** Optional-routine shake roots of a library: the shutdown gate, the failed-init rollback and the joinable spawn wrapper. */
export function xaAcrLibUserRefs(libP: unknown, refs: unknown): unknown {
  if (al_truthy(libP)) {
    return cons("rt_acr_lib_shutdown", cons("rt_acr_lib_init_rollback", cons("rt_acr_lib_spawn_tc", refs)));
  } else {
    return refs;
  }
}

/**
 * Library stock-runtime label map: adds the optional rt_acr_lib_init_rollback label from lbls so the acr-lib arm of the
 * stock rt_lib_init_rollback reaches it (an added key, so no stock routine is renamed).
 */
export function xaAcrLibRtLbls(libP: unknown, lbls: unknown, rtLbls: unknown): unknown {
  const h = (al_truthy(libP) ? (lbls.get("rt_acr_lib_init_rollback") ?? null) : null);
  if ((h === null)) {
    return rtLbls;
  } else {
    return xaSbPut("rt_acr_lib_init_rollback", h, rtLbls);
  }
}

/** Add ACR GC and preemption slow-path roots to the optional runtime shake root list. */
export function xaAcrAddCoreOptRoots(preemptP: unknown, refs: unknown): unknown {
  return cons("rt_acr_gc_run", (al_truthy(preemptP) ? cons("rt_acr_poll_slow", refs) : refs));
}

/** Library ACR label map: ACR calls of rt_pal_thread_spawn_tc start recorded joinable threads via rt_acr_lib_spawn_tc. */
export function xaAcrLibLbls(libP: unknown, lbls: unknown): unknown {
  if (al_truthy(libP)) {
    return xaSbPut("rt_pal_thread_spawn_tc", ["rt_acr_lib_spawn_tc", null, 4n], lbls);
  } else {
    return lbls;
  }
}

/** Every ACR builtin-closure label mapping (runtime, dirty I/O, reactor, par) over fn-lbl-map. */
export function xaAcrAllBcloFnLbls(fnLblMap: unknown): unknown {
  return xaAcrParBcloFnLbls(xaAcrReactorBcloFnLbls(xaAcrDioBcloFnLbls(xaAcrRtBcloFnLbls(fnLblMap))));
}

/**
 * Compile user AIR-L functions to peepholed x86-64 IR lists for target td (tc-r15 register target), verifying the
 * post-RA preemption CFG when preempt-p is set. Returns (list cmod irs-rev max-frame-bytes).
 */
// local
function xaAcrX64ObjCompileUser(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, preemptP: unknown, raTgt: unknown, td: unknown, irs: unknown, mf: unknown): unknown {
  if ((funcs === null)) {
    return [cmod, irs, mf];
  } else {
    const afn = head(funcs);
    const oldData = xaCmodXcmdata(cmod);
    const res = xaBeX64CompileFnTd(afn, fnLblMap, dataMap, cmod, null, null, raTgt, td);
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const newCmod = nth(1n, payload);
      const ir0 = xaPeepholeForMod(nth(0n, payload), newCmod);
      const ir = (al_truthy(preemptP) ? xaAcrInlinePollX64(ir0, xaAirFnName(afn), true) : ir0);
      const jtblMap = (
        al_truthy(preemptP)
          ? xaAcrExtractJtbls(xaCmodXcmdata(newCmod), oldData, null, new Map())
          : null
      );
      xaAcrCVerifyUserIr(xaAirFnName(afn), ir, jtblMap, preemptP, true);
      return xaAcrX64ObjCompileUser(tail(funcs), fnLblMap, dataMap, xaCmodUpd(newCmod, _code, null), preemptP, raTgt, td, cons(ir, irs), xaAcrCMaxFrame(mf, ir));
    }
  }
}

/**
 * Point the tc-r15 x86-64 `<pfx>alien_lib_shutdown` lifecycle wrapper (jmp, op 7) at rt_acr_lib_shutdown, which
 * stops and joins every ACR thread before the stock teardown (or fails closed with -1).
 */
export function xaAcrLibShutdownGateX64(ir: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else if (al_equal(head(ir), [7n, "rt_lib_shutdown"])) {
    return xaAcrLibShutdownGateX64(tail(ir), cons([7n, "rt_acr_lib_shutdown"], acc));
  } else {
    return xaAcrLibShutdownGateX64(tail(ir), cons(head(ir), acc));
  }
}

/** Emit x86-64 CRC32C, AVX2-detect, and SHA-NI trampolines only when referenced by rt-mod, opt-fns, or user-lfuncs. */
// local
function xaAcrX64ShaniTrampIr(t2: unknown, rtMod: unknown, optFns: unknown, userLfuncs: unknown): unknown {
  const refs = xaAirRtShakeScanModFns(
    xaAirModFuncs(rtMod),
    xaAirRtShakeScanModFns(optFns, xaAirRtShakeScanModFns(userLfuncs, null))
  );
  const t2b = ((!(xaAirRtInListP("rt_crc32c_hw", refs) === null)) ? xaRtCrc32cHwOnto(t2) : t2);
  const t2c0 = (
    ((!(xaAirRtInListP("rt_x64_detect_avx2_fma", refs) === null)) ||
      (!(xaAirRtInListP("rt_x64_detect_avx512vl_dq", refs) === null)))
      ? xaRtX64DetectAvx2Onto(t2b)
      : t2b
  );
  const t2c = (
    ((!(xaAirRtInListP("rt_x64_detect_sse41", refs) === null)) ||
      (!(xaAirRtInListP("rt_x64_detect_sha_ni", refs) === null)))
      ? xaRtX64DetectSse41Onto(t2c0)
      : t2c0
  );
  if (((!(xaAirRtInListP("rt_sha256_blocks_shani", refs) === null)) ||
    (!(xaAirRtInListP("rt_sha1_blocks_shani", refs) === null)))) {
    return xaAirM4bTrampShaniOnlyIr(t2c);
  } else {
    return t2c;
  }
}

/** Append needed x86-64 SysV crypto/BMI2 HW leaves onto ACR object trampoline IR based on `rt-mod` routine names. */
// local
function xaAcrX64AppendHwLeaves(base: unknown, rtMod: unknown): unknown {
  const rtNames = xaAirRtFnNamesMap(xaAirModFuncs(rtMod), new Map());
  const b1 = (al_truthy(xaRtAeadNeededP(rtNames)) ? xaAppendFast(base, xaRtAeadX64Ir()) : base);
  const b2 = (al_truthy(xaRtEccNeededP(rtNames)) ? xaAppendFast(b1, xaRtEccX64Ir()) : b1);
  const b3 = (al_truthy(xaRtModexpNeededP(rtNames)) ? xaAppendFast(b2, xaRtModexpX64Ir()) : b2);
  if (al_truthy(xaRtFfiBmi2NeededP(rtNames))) {
    return xaAppendFast(b3, xaRtFfiBmi2X64Ir());
  } else {
    return b3;
  }
}

/** Resolve an x86-64 ACR .o target: Linux and Android x86-64 both use the tc-r15 pthread runtime (zero %gs conflicts). */
// local
function xaAcrX64ObjTd(td0: unknown, libP: unknown): unknown {
  const base = (
    (al_truthy(xaTgtLinuxP(td0)) && al_truthy(xaTgtX64P(td0)))
      ? xaTgtLookup("x86-64-linux-android")
      : td0
  );
  return xaAcrLibTd(base, libP);
}

/**
 * Compile user Alien forms with the x86-64 ACR runtime into a relocatable ELF64 .o for x86-64-linux-android: tc-r15
 * TC register (zero %gs / FSGSBASE / arch_prctl), the Linux epoll reactor over raw syscalls, every scheduler,
 * reactor, dirty-I/O and node thread started by Bionic pthread_create through the machine-level tc-r15 trampoline.
 * Mirrors xa-acr-compile-a64-obj-td (optional routine shaking, post-RA CFG checks, acr_max_frame patch) and
 * xa-obj-finish-x64 (object layout, .bss split); nursery-bytes sizes the main TC nursery of an executable.
 */
/** @caps (!jit !io !try) */
export function xaAcrCompileX64ObjTd(forms: unknown, td: unknown, o2P: unknown, preemptP: unknown, libP: unknown, libPfx: unknown, nurseryBytes: unknown): unknown {
  return xaAcrCompileX64ObjTdFpc(forms, td, o2P, preemptP, libP, libPfx, nurseryBytes, null);
}

/** `xa-acr-compile-x64-obj-td` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback). */
/** @caps (!jit !io !try) */
export function xaAcrCompileX64ObjTdFpc(forms: unknown, td: unknown, o2P: unknown, preemptP: unknown, libP: unknown, libPfx: unknown, nurseryBytes: unknown, fpContract: unknown): unknown {
  const td0 = (stringp(td) ? xaTgtLookup(td) : td);
  const _tchk = (
    (td0 === null)
      ? (() => { throw new Error(("acr-compile-x64-obj: unknown target: " + al_str(td))); })()
      : true
  );
  const td1 = xaAcrX64ObjTd(td0, libP);
  const _achk = (
    (al_truthy(xaTgtX64P(td1)) && al_truthy(xaTgtAndroidP(td1)))
      ? true
      : (() => { throw new Error(("acr-compile-x64-obj: not an x86-64 Linux or Android target: " + al_str(td))); })()
  );
  const pfx = (stringp(libPfx) ? libPfx : "");
  const s1 = xaAirM4bStage1UserMtFpc(
    forms,
    "all",
    true,
    true,
    o2P,
    xaMtOptsMkCli(td1, true, libP, pfx, null, null, null),
    preemptP,
    fpContract
  );
  const topFn = nth(0n, s1);
  const fnLblMap0 = nth(1n, s1);
  const cmod0b = nth(2n, s1);
  const dataMap = nth(3n, s1);
  const lmod0 = nth(4n, s1);
  const usesJitP = nth(5n, s1);
  const bcloRefs0 = nth(6n, s1);
  if (al_truthy(usesJitP)) {
    throw new Error("acr-compile-x64-obj: JIT-host compilation is not supported by the ACR runtime");
  } else {
    const passRes = xaAcrAuditAndRewriteMod(lmod0, cmod0b, bcloRefs0, preemptP);
    const lmod1 = nth(0n, passRes);
    const bcloRefs1 = nth(1n, passRes);
    const fnLblMap = xaAcrAllBcloFnLbls(fnLblMap0);
    const man = xaAcrCFullManifestR15(true);
    const manifest = xaAcrPrepareManifest(man);
    const stockRaw = tail(manifest);
    const vr = head(manifest);
    if ((!al_truthy(xaAcrOkP(vr)))) {
      throw new Error(tail(vr));
    } else if ((!(xaAcrManBridgeMap(man) === null))) {
      throw new Error("acr-compile-x64-obj: unexpected bridge-map in bundled ACR runtime manifest");
    } else {
      const vv = tail(vr);
      const optData = nth(0n, vv);
      const optRforms0 = nth(1n, vv);
      const optSigs = nth(2n, vv);
      const optLbls = nth(3n, vv);
      const asmNorm = nth(4n, vv);
      const dataNorm0 = nth(5n, vv);
      const userLfuncs = xaAirModFuncs(lmod1);
      const uRefs0 = xaAirRtShakeScanModFns(userLfuncs, null);
      const optUserRefs = xaAcrLibUserRefs(libP, xaAcrAddCoreOptRoots(preemptP, ((bcloRefs1 === null) ? uRefs0 : xaRevPrepend(bcloRefs1, uRefs0))));
      const asmOptRefs = xaAcrScanX64AsmRefs(asmNorm, null);
      const shaken = xaAcrShakeOptBundle(optRforms0, dataNorm0, asmOptRefs, optUserRefs, fnLblMap, td1);
      const optRforms = nth(0n, shaken);
      const dataNorm = nth(1n, shaken);
      const mergedSigs = xaAcrMergeMap(optSigs, nth(2n, stockRaw));
      const mergedLbls = xaAcrLibLbls(libP, xaAcrMergeMap(optLbls, nth(3n, stockRaw)));
      const optFns0 = xaAirRtLowerRoutines(optRforms, td1, mergedSigs);
      const optFns = xaAirLFixEffectsOpts(optFns0, true);
      const _asmOk = xaAcrCCheckAsmCalls(optFns, xaAcrManAsmRoots(man));
      const optLmod = xaAirMkMod(xaAcrManName(man), optData, optFns, ["privileged"]);
      const ver = xaAcrVerifyModPar(optLmod, true);
      const _ver = (
        (nth(0n, ver) === null)
          ? (() => { throw new Error(("acr-compile-x64-obj: optional AIR verification failed: " + xaBeX64JoinErrs(nth(1n, ver)))); })()
          : true
      );
      const raTgt = xaAirRaTargetForX64Td(td1);
      const cmod0p = xaAirPreinternDataLoop(xaAirModData(lmod1), cmod0b);
      const ur = xaAcrX64ObjCompileUser(userLfuncs, fnLblMap, dataMap, cmod0p, preemptP, raTgt, td1, null, 0n);
      const cmod0c = nth(0n, ur);
      const uIrs = reverse(nth(1n, ur));
      const mf = nth(2n, ur);
      const bcloTbl = xaAirRtBcloTable();
      const bcloRefs2 = xaAirM4bMergeBclos(bcloRefs1, xaAirRtCollectBcloRefs(optLmod, cmod0c));
      const bcloFlbls = xaBeA64CollectBcloFlbls(bcloRefs2, bcloTbl, null);
      const uRefs1 = xaAirRtShakeScanModFns(optFns, uRefs0);
      const asmRefs = xaAcrRtStockAsmRefs();
      const uRefs = ((asmRefs === null) ? uRefs1 : xaAppendFast(asmRefs, uRefs1));
      const ffi = xaCmodFfi(cmod0b);
      const exts = (pairp(ffi) ? head(ffi) : null);
      const exps = (pairp(ffi) ? tail(ffi) : null);
      const cbs = xaFfiCollectCallbacks(cmod0b);
      const hasFfi = (al_bool((!(exps === null))) || (al_bool((!(exts === null))) || al_bool((!(cbs === null)))));
      const extraRoots = xaAppendFast(
        (al_truthy(libP) ? xaFfiEbRtRoots() : null),
        xaAppendFast(uRefs, xaObjRtRootsFor(cmod0c, libP, hasFfi, bcloFlbls))
      );
      const rtPr = xaAirRtShakenModAndLblMapOpts(td1, null, extraRoots, null);
      const rtMod = head(rtPr);
      const rtLblMap = xaAcrLibRtLbls(libP, mergedLbls, tail(rtPr));
      const bcloRefs3 = xaAirM4bMergeBclos(bcloRefs2, xaAirRtCollectBcloRefs(rtMod, cmod0c));
      const rtModData = xaAirModData(rtMod);
      const rtDm = xaAirBuildDataMapLoop(rtModData, new Map());
      const cmod0r = xaAirPreinternDataLoop(rtModData, cmod0c);
      const pswap = xaObjX64AndroidPthreadSwap(true, xaAirModFuncs(rtMod));
      const rr = xaObjX64CompileRtTd(head(pswap), rtLblMap, rtDm, cmod0r, raTgt, td1);
      const cmod1 = head(rr);
      const rtIrs = tail(rr);
      const optDm = xaAirBuildDataMapLoop(optData, new Map());
      const cmod1p = xaAirPreinternDataLoop(optData, cmod1);
      const or1 = xaObjX64CompileFnsTd(optFns, mergedLbls, optDm, cmod1p, raTgt, td1, null);
      const cmod2 = head(or1);
      const optIrs = tail(or1);
      const ipr = xaObjX64InitProgramIrOpts(cmod2, topFn, true);
      const modf = head(ipr);
      const initIr = tail(ipr);
      const bcloRefs = xaAirM4bMergeBclos(bcloRefs3, xaAirRtCollectBcloRefs(null, modf));
      const t0 = xaAirM4bTrampCloIrOpts(null, true);
      const t1 = xaAirM4bTrampTryUnwindIrTd(t0, true, (al_truthy(libP) ? libP : hasFfi));
      const t2 = xaAirM4bTrampParSbIrTd(t1, true, true);
      const t3 = xaAcrX64ShaniTrampIr(t2, rtMod, optFns, userLfuncs);
      const trampIr = xaAcrX64AppendHwLeaves(xaAppendFast(xaAcrCGcRunGateX64(reverse(t3), null, null), tail(pswap)), rtMod);
      const expIr = xaBeX64EmitExportCTrampsTd(exps, pfx, td1, fnLblMap, libP, userLfuncs, uIrs);
      const cbIr = xaBeX64EmitCallbackTramps(xaObjNormCbsForX64Loop(cbs, null), td1, fnLblMap);
      const saP = xaObjSaAnchorP(libP, exps, cbs);
      const cbEnterIr = (al_truthy(saP) ? xaObjX64StandaloneCbEnterIr(true) : null);
      const mainIr0 = (al_truthy(libP) ? null : xaBeX64EmitX64CMainTd(xaObjPickEntryLbl(fnLblMap), td1, nurseryBytes));
      const entryIr = (al_truthy(libP) ? xaAcrLibShutdownGateX64(xaBeX64EmitLibLifecycleWrappersTd(pfx, td1), null) : (al_truthy(saP) ? xaObjX64SaAnchorMain(mainIr0, true) : mainIr0));
      const codeAll = xaObjFlattenIrsRev(
        [
          entryIr,
          cbEnterIr,
          expIr,
          cbIr,
          trampIr,
          asmNorm,
          xaObjFlattenIrsRev(rtIrs, null),
          xaObjFlattenIrsRev(optIrs, null),
          xaObjFlattenIrsRev(uIrs, null),
          initIr
        ],
        null
      );
      const rtSplit = xaRtBssSplit(xaAppendFast(xaAirM4bRtDataOpts(bcloRefs, null), xaAirM4bRtDataPalFor(td1)), 0n, 49n);
      const rtBssLabels = tail(tail(rtSplit));
      const dataSplit = xaAcrUringSplitData(dataNorm);
      const acrData = cons([xaOpId("align8")], xaAcrCPatchMaxFrame(head(dataSplit), ((mf > 4096n) ? mf : 4096n), null));
      const udata0 = xaBuildUserData(modf);
      const udata = xaAppendFast(
        (al_truthy(saP) ? xaAppendFast(udata0, xaObjX64SaAnchorData()) : udata0),
        tail(dataSplit)
      );
      const ncode = xaNormInsts(codeAll);
      const ndata = xaNormInsts(xaAppendFast(head(rtSplit), xaAppendFast(acrData, udata)));
      const watch = xaObjStrSetLoop(
        (al_truthy(libP) ? xaFfiLifecycleNamesForTgt(pfx, td1) : ["main"]),
        xaObjStrSetLoop(xaObjExportCSyms(exps, null), new Map())
      );
      const _dup = xaObjX64CheckDupLabels(ndata, watch, xaObjX64CheckDupLabels(ncode, watch, new Map()));
      const defM = (() => {
        const __th_1 = mapPut(new Map(), "xa_bss_base", true);
        const __th_2 = xaRtBssBindLabels(rtBssLabels, 0n, __th_1);
        const __th_3 = xaObjX64CollectDefs(ncode, __th_2);
        return xaObjX64CollectDefs(ndata, __th_3);
      })();
      const _xcol = xaObjCheckExternCollisions(exts, defM);
      const extSyms = xaObjX64CollectExts(ncode, defM, new Map(), null);
      const acrExts = xaAirRtPalExtNamesLoop(optRforms0, null);
      const _xchk = xaObjCheckExts(extSyms, xaObjStrSetLoop(acrExts, xaObjAllowedExtsTd(exts, td1)));
      const expCsyms = xaObjExportCSyms(exps, null);
      const gdefs = (
        al_truthy(libP)
          ? xaAppendFast(xaFfiLifecycleNamesForTgt(pfx, td1), expCsyms)
          : cons("main", expCsyms)
      );
      return cons(
        xaObjElfEmit(
          xaEmitX64ObjBundleOpts(
            ncode,
            ndata,
            head(tail(rtSplit)),
            gdefs,
            extSyms,
            [
              cons(sym("lib-p"), libP),
              cons(sym("lib-pfx"), pfx),
              cons(sym("rt-bss-labels"), rtBssLabels),
              cons(sym("tc-r15"), true),
              cons(sym("win64"), null),
              cons(sym("target"), td1)
            ]
          )
        ),
        ffi
      );
    }
  }
}

/**
 * CLI entrypoint compiling an x86-64 Android ACR source file to a relocatable ELF64 .o (tc-r15, epoll reactor,
 * Bionic pthreads); --gc-size sets the executable's main nursery.
 */
/** @caps (!io !fs !try !jit) */
export function xaAcrCompileX64ObjCli(): unknown {
  const av = xaObjCliAfterDd(sysArgv());
  const defaults = mapPut(mapPut(new Map(), "target", "x86-64-linux-android"), "lib-prefix", "");
  const opts = xaObjCliParse(av, defaults);
  const tgt = (opts.get("target") ?? null);
  const outObj = (opts.get("out-obj") ?? null);
  const filePath = (opts.get("file") ?? null);
  const libP = al_bool((!((opts.get("lib") ?? null) === null)));
  const libPfx = (opts.get("lib-prefix") ?? null);
  const o2 = (opts.get("o2") ?? null);
  const _chk1 = (
    (stringp(outObj) && (al_len(outObj) > 0n))
      ? true
      : (() => { throw new Error("xa-acr-compile-x64-obj-cli: missing --out-obj <path.o>"); })()
  );
  const _chk2 = (
    (stringp(filePath) && (al_len(filePath) > 0n))
      ? true
      : (() => { throw new Error("xa-acr-compile-x64-obj-cli: missing --file <path.aln>"); })()
  );
  const _chk3 = (
    (!((opts.get("lib-tc") ?? null) === null))
      ? (() => { throw new Error(("Target error: --acr cannot be combined with --lib-tc=" + (opts.get("lib-tc") ?? null))); })()
      : true
  );
  const _chk3w = (
    al_truthy((opts.get("win64-leaf-tier2") ?? null))
      ? (() => { throw new Error("Target error: --acr cannot be combined with --win64-leaf-tier2"); })()
      : true
  );
  const forms = xaObjReadFormsLoop([filePath], null);
  return xaAcrObjWriteOutputs(opts, outObj, xaAcrCompileX64ObjTdFpc(forms, tgt, o2, true, libP, libPfx, xaObjMainNurseryBytesTd((opts.get("gc-size") ?? null), xaTgtLookup(tgt)), (opts.get("fp-contract") ?? null)));
}

/** Write an ACR object result (bytes . ffi) plus the optional --emit-header / --emit-modulemap outputs; returns out-obj. */
/** @caps (!io !fs !try) */
export function xaAcrObjWriteOutputs(opts: unknown, outObj: unknown, res: unknown): unknown {
  const hdr = (opts.get("emit-header") ?? null);
  const mm = (opts.get("emit-modulemap") ?? null);
  const hasHdr = (stringp(hdr) && al_bool((al_len(hdr) > 0n)));
  const hasMm = (stringp(mm) && al_bool((al_len(mm) > 0n)));
  const ffi = tail(res);
  const pfx = (stringp((opts.get("lib-prefix") ?? null)) ? (opts.get("lib-prefix") ?? null) : "");
  const _mchk = (
    (al_truthy(hasMm) && (!al_truthy(hasHdr)))
      ? (() => { throw new Error("acr-compile-obj: --emit-modulemap requires --emit-header <path>"); })()
      : true
  );
  const hdrText = (
    al_truthy(hasHdr)
      ? xaFfiEmitHeaderExt((pairp(ffi) ? tail(ffi) : null), (pairp(ffi) ? head(ffi) : null), pfx)
      : null
  );
  const mmText = (
    al_truthy(hasMm)
      ? xaFfiEmitModulemap(xaObjModmapName(pfx, hdr), xaObjModmapHdrRef(mm, hdr, xaObjSafeCwd()))
      : null
  );
  if (al_truthy(hasHdr)) {
    xaObjCheckOutPathSafe(hdr, "--emit-header");
  } else {
    true;
  }
  if (al_truthy(hasMm)) {
    xaObjCheckOutPathSafe(mm, "--emit-modulemap");
  } else {
    true;
  }
  xaObjCheckOutPathSafe(outObj, "--out-obj");
  if (al_truthy(hasHdr)) {
    writeFile(hdr, hdrText);
  }
  if (al_truthy(hasMm)) {
    writeFile(mm, mmText);
  }
  xaObjWriteFile(outObj, head(res));
  return outObj;
}

/** Compile user Alien forms with the preemptive ACR green-actor runtime at -O1 into a packed ELF64. */
/** @caps (!jit !io !try) */
export function xaAcrCompileElfPacked(forms: unknown): unknown {
  return xaAcrCompileUserForms(forms, null, true, "all", null, null);
}

/** Compile user Alien forms with the preemptive ACR green-actor runtime at -O2 into a packed ELF64. */
/** @caps (!jit !io !try) */
export function xaAcrCompileElfO2Packed(forms: unknown): unknown {
  return xaAcrCompileUserForms(forms, true, true, "all", null, null);
}

/** Compile user Alien forms with the cooperative (no-preempt ablation) ACR runtime at -O1 into a packed ELF64. */
/** @caps (!jit !io !try) */
export function xaAcrCompileElfCoopPacked(forms: unknown): unknown {
  return xaAcrCompileUserForms(forms, null, null, "all", null, null);
}

/**
 * Options entry of the x86-64 ACR ELF build (the CLI uses it for `--caps`, `--check-contracts` and `-g`): `-O2`
 * (o2-p), preemption (nil for `--acr-coop`), `--acr-rt-qos` stamping, the capability spec (nil means "all"),
 * contract checks, and the `-g` source description of `xa-dwarf-elf-from-capture` (nil: packed image, else ELF bytes).
 */
/** @caps (!jit !io !fs-ro !try) */
export function xaAcrCompileElfOpts(forms: unknown, o2P: unknown, preemptP: unknown, rtQosP: unknown, capsStr: unknown, contracts: unknown, dbg: unknown): unknown {
  const r = xaAcrCompileUserForms((al_truthy(rtQosP) ? xaAcrRtQosStampForms(forms) : forms), o2P, preemptP, (stringp(capsStr) ? capsStr : "all"), contracts, ((dbg === null) ? null : xaDwsCtx(nth(1n, dbg))));
  if ((dbg === null)) {
    return r;
  } else if ((vecp(r) && al_eq(al_at(r, 0n), sym("xa-dwarf-capture")))) {
    return xaDwarfElfFromCapture(r, dbg, null);
  } else {
    throw new Error("-g: internal error: the ACR x86-64 pipeline dropped the debug-info request");
  }
}

/** Print one self-test result line cleanly regardless of whether the check returned a string or value. */
// local
/** @caps !io */
function xaAcrCShowSelftest(res: unknown): unknown {
  return print((stringp(res) ? res : al_str(res)));
}

/** True when the quad right after (label lbl) in normalized .data xs holds exactly v. */
export function xaAcrCQuadAfterP(xs: unknown, lbl: unknown, v: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return null;
  } else if ((al_equal(head(head(xs)), 0n) && al_equal(nth(1n, head(xs)), lbl))) {
    return (al_equal(head(head(tail(xs))), 46n) && al_equal(nth(1n, head(tail(xs))), v));
  } else {
    return xaAcrCQuadAfterP(tail(xs), lbl, v);
  }
}

/**
 * Self-test the green-stack frame accounting behind the guard margin: pushes, `sub rsp, +k`, `add rsp, -k`,
 * `lea rsp, [rsp - k]`, `and rsp`, ignoring positive stack restores, running max, and fail-closed .data patching.
 */
/** @caps (!try) */
export function xaAcrSelftestFrameGuard(): unknown {
  const ir = [
    [0n, "xfn_fg"],
    [70n, 11n, 504n],
    [22n, 4n, 11n],
    [5n, "be", "rt_sb_stack_err"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 3n],
    [18n, 3n],
    [20n, 7n],
    [12n, 4n, 4096n],
    [11n, 4n, -64n],
    [11n, 4n, 64n],
    [14n, 4n, 4n, -128n],
    [14n, 4n, 4n, 128n],
    [31n, 4n, -16n],
    [9n, "rt_acr_poll"],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const fb = xaAcrCFrameBytes(ir, 8n);
  const mf = xaAcrCMaxFrame(xaAcrCMaxFrame(0n, ir), [[21n]]);
  const dn = xaNormInsts(xaAcrRtDataIr());
  const pd = xaAcrCPatchMaxFrame(dn, 12345n, null);
  const miss = xaTry(
    (() => {
      return xaAcrCPatchMaxFrame([[0n, "acr_other"], [46n, 0n]], 1n, null);
    })
  );
  if ((!(al_equal(fb, 4344n)))) {
    throw new Error(("acr-frame-guard-selftest: frame bytes " + al_str(fb) + " != 4344"));
  } else if ((!(al_equal(mf, 4344n)))) {
    throw new Error(("acr-frame-guard-selftest: max frame " + al_str(mf) + " != 4344"));
  } else if ((!(al_truthy(xaAcrCQuadAfterP(pd, "acr_max_frame", 12345n))))) {
    throw new Error("acr-frame-guard-selftest: acr_max_frame was not patched");
  } else if ((!(al_equal(xaListLen(pd), xaListLen(dn))))) {
    throw new Error("acr-frame-guard-selftest: patch changed the .data length");
  } else if ((vecp(miss) && al_eq(al_at(miss, 0n), sym("ok")))) {
    throw new Error("acr-frame-guard-selftest: missing acr_max_frame label accepted");
  } else {
    return "acr-frame-guard-selftest ok (frame=4344, patch + fail-closed)";
  }
}

/**
 * True when normalized x86-64 IR contains a raw byte run starting with the GS segment prefix (0x65, the GS poll) or
 * FSGSBASE, or a `syscall` right after `mov eax, n` for n in nums.
 */
// local
function xaAcrX64IrBadAndroidP(ir: unknown, nums: unknown, prev: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if (al_truthy((() => {
    const ins = head(ir);
    return (
      al_bool((head(ins) === xaOpId("ascii"))) &&
      (
        stringp(nth(1n, ins)) &&
        (
          al_bool((al_len(nth(1n, ins)) > 0n)) &&
          (
            al_bool((al_at(nth(1n, ins), 0n) === 101n)) ||
            (
              al_bool((al_len(nth(1n, ins)) > 3n)) &&
              (
                al_bool((al_at(nth(1n, ins), 0n) === 243n)) &&
                (al_bool((al_at(nth(1n, ins), 2n) === 15n)) && al_bool((al_at(nth(1n, ins), 3n) === 174n)))
              )
            )
          )
        )
      )
    );
  })())) {
    return true;
  } else if (((head(head(ir)) === xaOpId("syscall")) &&
    pairp(prev) &&
    (head(prev) === xaOpId("mov-ri")) &&
    al_equal(nth(1n, prev), 0n) &&
    (!(member(nth(2n, prev), nums) === null)))) {
    return true;
  } else {
    return xaAcrX64IrBadAndroidP(tail(ir), nums, head(ir));
  }
}

/**
 * Self-test the x86-64 Android (tc-r15) ACR manifest: it validates, its handwritten IR has zero %gs / FSGSBASE bytes
 * and zero arch_prctl / clone / clone3 / io_uring / epoll_pwait2 syscalls, and the Linux manifest keeps the GS poll.
 */
/** @caps (!jit !io !try) */
export function xaAcrSelftestX64Android(): unknown {
  const man = xaAcrCFullManifestR15(true);
  const vr = xaAcrValidateManifest(man);
  const asmR15 = xaNormInsts(xaAcrManExtraAsmIr(man));
  const asmLnx = xaNormInsts(xaAcrManExtraAsmIr(xaAcrCFullManifest()));
  if ((!al_truthy(xaAcrOkP(vr)))) {
    throw new Error(("acr-x64-android-selftest: manifest failed: " + tail(vr)));
  } else if (al_truthy(xaAcrX64IrBadAndroidP(asmR15, [158n, 56n, 435n, 425n, 426n, 427n, 441n], null))) {
    throw new Error("acr-x64-android-selftest: tc-r15 ACR IR touches %gs/FSGSBASE or issues a seccomp-blocked syscall");
  } else if ((!(al_truthy(xaAcrX64IrBadAndroidP(asmLnx, [158n], null))))) {
    throw new Error("acr-x64-android-selftest: Linux ACR IR lost its GS poll / ARCH_SET_GS fallback (detector broken)");
  } else {
    return "acr-x64-android-selftest ok (tc-r15 switch + poll, zero %gs / arch_prctl / blocked syscalls)";
  }
}

/** True when nested S-expression `form` contains a sublist equal to `needle` (bounded worklist scan, Stage-0 safe). */
// local
function xaAcrCFormHasSubP(wl: unknown, needle: unknown): unknown {
  if ((wl === null)) {
    return null;
  } else if (al_equal(head(wl), needle)) {
    return true;
  } else if (pairp(head(wl))) {
    return xaAcrCFormHasSubP(cons(head(head(wl)), cons(tail(head(wl)), tail(wl))), needle);
  } else {
    return xaAcrCFormHasSubP(tail(wl), needle);
  }
}

/** Find named `(routine name ...)` form in `forms`, or nil. */
// local
function xaAcrCFindRoutine(forms: unknown, name: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) &&
    al_equal(al_str(head(head(forms))), "routine") &&
    al_equal(nth(1n, head(forms)), name))) {
    return head(forms);
  } else {
    return xaAcrCFindRoutine(tail(forms), name);
  }
}

/** Verify rt_acr_spawn and rt_acr_deliver_msg preserve the ql <= 2 Dekker StoreLoad + napping-peer wake trigger. */
// local
function xaAcrCCheckDekkerPeerWake(): unknown {
  const rforms = xaAcrManRtForms(xaAcrRtManifest());
  const sp = xaAcrCFindRoutine(rforms, "rt_acr_spawn_enqueue");
  const dl = xaAcrCFindRoutine(rforms, "rt_acr_deliver_msg");
  const qlPat = [sym("<="), sym("ql"), 2n];
  if ((!((!(sp === null)) &&
    (!(dl === null)) &&
    al_truthy(xaAcrCFormHasSubP([sp], qlPat)) &&
    al_truthy(xaAcrCFormHasSubP([dl], qlPat))))) {
    throw new Error("acr-selftest: rt_acr_spawn_enqueue or rt_acr_deliver_msg missing (<= ql 2) Dekker/napping-peer wake gate");
  } else {
    return true;
  }
}

/**
 * Run all ACR compiler self-tests (manifest validation, ASM signatures, runtime, dirty-io, reactor, pass,
 * par, green-stack frame-guard accounting, opt-in soft-real-time QoS, and the x86-64 Android tc-r15 manifest).
 */
/** @caps (!jit !io !try) */
export function xaAcrSelftestAll(): unknown {
  const _dk = xaAcrCCheckDekkerPeerWake();
  const r1 = xaAcrSelftestManifest();
  const _1 = xaAcrCShowSelftest(r1);
  const r2 = xaAcrSelftestAsmSignature();
  const _2 = xaAcrCShowSelftest(r2);
  const r3 = xaAcrSelftestRuntime();
  const _3 = xaAcrCShowSelftest(r3);
  const r4 = xaAcrSelftestDirtyIo();
  const _4 = xaAcrCShowSelftest(r4);
  const r5 = xaAcrSelftestReactor();
  const _5 = xaAcrCShowSelftest(r5);
  const r6 = xaAcrSelftestPass();
  const _6 = xaAcrCShowSelftest(r6);
  const r7 = xaAcrSelftestPar();
  const _7 = xaAcrCShowSelftest(r7);
  const r8 = xaAcrSelftestFrameGuard();
  const _8 = xaAcrCShowSelftest(r8);
  const r9 = xaAcrSelftestRtQos();
  const _9 = xaAcrCShowSelftest(r9);
  const r10 = xaAcrSelftestX64Android();
  const _10 = xaAcrCShowSelftest(r10);
  return "acr-selftest-all ok (10/10)";
}

