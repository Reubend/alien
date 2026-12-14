// [Alien pure view (ts) | 213 fns, 0 structs | 24 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Parse a dotted major.minor[.patch] Apple version string into packed Mach-O LC_BUILD_VERSION u32 (0 if nil/empty). */
export function xaObjParseVerParts(s: unknown, i: unknown, n: unknown, cur: unknown, parts: unknown): unknown {
  if ((i >= n)) {
    return reverse(cons(cur, parts));
  } else {
    const c = al_at(s, i);
    if ((c === 46n)) {
      return xaObjParseVerParts(s, al_wrap((i + 1n)), n, 0n, cons(cur, parts));
    } else {
      return xaObjParseVerParts(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((cur * 10n)) + al_wrap((c - 48n)))), parts);
    }
  }
}

/** Convert an optional version string ("14.0" / "17.2.1") or integer into Mach-O packed u32 version. */
export function xaObjParseVer(v: unknown): unknown {
  if ((v === null)) {
    return 0n;
  } else if (numberp(v)) {
    return v;
  } else if (((!stringp(v)) || (al_len(v) === 0n))) {
    return 0n;
  } else {
    const ps = xaObjParseVerParts(v, 0n, al_len(v), 0n, null);
    const maj = (pairp(ps) ? head(ps) : 0n);
    const min_2 = ((pairp(ps) && pairp(tail(ps))) ? head(tail(ps)) : 0n);
    const pat = ((pairp(ps) && pairp(tail(ps)) && pairp(tail(tail(ps)))) ? head(tail(tail(ps))) : 0n);
    return xaMachoPackVer(maj, min_2, pat);
  }
}

/** Extract lowercased alien-fn names from export-c declarations so tree-shaking retains all C-exported roots. */
export function xaObjExportFnNames(exps: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return reverse(acc);
  } else {
    const afn = stringDowncase(al_str(xaFfiExpAlienFn(head(exps))));
    return xaObjExportFnNames(tail(exps), cons(afn, acc));
  }
}

/** Extract C symbol names from export-c declarations for object-file global symbol table export. */
export function xaObjExportCSyms(exps: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return reverse(acc);
  } else {
    return xaObjExportCSyms(tail(exps), cons(xaFfiExpCSym(head(exps)), acc));
  }
}

/** Extract lowercased Alien function names from static ffi-callback descriptors for tree-shaker rooting. */
export function xaObjCbFnNames(cbs: unknown, acc: unknown): unknown {
  if ((cbs === null)) {
    return reverse(acc);
  } else {
    const afn = stringDowncase(al_str(nth(1n, head(cbs))));
    return xaObjCbFnNames(tail(cbs), cons(afn, acc));
  }
}

/**
 * Prepare a cmod for multi-target --out-obj compilation with mt-opts attached and export-c, callback, and
 * standalone C-main entry (`xa-cli-main`/`main` outside --lib) roots preserved; `&rest` calls are normalized before the
 * `-O2` arity precheck and the `apply` proper-list guard prelude is kept, exactly as in `xa-air-prep-cmod-head`.
 */
/** @caps (!jit !try) */
export function xaAirPrepCmodMt(forms: unknown, capsStr: unknown, shk: unknown, o2: unknown, contracts: unknown, tcMode: unknown, mtOpts: unknown): unknown {
  return xaAirPrepCmodMtStash(forms, capsStr, shk, o2, contracts, tcMode, mtOpts, null);
}

/**
 * `xa-air-prep-cmod-mt` with `allow-stash` admitting the host actor stash ops (`__xa_recv_stash_take` /
 * `__xa_recv_stash_put`) like `xa-compile-air-m4b-elf-eval`, for the trusted `tools/xa_eval_ext.aln` evaluator object.
 */
/** @caps (!jit !try) */
export function xaAirPrepCmodMtStash(forms: unknown, capsStr: unknown, shk: unknown, o2: unknown, contracts: unknown, tcMode: unknown, mtOpts: unknown, allowStash: unknown): unknown {
  const cspec = xaParseCapsSpec(capsStr);
  const cflags0 = ((al_truthy(contracts) || (!(cspec === null))) ? [contracts, cspec, null, null] : null);
  const strictTc = al_eq(tcMode, sym("strict"));
  const noTc = (al_bool((!al_truthy(strictTc))) && al_bool((!(tcMode === null))));
  const cflags1 = xaCflagsWithTc(cflags0, noTc, strictTc);
  const cflags = xaCflagsWithMt(cflags1, mtOpts);
  const upm = xaExpandUserMacrosPm(forms, allowStash, null);
  const uforms = head(upm);
  const hasUserStd = al_bool((!(xaPrepUserStdDefs(uforms, null) === null)));
  const hmask = xaAirNeededHookMask(uforms, true, hasUserStd);
  const needsPlp = xaAirRestApplyPlpP(uforms);
  const needEmbed = (
    al_truthy(hasUserStd)
      ? hasUserStd
      : (al_truthy(needsPlp) ? needsPlp : al_bool((!((hmask & 96n) === 0n))))
  );
  const pforms = xaModLocalizeGenPrivs(xaPrepFormsOpts(uforms, needEmbed, allowStash), tail(upm));
  const stdRoots0a = xaAirStdRoots(true, (al_truthy(shk) ? 0n : hmask), null);
  const stdRoots0 = (al_truthy(needsPlp) ? cons("xa-std-proper-list-p", stdRoots0a) : stdRoots0a);
  const mod0a = xaCmodNew();
  const xcmo2 = [o2, null, null, cflags];
  const mod0 = xaCmodUpd(mod0a, _prof, null, _pure, true, _o2, xcmo2);
  const mod1 = xaRstlLowerCmod(xaScanTopLoopPre(pforms, mod0));
  const ffi = xaCmodFfi(mod1);
  const exps = (pairp(ffi) ? tail(ffi) : null);
  const cbs = xaFfiCollectCallbacks(mod1);
  const expRoots = xaObjExportFnNames(exps, null);
  const cbRoots = xaObjCbFnNames(cbs, null);
  const entRoots = ((pairp(mtOpts) && (nth(2n, mtOpts) === null)) ? ["xa-cli-main", "main"] : null);
  const stdRoots = xaAppendFast(entRoots, xaAppendFast(cbRoots, xaAppendFast(expRoots, stdRoots0)));
  const mod1u = xaCheckUniqueMod(xaCheckFnCapsMod(mod1, al_bool((shk === null))));
  const mod1s = xaAirShakeMod(mod1u, shk, stdRoots, hasUserStd);
  const _dead = xaAirCheckDroppedUserFns(mod1u, mod1s);
  const mod1c = xaCheckCapsMod((((shk === null) || (xaCmodCaps(mod1s) === null)) ? mod1s : xaCheckFnCapsMod(mod1s, true)));
  const mres0 = (al_truthy(o2) ? xaO2MresBuild(xaCmodXcmfunord(mod1c), xaCmodXcmfuns(mod1c), null) : null);
  const prety = (al_truthy(o2) ? xaO2PrecheckTypesWith(mod1c, mres0) : null);
  return xaTraceCacheRetcounts(head(xaNteStage(mod1c, mres0, o2, al_bool((!(prety === null))), null)));
}

/**
 * Build the extra runtime root list required by --out-obj (--lib lifecycle, FFI marshalers, PAL, and main init).
 * BigInt literals and quoted constants (xa_init_program decodes them with rt_cstr_to_num / rt_w2p_alloc_vec_nil)
 * add their roots in xa-obj-rt-roots-for. When `exact-ffi-p` is true (compact `--lib`), FFI marshalers are scanned
 * directly from `exp-ir`/`cb-ir`/`u-irs` instead of rooting all 18 marshalers unconditionally.
 */
export function xaObjRtExtraRoots(libP: unknown, hasFfiP: unknown, bcloFlbls: unknown): unknown {
  return xaObjRtExtraRootsOpts(libP, hasFfiP, null, bcloFlbls);
}

/**
 * Option-taking core of `xa-obj-rt-extra-roots`: when `exact-ffi-p` is true, omits dead GC/intern/arena/error roots
 * and the bulk 18-entry FFI marshaler list (the caller supplies exact `rt_*` symbols scanned from emitted IR).
 */
export function xaObjRtExtraRootsOpts(libP: unknown, hasFfiP: unknown, exactFfiP: unknown, bcloFlbls: unknown): unknown {
  const base0 = (
    al_truthy(exactFfiP)
      ? [
        "rt_err_arity",
        "rt_err_notfn",
        "rt_sb_stack_err",
        "rt_freeze_const_globals",
        "rt_pal_init_fsgsbase",
        "rt_pal_mmap_anon_raw",
        "rt_pal_munmap_raw",
        "rt_pal_stack_limit_raw",
        "rt_pal_futex_table_init",
        "rt_pal_futex_table_destroy",
        "rt_pal_exit"
      ]
      : [
        "rt_gc_run",
        "rt_alloc_slow",
        "rt_cons_slow",
        "rt_err_arity_clo",
        "rt_err_arity",
        "rt_err_notfn",
        "rt_err_not_vec",
        "rt_sb_stack_err",
        "rt_err_catch_depth",
        "rt_bad_ret",
        "rt_arena_unwind_to",
        "rt_arena_unwind_to_depth",
        "rt_freeze_const_globals",
        "rt_intern_buf",
        "rt_b_vec",
        "rt_rem_slot",
        "rt_pal_init_fsgsbase",
        "rt_pal_mmap_anon_raw",
        "rt_pal_munmap_raw",
        "rt_pal_stack_limit_raw",
        "rt_pal_futex_table_init",
        "rt_pal_futex_table_destroy",
        "rt_pal_exit"
      ]
  );
  const ffiRoots = ((al_truthy(hasFfiP) && (!al_truthy(exactFfiP))) ? [
    "rt_ffi_i64_to_val",
    "rt_ffi_u64_to_val",
    "rt_ffi_val_to_i64",
    "rt_ffi_val_to_u64",
    "rt_ffi_val_to_i32",
    "rt_ffi_val_to_u32",
    "rt_ffi_box_f64",
    "rt_ffi_val_to_f64",
    "rt_ffi_val_to_f32",
    "rt_ffi_val_to_bool",
    "rt_ffi_bool_to_val",
    "rt_ffi_cstr_to_val",
    "rt_ffi_cbytes_to_val",
    "rt_ffi_cmutbytes_to_val",
    "rt_ffi_val_to_cstr_buf",
    "rt_ffi_cleanup_unwind",
    "rt_ffi_cleanup_pop_one",
    "rt_ffi_set_last_err",
    "rt_ffi_clear_last_err",
    "rt_ffi_set_last_err_val"
  ] : (al_truthy(hasFfiP) ? ["rt_ffi_cleanup_unwind"] : null));
  const modeRoots = (
    al_truthy(libP)
      ? [
        "rt_lib_init",
        "rt_lib_attach_tc",
        "rt_lib_thread_detach",
        "rt_lib_shutdown",
        "rt_lib_last_error",
        "rt_lib_init_globals_on_tc",
        "rt_lib_tc_destroy",
        "rt_ffi_cleanup_unwind",
        "rt_ffi_set_last_err_val"
      ]
      : ["rt_init_main_tc"]
  );
  return xaAppendFast(bcloFlbls, xaAppendFast(modeRoots, xaAppendFast(ffiRoots, base0)));
}

/** Extend the --out-obj runtime roots with the xa_init_program roots of xa-obj-init-rt-roots. */
export function xaObjRtRootsFor(cmod: unknown, libP: unknown, hasFfiP: unknown, bcloFlbls: unknown): unknown {
  return xaAppendFast(xaObjInitRtRoots(cmod), xaObjRtExtraRoots(libP, hasFfiP, bcloFlbls));
}

/**
 * Option-taking `xa-obj-rt-roots-for` accepting exact scanned IR `rt_*` refs, `f64-p` (`t` on x86-64, `nil` on AArch64),
 * and `qs-p` (when static pair quotes unpack lazily in `.bss` instead of calling `rt_b_cons` at startup).
 */
// local
function xaObjRtRootsForOptsQs(cmod: unknown, libP: unknown, hasFfiP: unknown, exactFfiP: unknown, f64P: unknown, qsP: unknown, irRefs: unknown, bcloFlbls: unknown): unknown {
  return xaAppendFast(
    xaObjInitRtRootsQs(cmod, f64P, qsP),
    xaAppendFast(irRefs, xaObjRtExtraRootsOpts(libP, hasFfiP, exactFfiP, bcloFlbls))
  );
}

/** Option-taking `xa-obj-rt-roots-for` accepting exact scanned IR `rt_*` refs and `f64-p` (`t` on x86-64, `nil` on AArch64). */
// local
function xaObjRtRootsForOpts(cmod: unknown, libP: unknown, hasFfiP: unknown, exactFfiP: unknown, f64P: unknown, irRefs: unknown, bcloFlbls: unknown): unknown {
  return xaObjRtRootsForOptsQs(cmod, libP, hasFfiP, exactFfiP, f64P, null, irRefs, bcloFlbls);
}

/**
 * Build the set of legitimate external symbols of a relocatable object: every libc/libSystem symbol the runtime
 * imports (PAL call-ext targets) plus the user's extern-c C symbols.
 */
export function xaObjAllowedExts(exts: unknown): unknown {
  const m0 = xaObjStrSetLoop(xaAirRtPalImportNames(), new Map());
  return xaObjStrSetLoop(xaObjExternCSyms(exts, null), m0);
}

/**
 * Target-aware xa-obj-allowed-exts: Windows objects also import the Win32 PAL symbols (kernel32 and friends) and the
 * GetLastError/SetLastError pair the Win64 entry wrappers call to preserve the caller's last-error value.
 */
export function xaObjAllowedExtsTd(exts: unknown, td: unknown): unknown {
  const m = xaObjAllowedExts(exts);
  if (((!(td === null)) && al_truthy(xaAirRtTargetWindowsP(td)))) {
    return xaObjStrSetLoop(cons("GetLastError", cons("SetLastError", xaAirRtPalWinImportNames())), m);
  } else {
    return m;
  }
}

/** Insert every string of xs into map m as a key mapped to t. */
export function xaObjStrSetLoop(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    return xaObjStrSetLoop(tail(xs), mapPut(m, head(xs), true));
  }
}

/** Collect the C symbols of extern-c declarations. */
export function xaObjExternCSyms(exts: unknown, acc: unknown): unknown {
  if ((exts === null)) {
    return reverse(acc);
  } else {
    return xaObjExternCSyms(tail(exts), cons(xaFfiExtCSym(head(exts)), acc));
  }
}

/**
 * Fail closed at compile time when an undefined reference is not a runtime import or user extern-c symbol: a
 * missing internal rt_* /xa_* routine or label must never become an undefined import resolved by the host link.
 */
export function xaObjCheckExts(extSyms: unknown, allowed: unknown): unknown {
  if ((extSyms === null)) {
    return true;
  } else if (allowed.has(head(extSyms))) {
    return xaObjCheckExts(tail(extSyms), allowed);
  } else {
    throw new Error(("xa-compile-air-obj: unresolved internal symbol " + (al_str(head(extSyms)) + " (not a runtime libc import or extern-c symbol)")));
  }
}

/**
 * Reject extern-c C symbols that name a label defined inside the object: the call would bind to the internal
 * routine with the C ABI instead of the foreign function.
 */
export function xaObjCheckExternCollisions(exts: unknown, defM: unknown): unknown {
  if ((exts === null)) {
    return true;
  } else if (defM.has(xaFfiExtCSym(head(exts)))) {
    throw new Error(("FFI error: extern-c symbol " + (xaFfiExtCSym(head(exts)) + " collides with an internal symbol of the compiled object")));
  } else {
    return xaObjCheckExternCollisions(tail(exts), defM);
  }
}

/**
 * Fail closed when an exported global name (export-c or lifecycle/main symbol, the keys of watch) is defined twice
 * in a normalized x86-64 IR stream: an export colliding with an internal label would otherwise silently resolve to
 * whichever definition the assembler saw last. Returns the updated seen map.
 */
export function xaObjX64CheckDupLabels(insts: unknown, watch: unknown, seen: unknown): unknown {
  if ((insts === null)) {
    return seen;
  } else {
    const ins = head(insts);
    if ((pairp(ins) && (head(ins) === 0n) && watch.has(nth(1n, ins)))) {
      const lbl = nth(1n, ins);
      if (seen.has(lbl)) {
        throw new Error(("FFI error: exported symbol " + (al_str(lbl) + " collides with an internal symbol")));
      } else {
        return xaObjX64CheckDupLabels(tail(insts), watch, mapPut(seen, lbl, true));
      }
    } else {
      return xaObjX64CheckDupLabels(tail(insts), watch, seen);
    }
  }
}

/** AArch64 twin of xa-obj-x64-check-dup-labels over `(lbl NAME)` code/data forms. */
export function xaObjA64CheckDupLabels(forms: unknown, watch: unknown, seen: unknown): unknown {
  if ((forms === null)) {
    return seen;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("lbl")) && watch.has(nth(1n, f)))) {
      const lbl = nth(1n, f);
      if (seen.has(lbl)) {
        throw new Error(("FFI error: exported symbol " + (al_str(lbl) + " collides with an internal symbol")));
      } else {
        return xaObjA64CheckDupLabels(tail(forms), watch, mapPut(seen, lbl, true));
      }
    } else {
      return xaObjA64CheckDupLabels(tail(forms), watch, seen);
    }
  }
}

/** Insert the car of every (label . offset) pair (relocated .bss buffers) into map m as a key mapped to t. */
export function xaObjPairKeySet(pairs: unknown, m: unknown): unknown {
  if ((pairs === null)) {
    return m;
  } else {
    return xaObjPairKeySet(tail(pairs), mapPut(m, head(head(pairs)), true));
  }
}

/** Index every `(lbl NAME)` of an AArch64 code/data form list into map m. */
export function xaObjA64LabelSet(forms: unknown, m: unknown): unknown {
  if ((forms === null)) {
    return m;
  } else {
    const f = head(forms);
    return xaObjA64LabelSet(tail(forms), ((pairp(f) && al_eq(head(f), sym("lbl"))) ? mapPut(m, nth(1n, f), true) : m));
  }
}

/** Drop `"rt_b_cons"` from a quote root list: static-quote DAGs unpack cons cells in `.bss` via `xa_qs_fix` instead. */
// local
function xaObjDropConsRoot(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return reverse(acc);
  } else if (al_equal(head(rs), "rt_b_cons")) {
    return xaObjDropConsRoot(tail(rs), acc);
  } else {
    return xaObjDropConsRoot(tail(rs), cons(head(rs), acc));
  }
}

/** Partition `(qid . datum)` quotes into `(eager . static)` for lazy static-quote DAG root scanning. */
// local
function xaObjSplitQsQuos(quos: unknown, eager: unknown, static_: unknown): unknown {
  if ((quos === null)) {
    return cons(eager, static_);
  } else {
    const ent = head(quos);
    if (al_truthy(xaQsStaticP(tail(ent)))) {
      return xaObjSplitQsQuos(tail(quos), eager, cons(ent, static_));
    } else {
      return xaObjSplitQsQuos(tail(quos), cons(ent, eager), static_);
    }
  }
}

/**
 * Runtime roots `xa_init_program` needs beyond the user module when `qs-p` offloads static pair quotes to the `.bss`
 * DAG: eager quotes keep all roots while static quotes keep only atom initializers (f64, BigInt, symbol).
 */
// local
function xaObjInitRtRootsQs(cmod: unknown, f64P: unknown, qsP: unknown): unknown {
  if ((!al_truthy(qsP))) {
    return xaObjInitRtRootsFor(cmod, f64P);
  } else {
    const r0 = ((xaCmodXcmbigord(cmod) === null) ? null : ["rt_cstr_to_num"]);
    const sp = xaObjSplitQsQuos(xaCmodXcmquos(cmod), null, null);
    const r1 = xaAirRtScanQuosRoots(head(sp), f64P, r0);
    const sr = xaObjDropConsRoot(xaAirRtScanQuosRoots(tail(sp), f64P, null), null);
    return xaAppendFast(sr, r1);
  }
}

/**
 * Runtime roots `xa_init_program` needs beyond the user module: `rt_cstr_to_num` for BigInt literals plus only the
 * exact initializer helpers required by quoted constants (`xa-air-rt-scan-quos-roots`).
 */
export function xaObjInitRtRootsFor(cmod: unknown, f64P: unknown): unknown {
  const r0 = ((xaCmodXcmbigord(cmod) === null) ? null : ["rt_cstr_to_num"]);
  return xaAirRtScanQuosRoots(xaCmodXcmquos(cmod), f64P, r0);
}

/** Default x86-64 wrapper for `xa-obj-init-rt-roots-for`. */
export function xaObjInitRtRoots(cmod: unknown): unknown {
  return xaObjInitRtRootsFor(cmod, true);
}

/** Resolve an export-c alien-fn symbol to its mangled AIR function label from fn-lbl-map. */
export function xaObjResolveFnLbl(fname: unknown, fnLblMap: unknown): unknown {
  const k = stringDowncase(al_str(fname));
  const hit = xaSbGet(k, fnLblMap);
  if ((hit === null)) {
    throw new Error(("xa-compile-air-obj: export-c function label not found: " + k));
  } else {
    return head(tail(hit));
  }
}

/** Pick standalone C main entry label ("xa-cli-main" or "main") from fn-lbl-map, or nil if none defined. */
export function xaObjPickEntryLbl(fnLblMap: unknown): unknown {
  const h1 = xaSbGet("xa-cli-main", fnLblMap);
  if ((!(h1 === null))) {
    return head(tail(h1));
  } else {
    const h2 = xaSbGet("main", fnLblMap);
    if ((!(h2 === null))) {
      return head(tail(h2));
    } else {
      return null;
    }
  }
}

/**
 * Compile a list of AIR-L functions to x86-64 peepholed IR lists for target descriptor td, threading cmod; checked
 * builds re-check each peepholed function, since the post-emission check inside the backend precedes the peephole.
 */
// local
function xaObjX64CompileFnsTdLoop(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, raTgt: unknown, td: unknown, checkP: unknown, nogc: unknown, nhrCtx: unknown, fpre: unknown, qsP: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return cons(cmod, reverse(acc));
  } else {
    const res = (
      al_truthy(fpre)
        ? xaBeX64CompileFnLegalized(
          xaBeX64LegalizeFpx(head(funcs), fpre, true),
          fnLblMap,
          dataMap,
          cmod,
          null,
          checkP,
          raTgt,
          null,
          td,
          nogc,
          nhrCtx,
          null
        )
        : xaBeX64CompileFnTdNhr(head(funcs), fnLblMap, dataMap, cmod, null, checkP, raTgt, td, nogc, nhrCtx)
    );
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const pl = tail(res);
      const newMod = nth(1n, pl);
      const ir0 = xaPeepholeForMod(nth(0n, pl), newMod);
      const e = (al_truthy(checkP) ? xaBeX64FinalIrErr(xaAirFnName(head(funcs)), ir0, nth(2n, pl)) : null);
      const qsl = (al_truthy(qsP) ? xaQsNewLbls(xaCmodXcmquos(newMod), xaCmodXcmquos(cmod), newMod, null) : null);
      const ir = ((qsl === null) ? ir0 : xaQsRewriteIr(ir0, qsl, null));
      if (al_truthy(e)) {
        throw new Error(e);
      } else {
        return xaObjX64CompileFnsTdLoop(tail(funcs), fnLblMap, dataMap, xaCmodUpd(newMod, _code, null), raTgt, td, checkP, nogc, nhrCtx, fpre, qsP, cons(ir, acc));
      }
    }
  }
}

/** Compile a list of AIR-L functions to x86-64 IR for td, threading module-wide nogc and no-heap-regs facts. */
export function xaObjX64CompileFnsTd(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, raTgt: unknown, td: unknown, acc: unknown): unknown {
  return xaObjX64CompileFnsTdIr(funcs, fnLblMap, dataMap, cmod, raTgt, td, null, acc);
}

/** Compile x86-64 user functions with optional backend IR checks. */
export function xaObjX64CompileFnsTdIr(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, raTgt: unknown, td: unknown, checkP: unknown, acc: unknown): unknown {
  const qsP = (
    (!(td === null))
      ? (al_truthy(xaTgtCoffP(td)) ? al_bool((!al_truthy(xaCmodSandboxP(cmod)))) : null)
      : null
  );
  return xaObjX64CompileFnsTdLoop(funcs, xaBeX64FpxLabelMap(fnLblMap), dataMap, cmod, raTgt, td, checkP, xaBeX64ComputeNogcFns(funcs), xaBeX64MkNhrCtx(funcs, raTgt), null, qsP, acc);
}

/** Runtime object bodies inherit checked whole-runtime FP feature preconditions from the template shards. */
export function xaObjX64CompileRtTd(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, raTgt: unknown, td: unknown): unknown {
  return xaObjX64CompileFnsTdLoop(funcs, fnLblMap, dataMap, cmod, raTgt, td, null, xaBeX64ComputeNogcFns(funcs), xaBeX64MkNhrCtx(funcs, raTgt), xaBeX64FpxUserTable(), null, null);
}

/** Compile a list of AIR-L functions to x86-64 peepholed IR lists, threading cmod. */
export function xaObjX64CompileFns(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, acc: unknown): unknown {
  return xaObjX64CompileFnsTd(funcs, fnLblMap, dataMap, cmod, xaAirRaTargetX64(), null, acc);
}

/** Flatten a list of IR instruction lists into one forward IR list tail-recursively. */
export function xaObjFlattenIrsRev(irs: unknown, acc: unknown): unknown {
  if ((irs === null)) {
    return reverse(acc);
  } else {
    return xaObjFlattenIrsRev(tail(irs), xaRevPrepend(head(irs), acc));
  }
}

/** Emit x86-64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map and target td. */
export function xaObjX64EmitTrampsTd(exps: unknown, libPfx: unknown, td: unknown, fnLblMap: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return xaObjFlattenIrsRev(reverse(acc), null);
  } else {
    const d = head(exps);
    const flbl = xaObjResolveFnLbl(xaFfiExpAlienFn(d), fnLblMap);
    const tir = xaBeX64EmitExportCTrampLblTd(d, libPfx, flbl, td);
    return xaObjX64EmitTrampsTd(tail(exps), libPfx, td, fnLblMap, cons(tir, acc));
  }
}

/** Emit x86-64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map. */
export function xaObjX64EmitTramps(exps: unknown, libPfx: unknown, fnLblMap: unknown, acc: unknown): unknown {
  return xaObjX64EmitTrampsTd(exps, libPfx, null, fnLblMap, acc);
}

/**
 * Emit a GC-scannable 2-root prologue for tc-r15 mode (pushing tagged nil in slot -32 to preserve -40-slot*8 offsets).
 * A frame needing more GC slots than the walkers scan fails the compile (`xa-frame-slots-check`).
 */
export function xaObjX64ProR15(nslots: unknown, acc: unknown): unknown {
  const _n = xaFrameSlotsCheck(nslots);
  const buf = xaAsm(acc, push(5n));
  const buf_2 = xaAsm(buf, movRr(5n, 4n));
  const buf_3 = xaAsm(buf_2, pushI(nslots));
  const buf_4 = xaAsm(buf_3, push(3n));
  const buf_5 = xaAsm(buf_4, push(14n));
  const buf_6 = xaAsm(buf_5, pushI(7n));
  return xaRtProSlots((nslots - 3n), buf_6);
}

/** Emit a 2-root epilogue for tc-r15 mode restoring r14/rbx/rsp/rbp without touching r15. */
export function xaObjX64EpiR15(acc: unknown): unknown {
  return xaAsm(acc, movRm(14n, 5n, -24n), movRm(3n, 5n, -16n), movRr(4n, 5n), pop(5n), ret());
}

/** Emit x86-64 xa_init_program IR over explicit emission-ordered quotes `rquos` for relocatable object builds. */
export function xaObjX64InitProgramIrFor(qmod0: unknown, rquos: unknown, topFn: unknown, tcR15P: unknown): unknown {
  const initregs = (al_truthy(tcR15P) ? [3n, 14n] : [3n, 14n, 15n]);
  const ctx0 = makeXaFnctx("", "", null, null, 0n, 0n, null, null, null, null, null, initregs, 0n, null);
  const rq = xaInitQuotesLoop(rquos, ctx0, qmod0);
  const ctx2 = head(rq);
  const qmod1 = tail(rq);
  const quocode = reverse(xaCmodXcmcode(qmod1));
  const smod2 = xaCmodUpd(qmod1, _code, null);
  const objpfx = xaCmodXcmobjpfx(smod2);
  const nslots0 = (3n + xaFnctxXfcmaxslot(ctx2));
  const nslots = (((nslots0 & 1n) === 0n) ? al_wrap((nslots0 + 1n)) : nslots0);
  const buf = xaAsm(null, label("xa_init_program"));
  const buf_2 = (al_truthy(tcR15P) ? xaObjX64ProR15(nslots, buf) : xaRtProWith(nslots, 0n, buf));
  const buf_3 = xaInitSymsBuf(reverse(xaCmodXcmsymord(smod2)), objpfx, buf_2);
  const buf_4 = xaInitBigsBuf(reverse(xaCmodXcmbigord(smod2)), objpfx, buf_3);
  const buf_5 = xaRevPrepend(quocode, buf_4);
  const buf_6 = xaAsm(buf_5, call("rt_freeze_const_globals"));
  const topcode = ((xaCmodXcmtops(smod2) === null) ? null : xaAsm(null, call(("xfn_" + topFn))));
  const tpr = xaEmitInitTopcode(topcode, true, smod2, buf_6);
  const smod2b = tail(tpr);
  const buf_7 = (al_truthy(tcR15P) ? xaObjX64EpiR15(head(tpr)) : xaRtEpiOnto(head(tpr)));
  const opt = xaPeepholeForMod(reverse(buf_7), smod2b);
  return cons(xaCmodUpd(smod2b, _code, null), opt);
}

/** Emit x86-64 xa_init_program IR list for relocatable object builds with optional tc-r15 2-root mode. */
export function xaObjX64InitProgramIrOpts(cmod: unknown, topFn: unknown, tcR15P: unknown): unknown {
  const qmod0 = xaCmodUpd(cmod, _code, null, _cold, null);
  return xaObjX64InitProgramIrFor(qmod0, reverse(xaCmodXcmquos(qmod0)), topFn, tcR15P);
}

/** Emit x86-64 xa_init_program IR list for relocatable object builds, returning (cmod . ir-list). */
export function xaObjX64InitProgramIr(cmod: unknown, topFn: unknown): unknown {
  return xaObjX64InitProgramIrOpts(cmod, topFn, null);
}

/** Index all defined labels in normalized x86-64 IR into a map. */
export function xaObjX64CollectDefs(insts: unknown, m: unknown): unknown {
  if ((insts === null)) {
    return m;
  } else {
    const ins = head(insts);
    if ((pairp(ins) && (head(ins) === 0n))) {
      return xaObjX64CollectDefs(tail(insts), mapPut(m, nth(1n, ins), true));
    } else {
      return xaObjX64CollectDefs(tail(insts), m);
    }
  }
}

/** Scan normalized x86-64 code IR for external undefined symbol references not in def-m. */
export function xaObjX64CollectExts(insts: unknown, defM: unknown, seen: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return reverse(acc);
  } else {
    const ins = head(insts);
    const op = (pairp(ins) ? head(ins) : -1n);
    const lbl = (((op === 7n) || (op === 9n)) ? nth(1n, ins) : (((op === 15n) || (op === 16n)) ? nth(2n, ins) : ((op === 17n) ? nth(1n, ins) : null)));
    if ((stringp(lbl) && ((defM.get(lbl) ?? null) === null) && ((seen.get(lbl) ?? null) === null))) {
      return xaObjX64CollectExts(tail(insts), defM, mapPut(seen, lbl, true), cons(lbl, acc));
    } else {
      return xaObjX64CollectExts(tail(insts), defM, seen, acc);
    }
  }
}

/** Compile a list of AIR-L functions to AArch64 IR lists for tgt-desc, threading cmod. */
export function xaObjA64CompileFns(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, raTgt: unknown, acc: unknown): unknown {
  return xaObjA64CompileFnsNhr(funcs, fnLblMap, dataMap, cmod, raTgt, null, null, acc);
}

/** `xa-obj-a64-compile-fns` with AArch64 no-heap-regs facts `nhr` (a module map from `xa-be-a64-user-nhr-fns`, or nil). */
export function xaObjA64CompileFnsNhr(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, raTgt: unknown, nhr: unknown, checkP: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return cons(cmod, reverse(acc));
  } else {
    const res = xaBeA64CompileFnWithTgtSvNhr(head(funcs), fnLblMap, dataMap, cmod, null, checkP, raTgt, null, nhr);
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const pl = tail(res);
      const ir = nth(0n, pl);
      const ncmod = xaBeA64CmodResetCode(nth(1n, pl));
      return xaObjA64CompileFnsNhr(tail(funcs), fnLblMap, dataMap, ncmod, raTgt, nhr, checkP, cons(ir, acc));
    }
  }
}

/** Emit AArch64 export-c trampolines with shared TC save/restore helpers, optionally adding a verified leaf entry. */
export function xaObjA64EmitTrampsIndexedLoop(exps: unknown, libPfx: unknown, tgtDesc: unknown, fnLblMap: unknown, libP: unknown, idx: unknown, lseP: unknown, outP: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    const base = xaObjFlattenIrsRev(reverse(acc), null);
    if (al_truthy(outP)) {
      return xaAppendFast(base, xaBeA64TrampSharedHelpers());
    } else {
      return base;
    }
  } else {
    const d = head(exps);
    const flbl = xaObjResolveFnLbl(xaFfiExpAlienFn(d), fnLblMap);
    const tir = xaBeA64EmitExportCTrampLblOptsLseOut(d, libPfx, tgtDesc, flbl, libP, lseP, outP);
    return xaObjA64EmitTrampsIndexedLoop(tail(exps), libPfx, tgtDesc, fnLblMap, libP, idx, lseP, outP, cons(xaBeA64LeafTrampTd(d, flbl, idx, tir, tgtDesc), acc));
  }
}

/** Emit AArch64 export-c trampolines, optionally replacing the entry with a verified leaf and outlining shared TC helpers. */
export function xaObjA64EmitTrampsIndexed(exps: unknown, libPfx: unknown, tgtDesc: unknown, fnLblMap: unknown, libP: unknown, idx: unknown, lseP: unknown, acc: unknown): unknown {
  return xaObjA64EmitTrampsIndexedLoop(exps, libPfx, tgtDesc, fnLblMap, libP, idx, lseP, pairp(exps), acc);
}

/** Preserve the general entry at call sites without matched AIR and MIR bodies. */
export function xaObjA64EmitTrampsOpts(exps: unknown, libPfx: unknown, tgtDesc: unknown, fnLblMap: unknown, libP: unknown, acc: unknown): unknown {
  return xaObjA64EmitTrampsIndexed(exps, libPfx, tgtDesc, fnLblMap, libP, null, (
    al_bool((!(tgtDesc === null))) &&
    (al_equal(xaTgtOs(tgtDesc), "darwin") || al_equal(xaTgtOs(tgtDesc), "ios-sim"))
  ), acc);
}

/** Emit AArch64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map. */
export function xaObjA64EmitTramps(exps: unknown, libPfx: unknown, tgtDesc: unknown, fnLblMap: unknown, acc: unknown): unknown {
  return xaObjA64EmitTrampsOpts(exps, libPfx, tgtDesc, fnLblMap, true, acc);
}

/**
 * Report whether an AIR function list defines the routine named nm (used to detect the Apple pthread trampoline
 * placeholder that the runtime shaker kept because rt_pal_thread_spawn_tc is reachable).
 */
export function xaObjA64HasFnP(fns: unknown, nm: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_equal(xaAirFnName(head(fns)), nm)) {
    return true;
  } else {
    return xaObjA64HasFnP(tail(fns), nm);
  }
}

/**
 * Apple and Android objects (pthread-p): replace the fail-closed AIR rt_pal_pthread_trampoline placeholder with the
 * machine-level trampoline (x28/x27/x26 setup, terminated frame chain, [tc+192] release store, zero TPIDR_EL0 writes).
 * Returns (rt-fns . extra-tramp-ir); objects that never start a thread keep their runtime list and get no extra IR.
 */
export function xaObjA64ApplePthreadSwap(pthreadP: unknown, fns: unknown): unknown {
  if ((al_truthy(pthreadP) && al_truthy(xaObjA64HasFnP(fns, "rt_pal_pthread_trampoline")))) {
    return cons(xaAirRtPalDropFallbackTramp(fns, null), xaAirRtPalA64PthreadTrampIr());
  } else {
    return cons(fns, null);
  }
}

/**
 * x86-64 Android (tc-r15) objects: replace the fail-closed AIR rt_pal_pthread_trampoline placeholder with the
 * machine-level tc-r15 trampoline (r15/r12/r13 setup, terminated frame, [tc+192] store, zero %gs/arch_prctl).
 * Returns (rt-fns . extra-tramp-ir); other x86-64 objects keep their runtime list unchanged and get no extra IR.
 */
export function xaObjX64AndroidPthreadSwap(androidP: unknown, fns: unknown): unknown {
  if ((al_truthy(androidP) && al_truthy(xaObjA64HasFnP(fns, "rt_pal_pthread_trampoline")))) {
    return cons(xaAirRtPalDropFallbackTramp(fns, null), xaAirRtPalX64PthreadTrampIr());
  } else {
    return cons(fns, null);
  }
}

/**
 * Add the runtime routines the Darwin C main (xa-be-a64-emit-darwin-main) calls beyond the stock --out-obj roots
 * (rt_sigaction_ign_pipe) to roots for Apple executables; libraries and non-Apple objects keep roots unchanged.
 */
export function xaObjA64DarwinMainRoots(appleP: unknown, libP: unknown, roots: unknown): unknown {
  if ((al_truthy(appleP) && (!al_truthy(libP)))) {
    return cons("rt_sigaction_ign_pipe", roots);
  } else {
    return roots;
  }
}

/** Strip Linux-only rt_clone_thread (containing svc 0 and msr-tpidr) from xa-be-a64-tramp-core-ir on Apple targets. */
export function xaObjA64StripCloneLoop(ir: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else if (al_equal(head(ir), [sym("lbl"), "rt_clone_thread"])) {
    return reverse(cons([sym("ret")], cons([sym("movn"), 0n, 0n, 0n], cons([sym("lbl"), "rt_clone_thread"], acc))));
  } else {
    return xaObjA64StripCloneLoop(tail(ir), cons(head(ir), acc));
  }
}

/** Return shaken AArch64 object trampolines omitting dead GC, tail-guard, call_clo_vec, try/unwind, clone, and sandbox paths. */
export function xaObjA64RtTrampsShaken(stripCloneP: unknown, ffiP: unknown, usesJitP: unknown, gcRtP: unknown, refM: unknown, shaniP: unknown, crc32cP: unknown, cpuDetP: unknown): unknown {
  const gcP = (al_truthy(usesJitP) ? usesJitP : (al_truthy(gcRtP) ? gcRtP : xaSbHasP("rt_gc_entry", refM)));
  const tguardP = (
    al_truthy(usesJitP)
      ? usesJitP
      : al_or(xaSbHasP("rt_tail_guard", refM), () => xaSbHasP("rt_tail_guard_chk", refM))
  );
  const cvecP = (al_truthy(usesJitP) ? usesJitP : xaSbHasP("rt_call_clo_vec", refM));
  const cloneP = (al_truthy(usesJitP) ? usesJitP : xaSbHasP("rt_clone_thread", refM));
  const tryP = (
    al_truthy(usesJitP)
      ? usesJitP
      : al_or(xaSbHasP("rt_b_xa_try", refM), () => xaSbHasP("rt_try_catch", refM))
  );
  const catchP = al_or(
    xaSbHasP("rt_catch_barrier", refM),
    () => al_or(xaSbHasP("rt_unwind_return", refM), () => xaSbHasP("rt_bad_ret", refM))
  );
  const sbljP = (
    al_truthy(usesJitP)
      ? usesJitP
      : (
        al_truthy(tryP)
          ? tryP
          : (
            al_truthy(ffiP)
              ? ffiP
              : al_or(xaSbHasP("rt_sb_longjmp", refM), () => xaSbHasP("rt_jit_invoke_tramp", refM))
          )
      )
  );
  return xaAppendFast(
    xaBeA64TrampCoreIrShaken(gcP, tguardP, cvecP, cloneP, stripCloneP),
    xaAppendFast(
      (al_truthy(tryP) ? xaBeA64TrampTryIrOpts(ffiP) : (al_truthy(catchP) ? xaBeA64TrampCatchOnlyIr() : null)),
      (
        al_truthy(usesJitP)
          ? xaBeA64TrampSbIrOptsCpu(shaniP, crc32cP, cpuDetP)
          : xaBeA64TrampSbRawIr(sbljP, shaniP, crc32cP, cpuDetP)
      )
    )
  );
}

/** Return AArch64 runtime trampolines without Linux `_start`, omitting unused SHA-256, CRC32C, and CPU-detect leaves. */
export function xaObjA64RtTrampsOpts(stripCloneP: unknown, ffiP: unknown, shaniP: unknown, crc32cP: unknown, cpuDetP: unknown): unknown {
  const core = (
    al_truthy(stripCloneP)
      ? xaObjA64StripCloneLoop(xaBeA64TrampCoreIr(), null)
      : xaBeA64TrampCoreIr()
  );
  return xaAppendFast(
    core,
    xaAppendFast(xaBeA64TrampTryIrOpts(ffiP), xaBeA64TrampSbIrOptsCpu(shaniP, crc32cP, cpuDetP))
  );
}

/**
 * Return AArch64 runtime trampolines without Linux _start; strip-clone-p (Apple, Android) replaces rt_clone_thread with
 * a -1 stub (zero svc on Apple, no TPIDR_EL0 write on Android). ffi-p selects the try trampoline that also unwinds
 * c-str FFI buffers when a try catches a trap.
 */
export function xaObjA64RtTramps(stripCloneP: unknown, ffiP: unknown): unknown {
  return xaObjA64RtTrampsOpts(stripCloneP, ffiP, true, true, true);
}

/** Convert frozen callback param descriptors `(name ty)` to dotted `(name . ty)` pairs for x86-64 trampolines. */
export function xaObjNormCbParamsLoop(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const pair = ((!pairp(p)) ? cons("a", p) : ((pairp(tail(p)) && (tail(tail(p)) === null)) ? cons(head(p), head(tail(p))) : p));
    return xaObjNormCbParamsLoop(tail(ps), cons(pair, acc));
  }
}

/** Normalize frozen `xa-ffi-collect-callbacks` descriptors so `xa-be-x64-emit-callback-tramps` receives `(name . ty)` params. */
export function xaObjNormCbsForX64Loop(cbs: unknown, acc: unknown): unknown {
  if ((cbs === null)) {
    return reverse(acc);
  } else {
    const cb = head(cbs);
    return xaObjNormCbsForX64Loop(tail(cbs), cons([nth(0n, cb), nth(1n, cb), xaObjNormCbParamsLoop(nth(2n, cb), null), nth(3n, cb)], acc));
  }
}

/** Return t when a standalone (non --lib) object defines export-c or ffi-callback entries needing the main-TC anchor. */
export function xaObjSaAnchorP(libP: unknown, exps: unknown, cbs: unknown): unknown {
  return (al_bool((!al_truthy(libP))) && (pairp(exps) || pairp(cbs)));
}

/** Return ir with the instruction list ins spliced right after the first instruction equal to pat (error if absent). */
export function xaObjIrInsertAfter(ir: unknown, pat: unknown, ins: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    throw new Error("xa-obj-ir-insert-after: anchor instruction not found");
  } else if (al_equal(head(ir), pat)) {
    return xaRevPrepend(cons(head(ir), acc), xaAppendFast(ins, tail(ir)));
  } else {
    return xaObjIrInsertAfter(tail(ir), pat, ins, cons(head(ir), acc));
  }
}

/**
 * Emit minimal standalone `rt_lib_enter` stub for x86-64 non-`--lib` objects that define export-c or callback entries.
 * Delegates tc-r15/Win64 and SysV stubs to `xa_be_x64.aln` helpers.
 */
export function xaObjX64StandaloneCbEnterIr(tcR15P: unknown): unknown {
  if (al_truthy(tcR15P)) {
    return xaBeX64StandaloneCbEnterTcr15Ir();
  } else {
    return xaBeX64StandaloneCbEnterSysvIr();
  }
}

/** Zero-initialized 8-byte-aligned standalone main-TC anchor and live-thread list slots (x86-64 IR data forms). */
export function xaObjX64SaAnchorData(): unknown {
  return [
    [50n],
    [0n, "rt_sa_main_tc"],
    [46n, 0n],
    [0n, "rt_sa_main_sp_hi"],
    [46n, 0n],
    [0n, "rt_sa_thr_lock"],
    [46n, 0n],
    [0n, "rt_sa_thr_head"],
    [46n, 0n]
  ];
}

/** Zero-initialized 8-byte-aligned standalone main-TC anchor slots (AArch64 data forms). */
export function xaObjA64SaAnchorData(): unknown {
  return [
    [sym("align8")],
    [sym("lbl"), "rt_sa_main_tc"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_sa_main_sp_hi"],
    [sym("u64"), 0n]
  ];
}

/** Register the main TC (`r15` under tc-r15/Win64, else `gs:[0]`) and the C main frame rsp right after rt_init_main_tc. */
export function xaObjX64SaAnchorMain(mainIr: unknown, tcR15P: unknown): unknown {
  return xaObjIrInsertAfter(mainIr, [9n, "rt_init_main_tc"], xaBeX64SaAnchorIns(tcR15P), null);
}

/** Register the main TC (x28) and the C main frame sp as the standalone anchor right after rt_init_main_tc (AArch64). */
export function xaObjA64SaAnchorMain(mainIr: unknown): unknown {
  return xaObjIrInsertAfter(mainIr, [sym("bl"), "rt_init_main_tc"], [
    [sym("adr-str-x"), 28n, 16n, "rt_sa_main_tc"],
    [sym("add-i"), 17n, 31n, 0n],
    [sym("adr-str-x"), 17n, 16n, "rt_sa_main_sp_hi"]
  ], null);
}

/** Collect distinct `rt_*` symbol references from an x86-64 IR list (call/jmp/jcc/rip-rel operands). */
// local
function xaObjX64IrRtRefs(insts: unknown, seen: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return cons(seen, acc);
  } else {
    const ins = head(insts);
    const op = (pairp(ins) ? head(ins) : -1n);
    const lbl = (((op === 7n) || (op === 9n) || (op === 17n)) ? nth(1n, ins) : (((op === 5n) || (op === 15n) || (op === 16n)) ? nth(2n, ins) : null));
    if ((stringp(lbl) && al_truthy(stringEqAt(lbl, 0n, "rt_")) && ((seen.get(lbl) ?? null) === null))) {
      return xaObjX64IrRtRefs(tail(insts), mapPut(seen, lbl, true), cons(lbl, acc));
    } else {
      return xaObjX64IrRtRefs(tail(insts), seen, acc);
    }
  }
}

/** Collect distinct `rt_*` symbol references across a list of x86-64 IR lists. */
// local
function xaObjX64IrsRtRefs(irs: unknown, seen: unknown, acc: unknown): unknown {
  if ((irs === null)) {
    return acc;
  } else {
    const r = xaObjX64IrRtRefs(head(irs), seen, acc);
    return xaObjX64IrsRtRefs(tail(irs), head(r), tail(r));
  }
}

/** Collect distinct `rt_*` symbol references from an AArch64 IR instruction list (inspecting every string operand). */
// local
function xaObjA64FormRtRefs(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(seen, acc);
  } else {
    const a = head(xs);
    if ((stringp(a) && al_truthy(stringEqAt(a, 0n, "rt_")) && ((seen.get(a) ?? null) === null))) {
      return xaObjA64FormRtRefs(tail(xs), mapPut(seen, a, true), cons(a, acc));
    } else {
      return xaObjA64FormRtRefs(tail(xs), seen, acc);
    }
  }
}

/** Scan one AArch64 IR list for `rt_*` symbol references, skipping `(lbl ...)` definitions. */
// local
function xaObjA64IrRtRefs(forms: unknown, seen: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return cons(seen, acc);
  } else {
    const f = head(forms);
    if ((pairp(f) && (!(al_eq(head(f), sym("lbl")))))) {
      const r = xaObjA64FormRtRefs(tail(f), seen, acc);
      return xaObjA64IrRtRefs(tail(forms), head(r), tail(r));
    } else {
      return xaObjA64IrRtRefs(tail(forms), seen, acc);
    }
  }
}

/** Collect distinct `rt_*` symbol references across a list of AArch64 IR lists. */
// local
function xaObjA64IrsRtRefs(irs: unknown, seen: unknown, acc: unknown): unknown {
  if ((irs === null)) {
    return acc;
  } else {
    const r = xaObjA64IrRtRefs(head(irs), seen, acc);
    return xaObjA64IrsRtRefs(tail(irs), head(r), tail(r));
  }
}

/** Collect external runtime references from user and runtime modules for conditional x86-64 leaf emission. */
// local
function xaObjX64RtRefs(lmod: unknown, rtMod: unknown): unknown {
  return xaAirRtShakeScanModFns(xaAirModFuncs(rtMod), xaAirRtShakeScanModFns(xaAirModFuncs(lmod), null));
}

/** Accumulate `(all-val-p . ffi-flt-p)` flags from one FFI type descriptor `ty`. */
// local
function xaObjFfiTyStep(ty: unknown, st: unknown): unknown {
  const s = (stringp(ty) ? ty : al_str(ty));
  if ((al_equal(s, "val") || al_equal(s, "any"))) {
    return cons(true, true);
  } else if ((al_equal(s, "f64") || al_equal(s, "f32"))) {
    return cons(head(st), true);
  } else {
    return st;
  }
}

/** Scan an FFI param list `((name . ty) ...)` or `((name ty) ...)` for raw `val` or float types. */
// local
function xaObjFfiParamsFlags(ps: unknown, st: unknown): unknown {
  if ((ps === null)) {
    return st;
  } else {
    const p = head(ps);
    const ty = ((!pairp(p)) ? p : ((pairp(tail(p)) && (tail(tail(p)) === null)) ? head(tail(p)) : tail(p)));
    return xaObjFfiParamsFlags(tail(ps), xaObjFfiTyStep(ty, st));
  }
}

/** Scan `export-c`, `extern-c`, and `ffi-callback` boundaries for raw `val` or float inputs entering Alien code. */
// local
function xaObjFfiExpsFlags(exps: unknown, st: unknown): unknown {
  if ((exps === null)) {
    return st;
  } else {
    return xaObjFfiExpsFlags(tail(exps), xaObjFfiParamsFlags(xaFfiExpParams(head(exps)), st));
  }
}

/** Scan `extern-c` return types for raw `val` or float values produced by foreign C functions. */
// local
function xaObjFfiExtsFlags(exts: unknown, st: unknown): unknown {
  if ((exts === null)) {
    return st;
  } else {
    return xaObjFfiExtsFlags(tail(exts), xaObjFfiTyStep(xaFfiExtRet(head(exts)), st));
  }
}

/** Scan `ffi-callback` parameter lists for raw `val` or float values passed in by foreign C callers. */
// local
function xaObjFfiCbsFlags(cbs: unknown, st: unknown): unknown {
  if ((cbs === null)) {
    return st;
  } else {
    return xaObjFfiCbsFlags(tail(cbs), xaObjFfiParamsFlags(nth(2n, head(cbs)), st));
  }
}

/** Return `(all-val-p . ffi-flt-p)` across all FFI entry boundaries (`exps`, `exts`, `cbs`). */
// local
function xaObjFfiTyFlags(exps: unknown, exts: unknown, cbs: unknown): unknown {
  return xaObjFfiCbsFlags(cbs, xaObjFfiExtsFlags(exts, xaObjFfiExpsFlags(exps, cons(null, null))));
}

/** Insert every string operand of list `xs` into reference map `m`. */
// local
function xaObjAddStrOps(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const a = head(xs);
    return xaObjAddStrOps(tail(xs), (stringp(a) ? xaSbPut(a, true, m) : m));
  }
}

/** Collect all string label references from normalized x86-64 IR `insts` (skipping label definitions and raw byte/data payloads). */
// local
function xaObjX64CollectRefLbls(insts: unknown, m: unknown): unknown {
  if ((insts === null)) {
    return m;
  } else {
    const ins = head(insts);
    const op = (pairp(ins) ? head(ins) : -1n);
    if ((al_eq(op, 0n) ||
      al_eq(op, sym("label")) ||
      al_eq(op, 46n) ||
      al_eq(op, 48n) ||
      al_eq(op, 49n) ||
      al_eq(op, 50n) ||
      al_eq(op, 51n))) {
      return xaObjX64CollectRefLbls(tail(insts), m);
    } else if (pairp(ins)) {
      return xaObjX64CollectRefLbls(tail(insts), xaObjAddStrOps(tail(ins), m));
    } else {
      return xaObjX64CollectRefLbls(tail(insts), m);
    }
  }
}

/** Collect all string label references across a list of x86-64 IR lists. */
// local
function xaObjX64IrsCollectRefLbls(irs: unknown, m: unknown): unknown {
  if ((irs === null)) {
    return m;
  } else {
    return xaObjX64IrsCollectRefLbls(tail(irs), xaObjX64CollectRefLbls(head(irs), m));
  }
}

/** Collect all string label references from AArch64 IR or data forms (skipping `lbl`/`bytes`/`u64`/`zeros`/`align*`). */
// local
function xaObjA64CollectRefLbls(forms: unknown, m: unknown): unknown {
  if ((forms === null)) {
    return m;
  } else {
    const f = head(forms);
    const op = (pairp(f) ? head(f) : null);
    if ((al_eq(op, sym("lbl")) ||
      al_eq(op, sym("bytes")) ||
      al_eq(op, sym("u64")) ||
      al_eq(op, sym("zeros")) ||
      al_eq(op, sym("align8")) ||
      al_eq(op, sym("align16")))) {
      return xaObjA64CollectRefLbls(tail(forms), m);
    } else if (pairp(f)) {
      return xaObjA64CollectRefLbls(tail(forms), xaObjAddStrOps(tail(f), m));
    } else {
      return xaObjA64CollectRefLbls(tail(forms), m);
    }
  }
}

/** Collect all string label references across a list of AArch64 IR lists. */
// local
function xaObjA64IrsCollectRefLbls(irs: unknown, m: unknown): unknown {
  if ((irs === null)) {
    return m;
  } else {
    return xaObjA64IrsCollectRefLbls(tail(irs), xaObjA64CollectRefLbls(head(irs), m));
  }
}

/** Shake normalized x86-64 PAL `.data` directives down to blocks whose label is referenced in `live-lbls`. */
// local
function xaObjX64ShakePalData(xs: unknown, liveLbls: unknown, keep: unknown, pendAlign: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const it = head(xs);
    const op = (pairp(it) ? head(it) : -1n);
    if ((al_eq(op, 50n) || al_eq(op, 51n))) {
      return xaObjX64ShakePalData(tail(xs), liveLbls, keep, it, acc);
    } else if ((al_eq(op, 0n) || al_eq(op, sym("label")))) {
      if (al_truthy(xaSbHasP(nth(1n, it), liveLbls))) {
        const a1 = ((pendAlign === null) ? acc : cons(pendAlign, acc));
        return xaObjX64ShakePalData(tail(xs), liveLbls, true, null, cons(it, a1));
      } else {
        return xaObjX64ShakePalData(tail(xs), liveLbls, null, null, acc);
      }
    } else if (al_truthy(keep)) {
      return xaObjX64ShakePalData(tail(xs), liveLbls, true, pendAlign, cons(it, acc));
    } else {
      return xaObjX64ShakePalData(tail(xs), liveLbls, null, pendAlign, acc);
    }
  }
}

/** True when an AArch64 runtime `.data` label is pinned or referenced in `live-lbls`. */
// local
function xaObjA64RtDataKeepP(nm: unknown, liveLbls: unknown): unknown {
  return al_or(
    xaSbHasP(nm, liveLbls),
    () => al_or(
      stringEqAt(nm, 0n, "rt_clo_"),
      () => al_or(
        stringEqAt(nm, 0n, "rt_jsym_"),
        () => (al_equal(nm, "rt_jit_symtab") || al_equal(nm, "rt_jit_symtab_end"))
      )
    )
  );
}

/** Shake AArch64 runtime `.data` + PAL `.data` forms by `live-lbls`, preserving GC root and core scalar spans. */
// local
function xaObjA64ShakeRtDataLoop(xs: unknown, liveLbls: unknown, pin: unknown, keep: unknown, pendAlign: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const it = head(xs);
    const op = (pairp(it) ? head(it) : null);
    if ((al_eq(op, sym("align8")) || al_eq(op, sym("align16")))) {
      return xaObjA64ShakeRtDataLoop(tail(xs), liveLbls, pin, keep, it, acc);
    } else if (al_eq(op, sym("lbl"))) {
      const nm = nth(1n, it);
      const accA = ((pendAlign === null) ? acc : cons(pendAlign, acc));
      if (al_eq(pin, sym("roots"))) {
        if (al_equal(nm, "rt_static_roots_end")) {
          return xaObjA64ShakeRtDataLoop(tail(xs), liveLbls, null, true, null, cons(it, accA));
        } else {
          return xaObjA64ShakeRtDataLoop(tail(xs), liveLbls, sym("roots"), true, null, cons(it, accA));
        }
      } else if (al_eq(pin, sym("semi"))) {
        if (al_equal(nm, "rt_semi_size")) {
          return xaObjA64ShakeRtDataLoop(tail(xs), liveLbls, null, true, null, cons(it, accA));
        } else {
          return xaObjA64ShakeRtDataLoop(tail(xs), liveLbls, sym("semi"), true, null, cons(it, accA));
        }
      } else if ((al_equal(nm, "a64_static_roots_start") || al_equal(nm, "rt_static_roots_start"))) {
        return xaObjA64ShakeRtDataLoop(tail(xs), liveLbls, sym("roots"), true, null, cons(it, accA));
      } else if (al_equal(nm, "rt_cli_argc")) {
        return xaObjA64ShakeRtDataLoop(tail(xs), liveLbls, sym("semi"), true, null, cons(it, accA));
      } else if (al_truthy(xaObjA64RtDataKeepP(nm, liveLbls))) {
        return xaObjA64ShakeRtDataLoop(tail(xs), liveLbls, null, true, null, cons(it, accA));
      } else {
        return xaObjA64ShakeRtDataLoop(tail(xs), liveLbls, null, null, null, acc);
      }
    } else if (al_truthy(keep)) {
      return xaObjA64ShakeRtDataLoop(tail(xs), liveLbls, pin, true, pendAlign, cons(it, acc));
    } else {
      return xaObjA64ShakeRtDataLoop(tail(xs), liveLbls, pin, null, pendAlign, acc);
    }
  }
}

/** Emit 1-instruction x86-64 jump stubs only for referenced, deduplicated compact alternatives present in `rt-fns`. */
// local
function xaObjX64CompactStubsLive(alts: unknown, rtFns: unknown, refM: unknown, seen: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return reverse(acc);
  } else {
    const edge = head(alts);
    const orig = head(edge);
    const alt = tail(edge);
    const emitP = (
      (!(al_truthy(xaSbHasP(orig, seen))))
        ? (
          al_truthy(xaSbHasP(orig, refM))
            ? (
              al_truthy(xaObjA64HasFnP(rtFns, alt))
                ? al_bool((!(al_truthy(xaObjA64HasFnP(rtFns, orig)))))
                : null
            )
            : null
        )
        : null
    );
    const next = (al_truthy(emitP) ? xaAsm(acc, label(orig), jmp(alt)) : acc);
    const seen1 = (al_truthy(emitP) ? xaSbPut(orig, true, seen) : seen);
    return xaObjX64CompactStubsLive(tail(alts), rtFns, refM, seen1, next);
  }
}

/** Emit 1-instruction AArch64 branch stubs only for referenced, deduplicated compact alternatives present in `rt-fns`. */
// local
function xaObjA64CompactStubsLive(alts: unknown, rtFns: unknown, refM: unknown, seen: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return acc;
  } else {
    const edge = head(alts);
    const orig = head(edge);
    const alt = tail(edge);
    const emitP = (
      (!(al_truthy(xaSbHasP(orig, seen))))
        ? (
          al_truthy(xaSbHasP(orig, refM))
            ? (
              al_truthy(xaObjA64HasFnP(rtFns, alt))
                ? al_bool((!(al_truthy(xaObjA64HasFnP(rtFns, orig)))))
                : null
            )
            : null
        )
        : null
    );
    const next = (al_truthy(emitP) ? cons([sym("lbl"), orig], cons([sym("b"), alt], acc)) : acc);
    const seen1 = (al_truthy(emitP) ? xaSbPut(orig, true, seen) : seen);
    return xaObjA64CompactStubsLive(tail(alts), rtFns, refM, seen1, next);
  }
}

/** True when any `(impl ...)` arm in `arms` names `"static"` (differs between static ELF and Linux .o). */
// local
function xaObjX64ImplStaticArmP(arms: unknown): unknown {
  if ((arms === null)) {
    return null;
  } else if ((pairp(head(arms)) &&
    symbolp(head(head(arms))) &&
    al_equal(stringDowncase(al_str(head(head(arms)))), "static"))) {
    return true;
  } else {
    return xaObjX64ImplStaticArmP(tail(arms));
  }
}

/** True when raw routine S-expression stack `stk` contains any `(impl ... (static ...))` arm. */
// local
function xaObjX64HasStaticImplP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((!pairp(x))) {
      return xaObjX64HasStaticImplP(rem);
    } else if ((symbolp(head(x)) &&
      al_equal(stringDowncase(al_str(head(x))), "impl") &&
      al_truthy(xaObjX64ImplStaticArmP(tail(x))))) {
      return true;
    } else {
      return xaObjX64HasStaticImplP(cons(head(x), cons(tail(x), rem)));
    }
  }
}

/** Partition shaken raw routines into template-linkable start offsets (no `(static ...)` impl arm) and live forms. */
// local
function xaObjX64SplitTmplRforms(rforms: unknown, tmpl: unknown, cmod: unknown, keptM: unknown, tmplRev: unknown, liveRev: unknown): unknown {
  if ((rforms === null)) {
    return [keptM, reverse(tmplRev), reverse(liveRev)];
  } else {
    const f = head(rforms);
    const nm = xaAirRtRoutineName(f);
    const km1 = xaSbPut(nm, true, keptM);
    const st = (al_truthy(xaObjX64HasStaticImplP([f])) ? null : xaAirM4bTmplFind(tmpl, nm, cmod));
    if ((!(st === null))) {
      return xaObjX64SplitTmplRforms(tail(rforms), tmpl, cmod, km1, cons(st, tmplRev), liveRev);
    } else {
      return xaObjX64SplitTmplRforms(tail(rforms), tmpl, cmod, km1, tmplRev, cons(f, liveRev));
    }
  }
}

/** Collect all label strings referenced by deferred rel32 entries in a template code accumulator `cacc`. */
// local
function xaObjX64CaccRefLbls(cacc: unknown, m: unknown): unknown {
  if ((cacc === null)) {
    return m;
  } else {
    const el = head(cacc);
    return xaObjX64CaccRefLbls(tail(cacc), (pairp(el) ? mapPut(m, head(el), true) : m));
  }
}

/** Scan forward template code accumulator `cacc` for undefined external symbol references not in `def-m`. */
// local
function xaObjX64CaccCollectExts(cacc: unknown, defM: unknown, seen: unknown, acc: unknown): unknown {
  if ((cacc === null)) {
    return reverse(acc);
  } else {
    const el = head(cacc);
    if ((pairp(el) &&
      stringp(head(el)) &&
      ((defM.get(head(el)) ?? null) === null) &&
      ((seen.get(head(el)) ?? null) === null))) {
      return xaObjX64CaccCollectExts(tail(cacc), defM, mapPut(seen, head(el), true), cons(head(el), acc));
    } else {
      return xaObjX64CaccCollectExts(tail(cacc), defM, seen, acc);
    }
  }
}

/** Check template-defined labels `sdefs` (`(lbl . off)`) against exported symbol watch set `watch`. */
// local
function xaObjX64SdefsCheckDup(sdefs: unknown, watch: unknown, seen: unknown): unknown {
  if ((sdefs === null)) {
    return seen;
  } else {
    const lbl = head(head(sdefs));
    if (watch.has(lbl)) {
      if (seen.has(lbl)) {
        throw new Error(("FFI error: exported symbol " + (al_str(lbl) + " collides with an internal symbol")));
      } else {
        return xaObjX64SdefsCheckDup(tail(sdefs), watch, mapPut(seen, lbl, true));
      }
    } else {
      return xaObjX64SdefsCheckDup(tail(sdefs), watch, seen);
    }
  }
}

/** Insert all labels defined in template `sdefs` (`(lbl . off)`) into defined-label map `m`. */
// local
function xaObjX64SdefsAddDefs(sdefs: unknown, m: unknown): unknown {
  if ((sdefs === null)) {
    return m;
  } else {
    return xaObjX64SdefsAddDefs(tail(sdefs), mapPut(m, head(head(sdefs)), true));
  }
}

/** Emit compact forwarding stubs using O(1) kept-name membership map `kept-m`. */
// local
function xaObjX64CompactStubsLiveM(alts: unknown, keptM: unknown, refM: unknown, seen: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return reverse(acc);
  } else {
    const edge = head(alts);
    const orig = head(edge);
    const alt = tail(edge);
    const emitP = (
      (!(al_truthy(xaSbHasP(orig, seen))))
        ? (
          al_truthy(xaSbHasP(orig, refM))
            ? (al_truthy(xaSbHasP(alt, keptM)) ? al_bool((!(al_truthy(xaSbHasP(orig, keptM))))) : null)
            : null
        )
        : null
    );
    const next = (al_truthy(emitP) ? cons([7n, alt], cons([0n, orig], acc)) : acc);
    const seen1 = (al_truthy(emitP) ? xaSbPut(orig, true, seen) : seen);
    return xaObjX64CompactStubsLiveM(tail(alts), keptM, refM, seen1, next);
  }
}

/** Shift forward-ordered template definitions `sdefs` by `base`, checking duplicates in `text-m`. */
// local
function xaObjX64ShiftSdefs(sdefs: unknown, base: unknown, textM: unknown, ordRev: unknown): unknown {
  if ((sdefs === null)) {
    return cons(textM, reverse(ordRev));
  } else {
    const p = head(sdefs);
    const lbl = head(p);
    const off = al_wrap((base + tail(p)));
    if (textM.has(lbl)) {
      throw new Error(("xa-emit-x64-obj-bundle: duplicate label definition: " + al_str(lbl)));
    } else {
      return xaObjX64ShiftSdefs(tail(sdefs), base, mapPut(textM, lbl, off), cons(cons(lbl, off), ordRev));
    }
  }
}

/** Append forward-ordered template chunks `cacc` at `base`, patching intra-.text rel32s and recording cross-section relocs. */
// local
function xaObjX64EmitTmplCacc(cacc: unknown, base: unknown, textM: unknown, dataM: unknown, bssM: unknown, extM: unknown, bytesAcc: unknown, relsRev: unknown): unknown {
  if ((cacc === null)) {
    return cons(bytesAcc, reverse(relsRev));
  } else {
    const el = head(cacc);
    if (pairp(el)) {
      const lbl = head(el);
      const absNext = al_wrap((base + tail(el)));
      const patchOff = al_wrap((absNext - 4n));
      if (textM.has(lbl)) {
        return xaObjX64EmitTmplCacc(tail(cacc), base, textM, dataM, bssM, extM, cons(xaPkU32(al_wrap(((textM.get(lbl) ?? null) - absNext))), bytesAcc), relsRev);
      } else {
        const skind = xaObjX64ClassifyLbl(lbl, textM, dataM, bssM, extM);
        const rk = (al_eq(skind, sym("ext")) ? sym("x64-plt32") : sym("x64-pc32"));
        return xaObjX64EmitTmplCacc(tail(cacc), base, textM, dataM, bssM, extM, cons(xaPkU32(0n), bytesAcc), cons([patchOff, rk, skind, lbl, 0n, absNext], relsRev));
      }
    } else {
      return xaObjX64EmitTmplCacc(tail(cacc), base, textM, dataM, bssM, extM, cons(el, bytesAcc), relsRev);
    }
  }
}

/** Assemble a Linux x86-64 ELF64 ObjBundle splicing preassembled runtime template chunks at the end of `.text`. */
// local
function xaObjX64EmitBundleWithTmpl(codeInsts: unknown, dataInsts: unknown, bssSize: unknown, globalDefs: unknown, extSyms: unknown, opts: unknown, rtPos: unknown, rtSdefs: unknown, rtCacc: unknown): unknown {
  const ncode = nth(2n, xaRelaxCodeChunk(xaNormInsts(codeInsts), 0n, 0n, null));
  const ndata = xaNormInsts(dataInsts);
  const cp1 = xaObjX64Pass1(ncode, 0n, new Map(), null);
  const textSz0 = nth(0n, cp1);
  const rtPad = xaAlign32Pad(textSz0);
  const rtBase = al_wrap((textSz0 + rtPad));
  const textSz = al_wrap((rtBase + rtPos));
  const shifted = xaObjX64ShiftSdefs(reverse(rtSdefs), rtBase, nth(1n, cp1), null);
  const textM = head(shifted);
  const textOrd = xaAppendFast(nth(2n, cp1), tail(shifted));
  const dp1 = xaObjX64Pass1(ndata, 0n, new Map(), null);
  const dataSz = nth(0n, dp1);
  const dataM = nth(1n, dp1);
  const dataOrd = nth(2n, dp1);
  const bssPairs0 = xaObjX64OptGet(opts, sym("bss-labels"), null);
  const bssPairs = (
    (assoc("xa_bss_base", bssPairs0) === null)
      ? cons(cons("xa_bss_base", 0n), bssPairs0)
      : bssPairs0
  );
  const bssR = xaObjX64IndexBss(bssPairs, new Map(), null);
  const rtBssLabels = xaObjX64OptGet(opts, sym("rt-bss-labels"), null);
  const bssM = xaRtBssBindLabels(rtBssLabels, 0n, head(bssR));
  const bssSyms = xaAppendFast(tail(bssR), xaObjX64MkSecSyms(rtBssLabels, sym("bss"), bssSize, sym("obj"), null));
  const extM = xaObjX64StrSet(extSyms, new Map());
  const textSyms = xaObjX64MkSecSyms(textOrd, sym("text"), textSz, sym("func"), null);
  const dataSyms = xaObjX64MkSecSyms(dataOrd, sym("data"), dataSz, sym("obj"), null);
  const localDefs = append(textSyms, append(dataSyms, bssSyms));
  const symM = xaObjX64SymMap(localDefs, new Map());
  const gdefsResolved = xaObjX64ResolveGlobals(globalDefs, symM, null);
  const cp2 = xaObjX64Pass2Code(ncode, 0n, textM, dataM, bssM, extM, null, null);
  const tp2 = xaObjX64EmitTmplCacc(reverse(rtCacc), rtBase, textM, dataM, bssM, extM, xaPushNops(rtPad, head(cp2)), null);
  const textBytes = xaObjChunksStr(head(tp2));
  const _tchk = (
    (al_len(textBytes) === textSz)
      ? true
      : (() => { throw new Error(("xa-obj-x64-emit-bundle-with-tmpl: text size mismatch: " + (al_str(al_len(textBytes)) + (" vs " + al_str(textSz))))); })()
  );
  const dp2 = xaObjX64Pass2Data(ndata, 0n, textM, dataM, bssM, extM, null, null);
  const dataBytes = xaObjChunksStr(head(dp2));
  const _dchk = (
    (al_len(dataBytes) === dataSz)
      ? true
      : (() => { throw new Error(("xa-obj-x64-emit-bundle-with-tmpl: data size mismatch: " + (al_str(al_len(dataBytes)) + (" vs " + al_str(dataSz))))); })()
  );
  const tmap = xaObjMapNumTrelocs(xaAppendFast(tail(cp2), tail(tp2)), textM, dataM, new Map(), null, null);
  const dmap = xaObjMapNumDrelocs(tail(dp2), textM, dataM, nth(2n, tmap), nth(1n, tmap), null);
  const localDefsAll = xaAppendFast(localDefs, reverse(nth(1n, dmap)));
  const libP = xaObjX64OptGet(opts, sym("lib-p"), null);
  const libPfx = xaObjX64OptGet(opts, sym("lib-pfx"), "");
  return [
    "x86-64",
    "linux",
    "elf64",
    libP,
    libPfx,
    0n,
    0n,
    textBytes,
    dataBytes,
    bssSize,
    nth(0n, tmap),
    nth(0n, dmap),
    localDefsAll,
    gdefsResolved,
    extSyms
  ];
}

/**
 * Hybrid template + live runtime compiler for Linux x86-64 `.o` builds: links all non-`(static ...)` routines
 * directly from preassembled templates and lowers/compiles only the few target-divergent routines live.
 */
// local
function xaObjX64CompileRtHybrid(tgtDesc: unknown, uRefs0: unknown, extraRoots: unknown, linkMode: unknown, bcloRefs0: unknown, bcloTbl: unknown, cmod0: unknown, cmod2: unknown, raTgt: unknown): unknown {
  const raw = xaAirRtShakenRawFromRefsOpts(tgtDesc, uRefs0, extraRoots, linkMode, null);
  const rtModData = nth(0n, raw);
  const keptRforms = nth(1n, raw);
  const sigs = nth(2n, raw);
  const rtLblMap = nth(3n, raw);
  const tmpl = xaCompTmplIndex(xaAirM4bTmplTexts());
  const sp = xaObjX64SplitTmplRforms(keptRforms, tmpl, cmod2, new Map(), null, null);
  const keptM = nth(0n, sp);
  const tmplStarts = nth(1n, sp);
  const liveRforms = nth(2n, sp);
  const tres = xaCompRtTmplChunkLoop(tmplStarts, xaCmodXcmid(cmod2), cmod2, 0n, null, null, true, null, tmpl);
  const cmod2b = nth(0n, tres);
  const tsst = nth(1n, tres);
  const rtPos = nth(0n, tsst);
  const rtCacc = nth(2n, tsst);
  const rtSdefs = nth(2n, tres);
  const rtBcloLists = nth(3n, tres);
  const liveFns = ((liveRforms === null) ? null : xaAirRtLowerRoutines(liveRforms, tgtDesc, sigs));
  const rtDm = ((liveFns === null) ? new Map() : xaAirBuildDataMapLoop(rtModData, new Map()));
  const rr = (
    (liveFns === null)
      ? cons(cmod2b, null)
      : xaObjX64CompileRtTd(liveFns, rtLblMap, rtDm, cmod2b, raTgt, tgtDesc)
  );
  const liveBclos = (
    (liveFns === null)
      ? null
      : xaAirRtCollectBcloRefs(xaAirMkMod("xa_rt_live", null, liveFns, null), null)
  );
  const tmplBclos = xaAirRtBcloRefsFromFnLists(rtBcloLists, rtModData, cmod0, bcloTbl);
  const bcloRefs1 = xaAirM4bMergeBclos(bcloRefs0, xaAirM4bMergeBclos(tmplBclos, liveBclos));
  return [head(rr), tail(rr), bcloRefs1, keptM, rtPos, rtSdefs, rtCacc, liveFns];
}

/** Insert each builtin closure's target function label from `bclo-refs` via `bclo-tbl` into label map `m`. */
// local
function xaObjAddBcloFlbls(bcloRefs: unknown, bcloTbl: unknown, m: unknown): unknown {
  if ((bcloRefs === null)) {
    return m;
  } else {
    const ent = xaSbGetVal(head(bcloRefs), bcloTbl);
    return xaObjAddBcloFlbls(tail(bcloRefs), bcloTbl, (pairp(ent) ? xaSbPut(head(ent), true, m) : m));
  }
}

/** Build shaken x86-64 object trampolines (omitting dead GC, tail-guard, call_clo_vec, try/unwind, clone, sandbox, HW leaves). */
// local
function xaObjX64TrampsShaken(tcR15P: unknown, androidP: unknown, win64P: unknown, ffiP: unknown, usesJitP: unknown, gcRtP: unknown, bmi2P: unknown, refM: unknown, pswapIr: unknown): unknown {
  const gcP = (al_truthy(usesJitP) ? usesJitP : (al_truthy(gcRtP) ? gcRtP : xaSbHasP("rt_gc_entry", refM)));
  const tguardP = (
    al_truthy(usesJitP)
      ? usesJitP
      : al_or(xaSbHasP("rt_tail_guard", refM), () => xaSbHasP("rt_tail_guard_chk", refM))
  );
  const cvecP = (al_truthy(usesJitP) ? usesJitP : xaSbHasP("rt_call_clo_vec", refM));
  const tryP = (
    al_truthy(usesJitP)
      ? usesJitP
      : al_or(xaSbHasP("rt_b_xa_try", refM), () => xaSbHasP("rt_try_catch", refM))
  );
  const catchP = al_or(
    xaSbHasP("rt_catch_barrier", refM),
    () => al_or(xaSbHasP("rt_unwind_return", refM), () => xaSbHasP("rt_bad_ret", refM))
  );
  const cloneP = (al_truthy(usesJitP) ? usesJitP : xaSbHasP("rt_clone_thread", refM));
  const sbljP = (
    al_truthy(usesJitP)
      ? usesJitP
      : (
        al_truthy(tryP)
          ? tryP
          : (
            al_truthy(ffiP)
              ? ffiP
              : al_or(xaSbHasP("rt_sb_longjmp", refM), () => xaSbHasP("rt_jit_invoke_tramp", refM))
          )
      )
  );
  const wrP = (al_truthy(usesJitP) ? usesJitP : xaSbHasP("rt_x64_wr_slow", refM));
  const t0 = xaAirM4bTrampCloIrShaken(null, tcR15P, gcP, tguardP, cvecP, wrP);
  const t1 = (al_truthy(tryP) ? xaAirM4bTrampTryUnwindIrTd(t0, tcR15P, ffiP) : (al_truthy(catchP) ? xaAirM4bTrampCatchOnlyIrTd(t0, tcR15P) : t0));
  const t2 = xaAirM4bTrampParSbIrShaken(t1, tcR15P, androidP, cloneP, sbljP, usesJitP);
  const t2b = ((al_truthy(usesJitP) || al_truthy(xaSbHasP("rt_crc32c_hw", refM))) ? xaRtCrc32cHwOnto(t2) : t2);
  const t2c0 = (
    (al_truthy(usesJitP) ||
      al_truthy(xaSbHasP("rt_x64_detect_avx2_fma", refM)) ||
      al_truthy(xaSbHasP("rt_x64_detect_avx512vl_dq", refM)))
      ? xaRtX64DetectAvx2Onto(t2b)
      : t2b
  );
  const t2c = (
    (al_truthy(usesJitP) ||
      al_truthy(xaSbHasP("rt_x64_detect_sse41", refM)) ||
      al_truthy(xaSbHasP("rt_x64_detect_sha_ni", refM)))
      ? xaRtX64DetectSse41Onto(t2c0)
      : t2c0
  );
  const t3 = (
    (al_truthy(usesJitP) ||
      al_truthy(xaSbHasP("rt_sha256_blocks_shani", refM)) ||
      al_truthy(xaSbHasP("rt_sha1_blocks_shani", refM)))
      ? xaAirM4bTrampShaniOnlyIr(t2c)
      : t2c
  );
  const tb0 = xaAppendFast(reverse(t3), pswapIr);
  const aeadP = (
    (!al_truthy(win64P))
      ? (
        al_truthy(usesJitP)
          ? usesJitP
          : al_or(
            xaSbHasP("rt_aead_hw_probe", refM),
            () => al_or(
              xaSbHasP("rt_sha512_hw_probe", refM),
              () => al_or(
                xaSbHasP("rt_pqc_hw_probe", refM),
                () => al_or(
                  xaSbHasP("rt_aead_aes128_ecb_hw", refM),
                  () => al_or(
                    xaSbHasP("rt_aead_aes_ecb_hw", refM),
                    () => al_or(
                      xaSbHasP("rt_aead_aes128_cbcmac_hw", refM),
                      () => al_or(
                        xaSbHasP("rt_aead_aes128_ctr_hw", refM),
                        () => al_or(
                          xaSbHasP("rt_aead_aes128_gcm_hw", refM),
                          () => al_or(
                            xaSbHasP("rt_aead_aes256_gcm_hw", refM),
                            () => al_or(
                              xaSbHasP("rt_aead_chacha20_avx2", refM),
                              () => al_or(
                                xaSbHasP("rt_aead_aes256_gcm_siv_hw", refM),
                                () => xaSbHasP("rt_argon2_fill_block_avx2", refM)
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
      : null
  );
  const tb1 = (al_truthy(aeadP) ? xaAppendFast(tb0, xaRtAeadX64Ir()) : tb0);
  const tb2 = (
    ((!al_truthy(win64P)) && (al_truthy(usesJitP) || al_truthy(xaSbHasP("rt_ecc_hw_probe", refM))))
      ? xaAppendFast(tb1, xaRtEccX64Ir())
      : tb1
  );
  const tb3 = (
    ((!al_truthy(win64P)) &&
      (al_truthy(usesJitP) || al_truthy(xaSbHasP("rt_modexp_hw_probe", refM))))
      ? xaAppendFast(tb2, xaRtModexpX64Ir())
      : tb2
  );
  if (((!al_truthy(win64P)) && al_truthy(bmi2P))) {
    return xaAppendFast(tb3, xaRtFfiBmi2X64Ir());
  } else {
    return tb3;
  }
}

/**
 * Emit ELF64 object bytes from `bundle`, enriching with DWARF 4 debug info (locals, params, statement lines,
 * inlined subroutines) when `td` carries a `-g` source description in slot 8.
 */
// local
/** @caps (!fs-ro !try) */
function xaObjEmitElfWithDbg(bundle: unknown, cmod: unknown, td: unknown): unknown {
  const dbg = ((pairp(td) && (!al_truthy(xaTgtWasmP(td)))) ? nth(8n, td) : null);
  if ((dbg === null)) {
    return xaObjElfEmit(bundle);
  } else {
    const sp = xaDwoSplitXdbgBundle(bundle);
    const obj = xaObjElfEmit(head(sp));
    const tt = xaCmodTyptbl(cmod);
    const extra = [
      tail(sp),
      xaCmodXcmdbg(cmod),
      xaCmodXcmfuns(cmod),
      (pairp(tt) ? head(tt) : null),
      xaObjBLeafUnw(head(sp))
    ];
    return xaDwarfObjAddExt(obj, dbg, extra);
  }
}

/** True when any runtime symbol name in `refs` belongs to the `ext-bytes` subsystem. */
// local
function xaObjRefsUseEbP(refs: unknown): unknown {
  if ((refs === null)) {
    return null;
  } else {
    const s = head(refs);
    if ((stringp(s) &&
      (((al_len(s) >= 13n) && al_equal(al_sub(s, 0n, 13n), "rt_ext_bytes_")) ||
        ((al_len(s) >= 17n) && al_equal(al_sub(s, 0n, 17n), "rt_ffi_ext_bytes_"))))) {
      return true;
    } else {
      return xaObjRefsUseEbP(tail(refs));
    }
  }
}

/** True when `lmod` was compiled with `-Os` (`"opt-size"` stamped on its functions). */
// local
function xaObjLmodOptSizeP(lmod: unknown): unknown {
  const fns = xaAirModFuncs(lmod);
  return (pairp(fns) ? xaAirVHasAttrP(xaAirFnAttrs(head(fns)), "opt-size") : null);
}

/** Return `--lib` lifecycle export names: all 18 (core + ext-bytes) when `eb-p`, else the 5 core lifecycle names. */
// local
function xaObjLifeNamesOpt(libPfx: unknown, ebP: unknown): unknown {
  if (al_truthy(ebP)) {
    return xaFfiLifecycleNames(libPfx);
  } else {
    return xaFfiLifecycleNamesCore(libPfx);
  }
}

/** Finish a Linux x86-64 ELF64 `.o` using preassembled runtime templates for all non-divergent routines. */
// local
/** @caps (!fs-ro !try) */
function xaObjFinishX64Tmpl(cmod0: unknown, topFn: unknown, libP: unknown, libPfx: unknown, exps: unknown, exts: unknown, tgtDesc: unknown, raTgt: unknown, bcloTbl: unknown, bcloRefs0: unknown, hasFfi: unknown, cmod2: unknown, uIrs: unknown, expIr: unknown, cbIr: unknown, saP: unknown, cbEnterIr: unknown, entryIr: unknown, extraRoots: unknown, uRefs0: unknown, objAlts: unknown, linkMode: unknown, keptFns: unknown, keptFlbls: unknown, ebP: unknown): unknown {
  const _chkChain = (
    al_equal(xaAirRtTargetChain("x86-64"), cons("static", xaAirRtTargetChain("x86-64-linux")))
      ? null
      : (() => { throw new Error("xa-obj-finish-x64-tmpl: x86-64 impl chain diverged"); })()
  );
  const hyb = xaObjX64CompileRtHybrid(tgtDesc, uRefs0, extraRoots, linkMode, bcloRefs0, bcloTbl, cmod0, cmod2, raTgt);
  const cmod3 = nth(0n, hyb);
  const rtIrs = nth(1n, hyb);
  const bcloRefs1 = nth(2n, hyb);
  const keptM = nth(3n, hyb);
  const rtPos = nth(4n, hyb);
  const rtSdefs = nth(5n, hyb);
  const rtCacc = nth(6n, hyb);
  const ipr = xaObjX64InitProgramIrOpts(cmod3, topFn, null);
  const modf = head(ipr);
  const initIr = tail(ipr);
  const bcloRefs = xaAirM4bMergeBclos(bcloRefs1, xaAirRtCollectBcloRefs(null, modf));
  const tmplRefs = xaObjX64CaccRefLbls(rtCacc, new Map());
  const codeRefs = (() => {
    const __th_1 = xaObjX64CollectRefLbls(xaFilterXcmdataLive(xaCmodXcmdata(modf), keptFlbls), tmplRefs);
    const __th_2 = xaObjX64CollectRefLbls(entryIr, __th_1);
    const __th_3 = xaObjX64CollectRefLbls(cbEnterIr, __th_2);
    const __th_4 = xaObjX64CollectRefLbls(expIr, __th_3);
    const __th_5 = xaObjX64CollectRefLbls(cbIr, __th_4);
    const __th_6 = xaObjX64CollectRefLbls(initIr, __th_5);
    const __th_7 = xaObjX64IrsCollectRefLbls(rtIrs, __th_6);
    const __th_8 = xaObjX64IrsCollectRefLbls(uIrs, __th_7);
    return xaObjAddBcloFlbls(bcloRefs, bcloTbl, __th_8);
  })();
  const udata0 = xaBuildUserDataShakenFns(modf, codeRefs, keptFns, keptFlbls);
  const udata = (al_truthy(saP) ? xaAppendFast(udata0, xaObjX64SaAnchorData()) : udata0);
  const preRefs = xaObjX64CollectRefLbls(udata, codeRefs);
  const trampBase = xaObjX64TrampsShaken(null, null, null, (al_truthy(libP) ? libP : hasFfi), null, xaSbHasP("rt_gc_run", keptM), xaRtFfiBmi2NeededP(keptM), preRefs, null);
  const pthrIr = (
    (!(al_truthy(xaSbHasP("rt_thr_pthread_start", preRefs))))
      ? null
      : xaBeX64EmitPthreadStartTramp(saP)
  );
  const stubRefs = xaObjX64CollectRefLbls(pthrIr, xaObjX64CollectRefLbls(trampBase, preRefs));
  const cstubs = xaObjX64CompactStubsLiveM(objAlts, keptM, stubRefs, new Map(), null);
  const codeAll = xaObjFlattenIrsRev([
    entryIr,
    cbEnterIr,
    expIr,
    cbIr,
    xaAppendFast(trampBase, cstubs),
    pthrIr,
    xaObjFlattenIrsRev(rtIrs, null),
    xaObjFlattenIrsRev(uIrs, null),
    initIr
  ], null);
  const ncode = xaNormInsts(codeAll);
  const liveLbls = xaObjX64CollectRefLbls(ncode, xaObjX64CollectRefLbls(udata, tmplRefs));
  const rtBase = xaAirM4bRtDataShaken(bcloRefs, null, liveLbls);
  const rtPal = xaObjX64ShakePalData(xaAirM4bRtDataPalFor(tgtDesc), liveLbls, null, null, null);
  const rtSplit = xaRtBssSplit(xaAppendFast(rtBase, rtPal), 0n, 49n);
  const rtBssLabels = tail(tail(rtSplit));
  const ndata = xaNormInsts(xaAppendFast(head(rtSplit), udata));
  const watch = xaObjStrSetLoop((al_truthy(libP) ? xaObjLifeNamesOpt(libPfx, ebP) : ["main"]), xaObjStrSetLoop(xaObjExportCSyms(exps, null), new Map()));
  const _dup = xaObjX64SdefsCheckDup(rtSdefs, watch, xaObjX64CheckDupLabels(ndata, watch, xaObjX64CheckDupLabels(ncode, watch, new Map())));
  const defM = (() => {
    const __th_1 = mapPut(new Map(), "xa_bss_base", true);
    const __th_2 = xaRtBssBindLabels(rtBssLabels, 0n, __th_1);
    const __th_3 = xaObjX64CollectDefs(ncode, __th_2);
    const __th_4 = xaObjX64CollectDefs(ndata, __th_3);
    return xaObjX64SdefsAddDefs(rtSdefs, __th_4);
  })();
  const _xcol = xaObjCheckExternCollisions(exts, defM);
  const extSyms0 = xaObjX64CollectExts(ncode, defM, new Map(), null);
  const extSyms = xaAppendFast(
    extSyms0,
    xaObjX64CaccCollectExts(reverse(rtCacc), defM, xaObjStrSetLoop(extSyms0, new Map()), null)
  );
  const _xchk = xaObjCheckExts(extSyms, xaObjAllowedExtsTd(exts, tgtDesc));
  const expCsyms = xaObjExportCSyms(exps, null);
  const gdefs = (
    al_truthy(libP)
      ? xaAppendFast(xaObjLifeNamesOpt(libPfx, ebP), expCsyms)
      : cons("main", expCsyms)
  );
  const bopts = [
    cons(sym("lib-p"), libP),
    cons(sym("lib-pfx"), (stringp(libPfx) ? libPfx : "")),
    cons(sym("rt-bss-labels"), rtBssLabels),
    cons(sym("target"), tgtDesc)
  ];
  const bundle = xaObjLeafAttach(
    xaObjX64EmitBundleWithTmpl(ncode, ndata, head(tail(rtSplit)), gdefs, extSyms, bopts, rtPos, rtSdefs, rtCacc),
    ncode,
    "x86-64",
    (al_truthy(libP) ? expCsyms : null)
  );
  return xaObjEmitElfWithDbg(bundle, modf, tgtDesc);
}

/** Emit x86-64 `rt_thr_pthread_start` trampoline when needed (tc-r15 clean on Linux `--lib-tc=r15`, else gs:). */
// local
function xaObjX64PthrIr(win64P: unknown, tcR15P: unknown, usesJitP: unknown, preRefs: unknown, saP: unknown): unknown {
  if ((al_truthy(win64P) ||
    ((!al_truthy(usesJitP)) && (!(al_truthy(xaSbHasP("rt_thr_pthread_start", preRefs))))))) {
    return null;
  } else if (al_truthy(tcR15P)) {
    return xaBeX64EmitPthreadStartTrampR15(saP);
  } else {
    return xaBeX64EmitPthreadStartTramp(saP);
  }
}

/** Emit x86-64 relocatable ELF64 or PE/COFF .obj bytes from prepared cmod, user lmod, and target options. */
/** @caps (!fs-ro !try) */
export function xaObjFinishX64(cmod0: unknown, lmod: unknown, topFn: unknown, fnLblMap: unknown, dataMap: unknown, libP: unknown, libPfx: unknown, exps: unknown, exts: unknown, tgtDesc: unknown, nurseryBytes: unknown, checkP: unknown): unknown {
  const tcR15P = ((!(tgtDesc === null)) ? xaTgtTcR15P(tgtDesc) : null);
  const win64P = ((!(tgtDesc === null)) ? xaTgtWin64AbiP(tgtDesc) : null);
  const androidP = ((!(tgtDesc === null)) ? xaTgtAndroidP(tgtDesc) : null);
  const raTgt = xaAirRaTargetForX64Td(tgtDesc);
  const bcloTbl = xaAirRtBcloTable();
  const bcloPre = xaAirRtCollectBcloRefs(lmod, cmod0);
  const cbs = xaFfiCollectCallbacks(cmod0);
  const hasFfi = (al_bool((!(exps === null))) || (al_bool((!(exts === null))) || al_bool((!(cbs === null)))));
  const usesJitP = xaAirM4bModUsesJitP(lmod, bcloPre);
  const _jchk = (
    (al_truthy(tcR15P) && (!al_truthy(win64P)) && (!al_truthy(androidP)) && al_truthy(usesJitP))
      ? (() => { throw new Error("Target error: --lib-tc=r15 cannot be combined with !jit"); })()
      : true
  );
  const coffP = ((!(tgtDesc === null)) ? xaTgtCoffP(tgtDesc) : null);
  const shakeP = (
    al_truthy(libP)
      ? (
        (pairp(exps) || pairp(cbs)) &&
        (
          al_bool((!al_truthy(usesJitP))) &&
          (
            al_bool((!al_truthy(coffP))) &&
            (al_bool((!al_truthy(xaCmodSandboxP(cmod0)))) && al_bool((xaCmodXcmprof(cmod0) === null)))
          )
        )
      )
      : null
  );
  const shkPr = (
    al_truthy(shakeP)
      ? xaObjShakeUserLmodPair(lmod, cmod0, topFn, fnLblMap, libP, exps, cbs)
      : [lmod, null, null]
  );
  const lmod1 = nth(0n, shkPr);
  const keptFns = nth(1n, shkPr);
  const keptFlbls = nth(2n, shkPr);
  const bcloRefs0 = (al_truthy(shakeP) ? xaAirRtCollectBcloRefs(lmod1, cmod0) : bcloPre);
  const bcloFlbls = xaBeA64CollectBcloFlbls(bcloRefs0, bcloTbl, null);
  const ur = xaObjX64CompileFnsTdIr(xaAirModFuncs(lmod1), fnLblMap, dataMap, cmod0, raTgt, tgtDesc, checkP, null);
  const cmod2 = head(ur);
  const uIrs = tail(ur);
  if ((al_truthy(libP) && al_truthy(xaAirVHasAttrP(xaAirModAttrs(lmod), "freestanding")))) {
    return xaObjEmitX64Freestanding(lmod1, cmod0, topFn, exps, exts, cbs, libPfx, tgtDesc, fnLblMap, uIrs);
  } else {
    const skipLeaf = xaAirVHasAttrP(xaAirModAttrs(lmod), "opt-o0");
    const expIr = xaBeX64EmitExportCTrampsTdData(
      exps,
      libPfx,
      tgtDesc,
      fnLblMap,
      libP,
      (al_truthy(skipLeaf) ? null : xaAirModFuncs(lmod1)),
      (al_truthy(skipLeaf) ? null : uIrs),
      (al_truthy(skipLeaf) ? null : xaAirModData(lmod1))
    );
    const cbIr = xaBeX64EmitCallbackTramps(xaObjNormCbsForX64Loop(cbs, null), tgtDesc, fnLblMap);
    const saP = xaObjSaAnchorP(libP, exps, cbs);
    const cbEnterIr = (al_truthy(saP) ? xaObjX64StandaloneCbEnterIr((al_truthy(tcR15P) ? tcR15P : win64P)) : null);
    const mainIr0 = (
      al_truthy(libP)
        ? null
        : xaBeX64EmitX64CMainTd(xaObjPickEntryLbl(fnLblMap), tgtDesc, nurseryBytes)
    );
    const uRefs0 = (al_truthy(usesJitP) ? null : xaAirRtShakeScanModFns(xaAirModFuncs(lmod1), null));
    const ebP = (
      al_truthy(libP)
        ? (
          al_truthy(xaFfiTgtHasEbHostP(tgtDesc))
            ? ((!al_truthy(xaObjLmodOptSizeP(lmod1))) ? true : xaObjRefsUseEbP(uRefs0))
            : null
        )
        : null
    );
    const entryIr = (al_truthy(libP) ? xaBeX64EmitLibLifecycleWrappersTdOpt(libPfx, tgtDesc, ebP) : (al_truthy(saP) ? xaObjX64SaAnchorMain(mainIr0, (al_truthy(tcR15P) ? tcR15P : win64P)) : mainIr0));
    const exactP = al_bool((!al_truthy(usesJitP)));
    const irRefs = (
      al_truthy(usesJitP)
        ? null
        : xaObjX64IrsRtRefs(cons(entryIr, cons(cbEnterIr, cons(expIr, cons(cbIr, uIrs)))), new Map(), null)
    );
    const ebRoots = (al_truthy(ebP) ? xaFfiEbRtRoots() : null);
    const qsP = (al_truthy(coffP) ? al_bool((!al_truthy(xaCmodSandboxP(cmod2)))) : null);
    const extraRoots = xaAppendFast(
      ebRoots,
      xaObjRtRootsForOptsQs(cmod2, libP, hasFfi, exactP, null, qsP, irRefs, bcloFlbls)
    );
    const ffiFl = (al_truthy(usesJitP) ? cons(true, true) : xaObjFfiTyFlags(exps, exts, cbs));
    const objAlts = (
      al_truthy(usesJitP)
        ? null
        : xaAirRtCompactObjAltsExt(uRefs0, extraRoots, libP, hasFfi, head(ffiFl), tail(ffiFl), cmod2)
    );
    const linkMode = (
      al_truthy(usesJitP)
        ? null
        : cons((al_truthy(libP) ? sym("compact-lib") : sym("compact")), objAlts)
    );
    if (((!al_truthy(tcR15P)) &&
      (!al_truthy(win64P)) &&
      (!al_truthy(usesJitP)) &&
      ((tgtDesc === null) || al_equal(xaTgtName(tgtDesc), "x86-64-linux")) &&
      al_truthy(xaAirM4bTmplHaveP()))) {
      return xaObjFinishX64Tmpl(cmod0, topFn, libP, libPfx, exps, exts, tgtDesc, raTgt, bcloTbl, bcloRefs0, hasFfi, cmod2, uIrs, expIr, cbIr, saP, cbEnterIr, entryIr, extraRoots, uRefs0, objAlts, linkMode, keptFns, keptFlbls, ebP);
    } else {
      const rtPr = xaAirRtShakenModAndLblMapMode(tgtDesc, lmod1, extraRoots, null, linkMode);
      const rtMod = head(rtPr);
      const rtLblMap = tail(rtPr);
      const bcloRefs1 = xaAirM4bMergeBclos(bcloRefs0, xaAirRtCollectBcloRefs(rtMod, cmod0));
      const rtModData = xaAirModData(rtMod);
      const rtDm = xaAirBuildDataMapLoop(rtModData, new Map());
      const pswap = xaObjX64AndroidPthreadSwap((al_truthy(tcR15P) ? al_bool((!al_truthy(win64P))) : null), xaAirModFuncs(rtMod));
      const rr = xaObjX64CompileRtTd(head(pswap), rtLblMap, rtDm, cmod2, raTgt, tgtDesc);
      const cmod3 = head(rr);
      const rtIrs = tail(rr);
      const ipr = (
        ((!(tgtDesc === null)) && al_truthy(xaTgtCoffP(tgtDesc)))
          ? xaObjCoffInitProgramIrQs(cmod3, topFn, tcR15P)
          : (() => {
            const p = xaObjX64InitProgramIrOpts(cmod3, topFn, tcR15P);
            return [head(p), tail(p), null];
          })()
      );
      const modf = nth(0n, ipr);
      const initIr = nth(1n, ipr);
      const qsData = nth(2n, ipr);
      const bcloRefs = xaAirM4bMergeBclos(bcloRefs1, xaAirRtCollectBcloRefs(null, modf));
      const codeRefsNt = (
        ((qsData === null) && (!(keptFns === null)))
          ? (() => {
            const __th_1 = xaObjX64CollectRefLbls(xaFilterXcmdataLive(xaCmodXcmdata(modf), keptFlbls), new Map());
            const __th_2 = xaObjX64CollectRefLbls(entryIr, __th_1);
            const __th_3 = xaObjX64CollectRefLbls(cbEnterIr, __th_2);
            const __th_4 = xaObjX64CollectRefLbls(expIr, __th_3);
            const __th_5 = xaObjX64CollectRefLbls(cbIr, __th_4);
            const __th_6 = xaObjX64CollectRefLbls(initIr, __th_5);
            const __th_7 = xaObjX64IrsCollectRefLbls(rtIrs, __th_6);
            const __th_8 = xaObjX64IrsCollectRefLbls(uIrs, __th_7);
            return xaObjAddBcloFlbls(bcloRefs, bcloTbl, __th_8);
          })()
          : null
      );
      const udata0 = (
        (!(codeRefsNt === null))
          ? xaBuildUserDataShakenFns(modf, codeRefsNt, keptFns, keptFlbls)
          : xaAirM4bUserDataQs(modf, qsData)
      );
      const udata = (al_truthy(saP) ? xaAppendFast(udata0, xaObjX64SaAnchorData()) : udata0);
      const preRefs = (() => {
        const __th_1 = xaObjX64CollectRefLbls(udata, new Map());
        const __th_2 = xaObjX64CollectRefLbls(entryIr, __th_1);
        const __th_3 = xaObjX64CollectRefLbls(cbEnterIr, __th_2);
        const __th_4 = xaObjX64CollectRefLbls(expIr, __th_3);
        const __th_5 = xaObjX64CollectRefLbls(cbIr, __th_4);
        const __th_6 = xaObjX64CollectRefLbls(initIr, __th_5);
        const __th_7 = xaObjX64IrsCollectRefLbls(rtIrs, __th_6);
        const __th_8 = xaObjX64IrsCollectRefLbls(uIrs, __th_7);
        return xaObjAddBcloFlbls(bcloRefs, bcloTbl, __th_8);
      })();
      const rtFns = xaAirModFuncs(rtMod);
      const trampBase = xaObjX64TrampsShaken(tcR15P, androidP, win64P, (al_truthy(libP) ? libP : hasFfi), usesJitP, xaObjA64HasFnP(rtFns, "rt_gc_run"), xaRtFfiBmi2NeededPFns(rtFns), preRefs, tail(pswap));
      const pthrIr = xaObjX64PthrIr(win64P, tcR15P, usesJitP, preRefs, saP);
      const stubRefs = (
        al_truthy(usesJitP)
          ? null
          : xaObjX64CollectRefLbls(pthrIr, xaObjX64CollectRefLbls(trampBase, preRefs))
      );
      const cstubs = (
        al_truthy(usesJitP)
          ? null
          : xaObjX64CompactStubsLive(objAlts, rtFns, stubRefs, new Map(), null)
      );
      const codeAll = xaObjFlattenIrsRev([
        entryIr,
        cbEnterIr,
        expIr,
        cbIr,
        xaAppendFast(trampBase, cstubs),
        pthrIr,
        xaObjFlattenIrsRev(rtIrs, null),
        xaObjFlattenIrsRev(uIrs, null),
        initIr
      ], null);
      const ncode = xaNormInsts(codeAll);
      const liveLbls = (
        al_truthy(usesJitP)
          ? null
          : xaObjX64CollectRefLbls(ncode, xaObjX64CollectRefLbls(udata, new Map()))
      );
      const rtBase = (
        al_truthy(usesJitP)
          ? xaAirM4bRtDataOpts(bcloRefs, null)
          : xaAirM4bRtDataShaken(bcloRefs, null, liveLbls)
      );
      const rtPal0 = xaAirM4bRtDataPalFor(tgtDesc);
      const rtPal = (al_truthy(usesJitP) ? rtPal0 : xaObjX64ShakePalData(rtPal0, liveLbls, null, null, null));
      const rtSplit = xaRtBssSplit(xaAppendFast(xaAppendFast(rtBase, rtPal), udata), 0n, 49n);
      const rtBssLabels = tail(tail(rtSplit));
      const ndata = xaNormInsts(head(rtSplit));
      const watch = xaObjStrSetLoop((al_truthy(libP) ? xaObjLifeNamesOpt(libPfx, ebP) : ["main"]), xaObjStrSetLoop(xaObjExportCSyms(exps, null), new Map()));
      const _dup = xaObjX64CheckDupLabels(ndata, watch, xaObjX64CheckDupLabels(ncode, watch, new Map()));
      const defM = (() => {
        const __th_1 = mapPut(new Map(), "xa_bss_base", true);
        const __th_2 = xaRtBssBindLabels(rtBssLabels, 0n, __th_1);
        const __th_3 = xaObjX64CollectDefs(ncode, __th_2);
        return xaObjX64CollectDefs(ndata, __th_3);
      })();
      const _xcol = xaObjCheckExternCollisions(exts, defM);
      const extSyms = xaObjX64CollectExts(ncode, defM, new Map(), null);
      const _xchk = xaObjCheckExts(extSyms, xaObjAllowedExtsTd(exts, tgtDesc));
      const expCsyms = xaObjExportCSyms(exps, null);
      const gdefs = (
        al_truthy(libP)
          ? xaAppendFast(xaObjLifeNamesOpt(libPfx, ebP), expCsyms)
          : cons("main", expCsyms)
      );
      const bopts = [
        cons(sym("lib-p"), libP),
        cons(sym("lib-pfx"), (stringp(libPfx) ? libPfx : "")),
        cons(sym("rt-bss-labels"), rtBssLabels),
        cons(sym("tc-r15"), tcR15P),
        cons(sym("win64"), win64P),
        cons(sym("target"), tgtDesc)
      ];
      const bundle = xaObjLeafAttach(
        xaEmitX64ObjBundleOpts(ncode, ndata, head(tail(rtSplit)), gdefs, extSyms, bopts),
        ncode,
        "x86-64",
        (al_truthy(libP) ? expCsyms : null)
      );
      if (((!(tgtDesc === null)) && al_truthy(xaTgtCoffP(tgtDesc)))) {
        const dbg = ((xaListLen(tgtDesc) > 8n) ? nth(8n, tgtDesc) : null);
        if ((dbg === null)) {
          return xaObjCoffEmit(bundle);
        } else {
          const sp = xaDwoSplitXdbgBundle(bundle);
          const tt = xaCmodTyptbl(modf);
          const extra = [tail(sp), xaCmodXcmdbg(modf), xaCmodXcmfuns(modf), (pairp(tt) ? head(tt) : null)];
          return xaObjCoffEmitDbg(head(sp), dbg, extra);
        }
      } else {
        return xaObjEmitElfWithDbg(bundle, modf, tgtDesc);
      }
    }
  }
}

/**
 * Shaker roots for a JIT host object: the JIT CLI entry points, every `rt_jit_symtab` candidate and the target of
 * every builtin closure (all `rt_clo_*` are emitted), so JIT-compiled units, which link against the host runtime by
 * name, find the full runtime, matching the `--out-elf` JIT build.
 */
export function xaObjA64JitRoots(usesJitP: unknown, roots: unknown): unknown {
  if (al_truthy(usesJitP)) {
    const bcloTbl = xaAirRtBcloTable();
    return cons(
      "rt_sandbox_worker_main",
      cons(
        "rt_w2s_jit_cli_exec",
        cons(
          "rt_w2s_jit_cli_cleanup",
          xaBeA64CollectBcloFlbls(mapKeys(bcloTbl), bcloTbl, xaRevPrepend(xaAirRtJitSyms(), roots))
        )
      )
    );
  } else {
    return roots;
  }
}

/** Add the labels of every IR list in `irs` to a membership map. */
export function xaObjA64IrsLabelSet(irs: unknown, m: unknown): unknown {
  if ((irs === null)) {
    return m;
  } else {
    return xaObjA64IrsLabelSet(tail(irs), xaObjA64LabelSet(head(irs), m));
  }
}

/**
 * `rt_jit_symtab` entries for a JIT host object: every JIT candidate symbol defined by the runtime trampolines, runtime
 * code, runtime data or .bss (the `--out-elf` rule), or nil for non-JIT objects, which keep the empty `(0, 0)` table.
 */
export function xaObjA64JitSyms(usesJitP: unknown, rtLblMap: unknown, trampIr: unknown, rtIrs: unknown, rtData0: unknown): unknown {
  if (al_truthy(usesJitP)) {
    const defLbls = (() => {
      const __th_1 = mapPut(new Map(), "xa_bss_base", true);
      const __th_2 = xaObjA64LabelSet(trampIr, __th_1);
      const __th_3 = xaObjA64IrsLabelSet(rtIrs, __th_2);
      return xaObjA64LabelSet(rtData0, __th_3);
    })();
    return xaAirRtFilterDefinedSyms(xaAirRtJitSymsFrom(rtLblMap), defLbls, null);
  } else {
    return null;
  }
}

/** Drop the fallback `rt_pal_pthread_trampoline` raw routine form when Apple/Android substitutes the machine trampoline. */
// local
function xaObjA64DropRform(rforms: unknown, nm: unknown, acc: unknown): unknown {
  if ((rforms === null)) {
    return reverse(acc);
  } else {
    const f = head(rforms);
    return xaObjA64DropRform(tail(rforms), nm, (al_equal(xaAirRtRoutineName(f), nm) ? acc : cons(f, acc)));
  }
}

/** Raw-form twin of `xa-obj-a64-apple-pthread-swap`, returning `(rforms . extra-tramp-ir)`. */
// local
function xaObjA64ApplePthreadSwapRforms(pthreadP: unknown, rforms: unknown, namesM: unknown): unknown {
  if ((al_truthy(pthreadP) && al_truthy(xaSbHasP("rt_pal_pthread_trampoline", namesM)))) {
    return cons(xaObjA64DropRform(rforms, "rt_pal_pthread_trampoline", null), xaAirRtPalA64PthreadTrampIr());
  } else {
    return cons(rforms, null);
  }
}

/** Fused parallel worker: lower one raw runtime slice for `tgt-desc` and compile it to AArch64 IR lists. */
// local
function xaObjA64ParRtChunk(task: unknown): unknown {
  const baseId = nth(0n, task);
  const rforms = nth(1n, task);
  const tgtDesc = nth(2n, task);
  const sigs = nth(3n, task);
  const rtLblMap = nth(4n, task);
  const rtDm = nth(5n, task);
  const cmodw = xaBeA64CmodChunkInit(nth(6n, task), baseId);
  const fns = xaAirRtLowerRoutines(rforms, tgtDesc, sigs);
  const rr = xaObjA64CompileFns(fns, rtLblMap, rtDm, cmodw, xaAirRaTargetA64(), null);
  return [tail(rr), head(rr)];
}

/** Build vector of fused AArch64 runtime worker tasks from round-robin buckets `bmap`. */
// local
function xaObjA64BuildRtTasks(bmap: unknown, k: unknown, nworkers: unknown, id0: unknown, idStep: unknown, tgtDesc: unknown, sigs: unknown, rtLblMap: unknown, rtDm: unknown, cmodw: unknown, acc: unknown): unknown {
  if ((k >= nworkers)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const task = [(id0 + ((k + 1n) * idStep)), reverse(xaSbGetVal(k, bmap)), tgtDesc, sigs, rtLblMap, rtDm, cmodw];
    return xaObjA64BuildRtTasks(bmap, al_wrap((k + 1n)), nworkers, id0, idStep, tgtDesc, sigs, rtLblMap, rtDm, cmodw, cons(task, acc));
  }
}

/** Merge parallel AArch64 runtime IR chunks and cmod intern pools in deterministic worker order. */
// local
function xaObjA64MergeRtRes(resVec: unknown, idx: unknown, n: unknown, cmod: unknown, newId: unknown, irsAcc: unknown, syms: unknown, symord: unknown, strs: unknown, strord: unknown, bigs: unknown, bigord: unknown, quos: unknown, data: unknown): unknown {
  if ((idx >= n)) {
    return cons(
      xaBeA64CmodMergeFinal(cmod, newId, syms, symord, strs, strord, bigs, bigord, quos, data),
      irsAcc
    );
  } else {
    const pl = al_at(resVec, idx);
    const cm = nth(1n, pl);
    const csymord = xaCmodXcmsymord(cm);
    const cstrord = xaCmodXcmstrord(cm);
    const cbigord = xaCmodXcmbigord(cm);
    return xaObjA64MergeRtRes(resVec, al_wrap((idx + 1n)), n, cmod, newId, xaAppendFast(nth(0n, pl), irsAcc), xaBeA64ParMergeIntern(csymord, syms), xaAppendFast(csymord, symord), xaBeA64ParMergeIntern(cstrord, strs), xaAppendFast(cstrord, strord), xaBeA64ParMergeIntern(cbigord, bigs), xaAppendFast(cbigord, bigord), xaAppendFast(xaCmodXcmquos(cm), quos), xaAppendFast(xaCmodXcmdata(cm), data));
  }
}

/** Lower and compile shaken AArch64 runtime `rforms` in fused parallel waves (4 workers for <120, 8 for >=120). */
// local
function xaObjA64CompileRtRforms(rforms: unknown, tgtDesc: unknown, sigs: unknown, rtLblMap: unknown, rtDm: unknown, cmod: unknown, raTgt: unknown): unknown {
  const n = xaListLen(rforms);
  if (((n >= 48n) && (xaCmodSandboxP(cmod) === null))) {
    const nworkers = ((n >= 120n) ? 8n : 4n);
    const id0 = xaCmodXcmid(cmod);
    const idStep = 10000000n;
    const bmap = xaAirRrDealLoop(rforms, 0n, nworkers, new Map());
    const tasks = xaObjA64BuildRtTasks(bmap, 0n, nworkers, id0, idStep, tgtDesc, sigs, rtLblMap, rtDm, cmod, null);
    const resVec = pmapVec(xaObjA64ParRtChunk, tasks);
    const newId = (id0 + ((nworkers + 1n) * idStep));
    return xaObjA64MergeRtRes(resVec, 0n, nworkers, cmod, newId, null, xaCmodXcmsyms(cmod), xaCmodXcmsymord(cmod), xaCmodXcmstrs(cmod), xaCmodXcmstrord(cmod), xaCmodXcmbigs(cmod), xaCmodXcmbigord(cmod), xaCmodXcmquos(cmod), xaCmodXcmdata(cmod));
  } else {
    return xaObjA64CompileFns(xaAirRtLowerRoutines(rforms, tgtDesc, sigs), rtLblMap, rtDm, cmod, raTgt, null);
  }
}

/** Emit AArch64 compact forwarding stubs using O(1) kept-routine map `names-m`. */
// local
function xaObjA64CompactStubsLiveM(alts: unknown, namesM: unknown, refM: unknown, seen: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return acc;
  } else {
    const edge = head(alts);
    const orig = head(edge);
    const alt = tail(edge);
    const emitP = (
      (!(al_truthy(xaSbHasP(orig, seen))))
        ? (
          al_truthy(xaSbHasP(orig, refM))
            ? (al_truthy(xaSbHasP(alt, namesM)) ? al_bool((!(al_truthy(xaSbHasP(orig, namesM))))) : null)
            : null
        )
        : null
    );
    const next = (al_truthy(emitP) ? cons([sym("lbl"), orig], cons([sym("b"), alt], acc)) : acc);
    const seen1 = (al_truthy(emitP) ? xaSbPut(orig, true, seen) : seen);
    return xaObjA64CompactStubsLiveM(tail(alts), namesM, refM, seen1, next);
  }
}

/** Filter label list `ks` to those registered in `bclo-tbl`. */
// local
function xaObjA64BcloFilter(ks: unknown, bcloTbl: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaObjA64BcloFilter(tail(ks), bcloTbl, (al_truthy(xaSbHasP(head(ks), bcloTbl)) ? cons(head(ks), acc) : acc));
  }
}

/**
 * Compile AArch64 user/runtime IR and validate label/extern invariants, returning (code data bss-sz gdefs bss-lbls)
 * so `lmod`, `cmod`, `u-irs`, and `rt-irs` become unreachable before object assembly and serialization.
 */
export function xaObjA64BuildIr(cmod0: unknown, lmod: unknown, topFn: unknown, fnLblMap: unknown, dataMap: unknown, libP: unknown, libPfx: unknown, minos: unknown, exps: unknown, exts: unknown, tgtDesc: unknown, nurseryBytes: unknown, checkP: unknown): unknown {
  const appleP = xaTgtAppleP(tgtDesc);
  const bcloTbl = xaAirRtBcloTable();
  const bcloPre = xaAirRtCollectBcloRefs(lmod, cmod0);
  const cbs = xaFfiCollectCallbacks(cmod0);
  const hasFfi = (al_bool((!(exps === null))) || (al_bool((!(exts === null))) || al_bool((!(cbs === null)))));
  const usesJitP = xaAirM4bModUsesJitP(lmod, bcloPre);
  const shakeP = (
    al_truthy(libP)
      ? (
        (pairp(exps) || pairp(cbs)) &&
        (
          al_bool((!al_truthy(usesJitP))) &&
          (al_bool((!al_truthy(xaCmodSandboxP(cmod0)))) && al_bool((xaCmodXcmprof(cmod0) === null)))
        )
      )
      : null
  );
  const shkPr = (
    al_truthy(shakeP)
      ? xaObjShakeUserLmodPair(lmod, cmod0, topFn, fnLblMap, libP, exps, cbs)
      : [lmod, null, null]
  );
  const lmod1 = nth(0n, shkPr);
  const keptFns = nth(1n, shkPr);
  const keptFlbls = nth(2n, shkPr);
  const bcloRefs0 = (al_truthy(shakeP) ? xaAirRtCollectBcloRefs(lmod1, cmod0) : bcloPre);
  const bcloFlbls = xaBeA64CollectBcloFlbls(bcloRefs0, bcloTbl, null);
  const raTgt = xaAirRaTargetA64();
  const ur = xaObjA64CompileFnsNhr(xaAirModFuncs(lmod1), fnLblMap, dataMap, cmod0, raTgt, xaBeA64UserNhrFns(xaAirModFuncs(lmod1), cmod0), checkP, null);
  const cmod2 = head(ur);
  const uIrs = tail(ur);
  if ((al_truthy(libP) && al_truthy(xaAirVHasAttrP(xaAirModAttrs(lmod), "freestanding")))) {
    return xaObjBuildA64FreestandingIr(lmod1, cmod0, topFn, exps, exts, cbs, libPfx, fnLblMap, uIrs);
  } else {
    const skipLeaf = xaAirVHasAttrP(xaAirModAttrs(lmod), "opt-o0");
    const expIdx0 = (
      (al_truthy(libP) && pairp(exps) && (!al_truthy(skipLeaf)))
        ? xaBeA64LeafIndex(xaAirModFuncs(lmod1), uIrs, new Map())
        : null
    );
    const expMd = (
      (al_truthy(expIdx0) && pairp(xaAirModData(lmod1)))
        ? xaBeLeafModDataPack(xaAirModData(lmod1))
        : null
    );
    const expIdx = (
      (al_truthy(expIdx0) && al_truthy(expMd))
        ? mapPut(expIdx0, sym("xa-leaf-mod-data"), expMd)
        : expIdx0
    );
    const expIr = xaObjA64EmitTrampsIndexed(exps, libPfx, tgtDesc, fnLblMap, libP, expIdx, xaBeA64UseLseP(cmod0), null);
    const cbIr = xaBeA64EmitCallbackTrampsLse(cbs, libP, tgtDesc, fnLblMap, xaBeA64UseLseP(cmod0));
    const saP = xaObjSaAnchorP(libP, exps, cbs);
    const mainIr0 = (al_truthy(libP) ? null : (al_truthy(appleP) ? xaBeA64EmitDarwinMainSized(xaObjPickEntryLbl(fnLblMap), tgtDesc, nurseryBytes) : xaBeA64EmitLinuxCMain(xaObjPickEntryLbl(fnLblMap), nurseryBytes)));
    const uRefs0 = xaAirRtShakeScanModFns(xaAirModFuncs(lmod1), null);
    const ebP = (
      al_truthy(libP)
        ? (
          al_truthy(xaFfiTgtHasEbHostP(tgtDesc))
            ? ((!al_truthy(xaObjLmodOptSizeP(lmod1))) ? true : xaObjRefsUseEbP(uRefs0))
            : null
        )
        : null
    );
    const entryIr = (al_truthy(libP) ? xaBeA64EmitLibLifecycleWrappersOpt(libPfx, ebP) : (al_truthy(saP) ? xaObjA64SaAnchorMain(mainIr0) : mainIr0));
    const exactP = al_bool((!al_truthy(usesJitP)));
    const irRefs = (
      al_truthy(usesJitP)
        ? null
        : xaObjA64IrsRtRefs(cons(entryIr, cons(expIr, cons(cbIr, uIrs))), new Map(), null)
    );
    const ebRoots = (al_truthy(ebP) ? xaFfiEbRtRoots() : null);
    const extraRoots = xaAppendFast(
      ebRoots,
      xaObjA64JitRoots(usesJitP, xaObjA64DarwinMainRoots(appleP, libP, xaObjRtRootsForOpts(cmod2, libP, hasFfi, exactP, null, irRefs, bcloFlbls)))
    );
    const ffiFl = (al_truthy(usesJitP) ? cons(true, true) : xaObjFfiTyFlags(exps, exts, cbs));
    const objAlts = (
      al_truthy(usesJitP)
        ? null
        : xaAirRtCompactObjAltsExt(uRefs0, extraRoots, libP, hasFfi, head(ffiFl), tail(ffiFl), cmod2)
    );
    const linkMode = (
      al_truthy(usesJitP)
        ? null
        : cons((al_truthy(libP) ? sym("compact-lib") : sym("compact")), objAlts)
    );
    const raw = xaAirRtShakenRawFromRefsOpts(tgtDesc, uRefs0, extraRoots, linkMode, null);
    const rtModData = nth(0n, raw);
    const rtRforms0 = nth(1n, raw);
    const rtSigs = nth(2n, raw);
    const rtLblMap = nth(3n, raw);
    const rtNamesM = xaAirRtRformNamesMap(rtRforms0, new Map());
    const rtDm = xaBeA64BuildDataMapLoop(rtModData, new Map());
    const cmod2p = xaAirPreinternDataLoop(rtModData, cmod2);
    const pswap = xaObjA64ApplePthreadSwapRforms((al_truthy(appleP) ? appleP : xaTgtAndroidP(tgtDesc)), rtRforms0, rtNamesM);
    const rr = xaObjA64CompileRtRforms(head(pswap), tgtDesc, rtSigs, rtLblMap, rtDm, cmod2p, raTgt);
    const cmod3 = head(rr);
    const rtIrs = tail(rr);
    const ipr = xaBeA64InitProgramIr(cmod3, topFn, fnLblMap);
    const modf = head(ipr);
    const initIr = tail(ipr);
    const tRefs = (
      al_truthy(usesJitP)
        ? null
        : xaObjA64IrsCollectRefLbls(rtIrs, xaObjA64IrsCollectRefLbls(uIrs, new Map()))
    );
    const bcloRefs = (
      al_truthy(usesJitP)
        ? mapKeys(bcloTbl)
        : xaBeA64MergeBclos(
          bcloRefs0,
          xaBeA64MergeBclos(
            xaObjA64BcloFilter(mapKeys(tRefs), bcloTbl, null),
            xaAirRtBcloRefsFromFnLists(null, rtModData, modf, bcloTbl)
          )
        )
    );
    const codeRefs = (
      al_truthy(usesJitP)
        ? null
        : (() => {
          const __th_1 = xaObjX64CollectRefLbls(xaFilterXcmdataLive(xaCmodXcmdata(modf), keptFlbls), tRefs);
          const __th_2 = xaObjA64CollectRefLbls(entryIr, __th_1);
          const __th_3 = xaObjA64CollectRefLbls(expIr, __th_2);
          const __th_4 = xaObjA64CollectRefLbls(cbIr, __th_3);
          const __th_5 = xaObjA64CollectRefLbls(initIr, __th_4);
          return xaObjAddBcloFlbls(bcloRefs, bcloTbl, __th_5);
        })()
    );
    const udata0 = xaBeA64X86dataToA64Loop(xaBuildUserDataShakenFns(modf, codeRefs, keptFns, keptFlbls), null);
    const udata = (al_truthy(saP) ? xaAppendFast(udata0, xaObjA64SaAnchorData()) : udata0);
    const preRefs = (al_truthy(usesJitP) ? null : xaObjA64CollectRefLbls(udata, codeRefs));
    const shaniP = (al_truthy(usesJitP) ? usesJitP : xaSbHasP("rt_sha256_blocks_shani", preRefs));
    const crc32cP = (al_truthy(usesJitP) ? usesJitP : xaSbHasP("rt_crc32c_hw", preRefs));
    const cpuDetP = (
      al_truthy(usesJitP)
        ? usesJitP
        : (
          (!al_truthy(appleP))
            ? ((!al_truthy(libP)) ? xaSbHasP("a64_detect_cpu_features", preRefs) : null)
            : null
        )
    );
    const trampBase = xaAppendFast(
      xaObjA64RtTrampsShaken((al_truthy(appleP) ? appleP : xaTgtAndroidP(tgtDesc)), (al_truthy(libP) ? libP : hasFfi), usesJitP, xaSbHasP("rt_gc_run", rtNamesM), preRefs, shaniP, crc32cP, cpuDetP),
      tail(pswap)
    );
    const pthrIr = (
      (al_truthy(appleP) ||
        ((!al_truthy(usesJitP)) && (!(al_truthy(xaSbHasP("rt_thr_pthread_start", preRefs))))))
        ? null
        : xaBeA64EmitPthreadStartTramp()
    );
    const stubRefs = (
      al_truthy(usesJitP)
        ? null
        : xaObjA64CollectRefLbls(pthrIr, xaObjA64CollectRefLbls(trampBase, preRefs))
    );
    const cstubs = (
      al_truthy(usesJitP)
        ? null
        : xaObjA64CompactStubsLiveM(objAlts, rtNamesM, stubRefs, new Map(), null)
    );
    const trampIr = xaAppendFast(trampBase, cstubs);
    const codeAll = xaObjFlattenIrsRev([
      entryIr,
      expIr,
      cbIr,
      trampIr,
      pthrIr,
      xaObjFlattenIrsRev(rtIrs, null),
      xaObjFlattenIrsRev(uIrs, null),
      initIr
    ], null);
    const rtDataPal = xaBeA64RtDataPal(appleP);
    const jitSyms = xaObjA64JitSyms(usesJitP, rtLblMap, trampIr, rtIrs, xaAppendFast(xaBeA64RtDataForOptsTgt(bcloRefs, null, tgtDesc, minos), rtDataPal));
    const rtRaw0 = xaAppendFast(xaBeA64RtDataForOptsTgt(bcloRefs, jitSyms, tgtDesc, minos), rtDataPal);
    const rtRaw = (
      al_truthy(usesJitP)
        ? rtRaw0
        : xaObjA64ShakeRtDataLoop(rtRaw0, stubRefs, null, null, null, null)
    );
    const rtSplit = xaRtBssSplit(rtRaw, sym("lbl"), sym("zeros"));
    const dataAll = xaAppendFast(head(rtSplit), udata);
    const expCsyms = xaObjExportCSyms(exps, null);
    const gdefs = (
      al_truthy(libP)
        ? xaAppendFast(xaObjLifeNamesOpt(libPfx, ebP), expCsyms)
        : cons("main", expCsyms)
    );
    const watch = xaObjStrSetLoop(gdefs, new Map());
    const _dup = xaObjA64CheckDupLabels(dataAll, watch, xaObjA64CheckDupLabels(codeAll, watch, new Map()));
    const _xcol = xaObjCheckExternCollisions(exts, xaObjA64LabelSet(dataAll, xaObjA64LabelSet(codeAll, xaObjPairKeySet(tail(tail(rtSplit)), new Map()))));
    return [codeAll, dataAll, head(tail(rtSplit)), gdefs, tail(tail(rtSplit)), xaCmodXcmdbg(modf)];
  }
}

/** Assemble an AArch64 ObjBundle from lowered IR in its own frame so `code-all`/`data-all` die before serialization. */
export function xaObjA64BuildBundle(ir: unknown, libP: unknown, libPfx: unknown, minos: unknown, sdk: unknown, exts: unknown, tgtDesc: unknown): unknown {
  const opts = [
    cons(sym("lib-p"), libP),
    cons(sym("lib-pfx"), (stringp(libPfx) ? libPfx : "")),
    cons(sym("minos"), xaObjParseVer(minos)),
    cons(sym("sdk"), xaObjParseVer(sdk)),
    cons(sym("bss-lbls"), nth(4n, ir))
  ];
  const bundle = xaObjLeafAttach(
    xaBeA64EmitObjBundle(nth(0n, ir), nth(1n, ir), nth(2n, ir), nth(3n, ir), null, tgtDesc, opts),
    nth(0n, ir),
    "aarch64",
    xaBeLeafGmExports(nth(3n, ir), libP, libPfx)
  );
  const _xchk = xaObjCheckExts(xaObjBExts(bundle), xaObjAllowedExtsTd(exts, tgtDesc));
  return bundle;
}

/** Emit AArch64 relocatable ELF64 or Apple Mach-O .o bytes from prepared cmod, user lmod, and target options. */
/** @caps (!fs-ro !try) */
export function xaObjFinishA64(cmod0: unknown, lmod: unknown, topFn: unknown, fnLblMap: unknown, dataMap: unknown, libP: unknown, libPfx: unknown, minos: unknown, sdk: unknown, exps: unknown, exts: unknown, tgtDesc: unknown, nurseryBytes: unknown, checkP: unknown): unknown {
  const ir = xaObjA64BuildIr(cmod0, lmod, topFn, fnLblMap, dataMap, libP, libPfx, minos, exps, exts, tgtDesc, nurseryBytes, checkP);
  const dctx = nth(5n, ir);
  const bundle = xaObjA64BuildBundle(ir, libP, libPfx, minos, sdk, exts, tgtDesc);
  const dbg = ((pairp(tgtDesc) && (!al_truthy(xaTgtWasmP(tgtDesc)))) ? nth(8n, tgtDesc) : null);
  if (al_truthy(xaTgtAppleP(tgtDesc))) {
    const sp = ((dbg === null) ? cons(bundle, null) : xaDwoSplitXdbgBundle(bundle));
    const pb = xaObjPruneBssBundle(head(sp));
    const obj = xaObjLeafAppleEmit(pb, tgtDesc);
    if ((dbg === null)) {
      return obj;
    } else {
      const tt = xaCmodTyptbl(cmod0);
      const extra = [tail(sp), dctx, xaCmodXcmfuns(cmod0), (pairp(tt) ? head(tt) : null), xaObjBLeafUnw(pb)];
      return xaDwarfObjMachoAddExt(obj, dbg, cons(xaObjBLocals(pb), xaObjBGlobals(pb)), extra);
    }
  } else if ((dbg === null)) {
    return xaObjElfEmit(bundle);
  } else {
    const sp = xaDwoSplitXdbgBundle(bundle);
    const obj = xaObjElfEmit(head(sp));
    const tt = xaCmodTyptbl(cmod0);
    const extra = [tail(sp), dctx, xaCmodXcmfuns(cmod0), (pairp(tt) ? head(tt) : null), xaObjBLeafUnw(head(sp))];
    return xaDwarfObjAddExt(obj, dbg, extra);
  }
}

/** Find the last '/' index in path string s, or -1 if none. */
export function xaObjLastSlashLoop(s: unknown, i: unknown, last: unknown): unknown {
  if ((i >= al_len(s))) {
    return last;
  } else {
    return xaObjLastSlashLoop(s, al_wrap((i + 1n)), ((al_at(s, i) === 47n) ? i : last));
  }
}

/** Return the filename basename component of a POSIX path. */
export function xaObjPathBasename(p: unknown): unknown {
  const idx = xaObjLastSlashLoop(p, 0n, -1n);
  if ((idx < 0n)) {
    return p;
  } else {
    return al_sub(p, al_wrap((idx + 1n)), al_len(p));
  }
}

/** Strip trailing underscores from an identifier string for Clang module naming. */
export function xaObjStripTrailUs(s: unknown): unknown {
  const n = al_len(s);
  if (((n > 0n) && (al_at(s, al_wrap((n - 1n))) === 95n))) {
    return xaObjStripTrailUs(al_sub(s, 0n, al_wrap((n - 1n))));
  } else {
    return s;
  }
}

/** Sanitize a filename stem into a valid Clang/Swift module identifier. */
export function xaObjSanitizeModnameLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if ((c === 46n)) {
      return acc;
    } else if ((((c >= 65n) && (c <= 90n)) ||
      ((c >= 97n) && (c <= 122n)) ||
      ((c >= 48n) && (c <= 57n)) ||
      (c === 95n))) {
      return xaObjSanitizeModnameLoop(s, al_wrap((i + 1n)), n, (acc + al_sub(s, i, al_wrap((i + 1n)))));
    } else {
      return xaObjSanitizeModnameLoop(s, al_wrap((i + 1n)), n, (acc + "_"));
    }
  }
}

/** Split a POSIX path into its non-empty, non-"." components (acc is the reversed component list so far). */
export function xaObjPathCompsLoop(p: unknown, i: unknown, seg: unknown, acc: unknown): unknown {
  if ((i >= al_len(p))) {
    const c = al_sub(p, seg, i);
    return reverse((((al_len(c) === 0n) || al_equal(c, ".")) ? acc : cons(c, acc)));
  } else if ((al_at(p, i) === 47n)) {
    const c = al_sub(p, seg, i);
    return xaObjPathCompsLoop(p, al_wrap((i + 1n)), al_wrap((i + 1n)), (((al_len(c) === 0n) || al_equal(c, ".")) ? acc : cons(c, acc)));
  } else {
    return xaObjPathCompsLoop(p, al_wrap((i + 1n)), seg, acc);
  }
}

/** Drop the common leading components of two component lists, returning (rest-a . rest-b). */
export function xaObjDropCommon(a: unknown, b: unknown): unknown {
  if ((pairp(a) && pairp(b) && al_equal(head(a), head(b)))) {
    return xaObjDropCommon(tail(a), tail(b));
  } else {
    return cons(a, b);
  }
}

/** Prepend one "../" per remaining modulemap-directory component onto the header suffix. */
export function xaObjDotdotLoop(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaObjDotdotLoop(al_wrap((n - 1n)), ("../" + acc));
  }
}

/** Join path components with "/". */
export function xaObjJoinComps(cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else if ((al_len(acc) === 0n)) {
    return xaObjJoinComps(tail(cs), head(cs));
  } else {
    return xaObjJoinComps(tail(cs), (acc + ("/" + head(cs))));
  }
}

/** Return t when string s starts with "/". */
export function xaObjAbsPathP(s: unknown): unknown {
  return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 47n)));
}

/** Resolve "." and ".." components lexically (".." above the root stays at the root); returns the normalized list. */
export function xaObjNormDotsLoop(cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return reverse(acc);
  } else if (al_equal(head(cs), "..")) {
    return xaObjNormDotsLoop(tail(cs), (pairp(acc) ? tail(acc) : acc));
  } else {
    return xaObjNormDotsLoop(tail(cs), cons(head(cs), acc));
  }
}

/** Absolute normalized component list of path p, joining a relative p onto the absolute cwd first. */
export function xaObjAbsComps(p: unknown, cwd: unknown): unknown {
  return xaObjNormDotsLoop((
    al_truthy(xaObjAbsPathP(p))
      ? xaObjPathCompsLoop(p, 0n, 0n, null)
      : xaAppendFast(xaObjPathCompsLoop(cwd, 0n, 0n, null), xaObjPathCompsLoop(p, 0n, 0n, null))
  ), null);
}

/**
 * Path of the header as written inside module.modulemap (clang resolves it against the modulemap's directory):
 * both paths are made absolute against cwd and normalized, then the header is referenced relative to the
 * modulemap directory, or by its absolute path when cwd is unknown for a relative input.
 */
export function xaObjModmapHdrRef(modmapPath: unknown, hdrPath: unknown, cwd: unknown): unknown {
  const cwdOk = (stringp(cwd) ? xaObjAbsPathP(cwd) : null);
  if (((!al_truthy(cwdOk)) &&
    (!(al_truthy(xaObjAbsPathP(modmapPath)) && al_truthy(xaObjAbsPathP(hdrPath)))))) {
    return hdrPath;
  } else {
    const mm = xaObjAbsComps(modmapPath, cwd);
    const mmDir = (pairp(mm) ? reverse(tail(reverse(mm))) : null);
    const hc = xaObjAbsComps(hdrPath, cwd);
    const pr = xaObjDropCommon(mmDir, hc);
    if (pairp(tail(pr))) {
      return xaObjDotdotLoop(xaListLen(head(pr)), xaObjJoinComps(tail(pr), ""));
    } else {
      return ("/" + xaObjJoinComps(hc, ""));
    }
  }
}

/** Current working directory for modulemap header references, or nil when getcwd fails (or under the Stage-0 VM). */
/** @caps (!fs-ro !try) */
export function xaObjSafeCwd(): unknown {
  const r = xaTry(
    (() => {
      return sysGetcwd();
    })
  );
  if ((al_eq(al_vec_ref(r, 0n), sym("ok")) && stringp(al_vec_ref(r, 1n)))) {
    return al_vec_ref(r, 1n);
  } else {
    return null;
  }
}

/** Return t when s is a valid Clang/Swift modulemap module identifier (C identifier, non-keyword). */
export function xaObjModnameOkP(s: unknown): unknown {
  return xaFfiModulemapNameValidP(s);
}

/** Derive the modulemap module name from the header file stem (Foo.h -> Foo), else lib-pfx, else AlienModule. */
export function xaObjModmapName(libPfx: unknown, hdrPath: unknown): unknown {
  const b = xaObjPathBasename(hdrPath);
  const s0 = xaObjSanitizeModnameLoop(b, 0n, al_len(b), "");
  const p0 = (stringp(libPfx) ? xaObjStripTrailUs(libPfx) : "");
  if (al_truthy(xaObjModnameOkP(s0))) {
    return s0;
  } else if (al_truthy(xaObjModnameOkP(p0))) {
    return p0;
  } else {
    return "AlienModule";
  }
}

/** End-to-end multi-target object compiler with optional C99 header and Clang/Swift modulemap emission. */
/** @caps (!io !fs !exec !try !jit) */
export function xaCompileAirObjOpts(forms: unknown, tgtDesc: unknown, outObjPath: unknown, libP: unknown, libPfx: unknown, hdrPath: unknown, modmapPath: unknown, minos: unknown, sdk: unknown, capsStr: unknown, shk: unknown, o2: unknown, contracts: unknown, tcMode: unknown, nurseryBytes: unknown): unknown {
  return xaCompileAirObjOptsStash(forms, tgtDesc, outObjPath, libP, libPfx, hdrPath, modmapPath, minos, sdk, capsStr, shk, o2, contracts, tcMode, nurseryBytes, null);
}

/**
 * Frontend, AIR-H lowering, and AIR-L optimization stage for object builds; returns only the minimized payload
 * `(cmod0p lmod top-fn fn-lbl-map data-map exps exts)` so `forms` and `hmod` die before target codegen.
 */
/** @caps (!io !fs-ro !try !jit) */
export function xaObjPrepLmod(forms: unknown, td: unknown, libP: unknown, pfx: unknown, minos: unknown, sdk: unknown, capsStr: unknown, shk: unknown, o2: unknown, contracts: unknown, tcMode: unknown, allowStash: unknown): unknown {
  return xaObjPrepLmodFpc(forms, td, libP, pfx, minos, sdk, capsStr, shk, o2, contracts, tcMode, allowStash, null);
}

/** Collect `xa-air-par-lower-chunk` results into `(funcs . data)`, propagating the first worker error in LPT bucket order if any. */
// local
function xaObjCollectLowerRes(resVec: unknown, i: bigint, n: bigint, faccRev: unknown, daccRev: unknown): unknown {
  if ((i >= n)) {
    return xaAirOk(cons(reverse(faccRev), reverse(daccRev)));
  } else {
    const cr = al_vec_ref(resVec, i);
    if (al_truthy(xaAirErrP(cr))) {
      return cr;
    } else {
      const pl = tail(cr);
      return xaObjCollectLowerRes(resVec, al_wrap((i + 1n)), n, xaRevPrepend(head(pl), faccRev), xaRevPrepend(tail(pl), daccRev));
    }
  }
}

/** Lower `cmod` to AIR-H using deterministic LPT `pmap-vec` when `>= 64` defs and no FFI callbacks. */
// local
function xaObjLowerCmodPar(cmod: unknown, topFn: unknown): unknown {
  if ((xaListLen(xaCmodXcmfunord(cmod)) < 64n)) {
    return xaAirLLowerModCmodOpts(cmod, topFn, ["module", true, null]);
  } else {
    const cbMap = xaFfiCollectCallbackMap(cmod);
    const hasCb = (al_bool((!(cbMap === null))) && al_bool((al_len(cbMap) > 0n)));
    if (al_truthy(hasCb)) {
      return xaAirLLowerModCmodOpts(cmod, topFn, ["module", true, null]);
    } else {
      const tfn = ((topFn === null) ? "xa_main" : ((stringp(topFn) && (al_len(topFn) > 0n)) ? topFn : (() => {
        const ts = xaAirIdentStr(topFn);
        if (stringp(ts)) {
          return ts;
        } else {
          return "xa_main";
        }
      })()));
      const sr = xaAirLScanCmod(cmod, tfn, null);
      if (al_truthy(xaAirErrP(sr))) {
        return sr;
      } else {
        const sigs = nth(0n, tail(sr));
        const defs = nth(1n, tail(sr));
        const n = xaListLen(defs);
        const pureClo = xaAirLCmodPureCloP(cmod, true);
        const hasExt = xaAirLHasExternCSigsP(sigs);
        const mr = (
          (n < 64n)
            ? xaAirParLowerChunk([0n, defs, sigs, tfn, pureClo])
            : (() => {
              const chunks = xaAirLptPartition(xaAirWeightDefsLoop(defs, null), xaAirChooseNchunks(n, null));
              const tasks = xaAirMkLowerTasks(chunks, 0n, sigs, tfn, pureClo, null);
              return xaObjCollectLowerRes(pmapVec(xaAirParLowerChunk, tasks), 0n, al_len(tasks), null, null);
            })()
        );
        if (al_truthy(xaAirErrP(mr))) {
          return mr;
        } else {
          const fns0 = head(tail(mr));
          const fns = xaAirLTagModLocals(xaAirLFixEffectsOpts(fns0, null), cmod, tfn, cbMap);
          const mattrs = ["target-independent"];
          return xaAirOk(xaAirMkMod("module", tail(tail(mr)), fns, mattrs));
        }
      }
    }
  }
}

/** `xa-obj-prep-lmod` with explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for `--` CLI fallback). */
/** @caps (!io !fs-ro !try !jit) */
export function xaObjPrepLmodFpc(forms: unknown, td: unknown, libP: unknown, pfx: unknown, minos: unknown, sdk: unknown, capsStr: unknown, shk: unknown, o2: unknown, contracts: unknown, tcMode: unknown, allowStash: unknown, fpContract: unknown): unknown {
  const fsP = (pairp(o2) && al_eq(head(o2), sym("fs")));
  const o2Real = (al_truthy(fsP) ? tail(o2) : o2);
  const o0P = al_eq(o2Real, sym("o0"));
  const mtOpts = xaMtOptsMkCli(td, true, libP, pfx, minos, sdk, xaBeA64CliLseP());
  const cmod0a = xaXaoCmodFpContractMode(
    xaAirPrepCmodMtStash(forms, capsStr, shk, (al_truthy(o0P) ? null : o2Real), contracts, tcMode, mtOpts, allowStash),
    fpContract
  );
  const wdbg = (
    (al_truthy(xaTgtWasmP(td)) && (!(nth(8n, td) === null)))
      ? ((nth(8n, td)).get("dbg") ?? null)
      : null
  );
  const odbg = ((pairp(td) && (!al_truthy(xaTgtWasmP(td)))) ? nth(8n, td) : null);
  const dctx = ((!(wdbg === null)) ? xaDwsCtx(nth(1n, wdbg)) : ((pairp(odbg) && (xaListLen(odbg) > 5n)) ? nth(5n, odbg) : null));
  const cmod0 = ((dctx === null) ? cmod0a : xaCmodUpd(cmod0a, _dbg, dctx));
  const ffi = xaCmodFfi(cmod0);
  const exts = (pairp(ffi) ? head(ffi) : null);
  const exps = (pairp(ffi) ? tail(ffi) : null);
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0n);
  const fnLblMap0 = xaAirBuildFnLblMap(cmod0, topFn);
  const lr = xaObjLowerCmodPar(cmod0, topFn);
  const hmod0 = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
  const hmod1 = (al_truthy(xaObjWasmNoSimdP(td)) ? xaObjNoLoopVecMod(hmod0) : hmod0);
  const hmod2 = (al_truthy(xaObjWasmCompactP(td)) ? xaObjAddFnAttrMod(hmod1, "wasm-compact") : hmod1);
  const hmod2b = (al_truthy(xaTgtWasmP(td)) ? xaObjAddFnAttrMod(hmod2, "tgt-wasm") : (al_truthy(xaTgtA64P(td)) ? xaObjAddFnAttrMod(hmod2, "tgt-a64") : hmod2));
  const hmod3 = (al_eq(o2Real, sym("size")) ? xaObjAddFnAttrMod(hmod2b, "opt-size") : hmod2b);
  const hmod4 = (
    al_truthy(o0P)
      ? xaAirMkMod(
        xaAirModName(hmod3),
        xaAirModData(hmod3),
        xaAirModFuncs(hmod3),
        cons("opt-o0", xaAirModAttrs(hmod3))
      )
      : hmod3
  );
  const hmod = (
    al_truthy(fsP)
      ? xaAirMkMod(
        xaAirModName(hmod4),
        xaAirModData(hmod4),
        xaAirModFuncs(hmod4),
        cons("freestanding", xaAirModAttrs(hmod4))
      )
      : hmod4
  );
  const modData = xaAirModData(hmod);
  const dataMap = xaAirBuildDataMapLoop(modData, new Map());
  const lmod0 = xaAirOptCompileHmod(o0P, hmod);
  const lmod = (al_truthy(xaTgtWasmP(td)) ? xaObjWasmUnspecPrintMod(lmod0) : lmod0);
  const lfuncs = xaAirModFuncs(lmod);
  const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0n);
  const lamDacc = xaAirEmitLamClosLoop(lfuncs, fnLblMap, topFn, xaCmodXcmfuns(cmod0), xaCmodXcmdata(cmod0));
  const cmod0b = xaCmodUpd(cmod0, _data, lamDacc);
  const cmod0p = xaAirPreinternDataLoop(modData, cmod0b);
  return [cmod0p, lmod, topFn, fnLblMap, dataMap, exps, exts];
}

/**
 * Rewrite `rt_b_print_str` / `rt_b_print_err_str` calls back to `rt_b_print` / `rt_b_print_err` for wasm32
 * so `xa-be-wasm-spec-print-mod` applies its inline Wasm string-print specialization.
 */
// local
function xaObjWasmUnspecName(nm: unknown): unknown {
  if (al_equal(nm, "rt_b_print_str")) {
    return "rt_b_print";
  } else if (al_equal(nm, "rt_b_print_err_str")) {
    return "rt_b_print_err";
  } else {
    return null;
  }
}

/** Rewrite `call.rt` instructions `i..n-1` in block instruction vector `insts` for `xa-obj-wasm-unspec-print-mod`. */
// local
function xaObjWasmUnspecInsts(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const rep = (
      (al_equal(op, "call.rt") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? xaObjWasmUnspecName(al_str(xaAirVOpArg1(head(args))))
        : null
    );
    return xaObjWasmUnspecInsts(insts, al_wrap((i + 1n)), n, cons(
      (
        (rep === null)
          ? ins
          : xaAirMkInst(
            xaAirInstDsts(ins),
            op,
            cons([sym("imm-sym"), rep], tail(args)),
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          )
      ),
      acc
    ));
  }
}

/** Rewrite `tailcall.rt` terminators and block instructions `bi..nb-1` in `blks` for `xa-obj-wasm-unspec-print-mod`. */
// local
function xaObjWasmUnspecBlks(blks: unknown, bi: unknown, nb: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const insts = xaAirBlkInsts(b);
    const t0 = xaAirBlkTerm(b);
    const top = ((t0 === null) ? "" : al_str(xaAirTermOp(t0)));
    const targs = ((t0 === null) ? null : xaAirTermArgs(t0));
    const trep = (
      (al_equal(top, "tailcall.rt") &&
        pairp(targs) &&
        al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))
        ? xaObjWasmUnspecName(al_str(xaAirVOpArg1(head(targs))))
        : null
    );
    const t1 = (
      (trep === null)
        ? t0
        : xaAirMkTerm(top, cons([sym("imm-sym"), trep], tail(targs)), xaAirTermSrc(t0), xaAirTermAttrs(t0))
    );
    return xaObjWasmUnspecBlks(blks, al_wrap((bi + 1n)), nb, cons(
      xaAirMkBlk(
        xaAirBlkId(b),
        xaAirBlkName(b),
        xaAirBlkParams(b),
        xaObjWasmUnspecInsts(insts, 0n, xaAirVNinsts(insts), null),
        t1,
        xaAirBlkAttrs(b)
      ),
      acc
    ));
  }
}

/** Apply `xa-obj-wasm-unspec-blks` across all functions in `fns`. */
// local
function xaObjWasmUnspecFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const f = head(fns);
    const blks = xaAirFnBlocks(f);
    return xaObjWasmUnspecFns(tail(fns), cons(
      xaAirMkFn(
        xaAirFnName(f),
        xaAirFnParams(f),
        xaAirFnRets(f),
        xaAirFnEffects(f),
        xaAirFnCaps(f),
        xaObjWasmUnspecBlks(blks, 0n, xaAirVNblks(blks), null),
        xaAirFnValtbl(f),
        xaAirFnValord(f),
        xaAirFnBlkidx(f),
        xaAirFnAttrs(f)
      ),
      acc
    ));
  }
}

/** Restore `rt_b_print`/`rt_b_print_err` names in lowered `lmod` for wasm32 so Wasm diet specializes them inline. */
// local
function xaObjWasmUnspecPrintMod(lmod: unknown): unknown {
  return xaAirMkMod(
    xaAirModName(lmod),
    xaAirModData(lmod),
    xaObjWasmUnspecFns(xaAirModFuncs(lmod), null),
    xaAirModAttrs(lmod)
  );
}

/** True when a wasm32 descriptor carries --wasm-no-simd (or the --wasm-embedded preset) in its slot-8 option map. */
export function xaObjWasmNoSimdP(td: unknown): unknown {
  const wo = nth(8n, td);
  return (
    (!(wo === null))
      ? (al_truthy(xaTgtWasmP(td)) ? al_bool((!((wo.get("no-simd") ?? null) === null))) : null)
      : null
  );
}

/** True when a wasm32 descriptor carries --wasm-compact in its slot-8 option map. */
export function xaObjWasmCompactP(td: unknown): unknown {
  const wo = nth(8n, td);
  return (
    (!(wo === null))
      ? (al_truthy(xaTgtWasmP(td)) ? al_bool((!((wo.get("compact") ?? null) === null))) : null)
      : null
  );
}

/** Prepend function attribute `attr` onto every user function of `hmod` (preserving order). */
export function xaObjAddFnAttrMod(hmod: unknown, attr: unknown): unknown {
  return xaAirMkMod(
    xaAirModName(hmod),
    xaAirModData(hmod),
    xaObjAddFnAttrFns(xaAirModFuncs(hmod), attr, null),
    xaAirModAttrs(hmod)
  );
}

/** `xa-obj-add-fn-attr-mod` over a function list, preserving order. */
export function xaObjAddFnAttrFns(fns: unknown, attr: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const f = head(fns);
    return xaObjAddFnAttrFns(tail(fns), attr, cons(
      xaAirMkFn(
        xaAirFnName(f),
        xaAirFnParams(f),
        xaAirFnRets(f),
        xaAirFnEffects(f),
        xaAirFnCaps(f),
        xaAirFnBlocks(f),
        xaAirFnValtbl(f),
        xaAirFnValord(f),
        xaAirFnBlkidx(f),
        cons(attr, xaAirFnAttrs(f))
      ),
      acc
    ));
  }
}

/**
 * Mark every user function `no-loop-vec` (the attribute of a `'no-vec` definition), so the AIR-L loop vectorizer
 * keeps --wasm-no-simd loops scalar instead of emitting v.* ops the backend would reject.
 */
export function xaObjNoLoopVecMod(hmod: unknown): unknown {
  return xaAirMkMod(
    xaAirModName(hmod),
    xaAirModData(hmod),
    xaObjNoLoopVecFns(xaAirModFuncs(hmod), null),
    xaAirModAttrs(hmod)
  );
}

/** xa-obj-no-loop-vec-mod over a function list, preserving order. */
export function xaObjNoLoopVecFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const f = head(fns);
    return xaObjNoLoopVecFns(tail(fns), cons(
      xaAirMkFn(
        xaAirFnName(f),
        xaAirFnParams(f),
        xaAirFnRets(f),
        xaAirFnEffects(f),
        xaAirFnCaps(f),
        xaAirFnBlocks(f),
        xaAirFnValtbl(f),
        xaAirFnValord(f),
        xaAirFnBlkidx(f),
        cons("no-loop-vec", xaAirFnAttrs(f))
      ),
      acc
    ));
  }
}

/**
 * Test hook (`--call xa-obj-wasm-nosimd-check-cli -- IN.air`): compile every function of the AIR-L module in IN.air
 * with the wasm32 backend under --wasm-no-simd, so an explicit SIMD op or a v128 value must fail closed.
 */
/** @caps (!io !fs-ro) */
export function xaObjWasmNosimdCheckCli(): unknown {
  const pr = xaAirParseMod(head(xaStdParseLisp(readFile(head(xaObjCliAfterDd(sysArgv()))))));
  const m = (al_truthy(xaAirErrP(pr)) ? (() => { throw new Error(tail(pr)); })() : tail(pr));
  const mc = mapPut(mapPut(mapPut(new Map(), "nogc", new Map()), "fns", new Map()), "wo", mapPut(new Map(), "no-simd", true));
  xaBeWasmCompileFns(xaAirModFuncs(m), null, null, true, mc, null);
  print("wasm32 --wasm-no-simd: compiled without SIMD");
  return 0n;
}

/** Dispatch object backend emission by ISA in tail position so `prep` drops before serialization completes. */
/** @caps (!fs-ro !exec !try) */
export function xaObjFinishIsa(prep: unknown, td: unknown, libP: unknown, pfx: unknown, minos: unknown, sdk: unknown, nurseryBytes: unknown, checkP: unknown, shk: unknown): unknown {
  const isa = xaTgtIsa(td);
  if (al_equal(isa, "x86-64")) {
    return xaObjFinishX64(nth(0n, prep), nth(1n, prep), nth(2n, prep), nth(3n, prep), nth(4n, prep), libP, pfx, nth(5n, prep), nth(6n, prep), td, nurseryBytes, checkP);
  } else if (al_equal(isa, "aarch64")) {
    return xaObjFinishA64(nth(0n, prep), nth(1n, prep), nth(2n, prep), nth(3n, prep), nth(4n, prep), libP, pfx, minos, sdk, nth(5n, prep), nth(6n, prep), td, nurseryBytes, checkP);
  } else if (al_equal(isa, "wasm32")) {
    return xaBeWasmCompileModOptsV(
      nth(0n, prep),
      nth(1n, prep),
      nth(2n, prep),
      nth(3n, prep),
      nth(4n, prep),
      libP,
      pfx,
      nth(5n, prep),
      nth(6n, prep),
      td,
      nurseryBytes,
      shk,
      checkP
    );
  } else {
    throw new Error(("xa-compile-air-obj: unsupported target ISA: " + al_str(isa)));
  }
}

/**
 * `xa-compile-air-obj-opts` with `allow-stash` (`--eval-host`): admits the host actor stash ops for the trusted
 * evaluator, the object-build twin of `xa-compile-air-m4b-elf-eval` (native macOS `build/alien-eval`).
 */
/** @caps (!io !fs !exec !try !jit) */
export function xaCompileAirObjOptsStash(forms: unknown, tgtDesc: unknown, outObjPath: unknown, libP: unknown, libPfx: unknown, hdrPath: unknown, modmapPath: unknown, minos: unknown, sdk: unknown, capsStr: unknown, shk: unknown, o2: unknown, contracts: unknown, tcMode: unknown, nurseryBytes: unknown, allowStash: unknown): unknown {
  return xaCompileAirObjOptsIr(forms, tgtDesc, outObjPath, libP, libPfx, hdrPath, modmapPath, minos, sdk, capsStr, shk, o2, contracts, tcMode, nurseryBytes, allowStash, null);
}

/** Materialize and verify user AIR before dispatching to the checked native object backend. */
/** @caps (!io !fs !exec !try !jit) */
export function xaCompileAirObjOptsIr(forms: unknown, tgtDesc: unknown, outObjPath: unknown, libP: unknown, libPfx: unknown, hdrPath: unknown, modmapPath: unknown, minos: unknown, sdk: unknown, capsStr: unknown, shk: unknown, o2: unknown, contracts: unknown, tcMode: unknown, nurseryBytes: unknown, allowStash: unknown, checkP: unknown): unknown {
  return xaCompileAirObjOptsIrFpc(forms, tgtDesc, outObjPath, libP, libPfx, hdrPath, modmapPath, minos, sdk, capsStr, shk, o2, contracts, tcMode, nurseryBytes, allowStash, checkP, null);
}

/** Fail closed when an object, header, or modulemap output path already exists as a symlink, FIFO, directory, or device. */
// local
/** @caps (!fs-ro !try) */
function xaObjCheckOutPathSafe(path: unknown, label: unknown): unknown {
  const r = xaTry(
    (() => {
      return sysLstat(path);
    })
  );
  if ((al_eq(al_at(r, 0n), sym("ok")) &&
    pairp(al_at(r, 1n)) &&
    (!((nth(2n, al_at(r, 1n)) & 61440n) === 32768n)))) {
    throw new Error(("Security error: refusing symlink or non-regular " + (label + (" path: " + path))));
  } else {
    return true;
  }
}

/** `xa-compile-air-obj-opts-ir` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil`). */
/** @caps (!io !fs !exec !try !jit) */
export function xaCompileAirObjOptsIrFpc(forms: unknown, tgtDesc: unknown, outObjPath: unknown, libP: unknown, libPfx: unknown, hdrPath: unknown, modmapPath: unknown, minos: unknown, sdk: unknown, capsStr: unknown, shk: unknown, o2: unknown, contracts: unknown, tcMode: unknown, nurseryBytes: unknown, allowStash: unknown, checkP: unknown, fpContract: unknown): unknown {
  const td = (stringp(tgtDesc) ? xaTgtLookup(tgtDesc) : tgtDesc);
  const _tchk = (
    (td === null)
      ? (() => { throw new Error(("Target error: unknown target: " + al_str(tgtDesc))); })()
      : true
  );
  const _ichk = (
    (al_truthy(xaTgtIosP(td)) && (!al_truthy(libP)))
      ? (() => { throw new Error(("Target error: " + (xaTgtName(td) + " requires --lib (iOS targets are library-only)"))); })()
      : true
  );
  const hasHdr = (stringp(hdrPath) && al_bool((al_len(hdrPath) > 0n)));
  const hasMm = (stringp(modmapPath) && al_bool((al_len(modmapPath) > 0n)));
  const _mchk = (
    (al_truthy(hasMm) && (!al_truthy(hasHdr)))
      ? (() => { throw new Error("Target error: --emit-modulemap requires --emit-header <path>"); })()
      : true
  );
  const pfx = (stringp(libPfx) ? libPfx : "");
  const prep = xaObjPrepLmodFpc(forms, td, libP, pfx, minos, sdk, capsStr, shk, o2, contracts, tcMode, allowStash, fpContract);
  const ffi = (al_truthy(hasHdr) ? cons(nth(5n, prep), nth(6n, prep)) : null);
  const fsP = xaAirVHasAttrP(xaAirModAttrs(nth(1n, prep)), "freestanding");
  const hasEb = (al_truthy(xaFfiTgtHasEbHostP(td)) ? al_bool((!al_truthy(fsP))) : null);
  const _verify = (al_truthy(checkP) ? xaAirM4bVerifyUser(nth(1n, prep)) : true);
  const objBytes = xaObjFinishIsa(prep, td, libP, pfx, minos, sdk, nurseryBytes, checkP, shk);
  const hdrText = (al_truthy(hasHdr) ? xaFfiEmitHeaderForTgtOpts(head(ffi), tail(ffi), pfx, td, hasEb) : null);
  const mmText = (
    al_truthy(hasMm)
      ? xaFfiEmitModulemap(
        xaObjModmapName(pfx, hdrPath),
        xaObjModmapHdrRef(modmapPath, hdrPath, xaObjSafeCwd())
      )
      : null
  );
  if (al_truthy(hasHdr)) {
    xaObjCheckOutPathSafe(hdrPath, "--emit-header");
  } else {
    true;
  }
  if (al_truthy(hasMm)) {
    xaObjCheckOutPathSafe(modmapPath, "--emit-modulemap");
  } else {
    true;
  }
  xaObjCheckOutPathSafe(outObjPath, "--out-obj");
  if (al_truthy(hasHdr)) {
    writeFile(hdrPath, hdrText);
  }
  if (al_truthy(hasMm)) {
    writeFile(modmapPath, mmText);
  }
  xaObjWriteFile(outObjPath, objBytes);
  return outObjPath;
}

/** End-to-end multi-target object compiler: frontend -> FFI validation -> optional C99 header -> AIR-L -> live RT -> .o/.obj/.wasm. */
/** @caps (!io !fs !exec !try !jit) */
export function xaCompileAirObj(forms: unknown, tgtDesc: unknown, outObjPath: unknown, libP: unknown, libPfx: unknown, hdrPath: unknown, minos: unknown, sdk: unknown, capsStr: unknown, shk: unknown, o2: unknown, contracts: unknown, tcMode: unknown): unknown {
  return xaCompileAirObjOpts(forms, tgtDesc, outObjPath, libP, libPfx, hdrPath, null, minos, sdk, capsStr, shk, o2, contracts, tcMode, 4194304n);
}

/** Skip argv tokens up to and including the first "--" delimiter. */
export function xaObjCliAfterDd(av: unknown): unknown {
  if ((av === null)) {
    return null;
  } else if (al_equal(head(av), "--")) {
    return tail(av);
  } else {
    return xaObjCliAfterDd(tail(av));
  }
}

/** Match the ELF/XAO verification flag only in the first slot after the real option delimiter. */
// local
function xaCliVerifyIrLoop(av: unknown): unknown {
  if ((av === null)) {
    return null;
  } else {
    const a = head(av);
    const rest = tail(av);
    if (al_equal(a, "--")) {
      return (pairp(rest) && al_equal(head(rest), "--verify-ir"));
    } else if (al_truthy(xaCliValFlagP(a))) {
      if (pairp(rest)) {
        return xaCliVerifyIrLoop(tail(rest));
      } else {
        return null;
      }
    } else {
      return xaCliVerifyIrLoop(rest);
    }
  }
}

/**
 * Read the opt-in driver flag, returning nil in Stage-0 where sys-argv is unavailable.
 * Also serves as the CLI capability probe, so older compilers cannot silently skip verification.
 */
/** @caps (!io !try) */
export function xaCliVerifyIrP(): unknown {
  const r = xaTry(
    (() => {
      return sysArgv();
    })
  );
  if ((al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n)))) {
    return xaCliVerifyIrLoop(tail(al_at(r, 1n)));
  } else {
    return null;
  }
}

/** Split a newline-delimited manifest string into trimmed non-empty file path lines. */
export function xaObjSplitLinesLoop(s: unknown, i: unknown, n: unknown, cur: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(((al_len(cur) > 0n) ? cons(cur, acc) : acc));
  } else {
    const c = al_at(s, i);
    if (((c === 10n) || (c === 13n))) {
      return xaObjSplitLinesLoop(s, al_wrap((i + 1n)), n, "", ((al_len(cur) > 0n) ? cons(cur, acc) : acc));
    } else {
      return xaObjSplitLinesLoop(s, al_wrap((i + 1n)), n, (cur + al_sub(s, i, al_wrap((i + 1n)))), acc);
    }
  }
}

/** Parse all .aln source files listed in paths and concatenate their S-expression forms in order. */
/** @caps !fs-ro */
export function xaObjReadFormsLoop(paths: unknown, acc: unknown): unknown {
  if ((paths === null)) {
    return reverse(acc);
  } else {
    const src = readFile(head(paths));
    const fs = xaStdParseLisp(src);
    return xaObjReadFormsLoop(tail(paths), xaRevPrepend(fs, acc));
  }
}

/** Parse --call xa-compile-air-obj-cli -- ... argv into an options map (accepts nil opts as an empty map). */
export function xaObjCliParse(av: unknown, opts: unknown): unknown {
  const opts_2 = ((opts === null) ? new Map() : opts);
  if ((av === null)) {
    return opts_2;
  } else {
    const a = head(av);
    const rest = tail(av);
    if (al_equal(a, "--target")) {
      return xaObjCliParse(tail(rest), mapPut(opts_2, "target", head(rest)));
    } else if (al_equal(a, "--out-obj")) {
      return xaObjCliParse(tail(rest), mapPut(opts_2, "out-obj", head(rest)));
    } else if (al_equal(a, "--gc-size")) {
      if ((rest === null)) {
        throw new Error("xa-compile-air-obj-cli: missing --gc-size value");
      } else {
        return xaObjCliParse(tail(rest), mapPut(opts_2, "gc-size", head(rest)));
      }
    } else if (al_equal(a, "--lib")) {
      return xaObjCliParse(rest, mapPut(opts_2, "lib", true));
    } else if (al_equal(a, "--freestanding")) {
      return xaObjCliParse(rest, mapPut(opts_2, "freestanding", true));
    } else if (al_equal(a, "--lib-prefix")) {
      return xaObjCliParse(tail(rest), mapPut(opts_2, "lib-prefix", head(rest)));
    } else if (al_equal(a, "--lib-tc")) {
      const v = ((rest === null) ? "" : head(rest));
      if ((al_equal(v, "gs") || al_equal(v, "r15"))) {
        return xaObjCliParse(tail(rest), mapPut(opts_2, "lib-tc", v));
      } else {
        throw new Error(("xa-compile-air-obj-cli: invalid --lib-tc value: " + v + " (expected gs or r15)"));
      }
    } else if (((al_len(a) > 9n) && al_equal(al_sub(a, 0n, 9n), "--lib-tc="))) {
      const v = al_sub(a, 9n, al_len(a));
      if ((al_equal(v, "gs") || al_equal(v, "r15"))) {
        return xaObjCliParse(rest, mapPut(opts_2, "lib-tc", v));
      } else {
        throw new Error(("xa-compile-air-obj-cli: invalid --lib-tc value: " + v + " (expected gs or r15)"));
      }
    } else if (al_equal(a, "--emit-header")) {
      return xaObjCliParse(tail(rest), mapPut(opts_2, "emit-header", head(rest)));
    } else if (al_equal(a, "--emit-modulemap")) {
      return xaObjCliParse(tail(rest), mapPut(opts_2, "emit-modulemap", head(rest)));
    } else if (al_equal(a, "--minos")) {
      return xaObjCliParse(tail(rest), mapPut(opts_2, "minos", head(rest)));
    } else if (al_equal(a, "--sdk-version")) {
      return xaObjCliParse(tail(rest), mapPut(opts_2, "sdk-version", head(rest)));
    } else if (al_equal(a, "-O0")) {
      return xaObjCliParse(rest, mapPut(opts_2, "o2", sym("o0")));
    } else if (al_equal(a, "-O1")) {
      return xaObjCliParse(rest, mapPut(opts_2, "o2", null));
    } else if (al_equal(a, "-O2")) {
      return xaObjCliParse(rest, mapPut(opts_2, "o2", true));
    } else if (al_equal(a, "-Os")) {
      return xaObjCliParse(rest, mapPut(opts_2, "o2", sym("size")));
    } else if (al_equal(a, "--caps")) {
      return xaObjCliParse(tail(rest), mapPut(opts_2, "caps", head(rest)));
    } else if (al_equal(a, "--no-typecheck")) {
      return xaObjCliParse(rest, mapPut(opts_2, "tc", true));
    } else if (al_equal(a, "--strict-types")) {
      return xaObjCliParse(rest, mapPut(opts_2, "tc", sym("strict")));
    } else if (al_equal(a, "--strict-c-abi")) {
      return xaObjCliParse(rest, mapPut(opts_2, "strict-c-abi", true));
    } else if (al_equal(a, "--win64-leaf-tier2")) {
      return xaObjCliParse(rest, mapPut(opts_2, "win64-leaf-tier2", true));
    } else if (al_equal(a, "--shake")) {
      return xaObjCliParse(rest, mapPut(opts_2, "shake", true));
    } else if (al_equal(a, "--no-shake")) {
      return xaObjCliParse(rest, mapPut(opts_2, "shake", null));
    } else if (al_equal(a, "--check-contracts")) {
      return xaObjCliParse(rest, mapPut(opts_2, "contracts", true));
    } else if (al_equal(a, "--verify-ir")) {
      return xaObjCliParse(rest, mapPut(opts_2, "verify-ir", true));
    } else if ((al_equal(a, "--fp-contract=fast") || al_equal(a, "--fp-contract=off"))) {
      return xaObjCliParse(rest, mapPut(opts_2, "fp-contract", al_sub(a, 14n, al_len(a))));
    } else if (al_equal(a, "--eval-host")) {
      return xaObjCliParse(rest, mapPut(opts_2, "eval-host", true));
    } else if ((al_equal(a, "--a64-lse") || al_equal(a, "--no-a64-lse"))) {
      return xaObjCliParse(rest, mapPut(opts_2, "a64-lse", al_equal(a, "--a64-lse")));
    } else if ((al_equal(a, "--a64-dotprod") || al_equal(a, "--no-a64-dotprod"))) {
      return xaObjCliParse(rest, opts_2);
    } else if (al_equal(a, "--file")) {
      return xaObjCliParse(tail(rest), mapPut(opts_2, "file", head(rest)));
    } else if (al_equal(a, "--aln-manifest")) {
      return xaObjCliParse(tail(rest), mapPut(opts_2, "manifest", head(rest)));
    } else if (al_equal(a, "--mod-cache")) {
      return xaObjCliParse(tail(rest), mapPut(opts_2, "mod-cache", head(rest)));
    } else if (al_equal(a, "--mod-cache-comp-fp")) {
      return xaObjCliParse(tail(rest), mapPut(opts_2, "mod-cache-comp-fp", head(rest)));
    } else if (((al_len(a) > 7n) && al_equal(al_sub(a, 0n, 7n), "--wasm-"))) {
      return xaObjCliWasmOpt(a, rest, opts_2);
    } else {
      return xaDwarfObjCliOpt(a, rest, opts_2);
    }
  }
}

/** Return the value of option `k` parsed by `xa-obj-cli-parse` over argv list `av`. */
export function xaObjCliParseGet(av: unknown, k: unknown): unknown {
  return ((xaObjCliParse(av, null)).get(k) ?? null);
}

/** Parse a plain decimal wasm32 page count in 1..65536, failing closed on any non-digit or out-of-range value. */
export function xaObjCliWasmPages(raw: unknown, flag: unknown): unknown {
  const n = (
    ((al_len(raw) === 0n) || (al_len(raw) > 5n) || (!(al_equal(stringFind(raw, ":", 0n), -1n))))
      ? null
      : xaParseUintUntil((raw + ":"), 0n, al_wrap((al_len(raw) + 1n)), 58n, 0n, null)
  );
  if (((n === null) || (n < 1n) || (n > 65536n))) {
    throw new Error((flag + " expects a page count from 1 to 65536, got: " + raw));
  } else {
    return n;
  }
}

/** Parse a decimal KiB stack size in 128..16384 for `--wasm-stack-size`. */
export function xaObjCliWasmStackKib(raw: unknown, flag: unknown): unknown {
  const n = (
    ((al_len(raw) === 0n) || (al_len(raw) > 10n) || (!(al_equal(stringFind(raw, ":", 0n), -1n))))
      ? null
      : xaParseUintUntil((raw + ":"), 0n, al_wrap((al_len(raw) + 1n)), 58n, 0n, null)
  );
  if (((n === null) || (n < 128n) || (n > 16384n))) {
    throw new Error((flag + " expects a KiB stack size from 128 to 16384, got: " + raw));
  } else {
    return n;
  }
}

/**
 * Parse one opt-in wasm32 flag into the "wasm" option map: --wasm-no-eh, --wasm-no-simd, --wasm-no-tail-call,
 * --wasm-compact, --wasm-strip, --wasm-import-memory, --wasm-min-pages <1..65536>, --wasm-max-pages <1..65536>,
 * --wasm-stack-size <128..16384>, and the --wasm-embedded preset (all five embedded flags, minimal pages unless set).
 */
export function xaObjCliWasmOpt(a: unknown, rest: unknown, opts: unknown): unknown {
  const wo = (() => {
    const m = (opts.get("wasm") ?? null);
    if ((m === null)) {
      return new Map();
    } else {
      return m;
    }
  })();
  const k = al_sub(a, 7n, al_len(a));
  if ((al_equal(k, "min-pages") || al_equal(k, "max-pages"))) {
    const raw = ((rest === null) ? "" : head(rest));
    const n = xaObjCliWasmPages(raw, a);
    return xaObjCliParse(tail(rest), mapPut(opts, "wasm", mapPut(wo, k, n)));
  } else if (al_equal(k, "stack-size")) {
    const raw = ((rest === null) ? "" : head(rest));
    const n = xaObjCliWasmStackKib(raw, a);
    return xaObjCliParse(tail(rest), mapPut(opts, "wasm", mapPut(wo, "stack-kib", n)));
  } else if (al_equal(k, "embedded")) {
    return xaObjCliParse(rest, mapPut(opts, "wasm", mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(wo, "min-pages", (() => {
      const n = (wo.get("min-pages") ?? null);
      if ((n === null)) {
        return 1n;
      } else {
        return n;
      }
    })()), "no-eh", true), "no-simd", true), "no-tail-call", true), "compact", true), "strip", true)));
  } else if ((al_equal(k, "no-eh") ||
    al_equal(k, "no-simd") ||
    al_equal(k, "no-tail-call") ||
    al_equal(k, "compact") ||
    al_equal(k, "strip") ||
    al_equal(k, "import-memory"))) {
    return xaObjCliParse(rest, mapPut(opts, "wasm", mapPut(wo, k, true)));
  } else {
    throw new Error(("xa-compile-air-obj-cli: unknown option: " + a));
  }
}

/** Validate the decimal size and apply the native startup minimum and page rounding. */
export function xaObjMainNurseryBytes(raw: unknown): unknown {
  if ((raw === null)) {
    return 4194304n;
  } else {
    const n = al_len(raw);
    const s = ((n <= 18n) ? (raw + ":") : ":");
    const v = xaParseUintUntil(s, 0n, al_len(s), 58n, 0n, null);
    if (((v === null) || (v > 4294967296n) || (!(al_equal(stringFind(raw, ":", 0n), -1n))))) {
      throw new Error("--gc-size expects a decimal integer from 0 to 4294967296");
    } else {
      const bounded = ((v < 65536n) ? 65536n : ((v > 1073741824n) ? 1073741824n : v));
      return (al_wrap((bounded + 4095n)) & -4096n);
    }
  }
}

/**
 * Target-aware --gc-size nursery for an object's process entry point: xa-obj-main-nursery-bytes, rounded up to the
 * 16 KiB page of Apple Silicon (Darwin / iOS arm64) so the nursery ends on a page boundary there (the 1 GiB cap and
 * the 4 MiB default are already 16 KiB multiples).
 */
export function xaObjMainNurseryBytesTd(raw: unknown, td: unknown): unknown {
  const nb = xaObjMainNurseryBytes(raw);
  if ((pairp(td) && al_truthy(xaTgtAppleP(td)))) {
    return (al_wrap((nb + 16383n)) & -16384n);
  } else {
    return nb;
  }
}

/**
 * 0-arg CLI entrypoint invoked via `alien-compiler --call xa-compile-air-obj-cli -- ...`.
 * Routes freestanding `*-none` targets directly to `xa-fs-compile-cli` before hosted `--out-obj` checks.
 */
/** @caps (!io !fs !exec !try !jit) */
export function xaCompileAirObjCli(): unknown {
  const av = xaObjCliAfterDd(sysArgv());
  if (al_truthy(xaFsArgvFreestandingP(av))) {
    return xaFsCompileCli(av);
  } else {
    return xaCompileAirObjCliHosted(av);
  }
}

/** Return target descriptor td with decoupled tc-r15 enabled (denies !jit via bitwise OR `fxor`; preserves OS name and trailing slots). */
export function xaTgtWithTcR15(td: unknown): unknown {
  if (((td === null) || al_truthy(xaTgtTcR15P(td)))) {
    return td;
  } else {
    return xaAppendFast(
      [
        nth(0n, td),
        nth(1n, td),
        nth(2n, td),
        nth(3n, td),
        nth(4n, td),
        nth(5n, td),
        (nth(6n, td) | xaAirCapBit("jit")),
        cons("tc-r15", nth(7n, td))
      ],
      tail(tail(tail(tail(tail(tail(tail(tail(td))))))))
    );
  }
}

/**
 * Return target descriptor td with the Win64 Tier-2 leaf opt-in tag on its implementation chain (slot 7), keeping
 * every other slot (Section 7.7 of docs/ALIEN-LEAF-CABI-DESIGN.md).
 */
export function xaTgtWithWin64LeafTier2(td: unknown): unknown {
  if (((td === null) || al_truthy(xaTgtImplHasP(nth(7n, td), "win64-leaf-tier2")))) {
    return td;
  } else {
    return xaAppendFast(
      [
        nth(0n, td),
        nth(1n, td),
        nth(2n, td),
        nth(3n, td),
        nth(4n, td),
        nth(5n, td),
        nth(6n, td),
        cons("win64-leaf-tier2", nth(7n, td))
      ],
      tail(tail(tail(tail(tail(tail(tail(tail(td))))))))
    );
  }
}

/** Hosted `xa-compile-air-obj-cli` driver body for non-freestanding targets. */
// local
/** @caps (!io !fs !exec !try !jit) */
function xaCompileAirObjCliHosted(av: unknown): unknown {
  return xaCompileAirObjCliOpts(xaObjCliParse(av, xaObjCliHostedDefaults()));
}

export function xaObjCliHostedDefaults(): unknown {
  return mapPut(mapPut(mapPut(mapPut(new Map(), "target", "x86-64-linux"), "caps", "all"), "shake", true), "lib-prefix", "");
}

/** Hosted object CLI over a parsed options map (also run by the harness-only Test #12 Apple negative control). */
/** @caps (!io !fs !exec !try !jit) */
export function xaCompileAirObjCliOpts(opts: unknown): unknown {
  const outObj = (opts.get("out-obj") ?? null);
  const _ochk = (
    (stringp(outObj) && (al_len(outObj) > 0n))
      ? true
      : (() => { throw new Error("xa-compile-air-obj-cli: missing --out-obj <path.o>"); })()
  );
  const man = (opts.get("manifest") ?? null);
  const fpath = (opts.get("file") ?? null);
  const paths = ((stringp(man) && (al_len(man) > 0n)) ? xaObjSplitLinesLoop(readFile(man), 0n, al_len(readFile(man)), "", null) : ((stringp(fpath) && (al_len(fpath) > 0n)) ? [fpath] : (() => { throw new Error("xa-compile-air-obj-cli: missing --file or --aln-manifest"); })()));
  const td0 = xaTgtLookup((opts.get("target") ?? null));
  const wo = (opts.get("wasm") ?? null);
  const _wchk = (
    ((wo === null) || (pairp(td0) && al_truthy(xaTgtWasmP(td0))))
      ? true
      : (() => { throw new Error(("Target error: --wasm-* flags require a wasm32 target, got " + al_str((opts.get("target") ?? null)))); })()
  );
  const _ichk = (
    ((!(wo === null)) && al_truthy((wo.get("import-memory") ?? null)) && al_truthy(xaTgtWasiP(td0)))
      ? (() => { throw new Error("Target error: --wasm-import-memory requires wasm32-web (wasm32-unknown-unknown), not wasm32-wasi"); })()
      : true
  );
  const _mchk = (
    ((!(wo === null)) && numberp((wo.get("min-pages") ?? null)))
      ? (() => {
        const mn = (wo.get("min-pages") ?? null);
        const mx = (() => {
          const m = (wo.get("max-pages") ?? null);
          if (numberp(m)) {
            return m;
          } else {
            return xaBeWasmMaxPages();
          }
        })();
        if ((mn > mx)) {
          throw new Error(("--wasm-min-pages (" + al_str(mn) + ") exceeds --wasm-max-pages (" + al_str(mx) + ")"));
        } else {
          return true;
        }
      })()
      : true
  );
  const tname = xaTgtName(td0);
  const libP = al_bool((!((opts.get("lib") ?? null) === null)));
  const fsP = al_bool((!((opts.get("freestanding") ?? null) === null)));
  const libTc = (opts.get("lib-tc") ?? null);
  const _ltchk = ((libTc === null) ? true : ((!al_truthy(libP)) ? (() => { throw new Error("Target error: --lib-tc requires --lib"); })() : ((!(al_equal(tname, "x86-64-linux"))) ? (() => { throw new Error(("Target error: --lib-tc is only supported on x86-64-linux --lib, got " + al_str(tname))); })() : (al_truthy(fsP) ? (() => { throw new Error("Target error: --lib-tc cannot be combined with --freestanding"); })() : true))));
  const w64t2 = (opts.get("win64-leaf-tier2") ?? null);
  const _w64chk = (
    (al_truthy(w64t2) && (!(al_truthy(libP) && al_equal(tname, "x86-64-pc-windows-msvc"))))
      ? (() => { throw new Error("Target error: --win64-leaf-tier2 requires --lib on x86-64-pc-windows-msvc"); })()
      : true
  );
  const td0b = (al_equal(libTc, "r15") ? xaTgtWithTcR15(td0) : (al_truthy(w64t2) ? xaTgtWithWin64LeafTier2(td0) : td0));
  const adbg = (((opts.get("debug-comp-dir") ?? null) === null) ? null : ((al_truthy(xaTgtAppleP(td0b)) ||
    al_truthy(xaTgtAndroidP(td0b)) ||
    al_truthy(xaTgtCoffP(td0b)) ||
    al_equal(tname, "x86-64-linux") ||
    al_equal(tname, "aarch64-linux")) ? (() => {
    const d0 = xaDwarfObjCliDbg(opts);
    return append(d0, [xaDwsCtx(nth(1n, d0))]);
  })() : null));
  const wdbg = (
    (al_truthy(xaTgtWasmP(td0b)) && (!((opts.get("debug-comp-dir") ?? null) === null)))
      ? xaDwarfObjCliDbg(opts)
      : null
  );
  const wo1 = ((wdbg === null) ? wo : mapPut(((wo === null) ? new Map() : wo), "dbg", wdbg));
  const td = ((!(wo1 === null)) ? xaAppendFast(td0b, [wo1]) : ((!(adbg === null)) ? xaObjLeafTwinTd(xaAppendFast(td0b, [adbg]), opts) : xaObjLeafTwinTd(td0b, opts)));
  const _fchk = (
    ((!al_truthy(fsP)) ||
      (al_truthy(libP) &&
        (wo === null) &&
        (al_equal(tname, "x86-64-linux") || al_equal(tname, "aarch64-linux"))))
      ? true
      : (() => { throw new Error(("Target error: --freestanding requires --lib on x86-64-linux or aarch64-linux, got " + al_str(tname))); })()
  );
  const libPfx = (opts.get("lib-prefix") ?? null);
  const hdr = (opts.get("emit-header") ?? null);
  const modmap = (opts.get("emit-modulemap") ?? null);
  const minos = (opts.get("minos") ?? null);
  const sdk = (opts.get("sdk-version") ?? null);
  const caps = (opts.get("caps") ?? null);
  const shk = al_bool((!((opts.get("shake") ?? null) === null)));
  const o2 = (al_truthy(fsP) ? cons(sym("fs"), (opts.get("o2") ?? null)) : (opts.get("o2") ?? null));
  const contracts = al_bool((!((opts.get("contracts") ?? null) === null)));
  const tcMode = (opts.get("tc") ?? null);
  const gcsz = (
    (((opts.get("gc-size") ?? null) === null) &&
      (!(wo === null)) &&
      al_truthy((wo.get("compact") ?? null)))
      ? "65536"
      : (opts.get("gc-size") ?? null)
  );
  const nurseryBytes = xaObjMainNurseryBytesTd(gcsz, td);
  const mcDir = (opts.get("mod-cache") ?? null);
  const mcFp = (opts.get("mod-cache-comp-fp") ?? null);
  const forms = (
    (stringp(mcDir) &&
      (al_len(mcDir) > 0n) &&
      al_truthy(xaMcValidFpP(mcFp)) &&
      al_truthy(xaMcDirSafeP(mcDir)))
      ? xaModcacheReadFormsLoop(mcDir, mcFp, paths, null)
      : xaObjReadFormsLoop(paths, null)
  );
  xaCompileAirObjOptsIrFpc(forms, td, outObj, libP, libPfx, hdr, modmap, minos, sdk, caps, shk, o2, contracts, tcMode, nurseryBytes, (opts.get("eval-host") ?? null), (opts.get("verify-ir") ?? null), (opts.get("fp-contract") ?? null));
  if ((al_truthy(xaTgtCoffP(td0)) || al_truthy(xaTgtWasmP(td0)))) {
    return 0n;
  } else {
    return xaDwarfObjCliPost(opts, outObj);
  }
}

/**
 * Lowercase names of the functions an embedded-stdlib form list defines (the `(__xa_std_begin)` region that
 * `xa-prep-std-forms` prepends), so the macro scratch shake can tell stdlib definitions from user roots.
 */
export function xaUmacStdDefNames(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return acc;
  } else {
    const f = head(forms);
    const nm = (
      (pairp(f) &&
        symbolp(head(f)) &&
        pairp(tail(f)) &&
        al_truthy((() => {
          const hn = stringDowncase(al_str(head(f)));
          return (
            al_equal(hn, "def") ||
            (al_equal(hn, "defun") || (al_equal(hn, "def-") || al_equal(hn, "defun-local")))
          );
        })()))
        ? xaDefHdrName(nth(1n, f))
        : null
    );
    return xaUmacStdDefNames(tail(forms), (((!(nm === null)) && symbolp(nm)) ? xaSbPut(al_str(nm), true, acc) : acc));
  }
}

/** Reachability roots of a macro scratch module: every function not defined by the embedded stdlib, in order. */
export function xaUmacScratchRoots(names: unknown, stdset: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xaUmacScratchRoots(tail(names), stdset, (al_truthy(xaSbHasP(head(names), stdset)) ? acc : cons(head(names), acc)));
  }
}

/**
 * The defmacro expander's one-shot scratch sandbox (`xa-macro-scratch-caps`) compiles only what the walker and the
 * user macros reach: every non-stdlib function stays a root, plus the variadic `apply` guard and the AIR hook-mask
 * roots. The host runtime serves the runtime-to-stdlib hooks (`format-sexp`, `parse-lisp`, ...) from its own copies,
 * so unreferenced embedded-stdlib functions skip lowering, verification and codegen.
 */
export function xaUmacScratchShake(mod: unknown, uforms: unknown, stdforms: unknown): unknown {
  const stdset = xaUmacStdDefNames(stdforms, null);
  const hooks = cons(
    "xa-std-proper-list-p",
    xaAirStdRoots(true, xaAirNeededHookMask(uforms, null, null), xaCmodTraceFn(mod))
  );
  const r0 = xaShakeSeedNames(hooks, xaCmodXcmfuns(mod), null, null);
  return xaShakeModFinish(mod, xaUmacScratchRoots(xaCmodXcmfunord(mod), stdset, null), r0);
}

/**
 * Fail-closed rejection for `xa-expand-module-private-macros-source`: callers treat any error (a non-zero exit) as
 * "fall back to whole-bundle expansion", so every unsupported or unprovable shape raises this one prefixed error.
 */
export function xaMpmReject(why: unknown): unknown {
  throw new Error(("NOT_PRIVATE_MODULE: " + why));
}

/** Lowercase head name of a list form, or "" for anything that is not a pair headed by a non-nil symbol. */
export function xaMpmHead(f: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)))) {
    return stringDowncase(al_str(head(f)));
  } else {
    return "";
  }
}

/**
 * Split a module body into `(headers . rest)`: `(import ...)` / `(export ...)` clauses and every other form, both in
 * source order; a nested `(module ...)` is rejected.
 */
export function xaMpmSplitBody(body: unknown, hdrs: unknown, rest: unknown): unknown {
  if ((body === null)) {
    return cons(reverse(hdrs), reverse(rest));
  } else if ((pairp(body) === null)) {
    return xaMpmReject("module body is not a proper list");
  } else {
    const f = head(body);
    const hn = xaMpmHead(f);
    if (al_equal(hn, "module")) {
      return xaMpmReject("nested (module ...) form");
    } else if ((al_equal(hn, "import") || al_equal(hn, "export"))) {
      return xaMpmSplitBody(tail(body), cons(f, hdrs), rest);
    } else {
      return xaMpmSplitBody(tail(body), hdrs, cons(f, rest));
    }
  }
}

/** AVL set of the lowercase names of the top-level `(defmacro name ...)` forms of a module body. */
export function xaMpmMacroNames(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((al_equal(xaMpmHead(f), "defmacro") &&
      pairp(tail(f)) &&
      symbolp(nth(1n, f)) &&
      (!(nth(1n, f) === null)))) {
      return xaMpmMacroNames(tail(forms), xaAvlPut(stringDowncase(al_str(nth(1n, f))), true, acc));
    } else {
      return xaMpmMacroNames(tail(forms), acc);
    }
  }
}

/** Check the symbols of one `(export ...)` clause: `*` or a defined macro name would export a macro (rejected). */
export function xaMpmChkExportSyms(syms: unknown, mset: unknown): unknown {
  if ((syms === null)) {
    return true;
  } else if ((pairp(syms) === null)) {
    return xaMpmReject("malformed (export ...) clause");
  } else {
    const s = head(syms);
    if ((symbolp(s) && (!(s === null)) && al_equal(al_str(s), "*"))) {
      return xaMpmReject("(export *) may export a macro");
    } else if ((symbolp(s) && (!(s === null)) && (!(xaAvlGet(stringDowncase(al_str(s)), mset) === null)))) {
      return xaMpmReject(("exported defmacro " + stringDowncase(al_str(s))));
    } else {
      return xaMpmChkExportSyms(tail(syms), mset);
    }
  }
}

/**
 * Validate the header clauses: no export may name a macro and every clause is a proper list naming its target;
 * imports are resolved (non-partially) against the supplied macro-free dependency modules.
 */
export function xaMpmChkHeaders(hdrs: unknown, mset: unknown): unknown {
  if ((hdrs === null)) {
    return true;
  } else {
    const f = head(hdrs);
    const hn = xaMpmHead(f);
    if ((xaProperListP(f) === null)) {
      return xaMpmReject(("malformed (" + (hn + " ...) clause")));
    } else if (al_equal(hn, "export")) {
      const _c = xaMpmChkExportSyms(tail(f), mset);
      return xaMpmChkHeaders(tail(hdrs), mset);
    } else if ((pairp(tail(f)) === null)) {
      return xaMpmReject("malformed (import ...) clause");
    } else {
      return xaMpmChkHeaders(tail(hdrs), mset);
    }
  }
}

/** Exported names of the header `(export ...)` clauses, as an AVL set of lowercase strings. */
export function xaMpmExportSet(hdrs: unknown, acc: unknown): unknown {
  if ((hdrs === null)) {
    return acc;
  } else {
    const f = head(hdrs);
    if (al_equal(xaMpmHead(f), "export")) {
      return xaMpmExportSet(tail(hdrs), xaMpmPutSyms(tail(f), acc));
    } else {
      return xaMpmExportSet(tail(hdrs), acc);
    }
  }
}

/** Add every non-nil symbol of a proper list to an AVL set of lowercase names. */
export function xaMpmPutSyms(syms: unknown, acc: unknown): unknown {
  if ((pairp(syms) === null)) {
    return acc;
  } else {
    return xaMpmPutSyms(tail(syms), (
      (symbolp(head(syms)) && (!(head(syms) === null)))
        ? xaAvlPut(stringDowncase(al_str(head(syms))), true, acc)
        : acc
    ));
  }
}

/** AVL set of the lowercase names every top-level def form of `forms` defines. */
export function xaMpmDefNames(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const nm = xaUmacAnyDefName(head(forms));
    return xaMpmDefNames(tail(forms), ((nm === null) ? acc : xaAvlPut(nm, true, acc)));
  }
}

/** Exported names defined before expansion that are missing afterwards (an exported helper must never be pruned). */
export function xaMpmChkExportsKept(names: unknown, before: unknown, after: unknown): unknown {
  if ((names === null)) {
    return true;
  } else if (((!(xaAvlGet(head(names), before) === null)) && (xaAvlGet(head(names), after) === null))) {
    return xaMpmReject(("expansion dropped exported definition " + head(names)));
  } else {
    return xaMpmChkExportsKept(tail(names), before, after);
  }
}

/** Reject any `(module ...)`, `(import ...)` or `(export ...)` form a macro expansion spliced into the module body. */
export function xaMpmChkNoDecls(forms: unknown): unknown {
  if ((forms === null)) {
    return true;
  } else {
    const hn = xaMpmHead(head(forms));
    if ((al_equal(hn, "module") || al_equal(hn, "import") || al_equal(hn, "export"))) {
      return xaMpmReject(("macro expansion emitted (" + (hn + " ...)")));
    } else {
      return xaMpmChkNoDecls(tail(forms));
    }
  }
}

/**
 * Pre-expansion checks of an unflattened module body (the `xa-umac-prep-opts` checks minus flattening); returns
 * the first free gensym id.
 */
export function xaMpmBodyPrep(body: unknown): unknown {
  const _chk = xaCheckNoInternalSymsOnlyOpts(body, null);
  const _chkx = xaUmacChkNoXamDefs(body);
  const _clash = xaUmacChkFnMacroClash(body, xaUmacTopMacroNames(body, null));
  const _tmc = xaTrChkMacroCollide(body, null);
  return (xaUmacMaxMgLoop([body], 0n) + 1n);
}

/**
 * Post-expansion checks of the expanded module body (no spliced declarations, no internal ops), then dead private
 * macro-helper pruning.
 */
export function xaMpmBodyPost(out0: unknown, hset: unknown): unknown {
  const _dchk = xaMpmChkNoDecls(out0);
  const _ichk = xaCheckNoInternalOpsOpts(out0, null);
  return xaUmacPruneDeadHelpers(out0, hset);
}

/**
 * Reference prep: the standard frontend's checks and full (non-partial) module flattening, so every import must
 * resolve to a supplied module; returns `(start-id . flattened-forms)`.
 */
export function xaMpmFlatPrep(forms: unknown): unknown {
  const _chk = xaCheckNoInternalSymsOnlyOpts(forms, null);
  const _chkx = xaUmacChkNoXamDefs(forms);
  const _nchk = xaModChkNestedModimp(forms);
  const mforms = xaExpandModulesIfOpt(forms, null, null);
  const _pchk = xaModEnforcePrivs(mforms);
  const _clash = xaUmacChkFnMacroClash(mforms, xaUmacTopMacroNames(mforms, null));
  const _tmc = xaTrChkMacroCollide(mforms, null);
  return cons((xaUmacMaxMgLoop([mforms], 0n) + 1n), mforms);
}

/** Reference post: strip macro-time helper copies, enforce module privacy, check internal ops, prune dead helpers. */
export function xaMpmFlatPost(out0: unknown, hset: unknown): unknown {
  const out1 = xaModEnforcePrivs(xaMhStrip(out0));
  const _ichk = xaCheckNoInternalOpsOpts(out1, null);
  return xaUmacPruneDeadHelpers(out1, hset);
}

/** Collect every lowercased symbol name appearing anywhere in `stk` into an AVL set. */
export function xaMpmSymSetLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      return xaMpmSymSetLoop(rem, xaAvlPut(stringDowncase(al_str(x)), true, acc));
    } else if (pairp(x)) {
      return xaMpmSymSetLoop(cons(head(x), cons(tail(x), rem)), acc);
    } else if (vecp(x)) {
      return xaMpmSymSetLoop(xaUmacPushVec(x, 0n, al_len(x), rem), acc);
    } else {
      return xaMpmSymSetLoop(rem, acc);
    }
  }
}

/**
 * Verify every symbol in a Wave >= 1 form list already appeared in `allowed`, is a gensym, is module-qualified, or
 * names an unshadowable syntax keyword; reject dynamically synthesized unqualified symbols before Wave >= 1 runs.
 */
export function xaMpmChkWaveSymsLoop(stk: unknown, allowed: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const low = stringDowncase(al_str(x));
      if (((!(xaAvlGet(low, allowed) === null)) ||
        (!(xaMpmMgSpan(low) === null)) ||
        (stringFind(low, "/", 0n) >= 0n) ||
        al_equal(low, "__xa_vec_lit") ||
        al_equal(low, "__xa_mod_top") ||
        al_equal(low, "progn") ||
        al_equal(low, "quote") ||
        al_equal(low, "quasiquote") ||
        al_equal(low, "unquote") ||
        al_equal(low, "unquote-splicing"))) {
        return xaMpmChkWaveSymsLoop(rem, allowed);
      } else {
        throw new Error(("multi-wave macro synthesized new symbol " + low));
      }
    } else if (pairp(x)) {
      return xaMpmChkWaveSymsLoop(cons(head(x), cons(tail(x), rem)), allowed);
    } else if (vecp(x)) {
      return xaMpmChkWaveSymsLoop(xaUmacPushVec(x, 0n, al_len(x), rem), allowed);
    } else {
      return xaMpmChkWaveSymsLoop(rem, allowed);
    }
  }
}

/**
 * Run the sandboxed macro waves over `forms` (sandbox batches cannot nest in `xa-try`, so the daemon-safe
 * `xa-umac-run-pass-try-mpm` guards only the host-side steps and rejects multi-wave dynamic symbol synthesis);
 * returns `(forms . hset)` or rejects.
 */
/** @caps (!try !jit) */
export function xaMpmRunWaves(what: unknown, forms: unknown, startId: unknown): unknown {
  const allowed = xaMpmSymSetLoop([forms], null);
  const res = xaUmacRunPassTryMpm(forms, startId, 0n, null, xaUmacTotalFuel(), null, null, allowed);
  if (al_truthy(head(res))) {
    return tail(res);
  } else {
    return xaMpmReject((what + (": " + (stringp(tail(res)) ? tail(res) : formatSexp(tail(res))))));
  }
}

/** Flatten an already macro-free program exactly as a downstream build would (full non-partial flattening). */
export function xaMpmFlatten(forms: unknown): unknown {
  const _chk = xaCheckNoInternalOps(forms);
  const _nchk = xaModChkNestedModimp(forms);
  return xaModEnforcePrivs(xaExpandModulesIfOpt(forms, null, null));
}

/**
 * Gensym id span of a (lowercased) symbol name: `(start . end)` of `__mg_<digits>` (end at the `_` after the digits),
 * or nil when the name carries no gensym.
 */
export function xaMpmMgSpan(s: unknown): unknown {
  const i = stringFind(s, "__mg_", 0n);
  if ((i < 0n)) {
    return null;
  } else {
    const j = xaMpmDigitsEnd(s, (i + 5n), al_len(s));
    if (((j > (i + 5n)) && (j < al_len(s)) && al_equal(al_at(s, j), 95n))) {
      return cons(i, j);
    } else {
      return null;
    }
  }
}

/** Index of the first non-digit byte of `s` at or after `i`. */
export function xaMpmDigitsEnd(s: unknown, i: unknown, n: unknown): unknown {
  if (((i < n) && (al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
    return xaMpmDigitsEnd(s, (i + 1n), n);
  } else {
    return i;
  }
}

/**
 * Flatten an S-expression into canonical tokens (reversed), renumbering gensym ids by first occurrence so two
 * expansions that differ only in gensym numbering compare equal; `nid` counts the ids seen so far. Plain symbols
 * keep their exact case (tag "s") and renumbered gensyms use their own tag "g" so they never alias a literal name.
 */
export function xaMpmCanonLoop(stk: unknown, acc: unknown, idmap: unknown, nid: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((x === null)) {
      return xaMpmCanonLoop(rem, cons(cons("n", null), acc), idmap, nid);
    } else if (symbolp(x)) {
      const s = al_str(x);
      const sp = xaMpmMgSpan(stringDowncase(s));
      if ((sp === null)) {
        return xaMpmCanonLoop(rem, cons(cons("s", s), acc), idmap, nid);
      } else {
        const id = al_sub(s, (head(sp) + 5n), tail(sp));
        const hit = xaAvlGet(id, idmap);
        const k = ((hit === null) ? nid : tail(hit));
        const cs = (al_sub(s, 0n, head(sp)) + ("__mg_c" + (al_str(k) + al_sub(s, tail(sp), al_len(s)))));
        return xaMpmCanonLoop(rem, cons(cons("g", cs), acc), ((hit === null) ? xaAvlPut(id, k, idmap) : idmap), ((hit === null) ? (nid + 1n) : nid));
      }
    } else if (pairp(x)) {
      return xaMpmCanonLoop(cons(head(x), cons(tail(x), rem)), cons(cons("p", null), acc), idmap, nid);
    } else if (vecp(x)) {
      return xaMpmCanonLoop(xaUmacPushVec(x, 0n, al_len(x), rem), cons(cons("v", al_len(x)), acc), idmap, nid);
    } else {
      return xaMpmCanonLoop(rem, cons(cons("a", x), acc), idmap, nid);
    }
  }
}

/** Compare two canonical token lists element by element (tag and payload `equal`). */
export function xaMpmTokensEq(as: unknown, bs: unknown): unknown {
  if (((as === null) && (bs === null))) {
    return true;
  } else if (((as === null) || (bs === null))) {
    return null;
  } else if ((al_equal(head(head(as)), head(head(bs))) && al_equal(tail(head(as)), tail(head(bs))))) {
    return xaMpmTokensEq(tail(as), tail(bs));
  } else {
    return null;
  }
}

/** True when two form lists are identical up to a consistent renumbering of gensym ids. */
export function xaMpmAlphaEq(a: unknown, b: unknown): unknown {
  return xaMpmTokensEq(xaMpmCanonLoop([a], null, null, 0n), xaMpmCanonLoop([b], null, null, 0n));
}

/** Unwrap an `xa-try` result vector, turning any failure into a fail-closed `NOT_PRIVATE_MODULE:` rejection. */
export function xaMpmUnwrap(what: unknown, r: unknown): unknown {
  if (al_equal(al_at(r, 0n), sym("ok"))) {
    return al_at(r, 1n);
  } else {
    return xaMpmReject((what + (": " + (stringp(al_at(r, 1n)) ? al_at(r, 1n) : formatSexp(al_at(r, 1n))))));
  }
}

/** Validate one module form's shape (proper list, valid module name); `what` names it in the rejection. */
export function xaMpmChkModShape(f: unknown, what: unknown): unknown {
  if (((!(al_equal(xaMpmHead(f), "module"))) || (xaProperListP(f) === null))) {
    return xaMpmReject((what + " must be a (module ...) form"));
  } else if (((pairp(tail(f)) === null) ||
    (symbolp(nth(1n, f)) === null) ||
    (nth(1n, f) === null) ||
    (xaModValidNameP(stringDowncase(al_str(nth(1n, f)))) === null))) {
    return xaMpmReject(("invalid module name in " + what));
  } else {
    return true;
  }
}

/**
 * Validate the dependency modules preceding the target: each is a well-formed `(module ...)` with no `defmacro`
 * and no nested module, so it expands identically in the reference and the module-preserving pipelines.
 */
export function xaMpmChkDeps(deps: unknown): unknown {
  if ((tail(deps) === null)) {
    return true;
  } else {
    const d = head(deps);
    const _s = xaMpmChkModShape(d, "dependency");
    const _m = (
      al_truthy(xaUmacHasDefmacroP([d]))
        ? xaMpmReject(("dependency module " + (stringDowncase(al_str(nth(1n, d))) + " defines a defmacro")))
        : true
    );
    const _n = xaMpmSplitBody(tail(tail(d)), null, null);
    return xaMpmChkDeps(tail(deps));
  }
}

/** All but the last element of a non-empty proper list, in order. */
export function xaMpmButlast(xs: unknown, acc: unknown): unknown {
  if ((tail(xs) === null)) {
    return reverse(acc);
  } else {
    return xaMpmButlast(tail(xs), cons(head(xs), acc));
  }
}

/** Last element of a non-empty proper list. */
export function xaMpmLast(xs: unknown): unknown {
  if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xaMpmLast(tail(xs));
  }
}

/**
 * Expand only the private `defmacro`s of the last module of `(dep_1 ... dep_k target)` while keeping its
 * `(module M (import ...) (export ...) ...)` wrapper, so a library module can be pre-expanded and cached
 * independently of its importers. The `dep_i` are macro-free modules the target may import; every import must
 * resolve against them (full non-partial flattening). Fails closed with `NOT_PRIVATE_MODULE: <reason>` unless the
 * target exports no macro and the printed target, read back, prefixed with the deps and flattened, matches the
 * standard flatten-then-expand frontend over the whole program up to gensym numbering. Returns only the target text.
 */
/** @caps (!try !jit) */
export function xaExpandModulePrivateMacrosSource(forms0: unknown): unknown {
  if (((pairp(forms0) === null) || (xaProperListP(forms0) === null))) {
    return xaMpmReject("input must be a non-empty list of (module ...) forms ending in exactly one target module");
  } else {
    const _d = xaMpmChkDeps(forms0);
    const _t = xaMpmChkModShape(xaMpmLast(forms0), "target");
    const forms = xaMpmUnwrap("reader", xaTry(
      (() => {
        return xaNormVecLits(forms0);
      })
    ));
    const deps = xaMpmButlast(forms, null);
    const mf = xaMpmLast(forms);
    const mname = nth(1n, mf);
    const sp = xaMpmSplitBody(tail(tail(mf)), null, null);
    const hdrs = head(sp);
    const body = tail(sp);
    const mset = xaMpmMacroNames(body, null);
    if ((mset === null)) {
      return xaMpmReject("module defines no defmacro");
    } else {
      const _h = xaMpmChkHeaders(hdrs, mset);
      const rprep = xaMpmUnwrap("reference expansion", xaTry(
        (() => {
          return xaMpmFlatPrep(forms);
        })
      ));
      const rres = xaMpmRunWaves("reference expansion", tail(rprep), head(rprep));
      const ref = xaMpmUnwrap("reference expansion", xaTry(
        (() => {
          return xaMpmFlatPost(head(rres), tail(rres));
        })
      ));
      const bstart = xaMpmUnwrap("private expansion", xaTry(
        (() => {
          return xaMpmBodyPrep(body);
        })
      ));
      const bres = xaMpmRunWaves("private expansion", body, bstart);
      const ebody = xaMpmUnwrap("private expansion", xaTry(
        (() => {
          return xaMpmBodyPost(head(bres), tail(bres));
        })
      ));
      const exps = xaMpmExportSet(hdrs, null);
      const _k = xaMpmChkExportsKept(xaAvlKeysStk([exps], null), xaMpmDefNames(body, null), xaMpmDefNames(ebody, null));
      const _sv = (
        (al_truthy(xaEsqLoop(ebody, new Map())) || al_truthy(xaEsqLoop(ref, new Map())))
          ? xaMpmReject("macro expansion shares a vector literal")
          : true
      );
      const out = cons(sym("module"), cons(mname, xaAppendFast(hdrs, ebody)));
      const txt = xaMpmUnwrap("format", xaTry(
        (() => {
          return xaFmtSrcProgLoop([out], null, xaStdLparen(), xaStdRparen());
        })
      ));
      const back = xaMpmUnwrap("re-read", xaTry(
        (() => {
          return xaNormVecLits(xaStdParseLisp(txt));
        })
      ));
      const _one = (
        (pairp(back) && (tail(back) === null))
          ? true
          : xaMpmReject("re-read yielded more than one form")
      );
      const chk = xaMpmUnwrap("re-flatten", xaTry(
        (() => {
          return xaMpmFlatten(xaAppendFast(deps, back));
        })
      ));
      if (al_truthy(xaMpmAlphaEq(xaNormVecLits(ref), xaNormVecLits(chk)))) {
        return txt;
      } else {
        return xaMpmReject("module-preserving expansion differs from the flattened reference expansion");
      }
    }
  }
}

