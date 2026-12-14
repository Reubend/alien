// [Alien pure view (ts) | 85 fns, 0 structs | 10 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Construct a checked P0 optional runtime manifest record bundling trusted forms, signatures,
 * bridges, handwritten assembly stubs, static data IR, declared data labels, and relocations.
 */
export function xaAcrMkManifest(name: unknown, rtForms: unknown, expectedSigs: unknown, bridgeMap: unknown, extraAsmIr: unknown, asmRoots: unknown, extraDataIr: unknown, dataLabels: unknown, relocTargets: unknown): unknown {
  return [
    name,
    rtForms,
    expectedSigs,
    bridgeMap,
    extraAsmIr,
    asmRoots,
    extraDataIr,
    dataLabels,
    relocTargets
  ];
}

/** Return the manifest identifier string. */
export function xaAcrManName(m: unknown): unknown {
  return nth(0n, m);
}

/** Return the manifest's trusted Alien-S v2 (data ...) and (routine ...) forms. */
export function xaAcrManRtForms(m: unknown): unknown {
  return nth(1n, m);
}

/** Return the manifest's exact-signature allowlist entries: ((name param-types ret-types) ...). */
export function xaAcrManExpectedSigs(m: unknown): unknown {
  return nth(2n, m);
}

/** Return the manifest's user-to-runtime bridge entries: ((user-fn rt-target arity) ...). */
export function xaAcrManBridgeMap(m: unknown): unknown {
  return nth(3n, m);
}

/** Return the manifest's forward x86-64 handwritten ASM IR list. */
export function xaAcrManExtraAsmIr(m: unknown): unknown {
  return nth(4n, m);
}

/** Return the manifest's declared handwritten ASM root entries: ((label param-types ret-types) ...). */
export function xaAcrManAsmRoots(m: unknown): unknown {
  return nth(5n, m);
}

/** Return the manifest's forward x86-64 static .data IR list. */
export function xaAcrManExtraDataIr(m: unknown): unknown {
  return nth(6n, m);
}

/** Return the manifest's declared static .data label list. */
export function xaAcrManDataLabels(m: unknown): unknown {
  return nth(7n, m);
}

/** Return the manifest's declared quad-label relocation target list. */
export function xaAcrManRelocTargets(m: unknown): unknown {
  return nth(8n, m);
}

/** Return (cons t val) for an internal validation success result. */
export function xaAcrOk(v: unknown): unknown {
  return cons(true, v);
}

/** Return (cons nil msg) for an internal fail-closed validation error. */
export function xaAcrErr(msg: unknown): unknown {
  return cons(null, msg);
}

/** True iff a validation result succeeded. */
export function xaAcrOkP(r: unknown): unknown {
  return (pairp(r) && al_bool((!(head(r) === null))));
}

/** Extract parameter type strings from parsed Alien-S v2 parameter descriptors ((nm ty nil) ...). */
export function xaAcrParamTypes(params: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    return xaAcrParamTypes(tail(params), cons(nth(1n, head(params)), acc));
  }
}

/** True iff every element of a type-name list equals "val". */
export function xaAcrAllValTypesP(tys: unknown): unknown {
  if ((tys === null)) {
    return true;
  } else if ((!(al_equal(head(tys), "val")))) {
    return null;
  } else {
    return xaAcrAllValTypesP(tail(tys));
  }
}

/** Collect (entry ...) alias strings from parsed Alien-S v2 routine attrs. */
export function xaAcrCollectEntryAliases(attrs: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else {
    const a = head(attrs);
    if ((pairp(a) && al_equal(head(a), "entry"))) {
      return xaAcrCollectEntryAliases(tail(attrs), xaRevPrepend(tail(a), acc));
    } else {
      return xaAcrCollectEntryAliases(tail(attrs), acc);
    }
  }
}

/** Merge all key-value pairs from map src into map dst (tail-recursive over src keys). */
export function xaAcrMergeMapKeys(ks: unknown, src: unknown, dst: unknown): unknown {
  if ((ks === null)) {
    return dst;
  } else {
    const k = head(ks);
    const hit = xaSbGet(k, src);
    return xaAcrMergeMapKeys(tail(ks), src, ((hit === null) ? dst : xaSbPut(k, tail(hit), dst)));
  }
}

/** Merge map src onto map dst, overwriting matching keys. */
export function xaAcrMergeMap(src: unknown, dst: unknown): unknown {
  return xaAcrMergeMapKeys(mapKeys(src), src, dst);
}

/** Collect label names from stock AIR (data ...) records into a membership map. */
export function xaAcrCollectAirDataNames(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    return xaAcrCollectAirDataNames(tail(items), xaSbPut(nth(0n, head(items)), true, acc));
  }
}

/** Build the complete set of stock .data and AIR (data ...) labels to prevent collisions. */
// local
function xaAcrStockDataNamesFrom(items: unknown): unknown {
  return xaAcrCollectAirDataNames(items, xaAirM4bCollectDataLbls(xaAirM4bRtDataOpts(null, null), new Map()));
}

/**
 * Index trusted stock symbols once and pass the same snapshot to validation and runtime lowering.
 * Returns (validation-result . stock-raw), so no caller can supply a competing stock symbol set.
 */
export function xaAcrPrepareManifest(man: unknown): unknown {
  const stockRaw = xaAirRtFullRawAndLblMap();
  return cons(xaAcrValidateManifestWithStock(man, stockRaw), stockRaw);
}

/** Validate a standalone optional runtime manifest using the compiler's bundled stock runtime. */
export function xaAcrValidateManifest(man: unknown): unknown {
  return head(xaAcrPrepareManifest(man));
}

/** Index expected signature allowlist ((name ptypes rtypes) ...) into a map; fail closed on duplicates. */
export function xaAcrIndexExpectedSigs(xs: unknown, seen: unknown): unknown {
  if ((xs === null)) {
    return xaAcrOk(seen);
  } else {
    const it = head(xs);
    if ((!(pairp(it) && al_truthy(xaAirProperListP(it)) && (xaListLen(it) === 3n) && stringp(nth(0n, it))))) {
      return xaAcrErr("acr-manifest: malformed expected-sigs entry");
    } else {
      const nm = nth(0n, it);
      if ((!(xaSbGet(nm, seen) === null))) {
        return xaAcrErr(("acr-manifest: duplicate expected signature for " + nm));
      } else {
        return xaAcrIndexExpectedSigs(tail(xs), xaSbPut(nm, cons(nth(1n, it), nth(2n, it)), seen));
      }
    }
  }
}

/**
 * Scan normalized x86-64 IR instructions for (label name) [opcode 0] and (quad-label name) [opcode 47].
 * Returns (cons label-map reloc-list) or (xa-acr-err ...) on duplicate label definitions.
 */
export function xaAcrScanAsmIr(insts: unknown, lbls: unknown, relocs: unknown): unknown {
  if ((insts === null)) {
    return xaAcrOk(cons(lbls, reverse(relocs)));
  } else {
    const ins = head(insts);
    const op = (pairp(ins) ? head(ins) : -1n);
    if ((numberp(op) && (op === 0n))) {
      const nm = nth(1n, ins);
      if ((!stringp(nm))) {
        return xaAcrErr("acr-manifest: non-string label in IR");
      } else if ((!(xaSbGet(nm, lbls) === null))) {
        return xaAcrErr(("acr-manifest: duplicate IR label " + nm));
      } else {
        return xaAcrScanAsmIr(tail(insts), xaSbPut(nm, true, lbls), relocs);
      }
    } else if ((numberp(op) && (op === 47n))) {
      const tgt = nth(1n, ins);
      if ((!stringp(tgt))) {
        return xaAcrErr("acr-manifest: non-string quad-label target in IR");
      } else {
        return xaAcrScanAsmIr(tail(insts), lbls, cons(tgt, relocs));
      }
    } else {
      return xaAcrScanAsmIr(tail(insts), lbls, relocs);
    }
  }
}

/** Register and validate (entry ...) aliases for one optional routine against stock and seen sets. */
export function xaAcrValAliases(aliases: unknown, arity: unknown, stockRt: unknown, stockData: unknown, optLbls: unknown, seenSyms: unknown): unknown {
  if ((aliases === null)) {
    return xaAcrOk(cons(optLbls, seenSyms));
  } else {
    const al = head(aliases);
    if ((!stringp(al))) {
      return xaAcrErr("acr-manifest: non-string entry alias");
    } else if ((!(xaSbGet(al, stockRt) === null))) {
      return xaAcrErr(("acr-manifest: entry alias collides with stock routine " + al));
    } else if ((!(xaSbGet(al, stockData) === null))) {
      return xaAcrErr(("acr-manifest: entry alias collides with stock data " + al));
    } else if ((!(xaSbGet(al, seenSyms) === null))) {
      return xaAcrErr(("acr-manifest: duplicate symbol/alias " + al));
    } else {
      return xaAcrValAliases(tail(aliases), arity, stockRt, stockData, xaSbPut(al, [al, null, arity], optLbls), xaSbPut(al, true, seenSyms));
    }
  }
}

/** Validate trusted Alien-S v2 (data ...) and (routine ...) forms against stock symbols and expected-sigs. */
export function xaAcrValRtForms(forms: unknown, expSigs: unknown, stockRt: unknown, stockData: unknown, dataRev: unknown, rformsRev: unknown, optSigs: unknown, optLbls: unknown, seenSyms: unknown, matchedSigs: unknown, rtPtypes: unknown): unknown {
  if ((forms === null)) {
    return xaAcrOk([reverse(dataRev), reverse(rformsRev), optSigs, optLbls, seenSyms, matchedSigs, rtPtypes]);
  } else {
    const f = head(forms);
    if ((!(pairp(f) && al_truthy(xaAirProperListP(f))))) {
      return xaAcrErr("acr-manifest: malformed form in rt-forms");
    } else {
      const kw = xaAirRtKwStr(head(f));
      if (al_equal(kw, "data")) {
        const dr = xaAirParseData(f);
        if (al_truthy(xaAirErrP(dr))) {
          return xaAcrErr(("acr-manifest: invalid data form: " + tail(dr)));
        } else {
          const drec = tail(dr);
          const dnm = nth(0n, drec);
          if ((!(xaSbGet(dnm, stockRt) === null))) {
            return xaAcrErr(("acr-manifest: AIR data collides with stock routine " + dnm));
          } else if ((!(xaSbGet(dnm, stockData) === null))) {
            return xaAcrErr(("acr-manifest: AIR data collides with stock data " + dnm));
          } else if ((!(xaSbGet(dnm, seenSyms) === null))) {
            return xaAcrErr(("acr-manifest: duplicate AIR data symbol " + dnm));
          } else {
            return xaAcrValRtForms(tail(forms), expSigs, stockRt, stockData, cons(drec, dataRev), rformsRev, optSigs, optLbls, xaSbPut(dnm, true, seenSyms), matchedSigs, rtPtypes);
          }
        }
      } else if (al_equal(kw, "routine")) {
        const hdr = xaAirRtParseRoutineHdr(f);
        const nm = nth(0n, hdr);
        const params = nth(1n, hdr);
        const rets = nth(2n, hdr);
        const attrs = nth(3n, hdr);
        const ptypes = xaAcrParamTypes(params, null);
        const arity = xaListLen(ptypes);
        const aliases = xaAcrCollectEntryAliases(attrs, null);
        const ehit = xaSbGet(nm, expSigs);
        if ((!(xaSbGet(nm, stockRt) === null))) {
          return xaAcrErr(("acr-manifest: routine overrides stock symbol " + nm));
        } else if ((!(xaSbGet(nm, stockData) === null))) {
          return xaAcrErr(("acr-manifest: routine collides with stock data " + nm));
        } else if ((!(xaSbGet(nm, seenSyms) === null))) {
          return xaAcrErr(("acr-manifest: duplicate routine " + nm));
        } else if ((ehit === null)) {
          return xaAcrErr(("acr-manifest: routine not in signature allowlist: " + nm));
        } else if (((!(al_equal(ptypes, head(tail(ehit))))) || (!(al_equal(rets, tail(tail(ehit))))))) {
          return xaAcrErr(("acr-manifest: signature mismatch for routine " + nm));
        } else {
          const optLbls1 = xaSbPut(nm, [nm, null, arity], optLbls);
          const seen1 = xaSbPut(nm, true, seenSyms);
          const ar = xaAcrValAliases(aliases, arity, stockRt, stockData, optLbls1, seen1);
          if ((!al_truthy(xaAcrOkP(ar)))) {
            return ar;
          } else {
            return xaAcrValRtForms(tail(forms), expSigs, stockRt, stockData, dataRev, cons(f, rformsRev), xaSbPut(nm, rets, optSigs), head(tail(ar)), tail(tail(ar)), xaSbPut(nm, true, matchedSigs), xaSbPut(nm, cons(ptypes, rets), rtPtypes));
          }
        }
      } else {
        return xaAcrErr(("acr-manifest: unsupported form kind in rt-forms: " + kw));
      }
    }
  }
}

/** Ensure every allowlisted entry in expected-sigs corresponded to an actual routine in rt-forms. */
export function xaAcrCheckAllSigsMatched(ks: unknown, matched: unknown): unknown {
  if ((ks === null)) {
    return xaAcrOk(true);
  } else if ((xaSbGet(head(ks), matched) === null)) {
    return xaAcrErr(("acr-manifest: expected-sigs routine missing from rt-forms: " + head(ks)));
  } else {
    return xaAcrCheckAllSigsMatched(tail(ks), matched);
  }
}

/** Ensure no label defined in extra-asm-ir collides with any stock runtime or stock data symbol. */
export function xaAcrCheckAsmNoStockColl(ks: unknown, stockRt: unknown, stockData: unknown): unknown {
  if ((ks === null)) {
    return xaAcrOk(true);
  } else if ((al_equal(head(ks), "_start") || al_equal(head(ks), "xa_bss_base"))) {
    return xaAcrErr(("acr-manifest: reserved ELF label " + head(ks)));
  } else if ((!(xaSbGet(head(ks), stockRt) === null))) {
    return xaAcrErr(("acr-manifest: extra-asm-ir label collides with stock routine " + head(ks)));
  } else if ((!(xaSbGet(head(ks), stockData) === null))) {
    return xaAcrErr(("acr-manifest: extra-asm-ir label collides with stock data " + head(ks)));
  } else {
    return xaAcrCheckAsmNoStockColl(tail(ks), stockRt, stockData);
  }
}

/** Add every assembler definition to the combined text/data namespace, not only callable roots. */
export function xaAcrJoinAsmNames(ks: unknown, seen: unknown): unknown {
  if ((ks === null)) {
    return xaAcrOk(seen);
  } else if ((!(xaSbGet(head(ks), seen) === null))) {
    return xaAcrErr(("acr-manifest: duplicate text/data label " + head(ks)));
  } else {
    return xaAcrJoinAsmNames(tail(ks), xaSbPut(head(ks), true, seen));
  }
}

/** Validate declared handwritten ASM roots against normalized extra-asm-ir labels and stock symbols. */
export function xaAcrValAsmRoots(roots: unknown, asmLbls: unknown, stockRt: unknown, stockData: unknown, optSigs: unknown, optLbls: unknown, seenSyms: unknown): unknown {
  if ((roots === null)) {
    return xaAcrOk([optSigs, optLbls, seenSyms]);
  } else {
    const it = head(roots);
    if ((!(pairp(it) &&
      al_truthy(xaAirProperListP(it)) &&
      (xaListLen(it) === 3n) &&
      stringp(nth(0n, it)) &&
      al_truthy(xaAirProperListP(nth(1n, it))) &&
      al_truthy(xaAirProperListP(nth(2n, it)))))) {
      return xaAcrErr("acr-manifest: malformed asm-roots entry");
    } else {
      const nm = nth(0n, it);
      const arity = xaListLen(nth(1n, it));
      const rets = nth(2n, it);
      if ((!(xaSbGet(nm, stockRt) === null))) {
        return xaAcrErr(("acr-manifest: asm root collides with stock routine " + nm));
      } else if ((!(xaSbGet(nm, stockData) === null))) {
        return xaAcrErr(("acr-manifest: asm root collides with stock data " + nm));
      } else if ((!(xaSbGet(nm, seenSyms) === null))) {
        return xaAcrErr(("acr-manifest: duplicate asm root " + nm));
      } else if ((xaSbGet(nm, asmLbls) === null)) {
        return xaAcrErr(("acr-manifest: asm root not defined in extra-asm-ir: " + nm));
      } else {
        return xaAcrValAsmRoots(tail(roots), asmLbls, stockRt, stockData, xaSbPut(nm, rets, optSigs), xaSbPut(nm, [nm, null, arity], optLbls), xaSbPut(nm, true, seenSyms));
      }
    }
  }
}

/** Validate declared static .data labels against extra-data-ir definitions and stock symbols. */
export function xaAcrValDataLabels(dlbls: unknown, irLbls: unknown, stockRt: unknown, stockData: unknown, seenSyms: unknown, declMap: unknown): unknown {
  if ((dlbls === null)) {
    return xaAcrOk(cons(seenSyms, declMap));
  } else {
    const nm = head(dlbls);
    if ((!stringp(nm))) {
      return xaAcrErr("acr-manifest: non-string entry in data-labels");
    } else if ((al_equal(nm, "_start") || al_equal(nm, "xa_bss_base"))) {
      return xaAcrErr(("acr-manifest: reserved ELF label " + nm));
    } else if ((!(xaSbGet(nm, stockRt) === null))) {
      return xaAcrErr(("acr-manifest: data label collides with stock routine " + nm));
    } else if ((!(xaSbGet(nm, stockData) === null))) {
      return xaAcrErr(("acr-manifest: data label collides with stock data " + nm));
    } else if ((!(xaSbGet(nm, seenSyms) === null))) {
      return xaAcrErr(("acr-manifest: duplicate data label " + nm));
    } else if ((xaSbGet(nm, irLbls) === null)) {
      return xaAcrErr(("acr-manifest: declared data label missing from extra-data-ir: " + nm));
    } else {
      return xaAcrValDataLabels(tail(dlbls), irLbls, stockRt, stockData, xaSbPut(nm, true, seenSyms), xaSbPut(nm, true, declMap));
    }
  }
}

/** Ensure every (label ...) emitted in extra-data-ir is explicitly listed in data-labels. */
export function xaAcrCheckNoUndeclaredDataLbls(ks: unknown, declMap: unknown): unknown {
  if ((ks === null)) {
    return xaAcrOk(true);
  } else if ((xaSbGet(head(ks), declMap) === null)) {
    return xaAcrErr(("acr-manifest: undeclared label in extra-data-ir: " + head(ks)));
  } else {
    return xaAcrCheckNoUndeclaredDataLbls(tail(ks), declMap);
  }
}

/** Build a membership map of declared relocation targets and verify each resolves to a known optional symbol. */
export function xaAcrValRelocTargets(targets: unknown, knownSyms: unknown, acc: unknown): unknown {
  if ((targets === null)) {
    return xaAcrOk(acc);
  } else {
    const tgt = head(targets);
    if ((!stringp(tgt))) {
      return xaAcrErr("acr-manifest: non-string relocation target");
    } else if ((xaSbGet(tgt, knownSyms) === null)) {
      return xaAcrErr(("acr-manifest: unresolved relocation target " + tgt));
    } else {
      return xaAcrValRelocTargets(tail(targets), knownSyms, xaSbPut(tgt, true, acc));
    }
  }
}

/** Ensure every (quad-label ...) found in extra-data-ir is declared in reloc-targets and resolves. */
export function xaAcrCheckIrRelocs(irRelocs: unknown, declRelocs: unknown, knownSyms: unknown): unknown {
  if ((irRelocs === null)) {
    return xaAcrOk(true);
  } else {
    const tgt = head(irRelocs);
    if ((xaSbGet(tgt, declRelocs) === null)) {
      return xaAcrErr(("acr-manifest: undeclared quad-label relocation in extra-data-ir: " + tgt));
    } else if ((xaSbGet(tgt, knownSyms) === null)) {
      return xaAcrErr(("acr-manifest: unresolved quad-label target in extra-data-ir: " + tgt));
    } else {
      return xaAcrCheckIrRelocs(tail(irRelocs), declRelocs, knownSyms);
    }
  }
}

/** Validate bridge-map entries ((user-fn rt-target arity) ...) against optional routines only. */
export function xaAcrValBridgeMap(bmap: unknown, rtPtypes: unknown, seenUsers: unknown): unknown {
  if ((bmap === null)) {
    return xaAcrOk(seenUsers);
  } else {
    const it = head(bmap);
    if ((!(pairp(it) &&
      al_truthy(xaAirProperListP(it)) &&
      (xaListLen(it) === 3n) &&
      stringp(nth(0n, it)) &&
      stringp(nth(1n, it)) &&
      numberp(nth(2n, it))))) {
      return xaAcrErr("acr-manifest: malformed bridge-map entry");
    } else {
      const ufn = nth(0n, it);
      const rtgt = nth(1n, it);
      const arity = nth(2n, it);
      const rhit = xaSbGet(rtgt, rtPtypes);
      if ((!(xaSbGet(ufn, seenUsers) === null))) {
        return xaAcrErr(("acr-manifest: duplicate bridge user function " + ufn));
      } else if ((rhit === null)) {
        return xaAcrErr(("acr-manifest: bridge target is not an optional routine: " + rtgt));
      } else if ((!(xaListLen(head(tail(rhit))) === arity))) {
        return xaAcrErr(("acr-manifest: bridge arity mismatch for " + ufn));
      } else if ((!al_truthy(xaAcrAllValTypesP(head(tail(rhit)))))) {
        return xaAcrErr(("acr-manifest: bridge target must take val parameters: " + rtgt));
      } else if ((!(al_equal(tail(tail(rhit)), ["val"])))) {
        return xaAcrErr(("acr-manifest: bridge target must return (val): " + rtgt));
      } else {
        return xaAcrValBridgeMap(tail(bmap), rtPtypes, xaSbPut(ufn, it, seenUsers));
      }
    }
  }
}

/** Validate against stock labels and data indexed from the compiler's own bundled runtime. */
// local
function xaAcrValidateManifestWithStock(man: unknown, stockRaw: unknown): unknown {
  if ((!(pairp(man) &&
    al_truthy(xaAirProperListP(man)) &&
    (xaListLen(man) === 9n) &&
    stringp(xaAcrManName(man))))) {
    return xaAcrErr("acr-manifest: malformed manifest record");
  } else {
    const esr = xaAcrIndexExpectedSigs(xaAcrManExpectedSigs(man), new Map());
    if ((!al_truthy(xaAcrOkP(esr)))) {
      return esr;
    } else {
      const expSigs = tail(esr);
      const stockRt = xaSbPut("_start", true, xaSbPut("xa_bss_base", true, nth(3n, stockRaw)));
      const stockData = xaAcrStockDataNamesFrom(nth(0n, stockRaw));
      const rtr = xaAcrValRtForms(xaAcrManRtForms(man), expSigs, stockRt, stockData, null, null, new Map(), new Map(), new Map(), new Map(), new Map());
      if ((!al_truthy(xaAcrOkP(rtr)))) {
        return rtr;
      } else {
        const rtv = tail(rtr);
        const optData = nth(0n, rtv);
        const optRforms = nth(1n, rtv);
        const optSigs0 = nth(2n, rtv);
        const optLbls0 = nth(3n, rtv);
        const seen0 = nth(4n, rtv);
        const matchedSigs = nth(5n, rtv);
        const rtPtypes = nth(6n, rtv);
        const msr = xaAcrCheckAllSigsMatched(mapKeys(expSigs), matchedSigs);
        if ((!al_truthy(xaAcrOkP(msr)))) {
          return msr;
        } else {
          const asmNorm = xaNormInsts(xaAcrManExtraAsmIr(man));
          const asr = xaAcrScanAsmIr(asmNorm, new Map(), null);
          if ((!al_truthy(xaAcrOkP(asr)))) {
            return asr;
          } else {
            const asmLbls = head(tail(asr));
            const asmNames = mapKeys(asmLbls);
            const acr = xaAcrCheckAsmNoStockColl(asmNames, stockRt, stockData);
            const asj = xaAcrJoinAsmNames(asmNames, seen0);
            if ((!(al_truthy(xaAcrOkP(acr)) && al_truthy(xaAcrOkP(asj)) && (tail(tail(asr)) === null)))) {
              if ((!al_truthy(xaAcrOkP(acr)))) {
                return acr;
              } else if ((!al_truthy(xaAcrOkP(asj)))) {
                return asj;
              } else {
                return xaAcrErr("acr-manifest: quad-label outside data");
              }
            } else {
              const arr = xaAcrValAsmRoots(xaAcrManAsmRoots(man), asmLbls, stockRt, stockData, optSigs0, optLbls0, seen0);
              if ((!al_truthy(xaAcrOkP(arr)))) {
                return arr;
              } else {
                const arv = tail(arr);
                const optSigs = nth(0n, arv);
                const optLbls = nth(1n, arv);
                const seen1 = tail(asj);
                const dataNorm = xaNormInsts(xaAcrManExtraDataIr(man));
                const dsr = xaAcrScanAsmIr(dataNorm, new Map(), null);
                if ((!al_truthy(xaAcrOkP(dsr)))) {
                  return dsr;
                } else {
                  const irDlbls = head(tail(dsr));
                  const irRelocs = tail(tail(dsr));
                  const dlr = xaAcrValDataLabels(xaAcrManDataLabels(man), irDlbls, stockRt, stockData, seen1, new Map());
                  if ((!al_truthy(xaAcrOkP(dlr)))) {
                    return dlr;
                  } else {
                    const seen2 = head(tail(dlr));
                    const declDlbls = tail(tail(dlr));
                    const udr = xaAcrCheckNoUndeclaredDataLbls(mapKeys(irDlbls), declDlbls);
                    if ((!al_truthy(xaAcrOkP(udr)))) {
                      return udr;
                    } else {
                      const rtr2 = xaAcrValRelocTargets(xaAcrManRelocTargets(man), seen2, new Map());
                      if ((!al_truthy(xaAcrOkP(rtr2)))) {
                        return rtr2;
                      } else {
                        const irr = xaAcrCheckIrRelocs(irRelocs, tail(rtr2), seen2);
                        if ((!al_truthy(xaAcrOkP(irr)))) {
                          return irr;
                        } else {
                          const bmr = xaAcrValBridgeMap(xaAcrManBridgeMap(man), rtPtypes, new Map());
                          if ((!al_truthy(xaAcrOkP(bmr)))) {
                            return bmr;
                          } else {
                            return xaAcrOk([optData, optRforms, optSigs, optLbls, asmNorm, dataNorm, tail(bmr)]);
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

/** Index handwritten ASM root signatures into a map (name -> root-entry) for O(1) call-site lookup. */
export function xaAcrIndexAsmRoots(roots: unknown, acc: unknown): unknown {
  if ((roots === null)) {
    return acc;
  } else {
    return xaAcrIndexAsmRoots(tail(roots), xaSbPut(head(head(roots)), head(roots), acc));
  }
}

/** Check explicit native ABI argument types, including the exact count. */
// local
function xaAcrAsmArgsMatch(args: unknown, types: unknown, table: unknown): unknown {
  if ((args === null)) {
    return al_bool((types === null));
  } else if ((types === null)) {
    return null;
  } else if (al_equal(xaAirVOpType(head(args), table), head(types))) {
    return xaAcrAsmArgsMatch(tail(args), tail(types), table);
  } else {
    return null;
  }
}

/** AIR's built-in verifier does not enforce handwritten call.rt signatures. */
// local
function xaAcrAsmSignatureOk(args: unknown, rets: unknown, table: unknown, rootsM: unknown): unknown {
  const root = xaSbGetVal(xaAirVCalleeName(args), rootsM);
  return (
    (root === null)
      ? true
      : (al_equal(nth(2n, root), rets) ? xaAcrAsmArgsMatch(tail(args), nth(1n, root), table) : null)
  );
}

/** Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch. */
// local
function xaAcrCheckAsmInsts(is: unknown, i: unknown, n: unknown, table: unknown, rootsM: unknown, pfx: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = xaAirVInstAt(is, i);
    const op = xaAirInstOp(ins);
    if ((al_truthy(xaAirVAnyCallOpP(op)) &&
      (!(al_truthy(xaAcrAsmSignatureOk(xaAirInstArgs(ins), xaAcrParamTypes(xaAirInstDsts(ins), null), table, rootsM)))))) {
      throw new Error((pfx + (": ASM call signature mismatch: " + xaAirVCalleeName(xaAirInstArgs(ins)))));
    } else {
      return xaAcrCheckAsmInsts(is, al_wrap((i + 1n)), n, table, rootsM, pfx);
    }
  }
}

/** Tail calls use the enclosing ABI return type instead of lowered destinations. */
// local
function xaAcrCheckAsmBlocks(bs: unknown, i: unknown, n: unknown, table: unknown, rets: unknown, rootsM: unknown, pfx: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const b = xaAirVBlkAt(bs, i);
    const is = xaAirBlkInsts(b);
    const term = xaAirBlkTerm(b);
    const op = xaAirTermOp(term);
    xaAcrCheckAsmInsts(is, 0n, xaAirVNinsts(is), table, rootsM, pfx);
    if (((al_equal(op, "tailcall.rt") || al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) &&
      (!(al_truthy(xaAcrAsmSignatureOk(xaAirTermArgs(term), rets, table, rootsM)))))) {
      throw new Error((pfx + (": ASM tailcall signature mismatch: " + xaAirVCalleeName(xaAirTermArgs(term)))));
    } else {
      return xaAcrCheckAsmBlocks(bs, al_wrap((i + 1n)), n, table, rets, rootsM, pfx);
    }
  }
}

/** Walk every lowered optional routine against the indexed handwritten ASM root map with error prefix pfx. */
export function xaAcrCheckAsmCallsM(fs: unknown, rootsM: unknown, pfx: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else {
    const f = head(fs);
    const bs = xaAirFnBlocks(f);
    xaAcrCheckAsmBlocks(bs, 0n, xaAirVNblks(bs), xaAirFnValtbl(f), xaAirFnRets(f), rootsM, pfx);
    return xaAcrCheckAsmCallsM(tail(fs), rootsM, pfx);
  }
}

/** Check all handwritten call boundaries before emitting native code. */
export function xaAcrCheckAsmCalls(fs: unknown, roots: unknown): unknown {
  return xaAcrCheckAsmCallsM(fs, xaAcrIndexAsmRoots(roots, new Map()), "acr-adapter");
}

/** Match one normalized 6-instruction xa-rt-data-bclo record at the head of xs; returns (list clbl flbl tail) or nil. */
// local
function xaAcrDataBcloAtP(xs: unknown): unknown {
  if (((xs === null) || (tail(xs) === null) || (tail(tail(xs)) === null))) {
    return null;
  } else {
    const i0 = head(xs);
    const xs1 = tail(xs);
    const i1 = head(xs1);
    const xs2 = tail(xs1);
    const i2 = head(xs2);
    const xs3 = tail(xs2);
    if ((pairp(i0) &&
      (head(i0) === 0n) &&
      stringp(nth(1n, i0)) &&
      pairp(i1) &&
      (head(i1) === 46n) &&
      al_equal(nth(1n, i1), 10272n) &&
      pairp(i2) &&
      (head(i2) === 47n) &&
      stringp(nth(1n, i2)) &&
      pairp(xs3) &&
      pairp(tail(xs3)) &&
      pairp(tail(tail(xs3))))) {
      const i3 = head(xs3);
      const xs4 = tail(xs3);
      const i4 = head(xs4);
      const xs5 = tail(xs4);
      const i5 = head(xs5);
      if ((pairp(i3) &&
        (head(i3) === 46n) &&
        pairp(i4) &&
        (head(i4) === 46n) &&
        al_equal(nth(1n, i4), 0n) &&
        pairp(i5) &&
        (head(i5) === 46n) &&
        al_equal(nth(1n, i5), 7n))) {
        return [nth(1n, i0), nth(1n, i2), tail(xs5)];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Scan normalized static .data IR into (cons bclo-target-map non-bclo-relocs) for optional runtime shaking. */
// local
function xaAcrScanDataBclos(xs: unknown, bcloM: unknown, extraRelocs: unknown): unknown {
  if ((xs === null)) {
    return cons(bcloM, extraRelocs);
  } else {
    const hit = xaAcrDataBcloAtP(xs);
    if ((!(hit === null))) {
      return xaAcrScanDataBclos(nth(2n, hit), xaSbPut(nth(0n, hit), nth(1n, hit), bcloM), extraRelocs);
    } else {
      const ins = head(xs);
      return xaAcrScanDataBclos(tail(xs), bcloM, (
        (pairp(ins) && (head(ins) === 47n) && stringp(nth(1n, ins)))
          ? cons(nth(1n, ins), extraRelocs)
          : extraRelocs
      ));
    }
  }
}

/** Keep all non-bclo static .data items and only bclo records whose target routine survived tree-shaking. */
// local
function xaAcrShakeDataNorm(xs: unknown, visited: unknown, aliasM0: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const hit = xaAcrDataBcloAtP(xs);
    if ((!(hit === null))) {
      const flbl = nth(1n, hit);
      const canon = xaSbGetVal(flbl, aliasM0);
      const keep = ((canon === null) ? true : xaSbHasP(canon, visited));
      if (al_truthy(keep)) {
        const xs1 = tail(xs);
        const xs2 = tail(xs1);
        const xs3 = tail(xs2);
        const xs4 = tail(xs3);
        const xs5 = tail(xs4);
        return xaAcrShakeDataNorm(nth(2n, hit), visited, aliasM0, cons(
          head(xs5),
          cons(head(xs4), cons(head(xs3), cons(head(xs2), cons(head(xs1), cons(head(xs), acc)))))
        ));
      } else {
        return xaAcrShakeDataNorm(nth(2n, hit), visited, aliasM0, acc);
      }
    } else {
      return xaAcrShakeDataNorm(tail(xs), visited, aliasM0, cons(head(xs), acc));
    }
  }
}

/** Map each bclo label clbl in bclo-m to the canonical optional routine name of its target flbl. */
// local
function xaAcrAddBcloAliases(ks: unknown, bcloM: unknown, aliasM0: unknown, aliasM: unknown): unknown {
  if ((ks === null)) {
    return aliasM;
  } else {
    const clbl = head(ks);
    const flbl = xaSbGetVal(clbl, bcloM);
    const canon = (stringp(flbl) ? xaSbGetVal(flbl, aliasM0) : null);
    return xaAcrAddBcloAliases(tail(ks), bcloM, aliasM0, ((canon === null) ? aliasM : xaSbPut(clbl, canon, aliasM)));
  }
}

/** Map every fn-lbl-map key (e.g. __acr_b_*) whose target routine is in alias-m0 to that canonical routine name. */
// local
function xaAcrAddFnlblAliases(ks: unknown, fnLblMap: unknown, aliasM0: unknown, aliasM: unknown): unknown {
  if ((ks === null)) {
    return aliasM;
  } else {
    const k = head(ks);
    const ent = xaSbGetVal(k, fnLblMap);
    const rtgt = (pairp(ent) ? nth(0n, ent) : null);
    const canon = (stringp(rtgt) ? xaSbGetVal(rtgt, aliasM0) : null);
    return xaAcrAddFnlblAliases(tail(ks), fnLblMap, aliasM0, ((canon === null) ? aliasM : xaSbPut(k, canon, aliasM)));
  }
}

/** Collect all string label references from normalized x86-64 handwritten ASM IR (jcc, jmp, call, rip-rel, quad-label). */
export function xaAcrScanX64AsmRefs(insts: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    const op = (pairp(ins) ? head(ins) : -1n);
    if (((op === 5n) || (op === 15n) || (op === 16n))) {
      const t2 = nth(2n, ins);
      return xaAcrScanX64AsmRefs(tail(insts), (stringp(t2) ? cons(t2, acc) : acc));
    } else if (((op === 7n) || (op === 9n) || (op === 17n) || (op === 47n))) {
      const t1 = nth(1n, ins);
      return xaAcrScanX64AsmRefs(tail(insts), (stringp(t1) ? cons(t1, acc) : acc));
    } else {
      return xaAcrScanX64AsmRefs(tail(insts), acc);
    }
  }
}

/** Collect all string label references from AArch64 handwritten ASM IR (branches, calls, adr, reloc words). */
export function xaAcrScanA64AsmRefs(insts: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    const op = (pairp(ins) ? head(ins) : null);
    if ((al_eq(op, sym("b")) ||
      al_eq(op, sym("b-far")) ||
      al_eq(op, sym("bl")) ||
      al_eq(op, sym("u64-lbl")) ||
      al_eq(op, sym("addr")))) {
      const t1 = nth(1n, ins);
      return xaAcrScanA64AsmRefs(tail(insts), (stringp(t1) ? cons(t1, acc) : acc));
    } else if ((al_eq(op, sym("bcond")) ||
      al_eq(op, sym("bcond-far")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz-far")) ||
      al_eq(op, sym("adr-lbl")) ||
      al_eq(op, sym("adr-lbl-add")) ||
      al_eq(op, sym("adr-ldr-x")))) {
      const t2 = nth(2n, ins);
      return xaAcrScanA64AsmRefs(tail(insts), (stringp(t2) ? cons(t2, acc) : acc));
    } else if ((al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz-far")) ||
      al_eq(op, sym("adr-str-x")))) {
      const t3 = nth(3n, ins);
      return xaAcrScanA64AsmRefs(tail(insts), (stringp(t3) ? cons(t3, acc) : acc));
    } else {
      return xaAcrScanA64AsmRefs(tail(insts), acc);
    }
  }
}

/**
 * Preserve the original ISA/PAL impl chain, adding only the disabled ACR feature arms.
 * stash-mode: 'open (object/--lib), 'none (closed binary with no recv-match), or 'tracked (closed binary with recv-match).
 */
// local
function xaAcrFeatureTarget(target: unknown, nodeP: unknown, reactorP: unknown, stashMode: unknown): unknown {
  if ((al_truthy(nodeP) && al_truthy(reactorP) && al_eq(stashMode, sym("tracked")))) {
    return target;
  } else {
    const td = (stringp(target) ? xaTgtLookup(target) : target);
    const chain = xaAirRtTargetChain(target);
    const r0 = (al_eq(stashMode, sym("none")) ? cons("acr-no-recv-stash", chain) : (al_eq(stashMode, sym("open")) ? cons("acr-open-stash", chain) : chain));
    const r = (al_truthy(reactorP) ? r0 : cons("acr-no-reactor", r0));
    return [
      nth(0n, td),
      nth(1n, td),
      nth(2n, td),
      nth(3n, td),
      nth(4n, td),
      nth(5n, td),
      nth(6n, td),
      (al_truthy(nodeP) ? r : cons("acr-no-node", r))
    ];
  }
}

/** Detect any visited routine from the reactor manifest, including UDP, Unix, signals and probe hooks. */
// local
function xaAcrReachedReactorP(sigs: unknown, visited: unknown): unknown {
  return (
    pairp(sigs)
      ? al_or(xaSbHasP(head(head(sigs)), visited), () => xaAcrReachedReactorP(tail(sigs), visited))
      : null
  );
}

/** Stock node builtin labels may also be roots (e.g. address-taken aliases). */
// local
function xaAcrStockNodeRefP(refs: unknown): unknown {
  return (
    pairp(refs)
      ? (
        al_equal(head(refs), "rt_b_node_listen")
          ? true
          : (
            al_equal(head(refs), "rt_b_node_connect")
              ? true
              : (
                al_equal(head(refs), "rt_clo_node_listen")
                  ? true
                  : (al_equal(head(refs), "rt_clo_node_connect") ? true : xaAcrStockNodeRefP(tail(refs)))
              )
          )
      )
      : null
  );
}

/** Return true iff refs contains string name nm. */
export function xaAcrRefsHasP(nm: unknown, refs: unknown): unknown {
  return (pairp(refs) ? (al_equal(head(refs), nm) ? true : xaAcrRefsHasP(nm, tail(refs))) : null);
}

/** Remove stock rt_b_recv_stash_{put,take} from refs when a closed ACR executable links its own TC+122968 wrappers. */
export function xaAcrDropStashRefs(refs: unknown, acc: unknown): unknown {
  if ((refs === null)) {
    return reverse(acc);
  } else {
    const x = head(refs);
    return xaAcrDropStashRefs(tail(refs), (
      (al_equal(x, "rt_b_recv_stash_put") || al_equal(x, "rt_b_recv_stash_take"))
        ? acc
        : cons(x, acc)
    ));
  }
}

/** Add rt_acr_recv_stash_{put,take} to optional roots whenever user code references stock rt_b_recv_stash_{put,take}. */
export function xaAcrAddStashOptRefs(uRefs: unknown, optRefs: unknown): unknown {
  const r1 = (
    al_truthy(xaAcrRefsHasP("rt_b_recv_stash_put", uRefs))
      ? cons("rt_acr_recv_stash_put", optRefs)
      : optRefs
  );
  if (al_truthy(xaAcrRefsHasP("rt_b_recv_stash_take", uRefs))) {
    return cons("rt_acr_recv_stash_take", r1);
  } else {
    return r1;
  }
}

/** Recognize any node routine or remote registration endpoint, even without a node builtin root. */
// local
function xaAcrReachedNodeP(names: unknown): unknown {
  return (
    pairp(names)
      ? al_or(
        xaAcrPStartsWithP(head(names), "rt_acr_node_"),
        () => (
          al_equal(head(names), "rt_acr_rmon_add")
            ? true
            : (al_equal(head(names), "rt_acr_rwatch_attach") ? true : xaAcrReachedNodeP(tail(names)))
        )
      )
      : null
  );
}

/**
 * Probe the closed call graph without passive scheduler/actor hooks. Re-enable features reached by any
 * independent root, then rescan for their newly exposed dependencies. Each feature can only be added.
 */
// local
function xaAcrFeatureReach(roots: unknown, aliases: unknown, bodies: unknown, target: unknown, nodeP: unknown, reactorP: unknown, stashMode: unknown): unknown {
  const td = xaAcrFeatureTarget(target, nodeP, reactorP, stashMode);
  const seen = xaAirRtRawWorklist(roots, new Map(), aliases, bodies, td, new Map());
  const node1 = (al_truthy(nodeP) ? nodeP : xaAcrReachedNodeP(mapKeys(seen)));
  const reactor1 = (
    al_truthy(reactorP)
      ? reactorP
      : (al_truthy(node1) ? node1 : xaAcrReachedReactorP(xaAcrReactorExpectedSigs(), seen))
  );
  if ((al_equal(node1, nodeP) && al_equal(reactor1, reactorP))) {
    return cons(seen, td);
  } else {
    return xaAcrFeatureReach(roots, aliases, bodies, target, node1, reactor1, stashMode);
  }
}

/** Index reactor syscall stubs as graph leaves, so unused assembly does not escape AIR pruning. */
// local
function xaAcrReactorAsmLeaves(roots: unknown, m: unknown): unknown {
  if ((roots === null)) {
    return m;
  } else {
    const nm = head(head(roots));
    return xaAcrReactorAsmLeaves(tail(roots), xaSbPut(nm, nm, m));
  }
}

/** Add the optional reactor syscall labels to the assembly leaf map. */
// local
function xaAcrOptionalAsmLeaves(m: unknown): unknown {
  return xaAcrReactorAsmLeaves(xaAcrReactorAsmRoots(true), m);
}

/** Omit unreferenced syscall stub bodies. The x86-64 sigreturn failure label is local to its stub. */
// local
function xaAcrPruneAsmLeaves(ir: unknown, lblOp: unknown, leaves: unknown, visited: unknown, keep: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else {
    const ins = head(ir);
    const label = (al_equal(head(ins), lblOp) ? nth(1n, ins) : null);
    const keep1 = (((label === null) || al_equal(label, "rt_acr_signal_return_failed")) ? keep : (al_truthy(xaSbHasP(label, leaves)) ? xaSbHasP(label, visited) : true));
    return xaAcrPruneAsmLeaves(tail(ir), lblOp, leaves, visited, keep1, (al_truthy(keep1) ? cons(ins, acc) : acc));
  }
}

/** Closed ELF images retain only reachable optional syscall stubs. */
export function xaAcrShakeAsm(ir: unknown, lblOp: unknown, shaken: unknown): unknown {
  return xaAcrPruneAsmLeaves(ir, lblOp, xaAcrOptionalAsmLeaves(new Map()), nth(2n, shaken), true, null);
}

/**
 * Pre-shake optional ACR routines and builtin closure records from lowered AIR, ASM and relocations.
 * Return (kept-rforms kept-data-norm visited optional-target); stock lowering keeps its original target.
 */
export function xaAcrShakeOptBundle(optRforms: unknown, dataNorm: unknown, asmRefs: unknown, userRefs: unknown, fnLblMap: unknown, target: unknown): unknown {
  const ds = xaAcrScanDataBclos(dataNorm, new Map(), null);
  const bcloM = head(ds);
  const extraRelocs = tail(ds);
  const maps = xaAirRtRawBuildMapsAndLbls(optRforms, new Map(), new Map(), new Map(), null, new Map());
  const bodyM = nth(0n, maps);
  const aliasM0 = nth(1n, maps);
  const aliasM1 = xaAcrAddBcloAliases(mapKeys(bcloM), bcloM, aliasM0, aliasM0);
  const aliasM = xaAcrOptionalAsmLeaves(xaAcrAddFnlblAliases(mapKeys(fnLblMap), fnLblMap, aliasM0, aliasM1));
  const wl0 = xaRevPrepend(asmRefs, xaRevPrepend(extraRelocs, userRefs));
  const nodeP = (pairp(target) ? true : xaAcrStockNodeRefP(wl0));
  const stashMode = (pairp(target) ? sym("open") : ((al_truthy(xaAcrRefsHasP("rt_b_recv_stash_put", wl0)) ||
    al_truthy(xaAcrRefsHasP("rt_b_recv_stash_take", wl0))) ? sym("tracked") : sym("none")));
  const reach = xaAcrFeatureReach(wl0, aliasM, bodyM, target, nodeP, nodeP, stashMode);
  const visited = head(reach);
  const keptRforms = xaAirRtRawFilterForms(optRforms, visited, null);
  const keptData = xaAcrShakeDataNorm(dataNorm, visited, aliasM0, null);
  return [keptRforms, keptData, visited, tail(reach)];
}

/** Handwritten x86-64 leaf stub rt_acr_probe_stub(a: i64 in rdi, b: i64 in rsi) -> (a * 3) + b + 7. */
export function xaAcrP0StubIr(): unknown {
  return reverse(
    xaAsm(
      null,
      label("rt_acr_probe_stub"),
      movRr(0n, 7n),
      addRr(0n, 7n),
      addRr(0n, 7n),
      addRr(0n, 6n),
      addRi(0n, 7n),
      ret()
    )
  );
}

/** Private P0 static .data IR with scalar word, mutable state, data-to-data relocs, and data-to-code reloc. */
export function xaAcrP0DataIr(): unknown {
  return reverse(
    xaAsm(
      null,
      align8(),
      label("acr_probe_magic"),
      quadData(322420463n),
      label("acr_probe_state"),
      quadData(100n),
      label("acr_probe_table"),
      quadLabel("acr_probe_magic"),
      quadLabel("acr_probe_state"),
      quadLabel("rt_acr_probe_stub")
    )
  );
}

/** Trusted bundled Alien-S v2 P0 fixture forms proving live lowering, AIR data, static relocs, and ASM dispatch. */
export function xaAcrP0RtForms(): unknown {
  return [
    [sym("data"), "acr_d_probe_bytes", "raw", [66n, 69n, 65n, 77n, 48n]],
    [
      sym("routine"),
      "rt_acr_probe_helper",
      [[sym("x"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tbl"), sym("i64"), [sym("sym-addr"), "acr_probe_table"]],
          [sym("magic_p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tbl")], 0n]],
          [sym("state_p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tbl")], 8n]],
          [sym("stub_p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tbl")], 16n]],
          [sym("stub_sym"), sym("i64"), [sym("sym-addr"), "rt_acr_probe_stub"]],
          [sym("magic"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("magic_p")], 0n]],
          [sym("old_s"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("state_p")], 0n]],
          [sym("bp"), sym("i64"), [sym("val->i64"), [sym("data"), "acr_d_probe_bytes"]]],
          [
            sym("b0"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("bp")], 0n]]
          ],
          [
            sym("b4"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("bp")], 4n]]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), sym("magic"), 322420463n],
            [sym("!="), sym("stub_p"), sym("stub_sym")],
            [sym("!="), sym("b0"), 66n],
            [sym("!="), sym("b4"), 48n]
          ],
          [sym("ret"), -1n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("state_p")],
          0n,
          [sym("+"), sym("old_s"), sym("x")]
        ],
        [
          sym("let"),
          [[sym("stub_res"), sym("i64"), [sym("call"), "rt_acr_probe_stub", sym("x"), sym("old_s")]]],
          [sym("ret"), [sym("+"), [sym("+"), sym("stub_res"), sym("old_s")], sym("x")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_probe_entry",
      [[sym("arg"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), [sym("entry"), "rt_acr_probe_alias"]],
      [
        sym("let*"),
        [
          [sym("raw_x"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("arg")], 3n]],
          [sym("res"), sym("i64"), [sym("call"), "rt_acr_probe_helper", sym("raw_x")]]
        ],
        [sym("ret"), [sym("i64->val"), [sym("shl"), sym("res"), 3n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_probe_read_state",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("sp"), sym("i64"), [sym("sym-addr"), "acr_probe_state"]],
          [sym("v"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n]]
        ],
        [sym("ret"), [sym("i64->val"), [sym("shl"), sym("v"), 3n]]]
      ]
    ]
  ];
}

/** Exact-signature allowlist matching xa-acr-p0-rt-forms. */
export function xaAcrP0ExpectedSigs(): unknown {
  return [
    ["rt_acr_probe_helper", ["i64"], ["i64"]],
    ["rt_acr_probe_entry", ["val"], ["val"]],
    ["rt_acr_probe_read_state", null, ["val"]]
  ];
}

/** Construct the checked P0 synthetic fixture manifest. */
export function xaAcrP0Manifest(): unknown {
  return xaAcrMkManifest("xa_acr_p0_probe", xaAcrP0RtForms(), xaAcrP0ExpectedSigs(), [["acr-probe-step", "rt_acr_probe_entry", 1n], ["acr-probe-state", "rt_acr_probe_read_state", 0n]], xaAcrP0StubIr(), [["rt_acr_probe_stub", ["i64", "i64"], ["i64"]]], xaAcrP0DataIr(), ["acr_probe_magic", "acr_probe_state", "acr_probe_table"], ["acr_probe_magic", "acr_probe_state", "rt_acr_probe_stub"]);
}

/**
 * True iff f is exactly lib/acr_qos.aln's compile-time stamp `(def- qos-build-flag-p () -> bool nil)`;
 * a same-named definition with any other shape (another body, params, or return type) is left alone.
 */
// local
function xaAcrRtQosFlagDefP(f: unknown): unknown {
  return (
    al_equal(f, [sym("def-"), sym("qos-build-flag-p"), null, sym("->"), sym("bool"), null]) ||
    al_equal(f, [sym("defun-local"), sym("qos-build-flag-p"), null, sym("->"), sym("bool"), null])
  );
}

/**
 * True iff f is the module-flattened top-level form of lib/acr_qos.aln's compile-time stamp
 * (produced when Tier-1 macro caching or `--expand-macros` lowers `(module acr_qos ...)` ahead of codegen).
 */
// local
function xaAcrRtQosFlatFlagDefP(f: unknown): unknown {
  return (
    al_equal(f, [sym("defun-local"), sym("acr_qos/qos-build-flag-p"), null, sym("->"), sym("bool"), null]) ||
    al_equal(f, [sym("def-"), sym("acr_qos/qos-build-flag-p"), null, sym("->"), sym("bool"), null])
  );
}

/** Replace the stamp definition inside one module body; returns (cons hit-count new-body). */
// local
function xaAcrRtQosStampBody(body: unknown, acc: unknown, hits: unknown): unknown {
  if ((body === null)) {
    return cons(hits, reverse(acc));
  } else if (al_truthy(xaAcrRtQosFlagDefP(head(body)))) {
    return xaAcrRtQosStampBody(tail(body), cons([head(head(body)), sym("qos-build-flag-p"), null, sym("->"), sym("bool"), true], acc), (hits + 1n));
  } else {
    return xaAcrRtQosStampBody(tail(body), cons(head(body), acc), hits);
  }
}

/** True iff f is the `(module acr_qos ...)` form. */
// local
function xaAcrRtQosModuleP(f: unknown): unknown {
  return (
    pairp(f) &&
    (al_eq(head(f), sym("module")) && (pairp(tail(f)) && al_eq(nth(1n, f), sym("acr_qos"))))
  );
}

/**
 * Walk top-level forms, stamping the flag inside `(module acr_qos ...)` or its flattened top-level lowering;
 * returns (cons hit-count forms).
 */
// local
function xaAcrRtQosStampLoop(forms: unknown, acc: unknown, hits: unknown): unknown {
  if ((forms === null)) {
    return cons(hits, reverse(acc));
  } else {
    const f = head(forms);
    if (al_truthy(xaAcrRtQosModuleP(f))) {
      const r = xaAcrRtQosStampBody(tail(tail(f)), null, 0n);
      return xaAcrRtQosStampLoop(tail(forms), cons(cons(sym("module"), cons(sym("acr_qos"), tail(r))), acc), (hits + head(r)));
    } else if (al_truthy(xaAcrRtQosFlatFlagDefP(f))) {
      return xaAcrRtQosStampLoop(tail(forms), cons([head(f), sym("acr_qos/qos-build-flag-p"), null, sym("->"), sym("bool"), true], acc), (hits + 1n));
    } else {
      return xaAcrRtQosStampLoop(tail(forms), cons(f, acc), hits);
    }
  }
}

/**
 * Stamp `--acr-rt-qos` into user forms: lib/acr_qos.aln's `qos-build-flag-p` becomes t. Programs
 * that do not import acr_qos compile byte-identically to the stock ACR entry.
 */
export function xaAcrRtQosStampForms(forms: unknown): unknown {
  return tail(xaAcrRtQosStampLoop(forms, null, 0n));
}

/** `--acr-rt-qos` variant of xa-acr-compile-elf-packed (x86-64, -O1, preemptive). */
/** @caps (!jit !io !try) */
export function xaAcrCompileElfRtQosPacked(forms: unknown): unknown {
  return xaAcrCompileElfPacked(xaAcrRtQosStampForms(forms));
}

/** `--acr-rt-qos` variant of xa-acr-compile-elf-o2-packed (x86-64, -O2, preemptive). */
/** @caps (!jit !io !try) */
export function xaAcrCompileElfO2RtQosPacked(forms: unknown): unknown {
  return xaAcrCompileElfO2Packed(xaAcrRtQosStampForms(forms));
}

/** `--acr-rt-qos` variant of xa-acr-compile-elf-coop-packed (x86-64, -O1, cooperative). */
/** @caps (!jit !io !try) */
export function xaAcrCompileElfCoopRtQosPacked(forms: unknown): unknown {
  return xaAcrCompileElfCoopPacked(xaAcrRtQosStampForms(forms));
}

/** `--acr-rt-qos` variant of xa-acr-compile-a64-elf-packed (AArch64, -O1, preemptive). */
/** @caps (!jit !io !try) */
export function xaAcrCompileA64ElfRtQosPacked(forms: unknown): unknown {
  return xaAcrCompileA64ElfPacked(xaAcrRtQosStampForms(forms));
}

/** `--acr-rt-qos` variant of xa-acr-compile-a64-elf-o2-packed (AArch64, -O2, preemptive). */
/** @caps (!jit !io !try) */
export function xaAcrCompileA64ElfO2RtQosPacked(forms: unknown): unknown {
  return xaAcrCompileA64ElfO2Packed(xaAcrRtQosStampForms(forms));
}

/** `--acr-rt-qos` variant of xa-acr-compile-a64-elf-coop-packed (AArch64, -O1, cooperative). */
/** @caps (!jit !io !try) */
export function xaAcrCompileA64ElfCoopRtQosPacked(forms: unknown): unknown {
  return xaAcrCompileA64ElfCoopPacked(xaAcrRtQosStampForms(forms));
}

/** Run xa-acr-verify-post-ra-cfg-norm with explicit TC-addressing mode r15-p and assert acr-cfg fails closed. */
// local
/** @caps !try */
function xaAcrStExpectCfgErrMode(label: unknown, fnName: unknown, ir: unknown, r15P: unknown): unknown {
  const r = xaTry(
    (() => {
      return xaAcrVerifyPostRaCfgNorm(fnName, xaNormInsts(ir), null, r15P);
    })
  );
  if ((al_eq(al_at(r, 0n), sym("err")) && al_truthy(xaAcrPStartsWithP(al_at(r, 1n), "acr-cfg:")))) {
    return true;
  } else {
    throw new Error(("acr-pass-selftest FAILED (expected acr-cfg reject for " + (label + ("): " + formatSexp(r)))));
  }
}

/** Run xa-acr-verify-post-ra-cfg on a mutant IR list and assert that acr-cfg fails closed. */
// local
/** @caps !try */
function xaAcrStExpectCfgErr(label: unknown, fnName: unknown, ir: unknown): unknown {
  return xaAcrStExpectCfgErrJt(label, fnName, ir, null);
}

/** Run xa-acr-verify-post-ra-cfg-opts with jump-table map jm on a mutant IR list and assert that acr-cfg fails closed. */
// local
/** @caps !try */
function xaAcrStExpectCfgErrJt(label: unknown, fnName: unknown, ir: unknown, jm: unknown): unknown {
  const r = xaTry(
    (() => {
      return xaAcrVerifyPostRaCfgOpts(fnName, ir, jm);
    })
  );
  if ((al_eq(al_at(r, 0n), sym("err")) && al_truthy(xaAcrPStartsWithP(al_at(r, 1n), "acr-cfg:")))) {
    return true;
  } else {
    throw new Error(("acr-pass-selftest FAILED (expected acr-cfg reject for " + (label + ("): " + formatSexp(r)))));
  }
}

/** Assert that condition cond-p holds, otherwise abort selftest with msg. */
// local
function xaAcrStAssert(condP: unknown, msg: unknown): unknown {
  if (al_truthy(condP)) {
    return true;
  } else {
    throw new Error(("acr-pass-selftest FAILED: " + msg));
  }
}

/** Verify inline 2-instruction x86-64 preemption fast-path acceptance (GS + tc-r15) and fail-closed mutation rejection. */
// local
/** @caps !try */
function xaAcrStInlinePollCases(): unknown {
  const gsB = xaAcrInlineDecBytesGs();
  const r15B = xaAcrInlineDecBytesR15();
  const badOffB = bytesConcat([bytesU32(746801253n), bytesByte(37n), bytesU32(122888n), bytesByte(1n)]);
  const badImmB = bytesConcat([bytesU32(746801253n), bytesByte(37n), bytesU32(122880n), bytesByte(0n)]);
  const loopSrc = [
    [0n, "xfn_ip_ok"],
    [9n, "rt_acr_poll"],
    [0n, ".Lhdr"],
    [9n, "rt_acr_poll"],
    [12n, 7n, 8n],
    [10n, 7n, 0n],
    [5n, "ne", ".Lhdr"],
    [21n]
  ];
  const gsIr = xaAcrInlinePollX64(loopSrc, "ip_ok", null);
  const r15Ir = xaAcrInlinePollX64(loopSrc, "ip_ok_r15", true);
  const gsV = xaAcrVerifyPostRaCfgNorm("ip_ok", gsIr, null, null);
  const r15V = xaAcrVerifyPostRaCfgNorm("ip_ok_r15", r15Ir, null, true);
  xaAcrStAssert(al_eq(head(gsV), true), "valid GS inline poll loop rejected");
  xaAcrStAssert(al_eq(head(r15V), true), "valid tc-r15 inline poll loop rejected");
  xaAcrStExpectCfgErrMode("inline-r15-loop-in-gs-mode", "ip_r15_gs", r15Ir, null);
  xaAcrStExpectCfgErrMode("inline-gs-loop-in-r15-mode", "ip_gs_r15", gsIr, true);
  xaAcrStExpectCfgErrMode("inline-r15-tail-in-gs-mode", "ip_r15_t_gs", [
    [0n, "xfn_ip_rg"],
    [48n, r15B],
    [5n, "le", ".Lacr_p_0"],
    [0n, ".Lacr_pr_0"],
    [7n, "xfn_other"],
    [0n, ".Lacr_p_0"],
    [9n, "rt_acr_poll_slow"],
    [7n, ".Lacr_pr_0"]
  ], null);
  xaAcrStExpectCfgErrMode("inline-gs-tail-in-r15-mode", "ip_gs_t_r15", [
    [0n, "xfn_ip_gr"],
    [48n, gsB],
    [5n, "le", ".Lacr_p_0"],
    [0n, ".Lacr_pr_0"],
    [7n, "xfn_other"],
    [0n, ".Lacr_p_0"],
    [9n, "rt_acr_poll_slow"],
    [7n, ".Lacr_pr_0"]
  ], true);
  xaAcrStExpectCfgErr("inline-missing-dec", "ip_no_dec", [
    [0n, "xfn_ip_nd"],
    [5n, "le", ".Lacr_p_0"],
    [0n, ".Lacr_pr_0"],
    [7n, "xfn_other"],
    [0n, ".Lacr_p_0"],
    [9n, "rt_acr_poll_slow"],
    [7n, ".Lacr_pr_0"]
  ]);
  xaAcrStExpectCfgErr("inline-wrong-off", "ip_bad_off", [
    [0n, "xfn_ip_bo"],
    [48n, badOffB],
    [5n, "le", ".Lacr_p_0"],
    [0n, ".Lacr_pr_0"],
    [7n, "xfn_other"],
    [0n, ".Lacr_p_0"],
    [9n, "rt_acr_poll_slow"],
    [7n, ".Lacr_pr_0"]
  ]);
  xaAcrStExpectCfgErr("inline-wrong-imm", "ip_bad_imm", [
    [0n, "xfn_ip_bi"],
    [48n, badImmB],
    [5n, "le", ".Lacr_p_0"],
    [0n, ".Lacr_pr_0"],
    [7n, "xfn_other"],
    [0n, ".Lacr_p_0"],
    [9n, "rt_acr_poll_slow"],
    [7n, ".Lacr_pr_0"]
  ]);
  xaAcrStExpectCfgErr("inline-wrong-cc", "ip_bad_cc", [
    [0n, "xfn_ip_cc"],
    [48n, gsB],
    [5n, "l", ".Lacr_p_0"],
    [0n, ".Lacr_pr_0"],
    [7n, "xfn_other"],
    [0n, ".Lacr_p_0"],
    [9n, "rt_acr_poll_slow"],
    [7n, ".Lacr_pr_0"]
  ]);
  xaAcrStExpectCfgErr("inline-wrong-callee", "ip_bad_callee", [
    [0n, "xfn_ip_cal"],
    [48n, gsB],
    [5n, "le", ".Lacr_p_0"],
    [0n, ".Lacr_pr_0"],
    [7n, "xfn_other"],
    [0n, ".Lacr_p_0"],
    [9n, "rt_acr_self"],
    [7n, ".Lacr_pr_0"]
  ]);
  xaAcrStExpectCfgErr("inline-missing-resume-jmp", "ip_no_jmp", [
    [0n, "xfn_ip_nj"],
    [48n, gsB],
    [5n, "le", ".Lacr_p_0"],
    [0n, ".Lacr_pr_0"],
    [7n, "xfn_other"],
    [0n, ".Lacr_p_0"],
    [9n, "rt_acr_poll_slow"],
    [21n]
  ]);
  xaAcrStExpectCfgErr("inline-wrong-resume-target", "ip_bad_res", [
    [0n, "xfn_ip_br"],
    [48n, gsB],
    [5n, "le", ".Lacr_p_0"],
    [0n, ".Lacr_pr_0"],
    [7n, "xfn_other"],
    [0n, ".Lacr_p_0"],
    [9n, "rt_acr_poll_slow"],
    [7n, ".Lacr_other"],
    [0n, ".Lacr_other"],
    [21n]
  ]);
  xaAcrStExpectCfgErr("inline-dup-cold-lbl", "ip_dup_cold", [
    [0n, "xfn_ip_dc"],
    [48n, gsB],
    [5n, "le", ".Lacr_p_0"],
    [0n, ".Lacr_pr_0"],
    [7n, "xfn_other"],
    [0n, ".Lacr_p_0"],
    [9n, "rt_acr_poll_slow"],
    [7n, ".Lacr_pr_0"],
    [0n, ".Lacr_p_0"],
    [21n]
  ]);
  return xaAcrStExpectCfgErr("inline-loop-bad-cc", "ip_loop_cc", [
    [0n, "xfn_ip_lc"],
    [9n, "rt_acr_poll"],
    [0n, ".Lhdr"],
    [48n, gsB],
    [5n, "l", ".Lacr_p_1"],
    [0n, ".Lacr_pr_1"],
    [12n, 7n, 8n],
    [5n, "ne", ".Lhdr"],
    [21n],
    [0n, ".Lacr_p_1"],
    [9n, "rt_acr_poll_slow"],
    [7n, ".Lacr_pr_1"]
  ]);
}

