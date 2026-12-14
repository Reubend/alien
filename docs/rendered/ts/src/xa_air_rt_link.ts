// [Alien pure view (ts) | 116 fns, 0 structs | 0 effectful]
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

/** Identifies runtime builtins using the variadic ABI (arity = -1) in the function-label table. */
export function xaAirRtVariadicRtP(nm: unknown): unknown {
  return (
    al_equal(nm, "rt_b_vec") ||
    (
      al_equal(nm, "rt_b_list") ||
      (
        al_equal(nm, "rt_b_append") ||
        (
          al_equal(nm, "rt_b_string_append") ||
          (
            al_equal(nm, "rt_b_print") ||
            (
              al_equal(nm, "rt_b_print_err") ||
              (
                al_equal(nm, "rt_b_error") ||
                (
                  al_equal(nm, "rt_b_add") ||
                  (
                    al_equal(nm, "rt_b_sub") ||
                    (
                      al_equal(nm, "rt_b_mul") ||
                      (
                        al_equal(nm, "rt_b_funcall") ||
                        (
                          al_equal(nm, "rt_b_apply") ||
                          (
                            al_equal(nm, "rt_b_fx_sub_v") ||
                            (
                              al_equal(nm, "rt_b_map_new") ||
                              (
                                al_equal(nm, "rt_b_xa_jit_sandbox") ||
                                (al_equal(nm, "rt_b_xa_jit_sandbox_stats") || al_equal(nm, "rt_b_xa_jit_sandbox_isolated"))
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

/** Registers any extra (entry alias ...) labels from a routine's attributes into the label map. */
export function xaAirRtRegEntryAliases(aliases: unknown, arity: unknown, acc: unknown): unknown {
  if ((aliases === null)) {
    return acc;
  } else {
    const it = head(aliases);
    if ((pairp(it) && al_equal(al_str(head(it)), "entry"))) {
      return xaAirRtRegEntryAliases(tail(aliases), arity, xaAirRtRegEntryNames(tail(it), arity, acc));
    } else {
      return xaAirRtRegEntryAliases(tail(aliases), arity, acc);
    }
  }
}

/** Inserts each entry-alias symbol into the (label nil arity) dispatch map. */
export function xaAirRtRegEntryNames(names: unknown, arity: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const s = al_str(head(names));
    return xaAirRtRegEntryNames(tail(names), arity, xaSbPut(s, [s, null, arity], acc));
  }
}

/** Builds the runtime function-label map (name -> (label nil arity)) from lowered AIR-L functions. */
export function xaAirRtBuildFnLblLoop(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const arity = (al_truthy(xaAirRtVariadicRtP(nm)) ? -1n : xaListLen(xaAirFnParams(fn)));
    const __th_1 = acc;
    const __th_2 = xaSbPut(nm, [nm, null, arity], __th_1);
    const __th_3 = xaAirRtRegEntryAliases(xaAirFnAttrs(fn), arity, __th_2);
    return xaAirRtBuildFnLblLoop(tail(fns), __th_3);
  }
}

/** Returns the function-label map for the M4a core runtime plus the hand-assembled rt_gc_entry trampoline. */
export function xaAirRtCoreFnLblMap(): unknown {
  const m0 = xaAirRtBuildFnLblLoop(xaAirModFuncs(xaAirRtCoreMod("x86-64")), new Map());
  return xaSbPut("rt_gc_entry", ["rt_gc_entry", null, 0n], m0);
}

/**
 * Flattens the static (data ...) forms of core, W1 (num/data/sys), W2 (sb/par), and PAL in merge order: the data
 * prefix of `xa-air-rt-full-merged-forms`, built without touching any routine form.
 */
export function xaAirRtFullDataForms(): unknown {
  return xaAirRtFullDataFormsPal(xaAirRtPalData());
}

/** `xa-air-rt-full-data-forms` over an already computed PAL data list (callers that also index the PAL labels). */
export function xaAirRtFullDataFormsPal(pal: unknown): unknown {
  return xaAirRtFlattenData(
    [
      xaAirRtCoreData(),
      xaAirRtW1nData(),
      xaAirRtW1dData(),
      xaAirRtW1sData(),
      xaAirRtW1fData(),
      xaAirRtW1uData(),
      xaAirRtW2sData(),
      xaAirRtW2pData(),
      pal
    ],
    null
  );
}

/** Assembles and merges all static data and layered routines across core, W1 (num/data/sys), W2 (sb/par), and PAL. */
export function xaAirRtFullMergedForms(): unknown {
  const dlist = xaAirRtFullDataForms();
  const routineLists = [
    xaAirRtCoreRoutines(),
    xaAirRtW1nRoutines(),
    xaAirRtW1dRoutines(),
    xaAirRtW1sRoutines(),
    xaAirRtW1fRoutines(),
    xaAirRtW1uRoutines(),
    xaAirRtW2sRoutines(),
    xaAirRtW2pRoutines(),
    xaAirRtPalRoutines()
  ];
  const routines = xaAirRtMergeRoutineGroups(routineLists, null);
  return xaAppendFast(dlist, routines);
}

/** Adds the arch-specific hand-assembled trampolines (GC, closure call, try/unwind, clone, JIT, longjmp) to a label map. */
export function xaAirRtAddTrampLbls(m: unknown): unknown {
  const __th_1 = m;
  const __th_2 = xaSbPut("rt_gc_entry", ["rt_gc_entry", null, 0n], __th_1);
  const __th_3 = xaSbPut("rt_call_clo", ["rt_call_clo", null, 3n], __th_2);
  const __th_4 = xaSbPut("rt_call_clo_vec", ["rt_call_clo_vec", null, 2n], __th_3);
  const __th_5 = xaSbPut("rt_b_xa_try", ["rt_b_xa_try", null, 1n], __th_4);
  const __th_6 = xaSbPut("rt_unwind_return", ["rt_unwind_return", null, 1n], __th_5);
  const __th_7 = xaSbPut("rt_clone_thread", ["rt_clone_thread", null, 4n], __th_6);
  const __th_8 = xaSbPut("rt_jit_invoke_tramp", ["rt_jit_invoke_tramp", null, 7n], __th_7);
  const __th_9 = xaSbPut("rt_sb_longjmp", ["rt_sb_longjmp", null, 1n], __th_8);
  const __th_10 = xaSbPut("rt_lib_run_init_on_tc", ["rt_lib_run_init_on_tc", null, 1n], __th_9);
  const __th_11 = xaSbPut("xa_init_program", ["xa_init_program", null, 0n], __th_10);
  const __th_12 = xaSbPut("rt_sha256_blocks_shani", ["rt_sha256_blocks_shani", null, 3n], __th_11);
  const __th_13 = xaSbPut("rt_crc32c_hw", ["rt_crc32c_hw", null, 3n], __th_12);
  const __th_14 = xaSbPut("rt_x64_detect_avx2_fma", ["rt_x64_detect_avx2_fma", null, 0n], __th_13);
  const __th_15 = xaSbPut("rt_x64_detect_avx512vl_dq", ["rt_x64_detect_avx512vl_dq", null, 0n], __th_14);
  const __th_16 = xaSbPut("rt_x64_detect_sse41", ["rt_x64_detect_sse41", null, 0n], __th_15);
  const __th_17 = xaSbPut("rt_x64_detect_sha_ni", ["rt_x64_detect_sha_ni", null, 0n], __th_16);
  const __th_18 = xaSbPut("rt_aead_hw_probe", ["rt_aead_hw_probe", null, 1n], __th_17);
  const __th_19 = xaSbPut("rt_aead_aes128_ecb_hw", ["rt_aead_aes128_ecb_hw", null, 1n], __th_18);
  const __th_20 = xaSbPut("rt_aead_aes_ecb_hw", ["rt_aead_aes_ecb_hw", null, 1n], __th_19);
  const __th_21 = xaSbPut("rt_aead_aes128_cbcmac_hw", ["rt_aead_aes128_cbcmac_hw", null, 1n], __th_20);
  const __th_22 = xaSbPut("rt_aead_aes128_ctr_hw", ["rt_aead_aes128_ctr_hw", null, 1n], __th_21);
  const __th_23 = xaSbPut("rt_aead_aes128_gcm_hw", ["rt_aead_aes128_gcm_hw", null, 1n], __th_22);
  const __th_24 = xaSbPut("rt_aead_aes256_gcm_hw", ["rt_aead_aes256_gcm_hw", null, 1n], __th_23);
  const __th_25 = xaSbPut("rt_aead_chacha20_avx2", ["rt_aead_chacha20_avx2", null, 1n], __th_24);
  const __th_26 = xaSbPut("rt_aead_chacha20_avx512", ["rt_aead_chacha20_avx512", null, 1n], __th_25);
  const __th_27 = xaSbPut("rt_aead_aes256_gcm_siv_hw", ["rt_aead_aes256_gcm_siv_hw", null, 1n], __th_26);
  const __th_28 = xaSbPut("rt_argon2_fill_block_avx512", ["rt_argon2_fill_block_avx512", null, 4n], __th_27);
  const __th_29 = xaSbPut("rt_argon2_fill_block_avx2", ["rt_argon2_fill_block_avx2", null, 4n], __th_28);
  const __th_30 = xaSbPut("rt_sha512_hw_probe", ["rt_sha512_hw_probe", null, 1n], __th_29);
  const __th_31 = xaSbPut("rt_sha512_blocks_hw", ["rt_sha512_blocks_hw", null, 4n], __th_30);
  const __th_32 = xaSbPut("rt_sha512_blocks_avx512", ["rt_sha512_blocks_avx512", null, 4n], __th_31);
  const __th_33 = xaSbPut("rt_pqc_hw_probe", ["rt_pqc_hw_probe", null, 1n], __th_32);
  const __th_34 = xaSbPut("rt_keccak4x_hw", ["rt_keccak4x_hw", null, 2n], __th_33);
  const __th_35 = xaSbPut("rt_keccak1x_hw", ["rt_keccak1x_hw", null, 2n], __th_34);
  const __th_36 = xaSbPut("rt_keccak1x_avx512", ["rt_keccak1x_avx512", null, 2n], __th_35);
  const __th_37 = xaSbPut("rt_keccak1x_absorb_avx512", ["rt_keccak1x_absorb_avx512", null, 5n], __th_36);
  const __th_38 = xaSbPut("rt_pqmul_avx2", ["rt_pqmul_avx2", null, 6n], __th_37);
  const __th_39 = xaSbPut("rt_ntt_avx2", ["rt_ntt_avx2", null, 4n], __th_38);
  const __th_40 = xaSbPut("rt_ecc_hw_probe", ["rt_ecc_hw_probe", null, 1n], __th_39);
  const __th_41 = xaSbPut("rt_fe25519_mul_hw", ["rt_fe25519_mul_hw", null, 3n], __th_40);
  const __th_42 = xaSbPut("rt_fe25519_sq_hw", ["rt_fe25519_sq_hw", null, 3n], __th_41);
  const __th_43 = xaSbPut("rt_p256_mont_mul_hw", ["rt_p256_mont_mul_hw", null, 3n], __th_42);
  const __th_44 = xaSbPut("rt_p256_mont_sq_hw", ["rt_p256_mont_sq_hw", null, 3n], __th_43);
  const __th_45 = xaSbPut("rt_fe25519_add_hw", ["rt_fe25519_add_hw", null, 3n], __th_44);
  const __th_46 = xaSbPut("rt_fe25519_sub_hw", ["rt_fe25519_sub_hw", null, 3n], __th_45);
  const __th_47 = xaSbPut("rt_p256_add_hw", ["rt_p256_add_hw", null, 3n], __th_46);
  const __th_48 = xaSbPut("rt_p256_sub_hw", ["rt_p256_sub_hw", null, 3n], __th_47);
  const __th_49 = xaSbPut("rt_p256_dbl_hw", ["rt_p256_dbl_hw", null, 2n], __th_48);
  const __th_50 = xaSbPut("rt_p256_madd_hw", ["rt_p256_madd_hw", null, 4n], __th_49);
  const __th_51 = xaSbPut("rt_fe25519_ed_dbl_hw", ["rt_fe25519_ed_dbl_hw", null, 3n], __th_50);
  const __th_52 = xaSbPut("rt_fe25519_ed_add_hw", ["rt_fe25519_ed_add_hw", null, 4n], __th_51);
  const __th_53 = xaSbPut("rt_ecc_lookup_hw", ["rt_ecc_lookup_hw", null, 5n], __th_52);
  const __th_54 = xaSbPut("rt_p384_mont_mul_hw", ["rt_p384_mont_mul_hw", null, 3n], __th_53);
  const __th_55 = xaSbPut("rt_p384_mont_sq_hw", ["rt_p384_mont_sq_hw", null, 3n], __th_54);
  const __th_56 = xaSbPut("rt_p384_add_hw", ["rt_p384_add_hw", null, 3n], __th_55);
  const __th_57 = xaSbPut("rt_p384_sub_hw", ["rt_p384_sub_hw", null, 3n], __th_56);
  const __th_58 = xaSbPut("rt_p384_lookup_hw", ["rt_p384_lookup_hw", null, 4n], __th_57);
  const __th_59 = xaSbPut("rt_modexp_hw_probe", ["rt_modexp_hw_probe", null, 1n], __th_58);
  const __th_60 = xaSbPut("rt_mont_mul_hw", ["rt_mont_mul_hw", null, 6n], __th_59);
  const __th_61 = xaSbPut("rt_mont_sqr_hw", ["rt_mont_sqr_hw", null, 6n], __th_60);
  const __th_62 = xaSbPut("rt_mont_gather_hw", ["rt_mont_gather_hw", null, 4n], __th_61);
  const __th_63 = xaSbPut("rt_mont_rmodn_hw", ["rt_mont_rmodn_hw", null, 4n], __th_62);
  const __th_64 = xaSbPut("rt_ffi_bmi2_probe", ["rt_ffi_bmi2_probe", null, 1n], __th_63);
  const __th_65 = xaSbPut("rt_ffi_leb128_dec_bmi2", ["rt_ffi_leb128_dec_bmi2", null, 5n], __th_64);
  return xaSbPut("rt_ffi_leb128_enc_bmi2", ["rt_ffi_leb128_enc_bmi2", null, 5n], __th_65);
}

/** True when `target` (string or target descriptor) uses x86-64 SysV ABI (where hand-assembled AEAD/ECC/ModExp HW leaves are linked). */
export function xaAirRtTargetX64SysvP(target: unknown): unknown {
  const ch = xaAirRtTargetChain(target);
  return (
    al_bool((!(xaAirRtInListP("x86-64", ch) === null))) &&
    al_bool((xaAirRtInListP("windows", ch) === null))
  );
}

/**
 * True when `target` is a non-Apple, non-Windows AArch64 target whose backend substitutes the hand-written
 * AESE/PMULL AEAD leaves (`xa_comp_aead_a64.aln`) for the `a64-aead-hw` stubs.
 */
export function xaAirRtTargetA64HwAeadP(target: unknown): unknown {
  const ch = xaAirRtTargetChain(target);
  return (
    al_bool((!(xaAirRtInListP("aarch64", ch) === null))) &&
    (
      al_bool((xaAirRtInListP("windows", ch) === null)) &&
      al_bool((!al_truthy(xaAirRtTargetAppleP(target))))
    )
  );
}

/** True when `target` (string or target descriptor) uses x86-64 SysV ABI for BMI2 LEB128 HW leaves. */
export function xaAirRtTargetX64SysvBmi2P(target: unknown): unknown {
  const ch = xaAirRtTargetChain(target);
  return (
    al_bool((!(xaAirRtInListP("x86-64", ch) === null))) &&
    al_bool((xaAirRtInListP("windows", ch) === null))
  );
}

/** Assembles merged runtime forms for a specific target, layering Win32 PAL overrides and non-x64 HW stubs. */
export function xaAirRtFullMergedFormsFor(target: unknown): unknown {
  if (al_truthy(xaAirRtTargetWindowsP(target))) {
    const dataList = [
      xaAirRtCoreData(),
      xaAirRtW1nData(),
      xaAirRtW1dData(),
      xaAirRtW1sData(),
      xaAirRtW1fData(),
      xaAirRtW1uData(),
      xaAirRtW2sData(),
      xaAirRtW2pData(),
      xaAirRtPalData(),
      xaAirRtPalWinData()
    ];
    const routineLists = [
      xaAirRtCoreRoutines(),
      xaAirRtW1nRoutines(),
      xaAirRtW1dRoutines(),
      xaAirRtW1dAeadNonx64Stubs(),
      xaAirRtW1dModexpNonx64Stubs(),
      xaAirRtW1sRoutines(),
      xaAirRtW1fRoutines(),
      xaAirRtW1uRoutines(),
      xaAirRtW2sRoutines(),
      xaAirRtW2pRoutines(),
      xaAirRtPalRoutines(),
      xaAirRtPalFfiBmi2Nonx64Stubs(),
      xaAirRtPalWinRoutines()
    ];
    const dlist = xaAirRtFlattenData(dataList, null);
    const routines = xaAirRtMergeRoutineGroups(routineLists, null);
    return xaAppendFast(dlist, routines);
  } else {
    const f0 = xaAirRtFullMergedForms();
    const f1 = (al_truthy(xaAirRtTargetX64SysvP(target)) ? f0 : (al_truthy(xaAirRtTargetA64HwAeadP(target)) ? xaAppendFast(xaAppendFast(f0, xaAirRtW1dAeadA64Stubs()), xaAirRtW1dModexpNonx64Stubs()) : xaAppendFast(xaAppendFast(f0, xaAirRtW1dAeadNonx64Stubs()), xaAirRtW1dModexpNonx64Stubs())));
    if (al_truthy(xaAirRtTargetX64SysvBmi2P(target))) {
      return f1;
    } else {
      return xaAppendFast(f1, xaAirRtPalFfiBmi2Nonx64Stubs());
    }
  }
}

/** Lowers the complete merged portable runtime (xa_rt_full) with effect inference for the requested target. */
export function xaAirRtFullMod(target: unknown): unknown {
  return xaAirRtLowerMod("xa_rt_full", xaAirRtFullMergedFormsFor(target), target);
}

/** Lowers the full runtime without effect fixup and pairs it with its complete function-label map. */
export function xaAirRtFullModAndLblMap(target: unknown): unknown {
  const rtMod = xaAirRtLowerModOpts("xa_rt_full", xaAirRtFullMergedFormsFor(target), target, null);
  const lblMap = xaAirRtAddTrampLbls(xaAirRtBuildFnLblLoop(xaAirModFuncs(rtMod), new Map()));
  return cons(rtMod, lblMap);
}

/** Builds the function-label map directly from raw routine headers without paying full lowering cost. */
export function xaAirRtHdrLblLoop(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_equal(xaAirRtKwStr(head(f)), "routine"))) {
      const hdr = xaAirRtParseRoutineHdr(f);
      const nm = nth(0n, hdr);
      const params = nth(1n, hdr);
      const attrs = nth(3n, hdr);
      const arity = (al_truthy(xaAirRtVariadicRtP(nm)) ? -1n : xaListLen(params));
      const __th_1 = acc;
      const __th_2 = xaSbPut(nm, [nm, null, arity], __th_1);
      const __th_3 = xaAirRtRegEntryAliases(attrs, arity, __th_2);
      return xaAirRtHdrLblLoop(tail(forms), __th_3);
    } else {
      return xaAirRtHdrLblLoop(tail(forms), acc);
    }
  }
}

/** Returns the complete runtime + trampoline function-label map parsed directly from merged routine headers. */
export function xaAirRtFullFnLblMap(): unknown {
  return xaAirRtAddTrampLbls(xaAirRtHdrLblLoop(xaAirRtFullMergedForms(), new Map()));
}

/** Populates the builtin-closure table mapping rt_clo_* labels to (target-fn-label arity) descriptors. */
export function xaAirRtBcloAddSpecs(specs: unknown, m: unknown): unknown {
  if ((specs === null)) {
    return m;
  } else {
    const sp = head(specs);
    const sfx = nth(0n, sp);
    const arity = nth(1n, sp);
    const flbl = ((tail(tail(sp)) === null) ? ("rt_b_" + sfx) : nth(2n, sp));
    const clbl = ("rt_clo_" + sfx);
    return xaAirRtBcloAddSpecs(tail(specs), xaSbPut(clbl, [flbl, arity], m));
  }
}

/** First half of the builtin-closure descriptor map (core, collections, strings, packed vectors, concurrency). */
// local
function xaAirRtBcloTableA(): unknown {
  const m0 = xaAirRtBcloAddSpecs([
    ["cons", 2n],
    ["car", 1n],
    ["cdr", 1n],
    ["cadr", 1n],
    ["cddr", 1n],
    ["caar", 1n],
    ["cdar", 1n],
    ["list", -1n],
    ["null", 1n],
    ["not", 1n],
    ["pairp", 1n],
    ["symbolp", 1n],
    ["stringp", 1n],
    ["numberp", 1n],
    ["functionp", 1n],
    ["eq", 2n],
    ["equal", 2n],
    ["append", -1n],
    ["reverse", 1n],
    ["length", 1n],
    ["nth", 2n],
    ["elt", 2n],
    ["assoc", 2n],
    ["member", 2n],
    ["add", -1n],
    ["sub", -1n],
    ["mul", -1n],
    ["div", 2n, "rt_div2"],
    ["mod", 2n, "rt_mod2"],
    ["lt", 2n],
    ["gt", 2n],
    ["le", 2n],
    ["ge", 2n],
    ["num_eq", 2n],
    ["string_length", 1n],
    ["string_ref", 2n],
    ["substring", 3n],
    ["string_append", -1n],
    ["string_downcase", 1n],
    ["char_code", 1n],
    ["string_to_symbol", 1n],
    ["symbol_to_string", 1n],
    ["string_to_number", 1n],
    ["number_to_string", 1n],
    ["funcall", -1n],
    ["apply", -1n],
    ["read_file", 1n],
    ["write_file", 2n],
    ["write_stdout", 1n],
    ["read_line", 0n],
    ["cli_args", 0n],
    ["format_sexp", 1n],
    ["format_program", 1n],
    ["parse_lisp", 1n],
    ["print", -1n],
    ["print_err", -1n],
    ["xa_try", 1n],
    ["error", -1n],
    ["vec", -1n],
    ["vec_ref", 2n],
    ["vec_set", 3n],
    ["vec_len", 1n],
    ["vecp", 1n],
    ["make_map", 0n],
    ["map", -1n, "rt_b_map_new"],
    ["map_get", 2n],
    ["map_put", 3n],
    ["map_has", 2n],
    ["map_del", 2n],
    ["map_len", 1n],
    ["map_keys", 1n],
    ["mapp", 1n],
    ["bytes_byte", 1n],
    ["bytes_u32", 1n],
    ["bytes_u64", 1n],
    ["bytes_concat", 1n],
    ["bytes_patch_u32", 3n],
    ["bytes_write_file", 3n],
    ["spawn", 2n],
    ["self", 0n],
    ["pidp", 1n],
    ["send", 2n],
    ["recv", 0n],
    ["recv_timeout", 1n],
    ["recv_mbox_raw", 1n],
    ["recv_deadline", 1n],
    ["recv_stash_put", 1n],
    ["recv_stash_take", 0n],
    ["monitor", 1n],
    ["node_listen", 2n],
    ["node_connect", 3n],
    ["make_pid", 2n],
    ["char_code_at", 2n],
    ["string_eq_at", 3n],
    ["string_find", 3n],
    ["string_join", 2n],
    ["xa_jit_call", 3n],
    ["xa_jit_sandbox", -1n],
    ["fx_add", 2n],
    ["fx_sub", -1n, "rt_b_fx_sub_v"],
    ["fx_mul", 2n],
    ["fx_div", 2n],
    ["fx_mod", 2n],
    ["fx_lt", 2n],
    ["fx_gt", 2n],
    ["fx_le", 2n],
    ["fx_ge", 2n],
    ["fx_eq", 2n],
    ["fxand", 2n],
    ["fxor", 2n],
    ["fxxor", 2n],
    ["fxshl", 2n],
    ["fxshr", 2n],
    ["sys_argv", 0n],
    ["sys_stat", 1n],
    ["sys_lstat", 1n],
    ["sys_readlink", 1n],
    ["sys_getcwd", 0n],
    ["append_file", 2n],
    ["sys_mkdir", 1n],
    ["sys_rename", 2n],
    ["sys_unlink", 1n],
    ["sys_time_ns", 0n],
    ["sys_wall_seconds", 0n],
    ["sys_readdir", 1n],
    ["sys_exec", 2n],
    ["proc_spawn", 1n],
    ["proc_write", 2n],
    ["proc_read_line", 1n],
    ["proc_wait", 1n],
    ["bytes_u32_at", 2n],
    ["bytes_u64_at", 2n],
    ["mmap_file", 1n],
    ["f64_vec_axpy", 3n],
    ["xa_jit_sandbox_stats", -1n],
    ["unix_listen", 1n],
    ["unix_accept", 1n],
    ["unix_connect", 1n],
    ["unix_read_line_bounded", 3n],
    ["unix_read_line", 1n],
    ["unix_write_bounded", 3n],
    ["unix_write", 2n],
    ["unix_close", 1n],
    ["write_elf_raw", 2n],
    ["shm_ring_attach", 1n],
    ["shm_ring_call", 3n],
    ["shm_ring_close", 1n]
  ], new Map());
  return xaAirRtBcloAddSpecs([
    ["bytes_skip_ws", 2n],
    ["bytes_scan_atom", 2n],
    ["bytes_find_byte", 3n],
    ["bytes_find_non_ascii", 2n],
    ["bytes_find_html_special", 2n],
    ["bytes_find_byte_in", 4n],
    ["bytes_find_json_special", 3n],
    ["bytes_skip_json_ws", 3n],
    ["strbuf_new", 1n],
    ["strbufp", 1n],
    ["strbuf_len", 1n],
    ["strbuf_to_str", 1n],
    ["strbuf_clear", 1n],
    ["strbuf_push_byte", 2n],
    ["strbuf_push_str", 2n],
    ["strbuf_push_i64", 2n],
    ["strbuf_push_slice", 4n],
    ["strbuf_push_backref", 3n],
    ["bytes_i64_at", 2n],
    ["slice", 3n],
    ["slicep", 1n],
    ["slice_len", 1n],
    ["slice_ref", 2n],
    ["slice_to_string", 1n],
    ["slice_to_symbol", 1n],
    ["slice_eq", 2n],
    ["map_from_pairs", 1n],
    ["map_merge", 2n],
    ["map_fold", 3n],
    ["f64_vec_from_list", 1n],
    ["f64_vec_len", 1n],
    ["f64_vec_ref", 2n],
    ["f64_vec_dot", 2n],
    ["f64", 1n],
    ["f64_to_int", 1n],
    ["f64_to_str", 1n],
    ["f64p", 1n],
    ["f64_add", 2n],
    ["f64_sub", 2n],
    ["f64_mul", 2n],
    ["f64_div", 2n],
    ["f64_sqrt", 1n],
    ["f64_floor", 1n],
    ["f64_ceil", 1n],
    ["f64_trunc", 1n],
    ["f64_lt", 2n],
    ["f64_gt", 2n],
    ["f64_eq", 2n],
    ["pmap", 2n],
    ["len", 1n],
    ["at", 2n],
    ["put", 3n],
    ["str", 1n],
    ["sym", 1n],
    ["int", 1n],
    ["i64_vecp", 1n],
    ["i64_vec_len", 1n],
    ["i64_vec_make", 2n],
    ["i64_vec_from_list", 1n],
    ["i64_vec_ref", 2n],
    ["i64_vec_set", 3n],
    ["i64_vec_sum", 1n],
    ["f64_vec_add", 2n],
    ["f64_vec_mul", 2n],
    ["f64_vec_scale", 2n],
    ["f64_vec_sum", 1n],
    ["f64_vec_set", 3n],
    ["f32_vec_make", 2n],
    ["f32_vec_from_list", 1n],
    ["f32_vecp", 1n],
    ["f64_vecp", 1n],
    ["f32_vec_len", 1n],
    ["f32_vec_ref", 2n],
    ["f32_vec_set", 3n],
    ["f32_vec_dot", 2n],
    ["f32_vec_add", 2n],
    ["f32_vec_scale", 2n],
    ["f32_vec_sum", 1n],
    ["i32_vec_make", 2n],
    ["i32_vec_from_list", 1n],
    ["i32_vecp", 1n],
    ["i32_vec_len", 1n],
    ["i32_vec_ref", 2n],
    ["i32_vec_set", 3n],
    ["i32_vec_add", 2n],
    ["i32_vec_dot", 2n],
    ["i32_vec_sum", 1n],
    ["i32_vec_argon2_fill_block", 7n],
    ["i32_vec_vp8l_xform", 6n],
    ["i32_vec_jpeg_idct8x8", 5n],
    ["i64_vec_jpeg_fdct8x8", 7n],
    ["u8_vec_make", 2n],
    ["u8_vec_from_list", 1n],
    ["u8_vecp", 1n],
    ["u8_vec_len", 1n],
    ["u8_vec_ref", 2n],
    ["u8_vec_set", 3n],
    ["u8_vec_find", 3n],
    ["u8_vec_copy_str", 3n],
    ["u8_vec_copy_str_2d", 5n],
    ["u8_vec_blit_2d", 8n],
    ["u8_vec_u16_at", 2n],
    ["u8_vec_u32_at", 2n],
    ["u8_vec_u56_at", 2n],
    ["u8_vec_set_u16", 3n],
    ["u8_vec_set_u32", 3n],
    ["u8_vec_set_u56", 3n],
    ["u8_vec_copy", 5n],
    ["u8_vec_fill", 4n],
    ["u8_vec_eq_range", 5n],
    ["u8_vec_byte_op", 8n],
    ["u8_vec_lut256", 6n],
    ["u8_vec_swizzle4", 6n],
    ["u8_vec_deinterleave", 7n],
    ["u8_vec_interleave", 7n],
    ["u8_vec_macc_u8", 8n],
    ["u8_vec_resample_h", 8n],
    ["u8_vec_resample_v16", 8n],
    ["u8_vec_png_unfilter_row", 9n],
    ["u8_vec_vp8_lpf", 6n],
    ["u8_vec_sum", 1n],
    ["pmap_vec", 2n],
    ["pfold", 4n],
    ["par_run", 1n],
    ["future", 1n],
    ["force", 1n],
    ["futurep", 1n],
    ["sha256", 1n],
    ["hmac_sha256", 2n],
    ["xa_jit_sandbox_isolated", -1n]
  ], m0);
}

/** Second half of the builtin-closure descriptor map (FFI, fd/uring, SIMD kernels, crypto, word and vecx builtins). */
// local
function xaAirRtBcloTableB(m1: unknown): unknown {
  const __th_1 = m1;
  const __th_2 = xaAirRtBcloAddSpecs([
    ["ffi_ptr_add", 2n, "rt_ffi_ptr_add"],
    ["ffi_read_bytes", 2n, "rt_ffi_read_bytes"],
    ["ffi_write_bytes", 3n, "rt_ffi_write_bytes"],
    ["ffi_read_str", 2n, "rt_ffi_read_str"],
    ["ffi_read_cstr", 2n, "rt_ffi_read_cstr"],
    ["ffi_read_i64", 2n, "rt_ffi_read_i64"],
    ["ffi_read_i64_fx", 2n, "rt_ffi_read_i64_fx"],
    ["ffi_write_i64", 3n, "rt_ffi_write_i64"],
    ["ffi_read_i32", 2n, "rt_ffi_read_i32"],
    ["ffi_read_u32", 2n, "rt_ffi_read_u32"],
    ["ffi_write_i32", 3n, "rt_ffi_write_i32"],
    ["ffi_read_f64", 2n, "rt_ffi_read_f64"],
    ["ffi_read_f32", 2n, "rt_ffi_read_f32"],
    ["ffi_write_f64", 3n, "rt_ffi_write_f64"],
    ["ffi_write_f32", 3n, "rt_ffi_write_f32"],
    ["ffi_read_u32_be", 2n, "rt_ffi_read_u32_be"],
    ["ffi_write_u32_be", 3n, "rt_ffi_write_u32_be"],
    ["ffi_read_u64_be", 2n, "rt_ffi_read_u64_be"],
    ["ffi_write_u64_be", 3n, "rt_ffi_write_u64_be"],
    ["ffi_read_u8", 2n, "rt_ffi_read_u8"],
    ["ffi_write_u8", 3n, "rt_ffi_write_u8"],
    ["ffi_memcpy", 3n, "rt_ffi_memcpy"],
    ["ffi_memset", 3n, "rt_ffi_memset"],
    ["ffi_find_json_special", 3n, "rt_ffi_find_json_special"],
    ["ffi_skip_json_ws", 3n, "rt_ffi_skip_json_ws"],
    ["ffi_span_eq", 3n, "rt_ffi_span_eq"],
    ["ffi_copy_at", 5n, "rt_ffi_copy_at"],
    ["ffi_scan_copy_json_str", 6n, "rt_ffi_scan_copy_json_str"],
    ["ffi_parse_i64_to", 5n, "rt_ffi_parse_i64_to"],
    ["ffi_parse_f64_to", 5n, "rt_ffi_parse_f64_to"],
    ["ffi_memeq", 5n, "rt_ffi_memeq"],
    ["ffi_read_leb128_to", 5n, "rt_ffi_read_leb128_to"],
    ["ffi_read_zigzag_to", 5n, "rt_ffi_read_zigzag_to"],
    ["ffi_read_zigzag_array", 5n, "rt_ffi_read_zigzag_array"],
    ["ffi_write_leb128", 4n, "rt_ffi_write_leb128"],
    ["ffi_write_zigzag", 4n, "rt_ffi_write_zigzag"],
    ["ffi_write_zigzag_from", 5n, "rt_ffi_write_zigzag_from"],
    ["ffi_write_zigzag_array", 5n, "rt_ffi_write_zigzag_array"],
    ["ffi_write_i64_dec", 4n, "rt_ffi_write_i64_dec"],
    ["ffi_read_f64_vec", 2n, "rt_ffi_read_f64_vec"],
    ["ffi_read_f64_vec_into", 3n, "rt_ffi_read_f64_vec_into"],
    ["ffi_write_f64_vec", 3n, "rt_ffi_write_f64_vec"],
    ["ffi_read_i64_vec", 2n, "rt_ffi_read_i64_vec"],
    ["ffi_write_i64_vec", 3n, "rt_ffi_write_i64_vec"],
    ["ffi_f64_dot_ptr", 3n, "rt_ffi_f64_dot_ptr"],
    ["ffi_f64_dot_norm_ptr", 3n, "rt_ffi_f64_dot_norm_ptr"],
    ["ffi_alloc_buf", 1n, "rt_ffi_alloc_buf"],
    ["ffi_free_buf", 2n, "rt_ffi_free_buf"],
    ["ffi_state_get", 0n, "rt_ffi_state_get"],
    ["ffi_state_set", 1n, "rt_ffi_state_set"],
    ["ffi_handle_new", 1n, "rt_ffi_handle_new"],
    ["ffi_handle_get", 1n, "rt_ffi_handle_get"],
    ["ffi_handle_set", 2n, "rt_ffi_handle_set"],
    ["ffi_handle_take", 1n, "rt_ffi_handle_take"],
    ["ffi_handle_put", 2n, "rt_ffi_handle_put"],
    ["ffi_handle_poison", 1n, "rt_ffi_handle_poison"],
    ["ffi_handle_free", 1n, "rt_ffi_handle_free"],
    ["ffi_handle_valid_p", 1n, "rt_ffi_handle_valid_p"],
    ["ffi_ext_bytes_wrap", 1n, "rt_ffi_ext_bytes_wrap"],
    ["ext_bytes_p", 1n, "rt_ext_bytes_p"],
    ["ext_bytes_from_str", 1n, "rt_ext_bytes_from_str"],
    ["ext_bytes_len", 1n, "rt_ext_bytes_len"],
    ["mut_bytes_p", 1n, "rt_mut_bytes_p"],
    ["mut_bytes_len", 1n, "rt_mut_bytes_len"],
    ["mut_bytes_u8_at", 2n, "rt_mut_bytes_u8_at"],
    ["mut_bytes_u16_at", 2n, "rt_mut_bytes_u16_at"],
    ["mut_bytes_u32_at", 2n, "rt_mut_bytes_u32_at"],
    ["mut_bytes_i64_at", 2n, "rt_mut_bytes_i64_at"],
    ["mut_bytes_set_u8", 3n, "rt_mut_bytes_set_u8"],
    ["mut_bytes_set_u16", 3n, "rt_mut_bytes_set_u16"],
    ["mut_bytes_set_u32", 3n, "rt_mut_bytes_set_u32"],
    ["mut_bytes_set_i64", 3n, "rt_mut_bytes_set_i64"],
    ["mut_bytes_fill", 4n, "rt_mut_bytes_fill"],
    ["mut_bytes_copy_from", 5n, "rt_mut_bytes_copy_from"],
    ["mut_bytes_swizzle4", 6n, "rt_mut_bytes_swizzle4"],
    ["mut_bytes_color_conv", 9n, "rt_mut_bytes_color_conv"],
    ["mut_bytes_png_unfilter", 9n, "rt_mut_bytes_png_unfilter"],
    ["mut_bytes_yuv420_to_rgba", 9n, "rt_mut_bytes_yuv420_to_rgba"],
    ["ext_bytes_u8_at", 2n, "rt_ext_bytes_u8_at"],
    ["ext_bytes_u16_at", 2n, "rt_ext_bytes_u16_at"],
    ["ext_bytes_u32_at", 2n, "rt_ext_bytes_u32_at"],
    ["ext_bytes_i64_at", 2n, "rt_ext_bytes_i64_at"],
    ["ext_bytes_u64_at", 2n, "rt_ext_bytes_u64_at"],
    ["ext_bytes_slice", 3n, "rt_ext_bytes_slice"],
    ["ext_bytes_to_str", 3n, "rt_ext_bytes_to_str"],
    ["ext_bytes_crc32c", 4n, "rt_ext_bytes_crc32c"],
    ["ext_bytes_eq", 2n, "rt_ext_bytes_eq"],
    ["ext_bytes_eq_str_at", 3n, "rt_ext_bytes_eq_str_at"],
    ["ext_bytes_cmp_str_range", 4n, "rt_ext_bytes_cmp_str_range"],
    ["ext_bytes_f32_dot_at", 4n, "rt_ext_bytes_f32_dot_at"],
    ["ext_bytes_f32_l2_at", 4n, "rt_ext_bytes_f32_l2_at"],
    ["ext_bytes_f32_certify_slab", 5n, "rt_b_ext_bytes_f32_certify_slab"],
    ["ffi_secret_alloc", 1n, "rt_ffi_secret_alloc"],
    ["ffi_zeroize", 2n, "rt_ffi_zeroize"],
    ["sys_fd_read_ptr", 3n],
    ["sys_fd_read_exact_ptr", 3n],
    ["sys_fd_write_ptr", 3n],
    ["sys_fd_read_bytes", 2n],
    ["sys_fd_write_bytes", 4n]
  ], __th_1);
  const __th_3 = xaAirRtBcloAddSpecs([
    ["fd_open", 3n],
    ["fd_close", 1n],
    ["fd_size", 1n],
    ["fd_pread", 3n],
    ["fd_pwrite", 3n],
    ["fd_write_append", 2n],
    ["fd_pread_u8", 3n],
    ["fd_pwrite_u8", 5n],
    ["fd_fdatasync", 1n],
    ["fd_ftruncate", 2n],
    ["fd_fallocate", 3n],
    ["fd_fallocate_keep_size", 3n],
    ["fd_pwrite_u8_slice", 5n, "rt_b_fd_pwrite_u8"],
    ["crc32c_u8_vec", 4n],
    ["crc32c_str", 4n],
    ["crc32_ieee_u8_vec", 4n],
    ["crc32_ieee_str", 4n],
    ["adler32_update", 4n],
    ["adler32_combine", 3n],
    ["fd_fsync_dir", 1n],
    ["fd_flock", 2n],
    ["fd_mmap_ro", 3n],
    ["fd_munmap", 1n],
    ["fd_mmap_len", 1n],
    ["fd_mmap_read_u8", 3n],
    ["fd_mmap_read_i64", 2n],
    ["fd_mmap_read_i64_vec", 3n],
    ["fd_mmap_read_f64_vec", 3n],
    ["fd_mmap_read_i32_vec", 3n],
    ["fd_mmap_read_f32_vec", 3n],
    ["bytes_crc32c", 3n],
    ["bytes_to_i64_vec", 3n],
    ["bytes_to_f64_vec", 3n],
    ["bytes_to_i32_vec", 3n],
    ["bytes_to_f32_vec", 3n],
    ["bytes_from_tvec", 3n],
    ["i32_vec_filter_range", 5n],
    ["f64_vec_filter_sel", 5n],
    ["i32_vec_hist", 4n],
    ["f64_vec_scatter_add", 5n],
    ["i64_vec_radix_part8", 4n],
    ["i32_vec_pack_cond", 7n],
    ["i64_vec_count_distinct_sel", 2n],
    ["i64_vec_hash_sum", 4n],
    ["f64_vec_mul_add1", 3n],
    ["f64_vec_scatter_add2", 6n],
    ["i32_vec_filter_sel", 4n],
    ["f64_vec_dot_sel", 3n],
    ["i32_vec_mask_range", 5n],
    ["f64_vec_mask_filter", 6n],
    ["f64_vec_mask_dot", 4n],
    ["f32_vec_dot_batch", 8n],
    ["f32_vec_dot_rows", 7n],
    ["f32_vec_dot_at", 5n],
    ["ext_bytes_f32_dot_batch", 9n],
    ["ext_bytes_f32_beam_search", 4n],
    ["f64_beam_reset", 4n],
    ["f64_beam_merge", 7n],
    ["f64_beam_pop", 2n],
    ["f64_beam_sort", 3n],
    ["f32_vec_rng_select", 10n],
    ["f32_beam_step", 10n],
    ["f32_beam_search", 10n],
    ["u8_vec_hamming_rows", 6n],
    ["u8_vec_adc_rows", 6n],
    ["uring_probe", 0n],
    ["uring_batch_pwrite_sync", 4n],
    ["uring_batch_pread_u8", 3n],
    ["uring_open", 1n],
    ["uring_close", 1n],
    ["uring_ring_pwrite_sync", 5n],
    ["uring_ring_pread_u8", 4n]
  ], __th_2);
  const __th_4 = xaAirRtBcloAddSpecs([
    ["bytes_u16_at", 2n],
    ["bytes_u56_at", 2n],
    ["bytes_u16be_at", 2n],
    ["bytes_u32be_at", 2n],
    ["fxmulhi", 2n],
    ["strbuf_push_u16", 2n],
    ["strbuf_push_u32", 2n],
    ["strbuf_push_u56", 2n],
    ["strbuf_push_u64", 2n],
    ["bytes_f64_at", 2n],
    ["bytes_f32_at", 2n],
    ["bytes_f64be_at", 2n],
    ["f64_vec_make", 2n],
    ["vec_make", 2n],
    ["bytes_ascii_upcase", 1n],
    ["bytes_ascii_downcase", 1n],
    ["bytes_xxh32", 4n],
    ["bytes_xxh64", 4n],
    ["bytes_xxh64_low", 4n],
    ["bytes_aes128_ecb_block", 2n],
    ["bytes_aes256_ecb_block", 2n],
    ["bytes_aes128_ecb_decrypt_block", 2n],
    ["bytes_aes256_ecb_decrypt_block", 2n],
    ["bytes_aes128_cbc_mac", 3n],
    ["bytes_aes128_ctr32be", 3n],
    ["bytes_aes128_gcm_seal", 4n],
    ["bytes_aes128_gcm_open", 4n],
    ["bytes_aes256_gcm_seal", 4n],
    ["bytes_aes256_gcm_open", 4n],
    ["bytes_aes128_gcm_seal_iv", 4n],
    ["bytes_aes128_gcm_open_iv", 4n],
    ["bytes_aes256_gcm_seal_iv", 4n],
    ["bytes_aes256_gcm_open_iv", 4n],
    ["bytes_chacha20_poly1305_seal", 4n],
    ["bytes_chacha20_poly1305_open", 4n],
    ["secret_slot_from_ffi", 2n],
    ["secret_slot_aead_seal_into", 7n],
    ["secret_slot_aead_open_into", 7n],
    ["bytes_sha256_midstate", 1n],
    ["bytes_sha256_from_midstate", 5n],
    ["bytes_sha256_slice", 4n],
    ["bytes_sha512", 1n],
    ["bytes_sha384", 1n],
    ["bytes_sha1", 1n],
    ["bytes_hmac_sha1", 2n],
    ["bytes_hmac_sha256_init", 1n],
    ["bytes_hmac_sha256_mac", 2n],
    ["bytes_blake2b", 3n],
    ["bytes_blake2b_param", 5n],
    ["bytes_modexp_ct", 3n],
    ["bytes_keccak_f1600", 1n],
    ["bytes_keccak_absorb", 3n],
    ["bytes_keccak_sponge", 4n],
    ["i64_vec_ntt", 4n],
    ["bytes_keccak_f1600_4x", 1n],
    ["bytes_keccak_xof4x", 4n],
    ["i64_vec_pqmul", 4n],
    ["i64_vec_ecc", 4n],
    ["strbuf_push_f64", 2n],
    ["strbuf_push_f32", 2n],
    ["f64_to_bits", 1n],
    ["bits_to_f64", 1n],
    ["i64_popcnt", 1n],
    ["i64_ctz", 1n],
    ["i64_clz", 1n],
    ["f64_fma", 3n],
    ["f32_fma", 3n],
    ["f16_bits_to_f32", 1n],
    ["f32_to_f16_bits", 1n],
    ["vecx_append", 2n],
    ["vecx_push", 2n],
    ["vecx_sub", 3n],
    ["vecx_take", 2n],
    ["vecx_drop", 2n],
    ["vecx_tail", 1n]
  ], __th_3);
  return xaAirRtBcloAddSpecs(xaWordU64BcloSpecs(), __th_4);
}

/** Returns the complete map of first-class builtin closure descriptors (rt_clo_*) emitted on demand. */
export function xaAirRtBcloTable(): unknown {
  return xaAirRtBcloTableB(xaAirRtBcloTableA());
}

/**
 * Proven result kind of the f32 gather-dot, f64 beam, beam-step and diversity-selection runtime builtins (copying
 * and in-place forms), else nil.
 */
export function xaAirRtSimdFact(rtn: unknown): unknown {
  if ((al_equal(rtn, "rt_b_f32_vec_dot_at") ||
    al_equal(rtn, "rt_ext_bytes_f32_dot_at") ||
    al_equal(rtn, "rt_ext_bytes_f32_l2_at"))) {
    return ["kind", "f64"];
  } else if ((al_equal(rtn, "rt_b_f32_vec_rng_select") || al_equal(rtn, "rt_fbip_f32_vec_rng_select"))) {
    return ["kind", "i32-vec"];
  } else if ((al_equal(rtn, "rt_b_f32_vec_dot_batch") ||
    al_equal(rtn, "rt_fbip_f32_vec_dot_batch") ||
    al_equal(rtn, "rt_b_ext_bytes_f32_dot_batch") ||
    al_equal(rtn, "rt_fbip_ext_bytes_f32_dot_batch") ||
    al_equal(rtn, "rt_b_ext_bytes_f32_beam_search") ||
    al_equal(rtn, "rt_fbip_ext_bytes_f32_beam_search") ||
    al_equal(rtn, "rt_b_f32_vec_dot_rows") ||
    al_equal(rtn, "rt_fbip_f32_vec_dot_rows") ||
    al_truthy(stringEqAt(rtn, 0n, "rt_b_f64_beam_")) ||
    al_truthy(stringEqAt(rtn, 0n, "rt_fbip_f64_beam_")) ||
    al_equal(rtn, "rt_b_f32_beam_step") ||
    al_equal(rtn, "rt_fbip_f32_beam_step") ||
    al_equal(rtn, "rt_b_f32_beam_search") ||
    al_equal(rtn, "rt_fbip_f32_beam_search") ||
    al_equal(rtn, "rt_b_u8_vec_hamming_rows") ||
    al_equal(rtn, "rt_fbip_u8_vec_hamming_rows") ||
    al_equal(rtn, "rt_b_u8_vec_adc_rows") ||
    al_equal(rtn, "rt_fbip_u8_vec_adc_rows"))) {
    return ["kind", "f64-vec"];
  } else {
    return null;
  }
}

/** Checks whether a string label is a fresh rt_clo_* entry in tbl (rejecting non-'r' prefixes before hashing). */
export function xaAirRtNewBcloP(lbl: unknown, tbl: unknown, seen: unknown): unknown {
  return (
    (al_len(lbl) >= 7n)
      ? (
        (al_at(lbl, 0n) === 114n)
          ? (
            al_truthy(stringEqAt(lbl, 0n, "rt_clo_"))
              ? (al_truthy(xaSbHasP(lbl, tbl)) ? al_bool((!(al_truthy(xaSbHasP(lbl, seen))))) : null)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Records a referenced builtin closure label once if present in the builtin-closure table. Every table key
 * starts with "rt_clo_", so a non-allocating prefix test rejects all other strings before any hashing.
 */
export function xaAirRtAddBclo(lbl: unknown, tbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((stringp(lbl) && al_truthy(xaAirRtNewBcloP(lbl, tbl, seen)))) {
    return cons(xaSbPut(lbl, true, seen), cons(lbl, acc));
  } else {
    return cons(seen, acc);
  }
}

/** Resolves a __xa_b_* or builtin name from h.clo.new to its canonical rt_clo_* label. */
export function xaAirRtResolveCloLbl(cname: unknown): unknown {
  const subnm = (
    ((al_len(cname) >= 7n) && al_equal(al_sub(cname, 0n, 7n), "__xa_b_"))
      ? al_sub(cname, 7n, al_len(cname))
      : cname
  );
  const bi = xaBuiltinInfo(subnm);
  if ((!(bi === null))) {
    return nth(2n, bi);
  } else {
    return cname;
  }
}

/** Pushes vector elements onto an iterative scan stack for S-expression builtin-closure discovery. */
export function xaAirRtPushVecElems(v: unknown, i: unknown, n: unknown, stk: unknown): unknown {
  if ((i >= n)) {
    return stk;
  } else {
    return xaAirRtPushVecElems(v, al_wrap((i + 1n)), n, cons(al_at(v, i), stk));
  }
}

/** Fast-rejects the common AIR operand tag symbols so symbol-to-string is never called on them during scanning. */
export function xaAirRtAirTagSymP(x: unknown): unknown {
  return (
    al_eq(x, sym("var")) ||
    (
      al_eq(x, sym("imm-i")) ||
      (
        al_eq(x, sym("imm-sym")) ||
        (
          al_eq(x, sym("imm-f")) ||
          (al_eq(x, sym("imm-b")) || (al_eq(x, sym("type")) || al_eq(x, sym("blk"))))
        )
      )
    )
  );
}

/**
 * Walks a list spine and deferred work stack without allocating cons cells for list traversal or 2-element AIR
 * operands, preserving exact left-to-right pair order and right-to-left vector element order with compact code.
 */
export function xaAirRtScanListBclos(xs: unknown, stk: unknown, tbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    if ((stk === null)) {
      return cons(seen, acc);
    } else {
      return xaAirRtScanListBclos(head(stk), tail(stk), tbl, seen, acc);
    }
  } else if (pairp(xs)) {
    const hd = head(xs);
    const tl = tail(xs);
    if (pairp(hd)) {
      const h1 = head(hd);
      const h2 = tail(hd);
      if ((pairp(h2) && (tail(h2) === null) && symbolp(h1) && al_truthy(xaAirRtAirTagSymP(h1)))) {
        const v = head(h2);
        if (stringp(v)) {
          if (al_truthy(xaAirRtNewBcloP(v, tbl, seen))) {
            return xaAirRtScanListBclos(tl, stk, tbl, xaSbPut(v, true, seen), cons(v, acc));
          } else {
            return xaAirRtScanListBclos(tl, stk, tbl, seen, acc);
          }
        } else if ((numberp(v) || (v === null) || f64p(v))) {
          return xaAirRtScanListBclos(tl, stk, tbl, seen, acc);
        } else {
          return xaAirRtScanListBclos(h2, ((tl === null) ? stk : cons(tl, stk)), tbl, seen, acc);
        }
      } else {
        return xaAirRtScanListBclos(hd, ((tl === null) ? stk : cons(tl, stk)), tbl, seen, acc);
      }
    } else if (stringp(hd)) {
      if (al_truthy(xaAirRtNewBcloP(hd, tbl, seen))) {
        return xaAirRtScanListBclos(tl, stk, tbl, xaSbPut(hd, true, seen), cons(hd, acc));
      } else {
        return xaAirRtScanListBclos(tl, stk, tbl, seen, acc);
      }
    } else if (symbolp(hd)) {
      if (al_truthy(xaAirRtAirTagSymP(hd))) {
        return xaAirRtScanListBclos(tl, stk, tbl, seen, acc);
      } else {
        const s = symbolToString(hd);
        if (al_truthy(xaAirRtNewBcloP(s, tbl, seen))) {
          return xaAirRtScanListBclos(tl, stk, tbl, xaSbPut(s, true, seen), cons(s, acc));
        } else {
          return xaAirRtScanListBclos(tl, stk, tbl, seen, acc);
        }
      }
    } else if (vecp(hd)) {
      return xaAirRtScanListBclos(xaAirRtPushVecElems(hd, 0n, al_len(hd), null), ((tl === null) ? stk : cons(tl, stk)), tbl, seen, acc);
    } else {
      return xaAirRtScanListBclos(tl, stk, tbl, seen, acc);
    }
  } else if ((stringp(xs) || symbolp(xs) || vecp(xs))) {
    return xaAirRtScanListBclos([xs], stk, tbl, seen, acc);
  } else {
    return xaAirRtScanListBclos(null, stk, tbl, seen, acc);
  }
}

/** Iteratively walks AIR/compiler data structures to find all referenced rt_clo_* builtin closure labels. */
export function xaAirRtScanSexpBclos(stk: unknown, tbl: unknown, seen: unknown, acc: unknown): unknown {
  return xaAirRtScanListBclos(stk, null, tbl, seen, acc);
}

/** Scans one block's instructions (including h.clo.new callees) for referenced builtin closure labels. */
export function xaAirRtCollectInstsBclos(insts: unknown, i: unknown, n: unknown, tbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(seen, acc);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const args = xaAirInstArgs(ins);
    if (((al_len(op) === 9n) && al_equal(op, "h.clo.new"))) {
      const lbl = xaAirRtResolveCloLbl(xaAirVCalleeName(args));
      const res1 = (
        (stringp(lbl) && al_truthy(xaAirRtNewBcloP(lbl, tbl, seen)))
          ? xaAirRtScanListBclos(args, null, tbl, xaSbPut(lbl, true, seen), cons(lbl, acc))
          : xaAirRtScanListBclos(args, null, tbl, seen, acc)
      );
      return xaAirRtCollectInstsBclos(insts, al_wrap((i + 1n)), n, tbl, head(res1), tail(res1));
    } else {
      const res1 = xaAirRtScanListBclos(args, null, tbl, seen, acc);
      return xaAirRtCollectInstsBclos(insts, al_wrap((i + 1n)), n, tbl, head(res1), tail(res1));
    }
  }
}

/** Scans all basic blocks and terminators of a function for referenced builtin closure labels. */
export function xaAirRtCollectBlksBclos(blks: unknown, b: unknown, nb: unknown, tbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return cons(seen, acc);
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const insts = xaAirBlkInsts(blk);
    const r0 = xaAirRtCollectInstsBclos(insts, 0n, xaAirVNinsts(insts), tbl, seen, acc);
    const tm = xaAirBlkTerm(blk);
    const r1 = ((tm === null) ? r0 : xaAirRtScanSexpBclos(xaAirTermArgs(tm), tbl, head(r0), tail(r0)));
    return xaAirRtCollectBlksBclos(blks, al_wrap((b + 1n)), nb, tbl, head(r1), tail(r1));
  }
}

/** Scans all functions in a lowered module for referenced builtin closure labels. */
export function xaAirRtCollectFnsBclos(fns: unknown, tbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return cons(seen, acc);
  } else {
    const blks = xaAirFnBlocks(head(fns));
    const r = xaAirRtCollectBlksBclos(blks, 0n, xaAirVNblks(blks), tbl, seen, acc);
    return xaAirRtCollectFnsBclos(tail(fns), tbl, head(r), tail(r));
  }
}

/** Collects the deduplicated list of rt_clo_* builtin closures needed across lowered AIR and compiler data/quotes. */
export function xaAirRtCollectBcloRefs(lmod: unknown, cmod: unknown): unknown {
  const tbl = xaAirRtBcloTable();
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

/** Maps an AIR trap kind string (type, bounds, div0, fuel, stack, etc.) to its runtime trap routine label. */
export function xaAirRtTrapLabel(kind: unknown): unknown {
  if (al_equal(kind, "type")) {
    return "rt_err_type";
  } else if (al_equal(kind, "pair")) {
    return "rt_err_pair";
  } else if (al_equal(kind, "int")) {
    return "rt_err_not_num";
  } else if (al_equal(kind, "i64")) {
    return "rt_err_i64_val";
  } else if (al_equal(kind, "bounds")) {
    return "rt_prim_oob";
  } else if (al_equal(kind, "div0")) {
    return "rt_div_zero";
  } else if (al_equal(kind, "arity")) {
    return "rt_err_arity";
  } else if (al_equal(kind, "overflow")) {
    return "rt_err_i64raw_ovf";
  } else if (al_equal(kind, "cap")) {
    return "rt_sb_cap_err";
  } else if (al_equal(kind, "stack")) {
    return "rt_sb_stack_err";
  } else if (al_equal(kind, "fuel")) {
    return "rt_sandbox_fuel_err";
  } else if (al_equal(kind, "oom")) {
    return "rt_gc_oom";
  } else {
    return "rt_err_type";
  }
}

/** Adds both the underlying builtin function and rt_clo_* label referenced by an h.clo.new callee. */
export function xaAirRtShakeAddCloRef(cname: unknown, acc: unknown): unknown {
  const subnm = (
    ((al_len(cname) >= 7n) && al_equal(al_sub(cname, 0n, 7n), "__xa_b_"))
      ? al_sub(cname, 7n, al_len(cname))
      : cname
  );
  const bi = xaBuiltinInfo(subnm);
  if ((bi === null)) {
    return cons(cname, acc);
  } else {
    return cons(nth(1n, bi), cons(nth(2n, bi), acc));
  }
}

/**
 * Select the exact software fallback by opcode, floating-point lane type and lane count.
 * Scalar operations use one lane; integer vectors and preconditioned 32-byte FMA need no helper.
 */
export function xaAirFpxSoftHelper(op: unknown, lane: unknown, lanes: unknown): unknown {
  if (al_equal(op, "l.f16.widen")) {
    return "rt_f16_to_f32";
  } else if (al_equal(op, "l.f16.narrow")) {
    return "rt_f32_to_f16";
  } else if (al_equal(op, "l.ffloor")) {
    return "rt_soft_f64_floor";
  } else if (al_equal(op, "l.fceil")) {
    return "rt_soft_f64_ceil";
  } else if (al_equal(op, "l.ftrunc")) {
    return "rt_soft_f64_trunc";
  } else if (al_equal(op, "v.f16.widen")) {
    return "rt_f16_widen_v";
  } else if (al_equal(op, "v.f16.narrow")) {
    return "rt_f16_narrow_v";
  } else if (al_equal(op, "l.fma")) {
    if (al_equal(lane, "f32")) {
      return "rt_fma_soft_f32";
    } else {
      return "rt_fma_soft_f64";
    }
  } else if (al_equal(op, "l.fmsub")) {
    if (al_equal(lane, "f32")) {
      return "rt_fmsub_soft_f32";
    } else {
      return "rt_fmsub_soft_f64";
    }
  } else if (al_equal(op, "v.fma")) {
    if (al_equal(lane, "f32")) {
      if (al_equal(lanes, 4n)) {
        return "rt_fma_soft_v4f32";
      } else if (al_equal(lanes, 8n)) {
        return null;
      } else {
        return "rt_fma_soft_f32";
      }
    } else if (al_equal(lane, "f64")) {
      if (al_equal(lanes, 2n)) {
        return "rt_fma_soft_v2f64";
      } else if (al_equal(lanes, 4n)) {
        return null;
      } else {
        return "rt_fma_soft_f64";
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Extracts extra subtype roots from inline `l.alloc`/`l.alloc.fill` header subtags so closed-world shaking
 * never misses heap-allocated floats, raw structs, slices, maps, or typed vectors created without a runtime call.
 */
// local
function xaAirRtShakeAllocRefs(args: unknown, acc: unknown): unknown {
  const h = ((pairp(args) && pairp(tail(args))) ? nth(1n, args) : null);
  if ((pairp(h) && al_eq(xaAirVOpTag(h), sym("imm-i")) && numberp(xaAirVOpArg1(h)))) {
    const sub = (xaAirVOpArg1(h) & 248n);
    switch (sub) {
      case 216n:
      {
        return cons("rt_f64_box", acc);
      }
      case 120n:
      {
        return cons("rt_f64_box", cons("rt_w1d_raws_at", acc));
      }
      case 152n:
      {
        return cons("rt_w1d_raws_at", acc);
      }
      case 56n:
      {
        return cons("rt_b_f64_vec_len", acc);
      }
      case 88n:
      {
        return cons("rt_b_f32_vec_len", acc);
      }
      case 136n:
      {
        return cons("rt_b_i64_vec_len", acc);
      }
      case 184n:
      {
        return cons("rt_b_i32_vec_len", acc);
      }
      case 248n:
      {
        return cons("rt_b_u8_vec_len", acc);
      }
      case 200n:
      {
        return cons("rt_b_slice_ref", acc);
      }
      case 168n:
      {
        return cons("rt_w1d_hnode_eq", acc);
      }
      default:
      {
        return acc;
      }
    }
  } else {
    return cons(
      "rt_f64_box",
      cons(
        "rt_w1d_raws_at",
        cons(
          "rt_b_f64_vec_len",
          cons(
            "rt_b_f32_vec_len",
            cons(
              "rt_b_i64_vec_len",
              cons(
                "rt_b_i32_vec_len",
                cons("rt_b_u8_vec_len", cons("rt_b_slice_ref", cons("rt_w1d_hnode_eq", acc)))
              )
            )
          )
        )
      )
    );
  }
}

/** Extracts all direct and implicit runtime routine dependencies from one lowered AIR instruction for tree shaking. */
export function xaAirRtShakeFnRefsInst(ins: unknown, acc: unknown): unknown {
  const op0 = xaAirInstOp(ins);
  const op = (stringp(op0) ? op0 : al_str(op0));
  const args = xaAirInstArgs(ins);
  if ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt"))) {
    return cons(xaAirVCalleeName(args), acc);
  } else if (al_equal(op, "l.sym.addr")) {
    return cons(
      (() => {
        const a0 = xaAirVOpArg1(nth(0n, args));
        if (stringp(a0)) {
          return a0;
        } else {
          return al_str(a0);
        }
      })(),
      acc
    );
  } else if (al_equal(op, "h.clo.new")) {
    const acc1 = ((xaListLen(args) > 1n) ? cons("rt_alloc_clo", cons("rt_rem_slot", acc)) : acc);
    return xaAirRtShakeAddCloRef(xaAirVCalleeName(args), acc1);
  } else if ((al_equal(op, "h.const") || al_equal(op, "l.const"))) {
    if (pairp(args)) {
      const tg = xaAirVOpTag(head(args));
      const v = xaAirVOpArg1(head(args));
      if (al_eq(tg, sym("imm-sym"))) {
        const s = (stringp(v) ? v : al_str(v));
        if ((al_equal(s, "t") || al_equal(s, "nil") || al_truthy(stringEqAt(s, 0n, "rt_")))) {
          return cons(s, acc);
        } else {
          return cons("rt_intern_buf", cons(s, acc));
        }
      } else if (al_eq(tg, sym("imm-f"))) {
        return cons("rt_f64_box", acc);
      } else if ((al_eq(tg, sym("imm-i")) &&
        numberp(v) &&
        (!f64p(v)) &&
        (!al_truthy(xaAirRtFixnumFitsP(v))) &&
        (al_equal(op, "h.const") ||
          al_truthy((() => {
            const ds = xaAirInstDsts(ins);
            return (pairp(ds) && al_equal(nth(1n, head(ds)), "val"));
          })())))) {
        return cons("rt_cstr_to_num", acc);
      } else if (al_eq(tg, sym("imm-data"))) {
        const ds = (stringp(v) ? v : al_str(v));
        if (((al_len(ds) >= 3n) && al_equal(al_sub(ds, 0n, 3n), "bi_"))) {
          return cons("rt_cstr_to_num", acc);
        } else if (((al_len(ds) >= 4n) && al_equal(al_sub(ds, 0n, 4n), "sym_"))) {
          return cons("rt_intern_buf", acc);
        } else if ((((al_len(ds) >= 4n) && al_equal(al_sub(ds, 0n, 4n), "f64_")) ||
          ((al_len(ds) >= 5n) && al_equal(al_sub(ds, 0n, 5n), "xf64_")))) {
          return cons("rt_f64_box", acc);
        } else {
          return acc;
        }
      } else {
        return acc;
      }
    } else {
      return acc;
    }
  } else if (al_equal(op, "h.arena.enter")) {
    return cons("rt_arena_enter", acc);
  } else if (al_equal(op, "h.arena.exit")) {
    return cons("rt_arena_exit", cons("rt_arena_exit_mv", acc));
  } else if (al_equal(op, "h.catch.enter")) {
    return cons("rt_catch_barrier", cons("rt_err_catch_depth", acc));
  } else if ((al_equal(op, "call.clo") || al_equal(op, "h.mv.call"))) {
    return cons("rt_call_clo", acc);
  } else if ((al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill"))) {
    return xaAirRtShakeAllocRefs(args, cons("rt_alloc", cons("rt_alloc_slow", cons("rt_rem_slot", acc))));
  } else if (al_equal(op, "l.store.wb")) {
    return cons("rt_rem_slot", acc);
  } else if ((al_equal(op, "l.sdiv") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.urem"))) {
    return cons("rt_div_zero", acc);
  } else if ((al_equal(op, "l.fma") ||
    al_equal(op, "l.fmsub") ||
    al_equal(op, "v.fma") ||
    al_equal(op, "l.f16.widen") ||
    al_equal(op, "l.f16.narrow") ||
    al_equal(op, "v.f16.widen") ||
    al_equal(op, "v.f16.narrow") ||
    al_equal(op, "l.ffloor") ||
    al_equal(op, "l.fceil") ||
    al_equal(op, "l.ftrunc"))) {
    const ty = nth(1n, head(xaAirInstDsts(ins)));
    const lane = (pairp(ty) ? al_str(nth(1n, ty)) : ty);
    const lanes = (pairp(ty) ? nth(2n, ty) : 1n);
    const rt = xaAirFpxSoftHelper(op, lane, lanes);
    if (al_equal(op, "v.f16.widen")) {
      return cons(rt, cons("rt_f16_to_f32", acc));
    } else if (al_equal(op, "v.f16.narrow")) {
      return cons(rt, cons("rt_f32_to_f16", acc));
    } else if (al_truthy(rt)) {
      return cons(rt, acc);
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/** Extracts direct and implicit runtime routine dependencies from a block terminator (tailcalls, catch-ret, traps). */
export function xaAirRtShakeFnRefsTerm(tm: unknown, acc: unknown): unknown {
  if ((tm === null)) {
    return acc;
  } else {
    const op0 = xaAirTermOp(tm);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const args = xaAirTermArgs(tm);
    if ((al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt"))) {
      const a1 = cons(xaAirVCalleeName(args), acc);
      if ((xaAirVGetAttr(xaAirTermAttrs(tm), "ret-guard") === null)) {
        return a1;
      } else {
        return cons("rt_tail_guard", cons("rt_err_i64_val", a1));
      }
    } else if (al_equal(op, "tailcall.clo")) {
      const a1 = cons("rt_call_clo", acc);
      if ((xaAirVGetAttr(xaAirTermAttrs(tm), "ret-guard") === null)) {
        return a1;
      } else {
        return cons("rt_tail_guard", cons("rt_err_i64_val", a1));
      }
    } else if (al_equal(op, "h.catch-ret")) {
      return cons("rt_arena_unwind_to", cons("rt_unwind_return", acc));
    } else if (al_equal(op, "trap")) {
      if (pairp(args)) {
        const k0 = xaAirVOpArg1(head(args));
        const kind = (stringp(k0) ? k0 : al_str(k0));
        return cons((al_equal(kind, "user") ? "rt_b_error" : xaAirRtTrapLabel(kind)), acc);
      } else {
        return acc;
      }
    } else if (al_equal(op, "unreachable")) {
      return cons("rt_err_type", acc);
    } else {
      return acc;
    }
  }
}

/** Collects runtime routine references across all instructions in a basic block. */
export function xaAirRtShakeScanInsts(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirRtShakeScanInsts(insts, al_wrap((i + 1n)), n, xaAirRtShakeFnRefsInst(xaAirVInstAt(insts, i), acc));
  }
}

/** Collects runtime routine references across all blocks and terminators of an AIR function. */
export function xaAirRtShakeScanBlks(blks: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const __th_1 = acc;
    const __th_2 = xaAirRtShakeScanInsts(insts, 0n, xaAirVNinsts(insts), __th_1);
    const __th_3 = xaAirRtShakeFnRefsTerm(xaAirBlkTerm(blk), __th_2);
    return xaAirRtShakeScanBlks(blks, al_wrap((i + 1n)), n, __th_3);
  }
}

/** Scans every function in a user AIR module to seed the runtime tree-shaker root set. */
export function xaAirRtShakeScanModFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const blks = xaAirFnBlocks(head(fns));
    return xaAirRtShakeScanModFns(tail(fns), xaAirRtShakeScanBlks(blks, 0n, xaAirVNblks(blks), acc));
  }
}

/** True when integer `n` fits in a 61-bit tagged fixnum without needing a `xbig_*` / `rt_cstr_to_num` slot. */
// local
function xaAirRtFixnumFitsP(n: unknown): unknown {
  return (
    numberp(n) &&
    (
      al_bool((!f64p(n))) &&
      (al_bool((n >= -1152921504606846976n)) && al_bool((n <= 1152921504606846975n)))
    )
  );
}

/** True when float literal string `s` lowers to static IEEE-754 bits (hex or special inf/nan) rather than `rt_b_f64`. */
// local
function xaAirRtF64StaticStrP(s: unknown): unknown {
  return al_or(
    xaAirHexImmP(s),
    () => (() => {
      const low = stringDowncase(s);
      return (
        al_equal(low, "inf") ||
        (al_equal(low, "+inf") || (al_equal(low, "-inf") || al_equal(low, "nan")))
      );
    })()
  );
}

/** Push elements of vector `v` onto quote-root worklist `stk` at init-frame slot `slot`. */
// local
function xaAirRtQvalPushVec(v: unknown, i: unknown, slot: unknown, stk: unknown): unknown {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaAirRtQvalPushVec(v, al_wrap((i - 1n)), slot, cons(cons(slot, al_vec_ref(v, i)), stk));
  }
}

/** Push every element of proper list `xs` onto quote-root worklist `stk` at `slot`. */
// local
function xaAirRtQvalPushElems(xs: unknown, slot: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaAirRtQvalPushElems(tail(xs), slot, cons(cons(slot, head(xs)), stk));
  }
}

/**
 * Push every car and non-nil tail of proper or improper list `xs` onto quote-root worklist `stk` at `slot`,
 * preserving dotted `__xa_vec_lit` / `__xa_map_lit` tails as single values (matching `xa-be-a64-q-list-split`).
 */
// local
function xaAirRtQvalPushList(xs: unknown, slot: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if ((pairp(xs) &&
    symbolp(head(xs)) &&
    al_truthy((() => {
      const hd = al_str(head(xs));
      return (al_equal(hd, "__xa_vec_lit") || al_equal(hd, "__xa_map_lit"));
    })()))) {
    return cons(cons(slot, xs), stk);
  } else if (pairp(xs)) {
    return xaAirRtQvalPushList(tail(xs), slot, cons(cons(slot, head(xs)), stk));
  } else {
    return cons(cons(slot, xs), stk);
  }
}

/** Push every key and value of compile-time map `m` onto quote-root worklist `stk` at `slot`. */
// local
function xaAirRtQvalPushMap(ks: unknown, m: unknown, slot: unknown, stk: unknown): unknown {
  if ((ks === null)) {
    return stk;
  } else {
    const k = head(ks);
    return xaAirRtQvalPushMap(tail(ks), m, slot, cons(cons(slot, k), cons(cons(slot, (m.get(k) ?? null)), stk)));
  }
}

/**
 * Walk quote-root worklist `stk` of `(slot . datum)` pairs, accumulating a 5-bit requirement bitmask:
 * 1=f64 (`rt_b_f64`), 2=bigint (`rt_cstr_to_num`), 4=map (`rt_b_map_from_pairs`),
 * 8=wide-vec (`rt_w2p_alloc_vec_nil`), 16=cons (`rt_b_cons`).
 */
// local
function xaAirRtScanQvalLoop(stk: unknown, flags: unknown): unknown {
  if ((stk === null)) {
    return flags;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const slot = head(it);
    const x = tail(it);
    if ((x === null)) {
      return xaAirRtScanQvalLoop(rem, flags);
    } else if (f64p(x)) {
      return xaAirRtScanQvalLoop(rem, (flags | 1n));
    } else if (numberp(x)) {
      return xaAirRtScanQvalLoop(rem, (al_truthy(xaAirRtFixnumFitsP(x)) ? flags : (flags | 2n)));
    } else if (stringp(x)) {
      return xaAirRtScanQvalLoop(rem, flags);
    } else if (symbolp(x)) {
      return xaAirRtScanQvalLoop(rem, (al_equal(stringDowncase(al_str(x)), "t") ? flags : (flags | 128n)));
    } else if (mapp(x)) {
      return xaAirRtScanQvalLoop(xaAirRtQvalPushMap(mapKeys(x), x, slot, rem), (flags | 4n));
    } else if (vecp(x)) {
      const n = al_len(x);
      const staged = ((n === 0n) ? true : xaInitQvecStagedP(slot, n));
      const slot1 = ((n === 0n) ? slot : (al_truthy(staged) ? al_wrap((slot + n)) : al_wrap((slot + 1n))));
      const f1 = (flags | (al_truthy(staged) ? 64n : 72n));
      return xaAirRtScanQvalLoop(xaAirRtQvalPushVec(x, al_wrap((n - 1n)), slot1, rem), f1);
    } else if (pairp(x)) {
      const hd = head(x);
      if ((symbolp(hd) && al_equal(al_str(hd), "__xa_map_lit"))) {
        return xaAirRtScanQvalLoop(cons(cons(slot, tail(x)), rem), (flags | 4n));
      } else if ((symbolp(hd) && al_equal(al_str(hd), "__xa_vec_lit"))) {
        const elems = tail(x);
        if ((!al_truthy(xaAirProperListP(elems)))) {
          throw new Error("Malformed vector literal: improper argument list");
        } else {
          const n = xaListLen(elems);
          const staged = ((n === 0n) ? true : xaInitQvecStagedP(slot, n));
          const slot1 = ((n === 0n) ? slot : (al_truthy(staged) ? al_wrap((slot + n)) : al_wrap((slot + 1n))));
          const f1 = (flags | (al_truthy(staged) ? 64n : 72n));
          return xaAirRtScanQvalLoop(xaAirRtQvalPushElems(elems, slot1, rem), f1);
        }
      } else {
        const s1 = al_wrap((slot + 1n));
        return xaAirRtScanQvalLoop(xaAirRtQvalPushList(tail(x), s1, cons(cons(s1, head(x)), rem)), (flags | 16n));
      }
    } else {
      return xaAirRtScanQvalLoop(rem, flags);
    }
  }
}

/**
 * Convert a quote-requirement bitmask `flags` into exact runtime initializer roots onto `acc`.
 * Bit 1 records any float in quotes/data (`rt_f64_box` on both x86-64 and AArch64, or `rt_b_f64` when `f64-p` is
 * explicitly requested); bit 32 records a static IEEE-754 float datum (`inf`/`nan`/hex); bit 64 records any vector literal.
 */
export function xaAirRtQflagsToRoots(flags: unknown, f64P: unknown, acc: unknown): unknown {
  const a00 = ((!((flags & 32n) === 0n)) ? cons("rt_f64_box", acc) : acc);
  const a0 = ((!((flags & 1n) === 0n)) ? cons((al_truthy(f64P) ? "rt_b_f64" : "rt_f64_box"), a00) : a00);
  const a1 = ((!((flags & 2n) === 0n)) ? cons("rt_cstr_to_num", a0) : a0);
  const a2 = ((!((flags & 4n) === 0n)) ? cons("rt_b_map_from_pairs", a1) : a1);
  const a3 = ((!((flags & 8n) === 0n)) ? cons("rt_w2p_alloc_vec_nil", a2) : a2);
  const a4 = ((!((flags & 64n) === 0n)) ? cons("rt_b_vec", a3) : a3);
  const a5 = ((!((flags & 128n) === 0n)) ? cons("rt_intern_buf", a4) : a4);
  if ((!((flags & 16n) === 0n))) {
    return cons("rt_b_cons", a5);
  } else {
    return a5;
  }
}

/** Accumulate quote-requirement bitmask across `(qid . datum)` entries `quos`. */
// local
function xaAirRtScanQuosFlags(quos: unknown, flags: unknown): unknown {
  if ((quos === null)) {
    return flags;
  } else {
    return xaAirRtScanQuosFlags(tail(quos), xaAirRtScanQvalLoop([cons(0n, tail(head(quos)))], flags));
  }
}

/** Scan `(qid . datum)` quote entries `quos` and prepend only the runtime initializer helpers they actually need. */
export function xaAirRtScanQuosRoots(quos: unknown, f64P: unknown, acc: unknown): unknown {
  if ((quos === null)) {
    return acc;
  } else {
    return xaAirRtQflagsToRoots(xaAirRtScanQuosFlags(quos, 0n), f64P, acc);
  }
}

/** Accumulate quote-requirement bitmask across AIR module `(data name kind payload)` entries `ds`. */
// local
function xaAirRtScanModDataFlags(ds: unknown, flags: unknown): unknown {
  if ((ds === null)) {
    return flags;
  } else {
    const d = head(ds);
    const kd = nth(1n, d);
    const pl = nth(2n, d);
    if (al_equal(kd, "bigint")) {
      return xaAirRtScanModDataFlags(tail(ds), (flags | 2n));
    } else if (al_equal(kd, "symbol")) {
      return xaAirRtScanModDataFlags(tail(ds), (al_equal(stringDowncase(al_str(pl)), "t") ? flags : (flags | 128n)));
    } else if (al_equal(kd, "f64")) {
      const s = (f64p(pl) ? f64ToStr(pl) : al_str(pl));
      return xaAirRtScanModDataFlags(tail(ds), (al_truthy(xaAirRtF64StaticStrP(s)) ? (flags | 32n) : (flags | 1n)));
    } else if (al_equal(kd, "map")) {
      return xaAirRtScanModDataFlags(tail(ds), xaAirRtScanQvalLoop([cons(0n, pl)], (flags | 4n)));
    } else if (al_equal(kd, "pair")) {
      return xaAirRtScanModDataFlags(tail(ds), xaAirRtScanQvalLoop([cons(0n, pl)], (flags | 16n)));
    } else if (al_equal(kd, "vec")) {
      return xaAirRtScanModDataFlags(tail(ds), xaAirRtScanQvalLoop([cons(0n, pl)], (flags | 64n)));
    } else {
      return xaAirRtScanModDataFlags(tail(ds), flags);
    }
  }
}

/** Scan AIR module data `ds` and prepend only the runtime initializer helpers required by bigint/f64/quote entries. */
export function xaAirRtScanModDataRoots(ds: unknown, f64P: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else {
    return xaAirRtQflagsToRoots(xaAirRtScanModDataFlags(ds, 0n), f64P, acc);
  }
}

/** True when any operand in `ops` is a non-static `imm-f` literal that x86-64 codegen lowers via `rt_b_f64`. */
// local
function xaAirRtOpsHasImmfP(ops: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if (al_truthy((() => {
    const op = head(ops);
    return (
      al_eq(xaAirVOpTag(op), sym("imm-f")) &&
      al_bool((!al_truthy(xaAirRtF64StaticStrP(al_str(xaAirVOpArg1(op))))))
    );
  })())) {
    return true;
  } else {
    return xaAirRtOpsHasImmfP(tail(ops));
  }
}

/** True when any instruction in block `insts[i..n)` holds a non-static `imm-f` operand. */
// local
function xaAirRtInstsHasImmfP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirRtOpsHasImmfP(xaAirInstArgs(xaAirVInstAt(insts, i))))) {
    return true;
  } else {
    return xaAirRtInstsHasImmfP(insts, al_wrap((i + 1n)), n);
  }
}

/** True when any block in `blks[i..n)` holds a non-static `imm-f` operand. */
// local
function xaAirRtBlksHasImmfP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    return al_or(
      xaAirRtInstsHasImmfP(insts, 0n, xaAirVNinsts(insts)),
      () => ((!(tm === null)) ? xaAirRtOpsHasImmfP(xaAirTermArgs(tm)) : null)
    );
  })())) {
    return true;
  } else {
    return xaAirRtBlksHasImmfP(blks, al_wrap((i + 1n)), n);
  }
}

/** True when any AIR function in `fns` references a non-static inline `imm-f` operand (needing `rt_b_f64` on x86-64). */
export function xaAirRtScanFnsImmfP(fns: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_truthy((() => {
    const blks = xaAirFnBlocks(head(fns));
    return xaAirRtBlksHasImmfP(blks, 0n, xaAirVNblks(blks));
  })())) {
    return true;
  } else {
    return xaAirRtScanFnsImmfP(tail(fns));
  }
}

/** Maps each (entry ...) alias label back to its canonical defining routine name. */
export function xaAirRtShakeCollectEntryNames(names: unknown, canon: unknown, aliasM: unknown): unknown {
  if ((names === null)) {
    return aliasM;
  } else {
    return xaAirRtShakeCollectEntryNames(tail(names), canon, xaSbPut(al_str(head(names)), canon, aliasM));
  }
}

/** Extracts (entry ...) aliases from a routine's attribute list into the canonical-name alias map. */
export function xaAirRtShakeRegAttrAliases(attrs: unknown, canon: unknown, aliasM: unknown): unknown {
  if ((attrs === null)) {
    return aliasM;
  } else {
    const it = head(attrs);
    if ((pairp(it) && al_equal(al_str(head(it)), "entry"))) {
      return xaAirRtShakeRegAttrAliases(tail(attrs), canon, xaAirRtShakeCollectEntryNames(tail(it), canon, aliasM));
    } else {
      return xaAirRtShakeRegAttrAliases(tail(attrs), canon, aliasM);
    }
  }
}

/** Builds function-lookup, alias-to-canonical, and always-kept rt_err_* maps for lowered runtime tree shaking. */
export function xaAirRtShakeBuildRtMaps(fns: unknown, fnM: unknown, aliasM: unknown, alwaysAcc: unknown): unknown {
  if ((fns === null)) {
    return [fnM, aliasM, alwaysAcc];
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const fnM1 = xaSbPut(nm, fn, fnM);
    const aliasM1 = xaAirRtShakeRegAttrAliases(xaAirFnAttrs(fn), nm, xaSbPut(nm, nm, aliasM));
    const alw1 = (
      ((al_len(nm) >= 7n) && al_equal(al_sub(nm, 0n, 7n), "rt_err_"))
        ? cons(nm, alwaysAcc)
        : alwaysAcc
    );
    return xaAirRtShakeBuildRtMaps(tail(fns), fnM1, aliasM1, alw1);
  }
}

/** Computes transitive reachability over lowered AIR runtime functions from the root worklist. */
export function xaAirRtShakeWorklist(wl: unknown, visited: unknown, aliasM: unknown, fnM: unknown): unknown {
  if ((wl === null)) {
    return visited;
  } else {
    const sym_2 = head(wl);
    const rest = tail(wl);
    const ch = (stringp(sym_2) ? xaSbGet(sym_2, aliasM) : null);
    if ((ch === null)) {
      return xaAirRtShakeWorklist(rest, visited, aliasM, fnM);
    } else {
      const cname = tail(ch);
      if ((!(xaSbGet(cname, visited) === null))) {
        return xaAirRtShakeWorklist(rest, visited, aliasM, fnM);
      } else {
        const visited1 = xaSbPut(cname, true, visited);
        const fh = xaSbGet(cname, fnM);
        const blks = ((fh === null) ? null : xaAirFnBlocks(tail(fh)));
        const refs = ((blks === null) ? null : xaAirRtShakeScanBlks(blks, 0n, xaAirVNblks(blks), null));
        return xaAirRtShakeWorklist(xaRevPrepend(refs, rest), visited1, aliasM, fnM);
      }
    }
  }
}

/** Filters a runtime function list down to routines reached by the tree-shaker. */
export function xaAirRtShakeFilterFns(fns: unknown, visited: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    return xaAirRtShakeFilterFns(tail(fns), visited, ((xaSbGet(xaAirFnName(fn), visited) === null) ? acc : cons(fn, acc)));
  }
}

/** Tree-shakes an already-lowered AIR runtime module against user-module references, core GC/error roots, and extra roots. */
export function xaAirRtShakeMod(userMod: unknown, rtMod: unknown, extraRoots: unknown): unknown {
  const rtFns = xaAirModFuncs(rtMod);
  const maps = xaAirRtShakeBuildRtMaps(rtFns, new Map(), new Map(), null);
  const fnM = nth(0n, maps);
  const aliasM = nth(1n, maps);
  const errRoots = nth(2n, maps);
  const coreRoots = xaAirRtShakeCoreRoots();
  const uRefs = ((userMod === null) ? null : xaAirRtShakeScanModFns(xaAirModFuncs(userMod), null));
  const wl0 = xaRevPrepend(errRoots, xaRevPrepend(coreRoots, xaRevPrepend(extraRoots, uRefs)));
  const visited = xaAirRtShakeWorklist(wl0, new Map(), aliasM, fnM);
  const keptFns = xaAirRtShakeFilterFns(rtFns, visited, null);
  return xaAirMkMod(xaAirModName(rtMod), xaAirModData(rtMod), keptFns, xaAirModAttrs(rtMod));
}

/** Pushes a list of raw Alien-S v2 AST subforms onto the pre-lowering reachability scan stack. */
export function xaAirRtRawPushList(xs: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaAirRtRawPushList(tail(xs), cons(head(xs), stk));
  }
}

/** Enqueues only initializer expressions from let/let* bindings during raw AST dependency scanning. */
export function xaAirRtRawPushLetInits(bs: unknown, stk: unknown): unknown {
  if ((bs === null)) {
    return stk;
  } else {
    const b = head(bs);
    if ((pairp(b) && (xaListLen(b) >= 3n))) {
      return xaAirRtRawPushLetInits(tail(bs), cons(nth(2n, b), stk));
    } else {
      return xaAirRtRawPushLetInits(tail(bs), stk);
    }
  }
}

/** Include calls introduced after Alien-S lowering in the raw runtime and template reachability graphs. */
// local
function xaAirRtRawFpxRefs(hd: unknown, target: unknown, acc: unknown): unknown {
  const refs = (al_equal(hd, "fma") ? ["rt_fma_soft_f64"] : (al_equal(hd, "f32-fma") ? ["rt_fma_soft_f32"] : (al_equal(hd, "fmsub") ? ["rt_fmsub_soft_f64"] : (al_equal(hd, "f32-fmsub") ? ["rt_fmsub_soft_f32"] : (al_equal(hd, "f16-widen") ? ["rt_f16_to_f32"] : (al_equal(hd, "f16-narrow") ? ["rt_f32_to_f16"] : (al_equal(hd, "ffloor") ? ["rt_soft_f64_floor"] : (al_equal(hd, "fceil") ? ["rt_soft_f64_ceil"] : (al_equal(hd, "ftrunc") ? ["rt_soft_f64_trunc"] : (al_equal(hd, "vfma") ? ["rt_fma_soft_v2f64", "rt_fma_soft_v4f32"] : null))))))))));
  const chain = (al_truthy(refs) ? xaAirRtTargetChain(target) : null);
  if ((al_truthy(xaAirRtInListP("x86-64", chain)) || al_truthy(xaAirRtInListP("wasm32", chain)))) {
    return xaRevPrepend(refs, acc);
  } else {
    return acc;
  }
}

/** Scans an unlowered Alien-S v2 routine body for callee, data, closure, div-zero, and trap dependencies. */
export function xaAirRtRawScanBody(stk: unknown, target: unknown, bcloTbl: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const form = head(stk);
    const rem = tail(stk);
    if (stringp(form)) {
      if (((al_len(form) >= 7n) && al_equal(al_sub(form, 0n, 7n), "rt_clo_"))) {
        const h = xaSbGet(form, bcloTbl);
        return xaAirRtRawScanBody(rem, target, bcloTbl, ((h === null) ? cons(form, acc) : cons(head(tail(h)), cons(form, acc))));
      } else {
        return xaAirRtRawScanBody(rem, target, bcloTbl, acc);
      }
    } else if (f64p(form)) {
      return xaAirRtRawScanBody(rem, target, bcloTbl, acc);
    } else if ((!pairp(form))) {
      return xaAirRtRawScanBody(rem, target, bcloTbl, acc);
    } else if ((!al_truthy(xaAirProperListP(form)))) {
      return xaAirRtRawScanBody(cons(head(form), cons(tail(form), rem)), target, bcloTbl, acc);
    } else {
      const hd = xaAirRtKwStr(head(form));
      const acc_2 = xaAirRtRawFpxRefs(hd, target, acc);
      if (al_equal(hd, "impl")) {
        const branch = xaAirRtPickImpl(tail(form), target);
        return xaAirRtRawScanBody(((branch === null) ? rem : xaAirRtRawPushList(branch, rem)), target, bcloTbl, acc_2);
      } else if ((al_equal(hd, "let") || al_equal(hd, "let*"))) {
        const stk1 = xaAirRtRawPushList(tail(tail(form)), rem);
        const stk2 = xaAirRtRawPushLetInits(nth(1n, form), stk1);
        return xaAirRtRawScanBody(stk2, target, bcloTbl, acc_2);
      } else if (al_equal(hd, "let-mv")) {
        const stk1 = xaAirRtRawPushList(tail(tail(tail(form))), rem);
        const stk2 = cons(nth(2n, form), stk1);
        return xaAirRtRawScanBody(stk2, target, bcloTbl, acc_2);
      } else if ((al_equal(hd, "call") ||
        al_equal(hd, "call-void") ||
        al_equal(hd, "call-rt") ||
        al_equal(hd, "tailcall"))) {
        const nm = xaAirRtLblStr(nth(1n, form));
        const stk1 = xaAirRtRawPushList(tail(tail(form)), rem);
        return xaAirRtRawScanBody(stk1, target, bcloTbl, (stringp(nm) ? cons(nm, acc_2) : acc_2));
      } else if ((al_equal(hd, "call-ext") ||
        al_equal(hd, "call-ext-raw") ||
        al_equal(hd, "call-ext-void") ||
        al_equal(hd, "call-ext-raw-void"))) {
        return xaAirRtRawScanBody(xaAirRtRawPushList(tail(tail(tail(form))), rem), target, bcloTbl, acc_2);
      } else if ((al_equal(hd, "call-ext-ty") || al_equal(hd, "call-ext-raw-ty"))) {
        return xaAirRtRawScanBody(xaAirRtRawPushList(tail(tail(tail(tail(form)))), rem), target, bcloTbl, acc_2);
      } else if ((al_equal(hd, "sys") || al_equal(hd, "sys-void"))) {
        const stk1 = xaAirRtRawPushList(tail(tail(form)), rem);
        if (al_truthy(xaAirRtTargetPalSysP(target))) {
          return xaAirRtRawScanBody(stk1, target, bcloTbl, cons(xaAirRtSysPalName(xaAirRtLblStr(nth(1n, form))), acc_2));
        } else {
          return xaAirRtRawScanBody(stk1, target, bcloTbl, acc_2);
        }
      } else if ((al_equal(hd, "sym-addr") || al_equal(hd, "data") || al_equal(hd, "sym"))) {
        const nm = xaAirRtLblStr(nth(1n, form));
        return xaAirRtRawScanBody(rem, target, bcloTbl, (stringp(nm) ? cons(nm, acc_2) : acc_2));
      } else if ((al_equal(hd, "call-clo") || al_equal(hd, "tailcall-clo"))) {
        return xaAirRtRawScanBody(xaAirRtRawPushList(tail(form), rem), target, bcloTbl, cons("rt_call_clo", acc_2));
      } else if ((al_equal(hd, "sdiv") || al_equal(hd, "udiv") || al_equal(hd, "srem") || al_equal(hd, "urem"))) {
        return xaAirRtRawScanBody(xaAirRtRawPushList(tail(form), rem), target, bcloTbl, cons("rt_div_zero", acc_2));
      } else if ((al_equal(hd, "xa-s-byte-at") ||
        al_equal(hd, "xa-s-load-u64") ||
        al_equal(hd, "xa-s-byte-put") ||
        al_equal(hd, "xa-s-mmio-load") ||
        al_equal(hd, "xa-s-mmio-put") ||
        al_equal(hd, "xa-s-atomic-load") ||
        al_equal(hd, "xa-s-atomic-store") ||
        al_equal(hd, "xa-s-atomic-cas") ||
        al_equal(hd, "xa-s-atomic-xadd"))) {
        return xaAirRtRawScanBody(xaAirRtRawPushList(tail(tail(form)), rem), target, bcloTbl, cons("rt_prim_oob", acc_2));
      } else if ((al_equal(hd, "xa-s-load-w") || al_equal(hd, "xa-s-put-w"))) {
        const mode = xaAirRtKwStr(nth(3n, form));
        const w = nth(1n, form);
        const argsRem = tail(tail(tail(tail(form))));
        return xaAirRtRawScanBody(xaAirRtRawPushList(argsRem, rem), target, bcloTbl, (
          (al_equal(mode, "none") && (al_equal(hd, "xa-s-load-w") || (w === 8n)))
            ? acc_2
            : cons("rt_prim_oob", acc_2)
        ));
      } else if ((al_equal(hd, "xa-s-call-leaf") || al_equal(hd, "xa-s-call-leaf-sync"))) {
        const nm = xaAirRtLblStr(nth(1n, form));
        return xaAirRtRawScanBody(xaAirRtRawPushList(tail(tail(form)), rem), target, bcloTbl, (stringp(nm) ? cons(nm, acc_2) : acc_2));
      } else if (al_equal(hd, "f")) {
        return xaAirRtRawScanBody(rem, target, bcloTbl, acc_2);
      } else if (al_equal(hd, "trap")) {
        const kind = xaAirRtKwStr(nth(1n, form));
        return xaAirRtRawScanBody(rem, target, bcloTbl, cons((al_equal(kind, "user") ? "rt_b_error" : xaAirRtTrapLabel(kind)), acc_2));
      } else {
        return xaAirRtRawScanBody(xaAirRtRawPushList(tail(form), rem), target, bcloTbl, acc_2);
      }
    }
  }
}

/** Indexes raw merged runtime routines into body, alias, signature, error-root, and label maps in one pass. */
export function xaAirRtRawBuildMapsAndLbls(forms: unknown, bodyM: unknown, aliasM: unknown, sigs: unknown, errAcc: unknown, lblM: unknown): unknown {
  if ((forms === null)) {
    return [bodyM, aliasM, sigs, errAcc, lblM];
  } else {
    const f = head(forms);
    if ((pairp(f) && al_equal(xaAirRtKwStr(head(f)), "routine"))) {
      const hdr = xaAirRtParseRoutineHdr(f);
      const nm = nth(0n, hdr);
      const params = nth(1n, hdr);
      const rets = nth(2n, hdr);
      const attrs = nth(3n, hdr);
      const body = nth(4n, hdr);
      const arity = (al_truthy(xaAirRtVariadicRtP(nm)) ? -1n : xaListLen(params));
      const bodyM1 = xaSbPut(nm, body, bodyM);
      const aliasM1 = xaAirRtShakeRegAttrAliases(attrs, nm, xaSbPut(nm, nm, aliasM));
      const sigs1 = xaSbPut(nm, rets, sigs);
      const err1 = (((al_len(nm) >= 7n) && al_equal(al_sub(nm, 0n, 7n), "rt_err_")) ? cons(nm, errAcc) : errAcc);
      const lblM1 = xaAirRtRegEntryAliases(attrs, arity, xaSbPut(nm, [nm, null, arity], lblM));
      return xaAirRtRawBuildMapsAndLbls(tail(forms), bodyM1, aliasM1, sigs1, err1, lblM1);
    } else {
      return xaAirRtRawBuildMapsAndLbls(tail(forms), bodyM, aliasM, sigs, errAcc, lblM);
    }
  }
}

/** Convenience wrapper returning the body, alias, signature, and error-root maps for raw pre-lowering shaking. */
export function xaAirRtRawBuildMaps(forms: unknown, bodyM: unknown, aliasM: unknown, sigs: unknown, errAcc: unknown): unknown {
  const r = xaAirRtRawBuildMapsAndLbls(forms, bodyM, aliasM, sigs, errAcc, new Map());
  return [nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r)];
}

/** Computes transitive reachability directly on raw Alien-S v2 routine bodies before lowering. */
export function xaAirRtRawWorklist(wl: unknown, visited: unknown, aliasM: unknown, bodyM: unknown, target: unknown, bcloTbl: unknown): unknown {
  if ((wl === null)) {
    return visited;
  } else {
    const sym_2 = head(wl);
    const rest = tail(wl);
    const ch = (stringp(sym_2) ? xaSbGet(sym_2, aliasM) : null);
    if ((ch === null)) {
      return xaAirRtRawWorklist(rest, visited, aliasM, bodyM, target, bcloTbl);
    } else {
      const cname = tail(ch);
      if ((!(xaSbGet(cname, visited) === null))) {
        return xaAirRtRawWorklist(rest, visited, aliasM, bodyM, target, bcloTbl);
      } else {
        const visited1 = xaSbPut(cname, true, visited);
        const bh = xaSbGet(cname, bodyM);
        const refs = ((bh === null) ? null : xaAirRtRawScanBody(tail(bh), target, bcloTbl, null));
        return xaAirRtRawWorklist(xaRevPrepend(refs, rest), visited1, aliasM, bodyM, target, bcloTbl);
      }
    }
  }
}

/** Keeps all static data forms and only the reachable raw routine forms selected by pre-lowering tree shaking. */
export function xaAirRtRawFilterForms(forms: unknown, visited: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) && al_equal(xaAirRtKwStr(head(f)), "routine"))) {
      const nm = xaAirRtRoutineName(f);
      return xaAirRtRawFilterForms(tail(forms), visited, ((xaSbGet(nm, visited) === null) ? acc : cons(f, acc)));
    } else {
      return xaAirRtRawFilterForms(tail(forms), visited, cons(f, acc));
    }
  }
}

/** Reports whether target lowers runtime impl arms through the static zero-libc chain (legacy static ELF builds). */
export function xaAirRtStaticTargetP(target: unknown): unknown {
  return al_bool((!(xaAirRtInListP("static", xaAirRtTargetChain(target)) === null)));
}

/** Maps every label declared by a PAL data form list to t. */
export function xaAirRtPalDataLabelSet(ds: unknown, m: unknown): unknown {
  if ((ds === null)) {
    return m;
  } else {
    return xaAirRtPalDataLabelSet(tail(ds), xaSbPut(nth(1n, head(ds)), true, m));
  }
}

/** Returns true when a PAL data label is an FFI diagnostic string (`rt_d_ffi_*`) or FFI table (`rt_d_pow10_16`). */
export function xaAirRtPalFfiStrP(nm: unknown): unknown {
  return (
    (al_bool((al_len(nm) >= 9n)) && al_equal(al_sub(nm, 0n, 9n), "rt_d_ffi_")) ||
    al_equal(nm, "rt_d_pow10_16")
  );
}

/** Maps PAL data labels that static x86-64 ELFs drop unconditionally (excluding `rt_d_ffi_*`, gated by `rt_ffi_trap_msg`). */
export function xaAirRtPalNonffiLabelSet(ds: unknown, m: unknown): unknown {
  if ((ds === null)) {
    return m;
  } else {
    const nm = nth(1n, head(ds));
    return xaAirRtPalNonffiLabelSet(tail(ds), (al_truthy(xaAirRtPalFfiStrP(nm)) ? m : xaSbPut(nm, true, m)));
  }
}

/**
 * Drops PAL-only data forms (--lib lifecycle, thread state, Darwin futex table, and unused FFI strings) on static
 * targets; retains `rt_d_ffi_*` error strings when `keep-ffi` is non-nil (static binary uses `ffi-*`/`sys-fd-*-ptr`).
 */
export function xaAirRtDropPalData(forms: unknown, palM: unknown, keepFfi: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    return xaAirRtDropPalData(tail(forms), palM, keepFfi, (
      (pairp(f) &&
        al_equal(xaAirRtKwStr(head(f)), "data") &&
        pairp(tail(f)) &&
        stringp(nth(1n, f)) &&
        al_truthy(xaSbHasP(nth(1n, f), palM)) &&
        (!(al_truthy(keepFfi) && al_truthy(xaAirRtPalFfiStrP(nth(1n, f))))))
        ? acc
        : cons(f, acc)
    ));
  }
}

/**
 * Returns the minimal GC, allocation, symbol and core trap routines every shaken raw runtime keeps.
 * Non-core helpers (`rt_b_error`, `rt_arena_*`, `rt_b_string_to_symbol`, `rt_alloc_clo`, `rt_div_zero`,
 * `rt_err_arity_clo`, and dead 1-gen GC helpers) stay reachable only when actually referenced.
 */
export function xaAirRtShakeCoreRoots(): unknown {
  return [
    "rt_alloc",
    "rt_alloc_slow",
    "rt_rem_slot",
    "rt_gc_run",
    "rt_gc_grow_for",
    "rt_intern_buf",
    "rt_str_alloc",
    "rt_sb_stack_err",
    "rt_prim_oob",
    "rt_fatal_str",
    "rt_restore_heap_regs",
    "rt_err_notfn",
    "rt_err_arity",
    "rt_err_type",
    "rt_err_i64_val",
    "rt_err_catch_depth"
  ];
}

/** Minimal core roots for compact shaken builds: GC, allocation, and symbol interning stay live only when reached. */
export function xaAirRtCompactCoreRoots(): unknown {
  return [
    "rt_restore_heap_regs",
    "rt_err_notfn",
    "rt_err_arity",
    "rt_err_type",
    "rt_sb_stack_err",
    "rt_prim_oob"
  ];
}

/** Compact core roots for non-JIT `--lib` objects: minimal core trap set. */
export function xaAirRtCompactLibCoreRoots(): unknown {
  return xaAirRtCompactCoreRoots();
}

/** Transitive runtime dependencies of hand-assembled native trampolines for exact reachability worklists. */
export function xaAirRtTrampDeps(key: unknown, rest: unknown): unknown {
  if (al_equal(key, "rt_gc_entry")) {
    return cons("rt_gc_run", rest);
  } else if (al_equal(key, "rt_b_xa_try")) {
    return cons(
      "rt_intern_buf",
      cons(
        "rt_b_vec",
        cons(
          "rt_arena_unwind_to",
          cons("rt_err_catch_depth", cons("rt_fatal_str", cons("rt_call_clo", rest)))
        )
      )
    );
  } else if ((al_equal(key, "rt_unwind_return") || al_equal(key, "rt_bad_ret"))) {
    return cons("rt_err_catch_depth", cons("rt_arena_unwind_to", cons("rt_fatal_str", rest)));
  } else if (al_equal(key, "rt_catch_barrier")) {
    return cons("rt_err_catch_depth", cons("rt_arena_unwind_to", cons("rt_fatal_str", rest)));
  } else if ((al_equal(key, "rt_tail_guard") || al_equal(key, "rt_tail_guard_chk"))) {
    return cons("rt_err_i64_val", cons("rt_err_type", rest));
  } else if (al_equal(key, "rt_call_clo")) {
    return cons("rt_err_notfn", cons("rt_err_arity_clo", cons("rt_err_arity", rest)));
  } else if (al_equal(key, "rt_call_clo_vec")) {
    return cons(
      "rt_err_notfn",
      cons(
        "rt_err_type",
        cons("rt_err_not_vec", cons("rt_err_arity_clo", cons("rt_prim_oob", cons("rt_sb_stack_err", rest))))
      )
    );
  } else if (al_equal(key, "rt_jit_invoke_tramp")) {
    return cons("rt_err_arity", rest);
  } else {
    return rest;
  }
}

/**
 * A stock static ELF without a JIT host cannot populate the JIT chain. Bind the same ABI names
 * to the small diagnostic and no-op alternatives without retaining their unreachable JIT bodies.
 */
export function xaAirRtStandaloneJitAlts(): unknown {
  return [
    cons("rt_b_xa_jit_call", "rt_aot_jit_call"),
    cons("rt_w2s_jit_cli_exec", "rt_aot_jit_cli_exec"),
    cons("rt_w2s_unwind_try_jit", "rt_aot_jit_unwind")
  ];
}

/**
 * Unconditional non-JIT sandbox-mode-2 aliases: in any non-JIT binary TC[320] can never enter sandbox mode 1 or 2,
 * so sandbox-only fuel charges, cap checks, JIT-eval memo cleanup and `*_sb` slow paths are provably unreachable.
 */
export function xaAirRtNonjitSbAlts(): unknown {
  return [
    cons("rt_w2s_jev_memo_end", "rt_aot_jit_unwind"),
    cons("rt_w1d_sb_charge", "rt_aot_jit_unwind"),
    cons("rt_w1n_sb_charge", "rt_aot_jit_unwind"),
    cons("rt_sb_charge", "rt_aot_jit_unwind"),
    cons("rt_w1d_sb_fuel_chk", "rt_aot_jit_unwind"),
    cons("rt_w1s_chk_cap", "rt_aot_jit_unwind"),
    cons("rt_w1d_key_cmp_charge", "rt_aot_jit_unwind"),
    cons("rt_w1d_hnode_eq_sb", "rt_err_type"),
    cons("rt_w1d_hnode_no_nan_sb", "rt_err_type"),
    cons("rt_w1d_string_join_sb", "rt_err_type"),
    cons("rt_w1d_substring_sb", "rt_err_type"),
    cons("rt_w1d_str_append2_sb", "rt_err_type"),
    cons("rt_w1d_nth_sb", "rt_err_type"),
    cons("rt_w1d_length_sb", "rt_err_type"),
    cons("rt_w1d_hash_bytes_sb", "rt_err_type"),
    cons("rt_w2p_sb_sym_cap", "rt_err_type"),
    cons("rt_w1s_fatal_sb_mem", "rt_err_type"),
    cons("rt_w1n_fatal_sb_mem", "rt_err_type"),
    cons("rt_sandbox_mem_err", "rt_err_type"),
    cons("rt_sandbox_fuel_err", "rt_err_type")
  ];
}

/** Compact no-par alternatives for `--lib` objects that never spawn actors, nodes, futures or work-steal pool jobs. */
export function xaAirRtCompactNoparAlts(): unknown {
  return [
    cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"),
    cons("rt_lib_stop_threads", "rt_lib_stop_threads_nopar"),
    cons("rt_lib_actor_detach", "rt_lib_actor_detach_nopar")
  ];
}

/**
 * Closed-world static-ELF aliases for programs with no reachable floats (`!flt-p`), bound to exclusive static-only
 * 3-6 B targets (`rt_lib_stop_threads_nopar` returning 0, `rt_lib_abi_version` returning 1) for AArch64 stub safety.
 */
// local
function xaAirRtNoFltElfAlts(): unknown {
  return [
    cons("rt_w1d_has_nan", "rt_lib_stop_threads_nopar"),
    cons("rt_w1d_eq_self_kind", "rt_lib_stop_threads_nopar"),
    cons("rt_b_f64_to_str", "rt_lib_stop_threads_nopar"),
    cons("rt_f64_to_str_raw", "rt_lib_stop_threads_nopar"),
    cons("rt_ryu_format", "rt_lib_stop_threads_nopar"),
    cons("rt_b_f64_add", "rt_lib_stop_threads_nopar"),
    cons("rt_b_f64_sub", "rt_lib_stop_threads_nopar"),
    cons("rt_b_f64_mul", "rt_lib_stop_threads_nopar"),
    cons("rt_b_f64_div", "rt_lib_stop_threads_nopar"),
    cons("rt_b_f64_to_int", "rt_lib_stop_threads_nopar"),
    cons("rt_b_f64", "rt_lib_stop_threads_nopar"),
    cons("rt_b_f64_i64", "rt_lib_stop_threads_nopar"),
    cons("rt_f64_from_i64_u", "rt_lib_stop_threads_nopar"),
    cons("rt_f64_parse_str", "rt_lib_stop_threads_nopar"),
    cons("rt_f64_box", "rt_lib_stop_threads_nopar"),
    cons("rt_w1d_cmp_f64", "rt_lib_stop_threads_nopar"),
    cons("rt_w1d_has_nan_eq", "rt_lib_abi_version"),
    cons("rt_w1d_eq_self_fast", "rt_lib_abi_version"),
    cons("rt_w1d_hnode_no_nan", "rt_lib_abi_version")
  ];
}

/** Closed-world static-ELF aliases for programs with no reachable `future`/`force` (`!fut-p`). */
// local
function xaAirRtNoFutElfAlts(): unknown {
  return [
    cons("rt_w1s_fut_weak_sweep", "rt_lib_actor_detach_nopar"),
    cons("rt_w1s_fut_weak_release_all", "rt_lib_actor_detach_nopar"),
    cons("rt_w2p_fut_drain_dead", "rt_lib_actor_detach_nopar"),
    cons("rt_w2p_fut_gc_pressure", "rt_lib_actor_detach_nopar"),
    cons("rt_w2p_fut_release_blk", "rt_lib_actor_detach_nopar"),
    cons("rt_w1s_fut_weak_unmap_tab", "rt_lib_actor_detach_nopar"),
    cons("rt_pool_exec_future", "rt_lib_actor_detach_nopar"),
    cons("rt_w1s_fut_weak_reg", "rt_lib_actor_detach_nopar")
  ];
}

/** Closed-world static-ELF aliases for minimal programs with no arenas, vectors, or file writes. */
// local
function xaAirRtCliMinElfAlts(): unknown {
  return [
    cons("rt_arena_unwind_to", "rt_pal_futex_table_destroy"),
    cons("rt_arena_unwind_to_depth", "rt_pal_futex_table_destroy"),
    cons("rt_w1s_sync_arenas", "rt_pal_futex_table_destroy"),
    cons("rt_w1s_arena_grow", "rt_pal_futex_table_init"),
    cons("rt_b_vec", "rt_pal_futex_table_init"),
    cons("rt_w1s_file_str_storage", "rt_pal_futex_table_init")
  ];
}

/** Closed-world static-ELF subtype and pool-kind aliases, each family bound to its own exclusive 3-6 B target. */
// local
function xaAirRtSubElfAlts(): unknown {
  return [
    cons("rt_b_f64_vec_set", "rt_lib_free_perm_slabs"),
    cons("rt_b_f64_vec_ref", "rt_lib_free_perm_slabs"),
    cons("rt_b_f64_vec_len", "rt_lib_free_perm_slabs"),
    cons("rt_b_f32_vec_set", "rt_lib_release_msgs"),
    cons("rt_b_f32_vec_ref", "rt_lib_release_msgs"),
    cons("rt_b_f32_vec_len", "rt_lib_release_msgs"),
    cons("rt_b_i64_vec_set", "rt_lib_free_orphans_raw"),
    cons("rt_b_i64_vec_ref", "rt_lib_free_orphans_raw"),
    cons("rt_b_i64_vec_len", "rt_lib_free_orphans_raw"),
    cons("rt_b_i32_vec_set", "rt_lib_wake_actors"),
    cons("rt_b_i32_vec_ref", "rt_lib_wake_actors"),
    cons("rt_b_i32_vec_len", "rt_lib_wake_actors"),
    cons("rt_b_u8_vec_set", "rt_lib_evict_handshakes"),
    cons("rt_b_u8_vec_ref", "rt_lib_evict_handshakes"),
    cons("rt_b_u8_vec_len", "rt_lib_evict_handshakes"),
    cons("rt_b_slice_ref", "rt_lib_reap_all"),
    cons("rt_b_slice_to_string", "rt_lib_reap_all"),
    cons("rt_b_slice_to_symbol", "rt_lib_reap_all"),
    cons("rt_w1d_raws_at", "rt_lib_stop_pool"),
    cons("rt_w1d_eq_cross_struct", "rt_lib_stop_pool"),
    cons("rt_b_pvec_get", "rt_lib_thr_key_set"),
    cons("rt_b_pvec_set", "rt_lib_thr_key_set"),
    cons("rt_b_pvec_len", "rt_lib_thr_key_set"),
    cons("rt_w1d_map_put_unchecked", "rt_lib_thr_key_clear"),
    cons("rt_w1d_hnode_eq", "rt_lib_thr_key_clear"),
    cons("rt_w1d_hash_hnode", "rt_lib_thr_key_clear"),
    cons("rt_w2p_pfold_chunk_entry", "rt_lib_attach_tc"),
    cons("rt_w2p_pmap_chunk_entry", "rt_lib_thread_detach")
  ];
}

/**
 * Zero-stub standalone ELF aliases resolved directly to their alternative routine addresses on x86-64 (or via
 * branch stubs on AArch64) when parallelism, compile-daemon hooks, `apply`, sandbox paths, or unused subtypes are absent.
 */
export function xaAirRtZeroStubAlts(): unknown {
  return xaAppendFast(
    [
      cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"),
      cons("rt_cli_run_comp_daemon", "rt_cli_no_comp_daemon"),
      cons("rt_apply_list", "rt_apply_list_zero"),
      cons("rt_apply_list", "rt_apply_list_plain"),
      cons("rt_fatal_str", "rt_fatal_str_plain"),
      cons("rt_intern_buf", "rt_intern_t_only"),
      cons("rt_w1s_gc_sweep_syms_2gen", "rt_freeze_noop"),
      cons("rt_freeze_const_globals", "rt_freeze_soft_init"),
      cons("rt_freeze_const_globals", "rt_freeze_noop"),
      cons("rt_print_profile", "rt_print_profile_empty"),
      cons("rt_cli_emit_result", "rt_cli_emit_result_scalar"),
      cons("rt_b_parse_lisp", "rt_cli_parse_zero_args"),
      cons("rt_b_parse_lisp", "rt_cli_parse_zero_args_cstr"),
      cons("rt_cli_args_list", "rt_cli_noop_id"),
      cons("rt_b_reverse", "rt_cli_noop_id"),
      cons("rt_w1s_str_from_cstr", "rt_cli_noop_id"),
      cons("rt_cli_run_repl", "rt_err_arity"),
      cons("rt_cli_file_arg", "rt_err_arity"),
      cons("rt_cli_aln_file_arg", "rt_err_arity"),
      cons("rt_cli_aln_manifest", "rt_err_arity"),
      cons("rt_cstr_to_num", "rt_err_arity"),
      cons("rt_b_string_to_number", "rt_err_arity"),
      cons("rt_b_cons", "rt_err_arity"),
      cons("rt_b_car", "rt_err_arity"),
      cons("rt_b_cdr", "rt_err_arity"),
      cons("rt_err_arity_clo", "rt_err_arity")
    ],
    xaAppendFast(
      xaAirRtNonjitSbAlts(),
      xaAppendFast(
        xaAirRtNoFltElfAlts(),
        xaAppendFast(xaAirRtNoFutElfAlts(), xaAppendFast(xaAirRtSubElfAlts(), xaAirRtCliMinElfAlts()))
      )
    )
  );
}

/** True when any runtime symbol reference can invoke variadic `apply` (`rt_b_apply` / `rt_apply_tp`). */
export function xaAirRtRefsUseApplyP(refs: unknown): unknown {
  if ((refs === null)) {
    return null;
  } else if (al_truthy((() => {
    const nm = head(refs);
    return (
      stringp(nm) &&
      (
        al_equal(nm, "rt_b_apply") ||
        (al_equal(nm, "rt_apply_tp") || (al_equal(nm, "rt_clo_apply") || al_equal(nm, "rt_w1s_apply")))
      )
    );
  })())) {
    return true;
  } else {
    return xaAirRtRefsUseApplyP(tail(refs));
  }
}

/** True when substring `pat` occurs anywhere in string `s`. */
// local
function xaAirRtDietHasSubP(s: unknown, pat: unknown): unknown {
  return al_bool((stringFind(s, pat, 0n) >= 0n));
}

/** Accumulate lower 8 capability bits (flt, fut, f64v, f32v, i64v, i32v, u8v, slice) for symbol `nm`. */
// local
function xaAirRtDietRefBitsLo(nm: unknown, bits: unknown): unknown {
  const b0 = (
    (al_truthy(xaAirRtDietHasSubP(nm, "f64")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "f32")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "f16")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "ryu")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "parse_lisp")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "ffi_")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "json")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "raws")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "adc_")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "beam_")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "rng_")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "code_rows")) ||
      al_equal(nm, "rt_b_i64_vec_hash_sum") ||
      al_equal(nm, "rt_b_i64_vec_radix_part8"))
      ? (bits | 1n)
      : bits
  );
  const b1 = (
    (al_truthy(stringEqAt(nm, 0n, "rt_b_future")) ||
      al_truthy(stringEqAt(nm, 0n, "rt_b_force")) ||
      al_truthy(stringEqAt(nm, 0n, "rt_clo_future")) ||
      al_truthy(stringEqAt(nm, 0n, "rt_clo_force")) ||
      al_equal(nm, "rt_acr_future") ||
      al_equal(nm, "rt_acr_force") ||
      al_equal(nm, "rt_pool_exec_future"))
      ? (b0 | 2n)
      : b0
  );
  const b2 = (
    (al_truthy(xaAirRtDietHasSubP(nm, "f64_vec")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "f64v")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "adc_")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "beam_")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "code_rows")) ||
      al_equal(nm, "rt_b_i64_vec_hash_sum") ||
      al_equal(nm, "rt_b_i64_vec_radix_part8"))
      ? (b1 | 4n)
      : b1
  );
  const b3 = (
    (al_truthy(xaAirRtDietHasSubP(nm, "f32_vec")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "f32v")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "beam_")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "rng_")))
      ? (b2 | 8n)
      : b2
  );
  const b4 = (
    (al_truthy(xaAirRtDietHasSubP(nm, "i64_vec")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "i64v")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "ecc_")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "pq_")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "pqmul")) ||
      al_equal(nm, "rt_b_i32_vec_hist"))
      ? (b3 | 16n)
      : b3
  );
  const b5 = (
    (al_truthy(xaAirRtDietHasSubP(nm, "i32_vec")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "i32v")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "beam_")) ||
      al_equal(nm, "rt_b_f64_vec_filter_sel"))
      ? (b4 | 32n)
      : b4
  );
  const b6 = (
    (al_truthy(xaAirRtDietHasSubP(nm, "u8_vec")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "u8v")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "u8_copy")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "u8_fill")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "u8_set")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "beam_")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "code_rows")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "pread_u8")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "mmap_read_u8")) ||
      al_equal(nm, "rt_b_f64_vec_mask_filter") ||
      al_equal(nm, "rt_b_i32_vec_mask_range") ||
      al_equal(nm, "rt_b_i64_vec_count_distinct_sel") ||
      al_equal(nm, "rt_b_i64_vec_hash_sum") ||
      al_equal(nm, "rt_b_sys_fd_read_bytes") ||
      al_equal(nm, "rt_ffi_read_bytes") ||
      al_truthy(stringEqAt(nm, 0n, "rt_b_r5_")) ||
      al_truthy(stringEqAt(nm, 0n, "rt_fbip_r5_")))
      ? (b5 | 64n)
      : b5
  );
  if (al_truthy(xaAirRtDietHasSubP(nm, "slice"))) {
    return (b6 | 128n);
  } else {
    return b6;
  }
}

/** True when `rtn` is the multiplexed R5 builtin entrypoint eligible for per-codec specialization. */
// local
function xaAirR5spTargetP(rtn: unknown): unknown {
  return (
    al_equal(rtn, "rt_b_u8_vec_png_unfilter_row") ||
    al_equal(rtn, "rt_fbip_u8_vec_png_unfilter_row")
  );
}

/** Quick check whether any instruction or terminator in block `blk` calls the multiplexed R5 entrypoint. */
// local
function xaAirR5spBlkHasP(insts: unknown, i: unknown, n: unknown, tm: unknown): unknown {
  if ((i >= n)) {
    const top = xaAirTermOp(tm);
    const targs = xaAirTermArgs(tm);
    return (
      al_equal((stringp(top) ? top : al_str(top)), "tailcall.rt")
        ? (pairp(targs) ? xaAirR5spTargetP(xaAirVCalleeName(targs)) : null)
        : null
    );
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirInstOp(ins);
    const args = xaAirInstArgs(ins);
    if ((al_equal((stringp(op) ? op : al_str(op)), "call.rt") &&
      pairp(args) &&
      al_truthy(xaAirR5spTargetP(xaAirVCalleeName(args))))) {
      return true;
    } else {
      return xaAirR5spBlkHasP(insts, al_wrap((i + 1n)), n, tm);
    }
  }
}

/** Quick check whether any block in `blocks` calls the multiplexed R5 entrypoint. */
// local
function xaAirR5spBlksHasP(blocks: unknown, i: unknown, nb: unknown): unknown {
  if ((i >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, i);
    if (al_truthy(xaAirR5spBlkHasP(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), xaAirBlkTerm(blk)))) {
      return true;
    } else {
      return xaAirR5spBlksHasP(blocks, al_wrap((i + 1n)), nb);
    }
  }
}

/** Quick module-level check whether any function in `fns` calls the multiplexed R5 entrypoint. */
// local
function xaAirR5spModHasP(fns: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_truthy(xaAirR5spBlksHasP(xaAirFnBlocks(head(fns)), 0n, al_len(xaAirFnBlocks(head(fns)))))) {
    return true;
  } else {
    return xaAirR5spModHasP(tail(fns));
  }
}

/** Resolve an AIR-L i64 operand to a constant integer from `imm-i` or `ci64-m`, else nil. */
// local
function xaAirR5spI64(opnd: unknown, ci64M: unknown): unknown {
  if ((!pairp(opnd))) {
    return null;
  } else if (al_eq(head(opnd), sym("imm-i"))) {
    return cons(true, nth(1n, opnd));
  } else if (al_eq(head(opnd), sym("var"))) {
    return (ci64M.get(nth(1n, opnd)) ?? null);
  } else {
    return null;
  }
}

/** Resolve an AIR-L val operand to a known constant fixnum `(t . K)` from `cfix-m`, else nil. */
// local
function xaAirR5spCfix(opnd: unknown, cfixM: unknown): unknown {
  if ((pairp(opnd) && al_eq(head(opnd), sym("var")))) {
    return (cfixM.get(nth(1n, opnd)) ?? null);
  } else {
    return null;
  }
}

/** True when an AIR-L val operand is proven to be a fixnum in `0..6`. */
// local
function xaAirR5spIn06P(opnd: unknown, in06M: unknown): unknown {
  return (
    pairp(opnd) &&
    (al_eq(head(opnd), sym("var")) && al_bool((!((in06M.get(nth(1n, opnd)) ?? null) === null))))
  );
}

/** Propagate `ci64-m`, `cfix-m`, and `in06-m` across one block's instructions. */
// local
function xaAirR5spScanInsts(insts: unknown, i: unknown, n: unknown, ret06M: unknown, ci64: unknown, cfix: unknown, in06: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [ci64, cfix, in06, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    if (((dsts === null) || (!(tail(dsts) === null)))) {
      return xaAirR5spScanInsts(insts, al_wrap((i + 1n)), n, ret06M, ci64, cfix, in06, chg);
    } else {
      const dn = head(head(dsts));
      const op0 = xaAirInstOp(ins);
      const op = (stringp(op0) ? op0 : al_str(op0));
      const args = xaAirInstArgs(ins);
      const r = ((al_equal(op, "h.const") && pairp(args)) ? (() => {
        const a0 = nth(0n, args);
        if ((pairp(a0) && al_eq(head(a0), sym("imm-i")) && al_truthy(xaAirLFixnumFits(nth(1n, a0))))) {
          const k = nth(1n, a0);
          const c2 = al_bool(((cfix.get(dn) ?? null) === null));
          const c3 = (al_bool((k >= 0n)) && (al_bool((k <= 6n)) && al_bool(((in06.get(dn) ?? null) === null))));
          return [
            ci64,
            (al_truthy(c2) ? mapPut(cfix, dn, cons(true, k)) : cfix),
            (al_truthy(c3) ? mapPut(in06, dn, true) : in06),
            (al_truthy(chg) ? chg : (al_truthy(c2) ? c2 : c3))
          ];
        } else {
          return [ci64, cfix, in06, chg];
        }
      })() : ((al_equal(op, "l.const") || al_equal(op, "l.mov")) ? (() => {
        const a0 = (pairp(args) ? nth(0n, args) : null);
        const iv = xaAirR5spI64(a0, ci64);
        const fv = xaAirR5spCfix(a0, cfix);
        const i06 = xaAirR5spIn06P(a0, in06);
        const c1 = (al_bool((!(iv === null))) && al_bool(((ci64.get(dn) ?? null) === null)));
        const c2 = (al_bool((!(fv === null))) && al_bool(((cfix.get(dn) ?? null) === null)));
        const c3 = (al_truthy(i06) ? al_bool(((in06.get(dn) ?? null) === null)) : null);
        return [
          (al_truthy(c1) ? mapPut(ci64, dn, iv) : ci64),
          (al_truthy(c2) ? mapPut(cfix, dn, fv) : cfix),
          (al_truthy(c3) ? mapPut(in06, dn, true) : in06),
          (al_truthy(chg) ? chg : (al_truthy(c1) ? c1 : (al_truthy(c2) ? c2 : c3)))
        ];
      })() : ((al_equal(op, "l.shl") && pairp(args) && pairp(tail(args))) ? (() => {
        const av = xaAirR5spI64(nth(0n, args), ci64);
        const bv = xaAirR5spI64(nth(1n, args), ci64);
        const ok = (
          al_bool((!(av === null))) &&
          (
            al_bool((!(bv === null))) &&
            (
              al_bool((tail(bv) === 3n)) &&
              (
                al_bool((tail(av) >= -1000000n)) &&
                (al_bool((tail(av) <= 1000000n)) && al_bool(((ci64.get(dn) ?? null) === null)))
              )
            )
          )
        );
        return [
          (al_truthy(ok) ? mapPut(ci64, dn, cons(true, (tail(av) * 8n))) : ci64),
          cfix,
          in06,
          (al_truthy(chg) ? chg : ok)
        ];
      })() : ((al_equal(op, "l.fix.word") && pairp(args)) ? (() => {
        const wv = xaAirR5spI64(nth(0n, args), ci64);
        if (((!(wv === null)) && al_truthy(xaAirLFixnumFits(tail(wv))) && ((tail(wv) & 7n) === 0n))) {
          const k = (tail(wv) >> 3n);
          const c2 = al_bool(((cfix.get(dn) ?? null) === null));
          const c3 = (al_bool((k >= 0n)) && (al_bool((k <= 6n)) && al_bool(((in06.get(dn) ?? null) === null))));
          return [
            ci64,
            (al_truthy(c2) ? mapPut(cfix, dn, cons(true, k)) : cfix),
            (al_truthy(c3) ? mapPut(in06, dn, true) : in06),
            (al_truthy(chg) ? chg : (al_truthy(c2) ? c2 : c3))
          ];
        } else {
          return [ci64, cfix, in06, chg];
        }
      })() : ((al_equal(op, "select") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) ? (() => {
        const a1 = nth(1n, args);
        const a2 = nth(2n, args);
        const f1 = xaAirR5spCfix(a1, cfix);
        const f2 = xaAirR5spCfix(a2, cfix);
        const c2 = (
          al_bool((!(f1 === null))) &&
          (
            al_bool((!(f2 === null))) &&
            (al_bool((tail(f1) === tail(f2))) && al_bool(((cfix.get(dn) ?? null) === null)))
          )
        );
        const c3 = (
          al_truthy(xaAirR5spIn06P(a1, in06))
            ? (al_truthy(xaAirR5spIn06P(a2, in06)) ? al_bool(((in06.get(dn) ?? null) === null)) : null)
            : null
        );
        return [
          ci64,
          (al_truthy(c2) ? mapPut(cfix, dn, f1) : cfix),
          (al_truthy(c3) ? mapPut(in06, dn, true) : in06),
          (al_truthy(chg) ? chg : (al_truthy(c2) ? c2 : c3))
        ];
      })() : ((al_equal(op, "call") && pairp(args)) ? (() => {
        const cn = xaAirVCalleeName(args);
        const c3 = (al_bool((!((ret06M.get(cn) ?? null) === null))) && al_bool(((in06.get(dn) ?? null) === null)));
        return [ci64, cfix, (al_truthy(c3) ? mapPut(in06, dn, true) : in06), (al_truthy(chg) ? chg : c3)];
      })() : [ci64, cfix, in06, chg]))))));
      return xaAirR5spScanInsts(insts, al_wrap((i + 1n)), n, ret06M, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r));
    }
  }
}

/** Propagate `ci64-m`, `cfix-m`, and `in06-m` across all blocks in `blocks`. */
// local
function xaAirR5spScanBlks(blocks: unknown, i: unknown, nb: unknown, ret06M: unknown, ci64: unknown, cfix: unknown, in06: unknown, chg: unknown): unknown {
  if ((i >= nb)) {
    return [ci64, cfix, in06, chg];
  } else {
    const blk = al_vec_ref(blocks, i);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirR5spScanInsts(insts, 0n, al_len(insts), ret06M, ci64, cfix, in06, chg);
    return xaAirR5spScanBlks(blocks, al_wrap((i + 1n)), nb, ret06M, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r));
  }
}

/** Record one `blk-ref`'s edge arguments into `edges-m` keyed by target block name. */
// local
function xaAirR5spAddBref(bref: unknown, edgesM: unknown): unknown {
  if ((pairp(bref) && al_eq(head(bref), sym("blk-ref")))) {
    const tgt = nth(1n, bref);
    const eargs = nth(2n, bref);
    return mapPut(edgesM, tgt, cons(eargs, (edgesM.get(tgt) ?? null)));
  } else {
    return edgesM;
  }
}

/** Collect all `blk-ref` and `sw-arm` edge argument lists from terminator operand list `args`. */
// local
function xaAirR5spTermEdges(args: unknown, edgesM: unknown): unknown {
  if ((args === null)) {
    return edgesM;
  } else {
    const op = head(args);
    if ((pairp(op) && al_eq(head(op), sym("blk-ref")))) {
      return xaAirR5spTermEdges(tail(args), xaAirR5spAddBref(op, edgesM));
    } else if ((pairp(op) && al_eq(head(op), sym("sw-arm")))) {
      return xaAirR5spTermEdges(tail(args), xaAirR5spAddBref(nth(2n, op), edgesM));
    } else {
      return xaAirR5spTermEdges(tail(args), edgesM);
    }
  }
}

/** Build incoming-edge map `block-name -> list of arg-lists` over all blocks in `blocks`. */
// local
function xaAirR5spCollectEdges(blocks: unknown, i: unknown, nb: unknown, edgesM: unknown): unknown {
  if ((i >= nb)) {
    return edgesM;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, i));
    return xaAirR5spCollectEdges(blocks, al_wrap((i + 1n)), nb, xaAirR5spTermEdges(xaAirTermArgs(tm), edgesM));
  }
}

/** Return `(cons all-in06? common-cfix-or-nil)` across every incoming edge at param index `pidx`. */
// local
function xaAirR5spEdgeJoin(edges: unknown, pidx: unknown, cfix: unknown, in06: unknown, all06: unknown, seenCf: unknown, cfOk: unknown, cfVal: unknown): unknown {
  if ((edges === null)) {
    return cons(all06, ((al_truthy(seenCf) && al_truthy(cfOk)) ? cfVal : null));
  } else {
    const ea = head(edges);
    const opnd = ((pidx < xaListLen(ea)) ? nth(pidx, ea) : null);
    const ok06 = (al_truthy(all06) ? xaAirR5spIn06P(opnd, in06) : null);
    const fv = (al_truthy(cfOk) ? xaAirR5spCfix(opnd, cfix) : null);
    if ((fv === null)) {
      return xaAirR5spEdgeJoin(tail(edges), pidx, cfix, in06, ok06, seenCf, null, null);
    } else if ((!al_truthy(seenCf))) {
      return xaAirR5spEdgeJoin(tail(edges), pidx, cfix, in06, ok06, true, true, fv);
    } else if ((tail(fv) === tail(cfVal))) {
      return xaAirR5spEdgeJoin(tail(edges), pidx, cfix, in06, ok06, true, true, cfVal);
    } else {
      return xaAirR5spEdgeJoin(tail(edges), pidx, cfix, in06, ok06, true, null, null);
    }
  }
}

/** Propagate `cfix` and `in06` into one non-entry, non-handler block's parameters. */
// local
function xaAirR5spPropParams(ps: unknown, pidx: unknown, edges: unknown, cfix: unknown, in06: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return [cfix, in06, chg];
  } else {
    const pn = head(head(ps));
    const jr = xaAirR5spEdgeJoin(edges, pidx, cfix, in06, true, null, true, null);
    const c3 = (al_truthy(head(jr)) ? al_bool(((in06.get(pn) ?? null) === null)) : null);
    const c2 = (al_bool((!(tail(jr) === null))) && al_bool(((cfix.get(pn) ?? null) === null)));
    return xaAirR5spPropParams(tail(ps), al_wrap((pidx + 1n)), edges, (al_truthy(c2) ? mapPut(cfix, pn, tail(jr)) : cfix), (al_truthy(c3) ? mapPut(in06, pn, true) : in06), (al_truthy(chg) ? chg : (al_truthy(c2) ? c2 : c3)));
  }
}

/** Propagate `cfix` and `in06` into all non-entry block params across `blocks`. */
// local
function xaAirR5spPropBlks(blocks: unknown, i: unknown, nb: unknown, edgesM: unknown, cfix: unknown, in06: unknown, chg: unknown): unknown {
  if ((i >= nb)) {
    return [cfix, in06, chg];
  } else {
    const blk = al_vec_ref(blocks, i);
    const ps = xaAirBlkParams(blk);
    const bn = xaAirBlkName(blk);
    const edges = (
      (pairp(ps) && (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))))
        ? (edgesM.get(bn) ?? null)
        : null
    );
    if ((edges === null)) {
      return xaAirR5spPropBlks(blocks, al_wrap((i + 1n)), nb, edgesM, cfix, in06, chg);
    } else {
      const r = xaAirR5spPropParams(ps, 0n, edges, cfix, in06, chg);
      return xaAirR5spPropBlks(blocks, al_wrap((i + 1n)), nb, edgesM, nth(0n, r), nth(1n, r), nth(2n, r));
    }
  }
}

/** Run bounded fixpoint (up to 4 rounds) computing `(cons cfix-m in06-m)` for function `fn`. */
// local
function xaAirR5spFixpt(blocks: unknown, nb: unknown, edgesM: unknown, ret06M: unknown, ci64: unknown, cfix: unknown, in06: unknown, rem: unknown): unknown {
  const r1 = xaAirR5spScanBlks(blocks, 0n, nb, ret06M, ci64, cfix, in06, null);
  const r2 = xaAirR5spPropBlks(blocks, 1n, nb, edgesM, nth(1n, r1), nth(2n, r1), nth(3n, r1));
  if (((rem <= 1n) || (!(al_truthy(nth(2n, r2)))))) {
    return cons(nth(0n, r2), nth(1n, r2));
  } else {
    return xaAirR5spFixpt(blocks, nb, edgesM, ret06M, nth(0n, r1), nth(0n, r2), nth(1n, r2), al_wrap((rem - 1n)));
  }
}

/** Analyze one function returning `(cons cfix-m in06-m)`. */
// local
function xaAirR5spAnalyzeFn(fn: unknown, ret06M: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const edgesM = xaAirR5spCollectEdges(blocks, 0n, nb, new Map());
  return xaAirR5spFixpt(blocks, nb, edgesM, ret06M, new Map(), new Map(), new Map(), 4n);
}

/** True when every return terminator in `blocks` returns a single value in `in06-m` and no `tailcall` exists. */
// local
function xaAirR5spRetsIn06P(blocks: unknown, i: unknown, nb: unknown, in06: unknown, seenRet: unknown): unknown {
  if ((i >= nb)) {
    return seenRet;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, i));
    const top0 = xaAirTermOp(tm);
    const top = (stringp(top0) ? top0 : al_str(top0));
    const targs = xaAirTermArgs(tm);
    if (al_equal(top, "ret")) {
      if ((pairp(targs) && (tail(targs) === null) && al_truthy(xaAirR5spIn06P(head(targs), in06)))) {
        return xaAirR5spRetsIn06P(blocks, al_wrap((i + 1n)), nb, in06, true);
      } else {
        return null;
      }
    } else if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.rt") || al_equal(top, "tailcall.clo"))) {
      return null;
    } else {
      return xaAirR5spRetsIn06P(blocks, al_wrap((i + 1n)), nb, in06, seenRet);
    }
  }
}

/** Collect module helper functions whose every return value is a proven fixnum in `0..6` (e.g. `png-r5-flt`). */
// local
function xaAirR5spCollectRet06(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const ar = ((nb <= 16n) ? xaAirR5spAnalyzeFn(fn, acc) : null);
    return xaAirR5spCollectRet06(tail(fns), (
      ((!(ar === null)) && al_truthy(xaAirR5spRetsIn06P(blocks, 0n, nb, tail(ar), null)))
        ? mapPut(acc, xaAirFnName(fn), true)
        : acc
    ));
  }
}

/** Pick specialized R5 codec runtime suffix for call args `(sym flt bpp ...)`, or nil to keep general dispatcher. */
// local
function xaAirR5spPickSfx(args: unknown, cfix: unknown, in06: unknown): unknown {
  if ((!(pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))))) {
    return null;
  } else {
    const fltOp = nth(1n, args);
    const bppOp = nth(2n, args);
    const fv = xaAirR5spCfix(fltOp, cfix);
    const bv = xaAirR5spCfix(bppOp, cfix);
    if (al_truthy(xaAirR5spIn06P(fltOp, in06))) {
      return "png_core";
    } else if ((fv === null)) {
      return null;
    } else {
      const k = tail(fv);
      const hasB = al_bool((!(bv === null)));
      const b = ((bv === null) ? -1n : tail(bv));
      if (((k === 7n) && al_truthy(hasB) && (b === 11n))) {
        return "pal8_rows";
      } else if (((k === 7n) && al_truthy(hasB))) {
        return "media_row";
      } else if ((k === 7n)) {
        return "media_ext";
      } else if (((k === 12n) && al_truthy(hasB) && (b === 4n))) {
        return "alpha_splice";
      } else if (((k === 8n) || (k === 12n))) {
        return "media_row";
      } else if (((k === 10n) && al_truthy(hasB) && (b === 11n))) {
        return "color_strip420";
      } else if (((k === 10n) && al_truthy(hasB) && (b === 15n))) {
        return "vp8_fancy_strip";
      } else if (((k === 11n) && al_truthy(hasB) && (b === 11n))) {
        return "color_strip_rgb420";
      } else if ((((k === 9n) || (k === 10n) || (k === 11n)) && al_truthy(hasB))) {
        return "color_row";
      } else if (((k === 9n) || (k === 10n) || (k === 11n))) {
        return "color_ext";
      } else if ((k === 13n)) {
        return "inflate_ext";
      } else if ((k === 14n)) {
        return "jpeg_emit_ext";
      } else if ((k === 15n)) {
        return "jpeg_enc_row_ext";
      } else if ((k === 16n)) {
        return "jpeg_dec_ext";
      } else if ((k === 17n)) {
        return "vp8l_dec_ext";
      } else if ((k === 18n)) {
        return "vp8l_xform_u8_ext";
      } else if ((k === 19n)) {
        return "jpeg_prog_ext";
      } else if ((k === 20n)) {
        return "vp8_ext";
      } else {
        return null;
      }
    }
  }
}

/** Rewrite matching `call.rt` instructions in one block to per-codec R5 entrypoints. */
// local
function xaAirR5spRwInsts(insts: unknown, i: unknown, n: unknown, cfix: unknown, in06: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), chg);
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const args = xaAirInstArgs(ins);
    const cn = ((al_equal(op, "call.rt") && pairp(args)) ? xaAirVCalleeName(args) : "");
    const sfx = (al_truthy(xaAirR5spTargetP(cn)) ? xaAirR5spPickSfx(args, cfix, in06) : null);
    if ((sfx === null)) {
      return xaAirR5spRwInsts(insts, al_wrap((i + 1n)), n, cfix, in06, cons(ins, acc), chg);
    } else {
      const pfx = (al_equal(cn, "rt_fbip_u8_vec_png_unfilter_row") ? "rt_fbip_r5_" : "rt_b_r5_");
      const nargs = cons([sym("imm-sym"), (pfx + sfx)], tail(args));
      const nins = xaAirMkInst(
        xaAirInstDsts(ins),
        op0,
        nargs,
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR5spRwInsts(insts, al_wrap((i + 1n)), n, cfix, in06, cons(nins, acc), true);
    }
  }
}

/** Rewrite matching `call.rt` and `tailcall.rt` sites across all blocks of one function. */
// local
function xaAirR5spRwBlks(blocks: unknown, i: unknown, nb: unknown, cfix: unknown, in06: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), chg);
  } else {
    const blk = al_vec_ref(blocks, i);
    const insts = xaAirBlkInsts(blk);
    const ir = xaAirR5spRwInsts(insts, 0n, al_len(insts), cfix, in06, null, null);
    const tm = xaAirBlkTerm(blk);
    const top0 = xaAirTermOp(tm);
    const top = (stringp(top0) ? top0 : al_str(top0));
    const targs = xaAirTermArgs(tm);
    const cn = ((al_equal(top, "tailcall.rt") && pairp(targs)) ? xaAirVCalleeName(targs) : "");
    const sfx = (al_truthy(xaAirR5spTargetP(cn)) ? xaAirR5spPickSfx(targs, cfix, in06) : null);
    const ntm = (
      (sfx === null)
        ? tm
        : (() => {
          const pfx = (al_equal(cn, "rt_fbip_u8_vec_png_unfilter_row") ? "rt_fbip_r5_" : "rt_b_r5_");
          return xaAirMkTerm(
            top0,
            cons([sym("imm-sym"), (pfx + sfx)], tail(targs)),
            xaAirTermSrc(tm),
            xaAirTermAttrs(tm)
          );
        })()
    );
    const bchg = al_or(tail(ir), () => al_bool((!(sfx === null))));
    const nblk = (
      al_truthy(bchg)
        ? xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(ir),
          ntm,
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirR5spRwBlks(blocks, al_wrap((i + 1n)), nb, cfix, in06, cons(nblk, acc), (al_truthy(chg) ? chg : bchg));
  }
}

/** Rewrite all functions in `fns` that reference the multiplexed R5 entrypoint. */
// local
function xaAirR5spRwFns(fns: unknown, ret06M: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    if ((!(al_truthy(xaAirR5spBlksHasP(blocks, 0n, nb))))) {
      return xaAirR5spRwFns(tail(fns), ret06M, cons(fn, acc));
    } else {
      const ar = xaAirR5spAnalyzeFn(fn, ret06M);
      const rr = xaAirR5spRwBlks(blocks, 0n, nb, head(ar), tail(ar), null, null);
      const nfn = (
        al_truthy(tail(rr))
          ? xaAirMkFn(
            xaAirFnName(fn),
            xaAirFnParams(fn),
            xaAirFnRets(fn),
            xaAirFnEffects(fn),
            xaAirFnCaps(fn),
            head(rr),
            xaAirFnValtbl(fn),
            xaAirFnValord(fn),
            xaAirFnBlkidx(fn),
            xaAirFnAttrs(fn)
          )
          : fn
      );
      return xaAirR5spRwFns(tail(fns), ret06M, cons(nfn, acc));
    }
  }
}

/**
 * Specialize calls to `rt_{b,fbip}_u8_vec_png_unfilter_row` into per-codec `rt_{b,fbip}_r5_*` entrypoints
 * so single-codec `--lib -Os` builds tree-shake all unrelated cross-codec R5 runtime code automatically.
 */
export function xaAirRtR5SplitFns(fns: unknown): unknown {
  if ((!al_truthy(xaAirR5spModHasP(fns)))) {
    return fns;
  } else {
    return xaAirR5spRwFns(fns, xaAirR5spCollectRet06(fns, new Map()), null);
  }
}

