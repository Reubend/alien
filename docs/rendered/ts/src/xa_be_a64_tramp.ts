// [Alien pure view (ts) | 49 fns, 0 structs | 0 effectful]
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

/** Selftest helper: check whether an AArch64 IR list contains an instruction matching an exact tuple. */
export function xaBeA64IrHasExactOpP(ir: unknown, pat: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if (al_equal(head(ir), pat)) {
    return true;
  } else {
    return xaBeA64IrHasExactOpP(tail(ir), pat);
  }
}

/** Selftest helper: count occurrences of a given mnemonic in an AArch64 IR list. */
export function xaBeA64IrCountOpLoop(ir: unknown, op: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return acc;
  } else if ((pairp(head(ir)) && al_eq(head(head(ir)), op))) {
    return xaBeA64IrCountOpLoop(tail(ir), op, al_wrap((acc + 1n)));
  } else {
    return xaBeA64IrCountOpLoop(tail(ir), op, acc);
  }
}

/** Concatenate a module's per-function IR lists. */
export function xaBeA64NeonCatIrs(irs: unknown, acc: unknown): unknown {
  if ((irs === null)) {
    return acc;
  } else {
    return xaBeA64NeonCatIrs(tail(irs), xaAppendFast(acc, head(irs)));
  }
}

/** Emit an AArch64 C-ABI entry trampoline using target-default LSE (Darwin/iOS-sim on, else LL/SC). */
export function xaBeA64EmitCTrampCore(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown, libP: unknown, tgtDesc: unknown): unknown {
  const lseP = (
    al_bool((!(tgtDesc === null))) &&
    (al_equal(xaTgtOs(tgtDesc), "darwin") || al_equal(xaTgtOs(tgtDesc), "ios-sim"))
  );
  return xaBeA64EmitCTrampCoreLse(cSym, alienFn, params, retTy, libP, tgtDesc, lseP);
}

/** Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR label, LSE toggle, and outlining toggle. */
export function xaBeA64EmitExportCTrampLblOptsLseOut(exportDecl: unknown, libPfx: unknown, tgtDesc: unknown, alienFnLbl: unknown, libP: unknown, lseP: unknown, outP: unknown): unknown {
  const cSym = xaFfiExpCSym(exportDecl);
  const alienFn = (stringp(alienFnLbl) ? alienFnLbl : al_str(xaFfiExpAlienFn(exportDecl)));
  const params = xaFfiExpParams(exportDecl);
  const retTy = xaFfiExpRet(exportDecl);
  const onErr = xaFfiExpOnError(exportDecl);
  return xaBeA64EmitCTrampCoreLseErrOpt(cSym, alienFn, params, retTy, libP, tgtDesc, lseP, onErr, outP);
}

/** Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR function label, and LSE toggle. */
export function xaBeA64EmitExportCTrampLblOptsLse(exportDecl: unknown, libPfx: unknown, tgtDesc: unknown, alienFnLbl: unknown, libP: unknown, lseP: unknown): unknown {
  return xaBeA64EmitExportCTrampLblOptsLseOut(exportDecl, libPfx, tgtDesc, alienFnLbl, libP, lseP, null);
}

/** Emit an AArch64 C-ABI export trampoline with explicit lib-p mode and resolved AIR function label. */
export function xaBeA64EmitExportCTrampLblOpts(exportDecl: unknown, libPfx: unknown, tgtDesc: unknown, alienFnLbl: unknown, libP: unknown): unknown {
  const lseP = (
    al_bool((!(tgtDesc === null))) &&
    (al_equal(xaTgtOs(tgtDesc), "darwin") || al_equal(xaTgtOs(tgtDesc), "ios-sim"))
  );
  return xaBeA64EmitExportCTrampLblOptsLse(exportDecl, libPfx, tgtDesc, alienFnLbl, libP, lseP);
}

/** Emit an AArch64 C-ABI export trampoline targeting resolved AIR label alien-fn-lbl (defaults to --lib mode). */
export function xaBeA64EmitExportCTrampLbl(exportDecl: unknown, libPfx: unknown, tgtDesc: unknown, alienFnLbl: unknown): unknown {
  return xaBeA64EmitExportCTrampLblOpts(exportDecl, libPfx, tgtDesc, alienFnLbl, true);
}

/** Tail-recursively emit AArch64 internal-linkage C-ABI trampolines for static ffi-callback descriptors. */
export function xaBeA64EmitCallbackTrampsLoop(cbs: unknown, libP: unknown, tgtDesc: unknown, fnLblMap: unknown, lseP: unknown, acc: unknown): unknown {
  if ((cbs === null)) {
    return reverse(acc);
  } else {
    const cb = head(cbs);
    const cbLbl = nth(0n, cb);
    const afn = nth(1n, cb);
    const params = nth(2n, cb);
    const retTy = nth(3n, cb);
    const k = stringDowncase(al_str(afn));
    const hit = ((fnLblMap === null) ? null : xaSbGet(k, fnLblMap));
    const flbl = ((hit === null) ? xaBeA64FnLbl(k, fnLblMap) : head(tail(hit)));
    const tir = xaBeA64EmitCTrampCoreLse(cbLbl, flbl, params, retTy, libP, tgtDesc, lseP);
    return xaBeA64EmitCallbackTrampsLoop(tail(cbs), libP, tgtDesc, fnLblMap, lseP, xaRevPrepend(tir, acc));
  }
}

/** Emit AArch64 static internal-linkage C-ABI callback trampolines with explicit LSE toggle. */
export function xaBeA64EmitCallbackTrampsLse(cbs: unknown, libP: unknown, tgtDesc: unknown, fnLblMap: unknown, lseP: unknown): unknown {
  return xaBeA64EmitCallbackTrampsLoop(cbs, libP, tgtDesc, fnLblMap, lseP, null);
}

/** Emit AArch64 static internal-linkage C-ABI callback trampolines for all ffi-callback descriptors. */
export function xaBeA64EmitCallbackTramps(cbs: unknown, libP: unknown, tgtDesc: unknown, fnLblMap: unknown): unknown {
  const lseP = (
    al_bool((!(tgtDesc === null))) &&
    (al_equal(xaTgtOs(tgtDesc), "darwin") || al_equal(xaTgtOs(tgtDesc), "ios-sim"))
  );
  return xaBeA64EmitCallbackTrampsLoop(cbs, libP, tgtDesc, fnLblMap, lseP, null);
}

/** Emit an AArch64 C-ABI export trampoline using the export-decl's alien-fn name directly. */
export function xaBeA64EmitExportCTramp(exportDecl: unknown, libPfx: unknown, tgtDesc: unknown): unknown {
  return xaBeA64EmitExportCTrampLbl(exportDecl, libPfx, tgtDesc, al_str(xaFfiExpAlienFn(exportDecl)));
}

/** Emit the 5 core C-ABI library lifecycle wrapper symbols (plus 13 R2 ext-bytes wrappers when `eb-p`) plus rt_lib_run_init_on_tc. */
export function xaBeA64EmitLibLifecycleWrappersOpt(libPfx: unknown, ebP: unknown): unknown {
  const pfx = (stringp(libPfx) ? libPfx : "");
  const savedRegs = xaAppendFast([cons(29n, 32n), cons(30n, 40n)], xaBeA64TrampRegPairs(19n, 28n, 48n, null));
  const frameSz = 128n;
  const a0 = [[sym("lbl"), "rt_lib_run_init_on_tc"]];
  const a1 = (() => {
    const __th_1 = a0;
    const __th_2 = xaBeA64EmitAddOffOnto(31n, 31n, al_wrap((0n - frameSz)), 17n, __th_1);
    const __th_3 = xaBeA64TrampSaveRegs(sym("x"), savedRegs, __th_2);
    const __th_4 = cons([sym("mov-rr"), 28n, 0n], __th_3);
    const __th_5 = xaBeA64EmitLoadOffOnto(sym("x"), 27n, 28n, 70016n, 17n, __th_4);
    const __th_6 = xaBeA64EmitLoadOffOnto(sym("x"), 26n, 28n, 70024n, 17n, __th_5);
    const __th_7 = cons([sym("movz"), 19n, 7n, 0n], __th_6);
    const __th_8 = cons([sym("movz"), 20n, 7n, 0n], __th_7);
    const __th_9 = cons([sym("movz"), 21n, 7n, 0n], __th_8);
    const __th_10 = cons([sym("movz"), 22n, 7n, 0n], __th_9);
    const __th_11 = xaBeA64EmitAddOffOnto(29n, 31n, 16n, 17n, __th_10);
    const __th_12 = cons([sym("str-x"), 31n, 29n, 0n], __th_11);
    const __th_13 = cons([sym("stur-x"), 31n, 29n, -8n], __th_12);
    const __th_14 = xaBeA64EmitStoreOffOnto(sym("x"), 29n, 28n, 344n, 17n, __th_13);
    const __th_15 = cons([sym("add-i"), 16n, 31n, 0n], __th_14);
    const __th_16 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 352n, 17n, __th_15);
    const __th_17 = cons([sym("adr-lbl"), 16n, ".Lrt_a64_init_catch"], __th_16);
    const __th_18 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 360n, 17n, __th_17);
    const __th_19 = cons([sym("movz"), 16n, 3n, 0n], __th_18);
    const __th_20 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 320n, 17n, __th_19);
    const __th_21 = cons([sym("bl"), "rt_lib_init_globals_on_tc"], __th_20);
    const __th_22 = xaBeA64EmitStoreOffOnto(sym("x"), 27n, 28n, 70016n, 17n, __th_21);
    const __th_23 = xaBeA64EmitStoreOffOnto(sym("x"), 26n, 28n, 70024n, 17n, __th_22);
    const __th_24 = cons([sym("movz"), 0n, 0n, 0n], __th_23);
    const __th_25 = cons([sym("b"), ".Lrt_a64_init_done"], __th_24);
    const __th_26 = cons([sym("lbl"), ".Lrt_a64_init_catch"], __th_25);
    const __th_27 = cons([sym("movz"), 19n, 7n, 0n], __th_26);
    const __th_28 = cons([sym("movz"), 20n, 7n, 0n], __th_27);
    const __th_29 = cons([sym("movz"), 21n, 7n, 0n], __th_28);
    const __th_30 = cons([sym("movz"), 22n, 7n, 0n], __th_29);
    const __th_31 = xaBeA64EmitLoadOffOnto(sym("x"), 29n, 28n, 344n, 17n, __th_30);
    const __th_32 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, 352n, 17n, __th_31);
    const __th_33 = cons([sym("add-i"), 31n, 16n, 0n], __th_32);
    const __th_34 = cons([sym("bl"), "rt_ffi_set_last_err_val"], __th_33);
    const __th_35 = cons([sym("movz"), 0n, 0n, 0n], __th_34);
    const __th_36 = cons([sym("bl"), "rt_ffi_cleanup_unwind"], __th_35);
    const __th_37 = xaBeA64EmitStoreOffOnto(sym("x"), 27n, 28n, 70016n, 17n, __th_36);
    const __th_38 = xaBeA64EmitStoreOffOnto(sym("x"), 26n, 28n, 70024n, 17n, __th_37);
    const __th_39 = cons([sym("movn"), 0n, 0n, 0n], __th_38);
    const __th_40 = cons([sym("lbl"), ".Lrt_a64_init_done"], __th_39);
    const __th_41 = xaBeA64TrampLoadRegs(sym("x"), savedRegs, __th_40);
    const __th_42 = xaBeA64EmitAddOffOnto(31n, 31n, frameSz, 17n, __th_41);
    return cons([sym("ret")], __th_42);
  })();
  return xaAppendFast(
    [
      [sym("lbl"), (pfx + "alien_abi_version")],
      [sym("movz"), 0n, 1n, 0n],
      [sym("ret")],
      [sym("lbl"), (pfx + "alien_lib_init")],
      [sym("b"), "rt_lib_init"],
      [sym("lbl"), (pfx + "alien_lib_thread_detach")],
      [sym("b"), "rt_lib_thread_detach"],
      [sym("lbl"), (pfx + "alien_lib_shutdown")],
      [sym("b"), "rt_lib_shutdown"],
      [sym("lbl"), (pfx + "alien_last_error")],
      [sym("b"), "rt_lib_last_error"]
    ],
    xaAppendFast(
      (
        al_truthy(ebP)
          ? [
            [sym("lbl"), (pfx + "alien_ext_bytes_registry_init")],
            [sym("b"), "rt_lib_ext_bytes_registry_init"],
            [sym("lbl"), (pfx + "alien_ext_bytes_bind_registry")],
            [sym("b"), "rt_lib_ext_bytes_bind_registry"],
            [sym("lbl"), (pfx + "alien_ext_bytes_disable_host_reg")],
            [sym("b"), "rt_lib_ext_bytes_disable_host_reg"],
            [sym("lbl"), (pfx + "alien_ext_bytes_set_va_cap")],
            [sym("b"), "rt_lib_ext_bytes_set_va_cap"],
            [sym("lbl"), (pfx + "alien_ext_bytes_va_reserve")],
            [sym("b"), "rt_lib_ext_bytes_va_reserve"],
            [sym("lbl"), (pfx + "alien_ext_bytes_va_release")],
            [sym("b"), "rt_lib_ext_bytes_va_release"],
            [sym("lbl"), (pfx + "alien_ext_bytes_va_quarantine_raw")],
            [sym("b"), "rt_lib_ext_bytes_va_quarantine_raw"],
            [sym("lbl"), (pfx + "alien_ext_bytes_register")],
            [sym("b"), "rt_lib_ext_bytes_register"],
            [sym("lbl"), (pfx + "alien_ext_bytes_pin")],
            [sym("b"), "rt_lib_ext_bytes_pin"],
            [sym("lbl"), (pfx + "alien_ext_bytes_unpin")],
            [sym("b"), "rt_lib_ext_bytes_unpin"],
            [sym("lbl"), (pfx + "alien_ext_bytes_revoke")],
            [sym("b"), "rt_lib_ext_bytes_revoke"],
            [sym("lbl"), (pfx + "alien_ext_bytes_force_revoke_tag")],
            [sym("b"), "rt_lib_ext_bytes_force_revoke_tag"],
            [sym("lbl"), (pfx + "alien_ext_bytes_force_revoke_thread")],
            [sym("b"), "rt_lib_ext_bytes_force_revoke_thread"]
          ]
          : null
      ),
      reverse(a1)
    )
  );
}

/** Compatibility wrapper emitting all 18 AArch64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes). */
export function xaBeA64EmitLibLifecycleWrappers(libPfx: unknown): unknown {
  return xaBeA64EmitLibLifecycleWrappersOpt(libPfx, true);
}

/**
 * Emit the C-ABI `rt_thr_pthread_start(desc)` start routine for Linux --lib/.o runtime threads created with
 * pthread_create: desc is the {entry, arg, tc, 0} block from rt_pal_spawn_thread. Saves x19..x30 and d8..d15, installs
 * x28 = tc (TPIDR_EL0 stays glibc's thread pointer), loads hp/hl, defaults the stack guard, scrubs the root registers,
 * runs entry(arg) with x29 = 0, restores, and returns NULL so the thread exits through glibc and stays joinable.
 */
export function xaBeA64EmitPthreadStartTramp(): unknown {
  const gprs = xaAppendFast([cons(29n, 0n), cons(30n, 8n)], xaBeA64TrampRegPairs(19n, 28n, 16n, null));
  const fprs = xaBeA64TrampRegPairs(8n, 15n, 96n, null);
  const a0 = [[sym("lbl"), "rt_thr_pthread_start"]];
  const a1 = (() => {
    const __th_1 = a0;
    const __th_2 = xaBeA64EmitAddOffOnto(31n, 31n, -176n, 17n, __th_1);
    const __th_3 = xaBeA64TrampSaveRegs(sym("x"), gprs, __th_2);
    const __th_4 = xaBeA64TrampSaveRegs(sym("d"), fprs, __th_3);
    const __th_5 = cons([sym("str-x"), 0n, 31n, 160n], __th_4);
    const __th_6 = cons([sym("ldr-x"), 28n, 0n, 16n], __th_5);
    const __th_7 = cons([sym("str-x"), 28n, 28n, 0n], __th_6);
    const __th_8 = cons([sym("ldr-x"), 27n, 28n, 16n], __th_7);
    const __th_9 = cons([sym("ldr-x"), 26n, 28n, 24n], __th_8);
    const __th_10 = cons([sym("ldr-x"), 16n, 28n, 504n], __th_9);
    const __th_11 = cons([sym("cmp-i"), 16n, 0n], __th_10);
    const __th_12 = cons([sym("bcond"), "ne", ".La_thr_start_sg_ok"], __th_11);
    const __th_13 = cons([sym("sub-i12"), 16n, 31n, 64n], __th_12);
    const __th_14 = cons([sym("str-x"), 16n, 28n, 504n], __th_13);
    const __th_15 = cons([sym("lbl"), ".La_thr_start_sg_ok"], __th_14);
    const __th_16 = cons([sym("ldr-x"), 9n, 0n, 0n], __th_15);
    const __th_17 = cons([sym("ldr-x"), 0n, 0n, 8n], __th_16);
    const __th_18 = cons([sym("movz"), 29n, 0n, 0n], __th_17);
    const __th_19 = cons([sym("movz"), 19n, 7n, 0n], __th_18);
    const __th_20 = cons([sym("movz"), 20n, 7n, 0n], __th_19);
    const __th_21 = cons([sym("movz"), 21n, 7n, 0n], __th_20);
    const __th_22 = cons([sym("movz"), 22n, 7n, 0n], __th_21);
    const __th_23 = cons([sym("blr"), 9n], __th_22);
    const __th_24 = xaBeA64TrampLoadRegs(sym("d"), fprs, __th_23);
    const __th_25 = xaBeA64TrampLoadRegs(sym("x"), gprs, __th_24);
    const __th_26 = xaBeA64EmitAddOffOnto(31n, 31n, 176n, 17n, __th_25);
    const __th_27 = cons([sym("movz"), 0n, 0n, 0n], __th_26);
    return cons([sym("ret")], __th_27);
  })();
  return reverse(a1);
}

/** Emit the Darwin standalone C-ABI `_main(argc, argv)` entrypoint using public libSystem APIs (zero `svc`, x18 preserved). */
export function xaBeA64EmitDarwinMainSized(entryFnLbl: unknown, tgtDesc: unknown, nurseryBytes: unknown): unknown {
  const _chk = (
    ((!(tgtDesc === null)) && al_truthy(xaTgtDarwinP(tgtDesc)))
      ? true
      : (() => { throw new Error("xa-be-a64-emit-darwin-main requires aarch64-apple-darwin target"); })()
  );
  const savedRegs = xaAppendFast([cons(29n, 32n), cons(30n, 40n)], xaBeA64TrampRegPairs(19n, 28n, 48n, null));
  const frameSz = 128n;
  const failLbl = ".Ldarwin_main_fail";
  const doneLbl = ".Ldarwin_main_done";
  const a0 = [[sym("lbl"), "main"]];
  const a1 = (() => {
    const __th_1 = a0;
    const __th_2 = xaBeA64EmitAddOffOnto(31n, 31n, al_wrap((0n - frameSz)), 17n, __th_1);
    const __th_3 = xaBeA64TrampSaveRegs(sym("x"), savedRegs, __th_2);
    const __th_4 = cons([sym("mov-rr"), 19n, 0n], __th_3);
    return cons([sym("mov-rr"), 20n, 1n], __th_4);
  })();
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("bl"), "rt_pal_futex_table_init"], __th_1);
    const __th_3 = cons([sym("cmp-i"), 0n, 0n], __th_2);
    return cons([sym("bcond"), "lt", failLbl], __th_3);
  })();
  const a3 = (() => {
    const __th_1 = a2;
    const __th_2 = cons([sym("movz"), 0n, 0n, 0n], __th_1);
    const __th_3 = xaBeA64EmitImm64Onto(1n, 131072n, __th_2);
    const __th_4 = cons([sym("movz"), 2n, 3n, 0n], __th_3);
    const __th_5 = cons([sym("movz"), 3n, 4098n, 0n], __th_4);
    const __th_6 = cons([sym("movn"), 4n, 0n, 0n], __th_5);
    const __th_7 = cons([sym("movz"), 5n, 0n, 0n], __th_6);
    const __th_8 = cons([sym("bl"), "mmap"], __th_7);
    const __th_9 = cons([sym("cmn-i"), 0n, 1n], __th_8);
    const __th_10 = cons([sym("bcond"), "eq", failLbl], __th_9);
    const __th_11 = cons([sym("mov-rr"), 28n, 0n], __th_10);
    return cons([sym("str-x"), 28n, 28n, 0n], __th_11);
  })();
  const a4 = (() => {
    const __th_1 = a3;
    const __th_2 = cons([sym("bl"), "pthread_self"], __th_1);
    const __th_3 = cons([sym("mov-rr"), 21n, 0n], __th_2);
    const __th_4 = cons([sym("mov-rr"), 0n, 21n], __th_3);
    const __th_5 = cons([sym("bl"), "pthread_get_stackaddr_np"], __th_4);
    const __th_6 = cons([sym("mov-rr"), 22n, 0n], __th_5);
    const __th_7 = cons([sym("mov-rr"), 0n, 21n], __th_6);
    const __th_8 = cons([sym("bl"), "pthread_get_stacksize_np"], __th_7);
    const __th_9 = cons([sym("sub-r"), 22n, 22n, 0n], __th_8);
    const __th_10 = xaBeA64EmitAddOffOnto(22n, 22n, 65536n, 17n, __th_9);
    return xaBeA64EmitStoreOffOnto(sym("x"), 22n, 28n, 504n, 17n, __th_10);
  })();
  const a5 = (() => {
    const __th_1 = a4;
    const __th_2 = cons([sym("mov-rr"), 0n, 19n], __th_1);
    const __th_3 = cons([sym("mov-rr"), 1n, 20n], __th_2);
    const __th_4 = xaBeA64EmitImm64Onto(2n, nurseryBytes, __th_3);
    const __th_5 = cons([sym("bl"), "rt_init_main_tc"], __th_4);
    const __th_6 = xaBeA64EmitLoadOffOnto(sym("x"), 27n, 28n, 70016n, 17n, __th_5);
    const __th_7 = xaBeA64EmitLoadOffOnto(sym("x"), 26n, 28n, 70024n, 17n, __th_6);
    const __th_8 = cons([sym("movz"), 19n, 7n, 0n], __th_7);
    const __th_9 = cons([sym("movz"), 20n, 7n, 0n], __th_8);
    const __th_10 = cons([sym("movz"), 21n, 7n, 0n], __th_9);
    const __th_11 = cons([sym("movz"), 22n, 7n, 0n], __th_10);
    const __th_12 = xaBeA64EmitAddOffOnto(29n, 31n, 16n, 17n, __th_11);
    const __th_13 = cons([sym("str-x"), 31n, 29n, 0n], __th_12);
    const __th_14 = cons([sym("stur-x"), 31n, 29n, -8n], __th_13);
    const __th_15 = cons([sym("bl"), "rt_sigaction_ign_pipe"], __th_14);
    const __th_16 = cons([sym("bl"), "xa_init_program"], __th_15);
    return cons([sym("bl"), "rt_freeze_const_globals"], __th_16);
  })();
  const a5b = (
    (stringp(entryFnLbl) && (al_len(entryFnLbl) > 0n))
      ? cons([sym("bl"), entryFnLbl], a5)
      : cons([sym("movz"), 0n, 0n, 0n], a5)
  );
  const a5c = (() => {
    const __th_1 = a5b;
    const __th_2 = cons([sym("tst-bm"), 0n, 0n, 2n], __th_1);
    const __th_3 = cons([sym("sbfm"), 16n, 0n, 3n, 63n], __th_2);
    const __th_4 = cons([sym("movz"), 17n, 0n, 0n], __th_3);
    const __th_5 = cons([sym("csel"), 0n, 16n, 17n, "eq"], __th_4);
    return cons([sym("b"), doneLbl], __th_5);
  })();
  const a6 = (() => {
    const __th_1 = a5c;
    const __th_2 = cons([sym("lbl"), failLbl], __th_1);
    const __th_3 = cons([sym("movz"), 0n, 1n, 0n], __th_2);
    const __th_4 = cons([sym("lbl"), doneLbl], __th_3);
    const __th_5 = xaBeA64TrampLoadRegs(sym("x"), savedRegs, __th_4);
    const __th_6 = xaBeA64EmitAddOffOnto(31n, 31n, frameSz, 17n, __th_5);
    return cons([sym("ret")], __th_6);
  })();
  return reverse(a6);
}

/** Preserve the default nursery size for callers that emit a Darwin entrypoint directly. */
export function xaBeA64EmitDarwinMain(entryFnLbl: unknown, tgtDesc: unknown): unknown {
  return xaBeA64EmitDarwinMainSized(entryFnLbl, tgtDesc, 4194304n);
}

/** Emit C-ABI main(argc, argv) wrapper for aarch64-linux --out-obj standalone (non---lib) executables. */
export function xaBeA64EmitLinuxCMain(entryFnLbl: unknown, nurseryBytes: unknown): unknown {
  const savedRegs = xaAppendFast([cons(29n, 32n), cons(30n, 40n)], xaBeA64TrampRegPairs(19n, 28n, 48n, null));
  const frameSz = 128n;
  const failLbl = ".La64_cmain_fail";
  const doneLbl = ".La64_cmain_done";
  const a0 = [[sym("lbl"), "main"]];
  const a1 = (() => {
    const __th_1 = a0;
    const __th_2 = xaBeA64EmitAddOffOnto(31n, 31n, al_wrap((0n - frameSz)), 17n, __th_1);
    const __th_3 = xaBeA64TrampSaveRegs(sym("x"), savedRegs, __th_2);
    const __th_4 = cons([sym("mov-rr"), 19n, 0n], __th_3);
    const __th_5 = cons([sym("mov-rr"), 20n, 1n], __th_4);
    const __th_6 = cons([sym("mov-rr"), 0n, 2n], __th_5);
    const __th_7 = cons([sym("bl"), "a64_detect_cpu_features"], __th_6);
    const __th_8 = xaBeA64EmitImm64Onto(0n, 131072n, __th_7);
    const __th_9 = cons([sym("bl"), "rt_pal_mmap_anon_raw"], __th_8);
    const __th_10 = cons([sym("cmp-i"), 0n, 0n], __th_9);
    const __th_11 = cons([sym("bcond"), "le", failLbl], __th_10);
    const __th_12 = cons([sym("mov-rr"), 28n, 0n], __th_11);
    const __th_13 = cons([sym("str-x"), 28n, 28n, 0n], __th_12);
    const __th_14 = cons([sym("bl"), "rt_pal_stack_limit_raw"], __th_13);
    const __th_15 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 28n, 504n, 17n, __th_14);
    const __th_16 = cons([sym("mov-rr"), 0n, 19n], __th_15);
    const __th_17 = cons([sym("mov-rr"), 1n, 20n], __th_16);
    const __th_18 = xaBeA64EmitImm64Onto(2n, nurseryBytes, __th_17);
    const __th_19 = cons([sym("bl"), "rt_init_main_tc"], __th_18);
    const __th_20 = xaBeA64EmitLoadOffOnto(sym("x"), 27n, 28n, 70016n, 17n, __th_19);
    const __th_21 = xaBeA64EmitLoadOffOnto(sym("x"), 26n, 28n, 70024n, 17n, __th_20);
    const __th_22 = cons([sym("movz"), 19n, 7n, 0n], __th_21);
    const __th_23 = cons([sym("movz"), 20n, 7n, 0n], __th_22);
    const __th_24 = cons([sym("movz"), 21n, 7n, 0n], __th_23);
    const __th_25 = cons([sym("movz"), 22n, 7n, 0n], __th_24);
    const __th_26 = xaBeA64EmitAddOffOnto(29n, 31n, 16n, 17n, __th_25);
    const __th_27 = cons([sym("str-x"), 31n, 29n, 0n], __th_26);
    const __th_28 = cons([sym("stur-x"), 31n, 29n, -8n], __th_27);
    const __th_29 = cons([sym("bl"), "xa_init_program"], __th_28);
    return cons([sym("bl"), "rt_freeze_const_globals"], __th_29);
  })();
  const a2 = (
    (stringp(entryFnLbl) && (al_len(entryFnLbl) > 0n))
      ? cons([sym("bl"), entryFnLbl], a1)
      : cons([sym("movz"), 0n, 0n, 0n], a1)
  );
  const a3 = (() => {
    const __th_1 = a2;
    const __th_2 = cons([sym("tst-bm"), 0n, 0n, 2n], __th_1);
    const __th_3 = cons([sym("sbfm"), 16n, 0n, 3n, 63n], __th_2);
    const __th_4 = cons([sym("movz"), 17n, 0n, 0n], __th_3);
    const __th_5 = cons([sym("csel"), 0n, 16n, 17n, "eq"], __th_4);
    const __th_6 = cons([sym("b"), doneLbl], __th_5);
    const __th_7 = cons([sym("lbl"), failLbl], __th_6);
    const __th_8 = cons([sym("movz"), 0n, 1n, 0n], __th_7);
    const __th_9 = cons([sym("lbl"), doneLbl], __th_8);
    const __th_10 = xaBeA64TrampLoadRegs(sym("x"), savedRegs, __th_9);
    const __th_11 = xaBeA64EmitAddOffOnto(31n, 31n, frameSz, 17n, __th_10);
    return cons([sym("ret")], __th_11);
  })();
  return reverse(a3);
}

/** Compile AIR-L functions on 8 `pmap-vec` workers when `nfuncs >= 32` (quote labels pre-registered), else sequentially. */
export function xaBeA64CompileModPar(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod0: unknown, fastRaP: unknown, checkP: unknown): unknown {
  const nfuncs = xaListLen(funcs);
  const cmod = ((nfuncs < 32n) ? cmod0 : xaCmodPreregQuoteDm(dataMap, cmod0));
  if ((nfuncs < 32n)) {
    return xaBeA64CompileModLoopOpts(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, null);
  } else {
    const nworkers = 8n;
    const q = al_div(nfuncs, nworkers);
    const r = al_mod(nfuncs, nworkers);
    const id0 = xaCmodXcmid(cmod);
    const idStep = 10000000n;
    const tasks = xaBeA64ParSplitTasks(
      funcs,
      0n,
      nworkers,
      q,
      r,
      id0,
      idStep,
      cmod,
      fnLblMap,
      dataMap,
      fastRaP,
      checkP,
      null
    );
    const resVec = pmapVec(xaBeA64ParCompileChunk, tasks);
    const newId = (id0 + ((nworkers + 1n) * idStep));
    return xaBeA64ParMergeRes(
      resVec,
      0n,
      nworkers,
      cmod,
      newId,
      null,
      xaCmodXcmsyms(cmod),
      xaCmodXcmsymord(cmod),
      xaCmodXcmstrs(cmod),
      xaCmodXcmstrord(cmod),
      xaCmodXcmbigs(cmod),
      xaCmodXcmbigord(cmod),
      xaCmodXcmquos(cmod),
      xaCmodXcmdata(cmod)
    );
  }
}

/** Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk using optional module `sv-m`. */
export function xaBeA64CompileFnsPackedLoopSv(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, sst: unknown, svM: unknown): unknown {
  return xaBeA64CompileFnsPackedLoopNhr(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, target, sst, svM, null);
}

/** `xa-be-a64-compile-fns-packed-loop-sv` threading no-heap-regs facts `nhr` (see `xa-be-a64-nhr-resolve`). */
export function xaBeA64CompileFnsPackedLoopNhr(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, sst: unknown, svM: unknown, nhr: unknown): unknown {
  if ((funcs === null)) {
    return xaAirOk([xaBeA64StreamFinishChunk(sst), cmod]);
  } else {
    const res = xaBeA64CompileFnWithTgtSvNhr(
      head(funcs),
      fnLblMap,
      dataMap,
      cmod,
      fastRaP,
      checkP,
      target,
      svM,
      nhr
    );
    if (al_truthy(xaAirErrP(res))) {
      return res;
    } else {
      const payload = tail(res);
      const cmod1 = nth(1n, payload);
      const fnIr = xaBeA64QsGuardFnIr(nth(0n, payload), cmod1, cmod);
      const sst1 = xaBeA64StreamAddFnIr(fnIr, 0n, sst);
      return xaBeA64CompileFnsPackedLoopNhr(tail(funcs), fnLblMap, dataMap, cmod1, fastRaP, checkP, target, sst1, svM, nhr);
    }
  }
}

/** Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk to bound peak memory. */
export function xaBeA64CompileFnsPackedLoop(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, sst: unknown): unknown {
  return xaBeA64CompileFnsPackedLoopSv(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, target, sst, null);
}

/** Worker entry point compiling and stream-assembling a chunk of functions into a packed code chunk. */
export function xaBeA64ParCompilePackedChunk(task: unknown): unknown {
  const baseId = nth(0n, task);
  const chunkFuncs = nth(1n, task);
  const cmod = nth(2n, task);
  const fnLblMap = nth(3n, task);
  const dataMap = nth(4n, task);
  const fastRaP = nth(5n, task);
  const checkP = nth(6n, task);
  const svM = ((xaListLen(task) > 7n) ? nth(7n, task) : null);
  const nhr = ((xaListLen(task) > 8n) ? nth(8n, task) : null);
  const m0 = xaBeA64CmodChunkInit(cmod, baseId);
  return xaBeA64CompileFnsPackedLoopNhr(chunkFuncs, fnLblMap, dataMap, m0, fastRaP, checkP, xaAirRaTargetA64(), xaBeA64StreamNew(0n, null), svM, nhr);
}

/** Merge parallel-assembled packed code chunks and intern tables in deterministic worker order. */
export function xaBeA64ParMergePackedRes(resVec: unknown, idx: unknown, nchunks: unknown, cmod: unknown, newId: unknown, chunksRev: unknown, syms: unknown, symord: unknown, strs: unknown, strord: unknown, bigs: unknown, bigord: unknown, quos: unknown, data: unknown): unknown {
  if ((idx >= nchunks)) {
    return xaAirOk(
      [
        reverse(chunksRev),
        xaBeA64CmodMergeFinal(cmod, newId, syms, symord, strs, strord, bigs, bigord, quos, data)
      ]
    );
  } else {
    const cr = al_at(resVec, idx);
    if (al_truthy(xaAirErrP(cr))) {
      return cr;
    } else {
      const pl = tail(cr);
      const ch = nth(0n, pl);
      const cm = nth(1n, pl);
      const csymord = xaCmodXcmsymord(cm);
      const cstrord = xaCmodXcmstrord(cm);
      const cbigord = xaCmodXcmbigord(cm);
      const cquos = xaCmodXcmquos(cm);
      const cdata = xaCmodXcmdata(cm);
      return xaBeA64ParMergePackedRes(resVec, al_wrap((idx + 1n)), nchunks, xaDwsMergeDbgCm(cmod, cm), newId, cons(ch, chunksRev), xaBeA64ParMergeIntern(csymord, syms), xaAppendFast(csymord, symord), xaBeA64ParMergeIntern(cstrord, strs), xaAppendFast(cstrord, strord), xaBeA64ParMergeIntern(cbigord, bigs), xaAppendFast(cbigord, bigord), xaAppendFast(cquos, quos), xaAppendFast(cdata, data));
    }
  }
}

/** Compile and stream-assemble a module into packed code chunks using 8 parallel workers for `nfuncs >= 32`. */
export function xaBeA64CompileModPackedPar(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown): unknown {
  return xaBeA64CompileModPackedParNhr(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, null);
}

/** `xa-be-a64-compile-mod-packed-par` with no-heap-regs facts `nhr` (nil for runtime modules, a module map for user code). */
export function xaBeA64CompileModPackedParNhr(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, nhr: unknown): unknown {
  const nfuncs = xaListLen(funcs);
  const svM = xaBeA64ComputeSvLbls(funcs, fnLblMap);
  if (((nfuncs < 32n) || (!(xaCmodSandboxP(cmod) === null)))) {
    const r = xaBeA64CompileFnsPackedLoopNhr(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, xaAirRaTargetA64(), xaBeA64StreamNew(0n, null), svM, nhr);
    if (al_truthy(xaAirErrP(r))) {
      return r;
    } else {
      return xaAirOk([[nth(0n, tail(r))], nth(1n, tail(r))]);
    }
  } else {
    const nworkers = 8n;
    const q = al_div(nfuncs, nworkers);
    const r = al_mod(nfuncs, nworkers);
    const id0 = xaCmodXcmid(cmod);
    const idStep = 10000000n;
    const tasks = xaBeA64ParTasksAddNhr(
      xaBeA64ParSplitTasksSv(
        funcs,
        0n,
        nworkers,
        q,
        r,
        id0,
        idStep,
        cmod,
        fnLblMap,
        dataMap,
        fastRaP,
        checkP,
        svM,
        null
      ),
      0n,
      nworkers,
      nhr
    );
    const resVec = pmapVec(xaBeA64ParCompilePackedChunk, tasks);
    const newId = (id0 + ((nworkers + 1n) * idStep));
    return xaBeA64ParMergePackedRes(resVec, 0n, nworkers, cmod, newId, null, xaCmodXcmsyms(cmod), xaCmodXcmsymord(cmod), xaCmodXcmstrs(cmod), xaCmodXcmstrord(cmod), xaCmodXcmbigs(cmod), xaCmodXcmbigord(cmod), xaCmodXcmquos(cmod), xaCmodXcmdata(cmod));
  }
}

/**
 * Analyze only the raw forms that can affect the single-value return summary. The lowered worker audit
 * below makes this prediction safe even if a future Alien-S construct is not recognized here.
 */
// local
function xaBeA64RtSvBody(xs: unknown, next: unknown, deps: unknown, fnLblMap: unknown): unknown {
  if ((xs === null)) {
    if ((next === null)) {
      return cons(true, deps);
    } else {
      return xaBeA64RtSvBody(head(next), tail(next), deps, fnLblMap);
    }
  } else if ((!pairp(head(xs)))) {
    return xaBeA64RtSvBody(tail(xs), next, deps, fnLblMap);
  } else {
    const f = head(xs);
    const op = head(f);
    switch (op) {
      case sym("ret"):
      {
        if (pairp(tail(tail(f)))) {
          return null;
        } else {
          return xaBeA64RtSvBody(tail(xs), next, deps, fnLblMap);
        }
      }
      case sym("tailcall-clo"):
      {
        return null;
      }
      case sym("tailcall"):
      {
        const nm = xaAirRtLblStr(head(tail(f)));
        if (al_truthy(xaAirRtNogcExtP(nm))) {
          if (al_truthy(xaBeA64PeepRtSvP(nm))) {
            return xaBeA64RtSvBody(tail(xs), next, deps, fnLblMap);
          } else {
            return null;
          }
        } else {
          return xaBeA64RtSvBody(tail(xs), next, cons(xaBeA64FnLbl(nm, fnLblMap), deps), fnLblMap);
        }
      }
      case sym("impl"):
      {
        return xaBeA64RtSvBody(xaAirRtPickImpl(tail(f), "aarch64"), cons(tail(xs), next), deps, fnLblMap);
      }
      default:
      {
        return xaBeA64RtSvBody(f, cons(tail(xs), next), deps, fnLblMap);
      }
    }
  }
}

/** Seed the shared return map and tail dependencies with the original (not lowered) runtime form order. */
// local
function xaBeA64RtSvInit(rforms: unknown, fnLblMap: unknown, svM: unknown, deps: unknown): unknown {
  if ((rforms === null)) {
    return xaBeA64SvFixpoint(deps, svM);
  } else {
    const hdr = xaAirRtParseRoutineHdr(head(rforms));
    const nm = xaBeA64FnLbl(head(hdr), fnLblMap);
    const r = xaBeA64RtSvBody(nth(4n, hdr), null, null, fnLblMap);
    if ((r === null)) {
      return xaBeA64RtSvInit(tail(rforms), fnLblMap, svM, deps);
    } else {
      return xaBeA64RtSvInit(tail(rforms), fnLblMap, mapPut(svM, nm, true), ((tail(r) === null) ? deps : cons(cons(nm, tail(r)), deps)));
    }
  }
}

/** Confirm global predictions against each lowered AIR-L function and the same tail dependency relation. */
// local
function xaBeA64RtSvMatchesP(fns: unknown, fnLblMap: unknown, svM: unknown): unknown {
  if ((fns === null)) {
    return true;
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    const nm = xaBeA64FnLbl(xaAirFnName(fn), fnLblMap);
    const r = xaBeA64SvScanBlks(blks, 0n, xaAirVNblks(blks), fnLblMap, null);
    const ok = (al_truthy(head(r)) ? xaBeA64SvDepsOkP(tail(r), svM) : null);
    return (
      al_equal(al_bool((!(ok === null))), al_bool(svM.has(nm)))
        ? xaBeA64RtSvMatchesP(tail(fns), fnLblMap, svM)
        : null
    );
  }
}

/** Build round-robin balanced AArch64 runtime worker tasks from bucket map `bmap`. */
// local
function xaBeA64RrRtTasks(bmap: unknown, k: unknown, nworkers: unknown, id0: unknown, idStep: unknown, cmod: unknown, fnLblMap: unknown, dataMap: unknown, fastP: unknown, shared: unknown, acc: unknown): unknown {
  if ((k >= nworkers)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaBeA64RrRtTasks(bmap, al_wrap((k + 1n)), nworkers, id0, idStep, cmod, fnLblMap, dataMap, fastP, shared, cons(
      [
        (id0 + ((k + 1n) * idStep)),
        reverse(xaSbGetVal(k, bmap)),
        cmod,
        fnLblMap,
        dataMap,
        fastP,
        null,
        shared
      ],
      acc
    ));
  }
}

/** Lower and assemble one trusted runtime slice on the same worker, keeping AIR-L off the handoff path. */
// local
function xaBeA64FullRtChunk(task: unknown): unknown {
  const rtLbls = nth(3n, task);
  const shared = nth(7n, task);
  const fns = xaAirRtLowerRoutines(nth(1n, task), "aarch64", head(shared));
  const svM = tail(shared);
  const cm = xaBeA64CmodChunkInit(nth(2n, task), head(task));
  if (al_truthy(xaBeA64RtSvMatchesP(fns, rtLbls, svM))) {
    return xaBeA64CompileFnsPackedLoopSv(fns, rtLbls, nth(4n, task), cm, nth(5n, task), null, xaAirRaTargetA64(), xaBeA64StreamNew(0n, null), svM);
  } else {
    return null;
  }
}

/** A prediction mismatch discards every packed worker result before linking. */
// local
function xaBeA64FullRtLoweredP(chunks: unknown, i: unknown, n: unknown): unknown {
  return (
    (i >= n)
      ? true
      : ((!(al_at(chunks, i) === null)) ? xaBeA64FullRtLoweredP(chunks, al_wrap((i + 1n)), n) : null)
  );
}

/** Partition runtime forms round-robin across workers, exchanging packed code instead of lowered AIR-L. */
export function xaBeA64CompileFullRtPacked(rforms: unknown, sigs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown): unknown {
  const n = xaListLen(rforms);
  const nworkers = ((n >= 120n) ? 8n : 4n);
  const id0 = xaCmodXcmid(cmod);
  const idStep = 10000000n;
  const svM = xaBeA64RtSvInit(rforms, fnLblMap, new Map(), null);
  if (((n < 48n) || (!(xaCmodSandboxP(cmod) === null)))) {
    return xaBeA64CompileModPackedPar(xaAirRtLowerRoutines(rforms, "aarch64", sigs), fnLblMap, dataMap, cmod, null, null);
  } else {
    const bmap = xaAirRrDealLoop(rforms, 0n, nworkers, new Map());
    const tasks = xaBeA64RrRtTasks(bmap, 0n, nworkers, id0, idStep, cmod, fnLblMap, dataMap, null, cons(sigs, svM), null);
    const resVec = pmapVec(xaBeA64FullRtChunk, tasks);
    const newId = al_wrap((id0 + al_wrap((al_wrap((nworkers + 1n)) * idStep))));
    if (al_truthy(xaBeA64FullRtLoweredP(resVec, 0n, nworkers))) {
      return xaBeA64ParMergePackedRes(resVec, 0n, nworkers, cmod, newId, null, xaCmodXcmsyms(cmod), xaCmodXcmsymord(cmod), xaCmodXcmstrs(cmod), xaCmodXcmstrord(cmod), xaCmodXcmbigs(cmod), xaCmodXcmbigord(cmod), xaCmodXcmquos(cmod), xaCmodXcmdata(cmod));
    } else {
      return xaBeA64CompileModPackedPar(xaAirRtLowerRoutines(rforms, "aarch64", sigs), fnLblMap, dataMap, cmod, null, null);
    }
  }
}

/** Return true for known single-value Alien builtins guaranteed to return 1 value with `[x28+224] == 0`. */
export function xaBeA64AstSvBuiltinP(bn: unknown): unknown {
  return (
    stringp(bn) &&
    (
      al_bool((al_len(bn) >= 1n)) &&
      (
        al_equal(bn, "+") ||
        (
          al_equal(bn, "-") ||
          (
            al_equal(bn, "*") ||
            (
              al_equal(bn, "/") ||
              (
                al_equal(bn, "mod") ||
                (
                  al_equal(bn, "fx+") ||
                  (
                    al_equal(bn, "fx-") ||
                    (
                      al_equal(bn, "fx*") ||
                      (
                        al_equal(bn, "fx/") ||
                        (
                          al_equal(bn, "fxmod") ||
                          (
                            al_equal(bn, "fxand") ||
                            (
                              al_equal(bn, "fxor") ||
                              (
                                al_equal(bn, "fxxor") ||
                                (
                                  al_equal(bn, "fxshl") ||
                                  (
                                    al_equal(bn, "fxshr") ||
                                    (
                                      al_equal(bn, "fx=") ||
                                      (
                                        al_equal(bn, "fx<") ||
                                        (
                                          al_equal(bn, "fx<=") ||
                                          (
                                            al_equal(bn, "fx>") ||
                                            (
                                              al_equal(bn, "fx>=") ||
                                              (
                                                al_equal(bn, "=") ||
                                                (
                                                  al_equal(bn, "<") ||
                                                  (
                                                    al_equal(bn, "<=") ||
                                                    (
                                                      al_equal(bn, ">") ||
                                                      (
                                                        al_equal(bn, ">=") ||
                                                        (
                                                          al_equal(bn, "eq") ||
                                                          (
                                                            al_equal(bn, "equal") ||
                                                            (
                                                              al_equal(bn, "null") ||
                                                              (
                                                                al_equal(bn, "not") ||
                                                                (
                                                                  al_equal(bn, "pairp") ||
                                                                  (
                                                                    al_equal(bn, "symbolp") ||
                                                                    (
                                                                      al_equal(bn, "stringp") ||
                                                                      (
                                                                        al_equal(bn, "numberp") ||
                                                                        (
                                                                          al_equal(bn, "f64p") ||
                                                                          (
                                                                            al_equal(bn, "vecp") ||
                                                                            (
                                                                              al_equal(bn, "mapp") ||
                                                                              (
                                                                                al_equal(bn, "car") ||
                                                                                (
                                                                                  al_equal(bn, "cdr") ||
                                                                                  (
                                                                                    al_equal(bn, "cadr") ||
                                                                                    (
                                                                                      al_equal(bn, "cddr") ||
                                                                                      (
                                                                                        al_equal(bn, "caar") ||
                                                                                        (
                                                                                          al_equal(bn, "cdar") ||
                                                                                          (
                                                                                            al_equal(bn, "cons") ||
                                                                                            (
                                                                                              al_equal(bn, "list") ||
                                                                                              (
                                                                                                al_equal(bn, "vec") ||
                                                                                                (
                                                                                                  al_equal(bn, "len") ||
                                                                                                  (
                                                                                                    al_equal(bn, "length") ||
                                                                                                    (
                                                                                                      al_equal(bn, "at") ||
                                                                                                      (
                                                                                                        al_equal(bn, "put") ||
                                                                                                        (
                                                                                                          al_equal(bn, "get") ||
                                                                                                          (
                                                                                                            al_equal(bn, "get-or") ||
                                                                                                            (
                                                                                                              al_equal(bn, "has") ||
                                                                                                              (
                                                                                                                al_equal(bn, "del") ||
                                                                                                                (
                                                                                                                  al_equal(bn, "cat") ||
                                                                                                                  (
                                                                                                                    al_equal(bn, "sub") ||
                                                                                                                    (
                                                                                                                      al_equal(bn, "byte") ||
                                                                                                                      (
                                                                                                                        al_equal(bn, "char-code") ||
                                                                                                                        (
                                                                                                                          al_equal(bn, "char-code-at") ||
                                                                                                                          (
                                                                                                                            al_equal(bn, "substring") ||
                                                                                                                            (
                                                                                                                              al_equal(bn, "reverse") ||
                                                                                                                              (
                                                                                                                                al_equal(bn, "string-append") ||
                                                                                                                                (
                                                                                                                                  al_equal(bn, "string-downcase") ||
                                                                                                                                  (
                                                                                                                                    al_equal(bn, "bytes-concat") ||
                                                                                                                                    (
                                                                                                                                      al_equal(bn, "bytes-skip-ws") ||
                                                                                                                                      (
                                                                                                                                        al_equal(bn, "bytes-scan-atom") ||
                                                                                                                                        (
                                                                                                                                          al_equal(bn, "bytes-find-byte") ||
                                                                                                                                          (
                                                                                                                                            al_equal(bn, "bytes-find-html-special") ||
                                                                                                                                            (
                                                                                                                                              al_equal(bn, "str-range-to-sym") ||
                                                                                                                                              (
                                                                                                                                                al_equal(bn, "str-range-to-str") ||
                                                                                                                                                (
                                                                                                                                                  al_equal(bn, "slice") ||
                                                                                                                                                  (
                                                                                                                                                    al_equal(bn, "vec-ref") ||
                                                                                                                                                    (
                                                                                                                                                      al_equal(bn, "vec-len") ||
                                                                                                                                                      (
                                                                                                                                                        al_equal(bn, "map") ||
                                                                                                                                                        (
                                                                                                                                                          al_equal(bn, "make-map") ||
                                                                                                                                                          (
                                                                                                                                                            al_equal(bn, "map-get") ||
                                                                                                                                                            (
                                                                                                                                                              al_equal(bn, "map-put") ||
                                                                                                                                                              (
                                                                                                                                                                al_equal(bn, "map-get-or") ||
                                                                                                                                                                (
                                                                                                                                                                  al_equal(bn, "map-has") ||
                                                                                                                                                                  (
                                                                                                                                                                    al_equal(bn, "map-del") ||
                                                                                                                                                                    (
                                                                                                                                                                      al_equal(bn, "map-keys") ||
                                                                                                                                                                      (
                                                                                                                                                                        al_equal(bn, "map-len") ||
                                                                                                                                                                        (
                                                                                                                                                                          al_equal(bn, "int") ||
                                                                                                                                                                          (
                                                                                                                                                                            al_equal(bn, "str") ||
                                                                                                                                                                            (
                                                                                                                                                                              al_equal(bn, "sym") ||
                                                                                                                                                                              (
                                                                                                                                                                                al_equal(bn, "format-sexp") ||
                                                                                                                                                                                (
                                                                                                                                                                                  al_equal(bn, "string-to-symbol") ||
                                                                                                                                                                                  (
                                                                                                                                                                                    al_equal(bn, "symbol-to-string") ||
                                                                                                                                                                                    (
                                                                                                                                                                                      al_equal(bn, "string-to-number") ||
                                                                                                                                                                                      (
                                                                                                                                                                                        al_equal(bn, "number-to-string") ||
                                                                                                                                                                                        (
                                                                                                                                                                                          al_equal(bn, "error") ||
                                                                                                                                                                                          (
                                                                                                                                                                                            al_equal(bn, "string-ref") ||
                                                                                                                                                                                            (
                                                                                                                                                                                              al_equal(bn, "append") ||
                                                                                                                                                                                              (
                                                                                                                                                                                                al_equal(bn, "assoc") ||
                                                                                                                                                                                                (al_equal(bn, "nth") || (al_equal(bn, "elt") || al_equal(bn, "member")))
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

/** Push tail expression of every `cond` clause onto the AST single-value scan stack. */
export function xaBeA64AstSvPushCond(cls: unknown, env: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xaAirProperListP(cl)))) {
      const tl = (pairp(tail(cl)) ? head(reverse(tail(cl))) : head(cl));
      return xaBeA64AstSvPushCond(tail(cls), env, cons(cons(tl, env), stk));
    } else {
      return xaBeA64AstSvPushCond(tail(cls), env, stk);
    }
  }
}

/** Push tail expression of every `case` clause onto the AST single-value scan stack. */
export function xaBeA64AstSvPushCase(cls: unknown, env: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xaAirProperListP(cl)) && pairp(tail(cl)))) {
      return xaBeA64AstSvPushCase(tail(cls), env, cons(cons(head(reverse(tail(cl))), env), stk));
    } else {
      return xaBeA64AstSvPushCase(tail(cls), env, stk);
    }
  }
}

/** Push every expression in `es` onto the AST single-value scan stack (used for `or`, where any arm may return). */
export function xaBeA64AstSvPushAll(es: unknown, env: unknown, stk: unknown): unknown {
  if ((es === null)) {
    return stk;
  } else {
    return xaBeA64AstSvPushAll(tail(es), env, cons(cons(head(es), env), stk));
  }
}

/** Iteratively scan tail AST expressions of one function to verify single-value return; returns `(cons ok-p dep-lbls)`. */
export function xaBeA64AstSvExprLoop(stk: unknown, fnSigs: unknown, fnLblMap: unknown, deps: unknown): unknown {
  if ((stk === null)) {
    return cons(true, deps);
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const e = head(it);
    const env = tail(it);
    if (((!pairp(e)) || (!al_truthy(xaAirProperListP(e))))) {
      return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps);
    } else if ((!symbolp(head(e)))) {
      return cons(null, null);
    } else {
      const hn0 = symbolToString(head(e));
      const isAli = xaBiAliasP(hn0);
      const hn = (al_truthy(isAli) ? xaBiName(hn0) : hn0);
      const args = tail(e);
      if ((al_equal(hn, "quote") ||
        al_equal(hn, "lambda") ||
        al_equal(hn, "__xa_vec_lit") ||
        al_equal(hn, "__xa_while") ||
        al_equal(hn, "__xa_setq") ||
        al_equal(hn, "__xa_raw_f64_struct") ||
        al_equal(hn, "__xa_raw_f64_ref") ||
        al_equal(hn, "__xa_raw_i64_struct") ||
        al_equal(hn, "__xa_raw_i64_ref") ||
        al_equal(hn, "__xa_plain_vec_p") ||
        al_equal(hn, "__xa_raw_f64_struct_p") ||
        al_equal(hn, "__xa_raw_i64_struct_p"))) {
        return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps);
      } else if (al_equal(hn, "values")) {
        if ((xaListLen(args) === 1n)) {
          return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps);
        } else {
          return cons(null, null);
        }
      } else if (al_equal(hn, "__xa_uniq")) {
        return xaBeA64AstSvExprLoop((pairp(tail(args)) ? cons(cons(nth(1n, args), env), rem) : rem), fnSigs, fnLblMap, deps);
      } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena") || al_equal(hn, "and"))) {
        return xaBeA64AstSvExprLoop(((args === null) ? rem : cons(cons(head(reverse(args)), env), rem)), fnSigs, fnLblMap, deps);
      } else if (al_equal(hn, "or")) {
        return xaBeA64AstSvExprLoop(xaBeA64AstSvPushAll(args, env, rem), fnSigs, fnLblMap, deps);
      } else if (al_equal(hn, "if")) {
        if ((tail(args) === null)) {
          return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps);
        } else {
          const s1 = cons(cons(nth(1n, args), env), rem);
          const s2 = (pairp(tail(tail(args))) ? cons(cons(nth(2n, args), env), s1) : s1);
          return xaBeA64AstSvExprLoop(s2, fnSigs, fnLblMap, deps);
        }
      } else if (al_equal(hn, "cond")) {
        return xaBeA64AstSvExprLoop(xaBeA64AstSvPushCond(args, env, rem), fnSigs, fnLblMap, deps);
      } else if (al_equal(hn, "case")) {
        if ((args === null)) {
          return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps);
        } else {
          return xaBeA64AstSvExprLoop(xaBeA64AstSvPushCase(tail(args), env, rem), fnSigs, fnLblMap, deps);
        }
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
        if (((args === null) || (!al_truthy(xaAirProperListP(head(args)))))) {
          return cons(null, null);
        } else {
          const nenv = xaAirLBindLetNames(head(args), env);
          const bdy = tail(args);
          return xaBeA64AstSvExprLoop(((bdy === null) ? rem : cons(cons(head(reverse(bdy)), nenv), rem)), fnSigs, fnLblMap, deps);
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
        if (((args === null) || (tail(args) === null) || (!al_truthy(xaAirProperListP(head(args)))))) {
          return cons(null, null);
        } else {
          const nenv = xaAirLBindSymNames(head(args), env);
          const bdy = tail(tail(args));
          return xaBeA64AstSvExprLoop(((bdy === null) ? rem : cons(cons(head(reverse(bdy)), nenv), rem)), fnSigs, fnLblMap, deps);
        }
      } else if (al_equal(hn, "apply")) {
        if ((pairp(args) &&
          symbolp(head(args)) &&
          al_truthy((() => {
            const an0 = symbolToString(head(args));
            const aAli = xaBiAliasP(an0);
            const an = (al_truthy(aAli) ? xaBiName(an0) : an0);
            return (
              al_truthy((al_truthy(aAli) ? aAli : al_bool((!(al_truthy(xaSbHasP(an0, env)))))))
                ? (
                  al_equal(an, "+") ||
                  (
                    al_equal(an, "*") ||
                    (
                      al_equal(an, "list") ||
                      (al_equal(an, "vec") || (al_equal(an, "append") || al_equal(an, "string-append")))
                    )
                  )
                )
                : null
            );
          })()))) {
          return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps);
        } else {
          return cons(null, null);
        }
      } else if ((al_equal(hn, "catch-return") || al_equal(hn, "return-val") || al_equal(hn, "->>"))) {
        return cons(null, null);
      } else if (al_truthy(isAli)) {
        if (al_truthy(xaBeA64AstSvBuiltinP(hn))) {
          return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps);
        } else {
          return cons(null, null);
        }
      } else if (al_truthy(xaSbHasP(hn, env))) {
        return cons(null, null);
      } else if (al_truthy(xaSbHasP(hn, fnSigs))) {
        return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, cons(xaBeA64FnLbl(hn, fnLblMap), deps));
      } else if (al_truthy(xaBeA64AstSvBuiltinP(hn))) {
        return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps);
      } else {
        return cons(null, null);
      }
    }
  }
}

/** Initial scan of parsed top-level AST defs for single-value return eligibility in the fused parallel pipeline. */
export function xaBeA64AstSvInit(defs: unknown, fnSigs: unknown, fnLblMap: unknown, svM: unknown, deps: unknown): unknown {
  if ((defs === null)) {
    return cons(svM, deps);
  } else {
    const d = head(defs);
    const fname = nth(0n, d);
    const sig = xaSbGetVal(fname, fnSigs);
    const body = nth(4n, d);
    const isMain = nth(5n, d);
    if (((!al_truthy(isMain)) && (!(sig === null)) && (!(nth(1n, sig) > 1n)) && pairp(body))) {
      const flbl = xaBeA64FnLbl(fname, fnLblMap);
      const env0 = xaAirLSeedParamNamesSet(nth(9n, d), new Map());
      const sr = xaBeA64AstSvExprLoop([cons(head(reverse(body)), env0)], fnSigs, fnLblMap, null);
      if (al_truthy(head(sr))) {
        return xaBeA64AstSvInit(tail(defs), fnSigs, fnLblMap, mapPut(svM, flbl, true), ((tail(sr) === null) ? deps : cons(cons(flbl, tail(sr)), deps)));
      } else {
        return xaBeA64AstSvInit(tail(defs), fnSigs, fnLblMap, svM, deps);
      }
    } else {
      return xaBeA64AstSvInit(tail(defs), fnSigs, fnLblMap, svM, deps);
    }
  }
}

/**
 * Compute the conservative set of top-level user function labels guaranteed to return with `[x28+224] == 0`
 * for the fused parallel AArch64 pipeline (`>=64` defs).
 */
export function xaBeA64ComputeAstSvLbls(defs: unknown, fnSigs: unknown, fnLblMap: unknown): unknown {
  const ir = xaBeA64AstSvInit(defs, fnSigs, fnLblMap, new Map(), null);
  if ((tail(ir) === null)) {
    return head(ir);
  } else {
    return xaBeA64SvFixpoint(tail(ir), head(ir));
  }
}

/**
 * Partition top-level AST definitions into parallel tasks with disjoint label-id and data-id ranges
 * for the fused AST -> AIR-H -> AIR-L -> AArch64 packed pipeline (`prof` and `sv-m` ride along).
 */
export function xaBeA64SplitFusedChunksLoop(items: unknown, k: unknown, nworkers: unknown, q: unknown, r: unknown, id0: unknown, cmodp: unknown, fnSigs: unknown, fnLblMap0: unknown, topFn: unknown, prof: unknown, svM: unknown, acc: unknown): unknown {
  if ((k >= nworkers)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ck = (q + ((k < r) ? 1n : 0n));
    const pr = xaBeA64ParTakeDrop(items, ck, null);
    const task = [
      k,
      (id0 + ((k + 1n) * 10000000n)),
      ((k + 1n) * 1000000n),
      head(pr),
      cmodp,
      fnSigs,
      fnLblMap0,
      topFn,
      prof,
      svM
    ];
    return xaBeA64SplitFusedChunksLoop(tail(pr), (k + 1n), nworkers, q, r, id0, cmodp, fnSigs, fnLblMap0, topFn, prof, svM, cons(task, acc));
  }
}

/** Deduplicate string runtime references incrementally into `(seen . acc)` while streaming fused chunks. */
export function xaBeA64DedupRefsLoop(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(seen, acc);
  } else {
    const x = head(xs);
    if ((stringp(x) && (!seen.has(x)))) {
      return xaBeA64DedupRefsLoop(tail(xs), mapPut(seen, x, true), cons(x, acc));
    } else {
      return xaBeA64DedupRefsLoop(tail(xs), seen, acc);
    }
  }
}

/**
 * Run per-function AIR-H opt, H2L lowering, AIR-L opt, optional `--profile` fid tagging, incremental ref/bclo/JIT
 * scanning, AArch64 codegen (with module `sv-m`), and streaming assembly in one fused pass.
 */
export function xaBeA64ParFusedChunkLoop(hfuncs: unknown, dataKinds: unknown, funs: unknown, topFn: unknown, prof: unknown, svM: unknown, fnLblMap: unknown, dataMap: unknown, bcloTbl: unknown, mod: unknown, sst: unknown, target: unknown, jitP: unknown, bcloSeen: unknown, bcloAcc: unknown, rtSeen: unknown, rtAcc: unknown): unknown {
  if ((hfuncs === null)) {
    return [mod, sst, jitP, bcloSeen, bcloAcc, rtAcc];
  } else {
    const afn1 = xaAirOptHFnDk(head(hfuncs), dataKinds);
    const afn2 = xaAirH2lFnWithData(afn1, dataKinds);
    const afn3 = xaAirOptLFn(afn2);
    const afn4 = ((prof === null) ? afn3 : xaAirAttachProfFidOne(afn3, funs, topFn));
    const blks = xaAirFnBlocks(afn4);
    const nb = xaAirVNblks(blks);
    const fnRefs = (al_truthy(jitP) ? null : xaAirRtShakeScanBlks(blks, 0n, nb, null));
    const br = (
      al_truthy(jitP)
        ? cons(bcloSeen, bcloAcc)
        : xaAirRtCollectBlksBclos(blks, 0n, nb, bcloTbl, bcloSeen, bcloAcc)
    );
    const nbSeen = head(br);
    const nbAcc = tail(br);
    const jit1 = (
      al_truthy(jitP)
        ? jitP
        : al_or(
          xaAirRtJitFnNameP(xaAirFnName(afn4)),
          () => al_or(
            xaAirM4bAnyFullRuntimeRefP(fnRefs),
            () => ((!(al_eq(nbAcc, bcloAcc))) ? xaAirM4bAnyFullRuntimeRefP(nbAcc) : null)
          )
        )
    );
    const rr = (al_truthy(jit1) ? cons(rtSeen, rtAcc) : xaBeA64DedupRefsLoop(fnRefs, rtSeen, rtAcc));
    const res = xaBeA64CompileFnWithTgtSvNhr(afn4, fnLblMap, dataMap, mod, null, null, target, svM, sym("local"));
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const newMod = nth(1n, payload);
      const fnIr = xaBeA64QsGuardFnIr(nth(0n, payload), newMod, mod);
      const nsst = xaBeA64StreamAddFnIr(fnIr, 0n, sst);
      return xaBeA64ParFusedChunkLoop(tail(hfuncs), dataKinds, funs, topFn, prof, svM, fnLblMap, dataMap, bcloTbl, xaBeA64CmodResetCode(newMod), nsst, target, jit1, nbSeen, nbAcc, head(rr), tail(rr));
    }
  }
}

/**
 * Worker entry point for large programs (>=64 defs): lowers AST defs through AIR to a packed AArch64 chunk
 * and streams runtime shaker references, builtin closure refs, and JIT usage flags incrementally.
 */
export function xaBeA64ParFusedChunk(task: unknown): unknown {
  const k = nth(0n, task);
  const baseId = nth(1n, task);
  const baseDid = nth(2n, task);
  const chunkDefs = nth(3n, task);
  const cmodp = nth(4n, task);
  const fnSigs = nth(5n, task);
  const fnLblMap0 = nth(6n, task);
  const topFn = nth(7n, task);
  const prof = nth(8n, task);
  const svM = ((xaListLen(task) > 9n) ? nth(9n, task) : null);
  const st0 = xaAirLMkSt(fnSigs, new Map(), null, baseDid);
  const st0a = xaAirLStSetOpts(st0, true, null, null, topFn);
  const lr = xaAirLLowerDefsLoop(chunkDefs, st0a, null);
  if (al_truthy(xaAirErrP(lr))) {
    throw new Error(tail(lr));
  } else {
    const hfuncs = head(tail(lr));
    const chunkData = tail(tail(lr));
    const dataMap = xaAirBuildDataMapLoop(chunkData, new Map());
    const dataKinds = xaAirH2lBuildDataKinds(chunkData, new Map());
    const objpfx = ("_c" + (al_str(k) + "_"));
    const fnLblMap = xaAirRegLiftedLamsPfxLoop(hfuncs, fnLblMap0, objpfx, 0n);
    const m0a = xaBeA64CmodChunkInit(cmodp, baseId);
    const m0 = xaBeA64CmodSetData(
      m0a,
      xaAirEmitLamClosLoop(hfuncs, fnLblMap, topFn, fnLblMap0, xaCmodXcmdata(m0a))
    );
    const bcloTbl = xaAirRtBcloTable();
    const target = xaAirRaTargetA64();
    const res = xaBeA64ParFusedChunkLoop(hfuncs, dataKinds, xaCmodXcmfuns(m0), topFn, prof, svM, fnLblMap, dataMap, bcloTbl, m0, xaBeA64StreamNew(0n, null), target, null, new Map(), null, new Map(), null);
    const mf = nth(0n, res);
    const csst = nth(1n, res);
    const jit0 = nth(2n, res);
    const bseen0 = nth(3n, res);
    const bacc0 = nth(4n, res);
    const rtRefs = nth(5n, res);
    const chunk = xaBeA64StreamFinishChunk(csst);
    const b1 = (
      al_truthy(jit0)
        ? cons(bseen0, bacc0)
        : xaAirRtScanSexpBclos(chunkData, bcloTbl, bseen0, bacc0)
    );
    const b2 = (al_truthy(jit0) ? b1 : xaAirRtScanSexpBclos(xaCmodXcmdata(mf), bcloTbl, head(b1), tail(b1)));
    const b3 = (al_truthy(jit0) ? b2 : xaAirRtScanSexpBclos(xaCmodXcmquos(mf), bcloTbl, head(b2), tail(b2)));
    const bcloRefs = (al_truthy(jit0) ? null : reverse(tail(b3)));
    const usesJitP = (al_truthy(jit0) ? jit0 : xaAirM4bAnyFullRuntimeRefP(bcloRefs));
    const uRefs = (al_truthy(usesJitP) ? null : rtRefs);
    return xaAirOk([chunk, mf, uRefs, bcloRefs, usesJitP]);
  }
}

/** Merge results of fused parallel workers (packed chunks, cmod interns, runtime refs, bclo refs, JIT flag). */
export function xaBeA64ParMergeFusedRes(resVec: unknown, idx: unknown, nchunks: unknown, cmod: unknown, newId: unknown, chunksRev: unknown, urefsRev: unknown, bcloRefs: unknown, usesJitP: unknown, syms: unknown, symord: unknown, strs: unknown, strord: unknown, bigs: unknown, bigord: unknown, quos: unknown, data: unknown): unknown {
  if ((idx >= nchunks)) {
    return xaAirOk(
      [
        reverse(chunksRev),
        xaBeA64CmodMergeFinal(cmod, newId, syms, symord, strs, strord, bigs, bigord, quos, data),
        reverse(urefsRev),
        bcloRefs,
        usesJitP
      ]
    );
  } else {
    const cr = al_at(resVec, idx);
    if (al_truthy(xaAirErrP(cr))) {
      return cr;
    } else {
      const pl = tail(cr);
      const ch = nth(0n, pl);
      const cm = nth(1n, pl);
      const curefs = nth(2n, pl);
      const cbclos = nth(3n, pl);
      const cjit = nth(4n, pl);
      const csymord = xaCmodXcmsymord(cm);
      const cstrord = xaCmodXcmstrord(cm);
      const cbigord = xaCmodXcmbigord(cm);
      const cquos = xaCmodXcmquos(cm);
      const cdata = xaCmodXcmdata(cm);
      return xaBeA64ParMergeFusedRes(resVec, al_wrap((idx + 1n)), nchunks, xaDwsMergeDbgCm(cmod, cm), newId, cons(ch, chunksRev), xaRevPrepend(curefs, urefsRev), xaBeA64MergeBclos(bcloRefs, cbclos), (al_truthy(usesJitP) ? usesJitP : cjit), xaBeA64ParMergeIntern(csymord, syms), xaAppendFast(csymord, symord), xaBeA64ParMergeIntern(cstrord, strs), xaAppendFast(cstrord, strord), xaBeA64ParMergeIntern(cbigord, bigs), xaAppendFast(cbigord, bigord), xaAppendFast(cquos, quos), xaAppendFast(cdata, data));
    }
  }
}

/** Verify and parallel-compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags. */
export function xaBeA64CompileModParOpts(airLMod: unknown, fnLblMap: unknown, cmod: unknown, fastRaP: unknown, allowPrivP: unknown, verifyP: unknown, checkP: unknown): unknown {
  const vres = (al_truthy(verifyP) ? xaAirVerifyModOpts(airLMod, allowPrivP) : [true, null]);
  if ((nth(0n, vres) === null)) {
    return xaAirErr(("AIR module verification failed: " + xaBeA64JoinErrs(nth(1n, vres))));
  } else {
    const dm = xaBeA64BuildDataMapLoop(xaAirModData(airLMod), new Map());
    return xaBeA64CompileModPar(xaAirModFuncs(airLMod), fnLblMap, dm, cmod, fastRaP, checkP);
  }
}

/** Verify and sequentially compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags. */
export function xaBeA64CompileModFullOpts(airLMod: unknown, fnLblMap: unknown, cmod: unknown, fastRaP: unknown, allowPrivP: unknown, verifyP: unknown, checkP: unknown): unknown {
  const vres = (al_truthy(verifyP) ? xaAirVerifyModOpts(airLMod, allowPrivP) : [true, null]);
  if ((nth(0n, vres) === null)) {
    return xaAirErr(("AIR module verification failed: " + xaBeA64JoinErrs(nth(1n, vres))));
  } else {
    const dm = xaBeA64BuildDataMapLoop(xaAirModData(airLMod), new Map());
    return xaBeA64CompileModLoopOpts(xaAirModFuncs(airLMod), fnLblMap, dm, cmod, fastRaP, checkP, null);
  }
}

/** Verify and compile an AIR-L module with checks enabled and configurable privileged-op permission. */
export function xaBeA64CompileModOpts(airLMod: unknown, fnLblMap: unknown, cmod: unknown, fastRaP: unknown, allowPrivP: unknown): unknown {
  return xaBeA64CompileModFullOpts(airLMod, fnLblMap, cmod, fastRaP, allowPrivP, true, true);
}

/** Public entry point to verify and compile a standard AIR-L module to AArch64 IR lists. */
export function xaBeA64CompileMod(airLMod: unknown, fnLblMap: unknown, cmod: unknown, fastRaP: unknown): unknown {
  return xaBeA64CompileModOpts(airLMod, fnLblMap, cmod, fastRaP, null);
}

