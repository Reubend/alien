// [Alien pure view (ts) | 254 fns, 0 structs | 32 effectful]
// effects: sys-exec=2, xa-jit-call=1, io=5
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
 * Emit the stdlib runtime-bridge hook trampolines (`xfn___xa_*` -> `xfn:xa-std-*`) for an x86-64 AIR XAO unit
 * when forced (the `std_` module) or when the unit itself defines `xa-std-parse-lisp`.
 */
export function xaXaoOptHooksAirX64(localSet: unknown, force_2: unknown): unknown {
  if ((!(al_truthy(force_2) || (!(xaSbGet("xa-std-parse-lisp", localSet) === null))))) {
    return null;
  } else {
    return reverse(
      xaAsm(
        null,
        label("xfn___xa_parse_lisp"),
        jmp("xfn:xa-std-parse-lisp"),
        label("xfn___xa_format_sexp"),
        jmp("xfn:xa-std-format-sexp"),
        label("xfn___xa_format_program"),
        jmp("xfn:xa-std-format-program"),
        label("xfn___xa_sort_keys"),
        jmp("xfn:xa-std-sort-keys"),
        label("xfn___xa_f64_parse"),
        jmp("xfn:xa-std-f64-parse")
      )
    );
  }
}

/** Read `-O2` or `--O2` after the compiler's `--` delimiter (nil in Stage-0 where sys-argv is unavailable). */
export function xaCliO2Loop(av: unknown): unknown {
  if ((av === null)) {
    return null;
  } else if ((al_equal(head(av), "-O2") || al_equal(head(av), "--O2"))) {
    return true;
  } else {
    return xaCliO2Loop(tail(av));
  }
}

/** True when `-O2` or `--O2` was passed after `--` to the native compiler process. */
/** @caps (!io !try) */
export function xaCliO2P(): unknown {
  const r = xaTry(
    (() => {
      return sysArgv();
    })
  );
  if ((al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n)))) {
    return xaCliO2Loop(xaObjCliAfterDd(tail(al_at(r, 1n))));
  } else {
    return null;
  }
}

/** Scan post-`--` driver flags for `--acr` (preemptive) or `--acr-coop` (cooperative), returning `'acr`, `'acr-coop`, or `nil`. */
export function xaCliAcrLoop(av: unknown, mode: unknown): unknown {
  if ((av === null)) {
    return mode;
  } else if (al_equal(head(av), "--acr-coop")) {
    return xaCliAcrLoop(tail(av), sym("acr-coop"));
  } else if (al_equal(head(av), "--acr")) {
    return xaCliAcrLoop(tail(av), (al_eq(mode, sym("acr-coop")) ? mode : sym("acr")));
  } else {
    return xaCliAcrLoop(tail(av), mode);
  }
}

/** Read the opt-in ACR mode (`'acr`, `'acr-coop`, or `nil`) after `--` (nil in Stage-0 where sys-argv is unavailable). */
/** @caps (!io !try) */
export function xaCliAcrMode(): unknown {
  const r = xaTry(
    (() => {
      return sysArgv();
    })
  );
  if ((al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n)))) {
    return xaCliAcrLoop(xaObjCliAfterDd(tail(al_at(r, 1n))), null);
  } else {
    return null;
  }
}

/** Build `n` synthetic `val` parameter specs `((p0 val) ...)` and populate `valtbl`/`valord` for an external AIR stub. */
export function xaXaoAcrStubParams(i: unknown, n: unknown, ps: unknown, vt: unknown, vo: unknown): unknown {
  if ((i >= n)) {
    return [reverse(ps), vt, reverse(vo)];
  } else {
    const pnm = ("xp" + al_str(i));
    return xaXaoAcrStubParams(al_wrap((i + 1n)), n, cons([pnm, "val"], ps), mapPut(vt, pnm, ["val", "param"]), cons(pnm, vo));
  }
}

/** Build `n` `"val"` return type names and matching `(imm-nil)` return operands for an external AIR stub. */
export function xaXaoAcrStubRets(n: unknown, tys: unknown, ops: unknown): unknown {
  if ((n <= 0n)) {
    return cons(tys, ops);
  } else {
    return xaXaoAcrStubRets(al_wrap((n - 1n)), cons("val", tys), cons([sym("imm-nil")], ops));
  }
}

/**
 * Construct one synthetic 1-block `air-fn` stub matching an `ext-sigs` entry `(arity retcnt capmask)` so
 * `xa-acr-audit-and-rewrite-mod` can verify sibling calls/closures and validate cross-unit ACR hook stubs.
 */
export function xaXaoAcrStubFn(nm: unknown, sig: unknown): unknown {
  const ar = nth(0n, sig);
  const rc = nth(1n, sig);
  const cmask = nth(2n, sig);
  const pr = xaXaoAcrStubParams(0n, ar, null, new Map(), null);
  const nret = ((rc < 0n) ? 8n : ((rc > 1n) ? rc : 1n));
  const rr = xaXaoAcrStubRets(nret, null, null);
  const attrs = ((rc < 0n) ? ["var-results"] : null);
  const blk = xaAirMkBlk(0n, "entry", nth(0n, pr), [], xaAirMkTerm("ret", tail(rr), null, null), null);
  return xaAirMkFn(
    nm,
    nth(0n, pr),
    head(rr),
    0n,
    cmask,
    [blk],
    nth(1n, pr),
    nth(2n, pr),
    mapPut(new Map(), "entry", 0n),
    attrs
  );
}

/** Convert every entry of `ext-sigs` into a temporary trailing stub `air-fn` for ACR auditing/verification. */
export function xaXaoAcrExtStubs(ks: unknown, extSigs: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    return xaXaoAcrExtStubs(tail(ks), extSigs, cons(xaXaoAcrStubFn(k, (extSigs.get(k) ?? null)), acc));
  }
}

/** Keep the first `n` elements of `xs` in order. */
export function xaXaoTakeN(xs: unknown, n: unknown, acc: unknown): unknown {
  if (((n <= 0n) || (xs === null))) {
    return reverse(acc);
  } else {
    return xaXaoTakeN(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/**
 * Run ACR auditing, actor/hook rewriting, FFI pointer rematerialization, and preemption-poll insertion on an XAO AIR-L
 * module, using temporary stubs for `ext-sigs` during `xa-acr-audit-and-rewrite-mod` and restoring conservative external
 * call effects afterwards.
 */
export function xaXaoAcrRewriteLmod(lmod: unknown, cmod0b: unknown, extSigs: unknown, preemptP: unknown): unknown {
  if (al_truthy(xaAirRtModUsesJitP(lmod))) {
    throw new Error("acr-compile: JIT-host compilation is not supported by the ACR runtime");
  } else {
    const realFns = xaAirModFuncs(lmod);
    const nReal = xaListLen(realFns);
    const stubs = ((extSigs === null) ? null : xaXaoAcrExtStubs(mapKeys(extSigs), extSigs, null));
    const lmodExt = (
      (stubs === null)
        ? lmod
        : xaAirMkMod(
          xaAirModName(lmod),
          xaAirModData(lmod),
          xaAppendFast(realFns, stubs),
          xaAirModAttrs(lmod)
        )
    );
    const bclo0 = xaAirRtCollectBcloRefs(lmod, cmod0b);
    const pr = xaAcrAuditAndRewriteMod(lmodExt, cmod0b, bclo0, preemptP);
    const lmod1 = nth(0n, pr);
    if ((stubs === null)) {
      return lmod1;
    } else {
      const kept = xaXaoTakeN(xaAirModFuncs(lmod1), nReal, null);
      const fixed = xaAirLFixEffectsOpts(kept, null);
      return xaAirMkMod(xaAirModName(lmod1), xaAirModData(lmod1), fixed, xaAirModAttrs(lmod1));
    }
  }
}

/** Conservative stack-frame byte bound for one normalized x86-64 function IR list (matching `xa-acr-c-frame-bytes`). */
export function xaXaoAcrFrameBytes(irList: unknown, acc: unknown): unknown {
  if ((irList === null)) {
    return acc;
  } else {
    const ins = head(irList);
    const op = (pairp(ins) ? head(ins) : -1n);
    const add = ((al_equal(op, 18n) || al_equal(op, 20n)) ? 8n : (al_equal(op, 12n) ? (() => {
      const k = nth(2n, ins);
      if ((al_equal(nth(1n, ins), 4n) && numberp(k) && (k > 0n))) {
        return k;
      } else {
        return 0n;
      }
    })() : (al_equal(op, 11n) ? (() => {
      const k = nth(2n, ins);
      if ((al_equal(nth(1n, ins), 4n) && numberp(k) && (k < 0n))) {
        return (0n - k);
      } else {
        return 0n;
      }
    })() : (al_equal(op, 14n) ? (() => {
      const k = nth(3n, ins);
      if ((al_equal(nth(1n, ins), 4n) && al_equal(nth(2n, ins), 4n) && numberp(k) && (k < 0n))) {
        return (0n - k);
      } else {
        return 0n;
      }
    })() : (al_equal(op, 31n) ? (al_equal(nth(1n, ins), 4n) ? 16n : 0n) : 0n)))));
    return xaXaoAcrFrameBytes(tail(irList), (acc + add));
  }
}

/** Prefix `.Lacr_p_` / `.Lacr_pr_` inline poll labels with `objid` so they stay unit-local and never collide on COMDAT. */
export function xaXaoAcrLocLbl(s: unknown, objid: unknown): unknown {
  if ((!stringp(s))) {
    return s;
  } else if (((al_len(s) >= 8n) && al_equal(al_sub(s, 0n, 8n), ".Lacr_p_"))) {
    return (objid + ("xap_" + al_sub(s, 8n, al_len(s))));
  } else if (((al_len(s) >= 9n) && al_equal(al_sub(s, 0n, 9n), ".Lacr_pr_"))) {
    return (objid + ("xapr_" + al_sub(s, 9n, al_len(s))));
  } else {
    return s;
  }
}

/** Rewrite `.Lacr_p_*` / `.Lacr_pr_*` labels inside one compiled x86-64 function IR list to unit-local `objid`-prefixed names. */
export function xaXaoAcrLocIr(xs: unknown, objid: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : -1n);
    const nins = ((al_equal(op, 0n) || al_equal(op, 7n) || al_equal(op, 8n)) ? [op, xaXaoAcrLocLbl(nth(1n, ins), objid)] : ((al_equal(op, 5n) || al_equal(op, 6n)) ? [op, nth(1n, ins), xaXaoAcrLocLbl(nth(2n, ins), objid)] : ins));
    return xaXaoAcrLocIr(tail(xs), objid, cons(nins, acc));
  }
}

/**
 * Peephole, optionally inline ACR preemption polls + verify post-RA CFG + localize poll labels, and track max frame bytes.
 * Returns `(cons flat-rev-acc max-frame)`.
 */
export function xaAirXaoX64FlattenIrsAcr(irs: unknown, fns: unknown, mod: unknown, objid: unknown, preemptP: unknown, jtblMap: unknown, acc: unknown, mf: unknown): unknown {
  if ((irs === null)) {
    return cons(acc, mf);
  } else {
    const opt0 = xaPeepholeForMod(head(irs), mod);
    const fname = (pairp(fns) ? xaAirFnName(head(fns)) : "xao_fn");
    const opt1 = (al_truthy(preemptP) ? xaAcrInlinePollX64(opt0, fname, null) : opt0);
    const _ver = (
      al_truthy(preemptP)
        ? (() => {
          const vr = xaAcrVerifyPostRaCfgNormPfx(fname, opt1, jtblMap, null, objid);
          if ((pairp(vr) && al_truthy(head(vr)))) {
            return true;
          } else {
            throw new Error(("acr-compile: post-RA CFG verification failed in " + fname));
          }
        })()
        : true
    );
    const opt = (al_truthy(preemptP) ? xaXaoAcrLocIr(opt1, objid, null) : opt1);
    const fb = xaXaoAcrFrameBytes(opt, 8n);
    const mf2 = ((fb > mf) ? fb : mf);
    return xaAirXaoX64FlattenIrsAcr(tail(irs), (pairp(fns) ? tail(fns) : null), mod, objid, preemptP, jtblMap, xaRevPrepend(opt, acc), mf2);
  }
}

/** Emit a startup `acr_max_frame = max(acr_max_frame, unit-mf)` guard when an ACR unit claims more than 4096 bytes. */
export function xaXaoAcrBumpMfIr(objid: unknown, unitMf: unknown, buf: unknown): unknown {
  if ((unitMf <= 4096n)) {
    return buf;
  } else {
    const okLbl = (objid + "xmf_ok");
    return xaAsm(
      buf,
      movRrip(0n, "acr_max_frame"),
      movRi(1n, unitMf),
      cmpRr(0n, 1n),
      jcc("ge", okLbl),
      movRipr("acr_max_frame", 1n),
      label(okLbl)
    );
  }
}

/** Peephole each per-function x86-64 IR list and prepend it (reversed) onto one flat XAO text accumulator. */
export function xaAirXaoX64FlattenIrs(irs: unknown, mod: unknown, acc: unknown): unknown {
  if ((irs === null)) {
    return acc;
  } else {
    const opt = xaPeepholeForMod(head(irs), mod);
    return xaAirXaoX64FlattenIrs(tail(irs), mod, xaRevPrepend(opt, acc));
  }
}

/**
 * Emit pre-interned `(weight qid . datum)` quotes in order as straight-line `xq_*` slot stores onto a reverse IR
 * accumulator, using M4b's buffer-based quote emitter for AIR XAO7 init.
 */
export function xaAirXaoX64QuotesBuf(wquos: unknown, qenv: unknown, acc: unknown): unknown {
  if ((wquos === null)) {
    return acc;
  } else {
    const ent = tail(head(wquos));
    const qlbl = xaInitQenvLbl("xq_", head(ent), al_at(qenv, 3n));
    const a1 = xaInitEmitQvalBuf(tail(ent), 0n, qenv, acc);
    return xaAirXaoX64QuotesBuf(tail(wquos), qenv, xaAsm(a1, movRipr(qlbl, 0n)));
  }
}

/**
 * Build an XAO unit's `initlbl` routine (symbol/bignum interning, optional ACR `acr_max_frame` bump, and quoted data)
 * and, when top-level forms exist, a separate `xa_top_<objpfx>` routine calling the synthetic top-level function.
 */
export function xaAirXaoX64InitIrAcr(initlbl: unknown, allowskip: unknown, cmod: unknown, topFn: unknown, fnLblMap: unknown, acrMf: unknown): unknown {
  const qmod0 = xaCmodUpd(cmod, _code, null, _cold, null);
  const pi = xaInitPreinternQuotes(reverse(xaCmodXcmquos(qmod0)), 0n, 0n, 0n, null, qmod0);
  const smod2 = nth(3n, pi);
  const objpfx = xaCmodXcmobjpfx(smod2);
  const qenv = [xaCmodXcmsyms(smod2), xaCmodXcmstrs(smod2), xaCmodXcmbigs(smod2), objpfx];
  const nslots0 = (3n + nth(0n, pi));
  const nslots = (((nslots0 & 1n) === 0n) ? al_wrap((nslots0 + 1n)) : nslots0);
  const buf = xaAsm(null, label(initlbl));
  const buf_2 = xaRtProWith(nslots, 0n, buf);
  const buf_3 = ((acrMf > 4096n) ? xaXaoAcrBumpMfIr(objpfx, acrMf, buf_2) : buf_2);
  const buf_4 = xaInitSymsBuf(reverse(xaCmodXcmsymord(smod2)), objpfx, buf_3);
  const buf_5 = xaInitBigsBuf(reverse(xaCmodXcmbigord(smod2)), objpfx, buf_4);
  const buf_6 = xaAirXaoX64QuotesBuf(nth(2n, pi), qenv, buf_5);
  const hasTop = ((!(xaCmodXcmtops(smod2) === null)) ? true : xaSbHasP(topFn, fnLblMap));
  const topcode = (al_truthy(hasTop) ? xaAsm(null, call(xaBeX64FnLbl(topFn, fnLblMap))) : null);
  const splitP = (al_truthy(allowskip) ? al_bool((xaCmodSandboxP(smod2) === null)) : null);
  const tpr = ((!al_truthy(splitP)) ? xaEmitInitTopcode(topcode, allowskip, smod2, buf_6) : ((topcode === null) ? cons(buf_6, smod2) : xaEmitInitTopcode(
    topcode,
    true,
    smod2,
    xaRtProWith(nslots, 0n, xaAsm(xaRtEpiOnto(buf_6), label(("xa_top_" + objpfx))))
  )));
  const smod2b = tail(tpr);
  const buf_7 = xaRtEpiOnto(head(tpr));
  const opt = xaPeepholeForMod(reverse(buf_7), smod2b);
  const smod3 = xaCmodUpd(smod2b, _code, null);
  return cons(smod3, opt);
}

/** Standard non-ACR wrapper for `xa-air-xao-x64-init-ir-acr`. */
export function xaAirXaoX64InitIrAs(initlbl: unknown, allowskip: unknown, cmod: unknown, topFn: unknown, fnLblMap: unknown): unknown {
  return xaAirXaoX64InitIrAcr(initlbl, allowskip, cmod, topFn, fnLblMap, 0n);
}

/**
 * Parallel XAO codegen worker: compile one slice of AIR-L functions to x86-64 IR lists on a code-reset copy of
 * the pre-interned module with a disjoint label-id base; returns the `xa-be-x64-compile-mod-loop-opts` result.
 */
export function xaAirXaoX64ParChunk(task: unknown): unknown {
  const baseId = nth(0n, task);
  const chunkFuncs = nth(1n, task);
  const cmod = nth(2n, task);
  const fnLblMap = nth(3n, task);
  const dataMap = nth(4n, task);
  const m0 = xaCmodUpd(
    cmod,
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
  return xaBeX64CompileModLoopOpts(chunkFuncs, fnLblMap, dataMap, m0, null, null, null);
}

/**
 * Merge parallel XAO worker results in chunk order: concatenate IR lists and fold each worker's new
 * symbol/string/bignum/quote/data interns back into the master module; propagates the first worker error.
 */
export function xaAirXaoX64ParMerge(resVec: unknown, idx: unknown, nchunks: unknown, cmod: unknown, newId: unknown, irsRev: unknown, syms: unknown, symord: unknown, strs: unknown, strord: unknown, bigs: unknown, bigord: unknown, quos: unknown, data: unknown): unknown {
  if ((idx >= nchunks)) {
    return xaAirOk(
      [
        reverse(irsRev),
        xaCmodUpd(
          cmod,
          _code,
          null,
          _cold,
          null,
          _id,
          newId,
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
        )
      ]
    );
  } else {
    const cr = al_at(resVec, idx);
    if (al_truthy(xaAirErrP(cr))) {
      return cr;
    } else {
      const pl = tail(cr);
      const cirs = nth(0n, pl);
      const cm = nth(1n, pl);
      const csymord = xaCmodXcmsymord(cm);
      const cstrord = xaCmodXcmstrord(cm);
      const cbigord = xaCmodXcmbigord(cm);
      return xaAirXaoX64ParMerge(resVec, al_wrap((idx + 1n)), nchunks, cmod, newId, xaRevPrepend(cirs, irsRev), xaParMergeInternMap(csymord, syms), xaAppendFast(csymord, symord), xaParMergeInternMap(cstrord, strs), xaAppendFast(cstrord, strord), xaParMergeInternMap(cbigord, bigs), xaAppendFast(cbigord, bigord), xaAppendFast(xaCmodXcmquos(cm), quos), xaAppendFast(xaCmodXcmdata(cm), data));
    }
  }
}

/** Compile XAO functions sequentially for checked builds or below 32 functions, otherwise use pre-interned workers. */
export function xaAirXaoX64CompilePar(funcs: unknown, modData: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, checkP: unknown): unknown {
  const nfuncs = xaListLen(funcs);
  if ((al_truthy(checkP) || (nfuncs < 32n))) {
    return xaBeX64CompileModLoopOpts(funcs, fnLblMap, dataMap, cmod, null, checkP, null);
  } else {
    const cmodp = ((modData === null) ? cmod : xaAirPreinternDataLoop(modData, cmod));
    const nworkers = 8n;
    const q = al_div(nfuncs, nworkers);
    const r = al_mod(nfuncs, nworkers);
    const id0 = xaCmodXcmid(cmodp);
    const tasks = xaAirSplitChunksLoop(
      funcs,
      0n,
      nworkers,
      q,
      r,
      id0,
      10000000n,
      cmodp,
      fnLblMap,
      dataMap,
      null,
      null,
      null
    );
    const resVec = pmapVec(xaAirXaoX64ParChunk, tasks);
    const newId = (id0 + ((nworkers + 1n) * 10000000n));
    return xaAirXaoX64ParMerge(resVec, 0n, nworkers, cmodp, newId, null, xaCmodXcmsyms(cmodp), xaCmodXcmsymord(cmodp), xaCmodXcmstrs(cmodp), xaCmodXcmstrord(cmodp), xaCmodXcmbigs(cmodp), xaCmodXcmbigord(cmodp), xaCmodXcmquos(cmodp), xaCmodXcmdata(cmodp));
  }
}

/**
 * Compile one x86-64 incremental module through the AIR pipeline (shared XAO frontend, optional -O2 / ACR passes,
 * AIR lowering/opt, AIR x86-64 codegen for the portable or ACR runtime) into `XAO1` text or `XAO7` binary.
 */
/** @caps (!jit !io !try) */
export function xaCompileXaoAirX64CoreFmt(forms0: unknown, objid: unknown, extalist: unknown, forcehooks: unknown, ifitems: unknown, xao7P: unknown, xmeP: unknown): unknown {
  const ifm = xaXifPickItemMetas(ifitems, null);
  const unit = xaNtUnit(forms0, xmeP);
  const mforms = xaExpandProgramIf(head(unit), ifm);
  const privmap = xaModUnitPrivmap(head(unit), ifm, tail(unit));
  const _pchk = xaCheckPureSyntax(mforms);
  const noTc = xaCliNoTypecheckP();
  const strictTc = (al_equal(objid, "std_") ? null : xaCliStrictTypesP());
  const o2 = xaCliO2P();
  const acrMode = xaCliAcrMode();
  const preemptP = al_eq(acrMode, sym("acr"));
  const mod0a = xaCmodNew();
  const cflags = ((al_truthy(noTc) || al_truthy(strictTc)) ? xaCflagsWithTc(null, noTc, strictTc) : null);
  const mod0b = (
    (al_truthy(o2) || al_truthy(noTc) || al_truthy(strictTc))
      ? xaCmodUpd(mod0a, _o2, [o2, null, null, cflags])
      : mod0a
  );
  const mod0c = (al_truthy(preemptP) ? xaCmodWithAcrPreempt(mod0b) : mod0b);
  const mod0 = xaXaoCmodFpContract(xaCmodUpd(mod0c, _objpfx, objid));
  const mod0e = xaXaoSeedExterns(extalist, mod0);
  const mod1a = xaXifScanUnit(mforms, objid, xaTgxExtItems(ifitems), ifm, privmap, mod0e);
  const _ffi = xaFfiValidateMod(mod1a);
  const genRefs = xaXaoGenStdRefs(xaCmodXcmfuns(mod1a));
  const mod1 = xaRstlLowerCmod(xaXaoSeedGenRefs(genRefs, mod1a));
  const mod1u = xaCheckUniqueMod(xaCheckFnCapsMod(mod1, null));
  const mod1s0 = xaShakeMod(xaTrmKeepImpls(mod1u), null);
  const mod1s = (
    al_eq(xaCmodXcmfunord(mod1s0), xaCmodXcmfunord(mod1u))
      ? mod1s0
      : xaCheckFnCapsMod(mod1s0, null)
  );
  const mod1f = xaInferFixparams(mod1s);
  const mres0 = (al_truthy(o2) ? xaO2MresBuild(xaCmodXcmfunord(mod1f), xaCmodXcmfuns(mod1f), null) : null);
  const mod1ty0 = (al_truthy(o2) ? xaAirPrepCmodCanonTail(mod1f, mres0, true) : xaInferTypesMod(mod1f));
  const mod1ty = xaXaoEtaWrapEffpolyMod(mod1ty0);
  const localSet = xaBuildNameSet(xaCmodXcmfunord(mod1ty), null);
  const extalist1 = xaXaoGenRefExterns(genRefs, localSet, extalist);
  const aliasMetas = xaAppendFast(ifm, xaTaOwnMetas(mforms, ifm));
  const mvRetMap = xaXaoA64MvRetMap(xaTgxExtItems(ifitems), aliasMetas, new Map());
  const extSigs = xaXaoA64ExtSigsLoop(extalist1, localSet, mvRetMap, new Map());
  const fnLblMapExt = xaXaoA64ExtLblsLoop(extalist1, localSet, new Map());
  const topFn = xaAirPickTopFnPfx(xaCmodXcmfuns(mod1ty), fnLblMapExt, ("xa_top_" + objid), 0n);
  const lr = xaAirLLowerModCmodOpts(mod1ty, topFn, [("xao_" + objid), true, extSigs]);
  const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
  const modData = xaAirModData(hmod);
  const fnLblMapLoc = xaAirBuildFnLblMap(mod1ty, topFn);
  const fnLblMap0 = xaXaoA64OverlayMap(mapKeys(fnLblMapLoc), fnLblMapLoc, fnLblMapExt);
  const dataMap = xaAirBuildDataMapLoop(modData, new Map());
  const lmod0 = xaAirOptCompileHmod(null, hmod);
  const lmod = (al_truthy(acrMode) ? xaXaoAcrRewriteLmod(lmod0, mod1ty, extSigs, preemptP) : lmod0);
  const verifyIr = xaCliVerifyIrP();
  const _verify = (
    al_truthy(verifyIr)
      ? xaAirM4bRequireVerified(xaAirVerifyModExtOpts(lmod, null, extSigs))
      : true
  );
  const lfuncs = xaAirModFuncs(lmod);
  const fnLblMap1 = xaAirRegLiftedLamsPfxLoop(lfuncs, fnLblMap0, objid, 0n);
  const fnLblMap = (al_truthy(acrMode) ? xaAcrAllBcloFnLbls(fnLblMap1) : fnLblMap1);
  const cmod0b = xaAirEmitLamClos(lfuncs, fnLblMap, topFn, mod1ty);
  const fSp = xaAirSplitTopFn(lfuncs, topFn, xaCmodXcmfuns(cmod0b), null, null);
  const uRes = xaAirXaoX64CompilePar(head(fSp), modData, fnLblMap, dataMap, cmod0b, verifyIr);
  const uPl = (al_truthy(xaAirErrP(uRes)) ? (() => { throw new Error(tail(uRes)); })() : tail(uRes));
  const uIrs = nth(0n, uPl);
  const cmod0c1 = xaCmodUpd(nth(1n, uPl), _code, null);
  const tRes = (
    (tail(fSp) === null)
      ? xaAirOk([null, cmod0c1])
      : xaAirXaoX64CompilePar(tail(fSp), modData, fnLblMap, dataMap, cmod0c1, verifyIr)
  );
  const tPl = (al_truthy(xaAirErrP(tRes)) ? (() => { throw new Error(tail(tRes)); })() : tail(tRes));
  const tIrs = nth(0n, tPl);
  const cmod0c = xaCmodUpd(nth(1n, tPl), _code, null);
  const jtblMap = (
    al_truthy(preemptP)
      ? xaAcrExtractJtblsPfx(xaCmodXcmdata(cmod0c), null, null, new Map(), (objid + "xjtbl_"))
      : null
  );
  const uFlat = (
    al_truthy(acrMode)
      ? xaAirXaoX64FlattenIrsAcr(uIrs, head(fSp), cmod0c, objid, preemptP, jtblMap, null, 0n)
      : cons(xaAirXaoX64FlattenIrs(uIrs, cmod0c, null), 0n)
  );
  const btEndLbl = (objid + "xbt_end");
  const tFlat = (
    al_truthy(acrMode)
      ? xaAirXaoX64FlattenIrsAcr(tIrs, tail(fSp), cmod0c, objid, preemptP, jtblMap, xaAsm(head(uFlat), label(btEndLbl)), tail(uFlat))
      : cons(xaAirXaoX64FlattenIrs(tIrs, cmod0c, xaAsm(head(uFlat), label(btEndLbl))), 0n)
  );
  const hookIr = xaXaoOptHooksAirX64(localSet, forcehooks);
  const initlbl = ("xa_init_" + objid);
  const ipr = xaAirXaoX64InitIrAcr(initlbl, true, cmod0c, topFn, fnLblMap, (al_truthy(acrMode) ? tail(tFlat) : 0n));
  const mod5 = head(ipr);
  const initIr = tail(ipr);
  const codeForms = reverse(xaRevPrepend(initIr, xaRevPrepend(hookIr, head(tFlat))));
  const tres0 = (al_truthy(xao7P) ? xaXaoEncTextBin(codeForms) : xaXaoEncText(codeForms));
  const utePr = xaXaoExtractUserTextEnd(nth(2n, tres0), btEndLbl, null);
  const userTextEnd = head(utePr);
  const tres = [nth(0n, tres0), nth(1n, tres0), tail(utePr), nth(3n, tres0)];
  const g2 = xaEmitDataBigslots(reverse(xaCmodXcmbigord(mod5)), mod5, null);
  const g3 = xaEmitDataQuoslots(reverse(xaCmodXcmquos(mod5)), mod5, g2);
  const g4 = xaEmitDataSymslots(reverse(xaCmodXcmsymord(mod5)), mod5, g3);
  const gres = (al_truthy(xao7P) ? xaXaoEncDataBin(reverse(g4)) : xaXaoEncData(reverse(g4)));
  const m1 = xaEmitDataGlobs(reverse(xaCmodXcmglobord(mod5)), mod5, null);
  const mres = (al_truthy(xao7P) ? xaXaoEncDataBin(reverse(m1)) : xaXaoEncData(reverse(m1)));
  const c1 = xaEmitDataSymstrs(reverse(xaCmodXcmsymord(mod5)), mod5, null);
  const c2 = xaEmitDataBigstrs(reverse(xaCmodXcmbigord(mod5)), mod5, c1);
  const c3 = xaEmitDataStrs(reverse(xaCmodXcmstrord(mod5)), mod5, c2);
  const c4 = xaRevPrepend(reverse(xaCmodXcmdata(mod5)), c3);
  const c5 = xaEmitDataFnclos(xaCmodXcmfunord(mod5), mod5, c4);
  const cres = (al_truthy(xao7P) ? xaXaoEncDataBin(reverse(c5)) : xaXaoEncData(reverse(c5)));
  const expnames = xaExportNamesFor(mod5);
  return xaXaoAbiDescEmit(
    mod5,
    lmod,
    xao7P,
    (
      al_truthy(xao7P)
        ? xaXao7Format(objid, initlbl, null, tres, gres, mres, cres, expnames, mod5, null, userTextEnd)
        : xaXaoFormat(objid, initlbl, tres, gres, mres, cres, expnames, mod5, userTextEnd)
    )
  );
}

/** Compile one x86-64 AIR module into text-format `XAO1`. */
/** @caps (!jit !io !try) */
export function xaCompileXaoAirX64Core(forms0: unknown, objid: unknown, extalist: unknown, forcehooks: unknown, ifitems: unknown): unknown {
  return xaCompileXaoAirX64CoreFmt(forms0, objid, extalist, forcehooks, ifitems, null, null);
}

/** Compile one x86-64 AIR module into binary `XAO7`. */
/** @caps (!jit !io !try) */
export function xaCompileXao7AirX64Core(forms0: unknown, objid: unknown, extalist: unknown, forcehooks: unknown, ifitems: unknown): unknown {
  return xaCompileXaoAirX64CoreFmt(forms0, objid, extalist, forcehooks, ifitems, true, null);
}

/**
 * Compile the full (unshaken) portable runtime with the M4b trampolines, JIT compat bridges, and JIT symtab into
 * a linkable x86-64 `_runtime` `XAO1`/`XAO7` object (plus an `xa_init__rt_` routine if it interns literals).
 */
export function xaCompileRtXaoAirX64Fmt(xao7P: unknown): unknown {
  const rtPr = xaAirRtFullModAndLblMap("x86-64");
  const rtMod = head(rtPr);
  const rtFnLblMap = tail(rtPr);
  const fpre = xaBeX64FpxPreconds(rtMod);
  const proofLabels = mapPut(rtFnLblMap, sym("xa-fpx-runtime-preconditions"), fpre);
  const cmod0 = xaCmodUpd(xaCmodNew(), _objpfx, "_rt_");
  const rtDm = xaBeX64BuildDataMapLoop(xaAirModData(rtMod), new Map());
  const rtRes = xaAirXaoX64CompilePar(xaAirModFuncs(rtMod), xaAirModData(rtMod), proofLabels, rtDm, cmod0, null);
  const rtPl = (al_truthy(xaAirErrP(rtRes)) ? (() => { throw new Error(tail(rtRes)); })() : tail(rtRes));
  const rtIrs = nth(0n, rtPl);
  const cmod1 = xaCmodUpd(nth(1n, rtPl), _code, null);
  const needInit = (
    al_bool((!(xaCmodXcmquos(cmod1) === null))) ||
    (al_bool((!(xaCmodXcmsymord(cmod1) === null))) || al_bool((!(xaCmodXcmbigord(cmod1) === null))))
  );
  const ipr = (
    al_truthy(needInit)
      ? xaAirXaoX64InitIrAs("xa_init__rt_", null, cmod1, "", new Map())
      : cons(cmod1, null)
  );
  const cmod2 = head(ipr);
  const initIr = tail(ipr);
  const trampCode = xaAppendFast(xaAirM4bTrampolineIr(), xaAirM4bJitCompatIr());
  const rtCode0 = xaAirXaoX64FlattenIrs(rtIrs, cmod2, xaRevPrepend(trampCode, null));
  const rtCode = reverse((al_truthy(needInit) ? xaRevPrepend(initIr, rtCode0) : rtCode0));
  const bcloRefs = mapKeys(xaAirRtBcloTable());
  const g2 = xaEmitDataBigslots(reverse(xaCmodXcmbigord(cmod2)), cmod2, null);
  const g3 = xaEmitDataQuoslots(reverse(xaCmodXcmquos(cmod2)), cmod2, g2);
  const g4 = xaEmitDataSymslots(reverse(xaCmodXcmsymord(cmod2)), cmod2, g3);
  const ec1 = xaEmitDataSymstrs(reverse(xaCmodXcmsymord(cmod2)), cmod2, null);
  const ec2 = xaEmitDataBigstrs(reverse(xaCmodXcmbigord(cmod2)), cmod2, ec1);
  const ec3 = xaEmitDataStrs(reverse(xaCmodXcmstrord(cmod2)), cmod2, ec2);
  const extraC = reverse(xaRevPrepend(reverse(xaCmodXcmdata(cmod2)), ec3));
  const rtData0 = xaAppendFast(xaAirM4bRtDataOpts(bcloRefs, null), extraC);
  const defLbls = xaAirM4bCollectDataLbls(
    rtCode,
    xaAirM4bCollectDataLbls(rtData0, xaLblPut("xa_bss_base", true, null))
  );
  const jitSyms = xaAirRtFilterDefinedSyms(xaAirRtJitSymsX64(rtFnLblMap, fpre), defLbls, null);
  const rtData = xaAppendFast(xaAirM4bRtDataOpts(bcloRefs, jitSyms), extraC);
  const tres = (al_truthy(xao7P) ? xaXaoEncTextBin(rtCode) : xaXaoEncText(rtCode));
  const gres = ((g4 === null) ? [0n, "", null, null] : (al_truthy(xao7P) ? xaXaoEncDataBin(reverse(g4)) : xaXaoEncData(reverse(g4))));
  const mres = [0n, "", null, null];
  const cres = (al_truthy(xao7P) ? xaXaoEncDataBin(rtData) : xaXaoEncData(rtData));
  if (al_truthy(xao7P)) {
    return xaXao7Format(
      "_runtime",
      (al_truthy(needInit) ? "xa_init__rt_" : null),
      true,
      tres,
      gres,
      mres,
      cres,
      null,
      xaCmodNew(),
      null,
      0n
    );
  } else {
    return xaXaoFormat(
      "_runtime",
      (al_truthy(needInit) ? "xa_init__rt_" : "NONE"),
      tres,
      gres,
      mres,
      cres,
      null,
      xaCmodNew(),
      0n
    );
  }
}

/** Compile the x86-64 portable runtime into a `_runtime` `XAO1` text object. */
export function xaCompileRtXaoAirX64(): unknown {
  return xaCompileRtXaoAirX64Fmt(null);
}

/** Compile the x86-64 portable runtime into a `_runtime` `XAO7` binary object. */
export function xaCompileRtXao7AirX64(): unknown {
  return xaCompileRtXaoAirX64Fmt(true);
}

/** Build the bundled Linux x86-64 ACR optional runtime manifest (core scheduler, dirty I/O, epoll/uring reactor, par). */
export function xaXaoAcrRtManifest(): unknown {
  const allForms = xaAppendFast(
    xaAcrRtForms(),
    xaAppendFast(xaAcrDioForms(), xaAppendFast(xaAcrReactorForms(), xaAcrParForms()))
  );
  const allSigs = xaAppendFast(
    xaAcrRtExpectedSigs(),
    xaAppendFast(
      xaAcrDioExpectedSigs(),
      xaAppendFast(xaAcrReactorExpectedSigs(), xaAcrParExpectedSigs())
    )
  );
  const allAsm = xaAppendFast(xaAcrRtAsmIr(), xaAcrReactorX64AsmIr());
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
    "xa_acr_xao_runtime",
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

/** Route `rt_gc_entry`'s call from stock `rt_gc_run` to ACR's pooled `rt_acr_gc_run` (fails closed if missing). */
export function xaXaoAcrGcGate(ir: unknown, seen: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    if (al_truthy(seen)) {
      return reverse(acc);
    } else {
      throw new Error("acr-xao: rt_gc_entry call to rt_gc_run missing");
    }
  } else if ((al_equal(head(ir), [9n, "rt_gc_run"]) || al_equal(head(ir), ["call", "rt_gc_run"]))) {
    return xaXaoAcrGcGate(tail(ir), true, cons([head(head(ir)), "rt_acr_gc_run"], acc));
  } else {
    return xaXaoAcrGcGate(tail(ir), seen, cons(head(ir), acc));
  }
}

/** Patch the quad after `(label "acr_max_frame")` in normalized ACR `.data` to `mf` (fails closed if absent). */
export function xaXaoAcrPatchMaxFrame(xs: unknown, mf: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    throw new Error("acr-xao: acr_max_frame missing from ACR runtime .data");
  } else if ((pairp(head(xs)) &&
    al_equal(head(head(xs)), 0n) &&
    al_equal(nth(1n, head(xs)), "acr_max_frame"))) {
    if ((pairp(tail(xs)) && pairp(head(tail(xs))) && al_equal(head(head(tail(xs))), 46n))) {
      return xaAppendFast(reverse(acc), cons(head(xs), cons([46n, mf], tail(tail(xs)))));
    } else {
      throw new Error("acr-xao: acr_max_frame is not followed by a quad");
    }
  } else {
    return xaXaoAcrPatchMaxFrame(tail(xs), mf, cons(head(xs), acc));
  }
}

/** Validate, lower, and verify the unshaken optional ACR runtime routines for `_runtime_acr` XAO compilation. */
export function xaXaoAcrLowerRt(): unknown {
  const man = xaXaoAcrRtManifest();
  const manifest = xaAcrPrepareManifest(man);
  const stockRaw = tail(manifest);
  const vr = head(manifest);
  if ((!al_truthy(xaAcrOkP(vr)))) {
    throw new Error(tail(vr));
  } else {
    const vv = tail(vr);
    const optData = nth(0n, vv);
    const optRforms = nth(1n, vv);
    const optSigs = nth(2n, vv);
    const optLbls = nth(3n, vv);
    const asmNorm = nth(4n, vv);
    const dataNorm = xaXaoAcrPatchMaxFrame(nth(5n, vv), 4096n, null);
    const mergedSigs = xaAcrMergeMap(optSigs, nth(2n, stockRaw));
    const mergedLbls = xaAcrMergeMap(optLbls, nth(3n, stockRaw));
    const optFns0 = xaAirRtLowerRoutines(optRforms, "x86-64", mergedSigs);
    const optFns = xaAirLFixEffectsOpts(optFns0, true);
    const _asmOk = xaAcrCheckAsmCalls(optFns, xaAcrManAsmRoots(man));
    const optLmod = xaAirMkMod(xaAcrManName(man), optData, optFns, ["privileged"]);
    const ver = xaAcrVerifyModPar(optLmod, true);
    if ((nth(0n, ver) === null)) {
      throw new Error(("acr-xao: optional AIR verification failed: " + xaBeX64JoinErrs(nth(1n, ver))));
    } else {
      return [optFns, optData, mergedLbls, asmNorm, dataNorm];
    }
  }
}

/**
 * Compile the full portable runtime plus the full ACR green-actor runtime (scheduler, dirty I/O, reactor, par,
 * handwritten switch/poll ASM, `rt_acr_gc_run` gate, and ACR `.data`) into a linkable x86-64 `_runtime` `XAO1`/`XAO7`.
 */
export function xaCompileRtAcrXaoAirX64Fmt(xao7P: unknown): unknown {
  const rtPr = xaAirRtFullModAndLblMap("x86-64");
  const rtMod = head(rtPr);
  const rtFnLblMap = tail(rtPr);
  const fpre = xaBeX64FpxPreconds(rtMod);
  const proofLabels = mapPut(rtFnLblMap, sym("xa-fpx-runtime-preconditions"), fpre);
  const acrRt = xaXaoAcrLowerRt();
  const optFns = nth(0n, acrRt);
  const optData = nth(1n, acrRt);
  const mergedLbls = nth(2n, acrRt);
  const asmNorm = nth(3n, acrRt);
  const acrData = cons([xaOpId("align8")], nth(4n, acrRt));
  const cmod0 = xaCmodUpd(xaCmodNew(), _objpfx, "_rt_");
  const rtDm = xaBeX64BuildDataMapLoop(xaAirModData(rtMod), new Map());
  const rtRes = xaAirXaoX64CompilePar(xaAirModFuncs(rtMod), xaAirModData(rtMod), proofLabels, rtDm, cmod0, null);
  const rtPl = (al_truthy(xaAirErrP(rtRes)) ? (() => { throw new Error(tail(rtRes)); })() : tail(rtRes));
  const rtIrs = nth(0n, rtPl);
  const cmod1a = xaCmodUpd(nth(1n, rtPl), _code, null);
  const optDm = xaBeX64BuildDataMapLoop(optData, new Map());
  const optRes = xaAirXaoX64CompilePar(optFns, optData, mergedLbls, optDm, cmod1a, null);
  const optPl = (al_truthy(xaAirErrP(optRes)) ? (() => { throw new Error(tail(optRes)); })() : tail(optRes));
  const optIrs = nth(0n, optPl);
  const cmod1 = xaCmodUpd(nth(1n, optPl), _code, null);
  const needInit = (
    al_bool((!(xaCmodXcmquos(cmod1) === null))) ||
    (al_bool((!(xaCmodXcmsymord(cmod1) === null))) || al_bool((!(xaCmodXcmbigord(cmod1) === null))))
  );
  const ipr = (
    al_truthy(needInit)
      ? xaAirXaoX64InitIrAs("xa_init__rt_", null, cmod1, "", new Map())
      : cons(cmod1, null)
  );
  const cmod2 = head(ipr);
  const initIr = tail(ipr);
  const trampCode = xaAppendFast(xaXaoAcrGcGate(xaAirM4bTrampolineIr(), null, null), xaAirM4bJitCompatIr());
  const rtCode0 = xaAirXaoX64FlattenIrs(optIrs, cmod2, xaAirXaoX64FlattenIrs(rtIrs, cmod2, xaRevPrepend(asmNorm, xaRevPrepend(trampCode, null))));
  const rtCode = reverse((al_truthy(needInit) ? xaRevPrepend(initIr, rtCode0) : rtCode0));
  const bcloRefs = mapKeys(xaAirRtBcloTable());
  const g2 = xaEmitDataBigslots(reverse(xaCmodXcmbigord(cmod2)), cmod2, null);
  const g3 = xaEmitDataQuoslots(reverse(xaCmodXcmquos(cmod2)), cmod2, g2);
  const g4 = xaEmitDataSymslots(reverse(xaCmodXcmsymord(cmod2)), cmod2, g3);
  const ec1 = xaEmitDataSymstrs(reverse(xaCmodXcmsymord(cmod2)), cmod2, null);
  const ec2 = xaEmitDataBigstrs(reverse(xaCmodXcmbigord(cmod2)), cmod2, ec1);
  const ec3 = xaEmitDataStrs(reverse(xaCmodXcmstrord(cmod2)), cmod2, ec2);
  const extraC = xaAppendFast(reverse(xaRevPrepend(reverse(xaCmodXcmdata(cmod2)), ec3)), acrData);
  const rtData0 = xaAppendFast(xaAirM4bRtDataOpts(bcloRefs, null), extraC);
  const defLbls = xaAirM4bCollectDataLbls(
    rtCode,
    xaAirM4bCollectDataLbls(rtData0, xaLblPut("xa_bss_base", true, null))
  );
  const jitSyms = xaAirRtFilterDefinedSyms(xaAirRtJitSymsX64(rtFnLblMap, fpre), defLbls, null);
  const rtData = xaAppendFast(xaAirM4bRtDataOpts(bcloRefs, jitSyms), extraC);
  const tres = (al_truthy(xao7P) ? xaXaoEncTextBin(rtCode) : xaXaoEncText(rtCode));
  const gres = ((g4 === null) ? [0n, "", null, null] : (al_truthy(xao7P) ? xaXaoEncDataBin(reverse(g4)) : xaXaoEncData(reverse(g4))));
  const mres = [0n, "", null, null];
  const cres = (al_truthy(xao7P) ? xaXaoEncDataBin(rtData) : xaXaoEncData(rtData));
  if (al_truthy(xao7P)) {
    return xaXao7Format(
      "_runtime",
      (al_truthy(needInit) ? "xa_init__rt_" : null),
      true,
      tres,
      gres,
      mres,
      cres,
      null,
      xaCmodNew(),
      null,
      0n
    );
  } else {
    return xaXaoFormat(
      "_runtime",
      (al_truthy(needInit) ? "xa_init__rt_" : "NONE"),
      tres,
      gres,
      mres,
      cres,
      null,
      xaCmodNew(),
      0n
    );
  }
}

/** Compile the x86-64 ACR runtime into a `_runtime` `XAO1` text object. */
export function xaCompileRtAcrXaoAirX64(): unknown {
  return xaCompileRtAcrXaoAirX64Fmt(null);
}

/** Compile the x86-64 ACR runtime into a `_runtime` `XAO7` binary object. */
export function xaCompileRtAcrXao7AirX64(): unknown {
  return xaCompileRtAcrXaoAirX64Fmt(true);
}

/** Compile the embedded standard library into an x86-64 AIR `std_` `XAO1` object with stdlib hooks enabled. */
/** @caps (!jit !io !try) */
export function xaCompileStdlibXaoAirX64(): unknown {
  return xaCompileXaoAirX64Core(xaStdEmbeddedForms(), "std_", null, true, null);
}

/** Compile the embedded standard library into an x86-64 AIR `std_` `XAO7` object with stdlib hooks enabled. */
/** @caps (!jit !io !try) */
export function xaCompileStdlibXao7AirX64(): unknown {
  return xaCompileXao7AirX64Core(xaStdEmbeddedForms(), "std_", null, true, null);
}

/** Public entrypoint compiling user forms and validated `(externs-alist [interface-items])` into x86-64 AIR `XAO1`. */
/** @caps (!jit !io !try) */
export function xaCompileXaoAirX64(forms: unknown, objid: unknown, extforms: unknown): unknown {
  const u = xaXaoUnpackExtforms(extforms);
  return xaCompileXaoAirX64Core(forms, objid, head(u), null, tail(u));
}

/** Public entrypoint compiling user forms and validated `(externs-alist [interface-items])` into x86-64 AIR `XAO7`. */
/** @caps (!jit !io !try) */
export function xaCompileXao7AirX64(forms: unknown, objid: unknown, extforms: unknown): unknown {
  const u = xaXaoUnpackExtforms(extforms);
  return xaCompileXao7AirX64Core(forms, objid, head(u), null, tail(u));
}

/**
 * Extract the bare type-parameter symbol of a generic header entry: the entry itself for a plain parameter or an
 * `!e` effect variable, and `a` for a constrained pair `(a Ord ...)` whose tail names the traits it implements.
 */
export function xaTrmHdrTp(p: unknown): unknown {
  if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)))) {
    return head(p);
  } else {
    return p;
  }
}

/** Drop the trait constraints from a generic header tail, keeping the bare type and effect parameters in order. */
export function xaTrmHdrBareTail(ps: unknown, acc: unknown): unknown {
  if (((pairp(ps) === null) || al_truthy(xaTrmpKwP(head(ps))))) {
    return reverse(acc);
  } else {
    return xaTrmHdrBareTail(tail(ps), cons(xaTrmHdrTp(head(ps)), acc));
  }
}

/**
 * Rebuild a `def` header without its trait constraints, so a walker that only needs `(name a b !e)` reads the
 * same shape whether or not the source constrained the parameters.
 */
export function xaTrmHdrBare(hdr: unknown): unknown {
  if ((pairp(hdr) && symbolp(head(hdr)) && al_truthy(xaProperListP(hdr)))) {
    return cons(head(hdr), xaTrmHdrBareTail(tail(hdr), null));
  } else {
    return hdr;
  }
}

/** Test whether a top-level form head names a function definition that can appear as an impl method. */
export function xaTrmDefHeadP(hn: unknown): unknown {
  return (
    al_equal(hn, "def") ||
    (al_equal(hn, "defun") || (al_equal(hn, "def-") || al_equal(hn, "defun-local")))
  );
}

/** Test whether a top-level form is a `(trait ...)` declaration. */
export function xaTrmTraitFormP(f: unknown): unknown {
  return (pairp(f) && (symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "trait")));
}

/** Test whether a top-level form is an `(impl ...)` block. */
export function xaTrmImplFormP(f: unknown): unknown {
  return (pairp(f) && (symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "impl")));
}

/**
 * Test whether an `(impl ...)` block is the Wave-T11 parameterized spelling `(impl ((a Ord)) (Ord (list a)) ...)`,
 * whose first form is a constraint list rather than the `(Trait Type)` header: a constraint list's first entry is
 * itself a pair `(a Ord)`, while an unparameterized header `(Ord i64)` starts with the bare trait symbol.
 */
export function xaTrmImplConstrainedP(f: unknown): unknown {
  return (pairp(f) ? xaTrmpPimplFormP(f) : null);
}

/**
 * The `(Trait Type)` header form of an `(impl ...)` block, skipping a Wave-T11 leading constraint list, or nil
 * when the block carries none.
 */
export function xaTrmImplHdrForm(f: unknown): unknown {
  if (al_truthy(xaTrmImplConstrainedP(f))) {
    if (pairp(tail(tail(f)))) {
      return nth(2n, f);
    } else {
      return null;
    }
  } else if (pairp(tail(f))) {
    return nth(1n, f);
  } else {
    return null;
  }
}

/**
 * The method forms of an `(impl ...)` block, skipping its header and any Wave-T11 leading constraint list, so a
 * parameterized impl lowers exactly the same methods an unparameterized one does.
 */
export function xaTrmImplMethodForms(f: unknown): unknown {
  if (al_truthy(xaTrmImplConstrainedP(f))) {
    if (pairp(tail(tail(f)))) {
      return tail(tail(tail(f)));
    } else {
      return null;
    }
  } else if (pairp(tail(f))) {
    return tail(tail(f));
  } else {
    return null;
  }
}

/** Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification. */
export function xaTrmSuperKwP(x: unknown): unknown {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), ":super")));
}

/**
 * Trait body entries with every `:super <spec>` pair removed, so method collection never reads a supertrait
 * specification as a method signature.
 */
export function xaTrmTraitMembers(ms: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return reverse(acc);
  } else if (al_truthy(xaTrmSuperKwP(head(ms)))) {
    return xaTrmTraitMembers((pairp(tail(ms)) ? tail(tail(ms)) : null), acc);
  } else {
    return xaTrmTraitMembers(tail(ms), cons(head(ms), acc));
  }
}

/**
 * Supertrait names declared by the `:super <spec>` entries of a trait body (`(Eq a)` contributes `eq`), which a
 * sibling unit using the trait needs the interface of just as much as the trait's own name.
 */
export function xaTrmTraitSuperNames(ms: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return acc;
  } else if (al_truthy(xaTrmSuperKwP(head(ms)))) {
    const sp = (pairp(tail(ms)) ? nth(1n, ms) : null);
    return xaTrmTraitSuperNames((pairp(tail(ms)) ? tail(tail(ms)) : null), xaTrmpSuperSpecNames(sp, acc));
  } else {
    return xaTrmTraitSuperNames(tail(ms), acc);
  }
}

/**
 * The method name one trait body entry introduces: a bare signature `(cmp ((x a)) -> i64)` or generic
 * `((cmp b) ...)` names it directly, and a Wave-T11 default method `(def lt ((x a)) -> bool ...)` names it
 * through its definition header, never through the `def` keyword itself. A trait body may not use the private
 * `def-` or `defun-local` heads (`xa-tr-trait-def-head-p`), so such an entry is not read as a default method
 * here either: the trait validator rejects the whole declaration.
 */
export function xaTrmTraitMemberName(m: unknown): unknown {
  if ((pairp(m) === null)) {
    return null;
  } else if ((symbolp(head(m)) === null)) {
    if ((pairp(head(m)) && symbolp(head(head(m))) && (!(head(head(m)) === null)))) {
      return head(head(m));
    } else {
      return null;
    }
  } else if ((head(m) === null)) {
    return null;
  } else if (al_truthy(xaTrmpAssocEntryP(m))) {
    if ((pairp(tail(m)) && symbolp(nth(1n, m)))) {
      return nth(1n, m);
    } else {
      return null;
    }
  } else if ((al_truthy(xaTrTraitDefHeadP(stringDowncase(al_str(head(m))))) && pairp(tail(m)))) {
    const h = nth(1n, m);
    if ((symbolp(h) && (!(h === null)))) {
      return h;
    } else if ((pairp(h) && symbolp(head(h)) && (!(head(h) === null)))) {
      return head(h);
    } else {
      return null;
    }
  } else {
    return head(m);
  }
}

/**
 * Build the lowered global name `__xat_impl_<trait>_<type>_<method>` of one impl method: exactly the name Pass A
 * gives the helper (`xa-tr-impl-name`, z-encoded components), so the interface stub a sibling unit links against
 * is the very symbol the unit defines and the `__xa_impl_meta` record names.
 */
export function xaTrmImplFnName(trait: unknown, type: unknown, method: unknown): unknown {
  return xaTrImplName(trait, type, method);
}

/**
 * Test whether a name is a lowered impl method, the form tree shaking has to keep reachable from constrained
 * generics and trait calls even when only a dispatch site names it.
 */
export function xaTrmImplFnP(nm: unknown): unknown {
  return (stringp(nm) && (al_bool((al_len(nm) >= 11n)) && al_equal(al_sub(nm, 0n, 11n), "__xat_impl_")));
}

/**
 * Lowercased `(trait . type)` names of an `(impl (Ord i64) ...)` header, or nil when the header is malformed;
 * a parameterized impl type `(list a)` contributes its head name, exactly as the lowering contract spells it,
 * and a Wave-T11 leading constraint list `((a Ord))` is skipped before the header is read.
 */
export function xaTrmImplHead(f: unknown): unknown {
  const h = xaTrmImplHdrForm(f);
  if ((pairp(h) && pairp(tail(h)))) {
    const tr = head(h);
    const ty0 = nth(1n, h);
    const ty = (pairp(ty0) ? head(ty0) : ty0);
    if ((symbolp(tr) && (!(tr === null)) && symbolp(ty) && (!(ty === null)))) {
      return cons(stringDowncase(al_str(tr)), stringDowncase(al_str(ty)));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Rewrite one impl method into a top-level definition of its lowered name, keeping the original definition head
 * (so a `def-` method stays module-private), the generic header tail, parameter list, return type, effects and
 * body; a malformed method yields nil so the unit's own compile diagnoses it.
 */
export function xaTrmLowerMethod(m: unknown, trait: unknown, type: unknown): unknown {
  if ((pairp(m) &&
    symbolp(head(m)) &&
    al_truthy(xaProperListP(m)) &&
    pairp(tail(m)) &&
    pairp(tail(tail(m))) &&
    al_truthy(xaTrmDefHeadP(stringDowncase(al_str(head(m))))))) {
    const hdr = nth(1n, m);
    const nm = xaDefHdrName(hdr);
    if ((nm === null)) {
      return null;
    } else {
      const lname = stringToSymbol(xaTrmImplFnName(trait, type, stringDowncase(al_str(nm))));
      const nhdr = (pairp(hdr) ? cons(lname, tail(hdr)) : lname);
      return cons(head(m), cons(nhdr, tail(tail(m))));
    }
  } else {
    return null;
  }
}

/** Lower every method of one `(impl ...)` block. */
export function xaTrmLowerImplMethods(ms: unknown, trait: unknown, type: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return reverse(acc);
  } else {
    const lw = xaTrmLowerMethod(head(ms), trait, type);
    return xaTrmLowerImplMethods(tail(ms), trait, type, ((lw === null) ? acc : cons(lw, acc)));
  }
}

/** Lower every `(impl ...)` block of a top-level form list to its `def` methods, in source order. */
export function xaTrmLowerImpls(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    return xaTrmLowerImpls(tail(forms), ((xaTrmImplFormP(f) === null) ? acc : (al_truthy(xaTrmpIfaceMpImplP(f)) ? xaRevPrepend(xaTrmpIfaceLowerImpl(f), acc) : (() => {
      const hd = xaTrmImplHead(f);
      if ((hd === null)) {
        return acc;
      } else {
        return xaRevPrepend(xaTrmLowerImplMethods(xaTrmImplMethodForms(f), head(hd), tail(hd), null), acc);
      }
    })())));
  }
}

/**
 * Collect the method names a `(trait ...)` declaration introduces, so they become interface triggers. Wave-T11
 * `:super <spec>` entries contribute no method, and a default `(def lt ...)` method contributes `lt`.
 */
export function xaTrmTraitMethodNames(ms: unknown, acc: unknown): unknown {
  const mems = xaTrmTraitMembers(ms, null);
  return xaTrmTraitMethodNamesLoop(mems, acc);
}

/** Fold the method names of already `:super`-filtered trait body entries onto `acc`. */
export function xaTrmTraitMethodNamesLoop(ms: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return acc;
  } else {
    const nm = xaTrmTraitMemberName(head(ms));
    return xaTrmTraitMethodNamesLoop(tail(ms), ((nm === null) ? acc : cons(stringDowncase(al_str(nm)), acc)));
  }
}

/**
 * Collect XIF1 trigger names from every `(trait ...)` and `(impl ...)` form of a unit: the trait name, each
 * Wave-T11 `:super` supertrait name, each trait method name (default methods included) and each impl's trait
 * and type name, so a sibling unit that mentions any of them pulls this module's interface and its lowered
 * impl signatures.
 */
export function xaTrmFormTriggers(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return acc;
  } else {
    const f = head(forms);
    if (al_truthy(xaTrmTraitFormP(f))) {
      const hdr = (pairp(tail(f)) ? nth(1n, f) : null);
      const tn = ((symbolp(hdr) && (!(hdr === null))) ? hdr : ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null))) ? head(hdr) : null));
      const acc1 = ((tn === null) ? acc : cons(stringDowncase(al_str(tn)), acc));
      const acc2 = xaTrmTraitSuperNames(tail(tail(f)), acc1);
      return xaTrmFormTriggers(tail(forms), xaTrmTraitMethodNames(tail(tail(f)), acc2));
    } else if (al_truthy(xaTrmImplFormP(f))) {
      const hd = xaTrmImplHead(f);
      return xaTrmFormTriggers(tail(forms), xaTrmpIfaceImplTrigs(f, ((hd === null) ? acc : cons(head(hd), cons(tail(hd), acc)))));
    } else {
      return xaTrmFormTriggers(tail(forms), acc);
    }
  }
}

/**
 * Keep only the lowered impl methods of a name list, the tree-shaking roots a trait call or constrained generic
 * can reach through a dispatch site no reachability scan can name.
 */
export function xaTrmImplRoots(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xaTrmImplRoots(tail(names), (al_truthy(xaTrmImplFnP(head(names))) ? cons(head(names), acc) : acc));
  }
}

/**
 * Extend a module's explicit `(export ...)` roots with its lowered impl methods, so `--shake` with an export list
 * never drops an impl a constrained generic or trait call still selects. A module without an explicit export list
 * is left alone: its roots are computed from the public (or user) functions, which already cover the impls.
 */
export function xaTrmKeepImpls(mod: unknown): unknown {
  const exps = xaCmodXcmexports(mod);
  if ((exps === null)) {
    return mod;
  } else {
    const impls = xaTrmImplRoots(xaCmodXcmfunord(mod), null);
    if ((impls === null)) {
      return mod;
    } else {
      return xaCmodWithV(mod, mapPut(tail(tail(tail(mod))), 16n, xaAppendFast(exps, impls)));
    }
  }
}

/** Public shake roots of a module plus every lowered impl method it defines, private (`def-`) impls included. */
export function xaTrmPubImplRoots(mod: unknown): unknown {
  return xaAppendFast(
    xaShakeCollectPub(xaCmodXcmfunord(mod), xaCmodXcmlocals(mod), null),
    xaTrmImplRoots(xaCmodXcmfunord(mod), null)
  );
}

/** Check whether a form's head symbol (case-insensitively) matches one of the names in `names`. */
export function xaXifHeadInP(f: unknown, names: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)))) {
    const hn = stringDowncase(al_str(head(f)));
    return xaXifNameInP(hn, names);
  } else {
    return null;
  }
}

/** Linear membership test for a lowercased string in a list of head names. */
export function xaXifNameInP(hn: unknown, names: unknown): unknown {
  if ((names === null)) {
    return null;
  } else if (al_equal(hn, head(names))) {
    return true;
  } else {
    return xaXifNameInP(hn, tail(names));
  }
}

/** Filter a list of top-level forms down to those whose head symbol appears in `names`. */
export function xaXifPick(forms: unknown, names: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    return xaXifPick(tail(forms), names, (al_truthy(xaXifHeadInP(head(forms), names)) ? cons(head(forms), acc) : acc));
  }
}

/** Strip refinement predicates from typed parameter specs, keeping only `(param type)` or bare param names for XIF stubs. */
export function xaXifStripParams(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaXifStripParams(tail(ps), cons(((pairp(p) && pairp(tail(p))) ? [head(p), nth(1n, p)] : p), acc));
  }
}

/**
 * Test whether a parameter-list entry is the `&rest` marker, which names no parameter of its own: the spec after
 * it (bare `xs` or typed `(xs (list T))`) is the one bound parameter the tail contributes.
 */
export function xaXifRestMarkerP(p: unknown): unknown {
  return (symbolp(p) && (al_bool((!(p === null))) && al_equal(stringDowncase(al_str(p)), "&rest")));
}

/**
 * Count the parameters an XIF1 `S` line declares, skipping `&rest` markers so a typed `&rest (xs (list T))` tail
 * is counted once, as the definition itself binds it.
 */
export function xaXifParamCount(ps: unknown, n: unknown): unknown {
  if ((pairp(ps) === null)) {
    return n;
  } else if (al_truthy(xaXifRestMarkerP(head(ps)))) {
    return xaXifParamCount(tail(ps), n);
  } else {
    return xaXifParamCount(tail(ps), (n + 1n));
  }
}

/** Test syntactically whether any parameter in `ps` carries a type annotation `(param type ...)`. */
export function xaXifParamsTypedP(ps: unknown): unknown {
  if ((pairp(ps) === null)) {
    return null;
  } else if (pairp(head(ps))) {
    return true;
  } else {
    return xaXifParamsTypedP(tail(ps));
  }
}

/**
 * True for the head of a Wave-T9B/T21 length-indexed packed vector type (`(f64-vec N)` .. `(u8-vec N)`), including
 * its `!`-unique and `&`-borrowed spellings. The plain `(vec T N)` form is headed by `vec`.
 */
export function xaXifLenvecHeadP(hs: unknown): unknown {
  return (
    al_equal(hs, "f64-vec") ||
    (
      al_equal(hs, "i64-vec") ||
      (
        al_equal(hs, "f32-vec") ||
        (
          al_equal(hs, "i32-vec") ||
          (
            al_equal(hs, "u8-vec") ||
            (
              al_equal(hs, "!f64-vec") ||
              (
                al_equal(hs, "!i64-vec") ||
                (
                  al_equal(hs, "!f32-vec") ||
                  (
                    al_equal(hs, "!i32-vec") ||
                    (
                      al_equal(hs, "!u8-vec") ||
                      (
                        al_equal(hs, "&f64-vec") ||
                        (
                          al_equal(hs, "&i64-vec") ||
                          (al_equal(hs, "&f32-vec") || (al_equal(hs, "&i32-vec") || al_equal(hs, "&u8-vec")))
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
 * True for a fixed literal or compound linear length index inside a type application, never a refinement predicate,
 * so `-> (f64-vec 16)` and `-> (f64-vec (+ N 1))` survive an XIF1 round trip with their length intact.
 */
export function xaXifLenIndexP(x: unknown): unknown {
  return (
    (numberp(x) && (f64p(x) === null) && (x >= 0n))
      ? true
      : (
        pairp(x)
          ? (
            al_truthy(xaProperListP(x))
              ? (
                symbolp(head(x))
                  ? (
                    (!(head(x) === null))
                      ? (() => {
                        const op = al_str(head(x));
                        return (
                          (al_equal(op, "+") || (al_equal(op, "-") || al_equal(op, "*"))) &&
                          (pairp(tail(x)) && pairp(tail(tail(x))))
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
  );
}

/** True when a 2-element return annotation is a packed length-indexed vector `(f64-vec len)` rather than a refinement. */
export function xaXifLenvecRetP(rawret: unknown): unknown {
  return (
    pairp(rawret)
      ? (
        al_truthy(xaProperListP(rawret))
          ? (
            pairp(tail(rawret))
              ? (
                (tail(tail(rawret)) === null)
                  ? (
                    symbolp(head(rawret))
                      ? (
                        (!(head(rawret) === null))
                          ? (
                            al_truthy(xaXifLenvecHeadP(stringDowncase(al_str(head(rawret)))))
                              ? ((!(pairp(nth(1n, rawret)))) ? true : xaXifLenIndexP(nth(1n, rawret)))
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
 * Syntactically strip a `(Type (pred ...))` return refinement without validating unknown sibling type names.
 * `(or ...)` joins the compound type heads that are never a refinement, so a union return type survives the
 * round trip; `(pid M)` needs no entry because its module argument is a bare symbol, and adding one would stop
 * a genuine `(pid (not (null result)))` refinement from being stripped. A nested union argument
 * (`(list (or i64 str))`, `(pid (or i64 str))`) is a type too: `or` heads both a union and a refinement
 * predicate, and only the predicate mentions `result`. A length-indexed `(f64-vec 16)` or `(f64-vec (+ N 1))` is a
 * type as well: its argument is a length index, so it is never read as a refinement, while a genuine refinement on
 * such a return (`((f64-vec (+ N 1)) (pred result))`) still strips to `(f64-vec (+ N 1))`.
 */
export function xaXifStripRetRef(rawret: unknown, fntpset: unknown): unknown {
  if ((pairp(rawret) &&
    al_truthy(xaProperListP(rawret)) &&
    pairp(tail(rawret)) &&
    (tail(tail(rawret)) === null) &&
    pairp(nth(1n, rawret)) &&
    (xaXifLenvecRetP(rawret) === null))) {
    const t0 = head(rawret);
    const p0 = nth(1n, rawret);
    const resIsTp = (al_bool((!(fntpset === null))) && al_bool((!(xaSbHasP("result", fntpset) === null))));
    const mentRes = ((resIsTp === null) ? xaRetMentionsResultP(p0) : null);
    if ((symbolp(t0) &&
      (al_equal(stringDowncase(al_str(t0)), "values") ||
        al_equal(stringDowncase(al_str(t0)), "fn") ||
        al_equal(stringDowncase(al_str(t0)), "struct") ||
        al_equal(stringDowncase(al_str(t0)), "?") ||
        al_equal(stringDowncase(al_str(t0)), "or") ||
        al_equal(stringDowncase(al_str(t0)), "tuple") ||
        al_equal(stringDowncase(al_str(t0)), "future") ||
        al_equal(stringDowncase(al_str(t0)), "record") ||
        al_equal(stringDowncase(al_str(t0)), "!record")))) {
      return rawret;
    } else if (al_truthy(xaXifUnionTypeArgP(p0, mentRes))) {
      return rawret;
    } else if ((al_truthy(mentRes) || al_truthy(xaRetPredHeadP(p0)))) {
      return t0;
    } else {
      return rawret;
    }
  } else {
    return rawret;
  }
}

/**
 * True when the second item of a 2-element return spec is a closed union type argument rather than a
 * refinement predicate, so `-> (list (or i64 str))` keeps its element type through an XIF1 stub.
 */
export function xaXifUnionTypeArgP(p0: unknown, mentRes: unknown): unknown {
  return (
    al_bool((mentRes === null)) &&
    (pairp(p0) && (symbolp(head(p0)) && al_equal(stringDowncase(al_str(head(p0))), "or")))
  );
}

/**
 * Build an AVL set of lowercase type-parameter names from a generic function header tail, skipping `!e` effect
 * vars and reading the bare parameter out of a Wave-T9C constrained pair `(a Ord ...)`.
 */
export function xaXifHdrTpset(ps: unknown, acc: unknown): unknown {
  if (((pairp(ps) === null) || al_truthy(xaTrmpKwP(head(ps))))) {
    return acc;
  } else {
    const p = xaTrmHdrTp(head(ps));
    if ((symbolp(p) && (xaSymBangP(p) === null))) {
      return xaXifHdrTpset(tail(ps), xaAvlPut(stringDowncase(al_str(p)), true, acc));
    } else {
      return xaXifHdrTpset(tail(ps), acc);
    }
  }
}

/**
 * Test whether a generic function header tail declares any `!e` effect variable (a constrained `(a Ord)` pair
 * never is one: effect parameters carry no trait constraints).
 */
export function xaXifHdrHasEffvarP(ps: unknown): unknown {
  if ((pairp(ps) === null)) {
    return null;
  } else if (al_truthy(xaSymBangP(xaTrmHdrTp(head(ps))))) {
    return true;
  } else {
    return xaXifHdrHasEffvarP(tail(ps));
  }
}

/** Test whether a raw type worklist contains any effect-annotated `(fn (arg...) ret !caps)` form. */
export function xaXifRawHasFnEffP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((pairp(x) &&
      symbolp(head(x)) &&
      al_equal(stringDowncase(al_str(head(x))), "fn") &&
      pairp(tail(x)) &&
      pairp(tail(tail(x))) &&
      pairp(tail(tail(tail(x)))) &&
      al_truthy((() => {
        const ef = nth(3n, x);
        return al_or(xaSymBangP(ef), () => (pairp(ef) ? xaSymBangP(head(ef)) : null));
      })()))) {
      return true;
    } else if (pairp(x)) {
      return xaXifRawHasFnEffP(cons(head(x), cons(tail(x), rem)));
    } else {
      return xaXifRawHasFnEffP(rem);
    }
  }
}

/** Map backslash, LF, and CR to single-line XIF1 escapes so S-expression payloads never break line framing. */
export function xaXifEscLineRep(c: unknown): unknown {
  if (al_equal(c, 92n)) {
    return "\\\\";
  } else if (al_equal(c, 10n)) {
    return "\\n";
  } else if (al_equal(c, 13n)) {
    return "\\r";
  } else {
    return null;
  }
}

/** Iteratively escape backslash, LF, and CR bytes in a formatted XIF1 line payload. */
export function xaXifEscLineLoop(s: unknown, i: unknown, n: unknown, start: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaJoinRev(cons(al_sub(s, start, n), acc));
  } else {
    const r = xaXifEscLineRep(al_at(s, i));
    if ((r === null)) {
      return xaXifEscLineLoop(s, (i + 1n), n, start, acc);
    } else {
      return xaXifEscLineLoop(s, (i + 1n), n, (i + 1n), cons(r, cons(al_sub(s, start, i), acc)));
    }
  }
}

/** Escape backslash, LF, and CR in an XIF1 `M` or `S` S-expression payload to preserve single-line framing. */
export function xaXifEscLine(s: unknown): unknown {
  return xaXifEscLineLoop(s, 0n, al_len(s), 0n, null);
}

/** Return the last element of a non-empty list, or `nil` if empty. */
export function xaXifLastForm(xs: unknown): unknown {
  if ((pairp(xs) === null)) {
    return null;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xaXifLastForm(tail(xs));
  }
}

/** Build a list of `n` `'any` type symbols for synthesizing an untyped `(values any ...)` XIF1 return stub. */
export function xaXifMkAnys(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaXifMkAnys((n - 1n), cons(sym("any"), acc));
  }
}

/** Explicit-stack tail-recursive walker inferring a static multi-value return count (> 1) from tail expressions, or 1. */
export function xaXifBodyMvCountStk(stk: unknown): unknown {
  if ((stk === null)) {
    return 1n;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((pairp(e) && symbolp(head(e)))) {
      const hn = stringDowncase(al_str(head(e)));
      const args = tail(e);
      if (al_equal(hn, "values")) {
        const n = xaListLen(args);
        if ((n > 1n)) {
          return n;
        } else {
          return xaXifBodyMvCountStk(rem);
        }
      } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena"))) {
        const laste = xaXifLastForm(args);
        return xaXifBodyMvCountStk(((laste === null) ? rem : cons(laste, rem)));
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
        const laste = (pairp(tail(args)) ? xaXifLastForm(tail(args)) : null);
        return xaXifBodyMvCountStk(((laste === null) ? rem : cons(laste, rem)));
      } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
        const laste = ((pairp(tail(args)) && pairp(tail(tail(args)))) ? xaXifLastForm(tail(tail(args))) : null);
        return xaXifBodyMvCountStk(((laste === null) ? rem : cons(laste, rem)));
      } else if (al_equal(hn, "if")) {
        const s1 = (pairp(tail(tail(args))) ? cons(nth(2n, args), rem) : rem);
        const s2 = (pairp(tail(args)) ? cons(nth(1n, args), s1) : s1);
        return xaXifBodyMvCountStk(s2);
      } else {
        return xaXifBodyMvCountStk(rem);
      }
    } else {
      return xaXifBodyMvCountStk(rem);
    }
  }
}

/** Infer a static multi-value return count (> 1) from an untyped function body's tail expression, or 1 if scalar/unknown. */
export function xaXifBodyMvCount(body: unknown): unknown {
  const e = xaXifLastForm(body);
  if ((e === null)) {
    return 1n;
  } else {
    return xaXifBodyMvCountStk([e]);
  }
}

/** Canonicalizes one compound linear length AST via `xa-vlin-parse` and `xa-vlin-fmt-user` into grammar-valid user AST. */
export function xaXifCanonVlinSlot(expr: unknown): unknown {
  const slot = xaVlinParse(expr);
  const txt = xaVlinFmtUser(slot);
  const fs = xaStdParseLisp(txt);
  if (pairp(fs)) {
    return head(fs);
  } else {
    return expr;
  }
}

/** Canonicalizes compound linear lengths across a list of raw type expressions, keeping non-tail recursion mutual. */
export function xaXifCanonVlinList(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else {
    return xaXifCanonVlinList(tail(xs), cons(xaXifCanonVlinRaw1(head(xs)), acc));
  }
}

/** Canonicalizes compound linear lengths in structural record items, rejecting direct compound field lengths with C9. */
export function xaXifCanonVlinRec(items: unknown, acc: unknown): unknown {
  if ((pairp(items) === null)) {
    return reverse(acc);
  } else if ((symbolp(head(items)) &&
    (!(head(items) === null)) &&
    al_equal(stringDowncase(al_str(head(items))), "&open"))) {
    return xaAppendFast(reverse(acc), items);
  } else {
    const it = head(items);
    if (((pairp(it) ? (al_truthy(xaProperListP(it)) ? pairp(tail(it)) : null) : null) === null)) {
      return xaXifCanonVlinRec(tail(items), cons(it, acc));
    } else if (pairp(tail(tail(it)))) {
      const fty = nth(2n, it);
      const bad = xaXaoT21DirectVlinLen(fty);
      if ((!(bad === null))) {
        throw new Error(("Type error: record field length " + (xaStdFormatSexp(bad) + " must be a length variable or a literal")));
      } else {
        return xaXifCanonVlinRec(tail(items), cons([nth(0n, it), nth(1n, it), xaXifCanonVlinRaw1(fty)], acc));
      }
    } else {
      const fty = nth(1n, it);
      const bad = xaXaoT21DirectVlinLen(fty);
      if ((!(bad === null))) {
        throw new Error(("Type error: record field length " + (xaStdFormatSexp(bad) + " must be a length variable or a literal")));
      } else {
        return xaXifCanonVlinRec(tail(items), cons([nth(0n, it), xaXifCanonVlinRaw1(fty)], acc));
      }
    }
  }
}

/** Canonicalizes compound linear lengths inside associated-type RHS items of a `(dyn (Trait ...))` spec. */
export function xaXifCanonVlinDyn(items: unknown, acc: unknown): unknown {
  if ((pairp(items) === null)) {
    return reverse(acc);
  } else if ((pairp(head(items)) &&
    al_truthy(xaProperListP(head(items))) &&
    al_equal(xaListLen(head(items)), 3n) &&
    symbolp(head(head(items))) &&
    al_equal(al_str(head(head(items))), "="))) {
    return xaXifCanonVlinDyn(tail(items), cons([nth(0n, head(items)), nth(1n, head(items)), xaXifCanonVlinRaw1(nth(2n, head(items)))], acc));
  } else {
    return xaXifCanonVlinDyn(tail(items), cons(head(items), acc));
  }
}

/** Canonicalizes compound linear lengths inside a raw type expression into user-facing grammar-valid AST. */
export function xaXifCanonVlinRaw(ty: unknown): unknown {
  if (((
    pairp(ty)
      ? (al_truthy(xaProperListP(ty)) ? (symbolp(head(ty)) && al_bool((!(head(ty) === null)))) : null)
      : null
  ) === null)) {
    return ty;
  } else {
    const hs = stringDowncase(al_str(head(ty)));
    if (al_equal(hs, "quote")) {
      return ty;
    } else if ((al_truthy(xaXaoT21VecHeadP(hs)) && al_equal(xaListLen(ty), 3n))) {
      const et = xaXifCanonVlinRaw1(nth(1n, ty));
      const l0 = nth(2n, ty);
      return [head(ty), et, (pairp(l0) ? xaXifCanonVlinSlot(l0) : l0)];
    } else if ((al_truthy(xaXaoT21LenvecHeadP(hs)) && al_equal(xaListLen(ty), 2n))) {
      const l0 = nth(1n, ty);
      return [head(ty), (pairp(l0) ? xaXifCanonVlinSlot(l0) : l0)];
    } else if (al_truthy(xaXaoT21RecHeadP(hs))) {
      return cons(head(ty), xaXifCanonVlinRec(tail(ty), null));
    } else if ((al_equal(hs, "fn") && pairp(tail(ty)) && pairp(tail(tail(ty))))) {
      const ps = (al_truthy(xaProperListP(nth(1n, ty))) ? xaXifCanonVlinList(nth(1n, ty), null) : nth(1n, ty));
      const rt = xaXifCanonVlinRaw1(nth(2n, ty));
      return cons(head(ty), cons(ps, cons(rt, tail(tail(tail(ty))))));
    } else if ((al_equal(hs, "dyn") && pairp(tail(ty)) && pairp(nth(1n, ty)))) {
      return [head(ty), cons(head(nth(1n, ty)), xaXifCanonVlinDyn(tail(nth(1n, ty)), null))];
    } else {
      return cons(head(ty), xaXifCanonVlinList(tail(ty), null));
    }
  }
}

/** Mutual-recursion indirection for `xa-xif-canon-vlin-raw` to preserve Stage-0 zero direct non-tail recursion. */
export function xaXifCanonVlinRaw1(ty: unknown): unknown {
  return xaXifCanonVlinRaw(ty);
}

/** Canonicalizes compound linear lengths in the type annotations of a stub parameter list. */
export function xaXifCanonVlinParams(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))) && (!(stringp(nth(1n, head(ps))))))) {
    return xaXifCanonVlinParams(tail(ps), cons(cons(head(head(ps)), cons(xaXifCanonVlinRaw(nth(1n, head(ps))), tail(tail(head(ps))))), acc));
  } else {
    return xaXifCanonVlinParams(tail(ps), cons(head(ps), acc));
  }
}

/** Canonicalizes raw variant field types `(vname ft1 ...)` of a `__xa_data_meta` `rawvars` list. */
export function xaXifCanonVlinRawvars(rvs: unknown, acc: unknown): unknown {
  if ((pairp(rvs) === null)) {
    return reverse(acc);
  } else {
    const v = head(rvs);
    return xaXifCanonVlinRawvars(tail(rvs), cons(((pairp(v) && pairp(tail(v))) ? cons(head(v), xaXifCanonVlinList(tail(v), null)) : v), acc));
  }
}

/** Canonicalizes compound linear lengths in published `__xa_type_meta`, `__xa_struct_meta`, `__xa_data_meta` and `__xa_newtype_meta` records. */
export function xaXifCanonVlinMetas(ms: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return reverse(acc);
  } else {
    const m = head(ms);
    const mh = ((pairp(m) && symbolp(head(m))) ? stringDowncase(al_str(head(m))) : "");
    const ml = (pairp(m) ? xaListLen(m) : 0n);
    const nm = ((al_equal(mh, "__xa_type_meta") && (ml >= 5n)) ? (() => {
      const b1 = xaXifCanonVlinRaw(nth(4n, m));
      if (al_equal(ml, 6n)) {
        const mk = nth(5n, m);
        const mk1 = (
          (pairp(mk) &&
            symbolp(head(mk)) &&
            al_equal(stringDowncase(al_str(head(mk))), "ctr") &&
            pairp(tail(mk)))
            ? [head(mk), xaXifCanonVlinRaw(nth(1n, mk))]
            : mk
        );
        return [nth(0n, m), nth(1n, m), nth(2n, m), nth(3n, m), b1, mk1];
      } else {
        return [nth(0n, m), nth(1n, m), nth(2n, m), nth(3n, m), b1];
      }
    })() : ((al_equal(mh, "__xa_struct_meta") && al_equal(ml, 7n)) ? [
      nth(0n, m),
      nth(1n, m),
      nth(2n, m),
      nth(3n, m),
      nth(4n, m),
      xaXifCanonVlinList(nth(5n, m), null),
      nth(6n, m)
    ] : ((al_equal(mh, "__xa_data_meta") && al_equal(ml, 7n)) ? [
      nth(0n, m),
      nth(1n, m),
      nth(2n, m),
      nth(3n, m),
      nth(4n, m),
      nth(5n, m),
      xaXifCanonVlinRawvars(nth(6n, m), null)
    ] : ((al_equal(mh, "__xa_newtype_meta") && al_equal(ml, 7n)) ? [
      nth(0n, m),
      nth(1n, m),
      nth(2n, m),
      nth(3n, m),
      xaXifCanonVlinRaw(nth(4n, m)),
      nth(5n, m),
      nth(6n, m)
    ] : m))));
    return xaXifCanonVlinMetas(tail(ms), cons(nm, acc));
  }
}

/** Checks whether any published metadata record in `ms` carries a Pillar C compound length or `#L:` descriptor. */
export function xaXifMetasNeedT21P(ms: unknown): unknown {
  if ((pairp(ms) === null)) {
    return null;
  } else if (al_truthy(xaXaoT21MetaNeedsP(head(ms)))) {
    return true;
  } else {
    return xaXifMetasNeedT21P(tail(ms));
  }
}

/**
 * Format a typed, generic, unique-annotated, effect-polymorphic, untyped-MV, variadic, or generated function definition as `(cons S-line stub-ast)`
 * without validating types against incomplete single-file `stypes`, canonicalizing compound linear lengths into user-facing text.
 */
export function xaXifSigLinePair(f0: unknown, stypes: unknown, isgen: unknown): unknown {
  const f = xaNteUserSpell(f0);
  const hdr = nth(1n, f);
  const isgenfn = pairp(hdr);
  const hdn = xaDefHdrName(hdr);
  const sthdr = xaTrmHdrBare(hdr);
  const fname = (symbolp(hdn) ? stringDowncase(al_str(hdn)) : stringDowncase(al_str(hdr)));
  const fntpset = (al_truthy(isgenfn) ? xaXifHdrTpset(tail(hdr), null) : null);
  const params = nth(2n, f);
  const sig = xaSplitDefunSig(tail(tail(tail(f))));
  const hasret = head(sig);
  const rawret = (
    al_truthy(hasret)
      ? xaXifCanonVlinRaw(xaRecSortRaw(xaXifStripRetRef(nth(1n, sig), fntpset)))
      : null
  );
  const hascap = nth(2n, sig);
  const rawcap = nth(3n, sig);
  const mvCnt = (al_truthy(hasret) ? 1n : xaXifBodyMvCount(nth(4n, sig)));
  if ((al_truthy(isgen) ||
    al_truthy(isgenfn) ||
    al_truthy(hasret) ||
    al_truthy(xaXifParamsTypedP(params)) ||
    (xaRestMarkerIdx(params, 0n) >= 0n))) {
    const sp = xaXifCanonVlinParams(xaRecSortRawParams(xaXifStripParams(params, null), null), null);
    const pts = xaXifParamRawTypes(sp, null);
    const rawtypes = (al_truthy(hasret) ? cons(rawret, pts) : pts);
    const keepCap = (
      al_truthy(hascap)
        ? al_or(
          (al_truthy(isgenfn) ? xaXifHdrHasEffvarP(tail(hdr)) : null),
          () => al_or(xaXifRawHasFnEffP(rawtypes), () => xaTrmImplFnP(fname))
        )
        : null
    );
    const stub = ((al_truthy(hasret) && al_truthy(keepCap)) ? [sym("def"), sthdr, sp, sym("->"), rawret, rawcap, null] : (al_truthy(hasret) ? [sym("def"), sthdr, sp, sym("->"), rawret, xaXifNullBody(isgen, params, nth(4n, sig))] : (((mvCnt > 1n) && al_truthy(keepCap)) ? [sym("def"), sthdr, sp, sym("->"), cons(sym("values"), xaXifMkAnys(mvCnt, null)), rawcap, null] : ((mvCnt > 1n) ? [sym("def"), sthdr, sp, sym("->"), cons(sym("values"), xaXifMkAnys(mvCnt, null)), null] : (al_truthy(keepCap) ? [sym("def"), sthdr, sp, rawcap, null] : [sym("def"), sthdr, sp, null])))));
    return cons(
      xaCat5(
        "S ",
        xaXaoEsc(fname),
        " ",
        al_str(xaXifParamCount(params, 0n)),
        (" " + xaXifEscLine(xaStdFormatSexp(stub)) + "\n")
      ),
      stub
    );
  } else if ((mvCnt > 1n)) {
    const sp = xaXifStripParams(params, null);
    const stub = [sym("def"), sthdr, sp, sym("->"), cons(sym("values"), xaXifMkAnys(mvCnt, null)), null];
    return cons(
      xaCat5(
        "S ",
        xaXaoEsc(fname),
        " ",
        al_str(xaXifParamCount(params, 0n)),
        (" " + xaXifEscLine(xaStdFormatSexp(stub)) + "\n")
      ),
      stub
    );
  } else {
    return null;
  }
}

/**
 * Stub body of a generated definition: a nullary ADT constructor (no parameters, the single generated tag-only body
 * `(__xa_vec_lit k)`) keeps that body, the proof a sibling's checker needs before it types `(C)` at an expected
 * instance (`xa-xif-record-xnull`). A user definition never reaches here with `isgen`, so its stub body stays nil.
 */
export function xaXifNullBody(isgen: unknown, params: unknown, body: unknown): unknown {
  if ((al_truthy(isgen) &&
    (params === null) &&
    pairp(body) &&
    (tail(body) === null) &&
    al_truthy(xaXifNullLitP(head(body))))) {
    return head(body);
  } else {
    return null;
  }
}

/** True for a tag-only vector literal `(__xa_vec_lit k)` with an integer tag `k`. */
export function xaXifNullLitP(b: unknown): unknown {
  return (
    pairp(b) &&
    (
      symbolp(head(b)) &&
      (
        al_equal(al_str(head(b)), "__xa_vec_lit") &&
        (
          pairp(tail(b)) &&
          (al_bool((tail(tail(b)) === null)) && (numberp(nth(1n, b)) && al_bool((!(f64p(nth(1n, b)))))))
        )
      )
    )
  );
}

/** Format one function definition as an `S <name> <arity> <stub>` XIF1 line, or nil if untyped scalar. */
export function xaXifSigLine(f: unknown, stypes: unknown, isgen: unknown): unknown {
  const pr = xaXifSigLinePair(f, stypes, isgen);
  if ((pr === null)) {
    return null;
  } else {
    return head(pr);
  }
}

/** Emit deduplicated `S` signature lines while tracking whether any emitted stub uses a Pillar C compound length. */
export function xaXifSigLinesT21(defs: unknown, stypes: unknown, isgen: unknown, seen: unknown, acc: unknown, t21p: unknown): unknown {
  if ((defs === null)) {
    return [acc, seen, t21p];
  } else if ((xaXifDefShapeOkP(head(defs)) === null)) {
    return xaXifSigLinesT21(tail(defs), stypes, isgen, seen, acc, t21p);
  } else {
    const f = head(defs);
    const nm = stringDowncase(al_str(xaDefHdrName(nth(1n, f))));
    if (al_truthy(xaSbGet(nm, seen))) {
      return xaXifSigLinesT21(tail(defs), stypes, isgen, seen, acc, t21p);
    } else {
      const pr = xaXifSigLinePair(f, stypes, isgen);
      const seen1 = xaSbPut(nm, true, seen);
      if ((pr === null)) {
        return xaXifSigLinesT21(tail(defs), stypes, isgen, seen1, acc, t21p);
      } else {
        return xaXifSigLinesT21(tail(defs), stypes, isgen, seen1, cons(head(pr), acc), (al_truthy(t21p) ? t21p : xaXaoT21StubNeedsP(tail(pr))));
      }
    }
  }
}

/** Emit deduplicated `S` signature lines for a list of function definitions into an XIF1 accumulator. */
export function xaXifSigLines(defs: unknown, stypes: unknown, isgen: unknown, seen: unknown, acc: unknown): unknown {
  const r = xaXifSigLinesT21(defs, stypes, isgen, seen, acc, null);
  return cons(nth(0n, r), nth(1n, r));
}

/**
 * Tests that a `def`/`defun` form is a proper list with a header, a proper parameter list (`()` included), and a body
 * tail, the only shape `xa-xif-sig-line` can stub without walking a dotted list or a bare-symbol parameter list.
 */
export function xaXifDefShapeOkP(f: unknown): unknown {
  return (
    al_truthy(xaProperListP(f))
      ? (pairp(tail(f)) ? (pairp(tail(tail(f))) ? xaProperListP(nth(2n, f)) : null) : null)
      : null
  );
}

/** Collect all lowercase constructor names from an expanded `__xa_data_meta` variant descriptor list. */
export function xaXifVariantNames(vmeta: unknown, acc: unknown): unknown {
  if ((vmeta === null)) {
    return acc;
  } else {
    return xaXifVariantNames(tail(vmeta), cons(stringDowncase(al_str(head(head(vmeta)))), acc));
  }
}

/** Collect type and variant trigger names from `__xa_struct_meta`/`__xa_data_meta` forms for XIF1 `T` lines. */
export function xaXifMetaTriggers(metas: unknown, acc: unknown): unknown {
  if ((metas === null)) {
    return acc;
  } else {
    const m = head(metas);
    if ((al_equal(head(m), sym("__xa_mod_meta")) || al_equal(head(m), sym("__xa_data_base")))) {
      return xaXifMetaTriggers(tail(metas), acc);
    } else if (al_equal(head(m), sym("__xa_data_meta"))) {
      return xaXifMetaTriggers(tail(metas), xaXifVariantNames(nth(3n, m), cons(stringDowncase(al_str(nth(1n, m))), acc)));
    } else {
      return xaXifMetaTriggers(tail(metas), cons(stringDowncase(al_str(nth(1n, m))), acc));
    }
  }
}

/** Collect generated function names (constructors, accessors, predicates) as XIF1 `T` trigger names. */
export function xaXifDefTriggers(defs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    return xaXifDefTriggers(tail(defs), cons(stringDowncase(al_str(xaDefHdrName(nth(1n, head(defs))))), acc));
  }
}

/** Collect `mod:<name>` triggers for top-level `(module <name> ...)` blocks and preserved `__xa_mod_meta` records. */
export function xaXifModTriggers(forms: unknown, seen: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return cons(seen, acc);
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_truthy((() => {
        const hn = stringDowncase(al_str(head(f)));
        return (al_equal(hn, "module") || al_equal(hn, "__xa_mod_meta"));
      })()) &&
      pairp(tail(f)))) {
      const mp = stringDowncase(al_str(nth(1n, f)));
      if ((xaAvlGet(mp, seen) === null)) {
        return xaXifModTriggers(tail(forms), xaAvlPut(mp, true, seen), cons(("mod:" + mp), acc));
      } else {
        return xaXifModTriggers(tail(forms), seen, acc);
      }
    } else {
      return xaXifModTriggers(tail(forms), seen, acc);
    }
  }
}

/** Derive `mod:<prefix>` triggers from slash-qualified symbol names when definitions were pre-flattened. */
export function xaXifSlashModTriggers(names: unknown, seen: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const nm = head(names);
    const sl = stringFind(nm, "/", 0n);
    if (((sl > 0n) && (xaAvlGet(al_sub(nm, 0n, sl), seen) === null))) {
      const mp = al_sub(nm, 0n, sl);
      return xaXifSlashModTriggers(tail(names), xaAvlPut(mp, true, seen), cons(("mod:" + mp), acc));
    } else {
      return xaXifSlashModTriggers(tail(names), seen, acc);
    }
  }
}

/** Format expanded struct/data metadata forms as `M <meta>` XIF1 lines. */
export function xaXifMetaLines(metas: unknown, acc: unknown): unknown {
  if ((metas === null)) {
    return acc;
  } else {
    return xaXifMetaLines(tail(metas), cons(("M " + xaXifEscLine(xaStdFormatSexp(head(metas))) + "\n"), acc));
  }
}

/** Prepend space-separated escaped trigger names onto an accumulator for building the XIF1 `T` line. */
export function xaXifJoinNames(ns: XaCompStrList, acc: XaCompStrList): XaCompStrList {
  if ((ns === null)) {
    return acc;
  } else {
    return xaXifJoinNames(tail(ns), cons((" " + xaXaoEsc(head(ns))), acc));
  }
}

/**
 * Strip function bodies across top-level forms and nested `module` blocks to accelerate module expansion during XIF extraction;
 * a dotted form list keeps its tail so the module expander reports the malformed `module` form itself.
 */
export function xaXifStripForms(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else if ((pairp(forms) === null)) {
    return xaRevPrepend(acc, forms);
  } else {
    return xaXifStripForms(tail(forms), cons(xaXifStripDef(head(forms)), acc));
  }
}

/** Replace a `def`/`defun` body with `nil` while preserving its parameter list, return-type arrow, and capability clause for fast XIF extraction. */
export function xaXifStripDef(f: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)))) {
    const hn = stringDowncase(al_str(head(f)));
    if ((al_equal(hn, "def") || al_equal(hn, "defun"))) {
      if ((pairp(tail(f)) && pairp(tail(tail(f))) && pairp(tail(tail(tail(f)))))) {
        const tail_2 = tail(tail(tail(f)));
        const sig = xaSplitDefunSig(tail_2);
        if ((al_truthy(head(sig)) && al_truthy(nth(2n, sig)))) {
          return [head(f), nth(1n, f), nth(2n, f), sym("->"), nth(1n, sig), nth(3n, sig), null];
        } else if (al_truthy(head(sig))) {
          return [head(f), nth(1n, f), nth(2n, f), sym("->"), nth(1n, sig), null];
        } else if (al_truthy(nth(2n, sig))) {
          return [head(f), nth(1n, f), nth(2n, f), nth(3n, sig), null];
        } else {
          return [head(f), nth(1n, f), nth(2n, f), null];
        }
      } else {
        return f;
      }
    } else if ((al_equal(hn, "module") && pairp(tail(f)))) {
      return cons(head(f), cons(nth(1n, f), xaXifStripForms(tail(tail(f)), null)));
    } else if ((al_equal(hn, "impl") && pairp(tail(f)))) {
      return cons(head(f), cons(nth(1n, f), xaXifStripForms(tail(tail(f)), null)));
    } else {
      return f;
    }
  } else {
    return f;
  }
}

/** Derive a module's `XIF1` cross-module interface (triggers, struct/data/type metas, and typed/unique signature stubs) for incremental XAO linking. */
/** @caps (!jit !try) */
export function xaXaoIface(forms0: unknown): unknown {
  return xaXaoIfaceCore(forms0, null, null, true, null);
}

/**
 * Interface phase 2: re-derive the interface with the sibling `(xif-meta ...)` items (`extforms` = `(items)`) the
 * unit's own compile will see, so its struct/data metas use cross-unit aliases, type names and the linker's ADT
 * tag-base pins exactly as compiled. Pins alone (no sibling metas) repeat the isolated, provisional derivation.
 */
/** @caps (!jit !try) */
export function xaXaoIfaceWith(forms0: unknown, extforms: unknown): unknown {
  const _shape = (
    ((extforms === null) || (pairp(extforms) && (tail(extforms) === null)))
      ? true
      : (() => { throw new Error("Malformed XAO extforms"); })()
  );
  const rawItems = (pairp(extforms) ? head(extforms) : null);
  const _ok = xaXaoChkIfitems(rawItems);
  const items = xaNteItems(rawItems);
  const _t18 = xaTrefChkItemsT18(items, null, null);
  const ifm = xaXifPickItemMetas(items, null);
  return xaXaoIfaceCore(forms0, ifm, xaXifPickDbasePins(items, null), al_bool((ifm === null)), null);
}

/**
 * Module-expands a module-using unit's body-stripped forms for its interface, after the whole-program frontend scan
 * (`xa-fe-scan-forms-opts`) so a malformed form such as `(def f x -> i64 1)` inside a module gets the whole-program
 * diagnostic instead of reaching (and crashing) the module rewriter, which trusts the shapes that scan enforces.
 */
export function xaXifExpandModForms(forms0: unknown, ifm: unknown, partial: unknown): unknown {
  const _fe = xaFeScanFormsOpts(forms0, null);
  return xaExpandModulesIfOpt(xaXifStripForms(forms0, null), ifm, partial);
}

/** Collects all lowercased symbol names appearing inside a raw type expression tree into an AVL set. */
export function xaXifCollectTypeSyms(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      return xaXifCollectTypeSyms(rem, ((x === null) ? acc : xaAvlPut(stringDowncase(al_str(x)), true, acc)));
    } else if (pairp(x)) {
      return xaXifCollectTypeSyms(cons(head(x), cons(tail(x), rem)), acc);
    } else {
      return xaXifCollectTypeSyms(rem, acc);
    }
  }
}

/** Collects all type symbol names referenced in parameter or return annotations of exported `udefs` so opaque private structs/ADTs stay typecheckable. */
export function xaXifUdefsSigTypes(defs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const f = head(defs);
    if (al_truthy(xaXifDefShapeOkP(f))) {
      return xaXifUdefsSigTypes(tail(defs), xaXifCollectTypeSyms(xaXifStubRawTypes(f), acc));
    } else {
      return xaXifUdefsSigTypes(tail(defs), acc);
    }
  }
}

/**
 * Expand a macro-containing unit for interface derivation, deferring unknown sibling imports during Phase-1 (`partial`)
 * so module-private `defmacro`s expand cleanly before sibling module metadata arrives.
 */
/** @caps !jit */
export function xaXifExpandMacForms(forms0: unknown, ifm: unknown, partial: unknown): unknown {
  if ((partial === null)) {
    return xaExpandProgramIf(forms0, ifm);
  } else {
    const forms1 = xaNtDesugarForms(forms0);
    const forms = xaNormVecLits(forms1);
    const _chk = xaCheckNoInternalSymsOnlyOpts(forms, null);
    const _chkx = xaUmacChkNoXamDefs(forms);
    const _nchk = xaModChkNestedModimp(forms);
    const hasm = xaModHasFormsP(forms);
    const mres = (
      al_truthy(hasm)
        ? xaExpandModulesWithModsExt(forms, xaModIfmTypes(ifm, null), xaModIfmMods(ifm, null), ifm, true)
        : cons(forms, null)
    );
    const mforms = head(mres);
    const impUnqual = tail(mres);
    const _pchk = (al_truthy(hasm) ? xaModEnforcePrivs(mforms) : null);
    const _clash = xaUmacChkFnMacroClash(mforms, xaUmacTopMacroNames(mforms, null));
    const _tmc = xaTrChkMacroCollide(mforms, ifm);
    const startId = (xaUmacMaxMgLoop([mforms], 0n) + 1n);
    const res = xaUmacRunPassCore(mforms, startId, 0n, null, null, xaUmacTotalFuel(), ifm, null, impUnqual);
    if (al_truthy(head(res))) {
      const out0 = nth(0n, tail(res));
      const hset = nth(1n, tail(res));
      const out1 = (al_truthy(hasm) ? xaModEnforcePrivs(xaMhStrip(out0)) : out0);
      const _chk2 = xaCheckNoInternalOpsOpts(out1, null);
      return xaNtDesugarForms(xaUmacPruneDeadHelpers(out1, hset));
    } else {
      throw new Error(("Macro expansion error: " + tail(res)));
    }
  }
}

/**
 * Shared interface derivation; `ifm` (sibling metas, or nil in isolation) seeds alias expansion and the struct table,
 * and `pins` (linker `__xa_data_base` forms) fix the tag bases of the unit's own `data` declarations.
 */
/** @caps (!jit !try) */
export function xaXaoIfaceCore(forms0: unknown, ifm: unknown, pins: unknown, partial: unknown, xmeP: unknown): unknown {
  const tp0 = (al_truthy(xmeP) ? xaModXaoXmeMeta(forms0) : [forms0, null, null]);
  const forms0b = xaNtDesugarForms(nth(0n, tp0));
  const _pgchk = xaUmacChkPrognDefmacroLoop(xaUmacTagForms(forms0b, null, null));
  const hasMac = xaUmacHasDefmacroP(forms0b);
  const hasMod = (al_truthy(hasMac) ? null : xaModHasFormsP(forms0b));
  const mforms0 = (al_truthy(hasMac) ? xaXifExpandMacForms(forms0b, ifm, partial) : (al_truthy(hasMod) ? xaXifExpandModForms(forms0b, ifm, partial) : forms0b));
  const uif = (al_truthy(xaModHasFormsP(forms0b)) ? xaModUnitIface(forms0b, ifm) : cons(null, null));
  const xmeMods = nth(2n, tp0);
  const modMetas = ((xmeMods === null) ? head(uif) : xaAppendFast(head(uif), xmeMods));
  const xmePriv = nth(1n, tp0);
  const privmap = (
    (xmePriv === null)
      ? tail(uif)
      : xaModPrivUnion(xaAvlKeysStk([xmePriv], null), xmePriv, tail(uif))
  );
  const tares = xaTaXifExpandIf(mforms0, ifm);
  const mforms = head(tares);
  const tmetas = tail(tares);
  const sd0 = xaXifPick(mforms, ["struct", "defstruct", "data"], null);
  const sd = (al_truthy(hasMac) ? sd0 : xaNormVecLits(sd0));
  const init = (al_truthy(partial) ? xaAvlPut("__xif_partial_fields", true, null) : null);
  const seed = xaMacSeedMetas(xaAppendFast(ifm, pins), init, null);
  const alltp = tail(xaAvlGet("__all_tparams", seed));
  const stbl = xaNtCollectAll(sd, seed, alltp);
  const exp = xaMacExpandTopLoop(sd, stbl, cons(1n, null), null);
  const sdmetas = xaXifPick(exp, ["__xa_struct_meta", "__xa_data_meta", "__xa_newtype_meta"], null);
  const mod1 = xaScanPreMetas(sdmetas, xaCmodNew());
  const tt = xaCmodTyptbl(mod1);
  const stypes = ((tt === null) ? null : head(tail(tt)));
  const gdefs0 = xaXifPick(exp, ["defun"], null);
  const _rsv = xaXaoChkReservedDefs(xaAppendFast(mforms, gdefs0));
  const gpub = xaModFilterPubDefs(gdefs0, privmap, null, null);
  const gdefs = head(gpub);
  const gpubSet = tail(gpub);
  const gpubKeys = ((privmap === null) ? null : xaAvlKeysStk([gpubSet], null));
  const udefs0 = xaXifPick(mforms, ["def", "defun"], null);
  const implDefs0 = xaXifPick(xaTrxuIfaceInh(mforms, ifm, xaTrmpIfaceAddInherited(mforms, xaTrmLowerImpls(mforms, null))), ["def", "defun"], null);
  const implDefs = ((privmap === null) ? implDefs0 : head(xaModFilterPubDefs(implDefs0, privmap, null, null)));
  const udefs = ((implDefs === null) ? udefs0 : xaAppendFast(udefs0, implDefs));
  const tgen0 = xaTgxIfaceRecords(forms0b, ifm, pins, privmap, partial);
  const tgen = xaTrxuPubRecs(tgen0, privmap, xaXifUdefsSigTypes(udefs, null), null);
  const sigTypes = ((privmap === null) ? null : xaXifCollectTypeSyms([tgen], xaXifUdefsSigTypes(udefs, null)));
  const pubMetas = xaXifCanonVlinMetas(xaModFilterPubMetas(xaAppendFast(tmetas, sdmetas), privmap, gpubSet, gpubKeys, sigTypes, null), null);
  const trmetas = xaXifPubTraitMetas(xaTrxuMetasInh(xaTrMetas(mforms), mforms, ifm, null), privmap, sigTypes, null);
  const metas0 = xaAppendFast(modMetas, xaAppendFast(pubMetas, xaAppendFast(trmetas, tgen)));
  const atset = xaTratIfaceNames(xaAppendFast(mforms, ifm), null);
  const r1 = xaXifSigLinesT21(reverse(xaTrdynCanon(xaTratIfaceStrip(udefs, atset, null))), stypes, null, null, null, null);
  const r2 = xaXifSigLinesT21(reverse(xaTrdynCanon(xaTratIfaceStrip(gdefs, atset, null))), stypes, true, nth(1n, r1), nth(0n, r1), nth(2n, r1));
  const dynp = xaTrdynFormsUseP([udefs, gdefs]);
  const feat0 = (
    (al_truthy(xaTrmpHasMeta2P(trmetas)) ||
      al_truthy(xaRecFormsUseP([udefs, gdefs, metas0])) ||
      al_truthy(dynp))
      ? (
        (al_truthy(dynp) || al_truthy(xaTrefXifT18P(trmetas)))
          ? [[sym("__xa_xif_feat"), "t15"], [sym("__xa_xif_feat"), "t18"]]
          : [[sym("__xa_xif_feat"), "t15"]]
      )
      : null
  );
  const t21p = al_or(
    nth(2n, r2),
    () => al_or(
      xaXifMetasNeedT21P(metas0),
      () => xaNteIfaceT21P(pubMetas, [udefs, gdefs], xaNteMetaNames(xaAppendFast(sdmetas, ifm), null))
    )
  );
  const feat = (al_truthy(t21p) ? xaAppendFast(feat0, [[sym("__xa_xif_feat"), "t21"]]) : feat0);
  const metas = xaAppendFast(modMetas, xaAppendFast(pubMetas, xaAppendFast(xaAppendFast(feat, trmetas), tgen)));
  const trigs0 = xaTgxTriggerNames(
    tgen,
    xaTrmFormTriggers(mforms, xaXifDefTriggers(gdefs, xaXifMetaTriggers(pubMetas, null)))
  );
  const mtrig = xaXifModTriggers(((xmeMods === null) ? forms0b : xaAppendFast(forms0b, xmeMods)), null, trigs0);
  const trigs = xaXifSlashModTriggers(trigs0, head(mtrig), tail(mtrig));
  const tline = xaJoinRev(cons("\n", xaXifJoinNames(trigs, ["T"])));
  const mlines = xaXifMetaLines(metas, null);
  return xaJoinRev(xaRevPrepend(reverse(nth(0n, r2)), xaRevPrepend(reverse(mlines), [tline, "XIF1\n"])));
}

/**
 * Interface items handed to xa-compile-xao: (xif-meta <meta>) / (xif-sig "<name>" <arity> <stub>)
 * Check whether a parsed XIF interface item tuple has head tag `kind` (`xif-meta` or `xif-sig`).
 */
export function xaXifItemKindP(it: unknown, kind: unknown): unknown {
  return (pairp(it) && (symbolp(head(it)) && al_equal(stringDowncase(al_str(head(it))), kind)));
}

/**
 * Extract the list of raw `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta` forms from XIF interface items (the
 * linker's `__xa_data_base` tag pins are left to `xa-xif-pick-dbase-pins`, Wave-T14 templates to `xa-tgx-pick-items`,
 * and W13-C `abi-entry` records, which are no meta forms, to `xa-xif-abi-entry-stale-items`).
 */
export function xaXifPickItemMetas(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const it = head(items);
    return xaXifPickItemMetas(tail(items), (
      (al_truthy(xaXifItemKindP(it, "xif-meta")) &&
        (!al_truthy(xaXifDbasePinItemP(it))) &&
        (!(al_truthy(xaTgxMetaP(nth(1n, it))))) &&
        (!al_truthy(xaXifAbiItemP(it))))
        ? cons(nth(1n, it), acc)
        : acc
    ));
  }
}

/** Check whether an interface item is a linker `(xif-meta (__xa_data_base ...))` ADT tag-base pin. */
export function xaXifDbasePinItemP(it: unknown): unknown {
  const m = nth(1n, it);
  return (pairp(m) && (symbolp(head(m)) && al_equal(stringDowncase(al_str(head(m))), "__xa_data_base")));
}

/**
 * Extract the `(__xa_data_base "name" base)` pins the linker computed so this unit's own `data` declarations take the
 * same tag bases as in a whole-program build of the manifest.
 */
export function xaXifPickDbasePins(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const it = head(items);
    return xaXifPickDbasePins(tail(items), (
      (al_truthy(xaXifItemKindP(it, "xif-meta")) && al_truthy(xaXifDbasePinItemP(it)))
        ? cons(nth(1n, it), acc)
        : acc
    ));
  }
}

/** Record an external function's unique-parameter bitmask under `?xu <name>` in the module's globals map. */
export function xaXifRecordXu(name: unknown, pu: unknown, mod: unknown): unknown {
  const umask = xaXaoPuMask(pu, 0n, 0n);
  if ((umask > 0n)) {
    const k = (" ?xu " + stringDowncase(name));
    const nglobs = xaSbPut(k, umask, xaCmodXcmglobs(mod));
    return xaCmodUpd(mod, _globs, nglobs);
  } else {
    return mod;
  }
}

/**
 * Check whether any raw type expression in worklist `stk` uses a parameterized container or generic type.
 * A Wave-T9B length-indexed vector (`(f64-vec 16)` .. `(u8-vec 16)`, and their `!`-unique spellings) counts:
 * its fixed length is part of the signature a sibling unit must see, so the raw form has to be recorded.
 * `(vec T N)` needs no entry of its own, as `vec` is already a parameterized head. A Wave-T18 `&` borrow type counts
 * too, so an importer learns the borrow slot from the raw signature.
 */
export function xaXifRawHasParamP(stk: unknown, stypes: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (al_truthy(xaBorTypeP(x))) {
      return true;
    } else if ((pairp(x) && symbolp(head(x)) && pairp(tail(x)))) {
      const hs = stringDowncase(al_str(head(x)));
      if ((al_equal(hs, "vec") ||
        al_equal(hs, "!vec") ||
        al_equal(hs, "list") ||
        al_equal(hs, "pvec") ||
        al_equal(hs, "map") ||
        al_equal(hs, "!map") ||
        al_equal(hs, "pair") ||
        al_equal(hs, "slice") ||
        al_equal(hs, "fn") ||
        al_equal(hs, "?") ||
        al_equal(hs, "tuple") ||
        al_equal(hs, "future") ||
        al_equal(hs, "values"))) {
        return true;
      } else if (al_truthy(xaXifLenvecHeadP(hs))) {
        return true;
      } else if (al_equal(hs, "struct")) {
        return xaXifRawHasParamP(rem, stypes);
      } else {
        const tm = ((stypes === null) ? null : xaSbGetVal((" ?typmeta:" + hs), stypes));
        if (((!(tm === null)) && (nth(0n, tm) > 0n))) {
          return true;
        } else {
          return xaXifRawHasParamP(xaRevPrepend(tail(x), rem), stypes);
        }
      }
    } else if (pairp(x)) {
      return xaXifRawHasParamP(cons(head(x), cons(tail(x), rem)), stypes);
    } else {
      return xaXifRawHasParamP(rem, stypes);
    }
  }
}

/** Record a cross-module function's raw parameterized signature under ` ?gfn:<fname>` and optional ` ?gfntp:<fname>` (enabling ` ?has_gen` when needed). */
export function xaXifRecordGfn(fname: unknown, rawptypes: unknown, rawret: unknown, hasret: unknown, fntps: unknown, needGen: unknown, mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st0 = ((tt === null) ? null : head(tail(tt)));
  const st1 = (
    ((al_truthy(needGen) || (!(fntps === null))) &&
      ((st0 === null) || (xaSbGet(" ?has_gen", st0) === null)))
      ? xaSbPut(" ?has_gen", true, st0)
      : st0
  );
  if (((st1 === null) || (xaSbGet(" ?has_gen", st1) === null))) {
    return mod;
  } else {
    const st2 = xaSbPut((" ?gfn:" + fname), cons(rawptypes, (al_truthy(hasret) ? rawret : null)), st1);
    const st3 = ((fntps === null) ? st2 : xaSbPut((" ?gfntp:" + fname), fntps, st2));
    return xaCmodSetTyptbl(mod, [ft, st3]);
  }
}

/**
 * Check whether a raw type expression in a sibling XIF stub references only types known to `stypes` or `fntpset`
 * (strictly: an unknown bare name is not assumed to be a struct).
 */
export function xaXifTypeKnownP(rawt: unknown, stypes: unknown, fntpset: unknown): unknown {
  return xaIsTypeExprLoop([cons(rawt, null)], stypes, true, fntpset, true, true);
}

/**
 * Fails closed when a sibling XIF stub type is unknown to this unit (its own and every pulled sibling's
 * struct/data/alias metas are in `stypes` by now), instead of silently erasing it to `any` or misreading
 * an alias name as a struct.
 */
export function xaXifChkKnownType(rawt: unknown, stypes: unknown, fntpset: unknown, name: unknown): unknown {
  if (al_truthy(xaXifTypeKnownP(rawt, stypes, fntpset))) {
    return true;
  } else {
    throw new Error(("Link error: interface of " + (name + (" references unknown type " + xaStdFormatSexp(rawt)))));
  }
}

/**
 * Checks every typed parameter of a sibling XIF stub with `xa-xif-chk-known-type`; a string-spelled type
 * (`(v "!vec")`) is kept only for the uniqueness mask and drops to an untyped parameter, as before.
 */
export function xaXifSanitizeParams(ps: unknown, stypes: unknown, fntpset: unknown, name: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    if (((pairp(p) && pairp(tail(p))) === null)) {
      return xaXifSanitizeParams(tail(ps), stypes, fntpset, name, cons(p, acc));
    } else if (stringp(nth(1n, p))) {
      return xaXifSanitizeParams(tail(ps), stypes, fntpset, name, cons(head(p), acc));
    } else {
      const _ok = xaXifChkKnownType(nth(1n, p), stypes, fntpset, name);
      return xaXifSanitizeParams(tail(ps), stypes, fntpset, name, cons(p, acc));
    }
  }
}

/** Register a sibling module's `xif-sig` stub (expanding any seeded `__xa_type_meta` aliases first) into the current module. */
export function xaXifApplySigIf(name: unknown, stub0: unknown, ifm: unknown, mod: unknown): unknown {
  const stub = (
    (ifm === null)
      ? stub0
      : (() => {
        const ex = xaExpandTypeAliasesIf([stub0], ifm);
        if (pairp(ex)) {
          return head(ex);
        } else {
          return stub0;
        }
      })()
  );
  const tt0 = xaCmodTyptbl(mod);
  const stypes = ((tt0 === null) ? null : head(tail(tt0)));
  const hdr = (pairp(tail(stub)) ? nth(1n, stub) : null);
  const isgenfn = pairp(hdr);
  const hinfo = (al_truthy(isgenfn) ? xaParseFnHdr(hdr, "Function error") : null);
  const fntps = (al_truthy(isgenfn) ? nth(2n, hinfo) : null);
  const fneff = (al_truthy(isgenfn) ? nth(3n, hinfo) : null);
  const fntpset = ((fntps === null) ? null : xaStrListToAvl(fntps, null));
  const effset = ((fneff === null) ? null : xaStrListToAvl(fneff, null));
  const rawparams = nth(2n, stub);
  const pu0 = xaParseParamUniques(rawparams, null, null);
  const pu = cons(xaBorCap60(head(pu0), 0n, null), tail(pu0));
  const params = xaXifSanitizeParams(rawparams, stypes, fntpset, name, null);
  const pr = xaParseTypedParamsTp(params, stypes, fntpset, null, null, null, null, null);
  const sig = xaSplitDefunSig(tail(tail(tail(stub))));
  const rawret0 = (
    al_truthy(head(sig))
      ? (
        al_truthy(xaXifLenvecRetP(nth(1n, sig)))
          ? nth(1n, sig)
          : head(xaSplitRetRefinementTp(nth(1n, sig), stypes, true, fntpset))
      )
      : null
  );
  const retOk = (
    al_truthy(head(sig))
      ? ((!stringp(rawret0)) ? xaXifChkKnownType(rawret0, stypes, fntpset, name) : null)
      : null
  );
  const rawret = (al_truthy(retOk) ? rawret0 : null);
  const rtype = (al_truthy(retOk) ? xaNormTypeValIn(rawret, stypes, true, fntpset, true) : 0n);
  const runiq = (
    (al_truthy(head(sig)) && al_truthy(xaTypeIsUniqueP(rawret0)))
      ? xaTypeUniqueBase(rawret0)
      : null
  );
  const sname = (al_truthy(isgenfn) ? al_str(head(hdr)) : (symbolp(hdr) ? al_str(hdr) : name));
  const rawptypes = nth(4n, pr);
  const _effok = xaValidateFnTypeEffs((al_truthy(retOk) ? cons(rawret, rawptypes) : rawptypes), effset);
  const cres = (al_truthy(nth(2n, sig)) ? xaParseFnCapSpecIn(nth(3n, sig), effset) : null);
  const fneffdecl = ((cres === null) ? null : nth(1n, cres));
  const needGen = (
    al_truthy(isgenfn)
      ? isgenfn
      : (
        (!(fneff === null))
          ? true
          : (
            (!(fneffdecl === null))
              ? true
              : xaXifRawHasParamP((al_truthy(retOk) ? cons(rawret, rawptypes) : rawptypes), stypes)
          )
      )
  );
  const mod1 = xaBorRecordXb(
    name,
    head(pu),
    xaXifRecordXu(name, head(pu), xaScanRecordFnmeta(sname, cons(tail(pu), head(pu)), runiq, null, mod))
  );
  const mod2 = xaXifPutExtft(name, nth(1n, pr), rtype, nth(2n, pr), mod1);
  const mod3 = (al_equal(sname, name) ? mod2 : xaXifPutExtft(sname, nth(1n, pr), rtype, nth(2n, pr), mod2));
  const mod4 = xaXifRecordGfn(name, rawptypes, rawret, retOk, fntps, needGen, mod3);
  const mod5 = (
    al_equal(sname, name)
      ? mod4
      : xaXifRecordGfn(sname, rawptypes, rawret, retOk, fntps, needGen, mod4)
  );
  const mod6 = xaScanRecordFneff(name, fneff, fneffdecl, mod5);
  const ridx = xaRestMarkerIdx(rawparams, 0n);
  const mod6b = xaXifRecordXnull(name, sname, rawparams, nth(4n, sig), mod6);
  const mod7 = ((ridx < 0n) ? mod6b : xaXifRecordRest(name, ridx, mod6b));
  if (al_equal(sname, name)) {
    return mod7;
  } else {
    const mod8 = xaScanRecordFneff(sname, fneff, fneffdecl, mod7);
    if ((ridx < 0n)) {
      return mod8;
    } else {
      return xaXifRecordRest(sname, ridx, mod8);
    }
  }
}

/**
 * Records a sibling's generated nullary constructor, proven by its stub's tag-only body (`xa-xif-null-body`), under
 * `" ?xnull:<name>"` = tag, which `xa-trdyn-null-ok-p` reads for a `(C)` call no local definition answers.
 */
export function xaXifRecordXnull(name: unknown, sname: unknown, rawparams: unknown, body: unknown, mod: unknown): unknown {
  if (((rawparams === null) &&
    pairp(body) &&
    (tail(body) === null) &&
    al_truthy(xaXifNullLitP(head(body))))) {
    const tt = xaCmodTyptbl(mod);
    const ft = ((tt === null) ? null : head(tt));
    const st = ((tt === null) ? null : head(tail(tt)));
    const k = nth(1n, head(body));
    const st1 = xaSbPut((" ?xnull:" + stringDowncase(name)), k, st);
    return xaCmodSetTyptbl(mod, [ft, xaSbPut((" ?xnull:" + stringDowncase(sname)), k, st1)]);
  } else {
    return mod;
  }
}

/**
 * Record an imported sibling's `&rest` arity under `" ?rest:<name>"` and queue the name in `" ?rest_ext"`,
 * the list `xa-rstl-lower-cmod` reads so a cross-unit variadic call packs exactly like a same-file one.
 */
export function xaXifRecordRest(name: unknown, ridx: unknown, mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  const st1 = xaSbPut((" ?rest:" + name), ridx, st);
  return xaCmodSetTyptbl(mod, [ft, xaSbPut(" ?rest_ext", cons(name, xaSbGetVal(" ?rest_ext", st1)), st1)]);
}

/** Append an external function's `(ptypes . rtype)` signature to the `?extft` entry of the module's type table. */
export function xaXifPutExtft(name: unknown, ptypes: unknown, rtype: unknown, hastyp: unknown, mod: unknown): unknown {
  if ((al_truthy(hastyp) || (!(al_equal(rtype, 0n))))) {
    const tt = xaCmodTyptbl(mod);
    const ft = ((tt === null) ? null : head(tt));
    const st = ((tt === null) ? null : head(tail(tt)));
    const old = (() => {
      const h = xaSbGet(" ?extft", st);
      if ((h === null)) {
        return null;
      } else {
        return tail(h);
      }
    })();
    return xaCmodSetTyptbl(mod, [ft, xaSbPut(" ?extft", cons(cons(name, cons(ptypes, rtype)), old), st)]);
  } else {
    return mod;
  }
}

/**
 * Tail-recursive worker applying all `xif-sig` items with seeded sibling `ifm` type-alias metadata, and marking every
 * `xif-ustd` name (a sibling's user definition of a stdlib function) ` ?user_std:` like a same-unit override (U4).
 */
export function xaXifApplySigsLoop(items: unknown, ifm: unknown, mod: unknown): unknown {
  if ((items === null)) {
    return mod;
  } else {
    const it = head(items);
    if (al_truthy(xaXifItemKindP(it, "xif-sig"))) {
      const fx_2 = xaTrdynStubFix(nth(3n, it), ifm, mod);
      return xaXifApplySigsLoop(tail(items), ifm, xaXifApplySigIf(nth(1n, it), head(fx_2), ifm, tail(fx_2)));
    } else if (al_truthy(xaXifItemKindP(it, "xif-ustd"))) {
      return xaXifApplySigsLoop(tail(items), ifm, xaScanPreMarkUserStd(nth(1n, it), mod));
    } else {
      return xaXifApplySigsLoop(tail(items), ifm, mod);
    }
  }
}

/** Raw parameter and return type expressions of an (alias-expanded) `xif-sig` stub, skipping string-spelled types. */
export function xaXifStubRawTypes(stub: unknown): unknown {
  const ps = (pairp(tail(tail(stub))) ? nth(2n, stub) : null);
  const sig = xaSplitDefunSig((pairp(tail(tail(stub))) ? tail(tail(tail(stub))) : null));
  const pts = xaXifParamRawTypes(ps, null);
  if ((al_truthy(head(sig)) && (!(stringp(nth(1n, sig)))))) {
    return cons(nth(1n, sig), pts);
  } else {
    return pts;
  }
}

/** Collects the declared raw types of a stub parameter list (non-string annotations only). */
export function xaXifParamRawTypes(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return acc;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))) && (!(stringp(nth(1n, head(ps))))))) {
    return xaXifParamRawTypes(tail(ps), cons(nth(1n, head(ps)), acc));
  } else {
    return xaXifParamRawTypes(tail(ps), acc);
  }
}

/**
 * Tests whether any sibling `xif-sig` stub is generic or uses a parameterized type known from the sibling metas, i.e.
 * whether applying the stubs will turn on Wave-2 (`" ?has_gen"`).
 */
export function xaXifSigsNeedGenP(items: unknown, ifm: unknown, stypes: unknown): unknown {
  if ((items === null)) {
    return null;
  } else {
    const it = head(items);
    if (al_truthy(xaXifItemKindP(it, "xif-sig"))) {
      const stub0 = nth(3n, it);
      const stub = (
        (ifm === null)
          ? stub0
          : (() => {
            const ex = xaExpandTypeAliasesIf([stub0], ifm);
            if (pairp(ex)) {
              return head(ex);
            } else {
              return stub0;
            }
          })()
      );
      const hdr = (pairp(tail(stub)) ? nth(1n, stub) : null);
      if ((pairp(hdr) || al_truthy(xaXifRawHasParamP(xaXifStubRawTypes(stub), stypes)))) {
        return true;
      } else {
        return xaXifSigsNeedGenP(tail(items), ifm, stypes);
      }
    } else {
      return xaXifSigsNeedGenP(tail(items), ifm, stypes);
    }
  }
}

/**
 * Stubs are applied after the unit's own scan, but a generic/parameterized sibling stub must turn on `" ?has_gen"`
 * BEFORE it, so own functions record their raw `" ?gfn:"` signatures (and explicit `-> any` stays `any`).
 */
export function xaXifPreMarkGen(items: unknown, ifm: unknown, mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const st = ((tt === null) ? null : head(tail(tt)));
  if (((!(st === null)) && al_truthy(xaSbHasP(" ?has_gen", st)))) {
    return mod;
  } else if (al_truthy(xaXifSigsNeedGenP(items, ifm, st))) {
    return xaScanPreMarkGen(mod);
  } else {
    return mod;
  }
}

/**
 * Expand built-in macros (`struct`/`data`/type aliases) against sibling metas and the linker's ADT tag-base pins,
 * localize module-private generated struct/data helpers, enforce reserved stdlib names on expanded defs (unless
 * compiling `std_`), resolve caller and sibling aliases for Wave-2 pre-marking, and scan.
 */
export function xaXifScanUnit(forms: unknown, objid: unknown, items: unknown, ifm: unknown, privmap: unknown, mod: unknown): unknown {
  const _pchk = xaCheckPureSyntax(forms);
  const _nchk = xaModChkNestedModimp(forms);
  const mforms = (al_truthy(xaModHasFormsP(forms)) ? xaExpandModulesIf(forms, ifm) : forms);
  const xr = xaExpandMacrosSeededX(
    mforms,
    xaAppendFast(ifm, xaXifPickDbasePins(items, null)),
    xaTgxPickItems(items, null),
    privmap,
    true,
    items
  );
  const linked = tail(xr);
  const xforms = xaTgxGlobalize(
    xaModLocalizePrivDefs(head(xr), privmap, null),
    xaTgxUnion(nth(1n, linked), null),
    null
  );
  const _rsv = (al_equal(objid, "std_") ? true : xaXaoChkReservedDefs(xforms));
  const aliasMetas = xaAppendFast(ifm, xaTaOwnMetas(mforms, ifm));
  const items_2 = xaNteRwItems(items, ifm);
  const __th_1 = mod;
  const __th_2 = xaScanPreMetas(ifm, __th_1);
  const __th_3 = xaXifPreMarkGen(items_2, aliasMetas, __th_2);
  const __th_4 = xaScanPreMetas(xforms, __th_3);
  const __th_5 = xaScanTopRaw(xforms, __th_4);
  const __th_6 = xaXifApplySigsLoop(items_2, aliasMetas, __th_5);
  return xaTgxMarkMod(linked, __th_6);
}

/** Check whether an ASCII byte is horizontal whitespace (space, tab, or CR) for manifest parsing. */
export function xaUxdWsP(ch: bigint): boolean {
  return (al_equal(ch, 32n) || (al_equal(ch, 9n) || al_equal(ch, 13n)));
}

/** Advance an index past leading horizontal whitespace in a daemon manifest line. */
export function xaUxdSkipWsL(s: string, i: bigint, end: bigint): bigint {
  if ((i >= end)) {
    return i;
  } else if (al_truthy(xaUxdWsP(al_at(s, i)))) {
    return xaUxdSkipWsL(s, (i + 1n), end);
  } else {
    return i;
  }
}

/** Trim trailing horizontal whitespace from a daemon manifest line. */
export function xaUxdTrimWsR(s: string, l0: bigint, i: bigint): bigint {
  if ((i <= l0)) {
    return i;
  } else if (al_truthy(xaUxdWsP(al_at(s, (i - 1n))))) {
    return xaUxdTrimWsR(s, l0, (i - 1n));
  } else {
    return i;
  }
}

/** Join a base directory and relative file path for daemon manifest resolution. */
export function xaUxdJoinPath(dir: string, rel: string): string {
  if (al_equal(dir, ".")) {
    return rel;
  } else if (al_equal(dir, "/")) {
    return ("/" + rel);
  } else {
    return (dir + ("/" + rel));
  }
}

/** Check via `sys-stat` whether a path exists and is a regular file (rejects directories, FIFOs, sockets, and devices). */
/** @caps !fs-ro */
export function xaUxdRegfileP(p: unknown): unknown {
  const st = sysStat(p);
  return (pairp(st) && al_bool(((nth(2n, st) & 61440n) === 32768n)));
}

/** Parse a newline-delimited manifest file (ignoring comments/blanks) and parse all referenced `.aln` source files. */
/** @caps !fs-ro */
export function xaUxdManLoop(text: unknown, pos: unknown, n: unknown, mdir: unknown, acc: unknown): unknown {
  if ((pos >= n)) {
    return cons(true, reverse(acc));
  } else {
    const nl = stringFind(text, "\n", pos);
    const rawEnd = ((nl < 0n) ? n : nl);
    const nxt = ((nl < 0n) ? n : (nl + 1n));
    const l0 = xaUxdSkipWsL(text, pos, rawEnd);
    const l1 = xaUxdTrimWsR(text, l0, rawEnd);
    if (((l0 >= l1) || al_equal(al_at(text, l0), 35n))) {
      return xaUxdManLoop(text, nxt, n, mdir, acc);
    } else {
      const entry = al_sub(text, l0, l1);
      const fpath = (al_equal(al_at(entry, 0n), 47n) ? entry : xaUxdJoinPath(mdir, entry));
      if ((xaUxdRegfileP(fpath) === null)) {
        return cons(null, ("manifest entry not found: " + entry));
      } else {
        const pforms = xaStdParseLisp(readFile(fpath));
        return xaUxdManLoop(text, nxt, n, mdir, xaRevPrepend(pforms, acc));
      }
    }
  }
}

/** Load and parse all source files listed in a compiler-daemon manifest file. */
/** @caps !fs-ro */
export function xaUxdReadManifest(mpath: unknown, cwd: unknown): unknown {
  if ((xaUxdRegfileP(mpath) === null)) {
    return cons(null, ("manifest file not found: " + mpath));
  } else {
    const text = readFile(mpath);
    return xaUxdManLoop(text, 0n, al_len(text), cwd, null);
  }
}

/** Replace CR/LF bytes with spaces so daemon protocol replies remain single-line framed. */
export function xaUxdOneLineLoop(s: string, i: bigint, n: bigint, acc: XaCompStrList): string {
  if ((i >= n)) {
    return xaJoinRev(acc);
  } else {
    const c = al_at(s, i);
    const p = ((al_equal(c, 10n) || al_equal(c, 13n)) ? " " : al_sub(s, i, (i + 1n)));
    return xaUxdOneLineLoop(s, (i + 1n), n, cons(p, acc));
  }
}

/** Sanitize an arbitrary message string into a single-line daemon response. */
export function xaUxdOneLine(s: string): string {
  return xaUxdOneLineLoop(s, 0n, al_len(s), null);
}

/** Write a bounded-timeout reply to a client Unix socket fd and close it. */
/** @caps !net */
export function xaUxdReplyClose(cfd: unknown, msg: unknown): unknown {
  const _ = unixWriteBounded(cfd, msg, 2000n);
  return unixClose(cfd);
}

/** Verify a single capability token requested for daemon eval is empty or `none`. */
export function xaUxdEvalCapSafeP(c: string): boolean {
  return (al_equal(c, "") || al_equal(c, "none"));
}

/** Verify every comma-separated capability token in a daemon eval request is safe (`none`). */
export function xaUxdEvalCapsListOkP(xs: XaCompStrList): boolean {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xaUxdEvalCapSafeP(head(xs)))) {
    return xaUxdEvalCapsListOkP(tail(xs));
  } else {
    return null;
  }
}

/** Reject any daemon `(eval ...)` request asking for capabilities beyond `none`. */
export function xaUxdEvalCapsOkP(caps: unknown): unknown {
  if ((caps === null)) {
    return true;
  } else if (stringp(caps)) {
    if ((al_equal(caps, "") || al_equal(caps, "none"))) {
      return true;
    } else {
      return xaUxdEvalCapsListOkP(xaSplitComma(caps));
    }
  } else {
    return null;
  }
}

/** Check that a daemon compile request path is a non-empty absolute path starting with `/`. */
export function xaUxdAbsolutePathP(path: unknown): unknown {
  return (stringp(path) && (al_bool((al_len(path) > 0n)) && al_equal(al_at(path, 0n), 47n)));
}

/**
 * Validate a 13- or 14-element `compile-v2` daemon request (compiler binary fingerprint and absolute paths) and
 * read/parse its source or manifest.
 */
/** @caps !fs */
export function xaUxdReadCompileReq(req: unknown, fingerprint: unknown): unknown {
  const rlen = xaListLen(req);
  if ((((!(al_equal(rlen, 13n))) && (!(al_equal(rlen, 14n)))) ||
    (!(al_equal(nth(11n, req), fingerprint))))) {
    return cons(null, "bad compile request or compiler identity mismatch");
  } else {
    const srcPath = nth(1n, req);
    const outPath = nth(2n, req);
    const isMan = nth(9n, req);
    if (((xaUxdAbsolutePathP(srcPath) === null) ||
      (xaUxdAbsolutePathP(outPath) === null) ||
      (xaUxdAbsolutePathP(nth(12n, req)) === null))) {
      return cons(null, "bad compile paths");
    } else if (al_truthy((() => {
      const st = sysLstat(outPath);
      return (pairp(st) && al_bool((!((nth(2n, st) & 61440n) === 32768n))));
    })())) {
      return cons(null, "refusing symlink or non-regular output path");
    } else if (al_truthy(isMan)) {
      return xaUxdReadManifest(srcPath, nth(12n, req));
    } else if ((xaUxdRegfileP(srcPath) === null)) {
      return cons(null, "file not found");
    } else {
      return cons(true, xaStdParseLisp(readFile(srcPath)));
    }
  }
}

/**
 * Compile the `(forms . privmap)` of `xa-expand-user-macros-try` for a daemon `compile-v2` request through the AIR
 * x86-64 pipeline (request caps, shake, -O2, contracts, trace, and `--no-typecheck`/`--strict-types`, as the cold
 * `alien` build) and write the ELF.
 */
/** @caps (!jit !try !fs) */
export function xaUxdHandleCompileAir(fpm: unknown, req: unknown): unknown {
  const caps = nth(3n, req);
  const traceFn = nth(8n, req);
  const tfn = ((stringp(traceFn) && (al_len(traceFn) > 0n)) ? traceFn : null);
  const tcRaw = xaNthSafe(13n, req);
  const tcMode = (al_eq(tcRaw, sym("strict")) ? sym("strict") : ((!(tcRaw === null)) ? true : null));
  const cmod = xaAirPrepCmodTc(
    head(fpm),
    ((caps === null) ? "all" : caps),
    nth(4n, req),
    nth(10n, req),
    nth(5n, req),
    nth(6n, req),
    nth(7n, req),
    tfn,
    true,
    tcMode,
    ((tail(fpm) === null) ? true : tail(fpm))
  );
  const packed = xaCompileAirM4bCmodElf(cmod, nth(10n, req));
  const _ = xaWriteElfRaw(nth(2n, req), packed);
  return ("OK " + (al_str(head(packed)) + "\n"));
}

/** Error payload of a failed `xa-try` (or an error message) as text. */
export function xaUxdErrText(v: unknown): unknown {
  if (stringp(v)) {
    return v;
  } else {
    return formatSexp(v);
  }
}

/** Single-line `ERR <msg>` daemon reply for an error payload. */
export function xaUxdErrLine(v: unknown): unknown {
  return ("ERR " + (xaUxdOneLine(xaUxdErrText(v)) + "\n"));
}

/** Compile a prepared request inside `xa-try` and return its `OK <bytes>` / `ERR <msg>` reply line. */
/** @caps (!jit !try !fs) */
export function xaUxdCompileAirReply(req: unknown, fpm: unknown): unknown {
  const res = xaTry(
    (() => {
      return xaUxdHandleCompileAir(fpm, req);
    })
  );
  if (al_equal(al_at(res, 0n), sym("ok"))) {
    return al_at(res, 1n);
  } else {
    return xaUxdErrLine(al_at(res, 1n));
  }
}

/** Parse and clamp a 7- or 8-element daemon `(eval ...)` request (checking capability safety, mem/step caps, and optional typecheck mode `nil`/`t`/`strict`). */
export function xaUxdEvalParse(req: unknown): unknown {
  const rlen = xaListLen(req);
  if (((!(al_equal(rlen, 7n))) && (!(al_equal(rlen, 8n))))) {
    return cons(null, "bad eval request");
  } else {
    const formsRaw = nth(1n, req);
    const fnName = nth(2n, req);
    const argsRaw = nth(3n, req);
    const caps = nth(4n, req);
    const mbRaw = nth(5n, req);
    const msRaw = nth(6n, req);
    const tcRaw = xaNthSafe(7n, req);
    const tcMode = (al_eq(tcRaw, sym("strict")) ? sym("strict") : ((!(tcRaw === null)) ? true : null));
    if ((stringp(fnName) === null)) {
      return cons(null, "bad eval fn name");
    } else if ((xaUxdEvalCapsOkP(caps) === null)) {
      return cons(null, "eval daemon forbids requested capability");
    } else {
      const maxBytes = ((numberp(mbRaw) && (mbRaw > 0n)) ? ((mbRaw > 67108864n) ? 67108864n : mbRaw) : 1048576n);
      const maxSteps = ((numberp(msRaw) && (msRaw > 0n)) ? ((msRaw > 10000000n) ? 10000000n : msRaw) : 1000000n);
      const forms = (stringp(formsRaw) ? xaStdParseLisp(formsRaw) : formsRaw);
      const args = (
        stringp(argsRaw)
          ? (
            (al_equal(argsRaw, "") || al_equal(argsRaw, "()"))
              ? null
              : (() => {
                const ap = xaStdParseLisp(argsRaw);
                if ((ap === null)) {
                  return null;
                } else {
                  return head(ap);
                }
              })()
          )
          : argsRaw
      );
      return cons(true, [forms, fnName, args, ((caps === null) ? "none" : caps), maxBytes, maxSteps, tcMode]);
    }
  }
}

/** Worker-side evaluator running a single parsed `(eval ...)` request inside `xa-jit-sandbox` and formatting `OK`/`ERR`. */
/** @caps !jit */
export function xaUxdRunEval(line: unknown): unknown {
  const parsed = xaStdParseLisp(line);
  if (((pairp(head(parsed)) === null) ||
    al_truthy(tail(parsed)) ||
    (!(al_eq(head(head(parsed)), sym("eval")))))) {
    return "ERR bad eval request";
  } else {
    const p = xaUxdEvalParse(head(parsed));
    if ((head(p) === null)) {
      return ("ERR " + tail(p));
    } else {
      const spec = tail(p);
      const res = xaJitSandbox(
        nth(0n, spec),
        nth(1n, spec),
        nth(2n, spec),
        nth(3n, spec),
        nth(4n, spec),
        nth(5n, spec)
      );
      if (al_equal(al_at(res, 0n), sym("ok"))) {
        return ("OK " + xaUxdOneLine(formatSexp(al_at(res, 1n))));
      } else {
        const value = al_at(res, 1n);
        return ("ERR " + xaUxdOneLine((stringp(value) ? value : formatSexp(value))));
      }
    }
  }
}

/** Entry point invoked in an isolated `prlimit`/`timeout` subprocess (`--call xa-uxd-eval-worker`) to run one eval line from stdin. */
/** @caps (!io !jit) */
export function xaUxdEvalWorker(): unknown {
  return xaUxdRunEval(readLine());
}

/** Inspect a raw daemon `(eval ...)` wire line via pure `xa-std-parse-lisp-try` to decode its optional 8th element (`nil`, `t`, or `strict`). */
export function xaUxdEvalTcMode(line: string): unknown {
  const pres = xaStdParseLispTry(line);
  if ((!(al_eq(al_at(pres, 0n), sym("ok"))))) {
    return null;
  } else {
    const parsed = al_at(pres, 1n);
    if ((pairp(head(parsed)) && (tail(parsed) === null) && al_eq(head(head(parsed)), sym("eval")))) {
      const v = xaNthSafe(7n, head(parsed));
      if (al_eq(v, sym("strict"))) {
        return sym("strict");
      } else if ((!(v === null))) {
        return true;
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Spawn a CPU/AS/time-bounded child compiler subprocess to execute a daemon `(eval ...)` request safely. */
/** @caps (!exec !net) */
export function xaUxdHandleEval(cfd: unknown, line: string): unknown {
  const tcm = xaUxdEvalTcMode(line);
  const cmd = (al_eq(tcm, sym("strict")) ? "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --strict-types --call xa-uxd-eval-worker" : ((!(tcm === null)) ? "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --no-typecheck --call xa-uxd-eval-worker" : "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --call xa-uxd-eval-worker"));
  const res = sysExec(["/bin/sh", "-c", cmd], (line + "\n"));
  const out = head(tail(res));
  if ((al_equal(head(res), 0n) && (al_len(out) > 0n) && (al_len(out) <= 262144n))) {
    return xaUxdReplyClose(cfd, (xaUxdOneLine(out) + "\n"));
  } else {
    return xaUxdReplyClose(cfd, "ERR eval worker failed or exceeded a resource limit\n");
  }
}

/**
 * Parse one `(compile-v2 ...)` wire line (pure `xa-std-parse-lisp-try`), validate it under `xa-try`, read its sources
 * and expand user macros: `(t req forms . privmap)` or `(nil . err-msg)`.
 */
/** @caps (!try !fs !jit) */
export function xaUxdPrepCompile(line: string, fingerprint: unknown): unknown {
  const pres = xaStdParseLispTry(line);
  if ((!(al_eq(al_at(pres, 0n), sym("ok"))))) {
    return cons(null, "parse error");
  } else {
    const parsed = al_at(pres, 1n);
    if ((!(pairp(head(parsed)) && (tail(parsed) === null) && al_eq(head(head(parsed)), sym("compile-v2"))))) {
      return cons(null, "bad compile request");
    } else {
      const req = head(parsed);
      const rres = xaTry(
        (() => {
          return xaUxdReadCompileReq(req, fingerprint);
        })
      );
      if ((!(al_equal(al_at(rres, 0n), sym("ok"))))) {
        return cons(null, xaUxdErrText(al_at(rres, 1n)));
      } else if ((head(al_at(rres, 1n)) === null)) {
        return cons(null, tail(al_at(rres, 1n)));
      } else {
        const ures = xaExpandUserMacrosTry(tail(al_at(rres, 1n)));
        if ((head(ures) === null)) {
          return ures;
        } else {
          return cons(true, cons(req, tail(ures)));
        }
      }
    }
  }
}

/**
 * Handle the control commands of one request line (`(ping)`, `(identity)`, `(eval ...)`, oversized and unknown
 * requests reply and return t; `(quit)` replies and returns nil); a `(compile-v2 ...)` line returns 'compile.
 */
/** @caps (!exec !net) */
export function xaUxdDispatchControl(cfd: unknown, line: unknown, fingerprint: unknown): unknown {
  if (al_equal(line, "(ping)")) {
    const _ = xaUxdReplyClose(cfd, "PONG\n");
    return true;
  } else if (al_equal(line, "(identity)")) {
    const _ = xaUxdReplyClose(cfd, ("PONG " + (fingerprint + "\n")));
    return true;
  } else if (al_equal(line, "(quit)")) {
    const _ = xaUxdReplyClose(cfd, "BYE\n");
    return null;
  } else if ((al_len(line) > 65535n)) {
    const _ = xaUxdReplyClose(cfd, "ERR daemon request too large\n");
    return true;
  } else if (al_truthy(stringEqAt(line, 0n, "(eval "))) {
    const _ = xaUxdHandleEval(cfd, line);
    return true;
  } else if (al_truthy(stringEqAt(line, 0n, "(compile-v2 "))) {
    return sym("compile");
  } else {
    const _ = xaUxdReplyClose(cfd, "ERR unknown command\n");
    return true;
  }
}

/** Route one daemon request: control and eval commands plus compiles; returns nil after `(quit)`. */
/** @caps (!exec !net !try !fs !jit) */
export function xaUxdDispatchAir(cfd: unknown, line: unknown, fingerprint: unknown): unknown {
  const ctl = xaUxdDispatchControl(cfd, line, fingerprint);
  if ((!(al_eq(ctl, sym("compile"))))) {
    return ctl;
  } else {
    const pr = xaUxdPrepCompile(line, fingerprint);
    const _ = xaUxdReplyClose(cfd, (
      al_truthy(head(pr))
        ? xaUxdCompileAirReply(head(tail(pr)), tail(tail(pr)))
        : xaUxdErrLine(tail(pr))
    ));
    return true;
  }
}

/** Close the daemon's listening socket and unlink its path (after `(quit)` or an accept failure), returning 0. */
/** @caps (!net !fs) */
export function xaUxdShutdown(lfd: unknown, sockPath: unknown): unknown {
  const _ = unixClose(lfd);
  const _2 = sysUnlink(sockPath);
  return 0n;
}

/** Accept loop of the warm compile daemon: serve one bounded request line per connection until `(quit)`. */
/** @caps (!exec !net !try !fs !jit) */
export function xaUxdLoopAir(lfd: unknown, sockPath: unknown, fingerprint: unknown): unknown {
  const cfd = unixAccept(lfd);
  if ((cfd === null)) {
    return xaUxdShutdown(lfd, sockPath);
  } else {
    const line = unixReadLineBounded(cfd, 65535n, 2000n);
    if (((line === null) || al_equal(al_len(line), 0n))) {
      const _ = unixClose(cfd);
      return xaUxdLoopAir(lfd, sockPath, fingerprint);
    } else if (al_truthy(xaUxdDispatchAir(cfd, line, fingerprint))) {
      return xaUxdLoopAir(lfd, sockPath, fingerprint);
    } else {
      return xaUxdShutdown(lfd, sockPath);
    }
  }
}

/** Fingerprint this daemon's own executable (`stat` of `/proc/$PPID/exe` from a child shell) as `dev:ino:size:mtime`. */
/** @caps !exec */
export function xaUxdSelfFingerprint(): unknown {
  const identity = sysExec(["/bin/sh", "-c", "exec /usr/bin/stat -Lc '%d:%i:%s:%Y' -- \"/proc/$PPID/exe\""], "");
  if ((!(al_equal(head(identity), 0n)))) {
    throw new Error("could not fingerprint running compiler");
  } else {
    const fp = head(tail(identity));
    return al_sub(fp, 0n, (al_len(fp) - 1n));
  }
}

/**
 * Warm compiler daemon (`alien --daemon-start`): listens on `sock-path` and serves AIR x86-64 compiles, evals and
 * control requests.
 */
/** @caps (!exec !net !try !fs !jit) */
export function xaUnixDaemonServeAir(sockPath: unknown): unknown {
  const fingerprint = xaUxdSelfFingerprint();
  const lfd = unixListen(sockPath);
  if ((lfd === null)) {
    throw new Error(("unix-listen failed: " + sockPath));
  } else {
    return xaUxdLoopAir(lfd, sockPath, fingerprint);
  }
}

/** Format a non-negative integer as a Lean 4 `Nat` literal (defaulting invalid values to `999` to fail closed). */
export function xaLeanNat(n: unknown): unknown {
  if ((numberp(n) && (n >= 0n))) {
    return al_str(n);
  } else {
    return "999";
  }
}

/** Format a signed integer as a Lean 4 `Int` literal (parenthesizing negatives; invalid values emit out-of-range sentinel). */
export function xaLeanInt(n: unknown): unknown {
  if ((numberp(n) === null)) {
    return "18446744073709551616";
  } else if ((n < 0n)) {
    return xaCat3("(", al_str(n), ")");
  } else {
    return al_str(n);
  }
}

/** Emit a `.invalidOp` Lean 4 `RawEncCheck` record so unrecognized/unresolved IR opcodes fail verification closed. */
export function xaLeanPushInvalid(op: unknown, acc: unknown): unknown {
  return cons((".invalidOp " + xaLeanNat(op)), acc);
}

/** Emit a `.branchRel` Lean 4 `RawEncCheck` with the resolved 32-bit PC-relative displacement. */
export function xaLeanPushBr(op: unknown, lbl: unknown, nextva: unknown, tbl: unknown, acc: unknown): unknown {
  const dst = xaSbGetVal(lbl, tbl);
  if ((dst === null)) {
    return xaLeanPushInvalid(op, acc);
  } else {
    const rel = (dst - nextva);
    return cons(xaCat4(".branchRel ", xaLeanNat(op), " ", xaLeanInt(rel)), acc);
  }
}

/** Emit a `.branchRel8` Lean 4 `RawEncCheck` with the resolved 8-bit short-branch displacement. */
export function xaLeanPushBr8(op: unknown, lbl: unknown, nextva: unknown, tbl: unknown, acc: unknown): unknown {
  const dst = xaSbGetVal(lbl, tbl);
  if ((dst === null)) {
    return xaLeanPushInvalid(op, acc);
  } else {
    const rel = (dst - nextva);
    return cons(xaCat4(".branchRel8 ", xaLeanNat(op), " ", xaLeanInt(rel)), acc);
  }
}

/** Emit a `.regReg` Lean 4 `RawEncCheck` recording opcode and register operand indices. */
export function xaLeanPushRegreg(op: unknown, dst: unknown, src: unknown, acc: unknown): unknown {
  return cons(xaCat5(".regReg ", xaLeanNat(op), " ", xaLeanNat(dst), (" " + xaLeanNat(src))), acc);
}

/** Emit a `.regMem` Lean 4 `RawEncCheck` recording opcode, register, base register, and displacement. */
export function xaLeanPushRegmem(op: unknown, reg: unknown, base: unknown, disp: unknown, acc: unknown): unknown {
  const p1 = xaCat5(".regMem ", xaLeanNat(op), " ", xaLeanNat(reg), " ");
  return cons(xaCat4(p1, xaLeanNat(base), " ", xaLeanInt(disp)), acc);
}

/**
 * Emit a `.memImm32` Lean 4 `RawEncCheck` for a `mov qword [base+disp], imm32` store (opcode 142 `mov-mi64`, e.g. the
 * `-O2` GC slot-count stores and nil fills of `xa-gcd-rewrite`), recording base register, displacement, and immediate.
 */
export function xaLeanPushMemimm(op: unknown, base: unknown, disp: unknown, imm: unknown, acc: unknown): unknown {
  const p1 = xaCat5(".memImm32 ", xaLeanNat(op), " ", xaLeanNat(base), " ");
  return cons(xaCat4(p1, xaLeanInt(disp), " ", xaLeanInt(imm)), acc);
}

/** Emit a `.sibOp` Lean 4 `RawEncCheck` recording opcode, register, base, index, scale, and displacement. */
export function xaLeanPushSib(op: unknown, reg: unknown, base: unknown, idx: unknown, scale: unknown, disp: unknown, acc: unknown): unknown {
  const p1 = xaCat5(".sibOp ", xaLeanNat(op), " ", xaLeanNat(reg), " ");
  const p2 = xaCat5(xaLeanNat(base), " ", xaLeanNat(idx), " ", xaLeanNat(scale));
  return cons(xaCat4(p1, p2, " ", xaLeanInt(disp)), acc);
}

/** Emit a `.vexOp` Lean 4 `RawEncCheck` recording a 3-register AVX/VEX opcode and operand register indices. */
export function xaLeanPushVex(op: unknown, dst: unknown, src1: unknown, src2: unknown, acc: unknown): unknown {
  const p1 = xaCat5(".vexOp ", xaLeanNat(op), " ", xaLeanNat(dst), " ");
  return cons(xaCat4(p1, xaLeanNat(src1), " ", xaLeanNat(src2)), acc);
}

/** Emit a `.vexImm` Lean 4 `RawEncCheck` recording a VEX opcode with an 8-bit immediate. */
export function xaLeanPushVeximm(op: unknown, dst: unknown, src: unknown, imm8: unknown, acc: unknown): unknown {
  const p1 = xaCat5(".vexImm ", xaLeanNat(op), " ", xaLeanNat(dst), " ");
  return cons(xaCat4(p1, xaLeanNat(src), " ", xaLeanNat(imm8)), acc);
}

/** Emit a `.aluImm32` Lean 4 `RawEncCheck` recording an ALU/TLS immediate instruction. */
export function xaLeanPushAluimm(op: unknown, dst: unknown, imm: unknown, acc: unknown): unknown {
  const p1 = xaCat5(".aluImm32 ", xaLeanNat(op), " ", xaLeanNat(dst), " ");
  return cons((p1 + xaLeanInt(imm)), acc);
}

/** Emit a `.shiftImm` Lean 4 `RawEncCheck` recording a shift-by-immediate instruction. */
export function xaLeanPushShiftimm(op: unknown, dst: unknown, imm: unknown, acc: unknown): unknown {
  const p1 = xaCat5(".shiftImm ", xaLeanNat(op), " ", xaLeanNat(dst), " ");
  return cons((p1 + xaLeanInt(imm)), acc);
}

/** Emit a `.movImm64` Lean 4 `RawEncCheck` recording a 64-bit immediate move. */
export function xaLeanPushMovimm(dst: unknown, imm: unknown, acc: unknown): unknown {
  return cons(xaCat4(".movImm64 ", xaLeanNat(dst), " ", xaLeanInt(imm)), acc);
}

/**
 * Translate one x86-64 IR instruction at virtual address `va` into Lean 4 `RawEncCheck` encoding-bounds obligations
 * (`setcc r8` / `movzx r32, r8` / `bswap r32` as one-register `.regReg`; `lea` with base+index*2^scale+disp32 as `.sibOp`;
 * `vmovapd ymm, ymm` as a two-register `.vexOp`; `mov qword gs:[disp32], imm32` as a base-0 `.memImm32`).
 */
export function xaLeanInstChecks(ins: unknown, va: unknown, tbl: unknown, acc: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 0n:
    case 21n:
    case 46n:
    case 48n:
    case 49n:
    case 50n:
    case 51n:
    case 52n:
    case 53n:
    case 54n:
    case 55n:
    case 68n:
    case 75n:
    case 103n:
    case 104n:
    case 105n:
    case 243n:
    case 244n:
    {
      return acc;
    }
    case 191n:
    {
      if (((tail(ins) === null) ||
        ((tail(tail(ins)) === null) &&
          numberp(nth(1n, ins)) &&
          (!(f64p(nth(1n, ins)))) &&
          (nth(1n, ins) >= 0n) &&
          (nth(1n, ins) <= 31n)))) {
        return acc;
      } else {
        return xaLeanPushInvalid(191n, acc);
      }
    }
    case 47n:
    {
      if ((!(al_truthy(xaSbHasP(nth(1n, ins), tbl))))) {
        return xaLeanPushInvalid(47n, acc);
      } else {
        return acc;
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
    case 29n:
    case 30n:
    case 37n:
    case 56n:
    case 69n:
    case 78n:
    case 189n:
    case 139n:
    case 79n:
    case 80n:
    case 82n:
    case 83n:
    case 84n:
    case 85n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 91n:
    case 92n:
    case 93n:
    case 94n:
    case 99n:
    case 100n:
    case 101n:
    case 102n:
    case 116n:
    case 117n:
    case 118n:
    case 119n:
    case 132n:
    case 133n:
    case 152n:
    case 153n:
    case 154n:
    case 156n:
    case 158n:
    case 159n:
    case 160n:
    case 163n:
    case 168n:
    case 184n:
    case 185n:
    {
      return xaLeanPushRegreg(op, nth(1n, ins), nth(2n, ins), acc);
    }
    case 2n:
    case 14n:
    case 38n:
    case 81n:
    case 95n:
    case 97n:
    case 106n:
    case 111n:
    case 114n:
    case 121n:
    case 126n:
    case 127n:
    case 134n:
    case 135n:
    case 143n:
    {
      return xaLeanPushRegmem(op, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 3n:
    case 39n:
    case 72n:
    case 73n:
    case 74n:
    case 96n:
    case 98n:
    case 107n:
    case 115n:
    case 122n:
    case 128n:
    case 136n:
    case 144n:
    case 151n:
    {
      return xaLeanPushRegmem(op, nth(3n, ins), nth(1n, ins), nth(2n, ins), acc);
    }
    case 4n:
    {
      return xaLeanPushMovimm(nth(1n, ins), nth(2n, ins), acc);
    }
    case 142n:
    {
      return xaLeanPushMemimm(142n, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 5n:
    {
      return xaLeanPushBr(5n, nth(2n, ins), (va + 6n), tbl, acc);
    }
    case 6n:
    {
      return xaLeanPushBr8(6n, nth(2n, ins), (va + 2n), tbl, acc);
    }
    case 7n:
    {
      return xaLeanPushBr(7n, nth(1n, ins), (va + 5n), tbl, acc);
    }
    case 8n:
    {
      return xaLeanPushBr8(8n, nth(1n, ins), (va + 2n), tbl, acc);
    }
    case 9n:
    {
      return xaLeanPushBr(9n, nth(1n, ins), (va + 5n), tbl, acc);
    }
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 31n:
    case 32n:
    case 33n:
    case 70n:
    {
      return xaLeanPushAluimm(op, nth(1n, ins), nth(2n, ins), acc);
    }
    case 15n:
    case 16n:
    {
      const a1 = xaLeanPushRegreg(op, nth(1n, ins), nth(1n, ins), acc);
      return xaLeanPushBr(op, nth(2n, ins), (va + 7n), tbl, a1);
    }
    case 17n:
    {
      const a1 = xaLeanPushRegreg(17n, nth(2n, ins), nth(2n, ins), acc);
      return xaLeanPushBr(17n, nth(1n, ins), (va + 7n), tbl, a1);
    }
    case 18n:
    case 19n:
    case 57n:
    case 58n:
    case 59n:
    case 60n:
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
    {
      return xaLeanPushRegreg(op, nth(1n, ins), nth(1n, ins), acc);
    }
    case 20n:
    {
      return xaLeanPushAluimm(20n, 0n, nth(1n, ins), acc);
    }
    case 34n:
    case 35n:
    case 36n:
    case 137n:
    case 183n:
    {
      return xaLeanPushShiftimm(op, nth(1n, ins), nth(2n, ins), acc);
    }
    case 40n:
    {
      return xaLeanPushSib(40n, nth(1n, ins), nth(2n, ins), nth(3n, ins), 0n, xaIdxDisp(ins), acc);
    }
    case 41n:
    {
      return xaLeanPushSib(41n, nth(3n, ins), nth(1n, ins), nth(2n, ins), 0n, xaIdxDisp(ins), acc);
    }
    case 42n:
    {
      return xaLeanPushSib(42n, nth(1n, ins), nth(2n, ins), nth(3n, ins), 2n, xaIdxDisp(ins), acc);
    }
    case 120n:
    {
      return xaLeanPushSib(120n, nth(1n, ins), nth(2n, ins), nth(3n, ins), 2n, xaIdxDisp(ins), acc);
    }
    case 43n:
    {
      return xaLeanPushSib(43n, nth(3n, ins), nth(1n, ins), nth(2n, ins), 2n, xaIdxDisp(ins), acc);
    }
    case 44n:
    {
      return xaLeanPushSib(44n, nth(1n, ins), nth(2n, ins), nth(3n, ins), 3n, xaIdxDisp(ins), acc);
    }
    case 45n:
    {
      return xaLeanPushSib(45n, nth(3n, ins), nth(1n, ins), nth(2n, ins), 3n, xaIdxDisp(ins), acc);
    }
    case 187n:
    {
      return xaLeanPushSib(187n, nth(1n, ins), nth(2n, ins), nth(3n, ins), 0n, xaIdxDisp(ins), acc);
    }
    case 188n:
    {
      return xaLeanPushSib(188n, nth(3n, ins), nth(1n, ins), nth(2n, ins), 0n, xaIdxDisp(ins), acc);
    }
    case 196n:
    case 197n:
    {
      return xaLeanPushSib(op, nth(1n, ins), nth(2n, ins), nth(3n, ins), nth(5n, ins), nth(4n, ins), acc);
    }
    case 210n:
    case 211n:
    {
      if ((!(numberp(nth(6n, ins)) &&
        (!(f64p(nth(6n, ins)))) &&
        (nth(6n, ins) >= 0n) &&
        (nth(6n, ins) <= 3n)))) {
        return xaLeanPushInvalid(op, acc);
      } else if ((op === 210n)) {
        return xaLeanPushSib(210n, nth(1n, ins), nth(2n, ins), nth(3n, ins), nth(5n, ins), nth(4n, ins), acc);
      } else {
        return xaLeanPushSib(211n, nth(3n, ins), nth(1n, ins), nth(2n, ins), nth(5n, ins), nth(4n, ins), acc);
      }
    }
    case 190n:
    {
      if (al_truthy(xaBeX64RmwAluP(nth(5n, ins)))) {
        return xaLeanPushSib(190n, nth(3n, ins), nth(1n, ins), nth(2n, ins), 0n, nth(4n, ins), acc);
      } else {
        return xaLeanPushInvalid(190n, acc);
      }
    }
    case 71n:
    {
      return xaLeanPushAluimm(71n, nth(2n, ins), nth(1n, ins), acc);
    }
    case 76n:
    case 145n:
    {
      return xaLeanPushRegreg(op, nth(2n, ins), nth(3n, ins), acc);
    }
    case 148n:
    {
      return xaLeanPushSib(148n, nth(1n, ins), nth(2n, ins), nth(3n, ins), nth(4n, ins), nth(5n, ins), acc);
    }
    case 77n:
    {
      const a1 = xaLeanPushRegreg(77n, nth(1n, ins), nth(2n, ins), acc);
      return xaLeanPushAluimm(77n, nth(1n, ins), nth(3n, ins), a1);
    }
    case 108n:
    case 109n:
    case 110n:
    case 113n:
    case 123n:
    case 124n:
    case 125n:
    case 129n:
    case 130n:
    case 131n:
    case 161n:
    case 162n:
    case 212n:
    case 213n:
    {
      return xaLeanPushVex(op, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 112n:
    case 155n:
    case 157n:
    case 262n:
    {
      return xaLeanPushVeximm(op, nth(1n, ins), nth(2n, ins), nth(3n, ins), acc);
    }
    case 164n:
    case 214n:
    {
      return xaLeanPushVex(op, nth(1n, ins), nth(2n, ins), nth(2n, ins), acc);
    }
    case 140n:
    {
      return xaLeanPushRegreg(140n, nth(2n, ins), nth(2n, ins), acc);
    }
    case 141n:
    {
      return xaLeanPushRegreg(141n, nth(1n, ins), nth(1n, ins), acc);
    }
    case 150n:
    {
      return xaLeanPushMemimm(150n, 0n, nth(1n, ins), nth(2n, ins), acc);
    }
    default:
    {
      return xaLeanPushInvalid(op, acc);
    }
  }
}

/** Walk relaxed IR instructions tracking byte offsets to accumulate Lean 4 `RawEncCheck` items. */
export function xaLeanCollectIrRaw(insts: unknown, pos: unknown, vbase: unknown, tbl: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    const sz = xaInstSize(ins, pos);
    const va = al_wrap((vbase + pos));
    const nacc = xaLeanInstChecks(ins, va, tbl, acc);
    return xaLeanCollectIrRaw(tail(insts), al_wrap((pos + sz)), vbase, tbl, nacc);
  }
}

/** Collect Lean 4 `RawEncCheck` items for VEX/SIMD, SHA-NI, SIB, and extended runtime instructions emitted by the shared runtime. */
export function xaLeanCollectRtVexLoop(insts: unknown, pos: unknown, vbase: unknown, tbl: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    const sz = xaInstSize(ins, pos);
    const op = head(ins);
    if ((((op >= 106n) && (op <= 135n)) ||
      (op === 142n) ||
      ((op >= 151n) && (op <= 163n)) ||
      ((op >= 40n) && (op <= 45n)) ||
      (op === 187n) ||
      (op === 188n) ||
      (op === 190n) ||
      (op === 196n) ||
      (op === 197n) ||
      (op === 210n) ||
      (op === 211n))) {
      const va = al_wrap((vbase + pos));
      const nacc = xaLeanInstChecks(ins, va, tbl, acc);
      return xaLeanCollectRtVexLoop(tail(insts), al_wrap((pos + sz)), vbase, tbl, nacc);
    } else {
      return xaLeanCollectRtVexLoop(tail(insts), al_wrap((pos + sz)), vbase, tbl, acc);
    }
  }
}

/** Format a non-empty list of Lean 4 check terms as an indented `[ ... ]` list literal. */
export function xaLeanFmtItemsLoop(items: unknown, first: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return xaJoinRev(cons("  ]\n", acc));
  } else {
    const pfx = (al_truthy(first) ? "  [ " : "  , ");
    return xaLeanFmtItemsLoop(tail(items), null, cons(xaCat3(pfx, head(items), "\n"), acc));
  }
}

/** Format a list of Lean 4 `RawEncCheck` terms (or `[]` when empty). */
export function xaLeanFmtChecks(items: unknown): unknown {
  if ((items === null)) {
    return "  []\n";
  } else {
    return xaLeanFmtItemsLoop(items, true, null);
  }
}

/** Wrap collected `RawEncCheck` items into a complete Lean 4 file proving `verifyRawIRStream` and `allRawEncBoundsOK`. */
export function xaLeanFormatLiveIr(items: unknown): unknown {
  const hdr = "import alien_compiler_proofs\nopen AlienCompilerProofs\n\nnamespace AlienLiveIR\n\nset_option maxRecDepth 65536\nset_option maxHeartbeats 4000000\n\ndef liveIRChecks : List RawEncCheck :=\n";
  const body = xaLeanFmtChecks(items);
  const ftr = "\ntheorem live_ir_encoding_valid :\n    verifyRawIRStream liveIRChecks = true /\\\n    allRawEncBoundsOK liveIRChecks := by\n  have h : verifyRawIRStream liveIRChecks = true := by decide\n  exact And.intro h (verifyRawIRStream_sound liveIRChecks h)\n\n#print axioms live_ir_encoding_valid\n\nend AlienLiveIR\n";
  return xaCat3(hdr, body, ftr);
}

/** Escape backslashes, quotes, and control characters when serializing IR string operands to S-expressions. */
export function xaIrSexpEscLoop(s: unknown, i: unknown, start: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    if ((acc === null)) {
      return xaCat3("\"", s, "\"");
    } else {
      const tail_2 = ((start < n) ? cons(al_sub(s, start, n), acc) : acc);
      return xaJoinRev(cons("\"", tail_2));
    }
  } else {
    const c = al_at(s, i);
    const esc = (() => {
      switch (c) {
        case 92n:
        {
          return "\\\\";
        }
        case 34n:
        {
          return "\\\"";
        }
        case 10n:
        {
          return "\\n";
        }
        case 13n:
        {
          return "\\r";
        }
        case 9n:
        {
          return "\\t";
        }
        default:
        {
          return null;
        }
      }
    })();
    if ((esc === null)) {
      return xaIrSexpEscLoop(s, al_wrap((i + 1n)), start, n, acc);
    } else {
      const a1 = ((acc === null) ? cons("\"", acc) : acc);
      const a2 = ((start < i) ? cons(al_sub(s, start, i), a1) : a1);
      return xaIrSexpEscLoop(s, al_wrap((i + 1n)), al_wrap((i + 1n)), n, cons(esc, a2));
    }
  }
}

/** Serialize a string as a double-quoted escaped S-expression literal. */
export function xaIrSexpEsc(s: unknown): unknown {
  return xaIrSexpEscLoop(s, 0n, 0n, al_len(s), null);
}

/** Format a single IR instruction argument (number, string, bool, or symbol) as S-expression text. */
export function xaIrSexpArg(v: unknown): unknown {
  if (numberp(v)) {
    return al_str(v);
  } else if (stringp(v)) {
    return xaIrSexpEsc(v);
  } else if ((v === null)) {
    return "nil";
  } else if (al_eq(v, true)) {
    return "t";
  } else if (symbolp(v)) {
    return al_str(v);
  } else {
    return xaIrSexpEsc(al_str(v));
  }
}

/** Format remaining operands of an instruction with 4+ arguments into an S-expression line. */
export function xaIrSexpArgsLoop(args: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return xaJoinRev(cons(")\n", acc));
  } else {
    return xaIrSexpArgsLoop(tail(args), cons(xaIrSexpArg(head(args)), cons(" ", acc)));
  }
}

/** Format one IR instruction tuple as a single-line S-expression (summarizing opcode 48 ASCII blobs by byte length). */
export function xaIrSexpInst(ins: unknown): unknown {
  const op = head(ins);
  if ((op === 48n)) {
    const arg = nth(1n, ins);
    const n = (stringp(arg) ? al_len(arg) : (numberp(arg) ? arg : 0n));
    return xaCat3("(48 ", al_str(n), ")\n");
  } else {
    const args = tail(ins);
    if ((args === null)) {
      return xaCat3("(", al_str(op), ")\n");
    } else {
      const a0 = xaIrSexpArg(head(args));
      const r1 = tail(args);
      if ((r1 === null)) {
        return xaCat5("(", al_str(op), " ", a0, ")\n");
      } else {
        const a1 = xaIrSexpArg(head(r1));
        const r2 = tail(r1);
        if ((r2 === null)) {
          return xaCat4(xaCat4("(", al_str(op), " ", a0), " ", a1, ")\n");
        } else {
          const a2 = xaIrSexpArg(head(r2));
          const r3 = tail(r2);
          if ((r3 === null)) {
            return xaCat4(xaCat4("(", al_str(op), " ", a0), xaCat3(" ", a1, " "), a2, ")\n");
          } else {
            return xaIrSexpArgsLoop(args, cons(al_str(op), cons("(", null)));
          }
        }
      }
    }
  }
}

/** Serialize a list of IR instructions into an S-expression list body. */
export function xaIrSexpListLoop(insts: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return xaJoinRev(cons(")", acc));
  } else {
    return xaIrSexpListLoop(tail(insts), cons(xaIrSexpInst(head(insts)), acc));
  }
}

/** Serialize an IR instruction sequence as a parenthesized S-expression list. */
export function xaIrSexpList(insts: unknown): unknown {
  if ((insts === null)) {
    return "()";
  } else {
    return xaIrSexpListLoop(insts, cons("(\n", null));
  }
}

/** Assemble a raw code-IR instruction list directly into a minimal packed ELF64 binary (used by encoder/oracle tests). */
export function xaAssembleRawIrElf(codeinsts: unknown): unknown {
  return xaEmitElfPacked(codeinsts, null, 0n);
}

/** Emit GNU assembler (`.s`) text for a raw code-IR instruction list to `out-path`. */
/** @caps !fs-rw */
export function xaEmitRawIrGasTo(codeinsts: unknown, outPath: unknown): unknown {
  const txt = xaEmitGas(codeinsts, null, 0n);
  const _ = writeFile(outPath, txt);
  return "OK";
}

/** Return the byte length represented by one encoded assembler chunk (string, negative zero-fill, or packed word). */
export function xaEncChunkLen(ch: unknown): unknown {
  if (stringp(ch)) {
    return al_len(ch);
  } else if ((ch < 0n)) {
    return (0n - ch);
  } else {
    return (ch >> 56n);
  }
}

/** Sum the encoded byte lengths of all chunks produced for a single IR instruction. */
export function xaEncChunksLen(chs: unknown, acc: unknown): unknown {
  if ((chs === null)) {
    return acc;
  } else {
    return xaEncChunksLen(tail(chs), (acc + xaEncChunkLen(head(chs))));
  }
}

/** Verify every instruction's `xa-inst-size` prediction matches its actual `xa-enc-inst-raw` byte length and final `codeend`. */
export function xaCheckEncSizesLoop(insts: unknown, pos: unknown, codeend: unknown, tbl: unknown, idx: unknown): unknown {
  if ((insts === null)) {
    if ((!(al_equal(pos, codeend)))) {
      throw new Error(xaCat4("enc-size total mismatch: pos=", al_str(pos), " codeend=", al_str(codeend)));
    } else {
      return ("OK:" + al_str(idx));
    }
  } else {
    const ins = head(insts);
    const sz = xaInstSize(ins, pos);
    const va = (4194304n + pos);
    const chs = xaEncInstRaw(ins, va, tbl, null);
    const actual = xaEncChunksLen(chs, 0n);
    if ((!(al_equal(actual, sz)))) {
      throw new Error(xaCat5(
  xaCat4("enc-size mismatch at idx=", al_str(idx), " op=", al_str(head(ins))),
  " expected=",
  al_str(sz),
  " actual=",
  al_str(actual)
));
    } else {
      return xaCheckEncSizesLoop(tail(insts), (pos + sz), codeend, tbl, (idx + 1n));
    }
  }
}

/** Self-check that relaxation size predictions match exact emitted machine-code sizes for an IR sequence. */
export function xaCheckEncSizes(codeinsts: unknown): unknown {
  const ninsts = xaNormInsts(codeinsts);
  const codeoff = xaElfCodeOff();
  const rel = xaRelaxCodeChunk(ninsts, codeoff, 4194304n, null);
  const codeend = head(rel);
  const tbl1 = nth(1n, rel);
  const rcode = nth(2n, rel);
  return xaCheckEncSizesLoop(rcode, codeoff, codeend, tbl1, 0n);
}

/**
 * Hex texts of the x86-64 encodings of code-IR instructions `insts` laid out from address 0 (label alist `lbls`), one
 * per instruction: the encoder side of the linker length-decoder tiling self-test (tests/compiler/w13c_abi_entry_test).
 */
export function xaIrEncTileHex(insts: unknown, lbls: unknown): unknown {
  return xaIrEncTileLoop(insts, 0n, lbls, null);
}

/** Encoding loop of xa-ir-enc-tile-hex at address `pos`. */
export function xaIrEncTileLoop(insts: unknown, pos: unknown, lbls: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return reverse(acc);
  } else {
    const chs = reverse(xaEncInstRaw(head(insts), pos, lbls, null));
    return xaIrEncTileLoop(tail(insts), al_wrap((pos + xaEncChunksLen(chs, 0n))), lbls, cons(xaChunksToHexSafe(chs), acc));
  }
}

/** SHA-256 round constants. */
export function xaXifShaK(): unknown {
  return [
    1116352408n,
    1899447441n,
    3049323471n,
    3921009573n,
    961987163n,
    1508970993n,
    2453635748n,
    2870763221n,
    3624381080n,
    310598401n,
    607225278n,
    1426881987n,
    1925078388n,
    2162078206n,
    2614888103n,
    3248222580n,
    3835390401n,
    4022224774n,
    264347078n,
    604807628n,
    770255983n,
    1249150122n,
    1555081692n,
    1996064986n,
    2554220882n,
    2821834349n,
    2952996808n,
    3210313671n,
    3336571891n,
    3584528711n,
    113926993n,
    338241895n,
    666307205n,
    773529912n,
    1294757372n,
    1396182291n,
    1695183700n,
    1986661051n,
    2177026350n,
    2456956037n,
    2730485921n,
    2820302411n,
    3259730800n,
    3345764771n,
    3516065817n,
    3600352804n,
    4094571909n,
    275423344n,
    430227734n,
    506948616n,
    659060556n,
    883997877n,
    958139571n,
    1322822218n,
    1537002063n,
    1747873779n,
    1955562222n,
    2024104815n,
    2227730452n,
    2361852424n,
    2428436474n,
    2756734187n,
    3204031479n,
    3329325298n
  ];
}

/** 32-bit right rotation of `x` by `n`. */
export function xaXifRotr(x: unknown, n: unknown): unknown {
  return ((x >> (n & 63n)) | al_wrap(((x & al_wrap((al_wrap((1n << (n & 63n))) - 1n))) << (al_wrap((32n - n)) & 63n))));
}

/** Message bytes of string `s` (positions `i..`) consed in reverse onto `acc`. */
export function xaXifShaBytes(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaXifShaBytes(s, al_wrap((i + 1n)), n, cons(al_at(s, i), acc));
  }
}

/** `k` zero bytes consed onto `acc`. */
export function xaXifShaZeros(k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaXifShaZeros(al_wrap((k - 1n)), cons(0n, acc));
  }
}

/** Big-endian bytes of the 64-bit bit length `bits`, the last `k` of them consed onto `acc` (low byte first). */
export function xaXifShaLen(bits: unknown, k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaXifShaLen((bits >> 8n), al_wrap((k - 1n)), cons((bits & 255n), acc));
  }
}

/** Padded message of `s` as a byte vector (a multiple of 64 bytes). */
export function xaXifShaPad(s: unknown): unknown {
  const n = al_len(s);
  const r0 = cons(128n, xaXifShaBytes(s, 0n, n, null));
  const z = (al_wrap((56n - al_mod(al_wrap((n + 1n)), 64n))) & 63n);
  const r1 = xaXifShaZeros(z, r0);
  return xaAirListToVec(xaRevPrepend(r1, xaXifShaLen(al_wrap((n * 8n)), 8n, null)));
}

/** Message schedule word `t` of the block at byte offset `off`, from the reversed list `ws` of words `0..t-1`. */
export function xaXifShaW(m: unknown, off: unknown, t: unknown, ws: unknown): unknown {
  if ((t < 16n)) {
    return (al_wrap((al_vec_ref(m, al_wrap((off + al_wrap((4n * t))))) << 24n)) | (al_wrap((al_vec_ref(m, al_wrap((off + al_wrap((al_wrap((4n * t)) + 1n))))) << 16n)) | (al_wrap((al_vec_ref(m, al_wrap((off + al_wrap((al_wrap((4n * t)) + 2n))))) << 8n)) | al_vec_ref(m, al_wrap((off + al_wrap((al_wrap((4n * t)) + 3n))))))));
  } else {
    const w2 = nth(1n, ws);
    const w7 = nth(6n, ws);
    const w15 = nth(14n, ws);
    const w16 = nth(15n, ws);
    const s0 = (xaXifRotr(w15, 7n) ^ (xaXifRotr(w15, 18n) ^ (w15 >> 3n)));
    const s1 = (xaXifRotr(w2, 17n) ^ (xaXifRotr(w2, 19n) ^ (w2 >> 10n)));
    return (al_wrap((al_wrap((w16 + s0)) + al_wrap((w7 + s1)))) & 4294967295n);
  }
}

/** The 64 schedule words of the block at `off`, in reverse order. */
export function xaXifShaSched(m: unknown, off: unknown, t: unknown, ws: unknown): unknown {
  if ((t >= 64n)) {
    return ws;
  } else {
    return xaXifShaSched(m, off, al_wrap((t + 1n)), cons(xaXifShaW(m, off, t, ws), ws));
  }
}

/** Compression rounds `t..63` over the working state `st` (`(a b c d e f g h)`) with schedule vector `w`. */
export function xaXifShaRounds(st: unknown, w: unknown, t: unknown, k: unknown): unknown {
  if ((t >= 64n)) {
    return st;
  } else {
    const a = nth(0n, st);
    const b = nth(1n, st);
    const c = nth(2n, st);
    const d = nth(3n, st);
    const e = nth(4n, st);
    const f = nth(5n, st);
    const g = nth(6n, st);
    const h = nth(7n, st);
    const s1 = (xaXifRotr(e, 6n) ^ (xaXifRotr(e, 11n) ^ xaXifRotr(e, 25n)));
    const ch = ((e & f) ^ ((e ^ 4294967295n) & g));
    const t1 = (al_wrap((al_wrap((h + s1)) + al_wrap((ch + al_wrap((al_vec_ref(k, t) + al_vec_ref(w, t))))))) & 4294967295n);
    const s0 = (xaXifRotr(a, 2n) ^ (xaXifRotr(a, 13n) ^ xaXifRotr(a, 22n)));
    const mj = ((a & b) ^ ((a & c) ^ (b & c)));
    const t2 = (al_wrap((s0 + mj)) & 4294967295n);
    return xaXifShaRounds([(al_wrap((t1 + t2)) & 4294967295n), a, b, c, (al_wrap((d + t1)) & 4294967295n), e, f, g], w, al_wrap((t + 1n)), k);
  }
}

/** Pairwise 32-bit sums of state lists `xs` and `ys`. */
export function xaXifShaAdd(xs: unknown, ys: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaXifShaAdd(tail(xs), tail(ys), cons((al_wrap((head(xs) + head(ys))) & 4294967295n), acc));
  }
}

/** Hash state after the blocks of padded message `m` from byte offset `off`. */
export function xaXifShaBlocks(m: unknown, off: unknown, hs: unknown, k: unknown): unknown {
  if ((off >= al_len(m))) {
    return hs;
  } else {
    const w = xaAirListToVec(reverse(xaXifShaSched(m, off, 0n, null)));
    return xaXifShaBlocks(m, al_wrap((off + 64n)), xaXifShaAdd(hs, xaXifShaRounds(hs, w, 0n, k), null), k);
  }
}

/** Eight lowercase hex digits of the 32-bit word `x`, consed onto `acc` for xa-join-rev. */
export function xaXifShaHex8(x: unknown, i: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    return xaXifShaHex8(x, al_wrap((i - 1n)), cons(
      al_sub("0123456789abcdef", ((x >> (al_wrap((4n * i)) & 63n)) & 15n), al_wrap((((x >> (al_wrap((4n * i)) & 63n)) & 15n) + 1n))),
      acc
    ));
  }
}

/** Lowercase hex SHA-256 digest of the byte string `s`. */
export function xaXifSha256Hex(s: unknown): unknown {
  const hs = xaXifShaBlocks(xaXifShaPad(s), 0n, [
    1779033703n,
    3144134277n,
    1013904242n,
    2773480762n,
    1359893119n,
    2600822924n,
    528734635n,
    1541459225n
  ], xaXifShaK());
  return xaJoinRev(xaXifShaHexLoop(hs, null));
}

/** Hex digits of every state word of `hs`, consed in order for xa-join-rev. */
export function xaXifShaHexLoop(hs: unknown, acc: unknown): unknown {
  if ((hs === null)) {
    return acc;
  } else {
    return xaXifShaHexLoop(tail(hs), xaXifShaHex8(head(hs), 7n, acc));
  }
}

/** True for one record field `(key ...)` whose key is `k`. */
export function xaXifAbiFieldP(f: unknown, k: unknown): unknown {
  return (pairp(f) && (symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), k)));
}

/** Field `(k ...)` of `abi-entry` record `m`, else nil. */
export function xaXifAbiField(m: unknown, k: unknown): unknown {
  if ((!pairp(m))) {
    return null;
  } else if (al_truthy(xaXifAbiFieldP(head(m), k))) {
    return head(m);
  } else {
    return xaXifAbiField(tail(m), k);
  }
}

/** True for an `(abi-entry ...)` record form. */
export function xaXifAbiEntryP(m: unknown): unknown {
  return (pairp(m) && (symbolp(head(m)) && al_equal(stringDowncase(al_str(head(m))), "abi-entry")));
}

/** Record fields of `m` (after the head and the two names) without the `obj` field. */
export function xaXifAbiNoObj(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaXifAbiFieldP(head(fs), "obj"))) {
    return xaXifAbiNoObj(tail(fs), acc);
  } else {
    return xaXifAbiNoObj(tail(fs), cons(head(fs), acc));
  }
}

/**
 * `<h16>` of `abi-entry` record `m`: the first 16 hex digits of the SHA-256 of its canonical text without the
 * worker symbol and the `obj` field.
 */
export function xaXifAbiEntryH16(m: unknown): unknown {
  return al_sub((xaXifSha256Hex(xaStdFormatSexp(cons(sym("abi-entry"), cons(nth(1n, m), xaXifAbiNoObj(tail(tail(tail(m))), null)))))), 0n, 16n);
}

/** Hidden global alias `__air_w_<h16>_<name>` of `abi-entry` record `m`. */
export function xaXifAbiEntryWsym(m: unknown): unknown {
  return ("__air_w_" + (xaXifAbiEntryH16(m) + ("_" + nth(1n, m))));
}

/**
 * Record of a finalized worker of `name` in provider module `prov`: its kind, ordered parameter and result reps,
 * dropped guards `(I FACT)`, the importer-visible target triple and semantic options, and the provider object hash.
 */
export function xaXifAbiEntryMk(name: unknown, prov: unknown, kind: unknown, params: unknown, rets: unknown, dropped: unknown, target: unknown, opts: unknown, obj: unknown): unknown {
  const m0 = [
    sym("abi-entry"),
    name,
    "",
    [sym("abi"), 1n],
    [sym("provider"), prov],
    [sym("target"), target],
    [sym("opts"), opts],
    [sym("obj"), obj],
    [sym("worker-kind"), stringToSymbol(kind)],
    cons(sym("params"), params),
    cons(sym("rets"), rets),
    cons(sym("dropped-guards"), dropped)
  ];
  return cons(sym("abi-entry"), cons(name, cons(xaXifAbiEntryWsym(m0), tail(tail(tail(m0))))));
}

/** XIF1 metadata line of record `m`. */
export function xaXifAbiEntryLine(m: unknown): unknown {
  return ("M " + (xaXifEscLine(xaStdFormatSexp(m)) + "\n"));
}

/** True when every element of `xs` is a rep symbol (`val`, `i64`, `f64`). */
export function xaXifAbiRepsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((symbolp(head(xs)) &&
    al_truthy((() => {
      const r = al_str(head(xs));
      return (al_equal(r, "val") || (al_equal(r, "i64") || al_equal(r, "f64")));
    })()))) {
    return xaXifAbiRepsP(tail(xs));
  } else {
    return null;
  }
}

/** True when every element of `xs` is a dropped guard `(I FACT)` with a non-negative index. */
export function xaXifAbiGuardsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((pairp(head(xs)) && numberp(head(head(xs))) && (head(head(xs)) >= 0n) && pairp(tail(head(xs))))) {
    return xaXifAbiGuardsP(tail(xs));
  } else {
    return null;
  }
}

/** Count `(ngpr . nfp)` representations in rep list `rs`. */
export function xaXifAbiCntReps(rs: unknown, ng: unknown, nf: unknown): unknown {
  if ((rs === null)) {
    return cons(ng, nf);
  } else if (al_equal(al_str(head(rs)), "f64")) {
    return xaXifAbiCntReps(tail(rs), ng, al_wrap((nf + 1n)));
  } else {
    return xaXifAbiCntReps(tail(rs), al_wrap((ng + 1n)), nf);
  }
}

/** True when `(k, tgt, ps, rs)` satisfies target-aware worker-kind representation consistency. */
export function xaXifAbiWorkerKindOkP(k: unknown, tgt: unknown, ps: unknown, rs: unknown): unknown {
  const nrs = xaListLen(rs);
  const nps = xaListLen(ps);
  const rc = xaXifAbiCntReps(rs, 0n, 0n);
  const ng = head(rc);
  const nf = tail(rc);
  const win64 = (al_bool((stringFind(tgt, "windows", 0n) >= 0n)) || al_equal(tgt, "win64"));
  const x64 = (
    al_truthy(win64)
      ? win64
      : (
        al_bool((stringFind(tgt, "x86_64", 0n) >= 0n)) ||
        al_bool((stringFind(tgt, "x86-64", 0n) >= 0n))
      )
  );
  const mvOk = (
    al_bool((nrs >= 2n)) &&
    (
      al_bool((nrs <= 8n)) &&
      (
        (al_bool((!al_truthy(x64))) || al_bool((ng <= 4n))) &&
        (al_bool((!al_truthy(win64))) || al_bool((nf <= 6n)))
      )
    )
  );
  const v2Ok = (
    al_bool((!al_truthy(win64))) &&
    (al_bool((nps <= 32n)) && al_bool((tail(xaXifAbiCntReps(ps, 0n, 0n)) > 0n)))
  );
  if ((al_equal(k, "raw-f64") || al_equal(k, "raw-f64+unchecked"))) {
    return (
      al_bool((nrs === 1n)) &&
      (al_bool((tail(xaXifAbiCntReps(ps, 0n, 0n)) > 0n)) || al_bool((nf > 0n)))
    );
  } else if (al_equal(k, "unchecked")) {
    return al_bool((nrs === 1n));
  } else if ((al_equal(k, "raw-f64-v2") || al_equal(k, "raw-f64-v2+unchecked"))) {
    return ((nrs === 1n) ? v2Ok : null);
  } else if ((al_equal(k, "raw-mv") || al_equal(k, "raw-mv+unchecked"))) {
    return mvOk;
  } else if ((al_equal(k, "raw-f64-v2+raw-mv") || al_equal(k, "raw-f64-v2+raw-mv+unchecked"))) {
    return (al_truthy(mvOk) ? v2Ok : null);
  } else {
    return null;
  }
}

/**
 * True for a well-formed, current `abi-entry` record: ABI version 1, string names, a provider module, a 64-digit
 * `obj`, a known worker kind with target-consistent reps, dropped guards, and a worker symbol equal to the recomputed alias.
 */
export function xaXifAbiEntryValidP(m: unknown): unknown {
  const ab = xaXifAbiField(m, "abi");
  const pv = xaXifAbiField(m, "provider");
  const tg = xaXifAbiField(m, "target");
  const op = xaXifAbiField(m, "opts");
  const ob = xaXifAbiField(m, "obj");
  const wk = xaXifAbiField(m, "worker-kind");
  const ps = xaXifAbiField(m, "params");
  const rs = xaXifAbiField(m, "rets");
  const dg = xaXifAbiField(m, "dropped-guards");
  return (
    al_truthy(xaXifAbiEntryP(m))
      ? (
        al_truthy(xaProperListP(m))
          ? (
            stringp(nth(1n, m))
              ? (
                stringp(nth(2n, m))
                  ? (
                    pairp(ab)
                      ? (
                        al_equal(nth(1n, ab), 1n)
                          ? (
                            pairp(pv)
                              ? (
                                stringp(nth(1n, pv))
                                  ? (
                                    (al_len(nth(1n, pv)) > 0n)
                                      ? (
                                        pairp(tg)
                                          ? (
                                            stringp(nth(1n, tg))
                                              ? (
                                                pairp(op)
                                                  ? (
                                                    stringp(nth(1n, op))
                                                      ? (
                                                        pairp(ob)
                                                          ? (
                                                            stringp(nth(1n, ob))
                                                              ? (
                                                                (al_len(nth(1n, ob)) === 64n)
                                                                  ? (
                                                                    pairp(ps)
                                                                      ? (
                                                                        al_truthy(xaXifAbiRepsP(tail(ps)))
                                                                          ? (
                                                                            pairp(rs)
                                                                              ? (
                                                                                al_truthy(xaXifAbiRepsP(tail(rs)))
                                                                                  ? (
                                                                                    pairp(dg)
                                                                                      ? (
                                                                                        al_truthy(xaXifAbiGuardsP(tail(dg)))
                                                                                          ? (
                                                                                            pairp(wk)
                                                                                              ? (
                                                                                                pairp(tail(wk))
                                                                                                  ? (
                                                                                                    (tail(tail(wk)) === null)
                                                                                                      ? (
                                                                                                        symbolp(nth(1n, wk))
                                                                                                          ? (
                                                                                                            al_truthy(xaXifAbiWorkerKindOkP(al_str(nth(1n, wk)), nth(1n, tg), tail(ps), tail(rs)))
                                                                                                              ? al_equal(nth(2n, m), xaXifAbiEntryWsym(m))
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
}

/** True for an interface item `(xif-meta (abi-entry ...))`. */
export function xaXifAbiItemP(it: unknown): unknown {
  return (
    al_truthy(xaXifItemKindP(it, "xif-meta"))
      ? (pairp(tail(it)) ? xaXifAbiEntryP(nth(1n, it)) : null)
      : null
  );
}

/**
 * Items `items` without every stale `abi-entry` record (malformed, another ABI version, or a worker symbol that no
 * longer matches the record), consed in order onto `acc`.
 */
export function xaXifAbiEntryStaleLoop(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else if ((al_truthy(xaXifAbiItemP(head(items))) &&
    (!(al_truthy(xaXifAbiEntryValidP(nth(1n, head(items)))))))) {
    return xaXifAbiEntryStaleLoop(tail(items), acc);
  } else {
    return xaXifAbiEntryStaleLoop(tail(items), cons(head(items), acc));
  }
}

/**
 * Interface items of an XAO unit without its stale XIF1 `abi-entry` records, so a rebuilt importer never depends on a
 * stale record and calls the checked entry; items without any record come back unchanged (`eq`).
 */
export function xaXifAbiEntryStaleItems(items: unknown): unknown {
  if (al_truthy(xaXifAbiAnyP(items))) {
    return xaXifAbiEntryStaleLoop(items, null);
  } else {
    return items;
  }
}

/** True when some item of `items` is an `abi-entry` record. */
export function xaXifAbiAnyP(items: unknown): unknown {
  if ((items === null)) {
    return null;
  } else if (al_truthy(xaXifAbiItemP(head(items)))) {
    return true;
  } else {
    return xaXifAbiAnyP(tail(items));
  }
}

/**
 * XIF1 `abi-entry` self-test: SHA-256 known answers (empty, `abc`, the 56-byte two-block vector, 64 `a`s), a built
 * record validates and its alias carries the recomputed `<h16>` (independent of `obj`, dependent on the provider), tampered or foreign-version records are invalid,
 * and the stale filter drops exactly the invalid records. Returns the failing labels (nil when all pass).
 */
export function xaXifAbiEntrySelftest(): unknown {
  const obj = "0000000000000000000000000000000000000000000000000000000000000000";
  const r = xaXifAbiEntryMk("rows", "m1", "unchecked", [sym("val"), sym("val"), sym("val")], [sym("val")], [[0n, [sym("len-lin"), 1n, [1n, 1n]]]], "x86_64-linux", "o2", obj);
  const r2 = xaXifAbiEntryMk("rows", "m2", "unchecked", [sym("val"), sym("val"), sym("val")], [sym("val")], [[0n, [sym("len-lin"), 1n, [1n, 1n]]]], "x86_64-linux", "o2", obj);
  const badName = cons(sym("abi-entry"), cons("other", tail(tail(r))));
  const badAbi = xaXifAbiStSet(r, "abi", [sym("abi"), 2n]);
  const badW64V2 = xaXifAbiEntryMk("k", "m1", "raw-f64-v2", [sym("f64"), sym("f64")], [sym("f64")], null, "x86_64-pc-windows-msvc", "o2", obj);
  const badX64Mv = xaXifAbiEntryMk("k", "m1", "raw-mv", [sym("i64")], [sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64")], null, "x86_64-linux", "o2", obj);
  const badW64Mvf = xaXifAbiEntryMk("k", "m1", "raw-mv", [sym("f64")], [sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64")], null, "x86_64-pc-windows-msvc", "o2", obj);
  const wkStr0 = xaXifAbiStSet(r, "worker-kind", [sym("worker-kind"), "unchecked"]);
  const wkStr = cons(sym("abi-entry"), cons("rows", cons(xaXifAbiEntryWsym(wkStr0), tail(tail(tail(wkStr0))))));
  const wkExt0 = xaXifAbiStSet(r, "worker-kind", [sym("worker-kind"), sym("unchecked"), sym("extra")]);
  const wkExt = cons(sym("abi-entry"), cons("rows", cons(xaXifAbiEntryWsym(wkExt0), tail(tail(tail(wkExt0))))));
  const items = [
    [sym("xif-meta"), r],
    [sym("xif-sig"), "f", 1n, null],
    [sym("xif-meta"), badName],
    [sym("xif-meta"), badAbi]
  ];
  const cs = [
    cons(
      "sha-empty",
      al_equal(xaXifSha256Hex(""), "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855")
    ),
    cons(
      "sha-abc",
      al_equal(xaXifSha256Hex("abc"), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad")
    ),
    cons(
      "sha-2blk",
      al_equal(xaXifSha256Hex("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"), "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1")
    ),
    cons(
      "sha-64a",
      al_equal(xaXifSha256Hex("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"), "ffe054fe7ae0cb6dc65c3af9b61d5209f439851db43d0ba5997337df154668eb")
    ),
    cons("valid", xaXifAbiEntryValidP(r)),
    cons("alias", al_equal(nth(2n, r), ("__air_w_" + (xaXifAbiEntryH16(r) + "_rows")))),
    cons(
      "obj-free-h16",
      al_equal(xaXifAbiEntryH16(r), xaXifAbiEntryH16(xaXifAbiStSet(r, "obj", [sym("obj"), "1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f"])))
    ),
    cons(
      "provider-h16",
      (al_truthy(xaXifAbiEntryValidP(r2)) ? al_bool((!(al_equal(nth(2n, r), nth(2n, r2))))) : null)
    ),
    cons(
      "no-provider",
      al_bool((!(al_truthy(xaXifAbiEntryValidP(xaXifAbiStSet(r, "provider", [sym("provider"), ""]))))))
    ),
    cons("tampered", al_bool((!al_truthy(xaXifAbiEntryValidP(badName))))),
    cons("version", al_bool((!al_truthy(xaXifAbiEntryValidP(badAbi))))),
    cons("win64-v2", al_bool((!al_truthy(xaXifAbiEntryValidP(badW64V2))))),
    cons("x64-mv5g", al_bool((!al_truthy(xaXifAbiEntryValidP(badX64Mv))))),
    cons("win64-mv7f", al_bool((!al_truthy(xaXifAbiEntryValidP(badW64Mvf))))),
    cons("wk-str", al_bool((!al_truthy(xaXifAbiEntryValidP(wkStr))))),
    cons("wk-extra", al_bool((!al_truthy(xaXifAbiEntryValidP(wkExt))))),
    cons("stale", al_equal(xaXifAbiEntryStaleItems(items), [head(items), nth(1n, items)])),
    cons(
      "no-records-eq",
      (() => {
        const xs = [[sym("xif-sig"), "f", 1n, null]];
        return al_eq(xaXifAbiEntryStaleItems(xs), xs);
      })()
    )
  ];
  return xaXifAbiStFails(cs, null);
}

/** Record `m` with its field `k` replaced by `f`. */
export function xaXifAbiStSet(m: unknown, k: unknown, f: unknown): unknown {
  return cons(
    head(m),
    cons(nth(1n, m), cons(nth(2n, m), xaXifAbiStSetLoop(tail(tail(tail(m))), k, f, null)))
  );
}

/** Field replacement loop of xa-xif-abi-st-set. */
export function xaXifAbiStSetLoop(fs: unknown, k: unknown, f: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaXifAbiFieldP(head(fs), k))) {
    return xaXifAbiStSetLoop(tail(fs), k, f, cons(f, acc));
  } else {
    return xaXifAbiStSetLoop(tail(fs), k, f, cons(head(fs), acc));
  }
}

/** Labels of the failing `(label . ok)` cases of `cs`. */
export function xaXifAbiStFails(cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return reverse(acc);
  } else if (al_truthy(tail(head(cs)))) {
    return xaXifAbiStFails(tail(cs), acc);
  } else {
    return xaXifAbiStFails(tail(cs), cons(head(head(cs)), acc));
  }
}

/** Parse a non-negative decimal integer string into a fixnum (defaults to 0 on empty/non-digit input). */
export function xaXaoParseUidLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      return xaXaoParseUidLoop(s, al_wrap((i + 1n)), n, ((acc * 10n) + (c - 48n)));
    } else {
      return 0n;
    }
  }
}

/** Convert a unit-index string argument into its non-negative integer unit id. */
export function xaXaoParseUid(s: unknown): unknown {
  if ((stringp(s) && (al_len(s) > 0n))) {
    return xaXaoParseUidLoop(s, 0n, al_len(s), 0n);
  } else {
    return 0n;
  }
}

/** Tail-recursively walk a worklist of form lists to test whether any `(import ...)` declaration appears. */
export function xaXaoUnitHasImportStk(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((pairp(head(stk)) === null)) {
    return xaXaoUnitHasImportStk(tail(stk));
  } else {
    const f = head(head(stk));
    const rest = tail(head(stk));
    if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "import"))) {
      return true;
    } else if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "module") &&
      pairp(tail(f)))) {
      return xaXaoUnitHasImportStk(cons(tail(tail(f)), cons(rest, tail(stk))));
    } else {
      return xaXaoUnitHasImportStk(cons(rest, tail(stk)));
    }
  }
}

/** Check whether a unit's top-level or module-body forms contain any `(import ...)` declaration. */
export function xaXaoUnitHasImportP(forms: unknown): unknown {
  return xaXaoUnitHasImportStk([forms]);
}

/** Collect lowercase export names from `(export ...)` forms inside a module body into an AVL set. */
export function xaXaoModExportSet(body: unknown, acc: unknown): unknown {
  if ((pairp(body) === null)) {
    return acc;
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "export"))) {
      return xaXaoModExportSet(tail(body), xaXaoModExportSyms(tail(f), acc));
    } else {
      return xaXaoModExportSet(tail(body), acc);
    }
  }
}

/** Insert each symbol in an `(export ...)` tail into `acc`. */
export function xaXaoModExportSyms(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return acc;
  } else {
    const x = head(xs);
    return xaXaoModExportSyms(tail(xs), ((symbolp(x) && (!(x === null))) ? xaAvlPut(stringDowncase(al_str(x)), true, acc) : acc));
  }
}

/** Return true if any `defmacro` inside a module body is exported, malformed, reserved, nested, or macro-generating. */
export function xaXaoModBodyExpMacP(body: unknown, exps: unknown): unknown {
  if ((pairp(body) === null)) {
    return null;
  } else {
    const f = head(body);
    if (al_truthy(xaUmacFormIsDefmacroP(f))) {
      if (((xaProperListP(f) === null) || (xaListLen(f) < 4n) || (symbolp(nth(1n, f)) === null))) {
        return true;
      } else {
        const mnm = stringDowncase(al_str(nth(1n, f)));
        const allS = xaUmacAllSymsLoop([tail(tail(tail(f)))], null);
        if ((al_truthy(xaUmacReservedP(mnm)) ||
          (!(xaAvlGet(mnm, exps) === null)) ||
          al_truthy(xaXaoSymInListP("defmacro", allS)))) {
          return true;
        } else {
          return xaXaoModBodyExpMacP(tail(body), exps);
        }
      }
    } else if (al_truthy(xaUmacHasDefmacroP([f]))) {
      return true;
    } else {
      return xaXaoModBodyExpMacP(tail(body), exps);
    }
  }
}

/** Return true if `forms` contains any top-level, exported-module, nested, malformed, or macro-generating `defmacro`. */
export function xaXaoUnitHasExpMacP(forms: unknown): unknown {
  if ((pairp(forms) === null)) {
    return null;
  } else {
    const f = head(forms);
    if (al_truthy(xaUmacFormIsDefmacroP(f))) {
      return true;
    } else if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "module") &&
      pairp(tail(f)) &&
      symbolp(nth(1n, f)))) {
      const body = tail(tail(f));
      if (al_truthy(xaXaoModBodyExpMacP(body, xaXaoModExportSet(body, null)))) {
        return true;
      } else {
        return xaXaoUnitHasExpMacP(tail(forms));
      }
    } else if (al_truthy(xaUmacHasDefmacroP([f]))) {
      return true;
    } else {
      return xaXaoUnitHasExpMacP(tail(forms));
    }
  }
}

/** True only for non-overridable syntax/special forms that cannot be shadowed by top-level user definitions. */
export function xaXaoSpecialFormP(nm: unknown): unknown {
  return al_or(
    xaStrIn(
      nm,
      "t",
      "nil",
      "quote",
      "quasiquote",
      "unquote",
      "unquote-splicing",
      "if",
      "cond",
      "let",
      "let*",
      "progn"
    ),
    () => xaStrIn(nm, "begin", "and", "or", "not", "lambda", "case", "match", "bind", "values")
  );
}

/**
 * Collect top-level (non-module) public def/struct/data/type/defmacro names defined in a unit into a list of lowercase
 * strings; macro names let a sibling's macro-time use of this unit's macro force the full prelude.
 */
export function xaXaoCollectPubDefs(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    if ((acc === null)) {
      return null;
    } else {
      return xaAvlKeysStk([acc], null);
    }
  } else {
    const f = head(forms);
    if ((pairp(f) && al_truthy(xaProperListP(f)) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (((al_equal(hn, "def") || al_equal(hn, "defun")) && (!(xaDefHdrName(nth(1n, f)) === null)))) {
        return xaXaoCollectPubDefs(tail(forms), xaAvlPut(stringDowncase(al_str(xaDefHdrName(nth(1n, f)))), true, acc));
      } else if (((al_equal(hn, "struct") || al_equal(hn, "defstruct")) &&
        (symbolp(nth(1n, f)) || (pairp(nth(1n, f)) && symbolp(head(nth(1n, f))))))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Struct error");
        const sn = nth(0n, hinfo);
        const fields = xaMacStructFieldsInWith(f, null, xaStrListToAvl(nth(2n, hinfo), null));
        const __th_1 = xaAvlPut(
          ("@t:" + sn),
          true,
          xaAvlPut(sn, true, xaAvlPut(("make-" + sn), true, xaAvlPut((sn + "-p"), true, acc)))
        );
        const __th_2 = xaUmacAddStructOps(sn, fields, true, __th_1);
        return xaXaoCollectPubDefs(tail(forms), __th_2);
      } else if ((al_equal(hn, "data") &&
        (xaListLen(f) >= 3n) &&
        (symbolp(nth(1n, f)) || (pairp(nth(1n, f)) && symbolp(head(nth(1n, f))))))) {
        const tn = nth(0n, xaParseTypeHdr(nth(1n, f), "Data error"));
        const __th_1 = xaAvlPut(("@t:" + tn), true, xaAvlPut(tn, true, xaAvlPut((tn + "-p"), true, acc)));
        const __th_2 = xaUmacAddDataOps(tail(tail(f)), true, __th_1);
        const __th_3 = xaXaoAddDataTypeTags(tail(tail(f)), __th_2);
        return xaXaoCollectPubDefs(tail(forms), __th_3);
      } else if ((al_equal(hn, "type") &&
        al_equal(xaListLen(f), 3n) &&
        (symbolp(nth(1n, f)) || (pairp(nth(1n, f)) && symbolp(head(nth(1n, f))))))) {
        const tn = nth(0n, xaParseTypeHdr(nth(1n, f), "Type error"));
        return xaXaoCollectPubDefs(tail(forms), xaAvlPut(("@t:" + tn), true, xaAvlPut(tn, true, acc)));
      } else if ((al_equal(hn, "defmacro") && symbolp(nth(1n, f)))) {
        return xaXaoCollectPubDefs(tail(forms), xaAvlPut(stringDowncase(al_str(nth(1n, f))), true, acc));
      } else {
        return xaXaoCollectPubDefs(tail(forms), acc);
      }
    } else {
      return xaXaoCollectPubDefs(tail(forms), acc);
    }
  }
}

/** Record every non-local, non-special-form evaluated value/type reference from `todo` into AVL set `acc`. */
export function xaXaoCollectTodoExtRefs(todo: unknown, hmap: unknown, tmap: unknown, mmap: unknown, acc: unknown): unknown {
  if ((todo === null)) {
    return acc;
  } else {
    const it = head(todo);
    const nm = tail(it);
    const skip = (
      al_truthy(head(it))
        ? (
          (!(xaAvlGet(nm, tmap) === null))
            ? true
            : xaStrIn(
              nm,
              "i64",
              "f64",
              "bool",
              "str",
              "sym",
              "any",
              "vec",
              "list",
              "map",
              "pair",
              "pvec",
              "slice",
              "fn"
            )
        )
        : (
          (!(xaAvlGet(nm, hmap) === null))
            ? true
            : ((!(xaAvlGet(nm, mmap) === null)) ? true : xaXaoSpecialFormP(nm))
        )
    );
    return xaXaoCollectTodoExtRefs(tail(todo), hmap, tmap, mmap, (al_truthy(skip) ? acc : xaAvlPut(nm, true, acc)));
  }
}

/** Record all non-local evaluated and ADT/type-pattern references across a macro unit's reachable local helpers. */
export function xaXaoCollectHelpersExtRefs(helpers: unknown, hmap: unknown, tmap: unknown, mmap: unknown, acc: unknown): unknown {
  if ((helpers === null)) {
    if ((acc === null)) {
      return null;
    } else {
      return xaAvlKeysStk([acc], null);
    }
  } else {
    const hf = tail(head(helpers));
    const hhd = ((pairp(hf) && symbolp(head(hf))) ? stringDowncase(al_str(head(hf))) : "");
    const isDef = (
      al_equal(hhd, "def") ||
      (al_equal(hhd, "defun") || (al_equal(hhd, "def-") || al_equal(hhd, "defun-local")))
    );
    const hbody = (al_truthy(isDef) ? nth(4n, xaSplitDefunSig(tail(tail(tail(hf))))) : null);
    const hlex = (al_truthy(isDef) ? xaUmacBindPsAvl(nth(2n, hf), null) : null);
    const hsyms0 = (
      al_truthy(isDef)
        ? xaUmacTagValSyms(xaUmacScanEvalSyms(xaUmacPushLexList(hbody, hlex, null), null), null)
        : null
    );
    const hsyms = xaRevPrepend(xaXaoTaggedExtraSyms(hf, hmap), hsyms0);
    const acc1 = xaXaoCollectTodoExtRefs(hsyms, hmap, tmap, mmap, acc);
    const acc2 = (
      al_truthy(isDef)
        ? xaXaoPutTypeExtSyms(xaUmacAllSymsLoop([hbody], null), hmap, tmap, acc1)
        : acc1
    );
    return xaXaoCollectHelpersExtRefs(tail(helpers), hmap, tmap, mmap, acc2);
  }
}

/**
 * Extract one unit's cached prelude slice `(xao-unit-pre types mods has-exp-mac self-items need-full-pre pub-defs ext-refs)`
 * for incremental per-unit prelude assembly in `alien-link`.
 */
/** @caps !jit */
export function xaXaoUnitPreludeSlice(uforms: unknown, uidStr: unknown): unknown {
  const u0 = xaNormVecLits(uforms);
  const _chk1 = xaCheckNoInternalSymsOnly(u0);
  const _chk2 = xaModChkNestedModimp(u0);
  const _chk3 = xaUmacChkNoXamPreOnly(u0);
  const typesAvl = xaModPrescanTypes(u0, null);
  const types = (
    (typesAvl === null)
      ? null
      : xaXaoPreTypeEntries(xaAvlKeysStk([typesAvl], null), typesAvl, null)
  );
  const hasm = xaModHasFormsP(u0);
  const mods = (al_truthy(hasm) ? xaXaoModMetasToEntries(head(xaModUnitIface(u0, null)), null) : null);
  const pubDefs = xaXaoCollectPubDefs(u0, null);
  if ((xaUmacHasDefmacroP(u0) === null)) {
    return [[sym("xao-unit-pre"), types, mods, null, null, null, pubDefs, null]];
  } else if ((xaXaoUnitHasExpMacP(u0) === null)) {
    const pr = xaXaoPrivMacExtRefs(u0, typesAvl);
    return [[sym("xao-unit-pre"), types, mods, null, null, tail(pr), pubDefs, head(pr)]];
  } else if (al_truthy(xaXaoUnitHasImportP(u0))) {
    return [[sym("xao-unit-pre"), types, mods, true, null, true, pubDefs, null]];
  } else {
    const uid = xaXaoParseUid(uidStr);
    const p1 = xaXaoPass1Units([u0], uid, null, null, typesAvl, null);
    const p2 = xaXaoPass2Units(tail(p1), head(p1), null, null, null, null, cons(null, null), null);
    const tmacs0 = nth(0n, p2);
    const hmap = nth(1n, p2);
    const tmap = nth(2n, p2);
    const pubRaw = tail(nth(3n, p2));
    if ((tmacs0 === null)) {
      const pmr = (al_truthy(hasm) ? xaXaoPrivMacExtRefs(u0, typesAvl) : cons(null, null));
      return [[sym("xao-unit-pre"), types, mods, null, null, tail(pmr), pubDefs, head(pmr)]];
    } else if ((!(xaXaoMacgenSet(tmacs0, null) === null))) {
      return [[sym("xao-unit-pre"), types, mods, true, null, true, pubDefs, null]];
    } else {
      const pmr = (al_truthy(hasm) ? xaXaoPrivMacExtRefs(u0, typesAvl) : cons(null, null));
      const mmap0 = xaXaoIndexMacMap(tmacs0, null);
      const todo0 = xaXaoSeedMacSyms(tmacs0, hmap, tmap, null);
      const rr0 = xaXaoReachAllExt(
        todo0,
        hmap,
        tmap,
        mmap0,
        cons(null, null),
        cons(null, null),
        null,
        null,
        null,
        head(p1)
      );
      const helpers0 = head(rr0);
      const ext0 = xaXaoCollectMacTypeExtRefs(tmacs0, hmap, tmap, tail(rr0));
      const extRefs = xaAppendFast(xaXaoCollectHelpersExtRefs(helpers0, hmap, tmap, mmap0, ext0), head(pmr));
      const pal = xaXaoCollectPubAliases(helpers0, pubRaw, null, null);
      const items = xaXaoWrapPreItems(xaAppendFast(helpers0, tmacs0), null);
      if (al_truthy(tail(pmr))) {
        return [[sym("xao-unit-pre"), types, mods, true, null, true, pubDefs, null]];
      } else {
        return [[sym("xao-unit-pre"), types, mods, true, xaAppendFast(items, tail(pal)), null, pubDefs, extRefs]];
      }
    }
  }
}

