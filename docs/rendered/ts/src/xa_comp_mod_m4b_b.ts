// [Alien pure view (ts) | 217 fns, 0 structs | 22 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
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

/** Convert total static quote image cell count `qs-cells` into exact `xa_qs_*` prefault helper roots. */
// local
function xaAirM4bQsRoots(qsCells: unknown): unknown {
  if ((qsCells <= 0n)) {
    return null;
  } else if ((qsCells >= 65536n)) {
    return ["rt_w2s_qs_prefault", "rt_w2s_qs_pf_kick"];
  } else {
    return ["rt_w2s_qs_pf_kick"];
  }
}

/**
 * Unpack parallel fused M4b worker results into chunks while merging JIT flags, static quote cell totals, and
 * deduplicated runtime refs (including exact bigint/quote initializer roots discovered per chunk).
 */
export function xaAirM4bUnpackFusedLoop(rawVec: unknown, idx: unknown, n: unknown, chunksRev: unknown, jitP: unknown, bseen: unknown, bacc: unknown, rseen: unknown, racc: unknown, qsCells: unknown): unknown {
  if ((idx >= n)) {
    return [xaAirListToVec(reverse(chunksRev)), jitP, reverse(bacc), racc, qsCells];
  } else {
    const it = al_at(rawVec, idx);
    const pch = nth(0n, it);
    const cjit = nth(1n, it);
    const cbclos = nth(2n, it);
    const crefs = nth(3n, it);
    const njit = (al_truthy(jitP) ? jitP : cjit);
    const cquos = nth(9n, pch);
    const nqs = (al_truthy(njit) ? qsCells : xaAirM4bQsCellsSum(cquos, qsCells));
    const qrefs0 = ((al_truthy(njit) || (nth(8n, pch) === null)) ? null : ["rt_cstr_to_num"]);
    const qrefs = (al_truthy(njit) ? null : xaAirRtScanQuosRoots(cquos, null, qrefs0));
    const crefs1 = ((qrefs === null) ? crefs : xaRevPrepend(qrefs, crefs));
    const br = (al_truthy(njit) ? cons(bseen, bacc) : xaAirM4bDedupRefsLoop(cbclos, bseen, bacc));
    const rr = (al_truthy(njit) ? cons(rseen, racc) : xaAirM4bDedupRefsLoop(crefs1, rseen, racc));
    return xaAirM4bUnpackFusedLoop(rawVec, al_wrap((idx + 1n)), n, cons(pch, chunksRev), njit, head(br), tail(br), head(rr), tail(rr), nqs);
  }
}

/**
 * Select the raw (unlowered) portable runtime for an air-m4b x86-64 compile: (data rforms sigs lbl-map), the full
 * runtime when the program can JIT (using single-pass fast loading when templates exist), else shaken routines plus kept-name set.
 */
export function xaAirM4bSelectRtRaw(uRefs: unknown, cmod0b: unknown, usesJitP: unknown, bcloRefs0: unknown, hasQuosP: unknown, bcloTbl: unknown): unknown {
  return xaAirM4bSelectRtRawIndexed(uRefs, cmod0b, usesJitP, bcloRefs0, hasQuosP, bcloTbl, null);
}

/**
 * Use dependency prefixes from the same index used by the linker, falling back to the raw graph for missing records.
 * With a complete index (every shard has its link line and every reached routine a record) a non-sandbox compile
 * selects, orders and filters the runtime from the tables alone (`xa-air-m4b-select-rt-tmpl`).
 */
export function xaAirM4bSelectRtRawIndexed(uRefs: unknown, cmod0b: unknown, usesJitP: unknown, bcloRefs0: unknown, hasQuosP: unknown, bcloTbl: unknown, index: unknown): unknown {
  return xaAirM4bSelectRtRawPrep(uRefs, cmod0b, usesJitP, bcloRefs0, hasQuosP, bcloTbl, index, null, true);
}

/** Select the runtime using the fused wave's preparation `prep` when available. */
export function xaAirM4bSelectRtRawPrep(uRefs: unknown, cmod0b: unknown, usesJitP: unknown, bcloRefs0: unknown, hasQuosP: unknown, bcloTbl: unknown, index: unknown, prep: unknown, compactP: unknown): unknown {
  if (al_truthy(usesJitP)) {
    if (al_truthy(xaAirM4bTmplHaveP())) {
      return xaCompRtFullFast();
    } else {
      return xaAirRtFullRawAndLblMap();
    }
  } else {
    const cliMainP = xaAirM4bMainExportP(cmod0b);
    const ddP = al_or(
      xaAirRtInListP("rt_b_cli_args", uRefs),
      () => xaAirRtInListP("rt_clo_cli_args", bcloRefs0)
    );
    const bcloFns = xaAirM4bBcloTargetFns(bcloRefs0, bcloTbl, null);
    const initQ = xaAirRtScanQuosRoots(
      xaCmodXcmquos(cmod0b),
      null,
      ((xaCmodXcmbigord(cmod0b) === null) ? null : ["rt_cstr_to_num"])
    );
    const qExtra = (pairp(hasQuosP) ? hasQuosP : ((hasQuosP === null) ? null : [
      "rt_w2s_qs_prefault",
      "rt_w2s_qs_pf_kick",
      "rt_w2p_alloc_vec_nil",
      "rt_b_cons",
      "rt_b_map_from_pairs",
      "rt_f64_box",
      "rt_cstr_to_num"
    ]));
    const uAll = xaAppendFast(bcloFns, xaAppendFast(initQ, qExtra));
    const er0 = (
      al_truthy(compactP)
        ? (() => {
          const sb = xaAirM4bStaticRtRootsCompact(ddP);
          const s1 = (al_truthy(cliMainP) ? sb : xaRevPrepend(xaAirM4bGenericCliRoots(), sb));
          return xaRevPrepend(uAll, s1);
        })()
        : xaRevPrepend(
          qExtra,
          cons(
            "rt_cstr_to_num",
            cons(
              "rt_f64_box",
              cons("rt_w2p_alloc_vec_nil", xaAirM4bExtraRootsOpts(cmod0b, bcloRefs0, bcloTbl, null))
            )
          )
        )
    );
    const roots = (al_truthy(cliMainP) ? er0 : xaAirM4bUnbackedJitRoots(uRefs, bcloRefs0, er0, compactP));
    const daemonP = xaAirM4bDaemonExportP(cmod0b);
    const allZeroP = ((!al_truthy(cliMainP)) ? xaAirM4bExportsAllZeroP(cmod0b) : null);
    const hasReplP = ((!al_truthy(cliMainP)) ? xaAirM4bExportsHasReplStepP(cmod0b) : null);
    const alts = (
      al_truthy(compactP)
        ? xaAirRtCompactElfAltsExt(uRefs, uAll, roots, daemonP, cmod0b, cliMainP, allZeroP, hasReplP)
        : null
    );
    const parP = al_or(xaAirRtRefsUseParP(uRefs), () => xaAirRtRefsUseParP(roots));
    const linkMode = (al_truthy(compactP) ? cons(sym("compact"), alts) : true);
    const fast = (
      ((index === null) || al_truthy(xaCmodSandboxP(cmod0b)))
        ? null
        : xaAirM4bSelectRtTmplAlts(index, uRefs, roots, bcloTbl, prep, compactP, alts, parP)
    );
    if ((!(fast === null))) {
      return fast;
    } else {
      const r1 = xaAirRtShakenRawFromRefsOpts("x86-64", uRefs, roots, linkMode, index);
      const v1 = nth(4n, r1);
      if ((al_truthy(xaSbHasP("rt_b_xa_jit_sandbox_isolated", v1)) &&
        (!(al_truthy(xaSbHasP("rt_sandbox_worker_main", v1)))))) {
        return xaAirRtShakenRawFromRefsOpts(
          "x86-64",
          uRefs,
          cons("rt_sandbox_worker_main", roots),
          linkMode,
          index
        );
      } else {
        return r1;
      }
    }
  }
}

/** Template-only runtime selection for a static x86-64 compile with explicit compact alias list `alts`. */
// local
function xaAirM4bSelectRtTmplAlts(index: unknown, uRefs: unknown, roots: unknown, bcloTbl: unknown, prep: unknown, compactP: unknown, alts: unknown, parP: unknown): unknown {
  const li = xaAirM4bTmplStandaloneLinkInfoAlts(index, alts);
  if ((li === null)) {
    return null;
  } else {
    const rnames = head(li);
    const recs = nth(2n, li);
    const wl0 = (
      al_truthy(compactP)
        ? xaRevPrepend(xaAirRtCompactCoreRoots(), xaRevPrepend(roots, uRefs))
        : xaAirM4bTmplErrRoots(rnames, xaRevPrepend(xaAirRtShakeCoreRoots(), xaRevPrepend(roots, uRefs)))
    );
    const seed = (
      ((!al_truthy(compactP)) &&
        (!(prep === null)) &&
        (!(al_at(prep, 4n) === null)) &&
        al_eq(compactP, al_at(prep, 7n)) &&
        (!al_truthy(parP)))
        ? al_at(prep, 4n)
        : new Map()
    );
    const v0 = xaAirM4bTmplReach(wl0, seed, recs, head(tail(li)), bcloTbl, index);
    const v1 = (
      ((!(v0 === null)) &&
        al_truthy(xaSbHasP("rt_b_xa_jit_sandbox_isolated", v0)) &&
        (!(al_truthy(xaSbHasP("rt_sandbox_worker_main", v0)))))
        ? xaAirM4bTmplReach(["rt_sandbox_worker_main"], v0, recs, head(tail(li)), bcloTbl, index)
        : v0
    );
    const kept = ((v1 === null) ? null : xaAirM4bTmplKept(rnames, v1, recs, null));
    if ((xaListLen(kept) < 2n)) {
      return null;
    } else if ((prep === null)) {
      return [xaCompRtLiveDataSelect(v1), kept, null, null, v1];
    } else {
      const live = xaAirRtLiveDataItems(al_at(prep, 1n), v1, null, null);
      return [head(live), kept, null, null, v1, [tail(live)]];
    }
  }
}

/** Template-only runtime selection for a static x86-64 compile using the default standalone JIT alias set. */
export function xaAirM4bSelectRtTmpl(index: unknown, uRefs: unknown, roots: unknown, bcloTbl: unknown, prep: unknown, compactP: unknown): unknown {
  return xaAirM4bSelectRtTmplAlts(index, uRefs, roots, bcloTbl, prep, compactP, (al_truthy(compactP) ? xaAirRtStandaloneJitAlts() : null), true);
}

/**
 * M4b Stage 2 from pre-scanned user runtime refs: shake (or keep whole for JIT hosts) and lower-compile the runtime,
 * stream trampolines + compat/stubs from offset 176 (or 272 when `jit-note-p` reserves the AIR JIT ELF note), and
 * collect `rt_jit_symtab` entries; returns (cmod sst bclo-refs jit-syms cli-main-p rt-kept).
 */
export function xaAirM4bStage2RtFromRefs(uRefs: unknown, cmod0b: unknown, usesJitP: unknown, bcloRefs0: unknown, hasQuosP: unknown, jitNoteP: unknown, compactP: unknown): unknown {
  return xaAirM4bStage2RtPrepTbl(uRefs, cmod0b, usesJitP, bcloRefs0, hasQuosP, jitNoteP, null, compactP, null);
}

/**
 * Link the selected runtime, reusing the fused wave's prepared index, trampolines, roots and data when available.
 * A JIT ELF note moves the code offset, so its link must rebuild the trampoline stream.
 */
export function xaAirM4bStage2RtPrep(uRefs: unknown, cmod0b: unknown, usesJitP: unknown, bcloRefs0: unknown, hasQuosP: unknown, jitNoteP: unknown, prep: unknown, compactP: unknown): unknown {
  return xaAirM4bStage2RtPrepTbl(uRefs, cmod0b, usesJitP, bcloRefs0, hasQuosP, jitNoteP, prep, compactP, null);
}

/** `xa-air-m4b-stage2-rt-prep` reusing a hoisted `bclo-tbl0` and lazily indexing only the needed template variant/pieces. */
// local
function xaAirM4bStage2RtPrepTbl(uRefs: unknown, cmod0b: unknown, usesJitP: unknown, bcloRefs0: unknown, hasQuosP: unknown, jitNoteP: unknown, prep: unknown, compactP: unknown, bcloTbl0: unknown): unknown {
  const bcloTbl = ((bcloTbl0 === null) ? xaAirRtBcloTable() : bcloTbl0);
  const index = (
    (prep === null)
      ? xaCompTmplIndexFast(xaAirM4bTmplTexts(), xaCmodO2P(cmod0b))
      : al_at(prep, 5n)
  );
  const raw = xaAirM4bSelectRtRawPrep(uRefs, cmod0b, usesJitP, bcloRefs0, hasQuosP, bcloTbl, index, prep, compactP);
  const rtData = nth(0n, raw);
  const rtRforms = nth(1n, raw);
  const rtFnLblMap = nth(3n, raw);
  const rtKept = (al_truthy(usesJitP) ? null : nth(4n, raw));
  const cliMainP = ((!al_truthy(usesJitP)) ? xaAirM4bMainExportP(cmod0b) : null);
  const trampIr = (
    (al_truthy(compactP) && (!al_truthy(usesJitP)))
      ? xaAirM4bTrampolineIrMask((xaAirM4bTrampMaskFromKept(cliMainP, rtKept, uRefs, bcloRefs0) | (al_truthy(xaCmodO2P(cmod0b)) ? 8192n : 0n)))
      : xaAirM4bTrampolineIrOpts(cliMainP)
  );
  const sst1a = xaStreamAddIr(
    trampIr,
    4194304n,
    xaStreamNew((al_truthy(jitNoteP) ? xaElfAirJitCodeOff() : xaElfCodeOff()), null)
  );
  const sst1 = (
    al_truthy(usesJitP)
      ? xaStreamAddIr(xaAirM4bJitCompatIr(), 4194304n, sst1a)
      : (() => {
        const stubs = xaAirM4bNonjitStubsIr(rtKept);
        if ((stubs === null)) {
          return sst1a;
        } else {
          return xaStreamAddIr(stubs, 4194304n, sst1a);
        }
      })()
  );
  const rpr = xaAirParLowerCompileRt(
    rtRforms,
    "x86-64",
    nth(2n, raw),
    (al_truthy(usesJitP) ? null : bcloTbl),
    rtData,
    rtFnLblMap,
    null,
    cmod0b,
    sst1,
    index
  );
  const cmod0d = nth(0n, rpr);
  const sst2a = nth(1n, rpr);
  const sst2 = (
    al_truthy(usesJitP)
      ? sst2a
      : [head(sst2a), xaM4bApplyZeroStubLbls(xaAirRtZeroStubAlts(), nth(1n, sst2a)), nth(2n, sst2a)]
  );
  const bcloRefs = (al_truthy(usesJitP) ? mapKeys(bcloTbl) : (pairp(nth(5n, raw)) ? xaAirM4bMergeBclos(bcloRefs0, xaAirRtBcloRefsFromLists(nth(2n, rpr), head(nth(5n, raw)))) : xaAirM4bMergeBclos(bcloRefs0, xaAirRtBcloRefsFromFnLists(nth(2n, rpr), rtData, null, bcloTbl))));
  const jitSyms = (
    al_truthy(usesJitP)
      ? (() => {
        const rtData0 = xaAirM4bRtDataOptsTbl(bcloRefs, null, bcloTbl);
        const defLbls = xaAirM4bCollectDataLbls(rtData0, xaLblPut("xa_bss_base", true, nth(1n, sst2)));
        return xaAirRtFilterDefinedSyms(xaAirRtJitSymsX64(rtFnLblMap, xaBeX64FpxUserTable()), defLbls, null);
      })()
      : null
  );
  return [cmod0d, sst2, bcloRefs, jitSyms, cliMainP, rtKept];
}

/** Parallel worker lowering one slice of user defs to AIR-H and running H-opt -> H2L -> L-opt for M4b Stage 1. */
export function xaAirM4bParVhlChunk(task: unknown): unknown {
  const baseDid = nth(0n, task);
  const chunkDefs = nth(1n, task);
  const fnSigs = nth(2n, task);
  const topFn = nth(3n, task);
  const pureClo = nth(4n, task);
  const st0 = xaAirLMkSt(fnSigs, new Map(), null, baseDid);
  const st0a = xaAirLStSetOpts(st0, pureClo, null, null, topFn);
  const lr = xaAirLLowerDefsLoop(chunkDefs, st0a, null);
  if (al_truthy(xaAirErrP(lr))) {
    return lr;
  } else {
    const hfuncs = head(tail(lr));
    const chunkData = tail(tail(lr));
    const dataKinds = xaAirH2lBuildDataKinds(chunkData, new Map());
    const lfuncs = xaAirParVhlList(hfuncs, dataKinds, null, null);
    return xaAirOk(cons(lfuncs, chunkData));
  }
}

/** M4b Stage 1: prepare user module, lower & optimize user functions to AIR-L (parallel when large), and detect JIT/bclo usage. */
/** @caps (!jit !io !try) */
export function xaAirM4bStage1User(forms: unknown, capsStr: unknown, shk: unknown, pure: unknown, o2: unknown): unknown {
  return xaAirM4bStage1UserMt(forms, capsStr, shk, pure, o2, null);
}

/** `xa-air-m4b-stage1-user` for a multi-target object build (`mt-opts` from xa-mt-opts-mk; nil = stock ELF64). */
/** @caps (!jit !io !try) */
export function xaAirM4bStage1UserMt(forms: unknown, capsStr: unknown, shk: unknown, pure: unknown, o2: unknown, mtOpts: unknown): unknown {
  return xaAirM4bStage1UserMtOpts(forms, capsStr, shk, pure, o2, mtOpts, null);
}

/** Prepare lowered user AIR for multi-target callers, checking it against unprivileged rules under sandboxing or a cap grant. */
/** @caps (!jit !io !try) */
export function xaAirM4bStage1UserMtOpts(forms: unknown, capsStr: unknown, shk: unknown, pure: unknown, o2: unknown, mtOpts: unknown, preemptP: unknown): unknown {
  return xaAirM4bStage1UserMtFpc(forms, capsStr, shk, pure, o2, mtOpts, preemptP, null);
}

/** `xa-air-m4b-stage1-user-mt-opts` threading an explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback). */
/** @caps (!jit !io !try) */
export function xaAirM4bStage1UserMtFpc(forms: unknown, capsStr: unknown, shk: unknown, pure: unknown, o2: unknown, mtOpts: unknown, preemptP: unknown, fpContract: unknown): unknown {
  const cmod00 = (
    (mtOpts === null)
      ? xaXaoCmodFpContractMode(
        xaAirPrepCmodOpts(forms, capsStr, shk, null, pure, o2, null, null, true),
        fpContract
      )
      : xaXaoCmodFpContractMode(
        xaAirPrepCmodCore(
          forms,
          capsStr,
          shk,
          null,
          pure,
          o2,
          null,
          null,
          true,
          xaAirCliTcMode(),
          null,
          null,
          mtOpts
        ),
        fpContract
      )
  );
  const cmod0 = (al_truthy(preemptP) ? xaCmodWithAcrPreempt(cmod00) : cmod00);
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0n);
  const nF0 = al_wrap((xaListLen(xaCmodXcmfunord(cmod0)) + xaListLen(xaCmodXcmtops(cmod0))));
  const fnLblMap0 = xaAirBuildFnLblMap(cmod0, topFn);
  const sb = xaCmodSandboxP(cmod0);
  const verifyP = (al_truthy(sb) ? sb : al_bool((!(xaCmodCaps(cmod0) === null))));
  const parP = (
    al_bool((sb === null)) &&
    (
      al_bool((verifyP === null)) &&
      (al_bool((nF0 >= 160n)) && al_bool((xaAirWproofModuleProposalsP(cmod0) === null)))
    )
  );
  const resPr = (
    al_truthy(parP)
      ? (() => {
        const sr = xaAirLScanCmod(cmod0, topFn, null);
        if (al_truthy(xaAirErrP(sr))) {
          throw new Error(tail(sr));
        } else {
          const fnSigs = nth(0n, tail(sr));
          const defs = nth(1n, tail(sr));
          const pureClo = xaAirLCmodPureCloP(cmod0, true);
          const nDefs = xaListLen(defs);
          const nworkers = 8n;
          const qd = al_div(nDefs, nworkers);
          const rd = al_mod(nDefs, nworkers);
          const tasks = xaAirSplitChunksLoop(
            defs,
            0n,
            nworkers,
            qd,
            rd,
            0n,
            1000000n,
            fnSigs,
            topFn,
            pureClo,
            null,
            null,
            null
          );
          const resVec = pmapVec(xaAirM4bParVhlChunk, tasks);
          const mpr = xaAirMergeLowerChunks(resVec, 0n, null, null);
          const lfuncs = head(mpr);
          const modData = tail(mpr);
          const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0n);
          const cmod0b = xaAirPreinternDataLoop(modData, xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0));
          const dataMap = xaAirBuildDataMapLoop(modData, new Map());
          const lmod = xaAirMkMod("module", modData, lfuncs, ["target-independent"]);
          return [fnLblMap, cmod0b, dataMap, lmod];
        }
      })()
      : (() => {
        const lr = xaAirLLowerModCmodOpts(cmod0, topFn, ["module", true, null]);
        const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
        const modData = xaAirModData(hmod);
        const dataMap = xaAirBuildDataMapLoop(modData, new Map());
        const lmod = xaAirOptCompileHmod(null, hmod);
        const lfuncs = xaAirModFuncs(lmod);
        const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0n);
        const cmod0b = xaAirPreinternDataLoop(modData, xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0));
        return [fnLblMap, cmod0b, dataMap, lmod];
      })()
  );
  const fnLblMap = nth(0n, resPr);
  const cmod0b = nth(1n, resPr);
  const dataMap = nth(2n, resPr);
  const lmod0 = nth(3n, resPr);
  const bcloRefs0 = xaAirRtCollectBcloRefs(lmod0, cmod0b);
  const usesJitP = xaAirM4bModUsesJitP(lmod0, bcloRefs0);
  const lmod = (
    ((!al_truthy(usesJitP)) && (xaCmodSandboxP(cmod0b) === null))
      ? xaAirOptNoSb2Mod(lmod0)
      : lmod0
  );
  const _verify = (al_truthy(verifyP) ? xaAirM4bVerifyUser(lmod) : true);
  return [topFn, fnLblMap, cmod0b, dataMap, lmod, usesJitP, bcloRefs0];
}

/** Abort before emission if user AIR violates the module verifier's unprivileged rules. */
export function xaAirM4bVerifyUser(lmod: unknown): unknown {
  return xaAirM4bRequireVerified(xaAirVerifyModOpts(lmod, null));
}

/** Convert a verifier failure into a compiler diagnostic before any user code emission. */
export function xaAirM4bRequireVerified(res: unknown): unknown {
  if (al_truthy(head(res))) {
    return true;
  } else {
    throw new Error(xaAirDrvJoinErrs(nth(1n, res), ""));
  }
}

/** Collect exact x86-64 initializer runtime roots required by AIR functions `lfuncs` and module data `mod-data`. */
// local
function xaAirM4bModInitRoots(lfuncs: unknown, modData: unknown): unknown {
  return xaAirRtScanModDataRoots(
    modData,
    true,
    (al_truthy(xaAirRtScanFnsImmfP(lfuncs)) ? ["rt_b_f64"] : null)
  );
}

/** Build M4b runtime `.data` shaken directly by all labels referenced by `sst` and `udata` using a pre-built `bclo-tbl`. */
// local
function xaAirM4bRtDataForLiveTbl(bcloRefs: unknown, jitSyms: unknown, usesJitP: unknown, sst: unknown, udata: unknown, bcloTbl: unknown): unknown {
  const live = (
    al_truthy(usesJitP)
      ? null
      : xaAirM4bCollectUdataLbls(udata, xaAirM4bCollectCodeaccLbls(nth(2n, sst), new Map()))
  );
  return xaAirM4bRtDataShakenTbl(bcloRefs, jitSyms, live, bcloTbl);
}

/** Build M4b runtime `.data` shaken directly by all labels referenced by `sst` and `udata` (full layout for JIT hosts). */
// local
function xaAirM4bRtDataForLive(bcloRefs: unknown, jitSyms: unknown, usesJitP: unknown, sst: unknown, udata: unknown): unknown {
  return xaAirM4bRtDataForLiveTbl(bcloRefs, jitSyms, usesJitP, sst, udata, null);
}

/** M4b Stage 2 (`jit-note-p` reserves the AIR JIT ELF note) reusing a hoisted `bclo-tbl`. */
// local
function xaAirM4bStage2RtOptsTbl(lmod: unknown, cmod0b: unknown, usesJitP: unknown, bcloRefs0: unknown, jitNoteP: unknown, bcloTbl: unknown): unknown {
  const lfuncs = ((al_truthy(usesJitP) || (lmod === null)) ? null : xaAirModFuncs(lmod));
  const uRefs = ((lfuncs === null) ? null : xaAirRtShakeScanModFns(lfuncs, null));
  const qRoots = (
    (al_truthy(usesJitP) || (lmod === null))
      ? null
      : xaAirM4bModInitRoots(lfuncs, xaAirModData(lmod))
  );
  return xaAirM4bStage2RtPrepTbl(uRefs, cmod0b, usesJitP, bcloRefs0, qRoots, jitNoteP, null, true, bcloTbl);
}

/**
 * M4b Stage 2 (`jit-note-p` reserves the AIR JIT ELF note): select full or shaken AIR runtime, emit trampolines +
 * compat/stubs, compile RT functions, and collect `rt_jit_symtab`.
 */
export function xaAirM4bStage2RtOpts(lmod: unknown, cmod0b: unknown, usesJitP: unknown, bcloRefs0: unknown, jitNoteP: unknown): unknown {
  return xaAirM4bStage2RtOptsTbl(lmod, cmod0b, usesJitP, bcloRefs0, jitNoteP, null);
}

/**
 * True iff an M4b x86-64 binary is a JIT-capable compiler host (it links the JIT runtime and exports `xa-jit-compile`),
 * so it carries the `M4B_X64_JIT_V01` ELF note that `alien --jit-aln` requires.
 * Get the named export's membership without rebuilding the full ordered exports list.
 */
export function xaAirM4bJitNoteP(usesJitP: unknown, cmod: unknown): unknown {
  return (
    al_truthy(usesJitP)
      ? (
        al_truthy(xaSbHasP("xa-jit-compile", xaCmodXcmfuns(cmod)))
          ? (
            al_truthy(xaStrInListP("xa-jit-compile", xaCmodXcmfunord(cmod)))
              ? (() => {
                const exports = xaCmodXcmexports(cmod);
                if ((exports === null)) {
                  return al_bool((xaSbGetVal("xa-jit-compile", xaCmodXcmlocals(cmod)) === null));
                } else {
                  return xaStrInListP("xa-jit-compile", exports);
                }
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** M4b Stage 3: compile user AIR-L functions in parallel and append `xa_init_program`. */
export function xaAirM4bStage3Compile(lfuncs: unknown, fnLblMap: unknown, dataMap: unknown, cmod0d: unknown, topFn: unknown, sst2: unknown): unknown {
  const fSp = xaAirSplitTopFn(lfuncs, topFn, xaCmodXcmfuns(cmod0d), null, null);
  const fpr = xaAirParCompileFns(head(fSp), null, fnLblMap, dataMap, cmod0d, null, sst2);
  const cmod1 = xaCmodUpd(head(fpr), _code, null);
  const sst3 = tail(fpr);
  const tpr = xaAirCompileTopIrs(tail(fSp), fnLblMap, dataMap, cmod1, null, null);
  const ipr = xaAirM4bCompileInitProgram(head(tpr), topFn, sst3);
  const modf = head(ipr);
  const sstf = xaAirStreamIrs(tail(tpr), tail(ipr));
  return cons(modf, sstf);
}

/**
 * Compile forms into a full-featured M4b x86-64 ELF64 binary backed completely by the AIR-compiled runtime, honoring
 * `--profile` (per-function fids; the sequential path also disables inlining), `--check-contracts`, and `--trace`.
 * It first tries the overlapped pipeline (`xa-air-m4b-overlap-elf`). If that raises anything, the canonical sequential
 * pipeline runs instead, outside the trap, so every error (and which error wins) is exactly the canonical one.
 */
/** @caps (!jit !io !try) */
export function xaCompileAirM4bElfFullProf(forms: unknown, capsStr: unknown, shk: unknown, prof: unknown, pure: unknown, o2: unknown, contracts: unknown, traceFn: unknown): unknown {
  const hd = xaAirPrepCmodHead(
    forms,
    capsStr,
    shk,
    prof,
    pure,
    o2,
    contracts,
    traceFn,
    true,
    xaAirCliTcMode(),
    null,
    null,
    null
  );
  return xaAirM4bElfFromPrep(al_at(hd, 0n), al_at(hd, 1n), o2, prof);
}

/** Verified builds materialize a whole user module and never retry with the unchecked fused pipeline. */
/** @caps (!jit !io !try) */
export function xaAirM4bElfFromPrep(mod1c: unknown, mres0: unknown, o2: unknown, prof: unknown): unknown {
  const mod = xaXaoCmodFpContract(mod1c);
  if (al_truthy(xaCliVerifyIrP())) {
    return xaAirM4bVerifiedCmodElf(xaAirPrepCmodCanonTail(mod, mres0, o2), prof);
  } else {
    const r = xaTry(
      (() => {
        return xaAirM4bOverlapElf(mod, mres0, o2, prof);
      })
    );
    if (al_equal(al_at(r, 0n), sym("ok"))) {
      return al_at(r, 1n);
    } else {
      return xaCompileAirM4bCmodElf(xaAirPrepCmodCanonTail(mod, mres0, o2), prof);
    }
  }
}

/**
 * Checked twin of `xa-compile-air-m4b-cmod-elf-chk`: the same `-O2` or `-O1` plan and optimization decisions, then one
 * sequential finish that verifies the optimized user AIR and every function's backend IR before emission.
 */
/** @caps (!jit !try) */
export function xaAirM4bVerifiedCmodElf(cmod: unknown, prof: unknown): unknown {
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod), 0n);
  const o2 = xaCmodO2P(cmod);
  const noInl = xaAirM4bNoInlineP(cmod, prof);
  const canOpt = (al_bool((!al_truthy(xaCmodSandboxP(cmod)))) && al_bool((noInl === null)));
  const inlineP = (al_truthy(o2) ? canOpt : null);
  const o1OptP = (
    (!al_truthy(o2))
      ? (
        al_truthy(canOpt)
          ? (
            al_bool((al_wrap((xaListLen(xaCmodXcmfunord(cmod)) + xaListLen(xaCmodXcmtops(cmod)))) <= 4096n)) &&
            al_bool((!al_truthy(xaAirM4bPreJitP(cmod))))
          )
          : null
      )
      : null
  );
  const plan = (al_truthy(inlineP) ? xaAirM4bInlinePlan(cmod) : (al_truthy(o1OptP) ? xaAirM4bO1InlinePlan(cmod) : new Map()));
  if ((al_truthy(inlineP) && (al_len(plan) > 0n))) {
    const pk = xaAirM4bO2InlinePick(cmod, plan, topFn);
    return xaAirM4bFinishHmodIr(nth(0n, pk), topFn, null, null, true, xaAirMkMod("module", nth(2n, pk), nth(1n, pk), ["target-independent"]), true);
  } else if ((al_truthy(o1OptP) && ((al_len(plan) > 0n) || al_truthy(xaAirM4bO1HasRmvP(cmod))))) {
    const pk = xaAirM4bO1OptPick(cmod, plan, topFn);
    return xaAirM4bFinishHmodIr(nth(0n, pk), topFn, null, null, true, xaAirMkMod("module", nth(2n, pk), nth(1n, pk), ["target-independent"]), true);
  } else {
    const lr = xaAirLLowerModCmodOpts(cmod, topFn, ["module", true, null]);
    const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
    return xaAirM4bFinishHmodIr(cmod, topFn, prof, inlineP, noInl, hmod, true);
  }
}

/**
 * Overlapped back half of `xa-compile-air-m4b-elf-full-prof`: the pure validating type check (the `-O2` declared-type
 * precheck when it applies, else the final pass's generic checker) is deferred into the parallel codegen wave as one
 * more task. Every path runs a pending check before returning, and deferring changes no module, so a returned ELF is
 * byte-identical to the canonical one; on any raise the caller falls back to the canonical pipeline.
 */
/** @caps (!jit !try) */
export function xaAirM4bOverlapElf(mod1c: unknown, mres0: unknown, o2: unknown, prof: unknown): unknown {
  const chk0 = (
    (al_truthy(o2) && al_truthy(xaO2PrecheckAppliesP(mod1c)))
      ? [sym("o2pre"), mod1c, mres0]
      : null
  );
  const tl = xaAirPrepCmodTail(mod1c, mres0, o2, al_bool((!(chk0 === null))), al_bool((chk0 === null)));
  const chk = ((chk0 === null) ? tail(tl) : chk0);
  return xaCompileAirM4bCmodElfChk(head(tl), prof, chk);
}

/** Test whether a lowercased symbol name is one of the four JIT/sandbox builtins requiring the full runtime. */
export function xaAirM4bJitBiNameP(nm: unknown): unknown {
  return (
    al_equal(nm, "xa-jit-call") ||
    (
      al_equal(nm, "xa-jit-sandbox") ||
      (al_equal(nm, "xa-jit-sandbox-stats") || al_equal(nm, "xa-jit-sandbox-isolated"))
    )
  );
}

/** Check whether any symbol inside an S-expression binder/pattern tree matches a JIT builtin name. */
export function xaAirM4bSexpHasJitBiP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      if (al_truthy(xaAirM4bJitBiNameP(al_str(x)))) {
        return true;
      } else {
        return xaAirM4bSexpHasJitBiP(rem);
      }
    } else if (pairp(x)) {
      return xaAirM4bSexpHasJitBiP(cons(head(x), cons(tail(x), rem)));
    } else {
      return xaAirM4bSexpHasJitBiP(rem);
    }
  }
}

/** Push each element of a proper or dotted expression list onto the scan worklist `stk`. */
export function xaAirM4bPushElems(xs: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaAirM4bPushElems(tail(xs), cons(head(xs), stk));
  } else {
    return stk;
  }
}

/** Check whether any binder LHS in a `let`/`let*`/`par-let` binding list shadows a JIT builtin name, pushing RHS expressions onto `stk`. */
export function xaAirM4bScanLetBnds(bnds: unknown, stk: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return cons(null, stk);
  } else if (pairp(head(bnds))) {
    const b = head(bnds);
    if (al_truthy(xaAirM4bSexpHasJitBiP([head(b)]))) {
      return cons(true, null);
    } else {
      return xaAirM4bScanLetBnds(tail(bnds), xaAirM4bPushElems(tail(b), stk));
    }
  } else {
    return xaAirM4bScanLetBnds(tail(bnds), stk);
  }
}

/** Check whether any `match` arm pattern shadows a JIT builtin name, pushing arm body expressions onto `stk`. */
export function xaAirM4bScanMatchArms(arms: unknown, stk: unknown): unknown {
  if ((pairp(arms) === null)) {
    return cons(null, stk);
  } else if (pairp(head(arms))) {
    const arm = head(arms);
    if (al_truthy(xaAirM4bSexpHasJitBiP([head(arm)]))) {
      return cons(true, null);
    } else {
      return xaAirM4bScanMatchArms(tail(arms), xaAirM4bPushElems(tail(arm), stk));
    }
  } else {
    return xaAirM4bScanMatchArms(tail(arms), stk);
  }
}

/** Push test and body expressions of every `cond` clause onto `stk` without treating clauses as call forms. */
export function xaAirM4bPushCondCls(cls: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else if (pairp(head(cls))) {
    return xaAirM4bPushCondCls(tail(cls), xaAirM4bPushElems(head(cls), stk));
  } else {
    return xaAirM4bPushCondCls(tail(cls), stk);
  }
}

/** Push body expressions of every `case` clause onto `stk`, skipping quoted datum key heads. */
export function xaAirM4bPushCaseCls(cls: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else if (pairp(head(cls))) {
    return xaAirM4bPushCaseCls(tail(cls), xaAirM4bPushElems(tail(head(cls)), stk));
  } else {
    return xaAirM4bPushCaseCls(tail(cls), stk);
  }
}

/** Scan an unquoted expression worklist for unshadowed `(xa-jit-call ...)` / `(xa-jit-sandbox* ...)` calls. */
export function xaAirM4bExprJitScan(stk: unknown, found: unknown): unknown {
  if ((stk === null)) {
    return found;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((!pairp(x))) {
      return xaAirM4bExprJitScan(rem, found);
    } else {
      const hd = head(x);
      const tl = tail(x);
      if ((!symbolp(hd))) {
        return xaAirM4bExprJitScan(cons(hd, xaAirM4bPushElems(tl, rem)), found);
      } else if (al_eq(hd, sym("quote"))) {
        return xaAirM4bExprJitScan(rem, found);
      } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("par-let"))) && pairp(tl))) {
        const br = xaAirM4bScanLetBnds(head(tl), xaAirM4bPushElems(tail(tl), rem));
        if (al_truthy(head(br))) {
          return null;
        } else {
          return xaAirM4bExprJitScan(tail(br), found);
        }
      } else if (((al_eq(hd, sym("lambda")) || al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) && pairp(tl))) {
        if (al_truthy(xaAirM4bSexpHasJitBiP([head(tl)]))) {
          return null;
        } else {
          return xaAirM4bExprJitScan(xaAirM4bPushElems(tail(tl), rem), found);
        }
      } else if ((al_eq(hd, sym("match")) && pairp(tl))) {
        const mr = xaAirM4bScanMatchArms(tail(tl), cons(head(tl), rem));
        if (al_truthy(head(mr))) {
          return null;
        } else {
          return xaAirM4bExprJitScan(tail(mr), found);
        }
      } else if (al_eq(hd, sym("cond"))) {
        return xaAirM4bExprJitScan(xaAirM4bPushCondCls(tl, rem), found);
      } else if ((al_eq(hd, sym("case")) && pairp(tl))) {
        return xaAirM4bExprJitScan(xaAirM4bPushCaseCls(tail(tl), cons(head(tl), rem)), found);
      } else {
        const hn = al_str(hd);
        if (al_equal(hn, "__xa_vec_lit")) {
          return xaAirM4bExprJitScan(rem, found);
        } else if (((!(al_equal(hn, "xa-jit-call"))) && al_truthy(xaAirM4bJitBiNameP(hn)))) {
          return xaAirM4bExprJitScan(xaAirM4bPushElems(tl, rem), true);
        } else {
          return xaAirM4bExprJitScan(xaAirM4bPushElems(tl, rem), found);
        }
      }
    }
  }
}

/** Scan reachable module functions for any unshadowed call to a JIT builtin so full RT linking can overlap user codegen. */
export function xaAirM4bDefunsJitCallP(names: unknown, funs: unknown): unknown {
  if ((names === null)) {
    return null;
  } else {
    const frec = tail(xaSbGet(head(names), funs));
    const pnames = xaParamNamesList(nth(2n, frec), null);
    if (((!al_truthy(xaAirM4bSexpHasJitBiP(pnames))) &&
      al_truthy(xaAirM4bExprJitScan(nth(3n, frec), null)))) {
      return true;
    } else {
      return xaAirM4bDefunsJitCallP(tail(names), funs);
    }
  }
}

/** Conservative zero-false-positive pre-JIT check on `cmod0`: true if a JIT host entrypoint is defined or an unshadowed JIT builtin call exists. */
export function xaAirM4bPreJitP(cmod0: unknown): unknown {
  const funs0 = xaCmodXcmfuns(cmod0);
  if (((!(xaSbGet("xa-jit-compile", funs0) === null)) ||
    (!(xaSbGet("xa-jit-compile-sandbox", funs0) === null)) ||
    (!(xaSbGet("xa_jit_compile", funs0) === null)) ||
    (!(xaSbGet("xa_jit_compile_sandbox", funs0) === null)))) {
    return true;
  } else if (((!(xaSbGet("xa-jit-call", funs0) === null)) ||
    (!(xaSbGet("xa-jit-sandbox", funs0) === null)) ||
    (!(xaSbGet("xa-jit-sandbox-stats", funs0) === null)) ||
    (!(xaSbGet("xa-jit-sandbox-isolated", funs0) === null)))) {
    return null;
  } else if (al_truthy(xaAirM4bExprJitScan(xaCmodXcmtops(cmod0), null))) {
    return true;
  } else {
    return xaAirM4bDefunsJitCallP(xaCmodXcmfunord(cmod0), funs0);
  }
}

/**
 * Check whether an AIR operand list contains an `imm-sym` (including nested `blk-ref`/`sw-arm` args) referencing any
 * JIT/sandbox runtime routine, closure, or AIR-H sandbox builtin name.
 */
export function xaAirM4bOpsJitP(ops: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else {
    const o = head(ops);
    const tg = (pairp(o) ? head(o) : null);
    if ((al_eq(tg, sym("imm-sym")) &&
      al_truthy((() => {
        const s = al_str(nth(1n, o));
        return al_or(
          xaAirM4bFullRuntimeRefP(s),
          () => (
            al_equal(s, "xa-jit-sandbox") ||
            (al_equal(s, "xa-jit-sandbox-stats") || al_equal(s, "xa-jit-sandbox-isolated"))
          )
        );
      })()))) {
      return true;
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirM4bOpsJitP(xaAppendFast(nth(2n, o), tail(ops)));
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirM4bOpsJitP(cons(nth(2n, o), tail(ops)));
    } else {
      return xaAirM4bOpsJitP(tail(ops));
    }
  }
}

/** Check whether any instruction in a block instruction vector references a JIT runtime symbol. */
export function xaAirM4bInstsJitP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirM4bOpsJitP(xaAirInstArgs(al_at(insts, i))))) {
    return true;
  } else {
    return xaAirM4bInstsJitP(insts, al_wrap((i + 1n)), n);
  }
}

/** Check whether any block of a lowered AIR function references a JIT runtime symbol. */
export function xaAirM4bBlksJitP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const b = al_at(blks, i);
    const ins = xaAirBlkInsts(b);
    if ((al_truthy(xaAirM4bInstsJitP(ins, 0n, al_len(ins))) ||
      al_truthy(xaAirM4bOpsJitP(xaAirTermArgs(xaAirBlkTerm(b)))))) {
      return true;
    } else {
      return xaAirM4bBlksJitP(blks, al_wrap((i + 1n)), n);
    }
  }
}

/** Exact JIT-requirement check over already-lowered AIR-H functions (exits on first JIT reference). */
export function xaAirM4bHfuncsJitP(fns: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    if ((al_truthy(xaAirRtJitFnNameP(xaAirFnName(fn))) ||
      al_truthy(xaAirM4bBlksJitP(blks, 0n, al_len(blks))))) {
      return true;
    } else {
      return xaAirM4bHfuncsJitP(tail(fns));
    }
  }
}

/**
 * Parallel fused worker compiling a slice of already-lowered AIR-H functions (H-opt -> H2L -> L-opt -> BE -> stream).
 * Supports `hoist-bclo = 'raw` (avoids cloning the 521-entry bclo HAMT across workers) and optional 7th `wopts` flag
 * `want-meta` returning `(nm fn-params b0-params)` for post-wave `hrel` validation.
 */
export function xaAirM4bParFusedHfuncChunk(task: unknown): unknown {
  const baseId = nth(0n, task);
  const chunkHfuncs = nth(1n, task);
  const cmodw = nth(2n, task);
  const dataKinds = nth(3n, task);
  const flmIn = nth(4n, task);
  const fnLblMap = (
    ((!(flmIn === null)) && flmIn.has(sym("xa-fpx-preconditions")))
      ? flmIn
      : xaBeX64FpxLabelMap(flmIn)
  );
  const dataMap = nth(5n, task);
  const topFn = nth(6n, task);
  const wopts = nth(7n, task);
  const initJitP = nth(0n, wopts);
  const prof = nth(1n, wopts);
  const wt2 = tail(tail(wopts));
  const hoistBclo = (pairp(wt2) ? head(wt2) : null);
  const hoistTgt = ((pairp(wt2) && pairp(tail(wt2))) ? head(tail(wt2)) : null);
  const kdCtx = ((pairp(wt2) && pairp(tail(wt2)) && pairp(tail(tail(wt2)))) ? head(tail(tail(wt2))) : null);
  const wt5 = ((pairp(wt2) && pairp(tail(wt2)) && pairp(tail(tail(wt2)))) ? tail(tail(tail(wt2))) : null);
  const ptwFacts = (pairp(wt5) ? head(wt5) : null);
  const wantMeta = (pairp(wt5) ? (pairp(tail(wt5)) ? head(tail(wt5)) : null) : null);
  const m0 = xaCmodUpd(
    cmodw,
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
    xaDwsDbgWorker(xaCmodXcmdbg(cmodw), baseId)
  );
  const bcloTbl = (al_truthy(initJitP) ? new Map() : ((!(hoistBclo === null)) ? hoistBclo : xaAirRtBcloTable()));
  const target = ((hoistTgt === null) ? xaAirRaTargetX64() : hoistTgt);
  const pctx = ((prof === null) ? null : cons(xaCmodXcmfuns(m0), topFn));
  const res = xaAirM4bParFusedChunkLoopMeta(
    chunkHfuncs,
    dataKinds,
    fnLblMap,
    dataMap,
    bcloTbl,
    m0,
    xaStreamNew(0n, null),
    null,
    target,
    initJitP,
    new Map(),
    null,
    new Map(),
    null,
    pctx,
    kdCtx,
    ptwFacts,
    wantMeta
  );
  const mf = nth(0n, res);
  const csst = nth(1n, res);
  const sdefs = nth(2n, res);
  const jit0 = nth(3n, res);
  const bseen0 = nth(4n, res);
  const bacc0 = nth(5n, res);
  const rtRefs = nth(6n, res);
  const hmeta = nth(7n, res);
  const mfd = xaCmodXcmdata(mf);
  const mfq = xaCmodXcmquos(mf);
  const b2 = (
    (al_truthy(jit0) || (mfd === null))
      ? cons(bseen0, bacc0)
      : xaAirM4bScanSexpBclos(mfd, bcloTbl, bseen0, bacc0)
  );
  const b3 = (
    (al_truthy(jit0) || (mfq === null))
      ? b2
      : xaAirM4bScanSexpBclos(mfq, bcloTbl, head(b2), tail(b2))
  );
  const bclos = (al_truthy(jit0) ? null : reverse(tail(b3)));
  const jitF = (al_truthy(jit0) ? jit0 : xaAirM4bAnyFullRuntimeRefP(bclos));
  const cpos0 = head(csst);
  const cpad = (al_truthy(xaCmodO2P(mf)) ? xaAlign32Pad(cpos0) : 0n);
  const cpos = al_wrap((cpos0 + cpad));
  const cacc = xaPushNops(cpad, nth(2n, csst));
  const packed = xaParPackCacc(cacc, 0n, null, null);
  const pchunk = [
    cpos,
    nth(0n, packed),
    nth(1n, packed),
    nth(2n, packed),
    sdefs,
    xaCmodXcmcold(mf),
    xaCmodXcmsymord(mf),
    xaCmodXcmstrord(mf),
    xaCmodXcmbigord(mf),
    mfq,
    mfd,
    xaCmodXcmdbg(mf)
  ];
  if (al_truthy(wantMeta)) {
    return [pchunk, jitF, bclos, (al_truthy(jitF) ? null : rtRefs), hmeta];
  } else {
    return [pchunk, jitF, bclos, (al_truthy(jitF) ? null : rtRefs)];
  }
}

/**
 * Single-worker full-JIT RT compiler running inside the unified `pmap-vec` wave: loads raw RT forms, pre-interns
 * RT data, parses the template table, links all routines (with live fallback), packs bytes, and builds JIT sym candidates.
 */
export function xaCompRtParFullWorker(task: unknown): unknown {
  const baseId = nth(0n, task);
  const mod1b = nth(1n, task);
  const rtFast = xaCompRtFullFast();
  const rtData = nth(0n, rtFast);
  const rtRforms = nth(1n, rtFast);
  const rtFnLblMap = nth(3n, rtFast);
  const m0a = xaCmodUpd(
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
  const m0 = xaAirPreinternDataLoop(rtData, m0a);
  const tmpl = xaCompTmplIndex(xaAirM4bTmplTexts());
  const starts = xaCompRtTmplStarts(rtRforms, tmpl, m0, null);
  const res = (
    (!(starts === null))
      ? xaCompRtTmplChunkLoop(starts, xaCmodXcmid(m0), m0, 0n, null, null, null, null, tmpl)
      : (() => {
        const fullForms = xaAirRtFullMergedForms();
        const sigs = xaAirRtScanModSigs(fullForms, xaAirRtDefaultSigs());
        const fullLblMap = xaAirRtAddTrampLbls(xaAirRtHdrLblLoop(fullForms, new Map()));
        const rtDm = xaBeX64BuildDataMapLoop(rtData, new Map());
        const target = xaAirRaTargetX64();
        return xaAirParRtLowerCompileLoop(
          rtRforms,
          "x86-64",
          sigs,
          null,
          fullLblMap,
          rtDm,
          m0,
          xaStreamNew(0n, null),
          null,
          target,
          null,
          tmpl
        );
      })()
  );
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
    xaAirRtJitSymsX64(rtFnLblMap, xaBeX64FpxUserTable())
  ];
}

/**
 * Unified single-wave worker dispatching user def chunks, user AIR-H chunks, the full RT worker, and a deferred
 * frontend type check (`tychk`, see `xa-air-run-deferred-chk`) in one `pmap-vec`.
 */
export function xaAirM4bUnifiedWorker(task: unknown): unknown {
  const tag = head(task);
  if (al_eq(tag, sym("tychk"))) {
    return xaAirRunDeferredChk(tail(task));
  } else if (al_eq(tag, sym("rt-full"))) {
    return xaCompRtParFullWorker(tail(task));
  } else if (al_eq(tag, sym("rt"))) {
    return xaCompRtParTmplChunk(tail(task));
  } else if (al_eq(tag, sym("hfn"))) {
    return head(xaAirM4bParFusedHfuncChunk(tail(task)));
  } else {
    return head(xaAirM4bParFusedChunk(tail(task)));
  }
}

/** Pack LPT def chunks into a list of `xa-air-m4b-par-fused-chunk` tasks (tagged with `tag` when non-nil). */
export function xaAirM4bMkDefTasks(chunks: unknown, k: unknown, id0: unknown, cmodw: unknown, fnSigs: unknown, fnLblMap0: unknown, topFn: unknown, wopts: unknown, tag: unknown, acc: unknown): unknown {
  if ((chunks === null)) {
    return reverse(acc);
  } else {
    const raw = [
      k,
      (id0 + ((k + 1n) * 10000000n)),
      ((k + 1n) * 1000000n),
      head(chunks),
      cmodw,
      fnSigs,
      fnLblMap0,
      topFn,
      wopts
    ];
    const item = ((tag === null) ? raw : cons(tag, raw));
    return xaAirM4bMkDefTasks(tail(chunks), al_wrap((k + 1n)), id0, cmodw, fnSigs, fnLblMap0, topFn, wopts, tag, cons(item, acc));
  }
}

/** Pack LPT AIR-H function chunks into a list of `xa-air-m4b-par-fused-hfunc-chunk` tasks (tagged with `tag` when non-nil). */
export function xaAirM4bMkHfnTasks(chunks: unknown, k: unknown, id0: unknown, cmodw: unknown, dataKinds: unknown, fnLblMap: unknown, dataMap: unknown, topFn: unknown, wopts: unknown, tag: unknown, acc: unknown): unknown {
  if ((chunks === null)) {
    return reverse(acc);
  } else {
    const raw = [(id0 + ((k + 1n) * 10000000n)), head(chunks), cmodw, dataKinds, fnLblMap, dataMap, topFn, wopts];
    const item = ((tag === null) ? raw : cons(tag, raw));
    return xaAirM4bMkHfnTasks(tail(chunks), al_wrap((k + 1n)), id0, cmodw, dataKinds, fnLblMap, dataMap, topFn, wopts, tag, cons(item, acc));
  }
}

/**
 * `pmap-vec` worker for a non-JIT fused wave: dispatches deferred type check (`tychk`), runtime prep (`rtprep`),
 * `bclo-tbl` construction (`bclotbl`), `ipa-hrel`/`kd-seeds`, order-preserving small-module buckets, and fused chunks.
 */
export function xaAirM4bChkWaveWorker(task: unknown): unknown {
  const tag = head(task);
  if (al_eq(tag, sym("tychk"))) {
    return xaAirRunDeferredChk(tail(task));
  } else if (al_eq(tag, sym("rtprep"))) {
    return xaAirM4bRtPrep(tail(task));
  } else if (al_eq(tag, sym("bclotbl"))) {
    return xaAirRtBcloTable();
  } else if (al_eq(tag, sym("hrel"))) {
    return xaAirIpaHrelMod(head(tail(task)), tail(tail(task)));
  } else if (al_eq(tag, sym("kdseeds"))) {
    return xaAirOptKdCollectSeeds(head(tail(task)), tail(tail(task)));
  } else if (al_eq(tag, sym("kdscan"))) {
    return xaAirM4bKdScanOnly(head(tail(task)), tail(tail(task)));
  } else if (al_eq(tag, sym("h2l"))) {
    return xaAirM4bParH2lBucket(tail(task));
  } else if (al_eq(tag, sym("hl1"))) {
    return xaAirM4bParHl1Bucket(tail(task));
  } else if (al_eq(tag, sym("lpre"))) {
    return xaAirM4bParLpreBucket(tail(task));
  } else if (al_eq(tag, sym("lpost"))) {
    return xaAirM4bParLpostBucket(tail(task));
  } else if (al_eq(tag, sym("r2post"))) {
    return xaAirM4bParR2postBucket(tail(task));
  } else if (al_eq(tag, sym("hfn"))) {
    return xaAirM4bParFusedHfuncChunk(tail(task));
  } else {
    return xaAirM4bParFusedChunk(tail(task));
  }
}

/**
 * Runtime work a shaken static M4b compile needs from no user runtime reference, run as one more task of the fused user
 * wave (a worker that finished its chunks takes it while the slowest chunk finishes) instead of on the critical path
 * after the wave: the trampoline stream at the static code offset, the parsed non-PAL portable data records with their
 * builtin closures, the builtin closures of a module's data and quotes and of AIR data, the template index and the
 * template reachability closure of the roots every static ELF keeps (nil without complete templates). Transferring
 * them back costs the main thread far less than building them. `task` is (cmodp-or-nil ir-data-or-nil cli-main-p o2-p).
 * Returns #(trampoline-sst data-items cmod-bclos data-bclos visited index cli-main-p compact-p).
 */
export function xaAirM4bRtPrep(task: unknown): unknown {
  return xaAirM4bRtPrepIndex(task, xaCompTmplIndex(xaAirM4bTmplTexts()));
}

/** `xa-air-m4b-rt-prep` over a given template index (the template generator checks freshly built tables with it). */
export function xaAirM4bRtPrepIndex(task: unknown, index: unknown): unknown {
  const cmodp = nth(0n, task);
  const md = nth(1n, task);
  const cliMainP = nth(2n, task);
  const bcloTbl = xaAirRtBcloTable();
  const pal = xaAirRtPalData();
  const compactP = true;
  const prepAlts = cons(cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"), xaAirRtStandaloneJitAlts());
  const li = xaAirM4bTmplStandaloneLinkInfoAlts(index, prepAlts);
  return [
    xaStreamAddIr(xaAirM4bTrampolineIrOpts(cliMainP), 4194304n, xaStreamNew(xaElfCodeOff(), null)),
    xaAirRtStaticDataItems(xaAirRtFullDataFormsPal(pal), xaAirM4bStaticPalLabels(pal), bcloTbl, null),
    ((cmodp === null) ? null : xaAirRtCollectBcloRefs(null, cmodp)),
    ((md === null) ? null : reverse(tail(xaAirRtScanSexpBclos(md, bcloTbl, new Map(), null)))),
    (
      (li === null)
        ? null
        : xaAirM4bTmplReach(
          xaAirM4bTmplErrRoots(head(li), xaRevPrepend(xaAirRtShakeCoreRoots(), xaAirM4bStaticRtRoots())),
          new Map(),
          nth(2n, li),
          head(tail(li)),
          bcloTbl,
          index
        )
    ),
    index,
    cliMainP,
    compactP
  ];
}

/** The PAL-only data labels a static x86-64 ELF drops unconditionally (keeping `rt_d_ffi_*` gated by `rt_ffi_trap_msg`). */
export function xaAirM4bStaticPalLabels(pal: unknown): unknown {
  if (al_truthy(xaAirRtStaticTargetP("x86-64"))) {
    return xaAirRtPalNonffiLabelSet(pal, new Map());
  } else {
    return new Map();
  }
}

/** Collect `v[i..k)` into a fresh vector, walking `k` down (used to drop the deferred-check slot from wave results). */
export function xaAirVecFromLoop(v: unknown, i: unknown, k: unknown, acc: unknown): unknown {
  if ((k <= i)) {
    return xaAirListToVec(acc);
  } else {
    return xaAirVecFromLoop(v, i, al_wrap((k - 1n)), cons(al_at(v, al_wrap((k - 1n))), acc));
  }
}

/** Scan a `cmod`'s data and quote lists for builtin-closure references using a pre-built `bclo-tbl`. */
// local
function xaAirM4bCmodBclosTbl(cmod: unknown, bcloTbl: unknown): unknown {
  const d = xaCmodXcmdata(cmod);
  const q = xaCmodXcmquos(cmod);
  if (((d === null) && (q === null))) {
    return null;
  } else {
    const r0 = ((d === null) ? cons(new Map(), null) : xaAirRtScanSexpBclos(d, bcloTbl, new Map(), null));
    const r1 = ((q === null) ? r0 : xaAirRtScanSexpBclos(q, bcloTbl, head(r0), tail(r0)));
    return reverse(tail(r1));
  }
}

/**
 * Results of a fused wave `tasks` (`hfn` or `def` chunk tasks) plus optional runtime preparation task `prep`
 * and deferred type check `chk`. Places `tychk` (and `rtprep` when present) at the head of the task vector so
 * long validation runs overlap from t=0 instead of forming a wave-end straggler. Returns (chunk-results . preparation).
 */
export function xaAirM4bPmapFused(tasks: unknown, tag: unknown, chk: unknown, prep: unknown): unknown {
  const n = al_len(tasks);
  if (((prep === null) && (chk === null))) {
    return cons(
      pmapVec((al_eq(tag, sym("hfn")) ? xaAirM4bParFusedHfuncChunk : xaAirM4bParFusedChunk), tasks),
      null
    );
  } else if ((prep === null)) {
    const tlist = cons(cons(sym("tychk"), chk), xaAirM4bTagTasksLoop(tasks, tag, al_wrap((n - 1n)), null));
    const rv = pmapVec(xaAirM4bChkWaveWorker, xaAirListToVec(tlist));
    return cons(xaAirVecFromLoop(rv, 1n, al_wrap((n + 1n)), null), null);
  } else if ((chk === null)) {
    const tlist = cons(cons(sym("rtprep"), prep), xaAirM4bTagTasksLoop(tasks, tag, al_wrap((n - 1n)), null));
    const rv = pmapVec(xaAirM4bChkWaveWorker, xaAirListToVec(tlist));
    return cons(xaAirVecFromLoop(rv, 1n, al_wrap((n + 1n)), null), al_at(rv, 0n));
  } else {
    const tlist = cons(
      cons(sym("tychk"), chk),
      cons(cons(sym("rtprep"), prep), xaAirM4bTagTasksLoop(tasks, tag, al_wrap((n - 1n)), null))
    );
    const rv = pmapVec(xaAirM4bChkWaveWorker, xaAirListToVec(tlist));
    return cons(xaAirVecFromLoop(rv, 2n, al_wrap((n + 2n)), null), al_at(rv, 1n));
  }
}

/** Tag every task of `tasks[0..i]` with `tag`, preserving order. */
export function xaAirM4bTagTasksLoop(tasks: unknown, tag: unknown, i: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    return xaAirM4bTagTasksLoop(tasks, tag, al_wrap((i - 1n)), cons(cons(tag, al_at(tasks, i)), acc));
  }
}

/**
 * Execute User chunks, optional Top chunk, and the single full RT worker in ONE `pmap-vec` wave for full-JIT builds,
 * hiding all RT loading, template indexing, and linking completely behind user codegen, then emit the deterministic ELF64.
 * A pending deferred type check `chk` runs at task index 0 so it never becomes a tail straggler after user chunks.
 */
export function xaAirM4bFinishUnifiedJit(cmodp: unknown, topFn: unknown, userTasks: unknown, topTask: unknown, kUser: unknown, idBase: unknown, chk: unknown): unknown {
  const hasTop = al_bool((!(topTask === null)));
  const rtOff = (al_truthy(hasTop) ? al_wrap((kUser + 1n)) : kUser);
  const cmodwRt = xaAirStripCmodWorker(cmodp, xaCmodXcmprof(cmodp));
  const idRt = (idBase + ((rtOff + 3n) * 10000000n));
  const rtTask = cons(sym("rt-full"), [idRt, cmodwRt]);
  const tailTasks = (al_truthy(hasTop) ? [topTask, rtTask] : [rtTask]);
  const allList = xaAppendFast(userTasks, tailTasks);
  const resVec = (
    (chk === null)
      ? pmapVec(xaAirM4bUnifiedWorker, xaAirListToVec(allList))
      : (() => {
        const rv = pmapVec(xaAirM4bUnifiedWorker, xaAirListToVec(cons(cons(sym("tychk"), chk), allList)));
        return xaAirVecFromLoop(rv, 1n, al_len(rv), null);
      })()
  );
  const jitNoteP = xaAirM4bJitNoteP(true, cmodp);
  const sst0 = xaStreamNew((al_truthy(jitNoteP) ? xaElfAirJitCodeOff() : xaElfCodeOff()), null);
  const sst1a = xaStreamAddIr(xaAirM4bTrampolineIr(), 4194304n, sst0);
  const sst1 = xaStreamAddIr(xaAirM4bJitCompatIr(), 4194304n, sst1a);
  const rpos0 = head(sst1);
  const rpad0 = xaAlign32Pad(rpos0);
  const rpr = xaParMergeChunksRange(
    resVec,
    rtOff,
    al_wrap((rtOff + 1n)),
    cmodp,
    4194304n,
    al_wrap((rpos0 + rpad0)),
    nth(1n, sst1),
    xaPushNops(rpad0, nth(2n, sst1)),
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
  const cmod0d = head(rpr);
  const sst2 = tail(rpr);
  const rtJitCands = nth(11n, al_at(resVec, rtOff));
  const bcloRefs = mapKeys(xaAirRtBcloTable());
  const rtData0 = xaAirM4bRtDataOpts(bcloRefs, null);
  const defLbls = xaAirM4bCollectDataLbls(rtData0, xaLblPut("xa_bss_base", true, nth(1n, sst2)));
  const jitSyms = xaAirRtFilterDefinedSyms(rtJitCands, defLbls, null);
  const upos0 = head(sst2);
  const upad0 = xaAlign32Pad(upos0);
  const fpr = xaParMergeChunksRange(
    resVec,
    0n,
    kUser,
    cmod0d,
    4194304n,
    al_wrap((upos0 + upad0)),
    nth(1n, sst2),
    xaPushNops(upad0, nth(2n, sst2)),
    xaCmodXcmcold(cmod0d),
    xaCmodXcmsyms(cmod0d),
    xaCmodXcmsymord(cmod0d),
    xaCmodXcmstrs(cmod0d),
    xaCmodXcmstrord(cmod0d),
    xaCmodXcmbigs(cmod0d),
    xaCmodXcmbigord(cmod0d),
    xaCmodXcmquos(cmod0d),
    xaCmodXcmdata(cmod0d),
    true
  );
  const topCres = (al_truthy(hasTop) ? al_at(resVec, kUser) : null);
  const cmod1a = xaCmodUpd(head(fpr), _code, null);
  const cmod1b = ((topCres === null) ? cmod1a : xaAirMergeChunkCmod(topCres, cmod1a));
  const cmod1 = xaCmodUpd(cmod1b, _id, (idBase + ((rtOff + 5n) * 10000000n)));
  const sst3 = tail(fpr);
  const iq = xaAirM4bCompileInitProgramQs(cmod1, topFn, sst3);
  const ipr = head(iq);
  const modf = head(ipr);
  const sstf0 = tail(ipr);
  const sstf = ((topCres === null) ? sstf0 : xaAirAppendChunkCode(topCres, 4194304n, sstf0));
  const rtdata = xaAirM4bRtDataOpts(bcloRefs, jitSyms);
  const udata = xaAirM4bUserDataQs(modf, tail(iq));
  return xaDwarfFinishElf(modf, sstf, rtdata, udata, (al_truthy(jitNoteP) ? ("M4B_X64_" + "JIT_V01") : null));
}

/**
 * Compile already-lowered AIR-H functions in a parallel fused pipeline (LPT chunks + single-wave RT overlap when JIT),
 * overlapping `bclo-tbl`, deferred `chk`, and (at `-O2`) `ipa-hrel` behind user codegen with exact hit recompilation.
 */
export function xaAirM4bFinishHmodPar(cmod0: unknown, topFn: unknown, prof: unknown, hfuncs: unknown, modData: unknown, chk: unknown): unknown {
  const fnLblMap0 = xaAirBuildFnLblMap(cmod0, topFn);
  const dk0 = xaAirH2lBuildDataKinds(modData, new Map());
  const hfuncs0 = (
    (al_truthy(xaAirM4bRmvAnyP(hfuncs)) && (!al_truthy(xaAirM4bAnyRawMvP(hfuncs))))
      ? xaAirW13bPromoteMod(hfuncs, dk0)
      : hfuncs
  );
  const wcr = xaAirWproofCertifyFnsOpt(hfuncs0, dk0);
  const dataKinds = tail(wcr);
  const o2P = xaCmodO2P(cmod0);
  const hjit = xaAirM4bHfuncsJitP(hfuncs0);
  const cmodDSc = (
    al_truthy(hjit)
      ? cons(new Map(), null)
      : xaAirM4bScanSexpBclos(xaCmodXcmdata(cmod0), sym("raw"), new Map(), null)
  );
  const cmodQSc = (
    al_truthy(hjit)
      ? cmodDSc
      : xaAirM4bScanSexpBclos(xaCmodXcmquos(cmod0), sym("raw"), head(cmodDSc), tail(cmodDSc))
  );
  const mdRawSc = (
    (al_truthy(hjit) || (modData === null))
      ? cmodQSc
      : xaAirM4bScanSexpBclos(modData, sym("raw"), head(cmodQSc), tail(cmodQSc))
  );
  const preJitP = (al_truthy(hjit) ? hjit : xaAirM4bAnyFullRuntimeRefP(tail(mdRawSc)));
  const specHrelP = null;
  const kdCtx = (al_truthy(specHrelP) ? xaAirM4bKdScanOnly(head(wcr), modData) : (al_truthy(o2P) ? xaAirOptKdCollectSeeds(head(wcr), modData) : xaAirM4bKdScanOnly(head(wcr), modData)));
  const ptw = (
    (al_truthy(o2P) && (prof === null))
      ? xaAirPwfPtwParPrep(head(wcr), dataKinds, modData, fnLblMap0)
      : [head(wcr), null, null]
  );
  const regFns = ((nth(2n, ptw) === null) ? hfuncs0 : xaAppendFast(hfuncs0, nth(2n, ptw)));
  const fnLblMap1 = xaAirRegLiftedLamsLoop(regFns, fnLblMap0, 0n);
  const cmod0b = xaAirEmitLamClos(regFns, fnLblMap1, topFn, cmod0);
  const fnLblMap = xaBeX64FpxLabelMap(fnLblMap1);
  const dataMap = xaAirBuildDataMapLoop(modData, new Map());
  const cmodp = xaAirPreinternDataLoop(modData, cmod0b);
  const fSp = xaAirSplitTopFn(nth(0n, ptw), topFn, xaCmodXcmfuns(cmodp), null, null);
  const lSp = (
    (nth(1n, ptw) === null)
      ? cons(null, null)
      : xaAirSplitTopFn(nth(1n, ptw), topFn, xaCmodXcmfuns(cmodp), null, null)
  );
  const uHfns = ((head(lSp) === null) ? head(fSp) : xaAppendFast(head(fSp), xaAirPwfPtwTag(head(lSp), null)));
  const topHfns = ((tail(lSp) === null) ? tail(fSp) : xaAppendFast(tail(fSp), xaAirPwfPtwTag(tail(lSp), null)));
  const cmodw = xaAirM4bWorkerCmod(cmodp, prof);
  const id0 = xaCmodXcmid(cmodp);
  const nU = xaListLen(uHfns);
  const nchunks = xaAirChooseNchunks(nU, preJitP);
  const uWeighted = (
    al_truthy(xaSbHasP(xaAirWproofTblKey(), dataKinds))
      ? xaAirWeightHfnsLoop(uHfns, null)
      : xaAirWeightHfnsOrigLoop(uHfns, xaAirHfnWeightMap(hfuncs0, new Map()), null)
  );
  const uChunks = xaAirLptPartition(uWeighted, nchunks);
  const kUser = xaListLen(uChunks);
  const target = xaAirRaTargetX64();
  const ptwFacts = (
    (head(lSp) === null)
      ? null
      : cons(xaBeX64ComputeNogcFns(head(lSp)), xaBeX64ComputeNhrFns(head(lSp)))
  );
  const wopts = (
    al_truthy(preJitP)
      ? [preJitP, prof, null, target, kdCtx, ptwFacts]
      : [preJitP, prof, sym("raw"), target, kdCtx, ptwFacts, specHrelP]
  );
  if (al_truthy(preJitP)) {
    const uTasks = xaAirM4bMkHfnTasks(uChunks, 0n, id0, cmodw, dataKinds, fnLblMap, dataMap, topFn, wopts, sym("hfn"), null);
    const topTask = (
      (topHfns === null)
        ? null
        : cons(
          sym("hfn"),
          [(id0 + ((kUser + 1n) * 10000000n)), topHfns, cmodw, dataKinds, fnLblMap, dataMap, topFn, wopts]
        )
    );
    return xaAirM4bFinishUnifiedJit(cmodp, topFn, uTasks, topTask, kUser, id0, chk);
  } else {
    const uTasks = xaAirM4bMkHfnTasks(uChunks, 0n, id0, cmodw, dataKinds, fnLblMap, dataMap, topFn, wopts, null, null);
    const hasTop = al_bool((!(topHfns === null)));
    const allTasks = xaAirListToVec(
      (
        al_truthy(hasTop)
          ? xaAppendFast(
            uTasks,
            [[(id0 + ((kUser + 1n) * 10000000n)), topHfns, cmodw, dataKinds, fnLblMap, dataMap, topFn, wopts]]
          )
          : uTasks
      )
    );
    const wr = xaAirM4bPmapHfnSpec(allTasks, chk, (al_truthy(specHrelP) ? cons(head(wcr), modData) : null), kdCtx);
    const rawVec = nth(0n, wr);
    const bcloTbl = nth(1n, wr);
    const topRaw = (al_truthy(hasTop) ? al_at(rawVec, kUser) : null);
    const unp0 = xaAirM4bUnpackFusedLoop(rawVec, 0n, kUser, null, preJitP, new Map(), null, new Map(), null, 0n);
    const unp = (
      (topRaw === null)
        ? unp0
        : (() => {
          const tUnp = xaAirM4bUnpackFusedLoop([topRaw], 0n, 1n, null, nth(1n, unp0), new Map(), null, new Map(), null, nth(4n, unp0));
          const tj = nth(1n, tUnp);
          const tb = (al_truthy(tj) ? null : xaAirM4bMergeBclos(nth(2n, tUnp), nth(2n, unp0)));
          const tr = (al_truthy(tj) ? null : xaAppendFast(nth(3n, tUnp), nth(3n, unp0)));
          return [nth(0n, unp0), tj, tb, tr, nth(4n, tUnp)];
        })()
    );
    const userResVec = nth(0n, unp);
    const topCres = ((topRaw === null) ? null : nth(0n, topRaw));
    const jitChunks = nth(1n, unp);
    const chunkBclos = (al_truthy(jitChunks) ? null : xaAirM4bFilterBclos(nth(2n, unp), bcloTbl, null));
    const uRefs = nth(3n, unp);
    const qsRoots = xaAirM4bQsRoots(nth(4n, unp));
    const mdBclos = (
      (al_truthy(jitChunks) || (modData === null))
        ? null
        : reverse(tail(xaAirRtScanSexpBclos(modData, bcloTbl, new Map(), null)))
    );
    const cmodBclos = (al_truthy(jitChunks) ? null : xaAirM4bCmodBclosTbl(cmodp, bcloTbl));
    const bcloRefs0 = (
      al_truthy(jitChunks)
        ? null
        : xaAirM4bMergeBclos(chunkBclos, xaAirM4bMergeBclos(mdBclos, cmodBclos))
    );
    const usesJitP = (al_truthy(jitChunks) ? jitChunks : xaAirM4bAnyFullRuntimeRefP(bcloRefs0));
    if (((!al_truthy(preJitP)) && al_truthy(usesJitP) && (xaCmodSandboxP(cmodp) === null))) {
      const woptsJ = [true, prof, null, target, kdCtx, ptwFacts];
      const uTasksJ = xaAirM4bMkHfnTasks(uChunks, 0n, id0, cmodw, dataKinds, fnLblMap, dataMap, topFn, woptsJ, sym("hfn"), null);
      const topTaskJ = (
        (topHfns === null)
          ? null
          : cons(
            sym("hfn"),
            [(id0 + ((kUser + 1n) * 10000000n)), topHfns, cmodw, dataKinds, fnLblMap, dataMap, topFn, woptsJ]
          )
      );
      return xaAirM4bFinishUnifiedJit(cmodp, topFn, uTasksJ, topTaskJ, kUser, id0, null);
    } else {
      const jitNoteP = xaAirM4bJitNoteP(usesJitP, cmodp);
      const cmodRt0 = xaCmodUpd(cmodp, _id, (id0 + ((kUser + 3n) * 10000000n)));
      const s2 = xaAirM4bStage2RtPrepTbl(uRefs, cmodRt0, usesJitP, bcloRefs0, qsRoots, jitNoteP, null, true, bcloTbl);
      const cmod0d = nth(0n, s2);
      const sst2 = nth(1n, s2);
      const bcloRefs = nth(2n, s2);
      const jitSyms = nth(3n, s2);
      const pos0 = head(sst2);
      const pad0 = (al_truthy(xaCmodO2P(cmod0d)) ? xaAlign32Pad(pos0) : 0n);
      const pos0a = al_wrap((pos0 + pad0));
      const acc0a = xaPushNops(pad0, nth(2n, sst2));
      const fpr = xaParMergeChunksOpts(
        userResVec,
        0n,
        cmod0d,
        4194304n,
        pos0a,
        nth(1n, sst2),
        acc0a,
        xaCmodXcmcold(cmod0d),
        xaCmodXcmsyms(cmod0d),
        xaCmodXcmsymord(cmod0d),
        xaCmodXcmstrs(cmod0d),
        xaCmodXcmstrord(cmod0d),
        xaCmodXcmbigs(cmod0d),
        xaCmodXcmbigord(cmod0d),
        xaCmodXcmquos(cmod0d),
        xaCmodXcmdata(cmod0d),
        true
      );
      const cmod1a = xaCmodUpd(head(fpr), _code, null);
      const cmod1 = ((topCres === null) ? cmod1a : xaAirMergeChunkCmod(topCres, cmod1a));
      const sst3 = tail(fpr);
      const iq = xaAirM4bCompileInitProgramQs(cmod1, topFn, sst3);
      const ipr = head(iq);
      const modf = head(ipr);
      const sstf0 = tail(ipr);
      const sstf = ((topCres === null) ? sstf0 : xaAirAppendChunkCode(topCres, 4194304n, sstf0));
      const bcloRefsF = (
        al_truthy(usesJitP)
          ? bcloRefs
          : xaAirM4bMergeBclos(bcloRefs, xaAirM4bCmodBclosTbl(modf, bcloTbl))
      );
      const udata = xaAirM4bUserDataQs(modf, tail(iq));
      const rtdata = xaAirM4bRtDataForLiveTbl(bcloRefsF, jitSyms, usesJitP, sstf, udata, bcloTbl);
      return xaDwarfFinishElf(modf, sstf, rtdata, udata, (al_truthy(jitNoteP) ? ("M4B_X64_" + "JIT_V01") : null));
    }
  }
}

/** The candidates of `cands` the private screen picked (plan count >= 1). */
// local
function xaAirM4bInlinePrivateCands(names: unknown, cands: unknown, plan: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else if (((plan.get(head(names)) ?? null) > 0n)) {
    return xaAirM4bInlinePrivateCands(tail(names), cands, plan, mapPut(acc, head(names), (cands.get(head(names)) ?? null)));
  } else {
    return xaAirM4bInlinePrivateCands(tail(names), cands, plan, acc);
  }
}

/** The private names (plan entry >= 0) among `names`: only those may be dropped once nothing references them. */
// local
function xaAirM4bInlineShakeable(names: unknown, plan: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else if (((plan.get(head(names)) ?? null) >= 0n)) {
    return xaAirM4bInlineShakeable(tail(names), plan, mapPut(acc, head(names), true));
  } else {
    return xaAirM4bInlineShakeable(tail(names), plan, acc);
  }
}

/** True when a block of `bs` from `i` on is a loop header. */
// local
function xaAirM4bBlksLoopP(bs: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(bs, i)), "loop-header"))) {
    return true;
  } else {
    return xaAirM4bBlksLoopP(bs, al_wrap((i + 1n)), n);
  }
}

/**
 * AIR-H instruction count of `fn`, the thin budget's size measure (blocks cost nothing there: the straight-line blocks
 * an inlined site leaves behind are merged or fall through after legalization).
 */
// local
function xaAirM4bFnInsts(fn: unknown): unknown {
  const bs = xaAirFnBlocks(fn);
  return xaAirOptHInlineCountInstsBlks(bs, 0n, al_len(bs), 0n);
}

/** Summed AIR-H instruction count of `fns`. */
// local
function xaAirM4bFnsInsts(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    return xaAirM4bFnsInsts(tail(fns), al_wrap((acc + xaAirM4bFnInsts(head(fns)))));
  }
}

/**
 * One thin pass over `fns`: rewrite each function whose loop-carrying status equals `loops` with the thin callees `tc`,
 * keeping a rewrite only while the summed instruction growth fits `room`. Returns `(fns room changed)`.
 */
// local
function xaAirM4bThinPass(fns: unknown, tc: unknown, thin: unknown, loops: unknown, room: unknown, changed: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return [reverse(acc), room, changed];
  } else {
    const fn = head(fns);
    const bs = xaAirFnBlocks(fn);
    const take = (al_bool((room > 0n)) && al_eq(loops, xaAirM4bBlksLoopP(bs, 0n, al_len(bs))));
    const nf = (al_truthy(take) ? head(xaAirM4bInlineAirFns([fn], tc, thin, null)) : fn);
    const d = (al_eq(nf, fn) ? 0n : al_wrap((xaAirM4bFnInsts(nf) - xaAirM4bFnInsts(fn))));
    const ok = (al_bool((!(al_eq(nf, fn)))) && al_bool((d <= room)));
    return xaAirM4bThinPass(tail(fns), tc, thin, loops, (al_truthy(ok) ? al_wrap((room - d)) : room), (al_truthy(changed) ? changed : ok), cons((al_truthy(ok) ? nf : fn), acc));
  }
}

/** Index each function name to its declared AIR return-type list (mirrors `xa-air-opt-h-inline-build-rets-map`). */
// local
/** @unique acc: !map, -> !map */
function xaAirM4bInlRetsMap(fns: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    return xaAirM4bInlRetsMap(tail(fns), mapPut(acc, xaAirFnName(fn), xaAirFnRets(fn)));
  }
}

/** Post-inline fold + single-pred CFG simplification on one changed `-O2` `loop-opt` function. */
// local
function xaAirM4bInlFoldOne(fn: unknown): unknown {
  const f1 = xaAirOptHFnWithLiterals(fn, null);
  const bs = xaAirFnBlocks(f1);
  const nb = al_len(bs);
  if (((nb <= 1n) || al_truthy(xaAirOptHasHandlerP(bs, 0n, nb)))) {
    return f1;
  } else {
    const sc = xaAirOptLSimpCfgCore(bs, bs, xaAirFnBlkidx(f1), xaAirFnValtbl(f1), null, null, true);
    if ((nth(2n, sc) === null)) {
      return f1;
    } else {
      return xaAirOptHFnWithLiterals(xaAirOptRebuildFnBi(f1, nth(0n, sc), nth(1n, sc)), null);
    }
  }
}

/** Tag each function of `fns` as `(weight . (idx . fn))` for LPT-balanced parallel local inlining. */
// local
function xaAirM4bInlWeightIdx(fns: unknown, idx: bigint, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    return xaAirM4bInlWeightIdx(tail(fns), al_wrap((idx + 1n)), cons(cons(xaAirHfnWeight(fn), cons(idx, fn)), acc));
  }
}

/** Pack LPT buckets of `(idx . fn)` pairs into `pmap-vec` tasks sharing `cand-map`, `fix-m`, and `fold-p`. */
// local
function xaAirM4bInlMkTasks(buckets: unknown, candMap: unknown, fixM: unknown, foldP: unknown, acc: unknown): unknown {
  if ((buckets === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirM4bInlMkTasks(tail(buckets), candMap, fixM, foldP, cons([head(buckets), candMap, fixM, foldP], acc));
  }
}

/**
 * Worker inner loop running `xa-air-opt-h-inline-fn` and optional inter-pass `-O2` fold on one LPT bucket,
 * returning only `(idx . new-fn)` entries for functions that actually changed (zero transfer for unchanged functions).
 */
// local
function xaAirM4bInlChunkLoop(items: unknown, candMap: unknown, fixM: unknown, foldP: unknown, edits: unknown): unknown {
  if ((items === null)) {
    return edits;
  } else {
    const it = head(items);
    const idx = head(it);
    const fn = tail(it);
    const f1 = xaAirOptHInlineFn(fn, candMap, fixM);
    if (al_eq(f1, fn)) {
      return xaAirM4bInlChunkLoop(tail(items), candMap, fixM, foldP, edits);
    } else {
      const f2 = ((al_truthy(foldP) && al_truthy(xaAirIpaLoopOptP(f1))) ? xaAirM4bInlFoldOne(f1) : f1);
      return xaAirM4bInlChunkLoop(tail(items), candMap, fixM, foldP, cons(cons(idx, f2), edits));
    }
  }
}

/** `pmap-vec` worker for one parallel AIR-H local-inlining LPT bucket. */
// local
function xaAirM4bInlChunkWorker(task: unknown): unknown {
  return xaAirM4bInlChunkLoop(nth(0n, task), nth(1n, task), nth(2n, task), nth(3n, task), null);
}

/** Insert one bucket's `(idx . new-fn)` edits into `!map` `emap`. */
// local
/** @unique emap: !map, -> !map */
function xaAirM4bInlPutEdits(edits: unknown, emap: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((edits === null)) {
    return emap;
  } else {
    const e = head(edits);
    return xaAirM4bInlPutEdits(tail(edits), mapPut(emap, head(e), tail(e)));
  }
}

/** Merge all parallel local-inlining worker edit lists in `rv[i..n)` into one `!map`. */
// local
/** @unique emap: !map, -> !map */
function xaAirM4bInlCollectEdits(rv: unknown, i: bigint, n: bigint, emap: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((i >= n)) {
    return emap;
  } else {
    return xaAirM4bInlCollectEdits(rv, al_wrap((i + 1n)), n, xaAirM4bInlPutEdits(al_at(rv, i), emap));
  }
}

/** Splice changed functions from `emap` back into `fns` in exact module order, keeping `eq` identity on unchanged entries. */
// local
function xaAirM4bInlSplice(fns: unknown, idx: bigint, emap: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const hit = (emap.get(idx) ?? null);
    return xaAirM4bInlSplice(tail(fns), al_wrap((idx + 1n)), emap, cons(((hit === null) ? head(fns) : hit), acc));
  }
}

/** Parallel bit-identical round of `xa-air-opt-h-inline-local-fns` (fusing `inline-fn` and inter-pass `-O2` fold). */
// local
function xaAirM4bInlPassLoop(funcs: unknown, dataKinds: unknown, retsMap: unknown, candMap: unknown, rem: bigint): unknown {
  if (((rem <= 0n) || (al_len(candMap) === 0n))) {
    return funcs;
  } else {
    const devirtFns = xaAirOptParTcDevirtFns(funcs, funcs, candMap);
    const candMap2 = (
      al_eq(devirtFns, funcs)
        ? candMap
        : xaAirOptHInlineUpdateCands(funcs, devirtFns, dataKinds, retsMap, candMap)
    );
    const fixM = (
      al_truthy(xaAirOptHMvCandsP(mapKeys(candMap2), candMap2))
        ? xaAirOptHFnSlotFixBuild(xaAirOptHFilterMvFns(devirtFns, null))
        : new Map()
    );
    const foldP = al_bool((rem > 1n));
    const bks = xaAirLptPartition(xaAirM4bInlWeightIdx(devirtFns, 0n, null), 16n);
    const rv = pmapVec(xaAirM4bInlChunkWorker, xaAirM4bInlMkTasks(bks, candMap2, fixM, foldP, null));
    const emap = xaAirM4bInlCollectEdits(rv, 0n, al_len(rv), new Map());
    if ((al_len(emap) === 0n)) {
      return devirtFns;
    } else {
      const pass1b = xaAirM4bInlSplice(devirtFns, 0n, emap, null);
      if ((!al_truthy(foldP))) {
        return pass1b;
      } else {
        const candNext = xaAirOptHInlineUpdateCands(devirtFns, pass1b, dataKinds, retsMap, candMap2);
        return xaAirM4bInlPassLoop(pass1b, dataKinds, retsMap, candNext, al_wrap((rem - 1n)));
      }
    }
  }
}

/** Split `funcs` into `k` contiguous chunks of size `q` (+1 for the first `r`) for parallel candidate screening. */
// local
function xaAirM4bInlCandsTasks(funcs: unknown, i: bigint, k: bigint, q: bigint, r: bigint, dataKinds: unknown, retsMap: unknown, acc: unknown): unknown {
  if ((i >= k)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const sz = ((i < r) ? al_wrap((q + 1n)) : q);
    const pr = xaTakeDrop(funcs, sz, null);
    return xaAirM4bInlCandsTasks(tail(pr), al_wrap((i + 1n)), k, q, r, dataKinds, retsMap, cons([head(pr), dataKinds, retsMap], acc));
  }
}

/** `pmap-vec` worker returning only the eligible `(name . fn)` pairs for one candidate-screening slice. */
// local
function xaAirM4bInlCandsWorker(task: unknown): unknown {
  const cm = xaAirOptHInlineBuildCandsLoop(nth(0n, task), nth(1n, task), nth(2n, task), new Map());
  return xaAirM4bInlMapToPairs(mapKeys(cm), cm, null);
}

/** Convert a small map `m` into `(key . val)` pairs for lightweight `pmap-vec` return. */
// local
function xaAirM4bInlMapToPairs(ks: unknown, m: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirM4bInlMapToPairs(tail(ks), m, cons(cons(head(ks), (m.get(head(ks)) ?? null)), acc));
  }
}

/** Merge worker candidate pair lists `rv[i..n)` into one `!map`. */
// local
/** @unique acc: !map, -> !map */
function xaAirM4bInlMergeCands(rv: unknown, i: bigint, n: bigint, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirM4bInlMergeCands(rv, al_wrap((i + 1n)), n, xaAirM4bInlPutEdits(al_at(rv, i), acc));
  }
}

/** Parallel bit-identical twin of `xa-air-opt-h-inline-local-fns` for large M4b modules (`>= 64` functions). */
// local
function xaAirM4bInlineLocalPar(funcs: unknown, dataKinds: unknown): unknown {
  const n = xaListLen(funcs);
  if ((n < 64n)) {
    return xaAirOptHInlineLocalFns(funcs, dataKinds);
  } else {
    const retsMap = xaAirM4bInlRetsMap(funcs, new Map());
    const candMap = (
      (n < 256n)
        ? xaAirOptHInlineBuildCandsLoop(funcs, dataKinds, retsMap, new Map())
        : (() => {
          const k = 8n;
          const q = al_wrap(al_div(n, k));
          const r = al_wrap((n - al_wrap((q * k))));
          const rv = pmapVec(xaAirM4bInlCandsWorker, xaAirM4bInlCandsTasks(funcs, 0n, k, q, r, dataKinds, retsMap, null));
          return xaAirM4bInlMergeCands(rv, 0n, al_len(rv), new Map());
        })()
    );
    return xaAirM4bInlPassLoop(funcs, dataKinds, retsMap, candMap, (al_truthy(xaAirOptParAnyLoopOptP(funcs)) ? 4n : 2n));
  }
}

/** Worker rewriting one bucket of `(idx . fn)` pairs with `xa-air-m4b-inline-air-one`, returning only changed entries. */
// local
function xaAirM4bAirInlChunkLoop(items: unknown, cands: unknown, thin: unknown, edits: unknown): unknown {
  if ((items === null)) {
    return edits;
  } else {
    const it = head(items);
    const fn = tail(it);
    const nf = xaAirM4bInlineAirOne(fn, cands, thin);
    return xaAirM4bAirInlChunkLoop(tail(items), cands, thin, (al_eq(nf, fn) ? edits : cons(cons(head(it), nf), edits)));
  }
}

/** `pmap-vec` worker for parallel `xa-air-m4b-inline-air-fns`. */
// local
function xaAirM4bAirInlWorker(task: unknown): unknown {
  return xaAirM4bAirInlChunkLoop(nth(0n, task), nth(1n, task), nth(2n, task), null);
}

/** Pack LPT buckets for `xa-air-m4b-air-inl-worker`. */
// local
function xaAirM4bAirInlTasks(buckets: unknown, cands: unknown, thin: unknown, acc: unknown): unknown {
  if ((buckets === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirM4bAirInlTasks(tail(buckets), cands, thin, cons([head(buckets), cands, thin], acc));
  }
}

/** Parallel bit-identical twin of `xa-air-m4b-inline-air-fns`, returning `fns` unchanged when no site matched. */
// local
function xaAirM4bInlineAirFnsPar(fns: unknown, cands: unknown, thin: unknown): unknown {
  if ((xaListLen(fns) < 64n)) {
    return xaAirM4bInlineAirFns(fns, cands, thin, null);
  } else {
    const bks = xaAirLptPartition(xaAirM4bInlWeightIdx(fns, 0n, null), 16n);
    const rv = pmapVec(xaAirM4bAirInlWorker, xaAirM4bAirInlTasks(bks, cands, thin, null));
    const emap = xaAirM4bInlCollectEdits(rv, 0n, al_len(rv), new Map());
    if ((al_len(emap) === 0n)) {
      return fns;
    } else {
      return xaAirM4bInlSplice(fns, 0n, emap, null);
    }
  }
}

/** Deterministic greedy thin-phase selector over precomputed per-function rewrites `emap`, preserving exact `room` order. */
// local
function xaAirM4bThinPick(fns: unknown, idx: bigint, emap: unknown, loops: unknown, room: bigint, changed: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return [reverse(acc), room, changed];
  } else {
    const fn = head(fns);
    const nf = ((room > 0n) ? (emap.get(idx) ?? null) : null);
    const bs = ((nf === null) ? null : xaAirFnBlocks(fn));
    const take = (al_bool((!(nf === null))) && al_eq(loops, xaAirM4bBlksLoopP(bs, 0n, al_len(bs))));
    const d = (al_truthy(take) ? al_wrap((xaAirM4bFnInsts(nf) - xaAirM4bFnInsts(fn))) : 0n);
    const ok = (al_truthy(take) ? al_bool((d <= room)) : null);
    return xaAirM4bThinPick(tail(fns), al_wrap((idx + 1n)), emap, loops, (al_truthy(ok) ? al_wrap((room - d)) : room), (al_truthy(changed) ? changed : ok), cons((al_truthy(ok) ? nf : fn), acc));
  }
}

/**
 * Thin phase: inline the thin callees `tc` (thin set `thin`) outside cold blocks, loop-carrying functions first, while the
 * summed AIR-H instruction growth stays within 6% of the module's instructions plus the runtime estimate (thin sites
 * mostly fold away: each replaces a call, and with it the boxes of its `f64` arguments and result). Returns the
 * rewritten functions, or nil when nothing changed.
 */
// local
function xaAirM4bInlineThinPhase(fns: unknown, tc: unknown, thin: unknown, rtEst: unknown): unknown {
  if ((al_len(tc) === 0n)) {
    return null;
  } else {
    const room = al_wrap(al_div(al_wrap((6n * al_wrap((xaAirM4bFnsInsts(fns, 0n) + rtEst)))), 100n));
    if ((room <= 0n)) {
      return null;
    } else if ((xaListLen(fns) < 64n)) {
      const p1 = xaAirM4bThinPass(fns, tc, thin, true, room, null, null);
      const p2 = xaAirM4bThinPass(nth(0n, p1), tc, thin, null, nth(1n, p1), nth(2n, p1), null);
      if (al_truthy(nth(2n, p2))) {
        return nth(0n, p2);
      } else {
        return null;
      }
    } else {
      const bks = xaAirLptPartition(xaAirM4bInlWeightIdx(fns, 0n, null), 16n);
      const rv = pmapVec(xaAirM4bAirInlWorker, xaAirM4bAirInlTasks(bks, tc, thin, null));
      const emap = xaAirM4bInlCollectEdits(rv, 0n, al_len(rv), new Map());
      if ((al_len(emap) === 0n)) {
        return null;
      } else {
        const p1 = xaAirM4bThinPick(fns, 0n, emap, true, room, null, null);
        const p2 = xaAirM4bThinPick(nth(0n, p1), 0n, emap, null, nth(1n, p1), nth(2n, p1), null);
        if (al_truthy(nth(2n, p2))) {
          return nth(0n, p2);
        } else {
          return null;
        }
      }
    }
  }
}

/**
 * Pre-plist stages of `xa-air-opt-h-inline-m4b-fns` using parallel local inlining: everything through `mv-stamp`,
 * stopping before `xa-air-ipa-plist-mod` (which only stamps `(kind list)` facts and never changes AIR instruction count).
 */
// local
function xaAirM4bOptHPrePlist(funcs: unknown, dataKinds: unknown): unknown {
  const pre = xaAirIpaSpecHof(xaAirSroaCloFns(xaAirOptHKnownCloLocal(funcs), dataKinds), dataKinds);
  const loc = xaAirM4bInlineLocalPar(pre, dataKinds);
  return xaAirOptHMvStampFnsDk(
    xaAirW13bPromoteMod(
      xaAirIpaRetSroa(xaAirOptHInlineLeafLoopsFns(xaAirIpaSpecFixnum(loc), dataKinds), dataKinds),
      dataKinds
    ),
    dataKinds
  );
}

/**
 * Rewrite `fns` with the private candidates `pc` (at most 3 sites per caller), drop unreferenced `shk` names, and run
 * the generic AIR-H inliner up through `mv-stamp` (deferring count-invariant `xa-air-ipa-plist-mod` to the winning branch).
 */
// local
function xaAirM4bInlineApplyPrePlist(cmod: unknown, fns: unknown, pc: unknown, shk: unknown, kinds: unknown): unknown {
  const rw = ((al_len(pc) === 0n) ? fns : xaAirM4bInlineAirFnsPar(fns, pc, new Map()));
  const shaken = xaAirM4bInlineShakeFns(rw, shk, xaAirM4bInlineLiveFns(rw, shk, new Map()), new Map(), null);
  return cons(
    xaCmodUpd(cmod, _funord, xaAirM4bInlineKeepOrd(xaCmodXcmfunord(cmod), tail(shaken), null)),
    xaAirM4bOptHPrePlist(head(shaken), kinds)
  );
}

/**
 * Inline the candidates of `ct` `(cands . thin)` into `fns`: budgeted thin phase first, then private picks under the
 * exact 1% AIR-H size guard; `xa-air-ipa-plist-mod` (which only stamps `(kind list)` facts and never alters instruction
 * counts) runs once on the winning branch instead of redundantly on a rejected private-pick attempt. Returns `(cmod . fns)`.
 */
// local
function xaAirM4bInlinePhases(cmod: unknown, fns: unknown, ct: unknown, plan: unknown, kinds: unknown): unknown {
  const cands = head(ct);
  const thin = tail(ct);
  const rtEst = (al_truthy(xaAirM4bHfuncsJitP(fns)) ? 18000n : 6000n);
  const fnsT = xaAirM4bInlineThinPhase(fns, xaAirM4bInlineSubMap(mapKeys(cands), cands, thin, new Map()), thin, rtEst);
  const thinOk = al_bool((!(fnsT === null)));
  const fns1 = (al_truthy(thinOk) ? fnsT : fns);
  const pc = xaAirM4bInlinePrivateCands(mapKeys(cands), cands, plan, new Map());
  const tshk = (al_truthy(thinOk) ? xaAirM4bInlineShakeable(mapKeys(thin), plan, new Map()) : new Map());
  const shk = xaAirM4bInlineShakeable(mapKeys(pc), plan, tshk);
  const base = xaAirM4bCountFnsInsts(fns1, 0n);
  const r = ((al_len(pc) === 0n) ? null : xaAirM4bInlineApplyPrePlist(cmod, fns1, pc, shk, kinds));
  const delta = ((r === null) ? 0n : al_wrap((xaAirM4bCountFnsInsts(tail(r), 0n) - base)));
  const win = (((!(r === null)) && ((delta <= 0n) || ((delta * 100n) <= al_wrap((base + rtEst))))) ? r : (al_truthy(thinOk) ? xaAirM4bInlineApplyPrePlist(cmod, fnsT, new Map(), tshk, kinds) : cons(cmod, xaAirM4bOptHPrePlist(fns, kinds))));
  return cons(head(win), xaAirIpaPlistMod(tail(win), kinds));
}

/**
 * Single-pass `-O2` inlining driver: lowers once, applies AIR-H private inlining + 1% AIR-H size guard, and compiles once
 * (a pending deferred type check `chk` rides zero-copy at index 0 of the parallel codegen wave, else runs before sequential codegen).
 */
export function xaAirM4bO2InlineSinglePass(cmod: unknown, plan0: unknown, chk: unknown): unknown {
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod), 0n);
  const pk = xaAirM4bO2InlinePick(cmod, plan0, topFn);
  const finalCmod = nth(0n, pk);
  const finalFns = nth(1n, pk);
  const data = nth(2n, pk);
  if ((xaListLen(finalFns) >= 64n)) {
    return xaAirM4bFinishHmodPar(finalCmod, topFn, null, finalFns, data, chk);
  } else {
    return xaAirM4bFinishHmodChk(finalCmod, topFn, null, null, true, xaAirMkMod("module", data, finalFns, ["target-independent"]), null, chk);
  }
}

/**
 * Lower once and apply the `-O2` inline plan, returning `(cmod fns data)`; shared by the stock and checked builds so
 * both inline identically. The plan gains the raw worker of each dual-entry candidate (xa-air-m4b-inline-plan-duals).
 */
export function xaAirM4bO2InlinePick(cmod: unknown, plan0: unknown, topFn: unknown): unknown {
  const sr = xaAirLScanCmod(cmod, topFn, null);
  const sigs = (al_truthy(xaAirErrP(sr)) ? (() => { throw new Error(tail(sr)); })() : nth(0n, tail(sr)));
  const plan = xaAirM4bInlinePlanDuals(mapKeys(plan0), sigs, plan0);
  const defs = nth(1n, tail(sr));
  const pureClo = xaAirLCmodPureCloP(cmod, true);
  const hd = xaAirM4bLowerDefsPar(defs, sigs, topFn, pureClo);
  const fns = xaAirLTagModLocals(head(hd), cmod, topFn, null);
  const data = tail(hd);
  const kinds = xaAirOptHInlineBuildDataKinds(data, new Map());
  const ct = xaAirM4bInlineFinalCands(
    xaAirM4bInlineAirCandidates(fns, plan, sigs, kinds, xaAirLBuildFnMap(fns, new Map()), new Map()),
    plan
  );
  const picked = (
    (al_len(head(ct)) === 0n)
      ? cons(cmod, xaAirIpaPlistMod(xaAirM4bOptHPrePlist(fns, kinds), kinds))
      : xaAirM4bInlinePhases(cmod, fns, ct, plan, kinds)
  );
  return [head(picked), tail(picked), data];
}

/**
 * Back end of `xa-compile-air-m4b-elf-full-prof` on an already prepared module `cmod0` (the warm compile daemon prepares
 * it with a per-request `--no-typecheck`), returning the packed ELF64; `prof` enables per-function profiler fids.
 * Uses single-pass AIR-H inlining + parallel fused codegen at `-O2` when private inline candidates exist.
 */
/** @caps (!jit !try) */
export function xaCompileAirM4bCmodElf(cmod: unknown, prof: unknown): unknown {
  return xaCompileAirM4bCmodElfChk(cmod, prof, null);
}

/**
 * Single-pass `-O1` optimizer driver: lowers once, applies bounded tiny leaf `def-` inlining and closed-world in-place
 * `_rmv` unboxing + `raw-mv` promotion, and compiles once (parallel LPT codegen for >= 64 functions, overlapped small path below).
 */
export function xaAirM4bO1OptSinglePass(cmod: unknown, plan0: unknown, chk: unknown): unknown {
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod), 0n);
  const pk = xaAirM4bO1OptPick(cmod, plan0, topFn);
  const finalCmod = nth(0n, pk);
  const finalFns = nth(1n, pk);
  const data = nth(2n, pk);
  if ((xaListLen(finalFns) >= 64n)) {
    return xaAirM4bFinishHmodPar(finalCmod, topFn, null, finalFns, data, chk);
  } else {
    return xaAirM4bFinishHmodChk(finalCmod, topFn, null, null, true, xaAirMkMod("module", data, finalFns, ["target-independent"]), null, chk);
  }
}

/**
 * Lower once and apply `-O1` strictly trap-free tiny leaf inlining (without shaking helpers or cloning generic local
 * wrappers) plus closed-world in-place `_rmv` `f64` slot unboxing and `raw-mv` promotion. Returns `(cmod fns data)`.
 */
export function xaAirM4bO1OptPick(cmod: unknown, plan0: unknown, topFn: unknown): unknown {
  const sr = xaAirLScanCmod(cmod, topFn, null);
  const sigs = (al_truthy(xaAirErrP(sr)) ? (() => { throw new Error(tail(sr)); })() : nth(0n, tail(sr)));
  const plan = ((al_len(plan0) === 0n) ? plan0 : xaAirM4bInlinePlanDuals(mapKeys(plan0), sigs, plan0));
  const defs = nth(1n, tail(sr));
  const pureClo = xaAirLCmodPureCloP(cmod, true);
  const hd = xaAirM4bLowerDefsPar(defs, sigs, topFn, pureClo);
  const fns0 = xaAirLTagModLocals(head(hd), cmod, topFn, null);
  const data = tail(hd);
  const kinds = xaAirOptHInlineBuildDataKinds(data, new Map());
  const cands0 = (
    (al_len(plan) === 0n)
      ? new Map()
      : xaAirM4bInlineAirCandidates(fns0, plan, sigs, kinds, xaAirLBuildFnMap(fns0, new Map()), new Map())
  );
  const cp = (
    (al_len(cands0) === 0n)
      ? cons(new Map(), new Map())
      : xaAirM4bO1LeafCands(mapKeys(cands0), cands0, plan, new Map(), new Map())
  );
  const cands = head(cp);
  const micro = tail(cp);
  const fns1 = (
    (al_len(cands) === 0n)
      ? fns0
      : (() => {
        const thin = xaAirM4bNameSet(mapKeys(cands), new Map());
        const room = al_wrap(al_div(al_wrap((15n * al_wrap((xaAirM4bFnsInsts(fns0, 0n) + 200n)))), 1000n));
        const p1 = xaAirM4bThinPass(fns0, cands, thin, true, room, null, null);
        const p2 = (
          (al_len(micro) === 0n)
            ? p1
            : xaAirM4bThinPass(nth(0n, p1), micro, xaAirM4bNameSet(mapKeys(micro), new Map()), null, nth(1n, p1), nth(2n, p1), null)
        );
        if (al_truthy(nth(2n, p2))) {
          return xaAirM4bF64CleanChanged(fns0, nth(0n, p2), kinds, null);
        } else {
          return fns0;
        }
      })()
  );
  const fns1b = (
    (xaListLen(fns1) < 64n)
      ? xaAirOptHInlineLocalFns(fns1, mapPut(kinds, sym("keep-frames"), true))
      : fns1
  );
  const fns2 = xaAirIpaPlistMod(xaAirM4bO1UnboxRmvFns(fns1b, kinds), kinds);
  return [cmod, fns2, data];
}

/**
 * `xa-compile-air-m4b-cmod-elf` with a pending deferred frontend type check `chk` (or `nil`), which runs as a task of
 * the parallel codegen wave, or before codegen on the sequential paths. A `--caps` build inlines like any other: the
 * frontend has already checked the whole program against its grant, and every inlinee is capability-free
 * (xa-air-m4b-inline-capfree-p); only the sandbox (whose step budget counts calls) keeps its calls.
 */
/** @caps (!jit !try) */
export function xaCompileAirM4bCmodElfChk(cmod: unknown, prof: unknown, chk: unknown): unknown {
  const o2 = xaCmodO2P(cmod);
  const canOpt = (
    al_bool((!al_truthy(xaCmodSandboxP(cmod)))) &&
    al_bool((!(al_truthy(xaAirM4bNoInlineP(cmod, prof)))))
  );
  const nF0 = al_wrap((xaListLen(xaCmodXcmfunord(cmod)) + xaListLen(xaCmodXcmtops(cmod))));
  const o1SmallP = (
    (!al_truthy(o2))
      ? (
        al_truthy(canOpt)
          ? (al_bool((nF0 < 64n)) && al_bool((!al_truthy(xaAirM4bPreJitP(cmod)))))
          : null
      )
      : null
  );
  const plan = ((al_truthy(o2) && al_truthy(canOpt)) ? xaAirM4bInlinePlan(cmod) : (al_truthy(o1SmallP) ? xaAirM4bO1InlinePlan(cmod) : new Map()));
  if ((al_truthy(o2) && (al_len(plan) > 0n))) {
    return xaAirM4bO2InlineSinglePass(cmod, plan, chk);
  } else if ((al_truthy(o1SmallP) && ((al_len(plan) > 0n) || al_truthy(xaAirM4bO1HasRmvP(cmod))))) {
    return xaAirM4bO1OptSinglePass(cmod, plan, chk);
  } else {
    return xaCompileAirM4bCmodElfPlan(cmod, prof, chk);
  }
}

/**
 * Emit the M4b pipeline using LPT-balanced parallel fused chunks and single-wave RT overlap when JIT is detected; a
 * pending deferred type check `chk` rides at index 0 of the codegen wave, else runs before sequential codegen. Only
 * the sandbox selects the sequential uninlined path; a `--caps` grant changes no code generation.
 */
/** @caps (!jit !try) */
export function xaCompileAirM4bCmodElfPlan(cmod0: unknown, prof: unknown, chk: unknown): unknown {
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0n);
  const nF0 = al_wrap((xaListLen(xaCmodXcmfunord(cmod0)) + xaListLen(xaCmodXcmtops(cmod0))));
  const sb = xaCmodSandboxP(cmod0);
  const noInl = xaAirM4bNoInlineP(cmod0, prof);
  const inlineP = (al_truthy(xaCmodO2P(cmod0)) ? (al_bool((noInl === null)) && al_bool((sb === null))) : null);
  const wpP = (
    (sb === null)
      ? (
        (nF0 >= 64n)
          ? al_or(
            xaAirWproofModuleProposalsP(cmod0),
            () => (
              al_truthy(xaCmodO2P(cmod0))
                ? ((prof === null) ? ((nF0 <= 2048n) ? xaAirPwfUtblPvecP(xaCmodUtbl(cmod0)) : null) : null)
                : null
            )
          )
          : null
      )
      : null
  );
  const parFusedP = (al_bool((sb === null)) && (al_bool((nF0 >= 64n)) && al_bool((wpP === null))));
  if (al_truthy(parFusedP)) {
    const sr = xaAirLScanCmod(cmod0, topFn, null);
    const fnLblMap0 = xaBeX64FpxLabelMap(xaAirAddScanDefLbls(sr, xaAirBuildFnLblMap(cmod0, topFn)));
    if (al_truthy(xaAirErrP(sr))) {
      throw new Error(tail(sr));
    } else {
      const fnSigs = nth(0n, tail(sr));
      const dSp = xaAirSplitTopDefs(nth(1n, tail(sr)), topFn, null, null);
      const defs = head(dSp);
      const topDefs = tail(dSp);
      const preJitP = xaAirM4bPreJitP(cmod0);
      const cmodp = xaParPreinternLoop(xaCmodXcmtops(cmod0), xaParPreinternDefuns(xaCmodXcmfunord(cmod0), cmod0));
      const cmodw = xaAirM4bWorkerCmod(cmodp, prof);
      const id0 = xaCmodXcmid(cmodp);
      const bcloArg = (al_truthy(preJitP) ? null : sym("raw"));
      const target = xaAirRaTargetX64();
      const pureClo = xaAirLCmodPureCloP(cmod0, true);
      const nchunks = xaAirChooseNchunks(xaListLen(defs), preJitP);
      const o1ParP = (
        al_bool((!al_truthy(xaCmodO2P(cmod0)))) &&
        (al_bool((sb === null)) && (al_bool((noInl === null)) && al_bool((!al_truthy(preJitP)))))
      );
      const o1Prep = (
        al_truthy(o1ParP)
          ? xaAirM4bO1ParPrep(cmod0, fnSigs, defs, topDefs, topFn, pureClo, nchunks)
          : null
      );
      const uChunks = (
        (o1Prep === null)
          ? xaAirLptPartition(xaAirWeightDefsLoop(defs, null), nchunks)
          : nth(0n, o1Prep)
      );
      const hasRc = ((!(o1Prep === null)) ? nth(1n, o1Prep) : null);
      const o1StdCtx = (
        ((!(o1Prep === null)) && (al_len(nth(2n, o1Prep)) > 0n))
          ? [nth(2n, o1Prep), nth(3n, o1Prep), nth(4n, o1Prep), null, null]
          : null
      );
      const o1RmvCtx = (
        al_truthy(hasRc)
          ? [nth(2n, o1Prep), nth(3n, o1Prep), nth(4n, o1Prep), true, nth(5n, o1Prep)]
          : null
      );
      const wopts = (
        (o1StdCtx === null)
          ? [preJitP, prof, inlineP, pureClo, bcloArg, target]
          : [preJitP, prof, inlineP, pureClo, bcloArg, target, o1StdCtx]
      );
      const woptsRc = ((o1RmvCtx === null) ? wopts : [preJitP, prof, inlineP, pureClo, bcloArg, target, o1RmvCtx]);
      const kUser = xaListLen(uChunks);
      if (al_truthy(preJitP)) {
        const uTasks = xaAirM4bMkDefTasks(uChunks, 0n, id0, cmodw, fnSigs, fnLblMap0, topFn, wopts, sym("def"), null);
        const topTask = (
          (topDefs === null)
            ? null
            : cons(
              sym("def"),
              [
                kUser,
                (id0 + ((kUser + 1n) * 10000000n)),
                ((kUser + 1n) * 1000000n),
                topDefs,
                cmodw,
                fnSigs,
                fnLblMap0,
                topFn,
                wopts
              ]
            )
        );
        return xaAirM4bFinishUnifiedJit(cmodp, topFn, uTasks, topTask, kUser, id0, chk);
      } else {
        const uTasks = (
          al_truthy(hasRc)
            ? cons(
              [0n, (id0 + 10000000n), 1000000n, head(uChunks), cmodw, fnSigs, fnLblMap0, topFn, woptsRc],
              xaAirM4bMkDefTasks(tail(uChunks), 1n, id0, cmodw, fnSigs, fnLblMap0, topFn, wopts, null, null)
            )
            : xaAirM4bMkDefTasks(uChunks, 0n, id0, cmodw, fnSigs, fnLblMap0, topFn, wopts, null, null)
        );
        const hasTop = al_bool((!(topDefs === null)));
        const allTasks = xaAirListToVec(
          (
            al_truthy(hasTop)
              ? xaAppendFast(
                uTasks,
                [
                  [
                    kUser,
                    (id0 + ((kUser + 1n) * 10000000n)),
                    ((kUser + 1n) * 1000000n),
                    topDefs,
                    cmodw,
                    fnSigs,
                    fnLblMap0,
                    topFn,
                    wopts
                  ]
                ]
              )
              : uTasks
          )
        );
        const wave = xaAirM4bPmapDefBclo(allTasks, chk);
        const rawVec = head(wave);
        const bcloTbl = tail(wave);
        const topRaw = (al_truthy(hasTop) ? al_at(rawVec, kUser) : null);
        const unp0 = xaAirM4bUnpackFusedLoop(rawVec, 0n, kUser, null, preJitP, new Map(), null, new Map(), null, 0n);
        const unp = (
          (topRaw === null)
            ? unp0
            : (() => {
              const tUnp = xaAirM4bUnpackFusedLoop([topRaw], 0n, 1n, null, nth(1n, unp0), new Map(), null, new Map(), null, nth(4n, unp0));
              const tj = nth(1n, tUnp);
              const tb = (al_truthy(tj) ? null : xaAirM4bMergeBclos(nth(2n, tUnp), nth(2n, unp0)));
              const tr = (al_truthy(tj) ? null : xaAppendFast(nth(3n, tUnp), nth(3n, unp0)));
              return [nth(0n, unp0), tj, tb, tr, nth(4n, tUnp)];
            })()
        );
        const userResVec = nth(0n, unp);
        const topCres = ((topRaw === null) ? null : nth(0n, topRaw));
        const jitChunks = nth(1n, unp);
        const chunkBclos = (al_truthy(jitChunks) ? null : xaAirM4bFilterBclos(nth(2n, unp), bcloTbl, null));
        const uRefs = nth(3n, unp);
        const qsRoots = xaAirM4bQsRoots(nth(4n, unp));
        const cmodBclos = (al_truthy(jitChunks) ? null : xaAirM4bCmodBclosTbl(cmodp, bcloTbl));
        const bcloRefs0 = (al_truthy(jitChunks) ? null : xaAirM4bMergeBclos(chunkBclos, cmodBclos));
        const usesJitP = (al_truthy(jitChunks) ? jitChunks : xaAirM4bAnyFullRuntimeRefP(bcloRefs0));
        const jitNoteP = xaAirM4bJitNoteP(usesJitP, cmodp);
        const cmodRt0 = xaCmodUpd(cmodp, _id, (id0 + ((kUser + 3n) * 10000000n)));
        const s2 = xaAirM4bStage2RtPrepTbl(uRefs, cmodRt0, usesJitP, bcloRefs0, qsRoots, jitNoteP, null, true, bcloTbl);
        const cmod0d = nth(0n, s2);
        const sst2 = nth(1n, s2);
        const bcloRefs = nth(2n, s2);
        const jitSyms = nth(3n, s2);
        const pos0 = head(sst2);
        const pad0 = (al_truthy(xaCmodO2P(cmod0d)) ? xaAlign32Pad(pos0) : 0n);
        const pos0a = al_wrap((pos0 + pad0));
        const acc0a = xaPushNops(pad0, nth(2n, sst2));
        const fpr = xaParMergeChunksOpts(
          userResVec,
          0n,
          cmod0d,
          4194304n,
          pos0a,
          nth(1n, sst2),
          acc0a,
          xaCmodXcmcold(cmod0d),
          xaCmodXcmsyms(cmod0d),
          xaCmodXcmsymord(cmod0d),
          xaCmodXcmstrs(cmod0d),
          xaCmodXcmstrord(cmod0d),
          xaCmodXcmbigs(cmod0d),
          xaCmodXcmbigord(cmod0d),
          xaCmodXcmquos(cmod0d),
          xaCmodXcmdata(cmod0d),
          true
        );
        const cmod1a = xaCmodUpd(head(fpr), _code, null);
        const cmod1 = ((topCres === null) ? cmod1a : xaAirMergeChunkCmod(topCres, cmod1a));
        const sst3 = tail(fpr);
        const iq = xaAirM4bCompileInitProgramQs(cmod1, topFn, sst3);
        const ipr = head(iq);
        const modf = head(ipr);
        const sstf0 = tail(ipr);
        const sstf = ((topCres === null) ? sstf0 : xaAirAppendChunkCode(topCres, 4194304n, sstf0));
        const bcloRefsF = (
          al_truthy(usesJitP)
            ? bcloRefs
            : xaAirM4bMergeBclos(bcloRefs, xaAirM4bCmodBclosTbl(modf, bcloTbl))
        );
        const udata = xaAirM4bUserDataQs(modf, tail(iq));
        const rtdata = xaAirM4bRtDataForLiveTbl(bcloRefsF, jitSyms, usesJitP, sstf, udata, bcloTbl);
        return xaDwarfFinishElf(modf, sstf, rtdata, udata, (al_truthy(jitNoteP) ? ("M4B_X64_" + "JIT_V01") : null));
      }
    }
  } else if (al_truthy(wpP)) {
    return xaAirM4bWproofRoute(cmod0, topFn, prof, chk);
  } else {
    const lr = xaAirLLowerModCmodOpts(cmod0, topFn, ["module", true, null]);
    const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
    return xaAirM4bFinishHmodChk(cmod0, topFn, prof, inlineP, noInl, hmod, null, chk);
  }
}

/** Optimize the shared AIR-H module, then generate its runtime, user code, and ELF data. */
export function xaAirM4bFinishHmod(cmod0: unknown, topFn: unknown, prof: unknown, inlineP: unknown, noInl: unknown, hmod: unknown): unknown {
  return xaAirM4bFinishHmodChk(cmod0, topFn, prof, inlineP, noInl, hmod, null, null);
}

/** Verify the fully optimized module before emission and request post-RA checks for every user function. */
export function xaAirM4bFinishHmodIr(cmod0: unknown, topFn: unknown, prof: unknown, inlineP: unknown, noInl: unknown, hmod: unknown, verifyIr: unknown): unknown {
  return xaAirM4bFinishHmodChk(cmod0, topFn, prof, inlineP, noInl, hmod, verifyIr, null);
}

/** Order-preserving small-module M4b backend overlapping `chk`, `bclo-tbl`, `kd-seeds`, and per-function AIR opt waves. */
// local
function xaAirM4bFinishHmodChk(cmod0: unknown, topFn: unknown, prof: unknown, inlineP: unknown, noInl: unknown, hmod: unknown, verifyIr: unknown, chk: unknown): unknown {
  const fnLblMap0 = xaAirBuildFnLblMap(cmod0, topFn);
  const hfuncs0 = xaAirModFuncs(hmod);
  const modData = xaAirModData(hmod);
  const dataMap = xaAirBuildDataMapLoop(modData, new Map());
  const hfuncs1 = (
    al_truthy(inlineP)
      ? xaAirOptHInlineM4bFns(hfuncs0, xaAirOptHInlineBuildDataKinds(modData, new Map()))
      : hfuncs0
  );
  const hmod1 = (
    al_truthy(inlineP)
      ? xaAirMkMod(xaAirModName(hmod), modData, hfuncs1, xaAirModAttrs(hmod))
      : hmod
  );
  const o0P = al_eq(noInl, sym("o0"));
  const parSmall = (
    al_bool((!al_truthy(o0P))) &&
    (
      al_bool((verifyIr === null)) &&
      (al_bool((xaCmodSandboxP(cmod0) === null)) && al_bool((xaListLen(hfuncs1) >= 4n)))
    )
  );
  const optRes = (
    al_truthy(parSmall)
      ? xaAirM4bOptHmodParSmall(hmod1, (al_truthy(inlineP) ? inlineP : noInl), xaCmodO2P(cmod0), chk)
      : (() => {
        const _c = xaAirRunDeferredChk(chk);
        return cons(xaAirOptCompileHmodOpts(o0P, hmod1, (al_truthy(inlineP) ? inlineP : noInl)), null);
      })()
  );
  const lmod0 = head(optRes);
  const lfuncs0 = xaAirModFuncs(lmod0);
  const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs0, fnLblMap0, 0n);
  const cmod0b = xaAirPreinternDataLoop(modData, xaAirEmitLamClos(lfuncs0, fnLblMap, topFn, cmod0));
  const lmod0b = (
    (prof === null)
      ? lmod0
      : xaAirMkMod(
        xaAirModName(lmod0),
        xaAirModData(lmod0),
        xaAirAttachProfFidsLoop(lfuncs0, xaCmodXcmfuns(cmod0b), topFn, null),
        xaAirModAttrs(lmod0)
      )
  );
  const bcloTbl = ((tail(optRes) === null) ? xaAirRtBcloTable() : tail(optRes));
  const bcloRefs0 = xaAirM4bCollectBcloRefsTbl(lmod0b, cmod0b, bcloTbl);
  const usesJitP = xaAirM4bModUsesJitP(lmod0b, bcloRefs0);
  const lmod = (
    ((!al_truthy(usesJitP)) && (xaCmodSandboxP(cmod0b) === null))
      ? xaAirOptNoSb2Mod(lmod0b)
      : lmod0b
  );
  const _verify = (al_truthy(verifyIr) ? xaAirM4bVerifyUser(lmod) : true);
  const jitNoteP = xaAirM4bJitNoteP(usesJitP, cmod0b);
  const s2 = xaAirM4bStage2RtOptsTbl(lmod, cmod0b, usesJitP, bcloRefs0, jitNoteP, bcloTbl);
  const cmod0d = nth(0n, s2);
  const sst2 = nth(1n, s2);
  const bcloRefs = nth(2n, s2);
  const jitSyms = nth(3n, s2);
  const ipr = (
    al_truthy(verifyIr)
      ? xaAirM4bStage3Verified(xaAirModFuncs(lmod), fnLblMap, dataMap, cmod0d, topFn, sst2)
      : xaAirM4bStage3Compile(xaAirModFuncs(lmod), fnLblMap, dataMap, cmod0d, topFn, sst2)
  );
  const modf = head(ipr);
  const sstf = tail(ipr);
  const bcloRefsF = (
    al_truthy(usesJitP)
      ? bcloRefs
      : xaAirM4bMergeBclos(bcloRefs, xaAirM4bCmodBclosTbl(modf, bcloTbl))
  );
  const udata = xaBuildUserDataPooled(modf);
  const rtdata = xaAirM4bRtDataForLiveTbl(bcloRefsF, jitSyms, usesJitP, sstf, udata, bcloTbl);
  return xaDwarfFinishElf(modf, sstf, rtdata, udata, (al_truthy(jitNoteP) ? ("M4B_X64_" + "JIT_V01") : null));
}

/**
 * Emit checked functions and top-level initialization in the same order as the stock ELF path.
 * Compile user AIR-L functions with the verified single-threaded IR pipeline, returning `(list modf sstf user-irs pre-init)`.
 */
// local
function xaAirM4bStage3VerifiedIrs(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, topFn: unknown, sst: unknown): unknown {
  const split = xaAirSplitTopFn(funcs, topFn, xaCmodXcmfuns(cmod), null, null);
  const tgt = xaAirRaTargetX64();
  const user = xaObjX64CompileFnsTdIr(head(split), fnLblMap, dataMap, cmod, tgt, null, true, null);
  const top = xaObjX64CompileFnsTdIr(tail(split), fnLblMap, dataMap, head(user), tgt, null, true, null);
  const init = xaAirM4bCompileInitProgram(head(top), topFn, xaAirStreamIrs(tail(user), sst));
  return [head(init), xaAirStreamIrs(tail(top), tail(init)), xaAppendFast(tail(user), tail(top)), head(top)];
}

// local
function xaAirM4bStage3Verified(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, topFn: unknown, sst: unknown): unknown {
  const r = xaAirM4bStage3VerifiedIrs(funcs, fnLblMap, dataMap, cmod, topFn, sst);
  return cons(nth(0n, r), nth(1n, r));
}

/** A distinct native ELF entry prevents older compilers from silently accepting a verified build request. */
/** @caps (!jit !io !fs-ro !try) */
export function xaCompileAirElfVerified(forms: unknown, capsStr: unknown, shk: unknown, prof: unknown, pure: unknown, o2: unknown, contracts: unknown, traceFn: unknown, a64: unknown, dbg: unknown): unknown {
  if ((xaCliVerifyIrP() === null)) {
    throw new Error("Missing --verify-ir for the verified ELF entry");
  } else if ((al_truthy(a64) && al_truthy(dbg))) {
    return xaCompileAirA64ElfDbg(forms, capsStr, shk, prof, pure, o2, contracts, traceFn, dbg);
  } else if (al_truthy(a64)) {
    return xaBeA64BuildElfFromAirOpts(forms, capsStr, shk, prof, pure, o2, contracts, traceFn);
  } else if (al_truthy(dbg)) {
    return xaCompileAirM4bElfDbg(forms, capsStr, shk, prof, pure, o2, contracts, traceFn, dbg);
  } else {
    return xaCompileAirM4bElfFullProf(forms, capsStr, shk, prof, pure, o2, contracts, traceFn);
  }
}

/** Default-option M4b build (no profiling, contracts, or tracing). */
/** @caps (!jit !io !try) */
export function xaCompileAirM4bElfFull(forms: unknown, capsStr: unknown, shk: unknown, pure: unknown, o2: unknown): unknown {
  return xaCompileAirM4bElfFullProf(forms, capsStr, shk, null, pure, o2, null, null);
}

/** Compile forms at `-O0` (fast dev compile: skips AIR-H/AIR-L optimization passes) into a packed M4b ELF64 binary. */
/** @caps (!jit !io !try) */
export function xaCompileAirM4bElfO0(forms: unknown): unknown {
  const cmod = xaAirPrepCmodOpts(forms, "all", true, null, true, null, null, null, true);
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod), 0n);
  const lr = xaAirLLowerModCmodOpts(cmod, topFn, ["module", true, null]);
  const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
  return xaAirM4bFinishHmodChk(cmod, topFn, null, null, sym("o0"), hmod, xaCliVerifyIrP(), null);
}

/** Compile forms into a packed shaken M4b AIR-runtime ELF64 binary. */
/** @caps (!jit !io !try) */
export function xaCompileAirM4bElfPacked(forms: unknown): unknown {
  return xaCompileAirM4bElfFull(forms, "all", true, true, null);
}

/** Compile forms at `-O2` into a packed shaken M4b AIR-runtime ELF64 binary (the `alien -O2` build). */
/** @caps (!jit !io !try) */
export function xaCompileAirM4bElfO2(forms: unknown): unknown {
  return xaCompileAirM4bElfFull(forms, "all", true, true, true);
}

/** Compile forms into a packed shaken M4b AIR-runtime ELF64 binary with runtime `requires`/`ensures` checks enabled. */
/** @caps (!jit !io !try) */
export function xaCompileAirM4bElfContracts(forms: unknown): unknown {
  return xaCompileAirM4bElfFullProf(forms, "all", true, null, true, null, true, null);
}

/** `-O2` twin of `xa-compile-air-m4b-elf-contracts` (runtime contract checks on the `-O2` build). */
/** @caps (!jit !io !try) */
export function xaCompileAirM4bElfContractsO2(forms: unknown): unknown {
  return xaCompileAirM4bElfFullProf(forms, "all", true, null, true, true, true, null);
}

/**
 * Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed M4b ELF64 binary with the host actor stash ops
 * (`__xa_recv_stash_take` / `__xa_recv_stash_put`) admitted; every other source keeps rejecting them.
 */
/** @caps (!jit !io !try) */
export function xaCompileAirM4bElfEval(forms: unknown): unknown {
  const tcMode = (al_truthy(xaCliNoTypecheckP()) ? true : (al_truthy(xaCliStrictTypesP()) ? sym("strict") : null));
  return xaCompileAirM4bCmodElf(xaAirPrepCmodCore(forms, "all", true, null, true, null, null, null, true, tcMode, null, true, null), null);
}

/** Compile forms into a hex-encoded M4b AIR-runtime ELF64 binary (string <= 32 MiB, or chunk list > 32 MiB). */
/** @caps (!jit !io !try) */
export function xaCompileAirM4bElf(forms: unknown): unknown {
  const packed = xaCompileAirM4bElfPacked(forms);
  return xaChunksToHexSafe(tail(packed));
}

/**
 * Portable `--compile-daemon` prefix hook (looked up by name by `rt_cli_run_comp_daemon`): M4b builds need
 * no prebuilt runtime prefix, so the cached per-daemon prefix is nil.
 */
export function xaDaemonPrefix(): unknown {
  return null;
}

/**
 * Portable `--compile-daemon` compile hook: build one packed, shaken M4b x86-64 ELF64 per request (the
 * prefix is unused).
 */
/** @caps (!jit !io !try) */
export function xaDaemonCompile(forms: unknown, _pfx: unknown): unknown {
  return xaCompileAirM4bElfPacked(forms);
}

/** Resolve stub `(name . kind)` pairs against the final label table `tbl` into `(name kind start-va nil)`. */
// local
function xaM4bImgStubs(pairs: unknown, tbl: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return acc;
  } else {
    const nm = head(head(pairs));
    const va = xaLblGetVal(nm, tbl);
    return xaM4bImgStubs(tail(pairs), tbl, (numberp(va) ? cons([nm, sym("stub"), va, null], acc) : acc));
  }
}

/** Resolve linked runtime routine names in `[4194496, code-end-va)` against `tbl` and the whole-runtime `fpre` table. */
// local
function xaM4bImgRts(rnames: unknown, fpre: unknown, tbl: unknown, codeEndVa: unknown, seen: unknown, acc: unknown): unknown {
  if ((rnames === null)) {
    return acc;
  } else {
    const nm = head(rnames);
    const va = xaLblGetVal(nm, tbl);
    if ((numberp(va) && (va >= 4194496n) && (va < codeEndVa) && (!seen.has(nm)))) {
      return xaM4bImgRts(tail(rnames), fpre, tbl, codeEndVa, mapPut(seen, nm, true), cons([nm, sym("rt"), va, al_bool((!(xaSbGetVal(nm, fpre) === null)))], acc));
    } else {
      return xaM4bImgRts(tail(rnames), fpre, tbl, codeEndVa, seen, acc);
    }
  }
}

/** Resolve user AIR-L functions against `fn-lbl-map` and `tbl` into `(lbl 'user start-va air-name)`. */
// local
function xaM4bImgUsers(lfuncs: unknown, fnLblMap: unknown, tbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((lfuncs === null)) {
    return acc;
  } else {
    const nm = xaAirFnName(head(lfuncs));
    const ent = (fnLblMap.get(nm) ?? null);
    const lbl = (pairp(ent) ? head(ent) : null);
    const va = (stringp(lbl) ? xaLblGetVal(lbl, tbl) : null);
    if ((numberp(va) && (!seen.has(lbl)))) {
      return xaM4bImgUsers(tail(lfuncs), fnLblMap, tbl, mapPut(seen, lbl, true), cons([lbl, sym("user"), va, nm], acc));
    } else {
      return xaM4bImgUsers(tail(lfuncs), fnLblMap, tbl, seen, acc);
    }
  }
}

/** Collect all top-level tiled items (stubs, runtime routines, user functions, `xa_init_program`) for `(rt-air-v1 ...)`. */
// local
function xaM4bImgCollectItems(trampIr: unknown, stubIr: unknown, rtKeptMap: unknown, lfuncs: unknown, fnLblMap: unknown, fpre: unknown, tbl: unknown, codeEndVa: unknown): unknown {
  const s0 = xaM4bIrTopLabels(trampIr, sym("stub"), new Map(), null);
  const s1 = xaM4bIrTopLabels(stubIr, sym("stub"), head(s0), tail(s0));
  const s2 = (
    numberp(xaLblGetVal("xa_init_program", tbl))
      ? cons(cons("xa_init_program", sym("stub")), tail(s1))
      : tail(s1)
  );
  const seen1 = mapPut(head(s1), "xa_init_program", true);
  const a0 = xaM4bImgStubs(s2, tbl, null);
  const rnames = ((rtKeptMap === null) ? null : mapKeys(rtKeptMap));
  const a1 = xaM4bImgRts(rnames, fpre, tbl, codeEndVa, seen1, a0);
  return xaM4bImgUsers(lfuncs, fnLblMap, tbl, seen1, a1);
}

/**
 * Compile `forms` to a verified production M4b x86-64 ELF at `elf-path` and write its matching `(rt-air-v1 ...)`
 * AIR-H/AIR-L/MIR verification dump to `dump-path` for offline `alien-ir-verify --image` verification.
 */
/** @caps (!fs-rw !jit !io !try) */
export function xaDumpAirM4bImageTo(forms: unknown, elfPath: unknown, dumpPath: unknown, o2: unknown): unknown {
  const cmod0 = xaXaoCmodFpContract(xaAirPrepCmodOpts(forms, "all", true, null, true, o2, null, null, true));
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0n);
  const fnLblMap0 = xaAirBuildFnLblMap(cmod0, topFn);
  const lr = xaAirLLowerModCmodOpts(cmod0, topFn, ["module", true, null]);
  const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
  const modData = xaAirModData(hmod);
  const dataMap = xaAirBuildDataMapLoop(modData, new Map());
  const lmod = xaAirOptCompileHmod(null, hmod);
  const lfuncs = xaAirModFuncs(lmod);
  const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0n);
  const cmod0b = xaAirPreinternDataLoop(modData, xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0));
  const _verify = xaAirM4bVerifyUser(lmod);
  const bcloRefs0 = xaAirRtCollectBcloRefs(lmod, cmod0b);
  const bcloTbl = xaAirRtBcloTable();
  const index = xaCompTmplIndex(xaAirM4bTmplTexts());
  const uRefs = xaAirRtShakeScanModFns(lfuncs, null);
  const qRoots = xaAirM4bModInitRoots(lfuncs, modData);
  const raw = xaAirM4bSelectRtRawPrep(uRefs, cmod0b, null, bcloRefs0, qRoots, bcloTbl, index, null, true);
  const cliMainP = xaAirM4bMainExportP(cmod0b);
  const trampIr = xaAirM4bTrampolineIrMask((xaAirM4bTrampMaskFromKept(cliMainP, nth(4n, raw), uRefs, bcloRefs0) | (al_truthy(o2) ? 8192n : 0n)));
  const stubIr = xaAirM4bNonjitStubsIr(nth(4n, raw));
  const sst1a = xaStreamAddIr(trampIr, 4194304n, xaStreamNew(xaElfCodeOff(), null));
  const sst1 = ((stubIr === null) ? sst1a : xaStreamAddIr(stubIr, 4194304n, sst1a));
  const rpr = xaAirParLowerCompileRt(
    nth(1n, raw),
    "x86-64",
    nth(2n, raw),
    bcloTbl,
    nth(0n, raw),
    nth(3n, raw),
    null,
    cmod0b,
    sst1,
    index
  );
  const sst2a = nth(1n, rpr);
  const sst2 = [head(sst2a), xaM4bApplyZeroStubLbls(xaAirRtZeroStubAlts(), nth(1n, sst2a)), nth(2n, sst2a)];
  const bcloRefs = (
    pairp(nth(5n, raw))
      ? xaAirM4bMergeBclos(bcloRefs0, xaAirRtBcloRefsFromLists(nth(2n, rpr), head(nth(5n, raw))))
      : xaAirM4bMergeBclos(bcloRefs0, xaAirRtBcloRefsFromFnLists(nth(2n, rpr), nth(0n, raw), null, bcloTbl))
  );
  const ipr3 = xaAirM4bStage3VerifiedIrs(lfuncs, fnLblMap, dataMap, nth(0n, rpr), topFn, sst2);
  const modf = nth(0n, ipr3);
  const sstf = nth(1n, ipr3);
  const userIrs = nth(2n, ipr3);
  const preInit = nth(3n, ipr3);
  const initQuos = reverse(xaCmodXcmquos(preInit));
  const initArgs = [
    xaCmodXcmid(preInit),
    topFn,
    al_bool((!(xaCmodXcmtops(preInit) === null))),
    reverse(xaCmodXcmsymord(preInit)),
    reverse(xaCmodXcmbigord(preInit)),
    ((initQuos === null) ? null : reverse(xaCmodXcmstrord(preInit))),
    initQuos
  ];
  const jtblM = xaM4bJtblsToMap(
    xaDumpAirMirExtractJtbls(xaCmodXcmdata(modf), null, null, new Map(), null),
    new Map()
  );
  const bcloRefsF = xaAirM4bMergeBclos(bcloRefs, xaAirRtCollectBcloRefs(null, modf));
  const udata = xaBuildUserDataPooled(modf);
  const rtdata = xaAirM4bRtDataForLive(bcloRefsF, null, null, sstf, udata);
  const bsssize = 0n;
  const parts = xaStreamFinishElfParts(sstf, rtdata, udata, bsssize, null);
  const elfBytes = xaChunksToBytes(tail(al_at(parts, 0n)));
  const _welf = xaObjWriteFile(elfPath, elfBytes);
  const tbl3 = al_at(parts, 1n);
  const fpre = xaBeX64FpxUserTable();
  const rawItems = xaM4bImgCollectItems(trampIr, stubIr, nth(4n, raw), lfuncs, fnLblMap, fpre, tbl3, al_wrap((4194304n + al_at(parts, 2n))));
  const coreRoots = xaAirRtCompactCoreRoots();
  const errRoots = xaAirM4bTmplErrRoots(coreRoots, null);
  const ctx = [
    sym("rt-air-ctx"),
    elfBytes,
    tbl3,
    al_at(parts, 2n),
    al_at(parts, 3n),
    al_at(parts, 4n),
    al_at(parts, 5n),
    bcloRefsF,
    null,
    rtdata,
    udata,
    bsssize,
    rawItems,
    coreRoots,
    errRoots,
    null,
    nth(2n, sstf),
    userIrs,
    initArgs
  ];
  const smir = xaM4bFmtUserMirIrs(userIrs, lfuncs, fnLblMap, jtblM, xaCmodXcmdata(modf), cons("(\n", null));
  const dump = xaCat5(
    xaCat5(
      "(",
      xaBeX64MirDumpRoot(),
      (al_truthy(o2) ? " \"air-m4b-o2\"" : " \"air-m4b\""),
      "\n",
      xaAirPrintMod(hmod)
    ),
    "\n",
    xaAirPrintMod(lmod),
    "\n",
    xaCat3(smir, xaBeX64MirDumpRtAir(ctx), ")\n")
  );
  writeFile(dumpPath, dump);
  return "OK";
}

/** Match `(l.and (l.shl x 3) (i 8*m))` with `0 <= 8*m <= 0x7ffffff8` and `x : i64`, returning `(list 'and-shl3 x m)` or nil. */
export function xaAirOptLMatchAndShl3(a0: unknown, a1: unknown, ca: unknown, cb: unknown, defM: unknown, valtbl: unknown): unknown {
  const vop = (((!(cb === null)) && al_eq(xaAirVOpTag(a0), sym("var"))) ? a0 : (((!(ca === null)) && al_eq(xaAirVOpTag(a1), sym("var"))) ? a1 : null));
  const kv = (((!(cb === null)) && al_eq(xaAirVOpTag(a0), sym("var"))) ? tail(cb) : (((!(ca === null)) && al_eq(xaAirVOpTag(a1), sym("var"))) ? tail(ca) : null));
  const d = ((vop === null) ? null : (defM.get(xaAirVOpArg1(vop)) ?? null));
  if ((pairp(d) &&
    al_eq(head(d), sym("shl")) &&
    (nth(2n, d) === 3n) &&
    numberp(kv) &&
    (!f64p(kv)) &&
    (kv >= 0n) &&
    (kv <= 2147483640n) &&
    (al_mod(kv, 8n) === 0n) &&
    al_equal(al_str(xaAirVOpType(nth(1n, d), valtbl)), "i64"))) {
    return [sym("and-shl3"), nth(1n, d), (kv >> 3n)];
  } else {
    return null;
  }
}

/** Match `(l.eq/l.ne v 0)` where `v` was defined by `(l.and (l.shl x 3) (i 8*m))`, returning `(list x m)` or nil. */
export function xaAirOptLMatchCmpAndShl3(opstr: unknown, a0: unknown, a1: unknown, ca: unknown, cb: unknown, defM: unknown): unknown {
  if ((al_equal(opstr, "l.eq") || al_equal(opstr, "l.ne"))) {
    const vop = (((!(cb === null)) && (tail(cb) === 0n) && al_eq(xaAirVOpTag(a0), sym("var"))) ? a0 : (((!(ca === null)) && (tail(ca) === 0n) && al_eq(xaAirVOpTag(a1), sym("var"))) ? a1 : null));
    const d = ((vop === null) ? null : (defM.get(xaAirVOpArg1(vop)) ?? null));
    if ((pairp(d) && al_eq(head(d), sym("and-shl3")))) {
      return [nth(1n, d), nth(2n, d)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Resolves an AIR-L i64 operand to a known integer constant from `'imm-i`, intra-block `ci64-m`, or a cross-block
 * SSA `(l.add (imm-i k) (imm-i 0))` constant definition (valid everywhere in SSA scope).
 */
export function xaAirOptLOpConstI64X(opnd: unknown, ci64M: unknown, valtbl: unknown, blocks: unknown): unknown {
  const c0 = xaAirOptLOpConstI64(opnd, ci64M);
  if ((!(c0 === null))) {
    return c0;
  } else if ((al_eq(xaAirVOpTag(opnd), sym("var")) && (!(valtbl === null)) && (!(blocks === null)))) {
    const site = xaAirOptLicmSite(xaAirVOpArg1(opnd), valtbl, blocks);
    const dins = ((site === null) ? null : nth(1n, site));
    if (((!(dins === null)) && al_equal(xaAirOptLicmOpstr(xaAirInstOp(dins)), "l.add"))) {
      const da = xaAirInstArgs(dins);
      if ((pairp(da) &&
        pairp(tail(da)) &&
        (tail(tail(da)) === null) &&
        al_eq(xaAirVOpTag(nth(0n, da)), sym("imm-i")) &&
        al_eq(xaAirVOpTag(nth(1n, da)), sym("imm-i")) &&
        (xaAirVOpArg1(nth(1n, da)) === 0n))) {
        return cons(true, xaAirVOpArg1(nth(0n, da)));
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

/** Folds trivial zero-operand `l.{add,sub,mul}.ovf` identities (never overflows) and propagates `tag0`. */
export function xaAirOptLSrOverflow(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, accKeep: unknown, nchgKeep: unknown, opstr: unknown, args: unknown, d0: unknown, dsts: unknown, ins: unknown, fit61M: unknown, allocM: unknown, fstore1: unknown): unknown {
  const a0 = nth(0n, args);
  const a1 = nth(1n, args);
  const ca = xaAirOptLOpConstI64X(a0, ci64M, valtbl, blocks);
  const cb = xaAirOptLOpConstI64X(a1, ci64M, valtbl, blocks);
  const d1 = ((pairp(dsts) && pairp(tail(dsts))) ? xaAirVDstName(nth(1n, dsts)) : null);
  const isMul0 = (
    al_bool((!(d1 === null))) &&
    (
      al_equal(opstr, "l.mul.ovf") &&
      (
        (al_bool((!(ca === null))) && al_bool((tail(ca) === 0n))) ||
        (al_bool((!(cb === null))) && al_bool((tail(cb) === 0n)))
      )
    )
  );
  const add0Op = ((d1 === null) ? null : ((al_equal(opstr, "l.add.ovf") && (!(ca === null)) && (tail(ca) === 0n)) ? a1 : (((al_equal(opstr, "l.add.ovf") || al_equal(opstr, "l.sub.ovf")) &&
    (!(cb === null)) &&
    (tail(cb) === 0n)) ? a0 : null)));
  if (al_truthy(isMul0)) {
    return xaAirOptLSrInsts(
      insts,
      al_wrap((i + 1n)),
      n,
      valtbl,
      blocks,
      mapPut(tag0M, d0, true),
      mapPut(ci64M, d0, 0n),
      mapPut(cb1M, d1, sym("false")),
      notB1M,
      defM,
      mapPut(subst, d0, [sym("imm-i"), 0n]),
      [mapPut(fit61M, d0, true), allocM, fstore1],
      tmpId,
      xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
      true
    );
  } else if ((!(add0Op === null))) {
    const cr = xaAirOptLCopyToOp(d0, add0Op, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst);
    return xaAirOptLSrInsts(
      insts,
      al_wrap((i + 1n)),
      n,
      valtbl,
      blocks,
      nth(1n, cr),
      nth(2n, cr),
      mapPut(cb1M, d1, sym("false")),
      notB1M,
      nth(3n, cr),
      nth(0n, cr),
      [nth(4n, cr), allocM, fstore1],
      tmpId,
      xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
      true
    );
  } else {
    const t0A = xaAirOptLOpTag0P(a0, tag0M);
    const t0B = xaAirOptLOpTag0P(a1, tag0M);
    const isT0 = (al_equal(opstr, "l.mul.ovf") ? (al_truthy(t0A) ? t0A : t0B) : (al_truthy(t0A) ? t0B : null));
    const ntag0 = (al_truthy(isT0) ? mapPut(tag0M, d0, true) : tag0M);
    return xaAirOptLSrInsts(
      insts,
      al_wrap((i + 1n)),
      n,
      valtbl,
      blocks,
      ntag0,
      ci64M,
      cb1M,
      notB1M,
      defM,
      subst,
      ext1,
      tmpId,
      accKeep,
      nchgKeep
    );
  }
}

/** True when operand `opnd` is an immediate or a variable defined in a different block than `dst-nm` (LICM candidate). */
export function xaAirOptLDiffBlkP(opnd: unknown, dstNm: unknown, valtbl: unknown): unknown {
  const tg = xaAirVOpTag(opnd);
  if (al_eq(tg, sym("imm-i"))) {
    return true;
  } else if ((!(al_eq(tg, sym("var"))))) {
    return null;
  } else {
    const de = ((valtbl === null) ? null : (valtbl.get(dstNm) ?? null));
    const oe = ((valtbl === null) ? null : (valtbl.get(xaAirVOpArg1(opnd)) ?? null));
    return (
      pairp(de) &&
      (
        pairp(oe) &&
        (numberp(nth(3n, de)) && (numberp(nth(3n, oe)) && al_bool((!(nth(3n, de) === nth(3n, oe))))))
      )
    );
  }
}

/**
 * True when `opnd` is an `l.sar(l.select)` arm eligible for shift distribution (immediate, outer-block var, or
 * `(l.val.bits x)` where `x` lives in an outer block, so CSE + LICM hoist the distributed shifts out of loops).
 */
export function xaAirOptLSarSelArmP(opnd: unknown, dstNm: unknown, defM: unknown, valtbl: unknown): unknown {
  if (al_truthy(xaAirOptLDiffBlkP(opnd, dstNm, valtbl))) {
    return true;
  } else if (al_eq(xaAirVOpTag(opnd), sym("var"))) {
    const d = (defM.get(xaAirVOpArg1(opnd)) ?? null);
    return (
      pairp(d)
        ? (al_eq(head(d), sym("val-bits")) ? xaAirOptLDiffBlkP(nth(1n, d), dstNm, valtbl) : null)
        : null
    );
  } else {
    return null;
  }
}

/** Extracts the unwrapped tag0 `i64` operand `w` when `opnd` is a var defined by `(l.fix.word w)` with `w` tag0, else nil. */
export function xaAirOptLFixwordTag0(opnd: unknown, defM: unknown, tag0M: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const d = (defM.get(xaAirVOpArg1(opnd)) ?? null);
    if ((pairp(d) && al_eq(head(d), sym("fix-word")) && al_truthy(xaAirOptLOpTag0P(nth(1n, d), tag0M)))) {
      return nth(1n, d);
    } else {
      return null;
    }
  }
}

/** Extracts exact singleton integer `(range k k)` from a fact list when `k` fits a 61-bit fixnum, else nil. */
export function xaAirOptLRangeSingleton(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "range") &&
    pairp(tail(head(fs))) &&
    pairp(tail(tail(head(fs)))) &&
    al_truthy((() => {
      const lo = nth(1n, head(fs));
      const hi = nth(2n, head(fs));
      return (
        numberp(lo)
          ? (
            (!f64p(lo))
              ? (numberp(hi) ? ((!f64p(hi)) ? ((lo === hi) ? xaAirLFixnumFits(lo) : null) : null) : null)
              : null
          )
          : null
      );
    })()))) {
    return nth(1n, head(fs));
  } else {
    return xaAirOptLRangeSingleton(tail(fs));
  }
}

/** Extracts fixnum constant `k` when `opnd` is a `var` defined (possibly cross-block) by `(h.const (imm-i k))`, else nil. */
export function xaAirOptLHconstFix(opnd: unknown, valtbl: unknown, blocks: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var")) && (!(valtbl === null)) && (!(blocks === null))))) {
    return null;
  } else {
    const site = xaAirOptLicmSite(xaAirVOpArg1(opnd), valtbl, blocks);
    const dins = ((site === null) ? null : nth(1n, site));
    if (((!(dins === null)) && al_equal(xaAirOptLicmOpstr(xaAirInstOp(dins)), "h.const"))) {
      const da = xaAirInstArgs(dins);
      if ((pairp(da) &&
        al_eq(xaAirVOpTag(head(da)), sym("imm-i")) &&
        al_truthy(xaAirLFixnumFits(xaAirVOpArg1(head(da)))))) {
        return xaAirVOpArg1(head(da));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Entry IV value B0 at the dispatch block: constant preheader fixnum word when known, else raw bits of entry operand. */
export function xaAirOptLoopB0Lp(lp: unknown, iv: unknown, dk: unknown, ms: unknown, fx_2: unknown): unknown {
  const a0 = ((al_vec_ref(dk, 2n)).get(al_vec_ref(iv, 1n)) ?? null);
  if (al_truthy(al_vec_ref(iv, 2n))) {
    const kw = xaAirOptLoopPreB0Imm(lp, iv, fx_2);
    if ((kw === null)) {
      return xaAirOptLoopEmit(ms, "lv_b0", "i64", "l.val.bits", [a0], fx_2);
    } else {
      return cons([sym("imm-i"), kw], ms);
    }
  } else {
    return cons(a0, ms);
  }
}

/** Return the 0-based index of parameter named `pnm` in `ps`, or -1 if absent. */
// local
function xaAirOptLoopB0Pidx(ps: unknown, pnm: unknown, idx: bigint): unknown {
  if ((ps === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(ps)), pnm)) {
    return idx;
  } else {
    return xaAirOptLoopB0Pidx(tail(ps), pnm, al_wrap((idx + 1n)));
  }
}

/** Resolve constant tagged fixnum word `(* k 8)` from the loop preheader's edge argument for a tagged IV, else nil. */
export function xaAirOptLoopPreB0Imm(lp: unknown, iv: unknown, fx_2: unknown): unknown {
  const hblk = al_vec_ref(al_vec_ref(fx_2, 0n), al_vec_ref(lp, 0n));
  const pidx = xaAirOptLoopB0Pidx(xaAirBlkParams(hblk), al_vec_ref(iv, 1n), 0n);
  const pblk = al_vec_ref(al_vec_ref(fx_2, 0n), al_vec_ref(lp, 4n));
  const term = xaAirBlkTerm(pblk);
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  const hnm = al_vec_ref(lp, 5n);
  const eop = ((pidx < 0n) ? null : xaAirOptLoopFindEdgeArg(targs, hnm, pidx));
  if ((eop === null)) {
    return null;
  } else {
    const kv0 = xaAirOptLHconstFix(eop, al_vec_ref(fx_2, 2n), al_vec_ref(fx_2, 0n));
    const kv = ((!(kv0 === null)) ? kv0 : ((al_eq(xaAirVOpTag(eop), sym("var")) &&
      al_truthy(xaAirOptLValHasFixP(eop, al_vec_ref(fx_2, 2n), al_vec_ref(fx_2, 0n)))) ? xaAirOptLRangeSingleton(xaAirVValFacts(xaAirVOpArg1(eop), al_vec_ref(fx_2, 2n))) : null));
    if ((kv === null)) {
      return null;
    } else {
      return (kv * 8n);
    }
  }
}

/** Find the `idx`-th argument on the first `blk-ref` in `ops` targeting `hnm`, else nil. */
// local
function xaAirOptLoopFindEdgeArg(ops: unknown, hnm: unknown, idx: bigint): unknown {
  if ((ops === null)) {
    return null;
  } else if ((pairp(head(ops)) &&
    al_eq(head(head(ops)), sym("blk-ref")) &&
    al_equal(nth(1n, head(ops)), hnm))) {
    const ea = nth(2n, head(ops));
    if ((idx < xaListLen(ea))) {
      return nth(idx, ea);
    } else {
      return null;
    }
  } else if ((pairp(head(ops)) && al_eq(head(head(ops)), sym("sw-arm")))) {
    return xaAirOptLoopFindEdgeArg(cons(nth(2n, head(ops)), tail(ops)), hnm, idx);
  } else {
    return xaAirOptLoopFindEdgeArg(tail(ops), hnm, idx);
  }
}

/** True when AIR-L instruction `ins` is strictly read-only and no-alloc/no-GC/no-call (eligible for PTW pure leaf). */
// local
function xaAirPtwLeafInstOkP(ins: unknown): unknown {
  const op = xaAirPwfOp(ins);
  if ((al_equal(op, "l.store") || al_equal(op, "l.storex"))) {
    return null;
  } else if ((al_truthy(xaAirPwfSafeInstP(ins)) || al_truthy(xaAirPtwOvfAluP(op)))) {
    return true;
  } else if (al_equal(op, "call.rt")) {
    const rtn = xaAirVCalleeName(xaAirInstArgs(ins));
    return al_or(xaAirPtwTrapRtP(rtn), () => xaAirPtwRoRtP(rtn));
  } else {
    return null;
  }
}

/** Scan AIR-L instructions `i..n-1` verifying every instruction satisfies `xa-air-ptw-leaf-inst-ok-p`. */
// local
function xaAirPtwLeafInstsOkP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if ((!(al_truthy(xaAirPtwLeafInstOkP(xaAirVInstAt(insts, i)))))) {
    return null;
  } else {
    return xaAirPtwLeafInstsOkP(insts, al_wrap((i + 1n)), n);
  }
}

/** Scan AIR-L blocks `b..nb-1` verifying zero handlers, zero calls/tailcalls, and strictly read-only leaf instructions. */
// local
function xaAirPtwLeafBlksOkP(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    if (((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
      (al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "switch") ||
        al_equal(top, "ret") ||
        al_equal(top, "trap") ||
        al_equal(top, "unreachable")) &&
      al_truthy(xaAirPtwLeafInstsOkP(insts, 0n, xaAirVNinsts(insts))))) {
      return xaAirPtwLeafBlksOkP(blocks, al_wrap((b + 1n)), nb);
    } else {
      return null;
    }
  }
}

/** Collect finalized AIR-L pure read-only `nogc` leaf functions that PTW candidates may call without losing writability. */
export function xaAirPtwCollectLeafs(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const at = xaAirFnAttrs(fn);
    const blks = xaAirFnBlocks(fn);
    const nb = (vecp(blks) ? al_len(blks) : 0n);
    const ok = (
      (nb >= 1n)
        ? (
          (!(al_truthy(xaAirVHasAttrP(at, "entry"))))
            ? (
              (!(al_truthy(xaAirVHasAttrP(at, "acr-preempt"))))
                ? (
                  (!(al_truthy(xaAirVHasAttrP(at, "ffi-export"))))
                    ? (
                      (!(al_truthy(xaAirVHasAttrP(at, "wproof-calls"))))
                        ? (
                          (!(al_truthy(xaAirVHasAttrP(at, "prof-id"))))
                            ? (
                              (!(al_truthy(xaAirVHasAttrP(at, "prof-fid"))))
                                ? ((!(al_truthy(xaAirVHasAttrP(at, "trace")))) ? xaAirPtwLeafBlksOkP(blks, 0n, nb) : null)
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
    return xaAirPtwCollectLeafs(tail(fns), (al_truthy(ok) ? mapPut(acc, nm, true) : acc));
  }
}

/** Record constant-fixnum or `'vary` call arguments for non-self calls in AIR-H instructions `i..n-1`. */
// local
function xaAirPwfPtwCaArgs(cn: unknown, args: unknown, idx: unknown, cfix: unknown, cam: unknown): unknown {
  if ((args === null)) {
    return cam;
  } else {
    const a = head(args);
    const tg = xaAirVOpTag(a);
    const kv = ((al_eq(tg, sym("imm-i")) && al_truthy(xaAirLFixnumFits(xaAirVOpArg1(a)))) ? cons(true, xaAirVOpArg1(a)) : (al_eq(tg, sym("var")) ? (cfix.get(xaAirVOpArg1(a)) ?? null) : null));
    const key = (cn + ("#" + al_str(idx)));
    const prev = (cam.get(key) ?? null);
    const nv = (al_eq(prev, sym("vary")) ? sym("vary") : ((kv === null) ? sym("vary") : ((prev === null) ? kv : ((pairp(prev) && (tail(prev) === tail(kv))) ? prev : sym("vary")))));
    return xaAirPwfPtwCaArgs(cn, tail(args), al_wrap((idx + 1n)), cfix, mapPut(cam, key, nv));
  }
}

/** Mark any `imm-sym` appearing in operand list `ops` (including nested `blk-ref` / `sw-arm` operands) as escaped. */
// local
function xaAirPwfPtwEscOps(ops: unknown, esc: unknown): unknown {
  if ((ops === null)) {
    return esc;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("imm-sym"))) {
      return xaAirPwfPtwEscOps(tail(ops), mapPut(esc, al_str(xaAirVOpArg1(a)), true));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirPwfPtwEscOps(xaAppendFast(nth(2n, a), tail(ops)), esc);
    } else if ((pairp(a) && al_eq(head(a), sym("sw-arm")))) {
      return xaAirPwfPtwEscOps(cons(nth(2n, a), tail(ops)), esc);
    } else {
      return xaAirPwfPtwEscOps(tail(ops), esc);
    }
  }
}

/** Scan AIR-H instructions `i..n-1` of `caller`, tracking same-block `h.const` fixnums, escaping sym refs, and call args. */
// local
function xaAirPwfPtwCaInsts(insts: unknown, i: unknown, n: unknown, caller: unknown, cfix: unknown, esc: unknown, cam: unknown): unknown {
  if ((i >= n)) {
    return [cfix, esc, cam];
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirPwfOp(ins);
    const args = xaAirInstArgs(ins);
    const dst = xaAirPwfDst(ins);
    if ((al_equal(op, "h.const") &&
      (!(dst === null)) &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-i")) &&
      al_truthy(xaAirLFixnumFits(xaAirVOpArg1(head(args)))))) {
      return xaAirPwfPtwCaInsts(insts, al_wrap((i + 1n)), n, caller, mapPut(cfix, dst, cons(true, xaAirVOpArg1(head(args)))), esc, cam);
    } else if (al_equal(op, "h.clo.new")) {
      return xaAirPwfPtwCaInsts(insts, al_wrap((i + 1n)), n, caller, cfix, xaAirPwfPtwEscOps(args, esc), cam);
    } else if (al_truthy(xaAirVCallOpP(op))) {
      const cn = xaAirVCalleeName(args);
      if (stringp(cn)) {
        const e1 = xaAirPwfPtwEscOps(tail(args), (al_equal(cn, caller) ? mapPut(esc, cn, true) : esc));
        const c1 = xaAirPwfPtwCaArgs(cn, tail(args), 0n, cfix, cam);
        return xaAirPwfPtwCaInsts(insts, al_wrap((i + 1n)), n, caller, cfix, e1, c1);
      } else {
        return xaAirPwfPtwCaInsts(insts, al_wrap((i + 1n)), n, caller, cfix, xaAirPwfPtwEscOps(args, esc), cam);
      }
    } else {
      return xaAirPwfPtwCaInsts(insts, al_wrap((i + 1n)), n, caller, cfix, xaAirPwfPtwEscOps(args, esc), cam);
    }
  }
}

/**
 * Scan AIR-H blocks `b..nb-1` of `caller` for escaping refs and constant-fixnum call arguments (ignoring self-tailcalls).
 * Threads SSA `cfix` across blocks so constant fixnums defined in dominating blocks resolve at downstream call sites.
 */
// local
function xaAirPwfPtwCaBlks(blks: unknown, b: unknown, nb: unknown, caller: unknown, cfix: unknown, esc: unknown, cam: unknown): unknown {
  if ((b >= nb)) {
    return cons(esc, cam);
  } else {
    const blk = al_vec_ref(blks, b);
    const ins = xaAirBlkInsts(blk);
    const r = xaAirPwfPtwCaInsts(ins, 0n, xaAirVNinsts(ins), caller, cfix, esc, cam);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    const isTc = (al_equal(top, "tailcall") && pairp(targs));
    const cn = (al_truthy(isTc) ? xaAirVCalleeName(targs) : null);
    const esc1 = xaAirPwfPtwEscOps(((al_truthy(isTc) && stringp(cn)) ? tail(targs) : targs), nth(1n, r));
    const cam1 = (
      (stringp(cn) && (!(al_equal(cn, caller))))
        ? xaAirPwfPtwCaArgs(cn, tail(targs), 0n, nth(0n, r), nth(2n, r))
        : nth(2n, r)
    );
    return xaAirPwfPtwCaBlks(blks, al_wrap((b + 1n)), nb, caller, nth(0n, r), esc1, cam1);
  }
}

/** Pre-collect all `(h.const (imm-i k))` fixnum constants across all blocks of a function (SSA names are fn-unique). */
// local
function xaAirPwfPtwCfixInsts(insts: unknown, i: unknown, n: unknown, cfix: unknown): unknown {
  if ((i >= n)) {
    return cfix;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const dst = xaAirPwfDst(ins);
    const args = xaAirInstArgs(ins);
    return xaAirPwfPtwCfixInsts(insts, al_wrap((i + 1n)), n, (
      (al_equal(xaAirPwfOp(ins), "h.const") &&
        (!(dst === null)) &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-i")) &&
        al_truthy(xaAirLFixnumFits(xaAirVOpArg1(head(args)))))
        ? mapPut(cfix, dst, cons(true, xaAirVOpArg1(head(args))))
        : cfix
    ));
  }
}

/** Collect all `h.const` fixnum definitions across `blks[b..nb)`. */
// local
function xaAirPwfPtwCfixBlks(blks: unknown, b: unknown, nb: unknown, cfix: unknown): unknown {
  if ((b >= nb)) {
    return cfix;
  } else {
    const ins = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirPwfPtwCfixBlks(blks, al_wrap((b + 1n)), nb, xaAirPwfPtwCfixInsts(ins, 0n, xaAirVNinsts(ins), cfix));
  }
}

/**
 * Scan all module `hfuncs` building `(esc-map . const-arg-map)` for sound whole-module PTW entry `(range k k)` facts.
 * Skips the redundant `cfix` pre-pass on single-block functions where forward SSA order already defines every `h.const` first.
 */
export function xaAirPwfPtwScanCargs(fns: unknown, esc: unknown, cam: unknown): unknown {
  if ((fns === null)) {
    return cons(esc, cam);
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const at = xaAirFnAttrs(fn);
    const bs = xaAirFnBlocks(fn);
    const nb = (vecp(bs) ? al_len(bs) : 0n);
    const e0 = (
      ((!(al_truthy(xaAirVHasAttrP(at, "mod-local")))) ||
        al_truthy(xaAirVHasAttrP(at, "entry")) ||
        al_truthy(xaAirVHasAttrP(at, "ffi-export")))
        ? mapPut(esc, nm, true)
        : esc
    );
    const cf0 = ((nb <= 1n) ? new Map() : xaAirPwfPtwCfixBlks(bs, 0n, nb, new Map()));
    const r = xaAirPwfPtwCaBlks(bs, 0n, nb, nm, cf0, e0, cam);
    return xaAirPwfPtwScanCargs(tail(fns), head(r), tail(r));
  }
}

/** True when no instruction or terminator in `blks` calls or tailcalls `nm` (self-tailcalls are loop jumps in AIR-L). */
// local
function xaAirPwfPtwNoSelfCallP(blks: unknown, b: unknown, nb: unknown, nm: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blks, b);
    const ins = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    if ((al_truthy(xaAirPwfPtwInstsCallP(ins, 0n, xaAirVNinsts(ins), nm)) ||
      (al_equal(top, "tailcall") && al_equal(xaAirVCalleeName(targs), nm)))) {
      return null;
    } else {
      return xaAirPwfPtwNoSelfCallP(blks, al_wrap((b + 1n)), nb, nm);
    }
  }
}

/** True when any block in `blks` jumps to `b0n` (i.e., block 0 is a loop header needing a pre-entry block). */
// local
function xaAirPwfPtwB0ReenteredP(blks: unknown, b: unknown, nb: unknown, b0n: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(blks, b));
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    if (al_truthy(xaAirPwfPtwOpsHitBlkP(targs, b0n))) {
      return true;
    } else {
      return xaAirPwfPtwB0ReenteredP(blks, al_wrap((b + 1n)), nb, b0n);
    }
  }
}

/**
 * Build pre-entry params `ptwc_0..`, materialized `(h.const (i k))` insts for constant-fixnum entry args, and jump args.
 * Returns `(list params insts vars changed)` so `ptwc_pre0` is non-empty and passes literal `h.const` into block 0.
 */
// local
function xaAirPwfPtwCpreBuild(ps: unknown, idx: unknown, orig: unknown, cam: unknown, pacc: unknown, iacc: unknown, vacc: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return [reverse(pacc), reverse(iacc), reverse(vacc), chg];
  } else {
    const p = head(ps);
    const pt = xaAirVParamType(p);
    const pf = xaAirVParamFacts(p);
    const nn = ("ptwc_" + al_str(idx));
    const hit = (al_equal(al_str(pt), "val") ? (cam.get((orig + ("#" + al_str(idx)))) ?? null) : null);
    if ((pairp(hit) && al_eq(head(hit), true))) {
      const k = tail(hit);
      const cn = ("ptwc_k" + al_str(idx));
      const f1 = cons(["range", k, k], xaAirOptFactsAdd(pf, "fix"));
      const ins = xaAirMkInst([[cn, "val"]], "h.const", [[sym("imm-i"), k]], f1, null, null);
      return xaAirPwfPtwCpreBuild(tail(ps), al_wrap((idx + 1n)), orig, cam, cons([nn, pt, f1], pacc), cons(ins, iacc), cons([sym("var"), cn], vacc), true);
    } else {
      return xaAirPwfPtwCpreBuild(tail(ps), al_wrap((idx + 1n)), orig, cam, cons([nn, pt, pf], pacc), iacc, cons([sym("var"), nn], vacc), chg);
    }
  }
}

/** Shift block IDs in `blks[i..nb)` by +1 onto `acc` (used when prepending a pre-entry block at index 0). */
// local
function xaAirPwfPtwShift1(blks: unknown, i: unknown, nb: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return reverse(acc);
  } else {
    const b = al_vec_ref(blks, i);
    return xaAirPwfPtwShift1(blks, al_wrap((i + 1n)), nb, cons(
      xaAirMkBlk(
        al_wrap((i + 1n)),
        xaAirBlkName(b),
        xaAirBlkParams(b),
        xaAirBlkInsts(b),
        xaAirBlkTerm(b),
        xaAirBlkAttrs(b)
      ),
      acc
    ));
  }
}

/** True when any key in `ks` starts with `"ptwc_"`. */
// local
function xaAirPwfPtwHasPtwcP(ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (((al_len(head(ks)) >= 5n) && al_truthy(stringEqAt(head(ks), 0n, "ptwc_")))) {
    return true;
  } else {
    return xaAirPwfPtwHasPtwcP(tail(ks));
  }
}

/** True when any instruction in `insts[i..n)` directly calls `nm`. */
// local
function xaAirPwfPtwInstsCallP(insts: unknown, i: unknown, n: unknown, nm: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const ins = xaAirVInstAt(insts, i);
    return (al_equal(xaAirPwfOp(ins), "call") && al_equal(xaAirVCalleeName(xaAirInstArgs(ins)), nm));
  })())) {
    return true;
  } else {
    return xaAirPwfPtwInstsCallP(insts, al_wrap((i + 1n)), n, nm);
  }
}

/** True when any `blk-ref` in `ops` targets `b0n`. */
// local
function xaAirPwfPtwOpsHitBlkP(ops: unknown, b0n: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if ((pairp(head(ops)) &&
    al_eq(head(head(ops)), sym("blk-ref")) &&
    al_equal(nth(1n, head(ops)), b0n))) {
    return true;
  } else if ((pairp(head(ops)) && al_eq(head(head(ops)), sym("sw-arm")))) {
    return xaAirPwfPtwOpsHitBlkP(cons(nth(2n, head(ops)), tail(ops)), b0n);
  } else {
    return xaAirPwfPtwOpsHitBlkP(tail(ops), b0n);
  }
}

/** Push vector elements `i..n-1` of a static `mod-data` payload onto worklist `wl`. */
// local
function xaAirPwfPtwEscPushVec(v: unknown, i: bigint, n: bigint, wl: unknown): unknown {
  if ((i >= n)) {
    return wl;
  } else {
    return xaAirPwfPtwEscPushVec(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), wl));
  }
}

/**
 * Tail-recursive worklist scan marking any symbol/string inside a static `mod-data` payload as escaped.
 * Fails closed by returning `'overflow` if `fuel` runs out while `wl` is still non-empty (never returns a partial map).
 */
// local
function xaAirPwfPtwEscWl(wl: unknown, esc: unknown, fuel: bigint): unknown {
  if ((wl === null)) {
    return esc;
  } else if ((fuel <= 0n)) {
    return sym("overflow");
  } else {
    const v = head(wl);
    const rest = tail(wl);
    if ((v === null)) {
      return xaAirPwfPtwEscWl(rest, esc, al_wrap((fuel - 1n)));
    } else if (symbolp(v)) {
      const s = symbolToString(v);
      return xaAirPwfPtwEscWl(rest, mapPut(mapPut(esc, s, true), stringDowncase(s), true), al_wrap((fuel - 1n)));
    } else if (stringp(v)) {
      return xaAirPwfPtwEscWl(rest, mapPut(esc, v, true), al_wrap((fuel - 1n)));
    } else if (pairp(v)) {
      return xaAirPwfPtwEscWl(cons(head(v), cons(tail(v), rest)), esc, al_wrap((fuel - 1n)));
    } else if (vecp(v)) {
      return xaAirPwfPtwEscWl(xaAirPwfPtwEscPushVec(v, 0n, al_len(v), rest), esc, al_wrap((fuel - 1n)));
    } else {
      return xaAirPwfPtwEscWl(rest, esc, al_wrap((fuel - 1n)));
    }
  }
}

/**
 * Mark any function symbol potentially referenced by module `data` entries (e.g., closures or raw/quoted tables) as escaped.
 * Returns the populated escape map, or `'overflow` (fail-closed) if any non-scalar payload exceeds the traversal fuel.
 */
export function xaAirPwfPtwEscData(items: unknown, esc: unknown): unknown {
  if (((items === null) || al_eq(esc, sym("overflow")))) {
    return esc;
  } else {
    const it = head(items);
    const kind = nth(1n, it);
    const pay = nth(2n, it);
    if ((al_equal(kind, "string") ||
      al_equal(kind, "bytes") ||
      al_equal(kind, "bigint") ||
      al_equal(kind, "f64"))) {
      return xaAirPwfPtwEscData(tail(items), esc);
    } else {
      return xaAirPwfPtwEscData(tail(items), xaAirPwfPtwEscWl([pay], esc, 4096n));
    }
  }
}

/** Annotate entry params `ps` of AIR-H function `orig` with `"fix"` + `(range k k)` from whole-module `cam`. */
// local
function xaAirPwfPtwTagCparams(ps: unknown, idx: unknown, orig: unknown, cam: unknown, acc: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(acc), chg);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const pt = xaAirVParamType(p);
    const pf = xaAirVParamFacts(p);
    const hit = (al_equal(al_str(pt), "val") ? (cam.get((orig + ("#" + al_str(idx)))) ?? null) : null);
    if ((pairp(hit) && al_eq(head(hit), true))) {
      const k = tail(hit);
      const f1 = xaAirOptFactsAdd(pf, "fix");
      const f2 = cons(["range", k, k], f1);
      return xaAirPwfPtwTagCparams(tail(ps), al_wrap((idx + 1n)), orig, cam, cons([pn, pt, f2], acc), true);
    } else {
      return xaAirPwfPtwTagCparams(tail(ps), al_wrap((idx + 1n)), orig, cam, cons(p, acc), chg);
    }
  }
}

/**
 * Apply sound whole-module constant-fixnum entry facts to non-escaping `mod-local` AIR-H functions in `pfns`
 * BEFORE H-to-L + Loop BCE so `xa-air-opt-loop-b0-lp` folds `lv_b0` to `(imm-i (* k 8))` on the first pass.
 * When block 0 is a loop header, prepends `ptwc_pre0` materializing `(h.const (i k))` so backedges stay un-narrowed.
 */
export function xaAirPwfPtwApplyCargs(fns: unknown, esc: unknown, cam: unknown, wtbl: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const wpPin = (
      (!(wtbl === null))
        ? (() => {
          const we = xaSbGetVal(nm, wtbl);
          return (al_bool((!(we === null))) && stringp(al_vec_ref(we, 1n)));
        })()
        : null
    );
    const blks = ((esc.has(nm) || al_truthy(wpPin)) ? null : xaAirFnBlocks(fn));
    const nb = (vecp(blks) ? al_len(blks) : 0n);
    const ok = (
      (nb >= 1n)
        ? (
          (!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "h-final"))))
            ? (
              al_truthy(xaAirPwfPtwNoSelfCallP(blks, 0n, nb, nm))
                ? (
                  al_bool((!xaAirFnBlkidx(fn).has("ptwc_pre0"))) &&
                  al_bool((!al_truthy(xaAirPwfPtwHasPtwcP(mapKeys(xaAirFnValtbl(fn))))))
                )
                : null
            )
            : null
        )
        : null
    );
    if ((!al_truthy(ok))) {
      return xaAirPwfPtwApplyCargs(tail(fns), esc, cam, wtbl, cons(fn, acc));
    } else {
      const b0 = al_vec_ref(blks, 0n);
      const b0n = xaAirBlkName(b0);
      if ((!(al_truthy(xaAirPwfPtwB0ReenteredP(blks, 0n, nb, b0n))))) {
        const pr = xaAirPwfPtwTagCparams(xaAirBlkParams(b0), 0n, nm, cam, null, null);
        if ((!al_truthy(tail(pr)))) {
          return xaAirPwfPtwApplyCargs(tail(fns), esc, cam, wtbl, cons(fn, acc));
        } else {
          const nb0 = xaAirMkBlk(xaAirBlkId(b0), b0n, head(pr), xaAirBlkInsts(b0), xaAirBlkTerm(b0), xaAirBlkAttrs(b0));
          const nblks = vecSet(blks, 0n, nb0);
          const fn1 = xaAirMkFn(
            nm,
            head(pr),
            xaAirFnRets(fn),
            xaAirFnEffects(fn),
            xaAirFnCaps(fn),
            nblks,
            new Map(),
            null,
            new Map(),
            xaAirFnAttrs(fn)
          );
          return xaAirPwfPtwApplyCargs(tail(fns), esc, cam, wtbl, cons(xaAirOptRebuildFn(fn1, nblks), acc));
        }
      } else {
        const cp = xaAirPwfPtwCpreBuild(xaAirBlkParams(b0), 0n, nm, cam, null, null, null, null);
        if ((!(al_truthy(nth(3n, cp))))) {
          return xaAirPwfPtwApplyCargs(tail(fns), esc, cam, wtbl, cons(fn, acc));
        } else {
          const pre = xaAirMkBlk(
            0n,
            "ptwc_pre0",
            nth(0n, cp),
            xaAirListToVec(nth(1n, cp)),
            xaAirMkTerm("jump", [[sym("blk-ref"), b0n, nth(2n, cp)]], null, null),
            null
          );
          const nblks = xaAirListToVec(cons(pre, xaAirPwfPtwShift1(blks, 0n, nb, null)));
          const fn1 = xaAirMkFn(
            nm,
            nth(0n, cp),
            xaAirFnRets(fn),
            xaAirFnEffects(fn),
            xaAirFnCaps(fn),
            nblks,
            new Map(),
            null,
            new Map(),
            xaAirFnAttrs(fn)
          );
          return xaAirPwfPtwApplyCargs(tail(fns), esc, cam, wtbl, cons(xaAirOptRebuildFn(fn1, nblks), acc));
        }
      }
    }
  }
}

/** Collect direct `call`/`tailcall` targets of AIR-H block instructions into list `acc`. */
// local
function xaAirPwfPtwHCsInsts(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirPwfOp(ins);
    const args = xaAirInstArgs(ins);
    const cn = (
      (al_equal(op, "call") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(args)))
        : null
    );
    return xaAirPwfPtwHCsInsts(insts, al_wrap((i + 1n)), n, ((cn === null) ? acc : cons(cn, acc)));
  }
}

/** Collect direct `call`/`tailcall` targets across all blocks of AIR-H function `fn`. */
// local
function xaAirPwfPtwHCsBlks(blks: unknown, b: unknown, nb: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blks, b);
    const ins = xaAirBlkInsts(blk);
    const a1 = xaAirPwfPtwHCsInsts(ins, 0n, xaAirVNinsts(ins), acc);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    const cn = (
      (al_equal(top, "tailcall") && pairp(targs) && al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(targs)))
        : null
    );
    return xaAirPwfPtwHCsBlks(blks, al_wrap((b + 1n)), nb, ((cn === null) ? a1 : cons(cn, a1)));
  }
}

/** True when AIR-H block instructions have no obvious allocation/mutation ops. */
// local
function xaAirPwfPtwHRoInstsP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const op = xaAirPwfOp(xaAirVInstAt(insts, i));
    if ((al_equal(op, "h.alloc") ||
      al_equal(op, "l.alloc") ||
      al_equal(op, "l.store") ||
      al_equal(op, "l.storex") ||
      al_equal(op, "l.store.wb") ||
      al_equal(op, "call.ind") ||
      al_equal(op, "call.clo") ||
      al_equal(op, "h.box") ||
      al_equal(op, "h.cons") ||
      al_equal(op, "h.make-vec"))) {
      return null;
    } else {
      return xaAirPwfPtwHRoInstsP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** True when AIR-H function blocks have no handlers or obvious allocation/mutation ops. */
// local
function xaAirPwfPtwHRoBlksP(blks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blks, b);
    const ins = xaAirBlkInsts(blk);
    if ((al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
      (!(al_truthy(xaAirPwfPtwHRoInstsP(ins, 0n, xaAirVNinsts(ins))))))) {
      return null;
    } else {
      return xaAirPwfPtwHRoBlksP(blks, al_wrap((b + 1n)), nb);
    }
  }
}

/** Index AIR-H functions by name in map `acc`. */
// local
function xaAirPwfPtwHMap(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    return xaAirPwfPtwHMap(tail(fns), mapPut(acc, xaAirFnName(head(fns)), head(fns)));
  }
}

/** Forward BFS adding pure read-only AIR-H callees to `sel` so PTW `ro-fns` sees them. */
// local
function xaAirPwfPtwFwdBfs(wl: unknown, fmap: unknown, sel: unknown, budget: unknown): unknown {
  if (((wl === null) || (budget <= 0n))) {
    return sel;
  } else {
    const fn = (fmap.get(head(wl)) ?? null);
    if ((fn === null)) {
      return xaAirPwfPtwFwdBfs(tail(wl), fmap, sel, budget);
    } else {
      const blks = xaAirFnBlocks(fn);
      const cs = xaAirPwfPtwHCsBlks(blks, 0n, al_len(blks), null);
      return xaAirPwfPtwFwdPush(cs, tail(wl), fmap, sel, budget);
    }
  }
}

/** Enqueue unseen read-only candidate callees from `cs` into `sel` and `wl`. */
// local
function xaAirPwfPtwFwdPush(cs: unknown, wl: unknown, fmap: unknown, sel: unknown, budget: unknown): unknown {
  if (((cs === null) || (budget <= 0n))) {
    return xaAirPwfPtwFwdBfs(wl, fmap, sel, budget);
  } else {
    const c = head(cs);
    const cfn = (sel.has(c) ? null : (fmap.get(c) ?? null));
    const ok = (
      (!(cfn === null))
        ? (
          (!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(cfn), "acr-preempt"))))
            ? (() => {
              const bs = xaAirFnBlocks(cfn);
              return (vecp(bs) ? ((al_len(bs) > 0n) ? xaAirPwfPtwHRoBlksP(bs, 0n, al_len(bs)) : null) : null);
            })()
            : null
        )
        : null
    );
    if (al_truthy(ok)) {
      return xaAirPwfPtwFwdPush(tail(cs), cons(c, wl), fmap, mapPut(sel, c, true), al_wrap((budget - 1n)));
    } else {
      return xaAirPwfPtwFwdPush(tail(cs), wl, fmap, sel, budget);
    }
  }
}

/**
 * Selective module-wide PTW pre-pass for parallel M4b `-O2` builds: pre-screens AIR-H functions in O(insts), tags
 * closed-world constant-fixnum entry args before lowering, lowers only the packed-vector FBIP closure, runs
 * `xa-air-ptw-mod-pass-safe`, promotes `sv-nomv`, and returns `(list hfuncs nil nil)` when zero twins remain.
 */
export function xaAirPwfPtwParPrep(hfuncs: unknown, dataKinds: unknown, modData: unknown, flm0: unknown): unknown {
  const sc = xaAirPwfPtwScanAll(hfuncs, new Map(), new Map(), null);
  const seeds = nth(2n, sc);
  if ((seeds === null)) {
    return [hfuncs, null, null];
  } else {
    const allM = nth(0n, sc);
    const sel0 = xaAirPwfPtwBfs(seeds, nth(1n, sc), allM, flm0, new Map());
    const sel = (
      (al_len(sel0) === 0n)
        ? sel0
        : xaAirPwfPtwFwdBfs(mapKeys(sel0), xaAirPwfPtwHMap(hfuncs, new Map()), sel0, 64n)
    );
    if ((al_len(sel) === 0n)) {
      return [hfuncs, null, null];
    } else {
      const pt = xaAirPwfPtwPart(hfuncs, sel, null, null);
      const esc0 = xaAirPwfPtwEscData(modData, new Map());
      const pfns = (
        al_eq(esc0, sym("overflow"))
          ? head(pt)
          : (() => {
            const ca = xaAirPwfPtwScanCargs(hfuncs, esc0, new Map());
            return xaAirPwfPtwApplyCargs(head(pt), head(ca), tail(ca), xaAirWproofTbl(dataKinds), null);
          })()
      );
      const tg = xaAirOptParTagAll(pfns, 0n, null, 0n);
      const pre = (
        ((nth(1n, tg) < 16n) || (nth(2n, tg) < 200n))
          ? xaAirOptHlFnsLoop(pfns, dataKinds, null, null)
          : (() => {
            const nBks = ((nth(1n, tg) >= 128n) ? 32n : xaAirChooseNchunks(nth(1n, tg), null));
            const bks = xaAirOptParLptBuckets(nth(0n, tg), nBks);
            const ts = xaAirOptParMkTasks(bks, cons(dataKinds, null), null);
            const m = xaAirOptParMergeRes(pmapVec(xaAirOptHlParChunk, ts));
            return xaAirOptParStripIdx(tail(m), null);
          })()
      );
      const mid = xaAirPtwModPassSafe(pre, modData);
      if (al_eq(mid, pre)) {
        return [hfuncs, null, null];
      } else {
        const keep = xaAirPwfPtwChained(mid, xaAirPwfPtwTwinSet(mid, allM, new Map()), new Map());
        if ((al_len(keep) === 0n)) {
          return [hfuncs, null, null];
        } else {
          const mk = xaAirPwfPtwFilterMark(mid, allM, keep, xaAirPwfPtwFnMap(pre, new Map()), null, null);
          const lfns1 = xaAirIpaSvnmPromoteX64(head(mk));
          return [tail(pt), lfns1, tail(mk)];
        }
      }
    }
  }
}

/** Collect cloned `l.sar(_, 3)` index names from BCE checks `cks` whose preheader proved `>= 0` and no overflow. */
// local
function xaAirOptLCksSet(cks: unknown, vmap: unknown, fx_2: unknown, acc: unknown): unknown {
  if ((cks === null)) {
    return acc;
  } else {
    const ck = head(cks);
    const cn = nth(1n, ck);
    const sp = nth(3n, ck);
    const ok = (
      al_eq(nth(1n, sp), sym("x"))
        ? (al_truthy(nth(2n, sp)) ? al_equal(xaAirOptLoopDefOp([sym("var"), cn], fx_2), "l.ult") : null)
        : null
    );
    const ca = (al_truthy(ok) ? xaAirOptLoopDefArgs([sym("var"), cn], fx_2) : null);
    const mv = (
      (pairp(ca) && al_eq(xaAirVOpTag(head(ca)), sym("var")))
        ? (vmap.get(xaAirVOpArg1(head(ca))) ?? null)
        : null
    );
    const iv = (stringp(mv) ? mv : ((pairp(mv) && al_eq(xaAirVOpTag(mv), sym("var"))) ? xaAirVOpArg1(mv) : null));
    return xaAirOptLCksSet(tail(cks), vmap, fx_2, (stringp(iv) ? mapPut(acc, iv, true) : acc));
  }
}

/** Record constant multiple-of-8 `l.add`/`l.sub` offsets across cloned instructions `insts[i..n)` into `am`. */
// local
function xaAirOptLCksAddInsts(insts: readonly unknown[], i: bigint, n: bigint, am: unknown): unknown {
  if ((i >= n)) {
    return am;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const ok = (
      (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      (
        pairp(ds) &&
        (
          al_bool((tail(ds) === null)) &&
          (
            al_equal(al_str(xaAirVDstType(head(ds))), "i64") &&
            (pairp(as) && (pairp(tail(as)) && al_bool((tail(tail(as)) === null))))
          )
        )
      )
    );
    const pair = (
      (!al_truthy(ok))
        ? null
        : (() => {
          const a0 = nth(0n, as);
          const a1 = nth(1n, as);
          if ((al_equal(op, "l.add") &&
            al_eq(xaAirVOpTag(a0), sym("var")) &&
            al_eq(xaAirVOpTag(a1), sym("imm-i")))) {
            return cons(xaAirVOpArg1(a0), xaAirVOpArg1(a1));
          } else if ((al_equal(op, "l.add") &&
            al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
            al_eq(xaAirVOpTag(a1), sym("var")))) {
            return cons(xaAirVOpArg1(a1), xaAirVOpArg1(a0));
          } else if ((al_equal(op, "l.sub") &&
            al_eq(xaAirVOpTag(a0), sym("var")) &&
            al_eq(xaAirVOpTag(a1), sym("imm-i")))) {
            const k = xaAirVOpArg1(a1);
            if ((numberp(k) && (!f64p(k)) && al_truthy(xaAirLFixnumFits(k)))) {
              return cons(xaAirVOpArg1(a0), (0n - k));
            } else {
              return null;
            }
          } else {
            return null;
          }
        })()
    );
    return xaAirOptLCksAddInsts(insts, al_wrap((i + 1n)), n, (
      (pairp(pair) &&
        numberp(tail(pair)) &&
        (!f64p(tail(pair))) &&
        al_truthy(xaAirLFixnumFits(tail(pair))) &&
        (al_mod(tail(pair), 8n) === 0n) &&
        (tail(pair) >= -32768n) &&
        (tail(pair) <= 32768n))
        ? mapPut(am, xaAirVDstName(head(ds)), pair)
        : am
    ));
  }
}

/** Build block-name map and cloned `l.add`/`l.sub` offset map across `cblks`. */
// local
function xaAirOptLCksMaps(cblks: unknown, bm: unknown, am: unknown): unknown {
  if ((cblks === null)) {
    return cons(bm, am);
  } else {
    const blk = head(cblks);
    const ins = xaAirBlkInsts(blk);
    return xaAirOptLCksMaps(tail(cblks), mapPut(bm, xaAirBlkName(blk), blk), xaAirOptLCksAddInsts(ins, 0n, al_len(ins), am));
  }
}

/** Resolve SSA variable `vn` through `am` up to `fuel` hops, returning `(root . k)` with `|8*k| <= 32768`. */
// local
function xaAirOptLCksResolve(vn: unknown, am: unknown, off: bigint, fuel: bigint): unknown {
  const hit = ((fuel > 0n) ? (am.get(vn) ?? null) : null);
  if ((hit === null)) {
    return cons(vn, al_div(off, 8n));
  } else {
    const ns = (off + tail(hit));
    if (((ns >= -32768n) && (ns <= 32768n))) {
      return xaAirOptLCksResolve(head(hit), am, ns, al_wrap((fuel - 1n)));
    } else {
      return cons(vn, al_div(off, 8n));
    }
  }
}

/** Collect proven `(k_lo . k_hi)` intervals per `root` across `ck-set` `l.sar(_, 3)` defs in `insts[i..n)`. */
// local
function xaAirOptLCksBndsInsts(insts: readonly unknown[], i: bigint, n: bigint, ckSet: unknown, am: unknown, bm: unknown): unknown {
  if ((i >= n)) {
    return bm;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const ok = (
      al_equal(op, "l.sar") &&
      (
        pairp(ds) &&
        (
          al_bool((tail(ds) === null)) &&
          (
            al_equal(al_str(xaAirVDstType(head(ds))), "i64") &&
            (
              al_bool(ckSet.has(xaAirVDstName(head(ds)))) &&
              (
                pairp(as) &&
                (
                  pairp(tail(as)) &&
                  (
                    al_bool((tail(tail(as)) === null)) &&
                    (
                      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
                      (al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, as)), 3n))
                    )
                  )
                )
              )
            )
          )
        )
      )
    );
    if ((!al_truthy(ok))) {
      return xaAirOptLCksBndsInsts(insts, al_wrap((i + 1n)), n, ckSet, am, bm);
    } else {
      const rk = xaAirOptLCksResolve(xaAirVOpArg1(nth(0n, as)), am, 0n, 8n);
      const rt = head(rk);
      const k = tail(rk);
      const prev = (bm.get(rt) ?? null);
      const nb = (
        (prev === null)
          ? cons(k, k)
          : cons(((k < head(prev)) ? k : head(prev)), ((k > tail(prev)) ? k : tail(prev)))
      );
      return xaAirOptLCksBndsInsts(insts, al_wrap((i + 1n)), n, ckSet, am, mapPut(bm, rt, nb));
    }
  }
}

/** Collect proven `(k_lo . k_hi)` intervals per `root` across all blocks of `cblks`. */
// local
function xaAirOptLCksBnds(cblks: unknown, ckSet: unknown, am: unknown, bm: unknown): unknown {
  if ((cblks === null)) {
    return bm;
  } else {
    const ins = xaAirBlkInsts(head(cblks));
    return xaAirOptLCksBnds(tail(cblks), ckSet, am, xaAirOptLCksBndsInsts(ins, 0n, al_len(ins), ckSet, am, bm));
  }
}

/**
 * Rewrite any `(l.sar (l.add root 8*k) 3)` in `insts[i..n)` whose `k` lies inside a proven `[k_lo, k_hi]` interval
 * (`k_hi - k_lo <= 4096`) of `bnds` to `(l.add v0 (- k k0))`.
 * Soundness: `d1` proved `s_lo, s_hi in [0, INT64_MAX]` with `s_hi = s_lo + 8*(k_hi - k_lo)`, so every `k in [k_lo, k_hi]`
 * satisfies `0 <= s_lo <= root + 8*k <= s_hi <= INT64_MAX` with zero signed 64-bit wraparound possible.
 */
// local
function xaAirOptLCksRwInsts(insts: readonly unknown[], i: bigint, n: bigint, bnds: unknown, am: unknown, baseM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), baseM, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const ok = (
      al_equal(op, "l.sar") &&
      (
        pairp(ds) &&
        (
          al_bool((tail(ds) === null)) &&
          (
            al_equal(al_str(xaAirVDstType(head(ds))), "i64") &&
            (
              pairp(as) &&
              (
                pairp(tail(as)) &&
                (
                  al_bool((tail(tail(as)) === null)) &&
                  (
                    al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
                    (al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, as)), 3n))
                  )
                )
              )
            )
          )
        )
      )
    );
    if ((!al_truthy(ok))) {
      return xaAirOptLCksRwInsts(insts, al_wrap((i + 1n)), n, bnds, am, baseM, (al_truthy(chg) ? cons(ins, acc) : acc), chg);
    } else {
      const dn = xaAirVDstName(head(ds));
      const rk = xaAirOptLCksResolve(xaAirVOpArg1(nth(0n, as)), am, 0n, 8n);
      const rt = head(rk);
      const k = tail(rk);
      const iv = (bnds.get(rt) ?? null);
      const inIv = (
        pairp(iv) &&
        (
          al_bool((head(iv) < tail(iv))) &&
          (
            al_bool(((tail(iv) - head(iv)) <= 4096n)) &&
            (al_bool((k >= head(iv))) && al_bool((k <= tail(iv))))
          )
        )
      );
      if ((!al_truthy(inIv))) {
        return xaAirOptLCksRwInsts(insts, al_wrap((i + 1n)), n, bnds, am, baseM, (al_truthy(chg) ? cons(ins, acc) : acc), chg);
      } else {
        const prev = (baseM.get(rt) ?? null);
        if ((prev === null)) {
          return xaAirOptLCksRwInsts(insts, al_wrap((i + 1n)), n, bnds, am, mapPut(baseM, rt, cons(dn, k)), (al_truthy(chg) ? cons(ins, acc) : acc), chg);
        } else {
          const diff = (k - tail(prev));
          const nins = xaAirMkInst(
            ds,
            "l.add",
            [[sym("var"), head(prev)], [sym("imm-i"), diff]],
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          );
          return xaAirOptLCksRwInsts(insts, al_wrap((i + 1n)), n, bnds, am, baseM, cons(nins, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null))), true);
        }
      }
    }
  }
}

/** Partition `cblks` putting block named `fh` first so `xa-air-opt-blks-pri` roots dominators at `fh` (block 0). */
// local
function xaAirOptLCksFh0(cblks: unknown, fh: unknown, fblk: unknown, rest: unknown): unknown {
  if ((cblks === null)) {
    if ((fblk === null)) {
      return null;
    } else {
      return cons(fblk, reverse(rest));
    }
  } else if (al_equal(xaAirBlkName(head(cblks)), fh)) {
    return xaAirOptLCksFh0(tail(cblks), fh, head(cblks), rest);
  } else {
    return xaAirOptLCksFh0(tail(cblks), fh, fblk, cons(head(cblks), rest));
  }
}

/** Build block-index map `blk-name -> i` across vector `cvec[i..n)`. */
// local
function xaAirOptLCksBidx(cvec: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirOptLCksBidx(cvec, al_wrap((i + 1n)), n, mapPut(m, xaAirBlkName(al_vec_ref(cvec, i)), i));
  }
}

/**
 * Walk `rpo` inheriting dominating `base-m` from each block's immediate dominator (`idom`), rewriting ONLY blocks
 * dominated by the loop guard's continuing arm `cg` (never pre-guard header blocks where `iv == limit`).
 */
// local
function xaAirOptLCksRpo(rpo: unknown, cvec: readonly unknown[], idom: unknown, cg: bigint, bnds: unknown, am: unknown, obm: unknown, rwm: unknown): unknown {
  if ((rpo === null)) {
    return rwm;
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(cvec, b);
    const bn = xaAirBlkName(blk);
    const ins = xaAirBlkInsts(blk);
    const par = ((b === 0n) ? null : xaSbGetVal(b, idom));
    const ibm0 = ((par === null) ? null : (obm.get(par) ?? null));
    const ibm = ((ibm0 === null) ? new Map() : ibm0);
    if ((!(al_truthy(xaAirVDomP(cg, b, idom))))) {
      return xaAirOptLCksRpo(tail(rpo), cvec, idom, cg, bnds, am, mapPut(obm, b, ibm), rwm);
    } else {
      const r = xaAirOptLCksRwInsts(ins, 0n, al_len(ins), bnds, am, ibm, null, null);
      const rwm1 = (
        al_truthy(nth(2n, r))
          ? mapPut(rwm, bn, xaAirMkBlk(
            xaAirBlkId(blk),
            bn,
            xaAirBlkParams(blk),
            nth(0n, r),
            xaAirBlkTerm(blk),
            xaAirBlkAttrs(blk)
          ))
          : rwm
      );
      return xaAirOptLCksRpo(tail(rpo), cvec, idom, cg, bnds, am, mapPut(obm, b, nth(1n, r)), rwm1);
    }
  }
}

/** Replace rewritten blocks in `cblks` preserving original block order. */
// local
function xaAirOptLCksApply(cblks: unknown, rwm: unknown, acc: unknown): unknown {
  if ((cblks === null)) {
    return reverse(acc);
  } else {
    const blk = head(cblks);
    const hit = (rwm.get(xaAirBlkName(blk)) ?? null);
    return xaAirOptLCksApply(tail(cblks), rwm, cons(((hit === null) ? blk : hit), acc));
  }
}

/**
 * Inside a loop-versioned fast clone `cblks`, fold `(l.sar (l.add root 8*k) 3)` onto `(l.add v0 diff)` for `k`
 * inside proven `[k_lo, k_hi]` check intervals across blocks dominated by the guard's continuing arm `cgn`.
 */
export function xaAirOptLoopFoldCksSar(cblks: unknown, fh: unknown, cgn: unknown, cks: unknown, vmap: unknown, fx_2: unknown): unknown {
  const ckSet = xaAirOptLCksSet(cks, vmap, fx_2, new Map());
  if (((al_len(ckSet) < 2n) || (!stringp(cgn)))) {
    return cblks;
  } else {
    const ms = xaAirOptLCksMaps(cblks, new Map(), new Map());
    const am = tail(ms);
    const bnds = xaAirOptLCksBnds(cblks, ckSet, am, new Map());
    const ord = ((al_len(bnds) === 0n) ? null : xaAirOptLCksFh0(cblks, fh, null, null));
    if ((ord === null)) {
      return cblks;
    } else {
      const cvec = xaAirListToVec(ord);
      const cidx = xaAirOptLCksBidx(cvec, 0n, al_len(cvec), new Map());
      const cg = (cidx.get(cgn) ?? null);
      if ((!numberp(cg))) {
        return cblks;
      } else {
        const pri = xaAirOptBlksPri(cvec, cidx);
        const rwm = xaAirOptLCksRpo(nth(1n, pri), cvec, nth(2n, pri), cg, bnds, am, new Map(), new Map());
        if ((al_len(rwm) === 0n)) {
          return cblks;
        } else {
          return xaAirOptLCksApply(cblks, rwm, null);
        }
      }
    }
  }
}

/** True when fact list `fs` contains a `(range lo hi)` proving `|lo|, |hi| <= lim`. */
// local
function xaAirOptLRangeWithinP(fs: unknown, lim: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "range") &&
    pairp(tail(head(fs))) &&
    pairp(tail(tail(head(fs)))))) {
    const lo = nth(1n, head(fs));
    const hi = nth(2n, head(fs));
    if ((numberp(lo) && (!f64p(lo)) && numberp(hi) && (!f64p(hi)) && (lo >= (0n - lim)) && (hi <= lim))) {
      return true;
    } else {
      return xaAirOptLRangeWithinP(tail(fs), lim);
    }
  } else {
    return xaAirOptLRangeWithinP(tail(fs), lim);
  }
}

/**
 * Record `i64` destination `dn` in `safe-m` when `ins` provably produces a value in `[-2^60, 2^60]` so `root + 8*k`
 * (`|8*k| <= 32768`) cannot overflow signed 64-bit `INT64_MAX`/`INT64_MIN`.
 */
export function xaAirOptLIdxSafeTrack(op: unknown, args: unknown, dsts: unknown, safeM: unknown, valtbl: unknown): unknown {
  if ((!(pairp(dsts) && (tail(dsts) === null) && al_equal(xaAirVDstType(head(dsts)), "i64")))) {
    return safeM;
  } else {
    const dn = xaAirVDstName(head(dsts));
    if ((al_equal(op, "l.zext") || al_equal(op, "l.sext"))) {
      const s = ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type"))) ? nth(1n, args) : head(args));
      const sty = ((s === null) ? "" : al_str(xaAirVOpType(s, valtbl)));
      if ((al_equal(sty, "b1") || al_equal(sty, "i8") || al_equal(sty, "i16") || al_equal(sty, "i32"))) {
        return mapPut(safeM, dn, true);
      } else {
        return safeM;
      }
    } else if (((al_equal(op, "l.sar") || al_equal(op, "l.shr")) &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")))) {
      const k = xaAirVOpArg1(nth(1n, args));
      if ((numberp(k) && (!f64p(k)) && (k >= 3n) && (k <= 63n))) {
        return mapPut(safeM, dn, true);
      } else {
        return safeM;
      }
    } else if ((al_equal(op, "l.and") && pairp(args) && pairp(tail(args)))) {
      const a0 = nth(0n, args);
      const a1 = nth(1n, args);
      const k = (al_eq(xaAirVOpTag(a1), sym("imm-i")) ? xaAirVOpArg1(a1) : (al_eq(xaAirVOpTag(a0), sym("imm-i")) ? xaAirVOpArg1(a0) : null));
      if ((numberp(k) && (!f64p(k)) && (k >= 0n) && (k <= 1125899906842624n))) {
        return mapPut(safeM, dn, true);
      } else {
        return safeM;
      }
    } else if ((al_equal(op, "l.val.bits") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var")))) {
      const fs = xaAirVValFacts(xaAirVOpArg1(head(args)), valtbl);
      if ((al_truthy(xaAirOptLicmTagP(fs, "fix")) &&
        al_truthy(xaAirOptLRangeWithinP(fs, 1125899906842624n)))) {
        return mapPut(safeM, dn, true);
      } else {
        return safeM;
      }
    } else {
      return safeM;
    }
  }
}

/** True when `root` is provably bounded away from `INT64_MAX`/`INT64_MIN` so `root + 8*k` (`|8*k| <= 32768`) cannot wrap. */
// local
function xaAirOptLSar3SafeRootP(vn: unknown, safeM: unknown, valtbl: unknown): unknown {
  return (safeM.has(vn) ? true : xaAirOptLRangeWithinP(xaAirVValFacts(vn, valtbl), 1125899906842624n));
}

/**
 * Extracts `(root-var . k)` when `ins` is `(= (d i64) (l.sar (var s) (imm-i 3)))` with `s` in `add-m` (k8 mod 8 == 0)
 * or directly `(s . 0)`, enabling intra-block sibling `l.loadx`/`l.storex` index displacement folding.
 */
export function xaAirOptLIdxSar3Entry(args: unknown, addM: unknown, valtbl: unknown): unknown {
  if ((!(pairp(args) &&
    pairp(tail(args)) &&
    (tail(tail(args)) === null) &&
    al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
    al_equal(xaAirVOpArg1(nth(1n, args)), 3n)))) {
    return null;
  } else {
    const snm = xaAirVOpArg1(nth(0n, args));
    const hit = (addM.get(snm) ?? null);
    if (((!(hit === null)) &&
      (!(al_eq(head(hit), sym("shl")))) &&
      (al_mod(tail(hit), 8n) === 0n) &&
      (tail(hit) >= -32768n) &&
      (tail(hit) <= 32768n))) {
      return cons(head(hit), al_div(tail(hit), 8n));
    } else if (al_truthy(xaAirVTypeIsP(xaAirVValType(snm, valtbl), "i64"))) {
      return cons(snm, 0n);
    } else {
      return null;
    }
  }
}

/**
 * Folds a sibling `l.loadx`/`l.storex` whose index is `l.sar(l.add(root, 8*k), 3)` onto an earlier in-block
 * access on `(base, root)` at `idx0 = l.sar(l.add(root, 8*k0), 3)` with `0 <= k - k0 <= 511` and `nd` in `0..4095`.
 * Soundness: `sc == 8` is exact mod 2^64 unconditionally; `sc in {1, 2, 4}` requires `root` provably non-overflowing.
 * Returns `(rewritten-or-nil . updated-bsar-m)`.
 */
export function xaAirOptLIdxFoldSar3(ins: unknown, op: unknown, args: unknown, sar3M: unknown, bsarM: unknown, safeM: unknown, valtbl: unknown): unknown {
  const isSt = al_equal(op, "l.storex");
  const n = xaListLen(args);
  const minN = (al_truthy(isSt) ? 5n : 4n);
  const maxN = (al_truthy(isSt) ? 6n : 5n);
  if (((n < minN) ||
    (n > maxN) ||
    (!(al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-type")))) ||
    (!(al_eq(xaAirVOpTag(nth(1n, args)), sym("var")))) ||
    (!(al_eq(xaAirVOpTag(nth(2n, args)), sym("var")))) ||
    (!(al_eq(xaAirVOpTag(nth(3n, args)), sym("imm-i")))))) {
    return cons(null, bsarM);
  } else {
    const idxNm = xaAirVOpArg1(nth(2n, args));
    const sh = (sar3M.get(idxNm) ?? null);
    const sc = xaAirVOpArg1(nth(3n, args));
    const d = ((n === minN) ? 0n : (al_eq(xaAirVOpTag(nth(4n, args)), sym("imm-i")) ? xaAirVOpArg1(nth(4n, args)) : null));
    if (((sh === null) ||
      (d === null) ||
      (!numberp(sc)) ||
      f64p(sc) ||
      (!al_truthy(xaAirLFixnumFits(sc))) ||
      (!numberp(d)) ||
      f64p(d) ||
      (!((sc === 1n) || (sc === 2n) || (sc === 4n) || (sc === 8n))) ||
      ((!(sc === 8n)) && (!(al_truthy(xaAirOptLSar3SafeRootP(head(sh), safeM, valtbl))))))) {
      return cons(null, bsarM);
    } else {
      const key = (xaAirVOpArg1(nth(1n, args)) + (" " + head(sh)));
      const prev = (bsarM.get(key) ?? null);
      if ((prev === null)) {
        return cons(null, mapPut(bsarM, key, cons(idxNm, tail(sh))));
      } else {
        const diff = (tail(sh) - tail(prev));
        if (((diff < 0n) || (diff > 511n))) {
          return cons(null, bsarM);
        } else {
          const nd = (d + (diff * sc));
          if (((nd >= 0n) && (nd <= 4095n))) {
            const nargs = (
              al_truthy(isSt)
                ? [
                  nth(0n, args),
                  nth(1n, args),
                  [sym("var"), head(prev)],
                  nth(3n, args),
                  [sym("imm-i"), nd],
                  ((n === 6n) ? nth(5n, args) : nth(4n, args))
                ]
                : [nth(0n, args), nth(1n, args), [sym("var"), head(prev)], nth(3n, args), [sym("imm-i"), nd]]
            );
            return cons(
              xaAirMkInst(
                (al_truthy(isSt) ? null : xaAirInstDsts(ins)),
                op,
                nargs,
                xaAirInstFacts(ins),
                xaAirInstSrc(ins),
                xaAirInstAttrs(ins)
              ),
              bsarM
            );
          } else {
            return cons(null, bsarM);
          }
        }
      }
    }
  }
}

/** True when `op` is a pure single-result integer comparison that sets CPU flags for `l.select` fusion. */
// local
function xaAirOptLScmpOpP(op: unknown): unknown {
  return (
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
                (al_equal(op, "l.ule") || (al_equal(op, "l.ugt") || al_equal(op, "l.uge")))
              )
            )
          )
        )
      )
    )
  );
}

/** True when `op` is a pure non-trapping `i64` ALU op safe to hoist above a preceding comparison without changing semantics. */
// local
function xaAirOptLPureAluP(op: unknown): unknown {
  return (
    al_equal(op, "l.sar") ||
    (
      al_equal(op, "l.shr") ||
      (
        al_equal(op, "l.shl") ||
        (
          al_equal(op, "l.add") ||
          (
            al_equal(op, "l.sub") ||
            (al_equal(op, "l.val.bits") || (al_equal(op, "l.zext") || al_equal(op, "l.sext")))
          )
        )
      )
    )
  );
}

/** True when operand list `args` mentions SSA variable `vn`. */
// local
function xaAirOptLArgsUseP(args: unknown, vn: unknown): unknown {
  if ((args === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(args)), sym("var")) && al_equal(xaAirVOpArg1(head(args)), vn))) {
    return true;
  } else {
    return xaAirOptLArgsUseP(tail(args), vn);
  }
}

/** True when `ins` is a single-result `l.select` reading boolean `cnm` as its condition. */
// local
function xaAirOptLSelUsesP(ins: unknown, cnm: unknown): unknown {
  const args = xaAirInstArgs(ins);
  return (
    al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.select") &&
    (
      pairp(args) &&
      (al_eq(xaAirVOpTag(head(args)), sym("var")) && al_equal(xaAirVOpArg1(head(args)), cnm))
    )
  );
}

/**
 * Sink a single-result comparison (plus its immediately preceding `l.and` when fused into `test`) across one
 * intervening pure `i64` ALU instruction (`l.sar`/`l.add`/...) so x86-64/AArch64 fuses `test/cmp` + `cmov`.
 */
export function xaAirOptLSinkCmpSel(insts: readonly unknown[], i: bigint, n: bigint, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), chg);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const canSwap = (
      (al_wrap((i + 2n)) < n)
        ? (
          al_truthy(xaAirOptLScmpOpP(op))
            ? (
              pairp(dsts)
                ? (
                  (tail(dsts) === null)
                    ? (
                      al_equal(xaAirVDstType(head(dsts)), "b1")
                        ? (() => {
                          const cnm = xaAirVDstName(head(dsts));
                          const i1 = al_vec_ref(insts, al_wrap((i + 1n)));
                          const op1 = xaAirOptLicmOpstr(xaAirInstOp(i1));
                          const d1 = xaAirInstDsts(i1);
                          const i2 = al_vec_ref(insts, al_wrap((i + 2n)));
                          return (
                            al_truthy(xaAirOptLPureAluP(op1))
                              ? (
                                pairp(d1)
                                  ? (
                                    (tail(d1) === null)
                                      ? (
                                        al_truthy(xaAirOptLSelUsesP(i2, cnm))
                                          ? (
                                            al_bool((!(al_truthy(xaAirOptLArgsUseP(xaAirInstArgs(i1), cnm))))) &&
                                            al_bool((!(al_truthy(xaAirOptLArgsUseP(xaAirInstArgs(ins), xaAirVDstName(head(d1)))))))
                                          )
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
                )
                : null
            )
            : null
        )
        : null
    );
    if ((!al_truthy(canSwap))) {
      return xaAirOptLSinkCmpSel(insts, al_wrap((i + 1n)), n, (al_truthy(chg) ? cons(ins, acc) : acc), chg);
    } else {
      const i1 = al_vec_ref(insts, al_wrap((i + 1n)));
      const t1 = xaAirVDstName(head(xaAirInstDsts(i1)));
      const prevAcc = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
      const pullAnd = (
        pairp(prevAcc)
          ? (
            (al_equal(op, "l.eq") || al_equal(op, "l.ne"))
              ? (() => {
                const ip = head(prevAcc);
                const dp = xaAirInstDsts(ip);
                return (
                  al_equal(xaAirOptLicmOpstr(xaAirInstOp(ip)), "l.and")
                    ? (
                      pairp(dp)
                        ? (
                          (tail(dp) === null)
                            ? (() => {
                              const vp = xaAirVDstName(head(dp));
                              return (
                                al_truthy(xaAirOptLArgsUseP(xaAirInstArgs(ins), vp))
                                  ? (
                                    al_bool((!(al_truthy(xaAirOptLArgsUseP(xaAirInstArgs(i1), vp))))) &&
                                    al_bool((!(al_truthy(xaAirOptLArgsUseP(xaAirInstArgs(ip), t1)))))
                                  )
                                  : null
                              );
                            })()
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
      if (al_truthy(pullAnd)) {
        return xaAirOptLSinkCmpSel(insts, al_wrap((i + 2n)), n, cons(ins, cons(head(prevAcc), cons(i1, tail(prevAcc)))), true);
      } else {
        return xaAirOptLSinkCmpSel(insts, al_wrap((i + 2n)), n, cons(ins, cons(i1, prevAcc)), true);
      }
    }
  }
}

/**
 * Direct AIR-L regression probe for `xa-air-opt-l-idx-fold-sar3` overflow soundness: parses `src`, runs
 * `xa-air-opt-l-idx-disp-fn`, and returns the printed AIR-L of its first function.
 */
export function xaAirOptLIdxSar3Probe(src: unknown): unknown {
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    return ("PARSE-ERR:" + tail(pr));
  } else {
    const __th_1 = pr;
    const __th_2 = tail(__th_1);
    const __th_3 = xaAirModFuncs(__th_2);
    const __th_4 = head(__th_3);
    const __th_5 = xaAirOptLIdxDispFn(__th_4);
    return xaAirPrintFn(__th_5);
  }
}

/** Build a list of `n` zeros prepended to `tail` for `xa-air-pwf-ptw-esc-data-probe`. */
// local
function xaAirPwfPtwEscMklist(n: bigint, tail_2: unknown): unknown {
  if ((n <= 0n)) {
    return tail_2;
  } else {
    return xaAirPwfPtwEscMklist(al_wrap((n - 1n)), cons(0n, tail_2));
  }
}

/**
 * Direct regression probe for `xa-air-pwf-ptw-esc-data`: returns `'overflow` on a `n`-element quoted list or
 * whether symbol `target` is marked escaped in a small quoted table.
 */
export function xaAirPwfPtwEscDataProbe(n: unknown, target: unknown): unknown {
  const xs = xaAirPwfPtwEscMklist(n, [target]);
  const r = xaAirPwfPtwEscData([["d0", "list", xs]], new Map());
  if (al_eq(r, sym("overflow"))) {
    return sym("overflow");
  } else if (r.has(target)) {
    return sym("escaped");
  } else {
    return sym("missed");
  }
}

/** Collect deduplicated `rt_clo_*` references across `lmod` and `cmod` reusing an already-built `bclo-tbl`. */
// local
function xaAirM4bCollectBcloRefsTbl(lmod: unknown, cmod: unknown, tbl: unknown): unknown {
  const r0 = (
    (lmod === null)
      ? cons(new Map(), null)
      : xaAirRtCollectFnsBclos(xaAirModFuncs(lmod), tbl, new Map(), null)
  );
  const r1 = ((lmod === null) ? r0 : xaAirRtScanSexpBclos(xaAirModData(lmod), tbl, head(r0), tail(r0)));
  const r2 = ((cmod === null) ? r1 : xaAirRtScanSexpBclos(xaCmodXcmdata(cmod), tbl, head(r1), tail(r1)));
  const r3 = ((cmod === null) ? r2 : xaAirRtScanSexpBclos(xaCmodXcmquos(cmod), tbl, head(r2), tail(r2)));
  return reverse(tail(r3));
}

/** Mark any `imm-sym` (and its checked wproof fallback partner) in operand worklist `stk` as escaped in `esc-m`. */
// local
function xaAirM4bKdsEscOps(stk: unknown, escM: unknown): unknown {
  if ((stk === null)) {
    return escM;
  } else {
    const a = head(stk);
    const r = tail(stk);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("imm-sym"))) {
      const s = al_str(xaAirVOpArg1(a));
      const pt = xaAirWproofPartner(s);
      const e1 = mapPut(escM, s, true);
      return xaAirM4bKdsEscOps(r, ((pt === null) ? e1 : mapPut(e1, pt, true)));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirM4bKdsEscOps(xaAppendFast(xaAirVOpArg2(a), r), escM);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirM4bKdsEscOps(cons(nth(2n, a), r), escM);
    } else {
      return xaAirM4bKdsEscOps(r, escM);
    }
  }
}

/** Collect constant integer values defined locally in a caller block (exact mirror of `xa-air-opt-kd-caller-consts`). */
// local
function xaAirM4bKdsConsts(insts: readonly unknown[], i: bigint, n: bigint, cm: unknown): unknown {
  if ((i >= n)) {
    return cm;
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const dn = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
    const dty = ((dn === null) ? "" : al_str(xaAirVDstType(head(dsts))));
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const tag0P = xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0");
    const ncm = ((dn === null) ? cm : ((al_equal(op, "h.const") &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-i")) &&
      al_truthy(xaAirLFixnumFits(xaAirVOpArg1(head(args))))) ? (() => {
      const w = (8n * xaAirVOpArg1(head(args)));
      return mapPut(cm, dn, cons(w, w));
    })() : ((al_equal(op, "l.add") &&
      al_equal(dty, "i64") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-i")) &&
      al_equal(nth(1n, args), [sym("imm-i"), 0n])) ? (() => {
      const w = xaAirOptKbWrap(xaAirVOpArg1(nth(0n, args)));
      return mapPut(cm, dn, cons(w, w));
    })() : ((al_equal(op, "l.fix.word") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-i"))) ? (() => {
      const w0 = xaAirOptKbWrap(xaAirVOpArg1(head(args)));
      const w = (al_truthy(tag0P) ? w0 : xaAirOptKbAnd(w0, -8n));
      return mapPut(cm, dn, cons(w, w));
    })() : ((al_equal(op, "l.fix.word") &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("var")) &&
      cm.has(xaAirVOpArg1(head(args)))) ? (() => {
      const r = (cm.get(xaAirVOpArg1(head(args))) ?? null);
      if (al_truthy(tag0P)) {
        return mapPut(cm, dn, r);
      } else if ((pairp(r) && (head(r) === tail(r)))) {
        const w = xaAirOptKbAnd(head(r), -8n);
        return mapPut(cm, dn, cons(w, w));
      } else {
        return cm;
      }
    })() : (((al_equal(op, "l.val.bits") || al_equal(op, "h.refine")) &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("var")) &&
      cm.has(xaAirVOpArg1(head(args)))) ? mapPut(cm, dn, (cm.get(xaAirVOpArg1(head(args))) ?? null)) : (al_equal(op, "call.rt") ? xaWordKdCallerU64Const(dn, args, cm) : cm)))))));
    return xaAirM4bKdsConsts(insts, al_wrap((i + 1n)), n, ncm);
  }
}

/** Resolve call argument operands under `cm` into interval tuples and join them into `seed-m`. */
// local
function xaAirM4bKdsCargs(args: unknown, cm: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    const tg = xaAirVOpTag(a);
    const r = (al_eq(tg, sym("var")) ? (cm.get(xaAirVOpArg1(a)) ?? null) : (al_eq(tg, sym("imm-i")) ? (() => {
      const w = xaAirOptKbWrap(xaAirVOpArg1(a));
      return cons(w, w);
    })() : null));
    return xaAirM4bKdsCargs(tail(args), cm, cons(r, acc));
  }
}

/** Elementwise interval join of two call-site argument tuples `a` and `b`. */
// local
function xaAirM4bKdsJoin(a: unknown, b: unknown, acc: unknown): unknown {
  if (((a === null) || (b === null))) {
    return reverse(acc);
  } else {
    const x = head(a);
    const y = head(b);
    const j = (
      ((x === null) || (y === null))
        ? null
        : cons(((head(x) < head(y)) ? head(x) : head(y)), ((tail(x) > tail(y)) ? tail(x) : tail(y)))
    );
    return xaAirM4bKdsJoin(tail(a), tail(b), cons(j, acc));
  }
}

/** Record one call-site argument interval tuple `tup` into `seed-m` under `tgt`. */
// local
function xaAirM4bKdsAdd1(tgt: unknown, tup: unknown, seedM: unknown): unknown {
  if ((!seedM.has(tgt))) {
    return mapPut(seedM, tgt, tup);
  } else {
    const old = (seedM.get(tgt) ?? null);
    if (((!(al_eq(old, sym("bad")))) && (xaListLen(old) === xaListLen(tup)))) {
      return mapPut(seedM, tgt, xaAirM4bKdsJoin(old, tup, null));
    } else {
      return mapPut(seedM, tgt, sym("bad"));
    }
  }
}

/** Record `tup` for direct callee `tgt` and its checked wproof fallback partner when present. */
// local
function xaAirM4bKdsAdd(tgt: unknown, tup: unknown, seedM: unknown): unknown {
  const sm1 = xaAirM4bKdsAdd1(tgt, tup, seedM);
  const pt = xaAirWproofPartner(tgt);
  if ((pt === null)) {
    return sm1;
  } else {
    return xaAirM4bKdsAdd1(pt, tup, sm1);
  }
}

/** Scan caller instructions `insts[i..n)` for escapes and call-site constant seeds without running `ipa-hrel`. */
// local
function xaAirM4bKdsInsts(insts: readonly unknown[], i: bigint, n: bigint, cm: unknown, escM: unknown, seedM: unknown): unknown {
  if ((i >= n)) {
    return cons(escM, seedM);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if ((al_equal(op, "call") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))) {
      return xaAirM4bKdsInsts(insts, al_wrap((i + 1n)), n, cm, xaAirM4bKdsEscOps(tail(args), escM), xaAirM4bKdsAdd(al_str(xaAirVOpArg1(head(args))), xaAirM4bKdsCargs(tail(args), cm, null), seedM));
    } else {
      return xaAirM4bKdsInsts(insts, al_wrap((i + 1n)), n, cm, xaAirM4bKdsEscOps(args, escM), seedM);
    }
  }
}

/** Scan caller blocks `blocks[b..nb)` accumulating escaped symbols and direct call-site constant seeds. */
// local
function xaAirM4bKdsBlks(blocks: readonly unknown[], b: bigint, nb: bigint, cm: unknown, escM: unknown, seedM: unknown): unknown {
  if ((b >= nb)) {
    return cons(escM, seedM);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const cm1 = xaAirM4bKdsConsts(insts, 0n, al_len(insts), cm);
    const ir = xaAirM4bKdsInsts(insts, 0n, al_len(insts), cm1, escM, seedM);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    if ((al_equal(top, "tailcall") && pairp(targs) && al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))) {
      return xaAirM4bKdsBlks(blocks, al_wrap((b + 1n)), nb, cm1, xaAirM4bKdsEscOps(tail(targs), head(ir)), xaAirM4bKdsAdd(al_str(xaAirVOpArg1(head(targs))), xaAirM4bKdsCargs(tail(targs), cm1, null), tail(ir)));
    } else {
      return xaAirM4bKdsBlks(blocks, al_wrap((b + 1n)), nb, cm1, xaAirM4bKdsEscOps(targs, head(ir)), tail(ir));
    }
  }
}

/** Mark any `(sym ...)` or `(imm-sym ...)` inside module data `stk` as escaped in `esc-m`. */
// local
function xaAirM4bKdsData(stk: unknown, escM: unknown): unknown {
  if ((stk === null)) {
    return escM;
  } else {
    const x = head(stk);
    const r = tail(stk);
    if ((!pairp(x))) {
      return xaAirM4bKdsData(r, escM);
    } else if (((al_eq(head(x), sym("sym")) || al_eq(head(x), sym("imm-sym"))) && pairp(tail(x)))) {
      return xaAirM4bKdsData(r, mapPut(escM, al_str(head(tail(x))), true));
    } else {
      return xaAirM4bKdsData(cons(head(x), cons(tail(x), r)), escM);
    }
  }
}

/** Scan all module functions `fns` accumulating `(esc-m . seed-m)` without running `ipa-hrel`. */
// local
function xaAirM4bKdsFns(fns: unknown, escM: unknown, seedM: unknown): unknown {
  if ((fns === null)) {
    return cons(escM, seedM);
  } else {
    const blks = xaAirFnBlocks(head(fns));
    const r = xaAirM4bKdsBlks(blks, 0n, al_len(blks), new Map(), escM, seedM);
    return xaAirM4bKdsFns(tail(fns), head(r), tail(r));
  }
}

/** Fast `(esc-m . seed-m)` collector mirroring `xa-air-opt-kd-collect-seeds` without `xa-air-ipa-hrel-mod`. */
export function xaAirM4bKdScanOnly(fns: unknown, data: unknown): unknown {
  return xaAirM4bKdsFns(fns, xaAirM4bKdsData(data, new Map()), new Map());
}

/** Run fused `'def` tasks in parallel with `'bclotbl` and optional deferred type check `'tychk`, returning `(raw-vec . bclo-tbl)`. */
// local
function xaAirM4bPmapDefBclo(tasks: unknown, chk: unknown): unknown {
  const n = al_len(tasks);
  const tail_2 = cons(cons(sym("bclotbl"), null), ((chk === null) ? null : [cons(sym("tychk"), chk)]));
  const rv = pmapVec(
    xaAirM4bChkWaveWorker,
    xaAirListToVec(xaAirM4bTagTasksLoop(tasks, sym("def"), al_wrap((n - 1n)), tail_2))
  );
  return cons(xaAirVecFromLoop(rv, 0n, n, null), al_at(rv, n));
}

/** True when `hrel = (prng . rel-m)` would stamp any function in chunk metadata list `meta` (exact `hrel-apply-one` test). */
// local
function xaAirM4bMetaHrelHitP(meta: unknown, prng: unknown, relM: unknown): unknown {
  if (((meta === null) || al_eq(head(meta), sym("meta")))) {
    return null;
  } else if (al_truthy((() => {
    const ent = head(meta);
    const knm = xaAirM4bBaseNm(nth(0n, ent));
    const fpR = xaAirIpaLrStampPs(nth(1n, ent), knm, 0n, new Map(), prng, null, null);
    const bpR = xaAirIpaLrStampPs(nth(2n, ent), knm, 0n, new Map(), prng, null, null);
    const rseed = xaAirIpaLsubSeedPs(knm, head(bpR), 0n, head(bpR), relM, null, new Map());
    return al_or(tail(fpR), () => al_or(tail(bpR), () => al_bool((al_len(rseed) > 0n))));
  })())) {
    return true;
  } else {
    return xaAirM4bMetaHrelHitP(tail(meta), prng, relM);
  }
}

/** Collect chunk indices `i..n-1` whose speculative metadata in `rv` received at least one `hrel` stamp. */
// local
function xaAirM4bFindHrelHits(rv: unknown, i: bigint, n: bigint, prng: unknown, relM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const res = al_at(rv, i);
    const meta = nth(4n, res);
    return xaAirM4bFindHrelHits(rv, al_wrap((i + 1n)), n, prng, relM, (al_truthy(xaAirM4bMetaHrelHitP(meta, prng, relM)) ? cons(i, acc) : acc));
  }
}

/** Rebuild one `hfn` task `tk` with updated `kd-full` and `want-meta = nil` for exact hit-chunk recompilation. */
// local
function xaAirM4bHfnTaskWithKd(tk: unknown, kdFull: unknown): unknown {
  const w = nth(7n, tk);
  return [
    nth(0n, tk),
    nth(1n, tk),
    nth(2n, tk),
    nth(3n, tk),
    nth(4n, tk),
    nth(5n, tk),
    nth(6n, tk),
    [nth(0n, w), nth(1n, w), nth(2n, w), nth(3n, w), kdFull, nth(5n, w), null]
  ];
}

/** Build recompile task list for hit chunk indices `hits`. */
// local
function xaAirM4bMkRecompTasks(hits: unknown, tasks: unknown, kdFull: unknown, acc: unknown): unknown {
  if ((hits === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirM4bMkRecompTasks(tail(hits), tasks, kdFull, cons(xaAirM4bHfnTaskWithKd(al_at(tasks, head(hits)), kdFull), acc));
  }
}

/** Splice recompiled hit chunk results `rvec` back into their exact slots in `out-v`. */
// local
function xaAirM4bSpliceHits(hits: unknown, rvec: unknown, j: bigint, outV: unknown): unknown {
  if ((hits === null)) {
    return outV;
  } else {
    return xaAirM4bSpliceHits(tail(hits), rvec, al_wrap((j + 1n)), vecSet(outV, head(hits), al_at(rvec, j)));
  }
}

/**
 * Run fused `'hfn` tasks overlapped with `'bclotbl`, optional `'hrel` (`hrel-arg`), and optional `'tychk`;
 * recompile only chunks whose metadata actually received an `hrel` stamp. Returns `(list raw-vec bclo-tbl)`.
 */
// local
function xaAirM4bPmapHfnSpec(tasks: unknown, chk: unknown, hrelArg: unknown, kdBase: unknown): unknown {
  const n = al_len(tasks);
  const t0 = ((chk === null) ? null : [cons(sym("tychk"), chk)]);
  const t1 = ((hrelArg === null) ? t0 : cons(cons(sym("hrel"), hrelArg), t0));
  const tail_2 = cons(cons(sym("bclotbl"), null), t1);
  const rv = pmapVec(
    xaAirM4bChkWaveWorker,
    xaAirListToVec(xaAirM4bTagTasksLoop(tasks, sym("hfn"), al_wrap((n - 1n)), tail_2))
  );
  const raw0 = xaAirVecFromLoop(rv, 0n, n, null);
  const bcloTbl = al_at(rv, n);
  const hrel = ((hrelArg === null) ? null : al_at(rv, al_wrap((n + 1n))));
  if ((hrel === null)) {
    return [raw0, bcloTbl];
  } else {
    const hits = xaAirM4bFindHrelHits(raw0, 0n, n, head(hrel), tail(hrel), null);
    if ((hits === null)) {
      return [raw0, bcloTbl];
    } else {
      const kdFull = cons(mapPut(head(kdBase), sym("__hrel_ipa__"), hrel), tail(kdBase));
      const rvec = (
        (tail(hits) === null)
          ? [xaAirM4bParFusedHfuncChunk(xaAirM4bHfnTaskWithKd(al_at(tasks, head(hits)), kdFull))]
          : pmapVec(xaAirM4bParFusedHfuncChunk, xaAirM4bMkRecompTasks(hits, tasks, kdFull, null))
      );
      return [xaAirM4bSpliceHits(hits, rvec, 0n, raw0), bcloTbl];
    }
  }
}

/** Lower one indexed AIR-H bucket through `xa-air-opt-h-fn-dk` and `xa-air-h2l-fn-with-data`. */
// local
function xaAirM4bParH2lLoop(items: unknown, dk: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return cons(true, reverse(acc));
  } else {
    const it = head(items);
    return xaAirM4bParH2lLoop(tail(items), dk, cons(cons(head(it), xaAirH2lFnWithData(xaAirOptHFnDk(tail(it), dk), dk)), acc));
  }
}

/** Bucket worker entry for order-preserving parallel AIR-H to AIR-L lowering. */
// local
function xaAirM4bParH2lBucket(task: unknown): unknown {
  return xaAirM4bParH2lLoop(head(task), tail(task), null);
}

/** Fused `-O1` bucket loop running H-opt -> H2L -> KD apply -> `xa-air-m4b-opt-l-fn-pre` in one wave. */
// local
function xaAirM4bParHl1Loop(items: unknown, dk: unknown, kdCtx: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return cons(true, reverse(acc));
  } else {
    const it = head(items);
    return xaAirM4bParHl1Loop(tail(items), dk, kdCtx, cons(
      cons(
        head(it),
        xaAirM4bOptLFnPre(xaAirOptKdApplyOne(xaAirH2lFnWithData(xaAirOptHFnDk(tail(it), dk), dk), kdCtx))
      ),
      acc
    ));
  }
}

/** Bucket worker entry for fused `-O1` order-preserving small-module lowering and pre-optimization. */
// local
function xaAirM4bParHl1Bucket(task: unknown): unknown {
  const sh = tail(task);
  return xaAirM4bParHl1Loop(head(task), head(sh), tail(sh), null);
}

/** Apply KD seeds and `xa-air-m4b-opt-l-fn-pre` over one indexed AIR-L bucket. */
// local
function xaAirM4bParLpreLoop(items: unknown, kdCtx: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return cons(true, reverse(acc));
  } else {
    const it = head(items);
    return xaAirM4bParLpreLoop(tail(items), kdCtx, cons(cons(head(it), xaAirM4bOptLFnPre(xaAirOptKdApplyOne(tail(it), kdCtx))), acc));
  }
}

/** Bucket worker entry for order-preserving parallel AIR-L pre-optimization. */
// local
function xaAirM4bParLpreBucket(task: unknown): unknown {
  return xaAirM4bParLpreLoop(head(task), tail(task), null);
}

/** Apply `xa-air-m4b-opt-l-fn-post-ro` over one indexed AIR-L bucket with shared `ro-fns`. */
// local
function xaAirM4bParLpostLoop(items: unknown, roFns: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return cons(true, reverse(acc));
  } else {
    const it = head(items);
    return xaAirM4bParLpostLoop(tail(items), roFns, cons(cons(head(it), xaAirM4bOptLFnPostRo(tail(it), roFns)), acc));
  }
}

/** Bucket worker entry for order-preserving parallel AIR-L post-optimization. */
// local
function xaAirM4bParLpostBucket(task: unknown): unknown {
  return xaAirM4bParLpostLoop(head(task), tail(task), null);
}

/** Apply `xa-air-opt-r2-post-fn` over one indexed `-O2` AIR-L bucket. */
// local
function xaAirM4bParR2postLoop(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return cons(true, reverse(acc));
  } else {
    const it = head(items);
    return xaAirM4bParR2postLoop(tail(items), cons(cons(head(it), xaAirOptR2PostFn(tail(it))), acc));
  }
}

/** Bucket worker entry for order-preserving parallel `-O2` R2 post-optimization. */
// local
function xaAirM4bParR2postBucket(task: unknown): unknown {
  return xaAirM4bParR2postLoop(head(task), null);
}

/** Sequential `xa-air-m4b-opt-l-fn-post-ro` over `fns` (avoids worker spawn overhead for tiny `-O1` post waves). */
// local
function xaAirM4bSeqLpostLoop(fns: unknown, roFns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirM4bSeqLpostLoop(tail(fns), roFns, cons(xaAirM4bOptLFnPostRo(head(fns), roFns), acc));
  }
}

/** Apply a pure bucket worker `tag` across `fns` in `k`-way LPT-balanced parallel buckets preserving exact order. */
// local
function xaAirM4bParMapOrd(fns: unknown, tag: unknown, shared: unknown, maxK: bigint): unknown {
  const tg = xaAirOptParTagAll(fns, 0n, null, 0n);
  const n = nth(1n, tg);
  const k = ((n < maxK) ? n : maxK);
  const bks = xaAirOptParLptBuckets(nth(0n, tg), k);
  const ts = xaAirOptParMkTasks(bks, shared, null);
  const m = xaAirOptParMergeRes(
    pmapVec(
      xaAirM4bChkWaveWorker,
      xaAirListToVec(xaAirM4bTagTasksLoop(ts, tag, al_wrap((al_len(ts) - 1n)), null))
    )
  );
  return xaAirOptParStripIdx(tail(m), null);
}

/** Revalidate or demote W13-C `wproof` sites only on functions carrying `(wproof-calls ...)`. */
// local
function xaAirM4bWproofPreIpa(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    return xaAirM4bWproofPreIpa(tail(fns), cons(((xaAirWproofCallsOf(fn) === null) ? fn : xaAirWproofLCheck(fn)), acc));
  }
}

/**
 * Order-preserving parallel small-module optimizer replacing sequential `xa-air-opt-compile-hmod-opts` on `< 64`-fn
 * builds (`bench/u64/u64_bench.aln` etc.): uses 1 fused wave at `-O1` (zero `ipa-hrel`, sequential `lpost`), and compact
 * `k <= 4` waves at `-O2` while preserving 100% identical function order and ELF bytes. Returns `(lmod . bclo-tbl)`.
 */
// local
function xaAirM4bOptHmodParSmall(hmod: unknown, noInlineP: unknown, o2P: unknown, chk: unknown): unknown {
  const hmod1 = (al_truthy(noInlineP) ? hmod : xaAirOptHInlineMod(hmod));
  const modData = xaAirModData(hmod1);
  const dk0 = xaAirH2lBuildDataKinds(modData, new Map());
  const wcr = xaAirWproofCertifyFnsOpt(xaAirModFuncs(hmod1), dk0);
  const hfns = head(wcr);
  const dk = tail(wcr);
  const tg = xaAirOptParTagAll(hfns, 0n, null, 0n);
  const n = nth(1n, tg);
  const kLim = ((n <= 32n) ? 4n : 8n);
  const k = ((n < kLim) ? n : kLim);
  const bks = xaAirOptParLptBuckets(nth(0n, tg), k);
  const t0 = ((chk === null) ? null : [cons(sym("tychk"), chk)]);
  const prePr = (
    (!al_truthy(o2P))
      ? (() => {
        const kd1 = xaAirM4bKdScanOnly(hfns, modData);
        const ts = xaAirOptParMkTasks(bks, cons(dk, kd1), null);
        const nt = al_len(ts);
        const tail_2 = cons(cons(sym("bclotbl"), null), t0);
        const rv = pmapVec(
          xaAirM4bChkWaveWorker,
          xaAirListToVec(xaAirM4bTagTasksLoop(ts, sym("hl1"), al_wrap((nt - 1n)), tail_2))
        );
        return cons(
          xaAirOptParStripIdx(tail(xaAirOptParMergeRes(xaAirVecFromLoop(rv, 0n, nt, null))), null),
          al_at(rv, nt)
        );
      })()
      : (() => {
        const ts = xaAirOptParMkTasks(bks, dk, null);
        const nt = al_len(ts);
        const tail_2 = cons(cons(sym("kdseeds"), cons(hfns, modData)), cons(cons(sym("bclotbl"), null), t0));
        const rv = pmapVec(
          xaAirM4bChkWaveWorker,
          xaAirListToVec(xaAirM4bTagTasksLoop(ts, sym("h2l"), al_wrap((nt - 1n)), tail_2))
        );
        const h2lFns = xaAirOptParStripIdx(tail(xaAirOptParMergeRes(xaAirVecFromLoop(rv, 0n, nt, null))), null);
        return cons(xaAirM4bParMapOrd(h2lFns, sym("lpre"), al_at(rv, nt), kLim), al_at(rv, al_wrap((nt + 1n))));
      })()
  );
  const pre = head(prePr);
  const bcloTbl = tail(prePr);
  const mid = xaAirPtwModPassSafe(pre, modData);
  const f0 = xaAirM4bWproofPreIpa(mid, null);
  const f1 = xaAirIpaLenRangeLMod(f0, modData);
  const f1b = xaAirOptLInlineRoLoopFns(f1);
  const f2 = (al_truthy(o2P) ? xaAirIpaSvnmPromoteX64(f1b) : f1b);
  const roFns = xaAirPwfRoFns(f2, new Map());
  const f2p = (
    (al_truthy(o2P) && (xaListLen(f2) >= 8n))
      ? xaAirM4bParMapOrd(f2, sym("lpost"), roFns, 16n)
      : xaAirM4bSeqLpostLoop(f2, roFns, null)
  );
  const f3 = xaAirOptLInlineStraightMod(f2p);
  const f4 = (((!al_truthy(o2P)) || (!al_truthy(xaAirAnyO2NonSizeP(f3)))) ? f3 : ((xaListLen(f3) >= 8n) ? (() => {
    const f3a = xaAirOptR3PropLenRetFnsData(xaAirOptR3IpaI32PwfFnsData(xaAirOptR3InlPwfFns(f3), modData), modData);
    return xaAirOptR4PostModData(xaAirM4bParMapOrd(f3a, sym("r2post"), null, 16n), modData);
  })() : xaAirOptR2PostModData(f3, modData)));
  const f5 = xaAirM4bWproofPreIpa(f4, null);
  const privP = xaAirVHasAttrP(xaAirModAttrs(hmod1), "privileged");
  const lfns = xaAirLFixEffectsOpts(f5, privP);
  return cons(xaAirMkMod(xaAirModName(hmod1), modData, lfns, xaAirModAttrs(hmod1)), bcloTbl);
}

