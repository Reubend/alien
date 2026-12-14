// [Alien pure view (ts) | 107 fns, 0 structs | 0 effectful]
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

/**
 * Accumulate 61-bit fixnum range failures for i64/int/u64/c-ptr leaf-entry C arguments into r11 without
 * branching per argument; all C argument registers remain intact until the single guard branch completes.
 */
// local
function xaBeX64TrampLeafCntI64(params: unknown, n: unknown): unknown {
  if ((params === null)) {
    return n;
  } else {
    const fty = xaBeX64ParamFty(head(params));
    return xaBeX64TrampLeafCntI64(tail(params), ((al_equal(fty, "i64") || al_equal(fty, "int")) ? al_wrap((n + 1n)) : n));
  }
}

// local
function xaBeX64TrampLeafChkLoop(params: unknown, gi: unknown, useBias: unknown, lslow: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const fty = xaBeX64ParamFty(head(params));
    const reg = nth(gi, [7n, 6n, 2n, 1n, 8n, 9n]);
    if ((al_truthy(useBias) && (al_equal(fty, "i64") || al_equal(fty, "int")))) {
      const __th_1 = acc;
      const __th_2 = cons([148n, 0n, reg, 10n, 0n, 0n], __th_1);
      const __th_3 = cons([35n, 0n, 61n], __th_2);
      const __th_4 = cons([25n, 11n, 0n], __th_3);
      return xaBeX64TrampLeafChkLoop(tail(params), al_wrap((gi + 1n)), useBias, lslow, __th_4);
    } else if ((al_equal(fty, "i64") || al_equal(fty, "int"))) {
      const __th_1 = acc;
      const __th_2 = cons([1n, 0n, reg], __th_1);
      const __th_3 = cons([34n, 0n, 3n], __th_2);
      const __th_4 = cons([36n, 0n, 3n], __th_3);
      const __th_5 = cons([27n, 0n, reg], __th_4);
      const __th_6 = cons([25n, 11n, 0n], __th_5);
      return xaBeX64TrampLeafChkLoop(tail(params), al_wrap((gi + 1n)), useBias, lslow, __th_6);
    } else if ((al_equal(fty, "u64") || al_equal(fty, "c-ptr"))) {
      const __th_1 = acc;
      const __th_2 = cons([1n, 0n, reg], __th_1);
      const __th_3 = cons([35n, 0n, 60n], __th_2);
      const __th_4 = cons([25n, 11n, 0n], __th_3);
      return xaBeX64TrampLeafChkLoop(tail(params), al_wrap((gi + 1n)), useBias, lslow, __th_4);
    } else {
      return xaBeX64TrampLeafChkLoop(tail(params), al_wrap((gi + 1n)), useBias, lslow, acc);
    }
  }
}

export function xaBeX64TrampLeafChkArgs(params: unknown, gi: unknown, lslow: unknown, acc: unknown): unknown {
  const useBias = (al_bool((gi === 0n)) && al_bool((xaBeX64TrampLeafCntI64(params, 0n) >= 2n)));
  const acc0 = (al_truthy(useBias) ? cons([4n, 10n, 1152921504606846976n], acc) : acc);
  return xaBeX64TrampLeafChkLoop(params, gi, useBias, lslow, acc0);
}

/**
 * Tag range-checked leaf-entry C scalar arguments in place in the SysV GPRs (rdi..r9) exactly as the general
 * trampoline marshals them: integers become x << 3 fixnums (i32 sign- and u32 zero-extended from the low 32 bits),
 * a C _Bool becomes nil/t from its low byte only (r10/r11 scratch).
 */
export function xaBeX64TrampLeafTagArgs(params: unknown, gi: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const fty = xaBeX64ParamFty(head(params));
    const reg = nth(gi, [7n, 6n, 2n, 1n, 8n, 9n]);
    if ((al_equal(fty, "i64") || al_equal(fty, "int") || al_equal(fty, "u64") || al_equal(fty, "c-ptr"))) {
      return xaBeX64TrampLeafTagArgs(tail(params), al_wrap((gi + 1n)), cons([34n, reg, 3n], acc));
    } else if (al_equal(fty, "i32")) {
      const __th_1 = acc;
      const __th_2 = cons([145n, 32n, reg, reg], __th_1);
      const __th_3 = cons([34n, reg, 3n], __th_2);
      return xaBeX64TrampLeafTagArgs(tail(params), al_wrap((gi + 1n)), __th_3);
    } else if (al_equal(fty, "u32")) {
      const __th_1 = acc;
      const __th_2 = cons([56n, reg, reg], __th_1);
      const __th_3 = cons([34n, reg, 3n], __th_2);
      return xaBeX64TrampLeafTagArgs(tail(params), al_wrap((gi + 1n)), __th_3);
    } else if (al_equal(fty, "bool")) {
      const __th_1 = acc;
      const __th_2 = cons([141n, reg], __th_1);
      const __th_3 = cons([28n, reg, reg], __th_2);
      const __th_4 = cons([4n, 11n, 7n], __th_3);
      const __th_5 = cons([16n, 10n, "rt_val_t"], __th_4);
      const __th_6 = cons([76n, "ne", 11n, 10n], __th_5);
      const __th_7 = cons([1n, reg, 11n], __th_6);
      return xaBeX64TrampLeafTagArgs(tail(params), al_wrap((gi + 1n)), __th_7);
    } else {
      throw new Error(("xa-be-x64-tramp-leaf-tag-args: unsupported type: " + fty));
    }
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

/** Emit Win64 C-ABI export-c / callback trampoline with default zero error sentinel. */
export function xaBeX64EmitExportCTrampWin64(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown): unknown {
  return xaBeX64EmitExportCTrampWin64Err(cSym, alienFn, params, retTy, 0n);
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

/** Emit once-per-object shared SysV export-c TC save/restore (and `gs:` restore) leaf helpers. */
export function xaBeX64TrampSharedHelpers(tcR15P: unknown): unknown {
  const tcOffs = [208n, 63392n, 320n, 504n, 344n, 352n, 360n, 376n, 384n, 392n, 65496n, 200n, 216n, 224n, 70064n];
  const a1 = xaBeX64TrampSaveTcPtr(tcOffs, 0n, [[0n, "__xa_x64_tramp_tc_save"]]);
  const a2 = xaBeX64TrampRestTcPtr(tcOffs, 0n, cons([0n, "__xa_x64_tramp_tc_rest"], a1));
  const a3 = (
    al_truthy(tcR15P)
      ? a2
      : cons(
        [21n],
        xaBeX64TrampEmitGsRestore(".Ltramp_sh_gsp", ".Ltramp_sh_gsd", cons([0n, "__xa_x64_tramp_gs_rest"], a2))
      )
  );
  return reverse(a3);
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
 * Emit SysV FFI v2 TC entry setup with optional outlined TC-save helper (`out-p`). Both `gs:` and `tc-r15`
 * admit the 4-slot fast path strictly when TC[70040]==TC[70072]==TC[70064]==0 and clear ffi-last-err through
 * `xa-be-x64-tramp-clear-err-onto`, keeping rt_lib_err_active balanced on every export and callback.
 */
export function xaBeX64TrampSysvEntryOntoOpt(cSym: unknown, tcOffs: unknown, baseOff: unknown, tcR15P: unknown, outP: unknown, acc: unknown): unknown {
  const lCatchR = (".Ltramp_catr_" + cSym);
  const lReentIn = (".Ltramp_rin_" + cSym);
  const lBody = (".Ltramp_body_" + cSym);
  const lCatchF = (".Ltramp_catf_" + cSym);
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
  const aR1 = xaBeX64TrampSaveTcOpt(tcOffs, baseOff, outP, aR0);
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

/** Self-contained wrapper for `xa-be-x64-tramp-sysv-entry-onto-opt`. */
export function xaBeX64TrampSysvEntryOnto(cSym: unknown, tcOffs: unknown, baseOff: unknown, tcR15P: unknown, acc: unknown): unknown {
  return xaBeX64TrampSysvEntryOntoOpt(cSym, tcOffs, baseOff, tcR15P, null, acc);
}

/**
 * Emit SysV FFI v2 normal-return TC restoration with optional outlined TC-restore helper (`out-p`). Both `gs:` and
 * `tc-r15` run the 4-slot fast exit (inline TC[70064]==0 guard) or 15-slot reentrant exit (inline TC[70064]==saved
 * guard), clearing ffi-last-err through `xa-be-x64-tramp-clear-err-onto`.
 */
export function xaBeX64TrampSysvExitOntoOpt(cSym: unknown, tcOffs: unknown, baseOff: unknown, outerOff: unknown, nparams: unknown, tcR15P: unknown, outP: unknown, acc: unknown): unknown {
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
  const __th_2 = xaBeX64TrampRestTcOpt(tcOffs, baseOff, outP, __th_1);
  const __th_3 = xaBeX64TrampClearErrOnto((".Ltramp_cexr_" + cSym), __th_2);
  const __th_4 = cons([71n, 70016n, 12n], __th_3);
  const __th_5 = cons([71n, 70024n, 13n], __th_4);
  const __th_6 = cons([70n, 11n, 70040n], __th_5);
  const __th_7 = cons([12n, 11n, 1n], __th_6);
  const __th_8 = cons([71n, 70040n, 11n], __th_7);
  const __th_9 = cons([2n, 10n, 5n, outerOff], __th_8);
  return cons([0n, lEpiOk], __th_9);
}

/** Self-contained wrapper for `xa-be-x64-tramp-sysv-exit-onto-opt`. */
export function xaBeX64TrampSysvExitOnto(cSym: unknown, tcOffs: unknown, baseOff: unknown, outerOff: unknown, nparams: unknown, tcR15P: unknown, acc: unknown): unknown {
  return xaBeX64TrampSysvExitOntoOpt(cSym, tcOffs, baseOff, outerOff, nparams, tcR15P, null, acc);
}

/**
 * Emit SysV FFI v2 nogc fast and reentrant catch handlers with optional outlined TC-restore helper (`out-p`);
 * guards `mov r15, 7` on `(not tc-r15-p)` in BOTH fast and reentrant catch arms so r15=TC is never clobbered.
 */
export function xaBeX64TrampSysvCatchOntoOpt(cSym: unknown, tcOffs: unknown, baseOff: unknown, outerOff: unknown, tcR15P: unknown, outP: unknown, acc: unknown): unknown {
  const lCatchF = (".Ltramp_catf_" + cSym);
  const lCatchR = (".Ltramp_catr_" + cSym);
  const lEpiEr = (".Ltramp_eper_" + cSym);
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
  const __th_2 = xaBeX64TrampRestTcOpt(tcOffs, baseOff, outP, __th_1);
  const __th_3 = cons([150n, 70048n, 1n], __th_2);
  const __th_4 = cons([71n, 70016n, 12n], __th_3);
  const __th_5 = cons([71n, 70024n, 13n], __th_4);
  const __th_6 = cons([70n, 11n, 70040n], __th_5);
  const __th_7 = cons([12n, 11n, 1n], __th_6);
  const __th_8 = cons([71n, 70040n, 11n], __th_7);
  const __th_9 = cons([2n, 10n, 5n, outerOff], __th_8);
  return cons([0n, lEpiEr], __th_9);
}

/** Self-contained wrapper for `xa-be-x64-tramp-sysv-catch-onto-opt`. */
export function xaBeX64TrampSysvCatchOnto(cSym: unknown, tcOffs: unknown, baseOff: unknown, outerOff: unknown, tcR15P: unknown, acc: unknown): unknown {
  return xaBeX64TrampSysvCatchOntoOpt(cSym, tcOffs, baseOff, outerOff, tcR15P, null, acc);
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

/** Emit SysV x86-64 FFI v2 (0..16 params) export-c / callback trampoline with default zero error sentinel. */
export function xaBeX64EmitExportCTrampSysvV2(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown, tcR15P: unknown): unknown {
  return xaBeX64EmitExportCTrampSysvV2Err(cSym, alienFn, params, retTy, tcR15P, 0n);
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

/** Helper: true if any instruction in `ir` has opcode `op`. */
// local
function xaBeX64StHasOpP(ir: unknown, op: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((head(head(ir)) === op)) {
    return true;
  } else {
    return xaBeX64StHasOpP(tail(ir), op);
  }
}

/** Unit tests (positive and negative) for generalized dead in-place `movs{b,w,l}q` before equal/narrower stores. */
export function xaBeX64PeepSextSelftest(): unknown {
  const p1 = xaBeX64LivenessOpt(
    [
      [135n, 2n, 0n, 0n],
      [145n, 32n, 2n, 2n],
      [14n, 6n, 1n, -4n],
      [148n, 11n, 0n, 6n, 1n, 0n],
      [135n, 0n, 11n, 0n],
      [136n, 7n, 0n, 2n],
      [21n]
    ]
  );
  const p2 = xaBeX64LivenessOpt([[143n, 2n, 0n, 0n], [145n, 16n, 2n, 2n], [144n, 7n, 0n, 2n], [21n]]);
  const p3 = xaBeX64LivenessOpt([[135n, 2n, 0n, 0n], [145n, 32n, 2n, 2n], [43n, 7n, 6n, 2n], [21n]]);
  const n1 = xaBeX64LivenessOpt([[135n, 2n, 0n, 0n], [145n, 32n, 2n, 2n], [136n, 7n, 0n, 2n], [23n, 0n, 2n], [21n]]);
  const n2 = xaBeX64LivenessOpt([[135n, 2n, 0n, 0n], [145n, 32n, 2n, 2n], [136n, 2n, 0n, 2n], [21n]]);
  const n3 = xaBeX64LivenessOpt([[135n, 2n, 0n, 0n], [145n, 32n, 2n, 2n], [3n, 7n, 0n, 2n], [21n]]);
  const n4 = xaBeX64LivenessOpt([[143n, 2n, 0n, 0n], [145n, 16n, 2n, 2n], [136n, 7n, 0n, 2n], [21n]]);
  const n5 = xaBeX64LivenessOpt([[135n, 2n, 0n, 0n], [145n, 32n, 2n, 2n], [43n, 7n, 2n, 2n], [21n]]);
  if (((!(al_truthy(xaBeX64StHasOpP(p1, 145n)))) &&
    (!(al_truthy(xaBeX64StHasOpP(p2, 145n)))) &&
    (!(al_truthy(xaBeX64StHasOpP(p3, 145n)))) &&
    al_truthy(xaBeX64StHasOpP(n1, 145n)) &&
    al_truthy(xaBeX64StHasOpP(n2, 145n)) &&
    al_truthy(xaBeX64StHasOpP(n3, 145n)) &&
    al_truthy(xaBeX64StHasOpP(n4, 145n)) &&
    al_truthy(xaBeX64StHasOpP(n5, 145n)))) {
    return true;
  } else {
    throw new Error("x64 selftest: dead movs{b,w,l}q peephole regression");
  }
}

/** Unit tests (positive and negative) for non-zero guarded `bsf`/`bsr` `mov $imm, r11; cmove` elimination. */
export function xaBeX64PeepCtzSelftest(): unknown {
  const p1 = xaBeX64LivenessOpt(
    [
      [28n, 2n, 2n],
      [5n, "e", ".Lz"],
      [4n, 11n, 64n],
      [78n, 0n, 2n],
      [76n, "e", 0n, 11n],
      [21n],
      [0n, ".Lz"],
      [4n, 0n, 0n],
      [21n]
    ]
  );
  const p2 = xaBeX64LivenessOpt(
    [
      [10n, 2n, 0n],
      [5n, "e", ".Lz"],
      [4n, 11n, 127n],
      [139n, 0n, 2n],
      [76n, "e", 0n, 11n],
      [33n, 0n, 63n],
      [21n],
      [0n, ".Lz"],
      [4n, 0n, 64n],
      [21n]
    ]
  );
  const p3 = xaBeX64LivenessOpt(
    [
      [28n, 1n, 1n],
      [5n, "ne", ".Lhit"],
      [4n, 0n, 0n],
      [21n],
      [0n, ".Lhit"],
      [4n, 11n, 64n],
      [78n, 0n, 1n],
      [76n, "e", 0n, 11n],
      [21n]
    ]
  );
  const n1 = xaBeX64LivenessOpt(
    [
      [28n, 2n, 2n],
      [5n, "ne", ".Lz"],
      [4n, 11n, 64n],
      [78n, 0n, 2n],
      [76n, "e", 0n, 11n],
      [21n],
      [0n, ".Lz"],
      [4n, 0n, 0n],
      [21n]
    ]
  );
  const n2 = xaBeX64LivenessOpt(
    [
      [28n, 6n, 6n],
      [5n, "e", ".Lmid"],
      [28n, 2n, 2n],
      [5n, "e", ".Lz"],
      [0n, ".Lmid"],
      [4n, 11n, 64n],
      [78n, 0n, 2n],
      [76n, "e", 0n, 11n],
      [21n],
      [0n, ".Lz"],
      [4n, 0n, 0n],
      [21n]
    ]
  );
  const n3 = xaBeX64LivenessOpt(
    [
      [28n, 6n, 6n],
      [5n, "e", ".Lz"],
      [4n, 11n, 64n],
      [78n, 0n, 2n],
      [76n, "e", 0n, 11n],
      [21n],
      [0n, ".Lz"],
      [4n, 0n, 0n],
      [21n]
    ]
  );
  const n4 = xaBeX64LivenessOpt(
    [
      [28n, 2n, 2n],
      [5n, "e", ".Lz"],
      [4n, 11n, 64n],
      [78n, 0n, 2n],
      [76n, "e", 0n, 11n],
      [23n, 0n, 11n],
      [21n],
      [0n, ".Lz"],
      [4n, 0n, 0n],
      [21n]
    ]
  );
  const n5 = xaBeX64LivenessOpt(
    [
      [28n, 1n, 1n],
      [5n, "ne", ".Lhit"],
      [7n, ".Lhit"],
      [0n, ".Lhit"],
      [4n, 11n, 64n],
      [78n, 0n, 1n],
      [76n, "e", 0n, 11n],
      [21n]
    ]
  );
  if (((!(al_truthy(xaBeX64StHasOpP(p1, 76n)))) &&
    (!(al_truthy(xaBeX64StHasOpP(p2, 76n)))) &&
    (!(al_truthy(xaBeX64StHasOpP(p3, 76n)))) &&
    al_truthy(xaBeX64StHasOpP(n1, 76n)) &&
    al_truthy(xaBeX64StHasOpP(n2, 76n)) &&
    al_truthy(xaBeX64StHasOpP(n3, 76n)) &&
    al_truthy(xaBeX64StHasOpP(n4, 76n)) &&
    al_truthy(xaBeX64StHasOpP(n5, 76n)))) {
    return true;
  } else {
    throw new Error("x64 selftest: non-zero bsf/bsr cmove peephole regression");
  }
}

/**
 * AIR-L module for the 64-bit rotate idiom selftests (shared shape on both backends): three rotates (or, xor, add
 * combines, both half orders) and seven near misses (counts not summing to 64, a half with a second use, two
 * sources, an arithmetic shift, 32-bit operands, and BigInt `imm-i` counts past the fixnum range in either half,
 * Neon 98cef53d MEDIUM-1) that must keep their shifts.
 */
export function xaBeX64RotSelftestSrc(): unknown {
  return "(air-module rot_mod\n     (func rot_p1 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_p2 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (b i64) (l.shr x (i 1)))\n         (= (a i64) (l.shl x (i 63)))\n         (= (d i64) (l.xor b a))\n         (ret d)))\n     (func rot_p3 ((x i64) (y i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64) (y i64))\n         (= (a i64) (l.shl x (i 7)))\n         (= (b i64) (l.shr x (i 57)))\n         (= (d i64) (l.add b a))\n         (= (e i64) (l.mul d y))\n         (ret e)))\n     (func rot_n1 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 32)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n2 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (= (e i64) (l.add d a))\n         (ret e)))\n     (func rot_n3 ((x i64) (y i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64) (y i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr y (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n4 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.sar x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n5 ((x i32)) -> (i32)\n       (attrs (effects) (caps))\n       (block entry ((x i32))\n         (= (a i32) (l.shl x (i 31)))\n         (= (b i32) (l.shr x (i 1)))\n         (= (d i32) (l.or a b))\n         (ret d)))\n     (func rot_n6 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 4611686018427387904)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n7 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i -9223372036854775808)))\n         (= (d i64) (l.or a b))\n         (ret d))))";
}

/** Counts of the 64-bit rotates `(183 r k)` in an x86-64 IR list, in order. */
// local
function xaBeX64StRor64Cnts(ir: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else if ((pairp(head(ir)) && (head(head(ir)) === 183n))) {
    return xaBeX64StRor64Cnts(tail(ir), cons(nth(2n, head(ir)), acc));
  } else {
    return xaBeX64StRor64Cnts(tail(ir), acc);
  }
}

/**
 * The rotate idiom lowers to one `ror r64, 64-k` with no shift left over (full and fast RA), and every near miss
 * keeps its shifts and gets no rotate. Op 183 sizes and encodes identically with the Win64 and tc-r15 (Android
 * x86-64) object options, where op 182 is the 8-byte page-probe pseudo-op (Neon 98cef53d CRITICAL-1).
 */
export function xaBeX64RotateSelftest(): unknown {
  const pr = xaAirParseStr(xaBeX64RotSelftestSrc());
  const full = (
    al_truthy(head(pr))
      ? xaBeX64CompileMod(tail(pr), new Map(), xaCmodNew(), null)
      : xaAirErr("rot parse")
  );
  const fast = (
    al_truthy(head(pr))
      ? xaBeX64CompileMod(tail(pr), new Map(), xaCmodNew(), true)
      : xaAirErr("rot parse")
  );
  const fi = (al_truthy(xaAirErrP(full)) ? null : nth(0n, tail(full)));
  const ai = (al_truthy(xaAirErrP(fast)) ? null : nth(0n, tail(fast)));
  const r9 = [183n, 9n, 33n];
  if (((!al_truthy(xaAirErrP(full))) &&
    (!al_truthy(xaAirErrP(fast))) &&
    al_equal(xaBeX64StRor64Cnts(nth(0n, fi), null), [33n]) &&
    al_equal(xaBeX64StRor64Cnts(nth(1n, fi), null), [1n]) &&
    al_equal(xaBeX64StRor64Cnts(nth(2n, fi), null), [57n]) &&
    al_equal(xaBeX64StRor64Cnts(nth(0n, ai), null), [33n]) &&
    al_equal(xaBeX64StRor64Cnts(nth(2n, ai), null), [57n]) &&
    (!(al_truthy(xaBeX64StHasOpP(nth(0n, fi), 34n)))) &&
    (!(al_truthy(xaBeX64StHasOpP(nth(0n, fi), 35n)))) &&
    (!(al_truthy(xaBeX64StHasOpP(nth(1n, fi), 34n)))) &&
    (!(al_truthy(xaBeX64StHasOpP(nth(1n, fi), 35n)))) &&
    (xaBeX64StRor64Cnts(nth(3n, fi), null) === null) &&
    al_truthy(xaBeX64StHasOpP(nth(3n, fi), 35n)) &&
    (xaBeX64StRor64Cnts(nth(4n, fi), null) === null) &&
    al_truthy(xaBeX64StHasOpP(nth(4n, fi), 35n)) &&
    (xaBeX64StRor64Cnts(nth(5n, fi), null) === null) &&
    al_truthy(xaBeX64StHasOpP(nth(5n, fi), 35n)) &&
    (xaBeX64StRor64Cnts(nth(6n, fi), null) === null) &&
    al_truthy(xaBeX64StHasOpP(nth(6n, fi), 36n)) &&
    (xaBeX64StRor64Cnts(nth(7n, fi), null) === null) &&
    (xaBeX64StRor64Cnts(nth(8n, fi), null) === null) &&
    (xaBeX64StRor64Cnts(nth(9n, fi), null) === null) &&
    (xaBeX64StRor64Cnts(nth(8n, ai), null) === null) &&
    (xaBeX64StRor64Cnts(nth(9n, ai), null) === null) &&
    (xaInstSize(r9, 0n) === 4n) &&
    (xaInstSizeOpts(r9, 0n, true) === 4n) &&
    al_equal(xaEncInstRawOpts(r9, 0n, new Map(), null, true, true), xaEncRor64Raw(9n, 33n, null)) &&
    al_equal(xaEncInstRawOpts(r9, 0n, new Map(), null, null, true), xaEncInstRaw(r9, 0n, new Map(), null)))) {
    return true;
  } else {
    throw new Error("x64 selftest: 64-bit rotate idiom (ror r64) regression");
  }
}

/** Helper: build a stub AIR-L instruction with op and optional symbolic callee arg. */
// local
function xaBeX64StNhrIns(op: unknown, callee: unknown): unknown {
  return xaAirMkInst(null, op, ((callee === null) ? null : [[sym("imm-sym"), callee]]), null, null, null);
}

/** Helper: build a minimal one-block AIR-L function from an explicit instruction list. */
// local
function xaBeX64StNhrFn(name: unknown, insts: unknown): unknown {
  return xaAirMkFn(
    name,
    null,
    null,
    null,
    null,
    [xaAirMkBlk(null, null, null, insts, xaAirMkTerm(sym("ret"), null, null, null), null)],
    null,
    null,
    null,
    null
  );
}

/** Selftest: no-heap-regs GFP rejects hp/hl-reading RT helpers, l.arena.*, and transitive non-tail callers. */
export function xaBeX64NhrHardenSelftest(): unknown {
  const fnPure = xaBeX64StNhrFn("nhr_pure", null);
  const fnOkcall = xaBeX64StNhrFn("nhr_okcall", [xaBeX64StNhrIns(sym("call"), "nhr_pure")]);
  const fnSbuf = xaBeX64StNhrFn("nhr_sbuf", [xaBeX64StNhrIns(sym("call.rt"), "rt_w1d_strbuf_writable")]);
  const fnEq = xaBeX64StNhrFn("nhr_eq", [xaBeX64StNhrIns(sym("call.rt"), "rt_b_equal")]);
  const fnMap = xaBeX64StNhrFn("nhr_map", [xaBeX64StNhrIns(sym("call.rt"), "rt_b_map_get")]);
  const fnAr = xaBeX64StNhrFn("nhr_ar", [xaBeX64StNhrIns(sym("l.arena.enter"), null)]);
  const fnBadcall = xaBeX64StNhrFn("nhr_badcall", [xaBeX64StNhrIns(sym("call"), "nhr_eq")]);
  const fnDot = xaBeX64StNhrFn("nhr_dot", [
    xaBeX64StNhrIns(sym("call.rt"), "rt_b_f64_vec_dot_u"),
    xaBeX64StNhrIns(sym("call.rt"), "rt_b_f64_vec_sum_u")
  ]);
  const fnAxpy = xaBeX64StNhrFn("nhr_axpy", [xaBeX64StNhrIns(sym("call.rt"), "rt_fbip_f64_vec_axpy_u")]);
  const m = xaBeX64ComputeNhrFns([fnPure, fnOkcall, fnSbuf, fnEq, fnMap, fnAr, fnBadcall, fnDot, fnAxpy]);
  if ((al_truthy(m) &&
    m.has("nhr_pure") &&
    m.has("nhr_okcall") &&
    (!m.has("nhr_sbuf")) &&
    (!m.has("nhr_eq")) &&
    (!m.has("nhr_map")) &&
    (!m.has("nhr_ar")) &&
    (!m.has("nhr_badcall")) &&
    m.has("nhr_dot") &&
    (!m.has("nhr_axpy")))) {
    return true;
  } else {
    throw new Error("x64 selftest: no-heap-regs hardening regression");
  }
}

/** Shared AIR-L fixture exercising exact-width volatile load/store, hardware I/O fences, and legacy fences. */
export function xaBeX64MmioSelftestSrc(): unknown {
  return "(air-module mmio_be_st\n     (func mmio_rw32 ((p ptr) (v i32)) -> (i64)\n       (attrs (effects read write sync) (caps))\n       (block entry ((p ptr) (v i32))\n         (l.store.vol (type i32) p (i 4) v)\n         (l.fence io-rel)\n         (= (r32 i32) (l.load.vol (type i32) p (i 0)))\n         (= (r64 i64) (l.zext (type i64) r32))\n         (l.fence (ord io-acq))\n         (ret r64)))\n     (func mmio_rw64 ((p ptr) (v0 i64) (v1 i64)) -> (i64)\n       (attrs (effects read write sync) (caps))\n       (block entry ((p ptr) (v0 i64) (v1 i64))\n         (l.store.vol (type i64) p (i 0) v0)\n         (l.store.vol (type i64) p (i 8) v1)\n         (l.fence (attr ordering \"io-seq\"))\n         (= (d0 i64) (l.load.vol (type i64) p (i 0)))\n         (= (d1 i64) (l.load.vol (type i64) p (i 0)))\n         (ret d1)))\n     (func mmio_pair64 ((p ptr)) -> (i64)\n       (attrs (effects read sync) (caps))\n       (block entry ((p ptr))\n         (= (a i64) (l.load.vol (type i64) p (i 0)))\n         (= (b i64) (l.load.vol (type i64) p (i 8)))\n         (= (s i64) (l.add a b))\n         (ret s)))\n     (func fence_legacy ((p ptr)) -> (i64)\n       (attrs (effects write sync) (caps))\n       (block entry ((p ptr))\n         (l.fence (ord sc))\n         (l.fence (ord acq))\n         (l.fence (ord rel))\n         (ret (i 0)))))";
}

/** Count non-rbp x86-64 loads (`op 2`) or stores (`op 3`/`142`) in an IR list for MMIO preservation checks. */
// local
function xaBeX64StNonfpMemCnt(ir: unknown, storeP: unknown, n: unknown): unknown {
  if ((ir === null)) {
    return n;
  } else {
    const ins = head(ir);
    const op = head(ins);
    const hit = (
      al_truthy(storeP)
        ? ((al_bool((op === 3n)) || al_bool((op === 142n))) && al_bool((!(nth(1n, ins) === 5n))))
        : (al_bool((op === 2n)) && al_bool((!(nth(2n, ins) === 5n))))
    );
    return xaBeX64StNonfpMemCnt(tail(ir), storeP, (al_truthy(hit) ? al_wrap((n + 1n)) : n));
  }
}

/** Collect opcode-186 fence kinds in order from an x86-64 IR list. */
// local
function xaBeX64StFenceKinds(ir: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else if ((pairp(head(ir)) && (head(head(ir)) === 186n))) {
    return xaBeX64StFenceKinds(tail(ir), cons(nth(1n, head(ir)), acc));
  } else {
    return xaBeX64StFenceKinds(tail(ir), acc);
  }
}

/** Verify x86-64 lowering, peephole preservation, encoding, and sanity checks for volatile MMIO ops and op 186 fences. */
export function xaBeX64MmioSelftest(): unknown {
  const pr = xaAirParseStr(xaBeX64MmioSelftestSrc());
  const full = (
    al_truthy(head(pr))
      ? xaBeX64CompileMod(tail(pr), new Map(), xaCmodNew(), null)
      : xaAirErr("mmio parse")
  );
  const fast = (
    al_truthy(head(pr))
      ? xaBeX64CompileMod(tail(pr), new Map(), xaCmodNew(), true)
      : xaAirErr("mmio parse")
  );
  const fi = (al_truthy(xaAirErrP(full)) ? null : nth(0n, tail(full)));
  const ai = (al_truthy(xaAirErrP(fast)) ? null : nth(0n, tail(fast)));
  const rw32 = ((fi === null) ? null : nth(0n, fi));
  const rw64 = ((fi === null) ? null : nth(1n, fi));
  const rw64P = ((rw64 === null) ? null : xaPeepholeO2(rw64));
  const leg = ((fi === null) ? null : nth(3n, fi));
  if (((!al_truthy(xaAirErrP(full))) &&
    (!al_truthy(xaAirErrP(fast))) &&
    al_truthy(xaBeX64StHasOpP(rw32, 136n)) &&
    al_truthy(xaBeX64StHasOpP(rw32, 135n)) &&
    (!(al_truthy(xaBeX64StHasOpP(rw32, 73n)))) &&
    al_equal(xaBeX64StFenceKinds(rw32, null), [1n, 0n]) &&
    al_equal(xaBeX64StFenceKinds(nth(0n, ai), null), [1n, 0n]) &&
    al_equal(xaBeX64StFenceKinds(rw64, null), [2n]) &&
    (xaBeX64StNonfpMemCnt(rw64, true, 0n) === 2n) &&
    (xaBeX64StNonfpMemCnt(rw64, null, 0n) === 2n) &&
    (xaBeX64StNonfpMemCnt(rw64P, null, 0n) === 2n) &&
    al_truthy(xaBeX64StHasOpP(leg, 73n)) &&
    (xaBeX64StFenceKinds(leg, null) === null) &&
    (xaOpId("fence") === 186n) &&
    (xaInstSize([186n, 0n], 0n) === 3n) &&
    (xaInstSizeOpts([186n, 2n], 0n, true) === 3n) &&
    al_equal(xaEncInstRaw([186n, 0n], 0n, new Map(), null), [xaPk3(15n, 174n, 232n)]) &&
    al_equal(xaEncInstRaw([186n, 1n], 0n, new Map(), null), [xaPk3(15n, 174n, 248n)]) &&
    al_equal(xaEncInstRaw([186n, 2n], 0n, new Map(), null), [xaPk3(15n, 174n, 240n)]) &&
    al_equal(xaGasInst([186n, 0n]), "  lfence\n") &&
    al_equal(xaGasInst([186n, 1n]), "  sfence\n") &&
    al_equal(xaGasInst([186n, 2n]), "  mfence\n") &&
    (xaBeX64ChkOneInst([186n, 0n], 0n, null) === null) &&
    (xaBeX64ChkOneInst([186n, 1n], 0n, null) === null) &&
    (xaBeX64ChkOneInst([186n, 2n], 0n, null) === null) &&
    (!(xaBeX64ChkOneInst([186n, 3n], 0n, null) === null)) &&
    (xaBeX64ChkOneInst([184n, 0n, 1n], 0n, null) === null) &&
    (xaBeX64ChkOneInst([185n, 8n, 1n], 0n, null) === null) &&
    (xaInstSize([184n, 0n, 1n], 0n) === 4n) &&
    (xaInstSize([185n, 8n, 1n], 0n) === 5n))) {
    return true;
  } else {
    throw new Error("x64 selftest: MMIO volatile load/store and op 186 fence regression");
  }
}

/**
 * Verify exact CFG-sound CRF `cs -> r11` demotion across positive (loop, disjoint r11, dead-before-call)
 * and negative (live-across-call, live-on-entry, r11 overlap, dead-write clobber, same-ins, mov-ripr) shapes.
 */
export function xaBeX64CrfDemoteSelftest(): unknown {
  const kept = [cons(-16n, 3n)];
  const pLoop = [
    [0n, "f1"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 8n],
    [3n, 5n, -16n, 3n],
    [1n, 3n, 7n],
    [0n, 1n],
    [23n, 0n, 3n],
    [12n, 6n, 1n],
    [28n, 6n, 6n],
    [5n, "g", 1n],
    [14n, 11n, 7n, 8n],
    [2n, 0n, 11n, 0n],
    [2n, 3n, 5n, -16n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const pCall = [
    [0n, "f2"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 8n],
    [3n, 5n, -16n, 3n],
    [148n, 3n, 7n, 6n, 0n, 0n],
    [3n, 3n, 8n, 0n],
    [9n, "xfn_cal"],
    [2n, 3n, 5n, -16n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const nCall = [
    [0n, "f3"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 8n],
    [3n, 5n, -16n, 3n],
    [1n, 3n, 7n],
    [9n, "xfn_cal"],
    [23n, 0n, 3n],
    [2n, 3n, 5n, -16n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const nEnt = [
    [0n, "f4"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 8n],
    [3n, 5n, -16n, 3n],
    [23n, 0n, 3n],
    [2n, 3n, 5n, -16n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const nOvl = [
    [0n, "f5"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 8n],
    [3n, 5n, -16n, 3n],
    [1n, 3n, 7n],
    [1n, 11n, 6n],
    [23n, 0n, 3n],
    [23n, 0n, 11n],
    [2n, 3n, 5n, -16n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const nDwcs = [
    [0n, "f6"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 8n],
    [3n, 5n, -16n, 3n],
    [1n, 11n, 6n],
    [4n, 3n, 9n],
    [1n, 0n, 11n],
    [2n, 3n, 5n, -16n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const nDw11 = [
    [0n, "f7"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 8n],
    [3n, 5n, -16n, 3n],
    [1n, 3n, 7n],
    [4n, 11n, 9n],
    [1n, 0n, 3n],
    [2n, 3n, 5n, -16n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const nBoth = [
    [0n, "f8"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 8n],
    [3n, 5n, -16n, 3n],
    [1n, 11n, 7n],
    [1n, 3n, 11n],
    [1n, 0n, 3n],
    [2n, 3n, 5n, -16n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const nRipr = [
    [0n, "f9"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 8n],
    [3n, 5n, -16n, 3n],
    [1n, 3n, 7n],
    [17n, "xg", 3n],
    [2n, 3n, 5n, -16n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const r1 = xaBeX64CrfDemoteLoop(pLoop, kept, new Map(), null);
  const r2 = xaBeX64CrfDemoteLoop(pCall, kept, new Map(), null);
  if (((tail(r1) === null) &&
    al_equal(nth(6n, head(r1)), [1n, 11n, 7n]) &&
    al_equal(nth(8n, head(r1)), [23n, 0n, 11n]) &&
    (tail(r2) === null) &&
    al_equal(nth(6n, head(r2)), [148n, 11n, 7n, 6n, 0n, 0n]) &&
    al_equal(nth(7n, head(r2)), [3n, 11n, 8n, 0n]) &&
    al_equal(tail(xaBeX64CrfDemoteLoop(nCall, kept, new Map(), null)), kept) &&
    al_equal(tail(xaBeX64CrfDemoteLoop(nEnt, kept, new Map(), null)), kept) &&
    al_equal(tail(xaBeX64CrfDemoteLoop(nOvl, kept, new Map(), null)), kept) &&
    al_equal(tail(xaBeX64CrfDemoteLoop(nDwcs, kept, new Map(), null)), kept) &&
    al_equal(tail(xaBeX64CrfDemoteLoop(nDw11, kept, new Map(), null)), kept) &&
    al_equal(tail(xaBeX64CrfDemoteLoop(nBoth, kept, new Map(), null)), kept) &&
    al_equal(tail(xaBeX64CrfDemoteLoop(nRipr, kept, new Map(), null)), kept))) {
    return true;
  } else {
    throw new Error("x64 selftest: CRF cs->r11 demotion regression");
  }
}

/**
 * Fixture: a framed allocation-free leaf after the forward peephole folded its epilogue reloads of the never-written
 * `r12`/`r13`, behind a prologue `push-i hdr`. It saves `rbx` (reloaded), `r12`, `r13` and a scratch `rbx` copy at
 * `-56` (never read), then guard-traps to rt_err_i64_val.
 */
// local
function xaBeX64StDssNhrIr(hdr: unknown): unknown {
  return [
    [0n, "f_nhr"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, hdr],
    [12n, 4n, 56n],
    [3n, 5n, -16n, 3n],
    [3n, 5n, -40n, 12n],
    [3n, 5n, -48n, 13n],
    [3n, 5n, -56n, 3n],
    [13n, 6n, 7n],
    [5n, "ne", 1n],
    [2n, 3n, 5n, -16n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n],
    [0n, 1n],
    [1n, 7n, 6n],
    [9n, "rt_err_i64_val"],
    [75n]
  ];
}

/** Dead-slot-store elimination over xa-be-x64-st-dss-nhr-ir `hdr`: the kept-store flags of slots -40, -48 and -56. */
// local
function xaBeX64StDssNhrKept(hdr: unknown): unknown {
  const ir = xaBeX64StDssNhrIr(hdr);
  const out = xaBeX64DssFilter(ir, -8n, -1000000000n, xaBeX64DssScan(ir, new Map()), null);
  return [
    xaBeX64IrHasExactOpP(out, [3n, 5n, -40n, 12n]),
    xaBeX64IrHasExactOpP(out, [3n, 5n, -48n, 13n]),
    xaBeX64IrHasExactOpP(out, [3n, 5n, -56n, 3n])
  ];
}

/**
 * Selftest: dead-slot-store elimination keeps the `r12`/`r13` save slots a no-heap-regs header declares (an error trap
 * makes rt_restore_heap_regs reload them, so dropping a save leaves it loading stale stack bytes into r12/r13), drops
 * them under a plain `push-i 0` header, drops dead local emergency scratch saves even with variadic GC-slot `lea` or
 * another block's `movsd` scratch reuse, and still bails on `lea` into `[safe-slot-min, gc-floor)`.
 */
export function xaBeX64DssNhrSelftest(): unknown {
  const emgIr = [
    [0n, "f_emg"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 2n],
    [12n, 4n, 48n],
    [3n, 5n, -48n, 1n],
    [1n, 1n, 7n],
    [3n, 5n, -40n, 1n],
    [2n, 1n, 5n, -48n],
    [3n, 5n, -48n, 1n],
    [1n, 1n, 6n],
    [3n, 5n, -32n, 1n],
    [2n, 1n, 5n, -48n],
    [14n, 6n, 5n, -24n],
    [4n, 7n, 1n],
    [9n, "rt_b_string_append"],
    [0n, 9n],
    [96n, 5n, -48n, 0n],
    [95n, 0n, 5n, -48n],
    [2n, 0n, 5n, -40n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const emgOut = xaBeX64LivenessOptR3(emgIr, null, null, null, -1000000000n, null);
  const dssGcLea = xaBeX64DssScanEx([[14n, 6n, 5n, -24n], [3n, 5n, -48n, 1n], [21n]], -24n, -1000000000n, new Map());
  const dssRawLea = xaBeX64DssScanEx([[14n, 6n, 5n, -48n], [3n, 5n, -48n, 1n], [21n]], -24n, -1000000000n, new Map());
  const dssFr = [
    sym("x64-frame"),
    true,
    null,
    4n,
    0n,
    5n,
    0n,
    null,
    null,
    new Map(),
    -80n,
    -96n,
    -112n,
    -128n,
    144n,
    144n,
    new Map(),
    null,
    new Map(),
    null,
    0n,
    0n,
    new Map(),
    0n,
    0n,
    new Map(),
    null,
    0n,
    true
  ];
  const dssCatchStr = xaBeX64DeadSlotStores(
    [
      [0n, "f_dss_catch_s"],
      [3n, 5n, -56n, 3n],
      [15n, 0n, ".Lh"],
      [9n, "xfn_risky"],
      [7n, ".Lok"],
      [0n, ".Lok"],
      [21n],
      [0n, ".Lh"],
      [2n, 0n, 5n, -56n],
      [21n]
    ],
    dssFr,
    -1000000000n,
    null
  );
  const dssCatchInt = xaBeX64DeadSlotStores(
    [
      [0n, "f_dss_catch_i"],
      [3n, 5n, -56n, 3n],
      [15n, 0n, 7n],
      [9n, "xfn_risky"],
      [7n, 8n],
      [0n, 8n],
      [21n],
      [0n, 7n],
      [2n, 0n, 5n, -56n],
      [21n]
    ],
    dssFr,
    -1000000000n,
    null
  );
  const dssCfgDead = xaBeX64DeadSlotStores(
    [
      [0n, "f_dss_cfg_dead"],
      [3n, 5n, -56n, 3n],
      [7n, ".Lb1"],
      [0n, ".Lb1"],
      [3n, 5n, -56n, 1n],
      [2n, 0n, 5n, -56n],
      [21n]
    ],
    dssFr,
    -1000000000n,
    null
  );
  const dssUfr = [
    sym("x64-frame"),
    null,
    null,
    0n,
    0n,
    0n,
    0n,
    ["rbx", "r14", "r15"],
    [cons("rbx", -16n), cons("r14", -24n), cons("r15", -32n)],
    new Map(),
    -48n,
    -64n,
    -80n,
    -96n,
    96n,
    104n,
    new Map(),
    null,
    new Map(),
    null,
    0n,
    0n,
    new Map(),
    0n,
    8n,
    new Map(),
    null,
    0n,
    true
  ];
  const dssTrap = xaBeX64DeadSlotStores(
    [
      [0n, "f_dss_trap"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [12n, 4n, 96n],
      [3n, 5n, -16n, 3n],
      [3n, 5n, -24n, 14n],
      [3n, 5n, -32n, 15n],
      [3n, 5n, -40n, 1n],
      [70n, 3n, 528n],
      [9n, "rt_err_type"],
      [75n]
    ],
    dssUfr,
    -1000000000n,
    null
  );
  if ((al_equal(xaBeX64StDssNhrKept(1515870806n), [true, true, null]) &&
    al_equal(xaBeX64StDssNhrKept(1515870800n), [true, null, null]) &&
    al_equal(xaBeX64StDssNhrKept(1515870726n), [null, true, null]) &&
    al_equal(xaBeX64StDssNhrKept(0n), [null, null, null]) &&
    (!(al_truthy(xaBeX64IrHasExactOpP(emgOut, [3n, 5n, -48n, 1n])))) &&
    (!(al_truthy(xaBeX64IrHasExactOpP(emgOut, [2n, 1n, 5n, -48n])))) &&
    (!(al_eq(dssGcLea, sym("bail")))) &&
    al_eq(dssRawLea, sym("bail")) &&
    al_truthy(xaBeX64IrHasExactOpP(dssCatchStr, [3n, 5n, -56n, 3n])) &&
    al_truthy(xaBeX64IrHasExactOpP(dssCatchInt, [3n, 5n, -56n, 3n])) &&
    (!(al_truthy(xaBeX64IrHasExactOpP(dssCfgDead, [3n, 5n, -56n, 3n])))) &&
    al_truthy(xaBeX64IrHasExactOpP(dssCfgDead, [3n, 5n, -56n, 1n])) &&
    al_truthy(xaBeX64IrHasExactOpP(dssTrap, [3n, 5n, -16n, 3n])) &&
    al_truthy(xaBeX64IrHasExactOpP(dssTrap, [3n, 5n, -24n, 14n])) &&
    al_truthy(xaBeX64IrHasExactOpP(dssTrap, [3n, 5n, -32n, 15n])) &&
    (!(al_truthy(xaBeX64IrHasExactOpP(dssTrap, [3n, 5n, -40n, 1n])))))) {
    return true;
  } else {
    throw new Error("x64 selftest: dead-slot-store / emergency-scratch liveness regression failed");
  }
}

/**
 * Golden SIB vector move encodings `(ins . hex)` (xa-enc-vsib-raw): rbp / r13 bases at disp 0 keep a disp8 0, rsp /
 * r12 bases and r12 / r13 indexes, REX.R/X/B and VEX ~R/~X/~B, disp8 and disp32, both SSE and both VEX.256 kinds.
 */
// local
function xaBeX64StVsibGolden(): unknown {
  return [
    cons([210n, 0n, 0n, 1n, 0n, 0n, 0n], "660f100408"),
    cons([210n, 15n, 5n, 1n, 0n, 0n, 0n], "66440f107c0d00"),
    cons([210n, 0n, 13n, 0n, 0n, 0n, 1n], "f3410f6f440500"),
    cons([210n, 8n, 13n, 12n, -129n, 3n, 1n], "f3470f6f84e57fffffff"),
    cons([211n, 4n, 0n, 7n, 127n, 3n, 0n], "660f117cc47f"),
    cons([211n, 12n, 13n, 15n, 128n, 0n, 3n], "c4017e7fbc2c80000000"),
    cons([210n, 0n, 0n, 1n, 0n, 0n, 2n], "c4e17d100408")
  ];
}

/** True when every golden case of `gs` passes the MIR checker and encodes to its bytes at its size-table length. */
// local
function xaBeX64StVsibGoldenOk(gs: unknown): unknown {
  if ((gs === null)) {
    return true;
  } else if (al_truthy((() => {
    const chs = xaEncInstRaw(head(head(gs)), 0n, new Map(), null);
    return (
      al_equal(xaChunksToHexSafe(reverse(chs)), tail(head(gs))) &&
      (
        al_bool((xaInstSize(head(head(gs)), 0n) === xaEncChunksLen(chs, 0n))) &&
        al_bool((xaBeX64ChkOneInst(head(head(gs)), 0n, null) === null))
      )
    );
  })())) {
    return xaBeX64StVsibGoldenOk(tail(gs));
  } else {
    return null;
  }
}

/**
 * Size-table mismatches (from `bad`) over encodings n..16127 of the SIB vector move matrix: bases {rax, rbp, rsp, r8,
 * r12, r13} x indexes {rax, rcx, rbp, r8, r12, r13} x xmm {0, 7, 8, 15} x scales {1, 8} x displacements {0, 8, 127,
 * 128, -128, -129, 4096} x kinds 0..3 x load / store.
 */
// local
function xaBeX64StVsibMatrix(n: unknown, bad: unknown): unknown {
  if ((n >= 16128n)) {
    return bad;
  } else {
    const q1 = al_wrap(al_div(n, 6n));
    const q2 = al_wrap(al_div(q1, 6n));
    const q3 = al_wrap(al_div(q2, 4n));
    const q4 = al_wrap(al_div(q3, 2n));
    const q5 = al_wrap(al_div(q4, 7n));
    const b = nth(al_mod(n, 6n), [0n, 5n, 4n, 8n, 12n, 13n]);
    const i = nth(al_mod(q1, 6n), [0n, 1n, 5n, 8n, 12n, 13n]);
    const x = nth(al_mod(q2, 4n), [0n, 7n, 8n, 15n]);
    const sc = al_wrap((3n * al_mod(q3, 2n)));
    const d = nth(al_mod(q4, 7n), [0n, 8n, 127n, 128n, -128n, -129n, 4096n]);
    const k = al_mod(q5, 4n);
    const ins = ((al_wrap(al_div(q5, 4n)) === 0n) ? [210n, x, b, i, d, sc, k] : [211n, b, i, x, d, sc, k]);
    return xaBeX64StVsibMatrix(al_wrap((n + 1n)), (
      (xaInstSize(ins, 0n) === xaEncChunksLen(xaEncInstRaw(ins, 0n, new Map(), null), 0n))
        ? bad
        : al_wrap((bad + 1n))
    ));
  }
}

/**
 * Vector address selection (xa-be-x64-v-mem-addr) over vregs b (r13), i (r12), sp (rsp) and a spilled s: `(base idx
 * disp sc)` with the scratch-r11 load it emits, or nil when the address needs the slow path.
 */
// local
function xaBeX64StVsibAddr(ob: unknown, oo: unknown, ext: unknown): unknown {
  const fr = [
    sym("x64-frame"),
    null,
    null,
    0n,
    0n,
    0n,
    0n,
    null,
    null,
    new Map(),
    -16n,
    -24n,
    -32n,
    -40n,
    48n,
    48n,
    new Map(),
    null,
    new Map(),
    null,
    0n,
    0n,
    new Map(),
    0n,
    0n,
    new Map()
  ];
  const vm = mapPut(mapPut(mapPut(mapPut(new Map(), "s", 3n), "sp", 2n), "i", 1n), "b", 0n);
  const lm = mapPut(mapPut(mapPut(mapPut(new Map(), 3n, [sym("gc-slot"), 2n]), 2n, "rsp"), 1n, "r12"), 0n, "r13");
  const ad = xaBeX64VMemAddr(ob, oo, ext, lm, vm, fr, [null, null, xaCmodNew()]);
  if ((ad === null)) {
    return null;
  } else {
    return [nth(0n, ad), nth(1n, ad), nth(2n, ad), nth(3n, ad), nth(0n, nth(4n, ad))];
  }
}

/**
 * AIR fixture for the vector offset fold (xa-be-x64-vsib-fold-fn): o and p fold into their vector uses, q keeps a
 * non-vector use and r is returned, so both stay.
 */
// local
function xaBeX64StVsibFoldSrc(): unknown {
  return "(air-module vf\n     (func vf ((b val) (x i64) (y i64)) -> (i64)\n       (attrs (effects read write) (caps))\n       (block entry ((b val) (x i64) (y i64))\n         (= (o i64) (l.add x (i 24)))\n         (= (p i64) (l.sub x (i 8)))\n         (= (q i64) (l.add (i 16) y))\n         (= (r i64) (l.add y (i 8)))\n         (= (v (v f64 2)) (v.load (type (v f64 2)) b o))\n         (v.store (type (v f64 2)) b p v)\n         (= (w (v f64 2)) (v.load (type (v f64 2)) b q))\n         (= (z i64) (l.add r q))\n         (ret z))))";
}

/**
 * Selftest of the SIB vector moves 210 / 211: golden encodings, the size table over the whole encoding matrix, MIR
 * checker rejections (rsp index, kind, scale), address selection (swap, spill, displacement limits) and the fold.
 */
export function xaBeX64VsibSelftest(): unknown {
  const pr = xaAirParseStr(xaBeX64StVsibFoldSrc());
  const fn0 = (al_truthy(head(pr)) ? head(xaAirModFuncs(tail(pr))) : null);
  const fn1 = ((fn0 === null) ? null : xaBeX64VsibFoldFn(fn0));
  const ins1 = ((fn1 === null) ? null : xaAirBlkInsts(al_vec_ref(xaAirFnBlocks(fn1), 0n)));
  const vt1 = ((fn1 === null) ? null : xaAirFnValtbl(fn1));
  if ((al_truthy(xaBeX64StVsibGoldenOk(xaBeX64StVsibGolden())) &&
    (xaBeX64StVsibMatrix(0n, 0n) === 0n) &&
    (!(xaBeX64ChkOneInst([210n, 0n, 8n, 4n, 0n, 0n, 0n], 0n, null) === null)) &&
    (!(xaBeX64ChkOneInst([211n, 8n, 4n, 0n, 0n, 0n, 1n], 0n, null) === null)) &&
    (!(xaBeX64ChkOneInst([210n, 0n, 8n, 1n, 0n, 0n, 4n], 0n, null) === null)) &&
    (!(xaBeX64ChkOneInst([211n, 8n, 1n, 0n, 0n, 4n, 0n], 0n, null) === null)) &&
    al_equal(xaBeX64StVsibAddr([sym("var"), "b"], [sym("var"), "i"], null), [13n, 12n, 0n, 0n, null]) &&
    al_equal(xaBeX64StVsibAddr([sym("var"), "b"], [sym("var"), "i"], [[sym("imm-i"), -129n]]), [13n, 12n, -129n, 0n, null]) &&
    al_equal(xaBeX64StVsibAddr([sym("var"), "b"], [sym("var"), "sp"], null), [4n, 13n, 0n, 0n, null]) &&
    al_equal(xaBeX64StVsibAddr([sym("var"), "s"], [sym("var"), "i"], [[sym("imm-i"), 8n]]), [11n, 12n, 8n, 0n, [[2n, 11n, 5n, -32n]]]) &&
    al_equal(xaBeX64StVsibAddr([sym("var"), "b"], [sym("imm-i"), 4096n], null), [13n, -1n, 4096n, 0n, null]) &&
    (xaBeX64StVsibAddr([sym("var"), "b"], [sym("imm-i"), 4294967296n], null) === null) &&
    (xaBeX64StVsibAddr([sym("var"), "b"], [sym("var"), "i"], [[sym("imm-i"), 2147483648n]]) === null) &&
    (xaBeX64StVsibAddr([sym("var"), "s"], [sym("var"), "s"], null) === null) &&
    (!(ins1 === null)) &&
    (al_len(ins1) === 6n) &&
    al_equal(tail(xaAirInstArgs(al_vec_ref(ins1, 2n))), [[sym("var"), "b"], [sym("var"), "x"], [sym("imm-i"), 24n]]) &&
    al_equal(tail(xaAirInstArgs(al_vec_ref(ins1, 3n))), [[sym("var"), "b"], [sym("var"), "x"], [sym("var"), "v"], [sym("imm-i"), -8n]]) &&
    al_equal(tail(xaAirInstArgs(al_vec_ref(ins1, 4n))), [[sym("var"), "b"], [sym("var"), "q"]]) &&
    (xaAirVValEntry("o", vt1) === null) &&
    al_equal(nth(4n, xaAirVValEntry("z", vt1)), 5n))) {
    return true;
  } else {
    throw new Error("x64 selftest: SIB vector move (210 / 211) encoding, selection or offset fold regression");
  }
}

/**
 * AIR fixture of the 256-bit `f64` lowerings the dual-width loop vectorizer emits: loads, broadcasts of a parameter and
 * of an immediate, `v.sub`, `v.div`, `v.sqrt`, `v.mul`, a store, `v.zeroupper`, and the `avx2-fma` CPU select.
 */
// local
function xaBeX64StAvx2Src(): unknown {
  return "(air-module avx2_ops (attrs privileged)\n     (func t_v4 ((p ptr) (k f64)) -> (i64)\n       (attrs (effects read write sync) noguard)\n       (block b0 ((p ptr) (k f64))\n         (= (h b1) (l.cpu.has (sym avx2-fma)))\n         (= (a (vec f64 4)) (v.load (type (vec f64 4)) p (i 0)))\n         (= (b (vec f64 4)) (v.load (type (vec f64 4)) p (i 32)))\n         (= (c (vec f64 4)) (v.broadcast (type (vec f64 4)) k))\n         (= (d (vec f64 4)) (v.broadcast (type (vec f64 4)) (f 0.5)))\n         (= (e (vec f64 4)) (v.sub a b))\n         (= (f (vec f64 4)) (v.div e c))\n         (= (g (vec f64 4)) (v.sqrt f))\n         (= (q (vec f64 4)) (v.mul g d))\n         (v.store (type (vec f64 4)) p (i 64) q)\n         (v.zeroupper)\n         (= (r i64) (l.zext (type i64) h))\n         (ret r))))";
}

/** True when some IR list of `irs` contains opcode `op`. */
// local
function xaBeX64StIrsOpP(irs: unknown, op: bigint): unknown {
  if ((irs === null)) {
    return null;
  } else if (al_truthy(xaBeX64IrHasOpP(head(irs), op))) {
    return true;
  } else {
    return xaBeX64StIrsOpP(tail(irs), op);
  }
}

/** True when IR list `ir` loads the cached `rt_has_avx2_fma` flag into a GPR (`(16 r "rt_has_avx2_fma")`). */
// local
function xaBeX64StAvx2FlagP(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) && (head(head(ir)) === 16n) && al_equal(nth(2n, head(ir)), "rt_has_avx2_fma"))) {
    return true;
  } else {
    return xaBeX64StAvx2FlagP(tail(ir));
  }
}

/**
 * Golden encodings `(ins . hex)` of the 256-bit `vsubpd` / `vdivpd` (VEX.256 66 0F 5C / 5E) and `vsqrtpd` (51) forms,
 * low and high registers (VEX ~R / ~X / ~B), each equal to the GNU as encoding of the same instruction.
 */
// local
function xaBeX64StAvx2Golden(): unknown {
  return [
    cons([212n, 0n, 1n, 2n], "c4e1755cc2"),
    cons([212n, 8n, 9n, 10n], "c441355cc2"),
    cons([213n, 15n, 0n, 15n], "c4417d5eff"),
    cons([213n, 3n, 12n, 4n], "c4e11d5edc"),
    cons([214n, 0n, 1n], "c4e17d51c1"),
    cons([214n, 12n, 9n], "c4417d51e1"),
    cons([214n, 2n, 15n], "c4c17d51d7")
  ];
}

/** The loop self-test fixtures of xa-air-opt-lv-st-ms-src after the loop pass (dual-width `f64` rewrites), or nil. */
// local
function xaBeX64StAvx2LoopMod(): unknown {
  const pr = xaAirParseStr(("(air-module lv_st (attrs privileged)\n" + (xaAirOptLvStMsSrc() + ")\n")));
  if (al_truthy(head(pr))) {
    return xaAirOptLoopMod(tail(pr));
  } else {
    return null;
  }
}

/**
 * Address forms (xa-be-x64-v-mem-form) of `(bg og b-var otag oimm d0)` cases and their expected forms: every form, a
 * spilled base and offset (the dual-width compile crash), an rsp pair, a non-variable spilled base and displacements
 * outside the signed 32-bit range.
 */
// local
function xaBeX64StAvx2Forms(): unknown {
  return [
    cons([0n, -1n, true, sym("imm-i"), 8n, 0n], sym("imm")),
    cons([-1n, -1n, true, sym("imm-i"), 8n, 0n], sym("imm-r11")),
    cons([-1n, -1n, null, sym("imm-i"), 8n, 0n], null),
    cons([0n, 1n, true, sym("var"), null, 0n], sym("sib")),
    cons([0n, 4n, true, sym("var"), null, 0n], sym("sib-swap")),
    cons([4n, 4n, true, sym("var"), null, 0n], null),
    cons([-1n, 1n, true, sym("var"), null, 0n], sym("b11")),
    cons([-1n, 4n, true, sym("var"), null, 0n], sym("b11-swap")),
    cons([-1n, 1n, null, sym("var"), null, 0n], null),
    cons([0n, -1n, true, sym("var"), null, 0n], sym("o11")),
    cons([-1n, -1n, true, sym("var"), null, 0n], null),
    cons([0n, 1n, true, sym("var"), null, 2147483648n], null),
    cons([0n, -1n, true, sym("imm-i"), 2147483648n, 0n], null),
    cons([0n, 1n, true, sym("imm-f"), null, 0n], null)
  ];
}

/** True when every case of `cs` (xa-be-x64-st-avx2-forms) gets its expected address form. */
// local
function xaBeX64StAvx2FormsOk(cs: unknown): unknown {
  if ((cs === null)) {
    return true;
  } else if (al_truthy((() => {
    const a = head(head(cs));
    return al_eq(xaBeX64VMemForm(nth(0n, a), nth(1n, a), nth(2n, a), nth(3n, a), nth(4n, a), nth(5n, a)), tail(head(cs)));
  })())) {
    return xaBeX64StAvx2FormsOk(tail(cs));
  } else {
    return null;
  }
}

/**
 * AIR fixture for the synthetic-allocation checks of xa-be-x64-st-avx2-unlowered: a 256-bit load, `f64` broadcast, add
 * and store, a 128-bit load and a 256-bit `i64` broadcast.
 */
// local
function xaBeX64StAvx2AllocSrc(): unknown {
  return "(air-module avx2_alloc (attrs privileged)\n     (func t_al ((p ptr) (q ptr) (o i64) (k f64)) -> ()\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr) (q ptr) (o i64) (k f64))\n         (= (a (vec f64 4)) (v.load (type (vec f64 4)) p o))\n         (= (b (vec f64 4)) (v.broadcast (type (vec f64 4)) k))\n         (= (c (vec f64 4)) (v.add a b))\n         (v.store (type (vec f64 4)) q o c)\n         (= (h (vec f64 2)) (v.load (type (vec f64 2)) p o))\n         (= (n (vec f64 4)) (v.min a c))\n         (= (m (vec i64 4)) (v.broadcast (type (vec i64 4)) o))\n         (= (g (vec i8 32)) (v.broadcast (type (vec i8 32)) o))\n         (= (e (vec f32 8)) (v.broadcast (type (vec f32 8)) (f 1.5)))\n         (ret))))";
}

/** Name -> vreg id map giving the names of `ns` the ids i, i + 1, ... in order. */
// local
function xaBeX64StAvx2Vmap(ns: unknown, i: bigint, m: unknown): unknown {
  if ((ns === null)) {
    return m;
  } else {
    return xaBeX64StAvx2Vmap(tail(ns), al_wrap((i + 1n)), mapPut(m, head(ns), i));
  }
}

/**
 * Location map (vreg id -> location) of the fixture's values p q o k a b c h n m g e (ids 0..11) from `locs`, nil
 * entries left unallocated.
 */
// local
function xaBeX64StAvx2Locs(locs: unknown, i: bigint, m: unknown): unknown {
  if ((locs === null)) {
    return m;
  } else if ((head(locs) === null)) {
    return xaBeX64StAvx2Locs(tail(locs), al_wrap((i + 1n)), m);
  } else {
    return xaBeX64StAvx2Locs(tail(locs), al_wrap((i + 1n)), mapPut(m, i, head(locs)));
  }
}

/**
 * Which fixture instructions (indexes 0..8) xa-be-x64-wide-inst-bad-p reports under the locations `locs`, as a list
 * of booleans.
 */
// local
function xaBeX64StAvx2Bad(insts: unknown, valtbl: unknown, vmap: unknown, locs: unknown): unknown {
  return xaBeX64StAvx2BadGo(insts, valtbl, vmap, xaBeX64StAvx2Locs(locs, 0n, new Map()), 8n, null);
}

/** Reports of fixture instructions 0..k under the location map `lm`, consed onto `acc` in index order. */
// local
function xaBeX64StAvx2BadGo(insts: unknown, valtbl: unknown, vmap: unknown, lm: unknown, k: bigint, acc: unknown): unknown {
  if ((k < 0n)) {
    return acc;
  } else {
    return xaBeX64StAvx2BadGo(insts, valtbl, vmap, lm, al_wrap((k - 1n)), cons(xaBeX64WideInstBadP(al_vec_ref(insts, k), valtbl, vmap, lm), acc));
  }
}

/**
 * Synthetic-allocation checks of the AVX2 dual-width fallback test (xa-be-x64-wide-inst-bad-p): with everything in
 * registers only the 256-bit min (no dual-width arm emits one) and the `f32` splat of a literal are reported; a load
 * whose base and offset both sit in stack slots is reported while one spilled address operand (loaded into r11) is
 * not; an `i64` splat lowers from a register or a slot (through r11) but a `u8` splat only from a register; a spilled
 * 256-bit result or operand and an unallocated stored value are reported; a 128-bit load never is. Returns the
 * failure list.
 */
// local
function xaBeX64StAvx2Unlowered(): unknown {
  const pr = xaAirParseStr(xaBeX64StAvx2AllocSrc());
  const fn = (al_truthy(head(pr)) ? head(xaAirModFuncs(tail(pr))) : null);
  const insts = ((fn === null) ? null : xaAirBlkInsts(al_vec_ref(xaAirFnBlocks(fn), 0n)));
  const vt = ((fn === null) ? null : xaAirFnValtbl(fn));
  const vm = xaBeX64StAvx2Vmap(["p", "q", "o", "k", "a", "b", "c", "h", "n", "m", "g", "e"], 0n, new Map());
  const rs = ["rdi", "rsi", "rdx", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"];
  const sl0 = [sym("raw-slot"), 0n];
  const sl1 = [sym("raw-slot"), 1n];
  const sl2 = [sym("raw-slot"), 2n, sym("simd")];
  if ((insts === null)) {
    return [sym("avx2-alloc-parse")];
  } else {
    const __th_1 = null;
    const __th_2 = cons(
      (al_truthy(xaBeX64StAvx2FormsOk(xaBeX64StAvx2Forms())) ? null : [sym("avx2-mem-forms")]),
      __th_1
    );
    const __th_3 = cons(
      (
        al_equal(xaBeX64StAvx2Bad(insts, vt, vm, rs), [null, null, null, null, null, true, null, null, true])
          ? null
          : [sym("avx2-alloc-regs")]
      ),
      __th_2
    );
    const __th_4 = cons(
      (
        al_equal(xaBeX64StAvx2Bad(insts, vt, vm, [sl0, "rsi", sl1, "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"]), [true, null, null, null, null, true, null, true, true])
          ? null
          : [sym("avx2-alloc-both-spilled")]
      ),
      __th_3
    );
    const __th_5 = cons(
      (
        al_equal(xaBeX64StAvx2Bad(insts, vt, vm, [sl0, "rsi", "rdx", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"]), [null, null, null, null, null, true, null, null, true])
          ? null
          : [sym("avx2-alloc-base-spilled")]
      ),
      __th_4
    );
    return cons(
      (
        al_equal(xaBeX64StAvx2Bad(insts, vt, vm, ["rdi", "rsi", "rdx", "xmm0", sl2, "xmm2", null, "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"]), [true, null, true, true, null, true, null, null, true])
          ? null
          : [sym("avx2-alloc-vector-spilled")]
      ),
      __th_5
    );
  }
}

/**
 * AVX2 dual-width regression checks (part of xa-be-x64-simd-selftest): golden 212 / 213 / 214 encodings, the checked
 * 256-bit lowering of every op the vectorizer emits (the `avx2-fma` select as one flag load), the fallback test on
 * synthetic allocations (xa-be-x64-st-avx2-unlowered), and a vectorized dual-width loop module that keeps its 256-bit
 * arm under the full allocator and, under the fast allocator (no spill-free proof), compiles with every select sent to
 * its 128-bit arm. Returns the failure list (nil when all pass).
 */
export function xaBeX64Avx2DualSelftest(): unknown {
  const pr = xaAirParseStr(xaBeX64StAvx2Src());
  const res = (
    al_truthy(head(pr))
      ? xaBeX64CompileModFullOpts(tail(pr), new Map(), xaCmodNew(), null, true, true, true)
      : xaAirErr("parse")
  );
  const ir = (al_truthy(xaAirErrP(res)) ? null : nth(0n, nth(0n, tail(res))));
  const lm = xaBeX64StAvx2LoopMod();
  const full = (
    (lm === null)
      ? xaAirErr("loop")
      : xaBeX64CompileModFullOpts(lm, new Map(), xaCmodNew(), null, true, true, true)
  );
  const fast = (
    (lm === null)
      ? xaAirErr("loop")
      : xaBeX64CompileModFullOpts(lm, new Map(), xaCmodNew(), true, true, true, true)
  );
  const firs = (al_truthy(xaAirErrP(full)) ? null : nth(0n, tail(full)));
  const sirs = (al_truthy(xaAirErrP(fast)) ? null : nth(0n, tail(fast)));
  const __th_1 = xaBeX64StAvx2Unlowered();
  const __th_2 = cons(
    (al_truthy(xaBeX64StVsibGoldenOk(xaBeX64StAvx2Golden())) ? null : [sym("avx2-golden")]),
    __th_1
  );
  const __th_3 = cons((al_truthy(xaAirErrP(res)) ? [sym("avx2-ops"), tail(res)] : null), __th_2);
  const __th_4 = cons(
    (
      (al_truthy(xaBeX64IrHasOpP(ir, 212n)) &&
        al_truthy(xaBeX64IrHasOpP(ir, 213n)) &&
        al_truthy(xaBeX64IrHasOpP(ir, 214n)) &&
        al_truthy(xaBeX64IrHasOpP(ir, 165n)) &&
        al_truthy(xaBeX64IrHasOpP(ir, 109n)) &&
        al_truthy(xaBeX64IrHasOpP(ir, 105n)) &&
        al_truthy(xaBeX64StAvx2FlagP(ir)))
        ? null
        : [sym("avx2-lowering"), ir]
    ),
    __th_3
  );
  const __th_5 = cons((al_truthy(xaAirErrP(full)) ? [sym("avx2-loop-full"), tail(full)] : null), __th_4);
  const __th_6 = cons((al_truthy(xaAirErrP(fast)) ? [sym("avx2-loop-fast"), tail(fast)] : null), __th_5);
  const __th_7 = cons(
    (
      (al_truthy(xaBeX64StIrsOpP(firs, 105n)) &&
        al_truthy(xaBeX64StIrsOpP(firs, 108n)) &&
        al_truthy(xaBeX64StIrsOpP(firs, 109n)))
        ? null
        : [sym("avx2-loop-ymm")]
    ),
    __th_6
  );
  return cons(
    (
      ((sirs === null) ||
        al_truthy(xaBeX64StIrsOpP(sirs, 105n)) ||
        al_truthy(xaBeX64StIrsOpP(sirs, 108n)) ||
        al_truthy(xaBeX64StIrsOpP(sirs, 109n)) ||
        al_truthy(xaBeX64StIrsOpP(sirs, 212n)))
        ? [sym("avx2-loop-fast-strip")]
        : null
    ),
    __th_7
  );
}

/**
 * Verify x86-64 `raw-mv` / multi-return liveness and callee-saved remapping invariants: with `mv-ret-p = t` and zero
 * TC ops, `liveness-opt-r3` preserves `rdx`/`rcx`/`r8` defs before `ret` and `remap-callee-saved-ex` refuses to remap
 * `rbx` onto a live `r8` return value (while `mv-ret-p = nil` drops/remaps them, keeping the check non-vacuous).
 */
export function xaBeX64RawMvPeepSelftest(): unknown {
  const lvIr = [[0n, "xfn_rmv_lv"], [4n, 0n, 8n], [4n, 2n, 16n], [4n, 1n, 24n], [4n, 8n, 32n], [21n]];
  const lvMv = xaBeX64LivenessOptR3(lvIr, null, null, null, null, true);
  const lvSv = xaBeX64LivenessOptR3(lvIr, null, null, null, null, null);
  const frCs = [
    sym("x64-frame"),
    null,
    null,
    0n,
    0n,
    0n,
    1n,
    null,
    [cons("rbx", -16n)],
    new Map(),
    -32n,
    -48n,
    -64n,
    -80n,
    96n,
    96n,
    new Map(),
    null,
    new Map(),
    null,
    0n,
    0n,
    new Map(),
    0n,
    0n,
    new Map()
  ];
  const rcsIr = [
    [0n, "xfn_rmv_rcs"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 8n],
    [3n, 5n, -16n, 3n],
    [4n, 8n, 7n],
    [4n, 10n, 1n],
    [4n, 9n, 2n],
    [4n, 0n, 3n],
    [4n, 1n, 4n],
    [4n, 2n, 5n],
    [1n, 3n, 7n],
    [23n, 0n, 6n],
    [23n, 0n, 7n],
    [23n, 0n, 9n],
    [23n, 0n, 10n],
    [23n, 1n, 2n],
    [23n, 0n, 1n],
    [23n, 0n, 2n],
    [1n, 2n, 3n],
    [2n, 3n, 5n, -16n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const rcsMv = xaBeX64RemapCalleeSavedEx(rcsIr, frCs, null, null, null, true);
  const rcsSv = xaBeX64RemapCalleeSavedEx(rcsIr, frCs, null, null, null, null);
  const ppK63 = xaBeX64PostPeepRaw(
    [
      [0n, "xfn_pp_k63"],
      [4n, 0n, 9223372036854775808n],
      [28n, 0n, 0n],
      [5n, "s", 1n],
      [4n, 0n, 222n],
      [21n],
      [0n, 1n],
      [4n, 0n, 111n],
      [21n]
    ]
  );
  const ppK64 = xaBeX64PostPeepRaw(
    [
      [0n, "xfn_pp_k64"],
      [4n, 0n, 18446744073709551616n],
      [28n, 0n, 0n],
      [5n, "e", 1n],
      [4n, 0n, 222n],
      [21n],
      [0n, 1n],
      [4n, 0n, 111n],
      [21n]
    ]
  );
  const ppPos = xaBeX64PostPeepRaw(
    [
      [0n, "xfn_pp_pos"],
      [4n, 0n, 42n],
      [28n, 0n, 0n],
      [5n, "s", 1n],
      [4n, 0n, 222n],
      [21n],
      [0n, 1n],
      [4n, 0n, 111n],
      [21n]
    ]
  );
  const ok = (
    al_truthy(xaBeX64IrHasExactOpP(lvMv, [4n, 2n, 16n]))
      ? (
        al_truthy(xaBeX64IrHasExactOpP(lvMv, [4n, 1n, 24n]))
          ? (
            al_truthy(xaBeX64IrHasExactOpP(lvMv, [4n, 8n, 32n]))
              ? (
                (!(al_truthy(xaBeX64IrHasExactOpP(lvSv, [4n, 8n, 32n]))))
                  ? (
                    al_truthy(xaBeX64IrHasExactOpP(rcsMv, [3n, 5n, -16n, 3n]))
                      ? (
                        (!(al_truthy(xaBeX64IrHasExactOpP(rcsMv, [1n, 8n, 7n]))))
                          ? (
                            (!(al_truthy(xaBeX64IrHasExactOpP(rcsSv, [3n, 5n, -16n, 3n]))))
                              ? (
                                al_truthy(xaBeX64IrHasExactOpP(rcsSv, [1n, 8n, 7n]))
                                  ? (
                                    al_truthy(xaBeX64IrHasExactOpP(ppK63, [5n, "s", 1n]))
                                      ? (
                                        al_truthy(xaBeX64IrHasExactOpP(ppK64, [5n, "e", 1n]))
                                          ? (
                                            al_bool((!(al_truthy(xaBeX64IrHasExactOpP(ppPos, [5n, "s", 1n]))))) &&
                                            (
                                              al_eq(xaBeX64PeepStaticJcc("e", [sym("test-rr"), 0n, 0n], [cons(0n, 18446744073709551616n)]), sym("taken")) &&
                                              al_bool((xaBeX64RtFixedArity1("rt_b_sys_random_bytes") === 1n))
                                            )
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
  if (al_truthy(ok)) {
    return true;
  } else {
    throw new Error("x64 raw-mv peephole/RCS selftest failed");
  }
}

/**
 * Verify `xa-be-x64-drop-noop-tmpsave` drops closed no-op scratch brackets for unwritten GPRs while keeping writes,
 * post-bracket reads, upward-exposed block reads, below-gc-floor rbp escapes, and already-defined GPRs untouched.
 */
export function xaBeX64NoopTmpsaveSelftest(): unknown {
  const fr = [
    sym("x64-frame"),
    true,
    null,
    4n,
    0n,
    5n,
    0n,
    null,
    null,
    mapPut(mapPut(new Map(), 1n, -48n), 0n, -56n),
    -80n,
    -96n,
    -112n,
    -128n,
    144n,
    144n,
    new Map(),
    null,
    new Map(),
    null,
    0n,
    0n,
    new Map(),
    0n,
    0n,
    new Map(),
    null,
    0n,
    true
  ];
  const irPos = [
    [0n, "xfn_nts_pos"],
    [14n, 2n, 5n, -40n],
    [3n, 5n, -96n, 1n],
    [148n, 0n, 2n, 11n, 0n, 11n],
    [2n, 1n, 5n, -96n],
    [21n]
  ];
  const outPos = xaBeX64DropNoopTmpsave(irPos, fr, -1000000000n, null);
  const irWr = [[0n, "xfn_nts_wr"], [3n, 5n, -96n, 1n], [4n, 1n, 7n], [2n, 1n, 5n, -96n], [21n]];
  const outWr = xaBeX64DropNoopTmpsave(irWr, fr, -1000000000n, null);
  const irRd = [
    [0n, "xfn_nts_rd"],
    [3n, 5n, -96n, 1n],
    [148n, 0n, 2n, 11n, 0n, 11n],
    [2n, 1n, 5n, -96n],
    [2n, 6n, 5n, -96n],
    [21n]
  ];
  const outRd = xaBeX64DropNoopTmpsave(irRd, fr, -1000000000n, null);
  const irUe = [
    [0n, "xfn_nts_ue"],
    [3n, 5n, -96n, 1n],
    [148n, 0n, 2n, 11n, 0n, 11n],
    [2n, 1n, 5n, -96n],
    [0n, 1n],
    [2n, 6n, 5n, -96n],
    [21n]
  ];
  const outUe = xaBeX64DropNoopTmpsave(irUe, fr, -1000000000n, null);
  const irEsc = [
    [0n, "xfn_nts_esc"],
    [14n, 2n, 5n, -96n],
    [3n, 5n, -96n, 1n],
    [148n, 0n, 2n, 11n, 0n, 11n],
    [2n, 1n, 5n, -96n],
    [21n]
  ];
  const outEsc = xaBeX64DropNoopTmpsave(irEsc, fr, -1000000000n, null);
  const irDef = [
    [0n, "xfn_nts_def"],
    [4n, 1n, 9n],
    [3n, 5n, -96n, 1n],
    [148n, 0n, 2n, 11n, 0n, 11n],
    [2n, 1n, 5n, -96n],
    [21n]
  ];
  const outDef = xaBeX64DropNoopTmpsave(irDef, fr, -1000000000n, null);
  const ok = (
    (!(al_truthy(xaBeX64IrHasExactOpP(outPos, [3n, 5n, -96n, 1n]))))
      ? (
        (!(al_truthy(xaBeX64IrHasExactOpP(outPos, [2n, 1n, 5n, -96n]))))
          ? (
            al_truthy(xaBeX64IrHasExactOpP(outPos, [148n, 0n, 2n, 11n, 0n, 11n]))
              ? (
                al_truthy(xaBeX64IrHasExactOpP(outWr, [3n, 5n, -96n, 1n]))
                  ? (
                    al_truthy(xaBeX64IrHasExactOpP(outWr, [2n, 1n, 5n, -96n]))
                      ? (
                        al_truthy(xaBeX64IrHasExactOpP(outRd, [3n, 5n, -96n, 1n]))
                          ? (
                            al_truthy(xaBeX64IrHasExactOpP(outRd, [2n, 1n, 5n, -96n]))
                              ? (
                                al_truthy(xaBeX64IrHasExactOpP(outUe, [3n, 5n, -96n, 1n]))
                                  ? (
                                    al_truthy(xaBeX64IrHasExactOpP(outUe, [2n, 1n, 5n, -96n]))
                                      ? (
                                        al_truthy(xaBeX64IrHasExactOpP(outEsc, [3n, 5n, -96n, 1n]))
                                          ? (
                                            al_truthy(xaBeX64IrHasExactOpP(outEsc, [2n, 1n, 5n, -96n]))
                                              ? (
                                                al_truthy(xaBeX64IrHasExactOpP(outDef, [3n, 5n, -96n, 1n]))
                                                  ? xaBeX64IrHasExactOpP(outDef, [2n, 1n, 5n, -96n])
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
  if ((al_truthy(ok) &&
    al_truthy(xaBeX64LvSetccZtestSelftest()) &&
    al_truthy(xaBeX64Nosb2ImmSelftest()))) {
    return true;
  } else {
    throw new Error("x64 noop-tmpsave selftest failed");
  }
}

/**
 * Verify `xa-be-x64-lv-rw-setcc` skips non-invertible parity `setp`+`cmove` without crashing and
 * `xa-be-x64-lv-ztest-scan` preserves `test r, r; je L` when target `L` reads RFLAGS.
 */
export function xaBeX64LvSetccZtestSelftest(): unknown {
  const irSetp = [[0n, "xfn_setp_cmove"], [140n, "p", 8n], [141n, 8n], [28n, 8n, 8n], [76n, "e", 0n, 1n], [21n]];
  const outSetp = xaBeX64LivenessOpt(irSetp);
  const irZfl = [
    [0n, "xfn_ztest_fl"],
    [4n, 8n, 0n],
    [11n, 0n, 1n],
    [28n, 8n, 8n],
    [5n, "e", 10n],
    [4n, 0n, 99n],
    [21n],
    [0n, 10n],
    [76n, "e", 0n, 1n],
    [21n]
  ];
  const outZfl = xaBeX64LivenessOpt(irZfl);
  const irZok = [
    [0n, "xfn_ztest_ok"],
    [4n, 8n, 0n],
    [11n, 0n, 1n],
    [28n, 8n, 8n],
    [5n, "e", 10n],
    [4n, 0n, 99n],
    [21n],
    [0n, 10n],
    [4n, 0n, 7n],
    [21n]
  ];
  const outZok = xaBeX64LivenessOpt(irZok);
  if ((al_truthy(xaBeX64IrHasExactOpP(outSetp, [140n, "p", 8n])) &&
    al_truthy(xaBeX64IrHasExactOpP(outSetp, [76n, "e", 0n, 1n])) &&
    al_truthy(xaBeX64IrHasExactOpP(outZfl, [28n, 8n, 8n])) &&
    al_truthy(xaBeX64IrHasExactOpP(outZfl, [5n, "e", 10n])) &&
    (!(al_truthy(xaBeX64IrHasExactOpP(outZok, [28n, 8n, 8n])))) &&
    al_truthy(xaBeX64IrHasExactOpP(outZok, [7n, 10n])))) {
    return true;
  } else {
    throw new Error("x64 lv setcc-parity / ztest live-flags selftest failed");
  }
}

/** Verify `xa-be-x64-avx-exit-live` steps to the exact first backedge in a multi-backedge block and fails closed on mismatch. */
export function xaBeX64AvxExitLiveSelftest(): unknown {
  const rev = [
    [21n],
    [5n, "g", 9n],
    [12n, 7n, 1n],
    [4n, 6n, 0n],
    [23n, 0n, 6n],
    [5n, "l", 9n],
    [10n, 3n, 8000n],
    [11n, 3n, 8n]
  ];
  const l2b = mapPut(new Map(), 9n, 0n);
  const lim = new Array(al_idx(1n)).fill(1n);
  const el = xaBeX64AvxExitLive(rev, 5n, 1n, [5n, "l", 9n], l2b, lim, 1n);
  const mis = xaBeX64AvxExitLive(rev, 1n, 1n, [5n, "l", 9n], l2b, lim, 1n);
  const neg = xaBeX64AvxExitLive(rev, -1n, 1n, [5n, "l", 9n], l2b, lim, 1n);
  if (((!((el & 64n) === 0n)) && (!((el & 128n) === 0n)) && (mis === -1n) && (neg === -1n))) {
    return true;
  } else {
    throw new Error("x64 avx-exit-live selftest failed");
  }
}

/**
 * Verify `xa-air-opt-no-sb2-mod` preserves instruction `facts`/`attrs` order on non-branch `l.eq sb 2` rewrites
 * (passing `xa-air-verify-str` round-trip) and `xa-be-x64-imm-op-p` rejects out-of-range BigInt `imm-i` literals.
 */
export function xaBeX64Nosb2ImmSelftest(): unknown {
  const src = ("(air-module m_nosb2_st\n" + "  (func f ((a val) (b val)) -> (val)\n" + "    (block entry ((a val) (b val))\n" + "      (= (sb i64) (l.tc.load (type i64) (sym sandbox)))\n" + "      (= (c b1) (l.eq sb (i 2)) (attr k0 \"fix\"))\n" + "      (= (r val) (l.select c a b))\n" + "      (ret r))))");
  const pr = xaAirParseStr(src);
  const m1 = (al_truthy(xaAirErrP(pr)) ? null : xaAirOptNoSb2Mod(tail(pr)));
  const v1 = ((m1 === null) ? null : xaAirVerifyModOpts(m1, null));
  const v2 = ((m1 === null) ? null : xaAirVerifyStr(xaAirPrintMod(m1)));
  const ins0 = (
    (m1 === null)
      ? null
      : al_vec_ref(xaAirBlkInsts(al_vec_ref(xaAirFnBlocks(head(xaAirModFuncs(m1))), 0n)), 0n)
  );
  const okSb = (
    (!(ins0 === null))
      ? (
        al_truthy(head(v1))
          ? (
            al_truthy(head(v2))
              ? ((xaAirInstFacts(ins0) === null) ? xaAirVHasAttrP(xaAirInstAttrs(ins0), "k0") : null)
              : null
          )
          : null
      )
      : null
  );
  const okImm = (
    al_truthy(xaBeX64ImmOpP([sym("imm-i"), 42n], new Map()))
      ? (
        al_truthy(xaBeX64ImmOpP([sym("imm-bool"), true], new Map()))
          ? (
            al_truthy(xaBeX64ImmOpP([sym("imm-nil")], new Map()))
              ? al_bool((!(al_truthy(xaBeX64ImmOpP([sym("imm-i"), 100000000000000000000n], new Map())))))
              : null
          )
          : null
      )
      : null
  );
  if ((al_truthy(okSb) && al_truthy(okImm))) {
    return true;
  } else {
    throw new Error("x64 nosb2 facts/attrs or imm-op bigint selftest failed");
  }
}

