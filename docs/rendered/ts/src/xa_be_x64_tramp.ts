// [Alien pure view (ts) | 60 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Emit nil-fill (tagged 7) for all M counted GC slots [rbp-16 .. rbp-8*(M+1)] in one non-allocating block. */
export function xaBeX64TrampNilSlots(idx: unknown, m: unknown, acc: unknown): unknown {
  if ((idx >= m)) {
    return acc;
  } else {
    return xaBeX64TrampNilSlots(al_wrap((idx + 1n)), m, cons([142n, 5n, al_wrap((-16n - al_wrap((idx * 8n)))), 7n], acc));
  }
}

/** Save a list of TC offsets into [rbp + base-off - idx*8] onto reversed IR accumulator. */
export function xaBeX64TrampSaveTc(offs: unknown, idx: unknown, baseOff: unknown, acc: unknown): unknown {
  if ((offs === null)) {
    return acc;
  } else {
    const tcOff = head(offs);
    const slotOff = al_wrap((baseOff - al_wrap((idx * 8n))));
    const __th_1 = acc;
    const __th_2 = cons([70n, 11n, tcOff], __th_1);
    const __th_3 = cons([3n, 5n, slotOff, 11n], __th_2);
    return xaBeX64TrampSaveTc(tail(offs), al_wrap((idx + 1n)), baseOff, __th_3);
  }
}

/** Restore a list of TC offsets from [rbp + base-off - idx*8] onto reversed IR accumulator. */
export function xaBeX64TrampRestoreTc(offs: unknown, idx: unknown, baseOff: unknown, acc: unknown): unknown {
  if ((offs === null)) {
    return acc;
  } else {
    const tcOff = head(offs);
    const slotOff = al_wrap((baseOff - al_wrap((idx * 8n))));
    const __th_1 = acc;
    const __th_2 = cons([2n, 11n, 5n, slotOff], __th_1);
    const __th_3 = cons([71n, tcOff, 11n], __th_2);
    return xaBeX64TrampRestoreTc(tail(offs), al_wrap((idx + 1n)), baseOff, __th_3);
  }
}

/**
 * Emit host gs: restoration sequence (restoring previous TC[70032] and host old_gs) using r10 = outer_c_rsp;
 * skips wrgsbase / arch_prctl when old_gs == tc (already installed).
 */
export function xaBeX64TrampEmitGsRestore(lprctl: unknown, ldone: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([2n, 11n, 10n, 128n], __th_1);
  const __th_3 = cons([71n, 70032n, 11n], __th_2);
  const __th_4 = cons([2n, 6n, 10n, 112n], __th_3);
  const __th_5 = cons([2n, 11n, 10n, 120n], __th_4);
  const __th_6 = cons([22n, 6n, 11n], __th_5);
  const __th_7 = cons([5n, "e", ldone], __th_6);
  const __th_8 = cons([16n, 11n, "rt_has_fsgsbase"], __th_7);
  const __th_9 = cons([10n, 11n, 0n], __th_8);
  const __th_10 = cons([5n, "e", lprctl], __th_9);
  const __th_11 = cons([178n, 6n], __th_10);
  const __th_12 = cons([7n, ldone], __th_11);
  const __th_13 = cons([0n, lprctl], __th_12);
  const __th_14 = cons([4n, 0n, 158n], __th_13);
  const __th_15 = cons([4n, 7n, 4097n], __th_14);
  const __th_16 = cons([53n], __th_15);
  return cons([0n, ldone], __th_16);
}

/** Save only the incoming C GPR argument registers (0..ngpr-1) into [rsp + 0..40]. */
export function xaBeX64TrampSaveGprs(i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const reg = nth(i, [7n, 6n, 2n, 1n, 8n, 9n]);
    return xaBeX64TrampSaveGprs(al_wrap((i + 1n)), n, cons([3n, 4n, al_wrap((i * 8n)), reg], acc));
  }
}

/** Save only the incoming C XMM argument registers (0..nfpr-1) into [rsp + 48..104]. */
export function xaBeX64TrampSaveFprs(i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaBeX64TrampSaveFprs(al_wrap((i + 1n)), n, cons([96n, 4n, al_wrap((48n + al_wrap((i * 8n)))), i], acc));
  }
}

/** Load marshaled Alien val arguments from GC slots [rbp - 16 - idx*8] into Alien SysV GPR arg registers (and gs:[512..] if >6 args). */
export function xaBeX64TrampLoadAlienArgs(idx: unknown, n: unknown, acc: unknown): unknown {
  if ((idx >= n)) {
    if ((n > 6n)) {
      return cons([150n, 200n, al_wrap((n - 6n))], acc);
    } else {
      return acc;
    }
  } else {
    const slotOff = al_wrap((-16n - al_wrap((idx * 8n))));
    if ((idx < 6n)) {
      const reg = nth(idx, [7n, 6n, 2n, 1n, 8n, 9n]);
      return xaBeX64TrampLoadAlienArgs(al_wrap((idx + 1n)), n, cons([2n, reg, 5n, slotOff], acc));
    } else {
      const exOff = al_wrap((512n + al_wrap((al_wrap((idx - 6n)) * 8n))));
      const __th_1 = acc;
      const __th_2 = cons([2n, 11n, 5n, slotOff], __th_1);
      const __th_3 = cons([71n, exOff, 11n], __th_2);
      return xaBeX64TrampLoadAlienArgs(al_wrap((idx + 1n)), n, __th_3);
    }
  }
}

/**
 * Emit return-value unmarshaling from GC slot [rbp - 16] into C-side save slot [outer_c_rsp + 0],
 * inlining the fixnum fast path for i64/int/u64/c-ptr returns.
 */
export function xaBeX64TrampUnmarshalRet(retTy: unknown, outerOff: unknown, cSym: unknown, acc: unknown): unknown {
  if (al_equal(retTy, "void")) {
    return acc;
  } else if ((al_equal(retTy, "i64") || al_equal(retTy, "int"))) {
    const lSl = (".Ltramp_ri64s_" + cSym);
    const lDn = (".Ltramp_ri64d_" + cSym);
    const __th_1 = acc;
    const __th_2 = cons([2n, 7n, 5n, -16n], __th_1);
    const __th_3 = cons([1n, 11n, 7n], __th_2);
    const __th_4 = cons([4n, 10n, 7n], __th_3);
    const __th_5 = cons([28n, 11n, 10n], __th_4);
    const __th_6 = cons([5n, "ne", lSl], __th_5);
    const __th_7 = cons([1n, 0n, 7n], __th_6);
    const __th_8 = cons([36n, 0n, 3n], __th_7);
    const __th_9 = cons([7n, lDn], __th_8);
    const __th_10 = cons([0n, lSl], __th_9);
    const __th_11 = cons([9n, "rt_ffi_val_to_i64"], __th_10);
    const __th_12 = cons([0n, lDn], __th_11);
    const __th_13 = cons([2n, 10n, 5n, outerOff], __th_12);
    return cons([3n, 10n, 0n, 0n], __th_13);
  } else if ((al_equal(retTy, "u64") || al_equal(retTy, "c-ptr"))) {
    const lSl = (".Ltramp_ru64s_" + cSym);
    const lDn = (".Ltramp_ru64d_" + cSym);
    const __th_1 = acc;
    const __th_2 = cons([2n, 7n, 5n, -16n], __th_1);
    const __th_3 = cons([1n, 11n, 7n], __th_2);
    const __th_4 = cons([4n, 10n, 7n], __th_3);
    const __th_5 = cons([28n, 11n, 10n], __th_4);
    const __th_6 = cons([5n, "ne", lSl], __th_5);
    const __th_7 = cons([10n, 7n, 0n], __th_6);
    const __th_8 = cons([5n, "l", lSl], __th_7);
    const __th_9 = cons([1n, 0n, 7n], __th_8);
    const __th_10 = cons([36n, 0n, 3n], __th_9);
    const __th_11 = cons([7n, lDn], __th_10);
    const __th_12 = cons([0n, lSl], __th_11);
    const __th_13 = cons([9n, "rt_ffi_val_to_u64"], __th_12);
    const __th_14 = cons([0n, lDn], __th_13);
    const __th_15 = cons([2n, 10n, 5n, outerOff], __th_14);
    return cons([3n, 10n, 0n, 0n], __th_15);
  } else if (al_equal(retTy, "i32")) {
    const __th_1 = acc;
    const __th_2 = cons([2n, 7n, 5n, -16n], __th_1);
    const __th_3 = cons([9n, "rt_ffi_val_to_i32"], __th_2);
    const __th_4 = cons([2n, 10n, 5n, outerOff], __th_3);
    return cons([3n, 10n, 0n, 0n], __th_4);
  } else if (al_equal(retTy, "u32")) {
    const __th_1 = acc;
    const __th_2 = cons([2n, 7n, 5n, -16n], __th_1);
    const __th_3 = cons([9n, "rt_ffi_val_to_u32"], __th_2);
    const __th_4 = cons([2n, 10n, 5n, outerOff], __th_3);
    return cons([3n, 10n, 0n, 0n], __th_4);
  } else if (al_equal(retTy, "bool")) {
    const __th_1 = acc;
    const __th_2 = cons([2n, 11n, 5n, -16n], __th_1);
    const __th_3 = cons([10n, 11n, 7n], __th_2);
    const __th_4 = cons([140n, "ne", 0n], __th_3);
    const __th_5 = cons([141n, 0n], __th_4);
    const __th_6 = cons([2n, 10n, 5n, outerOff], __th_5);
    return cons([3n, 10n, 0n, 0n], __th_6);
  } else if (al_equal(retTy, "f64")) {
    const __th_1 = acc;
    const __th_2 = cons([2n, 7n, 5n, -16n], __th_1);
    const __th_3 = cons([9n, "rt_ffi_val_to_f64"], __th_2);
    const __th_4 = cons([2n, 10n, 5n, outerOff], __th_3);
    return cons([96n, 10n, 0n, 0n], __th_4);
  } else if (al_equal(retTy, "f32")) {
    const __th_1 = acc;
    const __th_2 = cons([2n, 7n, 5n, -16n], __th_1);
    const __th_3 = cons([9n, "rt_ffi_val_to_f64"], __th_2);
    const __th_4 = cons([117n, 0n, 0n], __th_3);
    const __th_5 = cons([2n, 10n, 5n, outerOff], __th_4);
    return cons([115n, 10n, 0n, 0n], __th_5);
  } else {
    throw new Error(("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: " + retTy));
  }
}

/** Emit SysV gs: x86-64 C-ABI export trampoline IR by delegating to the unified FFI v2 trampoline. */
export function xaBeX64EmitExportCTrampLblOpts(exportDecl: unknown, libPfx: unknown, alienFnLbl: unknown): unknown {
  return xaBeX64EmitExportCTrampSysvV2Err(xaFfiExpCSym(exportDecl), (stringp(alienFnLbl) ? alienFnLbl : al_str(xaFfiExpAlienFn(exportDecl))), xaFfiExpParams(exportDecl), al_str(xaFfiExpRet(exportDecl)), null, xaFfiExpOnError(exportDecl));
}

/** Emit x86-64 C-ABI export trampoline IR for one export-c declaration targeting resolved AIR label alien-fn-lbl. */
export function xaBeX64EmitExportCTrampLbl(exportDecl: unknown, libPfx: unknown, alienFnLbl: unknown): unknown {
  return xaBeX64EmitExportCTrampLblOpts(exportDecl, libPfx, alienFnLbl);
}

/** Emit x86-64 C-ABI export trampoline IR for one export-c declaration per §§5.3-5.4. */
export function xaBeX64EmitExportCTramp(exportDecl: unknown, libPfx: unknown): unknown {
  return xaBeX64EmitExportCTrampLbl(exportDecl, libPfx, al_str(xaFfiExpAlienFn(exportDecl)));
}

/** Emit the 13 R2 ext-bytes C-ABI tail-jump wrappers with `--lib-prefix` applied. */
export function xaBeX64EmitEbLifecycleWrappers(pfx: unknown): unknown {
  return [
    [0n, (pfx + "alien_ext_bytes_registry_init")],
    [7n, "rt_lib_ext_bytes_registry_init"],
    [0n, (pfx + "alien_ext_bytes_bind_registry")],
    [7n, "rt_lib_ext_bytes_bind_registry"],
    [0n, (pfx + "alien_ext_bytes_disable_host_reg")],
    [7n, "rt_lib_ext_bytes_disable_host_reg"],
    [0n, (pfx + "alien_ext_bytes_set_va_cap")],
    [7n, "rt_lib_ext_bytes_set_va_cap"],
    [0n, (pfx + "alien_ext_bytes_va_reserve")],
    [7n, "rt_lib_ext_bytes_va_reserve"],
    [0n, (pfx + "alien_ext_bytes_va_release")],
    [7n, "rt_lib_ext_bytes_va_release"],
    [0n, (pfx + "alien_ext_bytes_va_quarantine_raw")],
    [7n, "rt_lib_ext_bytes_va_quarantine_raw"],
    [0n, (pfx + "alien_ext_bytes_register")],
    [7n, "rt_lib_ext_bytes_register"],
    [0n, (pfx + "alien_ext_bytes_pin")],
    [7n, "rt_lib_ext_bytes_pin"],
    [0n, (pfx + "alien_ext_bytes_unpin")],
    [7n, "rt_lib_ext_bytes_unpin"],
    [0n, (pfx + "alien_ext_bytes_revoke")],
    [7n, "rt_lib_ext_bytes_revoke"],
    [0n, (pfx + "alien_ext_bytes_force_revoke_tag")],
    [7n, "rt_lib_ext_bytes_force_revoke_tag"],
    [0n, (pfx + "alien_ext_bytes_force_revoke_thread")],
    [7n, "rt_lib_ext_bytes_force_revoke_thread"]
  ];
}

/** Emit the 5 core C-ABI library lifecycle wrappers (plus 13 R2 ext-bytes wrappers when `eb-p`), `rt_lib_enter`, and `rt_lib_run_init_on_tc`. */
export function xaBeX64EmitLibLifecycleWrappersOpt(libPfx: unknown, ebP: unknown): unknown {
  const pfx = (stringp(libPfx) ? libPfx : "");
  return xaAppendFast(
    (al_truthy(ebP) ? xaBeX64EmitEbLifecycleWrappers(pfx) : null),
    [
      [0n, (pfx + "alien_abi_version")],
      [4n, 0n, 1n],
      [21n],
      [0n, (pfx + "alien_lib_init")],
      [7n, "rt_lib_init"],
      [0n, (pfx + "alien_lib_thread_detach")],
      [7n, "rt_lib_thread_detach"],
      [0n, (pfx + "alien_lib_thread_trim")],
      [7n, "rt_lib_thread_trim"],
      [0n, (pfx + "alien_lib_shutdown")],
      [7n, "rt_lib_shutdown"],
      [0n, (pfx + "alien_last_error")],
      [7n, "rt_lib_last_error"],
      [0n, "rt_lib_enter"],
      [12n, 4n, 8n],
      [16n, 0n, "rt_lib_init_state"],
      [10n, 0n, 1n],
      [5n, "ne", ".Lrt_lib_enter_slow"],
      [16n, 7n, "rt_lib_tc_key"],
      [9n, "pthread_getspecific"],
      [28n, 0n, 0n],
      [5n, "e", ".Lrt_lib_enter_slow"],
      [0n, ".Lrt_lib_enter_got"],
      [16n, 11n, "rt_has_fsgsbase"],
      [28n, 11n, 11n],
      [5n, "e", ".Lrt_lib_enter_prctl"],
      [177n, 2n],
      [22n, 0n, 2n],
      [5n, "e", ".Lrt_lib_enter_gs_done"],
      [178n, 0n],
      [0n, ".Lrt_lib_enter_gs_done"],
      [11n, 4n, 8n],
      [21n],
      [0n, ".Lrt_lib_enter_slow"],
      [9n, "rt_lib_attach_tc_slow"],
      [28n, 0n, 0n],
      [5n, "ne", ".Lrt_lib_enter_got"],
      [163n, 2n, 2n],
      [11n, 4n, 8n],
      [21n],
      [0n, ".Lrt_lib_enter_prctl"],
      [1n, 8n, 0n],
      [12n, 4n, 16n],
      [4n, 0n, 158n],
      [4n, 7n, 4100n],
      [1n, 6n, 4n],
      [53n],
      [2n, 2n, 4n, 0n],
      [22n, 8n, 2n],
      [5n, "e", ".Lrt_lib_enter_prdone"],
      [4n, 0n, 158n],
      [4n, 7n, 4097n],
      [1n, 6n, 8n],
      [53n],
      [2n, 2n, 4n, 0n],
      [0n, ".Lrt_lib_enter_prdone"],
      [1n, 0n, 8n],
      [11n, 4n, 24n],
      [21n],
      [0n, "rt_lib_run_init_on_tc"],
      [18n, 3n],
      [18n, 5n],
      [18n, 12n],
      [18n, 13n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 24n],
      [3n, 4n, 8n, 7n],
      [16n, 11n, "rt_has_fsgsbase"],
      [10n, 11n, 0n],
      [5n, "e", ".Lrt_init_gs_prctl"],
      [177n, 2n],
      [3n, 4n, 0n, 2n],
      [178n, 7n],
      [7n, ".Lrt_init_gs_done"],
      [0n, ".Lrt_init_gs_prctl"],
      [4n, 0n, 158n],
      [4n, 7n, 4100n],
      [1n, 6n, 4n],
      [53n],
      [4n, 0n, 158n],
      [4n, 7n, 4097n],
      [2n, 6n, 4n, 8n],
      [53n],
      [0n, ".Lrt_init_gs_done"],
      [2n, 2n, 4n, 0n],
      [71n, 70032n, 2n],
      [70n, 12n, 70016n],
      [70n, 13n, 70024n],
      [4n, 3n, 7n],
      [4n, 14n, 7n],
      [4n, 15n, 7n],
      [1n, 10n, 4n],
      [20n, 0n],
      [1n, 5n, 4n],
      [20n, 0n],
      [12n, 4n, 16n],
      [3n, 5n, -16n, 10n],
      [71n, 344n, 5n],
      [71n, 352n, 4n],
      [15n, 11n, ".Lrt_init_catch"],
      [71n, 360n, 11n],
      [150n, 320n, 3n],
      [9n, "rt_lib_init_globals_on_tc"],
      [71n, 70016n, 12n],
      [71n, 70024n, 13n],
      [2n, 10n, 5n, -16n],
      [1n, 4n, 10n],
      [4n, 3n, 0n],
      [7n, ".Lrt_init_restore_gs"],
      [0n, ".Lrt_init_catch"],
      [4n, 3n, 7n],
      [4n, 14n, 7n],
      [4n, 15n, 7n],
      [1n, 7n, 0n],
      [9n, "rt_ffi_set_last_err_val"],
      [4n, 7n, 0n],
      [9n, "rt_ffi_cleanup_unwind"],
      [71n, 70016n, 12n],
      [71n, 70024n, 13n],
      [2n, 10n, 5n, -16n],
      [1n, 4n, 10n],
      [4n, 3n, -1n],
      [0n, ".Lrt_init_restore_gs"],
      [2n, 6n, 4n, 0n],
      [16n, 11n, "rt_has_fsgsbase"],
      [10n, 11n, 0n],
      [5n, "e", ".Lrt_init_rs_prctl"],
      [178n, 6n],
      [7n, ".Lrt_init_done"],
      [0n, ".Lrt_init_rs_prctl"],
      [4n, 0n, 158n],
      [4n, 7n, 4097n],
      [53n],
      [0n, ".Lrt_init_done"],
      [1n, 0n, 3n],
      [11n, 4n, 24n],
      [19n, 15n],
      [19n, 14n],
      [19n, 13n],
      [19n, 12n],
      [19n, 5n],
      [19n, 3n],
      [21n]
    ]
  );
}

/** Compatibility wrapper emitting all 18 x86-64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes). */
export function xaBeX64EmitLibLifecycleWrappers(libPfx: unknown): unknown {
  return xaBeX64EmitLibLifecycleWrappersOpt(libPfx, true);
}

/** Link a newly started standalone pthread's TC (`rbx`) into `rt_sa_thr_head` under `rt_sa_thr_lock`. */
// local
function xaBeX64PthreadSaLinkIr(): unknown {
  return [
    [3n, 3n, 70088n, 4n],
    [15n, 11n, "rt_sa_thr_lock"],
    [0n, ".Lrt_thr_sa_lk1"],
    [4n, 0n, 1n],
    [73n, 11n, 0n, 0n],
    [28n, 0n, 0n],
    [5n, "e", ".Lrt_thr_sa_in"],
    [75n],
    [7n, ".Lrt_thr_sa_lk1"],
    [0n, ".Lrt_thr_sa_in"],
    [16n, 10n, "rt_sa_thr_head"],
    [3n, 3n, 70096n, 10n],
    [142n, 3n, 70104n, 0n],
    [28n, 10n, 10n],
    [5n, "e", ".Lrt_thr_sa_h1"],
    [3n, 10n, 70104n, 3n],
    [0n, ".Lrt_thr_sa_h1"],
    [17n, "rt_sa_thr_head", 3n],
    [142n, 11n, 0n, 0n]
  ];
}

/** Unlink an exiting standalone pthread's TC (`rbx`) from `rt_sa_thr_head` under `rt_sa_thr_lock`. */
// local
function xaBeX64PthreadSaUnlinkIr(): unknown {
  return [
    [15n, 11n, "rt_sa_thr_lock"],
    [0n, ".Lrt_thr_sa_lk2"],
    [4n, 0n, 1n],
    [73n, 11n, 0n, 0n],
    [28n, 0n, 0n],
    [5n, "e", ".Lrt_thr_sa_out"],
    [75n],
    [7n, ".Lrt_thr_sa_lk2"],
    [0n, ".Lrt_thr_sa_out"],
    [2n, 10n, 3n, 70104n],
    [2n, 9n, 3n, 70096n],
    [28n, 10n, 10n],
    [5n, "e", ".Lrt_thr_sa_unh"],
    [3n, 10n, 70096n, 9n],
    [7n, ".Lrt_thr_sa_unn"],
    [0n, ".Lrt_thr_sa_unh"],
    [17n, "rt_sa_thr_head", 9n],
    [0n, ".Lrt_thr_sa_unn"],
    [28n, 9n, 9n],
    [5n, "e", ".Lrt_thr_sa_done"],
    [3n, 9n, 70104n, 10n],
    [0n, ".Lrt_thr_sa_done"],
    [142n, 3n, 70096n, 0n],
    [142n, 3n, 70104n, 0n],
    [142n, 11n, 0n, 0n]
  ];
}

/**
 * Emit SysV x86-64 pthread start trampoline (`rt_thr_pthread_start(void *desc)`), registering/unlinking the thread in
 * `rt_sa_thr_head` when `sa-p` (standalone object with export-c/ffi-callback) so standalone `rt_lib_enter` finds actors.
 */
export function xaBeX64EmitPthreadStartTramp(saP: unknown): unknown {
  return xaAppendFast(
    [
      [0n, "rt_thr_pthread_start"],
      [18n, 3n],
      [18n, 5n],
      [18n, 12n],
      [18n, 13n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 24n],
      [3n, 4n, 8n, 7n],
      [2n, 3n, 7n, 16n],
      [3n, 3n, 0n, 3n],
      [2n, 0n, 7n, 24n],
      [3n, 3n, 70032n, 0n],
      [16n, 11n, "rt_has_fsgsbase"],
      [10n, 11n, 0n],
      [5n, "e", ".Lrt_thr_start_prctl"],
      [178n, 3n],
      [7n, ".Lrt_thr_start_gs"],
      [0n, ".Lrt_thr_start_prctl"],
      [4n, 0n, 158n],
      [4n, 7n, 4097n],
      [1n, 6n, 3n],
      [53n],
      [0n, ".Lrt_thr_start_gs"],
      [70n, 12n, 16n],
      [70n, 13n, 24n],
      [70n, 0n, 504n],
      [10n, 0n, 0n],
      [5n, "ne", ".Lrt_thr_start_slok"],
      [1n, 0n, 4n],
      [12n, 0n, 262144n],
      [71n, 504n, 0n],
      [0n, ".Lrt_thr_start_slok"]
    ],
    xaAppendFast(
      (al_truthy(saP) ? xaBeX64PthreadSaLinkIr() : null),
      xaAppendFast(
        [
          [2n, 10n, 4n, 8n],
          [2n, 0n, 10n, 0n],
          [2n, 7n, 10n, 8n],
          [4n, 5n, 0n],
          [4n, 3n, 7n],
          [4n, 14n, 7n],
          [4n, 15n, 7n],
          [59n, 0n],
          [70n, 3n, 0n]
        ],
        xaAppendFast(
          (al_truthy(saP) ? xaBeX64PthreadSaUnlinkIr() : null),
          [
            [2n, 6n, 3n, 70032n],
            [16n, 11n, "rt_has_fsgsbase"],
            [10n, 11n, 0n],
            [5n, "e", ".Lrt_thr_end_prctl"],
            [178n, 6n],
            [7n, ".Lrt_thr_end_gs"],
            [0n, ".Lrt_thr_end_prctl"],
            [4n, 0n, 158n],
            [4n, 7n, 4097n],
            [53n],
            [0n, ".Lrt_thr_end_gs"],
            [11n, 4n, 24n],
            [19n, 15n],
            [19n, 14n],
            [19n, 13n],
            [19n, 12n],
            [19n, 5n],
            [19n, 3n],
            [163n, 0n, 0n],
            [21n]
          ]
        )
      )
    )
  );
}

/**
 * Emit Linux tc-r15 pthread start trampoline (`rt_thr_pthread_start(void *desc)`): pins r15=tc with zero %gs,
 * rdgsbase, wrgsbase, or arch_prctl touches and never scrubs r15=7.
 */
export function xaBeX64EmitPthreadStartTrampR15(saP: unknown): unknown {
  return xaAppendFast(
    [
      [0n, "rt_thr_pthread_start"],
      [18n, 3n],
      [18n, 5n],
      [18n, 12n],
      [18n, 13n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 24n],
      [3n, 4n, 8n, 7n],
      [2n, 15n, 7n, 16n],
      [3n, 15n, 0n, 15n],
      [2n, 0n, 7n, 24n],
      [3n, 15n, 70032n, 0n],
      [70n, 12n, 16n],
      [70n, 13n, 24n],
      [70n, 0n, 504n],
      [10n, 0n, 0n],
      [5n, "ne", ".Lrt_thr_start_slok"],
      [1n, 0n, 4n],
      [12n, 0n, 262144n],
      [71n, 504n, 0n],
      [0n, ".Lrt_thr_start_slok"]
    ],
    xaAppendFast(
      (al_truthy(saP) ? cons([1n, 3n, 15n], xaBeX64PthreadSaLinkIr()) : null),
      xaAppendFast(
        [
          [2n, 10n, 4n, 8n],
          [2n, 0n, 10n, 0n],
          [2n, 7n, 10n, 8n],
          [4n, 5n, 0n],
          [4n, 3n, 7n],
          [4n, 14n, 7n],
          [59n, 0n]
        ],
        xaAppendFast(
          (al_truthy(saP) ? cons([1n, 3n, 15n], xaBeX64PthreadSaUnlinkIr()) : null),
          [
            [11n, 4n, 24n],
            [19n, 15n],
            [19n, 14n],
            [19n, 13n],
            [19n, 12n],
            [19n, 5n],
            [19n, 3n],
            [163n, 0n, 0n],
            [21n]
          ]
        )
      )
    )
  );
}

/** Emit tc-r15 internal `rt_lib_run_init_on_tc(rdi=tc) -> 0/-1` (shared by POSIX tc-r15 and Win64). */
export function xaBeX64EmitTcR15RunInit(): unknown {
  return [
    [0n, "rt_lib_run_init_on_tc"],
    [18n, 3n],
    [18n, 5n],
    [18n, 12n],
    [18n, 13n],
    [18n, 14n],
    [18n, 15n],
    [12n, 4n, 8n],
    [1n, 5n, 4n],
    [1n, 15n, 7n],
    [70n, 12n, 70016n],
    [70n, 13n, 70024n],
    [4n, 3n, 7n],
    [4n, 14n, 7n],
    [1n, 10n, 4n],
    [4n, 11n, 0n],
    [3n, 4n, 0n, 11n],
    [20n, 0n],
    [12n, 4n, 24n],
    [3n, 5n, -16n, 10n],
    [71n, 344n, 5n],
    [71n, 352n, 4n],
    [15n, 11n, ".Lrt_init_catch"],
    [71n, 360n, 11n],
    [150n, 320n, 3n],
    [9n, "rt_lib_init_globals_on_tc"],
    [71n, 70016n, 12n],
    [71n, 70024n, 13n],
    [2n, 10n, 5n, -16n],
    [1n, 4n, 10n],
    [4n, 0n, 0n],
    [7n, ".Lrt_init_done"],
    [0n, ".Lrt_init_catch"],
    [4n, 3n, 7n],
    [4n, 14n, 7n],
    [1n, 7n, 0n],
    [9n, "rt_ffi_set_last_err_val"],
    [4n, 7n, 0n],
    [9n, "rt_ffi_cleanup_unwind"],
    [71n, 70016n, 12n],
    [71n, 70024n, 13n],
    [2n, 10n, 5n, -16n],
    [1n, 4n, 10n],
    [4n, 0n, -1n],
    [0n, ".Lrt_init_done"],
    [11n, 4n, 8n],
    [19n, 15n],
    [19n, 14n],
    [19n, 13n],
    [19n, 12n],
    [19n, 5n],
    [19n, 3n],
    [21n]
  ];
}

/**
 * Emit POSIX tc-r15 internal `rt_lib_enter` (inline rt_lib_init_state==1 -> pthread_getspecific fast path,
 * tail-jumping to rt_lib_attach_tc_slow on miss; zero %gs/FSGSBASE/arch_prctl) and `rt_lib_run_init_on_tc`.
 */
export function xaBeX64EmitPosixR15LibHelpers(): unknown {
  return xaAppendFast(
    [
      [0n, "rt_lib_enter"],
      [12n, 4n, 8n],
      [16n, 0n, "rt_lib_init_state"],
      [10n, 0n, 1n],
      [5n, "ne", ".Lrt_lib_enter_slow"],
      [16n, 7n, "rt_lib_tc_key"],
      [9n, "pthread_getspecific"],
      [28n, 0n, 0n],
      [5n, "e", ".Lrt_lib_enter_slow"],
      [11n, 4n, 8n],
      [21n],
      [0n, ".Lrt_lib_enter_slow"],
      [11n, 4n, 8n],
      [7n, "rt_lib_attach_tc_slow"]
    ],
    xaBeX64EmitTcR15RunInit()
  );
}

/**
 * Emit Win64 COFF internal `rt_lib_enter` (inline rt_lib_init_state==1 -> TlsGetValue(rcx) with 32B shadow space
 * + 8B alignment, tail-jumping to rt_lib_attach_tc_slow on miss; called inside GetLastError/SetLastError) and
 * `rt_lib_run_init_on_tc`.
 */
export function xaBeX64EmitWin64LibHelpers(): unknown {
  return xaAppendFast(
    [
      [0n, "rt_lib_enter"],
      [12n, 4n, 40n],
      [16n, 0n, "rt_lib_init_state"],
      [10n, 0n, 1n],
      [5n, "ne", ".Lrt_lib_enter_slow"],
      [16n, 1n, "rt_lib_tc_key"],
      [9n, "TlsGetValue"],
      [28n, 0n, 0n],
      [5n, "e", ".Lrt_lib_enter_slow"],
      [11n, 4n, 40n],
      [21n],
      [0n, ".Lrt_lib_enter_slow"],
      [11n, 4n, 40n],
      [7n, "rt_lib_attach_tc_slow"]
    ],
    xaBeX64EmitTcR15RunInit()
  );
}

/**
 * Emit SysV standalone `rt_lib_enter` stub: checks the main-thread stack anchor (`rt_sa_main_tc`/`rt_sa_main_sp_hi`)
 * lock-free and falls back to live spawned threads in `rt_sa_thr_head` under `rt_sa_thr_lock`, returning `old_gs` in
 * `rdx` and installing `gs: = tc` when needed (failing closed with 0 on foreign pthreads and before `main`).
 */
export function xaBeX64StandaloneCbEnterSysvIr(): unknown {
  return [
    [0n, "rt_lib_enter"],
    [16n, 0n, "rt_sa_main_tc"],
    [10n, 0n, 0n],
    [5n, "e", ".Lrt_sa_enter_fail"],
    [16n, 1n, "rt_sa_main_sp_hi"],
    [22n, 4n, 1n],
    [5n, "ae", ".Lrt_sa_enter_thr"],
    [2n, 1n, 0n, 504n],
    [12n, 1n, 65536n],
    [5n, "b", ".Lrt_sa_enter_ok"],
    [22n, 4n, 1n],
    [5n, "ae", ".Lrt_sa_enter_ok"],
    [0n, ".Lrt_sa_enter_thr"],
    [16n, 0n, "rt_sa_thr_head"],
    [28n, 0n, 0n],
    [5n, "e", ".Lrt_sa_enter_fail"],
    [15n, 11n, "rt_sa_thr_lock"],
    [0n, ".Lrt_sa_enter_lk"],
    [4n, 1n, 1n],
    [73n, 11n, 0n, 1n],
    [28n, 1n, 1n],
    [5n, "e", ".Lrt_sa_enter_scan"],
    [75n],
    [7n, ".Lrt_sa_enter_lk"],
    [0n, ".Lrt_sa_enter_scan"],
    [16n, 0n, "rt_sa_thr_head"],
    [0n, ".Lrt_sa_enter_lp"],
    [28n, 0n, 0n],
    [5n, "e", ".Lrt_sa_enter_unlk_fail"],
    [2n, 1n, 0n, 70088n],
    [22n, 4n, 1n],
    [5n, "ae", ".Lrt_sa_enter_nxt"],
    [2n, 1n, 0n, 504n],
    [12n, 1n, 65536n],
    [5n, "b", ".Lrt_sa_enter_found"],
    [22n, 4n, 1n],
    [5n, "ae", ".Lrt_sa_enter_found"],
    [0n, ".Lrt_sa_enter_nxt"],
    [2n, 0n, 0n, 70096n],
    [7n, ".Lrt_sa_enter_lp"],
    [0n, ".Lrt_sa_enter_found"],
    [142n, 11n, 0n, 0n],
    [0n, ".Lrt_sa_enter_ok"],
    [16n, 11n, "rt_has_fsgsbase"],
    [10n, 11n, 0n],
    [5n, "e", ".Lrt_sa_enter_prctl"],
    [177n, 2n],
    [22n, 2n, 0n],
    [5n, "e", ".Lrt_sa_enter_ret"],
    [178n, 0n],
    [0n, ".Lrt_sa_enter_ret"],
    [21n],
    [0n, ".Lrt_sa_enter_prctl"],
    [1n, 8n, 0n],
    [12n, 4n, 16n],
    [4n, 0n, 158n],
    [4n, 7n, 4100n],
    [1n, 6n, 4n],
    [53n],
    [2n, 2n, 4n, 0n],
    [22n, 2n, 8n],
    [5n, "e", ".Lrt_sa_enter_prdone"],
    [4n, 0n, 158n],
    [4n, 7n, 4097n],
    [1n, 6n, 8n],
    [53n],
    [2n, 2n, 4n, 0n],
    [0n, ".Lrt_sa_enter_prdone"],
    [1n, 0n, 8n],
    [11n, 4n, 16n],
    [21n],
    [0n, ".Lrt_sa_enter_unlk_fail"],
    [142n, 11n, 0n, 0n],
    [0n, ".Lrt_sa_enter_fail"],
    [163n, 0n, 0n],
    [163n, 2n, 2n],
    [21n]
  ];
}

/** Emit tc-r15/Win64 standalone `rt_lib_enter` stub checking the registered main-thread stack range lock-free. */
export function xaBeX64StandaloneCbEnterTcr15Ir(): unknown {
  return [
    [0n, "rt_lib_enter"],
    [16n, 0n, "rt_sa_main_tc"],
    [10n, 0n, 0n],
    [5n, "e", ".Lrt_sa_enter_fail"],
    [16n, 1n, "rt_sa_main_sp_hi"],
    [22n, 4n, 1n],
    [5n, "ae", ".Lrt_sa_enter_fail"],
    [2n, 1n, 0n, 504n],
    [12n, 1n, 65536n],
    [5n, "b", ".Lrt_sa_enter_ok"],
    [22n, 4n, 1n],
    [5n, "b", ".Lrt_sa_enter_fail"],
    [0n, ".Lrt_sa_enter_ok"],
    [21n],
    [0n, ".Lrt_sa_enter_fail"],
    [4n, 0n, 0n],
    [21n]
  ];
}

/** Return the x86-64 IR instructions that store the main TC (`r15` under tc-r15/Win64, else `gs:[0]`) and main rsp. */
export function xaBeX64SaAnchorIns(tcR15P: unknown): unknown {
  if (al_truthy(tcR15P)) {
    return [[17n, "rt_sa_main_tc", 15n], [17n, "rt_sa_main_sp_hi", 4n]];
  } else {
    return [[70n, 0n, 0n], [17n, "rt_sa_main_tc", 0n], [17n, "rt_sa_main_sp_hi", 4n]];
  }
}

/** Emit C-ABI main(argc, argv) wrapper for x86-64-linux --out-obj standalone (non---lib) executables. */
export function xaBeX64EmitX64CMain(entryFnLbl: unknown, nurseryBytes: unknown): unknown {
  const a0 = [
    [0n, "main"],
    [18n, 3n],
    [18n, 5n],
    [18n, 12n],
    [18n, 13n],
    [18n, 14n],
    [18n, 15n],
    [12n, 4n, 40n],
    [3n, 4n, 0n, 7n],
    [3n, 4n, 8n, 6n],
    [9n, "rt_pal_init_fsgsbase"],
    [4n, 7n, 131072n],
    [9n, "rt_pal_mmap_anon_raw"],
    [10n, 0n, 0n],
    [5n, "le", ".Lx64_cmain_fail"],
    [3n, 4n, 24n, 0n],
    [3n, 0n, 0n, 0n],
    [16n, 11n, "rt_has_fsgsbase"],
    [10n, 11n, 0n],
    [5n, "e", ".Lx64_cmain_prctl"],
    [177n, 2n],
    [3n, 4n, 16n, 2n],
    [178n, 0n],
    [7n, ".Lx64_cmain_gs_ok"],
    [0n, ".Lx64_cmain_prctl"],
    [4n, 0n, 158n],
    [4n, 7n, 4100n],
    [1n, 6n, 4n],
    [11n, 6n, 16n],
    [53n],
    [4n, 0n, 158n],
    [4n, 7n, 4097n],
    [2n, 6n, 4n, 24n],
    [53n],
    [0n, ".Lx64_cmain_gs_ok"],
    [2n, 2n, 4n, 16n],
    [71n, 70032n, 2n],
    [1n, 0n, 4n],
    [12n, 0n, 6291456n],
    [71n, 504n, 0n],
    [2n, 7n, 4n, 0n],
    [2n, 6n, 4n, 8n],
    [4n, 2n, nurseryBytes],
    [9n, "rt_init_main_tc"],
    [70n, 12n, 70016n],
    [70n, 13n, 70024n],
    [4n, 3n, 7n],
    [4n, 14n, 7n],
    [4n, 15n, 7n],
    [20n, 0n],
    [1n, 5n, 4n],
    [20n, 0n],
    [9n, "xa_init_program"]
  ];
  const a1 = (
    (stringp(entryFnLbl) && (al_len(entryFnLbl) > 0n))
      ? xaAppendFast(a0, [[9n, "rt_freeze_const_globals"], [9n, entryFnLbl]])
      : xaAppendFast(a0, [[163n, 0n, 0n]])
  );
  const a2 = [
    [1n, 11n, 0n],
    [31n, 11n, 7n],
    [10n, 11n, 0n],
    [5n, "ne", ".Lx64_cmain_zret"],
    [36n, 0n, 3n],
    [7n, ".Lx64_cmain_ret"],
    [0n, ".Lx64_cmain_zret"],
    [163n, 0n, 0n],
    [0n, ".Lx64_cmain_ret"],
    [1n, 3n, 0n],
    [11n, 4n, 16n],
    [2n, 6n, 4n, 16n],
    [16n, 11n, "rt_has_fsgsbase"],
    [10n, 11n, 0n],
    [5n, "e", ".Lx64_cmain_rs_prctl"],
    [178n, 6n],
    [7n, ".Lx64_cmain_done"],
    [0n, ".Lx64_cmain_rs_prctl"],
    [4n, 0n, 158n],
    [4n, 7n, 4097n],
    [53n],
    [0n, ".Lx64_cmain_done"],
    [1n, 0n, 3n],
    [11n, 4n, 40n],
    [19n, 15n],
    [19n, 14n],
    [19n, 13n],
    [19n, 12n],
    [19n, 5n],
    [19n, 3n],
    [21n],
    [0n, ".Lx64_cmain_fail"],
    [4n, 0n, 1n],
    [11n, 4n, 40n],
    [19n, 15n],
    [19n, 14n],
    [19n, 13n],
    [19n, 12n],
    [19n, 5n],
    [19n, 3n],
    [21n]
  ];
  return xaAppendFast(a1, a2);
}

/** Compile one AIR-L function to x86-64 IR with explicit RA target, target descriptor td, nogc set, and no-heap-regs context. */
export function xaBeX64CompileFnTdNhr(fn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, raTgt: unknown, td: unknown, nogcFns: unknown, nhrCtx: unknown): unknown {
  const wideSite = xaBeX64WideAbiSite(fn);
  if ((wideSite === null)) {
    return xaBeX64CompileFnRaSvTdNhr(
      fn,
      fnLblMap,
      dataMap,
      cmod,
      fastRaP,
      checkP,
      raTgt,
      null,
      td,
      nogcFns,
      nhrCtx
    );
  } else {
    return xaAirErr(("x64 SIMD: 256-bit vector crosses a function boundary as " + (wideSite + (" in " + al_str(xaAirFnName(fn))))));
  }
}

/** Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td. */
export function xaBeX64CompileFnTdNogc(fn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, raTgt: unknown, td: unknown, nogcFns: unknown): unknown {
  return xaBeX64CompileFnTdNhr(fn, fnLblMap, dataMap, cmod, fastRaP, checkP, raTgt, td, nogcFns, sym("local"));
}

/** Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td. */
export function xaBeX64CompileFnTd(fn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, raTgt: unknown, td: unknown): unknown {
  return xaBeX64CompileFnTdNogc(fn, fnLblMap, dataMap, cmod, fastRaP, checkP, raTgt, td, null);
}

/** Extract FFI type string from a parameter entry (supporting (name . ty), (name ty), or bare ty). */
export function xaBeX64ParamFty(p: unknown): unknown {
  if ((!pairp(p))) {
    return al_str(p);
  } else if (pairp(tail(p))) {
    return al_str(head(tail(p)));
  } else {
    return al_str(tail(p));
  }
}

/**
 * Emit SysV FFI v2 argument marshaling (0..16 params: GPR 0..5 at [r10+gi*8], FPR 0..7 at [r10+48+fi*8],
 * stack at [r10+208+so]), inlining the 61-bit/60-bit fixnum fast path for i64/int/u64/c-ptr arguments.
 */
export function xaBeX64TrampMarshalArgsSysv(params: unknown, idx: unknown, gi: unknown, fi: unknown, so: unknown, outerOff: unknown, cSym: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const fty = xaBeX64ParamFty(head(params));
    const gcOff = al_wrap((-16n - al_wrap((idx * 8n))));
    const isFp = (al_equal(fty, "f64") || al_equal(fty, "f32"));
    const inStack = (al_truthy(isFp) ? al_bool((fi >= 8n)) : al_bool((gi >= 6n)));
    const srcOff = (al_truthy(inStack) ? al_wrap((208n + so)) : (al_truthy(isFp) ? al_wrap((48n + al_wrap((fi * 8n)))) : al_wrap((gi * 8n))));
    const ngi = ((al_truthy(isFp) || al_truthy(inStack)) ? gi : al_wrap((gi + 1n)));
    const nfi = (((!al_truthy(isFp)) || al_truthy(inStack)) ? fi : al_wrap((fi + 1n)));
    const nso = (al_truthy(inStack) ? al_wrap((so + 8n)) : so);
    const a0 = cons([2n, 10n, 5n, outerOff], acc);
    if ((al_equal(fty, "i64") || al_equal(fty, "int"))) {
      const lDn = (".Ltramp_ai64_" + (cSym + ("_" + al_str(idx))));
      const __th_1 = a0;
      const __th_2 = cons([2n, 7n, 10n, srcOff], __th_1);
      const __th_3 = cons([1n, 0n, 7n], __th_2);
      const __th_4 = cons([34n, 0n, 3n], __th_3);
      const __th_5 = cons([1n, 11n, 0n], __th_4);
      const __th_6 = cons([36n, 11n, 3n], __th_5);
      const __th_7 = cons([22n, 7n, 11n], __th_6);
      const __th_8 = cons([5n, "e", lDn], __th_7);
      const __th_9 = cons([9n, "rt_ffi_i64_to_val"], __th_8);
      const __th_10 = cons([0n, lDn], __th_9);
      const __th_11 = cons([3n, 5n, gcOff, 0n], __th_10);
      return xaBeX64TrampMarshalArgsSysv(tail(params), al_wrap((idx + 1n)), ngi, nfi, nso, outerOff, cSym, __th_11);
    } else if ((al_equal(fty, "u64") || al_equal(fty, "c-ptr"))) {
      const lDn = (".Ltramp_au64_" + (cSym + ("_" + al_str(idx))));
      const __th_1 = a0;
      const __th_2 = cons([2n, 7n, 10n, srcOff], __th_1);
      const __th_3 = cons([1n, 11n, 7n], __th_2);
      const __th_4 = cons([35n, 11n, 60n], __th_3);
      const __th_5 = cons([1n, 0n, 7n], __th_4);
      const __th_6 = cons([34n, 0n, 3n], __th_5);
      const __th_7 = cons([28n, 11n, 11n], __th_6);
      const __th_8 = cons([5n, "e", lDn], __th_7);
      const __th_9 = cons([9n, "rt_ffi_u64_to_val"], __th_8);
      const __th_10 = cons([0n, lDn], __th_9);
      const __th_11 = cons([3n, 5n, gcOff, 0n], __th_10);
      return xaBeX64TrampMarshalArgsSysv(tail(params), al_wrap((idx + 1n)), ngi, nfi, nso, outerOff, cSym, __th_11);
    } else if (al_equal(fty, "i32")) {
      const __th_1 = a0;
      const __th_2 = cons([2n, 0n, 10n, srcOff], __th_1);
      const __th_3 = cons([145n, 32n, 0n, 0n], __th_2);
      const __th_4 = cons([34n, 0n, 3n], __th_3);
      const __th_5 = cons([3n, 5n, gcOff, 0n], __th_4);
      return xaBeX64TrampMarshalArgsSysv(tail(params), al_wrap((idx + 1n)), ngi, nfi, nso, outerOff, cSym, __th_5);
    } else if (al_equal(fty, "u32")) {
      const __th_1 = a0;
      const __th_2 = cons([2n, 0n, 10n, srcOff], __th_1);
      const __th_3 = cons([56n, 0n, 0n], __th_2);
      const __th_4 = cons([34n, 0n, 3n], __th_3);
      const __th_5 = cons([3n, 5n, gcOff, 0n], __th_4);
      return xaBeX64TrampMarshalArgsSysv(tail(params), al_wrap((idx + 1n)), ngi, nfi, nso, outerOff, cSym, __th_5);
    } else if (al_equal(fty, "bool")) {
      const __th_1 = a0;
      const __th_2 = cons([38n, 0n, 10n, srcOff], __th_1);
      const __th_3 = cons([141n, 0n], __th_2);
      const __th_4 = cons([10n, 0n, 0n], __th_3);
      const __th_5 = cons([4n, 11n, 7n], __th_4);
      const __th_6 = cons([16n, 10n, "rt_val_t"], __th_5);
      const __th_7 = cons([76n, "ne", 11n, 10n], __th_6);
      const __th_8 = cons([3n, 5n, gcOff, 11n], __th_7);
      return xaBeX64TrampMarshalArgsSysv(tail(params), al_wrap((idx + 1n)), ngi, nfi, nso, outerOff, cSym, __th_8);
    } else if (al_equal(fty, "f64")) {
      const __th_1 = a0;
      const __th_2 = cons([95n, 0n, 10n, srcOff], __th_1);
      const __th_3 = cons([9n, "rt_ffi_box_f64"], __th_2);
      const __th_4 = cons([3n, 5n, gcOff, 0n], __th_3);
      return xaBeX64TrampMarshalArgsSysv(tail(params), al_wrap((idx + 1n)), ngi, nfi, nso, outerOff, cSym, __th_4);
    } else if (al_equal(fty, "f32")) {
      const __th_1 = a0;
      const __th_2 = cons([114n, 0n, 10n, srcOff], __th_1);
      const __th_3 = cons([116n, 0n, 0n], __th_2);
      const __th_4 = cons([9n, "rt_ffi_box_f64"], __th_3);
      const __th_5 = cons([3n, 5n, gcOff, 0n], __th_4);
      return xaBeX64TrampMarshalArgsSysv(tail(params), al_wrap((idx + 1n)), ngi, nfi, nso, outerOff, cSym, __th_5);
    } else if (al_equal(fty, "c-str")) {
      const __th_1 = a0;
      const __th_2 = cons([2n, 7n, 10n, srcOff], __th_1);
      const __th_3 = cons([9n, "rt_ffi_cstr_to_val"], __th_2);
      const __th_4 = cons([3n, 5n, gcOff, 0n], __th_3);
      return xaBeX64TrampMarshalArgsSysv(tail(params), al_wrap((idx + 1n)), ngi, nfi, nso, outerOff, cSym, __th_4);
    } else if ((al_equal(fty, "c-bytes") || al_equal(fty, "c-mut-bytes"))) {
      const lenInStk = al_bool((ngi >= 6n));
      const lenOff = (al_truthy(lenInStk) ? al_wrap((208n + nso)) : al_wrap((ngi * 8n)));
      const ngi2 = (al_truthy(lenInStk) ? ngi : al_wrap((ngi + 1n)));
      const nso2 = (al_truthy(lenInStk) ? al_wrap((nso + 8n)) : nso);
      const rtFn = (al_equal(fty, "c-mut-bytes") ? "rt_ffi_cmutbytes_to_val" : "rt_ffi_cbytes_to_val");
      const __th_1 = a0;
      const __th_2 = cons([2n, 7n, 10n, srcOff], __th_1);
      const __th_3 = cons([2n, 6n, 10n, lenOff], __th_2);
      const __th_4 = cons([9n, rtFn], __th_3);
      const __th_5 = cons([3n, 5n, gcOff, 0n], __th_4);
      return xaBeX64TrampMarshalArgsSysv(tail(params), al_wrap((idx + 1n)), ngi2, nfi, nso2, outerOff, cSym, __th_5);
    } else {
      throw new Error(("xa-be-x64-emit-export-c-tramp: unsupported FFI param type: " + fty));
    }
  }
}

/** Compute Win64 trampoline saved-arg / stack-arg offset from outer_c_rsp for positional slot `slot`. */
// local
function xaBeX64Win64SlotOff(slot: unknown, isFp: unknown): unknown {
  if ((slot < 4n)) {
    return al_wrap(((al_truthy(isFp) ? 224n : 192n) + al_wrap((slot * 8n))));
  } else {
    return al_wrap((368n + al_wrap((al_wrap((slot - 4n)) * 8n))));
  }
}

/** Emit Win64 FFI v2 argument marshaling tracking positional `slot` separately from GC slot `idx` (`c-bytes` uses 2 slots). */
// local
function xaBeX64TrampMarshalArgsWin64At(params: unknown, idx: unknown, slot: unknown, outerOff: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const fty = xaBeX64ParamFty(head(params));
    const gcOff = al_wrap((-16n - al_wrap((idx * 8n))));
    const isFp = (al_equal(fty, "f64") || al_equal(fty, "f32"));
    const srcOff = xaBeX64Win64SlotOff(slot, isFp);
    const a0 = cons([2n, 10n, 5n, outerOff], acc);
    if ((al_equal(fty, "i64") || al_equal(fty, "int"))) {
      const __th_1 = a0;
      const __th_2 = cons([2n, 7n, 10n, srcOff], __th_1);
      const __th_3 = cons([9n, "rt_ffi_i64_to_val"], __th_2);
      const __th_4 = cons([3n, 5n, gcOff, 0n], __th_3);
      return xaBeX64TrampMarshalArgsWin64At(tail(params), al_wrap((idx + 1n)), al_wrap((slot + 1n)), outerOff, __th_4);
    } else if ((al_equal(fty, "u64") || al_equal(fty, "c-ptr"))) {
      const __th_1 = a0;
      const __th_2 = cons([2n, 7n, 10n, srcOff], __th_1);
      const __th_3 = cons([9n, "rt_ffi_u64_to_val"], __th_2);
      const __th_4 = cons([3n, 5n, gcOff, 0n], __th_3);
      return xaBeX64TrampMarshalArgsWin64At(tail(params), al_wrap((idx + 1n)), al_wrap((slot + 1n)), outerOff, __th_4);
    } else if (al_equal(fty, "i32")) {
      const __th_1 = a0;
      const __th_2 = cons([2n, 0n, 10n, srcOff], __th_1);
      const __th_3 = cons([145n, 32n, 0n, 0n], __th_2);
      const __th_4 = cons([34n, 0n, 3n], __th_3);
      const __th_5 = cons([3n, 5n, gcOff, 0n], __th_4);
      return xaBeX64TrampMarshalArgsWin64At(tail(params), al_wrap((idx + 1n)), al_wrap((slot + 1n)), outerOff, __th_5);
    } else if (al_equal(fty, "u32")) {
      const __th_1 = a0;
      const __th_2 = cons([2n, 0n, 10n, srcOff], __th_1);
      const __th_3 = cons([56n, 0n, 0n], __th_2);
      const __th_4 = cons([34n, 0n, 3n], __th_3);
      const __th_5 = cons([3n, 5n, gcOff, 0n], __th_4);
      return xaBeX64TrampMarshalArgsWin64At(tail(params), al_wrap((idx + 1n)), al_wrap((slot + 1n)), outerOff, __th_5);
    } else if (al_equal(fty, "bool")) {
      const __th_1 = a0;
      const __th_2 = cons([38n, 0n, 10n, srcOff], __th_1);
      const __th_3 = cons([141n, 0n], __th_2);
      const __th_4 = cons([10n, 0n, 0n], __th_3);
      const __th_5 = cons([4n, 11n, 7n], __th_4);
      const __th_6 = cons([16n, 10n, "rt_val_t"], __th_5);
      const __th_7 = cons([76n, "ne", 11n, 10n], __th_6);
      const __th_8 = cons([3n, 5n, gcOff, 11n], __th_7);
      return xaBeX64TrampMarshalArgsWin64At(tail(params), al_wrap((idx + 1n)), al_wrap((slot + 1n)), outerOff, __th_8);
    } else if (al_equal(fty, "f64")) {
      const __th_1 = a0;
      const __th_2 = cons([95n, 0n, 10n, srcOff], __th_1);
      const __th_3 = cons([9n, "rt_ffi_box_f64"], __th_2);
      const __th_4 = cons([3n, 5n, gcOff, 0n], __th_3);
      return xaBeX64TrampMarshalArgsWin64At(tail(params), al_wrap((idx + 1n)), al_wrap((slot + 1n)), outerOff, __th_4);
    } else if (al_equal(fty, "f32")) {
      const __th_1 = a0;
      const __th_2 = cons([114n, 0n, 10n, srcOff], __th_1);
      const __th_3 = cons([116n, 0n, 0n], __th_2);
      const __th_4 = cons([9n, "rt_ffi_box_f64"], __th_3);
      const __th_5 = cons([3n, 5n, gcOff, 0n], __th_4);
      return xaBeX64TrampMarshalArgsWin64At(tail(params), al_wrap((idx + 1n)), al_wrap((slot + 1n)), outerOff, __th_5);
    } else if (al_equal(fty, "c-str")) {
      const __th_1 = a0;
      const __th_2 = cons([2n, 7n, 10n, srcOff], __th_1);
      const __th_3 = cons([9n, "rt_ffi_cstr_to_val"], __th_2);
      const __th_4 = cons([3n, 5n, gcOff, 0n], __th_3);
      return xaBeX64TrampMarshalArgsWin64At(tail(params), al_wrap((idx + 1n)), al_wrap((slot + 1n)), outerOff, __th_4);
    } else if ((al_equal(fty, "c-bytes") || al_equal(fty, "c-mut-bytes"))) {
      const lenOff = xaBeX64Win64SlotOff(al_wrap((slot + 1n)), null);
      const rtFn = (al_equal(fty, "c-mut-bytes") ? "rt_ffi_cmutbytes_to_val" : "rt_ffi_cbytes_to_val");
      const __th_1 = a0;
      const __th_2 = cons([2n, 7n, 10n, srcOff], __th_1);
      const __th_3 = cons([2n, 6n, 10n, lenOff], __th_2);
      const __th_4 = cons([9n, rtFn], __th_3);
      const __th_5 = cons([3n, 5n, gcOff, 0n], __th_4);
      return xaBeX64TrampMarshalArgsWin64At(tail(params), al_wrap((idx + 1n)), al_wrap((slot + 2n)), outerOff, __th_5);
    } else {
      throw new Error(("xa-be-x64-emit-export-c-tramp-win64: unsupported FFI param type: " + fty));
    }
  }
}

/** Emit Win64 FFI v2 argument marshaling (0..16 params: slots 0..3 from [r10+192/224+slot*8], 4..15 from [r10+368+(slot-4)*8]). */
export function xaBeX64TrampMarshalArgsWin64(params: unknown, idx: unknown, outerOff: unknown, acc: unknown): unknown {
  return xaBeX64TrampMarshalArgsWin64At(params, idx, idx, outerOff, acc);
}

/** Emit Win64 return-value unmarshaling from GC slot [rbp - 16] into [outer_c_rsp + 192]. */
export function xaBeX64TrampUnmarshalRetOff(retTy: unknown, outerOff: unknown, dstOff: unknown, acc: unknown): unknown {
  if (al_equal(retTy, "void")) {
    return acc;
  } else if ((al_equal(retTy, "i64") || al_equal(retTy, "int"))) {
    const __th_1 = acc;
    const __th_2 = cons([2n, 7n, 5n, -16n], __th_1);
    const __th_3 = cons([9n, "rt_ffi_val_to_i64"], __th_2);
    const __th_4 = cons([2n, 10n, 5n, outerOff], __th_3);
    return cons([3n, 10n, dstOff, 0n], __th_4);
  } else if ((al_equal(retTy, "u64") || al_equal(retTy, "c-ptr"))) {
    const __th_1 = acc;
    const __th_2 = cons([2n, 7n, 5n, -16n], __th_1);
    const __th_3 = cons([9n, "rt_ffi_val_to_u64"], __th_2);
    const __th_4 = cons([2n, 10n, 5n, outerOff], __th_3);
    return cons([3n, 10n, dstOff, 0n], __th_4);
  } else if (al_equal(retTy, "i32")) {
    const __th_1 = acc;
    const __th_2 = cons([2n, 7n, 5n, -16n], __th_1);
    const __th_3 = cons([9n, "rt_ffi_val_to_i32"], __th_2);
    const __th_4 = cons([2n, 10n, 5n, outerOff], __th_3);
    return cons([3n, 10n, dstOff, 0n], __th_4);
  } else if (al_equal(retTy, "u32")) {
    const __th_1 = acc;
    const __th_2 = cons([2n, 7n, 5n, -16n], __th_1);
    const __th_3 = cons([9n, "rt_ffi_val_to_u32"], __th_2);
    const __th_4 = cons([2n, 10n, 5n, outerOff], __th_3);
    return cons([3n, 10n, dstOff, 0n], __th_4);
  } else if (al_equal(retTy, "bool")) {
    const __th_1 = acc;
    const __th_2 = cons([2n, 11n, 5n, -16n], __th_1);
    const __th_3 = cons([10n, 11n, 7n], __th_2);
    const __th_4 = cons([140n, "ne", 0n], __th_3);
    const __th_5 = cons([141n, 0n], __th_4);
    const __th_6 = cons([2n, 10n, 5n, outerOff], __th_5);
    return cons([3n, 10n, dstOff, 0n], __th_6);
  } else if (al_equal(retTy, "f64")) {
    const __th_1 = acc;
    const __th_2 = cons([2n, 7n, 5n, -16n], __th_1);
    const __th_3 = cons([9n, "rt_ffi_val_to_f64"], __th_2);
    const __th_4 = cons([2n, 10n, 5n, outerOff], __th_3);
    return cons([96n, 10n, dstOff, 0n], __th_4);
  } else if (al_equal(retTy, "f32")) {
    const __th_1 = acc;
    const __th_2 = cons([2n, 7n, 5n, -16n], __th_1);
    const __th_3 = cons([9n, "rt_ffi_val_to_f64"], __th_2);
    const __th_4 = cons([117n, 0n, 0n], __th_3);
    const __th_5 = cons([2n, 10n, 5n, outerOff], __th_4);
    return cons([115n, 10n, dstOff, 0n], __th_5);
  } else {
    throw new Error(("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: " + retTy));
  }
}

/** Emit Win64 movdqu saves for xmm6..xmm15 into [rsp + 32..176] onto reversed accumulator. */
export function xaBeX64Win64SaveXmms(k: unknown, acc: unknown): unknown {
  if ((k > 15n)) {
    return acc;
  } else {
    return xaBeX64Win64SaveXmms(al_wrap((k + 1n)), cons([151n, 4n, al_wrap((32n + al_wrap((al_wrap((k - 6n)) * 16n)))), k], acc));
  }
}

/** Emit Win64 movdqu restores for xmm6..xmm15 from [rsp + 32..176] onto reversed accumulator. */
export function xaBeX64Win64RestoreXmms(k: unknown, acc: unknown): unknown {
  if ((k > 15n)) {
    return acc;
  } else {
    return xaBeX64Win64RestoreXmms(al_wrap((k + 1n)), cons([81n, k, 4n, al_wrap((32n + al_wrap((al_wrap((k - 6n)) * 16n))))], acc));
  }
}

/** Emit the C-ABI error return sentinel into rax (plus xmm0=0 for f32/f64); on-err=0 keeps xor eax, eax byte-identical. */
export function xaBeX64TrampErrRetOnto(retTy: unknown, onErr: unknown, acc: unknown): unknown {
  const fpRetP = (al_equal(retTy, "f64") || al_equal(retTy, "f32"));
  const r0 = (
    ((onErr === null) || al_equal(onErr, 0n))
      ? cons([163n, 0n, 0n], acc)
      : cons([4n, 0n, onErr], acc)
  );
  if (al_truthy(fpRetP)) {
    return cons([168n, 0n, 0n], r0);
  } else {
    return r0;
  }
}

/**
 * Emit Win64 FFI v2 TC entry setup (4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0, else 15-slot
 * reentrant path); reuses SEH-described [r10+256] strictly after SetLastError finishes as the fast/reentrant flag.
 */
// local
function xaBeX64TrampWin64EntryOnto(cSym: unknown, tcOffs: unknown, baseOff: unknown, acc: unknown): unknown {
  const lReentIn = (".Ltramp_rin_" + cSym);
  const lBody = (".Ltramp_body_" + cSym);
  const lCatchF = (".Ltramp_catf_" + cSym);
  const lCatchR = (".Ltramp_catr_" + cSym);
  const lClrIn = (".Ltramp_clrin_" + cSym);
  const __th_1 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([70n, 0n, 70040n], __th_1);
    const __th_3 = cons([70n, 11n, 70072n], __th_2);
    const __th_4 = cons([25n, 11n, 0n], __th_3);
    const __th_5 = cons([70n, 1n, 70064n], __th_4);
    const __th_6 = cons([25n, 11n, 1n], __th_5);
    const __th_7 = cons([5n, "ne", lReentIn], __th_6);
    const __th_8 = cons([142n, 10n, 256n, 0n], __th_7);
    const __th_9 = cons([150n, 70040n, 1n], __th_8);
    const __th_10 = cons([70n, 11n, 320n], __th_9);
    const __th_11 = cons([3n, 5n, al_wrap((baseOff - 16n)), 11n], __th_10);
    const __th_12 = cons([70n, 11n, 504n], __th_11);
    const __th_13 = cons([3n, 5n, al_wrap((baseOff - 24n)), 11n], __th_12);
    const __th_14 = cons([70n, 11n, 65496n], __th_13);
    const __th_15 = cons([3n, 5n, al_wrap((baseOff - 80n)), 11n], __th_14);
    const __th_16 = cons([70n, 11n, 216n], __th_15);
    const __th_17 = cons([3n, 5n, al_wrap((baseOff - 96n)), 11n], __th_16);
    const __th_18 = cons([71n, 344n, 5n], __th_17);
    const __th_19 = cons([71n, 352n, 4n], __th_18);
    const __th_20 = cons([15n, 11n, lCatchF], __th_19);
    const __th_21 = cons([71n, 360n, 11n], __th_20);
    const __th_22 = cons([14n, 2n, 15n, 8704n], __th_21);
    const __th_23 = cons([142n, 2n, 0n, 0n], __th_22);
    const __th_24 = cons([3n, 2n, 8n, 5n], __th_23);
    const __th_25 = cons([3n, 2n, 16n, 4n], __th_24);
    const __th_26 = cons([15n, 0n, "rt_bad_ret"], __th_25);
    const __th_27 = cons([3n, 2n, 24n, 0n], __th_26);
    const __th_28 = cons([71n, 208n, 2n], __th_27);
    const __th_29 = cons([7n, lBody], __th_28);
    const __th_30 = cons([0n, lReentIn], __th_29);
    const __th_31 = cons([142n, 10n, 256n, 1n], __th_30);
    const __th_32 = cons([11n, 0n, 1n], __th_31);
    return cons([71n, 70040n, 0n], __th_32);
  })();
  const __th_2 = xaBeX64TrampSaveTc(tcOffs, 0n, baseOff, __th_1);
  const __th_3 = cons([150n, 63392n, 0n], __th_2);
  const __th_4 = cons([150n, 320n, 3n], __th_3);
  const __th_5 = cons([150n, 200n, 0n], __th_4);
  const __th_6 = cons([150n, 224n, 0n], __th_5);
  const __th_7 = cons([71n, 344n, 5n], __th_6);
  const __th_8 = cons([71n, 352n, 4n], __th_7);
  const __th_9 = cons([15n, 11n, lCatchR], __th_8);
  const __th_10 = cons([71n, 360n, 11n], __th_9);
  const __th_11 = xaBeX64TrampCatchBarrierOnto(cSym, __th_10);
  const __th_12 = cons([0n, lBody], __th_11);
  const __th_13 = cons([70n, 11n, 70048n], __th_12);
  const __th_14 = cons([28n, 11n, 11n], __th_13);
  const __th_15 = cons([5n, "e", lClrIn], __th_14);
  const __th_16 = cons([9n, "rt_ffi_clear_last_err"], __th_15);
  return cons([0n, lClrIn], __th_16);
}

/** Emit Win64 FFI v2 normal-return TC restoration with inline TC[70064] cleanup guards (4-slot fast vs 15-slot reentrant). */
// local
function xaBeX64TrampWin64ExitOnto(cSym: unknown, tcOffs: unknown, baseOff: unknown, outerOff: unknown, acc: unknown): unknown {
  const lReentEx = (".Ltramp_rex_" + cSym);
  const lClnF = (".Ltramp_clnf_" + cSym);
  const lClnR = (".Ltramp_clnr_" + cSym);
  const lEpiOk = (".Ltramp_epok_" + cSym);
  const lClrEx = (".Ltramp_clrex_" + cSym);
  const __th_1 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([2n, 10n, 5n, outerOff], __th_1);
    const __th_3 = cons([2n, 11n, 10n, 256n], __th_2);
    const __th_4 = cons([28n, 11n, 11n], __th_3);
    const __th_5 = cons([5n, "ne", lReentEx], __th_4);
    const __th_6 = cons([70n, 11n, 70064n], __th_5);
    const __th_7 = cons([28n, 11n, 11n], __th_6);
    const __th_8 = cons([5n, "e", lClnF], __th_7);
    const __th_9 = cons([163n, 7n, 7n], __th_8);
    const __th_10 = cons([9n, "rt_ffi_cleanup_unwind"], __th_9);
    const __th_11 = cons([0n, lClnF], __th_10);
    const __th_12 = cons([150n, 208n, 0n], __th_11);
    const __th_13 = cons([150n, 200n, 0n], __th_12);
    const __th_14 = cons([150n, 224n, 0n], __th_13);
    const __th_15 = cons([2n, 11n, 5n, al_wrap((baseOff - 16n))], __th_14);
    const __th_16 = cons([71n, 320n, 11n], __th_15);
    const __th_17 = cons([2n, 11n, 5n, al_wrap((baseOff - 24n))], __th_16);
    const __th_18 = cons([71n, 504n, 11n], __th_17);
    const __th_19 = cons([2n, 11n, 5n, al_wrap((baseOff - 80n))], __th_18);
    const __th_20 = cons([71n, 65496n, 11n], __th_19);
    const __th_21 = cons([2n, 11n, 5n, al_wrap((baseOff - 96n))], __th_20);
    const __th_22 = cons([71n, 216n, 11n], __th_21);
    const __th_23 = cons([150n, 70040n, 0n], __th_22);
    const __th_24 = cons([7n, lEpiOk], __th_23);
    const __th_25 = cons([0n, lReentEx], __th_24);
    const __th_26 = cons([2n, 7n, 5n, al_wrap((baseOff - 112n))], __th_25);
    const __th_27 = cons([70n, 11n, 70064n], __th_26);
    const __th_28 = cons([22n, 11n, 7n], __th_27);
    const __th_29 = cons([5n, "e", lClnR], __th_28);
    const __th_30 = cons([9n, "rt_ffi_cleanup_unwind"], __th_29);
    return cons([0n, lClnR], __th_30);
  })();
  const __th_2 = xaBeX64TrampRestoreTc(tcOffs, 0n, baseOff, __th_1);
  const __th_3 = cons([70n, 11n, 70040n], __th_2);
  const __th_4 = cons([12n, 11n, 1n], __th_3);
  const __th_5 = cons([71n, 70040n, 11n], __th_4);
  const __th_6 = cons([0n, lEpiOk], __th_5);
  const __th_7 = cons([70n, 11n, 70048n], __th_6);
  const __th_8 = cons([28n, 11n, 11n], __th_7);
  const __th_9 = cons([5n, "e", lClrEx], __th_8);
  const __th_10 = cons([9n, "rt_ffi_clear_last_err"], __th_9);
  const __th_11 = cons([0n, lClrEx], __th_10);
  const __th_12 = cons([71n, 70016n, 12n], __th_11);
  const __th_13 = cons([71n, 70024n, 13n], __th_12);
  return cons([2n, 10n, 5n, outerOff], __th_13);
}

/** Emit Win64 FFI v2 nogc fast and reentrant catch handlers (2-root: scrub rbx, r14; never touch r15). */
// local
function xaBeX64TrampWin64CatchOnto(cSym: unknown, tcOffs: unknown, baseOff: unknown, outerOff: unknown, acc: unknown): unknown {
  const lCatchF = (".Ltramp_catf_" + cSym);
  const lCatchR = (".Ltramp_catr_" + cSym);
  const lEpiEr = (".Ltramp_eper_" + cSym);
  const af = (() => {
    const __th_1 = acc;
    const __th_2 = cons([0n, lCatchF], __th_1);
    const __th_3 = cons([4n, 3n, 7n], __th_2);
    const __th_4 = cons([4n, 14n, 7n], __th_3);
    const __th_5 = cons([1n, 7n, 0n], __th_4);
    const __th_6 = cons([9n, "rt_ffi_set_last_err_val"], __th_5);
    const __th_7 = cons([2n, 7n, 5n, al_wrap((baseOff - 80n))], __th_6);
    const __th_8 = cons([4n, 6n, 1n], __th_7);
    const __th_9 = cons([9n, "rt_arena_unwind_to_depth"], __th_8);
    const __th_10 = cons([163n, 7n, 7n], __th_9);
    const __th_11 = cons([9n, "rt_ffi_cleanup_unwind"], __th_10);
    const __th_12 = cons([150n, 208n, 0n], __th_11);
    const __th_13 = cons([150n, 63392n, 0n], __th_12);
    const __th_14 = cons([150n, 200n, 0n], __th_13);
    const __th_15 = cons([150n, 224n, 0n], __th_14);
    const __th_16 = cons([2n, 11n, 5n, al_wrap((baseOff - 16n))], __th_15);
    const __th_17 = cons([71n, 320n, 11n], __th_16);
    const __th_18 = cons([2n, 11n, 5n, al_wrap((baseOff - 24n))], __th_17);
    const __th_19 = cons([71n, 504n, 11n], __th_18);
    const __th_20 = cons([2n, 11n, 5n, al_wrap((baseOff - 80n))], __th_19);
    const __th_21 = cons([71n, 65496n, 11n], __th_20);
    const __th_22 = cons([2n, 11n, 5n, al_wrap((baseOff - 96n))], __th_21);
    const __th_23 = cons([71n, 216n, 11n], __th_22);
    const __th_24 = cons([71n, 70016n, 12n], __th_23);
    const __th_25 = cons([71n, 70024n, 13n], __th_24);
    const __th_26 = cons([150n, 70040n, 0n], __th_25);
    const __th_27 = cons([2n, 10n, 5n, outerOff], __th_26);
    return cons([7n, lEpiEr], __th_27);
  })();
  const ar = (() => {
    const __th_1 = af;
    const __th_2 = cons([0n, lCatchR], __th_1);
    const __th_3 = cons([4n, 3n, 7n], __th_2);
    const __th_4 = cons([4n, 14n, 7n], __th_3);
    const __th_5 = cons([1n, 7n, 0n], __th_4);
    const __th_6 = cons([9n, "rt_ffi_set_last_err_val"], __th_5);
    const __th_7 = cons([2n, 7n, 5n, al_wrap((baseOff - 80n))], __th_6);
    const __th_8 = cons([4n, 6n, 1n], __th_7);
    const __th_9 = cons([9n, "rt_arena_unwind_to_depth"], __th_8);
    const __th_10 = cons([2n, 7n, 5n, al_wrap((baseOff - 112n))], __th_9);
    return cons([9n, "rt_ffi_cleanup_unwind"], __th_10);
  })();
  const __th_1 = xaBeX64TrampRestoreTc(tcOffs, 0n, baseOff, ar);
  const __th_2 = cons([150n, 70048n, 1n], __th_1);
  const __th_3 = cons([71n, 70016n, 12n], __th_2);
  const __th_4 = cons([71n, 70024n, 13n], __th_3);
  const __th_5 = cons([70n, 11n, 70040n], __th_4);
  const __th_6 = cons([12n, 11n, 1n], __th_5);
  const __th_7 = cons([71n, 70040n, 11n], __th_6);
  const __th_8 = cons([2n, 10n, 5n, outerOff], __th_7);
  return cons([0n, lEpiEr], __th_8);
}

/**
 * Emit Win64 C-ABI export-c / callback trampoline with explicit `:on-error` sentinel (saves nonvol GPRs + xmm6..15,
 * preserves LastError, pins r15=tc, uses 4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0).
 */
export function xaBeX64EmitExportCTrampWin64Err(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown, onErr: unknown): unknown {
  const nparams = xaListLen(params);
  const mSlots = ((nparams > 0n) ? nparams : 1n);
  const baseOff = al_wrap((-16n - al_wrap((mSlots * 8n))));
  const outerOff = al_wrap((baseOff - 120n));
  const rawFrame = al_wrap((al_wrap((mSlots * 8n)) + 128n));
  const frameSz = (((rawFrame & 15n) === 0n) ? rawFrame : al_wrap((rawFrame + 8n)));
  const tcOffs = [208n, 63392n, 320n, 504n, 344n, 352n, 360n, 376n, 384n, 392n, 65496n, 200n, 216n, 224n, 70064n];
  const lFail = (".Ltramp_fail_" + cSym);
  const a0 = xaBeX64Win64SaveXmms(6n, [
    [12n, 4n, 264n],
    [18n, 15n],
    [18n, 14n],
    [18n, 13n],
    [18n, 12n],
    [18n, 6n],
    [18n, 7n],
    [18n, 5n],
    [18n, 3n],
    [0n, cSym]
  ]);
  const a1 = (() => {
    const __th_1 = a0;
    const __th_2 = cons([1n, 5n, 4n], __th_1);
    const __th_3 = cons([3n, 4n, 192n, 1n], __th_2);
    const __th_4 = cons([3n, 4n, 200n, 2n], __th_3);
    const __th_5 = cons([3n, 4n, 208n, 8n], __th_4);
    const __th_6 = cons([3n, 4n, 216n, 9n], __th_5);
    const __th_7 = cons([96n, 4n, 224n, 0n], __th_6);
    const __th_8 = cons([96n, 4n, 232n, 1n], __th_7);
    const __th_9 = cons([96n, 4n, 240n, 2n], __th_8);
    const __th_10 = cons([96n, 4n, 248n, 3n], __th_9);
    const __th_11 = cons([9n, "GetLastError"], __th_10);
    const __th_12 = cons([3n, 4n, 256n, 0n], __th_11);
    const __th_13 = cons([9n, "rt_lib_enter"], __th_12);
    const __th_14 = cons([1n, 15n, 0n], __th_13);
    const __th_15 = cons([2n, 1n, 4n, 256n], __th_14);
    const __th_16 = cons([9n, "SetLastError"], __th_15);
    const __th_17 = cons([10n, 15n, 0n], __th_16);
    const __th_18 = cons([5n, "e", lFail], __th_17);
    const __th_19 = cons([70n, 12n, 70016n], __th_18);
    const __th_20 = cons([70n, 13n, 70024n], __th_19);
    const __th_21 = cons([4n, 3n, 7n], __th_20);
    const __th_22 = cons([4n, 14n, 7n], __th_21);
    const __th_23 = cons([1n, 10n, 4n], __th_22);
    const __th_24 = cons([4n, 11n, 0n], __th_23);
    const __th_25 = cons([3n, 4n, 0n, 11n], __th_24);
    const __th_26 = cons([20n, mSlots], __th_25);
    const __th_27 = cons([12n, 4n, al_wrap((frameSz + 8n))], __th_26);
    return cons([3n, 5n, outerOff, 10n], __th_27);
  })();
  const a2 = xaBeX64TrampNilSlots(0n, mSlots, a1);
  const a4 = xaBeX64TrampWin64EntryOnto(cSym, tcOffs, baseOff, a2);
  const a5 = xaBeX64TrampMarshalArgsWin64(params, 0n, outerOff, a4);
  const a6 = xaBeX64TrampLoadAlienArgs(0n, nparams, a5);
  const a7 = (() => {
    const __th_1 = a6;
    const __th_2 = cons([9n, alienFn], __th_1);
    return cons([3n, 5n, -16n, 0n], __th_2);
  })();
  const a8 = xaBeX64TrampUnmarshalRetOff(retTy, outerOff, 192n, a7);
  const a11 = xaBeX64TrampWin64ExitOnto(cSym, tcOffs, baseOff, outerOff, a8);
  const a12 = (al_equal(retTy, "void") ? a11 : (al_equal(retTy, "f64") ? cons([95n, 0n, 10n, 192n], a11) : (al_equal(retTy, "f32") ? cons([114n, 0n, 10n, 192n], a11) : cons([2n, 0n, 10n, 192n], a11))));
  const a13 = xaBeX64Win64RestoreXmms(6n, cons([1n, 4n, 10n], a12));
  const a14 = (() => {
    const __th_1 = a13;
    const __th_2 = cons([11n, 4n, 264n], __th_1);
    const __th_3 = cons([19n, 15n], __th_2);
    const __th_4 = cons([19n, 14n], __th_3);
    const __th_5 = cons([19n, 13n], __th_4);
    const __th_6 = cons([19n, 12n], __th_5);
    const __th_7 = cons([19n, 6n], __th_6);
    const __th_8 = cons([19n, 7n], __th_7);
    const __th_9 = cons([19n, 5n], __th_8);
    const __th_10 = cons([19n, 3n], __th_9);
    return cons([21n], __th_10);
  })();
  const a17 = xaBeX64TrampWin64CatchOnto(cSym, tcOffs, baseOff, outerOff, a14);
  const a18 = xaBeX64TrampErrRetOnto(retTy, onErr, a17);
  const a19 = xaBeX64Win64RestoreXmms(6n, cons([1n, 4n, 10n], a18));
  const a20 = (() => {
    const __th_1 = a19;
    const __th_2 = cons([11n, 4n, 264n], __th_1);
    const __th_3 = cons([19n, 15n], __th_2);
    const __th_4 = cons([19n, 14n], __th_3);
    const __th_5 = cons([19n, 13n], __th_4);
    const __th_6 = cons([19n, 12n], __th_5);
    const __th_7 = cons([19n, 6n], __th_6);
    const __th_8 = cons([19n, 7n], __th_7);
    const __th_9 = cons([19n, 5n], __th_8);
    const __th_10 = cons([19n, 3n], __th_9);
    return cons([21n], __th_10);
  })();
  const a22 = xaBeX64TrampErrRetOnto(retTy, onErr, cons([0n, lFail], a20));
  const a23 = xaBeX64Win64RestoreXmms(6n, a22);
  const a24 = (() => {
    const __th_1 = a23;
    const __th_2 = cons([11n, 4n, 264n], __th_1);
    const __th_3 = cons([19n, 15n], __th_2);
    const __th_4 = cons([19n, 14n], __th_3);
    const __th_5 = cons([19n, 13n], __th_4);
    const __th_6 = cons([19n, 12n], __th_5);
    const __th_7 = cons([19n, 6n], __th_6);
    const __th_8 = cons([19n, 7n], __th_7);
    const __th_9 = cons([19n, 5n], __th_8);
    const __th_10 = cons([19n, 3n], __th_9);
    return cons([21n], __th_10);
  })();
  return reverse(a24);
}

/** Save 15 TC offsets into `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_save` helper. */
// local
function xaBeX64TrampSaveTcPtr(offs: unknown, idx: unknown, acc: unknown): unknown {
  if ((offs === null)) {
    return cons([21n], acc);
  } else {
    const __th_1 = acc;
    const __th_2 = cons([70n, 11n, head(offs)], __th_1);
    const __th_3 = cons([3n, 7n, al_wrap((0n - al_wrap((idx * 8n)))), 11n], __th_2);
    return xaBeX64TrampSaveTcPtr(tail(offs), al_wrap((idx + 1n)), __th_3);
  }
}

/** Restore 15 TC offsets from `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_rest` helper. */
// local
function xaBeX64TrampRestTcPtr(offs: unknown, idx: unknown, acc: unknown): unknown {
  if ((offs === null)) {
    return cons([21n], acc);
  } else {
    const __th_1 = acc;
    const __th_2 = cons([2n, 11n, 7n, al_wrap((0n - al_wrap((idx * 8n))))], __th_1);
    const __th_3 = cons([71n, head(offs), 11n], __th_2);
    return xaBeX64TrampRestTcPtr(tail(offs), al_wrap((idx + 1n)), __th_3);
  }
}

/**
 * Shared outlined SysV catch-barrier helper body using `r9` as record pointer and `r8` as saved caller `rsp`
 * (preserving `rdx`/`rsi`/`rdi` and storing exact caller `rsp` = `rsp + 8` inside `__xa_x64_tramp_sysv_entry`).
 */
// local
function xaBeX64TrampShCatchBarrier(tcR15P: unknown, acc: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([70n, 1n, 208n], __th_1);
    const __th_3 = cons([10n, 1n, 0n], __th_2);
    const __th_4 = cons([5n, "e", ".Ltramp_sh_cbz"], __th_3);
    return cons([14n, 9n, 1n, 32n], __th_4);
  })();
  const a1 = (
    al_truthy(tcR15P)
      ? (() => {
        const __th_1 = a0;
        return cons([14n, 0n, 15n, 63392n], __th_1);
      })()
      : (() => {
        const __th_1 = a0;
        const __th_2 = cons([70n, 0n, 0n], __th_1);
        return cons([11n, 0n, 63392n], __th_2);
      })()
  );
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([22n, 9n, 0n], __th_1);
    return cons([5n, "ne", ".Ltramp_sh_cbc"], __th_2);
  })();
  const a3 = (
    al_truthy(tcR15P)
      ? (() => {
        const __th_1 = a2;
        const __th_2 = cons([14n, 9n, 15n, 66624n], __th_1);
        const __th_3 = cons([7n, ".Ltramp_sh_cbp"], __th_2);
        const __th_4 = cons([0n, ".Ltramp_sh_cbc"], __th_3);
        return cons([14n, 0n, 15n, 69632n], __th_4);
      })()
      : (() => {
        const __th_1 = a2;
        const __th_2 = cons([70n, 9n, 0n], __th_1);
        const __th_3 = cons([11n, 9n, 66624n], __th_2);
        const __th_4 = cons([7n, ".Ltramp_sh_cbp"], __th_3);
        const __th_5 = cons([0n, ".Ltramp_sh_cbc"], __th_4);
        const __th_6 = cons([70n, 0n, 0n], __th_5);
        return cons([11n, 0n, 69632n], __th_6);
      })()
  );
  const a4 = (() => {
    const __th_1 = a3;
    const __th_2 = cons([22n, 9n, 0n], __th_1);
    const __th_3 = cons([5n, "ae", "rt_err_catch_depth"], __th_2);
    const __th_4 = cons([7n, ".Ltramp_sh_cbp"], __th_3);
    return cons([0n, ".Ltramp_sh_cbz"], __th_4);
  })();
  const a5 = (
    al_truthy(tcR15P)
      ? cons([14n, 9n, 15n, 8704n], a4)
      : cons([11n, 9n, 8704n], cons([70n, 9n, 0n], a4))
  );
  const __th_1 = a5;
  const __th_2 = cons([0n, ".Ltramp_sh_cbp"], __th_1);
  const __th_3 = cons([3n, 9n, 0n, 1n], __th_2);
  const __th_4 = cons([3n, 9n, 8n, 5n], __th_3);
  const __th_5 = cons([3n, 9n, 16n, 8n], __th_4);
  const __th_6 = cons([15n, 0n, "rt_bad_ret"], __th_5);
  const __th_7 = cons([3n, 9n, 24n, 0n], __th_6);
  return cons([71n, 208n, 9n], __th_7);
}

/**
 * Shared outlined SysV entry helper `__xa_x64_tramp_sysv_entry` (`rdi=&rbp[base-off]`, `rsi=l_catch_f`,
 * `rdx=l_catch_r`, `r10=outer_rsp`, `rbp=tramp_rbp`, `rsp=tramp_rsp-8`).
 */
// local
function xaBeX64TrampShEntry(tcR15P: unknown, acc: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([0n, "__xa_x64_tramp_sysv_entry"], __th_1);
    const __th_3 = cons([14n, 8n, 4n, 8n], __th_2);
    const __th_4 = cons([70n, 0n, 70040n], __th_3);
    const __th_5 = cons([70n, 11n, 70072n], __th_4);
    const __th_6 = cons([25n, 11n, 0n], __th_5);
    const __th_7 = cons([70n, 1n, 70064n], __th_6);
    const __th_8 = cons([25n, 11n, 1n], __th_7);
    const __th_9 = cons([5n, "ne", ".Ltramp_sh_rin"], __th_8);
    const __th_10 = cons([142n, 10n, 136n, 0n], __th_9);
    return cons([150n, 70040n, 1n], __th_10);
  })();
  const a1 = xaBeX64TrampClearErrOnto(".Ltramp_sh_clrf", a0);
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([70n, 11n, 320n], __th_1);
    const __th_3 = cons([3n, 7n, -16n, 11n], __th_2);
    const __th_4 = cons([70n, 11n, 504n], __th_3);
    const __th_5 = cons([3n, 7n, -24n, 11n], __th_4);
    const __th_6 = cons([70n, 11n, 65496n], __th_5);
    const __th_7 = cons([3n, 7n, -80n, 11n], __th_6);
    const __th_8 = cons([70n, 11n, 216n], __th_7);
    const __th_9 = cons([3n, 7n, -96n, 11n], __th_8);
    const __th_10 = cons([71n, 344n, 5n], __th_9);
    const __th_11 = cons([71n, 352n, 8n], __th_10);
    return cons([71n, 360n, 6n], __th_11);
  })();
  const a3 = (
    al_truthy(tcR15P)
      ? cons([14n, 9n, 15n, 8704n], a2)
      : cons([11n, 9n, 8704n], cons([70n, 9n, 0n], a2))
  );
  const a4 = (() => {
    const __th_1 = a3;
    const __th_2 = cons([142n, 9n, 0n, 0n], __th_1);
    const __th_3 = cons([3n, 9n, 8n, 5n], __th_2);
    const __th_4 = cons([3n, 9n, 16n, 8n], __th_3);
    const __th_5 = cons([15n, 0n, "rt_bad_ret"], __th_4);
    const __th_6 = cons([3n, 9n, 24n, 0n], __th_5);
    const __th_7 = cons([71n, 208n, 9n], __th_6);
    const __th_8 = cons([21n], __th_7);
    const __th_9 = cons([0n, ".Ltramp_sh_rin"], __th_8);
    const __th_10 = cons([142n, 10n, 136n, 1n], __th_9);
    const __th_11 = cons([11n, 0n, 1n], __th_10);
    const __th_12 = cons([71n, 70040n, 0n], __th_11);
    const __th_13 = cons([9n, "__xa_x64_tramp_tc_save"], __th_12);
    const __th_14 = cons([150n, 63392n, 0n], __th_13);
    const __th_15 = cons([150n, 320n, 3n], __th_14);
    const __th_16 = cons([150n, 200n, 0n], __th_15);
    const __th_17 = cons([150n, 224n, 0n], __th_16);
    const __th_18 = xaBeX64TrampClearErrOnto(".Ltramp_sh_clrr", __th_17);
    const __th_19 = cons([71n, 344n, 5n], __th_18);
    const __th_20 = cons([71n, 352n, 8n], __th_19);
    return cons([71n, 360n, 2n], __th_20);
  })();
  return cons([21n], xaBeX64TrampShCatchBarrier(tcR15P, a4));
}

/**
 * Shared outlined SysV normal-exit helper `__xa_x64_tramp_sysv_exit` (`rdi=&rbp[base-off]`, returns `r10=outer_rsp`).
 * On outermost fast exit, clears `[rbp-8]=0` (dead marshaled args) and calls `rt_lib_exit_maybe_trim` so transient
 * >8 MiB C-FFI allocations are reclaimed and `MADV_DONTNEED`-trimmed automatically with zero small-call overhead.
 */
// local
function xaBeX64TrampShExit(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([0n, "__xa_x64_tramp_sysv_exit"], __th_1);
  const __th_3 = cons([18n, 7n], __th_2);
  const __th_4 = cons([2n, 10n, 7n, -120n], __th_3);
  const __th_5 = cons([2n, 11n, 10n, 136n], __th_4);
  const __th_6 = cons([28n, 11n, 11n], __th_5);
  const __th_7 = cons([5n, "ne", ".Ltramp_sh_rex"], __th_6);
  const __th_8 = cons([70n, 11n, 70064n], __th_7);
  const __th_9 = cons([28n, 11n, 11n], __th_8);
  const __th_10 = cons([5n, "e", ".Ltramp_sh_clnf"], __th_9);
  const __th_11 = cons([163n, 7n, 7n], __th_10);
  const __th_12 = cons([9n, "rt_ffi_cleanup_unwind"], __th_11);
  const __th_13 = cons([0n, ".Ltramp_sh_clnf"], __th_12);
  const __th_14 = xaBeX64TrampClearErrOnto(".Ltramp_sh_cexf", __th_13);
  const __th_15 = cons([142n, 5n, -8n, 0n], __th_14);
  const __th_16 = cons([9n, "rt_lib_exit_maybe_trim"], __th_15);
  const __th_17 = cons([150n, 208n, 0n], __th_16);
  const __th_18 = cons([150n, 200n, 0n], __th_17);
  const __th_19 = cons([150n, 224n, 0n], __th_18);
  const __th_20 = cons([2n, 7n, 4n, 0n], __th_19);
  const __th_21 = cons([2n, 11n, 7n, -16n], __th_20);
  const __th_22 = cons([71n, 320n, 11n], __th_21);
  const __th_23 = cons([2n, 11n, 7n, -24n], __th_22);
  const __th_24 = cons([71n, 504n, 11n], __th_23);
  const __th_25 = cons([2n, 11n, 7n, -80n], __th_24);
  const __th_26 = cons([71n, 65496n, 11n], __th_25);
  const __th_27 = cons([2n, 11n, 7n, -96n], __th_26);
  const __th_28 = cons([71n, 216n, 11n], __th_27);
  const __th_29 = cons([71n, 70016n, 12n], __th_28);
  const __th_30 = cons([71n, 70024n, 13n], __th_29);
  const __th_31 = cons([150n, 70040n, 0n], __th_30);
  const __th_32 = cons([19n, 7n], __th_31);
  const __th_33 = cons([2n, 10n, 7n, -120n], __th_32);
  const __th_34 = cons([21n], __th_33);
  const __th_35 = cons([0n, ".Ltramp_sh_rex"], __th_34);
  const __th_36 = cons([2n, 7n, 7n, -112n], __th_35);
  const __th_37 = cons([70n, 11n, 70064n], __th_36);
  const __th_38 = cons([22n, 11n, 7n], __th_37);
  const __th_39 = cons([5n, "e", ".Ltramp_sh_clnr"], __th_38);
  const __th_40 = cons([9n, "rt_ffi_cleanup_unwind"], __th_39);
  const __th_41 = cons([0n, ".Ltramp_sh_clnr"], __th_40);
  const __th_42 = cons([2n, 7n, 4n, 0n], __th_41);
  const __th_43 = cons([9n, "__xa_x64_tramp_tc_rest"], __th_42);
  const __th_44 = xaBeX64TrampClearErrOnto(".Ltramp_sh_cexr", __th_43);
  const __th_45 = cons([71n, 70016n, 12n], __th_44);
  const __th_46 = cons([71n, 70024n, 13n], __th_45);
  const __th_47 = cons([70n, 11n, 70040n], __th_46);
  const __th_48 = cons([12n, 11n, 1n], __th_47);
  const __th_49 = cons([71n, 70040n, 11n], __th_48);
  const __th_50 = cons([19n, 7n], __th_49);
  const __th_51 = cons([2n, 10n, 7n, -120n], __th_50);
  return cons([21n], __th_51);
}

/**
 * Shared outlined SysV fast & reentrant catch helpers `__xa_x64_tramp_sysv_catch_f` / `_catch_r`
 * (`rdi=&rbp[base-off]`, `rax=err_val`, returns `r10=outer_rsp`).
 */
// local
function xaBeX64TrampShCatch(tcR15P: unknown, acc: unknown): unknown {
  const af0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([0n, "__xa_x64_tramp_sysv_catch_f"], __th_1);
    const __th_3 = cons([18n, 7n], __th_2);
    const __th_4 = cons([4n, 3n, 7n], __th_3);
    return cons([4n, 14n, 7n], __th_4);
  })();
  const af1 = (al_truthy(tcR15P) ? af0 : cons([4n, 15n, 7n], af0));
  const af = (() => {
    const __th_1 = af1;
    const __th_2 = cons([1n, 7n, 0n], __th_1);
    const __th_3 = cons([9n, "rt_ffi_set_last_err_val"], __th_2);
    const __th_4 = cons([2n, 7n, 4n, 0n], __th_3);
    const __th_5 = cons([2n, 7n, 7n, -80n], __th_4);
    const __th_6 = cons([4n, 6n, 1n], __th_5);
    const __th_7 = cons([9n, "rt_arena_unwind_to_depth"], __th_6);
    const __th_8 = cons([163n, 7n, 7n], __th_7);
    const __th_9 = cons([9n, "rt_ffi_cleanup_unwind"], __th_8);
    const __th_10 = cons([150n, 208n, 0n], __th_9);
    const __th_11 = cons([150n, 63392n, 0n], __th_10);
    const __th_12 = cons([150n, 200n, 0n], __th_11);
    const __th_13 = cons([150n, 224n, 0n], __th_12);
    const __th_14 = cons([2n, 7n, 4n, 0n], __th_13);
    const __th_15 = cons([2n, 11n, 7n, -16n], __th_14);
    const __th_16 = cons([71n, 320n, 11n], __th_15);
    const __th_17 = cons([2n, 11n, 7n, -24n], __th_16);
    const __th_18 = cons([71n, 504n, 11n], __th_17);
    const __th_19 = cons([2n, 11n, 7n, -80n], __th_18);
    const __th_20 = cons([71n, 65496n, 11n], __th_19);
    const __th_21 = cons([2n, 11n, 7n, -96n], __th_20);
    const __th_22 = cons([71n, 216n, 11n], __th_21);
    const __th_23 = cons([71n, 70016n, 12n], __th_22);
    const __th_24 = cons([71n, 70024n, 13n], __th_23);
    const __th_25 = cons([150n, 70040n, 0n], __th_24);
    const __th_26 = cons([19n, 7n], __th_25);
    const __th_27 = cons([2n, 10n, 7n, -120n], __th_26);
    return cons([21n], __th_27);
  })();
  const ar0 = (() => {
    const __th_1 = af;
    const __th_2 = cons([0n, "__xa_x64_tramp_sysv_catch_r"], __th_1);
    const __th_3 = cons([18n, 7n], __th_2);
    const __th_4 = cons([4n, 3n, 7n], __th_3);
    return cons([4n, 14n, 7n], __th_4);
  })();
  const ar1 = (al_truthy(tcR15P) ? ar0 : cons([4n, 15n, 7n], ar0));
  const __th_1 = ar1;
  const __th_2 = cons([1n, 7n, 0n], __th_1);
  const __th_3 = cons([9n, "rt_ffi_set_last_err_val"], __th_2);
  const __th_4 = cons([2n, 7n, 4n, 0n], __th_3);
  const __th_5 = cons([2n, 7n, 7n, -80n], __th_4);
  const __th_6 = cons([4n, 6n, 1n], __th_5);
  const __th_7 = cons([9n, "rt_arena_unwind_to_depth"], __th_6);
  const __th_8 = cons([2n, 7n, 4n, 0n], __th_7);
  const __th_9 = cons([2n, 7n, 7n, -112n], __th_8);
  const __th_10 = cons([9n, "rt_ffi_cleanup_unwind"], __th_9);
  const __th_11 = cons([2n, 7n, 4n, 0n], __th_10);
  const __th_12 = cons([9n, "__xa_x64_tramp_tc_rest"], __th_11);
  const __th_13 = cons([150n, 70048n, 1n], __th_12);
  const __th_14 = cons([71n, 70016n, 12n], __th_13);
  const __th_15 = cons([71n, 70024n, 13n], __th_14);
  const __th_16 = cons([70n, 11n, 70040n], __th_15);
  const __th_17 = cons([12n, 11n, 1n], __th_16);
  const __th_18 = cons([71n, 70040n, 11n], __th_17);
  const __th_19 = cons([19n, 7n], __th_18);
  const __th_20 = cons([2n, 10n, 7n, -120n], __th_19);
  return cons([21n], __th_20);
}

/** Emit once-per-object shared SysV export-c TC save/restore, entry/exit/catch, and `gs:` restore helpers. */
export function xaBeX64TrampSharedHelpers(tcR15P: unknown): unknown {
  const tcOffs = [208n, 63392n, 320n, 504n, 344n, 352n, 360n, 376n, 384n, 392n, 65496n, 200n, 216n, 224n, 70064n];
  const a1 = xaBeX64TrampSaveTcPtr(tcOffs, 0n, [[0n, "__xa_x64_tramp_tc_save"]]);
  const a2 = xaBeX64TrampRestTcPtr(tcOffs, 0n, cons([0n, "__xa_x64_tramp_tc_rest"], a1));
  const __th_1 = (
    al_truthy(tcR15P)
      ? a2
      : cons(
        [21n],
        xaBeX64TrampEmitGsRestore(".Ltramp_sh_gsp", ".Ltramp_sh_gsd", cons([0n, "__xa_x64_tramp_gs_rest"], a2))
      )
  );
  const __th_2 = xaBeX64TrampShEntry(tcR15P, __th_1);
  const __th_3 = xaBeX64TrampShExit(__th_2);
  const __th_4 = xaBeX64TrampShCatch(tcR15P, __th_3);
  return reverse(__th_4);
}

/** Emit inline or outlined 15-slot TC save onto reversed IR accumulator `acc`. */
// local
function xaBeX64TrampSaveTcOpt(tcOffs: unknown, baseOff: unknown, outP: unknown, acc: unknown): unknown {
  if (al_truthy(outP)) {
    return cons([9n, "__xa_x64_tramp_tc_save"], cons([14n, 7n, 5n, baseOff], acc));
  } else {
    return xaBeX64TrampSaveTc(tcOffs, 0n, baseOff, acc);
  }
}

/** Emit inline or outlined 15-slot TC restore onto reversed IR accumulator `acc`. */
// local
function xaBeX64TrampRestTcOpt(tcOffs: unknown, baseOff: unknown, outP: unknown, acc: unknown): unknown {
  if (al_truthy(outP)) {
    return cons([9n, "__xa_x64_tramp_tc_rest"], cons([14n, 7n, 5n, baseOff], acc));
  } else {
    return xaBeX64TrampRestoreTc(tcOffs, 0n, baseOff, acc);
  }
}

/**
 * Emit SysV FFI v2 TC entry setup with optional outlined shared helper (`out-p`). Both `gs:` and `tc-r15`
 * admit the 4-slot fast path strictly when `TC[70040]==TC[70072]==TC[70064]==0` and clear ffi-last-err through
 * `xa-be-x64-tramp-clear-err-onto`, keeping `rt_lib_err_active` balanced on every export and callback.
 */
export function xaBeX64TrampSysvEntryOntoOpt(cSym: unknown, tcOffs: unknown, baseOff: unknown, tcR15P: unknown, outP: unknown, acc: unknown): unknown {
  const lCatchF = (".Ltramp_catf_" + cSym);
  const lCatchR = (".Ltramp_catr_" + cSym);
  if (al_truthy(outP)) {
    const __th_1 = acc;
    const __th_2 = cons([14n, 7n, 5n, baseOff], __th_1);
    const __th_3 = cons([15n, 6n, lCatchF], __th_2);
    const __th_4 = cons([15n, 2n, lCatchR], __th_3);
    return cons([9n, "__xa_x64_tramp_sysv_entry"], __th_4);
  } else {
    const lReentIn = (".Ltramp_rin_" + cSym);
    const lBody = (".Ltramp_body_" + cSym);
    const aF0 = (() => {
      const __th_1 = acc;
      const __th_2 = cons([70n, 0n, 70040n], __th_1);
      const __th_3 = cons([70n, 11n, 70072n], __th_2);
      const __th_4 = cons([25n, 11n, 0n], __th_3);
      const __th_5 = cons([70n, 1n, 70064n], __th_4);
      const __th_6 = cons([25n, 11n, 1n], __th_5);
      const __th_7 = cons([5n, "ne", lReentIn], __th_6);
      const __th_8 = cons([142n, 10n, 136n, 0n], __th_7);
      return cons([150n, 70040n, 1n], __th_8);
    })();
    const aF1 = xaBeX64TrampClearErrOnto((".Ltramp_clrf_" + cSym), aF0);
    const aF2 = (() => {
      const __th_1 = aF1;
      const __th_2 = cons([70n, 11n, 320n], __th_1);
      const __th_3 = cons([3n, 5n, al_wrap((baseOff - 16n)), 11n], __th_2);
      const __th_4 = cons([70n, 11n, 504n], __th_3);
      const __th_5 = cons([3n, 5n, al_wrap((baseOff - 24n)), 11n], __th_4);
      const __th_6 = cons([70n, 11n, 65496n], __th_5);
      const __th_7 = cons([3n, 5n, al_wrap((baseOff - 80n)), 11n], __th_6);
      const __th_8 = cons([70n, 11n, 216n], __th_7);
      const __th_9 = cons([3n, 5n, al_wrap((baseOff - 96n)), 11n], __th_8);
      const __th_10 = cons([71n, 344n, 5n], __th_9);
      const __th_11 = cons([71n, 352n, 4n], __th_10);
      const __th_12 = cons([15n, 11n, lCatchF], __th_11);
      return cons([71n, 360n, 11n], __th_12);
    })();
    const aF3 = (
      al_truthy(tcR15P)
        ? cons([14n, 2n, 15n, 8704n], aF2)
        : cons([11n, 2n, 8704n], cons([70n, 2n, 0n], aF2))
    );
    const aR0 = (() => {
      const __th_1 = aF3;
      const __th_2 = cons([142n, 2n, 0n, 0n], __th_1);
      const __th_3 = cons([3n, 2n, 8n, 5n], __th_2);
      const __th_4 = cons([3n, 2n, 16n, 4n], __th_3);
      const __th_5 = cons([15n, 0n, "rt_bad_ret"], __th_4);
      const __th_6 = cons([3n, 2n, 24n, 0n], __th_5);
      const __th_7 = cons([71n, 208n, 2n], __th_6);
      const __th_8 = cons([7n, lBody], __th_7);
      const __th_9 = cons([0n, lReentIn], __th_8);
      const __th_10 = cons([142n, 10n, 136n, 1n], __th_9);
      const __th_11 = cons([11n, 0n, 1n], __th_10);
      return cons([71n, 70040n, 0n], __th_11);
    })();
    const aR1 = xaBeX64TrampSaveTcOpt(tcOffs, baseOff, null, aR0);
    const aR2 = (() => {
      const __th_1 = aR1;
      const __th_2 = cons([150n, 63392n, 0n], __th_1);
      const __th_3 = cons([150n, 320n, 3n], __th_2);
      const __th_4 = cons([150n, 200n, 0n], __th_3);
      const __th_5 = cons([150n, 224n, 0n], __th_4);
      return xaBeX64TrampClearErrOnto((".Ltramp_clrr_" + cSym), __th_5);
    })();
    const __th_1 = aR2;
    const __th_2 = cons([71n, 344n, 5n], __th_1);
    const __th_3 = cons([71n, 352n, 4n], __th_2);
    const __th_4 = cons([15n, 11n, lCatchR], __th_3);
    const __th_5 = cons([71n, 360n, 11n], __th_4);
    const __th_6 = xaBeX64TrampCatchBarrierOnto(cSym, __th_5);
    return cons([0n, lBody], __th_6);
  }
}

/** Emit SysV FFI v2 normal-return TC restoration with optional outlined shared helper (`out-p`). */
export function xaBeX64TrampSysvExitOntoOpt(cSym: unknown, tcOffs: unknown, baseOff: unknown, outerOff: unknown, nparams: unknown, tcR15P: unknown, outP: unknown, acc: unknown): unknown {
  if (al_truthy(outP)) {
    const __th_1 = acc;
    const __th_2 = cons([14n, 7n, 5n, baseOff], __th_1);
    return cons([9n, "__xa_x64_tramp_sysv_exit"], __th_2);
  } else {
    const lClnR = (".Ltramp_clnr_" + cSym);
    const lReentEx = (".Ltramp_rex_" + cSym);
    const lClnF = (".Ltramp_clnf_" + cSym);
    const lEpiOk = (".Ltramp_epok_" + cSym);
    const af0 = (() => {
      const __th_1 = acc;
      const __th_2 = cons([2n, 10n, 5n, outerOff], __th_1);
      const __th_3 = cons([2n, 11n, 10n, 136n], __th_2);
      const __th_4 = cons([28n, 11n, 11n], __th_3);
      const __th_5 = cons([5n, "ne", lReentEx], __th_4);
      const __th_6 = cons([70n, 11n, 70064n], __th_5);
      const __th_7 = cons([28n, 11n, 11n], __th_6);
      const __th_8 = cons([5n, "e", lClnF], __th_7);
      const __th_9 = cons([163n, 7n, 7n], __th_8);
      const __th_10 = cons([9n, "rt_ffi_cleanup_unwind"], __th_9);
      const __th_11 = cons([0n, lClnF], __th_10);
      const __th_12 = xaBeX64TrampClearErrOnto((".Ltramp_cexf_" + cSym), __th_11);
      const __th_13 = cons([150n, 208n, 0n], __th_12);
      const __th_14 = cons([150n, 200n, 0n], __th_13);
      return cons([150n, 224n, 0n], __th_14);
    })();
    const __th_1 = (() => {
      const __th_1 = af0;
      const __th_2 = cons([2n, 11n, 5n, al_wrap((baseOff - 16n))], __th_1);
      const __th_3 = cons([71n, 320n, 11n], __th_2);
      const __th_4 = cons([2n, 11n, 5n, al_wrap((baseOff - 24n))], __th_3);
      const __th_5 = cons([71n, 504n, 11n], __th_4);
      const __th_6 = cons([2n, 11n, 5n, al_wrap((baseOff - 80n))], __th_5);
      const __th_7 = cons([71n, 65496n, 11n], __th_6);
      const __th_8 = cons([2n, 11n, 5n, al_wrap((baseOff - 96n))], __th_7);
      const __th_9 = cons([71n, 216n, 11n], __th_8);
      const __th_10 = cons([71n, 70016n, 12n], __th_9);
      const __th_11 = cons([71n, 70024n, 13n], __th_10);
      const __th_12 = cons([150n, 70040n, 0n], __th_11);
      const __th_13 = cons([2n, 10n, 5n, outerOff], __th_12);
      const __th_14 = cons([7n, lEpiOk], __th_13);
      const __th_15 = cons([0n, lReentEx], __th_14);
      const __th_16 = cons([2n, 7n, 5n, al_wrap((baseOff - 112n))], __th_15);
      const __th_17 = cons([70n, 11n, 70064n], __th_16);
      const __th_18 = cons([22n, 11n, 7n], __th_17);
      const __th_19 = cons([5n, "e", lClnR], __th_18);
      const __th_20 = cons([9n, "rt_ffi_cleanup_unwind"], __th_19);
      return cons([0n, lClnR], __th_20);
    })();
    const __th_2 = xaBeX64TrampRestTcOpt(tcOffs, baseOff, null, __th_1);
    const __th_3 = xaBeX64TrampClearErrOnto((".Ltramp_cexr_" + cSym), __th_2);
    const __th_4 = cons([71n, 70016n, 12n], __th_3);
    const __th_5 = cons([71n, 70024n, 13n], __th_4);
    const __th_6 = cons([70n, 11n, 70040n], __th_5);
    const __th_7 = cons([12n, 11n, 1n], __th_6);
    const __th_8 = cons([71n, 70040n, 11n], __th_7);
    const __th_9 = cons([2n, 10n, 5n, outerOff], __th_8);
    return cons([0n, lEpiOk], __th_9);
  }
}

/** Emit SysV FFI v2 nogc fast and reentrant catch handlers with optional outlined shared helpers (`out-p`). */
export function xaBeX64TrampSysvCatchOntoOpt(cSym: unknown, tcOffs: unknown, baseOff: unknown, outerOff: unknown, tcR15P: unknown, outP: unknown, acc: unknown): unknown {
  const lCatchF = (".Ltramp_catf_" + cSym);
  const lCatchR = (".Ltramp_catr_" + cSym);
  const lEpiEr = (".Ltramp_eper_" + cSym);
  if (al_truthy(outP)) {
    const __th_1 = acc;
    const __th_2 = cons([0n, lCatchF], __th_1);
    const __th_3 = cons([14n, 7n, 5n, baseOff], __th_2);
    const __th_4 = cons([9n, "__xa_x64_tramp_sysv_catch_f"], __th_3);
    const __th_5 = cons([7n, lEpiEr], __th_4);
    const __th_6 = cons([0n, lCatchR], __th_5);
    const __th_7 = cons([14n, 7n, 5n, baseOff], __th_6);
    const __th_8 = cons([9n, "__xa_x64_tramp_sysv_catch_r"], __th_7);
    return cons([0n, lEpiEr], __th_8);
  } else {
    const af0 = (() => {
      const __th_1 = acc;
      const __th_2 = cons([0n, lCatchF], __th_1);
      const __th_3 = cons([4n, 3n, 7n], __th_2);
      return cons([4n, 14n, 7n], __th_3);
    })();
    const af1 = (al_truthy(tcR15P) ? af0 : cons([4n, 15n, 7n], af0));
    const af = (() => {
      const __th_1 = af1;
      const __th_2 = cons([1n, 7n, 0n], __th_1);
      const __th_3 = cons([9n, "rt_ffi_set_last_err_val"], __th_2);
      const __th_4 = cons([2n, 7n, 5n, al_wrap((baseOff - 80n))], __th_3);
      const __th_5 = cons([4n, 6n, 1n], __th_4);
      const __th_6 = cons([9n, "rt_arena_unwind_to_depth"], __th_5);
      const __th_7 = cons([163n, 7n, 7n], __th_6);
      const __th_8 = cons([9n, "rt_ffi_cleanup_unwind"], __th_7);
      const __th_9 = cons([150n, 208n, 0n], __th_8);
      const __th_10 = cons([150n, 63392n, 0n], __th_9);
      const __th_11 = cons([150n, 200n, 0n], __th_10);
      const __th_12 = cons([150n, 224n, 0n], __th_11);
      const __th_13 = cons([2n, 11n, 5n, al_wrap((baseOff - 16n))], __th_12);
      const __th_14 = cons([71n, 320n, 11n], __th_13);
      const __th_15 = cons([2n, 11n, 5n, al_wrap((baseOff - 24n))], __th_14);
      const __th_16 = cons([71n, 504n, 11n], __th_15);
      const __th_17 = cons([2n, 11n, 5n, al_wrap((baseOff - 80n))], __th_16);
      const __th_18 = cons([71n, 65496n, 11n], __th_17);
      const __th_19 = cons([2n, 11n, 5n, al_wrap((baseOff - 96n))], __th_18);
      const __th_20 = cons([71n, 216n, 11n], __th_19);
      const __th_21 = cons([71n, 70016n, 12n], __th_20);
      const __th_22 = cons([71n, 70024n, 13n], __th_21);
      const __th_23 = cons([150n, 70040n, 0n], __th_22);
      const __th_24 = cons([2n, 10n, 5n, outerOff], __th_23);
      return cons([7n, lEpiEr], __th_24);
    })();
    const ar0 = (() => {
      const __th_1 = af;
      const __th_2 = cons([0n, lCatchR], __th_1);
      const __th_3 = cons([4n, 3n, 7n], __th_2);
      return cons([4n, 14n, 7n], __th_3);
    })();
    const ar1 = (al_truthy(tcR15P) ? ar0 : cons([4n, 15n, 7n], ar0));
    const __th_1 = (() => {
      const __th_1 = ar1;
      const __th_2 = cons([1n, 7n, 0n], __th_1);
      const __th_3 = cons([9n, "rt_ffi_set_last_err_val"], __th_2);
      const __th_4 = cons([2n, 7n, 5n, al_wrap((baseOff - 80n))], __th_3);
      const __th_5 = cons([4n, 6n, 1n], __th_4);
      const __th_6 = cons([9n, "rt_arena_unwind_to_depth"], __th_5);
      const __th_7 = cons([2n, 7n, 5n, al_wrap((baseOff - 112n))], __th_6);
      return cons([9n, "rt_ffi_cleanup_unwind"], __th_7);
    })();
    const __th_2 = xaBeX64TrampRestTcOpt(tcOffs, baseOff, null, __th_1);
    const __th_3 = cons([150n, 70048n, 1n], __th_2);
    const __th_4 = cons([71n, 70016n, 12n], __th_3);
    const __th_5 = cons([71n, 70024n, 13n], __th_4);
    const __th_6 = cons([70n, 11n, 70040n], __th_5);
    const __th_7 = cons([12n, 11n, 1n], __th_6);
    const __th_8 = cons([71n, 70040n, 11n], __th_7);
    const __th_9 = cons([2n, 10n, 5n, outerOff], __th_8);
    return cons([0n, lEpiEr], __th_9);
  }
}

/** Emit SysV x86-64 FFI v2 (0..16 params) export-c / callback trampoline with optional outlined cold helpers (`out-p`). */
export function xaBeX64EmitExportCTrampSysvV2Opt(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown, tcR15P: unknown, onErr: unknown, outP: unknown): unknown {
  const nparams = xaListLen(params);
  const argCnts = xaBeX64CountParamTys(params, 0n, 0n);
  const ngpr = head(argCnts);
  const nfpr = tail(argCnts);
  const mSlots = ((nparams > 0n) ? nparams : 1n);
  const baseOff = al_wrap((-16n - al_wrap((mSlots * 8n))));
  const outerOff = al_wrap((baseOff - 120n));
  const rawFrame = al_wrap((al_wrap((mSlots * 8n)) + 128n));
  const frameSz = (((rawFrame & 15n) === 0n) ? rawFrame : al_wrap((rawFrame + 8n)));
  const tcOffs = [208n, 63392n, 320n, 504n, 344n, 352n, 360n, 376n, 384n, 392n, 65496n, 200n, 216n, 224n, 70064n];
  const lFail = (".Ltramp_fail_" + cSym);
  const lPrOk = (".Ltramp_prok_" + cSym);
  const lDnOk = (".Ltramp_dnok_" + cSym);
  const lPrEr = (".Ltramp_prer_" + cSym);
  const lDnEr = (".Ltramp_dner_" + cSym);
  const lGsKeep = (".Ltramp_gsk_" + cSym);
  const a0Pre = (() => {
    const __th_1 = [[0n, cSym]];
    const __th_2 = cons([18n, 3n], __th_1);
    const __th_3 = cons([18n, 5n], __th_2);
    const __th_4 = cons([18n, 12n], __th_3);
    const __th_5 = cons([18n, 13n], __th_4);
    const __th_6 = cons([18n, 14n], __th_5);
    const __th_7 = cons([18n, 15n], __th_6);
    return cons([12n, 4n, 152n], __th_7);
  })();
  const a0G = xaBeX64TrampSaveGprs(0n, ((ngpr > 6n) ? 6n : ngpr), a0Pre);
  const a0F = xaBeX64TrampSaveFprs(0n, ((nfpr > 8n) ? 8n : nfpr), a0G);
  const a0 = cons([9n, "rt_lib_enter"], a0F);
  const a1a = (() => {
    const __th_1 = a0;
    const __th_2 = cons([10n, 0n, 0n], __th_1);
    return cons([5n, "e", lFail], __th_2);
  })();
  const a1b = (
    al_truthy(tcR15P)
      ? (() => {
        const __th_1 = a1a;
        const __th_2 = cons([1n, 15n, 0n], __th_1);
        const __th_3 = cons([70n, 12n, 70016n], __th_2);
        const __th_4 = cons([70n, 13n, 70024n], __th_3);
        const __th_5 = cons([4n, 3n, 7n], __th_4);
        return cons([4n, 14n, 7n], __th_5);
      })()
      : (() => {
        const __th_1 = a1a;
        const __th_2 = cons([3n, 4n, 112n, 2n], __th_1);
        const __th_3 = cons([3n, 4n, 120n, 0n], __th_2);
        const __th_4 = cons([70n, 11n, 70032n], __th_3);
        const __th_5 = cons([3n, 4n, 128n, 11n], __th_4);
        const __th_6 = cons([22n, 2n, 0n], __th_5);
        const __th_7 = cons([5n, "e", lGsKeep], __th_6);
        const __th_8 = cons([71n, 70032n, 2n], __th_7);
        const __th_9 = cons([0n, lGsKeep], __th_8);
        const __th_10 = cons([70n, 12n, 70016n], __th_9);
        const __th_11 = cons([70n, 13n, 70024n], __th_10);
        const __th_12 = cons([4n, 3n, 7n], __th_11);
        const __th_13 = cons([4n, 14n, 7n], __th_12);
        return cons([4n, 15n, 7n], __th_13);
      })()
  );
  const a1 = (() => {
    const __th_1 = a1b;
    const __th_2 = cons([1n, 10n, 4n], __th_1);
    const __th_3 = cons([20n, 0n], __th_2);
    const __th_4 = cons([1n, 5n, 4n], __th_3);
    const __th_5 = cons([20n, mSlots], __th_4);
    const __th_6 = cons([12n, 4n, frameSz], __th_5);
    return cons([3n, 5n, outerOff, 10n], __th_6);
  })();
  const a2 = xaBeX64TrampNilSlots(0n, mSlots, a1);
  const a4 = xaBeX64TrampSysvEntryOntoOpt(cSym, tcOffs, baseOff, tcR15P, outP, a2);
  const a5 = xaBeX64TrampMarshalArgsSysv(params, 0n, 0n, 0n, 0n, outerOff, cSym, a4);
  const a6 = xaBeX64TrampLoadAlienArgs(0n, nparams, a5);
  const a7 = (() => {
    const __th_1 = a6;
    const __th_2 = cons([9n, alienFn], __th_1);
    return cons([3n, 5n, -16n, 0n], __th_2);
  })();
  const a8 = xaBeX64TrampUnmarshalRet(retTy, outerOff, cSym, a7);
  const a11 = xaBeX64TrampSysvExitOntoOpt(cSym, tcOffs, baseOff, outerOff, nparams, tcR15P, outP, a8);
  const a12 = (al_truthy(tcR15P) ? a11 : (al_truthy(outP) ? cons([9n, "__xa_x64_tramp_gs_rest"], a11) : xaBeX64TrampEmitGsRestore(lPrOk, lDnOk, a11)));
  const a13 = (al_equal(retTy, "void") ? a12 : (al_equal(retTy, "f64") ? cons([95n, 0n, 10n, 0n], a12) : (al_equal(retTy, "f32") ? cons([114n, 0n, 10n, 0n], a12) : cons([2n, 0n, 10n, 0n], a12))));
  const a14 = (() => {
    const __th_1 = a13;
    const __th_2 = cons([1n, 4n, 10n], __th_1);
    const __th_3 = cons([11n, 4n, 152n], __th_2);
    const __th_4 = cons([19n, 15n], __th_3);
    const __th_5 = cons([19n, 14n], __th_4);
    const __th_6 = cons([19n, 13n], __th_5);
    const __th_7 = cons([19n, 12n], __th_6);
    const __th_8 = cons([19n, 5n], __th_7);
    const __th_9 = cons([19n, 3n], __th_8);
    return cons([21n], __th_9);
  })();
  const a17 = xaBeX64TrampSysvCatchOntoOpt(cSym, tcOffs, baseOff, outerOff, tcR15P, outP, a14);
  const a18 = (al_truthy(tcR15P) ? a17 : (al_truthy(outP) ? cons([9n, "__xa_x64_tramp_gs_rest"], a17) : xaBeX64TrampEmitGsRestore(lPrEr, lDnEr, a17)));
  const a19 = xaBeX64TrampErrRetOnto(retTy, onErr, a18);
  const a20 = (() => {
    const __th_1 = a19;
    const __th_2 = cons([1n, 4n, 10n], __th_1);
    const __th_3 = cons([11n, 4n, 152n], __th_2);
    const __th_4 = cons([19n, 15n], __th_3);
    const __th_5 = cons([19n, 14n], __th_4);
    const __th_6 = cons([19n, 13n], __th_5);
    const __th_7 = cons([19n, 12n], __th_6);
    const __th_8 = cons([19n, 5n], __th_7);
    const __th_9 = cons([19n, 3n], __th_8);
    return cons([21n], __th_9);
  })();
  const a22 = xaBeX64TrampErrRetOnto(retTy, onErr, cons([0n, lFail], a20));
  const a23 = (() => {
    const __th_1 = a22;
    const __th_2 = cons([11n, 4n, 152n], __th_1);
    const __th_3 = cons([19n, 15n], __th_2);
    const __th_4 = cons([19n, 14n], __th_3);
    const __th_5 = cons([19n, 13n], __th_4);
    const __th_6 = cons([19n, 12n], __th_5);
    const __th_7 = cons([19n, 5n], __th_6);
    const __th_8 = cons([19n, 3n], __th_7);
    return cons([21n], __th_8);
  })();
  return reverse(a23);
}

/** Emit self-contained SysV x86-64 FFI v2 export-c / callback trampoline with explicit `:on-error` sentinel. */
export function xaBeX64EmitExportCTrampSysvV2Err(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown, tcR15P: unknown, onErr: unknown): unknown {
  return xaBeX64EmitExportCTrampSysvV2Opt(cSym, alienFn, params, retTy, tcR15P, onErr, null);
}

/** Count GPR and FP parameters in an export-c parameter list (`c-bytes` consumes 2 GPR slots), returning (cons ng nf). */
export function xaBeX64CountParamTys(params: unknown, ng: unknown, nf: unknown): unknown {
  if ((params === null)) {
    return cons(ng, nf);
  } else {
    const fty = xaBeX64ParamFty(head(params));
    if ((al_equal(fty, "f64") || al_equal(fty, "f32"))) {
      return xaBeX64CountParamTys(tail(params), ng, al_wrap((nf + 1n)));
    } else if ((al_equal(fty, "c-bytes") || al_equal(fty, "c-mut-bytes"))) {
      return xaBeX64CountParamTys(tail(params), al_wrap((ng + 2n)), nf);
    } else {
      return xaBeX64CountParamTys(tail(params), al_wrap((ng + 1n)), nf);
    }
  }
}

/** Emit x86-64 export-c trampoline IR with optional shared-helper outlining (`out-p`). */
export function xaBeX64EmitExportCTrampLblTdOpt(exportDecl: unknown, libPfx: unknown, flbl: unknown, td: unknown, outP: unknown): unknown {
  const cSym = xaFfiExpCSym(exportDecl);
  const alienFn = (stringp(flbl) ? flbl : al_str(xaFfiExpAlienFn(exportDecl)));
  const params = xaFfiExpParams(exportDecl);
  const retTy = al_str(xaFfiExpRet(exportDecl));
  const onErr = xaFfiExpOnError(exportDecl);
  const win64P = ((!(td === null)) ? xaTgtWin64AbiP(td) : null);
  const tcR15P = ((!(td === null)) ? xaTgtTcR15P(td) : null);
  if (al_truthy(win64P)) {
    return xaBeX64EmitExportCTrampWin64Err(cSym, alienFn, params, retTy, onErr);
  } else if (al_truthy(tcR15P)) {
    return xaBeX64EmitExportCTrampSysvV2Opt(cSym, alienFn, params, retTy, true, onErr, outP);
  } else {
    return xaBeX64EmitExportCTrampSysvV2Opt(cSym, alienFn, params, retTy, null, onErr, outP);
  }
}

/** Emit x86-64 export-c trampoline IR for target descriptor td (SysV 0..16, Android-x64 tc-r15, Win64). */
export function xaBeX64EmitExportCTrampLblTd(exportDecl: unknown, libPfx: unknown, flbl: unknown, td: unknown): unknown {
  return xaBeX64EmitExportCTrampLblTdOpt(exportDecl, libPfx, flbl, td, null);
}

/**
 * Push a catch-return barrier record {prev, rbp, rsp, rt_bad_ret} above the outer frames' records onto the reversed
 * trampoline IR (gs:[208] is saved and restored by the caller on both exits), matching the SysV v1 export-c trampoline:
 * nested catch-return frames never overwrite outer records and an escaping return-val traps into the catch path.
 */
export function xaBeX64TrampCatchBarrierOnto(cSym: unknown, acc: unknown): unknown {
  const lCbZero = (".Ltramp_cbz_" + cSym);
  const lCbChk = (".Ltramp_cbc_" + cSym);
  const lCbPush = (".Ltramp_cbp_" + cSym);
  const __th_1 = acc;
  const __th_2 = cons([70n, 1n, 208n], __th_1);
  const __th_3 = cons([10n, 1n, 0n], __th_2);
  const __th_4 = cons([5n, "e", lCbZero], __th_3);
  const __th_5 = cons([14n, 2n, 1n, 32n], __th_4);
  const __th_6 = cons([70n, 0n, 0n], __th_5);
  const __th_7 = cons([11n, 0n, 63392n], __th_6);
  const __th_8 = cons([22n, 2n, 0n], __th_7);
  const __th_9 = cons([5n, "ne", lCbChk], __th_8);
  const __th_10 = cons([70n, 2n, 0n], __th_9);
  const __th_11 = cons([11n, 2n, 66624n], __th_10);
  const __th_12 = cons([7n, lCbPush], __th_11);
  const __th_13 = cons([0n, lCbChk], __th_12);
  const __th_14 = cons([70n, 0n, 0n], __th_13);
  const __th_15 = cons([11n, 0n, 69632n], __th_14);
  const __th_16 = cons([22n, 2n, 0n], __th_15);
  const __th_17 = cons([5n, "ae", "rt_err_catch_depth"], __th_16);
  const __th_18 = cons([7n, lCbPush], __th_17);
  const __th_19 = cons([0n, lCbZero], __th_18);
  const __th_20 = cons([70n, 2n, 0n], __th_19);
  const __th_21 = cons([11n, 2n, 8704n], __th_20);
  const __th_22 = cons([0n, lCbPush], __th_21);
  const __th_23 = cons([3n, 2n, 0n, 1n], __th_22);
  const __th_24 = cons([3n, 2n, 8n, 5n], __th_23);
  const __th_25 = cons([3n, 2n, 16n, 4n], __th_24);
  const __th_26 = cons([15n, 0n, "rt_bad_ret"], __th_25);
  const __th_27 = cons([3n, 2n, 24n, 0n], __th_26);
  return cons([71n, 208n, 2n], __th_27);
}

/**
 * Clear this thread's ffi-last-err (TC[70048]) and, only on its 1 -> 0 transition, lock-decrement rt_lib_err_active
 * inline (r10/r11 scratch, flags clobbered) as rt_ffi_clear_last_err does, with no call or extra runtime root: the
 * count then equals the number of TCs holding an unread alien_last_error, which the TC-free leaf entry guard needs.
 * Every SysV v2 entry and normal exit (`gs:` and `tc-r15`, exports and static callbacks) clears through it.
 */
export function xaBeX64TrampClearErrOnto(lSkip: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([70n, 11n, 70048n], __th_1);
  const __th_3 = cons([28n, 11n, 11n], __th_2);
  const __th_4 = cons([5n, "e", lSkip], __th_3);
  const __th_5 = cons([150n, 70048n, 0n], __th_4);
  const __th_6 = cons([15n, 11n, "rt_lib_err_active"], __th_5);
  const __th_7 = cons([4n, 10n, -1n], __th_6);
  const __th_8 = cons([72n, 11n, 0n, 10n], __th_7);
  return cons([0n, lSkip], __th_8);
}

