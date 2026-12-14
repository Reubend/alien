// [Alien pure view (ts) | 122 fns, 0 structs | 11 effectful]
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

/** Split a raw byte-string chunk in reverse code accumulator `cacc` into 1..6 byte packed fixnum chunks for `i64-vec`. */
// local
function xaParPackStr(s: unknown, pos: unknown, cacc: unknown, revIdx: unknown, pkFwd: unknown, relsFwd: unknown): unknown {
  if ((pos <= 0n)) {
    return xaParPackCacc(cacc, revIdx, pkFwd, relsFwd);
  } else {
    const k = ((pos >= 6n) ? 6n : pos);
    const lo = al_wrap((pos - k));
    const w = xaParPackStrWord(s, lo, pos, 0n, al_wrap((k << 56n)));
    return xaParPackStr(s, lo, cacc, al_wrap((revIdx + 1n)), cons(w, pkFwd), relsFwd);
  }
}

/** Pack a chunk's code accumulator into an `i64-vec` and indexed relocations (`!i64-vec` native, list fallback on Stage-0 VM). */
export function xaParPackCacc(cacc: unknown, revIdx: unknown, pkFwd: unknown, relsFwd: unknown): unknown {
  if (((revIdx === 0n) &&
    (pkFwd === null) &&
    (relsFwd === null) &&
    (!(al_eq(new Array(al_idx(0n)).fill(0n), new Array(al_idx(0n)).fill(0n)))))) {
    const total = xaParCountCacc(cacc, 0n);
    if ((total === 0n)) {
      return [0n, new Array(al_idx(0n)).fill(0n), null];
    } else {
      return xaParFillCacc(cacc, 0n, al_wrap((total - 1n)), new Array(al_idx(total)).fill(0n), null);
    }
  } else if ((cacc === null)) {
    return [revIdx, [...pkFwd], relsFwd];
  } else {
    const el = head(cacc);
    if (pairp(el)) {
      return xaParPackCacc(tail(cacc), al_wrap((revIdx + 1n)), cons(0n, pkFwd), cons(cons(revIdx, el), relsFwd));
    } else if (stringp(el)) {
      return xaParPackStr(el, al_len(el), tail(cacc), revIdx, pkFwd, relsFwd);
    } else {
      return xaParPackCacc(tail(cacc), al_wrap((revIdx + 1n)), cons(el, pkFwd), relsFwd);
    }
  }
}

/** Prepend `n` single-byte `nop` (0x90) instructions to 16-byte-align a parallel code chunk. */
export function xaPushNops(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaPushNops(al_wrap((n - 1n)), cons(xaPk1(144n), acc));
  }
}

/** Unpack a worker's packed `i64-vec` and shift its relocations by `chunk-vbase` back into the master code accumulator. */
export function xaParUnpackPvec(pvec: unknown, idx: unknown, plen: unknown, last: unknown, rels: unknown, chunkVbase: unknown, acc: unknown): unknown {
  if ((idx >= plen)) {
    return acc;
  } else if (((!(rels === null)) && (idx === al_wrap((last - head(head(rels))))))) {
    const el = tail(head(rels));
    const ref = cons(head(el), al_wrap((chunkVbase + tail(el))));
    return xaParUnpackPvec(pvec, al_wrap((idx + 1n)), plen, last, tail(rels), chunkVbase, cons(ref, acc));
  } else {
    return xaParUnpackPvec(pvec, al_wrap((idx + 1n)), plen, last, rels, chunkVbase, cons(al_vec_ref(pvec, idx), acc));
  }
}

/** Merge a worker's newly interned symbol/string/bignum entries into the master module intern table. */
export function xaParMergeInternMap(ord: unknown, tbl: unknown): unknown {
  if ((ord === null)) {
    return tbl;
  } else {
    const it = head(ord);
    if ((xaSbGet(tail(it), tbl) === null)) {
      return xaParMergeInternMap(tail(ord), xaSbPut(tail(it), head(it), tbl));
    } else {
      return xaParMergeInternMap(tail(ord), tbl);
    }
  }
}

/** Push all elements of a vector onto the pre-interning traversal stack. */
export function xaParPushVec(v: unknown, idx: unknown, acc: unknown): unknown {
  if ((idx < 0n)) {
    return acc;
  } else {
    return xaParPushVec(v, (idx - 1n), cons(al_at(v, idx), acc));
  }
}

/** Pre-intern a `case` datum (string, bignum, or non-keyword symbol) into the master module before forking parallel workers. */
export function xaParPreinternCaseKey(k: unknown, mod: unknown): unknown {
  if ((k === null)) {
    return mod;
  } else if (stringp(k)) {
    return tail(xaCmodInternStr(k, mod));
  } else if (numberp(k)) {
    if (al_truthy(xaFixnumFits(k))) {
      return mod;
    } else {
      return tail(xaCmodInternBig(al_str(k), mod));
    }
  } else if (symbolp(k)) {
    const low = stringDowncase(al_str(k));
    if ((al_eq(k, true) ||
      al_equal(low, "else") ||
      al_equal(low, "otherwise") ||
      al_equal(low, "default"))) {
      return mod;
    } else {
      return tail(xaCmodInternSym(low, mod));
    }
  } else {
    return mod;
  }
}

/** Pre-intern a list of `case` datums before parallel compilation. */
export function xaParPreinternCaseKeys(ks: unknown, mod: unknown): unknown {
  if ((pairp(ks) === null)) {
    return mod;
  } else {
    return xaParPreinternCaseKeys(tail(ks), xaParPreinternCaseKey(head(ks), mod));
  }
}

/** Pre-intern all datum keys of `case` clauses and push their clause bodies onto the pre-intern traversal stack. */
export function xaParPreinternCaseCls(cls: unknown, mod: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return cons(mod, stk);
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      const kh = head(cl);
      const m1 = (pairp(kh) ? xaParPreinternCaseKeys(kh, mod) : xaParPreinternCaseKey(kh, mod));
      return xaParPreinternCaseCls(tail(cls), m1, cons(tail(cl), stk));
    } else {
      return xaParPreinternCaseCls(tail(cls), mod, stk);
    }
  }
}

/**
 * Pre-intern one node directly along list spines, skipping symbol/fixnum heads with zero stack consing while
 * preserving exact left-to-right literal intern order.
 */
export function xaParPreinternNode(cur: unknown, rem: unknown, mod: unknown): unknown {
  if (pairp(cur)) {
    const hd = head(cur);
    const tl = tail(cur);
    if (al_eq(hd, sym("quote"))) {
      const m1 = (
        pairp(tl)
          ? (() => {
            const qv = head(tl);
            if (stringp(qv)) {
              return tail(xaCmodInternStr(qv, mod));
            } else if (numberp(qv)) {
              if (al_truthy(xaFixnumFits(qv))) {
                return mod;
              } else {
                return tail(xaCmodInternBig(al_str(qv), mod));
              }
            } else if ((symbolp(qv) && (!(qv === null)) && (!(al_eq(qv, true))))) {
              return tail(xaCmodInternSym(al_str(qv), mod));
            } else {
              return mod;
            }
          })()
          : mod
      );
      if ((rem === null)) {
        return m1;
      } else {
        return xaParPreinternNode(head(rem), tail(rem), m1);
      }
    } else if ((al_eq(hd, sym("case")) && pairp(tl))) {
      const pr = xaParPreinternCaseCls(tail(tl), mod, cons(head(tl), rem));
      return xaParPreinternLoop(tail(pr), head(pr));
    } else if (pairp(hd)) {
      return xaParPreinternNode(hd, ((tl === null) ? rem : cons(tl, rem)), mod);
    } else if ((symbolp(hd) || (hd === null))) {
      if ((!(tl === null))) {
        return xaParPreinternNode(tl, rem, mod);
      } else if ((rem === null)) {
        return mod;
      } else {
        return xaParPreinternNode(head(rem), tail(rem), mod);
      }
    } else if (stringp(hd)) {
      const m1 = tail(xaCmodInternStr(hd, mod));
      if ((!(tl === null))) {
        return xaParPreinternNode(tl, rem, m1);
      } else if ((rem === null)) {
        return m1;
      } else {
        return xaParPreinternNode(head(rem), tail(rem), m1);
      }
    } else if (numberp(hd)) {
      const m1 = (al_truthy(xaFixnumFits(hd)) ? mod : tail(xaCmodInternBig(al_str(hd), mod)));
      if ((!(tl === null))) {
        return xaParPreinternNode(tl, rem, m1);
      } else if ((rem === null)) {
        return m1;
      } else {
        return xaParPreinternNode(head(rem), tail(rem), m1);
      }
    } else if (vecp(hd)) {
      return xaParPreinternLoop(xaParPushVec(hd, (al_len(hd) - 1n), ((tl === null) ? rem : cons(tl, rem))), mod);
    } else if ((!(tl === null))) {
      return xaParPreinternNode(tl, rem, mod);
    } else if ((rem === null)) {
      return mod;
    } else {
      return xaParPreinternNode(head(rem), tail(rem), mod);
    }
  } else if (stringp(cur)) {
    const m1 = tail(xaCmodInternStr(cur, mod));
    if ((rem === null)) {
      return m1;
    } else {
      return xaParPreinternNode(head(rem), tail(rem), m1);
    }
  } else if (numberp(cur)) {
    const m1 = (al_truthy(xaFixnumFits(cur)) ? mod : tail(xaCmodInternBig(al_str(cur), mod)));
    if ((rem === null)) {
      return m1;
    } else {
      return xaParPreinternNode(head(rem), tail(rem), m1);
    }
  } else if (vecp(cur)) {
    return xaParPreinternLoop(xaParPushVec(cur, (al_len(cur) - 1n), rem), mod);
  } else if ((rem === null)) {
    return mod;
  } else {
    return xaParPreinternNode(head(rem), tail(rem), mod);
  }
}

/** Visit literals in source order so parallel workers share the same pre-assigned IDs. */
export function xaParPreinternLoop(stk: unknown, mod: unknown): unknown {
  if ((stk === null)) {
    return mod;
  } else {
    return xaParPreinternNode(head(stk), tail(stk), mod);
  }
}

/** Pre-intern literals across all module functions (including `--trace` wrappers) prior to 4-way parallel codegen. */
export function xaParPreinternDefuns(names: unknown, mod: unknown): unknown {
  if ((names === null)) {
    return mod;
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const tr = xaMaybeTraceFn(fname, nth(2n, frec), nth(3n, frec), mod);
    return xaParPreinternDefuns(tail(names), xaParPreinternLoop([tail(tr)], mod));
  }
}

/** Merge parallel worker chunk outputs in `[idx, end-idx)` (relocated code/vecs, labels, cold IR, interned literals, data) into the master module. */
export function xaParMergeChunksRange(resVec: unknown, idx: unknown, endIdx: unknown, mod1b: unknown, vbase: unknown, pos: unknown, gtbl: unknown, acc: unknown, cold: unknown, syms: unknown, symord: unknown, strs: unknown, strord: unknown, bigs: unknown, bigord: unknown, quos: unknown, data: unknown, keepVecP: unknown): unknown {
  if ((idx >= endIdx)) {
    const mod2 = xaCmodUpd(
      mod1b,
      _code,
      null,
      _cold,
      cold,
      _id,
      (xaCmodXcmid(mod1b) + ((endIdx + 1n) * 10000000n)),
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
    return cons(mod2, [pos, gtbl, acc]);
  } else {
    const cres = al_at(resVec, idx);
    const cpos = nth(0n, cres);
    const plen = nth(1n, cres);
    const pvec = nth(2n, cres);
    const rels = nth(3n, cres);
    const sdefs = nth(4n, cres);
    const cvbase = al_wrap((vbase + pos));
    const gtbl1 = xaRtBssBindLabels(sdefs, cvbase, gtbl);
    const acc1 = (
      al_truthy(keepVecP)
        ? ((plen === 0n) ? acc : cons([pvec, plen, rels, cvbase], acc))
        : xaParUnpackPvec(pvec, 0n, plen, al_wrap((plen - 1n)), rels, cvbase, acc)
    );
    const cold1 = xaAppendFast(nth(5n, cres), cold);
    const csyms = nth(6n, cres);
    const cstrs = nth(7n, cres);
    const cbigs = nth(8n, cres);
    const syms1 = xaParMergeInternMap(csyms, syms);
    const symord1 = xaAppendFast(csyms, symord);
    const strs1 = xaParMergeInternMap(cstrs, strs);
    const strord1 = xaAppendFast(cstrs, strord);
    const bigs1 = xaParMergeInternMap(cbigs, bigs);
    const bigord1 = xaAppendFast(cbigs, bigord);
    const quos1 = xaAppendFast(nth(9n, cres), quos);
    const data1 = xaAppendFast(nth(10n, cres), data);
    return xaParMergeChunksRange(resVec, al_wrap((idx + 1n)), endIdx, xaDwsMergeDbgCmod(mod1b, cres, 11n), vbase, al_wrap((pos + cpos)), gtbl1, acc1, cold1, syms1, symord1, strs1, strord1, bigs1, bigord1, quos1, data1, keepVecP);
  }
}

/** Merge all parallel worker chunk outputs in `res-vec` into the master module. */
export function xaParMergeChunksOpts(resVec: unknown, idx: unknown, mod1b: unknown, vbase: unknown, pos: unknown, gtbl: unknown, acc: unknown, cold: unknown, syms: unknown, symord: unknown, strs: unknown, strord: unknown, bigs: unknown, bigord: unknown, quos: unknown, data: unknown, keepVecP: unknown): unknown {
  return xaParMergeChunksRange(resVec, idx, al_len(resVec), mod1b, vbase, pos, gtbl, acc, cold, syms, symord, strs, strord, bigs, bigord, quos, data, keepVecP);
}

/** Whether `xa-o2-precheck-types-with` checks anything (it returns non-nil exactly then). */
export function xaO2PrecheckAppliesP(mod: unknown): unknown {
  return al_bool((!(al_truthy(xaCmodNoTypecheckP(mod)) || al_truthy(xaTypTableEmptyP(xaCmodTyptbl(mod))))));
}

/**
 * Run a deferred frontend type check: `(o2pre mod mres)` (the `-O2` declared-type precheck) or `(gtyp names funs tops
 * ft2 st0 msets wlim)` (the generic checker over the pre-strip bodies). Both only validate, raising on a type error, so
 * this returns `t`.
 */
export function xaAirRunDeferredChk(chk: unknown): unknown {
  if ((chk === null)) {
    return true;
  } else if (al_eq(head(chk), sym("o2pre"))) {
    const _m = xaO2PrecheckTypesWith(nth(1n, chk), nth(2n, chk));
    return true;
  } else {
    const _g = xaGtypCheckModLim(
      nth(1n, chk),
      nth(2n, chk),
      nth(3n, chk),
      nth(4n, chk),
      nth(5n, chk),
      nth(6n, chk),
      nth(7n, chk)
    );
    return true;
  }
}

/**
 * Type-check declared annotations on the un-rewritten module before `-O2` transforms can simplify expressions away,
 * reusing precomputed `mres-tbl` entries during fixparam inference.
 */
export function xaO2PrecheckTypesWith(mod: unknown, mresTbl: unknown): unknown {
  if ((al_truthy(xaCmodNoTypecheckP(mod)) || al_truthy(xaTypTableEmptyP(xaCmodTyptbl(mod))))) {
    return null;
  } else {
    return xaInferTypesModOpts(xaInferFixparamsWith(mod, mresTbl), true, null);
  }
}

/** Dispatch AArch64 W^X JIT compilation to the AIR AArch64 backend. */
/** @caps (!jit !io !try) */
export function xaCompileAirA64ToJit(forms: unknown, symalist: unknown, jitvbase: unknown): unknown {
  return xaBeA64CompileJit(forms, symalist, jitvbase);
}

/** Dispatch sandboxed AArch64 W^X JIT compilation to the AIR AArch64 backend. */
/** @caps !io */
export function xaCompileAirA64ToJitSandbox(forms0: unknown, symalist: unknown, jitvbase: unknown, caps: unknown): unknown {
  return xaBeA64CompileJitSandbox(forms0, symalist, jitvbase, caps);
}

/** Dispatch x86-64 W^X JIT compilation to the AIR x86-64 backend. */
/** @caps (!jit !io !try) */
export function xaCompileAirX64ToJit(forms: unknown, symalist: unknown, jitvbase: unknown): unknown {
  return xaBeX64CompileJit(forms, symalist, jitvbase);
}

/** Dispatch sandboxed x86-64 W^X JIT compilation to the AIR x86-64 backend. */
/** @caps !io */
export function xaCompileAirX64ToJitSandbox(forms0: unknown, symalist: unknown, jitvbase: unknown, caps: unknown): unknown {
  return xaBeX64CompileJitSandbox(forms0, symalist, jitvbase, caps);
}

/**
 * Find the JIT host's runtime architecture marker in its `rt_jit_symtab` alist: `air-a64` (AArch64 takes precedence
 * if both markers are present), `air-x64`, or nil when the table carries neither marker. `xa-jit-sym-skip` with the
 * marker lengths 13 and 17 (mask 139264) jumps between the only entries a marker name could match.
 */
export function xaJitHostKind(symalist: unknown, airX64P: unknown): unknown {
  const c = xaJitSymSkip(symalist, 139264n);
  if ((c === null)) {
    if (al_truthy(airX64P)) {
      return sym("air-x64");
    } else {
      return null;
    }
  } else if (al_equal(head(head(c)), "__xa_arch_a64")) {
    return sym("air-a64");
  } else if (al_equal(head(head(c)), "__xa_arch_x64_air")) {
    return xaJitHostKind(tail(c), true);
  } else {
    return xaJitHostKind(tail(c), airX64P);
  }
}

/**
 * Embedded-stdlib functions a demand-compiled `--jit-aln` unit keeps as roots: every hook the whole-program JIT
 * shake keeps (`xa-shake-mod`), the variadic `apply` proper-list guard, and the AIR builds' hook-mask roots
 * (`xa-air-std-roots`), since lowering may call them by label; a root the program does not define is ignored.
 */
export function xaJitAlnStdRoots(mod: unknown, uforms: unknown): unknown {
  const aot = xaAirStdRoots(null, xaAirNeededHookMask(uforms, null, null), xaCmodTraceFn(mod));
  return cons(
    "xa-std-proper-list-p",
    cons(
      "xa-std-parse-lisp",
      cons(
        "xa-std-format-sexp",
        cons("xa-std-format-program", cons("xa-std-sort-keys", cons("xa-std-f64-parse", aot)))
      )
    )
  );
}

/**
 * Restrict a fully checked JIT module to the functions reachable from `entry`, the top-level forms and the stdlib
 * roots (BFS over the call graph, as AIR builds shake); lowering and codegen then see only the kept functions.
 */
export function xaJitAlnDemandShake(mod: unknown, uforms: unknown, entry: unknown): unknown {
  const r0 = xaShakeSeedNames(xaJitAlnStdRoots(mod, uforms), xaCmodXcmfuns(mod), null, null);
  return xaShakeModFinish(mod, [entry], r0);
}

/**
 * True when the module declares an `extern-c` or `export-c` binding. The x86-64 JIT host links no FFI runtime, so such
 * a unit keeps the whole-program compile and fails exactly as it does, unreachable FFI calls included.
 */
export function xaJitAlnFfiP(mod: unknown): unknown {
  const ffi = xaCmodFfi(mod);
  return (pairp(ffi) && (al_bool((!(head(ffi) === null))) || al_bool((!(tail(ffi) === null)))));
}

/**
 * Scan instructions `i..n-1` of one AIR block: nil on a `call.ext`/`call.ext.raw` (an FFI call the JIT cannot link),
 * else `need` extended with the name of every `call.rt` runtime target.
 */
export function xaJitAlnScanInsts(insts: unknown, i: unknown, n: unknown, need: unknown): unknown {
  if ((i >= n)) {
    return need;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(ins);
    if ((al_equal(op, "call.ext") || al_equal(op, "call.ext.raw"))) {
      return null;
    } else if (al_equal(op, "call.rt")) {
      const a0 = head(xaAirInstArgs(ins));
      const nm = ((pairp(a0) && al_eq(head(a0), sym("imm-sym"))) ? nth(1n, a0) : null);
      return xaJitAlnScanInsts(insts, al_wrap((i + 1n)), n, ((stringp(nm) && (!need.has(nm))) ? mapPut(need, nm, true) : need));
    } else {
      return xaJitAlnScanInsts(insts, al_wrap((i + 1n)), n, need);
    }
  }
}

/** Scan blocks `i..n-1` of one AIR function with `xa-jit-aln-scan-insts` (nil stays nil). */
export function xaJitAlnScanBlks(blks: unknown, i: unknown, n: unknown, need: unknown): unknown {
  if ((need === null)) {
    return null;
  } else if ((i >= n)) {
    return need;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, i));
    return xaJitAlnScanBlks(blks, al_wrap((i + 1n)), n, xaJitAlnScanInsts(insts, 0n, xaAirVNinsts(insts), need));
  }
}

/** Scan every function of a lowered AIR module: the set of `call.rt` target names, or nil on an FFI call. */
export function xaJitAlnScanFns(fns: unknown, need: unknown): unknown {
  if ((need === null)) {
    return null;
  } else if ((fns === null)) {
    return need;
  } else {
    const blks = xaAirFnBlocks(head(fns));
    return xaJitAlnScanFns(tail(fns), xaJitAlnScanBlks(blks, 0n, xaAirVNblks(blks), need));
  }
}

/**
 * `vec` or `map` when quoted datum `qv` is a cons headed by the `__xa_vec_lit` / `__xa_map_lit` literal tag that
 * `xa-init-build-qval` decodes, else nil.
 */
export function xaJitAlnQtag(qv: unknown): unknown {
  if ((pairp(qv) && symbolp(head(qv)))) {
    const s = al_str(head(qv));
    if (al_equal(s, "__xa_vec_lit")) {
      return sym("vec");
    } else if (al_equal(s, "__xa_map_lit")) {
      return sym("map");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Push the elements of a quoted list spine and its tail onto `stk`, stopping like `xa-be-a64-q-list-split` at a cell headed
 * by a literal tag (the init builder decodes that tail as a vector or map literal).
 */
export function xaJitAlnQspine(xs: unknown, stk: unknown): unknown {
  if ((!pairp(xs))) {
    return cons(xs, stk);
  } else if ((!(xaJitAlnQtag(xs) === null))) {
    return cons(xs, stk);
  } else {
    return xaJitAlnQspine(tail(xs), cons(head(xs), stk));
  }
}

/**
 * Push the entries of a quoted map literal's pair list onto `stk`, or `bad` unless it is a proper list whose every
 * entry builds a cons (`rt_b_map_from_pairs` raises "Expected pair" at JIT init on anything else; conservative).
 */
export function xaJitAlnQmapEntries(pairs: unknown, stk: unknown): unknown {
  if ((pairs === null)) {
    return stk;
  } else if ((!pairp(pairs))) {
    return sym("bad");
  } else if (((!pairp(head(pairs))) || (!(xaJitAlnQtag(head(pairs)) === null)))) {
    return sym("bad");
  } else {
    return xaJitAlnQmapEntries(tail(pairs), cons(head(pairs), stk));
  }
}

/**
 * True when every quoted datum on `stk` (normalized as `xa-cmod-add-quote` receives it) builds at JIT init without
 * error: the atoms `xa-init-build-qval` accepts, proper `__xa_vec_lit` element lists, list spines and map literals
 * whose entries are conses. Anything else is reported unsafe.
 */
export function xaJitAlnQvOkP(stk: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const qv = head(stk);
    const rest = tail(stk);
    if (((qv === null) || numberp(qv) || stringp(qv) || symbolp(qv) || f64p(qv))) {
      return xaJitAlnQvOkP(rest);
    } else if ((!pairp(qv))) {
      return null;
    } else {
      switch (xaJitAlnQtag(qv)) {
        case sym("vec"):
        {
          if ((xaChkPlen(tail(qv), 0n) < 0n)) {
            return null;
          } else {
            return xaJitAlnQvOkP(xaAppendFast(tail(qv), rest));
          }
        }
        case sym("map"):
        {
          const s2 = xaJitAlnQmapEntries(tail(qv), rest);
          if (al_eq(s2, sym("bad"))) {
            return null;
          } else {
            return xaJitAlnQvOkP(s2);
          }
        }
        default:
        {
          return xaJitAlnQvOkP(xaJitAlnQspine(qv, rest));
        }
      }
    }
  }
}

/** True when elements `i..n-1` of a typed-vector data payload are all fixnums. */
export function xaJitAlnTvecLoop(v: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const x = al_vec_ref(v, i);
    return (numberp(x) ? xaFixnumFits(x) : null);
  })())) {
    return xaJitAlnTvecLoop(v, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/**
 * True when every data item of a lowered module (`(label kind payload)`) is one the x86-64 backend emits and the JIT
 * init builds without error: quoted pair/vector/map literals pass `xa-jit-aln-qv-ok-p`, typed-vector payloads are nil
 * or vectors of fixnums, and other kinds never fail.
 */
export function xaJitAlnDataOkP(items: unknown): unknown {
  if ((items === null)) {
    return true;
  } else {
    const it = head(items);
    const kind = nth(1n, it);
    const payload = nth(2n, it);
    const ok = ((al_equal(kind, "pair") || al_equal(kind, "vec") || al_equal(kind, "map")) ? xaJitAlnQvOkP([xaBeX64NormQval(payload)]) : ((al_equal(kind, "u8-vec") || al_equal(kind, "i32-vec") || al_equal(kind, "i64-vec")) ? (
      (payload === null)
        ? true
        : (vecp(payload) ? xaJitAlnTvecLoop(payload, 0n, al_len(payload)) : null)
    ) : true));
    if (al_truthy(ok)) {
      return xaJitAlnDataOkP(tail(items));
    } else {
      return null;
    }
  }
}

/**
 * True when the whole module, lowered for diagnostics, holds something whose codegen, linking or init could fail:
 * an FFI call, a `call.rt` target missing from the host JIT symbol table, or quoted/typed-vector data the init could
 * reject. Such a unit keeps the whole-program compile, so unreachable code fails exactly as it does there.
 */
export function xaJitAlnWholeP(hmod: unknown, symalist: unknown): unknown {
  const need = xaJitAlnScanFns(xaAirModFuncs(hmod), new Map());
  if ((need === null)) {
    return true;
  } else if ((!al_truthy(xaJitAlnDataOkP(xaAirModData(hmod))))) {
    return true;
  } else if ((al_len(need) === 0n)) {
    return null;
  } else {
    return al_bool((!(al_len(xaJitExtTable(symalist, need)) === al_len(need))));
  }
}

/**
 * Demand-driven x86-64 compile of the top-level `--jit-aln <file> --call <entry>` unit: every front-end, lowering,
 * codegen, link and init diagnostic of the whole program fires as in the whole-program compile (`xa-jit-aln-canon`).
 * After user macro expansion the overlapped pipeline (`xa-jit-aln-overlap`) runs; if it raises anything, the
 * backend's whole-program JIT front end and the canonical demand compile run instead, outside the trap, so every
 * error (and which error wins) is exactly the canonical one. User macros are pure (sandboxed expanders), so the
 * fallback may expand them again.
 */
/** @caps (!jit !io !try) */
export function xaJitAlnCompileX64(forms: unknown, symalist: unknown, jitvbase: unknown, entry: unknown): unknown {
  const upm = xaExpandUserMacrosPm(forms, null, null);
  const uforms = head(upm);
  const pm = tail(upm);
  const embed = al_or(xaFormsUseStdP([uforms]), () => xaAirRestApplyPlpP(uforms));
  const r = xaTry(
    (() => {
      return xaJitAlnOverlap(uforms, embed, symalist, jitvbase, entry, pm);
    })
  );
  if (al_equal(al_at(r, 0n), sym("ok"))) {
    return al_at(r, 1n);
  } else {
    const fr = xaBeX64JitFrontend(forms);
    return xaJitAlnCanon(head(fr), tail(fr), symalist, jitvbase, entry);
  }
}

/**
 * Function count from which `xa-jit-x64-from-cmod` fans its optimizer and codegen out over the worker pool
 * (`xa-air-opt-hl-fns`, `xa-be-x64-jit-compile-irs`). A parallel map nested in a pool task runs inline, so a module
 * this large compiles on the calling thread after the overlapped checks rather than inside one of their tasks (the
 * checks themselves, and the diagnostics lowering, are single-threaded).
 */
export function xaJitAlnParMin(): unknown {
  return 24n;
}

/**
 * W^X JIT entry the runtime looks up by name: compile user forms into a relocatable code/data payload at `jitvbase`
 * with the AIR backend matching the host runtime's architecture marker; raises when the host carries no marker.
 */
/** @caps (!jit !io !try) */
export function xaJitCompile(forms: unknown, symalist: unknown, jitvbase: unknown): unknown {
  switch (xaJitHostKind(symalist, null)) {
    case sym("air-a64"):
    {
      return xaBeA64CompileJit(forms, symalist, jitvbase);
    }
    case sym("air-x64"):
    {
      return xaJitX64Compile(forms, symalist, jitvbase);
    }
    default:
    {
      throw new Error("xa-jit-compile: the JIT host runtime carries no architecture marker");
    }
  }
}

/**
 * W^X JIT entry `rt_w2s_jit_cli_exec` alone calls (out of band, by export name) for the top-level
 * `--jit-aln <file> --call <entry>` unit; nested `xa-jit-call` compiles and source forms cannot reach it. The x86-64
 * backend compiles only what `entry` and the top-level forms reach (`xa-jit-aln-compile-x64`); AArch64 compiles the
 * whole program.
 */
/** @caps (!jit !io !try) */
export function xaJitCompileDemand(forms: unknown, symalist: unknown, jitvbase: unknown, entry: unknown): unknown {
  switch (xaJitHostKind(symalist, null)) {
    case sym("air-a64"):
    {
      return xaBeA64CompileJit(forms, symalist, jitvbase);
    }
    case sym("air-x64"):
    {
      if ((stringp(entry) && (al_len(entry) > 0n))) {
        return xaJitAlnCompileX64(forms, symalist, jitvbase, entry);
      } else {
        return xaJitX64Compile(forms, symalist, jitvbase);
      }
    }
    default:
    {
      throw new Error("xa-jit-compile: the JIT host runtime carries no architecture marker");
    }
  }
}

/**
 * Sandbox source shape/cost guard. Compilation runs before fuel applies and the compiler recurses over the
 * source shape, so hostile sources could (a) overflow the native stack of the host/daemon (nested ~10^5
 * deep, one list ~10^5 wide, or a few hundred wide levels whose pending cdr frames add up) or (b) burn
 * minutes of compile CPU in super-linear paths: n-ary + - * (quadratic desugaring, ~0.6 s at 1024 args),
 * nested lambdas (closure conversion ~cubic in the nesting depth, ~20 s at depth 250) and lambdas that
 * capture many variables (~0.14 ms per captured reference per enclosing lambda, ~10 s at 2000 x 24).
 * Iterative walk (explicit stack of (form depth lambda-ctx)); every list element sits one level below its
 * list (quoted data counts too). Limits: nesting depth 256, 2048 elements per list, 10000 list elements in
 * total, lambda nesting depth 24, sum over (+ - *) forms of (argument count)^2 <= 131072 (one 362-argument
 * form), and a lambda-capture budget of 1500 (every symbol element inside a lambda, call heads included --
 * captured variables can be called, `(v0) (v1) ...` --, counts once per enclosing lambda: an upper bound on
 * the captured references). Worst-case compile time at the limits is
 * ~0.5 s (many distinct quoted symbols dominate). The loop returns t or the error text.
 */
export function xaSbxPushKids(x: unknown, d: unknown, ld: unknown, inq: unknown, wlim: unknown, n: unknown, syms: unknown, stk: unknown): unknown {
  if (pairp(x)) {
    if ((n >= wlim)) {
      return "wide";
    } else {
      const stk1 = (pairp(head(x)) ? cons([head(x), d, ld, inq], stk) : stk);
      const syms1 = (symbolp(head(x)) ? (syms + 1n) : syms);
      return xaSbxPushKids(tail(x), d, ld, inq, wlim, (n + 1n), syms1, stk1);
    }
  } else {
    return [stk, n, syms];
  }
}

/** Check whether a list form's head is a symbol matching `nm` for sandbox source shape/cost guards. */
export function xaSbxHeadIs(form: unknown, nm: unknown): unknown {
  if (pairp(form)) {
    const hd = head(form);
    if (symbolp(hd)) {
      return al_equal(al_str(hd), nm);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Check whether a form is an n-ary `+`, `-`, or `*` expression subject to the quadratic argument budget. */
export function xaSbxArithHeadP(form: unknown): unknown {
  if (al_truthy(xaSbxHeadIs(form, "+"))) {
    return true;
  } else if (al_truthy(xaSbxHeadIs(form, "-"))) {
    return true;
  } else {
    return xaSbxHeadIs(form, "*");
  }
}

/** Return the canonical error message for sandbox sources exceeding nesting depth or list-element size limits. */
export function xaSbxMsgShape(): unknown {
  return "Sandbox source too large (list nesting > 256, > 2048 elements per list or > 10000 in total)";
}

/** Return the canonical error message for sandbox sources exceeding arithmetic, lambda-depth, or capture-budget limits. */
export function xaSbxMsgCost(): unknown {
  return "Sandbox source too expensive to compile (n-ary + - * argument budget, lambda nesting > 24 or lambda capture budget exceeded)";
}

/** Update total element count, quadratic arithmetic weight, and lambda-capture budget after expanding one list node. */
export function xaSbxStep(r: unknown, form: unknown, ld: unknown, tot: unknown, wtot: unknown, lw: unknown, maxd: unknown): unknown {
  const tot2 = (tot + nth(1n, r));
  if ((tot2 > 10000n)) {
    return xaSbxMsgShape();
  } else {
    const argc = (nth(1n, r) - 1n);
    const w2 = (al_truthy(xaSbxArithHeadP(form)) ? (wtot + (argc * argc)) : wtot);
    const lw2 = (lw + (ld * nth(2n, r)));
    if ((w2 > 131072n)) {
      return xaSbxMsgCost();
    } else if ((lw2 > 1500n)) {
      return xaSbxMsgCost();
    } else {
      return xaSbxDepthLoop(head(r), maxd, tot2, w2, lw2);
    }
  }
}

/** Iterative worklist checker enforcing nesting depth, list width, total size, lambda depth, and compile-cost budgets on sandbox input. */
export function xaSbxDepthLoop(stk: unknown, maxd: unknown, tot: unknown, wtot: unknown, lw: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const top = head(stk);
    const form = head(top);
    const d = nth(1n, top);
    const ld = (nth(2n, top) + (al_truthy(xaSbxHeadIs(form, "lambda")) ? 1n : 0n));
    const inq = al_or(nth(3n, top), () => xaSbxHeadIs(form, "quote"));
    if ((d > maxd)) {
      return xaSbxMsgShape();
    } else if ((ld > 24n)) {
      return xaSbxMsgCost();
    } else {
      const r = xaSbxPushKids(form, (d + 1n), ld, inq, (al_truthy(inq) ? 4096n : 2048n), 0n, 0n, tail(stk));
      if (stringp(r)) {
        return xaSbxMsgShape();
      } else {
        return xaSbxStep(r, form, ld, tot, wtot, lw, maxd);
      }
    }
  }
}

/** Validate sandbox source shape and compile-cost limits before running macro expansion or codegen. */
export function xaSbxCheckDepth(forms: unknown): unknown {
  const r = xaSbxDepthLoop([[forms, 0n, 0n, null]], 256n, 0n, 0n, 0n);
  if (stringp(r)) {
    throw new Error(r);
  } else {
    return true;
  }
}

/**
 * Sandbox JIT entry the runtime looks up by name: the hardened AIR sandbox compile (AST shape/cost limits, purity,
 * capability isolation, fuel checks, no defmacro) for the host runtime's architecture, routed like `xa-jit-compile`.
 */
/** @caps !io */
export function xaJitCompileSandbox(forms0: unknown, symalist: unknown, jitvbase: unknown, caps: unknown): unknown {
  switch (xaJitHostKind(symalist, null)) {
    case sym("air-a64"):
    {
      return xaBeA64CompileJitSandbox(forms0, symalist, jitvbase, caps);
    }
    case sym("air-x64"):
    {
      return xaBeX64CompileJitSandbox(forms0, symalist, jitvbase, caps);
    }
    default:
    {
      throw new Error("xa-jit-compile-sandbox: the JIT host runtime carries no architecture marker");
    }
  }
}

/**
 * The first cell of `symalist` (or nil) whose entry name is a string with length bit set in `lmask` (lengths of 60
 * and more always pass), see `xa-jit-sym-len-mask`. A call-free loop (one tag and one length test per entry, no string
 * comparison or hashing) that walks the ~1,170-entry runtime alist in registers; it takes `(car (car cell))` of every
 * cell it passes, so a malformed alist raises exactly where a name-comparing walk would.
 */
// local
function xaJitSymSkip(symalist: unknown, lmask: unknown): unknown {
  if ((symalist === null)) {
    return null;
  } else {
    const nm = head(head(symalist));
    if ((stringp(nm) &&
      al_truthy((() => {
        const n = al_len(nm);
        return (al_bool((n >= 60n)) || al_bool((!((lmask & al_wrap((1n << (n & 63n)))) === 0n))));
      })()))) {
      return symalist;
    } else {
      return xaJitSymSkip(tail(symalist), lmask);
    }
  }
}

/**
 * Bit `n` of the result is set for every name length `n` < 60 in `names`; -1 (every bit) once a name is 60 bytes or
 * longer, so `xa-jit-sym-skip` can rule out an alist entry by its length alone without missing a needed name.
 */
// local
function xaJitSymLenMask(names: unknown, mask: unknown): unknown {
  if ((names === null)) {
    return mask;
  } else if ((mask < 0n)) {
    return mask;
  } else {
    const n = al_len(head(names));
    return xaJitSymLenMask(tail(names), ((n < 60n) ? (mask | al_wrap((1n << (n & 63n)))) : -1n));
  }
}

/**
 * Bind the host symbols in `need` to their `rt_jit_symtab` addresses in one walk over `symalist`, inserting exactly
 * what `xa-be-x64-jit-ext-need` inserts in the same order (only names in `need`; a later duplicate wins), so the
 * external table and the linked bytes are identical. `xa-jit-sym-skip` passes over every entry whose name length bit
 * is clear in `lmask` (`xa-jit-sym-len-mask` of the needed names) without hashing its name: a unit typically needs a
 * handful of the ~1,170 host symbols, so only the few same-length names reach the string-keyed `need` probe.
 */
// local
function xaJitExtBind(symalist: unknown, need: unknown, lmask: unknown, tbl: unknown): unknown {
  const c = xaJitSymSkip(symalist, lmask);
  if ((c === null)) {
    return tbl;
  } else {
    const ent = head(c);
    const nm = head(ent);
    return xaJitExtBind(tail(c), need, lmask, (need.has(nm) ? mapPut(tbl, nm, tail(ent)) : tbl));
  }
}

/** The external table of a unit needing the host symbols in `need` (empty when it needs none). */
export function xaJitExtTable(symalist: unknown, need: unknown): unknown {
  if ((al_len(need) === 0n)) {
    return new Map();
  } else {
    return xaJitExtBind(symalist, need, xaJitSymLenMask(mapKeys(need), 0n), new Map());
  }
}

/**
 * `xa-be-x64-emit-jit` (keep the two in step) with the host-symbol table bound by `xa-jit-ext-table`: links user, init
 * and top-level IR plus data into a W^X JIT package at `jitvbase` (user functions precede `xa_init_program`, top-level
 * code and far veneers follow it). The table holds only the externals the unit references (per call, nothing shared
 * or stale across threads or units) and doubles as the assembler seed, so the package is byte-identical to the
 * backend entry's (`xa-compile-air-x64-to-jit`).
 */
export function xaJitX64Emit(uIrs: unknown, initIr: unknown, topIrs: unknown, udata: unknown, symalist: unknown, jitvbase: unknown): unknown {
  const uN = xaBeX64JitNormIrs(uIrs, null);
  const initN = xaNormInsts(initIr);
  const topN = xaBeX64JitNormIrs(topIrs, null);
  const udataN = xaNormInsts(udata);
  const localLbls = (() => {
    const __th_1 = new Map();
    const __th_2 = xaBeX64JitCollectIrsLbls(uN, __th_1);
    const __th_3 = xaBeX64JitCollectLbls(initN, __th_2);
    const __th_4 = xaBeX64JitCollectIrsLbls(topN, __th_3);
    return xaBeX64JitCollectLbls(udataN, __th_4);
  })();
  const need = (() => {
    const __th_1 = new Map();
    const __th_2 = xaBeX64JitNeedIrs(uN, localLbls, __th_1);
    const __th_3 = xaBeX64JitNeedLbls(initN, localLbls, __th_2);
    const __th_4 = xaBeX64JitNeedIrs(topN, localLbls, __th_3);
    return xaBeX64JitNeedLbls(udataN, localLbls, __th_4);
  })();
  const extTbl = xaJitExtTable(symalist, need);
  const jc = [localLbls, extTbl, jitvbase];
  const sst0 = xaStreamNew(0n, extTbl);
  const r1 = xaBeX64JitStreamIrs(uN, jc, 0n, new Map(), null, sst0);
  const r2 = xaBeX64JitStreamIrs([initN], jc, nth(1n, r1), nth(2n, r1), nth(3n, r1), nth(0n, r1));
  const r3 = xaBeX64JitStreamIrs(topN, jc, nth(1n, r2), nth(2n, r2), nth(3n, r2), nth(0n, r2));
  const venRev = nth(3n, r3);
  const sst4 = ((venRev === null) ? nth(0n, r3) : xaStreamAddIr(reverse(venRev), jitvbase, nth(0n, r3)));
  return xaStreamFinishJit(sst4, xaBeX64JitRewriteData(udataN, localLbls, extTbl, null), jitvbase);
}

/**
 * `xa-be-x64-compile-jit-from-cmod` (keep the two in step) linked by `xa-jit-x64-emit`: lowers a prepared cmod through
 * AIR (full H/L optimization, or verify-only with fast RA and post-RA checks for sandboxes) to x86-64 and links a W^X
 * JIT package; the top-level function and its lifted lambdas are split past `xa_init_program` like the AOT layout.
 */
export function xaJitX64FromCmod(cmod0: unknown, symalist: unknown, jitvbase: unknown): unknown {
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0n);
  const fnLblMap0 = xaAirBuildFnLblMap(cmod0, topFn);
  const lr = xaAirLLowerModCmodOpts(cmod0, topFn, ["jit", true, null]);
  const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
  const dataMap = xaAirBuildDataMapLoop(xaAirModData(hmod), new Map());
  const sb = al_bool((!(xaCmodSandboxP(cmod0) === null)));
  const lmod = (al_truthy(sb) ? xaAirOptVerifyHmod(true, hmod) : xaAirOptCompileHmod(null, hmod));
  const lfuncs = xaAirModFuncs(lmod);
  const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0n);
  const cmod0b = xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0);
  const target = xaAirRaTargetX64();
  const fSp = xaAirSplitTopFn(lfuncs, topFn, xaCmodXcmfuns(cmod0b), null, null);
  const upr = xaBeX64JitCompileIrs(
    head(fSp),
    fnLblMap,
    dataMap,
    cmod0b,
    sb,
    sb,
    al_bool((!al_truthy(sb))),
    target,
    null
  );
  const tpr = xaBeX64JitCompileIrs(tail(fSp), fnLblMap, dataMap, tail(upr), sb, sb, null, target, null);
  const ipr = xaBeX64JitInitProgramIr(tail(tpr), topFn, fnLblMap);
  return xaJitX64Emit(head(upr), tail(ipr), head(tpr), xaBuildUserData(head(ipr)), symalist, jitvbase);
}

/** x86-64 W^X JIT compile of raw forms (the backend's whole-program JIT front end, then `xa-jit-x64-from-cmod`). */
/** @caps (!jit !io !try) */
export function xaJitX64Compile(forms: unknown, symalist: unknown, jitvbase: unknown): unknown {
  return xaJitX64FromCmod(head(xaBeX64JitFrontend(forms)), symalist, jitvbase);
}

/**
 * Front end of the overlapped demand compile from the prepared forms `mforms` through the function-caps check: scan,
 * `&rest` lowering, export uniqueness and function caps, the steps `xa-be-x64-jit-frontend` runs between its stdlib
 * prelude and its uniqueness check (keep the two in step; the canonical fallback calls that front end itself).
 */
/** @caps (!jit !io !try) */
export function xaJitAlnFeMod(mforms: unknown): unknown {
  const noTc = xaCliNoTypecheckP();
  const strictTc = xaCliStrictTypesP();
  const mod0a = xaCmodNew();
  const mod0 = (
    (al_truthy(noTc) || al_truthy(strictTc))
      ? xaCmodSetO2(mod0a, [null, null, null, xaCflagsWithTc(null, noTc, strictTc)])
      : mod0a
  );
  const mod1 = xaRstlLowerCmod(xaScanTopLoopPre(mforms, mod0));
  return xaCheckFnCapsMod(xaCheckJitExportUniq(mod1), null);
}

/**
 * `xa-prep-forms-with` of the user-macro-expanded forms for the overlapped compile, returning `(forms . rchk)`. With
 * the stdlib embedded it runs unchanged (`rchk` nil). Otherwise the passes of `xa-prep-forms-opts` run (keep the two
 * in step) without its final reserved-name check, which parses the embedded stdlib; `rchk` (`(uforms . forms)`)
 * hands that check to the overlapped wave, where `xa-jit-aln-chk-prep` reruns the canonical prelude.
 */
export function xaJitAlnPrepFast(uforms: unknown, embed: unknown, pm: unknown): unknown {
  if (al_truthy(embed)) {
    return cons(xaModLocalizeGenPrivs(xaPrepFormsWith(uforms, true), pm), null);
  } else {
    const flags = xaFeScanFormsOpts(uforms, null);
    const forms = ((!(al_equal((flags & 1n), 0n))) ? xaNvlForms(uforms) : uforms);
    const hasmod = al_bool((!(al_equal((flags & 2n), 0n))));
    const modded = (al_truthy(hasmod) ? xaExpandModules(forms) : forms);
    const expanded0 = (al_truthy(hasmod) ? xaExpandMacros(modded) : ((!(al_equal((flags & 4n), 0n))) ? xaExpandMacrosBody(modded, 0n) : (al_truthy(xaTrNeedsP(modded)) ? xaExpandMacrosBody(modded, 0n) : (al_truthy(xaRefNeedsP(modded)) ? xaExpandMacrosBody(modded, 0n) : modded))));
    const expanded = xaModLocalizeGenPrivs(expanded0, pm);
    return cons(expanded, [uforms, expanded, pm]);
  }
}

/**
 * Deferred half of `xa-jit-aln-prep-fast` (nil: nothing pending): the canonical `xa-prep-forms-with`, reserved-name
 * check included, must reproduce the fast prelude's forms. A reserved name, or any drift between the two preludes,
 * raises and sends the compile down the canonical order; returns t.
 */
export function xaJitAlnChkPrep(rchk: unknown): unknown {
  if ((rchk === null)) {
    return true;
  } else if (al_equal(xaModLocalizeGenPrivs(xaPrepFormsWith(nth(0n, rchk), null), nth(2n, rchk)), nth(1n, rchk))) {
    return true;
  } else {
    throw new Error("xa-jit-aln: the fast stdlib prelude differs from xa-prep-forms-with");
  }
}

/**
 * Canonical demand compile of a checked module: the whole program `full` goes through the same AIR lowering call the
 * whole-program compile makes when the shake drops anything, so every lowering diagnostic fires in code that never
 * runs. A unit with FFI declarations, or whose lowered module `xa-jit-aln-whole-p` flags (codegen, link or init
 * failures the shaken compile would skip), takes the whole-program compile; otherwise only the functions that `entry`
 * and the top-level forms reach are lowered for codegen, optimized, register-allocated and JIT-compiled.
 */
export function xaJitAlnCanon(full: unknown, uforms: unknown, symalist: unknown, jitvbase: unknown, entry: unknown): unknown {
  const kept = xaJitAlnDemandShake(full, uforms, entry);
  if ((xaListLen(xaCmodXcmfunord(kept)) === xaListLen(xaCmodXcmfunord(full)))) {
    return xaJitX64FromCmod(kept, symalist, jitvbase);
  } else if (al_truthy(xaJitAlnFfiP(full))) {
    return xaJitX64FromCmod(full, symalist, jitvbase);
  } else if (al_eq(xaJitAlnDiag(full, symalist), sym("whole"))) {
    return xaJitX64FromCmod(full, symalist, jitvbase);
  } else {
    return xaJitX64FromCmod(kept, symalist, jitvbase);
  }
}

/**
 * Diagnostics half of a demand compile: lower the whole checked module with the whole-program compile's AIR lowering
 * call (raising the same lowering diagnostics) and report `whole` when `xa-jit-aln-whole-p` finds a codegen, link or
 * init failure the shaken compile would skip, else `kept`.
 */
export function xaJitAlnDiag(full: unknown, symalist: unknown): unknown {
  const lr = xaAirLLowerModCmodOpts(full, xaAirPickTopFn(xaCmodXcmfuns(full), 0n), ["jit", true, null]);
  const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
  if (al_truthy(xaJitAlnWholeP(hmod, symalist))) {
    return sym("whole");
  } else {
    return sym("kept");
  }
}

/**
 * `xa-jit-aln-whole-p` evidence of one slice of a module's scanned definitions, lowered exactly as
 * `xa-air-l-lower-mod-cmod-opts` lowers them (the module's resolved signatures `fn-sigs`, FFI callback table `cbt`
 * and options, fresh lowering state) and raising its first lowering error: the slice's `call.rt` target set (nil on
 * an FFI call) consed with whether every data item it produced builds at JIT init.
 */
export function xaJitAlnDiagChunk(defs: unknown, fnSigs: unknown, cbt: unknown, pureClo: unknown, topFn: unknown): unknown {
  if ((defs === null)) {
    return cons(new Map(), true);
  } else {
    const st0 = xaAirLMkSt(fnSigs, cbt, null, 0n);
    const st0a = xaAirLStSetOpts(st0, pureClo, null, null, topFn);
    const lr = xaAirLLowerDefsLoop(defs, st0a, null);
    if (al_truthy(xaAirErrP(lr))) {
      throw new Error(tail(lr));
    } else {
      return cons(xaJitAlnScanFns(head(tail(lr)), new Map()), xaJitAlnDataOkP(tail(tail(lr))));
    }
  }
}

/**
 * `xa-jit-aln-whole-p` over the per-slice evidence `rs` of `xa-jit-aln-diag-chunk`: t on an FFI call, on data the init
 * could reject, or when the slices' `call.rt` targets are not all bound in `symalist`.
 */
export function xaJitAlnDiagWholeP(rs: unknown, symalist: unknown, need: unknown): unknown {
  if ((rs === null)) {
    if ((al_len(need) === 0n)) {
      return null;
    } else {
      return al_bool((!(al_len(xaJitExtTable(symalist, need)) === al_len(need))));
    }
  } else if ((head(head(rs)) === null)) {
    return true;
  } else if ((!al_truthy(tail(head(rs))))) {
    return true;
  } else {
    return xaJitAlnDiagWholeP(tail(rs), symalist, xaBeWasmVlhMergeSkip(mapKeys(head(head(rs))), head(head(rs)), need));
  }
}

/**
 * Parallel `xa-jit-aln-diag` of the overlapped demand compile: the whole-program AIR scan of `full` (closed-world
 * analysis and resolved signatures, raising its diagnostics), then its definitions lowered as four LPT-balanced slices
 * in one nested `par-let`, each returning only the small `xa-jit-aln-whole-p` evidence (no lowered CFG crosses
 * threads). Lowering a definition depends only on the scan result, so a slice raises exactly the errors the
 * sequential lowering raises for its definitions (the AOT build lowers whole programs the same way); the effect
 * fixpoint that follows lowering only rewrites effect masks, which no part of the verdict reads.
 */
export function xaJitAlnDiagPar(full: unknown, symalist: unknown): unknown {
  const op = xaAirLCmodParseOpts(["jit", true, null]);
  const pureClo = xaAirLCmodPureCloP(full, nth(1n, op));
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(full), 0n);
  const sr = xaAirLScanCmod(full, topFn, nth(2n, op));
  if (al_truthy(xaAirErrP(sr))) {
    throw new Error(tail(sr));
  } else {
    const fnSigs = nth(0n, tail(sr));
    const cbt = xaAirLCbDataTbl(xaFfiCollectCallbackMap(full));
    const ch = xaAirLptPartition(xaAirWeightDefsLoop(nth(1n, tail(sr)), null), 4n);
    const rs = (() => {
      // par-let
      const r0 = xaJitAlnDiagChunk(nth(0n, ch), fnSigs, cbt, pureClo, topFn);
      const r1 = xaJitAlnDiagChunk(nth(1n, ch), fnSigs, cbt, pureClo, topFn);
      const r2 = xaJitAlnDiagChunk(nth(2n, ch), fnSigs, cbt, pureClo, topFn);
      const r3 = xaJitAlnDiagChunk(nth(3n, ch), fnSigs, cbt, pureClo, topFn);
      return [r0, r1, r2, r3];
    })();
    if (al_truthy(xaJitAlnDiagWholeP(rs, symalist, new Map()))) {
      return sym("whole");
    } else {
      return sym("kept");
    }
  }
}

/**
 * Deferred uniqueness check of the overlapped demand compile: `xa-check-unique-mod` validates and hands back its
 * module unchanged, which this re-verifies (a check that rewrote its module raises here, so the compile falls back
 * to the canonical order); returns t.
 */
export function xaJitAlnChkUnique(mod: unknown): unknown {
  if (al_eq(xaCheckUniqueMod(mod), mod)) {
    return true;
  } else {
    throw new Error("xa-jit-aln: the uniqueness check changed its module");
  }
}

/**
 * `xa-jit-x64-from-cmod` of `mod` overlapped with the deferred prelude, uniqueness and generic type checks:
 * inside one `par-let` when `mod` compiles sequentially anyway, else after them on the calling thread (see
 * `xa-jit-aln-par-min`).
 */
export function xaJitAlnCheckedCompile(rchk: unknown, mod1c: unknown, gchk: unknown, mod: unknown, symalist: unknown, jitvbase: unknown): unknown {
  if ((xaListLen(xaCmodXcmfunord(mod)) >= xaJitAlnParMin())) {
    const _c = (() => {
      // par-let
      const cr = xaJitAlnChkPrep(rchk);
      const cu = xaJitAlnChkUnique(mod1c);
      const cg = xaAirRunDeferredChk(gchk);
      return (al_truthy(cr) ? (al_truthy(cu) ? cg : null) : null);
    })();
    return xaJitX64FromCmod(mod, symalist, jitvbase);
  } else {
    // par-let
    const cr = xaJitAlnChkPrep(rchk);
    const cu = xaJitAlnChkUnique(mod1c);
    const cg = xaAirRunDeferredChk(gchk);
    const p = xaJitX64FromCmod(mod, symalist, jitvbase);
    return p;
  }
}

/**
 * Unquoted AST weight of the functions `names` of a module (`funs` records, see `xa-air-expr-weight-loop`), added to
 * `acc` and capped near `lim`.
 */
export function xaJitAlnModWeight(names: unknown, funs: unknown, acc: unknown, lim: unknown): unknown {
  if (((names === null) || (acc >= lim))) {
    return acc;
  } else {
    const hit = xaSbGet(head(names), funs);
    return xaJitAlnModWeight(tail(names), funs, ((hit === null) ? acc : xaAirExprWeightLoop([nth(3n, tail(hit))], acc, lim)), lim);
  }
}

/**
 * True when a checked demand module is large enough for the overlapped wave to pay for entering the worker pool
 * (thread start-up, the shared-heap publication GC): 8192 weight units of whole-program diagnostics lowering, or 2048
 * when the generic type checker (`gchk`, typically the embedded stdlib's typed helpers) rides along. Smaller units
 * stay single-threaded.
 */
export function xaJitAlnOverlapWorthP(full: unknown, gchk: unknown): unknown {
  const w = xaJitAlnModWeight(xaCmodXcmfunord(full), xaCmodXcmfuns(full), 0n, 8192n);
  return (al_bool((w >= 8192n)) || (al_bool((!(gchk === null))) && al_bool((w >= 2048n))));
}

/**
 * Overlapped demand compile from the user-macro-expanded forms: the same front end and decisions as the canonical
 * order (`xa-be-x64-jit-frontend`, `xa-jit-aln-canon`) on the same module, with the validation-only checks (the
 * prelude's reserved-name check, uniqueness, and the generic type checker handed back by
 * `xa-infer-types-mod-core`) deferred into one `par-let` wave together with the parallel whole-program diagnostics
 * lowering and the speculative compile of the kept functions; a compile that turns out to need the whole program
 * recompiles it afterwards. Every check runs before a package is returned and deferring changes no module, so the
 * package equals the canonical one; any raise sends `xa-jit-aln-compile-x64` down the canonical order instead.
 */
/** @caps (!jit !io !try) */
export function xaJitAlnOverlap(uforms: unknown, embed: unknown, symalist: unknown, jitvbase: unknown, entry: unknown, pm: unknown): unknown {
  const pr = xaJitAlnPrepFast(uforms, embed, pm);
  const rchk = tail(pr);
  const mod1c = xaJitAlnFeMod(head(pr));
  const tr = xaInferTypesModCore(xaInferFixparams(xaShakeMod(mod1c, null)), true, true, true);
  const full = head(tr);
  const gchk = tail(tr);
  const kept = xaJitAlnDemandShake(full, uforms, entry);
  const nk = xaListLen(xaCmodXcmfunord(kept));
  if ((!(al_truthy(xaJitAlnOverlapWorthP(full, gchk))))) {
    const _r = xaJitAlnChkPrep(rchk);
    const _u = xaJitAlnChkUnique(mod1c);
    const _g = xaAirRunDeferredChk(gchk);
    return xaJitAlnCanon(full, uforms, symalist, jitvbase, entry);
  } else if ((nk === xaListLen(xaCmodXcmfunord(full)))) {
    return xaJitAlnCheckedCompile(rchk, mod1c, gchk, kept, symalist, jitvbase);
  } else if (al_truthy(xaJitAlnFfiP(full))) {
    return xaJitAlnCheckedCompile(rchk, mod1c, gchk, full, symalist, jitvbase);
  } else if ((nk >= xaJitAlnParMin())) {
    const d = (() => {
      // par-let
      const cr = xaJitAlnChkPrep(rchk);
      const cu = xaJitAlnChkUnique(mod1c);
      const cg = xaAirRunDeferredChk(gchk);
      const w = xaJitAlnDiagPar(full, symalist);
      return w;
    })();
    return xaJitX64FromCmod((al_eq(d, sym("whole")) ? full : kept), symalist, jitvbase);
  } else {
    const r = (() => {
      // par-let
      const cr = xaJitAlnChkPrep(rchk);
      const cu = xaJitAlnChkUnique(mod1c);
      const cg = xaAirRunDeferredChk(gchk);
      const w = xaJitAlnDiagPar(full, symalist);
      const p = xaJitX64FromCmod(kept, symalist, jitvbase);
      return cons(w, p);
    })();
    if (al_eq(head(r), sym("whole"))) {
      return xaJitX64FromCmod(full, symalist, jitvbase);
    } else {
      return tail(r);
    }
  }
}

/** Bind one parameter spec `p` into lexical map `lex` (mirror of `__xam_bind_one`). */
export function xaUmacFwBindOne(p: unknown, lex: unknown): unknown {
  const s = (pairp(p) ? head(p) : p);
  if ((symbolp(s) && (!(s === null)))) {
    const sn = stringDowncase(al_str(s));
    if (al_equal(sn, "&rest")) {
      return lex;
    } else {
      return mapPut(lex, sn, true);
    }
  } else {
    return lex;
  }
}

/** Bind all parameter specs `ps` into lexical map `lex`. */
export function xaUmacFwBindPs(ps: unknown, lex: unknown): unknown {
  if ((ps === null)) {
    return lex;
  } else if (pairp(ps)) {
    return xaUmacFwBindPs(tail(ps), xaUmacFwBindOne(head(ps), lex));
  } else {
    return xaUmacFwBindOne(ps, lex);
  }
}

/** Collect pattern-bound variable names into `lex` (returns `nil` on `record` pattern to fall back to sandbox JIT). */
// local
function xaUmacFwPatLexL(stk: unknown, lex: unknown): unknown {
  if ((stk === null)) {
    return lex;
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (((p === null) || al_eq(p, true) || numberp(p) || stringp(p))) {
      return xaUmacFwPatLexL(rem, lex);
    } else if (symbolp(p)) {
      const s = stringDowncase(al_str(p));
      return xaUmacFwPatLexL(rem, (al_equal(s, "_") ? lex : mapPut(lex, s, true)));
    } else if (pairp(p)) {
      const hd = head(p);
      if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "quote") ||
          al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit")))) {
        return xaUmacFwPatLexL(rem, lex);
      } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "record"))) {
        return null;
      } else if ((symbolp(hd) && al_equal(al_str(hd), ":") && (xaFfiListLenLoop(p, 0n) === 3n))) {
        return xaUmacFwPatLexL(cons(nth(1n, p), rem), lex);
      } else {
        return xaUmacFwPatLexL(xaFfiPushAny(tail(p), rem), lex);
      }
    } else {
      return xaUmacFwPatLexL(rem, lex);
    }
  }
}

/** Pattern lexical binder honoring `else` wildcard arm. */
export function xaUmacFwPatLex(pat: unknown, lex: unknown): unknown {
  if ((symbolp(pat) && al_equal(stringDowncase(al_str(pat)), "else"))) {
    return lex;
  } else {
    return xaUmacFwPatLexL([pat], lex);
  }
}

/** Fast zero-alloc scan checking whether `x` contains any symbol in module resolution map `mm`. */
// local
function xaUmacFmrq(x: unknown, stk: unknown, mm: unknown): unknown {
  if (pairp(x)) {
    const a = head(x);
    if (pairp(a)) {
      return xaUmacFmrq(a, cons(tail(x), stk), mm);
    } else if ((symbolp(a) && (!(a === null)) && mm.has(stringDowncase(al_str(a))))) {
      return true;
    } else {
      return xaUmacFmrq(tail(x), stk, mm);
    }
  } else if ((symbolp(x) && (!(x === null)) && mm.has(stringDowncase(al_str(x))))) {
    return true;
  } else if ((stk === null)) {
    return null;
  } else {
    return xaUmacFmrq(head(stk), tail(stk), mm);
  }
}

/** Pop `n` values from `vs` onto `acc` and push the resulting list onto the remaining stack (mirror of `__xam_mr_pop`). */
// local
function xaUmacFmrPop(n: unknown, vs: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return cons(acc, vs);
  } else {
    return xaUmacFmrPop(al_wrap((n - 1n)), tail(vs), cons(head(vs), acc));
  }
}

/** Queue reversed expressions `rxs` under scope `sc` onto module-resolution worklist `wk`. */
export function xaUmacFmrXr(rxs: unknown, sc: unknown, wk: unknown): unknown {
  if ((rxs === null)) {
    return wk;
  } else {
    return xaUmacFmrXr(tail(rxs), sc, cons([0n, head(rxs), sc], wk));
  }
}

/** Queue forward expressions `xs` under scope `sc` onto `wk`. */
// local
function xaUmacFmrXs(xs: unknown, sc: unknown, wk: unknown): unknown {
  return xaUmacFmrXr(reverse(xs), sc, wk);
}

/** Queue reversed parameter specs `rps` (resolving 3-element refinement predicates) onto `wk`. */
// local
function xaUmacFmrPr(rps: unknown, psc: unknown, wk: unknown): unknown {
  if ((rps === null)) {
    return wk;
  } else {
    const p = head(rps);
    return xaUmacFmrPr(tail(rps), psc, (
      (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p))))
        ? cons(
          [1n, head(p)],
          cons(
            [1n, nth(1n, p)],
            cons([0n, nth(2n, p), psc], cons([1n, tail(tail(tail(p)))], cons([4n], cons([4n], cons([4n], wk)))))
          )
        )
        : cons([1n, p], wk)
    ));
  }
}

/** Queue `let`/`let*`/`par-let` bindings and body for module-output resolution. */
// local
function xaUmacFmrBn(bs: unknown, osc: unknown, isstar: unknown, nsc: unknown, racc: unknown, nb: unknown, x: unknown, wk: unknown): unknown {
  if ((bs === null)) {
    return xaRevPrepend(
      racc,
      cons([2n, nb, null], xaUmacFmrXs(tail(tail(x)), nsc, cons([2n, xaFfiListLenLoop(x, 0n), null], wk)))
    );
  } else {
    const b = head(bs);
    if ((pairp(b) && (xaFfiListLenLoop(b, 0n) === 2n))) {
      return xaUmacFmrBn(tail(bs), osc, isstar, xaUmacFwBindOne(head(b), nsc), cons(
        [2n, 2n, null],
        cons([0n, nth(1n, b), (al_truthy(isstar) ? nsc : osc)], cons([1n, head(b)], racc))
      ), al_wrap((nb + 1n)), x, wk);
    } else {
      return xaUmacFmrBn(tail(bs), osc, isstar, xaUmacFwBindOne(b, nsc), cons([1n, b], racc), al_wrap((nb + 1n)), x, wk);
    }
  }
}

/** Queue reversed `cond`/`case`/`match`/`recv-match` clauses for module-output resolution; returns `nil` on `record` pat. */
// local
function xaUmacFmrClr(rcls: unknown, sc: unknown, mode: unknown, wk: unknown): unknown {
  if ((rcls === null)) {
    return wk;
  } else {
    const cl = head(rcls);
    if ((xaFfiListLenLoop(cl, 0n) < 1n)) {
      return xaUmacFmrClr(tail(rcls), sc, mode, cons([1n, cl], wk));
    } else if ((mode === 0n)) {
      return xaUmacFmrClr(tail(rcls), sc, mode, cons([5n, cl, sc], wk));
    } else if ((mode === 1n)) {
      return xaUmacFmrClr(tail(rcls), sc, mode, cons([1n, head(cl)], xaUmacFmrXs(tail(cl), sc, cons([2n, xaFfiListLenLoop(cl, 0n), null], wk))));
    } else if (((mode === 3n) &&
      pairp(head(cl)) &&
      symbolp(head(head(cl))) &&
      (!(head(head(cl)) === null)) &&
      al_equal(stringDowncase(al_str(head(head(cl)))), ":after") &&
      pairp(tail(head(cl))))) {
      return xaUmacFmrClr(tail(rcls), sc, mode, cons(
        [1n, head(head(cl))],
        cons(
          [0n, nth(1n, head(cl)), sc],
          cons(
            [1n, tail(tail(head(cl)))],
            cons([4n], cons([4n], xaUmacFmrXs(tail(cl), sc, cons([2n, xaFfiListLenLoop(cl, 0n), null], wk))))
          )
        )
      ));
    } else {
      const nsc = xaUmacFwPatLex(head(cl), sc);
      if ((nsc === null)) {
        return null;
      } else {
        return xaUmacFmrClr(tail(rcls), sc, mode, cons([1n, head(cl)], xaUmacFmrXs(tail(cl), nsc, cons([2n, xaFfiListLenLoop(cl, 0n), null], wk))));
      }
    }
  }
}

/** Queue `if-some`/`when-some` sequential bindings and branches for module-output resolution. */
// local
function xaUmacFmrSbn(bs: unknown, osc: unknown, nsc: unknown, racc: unknown, nb: unknown, rest: unknown, isif: unknown, lenx: unknown, wk: unknown): unknown {
  if ((bs === null)) {
    return xaRevPrepend(
      racc,
      cons(
        [2n, nb, null],
        (
          (al_truthy(isif) && pairp(rest))
            ? cons([0n, head(rest), nsc], xaUmacFmrXs(tail(rest), osc, cons([2n, lenx, null], wk)))
            : xaUmacFmrXs(rest, nsc, cons([2n, lenx, null], wk))
        )
      )
    );
  } else {
    const b = head(bs);
    if ((pairp(b) && (xaFfiListLenLoop(b, 0n) === 2n))) {
      return xaUmacFmrSbn(tail(bs), osc, xaUmacFwBindOne(head(b), nsc), cons([2n, 2n, null], cons([0n, nth(1n, b), nsc], cons([1n, head(b)], racc))), al_wrap((nb + 1n)), rest, isif, lenx, wk);
    } else {
      return xaUmacFmrSbn(tail(bs), osc, xaUmacFwBindOne(b, nsc), cons([1n, b], racc), al_wrap((nb + 1n)), rest, isif, lenx, wk);
    }
  }
}

/** Queue `if-some`/`when-some` onto the module-output resolution stack. */
// local
function xaUmacFmrSome(x: unknown, isif: unknown, sc: unknown, wk: unknown): unknown {
  const lx = xaFfiListLenLoop(x, 0n);
  if (((lx < 3n) || (pairp(nth(1n, x)) === null))) {
    return cons([1n, x], wk);
  } else {
    const sp = nth(1n, x);
    const rest = tail(tail(x));
    if ((symbolp(head(sp)) && (xaFfiListLenLoop(sp, 0n) === 2n))) {
      const bsc = xaUmacFwBindOne(head(sp), sc);
      return cons(
        [1n, head(x)],
        cons(
          [1n, head(sp)],
          cons(
            [0n, nth(1n, sp), sc],
            cons(
              [2n, 2n, null],
              (
                (al_truthy(isif) && pairp(rest))
                  ? cons([0n, head(rest), bsc], xaUmacFmrXs(tail(rest), sc, cons([2n, lx, null], wk)))
                  : xaUmacFmrXs(rest, bsc, cons([2n, lx, null], wk))
              )
            )
          )
        )
      );
    } else if ((xaFfiListLenLoop(sp, 0n) >= 0n)) {
      return xaUmacFmrSbn(sp, sc, sc, [[1n, head(x)]], 0n, rest, isif, lx, wk);
    } else {
      return cons([1n, x], wk);
    }
  }
}

/** Queue `if-match`/`when-match` onto the module-output resolution stack; returns `nil` on `record` patterns. */
// local
function xaUmacFmrIfm(x: unknown, isif: unknown, sc: unknown, wk: unknown): unknown {
  const lx = xaFfiListLenLoop(x, 0n);
  if ((lx < 4n)) {
    return cons([1n, x], wk);
  } else {
    const pat = nth(1n, x);
    const psc = xaUmacFwPatLex(nth(1n, x), sc);
    const rest = tail(tail(tail(x)));
    if ((psc === null)) {
      return null;
    } else {
      return cons(
        [1n, head(x)],
        cons(
          [1n, pat],
          cons(
            [0n, nth(2n, x), sc],
            (
              (al_truthy(isif) && pairp(rest))
                ? cons([0n, head(rest), psc], xaUmacFmrXs(tail(rest), sc, cons([2n, lx, null], wk)))
                : xaUmacFmrXs(rest, psc, cons([2n, lx, null], wk))
            )
          )
        )
      );
    }
  }
}

/** Queue one form `x` with head `hn` onto module-output resolution stack `wk`; returns `nil` on unsupported construct. */
// local
function xaUmacFmrForm(x: unknown, hn: unknown, sc: unknown, wk: unknown): unknown {
  if ((al_truthy(xaStrIn(
      hn,
      "quote",
      "__xa_vec_lit",
      "unquote",
      "unquote-splicing",
      "struct",
      "defstruct",
      "data",
      "type",
      "trait",
      "impl",
      "defmacro",
      "module",
      "import",
      "export",
      "export-c",
      "extern-c",
      "law",
      "bidi-law",
      "verify-theorem"
    )) ||
    ((stringFind(hn, "__xa_", 0n) === 0n) && (stringFind(hn, "meta", 0n) >= 0n)))) {
    return cons([1n, x], wk);
  } else if (al_equal(hn, "quasiquote")) {
    if ((xaFfiListLenLoop(x, 0n) === 2n)) {
      return cons([1n, head(x)], cons([3n, nth(1n, x), 0n, sc], cons([2n, 2n, null], wk)));
    } else {
      return cons([1n, x], wk);
    }
  } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
    if (((xaFfiListLenLoop(x, 0n) < 2n) || (xaFfiListLenLoop(nth(1n, x), 0n) < 0n))) {
      return cons([1n, x], wk);
    } else {
      return xaUmacFmrBn(nth(1n, x), sc, al_equal(hn, "let*"), sc, [[1n, head(x)]], 0n, x, wk);
    }
  } else if (al_equal(hn, "lambda")) {
    if ((xaFfiListLenLoop(x, 0n) < 2n)) {
      return cons([1n, x], wk);
    } else {
      const ps = nth(1n, x);
      const psc = xaUmacFwBindPs(ps, sc);
      const aft = tail(tail(x));
      const hasr = (pairp(aft) && (symbolp(head(aft)) && (al_equal(al_str(head(aft)), "->") && pairp(tail(aft)))));
      const tl = xaUmacFmrXs((al_truthy(hasr) ? tail(tail(aft)) : aft), psc, cons([2n, xaFfiListLenLoop(x, 0n), null], wk));
      const tl2 = (al_truthy(hasr) ? cons([1n, head(aft)], cons([1n, nth(1n, aft)], tl)) : tl);
      return cons(
        [1n, head(x)],
        (
          (xaFfiListLenLoop(ps, 0n) < 0n)
            ? cons([1n, ps], tl2)
            : xaUmacFmrPr(reverse(ps), psc, cons([2n, xaFfiListLenLoop(ps, 0n), null], tl2))
        )
      );
    }
  } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
    if ((xaFfiListLenLoop(x, 0n) >= 3n)) {
      return cons(
        [1n, head(x)],
        cons(
          [1n, nth(1n, x)],
          cons(
            [0n, nth(2n, x), sc],
            xaUmacFmrXs(tail(tail(tail(x))), xaUmacFwBindPs(nth(1n, x), sc), cons([2n, xaFfiListLenLoop(x, 0n), null], wk))
          )
        )
      );
    } else {
      return cons([1n, x], wk);
    }
  } else if ((al_equal(hn, "if-some") || al_equal(hn, "when-some"))) {
    return xaUmacFmrSome(x, al_equal(hn, "if-some"), sc, wk);
  } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match"))) {
    return xaUmacFmrIfm(x, al_equal(hn, "if-match"), sc, wk);
  } else if ((al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local"))) {
    return null;
  } else if (al_equal(hn, "cond")) {
    const w1 = xaUmacFmrClr(reverse(tail(x)), sc, 0n, cons([2n, xaFfiListLenLoop(x, 0n), null], wk));
    if ((w1 === null)) {
      return null;
    } else {
      return cons([1n, head(x)], w1);
    }
  } else if ((al_equal(hn, "case") || al_equal(hn, "match"))) {
    if ((xaFfiListLenLoop(x, 0n) >= 2n)) {
      const w1 = xaUmacFmrClr(reverse(tail(tail(x))), sc, (al_equal(hn, "case") ? 1n : 2n), cons([2n, xaFfiListLenLoop(x, 0n), null], wk));
      if ((w1 === null)) {
        return null;
      } else {
        return cons([1n, head(x)], cons([0n, nth(1n, x), sc], w1));
      }
    } else {
      return cons([1n, x], wk);
    }
  } else if (al_equal(hn, "recv-match")) {
    const w1 = xaUmacFmrClr(reverse(tail(x)), sc, 3n, cons([2n, xaFfiListLenLoop(x, 0n), null], wk));
    if ((w1 === null)) {
      return null;
    } else {
      return cons([1n, head(x)], w1);
    }
  } else if (al_truthy(xaStrIn(
    hn,
    "if",
    "and",
    "or",
    "progn",
    "values",
    "with-arena",
    "catch-return",
    "return-val",
    "future",
    "->>",
    "__xa_while",
    "__xa_setq"
  ))) {
    return cons([6n, x, sc], wk);
  } else {
    return cons([5n, x, sc], wk);
  }
}

/** Explicit-stack module-output resolver (mirror of `__xam_mr_run`); returns `(t . resolved)` or `nil` on fallback. */
// local
function xaUmacFmrRun(wk: unknown, vs: unknown, mm: unknown): unknown {
  if ((wk === null)) {
    return cons(true, head(vs));
  } else {
    const it = head(wk);
    const rem = tail(wk);
    const k = head(it);
    if ((k === 0n)) {
      const x = nth(1n, it);
      const sc = nth(2n, it);
      if (symbolp(x)) {
        const res = (
          (x === null)
            ? x
            : (() => {
              const nm = stringDowncase(al_str(x));
              if (sc.has(nm)) {
                return x;
              } else {
                const q = (mm.get(nm) ?? null);
                if ((q === null)) {
                  return x;
                } else {
                  return q;
                }
              }
            })()
        );
        return xaUmacFmrRun(rem, cons(res, vs), mm);
      } else if (((pairp(x) === null) || (xaFfiListLenLoop(x, 0n) < 0n))) {
        return xaUmacFmrRun(rem, cons(x, vs), mm);
      } else if (((head(x) === null) || (symbolp(head(x)) === null))) {
        return xaUmacFmrRun(cons([5n, x, sc], rem), vs, mm);
      } else {
        const nw = xaUmacFmrForm(x, stringDowncase(al_str(head(x))), sc, rem);
        if ((nw === null)) {
          return null;
        } else {
          return xaUmacFmrRun(nw, vs, mm);
        }
      }
    } else if ((k === 1n)) {
      return xaUmacFmrRun(rem, cons(nth(1n, it), vs), mm);
    } else if ((k === 2n)) {
      return xaUmacFmrRun(rem, xaUmacFmrPop(nth(1n, it), vs, nth(2n, it)), mm);
    } else if ((k === 3n)) {
      const q = nth(1n, it);
      const d = nth(2n, it);
      const sc = nth(3n, it);
      if ((pairp(q) === null)) {
        return xaUmacFmrRun(rem, cons(q, vs), mm);
      } else {
        const hd = head(q);
        const hn = ((symbolp(hd) && (!(hd === null))) ? stringDowncase(al_str(hd)) : "");
        const one = (pairp(tail(q)) && al_bool((tail(tail(q)) === null)));
        if ((al_truthy(one) && (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")))) {
          return xaUmacFmrRun(cons(
            [1n, hd],
            cons(
              ((d === 0n) ? [0n, nth(1n, q), sc] : [3n, nth(1n, q), al_wrap((d - 1n)), sc]),
              cons([2n, 2n, null], rem)
            )
          ), vs, mm);
        } else if ((al_truthy(one) && al_equal(hn, "quasiquote"))) {
          return xaUmacFmrRun(cons([1n, hd], cons([3n, nth(1n, q), al_wrap((d + 1n)), sc], cons([2n, 2n, null], rem))), vs, mm);
        } else {
          return xaUmacFmrRun(cons([3n, hd, d, sc], cons([3n, tail(q), d, sc], cons([4n], rem))), vs, mm);
        }
      }
    } else if ((k === 4n)) {
      return xaUmacFmrRun(rem, cons(cons(head(tail(vs)), head(vs)), tail(tail(vs))), mm);
    } else if ((k === 5n)) {
      return xaUmacFmrRun(xaUmacFmrXs(nth(1n, it), nth(2n, it), cons([2n, xaFfiListLenLoop(nth(1n, it), 0n), null], rem)), vs, mm);
    } else {
      return xaUmacFmrRun(cons(
        [1n, head(nth(1n, it))],
        xaUmacFmrXs(tail(nth(1n, it)), nth(2n, it), cons([2n, xaFfiListLenLoop(nth(1n, it), 0n), null], rem))
      ), vs, mm);
    }
  }
}

/**
 * Resolve free module-local names in macro output `ex` when a module macro expands inside its own module;
 * returns `(t . ex2)` or `nil` on fallback.
 */
export function xaUmacFmrOut(ex: unknown, hn: unknown, lex: unknown, ctx: unknown): unknown {
  const m = (lex.get(0n) ?? null);
  if (((!(m === null)) && al_equal(m, ((al_at(ctx, 3n)).get(hn) ?? null)))) {
    const mm = ((al_at(ctx, 5n)).get(m) ?? null);
    if (((!(mm === null)) && al_truthy(xaUmacFmrq(ex, null, mm)))) {
      return xaUmacFmrRun([[0n, ex, lex]], null, mm);
    } else {
      return cons(true, ex);
    }
  } else {
    return cons(true, ex);
  }
}

/** Return proper-list length of `xs` (>= 0), -1 if improper, or -2 if exceeding step budget `lim`. */
export function xaFevPlenLim(xs: unknown, acc: unknown, lim: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if ((lim <= 0n)) {
    return -2n;
  } else if ((!pairp(xs))) {
    return -1n;
  } else {
    return xaFevPlenLim(tail(xs), al_wrap((acc + 1n)), al_wrap((lim - 1n)));
  }
}

/** Return proper-list length of `xs` (>= 0), or -1 if improper. */
export function xaFevPlen(xs: unknown, acc: unknown): unknown {
  return xaFevPlenLim(xs, acc, 200000n);
}

/** Safe `nth` charging fuel per step; returns `(list t val rem-fuel rem-mem)` or `nil`. */
// local
function xaFevSafeNth(i: unknown, xs: unknown, fuel: unknown, mem: unknown): unknown {
  if (((fuel <= 0n) || (i < 0n) || (!pairp(xs)))) {
    return null;
  } else if ((i === 0n)) {
    return [true, head(xs), al_wrap((fuel - 1n)), mem];
  } else {
    return xaFevSafeNth(al_wrap((i - 1n)), tail(xs), al_wrap((fuel - 1n)), mem);
  }
}

/**
 * Tail-recursive safe `append` charging fuel and allocation bytes per copied element and requiring EVERY argument
 * (including the last) to be a proper list; returns `(list t val rem-fuel rem-mem)` or `nil`.
 */
// local
function xaFevSafeAppendLoop(args: unknown, revLists: unknown, fuel: unknown, mem: unknown): unknown {
  if ((args === null)) {
    return [true, xaAirRtW1dConcatRev(revLists, null), fuel, mem];
  } else {
    const pl = xaFevPlenLim(head(args), 0n, fuel);
    if ((pl < 0n)) {
      return null;
    } else {
      const f1 = al_wrap((fuel - al_wrap((pl + 1n))));
      if ((tail(args) === null)) {
        if ((f1 <= 0n)) {
          return null;
        } else {
          return [true, xaAirRtW1dConcatRev(revLists, head(args)), f1, mem];
        }
      } else {
        const m1 = al_wrap((mem - al_wrap((pl * 32n))));
        if (((f1 <= 0n) || (m1 <= 0n))) {
          return null;
        } else {
          return xaFevSafeAppendLoop(tail(args), cons(head(args), revLists), f1, m1);
        }
      }
    }
  }
}

/** Safe `cat`/`string-append` over string arguments capped at 262,144 bytes and charged against both `fuel` and `mem`. */
// local
function xaFevSafeCat(args: unknown, tot: unknown, revAcc: unknown, fuel: unknown, mem: unknown): unknown {
  if ((args === null)) {
    const f1 = al_wrap((fuel - al_wrap((1n + (tot >> 4n)))));
    const m1 = al_wrap((mem - al_wrap((tot + 32n))));
    if (((f1 <= 0n) || (m1 <= 0n))) {
      return null;
    } else {
      return [true, xaJoinRev(revAcc), f1, m1];
    }
  } else if ((!stringp(head(args)))) {
    return null;
  } else {
    const nt = al_wrap((tot + al_len(head(args))));
    if ((nt > 262144n)) {
      return null;
    } else {
      return xaFevSafeCat(tail(args), nt, cons(head(args), revAcc), fuel, mem);
    }
  }
}

/** Fuel-bounded structural equality over `(a . b)` pairs on `stk` (short-circuiting on `eq`), returning `(list t bool rem-fuel)` or `nil`. */
export function xaFevSafeEqual(stk: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else if ((stk === null)) {
    return [true, true, fuel];
  } else {
    const a = head(head(stk));
    const b = tail(head(stk));
    const rem = tail(stk);
    const f1 = al_wrap((fuel - 1n));
    if ((al_truthy(xaFevCloP(a)) || al_truthy(xaFevCloP(b)))) {
      return null;
    } else if (al_eq(a, b)) {
      return xaFevSafeEqual(rem, f1);
    } else if ((pairp(a) && pairp(b))) {
      return xaFevSafeEqual(cons(cons(head(a), head(b)), cons(cons(tail(a), tail(b)), rem)), f1);
    } else if ((pairp(a) || pairp(b) || vecp(a) || vecp(b))) {
      if ((vecp(a) && vecp(b))) {
        return null;
      } else {
        return [true, null, f1];
      }
    } else if (al_equal(a, b)) {
      return xaFevSafeEqual(rem, f1);
    } else {
      return [true, null, f1];
    }
  }
}

/** Verify an AST value fits within `lim` tree nodes before calling host `format-sexp`, returning remaining budget or -1. */
// local
function xaFevTreeOk(stk: unknown, lim: unknown): unknown {
  if ((lim <= 0n)) {
    return -1n;
  } else if ((stk === null)) {
    return lim;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (pairp(x)) {
      return xaFevTreeOk(cons(head(x), cons(tail(x), rem)), al_wrap((lim - 1n)));
    } else if (vecp(x)) {
      return -1n;
    } else {
      return xaFevTreeOk(rem, al_wrap((lim - 1n)));
    }
  }
}

/** Safe `member` using fuel-bounded equality over a proper list; returns `(list t sublist-or-nil rem-fuel)` or `nil`. */
export function xaFevSafeMember(x: unknown, xs: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else if ((xs === null)) {
    return [true, null, fuel];
  } else if ((!pairp(xs))) {
    return null;
  } else {
    const eqr = xaFevSafeEqual([cons(x, head(xs))], fuel);
    if ((eqr === null)) {
      return null;
    } else if (al_truthy(nth(1n, eqr))) {
      return [true, xs, nth(2n, eqr)];
    } else {
      return xaFevSafeMember(x, tail(xs), nth(2n, eqr));
    }
  }
}

/** Safe `assoc` using fuel-bounded equality over an alist of pairs; returns `(list t pair-or-nil rem-fuel rem-mem)` or `nil`. */
// local
function xaFevSafeAssoc(k: unknown, xs: unknown, fuel: unknown, mem: unknown): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else if ((xs === null)) {
    return [true, null, fuel, mem];
  } else if (((!pairp(xs)) || (!pairp(head(xs))))) {
    return null;
  } else {
    const eqr = xaFevSafeEqual([cons(k, head(head(xs)))], fuel);
    if ((eqr === null)) {
      return null;
    } else if (al_truthy(nth(1n, eqr))) {
      return [true, head(xs), nth(2n, eqr), mem];
    } else {
      return xaFevSafeAssoc(k, tail(xs), nth(2n, eqr), mem);
    }
  }
}

/** Drop `n` leading pairs from `xs` for `__xam_drop`. */
// local
function xaFevDrop(n: unknown, xs: unknown): unknown {
  if (((n <= 0n) || (xs === null) || (!pairp(xs)))) {
    return xs;
  } else {
    return xaFevDrop(al_wrap((n - 1n)), tail(xs));
  }
}

/** True when `x` is a host fixnum (non-f64 number fitting in signed 61-bit fixnum range). */
// local
function xaFevFixp(x: unknown): unknown {
  return (numberp(x) ? ((!f64p(x)) ? xaFixnumFits(x) : null) : null);
}

/** Variadic fixnum sum loop for `+` with 2+ arguments; returns `(list t sum fuel mem)` or `nil` on overflow/non-fixnum. */
// local
function xaFevSumLoop(xs: unknown, acc: unknown, fuel: unknown, mem: unknown): unknown {
  if ((xs === null)) {
    return [true, acc, fuel, mem];
  } else if ((!al_truthy(xaFevFixp(head(xs))))) {
    return null;
  } else {
    const r = (acc + head(xs));
    if (al_truthy(xaFixnumFits(r))) {
      return xaFevSumLoop(tail(xs), r, fuel, mem);
    } else {
      return null;
    }
  }
}

/** Variadic fixnum product loop for `*` with 2+ arguments; returns `(list t prod fuel mem)` or `nil` on overflow/non-fixnum. */
// local
function xaFevMulLoop(xs: unknown, acc: unknown, fuel: unknown, mem: unknown): unknown {
  if ((xs === null)) {
    return [true, acc, fuel, mem];
  } else if ((!al_truthy(xaFevFixp(head(xs))))) {
    return null;
  } else {
    const b = head(xs);
    if (((acc >= -100000000n) && (acc <= 100000000n) && (b >= -100000000n) && (b <= 100000000n))) {
      return xaFevMulLoop(tail(xs), al_wrap((acc * b)), fuel, mem);
    } else {
      return null;
    }
  }
}

/** Safe fixnum arithmetic & comparisons; returns `(list t val fuel mem)` or `nil` on overflow/bignum/div0. */
// local
function xaFevBiNum(hn: unknown, args: unknown, fuel: unknown, mem: unknown): unknown {
  if ((al_equal(hn, "+") && pairp(args) && pairp(tail(args)))) {
    return xaFevSumLoop(args, 0n, fuel, mem);
  } else if ((al_equal(hn, "*") && pairp(args) && pairp(tail(args)))) {
    return xaFevMulLoop(args, 1n, fuel, mem);
  } else if ((pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
    const a = head(args);
    const b = nth(1n, args);
    if ((al_truthy(xaFevFixp(a)) && al_truthy(xaFevFixp(b)))) {
      if (al_equal(hn, "fx+")) {
        const r = (a + b);
        if (al_truthy(xaFixnumFits(r))) {
          return [true, r, fuel, mem];
        } else {
          return null;
        }
      } else if ((al_equal(hn, "fx-") || al_equal(hn, "-"))) {
        const r = (a - b);
        if (al_truthy(xaFixnumFits(r))) {
          return [true, r, fuel, mem];
        } else {
          return null;
        }
      } else if (al_equal(hn, "fx*")) {
        if (((a >= -100000000n) && (a <= 100000000n) && (b >= -100000000n) && (b <= 100000000n))) {
          return [true, al_wrap((a * b)), fuel, mem];
        } else {
          return null;
        }
      } else if (al_equal(hn, "fx/")) {
        if ((b === 0n)) {
          return null;
        } else {
          return [true, al_wrap(al_div(a, b)), fuel, mem];
        }
      } else if (al_equal(hn, "/")) {
        if ((b === 0n)) {
          return null;
        } else {
          const r = al_div(a, b);
          if (al_truthy(xaFixnumFits(r))) {
            return [true, r, fuel, mem];
          } else {
            return null;
          }
        }
      } else if ((al_equal(hn, "fxmod") || al_equal(hn, "mod"))) {
        if ((b === 0n)) {
          return null;
        } else {
          return [true, al_mod(a, b), fuel, mem];
        }
      } else if ((al_equal(hn, "fx=") || al_equal(hn, "="))) {
        return [true, al_bool((a === b)), fuel, mem];
      } else if ((al_equal(hn, "fx<") || al_equal(hn, "<"))) {
        return [true, al_bool((a < b)), fuel, mem];
      } else if ((al_equal(hn, "fx>") || al_equal(hn, ">"))) {
        return [true, al_bool((a > b)), fuel, mem];
      } else if ((al_equal(hn, "fx<=") || al_equal(hn, "<="))) {
        return [true, al_bool((a <= b)), fuel, mem];
      } else if ((al_equal(hn, "fx>=") || al_equal(hn, ">="))) {
        return [true, al_bool((a >= b)), fuel, mem];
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

/** True when `v` is an internal direct-host evaluator closure object (must never leak as a vector or AST datum). */
export function xaFevCloP(v: unknown): unknown {
  return (vecp(v) && (al_bool((al_len(v) === 4n)) && al_eq(al_vec_ref(v, 0n), sym("__fev_clo"))));
}

/** True when any node in bounded worklist `stk` is an internal direct-host closure object. */
export function xaFevHasCloP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (al_truthy(xaFevCloP(x))) {
      return true;
    } else if (pairp(x)) {
      return xaFevHasCloP(cons(head(x), cons(tail(x), rem)));
    } else {
      return xaFevHasCloP(rem);
    }
  }
}

/** Validate a proper list of strings for `bytes-concat` while charging fuel and summing byte lengths. */
// local
function xaFevSafeBcatScan(xs: unknown, tot: unknown, fuel: unknown, mem: unknown): unknown {
  if (((fuel <= 0n) || (mem <= 0n))) {
    return null;
  } else if ((xs === null)) {
    return cons(tot, fuel);
  } else if ((pairp(xs) && stringp(head(xs)))) {
    const nt = al_wrap((tot + al_len(head(xs))));
    if ((al_wrap((mem - al_wrap((nt + 32n)))) <= 0n)) {
      return null;
    } else {
      return xaFevSafeBcatScan(tail(xs), nt, al_wrap((fuel - 1n)), mem);
    }
  } else {
    return null;
  }
}

/** Safe string/symbol/index builtins charging fuel & allocation bytes and rejecting bignum indices cleanly. */
// local
function xaFevBiStr(hn: unknown, args: unknown, n: unknown, fuel: unknown, mem: unknown): unknown {
  if (al_equal(hn, "str")) {
    if (((n === 1n) &&
      al_truthy((() => {
        const a = head(args);
        return (al_bool((a === null)) || (al_eq(a, true) || (symbolp(a) || (stringp(a) || numberp(a)))));
      })()))) {
      const s = al_str(head(args));
      const m1 = al_wrap((mem - al_wrap((al_len(s) + 32n))));
      if ((m1 <= 0n)) {
        return null;
      } else {
        return [true, s, fuel, m1];
      }
    } else {
      return null;
    }
  } else if (al_equal(hn, "symbol-to-string")) {
    if (((n === 1n) && symbolp(head(args)))) {
      const s = symbolToString(head(args));
      const m1 = al_wrap((mem - al_wrap((al_len(s) + 32n))));
      if ((m1 <= 0n)) {
        return null;
      } else {
        return [true, s, fuel, m1];
      }
    } else {
      return null;
    }
  } else if (al_equal(hn, "bytes-byte")) {
    if (((n === 1n) &&
      al_truthy(xaFevFixp(head(args))) &&
      (head(args) >= 0n) &&
      (head(args) <= 255n) &&
      (mem > 32n))) {
      return [true, bytesByte(head(args)), fuel, al_wrap((mem - 32n))];
    } else {
      return null;
    }
  } else if (al_equal(hn, "bytes-u32")) {
    if (((n === 1n) &&
      al_truthy(xaFevFixp(head(args))) &&
      (head(args) >= 0n) &&
      (head(args) <= 4294967295n) &&
      (mem > 32n))) {
      return [true, bytesU32(head(args)), fuel, al_wrap((mem - 32n))];
    } else {
      return null;
    }
  } else if (al_equal(hn, "bytes-concat")) {
    if ((n === 1n)) {
      const sc = xaFevSafeBcatScan(head(args), 0n, fuel, mem);
      if ((sc === null)) {
        return null;
      } else {
        const m1 = al_wrap((mem - al_wrap((head(sc) + 32n))));
        if ((m1 <= 0n)) {
          return null;
        } else {
          return [true, bytesConcat(head(args)), tail(sc), m1];
        }
      }
    } else {
      return null;
    }
  } else if ((al_equal(hn, "sym") || al_equal(hn, "string-to-symbol"))) {
    if (((n === 1n) &&
      stringp(head(args)) &&
      (al_len(head(args)) > 0n) &&
      (al_len(head(args)) <= 4096n))) {
      const m1 = al_wrap((mem - al_wrap((al_len(head(args)) + 32n))));
      if ((m1 <= 0n)) {
        return null;
      } else {
        return [true, stringToSymbol(head(args)), fuel, m1];
      }
    } else if ((al_equal(hn, "sym") && (n === 1n) && symbolp(head(args)))) {
      return [true, head(args), fuel, mem];
    } else {
      return null;
    }
  } else if (al_equal(hn, "string-downcase")) {
    if (((n === 1n) && stringp(head(args)))) {
      const ln = al_len(head(args));
      const f1 = al_wrap((fuel - al_wrap((1n + (ln >> 4n)))));
      const m1 = al_wrap((mem - al_wrap((ln + 32n))));
      if (((f1 <= 0n) || (m1 <= 0n))) {
        return null;
      } else {
        return [true, stringDowncase(head(args)), f1, m1];
      }
    } else {
      return null;
    }
  } else if ((al_equal(hn, "cat") || al_equal(hn, "string-append"))) {
    return xaFevSafeCat(args, 0n, null, fuel, mem);
  } else if ((al_equal(hn, "len") || al_equal(hn, "length") || al_equal(hn, "string-length"))) {
    if ((n === 1n)) {
      const a = head(args);
      if (stringp(a)) {
        return [true, al_len(a), fuel, mem];
      } else if (((!(al_equal(hn, "string-length"))) && vecp(a) && (!al_truthy(xaFevCloP(a))))) {
        return [true, al_len(a), fuel, mem];
      } else if (((!(al_equal(hn, "string-length"))) && ((a === null) || pairp(a)))) {
        const pl = xaFevPlenLim(a, 0n, fuel);
        if ((pl >= 0n)) {
          return [true, pl, al_wrap((fuel - al_wrap((pl + 1n)))), mem];
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if ((al_equal(hn, "sub") || al_equal(hn, "substring"))) {
    if (((n === 3n) &&
      stringp(head(args)) &&
      al_truthy(xaFevFixp(nth(1n, args))) &&
      al_truthy(xaFevFixp(nth(2n, args))))) {
      const s = head(args);
      const i = nth(1n, args);
      const j = nth(2n, args);
      if (((i >= 0n) && (i <= j) && (j <= al_len(s)))) {
        const m1 = al_wrap((mem - al_wrap((al_wrap((j - i)) + 32n))));
        if ((m1 <= 0n)) {
          return null;
        } else {
          return [true, al_sub(s, i, j), fuel, m1];
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if (al_equal(hn, "string-find")) {
    if (((n === 3n) &&
      stringp(head(args)) &&
      stringp(nth(1n, args)) &&
      al_truthy(xaFevFixp(nth(2n, args))))) {
      const s = head(args);
      const i = nth(2n, args);
      if (((i >= 0n) && (i <= al_len(s)))) {
        return [true, stringFind(s, nth(1n, args), i), fuel, mem];
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if (al_equal(hn, "string-eq-at")) {
    if (((n === 3n) &&
      stringp(head(args)) &&
      al_truthy(xaFevFixp(nth(1n, args))) &&
      stringp(nth(2n, args)) &&
      (nth(1n, args) >= 0n))) {
      return [true, stringEqAt(head(args), nth(1n, args), nth(2n, args)), fuel, mem];
    } else {
      return null;
    }
  } else if ((al_equal(hn, "char-code-at") || al_equal(hn, "byte") || al_equal(hn, "at"))) {
    if (((n === 2n) && al_truthy(xaFevFixp(nth(1n, args))))) {
      const a = head(args);
      const i = nth(1n, args);
      if ((stringp(a) && (i >= 0n) && (i < al_len(a)))) {
        return [true, al_at(a, i), fuel, mem];
      } else if ((al_equal(hn, "at") && vecp(a) && (!al_truthy(xaFevCloP(a))) && (i >= 0n) && (i < al_len(a)))) {
        return [true, al_vec_ref(a, i), fuel, mem];
      } else if ((al_equal(hn, "at") && pairp(a))) {
        return xaFevSafeNth(i, a, fuel, mem);
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if (al_equal(hn, "format-sexp")) {
    if ((n === 1n)) {
      const cap = ((fuel < 8192n) ? fuel : 8192n);
      const rem = xaFevTreeOk([head(args)], cap);
      if ((rem < 0n)) {
        return null;
      } else {
        const fs = formatSexp(head(args));
        const m1 = al_wrap((mem - al_wrap((al_len(fs) + 32n))));
        if ((m1 <= 0n)) {
          return null;
        } else {
          return [true, fs, al_wrap((fuel - al_wrap((cap - rem)))), m1];
        }
      }
    } else {
      return null;
    }
  } else {
    return xaFevBiNum(hn, args, fuel, mem);
  }
}

/** Fast symbol-keyed dispatch for hot pure builtins in `xa-fev-apply-call`, falling back to string-keyed `xa-fev-apply-bi`. */
export function xaFevApplyBiSym(hd: unknown, args: unknown, fuel: unknown, mem: unknown): unknown {
  if (((fuel <= 1n) || (mem <= 0n))) {
    return null;
  } else if (al_eq(hd, sym("cons"))) {
    if ((pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null) && (mem > 32n))) {
      return [true, cons(head(args), head(tail(args))), al_wrap((fuel - 3n)), al_wrap((mem - 32n))];
    } else {
      return null;
    }
  } else if (al_eq(hd, sym("car"))) {
    if ((pairp(args) && (tail(args) === null) && pairp(head(args)))) {
      return [true, head(head(args)), al_wrap((fuel - 2n)), mem];
    } else {
      return null;
    }
  } else if (al_eq(hd, sym("cdr"))) {
    if ((pairp(args) && (tail(args) === null) && pairp(head(args)))) {
      return [true, tail(head(args)), al_wrap((fuel - 2n)), mem];
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("null")) || al_eq(hd, sym("not")))) {
    if ((pairp(args) && (tail(args) === null))) {
      return [true, al_bool((head(args) === null)), al_wrap((fuel - 2n)), mem];
    } else {
      return null;
    }
  } else if (al_eq(hd, sym("byte"))) {
    if ((pairp(args) &&
      pairp(tail(args)) &&
      (tail(tail(args)) === null) &&
      stringp(head(args)) &&
      al_truthy(xaFevFixp(head(tail(args)))))) {
      const s = head(args);
      const i = head(tail(args));
      if (((i >= 0n) && (i < al_len(s)))) {
        return [true, al_at(s, i), al_wrap((fuel - 3n)), mem];
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("=")) || al_eq(hd, sym("fx=")))) {
    if ((pairp(args) &&
      pairp(tail(args)) &&
      (tail(tail(args)) === null) &&
      al_truthy(xaFevFixp(head(args))) &&
      al_truthy(xaFevFixp(head(tail(args)))))) {
      return [true, al_bool((head(args) === head(tail(args)))), al_wrap((fuel - 3n)), mem];
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("<")) || al_eq(hd, sym("fx<")))) {
    if ((pairp(args) &&
      pairp(tail(args)) &&
      (tail(tail(args)) === null) &&
      al_truthy(xaFevFixp(head(args))) &&
      al_truthy(xaFevFixp(head(tail(args)))))) {
      return [true, al_bool((head(args) < head(tail(args)))), al_wrap((fuel - 3n)), mem];
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym(">=")) || al_eq(hd, sym("fx>=")))) {
    if ((pairp(args) &&
      pairp(tail(args)) &&
      (tail(tail(args)) === null) &&
      al_truthy(xaFevFixp(head(args))) &&
      al_truthy(xaFevFixp(head(tail(args)))))) {
      return [true, al_bool((head(args) >= head(tail(args)))), al_wrap((fuel - 3n)), mem];
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("<=")) || al_eq(hd, sym("fx<=")))) {
    if ((pairp(args) &&
      pairp(tail(args)) &&
      (tail(tail(args)) === null) &&
      al_truthy(xaFevFixp(head(args))) &&
      al_truthy(xaFevFixp(head(tail(args)))))) {
      return [true, al_bool((head(args) <= head(tail(args)))), al_wrap((fuel - 3n)), mem];
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("+")) || al_eq(hd, sym("fx+")))) {
    if ((pairp(args) &&
      pairp(tail(args)) &&
      (tail(tail(args)) === null) &&
      al_truthy(xaFevFixp(head(args))) &&
      al_truthy(xaFevFixp(head(tail(args)))))) {
      const r = (head(args) + head(tail(args)));
      if (al_truthy(xaFixnumFits(r))) {
        return [true, r, al_wrap((fuel - 3n)), mem];
      } else {
        return null;
      }
    } else {
      return xaFevApplyBi(al_str(hd), args, fuel, mem);
    }
  } else if ((al_eq(hd, sym("-")) || al_eq(hd, sym("fx-")))) {
    if ((pairp(args) &&
      pairp(tail(args)) &&
      (tail(tail(args)) === null) &&
      al_truthy(xaFevFixp(head(args))) &&
      al_truthy(xaFevFixp(head(tail(args)))))) {
      const r = (head(args) - head(tail(args)));
      if (al_truthy(xaFixnumFits(r))) {
        return [true, r, al_wrap((fuel - 3n)), mem];
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if (al_eq(hd, sym("bytes-byte"))) {
    if ((pairp(args) &&
      (tail(args) === null) &&
      al_truthy(xaFevFixp(head(args))) &&
      (head(args) >= 0n) &&
      (head(args) <= 255n) &&
      (mem > 32n))) {
      return [true, bytesByte(head(args)), al_wrap((fuel - 2n)), al_wrap((mem - 32n))];
    } else {
      return null;
    }
  } else {
    return xaFevApplyBi(al_str(hd), args, fuel, mem);
  }
}

/**
 * Apply a pure builtin `hn` to evaluated argument list `args` charging fuel & allocation bytes; returns
 * `(list t val rem-fuel rem-mem)` or `nil` to fall back cleanly to the sandbox JIT.
 */
export function xaFevApplyBi(hn: unknown, args: unknown, fuel: unknown, mem: unknown): unknown {
  const n = xaFevPlenLim(args, 0n, fuel);
  if ((n < 0n)) {
    return null;
  } else {
    const f1 = al_wrap((fuel - al_wrap((n + 1n))));
    if (((f1 <= 0n) || (mem <= 0n))) {
      return null;
    } else if (al_equal(hn, "cons")) {
      if (((n === 2n) && (mem > 32n))) {
        return [true, cons(head(args), nth(1n, args)), f1, al_wrap((mem - 32n))];
      } else {
        return null;
      }
    } else if (al_equal(hn, "car")) {
      if (((n === 1n) && pairp(head(args)))) {
        return [true, head(head(args)), f1, mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "cdr")) {
      if (((n === 1n) && pairp(head(args)))) {
        return [true, tail(head(args)), f1, mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "caar")) {
      if (((n === 1n) && pairp(head(args)) && pairp(head(head(args))))) {
        return [true, head(head(head(args))), f1, mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "cadr")) {
      if (((n === 1n) && pairp(head(args)) && pairp(tail(head(args))))) {
        return [true, head(tail(head(args))), f1, mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "cdar")) {
      if (((n === 1n) && pairp(head(args)) && pairp(head(head(args))))) {
        return [true, tail(head(head(args))), f1, mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "cddr")) {
      if (((n === 1n) && pairp(head(args)) && pairp(tail(head(args))))) {
        return [true, tail(tail(head(args))), f1, mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "list")) {
      const m1 = al_wrap((mem - al_wrap((n * 32n))));
      if ((m1 <= 0n)) {
        return null;
      } else {
        return [true, args, f1, m1];
      }
    } else if (al_equal(hn, "append")) {
      return xaFevSafeAppendLoop(args, null, f1, mem);
    } else if (al_equal(hn, "reverse")) {
      if ((n === 1n)) {
        const pl = xaFevPlenLim(head(args), 0n, f1);
        if ((pl < 0n)) {
          return null;
        } else {
          const m1 = al_wrap((mem - al_wrap((pl * 32n))));
          if ((m1 <= 0n)) {
            return null;
          } else {
            return [true, reverse(head(args)), al_wrap((f1 - al_wrap((pl + 1n)))), m1];
          }
        }
      } else {
        return null;
      }
    } else if (al_equal(hn, "nth")) {
      if (((n === 2n) && al_truthy(xaFevFixp(head(args))))) {
        return xaFevSafeNth(head(args), nth(1n, args), f1, mem);
      } else {
        return null;
      }
    } else if ((al_equal(hn, "null") || al_equal(hn, "not"))) {
      if ((n === 1n)) {
        return [true, al_bool((head(args) === null)), f1, mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "pairp")) {
      if ((n === 1n)) {
        return [true, pairp(head(args)), f1, mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "symbolp")) {
      if ((n === 1n)) {
        return [true, symbolp(head(args)), f1, mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "stringp")) {
      if ((n === 1n)) {
        return [true, stringp(head(args)), f1, mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "numberp")) {
      if ((n === 1n)) {
        return [true, numberp(head(args)), f1, mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "f64p")) {
      if ((n === 1n)) {
        return [true, f64p(head(args)), f1, mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "vecp")) {
      if (((n === 1n) && (!al_truthy(xaFevCloP(head(args)))))) {
        return [true, vecp(head(args)), f1, mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "eq")) {
      if ((n === 2n)) {
        const a = head(args);
        const b = nth(1n, args);
        if ((al_truthy(xaFevCloP(a)) || al_truthy(xaFevCloP(b)))) {
          return null;
        } else if (al_eq(a, b)) {
          return [true, true, f1, mem];
        } else if (((stringp(a) && stringp(b)) ||
          (f64p(a) && f64p(b)) ||
          (numberp(a) && numberp(b) && (!al_truthy(xaFevFixp(a))) && (!al_truthy(xaFevFixp(b)))))) {
          return null;
        } else {
          return [true, null, f1, mem];
        }
      } else {
        return null;
      }
    } else if (al_equal(hn, "equal")) {
      if (((n === 2n) && (!al_truthy(xaFevCloP(head(args)))) && (!(al_truthy(xaFevCloP(nth(1n, args))))))) {
        const r = xaFevSafeEqual([cons(head(args), nth(1n, args))], f1);
        if ((r === null)) {
          return null;
        } else {
          return [true, nth(1n, r), nth(2n, r), mem];
        }
      } else {
        return null;
      }
    } else if (al_equal(hn, "member")) {
      if ((n === 2n)) {
        const r = xaFevSafeMember(head(args), nth(1n, args), f1);
        if ((r === null)) {
          return null;
        } else {
          return [true, nth(1n, r), nth(2n, r), mem];
        }
      } else {
        return null;
      }
    } else if (al_equal(hn, "assoc")) {
      if ((n === 2n)) {
        return xaFevSafeAssoc(head(args), nth(1n, args), f1, mem);
      } else {
        return null;
      }
    } else if (al_equal(hn, "__xam_mg")) {
      if (((n === 2n) &&
        numberp(head(args)) &&
        (!f64p(head(args))) &&
        stringp(nth(1n, args)) &&
        (al_len(nth(1n, args)) <= 1024n))) {
        const res = stringToSymbol(("__mg_" + (al_str(head(args)) + ("_" + nth(1n, args)))));
        const m1 = al_wrap((mem - 64n));
        if ((m1 <= 0n)) {
          return null;
        } else {
          return [true, res, f1, m1];
        }
      } else {
        return null;
      }
    } else if (al_equal(hn, "__xam_spl")) {
      if ((n === 1n)) {
        const pl = xaFevPlenLim(head(args), 0n, f1);
        if ((pl >= 0n)) {
          return [true, head(args), al_wrap((f1 - al_wrap((pl + 1n)))), mem];
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if (al_equal(hn, "xa-std-proper-list-p")) {
      if ((n === 1n)) {
        const pl = xaFevPlenLim(head(args), 0n, f1);
        if ((pl >= 0n)) {
          return [true, true, al_wrap((f1 - al_wrap((pl + 1n)))), mem];
        } else if ((pl === -1n)) {
          return [true, null, f1, mem];
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if (al_equal(hn, "__xam_len")) {
      if (((n === 2n) && al_truthy(xaFevFixp(nth(1n, args))))) {
        const pl = xaFevPlenLim(head(args), 0n, f1);
        if ((pl >= 0n)) {
          return [true, al_wrap((nth(1n, args) + pl)), al_wrap((f1 - al_wrap((pl + 1n)))), mem];
        } else if ((pl === -1n)) {
          return [true, -1n, f1, mem];
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if (al_equal(hn, "__xam_drop")) {
      if (((n === 2n) && al_truthy(xaFevFixp(head(args))) && (head(args) >= 0n) && (head(args) < f1))) {
        return [true, xaFevDrop(head(args), nth(1n, args)), al_wrap((f1 - head(args))), mem];
      } else {
        return null;
      }
    } else if (al_equal(hn, "error")) {
      return null;
    } else {
      return xaFevBiStr(hn, args, n, f1, mem);
    }
  }
}

/** Add `__mg_<id>_*` symbol `x` to `am` when valid (generic `>=` handles bignum ids safely). */
// local
function xaUmacFwMgAdd(x: unknown, am: unknown): unknown {
  if (symbolp(x)) {
    const s = stringDowncase(al_str(x));
    if (((al_len(s) >= 7n) &&
      al_truthy(stringEqAt(s, 0n, "__mg_")) &&
      (xaUmacParseMgIdLoop(s, 5n, al_len(s), 0n) >= 0n))) {
      return mapPut(am, s, true);
    } else {
      return am;
    }
  } else {
    return am;
  }
}

/** Collect all `__mg_<id>_*` symbols across AST worklist into map `am`. */
export function xaUmacFwMgc(x: unknown, rem: unknown, am: unknown): unknown {
  if (pairp(x)) {
    const a = head(x);
    if ((pairp(a) || vecp(a))) {
      return xaUmacFwMgc(a, cons(tail(x), rem), am);
    } else {
      return xaUmacFwMgc(tail(x), rem, xaUmacFwMgAdd(a, am));
    }
  } else if (vecp(x)) {
    const r2 = xaUmacPushVec(x, 0n, al_len(x), rem);
    if ((r2 === null)) {
      return am;
    } else {
      return xaUmacFwMgc(head(r2), tail(r2), am);
    }
  } else if ((rem === null)) {
    return xaUmacFwMgAdd(x, am);
  } else {
    return xaUmacFwMgc(head(rem), tail(rem), xaUmacFwMgAdd(x, am));
  }
}

/**
 * Budget-charged check whether `s` is derived from a gensym prefix in `am` (`__mg_<id>_<pfx><non-alnum>...`);
 * returns `(cons matched-bool rem-bud)` or `nil` when `bud` is exhausted (sealing O(N^2) long-symbol CPU DoS).
 */
// local
function xaUmacFwDerivedBud(s: unknown, am: unknown, i: unknown, n: unknown, bud: unknown): unknown {
  if ((bud <= 0n)) {
    return null;
  } else if ((i >= n)) {
    return cons(null, bud);
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return al_bool((!(((c >= 48n) && (c <= 57n)) || ((c >= 97n) && (c <= 122n)) || ((c >= 65n) && (c <= 90n)))));
  })())) {
    const b1 = al_wrap((bud - al_wrap((i + 1n))));
    if ((b1 <= 0n)) {
      return null;
    } else if (am.has(al_sub(s, 0n, i))) {
      return cons(true, b1);
    } else {
      return xaUmacFwDerivedBud(s, am, al_wrap((i + 1n)), n, b1);
    }
  } else {
    return xaUmacFwDerivedBud(s, am, al_wrap((i + 1n)), n, al_wrap((bud - 1n)));
  }
}

/** True when `sh` is one of the allowed `__xa_b_<builtin>` alias heads in macro output. */
// local
function xaUmacFwOkBiP(sh: unknown): unknown {
  return (
    (al_len(sh) > 7n)
      ? (
        al_truthy(stringEqAt(sh, 0n, "__xa_b_"))
          ? (() => {
            const bn = al_sub(sh, 7n, al_len(sh));
            return (
              al_bool((stringFind(bn, "|", 0n) < 0n)) &&
              al_bool((stringFind(
                "|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|shm-ring-attach|shm-ring-call|shm-ring-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|",
                ("|" + (bn + "|")),
                0n
              ) >= 0n))
            );
          })()
          : null
      )
      : null
  );
}

/** Check whether lowercase symbol `target` appears anywhere in bounded AST worklist `stk`. */
// local
function xaUmacFwSymInP(stk: unknown, target: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      if (al_equal(stringDowncase(al_str(x)), target)) {
        return true;
      } else {
        return xaUmacFwSymInP(rem, target);
      }
    } else if (pairp(x)) {
      return xaUmacFwSymInP(cons(head(x), cons(tail(x), rem)), target);
    } else if (vecp(x)) {
      return xaUmacFwSymInP(xaUmacPushVec(x, 0n, al_len(x), rem), target);
    } else {
      return xaUmacFwSymInP(rem, target);
    }
  }
}

/**
 * Bounded check that macro input `args` stays within `rem-nodes` (16,384) and nesting `max-d` (256), matching
 * sandbox pre-checks so oversized inputs fall back immediately to the real OS sandbox.
 */
export function xaUmacFwArgOkP(stk: unknown, remN: unknown, maxD: unknown): unknown {
  if ((remN <= 0n)) {
    return null;
  } else if ((stk === null)) {
    return true;
  } else {
    const it = head(stk);
    const x = head(it);
    const d = tail(it);
    const rem = tail(stk);
    if ((d > maxD)) {
      return null;
    } else if (pairp(x)) {
      return xaUmacFwArgOkP(cons(cons(head(x), al_wrap((d + 1n))), cons(cons(tail(x), d), rem)), al_wrap((remN - 1n)), maxD);
    } else if (vecp(x)) {
      return null;
    } else if ((symbolp(x) && (al_len(al_str(x)) > 4096n))) {
      return null;
    } else if ((stringp(x) && (al_len(x) > 4096n))) {
      return null;
    } else {
      return xaUmacFwArgOkP(rem, al_wrap((remN - 1n)), maxD);
    }
  }
}

/**
 * Compiled host mirror of `__xam_chk_out_l`: validates hygiene, privacy, gensyms (bignum-safe and budget-charged),
 * serializability, tree node budget `bud`, and nesting depth `<= 256`; returns `(cons gm rem-bud)` or `nil` on fallback.
 */
export function xaUmacFchkOutL(stk: unknown, args: unknown, mid: unknown, am: unknown, hn: unknown, ctx: unknown, gm: unknown, bud: unknown): unknown {
  if ((bud <= 0n)) {
    return null;
  } else if ((stk === null)) {
    return cons(gm, bud);
  } else {
    const it = head(stk);
    const x = head(it);
    const d = tail(it);
    const rem = tail(stk);
    const b1 = al_wrap((bud - 1n));
    if ((d > 256n)) {
      return null;
    } else if (symbolp(x)) {
      const s = stringDowncase(al_str(x));
      const sn = al_len(s);
      if ((sn > 4096n)) {
        return null;
      } else if (((sn >= 5n) &&
        (al_truthy(stringEqAt(s, 0n, "__xa_")) ||
          ((sn >= 6n) && al_truthy(stringEqAt(s, 0n, "__xam_")))))) {
        return null;
      } else if (al_truthy((() => {
        const pm = ((al_at(ctx, 2n)).get(s) ?? null);
        return (
          al_bool((!(pm === null))) &&
          (
            al_bool((!(al_equal(pm, ((al_at(ctx, 3n)).get(hn) ?? null))))) &&
            al_bool((xaUmacFwSymInP([args], s) === null))
          )
        );
      })())) {
        return null;
      } else if (((sn >= 7n) && al_truthy(stringEqAt(s, 0n, "__mg_")))) {
        const id = xaUmacParseMgIdLoop(s, 5n, sn, 0n);
        if ((id < 0n)) {
          return xaUmacFchkOutL(rem, args, mid, am, hn, ctx, gm, b1);
        } else if (al_equal(id, mid)) {
          return xaUmacFchkOutL(rem, args, mid, am, hn, ctx, mapPut(gm, s, mid), b1);
        } else {
          const am2 = (
            numberp(am)
              ? xaObjX64StrSet(((al_at(ctx, 4n)).get(hn) ?? null), xaUmacFwMgc(args, null, new Map()))
              : am
          );
          if (am2.has(s)) {
            return xaUmacFchkOutL(rem, args, mid, am2, hn, ctx, gm, b1);
          } else {
            const dr = xaUmacFwDerivedBud(s, am2, 7n, sn, al_wrap((b1 - sn)));
            if (((!(dr === null)) &&
              al_truthy(head(dr)) &&
              al_truthy((() => {
                const ow = (gm.get(s) ?? null);
                return (al_bool((ow === null)) || al_equal(ow, mid));
              })()))) {
              return xaUmacFchkOutL(rem, args, mid, am2, hn, ctx, mapPut(gm, s, mid), tail(dr));
            } else {
              return null;
            }
          }
        }
      } else {
        return xaUmacFchkOutL(rem, args, mid, am, hn, ctx, gm, b1);
      }
    } else if (pairp(x)) {
      if ((symbolp(head(x)) &&
        al_truthy((() => {
          const sh = stringDowncase(al_str(head(x)));
          return (al_equal(sh, "__xa_vec_lit") ? true : xaUmacFwOkBiP(sh));
        })()))) {
        return xaUmacFchkOutL(cons(cons(tail(x), al_wrap((d + 1n))), rem), args, mid, am, hn, ctx, gm, b1);
      } else {
        return xaUmacFchkOutL(cons(cons(head(x), al_wrap((d + 1n))), cons(cons(tail(x), d), rem)), args, mid, am, hn, ctx, gm, b1);
      }
    } else if (vecp(x)) {
      return null;
    } else if (((x === null) || numberp(x) || f64p(x) || stringp(x))) {
      return xaUmacFchkOutL(rem, args, mid, am, hn, ctx, gm, b1);
    } else {
      return null;
    }
  }
}

/** True when symbol string `s` (length `n`) spells `module`, `import`, `newtype`, or `<alias>/newtype` (case-insensitive). */
// local
function xaUmacDeclCandP(s: unknown, n: bigint): boolean {
  if ((n === 6n)) {
    const c0 = al_at(s, 0n);
    const c1 = al_at(s, 1n);
    if ((((c0 === 109n) || (c0 === 77n)) && ((c1 === 111n) || (c1 === 79n)))) {
      return al_equal(stringDowncase(s), "module");
    } else if ((((c0 === 105n) || (c0 === 73n)) && ((c1 === 109n) || (c1 === 77n)))) {
      return al_equal(stringDowncase(s), "import");
    } else {
      return null;
    }
  } else if ((n === 7n)) {
    const c0 = al_at(s, 0n);
    const c1 = al_at(s, 1n);
    return (
      (al_bool((c0 === 110n)) || al_bool((c0 === 78n))) &&
      ((al_bool((c1 === 101n)) || al_bool((c1 === 69n))) && al_equal(stringDowncase(s), "newtype"))
    );
  } else if (((n > 8n) && (al_at(s, al_wrap((n - 8n))) === 47n))) {
    const c1 = al_at(s, al_wrap((n - 7n)));
    const c2 = al_at(s, al_wrap((n - 6n)));
    return (
      ((c1 === 110n) || (c1 === 78n))
        ? (
          ((c2 === 101n) || (c2 === 69n))
            ? stringEqAt(stringDowncase(s), al_wrap((n - 8n)), "/newtype")
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Inspect symbol `x` and update fused prescan flags (bit 2: `__*`, bit 32: `__mg_*`). */
// local
function xaUmacPsSym(x: unknown, fl: bigint): bigint {
  const s = al_str(x);
  const n = al_len(s);
  if (((n >= 2n) && (al_at(s, 0n) === 95n) && (al_at(s, 1n) === 95n))) {
    const fl1 = (fl | 2n);
    if (((n >= 7n) &&
      (al_at(s, 4n) === 95n) &&
      al_truthy((() => {
        const c2 = al_at(s, 2n);
        const c3 = al_at(s, 3n);
        return (
          (al_bool((c2 === 109n)) || al_bool((c2 === 77n))) &&
          (al_bool((c3 === 103n)) || al_bool((c3 === 71n)))
        );
      })()))) {
      return (fl1 | 32n);
    } else {
      return fl1;
    }
  } else {
    return fl;
  }
}

/**
 * Fast zero-alloc cdr-spine prescan inside a single form body (below declaration level), updating `fl`
 * (bit 1: vecp or f64p, bit 2: `__*`, bit 4: nested decl head, bit 32: `__mg_*`). Over-approximates across `quote`
 * heads so `case`/`match`/`let` clauses headed by `quote` never bypass `xa-nt-desugar-forms` or `xa-mod-chk-nested-modimp`.
 */
// local
function xaUmacPsWalk(x: unknown, isHd: unknown, stk: unknown, fl: bigint): bigint {
  if (pairp(x)) {
    const hd = head(x);
    const tl = tail(x);
    if (pairp(hd)) {
      const hd0 = head(hd);
      const fl1 = (
        (symbolp(hd0) && (!(hd0 === null)))
          ? (() => {
            const s = al_str(hd0);
            const n = al_len(s);
            const fl0 = xaUmacPsSym(hd0, fl);
            if (al_truthy(xaUmacDeclCandP(s, n))) {
              return (fl0 | 4n);
            } else {
              return fl0;
            }
          })()
          : fl
      );
      return xaUmacPsWalk((symbolp(hd0) ? tail(hd) : hd), al_bool((!symbolp(hd0))), ((tl === null) ? stk : cons(cons(tl, null), stk)), fl1);
    } else if ((symbolp(hd) && (!(hd === null)))) {
      const fl0 = xaUmacPsSym(hd, fl);
      const fl1 = (
        (al_truthy(isHd) && al_truthy(xaUmacDeclCandP(al_str(hd), al_len(al_str(hd)))))
          ? (fl0 | 4n)
          : fl0
      );
      return xaUmacPsWalk(tl, null, stk, fl1);
    } else if (vecp(hd)) {
      return xaUmacPsWalk(tl, null, xaUmacPushVecQ(hd, 0n, al_len(hd), stk), (fl | 1n));
    } else if (f64p(hd)) {
      return xaUmacPsWalk(tl, null, stk, (fl | 1n));
    } else {
      return xaUmacPsWalk(tl, null, stk, fl);
    }
  } else if ((symbolp(x) && (!(x === null)))) {
    const fl1 = xaUmacPsSym(x, fl);
    if ((stk === null)) {
      return fl1;
    } else {
      const it = head(stk);
      return xaUmacPsWalk(head(it), tail(it), tail(stk), fl1);
    }
  } else if (vecp(x)) {
    const s1 = xaUmacPushVecQ(x, 0n, al_len(x), stk);
    const fl1 = (fl | 1n);
    if ((s1 === null)) {
      return fl1;
    } else {
      const it = head(s1);
      return xaUmacPsWalk(head(it), tail(it), tail(s1), fl1);
    }
  } else if (f64p(x)) {
    const fl1 = (fl | 1n);
    if ((stk === null)) {
      return fl1;
    } else {
      const it = head(stk);
      return xaUmacPsWalk(head(it), tail(it), tail(stk), fl1);
    }
  } else if ((stk === null)) {
    return fl;
  } else {
    const it = head(stk);
    return xaUmacPsWalk(head(it), tail(it), tail(stk), fl);
  }
}

/** Push elements of vector `v[i..n)` (`is-hd` true per element) onto prescan stack `stk`. */
// local
function xaUmacPushVecQ(v: unknown, i: bigint, n: bigint, stk: unknown): unknown {
  if ((i >= n)) {
    return stk;
  } else {
    return xaUmacPushVecQ(v, al_wrap((i + 1n)), n, cons(cons(al_at(v, i), true), stk));
  }
}

/** Tail-recursive worker for `xa-umac-prescan-top` using explicit continuation stack `stk` for top-level `(module ...)` bodies. */
// local
function xaUmacPrescanTopStk(forms: unknown, inMod: unknown, stk: unknown, fl: bigint): bigint {
  if ((!pairp(forms))) {
    const fl1 = ((forms === null) ? fl : xaUmacPsWalk(forms, true, null, fl));
    if ((stk === null)) {
      return fl1;
    } else {
      return xaUmacPrescanTopStk(head(head(stk)), tail(head(stk)), tail(stk), fl1);
    }
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)))) {
      const hd = head(f);
      const s = al_str(hd);
      const n = al_len(s);
      const fl0 = xaUmacPsSym(hd, fl);
      if (((n === 6n) &&
        al_truthy((() => {
          const c0 = al_at(s, 0n);
          return (al_bool((c0 === 109n)) || al_bool((c0 === 77n)));
        })()) &&
        al_equal(stringDowncase(s), "module"))) {
        const fl1 = (al_truthy(inMod) ? (fl0 | 12n) : (fl0 | 8n));
        if (((!al_truthy(inMod)) && pairp(tail(f)))) {
          return xaUmacPrescanTopStk(tail(tail(f)), true, cons(cons(rem, null), stk), xaUmacPsWalk(head(tail(f)), true, null, fl1));
        } else {
          return xaUmacPrescanTopStk(rem, inMod, stk, xaUmacPsWalk(tail(f), null, null, fl1));
        }
      } else if (((n === 6n) &&
        al_truthy((() => {
          const c0 = al_at(s, 0n);
          return (al_bool((c0 === 105n)) || al_bool((c0 === 73n)));
        })()) &&
        al_equal(stringDowncase(s), "import"))) {
        return xaUmacPrescanTopStk(rem, inMod, stk, xaUmacPsWalk(tail(f), null, null, (fl0 | 8n)));
      } else if (al_truthy(xaUmacDeclCandP(s, n))) {
        const low = stringDowncase(s);
        const fl1 = (al_truthy(xaNtHeadAnyP(low)) ? (fl0 | 16n) : fl0);
        return xaUmacPrescanTopStk(rem, inMod, stk, xaUmacPsWalk(tail(f), null, null, fl1));
      } else {
        return xaUmacPrescanTopStk(rem, inMod, stk, xaUmacPsWalk(tail(f), null, null, fl0));
      }
    } else {
      return xaUmacPrescanTopStk(rem, inMod, stk, xaUmacPsWalk(f, true, null, fl));
    }
  }
}

/**
 * Scan one top-level or direct module-body form list `forms` for the fused `xa-expand-user-macros-pm` prescan:
 * bit 1 `vecp`, bit 2 non-quoted `__*`, bit 4 nested decl, bit 8 top `module`/`import`, bit 16 top/mod `newtype`, bit 32 `__mg_*`.
 */
export function xaUmacPrescanTop(forms: unknown, inMod: unknown, fl: bigint): bigint {
  return xaUmacPrescanTopStk(forms, inMod, null, fl);
}

/** Fast post-expansion `xa-nt-desugar-forms` skipping `xa-nt-chk-nested` when no `newtype` candidate appears anywhere. */
export function xaUmacNtDesugarFast(forms: unknown): unknown {
  const pf = xaUmacPrescanTop(forms, null, 0n);
  if (((pf & 20n) === 0n)) {
    return forms;
  } else {
    return xaNtDesugarForms(forms);
  }
}

/** Build symbol-keyed `!map` `csym` from candidate map key list `ks` (lowercase symbol -> lowercase name string). */
/** @unique acc: !map, -> !map */
export function xaUmacCmapSyms(ks: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ks === null)) {
    return acc;
  } else {
    return xaUmacCmapSyms(tail(ks), mapPut(acc, stringToSymbol(head(ks)), head(ks)));
  }
}

/** Direct-spine candidate symbol collector caching lowercase non-candidate symbols as `0` in `!map` `csym`. */
// local
/** @unique csym: !map */
function xaUmacSymsInWalk(forms: unknown, cmap: unknown, dups: unknown, x: unknown, stk: unknown, csym: ReadonlyMap<unknown, unknown>, out: unknown): unknown {
  if (pairp(x)) {
    const hd = head(x);
    const tl = tail(x);
    if (pairp(hd)) {
      return xaUmacSymsInWalk(forms, cmap, dups, hd, ((tl === null) ? stk : cons(tl, stk)), csym, out);
    } else if ((symbolp(hd) && (!(hd === null)))) {
      const r0 = (csym.get(hd) ?? null);
      if (al_eq(r0, 0n)) {
        if ((!(tl === null))) {
          return xaUmacSymsInWalk(forms, cmap, dups, tl, stk, csym, out);
        } else if (pairp(stk)) {
          return xaUmacSymsInWalk(forms, cmap, dups, head(stk), tail(stk), csym, out);
        } else {
          return xaUmacSymsInNext(forms, cmap, dups, csym, out);
        }
      } else if ((!(r0 === null))) {
        const o1 = cons(r0, out);
        if ((!(tl === null))) {
          return xaUmacSymsInWalk(forms, cmap, dups, tl, stk, csym, o1);
        } else if (pairp(stk)) {
          return xaUmacSymsInWalk(forms, cmap, dups, head(stk), tail(stk), csym, o1);
        } else {
          return xaUmacSymsInNext(forms, cmap, dups, csym, o1);
        }
      } else {
        const s = al_str(hd);
        const up = xaStrHasUpperP(s, 0n, al_len(s));
        const low = (al_truthy(up) ? stringDowncase(s) : s);
        const hit = (al_truthy(up) ? xaSbHasP(low, cmap) : null);
        const o1 = (al_truthy(hit) ? cons(low, out) : out);
        const c1: ReadonlyMap<unknown, unknown> = mapPut(csym, hd, (al_truthy(hit) ? low : 0n)); // !unique
        if ((!(tl === null))) {
          return xaUmacSymsInWalk(forms, cmap, dups, tl, stk, c1, o1);
        } else if (pairp(stk)) {
          return xaUmacSymsInWalk(forms, cmap, dups, head(stk), tail(stk), c1, o1);
        } else {
          return xaUmacSymsInNext(forms, cmap, dups, c1, o1);
        }
      }
    } else if (vecp(hd)) {
      return xaUmacSymsInWalk(forms, cmap, dups, ((tl === null) ? null : tl), xaUmacPushVec(hd, 0n, al_len(hd), stk), csym, out);
    } else if ((!(tl === null))) {
      return xaUmacSymsInWalk(forms, cmap, dups, tl, stk, csym, out);
    } else if (pairp(stk)) {
      return xaUmacSymsInWalk(forms, cmap, dups, head(stk), tail(stk), csym, out);
    } else {
      return xaUmacSymsInNext(forms, cmap, dups, csym, out);
    }
  } else if ((symbolp(x) && (!(x === null)))) {
    const r0 = (csym.get(x) ?? null);
    if (al_eq(r0, 0n)) {
      if (pairp(stk)) {
        return xaUmacSymsInWalk(forms, cmap, dups, head(stk), tail(stk), csym, out);
      } else {
        return xaUmacSymsInNext(forms, cmap, dups, csym, out);
      }
    } else if ((!(r0 === null))) {
      if (pairp(stk)) {
        return xaUmacSymsInWalk(forms, cmap, dups, head(stk), tail(stk), csym, cons(r0, out));
      } else {
        return xaUmacSymsInNext(forms, cmap, dups, csym, cons(r0, out));
      }
    } else {
      const s = al_str(x);
      const up = xaStrHasUpperP(s, 0n, al_len(s));
      const low = (al_truthy(up) ? stringDowncase(s) : s);
      const hit = (al_truthy(up) ? xaSbHasP(low, cmap) : null);
      const o1 = (al_truthy(hit) ? cons(low, out) : out);
      const c1: ReadonlyMap<unknown, unknown> = mapPut(csym, x, (al_truthy(hit) ? low : 0n)); // !unique
      if (pairp(stk)) {
        return xaUmacSymsInWalk(forms, cmap, dups, head(stk), tail(stk), c1, o1);
      } else {
        return xaUmacSymsInNext(forms, cmap, dups, c1, o1);
      }
    }
  } else if (vecp(x)) {
    const s1 = xaUmacPushVec(x, 0n, al_len(x), stk);
    if (pairp(s1)) {
      return xaUmacSymsInWalk(forms, cmap, dups, head(s1), tail(s1), csym, out);
    } else {
      return xaUmacSymsInNext(forms, cmap, dups, csym, out);
    }
  } else if (pairp(stk)) {
    return xaUmacSymsInWalk(forms, cmap, dups, head(stk), tail(stk), csym, out);
  } else {
    return xaUmacSymsInNext(forms, cmap, dups, csym, out);
  }
}

/** Advance fused non-candidate symbol scan to the next non-prunable top-level form. */
/** @unique csym: !map */
export function xaUmacSymsInNext(forms: unknown, cmap: unknown, dups: unknown, csym: ReadonlyMap<unknown, unknown>, out: unknown): unknown {
  if ((forms === null)) {
    return out;
  } else {
    const f = head(forms);
    if (al_truthy(xaUmacIsPrunableCandP(f, cmap, dups))) {
      return xaUmacSymsInNext(tail(forms), cmap, dups, csym, out);
    } else {
      return xaUmacSymsInWalk(tail(forms), cmap, dups, f, null, csym, out);
    }
  }
}

