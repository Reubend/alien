// [Alien pure view (ts) | 90 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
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

/** Set up the native thread/heap and find xa-cli-main in the finished export table (optional `--` list build & SSE4.1 probe). */
export function xaAirM4bTrampStartPrefixIrOpts(ddP: unknown, sse41P: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaAirM4bTrampStartPrefixIrA(__th_1);
  return xaAirM4bTrampStartPrefixIrBOpts(ddP, sse41P, __th_2);
}

/** Set up the native thread/heap and find xa-cli-main in the finished export table. */
export function xaAirM4bTrampStartPrefixIr(acc: unknown): unknown {
  return xaAirM4bTrampStartPrefixIrOpts(true, true, acc);
}

/** Segment A of `xa-air-m4b-tramp-start-prefix-ir`: emits `_start`. */
export function xaAirM4bTrampStartPrefixIrA(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("_start"),
    movRm(7n, 4n, 0n),
    leaRm(6n, 4n, 8n),
    movRipr("rt_cli_argc", 7n),
    movRipr("rt_cli_argv", 6n),
    movRr(2n, 7n),
    addRi(2n, 1n),
    shlRi(2n, 3n),
    addRr(2n, 6n),
    movRipr("rt_cli_envp", 2n),
    andRi(4n, -16n),
    movRi(15n, 1n),
    label(".Lm4b_pre_lp"),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(15n, 8n),
    jcc("ge", ".Lm4b_pre_dn"),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 15n),
    cmpRi(7n, 0n),
    jcc("e", ".Lm4b_pre_dn"),
    leaRip(6n, "m4b_fl_dashdash"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_pre_dn"),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 15n),
    leaRip(6n, "m4b_fl_sbworker"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_pre_gc"),
    movRi(0n, 1n),
    movRipr("rt_opt_sbworker", 0n),
    jmp(".Lm4b_pre_nx"),
    label(".Lm4b_pre_gc"),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 15n),
    leaRip(6n, "m4b_fl_gcsize"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_pre_gcsz"),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 15n),
    leaRip(6n, "m4b_fl_gcthresh"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_pre_gcsz"),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 15n),
    leaRip(6n, "m4b_fl_gcs"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_pre_nx"),
    label(".Lm4b_pre_gcsz"),
    addRi(15n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(15n, 8n),
    jcc("ge", ".Lm4b_pre_dn"),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 15n),
    cmpRi(7n, 0n),
    jcc("e", ".Lm4b_pre_dn"),
    movRi(0n, 0n),
    movRi(1n, 0n),
    label(".Lm4b_num_lp"),
    movzxRx8(2n, 7n, 1n),
    cmpRi(2n, 0n),
    jcc("e", ".Lm4b_num_dn"),
    subRi(2n, 48n),
    cmpRi(2n, 0n),
    jcc("l", ".Lm4b_pre_nx"),
    cmpRi(2n, 9n),
    jcc("g", ".Lm4b_pre_nx"),
    imulRri(0n, 0n, 10n),
    addRr(0n, 2n),
    cmpRi(0n, 1073741824n),
    jcc("le", ".Lm4b_num_nx"),
    movRi(0n, 1073741824n),
    label(".Lm4b_num_nx"),
    addRi(1n, 1n),
    jmp(".Lm4b_num_lp"),
    label(".Lm4b_num_dn"),
    cmpRi(1n, 0n),
    jcc("e", ".Lm4b_pre_nx"),
    cmpRi(0n, 65536n),
    jcc("ae", ".Lm4b_num_ok"),
    movRi(0n, 65536n),
    label(".Lm4b_num_ok"),
    addRi(0n, 4095n),
    andRi(0n, -4096n),
    movRipr("rt_semi_size", 0n),
    label(".Lm4b_pre_nx"),
    addRi(15n, 1n),
    jmp(".Lm4b_pre_lp"),
    label(".Lm4b_pre_dn")
  );
}

/** Segment B of `xa-air-m4b-tramp-start-prefix-ir`: continues `_start` (`.Lm4b_env_nogc` .. `.Lm4b_chk_climain`). */
export function xaAirM4bTrampStartPrefixIrBOpts(ddP: unknown, sse41P: unknown, acc: unknown): unknown {
  const a0 = xaAsm(
    acc,
    movRi(7n, 0n),
    movRi(6n, 131072n),
    movRi(2n, 3n),
    movRi(10n, 34n),
    movRi(8n, -1n),
    movRi(9n, 0n),
    movRi(0n, 9n),
    syscall(),
    cmpRi(0n, 0n),
    jcc("le", ".Lm4b_oom"),
    movRr(14n, 0n),
    movRi(7n, 4097n),
    movRr(6n, 14n),
    movRi(0n, 158n),
    syscall(),
    cmpRi(0n, 0n),
    jcc("l", ".Lm4b_oom"),
    movGsr(0n, 14n),
    movRi(11n, 7n),
    movGsr(65480n, 11n),
    movRrip(3n, "rt_semi_size"),
    movRr(7n, 3n),
    call("rt_w1s_init_heap"),
    cmpRi(0n, 0n),
    jcc("le", ".Lm4b_oom"),
    movRr(2n, 0n),
    addRr(2n, 3n),
    movGsr(16n, 0n),
    movGsr(24n, 2n),
    movGsr(32n, 3n),
    movRr(12n, 0n),
    movRr(13n, 2n),
    movRr(0n, 4n),
    subRi(0n, 6291456n),
    movGsr(504n, 0n),
    leaRip(0n, "rt_str_empty"),
    addRi(0n, 2n),
    movRipr("rt_val_empty_str", 0n),
    movRi(5n, 0n),
    movRi(3n, 7n),
    movRi(14n, 7n),
    movRi(15n, 7n),
    call("rt_sigaction_ign_pipe"),
    call("rt_init_main_stk"),
    call("m4b_detect_cpu_features"),
    call("rt_cli_env_telemetry"),
    testRi(0n, 1n),
    jcc("e", ".Lm4b_env_nogc"),
    movRi(1n, 1n),
    movRipr("m4b_opt_gcstats", 1n),
    label(".Lm4b_env_nogc"),
    testRi(0n, 2n),
    jcc("e", ".Lm4b_env_noprof"),
    movRi(1n, 1n),
    movRipr("m4b_opt_profile", 1n),
    movRipr("m4b_opt_profjson", 1n),
    label(".Lm4b_env_noprof"),
    leaRip(7n, "m4b_str_t_raw"),
    movRi(6n, 1n),
    call("rt_intern_buf"),
    movRipr("rt_val_t", 0n)
  );
  const a0b = (al_truthy(sse41P) ? xaAsm(a0, call("m4b_detect_sse41")) : a0);
  const a1 = (al_truthy(ddP) ? xaAsm(a0b, call("m4b_parse_cli_dashdash")) : a0b);
  return xaAsm(
    a1,
    call("xa_init_program"),
    call("rt_freeze_const_globals"),
    movRrip(0n, "rt_opt_sbworker"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_chk_climain"),
    jmp("rt_sandbox_worker_main"),
    label(".Lm4b_chk_climain"),
    leaRip(7n, "xa_exports_table"),
    leaRip(6n, "m4b_cstr_xa_cli_main"),
    call("rt_find_export"),
    cmpRi(0n, 0n)
  );
}

/** Default segment B of `xa-air-m4b-tramp-start-prefix-ir` including `m4b_parse_cli_dashdash`. */
export function xaAirM4bTrampStartPrefixIrB(acc: unknown): unknown {
  return xaAirM4bTrampStartPrefixIrBOpts(true, true, acc);
}

/** Call the custom CLI and preserve its exit status, profiling and GC-stat epilogue. */
export function xaAirM4bTrampStartCustomIr(acc: unknown): unknown {
  return xaAsm(
    acc,
    movRr(7n, 0n),
    movRi(6n, 0n),
    movRr(2n, 4n),
    call("rt_call_clo"),
    movRr(14n, 0n),
    movRrip(0n, "m4b_opt_profile"),
    movRrip(1n, "m4b_opt_profjson"),
    orRr(0n, 1n),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_climain_gc"),
    movRr(7n, 1n),
    call("rt_print_profile"),
    label(".Lm4b_climain_gc"),
    movRrip(0n, "m4b_opt_gcstats"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_climain_exit"),
    call("m4b_print_gc_stats"),
    label(".Lm4b_climain_exit"),
    movRi(7n, 0n),
    testRi(14n, 7n),
    jcc("ne", ".Lm4b_do_exit"),
    movRr(7n, 14n),
    sarRi(7n, 3n),
    jmp(".Lm4b_do_exit")
  );
}

/** Validate generic runtime flags and dispatch --call, --jit-aln, the REPL or compile daemon. */
export function xaAirM4bTrampStartGenericIr(acc: unknown): unknown {
  return xaAsm(
    acc,
    label(".Lm4b_nocli"),
    call("rt_cli_validate_flags"),
    call("m4b_run_cli_call"),
    movRrip(0n, "m4b_opt_profile"),
    movRrip(1n, "m4b_opt_profjson"),
    orRr(0n, 1n),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_nocli_gc"),
    movRr(7n, 1n),
    call("rt_print_profile"),
    label(".Lm4b_nocli_gc"),
    movRrip(0n, "m4b_opt_gcstats"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_exit0"),
    call("m4b_print_gc_stats")
  );
}

/** Terminate with the selected status, or report startup heap mapping failure. */
export function xaAirM4bTrampStartExitIr(acc: unknown): unknown {
  return xaAsm(
    acc,
    label(".Lm4b_exit0"),
    movRi(7n, 0n),
    label(".Lm4b_do_exit"),
    movRi(0n, 231n),
    syscall(),
    label(".Lm4b_oom"),
    movRi(7n, 2n),
    leaRip(6n, "m4b_msg_init_oom"),
    movRi(2n, 64n),
    movRi(0n, 1n),
    syscall(),
    movRi(7n, 1n),
    movRi(0n, 231n),
    syscall()
  );
}

/** Emit M4b low-level startup/CLI helpers with optional `m4b_parse_cli_dashdash` (only needed when `cli-args` is live). */
export function xaAirM4bTrampCliHelpersIrOpts(ddP: unknown, sse41P: unknown, acc: unknown): unknown {
  const a0 = xaAirM4bTrampCliHelpersIrA(acc);
  const a = xaAirM4bTrampCliHelpersIrB((al_truthy(sse41P) ? xaRtDetectSse41Onto(a0) : a0));
  if (al_truthy(ddP)) {
    return xaAirM4bTrampCliHelpersIrC(a);
  } else {
    return a;
  }
}

/** Emit M4b low-level startup/CLI helpers (`m4b_detect_cpu_features`, `m4b_cstr_eq/len`, `m4b_write_u64`, `m4b_print_gc_stats`, `--` parser). */
export function xaAirM4bTrampCliHelpersIr(acc: unknown): unknown {
  return xaAirM4bTrampCliHelpersIrOpts(true, true, acc);
}

/** Emit the startup feature detector and the C-string equality helper. */
export function xaAirM4bTrampCliHelpersIrA(acc: unknown): unknown {
  const a = xaAsm(
    acc,
    label("m4b_detect_cpu_features"),
    call("m4b_detect_sse42"),
    push(3n),
    movRi(0n, 0n),
    movRipr("rt_has_avx2_fma", 0n),
    movRipr("rt_has_f16c", 0n),
    movRipr("rt_has_sha_ni", 0n),
    cpuid(),
    movRr(8n, 0n),
    cmpRi(8n, 1n),
    jcc("b", ".Lm4b_cpu_done"),
    movRi(0n, 1n),
    cpuid(),
    movRr(9n, 1n)
  );
  const b = xaAirM4bTrampDetectF16c(a);
  const c = xaAsm(
    b,
    cmpRi(8n, 7n),
    jcc("b", ".Lm4b_cpu_done"),
    movRr(10n, 9n),
    andRi(10n, 402657280n),
    cmpRi(10n, 402657280n),
    jcc("ne", ".Lm4b_cpu_chk_shani"),
    xorRr(1n, 1n),
    xgetbv(),
    andRi(0n, 6n),
    cmpRi(0n, 6n),
    jcc("ne", ".Lm4b_cpu_chk_shani"),
    movRi(0n, 7n),
    xorRr(1n, 1n),
    cpuid(),
    testRi(3n, 32n),
    jcc("e", ".Lm4b_cpu_chk_shani")
  );
  const d = xaAirM4bTrampFpxOverride("m4b_env_force_no_fma3", ".Lm4b_no_fma3", ".Lm4b_cpu_chk_shani", c);
  const e = xaAirM4bTrampFpxOverride("m4b_env_no_avx2", ".Lm4b_no_avx2", ".Lm4b_cpu_chk_shani", d);
  return xaAsm(
    e,
    movRi(0n, 1n),
    movRipr("rt_has_avx2_fma", 0n),
    label(".Lm4b_cpu_chk_shani"),
    movRr(10n, 9n),
    andRi(10n, 524800n),
    cmpRi(10n, 524800n),
    jcc("ne", ".Lm4b_cpu_done"),
    movRi(0n, 7n),
    xorRr(1n, 1n),
    cpuid(),
    testRi(3n, 536870912n),
    jcc("e", ".Lm4b_cpu_done"),
    movRrip(8n, "rt_cli_envp"),
    cmpRi(8n, 0n),
    jcc("e", ".Lm4b_cpu_set_shani"),
    label(".Lm4b_shani_env_lp"),
    movRm(9n, 8n, 0n),
    cmpRi(9n, 0n),
    jcc("e", ".Lm4b_cpu_set_shani"),
    addRi(8n, 8n),
    leaRip(10n, "m4b_env_no_shani"),
    movRi(11n, 16n),
    label(".Lm4b_shani_env_cmp"),
    cmpRi(11n, 0n),
    jcc("e", ".Lm4b_shani_env_hit"),
    movzxRm8(0n, 9n, 0n),
    movzxRm8(2n, 10n, 0n),
    cmpRr(0n, 2n),
    jcc("ne", ".Lm4b_shani_env_lp"),
    addRi(9n, 1n),
    addRi(10n, 1n),
    subRi(11n, 1n),
    jmp(".Lm4b_shani_env_cmp"),
    label(".Lm4b_shani_env_hit"),
    movzxRm8(0n, 9n, 0n),
    cmpRi(0n, 49n),
    jcc("ne", ".Lm4b_cpu_set_shani"),
    movzxRm8(0n, 9n, 1n),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cpu_done"),
    label(".Lm4b_cpu_set_shani"),
    movRi(0n, 1n),
    movRipr("rt_has_sha_ni", 0n),
    label(".Lm4b_cpu_done"),
    pop(3n),
    ret(),
    label("m4b_cstr_eq"),
    movRi(2n, 0n),
    label(".Lm4b_ce_lp"),
    movzxRx8(0n, 7n, 2n),
    movzxRx8(1n, 6n, 2n),
    cmpRr(0n, 1n),
    jcc("ne", ".Lm4b_ce_no"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_ce_yes"),
    addRi(2n, 1n),
    jmp(".Lm4b_ce_lp"),
    label(".Lm4b_ce_yes"),
    movRi(0n, 1n),
    ret(),
    label(".Lm4b_ce_no"),
    movRi(0n, 0n),
    ret()
  );
}

/** Segment B of `xa-air-m4b-tramp-cli-helpers-ir`: emits `m4b_cstr_len`, `m4b_write_u64`, `m4b_print_gc_stats`. */
export function xaAirM4bTrampCliHelpersIrB(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("m4b_cstr_len"),
    movRi(0n, 0n),
    label(".Lm4b_cl_lp"),
    movzxRx8(1n, 7n, 0n),
    cmpRi(1n, 0n),
    jcc("e", ".Lm4b_cl_dn"),
    addRi(0n, 1n),
    jmp(".Lm4b_cl_lp"),
    label(".Lm4b_cl_dn"),
    ret(),
    label("m4b_write_u64"),
    push(5n),
    movRr(5n, 4n),
    subRi(4n, 32n),
    movMr(5n, -32n, 7n),
    movRr(0n, 6n),
    movRr(8n, 5n),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_wu_lp"),
    subRi(8n, 1n),
    movRi(2n, 48n),
    movMr8(8n, 0n, 2n),
    jmp(".Lm4b_wu_wr"),
    label(".Lm4b_wu_lp"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_wu_wr"),
    movRi(2n, 0n),
    movRi(1n, 10n),
    divR(1n),
    addRi(2n, 48n),
    subRi(8n, 1n),
    movMr8(8n, 0n, 2n),
    jmp(".Lm4b_wu_lp"),
    label(".Lm4b_wu_wr"),
    movRm(7n, 5n, -32n),
    movRr(6n, 8n),
    movRr(2n, 5n),
    subRr(2n, 8n),
    call("rt_write_all"),
    movRr(4n, 5n),
    pop(5n),
    ret(),
    label("m4b_print_gc_stats"),
    push(5n),
    movRr(5n, 4n),
    movRi(7n, 2n),
    leaRip(6n, "m4b_msg_gc_pfx"),
    addRi(6n, 2n),
    call("rt_write_cstr"),
    movRi(7n, 2n),
    movRgs(6n, 144n),
    movRgs(0n, 152n),
    addRr(6n, 0n),
    call("m4b_write_u64"),
    movRi(7n, 2n),
    leaRip(6n, "m4b_msg_gc_peak"),
    addRi(6n, 2n),
    call("rt_write_cstr"),
    movRi(7n, 2n),
    movRgs(6n, 168n),
    call("m4b_write_u64"),
    movRi(7n, 2n),
    leaRip(6n, "m4b_msg_gc_alloc"),
    addRi(6n, 2n),
    call("rt_write_cstr"),
    movRi(7n, 2n),
    movRgs(6n, 160n),
    movRr(0n, 12n),
    movRgs(1n, 16n),
    subRr(0n, 1n),
    addRr(6n, 0n),
    call("m4b_write_u64"),
    movRi(7n, 2n),
    leaRip(6n, "m4b_msg_gc_minor"),
    addRi(6n, 2n),
    call("rt_write_cstr"),
    movRi(7n, 2n),
    movRgs(6n, 144n),
    call("m4b_write_u64"),
    movRi(7n, 2n),
    leaRip(6n, "m4b_msg_gc_major"),
    addRi(6n, 2n),
    call("rt_write_cstr"),
    movRi(7n, 2n),
    movRgs(6n, 152n),
    call("m4b_write_u64"),
    movRi(7n, 2n),
    leaRip(6n, "m4b_msg_gc_wswept"),
    addRi(6n, 2n),
    call("rt_write_cstr"),
    movRi(7n, 2n),
    movRrip(6n, "rt_weak_swept"),
    call("m4b_write_u64"),
    movRi(7n, 2n),
    leaRip(6n, "m4b_msg_nl"),
    addRi(6n, 2n),
    call("rt_write_cstr"),
    pop(5n),
    ret()
  );
}

/** Segment C of `xa-air-m4b-tramp-cli-helpers-ir`: emits `m4b_parse_cli_dashdash`. */
export function xaAirM4bTrampCliHelpersIrC(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("m4b_parse_cli_dashdash"),
    push(5n),
    movRr(5n, 4n),
    pushI(1n),
    pushI(7n),
    subRi(4n, 16n),
    movRrip(8n, "rt_cli_argc"),
    movRrip(9n, "rt_cli_argv"),
    movRi(10n, 1n),
    label(".Lm4b_dd_find"),
    cmpRr(10n, 8n),
    jcc("ge", ".Lm4b_dd_dn"),
    movMr(5n, -24n, 10n),
    movRx64(7n, 9n, 10n),
    leaRip(6n, "m4b_fl_dashdash"),
    call("m4b_cstr_eq"),
    movRm(10n, 5n, -24n),
    movRrip(8n, "rt_cli_argc"),
    movRrip(9n, "rt_cli_argv"),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_dd_build"),
    addRi(10n, 1n),
    jmp(".Lm4b_dd_find"),
    label(".Lm4b_dd_build"),
    addRi(10n, 1n),
    movMr(5n, -24n, 10n),
    subRi(8n, 1n),
    movMr(5n, -32n, 8n),
    movRi(0n, 7n),
    movMr(5n, -16n, 0n),
    label(".Lm4b_dd_lp"),
    movRm(1n, 5n, -32n),
    movRm(2n, 5n, -24n),
    cmpRr(1n, 2n),
    jcc("l", ".Lm4b_dd_st"),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    call("rt_w1s_str_from_cstr"),
    movRr(7n, 0n),
    movRm(6n, 5n, -16n),
    call("rt_b_cons"),
    movMr(5n, -16n, 0n),
    movRm(1n, 5n, -32n),
    subRi(1n, 1n),
    movMr(5n, -32n, 1n),
    jmp(".Lm4b_dd_lp"),
    label(".Lm4b_dd_st"),
    movRm(0n, 5n, -16n),
    movRipr("rt_user_cli_list", 0n),
    label(".Lm4b_dd_dn"),
    movRr(4n, 5n),
    pop(5n),
    ret()
  );
}

/** Emit `m4b_run_cli_call` parsing `--call`, `--arg`, `--int-arg`, `--args`, `--file-arg`, `--jit-aln`, `--bench`, `--out*`, and invoking exports. */
export function xaAirM4bTrampCliCallIr(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaAirM4bTrampCliCallIrA(__th_1);
  const __th_3 = xaAirM4bTrampCliCallIrB(__th_2);
  const __th_4 = xaAirM4bTrampCliCallIrC(__th_3);
  const __th_5 = xaAirM4bTrampCliCallIrD(__th_4);
  const __th_6 = xaAirM4bTrampCliCallIrE(__th_5);
  const __th_7 = xaAirM4bTrampCliCallIrF(__th_6);
  return xaAirM4bTrampCliCallIrG(__th_7);
}

/** Segment A of `xa-air-m4b-tramp-cli-call-ir`: emits `m4b_run_cli_call`. */
export function xaAirM4bTrampCliCallIrA(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("m4b_run_cli_call"),
    push(5n),
    movRr(5n, 4n),
    pushI(3n),
    pushI(7n),
    pushI(7n),
    pushI(7n),
    subRi(4n, 48n),
    movRi(0n, 1n),
    movMr(5n, -40n, 0n),
    label(".Lm4b_cf_lp"),
    movRm(1n, 5n, -40n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_dn"),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_dashdash"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_cf_dn"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_call"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_arg"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(0n, 9n, 1n),
    movRipr("m4b_opt_call_cstr", 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_arg"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_arg"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_intarg"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    call("rt_w1s_str_from_cstr"),
    movRr(7n, 0n),
    movRm(6n, 5n, -16n),
    call("rt_b_cons"),
    movMr(5n, -16n, 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_intarg"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_intarg"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_args"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    movMr(5n, -48n, 7n),
    call("m4b_cstr_len"),
    movRm(7n, 5n, -48n),
    movRr(6n, 0n),
    call("rt_cstr_to_num"),
    movRr(7n, 0n),
    movRm(6n, 5n, -16n),
    call("rt_b_cons"),
    movMr(5n, -16n, 0n),
    jmp(".Lm4b_cf_nx")
  );
}

/** Segment B of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_args` .. `.Lm4b_cf_raw`). */
export function xaAirM4bTrampCliCallIrB(acc: unknown): unknown {
  return xaAsm(
    acc,
    label(".Lm4b_cf_args"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_args"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_bench"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    call("rt_w1s_str_from_cstr"),
    movRr(7n, 0n),
    call("rt_b_parse_lisp"),
    movRr(7n, 0n),
    call("rt_cli_args_list"),
    movMr(5n, -24n, 0n),
    label(".Lm4b_cfa_lp"),
    movRm(0n, 5n, -24n),
    movRr(1n, 0n),
    andRi(1n, 7n),
    cmpRi(1n, 1n),
    jcc("ne", ".Lm4b_cf_nx"),
    movRm(7n, 0n, 7n),
    movRm(2n, 0n, 15n),
    movMr(5n, -24n, 2n),
    movRm(6n, 5n, -16n),
    call("rt_b_cons"),
    movMr(5n, -16n, 0n),
    jmp(".Lm4b_cfa_lp"),
    label(".Lm4b_cf_bench"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_bench"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_gcs"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    movRi(0n, 0n),
    movRi(1n, 0n),
    label(".Lm4b_bn_lp"),
    movzxRx8(2n, 7n, 1n),
    cmpRi(2n, 0n),
    jcc("e", ".Lm4b_bn_dn"),
    subRi(2n, 48n),
    cmpRi(2n, 0n),
    jcc("l", ".Lm4b_cf_bad"),
    cmpRi(2n, 9n),
    jcc("g", ".Lm4b_cf_bad"),
    imulRri(0n, 0n, 10n),
    addRr(0n, 2n),
    addRi(1n, 1n),
    cmpRi(1n, 18n),
    jcc("g", ".Lm4b_cf_bad"),
    jmp(".Lm4b_bn_lp"),
    label(".Lm4b_bn_dn"),
    cmpRi(1n, 0n),
    jcc("e", ".Lm4b_cf_bad"),
    movRipr("m4b_opt_bench", 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_gcs"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_gcstats"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_raw"),
    movRi(0n, 1n),
    movRipr("m4b_opt_gcstats", 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_raw"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_raw"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_skipgc"),
    movRi(0n, 1n),
    movRipr("m4b_opt_raw", 0n),
    jmp(".Lm4b_cf_nx")
  );
}

/** Segment C of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_skipgc` .. `.Lm4b_cf_out`). */
export function xaAirM4bTrampCliCallIrC(acc: unknown): unknown {
  return xaAsm(
    acc,
    label(".Lm4b_cf_skipgc"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_filearg"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_cf_do_filearg"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_filearg2"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_alnfilearg"),
    label(".Lm4b_cf_do_filearg"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    call("rt_cli_file_arg"),
    movRr(7n, 0n),
    movRm(6n, 5n, -16n),
    call("rt_b_cons"),
    movMr(5n, -16n, 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_alnfilearg"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_alnfilearg"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_alnmanifest"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    call("rt_cli_aln_file_arg"),
    movRr(7n, 0n),
    movRm(6n, 5n, -16n),
    call("rt_b_cons"),
    movMr(5n, -16n, 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_alnmanifest"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_alnmanifest"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_out"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    call("rt_cli_aln_manifest"),
    movRr(7n, 0n),
    movRm(6n, 5n, -16n),
    call("rt_b_cons"),
    movMr(5n, -16n, 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_out"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_out"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_outelf"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(0n, 9n, 1n),
    movRipr("m4b_opt_out_cstr", 0n),
    jmp(".Lm4b_cf_nx")
  );
}

/** Segment D of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_outelf` .. `.Lm4b_cf_fmtp`). */
export function xaAirM4bTrampCliCallIrD(acc: unknown): unknown {
  return xaAsm(
    acc,
    label(".Lm4b_cf_outelf"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_outelf"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_outelfhex"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(0n, 9n, 1n),
    movRipr("m4b_opt_outelf_cstr", 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_outelfhex"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_outelfhex"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_jitaln"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(0n, 9n, 1n),
    movRipr("m4b_opt_outelfhex_cstr", 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_jitaln"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_jitaln"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_prof"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(0n, 9n, 1n),
    movRipr("m4b_opt_jit_cstr", 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_prof"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_profile"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_profj"),
    movRi(0n, 1n),
    movRipr("m4b_opt_profile", 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_profj"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_profjson"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_fmtp"),
    movRi(0n, 1n),
    movRipr("m4b_opt_profile", 0n),
    movRipr("m4b_opt_profjson", 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_fmtp"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_fmtprog"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_compd"),
    movRi(0n, 1n),
    movRipr("m4b_opt_fmtprog", 0n),
    jmp(".Lm4b_cf_nx")
  );
}

/** Segment E of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_compd` .. `.Lm4b_cf_sfile`). */
export function xaAirM4bTrampCliCallIrE(acc: unknown): unknown {
  return xaAsm(
    acc,
    label(".Lm4b_cf_compd"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_compd"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_rinit"),
    movRi(0n, 1n),
    movRipr("m4b_opt_compd", 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_rinit"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_rinit"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_rstep"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(0n, 9n, 1n),
    movRipr("m4b_opt_rinit", 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_rstep"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_rstep"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_rreply"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(0n, 9n, 1n),
    movRipr("m4b_opt_rstep", 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_rreply"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_rreply"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_tsep"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(0n, 9n, 1n),
    movRipr("m4b_opt_rreply", 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_tsep"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_tsep"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_sfile"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(0n, 9n, 1n),
    movRipr("m4b_opt_tsep", 0n),
    jmp(".Lm4b_cf_nx"),
    label(".Lm4b_cf_sfile"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_sfile"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_skgc2"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(0n, 9n, 1n),
    movRipr("m4b_opt_sfile", 0n),
    jmp(".Lm4b_cf_nx")
  );
}

/** Segment F of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_skgc2` .. `.Lm4b_rc_found`). */
export function xaAirM4bTrampCliCallIrF(acc: unknown): unknown {
  return xaAsm(
    acc,
    label(".Lm4b_cf_skgc2"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_gcsize"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_cf_sk1"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_gcthresh"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_cf_sk1"),
    movRm(1n, 5n, -40n),
    movRrip(9n, "rt_cli_argv"),
    movRx64(7n, 9n, 1n),
    leaRip(6n, "m4b_fl_gcs"),
    call("m4b_cstr_eq"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_cf_nx"),
    label(".Lm4b_cf_sk1"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movRrip(8n, "rt_cli_argc"),
    cmpRr(1n, 8n),
    jcc("ge", ".Lm4b_cf_bad"),
    movMr(5n, -40n, 1n),
    label(".Lm4b_cf_nx"),
    movRm(1n, 5n, -40n),
    addRi(1n, 1n),
    movMr(5n, -40n, 1n),
    jmp(".Lm4b_cf_lp"),
    label(".Lm4b_cf_dn"),
    movRm(7n, 5n, -16n),
    call("rt_b_reverse"),
    movRipr("rt_cli_call_args", 0n),
    movRrip(0n, "m4b_opt_compd"),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_rc_chkrepl"),
    call("rt_cli_run_comp_daemon"),
    jmp(".Lm4b_rc_ret"),
    label(".Lm4b_rc_chkrepl"),
    movRrip(7n, "m4b_opt_rinit"),
    cmpRi(7n, 0n),
    jcc("e", ".Lm4b_rc_chkjit"),
    movRrip(6n, "m4b_opt_rstep"),
    movRrip(2n, "m4b_opt_rreply"),
    movRrip(1n, "m4b_opt_tsep"),
    movRrip(8n, "m4b_opt_sfile"),
    movRrip(9n, "m4b_opt_raw"),
    call("rt_cli_run_repl"),
    jmp(".Lm4b_rc_ret"),
    label(".Lm4b_rc_chkjit"),
    movRrip(7n, "m4b_opt_jit_cstr"),
    cmpRi(7n, 0n),
    jcc("e", ".Lm4b_rc_nojit"),
    call("rt_cli_aln_file_arg"),
    movRr(7n, 0n),
    movRrip(6n, "m4b_opt_call_cstr"),
    movRrip(2n, "rt_cli_call_args"),
    call("rt_w2s_jit_cli_exec"),
    movMr(5n, -32n, 0n),
    movRrip(6n, "m4b_opt_call_cstr"),
    cmpRi(6n, 0n),
    jcc("e", ".Lm4b_rc_ret"),
    jmp(".Lm4b_rc_out"),
    label(".Lm4b_rc_nojit"),
    movRrip(6n, "m4b_opt_call_cstr"),
    cmpRi(6n, 0n),
    jcc("e", ".Lm4b_rc_ret"),
    leaRip(7n, "xa_exports_table"),
    call("rt_find_export"),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_rc_found"),
    leaRip(7n, "m4b_msg_bad_call"),
    addRi(7n, 2n),
    call("rt_fatal_str"),
    label(".Lm4b_rc_found"),
    movMr(5n, -64n, 0n),
    movRrip(1n, "m4b_opt_bench"),
    cmpRi(1n, 0n),
    jcc("g", ".Lm4b_rc_hi"),
    movRi(1n, 1n)
  );
}

/** Segment G of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_rc_hi` .. `.Lm4b_cf_bad`). */
export function xaAirM4bTrampCliCallIrG(acc: unknown): unknown {
  return xaAsm(
    acc,
    label(".Lm4b_rc_hi"),
    movMr(5n, -48n, 1n),
    movMr(5n, -56n, 1n),
    movRrip(0n, "m4b_opt_bench"),
    cmpRi(0n, 0n),
    jcc("le", ".Lm4b_rc_blp"),
    movRi(0n, 228n),
    movRi(7n, 1n),
    leaRip(6n, "m4b_bench_ts0"),
    syscall(),
    label(".Lm4b_rc_blp"),
    movRm(7n, 5n, -64n),
    movRrip(6n, "rt_cli_call_args"),
    call("rt_apply_list"),
    movMr(5n, -32n, 0n),
    movRm(1n, 5n, -56n),
    subRi(1n, 1n),
    movMr(5n, -56n, 1n),
    cmpRi(1n, 0n),
    jcc("g", ".Lm4b_rc_blp"),
    movRrip(0n, "m4b_opt_bench"),
    cmpRi(0n, 0n),
    jcc("le", ".Lm4b_rc_out"),
    movRi(0n, 228n),
    movRi(7n, 1n),
    leaRip(6n, "m4b_bench_ts1"),
    syscall(),
    movRrip(0n, "m4b_bench_ts1"),
    movRrip(1n, "m4b_bench_ts0"),
    subRr(0n, 1n),
    movRi(2n, 1000000000n),
    imulRr(0n, 2n),
    leaRip(8n, "m4b_bench_ts1"),
    movRm(1n, 8n, 8n),
    addRr(0n, 1n),
    leaRip(8n, "m4b_bench_ts0"),
    movRm(1n, 8n, 8n),
    subRr(0n, 1n),
    movRm(1n, 5n, -48n),
    movRi(2n, 1000n),
    imulRr(1n, 2n),
    movRi(2n, 0n),
    divR(1n),
    movRi(1n, 1000n),
    movRi(2n, 0n),
    divR(1n),
    movMr(5n, -72n, 0n),
    movMr(5n, -80n, 2n),
    movRi(7n, 2n),
    leaRip(6n, "m4b_msg_bench_pfx"),
    addRi(6n, 2n),
    call("rt_write_cstr"),
    movRm(6n, 5n, -72n),
    movRi(7n, 2n),
    call("m4b_write_u64"),
    movRi(7n, 2n),
    leaRip(6n, "m4b_msg_dot"),
    addRi(6n, 2n),
    call("rt_write_cstr"),
    movRm(6n, 5n, -80n),
    movRi(7n, 2n),
    call("m4b_write_u64"),
    movRi(7n, 2n),
    leaRip(6n, "m4b_msg_nl"),
    addRi(6n, 2n),
    call("rt_write_cstr"),
    label(".Lm4b_rc_out"),
    movRm(7n, 5n, -32n),
    movRrip(6n, "m4b_opt_fmtprog"),
    cmpRi(6n, 0n),
    jcc("e", ".Lm4b_rc_raw"),
    movRi(6n, 2n),
    jmp(".Lm4b_rc_emit"),
    label(".Lm4b_rc_raw"),
    movRrip(6n, "m4b_opt_raw"),
    label(".Lm4b_rc_emit"),
    movRrip(2n, "m4b_opt_out_cstr"),
    movRrip(1n, "m4b_opt_outelf_cstr"),
    movRrip(8n, "m4b_opt_outelfhex_cstr"),
    call("rt_cli_emit_result"),
    call("rt_w2s_jit_cli_cleanup"),
    label(".Lm4b_rc_ret"),
    movRr(4n, 5n),
    pop(5n),
    ret(),
    label(".Lm4b_cf_bad"),
    movRi(7n, 2n),
    leaRip(6n, "m4b_msg_bad_cli"),
    addRi(6n, 2n),
    call("rt_write_cstr"),
    movRi(7n, 2n),
    movRi(0n, 231n),
    syscall()
  );
}

/**
 * Emit shared x86-64 out-of-line slow half `rt_x64_wr_slow(r10=obj) -> r10=0|1` of `rt_w1d_vec_writable` (0 pushes,
 * clobbers only r10/r11/RFLAGS; works in both gs: and tc-r15 modes).
 */
// local
function xaAirM4bTrampWrSlowOnto(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_x64_wr_slow"),
    movRr(11n, 10n),
    movRgs(10n, 65488n),
    testRr(10n, 10n),
    jcc("ne", ".Lm4b_wrs_no"),
    movRgs(10n, 65496n),
    testRr(10n, 10n),
    jcc("ne", ".Lm4b_wrs_no"),
    movRgs(10n, 320n),
    testRr(10n, 10n),
    jcc("e", ".Lm4b_wrs_sbok"),
    cmpRi(10n, 3n),
    jcc("ne", ".Lm4b_wrs_no"),
    label(".Lm4b_wrs_sbok"),
    movRgs(10n, 40n),
    cmpRr(11n, 10n),
    jcc("b", ".Lm4b_wrs_slab"),
    movRgs(10n, 56n),
    cmpRr(11n, 10n),
    jcc("b", ".Lm4b_wrs_yes"),
    label(".Lm4b_wrs_slab"),
    movRr(10n, 11n),
    andRi(10n, 4095n),
    cmpRi(10n, 16n),
    jcc("ne", ".Lm4b_wrs_no"),
    movRm(10n, 11n, 0n),
    andRi(10n, 4n),
    testRr(10n, 10n),
    jcc("e", ".Lm4b_wrs_no"),
    movRm(10n, 11n, -8n),
    cmpRi(10n, 1n),
    jcc("ne", ".Lm4b_wrs_no"),
    movRm(10n, 11n, 0n),
    shrRi(10n, 8n),
    addRr(10n, 11n),
    movRm(10n, 10n, 0n),
    testRr(10n, 10n),
    jcc("ne", ".Lm4b_wrs_no"),
    label(".Lm4b_wrs_yes"),
    movRi(10n, 1n),
    ret(),
    label(".Lm4b_wrs_no"),
    xorRr(10n, 10n),
    ret()
  );
}

/** Emit M4b `rt_gc_entry` (when `gc-p`), `rt_x64_wr_slow` (when `wr-p`), `rt_call_clo`, `rt_tail_guard*`, `rt_call_clo_vec`. */
export function xaAirM4bTrampCloIrShaken(acc: unknown, tcR15P: unknown, gcP: unknown, tguardP: unknown, cvecP: unknown, wrP: unknown): unknown {
  const a00 = ((!al_truthy(gcP)) ? acc : (al_truthy(tcR15P) ? xaAsm(
    acc,
    label("rt_gc_entry"),
    push(5n),
    movRr(5n, 4n),
    pushI(2n),
    push(3n),
    push(14n),
    call("rt_gc_run"),
    pop(14n),
    pop(3n),
    movRr(4n, 5n),
    pop(5n),
    ret()
  ) : xaAsm(
    acc,
    label("rt_gc_entry"),
    push(5n),
    movRr(5n, 4n),
    pushI(3n),
    push(3n),
    push(14n),
    push(15n),
    call("rt_gc_run"),
    pop(15n),
    pop(14n),
    pop(3n),
    movRr(4n, 5n),
    pop(5n),
    ret()
  )));
  const a0 = (al_truthy(wrP) ? xaAirM4bTrampWrSlowOnto(a00) : a00);
  const a1 = xaAirM4bTrampCloIrCoreA(a0);
  const a2 = (al_truthy(tguardP) ? xaAirRtEmitTailGuardX64Onto(a1) : a1);
  if (al_truthy(cvecP)) {
    return xaAirM4bTrampCloIrOptsB(a2);
  } else {
    return a2;
  }
}

/** Emit M4b `rt_gc_entry`, `rt_x64_wr_slow`, `rt_call_clo`, and `rt_call_clo_vec` with optional tc-r15 2-root GC mode. */
export function xaAirM4bTrampCloIrOpts(acc: unknown, tcR15P: unknown): unknown {
  return xaAirM4bTrampCloIrShaken(acc, tcR15P, true, true, true, true);
}

/** Segment A core of `rt_call_clo` (without `rt_tail_guard`, emitted conditionally by caller). */
export function xaAirM4bTrampCloIrCoreA(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_call_clo"),
    movRr(0n, 7n),
    andRi(0n, 7n),
    cmpRi(0n, 4n),
    jcc("ne", "rt_err_notfn"),
    movRr(10n, 7n),
    movRm(11n, 10n, 4n),
    movRm(0n, 10n, 12n),
    cmpRi(0n, -1n),
    jcc("ne", ".Lm4b_cclo_chk"),
    movRr(7n, 6n),
    movRr(6n, 2n),
    jmpR(11n),
    label(".Lm4b_cclo_chk"),
    cmpRr(0n, 6n),
    jcc("ne", "rt_err_arity_clo"),
    label(".Lm4b_cclo_unpack"),
    cmpRi(6n, 6n),
    jcc("le", ".Lm4b_cclo_regs"),
    movRgs(8n, 0n),
    addRi(8n, 512n),
    movRr(1n, 6n),
    subRi(1n, 6n),
    cmpRi(1n, 1024n),
    jcc("a", "rt_err_arity"),
    movGsr(200n, 1n),
    movRi(9n, 0n),
    label(".Lm4b_cclo_xlp"),
    cmpRr(9n, 1n),
    jcc("ae", ".Lm4b_cclo_regs"),
    movRr(0n, 9n),
    addRi(0n, 6n),
    movRx64(7n, 2n, 0n),
    movXr64(8n, 9n, 7n),
    addRi(9n, 1n),
    jmp(".Lm4b_cclo_xlp"),
    label(".Lm4b_cclo_regs"),
    movRr(0n, 2n),
    cmpRi(6n, 1n),
    jcc("l", ".Lm4b_cclo_go"),
    movRm(7n, 0n, 0n),
    cmpRi(6n, 2n),
    jcc("l", ".Lm4b_cclo_go"),
    movRr(1n, 6n),
    movRm(6n, 0n, 8n),
    cmpRi(1n, 3n),
    jcc("l", ".Lm4b_cclo_go"),
    movRm(2n, 0n, 16n),
    cmpRi(1n, 4n),
    jcc("l", ".Lm4b_cclo_go"),
    cmpRi(1n, 5n),
    jcc("l", ".Lm4b_cclo_4"),
    movRm(8n, 0n, 32n),
    cmpRi(1n, 6n),
    jcc("l", ".Lm4b_cclo_4"),
    movRm(9n, 0n, 40n),
    label(".Lm4b_cclo_4"),
    movRm(1n, 0n, 24n),
    label(".Lm4b_cclo_go"),
    jmpR(11n)
  );
}

/** Segment A of `xa-air-m4b-tramp-clo-ir-opts`: emits `rt_call_clo` plus `rt_tail_guard`. */
export function xaAirM4bTrampCloIrOptsA(acc: unknown): unknown {
  return xaAirRtEmitTailGuardX64Onto(xaAirM4bTrampCloIrCoreA(acc));
}

/** Segment B of `xa-air-m4b-tramp-clo-ir-opts`: emits `rt_call_clo_vec`. */
export function xaAirM4bTrampCloIrOptsB(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_call_clo_vec"),
    movRr(0n, 7n),
    andRi(0n, 7n),
    cmpRi(0n, 4n),
    jcc("ne", "rt_err_notfn"),
    movRr(0n, 6n),
    andRi(0n, 7n),
    cmpRi(0n, 5n),
    jcc("ne", "rt_err_type"),
    movRm(0n, 6n, -5n),
    andRi(0n, 248n),
    cmpRi(0n, 104n),
    jcc("ne", "rt_err_type"),
    movRr(10n, 7n),
    movRm(11n, 10n, 4n),
    movRm(0n, 10n, 12n),
    movRm(2n, 6n, 3n),
    leaRm(6n, 6n, 11n),
    cmpRi(0n, -1n),
    jcc("e", ".Lm4b_ccv_var"),
    cmpRr(0n, 2n),
    jcc("ne", ".Lm4b_ccv_arerr"),
    movRr(0n, 6n),
    movRr(6n, 2n),
    movRr(2n, 0n),
    jmp(".Lm4b_cclo_unpack"),
    label(".Lm4b_ccv_arerr"),
    movRr(6n, 2n),
    jmp("rt_err_arity_clo"),
    label(".Lm4b_ccv_var"),
    cmpRi(2n, 1030n),
    jcc("a", "rt_prim_oob"),
    movRr(0n, 2n),
    shlRi(0n, 3n),
    addRi(0n, 32n),
    movRgs(8n, 504n),
    cmpRi(8n, 0n),
    jcc("e", ".Lm4b_ccv_stk"),
    addRr(8n, 0n),
    cmpRr(4n, 8n),
    jcc("be", "rt_sb_stack_err"),
    label(".Lm4b_ccv_stk"),
    push(5n),
    movRr(5n, 4n),
    movRr(1n, 2n),
    orRi(1n, 1n),
    push(1n),
    movRr(0n, 1n),
    shlRi(0n, 3n),
    subRr(4n, 0n),
    movRi(0n, 7n),
    movMr(5n, -16n, 0n),
    movRi(8n, 0n),
    label(".Lm4b_ccv_cp"),
    cmpRr(8n, 2n),
    jcc("ae", ".Lm4b_ccv_call"),
    movRx64(0n, 6n, 8n),
    movXr64(4n, 8n, 0n),
    addRi(8n, 1n),
    jmp(".Lm4b_ccv_cp"),
    label(".Lm4b_ccv_call"),
    movRr(7n, 2n),
    movRr(6n, 4n),
    callR(11n),
    movRgs(11n, 224n),
    cmpRr(11n, 4n),
    jcc("ne", ".Lm4b_ccv_nomv"),
    leaRm(11n, 5n, 16n),
    movGsr(224n, 11n),
    label(".Lm4b_ccv_nomv"),
    movRr(4n, 5n),
    pop(5n),
    ret()
  );
}

/** Emit default SysV M4b `rt_gc_entry`, `rt_call_clo`, and `rt_call_clo_vec` trampolines. */
export function xaAirM4bTrampCloIr(acc: unknown): unknown {
  return xaAirM4bTrampCloIrOpts(acc, null);
}

/** Emit M4b structured unwind and error-trapping trampolines: `rt_catch_barrier`, `rt_unwind_return`, and `rt_b_xa_try`. */
export function xaAirM4bTrampTryUnwindIr(acc: unknown): unknown {
  return xaAirM4bTrampTryUnwindIrOpts(acc, null);
}

/** Argument-order adapter of xa-air-m4b-tramp-try-unwind-ir-opts for `->>` pipelines. */
export function xaAirM4bTrampTryUnwindIrOptsAcc(ffiP: unknown, acc: unknown): unknown {
  return xaAirM4bTrampTryUnwindIrOpts(acc, ffiP);
}

/**
 * Emit the M4b unwind and try trampolines. ffi-p (relocatable objects with C FFI or --lib) also saves TC[70064]
 * (ffi-cleanup-top) at try entry and, when the try catches a trap, unwinds the c-str buffers marshaled inside the
 * thunk back to that saved top (static builds never marshal C strings and keep the plain trampoline).
 */
export function xaAirM4bTrampTryUnwindIrOpts(acc: unknown, ffiP: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaAirM4bTrampTryIrA(__th_1);
  const __th_3 = xaAirM4bTrampTryFfiSave(ffiP, __th_2);
  const __th_4 = xaAirM4bTrampTryIrB(__th_3);
  const __th_5 = xaAirM4bTrampTryFfiUnwind(ffiP, __th_4);
  return xaAirM4bTrampTryIrC(__th_5);
}

/**
 * Try trampoline segment A: rt_catch_barrier, rt_bad_ret, rt_unwind_return, and rt_b_xa_try entry through the
 * TC state saves into its frame.
 */
export function xaAirM4bTrampTryIrA(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_catch_barrier"),
    push(0n),
    push(1n),
    push(2n),
    movRgs(1n, 208n),
    cmpRi(1n, 0n),
    jcc("e", ".Lm4b_cb_zero"),
    leaRm(2n, 1n, 32n),
    movRgs(0n, 0n),
    addRi(0n, 63392n),
    cmpRr(2n, 0n),
    jcc("ne", ".Lm4b_cb_nj"),
    movRgs(2n, 0n),
    addRi(2n, 66624n),
    jmp(".Lm4b_cb_push"),
    label(".Lm4b_cb_nj"),
    cmpRr(2n, 0n),
    jcc("b", ".Lm4b_cb_push"),
    movRgs(0n, 0n),
    addRi(0n, 69632n),
    cmpRr(2n, 0n),
    jcc("ae", "rt_err_catch_depth"),
    jmp(".Lm4b_cb_push"),
    label(".Lm4b_cb_zero"),
    movRgs(2n, 0n),
    addRi(2n, 8704n),
    label(".Lm4b_cb_push"),
    movMr(2n, 0n, 1n),
    movMr(2n, 8n, 5n),
    leaRm(0n, 4n, 32n),
    movMr(2n, 16n, 0n),
    leaRip(0n, "rt_bad_ret"),
    movMr(2n, 24n, 0n),
    movGsr(208n, 2n),
    pop(2n),
    pop(1n),
    pop(0n),
    ret(),
    label("rt_bad_ret"),
    leaRip(7n, "m4b_msg_bad_ret"),
    addRi(7n, 2n),
    jmp("rt_fatal_str"),
    label("rt_unwind_return"),
    movRgs(9n, 208n),
    cmpRi(9n, 0n),
    jcc("e", "rt_bad_ret"),
    movRgs(0n, 65496n),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_ur_noar"),
    push(7n),
    push(9n),
    movRr(10n, 4n),
    andRi(4n, -16n),
    push(10n),
    subRi(4n, 8n),
    movRm(7n, 9n, 8n),
    movRr(6n, 9n),
    call("rt_arena_unwind_to"),
    addRi(4n, 8n),
    pop(10n),
    movRr(4n, 10n),
    pop(9n),
    pop(7n),
    label(".Lm4b_ur_noar"),
    movRm(10n, 9n, 0n),
    movGsr(208n, 10n),
    movRm(5n, 9n, 8n),
    movRm(4n, 9n, 16n),
    movRi(11n, 0n),
    movGsr(224n, 11n),
    movRm(11n, 9n, 24n),
    movRr(0n, 7n),
    jmpR(11n),
    label("rt_b_xa_try"),
    movRgs(0n, 320n),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_try_mok"),
    cmpRi(0n, 3n),
    jcc("ne", ".Lm4b_try_nested"),
    label(".Lm4b_try_mok"),
    movRr(0n, 7n),
    andRi(0n, 7n),
    cmpRi(0n, 4n),
    jcc("ne", ".Lm4b_try_notfn"),
    movRgs(0n, 504n),
    cmpRr(4n, 0n),
    jcc("be", "rt_sb_stack_err"),
    push(5n),
    movRr(5n, 4n),
    pushI(5n),
    push(3n),
    push(14n),
    push(15n),
    push(7n),
    pushI(7n),
    subRi(4n, 176n),
    movRgs(8n, 320n),
    movMr(5n, -56n, 8n),
    movRgs(8n, 344n),
    movMr(5n, -64n, 8n),
    movRgs(8n, 352n),
    movMr(5n, -72n, 8n),
    movRgs(8n, 360n),
    movMr(5n, -80n, 8n),
    movRgs(8n, 376n),
    movMr(5n, -88n, 8n),
    movRgs(8n, 384n),
    movMr(5n, -96n, 8n),
    movRgs(8n, 392n),
    movMr(5n, -104n, 8n),
    movRgs(8n, 208n),
    movMr(5n, -112n, 8n),
    movRgs(8n, 224n),
    movMr(5n, -120n, 8n),
    movRgs(8n, 504n),
    movMr(5n, -128n, 8n),
    movRgs(8n, 65496n),
    movMr(5n, -136n, 8n),
    movRgs(8n, 496n),
    movMr(5n, -144n, 8n),
    movRgs(8n, 63400n),
    movMr(5n, -152n, 8n),
    movRgs(8n, 65528n),
    movMr(5n, -160n, 8n),
    movRgs(8n, 69696n),
    movMr(5n, -168n, 8n),
    movRgs(8n, 63408n),
    movMr(5n, -176n, 8n),
    movRgs(8n, 69656n),
    movMr(5n, -184n, 8n),
    movRgs(8n, 69664n),
    movMr(5n, -192n, 8n),
    movRgs(8n, 69672n),
    movMr(5n, -200n, 8n),
    movRgs(8n, 69680n),
    movMr(5n, -208n, 8n),
    movRgs(8n, 69688n),
    movMr(5n, -216n, 8n)
  );
}

/** Save TC[70064] (ffi-cleanup-top) into the free try-frame slot [rbp-224] when ffi-p. */
export function xaAirM4bTrampTryFfiSave(ffiP: unknown, acc: unknown): unknown {
  if (al_truthy(ffiP)) {
    return xaAsm(acc, movRgs(8n, 70064n), movMr(5n, -224n, 8n));
  } else {
    return acc;
  }
}

/**
 * Try trampoline segment B: catch barrier and handler install, thunk call, normal-return restore, and the
 * rt_try_catch TC restore.
 */
export function xaAirM4bTrampTryIrB(acc: unknown): unknown {
  return xaAsm(
    acc,
    call("rt_catch_barrier"),
    movGsr(344n, 5n),
    movGsr(352n, 4n),
    leaRip(0n, "rt_try_catch"),
    movGsr(360n, 0n),
    movGsr(376n, 3n),
    movGsr(384n, 14n),
    movGsr(392n, 15n),
    movRi(0n, 0n),
    movGsr(69656n, 0n),
    movGsr(69664n, 0n),
    movGsr(69672n, 0n),
    movGsr(69680n, 0n),
    movGsr(69688n, 0n),
    movGsr(69696n, 0n),
    movRgs(0n, 400n),
    movGsr(63408n, 0n),
    movRr(0n, 4n),
    subRi(0n, 1048576n),
    cmpRr(0n, 4n),
    jcc("b", ".Lm4b_try_nw"),
    movRi(0n, 0n),
    label(".Lm4b_try_nw"),
    movRgs(1n, 504n),
    cmpRi(1n, 0n),
    jcc("e", ".Lm4b_try_fok"),
    cmpRr(0n, 1n),
    jcc("ae", ".Lm4b_try_fok"),
    movRr(0n, 1n),
    label(".Lm4b_try_fok"),
    movGsr(504n, 0n),
    movRi(0n, 3n),
    movGsr(320n, 0n),
    movRm(7n, 5n, -40n),
    movRi(6n, 0n),
    movRr(2n, 4n),
    call("rt_call_clo"),
    movMr(5n, -40n, 0n),
    movRm(8n, 5n, -56n),
    movGsr(320n, 8n),
    movRm(8n, 5n, -64n),
    movGsr(344n, 8n),
    movRm(8n, 5n, -72n),
    movGsr(352n, 8n),
    movRm(8n, 5n, -80n),
    movGsr(360n, 8n),
    movRm(8n, 5n, -88n),
    movGsr(376n, 8n),
    movRm(8n, 5n, -96n),
    movGsr(384n, 8n),
    movRm(8n, 5n, -104n),
    movGsr(392n, 8n),
    movRm(8n, 5n, -112n),
    movGsr(208n, 8n),
    movRm(8n, 5n, -120n),
    movGsr(224n, 8n),
    movRm(8n, 5n, -128n),
    movGsr(504n, 8n),
    movRm(8n, 5n, -144n),
    movGsr(496n, 8n),
    movRm(8n, 5n, -152n),
    movGsr(63400n, 8n),
    movRm(8n, 5n, -160n),
    movGsr(65528n, 8n),
    movRm(8n, 5n, -168n),
    movGsr(69696n, 8n),
    movRm(8n, 5n, -176n),
    movGsr(63408n, 8n),
    movRm(8n, 5n, -184n),
    movGsr(69656n, 8n),
    movRm(8n, 5n, -192n),
    movGsr(69664n, 8n),
    movRm(8n, 5n, -200n),
    movGsr(69672n, 8n),
    movRm(8n, 5n, -208n),
    movGsr(69680n, 8n),
    movRm(8n, 5n, -216n),
    movGsr(69688n, 8n),
    movRi(8n, 0n),
    movGsr(200n, 8n),
    leaRip(7n, "m4b_str_ok_raw"),
    movRi(6n, 2n),
    call("rt_intern_buf"),
    movMr(5n, -48n, 0n),
    jmp(".Lm4b_try_mkvec"),
    label("rt_try_catch"),
    movRm(3n, 5n, -16n),
    movRm(14n, 5n, -24n),
    movRm(15n, 5n, -32n),
    movMr(5n, -40n, 0n),
    movRm(8n, 5n, -56n),
    movGsr(320n, 8n),
    movRm(8n, 5n, -64n),
    movGsr(344n, 8n),
    movRm(8n, 5n, -72n),
    movGsr(352n, 8n),
    movRm(8n, 5n, -80n),
    movGsr(360n, 8n),
    movRm(8n, 5n, -88n),
    movGsr(376n, 8n),
    movRm(8n, 5n, -96n),
    movGsr(384n, 8n),
    movRm(8n, 5n, -104n),
    movGsr(392n, 8n),
    movRm(8n, 5n, -112n),
    movGsr(208n, 8n),
    movRm(8n, 5n, -120n),
    movGsr(224n, 8n),
    movRm(8n, 5n, -128n),
    movGsr(504n, 8n),
    movRm(8n, 5n, -144n),
    movGsr(496n, 8n),
    movRm(8n, 5n, -152n),
    movGsr(63400n, 8n),
    movRm(8n, 5n, -160n),
    movGsr(65528n, 8n),
    movRm(8n, 5n, -168n),
    movGsr(69696n, 8n),
    movRm(8n, 5n, -176n),
    movGsr(63408n, 8n),
    movRm(8n, 5n, -184n),
    movGsr(69656n, 8n),
    movRm(8n, 5n, -192n),
    movGsr(69664n, 8n),
    movRm(8n, 5n, -200n),
    movGsr(69672n, 8n),
    movRm(8n, 5n, -208n),
    movGsr(69680n, 8n),
    movRm(8n, 5n, -216n),
    movGsr(69688n, 8n),
    movRi(8n, 0n),
    movGsr(200n, 8n)
  );
}

/** On a caught trap, unwind the c-str cleanup list back to the top saved at try entry when ffi-p. */
export function xaAirM4bTrampTryFfiUnwind(ffiP: unknown, acc: unknown): unknown {
  if (al_truthy(ffiP)) {
    return xaAsm(
      acc,
      movRgs(0n, 70064n),
      movRm(7n, 5n, -224n),
      cmpRr(0n, 7n),
      jcc("e", ".Lm4b_try_noffi"),
      call("rt_ffi_cleanup_unwind"),
      label(".Lm4b_try_noffi")
    );
  } else {
    return acc;
  }
}

/** Try trampoline segment C: arena unwind, result vector build, epilogue, and the error entry stubs. */
export function xaAirM4bTrampTryIrC(acc: unknown): unknown {
  return xaAsm(
    acc,
    movRgs(0n, 65496n),
    movRm(1n, 5n, -136n),
    cmpRr(0n, 1n),
    jcc("be", ".Lm4b_try_noar"),
    movRr(7n, 5n),
    movRi(6n, 0n),
    call("rt_arena_unwind_to"),
    label(".Lm4b_try_noar"),
    leaRip(7n, "m4b_str_err_raw"),
    movRi(6n, 3n),
    call("rt_intern_buf"),
    movMr(5n, -48n, 0n),
    label(".Lm4b_try_mkvec"),
    movRi(7n, 2n),
    leaRm(6n, 5n, -48n),
    call("rt_b_vec"),
    movRm(3n, 5n, -16n),
    movRm(14n, 5n, -24n),
    movRm(15n, 5n, -32n),
    movRr(4n, 5n),
    pop(5n),
    ret(),
    label(".Lm4b_try_notfn"),
    leaRip(7n, "m4b_msg_bad_try"),
    addRi(7n, 2n),
    jmp("rt_fatal_str"),
    label(".Lm4b_try_nested"),
    leaRip(7n, "m4b_msg_sb_try"),
    addRi(7n, 2n),
    jmp("rt_fatal_str")
  );
}

/** Drop the first n elements of list xs (tail-recursive). */
export function xaAirM4bDropN(n: unknown, xs: unknown): unknown {
  if (((n <= 0n) || (xs === null))) {
    return xs;
  } else {
    return xaAirM4bDropN((n - 1n), tail(xs));
  }
}

/**
 * Patch forward numeric M4b try/unwind IR for tc-r15: push 15 (18 15) becomes push-i 7 (20 7); r15 save/reload is dropped.
 * The 14-instruction realigned arena-unwind call of rt_unwind_return (push rdi; push r9; ...; pop rdi) becomes a call
 * to rt_m4b_ur_arena_r15, an rbp-framed helper whose Win64 SEH record can describe its dynamic stack alignment.
 */
export function xaAirM4bPatchR15TryLoop(ir: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else {
    const ins = head(ir);
    if (al_equal(ins, [18n, 15n])) {
      return xaAirM4bPatchR15TryLoop(tail(ir), cons([20n, 7n], acc));
    } else if ((al_equal(ins, [18n, 7n]) &&
      pairp(tail(ir)) &&
      al_equal(head(tail(ir)), [18n, 9n]) &&
      al_equal(nth(8n, ir), [9n, "rt_arena_unwind_to"]) &&
      al_equal(nth(13n, ir), [19n, 7n]))) {
      return xaAirM4bPatchR15TryLoop(xaAirM4bDropN(14n, ir), cons([9n, "rt_m4b_ur_arena_r15"], acc));
    } else if ((al_equal(ins, [71n, 392n, 15n]) || al_equal(ins, [2n, 15n, 5n, -32n]))) {
      return xaAirM4bPatchR15TryLoop(tail(ir), acc);
    } else {
      return xaAirM4bPatchR15TryLoop(tail(ir), cons(ins, acc));
    }
  }
}

/** Take instructions from forward IR `ir` up to `(0 stop-lbl)`, returning reversed onto `acc`. */
// local
function xaAirM4bTakeUntilLbl(ir: unknown, stopLbl: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return acc;
  } else if ((pairp(head(ir)) && (head(head(ir)) === 0n) && al_equal(nth(1n, head(ir)), stopLbl))) {
    return acc;
  } else {
    return xaAirM4bTakeUntilLbl(tail(ir), stopLbl, cons(head(ir), acc));
  }
}

/** Emit only `rt_catch_barrier`, `rt_bad_ret`, and `rt_unwind_return` (without `rt_b_xa_try`), honoring `tc-r15-p`. */
export function xaAirM4bTrampCatchOnlyIrTd(acc: unknown, tcR15P: unknown): unknown {
  const fwd = reverse(xaAirM4bTakeUntilLbl(reverse(xaAirM4bTrampTryIrA(null)), "rt_b_xa_try", null));
  if (al_truthy(tcR15P)) {
    return xaAsm(
      xaRevPrepend(xaAirM4bPatchR15TryLoop(fwd, null), acc),
      label("rt_m4b_ur_arena_r15"),
      push(5n),
      movRr(5n, 4n),
      push(7n),
      push(9n),
      andRi(4n, -16n),
      movRm(7n, 9n, 8n),
      movRr(6n, 9n),
      call("rt_arena_unwind_to"),
      leaRm(4n, 5n, -16n),
      pop(9n),
      pop(7n),
      pop(5n),
      ret()
    );
  } else {
    return xaRevPrepend(fwd, acc);
  }
}

/**
 * Emit M4b try/unwind trampolines with optional tc-r15 2-root mode (preserving exact stack frame offsets); ffi-p
 * selects the try trampoline that also unwinds c-str FFI buffers (see xa-air-m4b-tramp-try-unwind-ir-opts).
 */
export function xaAirM4bTrampTryUnwindIrTd(acc: unknown, tcR15P: unknown, ffiP: unknown): unknown {
  if (al_truthy(tcR15P)) {
    return xaAsm(
      xaRevPrepend(xaAirM4bPatchR15TryLoop(reverse(xaAirM4bTrampTryUnwindIrOpts(null, ffiP)), null), acc),
      label("rt_m4b_ur_arena_r15"),
      push(5n),
      movRr(5n, 4n),
      push(7n),
      push(9n),
      andRi(4n, -16n),
      movRm(7n, 9n, 8n),
      movRr(6n, 9n),
      call("rt_arena_unwind_to"),
      leaRm(4n, 5n, -16n),
      pop(9n),
      pop(7n),
      pop(5n),
      ret()
    );
  } else {
    return xaAirM4bTrampTryUnwindIrOpts(acc, ffiP);
  }
}

/**
 * Emit M4b concurrency and sandbox trampolines for target flags: x86-64 Android (android-p, tc-r15) gets a raw-mode
 * `rt_jit_invoke_tramp` that tail-jumps to the entry with its arguments unpacked (the actor error hook runs through
 * it, so a trapping actor unwinds to its catch point instead of exiting the process) and returns nil for every
 * sandboxed (!jit) mode; Win64 and SysV keep xa-air-m4b-tramp-par-sb-ir-opts.
 */
export function xaAirM4bTrampParSbIrTd(acc: unknown, tcR15P: unknown, androidP: unknown): unknown {
  if ((al_truthy(tcR15P) && al_truthy(androidP))) {
    return xaAsm(
      acc,
      label("rt_clone_thread"),
      movRi(0n, -38n),
      ret(),
      label("rt_sb_longjmp"),
      movRr(0n, 7n),
      movRgs(5n, 344n),
      movRgs(4n, 352n),
      movRgs(3n, 376n),
      movRgs(14n, 384n),
      movRgs(11n, 360n),
      jmpR(11n),
      label("rt_jit_invoke_tramp"),
      cmpRi(1n, 0n),
      jcc("ne", ".Lm4b_jit_r15_deny"),
      movRi(0n, 0n),
      movGsr(200n, 0n),
      movRr(11n, 7n),
      jmp(".Lm4b_cclo_unpack"),
      label(".Lm4b_jit_r15_deny"),
      movRi(0n, 7n),
      ret()
    );
  } else {
    return xaAirM4bTrampParSbIrOpts(acc, tcR15P);
  }
}

/** Emit M4b concurrency and sandbox trampolines with optional tc-r15 mode (no Linux syscall/arch_prctl or r15 clobber). */
export function xaAirM4bTrampParSbIrOpts(acc: unknown, tcR15P: unknown): unknown {
  if (al_truthy(tcR15P)) {
    return xaAsm(
      acc,
      label("rt_clone_thread"),
      movRi(0n, -38n),
      ret(),
      label("rt_sb_longjmp"),
      movRr(0n, 7n),
      movRgs(5n, 344n),
      movRgs(4n, 352n),
      movRgs(3n, 376n),
      movRgs(14n, 384n),
      movRgs(11n, 360n),
      jmpR(11n),
      label("rt_jit_invoke_tramp"),
      movRi(0n, 7n),
      ret()
    );
  } else {
    return xaAirM4bTrampParSbIr(acc);
  }
}

/** Emit M4b concurrency and sandbox trampolines: `rt_clone_thread` (Linux `clone`), `rt_sb_longjmp`, and `rt_jit_invoke_tramp`. */
export function xaAirM4bTrampParSbIr(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaAirM4bTrampParSbIrA(__th_1);
  const __th_3 = xaAirM4bTrampParSbIrB(__th_2);
  return xaAirM4bTrampParSbIrC(__th_3);
}

/** Segment A of `xa-air-m4b-tramp-par-sb-ir`: emits `rt_clone_thread`, `rt_sb_longjmp`, `rt_jit_invoke_tramp`. */
export function xaAirM4bTrampParSbIrA(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_clone_thread"),
    andRi(2n, -16n),
    subRi(2n, 32n),
    movMr(2n, 0n, 7n),
    movMr(2n, 8n, 6n),
    movMr(2n, 16n, 1n),
    movRi(0n, 0n),
    movMr(2n, 24n, 0n),
    movRi(7n, 331520n),
    movRr(6n, 2n),
    movRi(2n, 0n),
    movRi(10n, 0n),
    movRi(8n, 0n),
    movRi(0n, 56n),
    syscall(),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_ct_parent"),
    movRm(14n, 4n, 0n),
    movRm(15n, 4n, 8n),
    movRm(3n, 4n, 16n),
    addRi(4n, 32n),
    movRi(7n, 4097n),
    movRr(6n, 3n),
    movRi(0n, 158n),
    syscall(),
    cmpRi(0n, 0n),
    jcc("l", ".Lm4b_ct_fail"),
    movGsr(0n, 3n),
    movRi(5n, 0n),
    movRgs(12n, 16n),
    movRgs(13n, 24n),
    movRgs(0n, 504n),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_ct_slok"),
    movRr(0n, 4n),
    subRi(0n, 262144n),
    movGsr(504n, 0n),
    label(".Lm4b_ct_slok"),
    movRr(0n, 14n),
    movRr(7n, 15n),
    movRi(3n, 7n),
    movRi(14n, 7n),
    movRi(15n, 7n),
    callR(0n),
    xorRr(7n, 7n),
    movRi(0n, 60n),
    syscall(),
    label(".Lm4b_ct_fail"),
    movRi(7n, 1n),
    movRi(0n, 60n),
    syscall(),
    label(".Lm4b_ct_parent"),
    ret(),
    label("rt_sb_longjmp"),
    movRr(0n, 7n),
    movRgs(5n, 344n),
    movRgs(4n, 352n),
    movRgs(3n, 376n),
    movRgs(14n, 384n),
    movRgs(15n, 392n),
    movRgs(11n, 360n),
    jmpR(11n),
    label("rt_jit_invoke_tramp"),
    movRgs(10n, 512n),
    movRi(0n, 0n),
    movGsr(200n, 0n),
    cmpRi(1n, 0n),
    jcc("ne", ".Lm4b_jit_sb"),
    movRr(11n, 7n),
    jmp(".Lm4b_cclo_unpack"),
    label(".Lm4b_jit_sb"),
    movRgs(0n, 504n),
    cmpRr(4n, 0n),
    jcc("be", "rt_sb_stack_err"),
    push(5n),
    movRr(5n, 4n),
    pushI(5n),
    push(3n),
    push(14n),
    push(15n),
    pushI(7n),
    pushI(7n),
    subRi(4n, 192n),
    movMr(5n, -56n, 7n),
    movMr(5n, -64n, 6n),
    movMr(5n, -72n, 2n),
    movMr(5n, -80n, 1n),
    movMr(5n, -88n, 8n),
    movMr(5n, -96n, 9n),
    movMr(5n, -104n, 10n),
    movRgs(11n, 320n),
    movMr(5n, -112n, 11n),
    movRgs(11n, 344n),
    movMr(5n, -120n, 11n),
    movRgs(11n, 352n)
  );
}

/** Segment B of `xa-air-m4b-tramp-par-sb-ir`: continues `rt_jit_invoke_tramp` (`.Lm4b_jit_stk` .. `.Lm4b_jit_invoke`). */
export function xaAirM4bTrampParSbIrB(acc: unknown): unknown {
  return xaAsm(
    acc,
    movMr(5n, -128n, 11n),
    movRgs(11n, 360n),
    movMr(5n, -136n, 11n),
    movRgs(11n, 376n),
    movMr(5n, -144n, 11n),
    movRgs(11n, 384n),
    movMr(5n, -152n, 11n),
    movRgs(11n, 392n),
    movMr(5n, -160n, 11n),
    movRgs(11n, 208n),
    movMr(5n, -168n, 11n),
    movRgs(11n, 224n),
    movMr(5n, -176n, 11n),
    movRgs(11n, 496n),
    movMr(5n, -184n, 11n),
    movRgs(11n, 504n),
    movMr(5n, -192n, 11n),
    movRgs(11n, 65496n),
    movMr(5n, -200n, 11n),
    movRgs(11n, 408n),
    movMr(5n, -208n, 11n),
    movRgs(11n, 416n),
    movMr(5n, -216n, 11n),
    movRgs(11n, 424n),
    movMr(5n, -224n, 11n),
    movRgs(11n, 368n),
    movMr(5n, -232n, 11n),
    call("rt_catch_barrier"),
    movGsr(344n, 5n),
    movGsr(352n, 4n),
    leaRip(0n, "rt_sb_catch"),
    movGsr(360n, 0n),
    movGsr(376n, 3n),
    movGsr(384n, 14n),
    movGsr(392n, 15n),
    movRm(0n, 5n, -88n),
    movGsr(328n, 0n),
    movRm(0n, 5n, -96n),
    movGsr(336n, 0n),
    movRm(0n, 5n, -104n),
    movGsr(496n, 0n),
    movRm(0n, 5n, -80n),
    movGsr(320n, 0n),
    cmpRi(0n, 2n),
    jcc("ne", ".Lm4b_jit_stk"),
    movGsr(408n, 12n),
    movGsr(368n, 13n),
    movRi(0n, 0n),
    movGsr(416n, 0n),
    movGsr(424n, 0n),
    movRr(0n, 12n),
    movRm(1n, 5n, -96n),
    addRr(0n, 1n),
    jcc("b", ".Lm4b_jit_stk"),
    cmpRr(0n, 13n),
    jcc("ae", ".Lm4b_jit_stk"),
    movRr(13n, 0n),
    label(".Lm4b_jit_stk"),
    movRgs(0n, 65472n),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_jit_hstk"),
    movGsr(504n, 0n),
    addRi(0n, 16646128n),
    movRr(4n, 0n),
    jmp(".Lm4b_jit_invoke"),
    label(".Lm4b_jit_hstk"),
    movRr(0n, 4n),
    movRi(1n, 1048576n),
    cmpRr(0n, 1n),
    jcc("ae", ".Lm4b_jit_sub"),
    movRi(0n, 0n),
    jmp(".Lm4b_jit_max"),
    label(".Lm4b_jit_sub"),
    subRr(0n, 1n),
    label(".Lm4b_jit_max"),
    movRgs(1n, 504n),
    cmpRr(1n, 0n),
    jcc("ae", ".Lm4b_jit_invoke"),
    movGsr(504n, 0n),
    label(".Lm4b_jit_invoke"),
    movRm(11n, 5n, -56n),
    movRm(6n, 5n, -64n),
    movRm(2n, 5n, -72n),
    call(".Lm4b_cclo_unpack"),
    movRgs(4n, 352n),
    movMr(5n, -40n, 0n),
    movRm(0n, 5n, -80n),
    cmpRi(0n, 2n),
    jcc("ne", ".Lm4b_jit_rst"),
    movRgs(0n, 368n),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_jit_rst"),
    movRr(13n, 0n)
  );
}

/** Segment C of `xa-air-m4b-tramp-par-sb-ir`: finishes `rt_jit_invoke_tramp`, then emits `rt_sb_catch`. */
export function xaAirM4bTrampParSbIrC(acc: unknown): unknown {
  return xaAsm(
    acc,
    label(".Lm4b_jit_rst"),
    movRm(8n, 5n, -112n),
    movGsr(320n, 8n),
    movRm(8n, 5n, -120n),
    movGsr(344n, 8n),
    movRm(8n, 5n, -128n),
    movGsr(352n, 8n),
    movRm(8n, 5n, -136n),
    movGsr(360n, 8n),
    movRm(8n, 5n, -144n),
    movGsr(376n, 8n),
    movRm(8n, 5n, -152n),
    movGsr(384n, 8n),
    movRm(8n, 5n, -160n),
    movGsr(392n, 8n),
    movRm(8n, 5n, -168n),
    movGsr(208n, 8n),
    movRm(8n, 5n, -176n),
    movGsr(224n, 8n),
    movRm(8n, 5n, -184n),
    movGsr(496n, 8n),
    movRm(8n, 5n, -192n),
    movGsr(504n, 8n),
    movRm(8n, 5n, -232n),
    movGsr(368n, 8n),
    movRi(8n, 0n),
    movGsr(200n, 8n),
    movRgs(0n, 65496n),
    movRm(1n, 5n, -200n),
    cmpRr(0n, 1n),
    jcc("be", ".Lm4b_jit_noar"),
    movRm(7n, 5n, -200n),
    movRi(6n, 0n),
    call("rt_arena_unwind_to_depth"),
    label(".Lm4b_jit_noar"),
    leaRip(7n, "m4b_str_ok_raw"),
    movRi(6n, 2n),
    call("rt_intern_buf"),
    movMr(5n, -48n, 0n),
    jmp(".Lm4b_jit_mkvec"),
    label("rt_sb_catch"),
    movRm(3n, 5n, -16n),
    movRm(14n, 5n, -24n),
    movRm(15n, 5n, -32n),
    movMr(5n, -40n, 0n),
    movRm(0n, 5n, -80n),
    cmpRi(0n, 2n),
    jcc("ne", ".Lm4b_jcat_rst"),
    movRgs(0n, 368n),
    cmpRi(0n, 0n),
    jcc("e", ".Lm4b_jcat_rst"),
    movRr(13n, 0n),
    label(".Lm4b_jcat_rst"),
    movRm(8n, 5n, -112n),
    movGsr(320n, 8n),
    movRm(8n, 5n, -120n),
    movGsr(344n, 8n),
    movRm(8n, 5n, -128n),
    movGsr(352n, 8n),
    movRm(8n, 5n, -136n),
    movGsr(360n, 8n),
    movRm(8n, 5n, -144n),
    movGsr(376n, 8n),
    movRm(8n, 5n, -152n),
    movGsr(384n, 8n),
    movRm(8n, 5n, -160n),
    movGsr(392n, 8n),
    movRm(8n, 5n, -168n),
    movGsr(208n, 8n),
    movRm(8n, 5n, -176n),
    movGsr(224n, 8n),
    movRm(8n, 5n, -184n),
    movGsr(496n, 8n),
    movRm(8n, 5n, -192n),
    movGsr(504n, 8n),
    movRm(8n, 5n, -232n),
    movGsr(368n, 8n),
    movRi(8n, 0n),
    movGsr(200n, 8n),
    movRgs(0n, 65496n),
    movRm(1n, 5n, -200n),
    cmpRr(0n, 1n),
    jcc("be", ".Lm4b_jcat_noar"),
    movRm(7n, 5n, -200n),
    movRi(6n, 0n),
    call("rt_arena_unwind_to_depth"),
    label(".Lm4b_jcat_noar"),
    leaRip(7n, "m4b_str_err_raw"),
    movRi(6n, 3n),
    call("rt_intern_buf"),
    movMr(5n, -48n, 0n),
    label(".Lm4b_jit_mkvec"),
    movRi(7n, 2n),
    leaRm(6n, 5n, -48n),
    call("rt_b_vec"),
    movRm(3n, 5n, -16n),
    movRm(14n, 5n, -24n),
    movRm(15n, 5n, -32n),
    movRr(4n, 5n),
    pop(5n),
    ret()
  );
}

/**
 * Emit only the x86-64 SHA-NI multi-block SHA-256 compressor leaf `rt_sha256_blocks_shani(rdi=st_u32x8, rsi=blk, rdx=nblocks)`.
 * Frameless leaf: preserves all callee-saved registers and clobbers only rsi, rdx, r8, xmm0..xmm10, which are zeroed
 * before return so no hash state or message words survive.
 */
export function xaAirM4bTrampShaniOnlyIr(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_sha256_blocks_shani"),
    cmpRi(2n, 0n),
    jcc("le", ".Lm4b_shani_ret"),
    movdquXm(4n, 7n, 0n),
    movdquXm(5n, 7n, 16n),
    pshufdXxi(4n, 4n, 27n),
    pshufdXxi(5n, 5n, 27n),
    movdqaXx(1n, 5n),
    punpckhqdqXx(1n, 4n),
    movdqaXx(2n, 5n),
    punpcklqdqXx(2n, 4n),
    leaRip(8n, "m4b_shani_shuf"),
    movdquXm(8n, 8n, 0n),
    leaRip(8n, "m4b_shani_k32"),
    movdquXm(11n, 8n, 0n),
    movdquXm(12n, 8n, 16n),
    movdquXm(13n, 8n, 32n),
    movdquXm(14n, 8n, 48n),
    align16(),
    label(".Lm4b_shani_blk_lp"),
    xaRtActEmitShani64roundsOnto,
    addRi(6n, 64n),
    subRi(2n, 1n),
    jcc("ne", ".Lm4b_shani_blk_lp"),
    movdqaXx(4n, 2n),
    punpckhqdqXx(4n, 1n),
    movdqaXx(5n, 2n),
    punpcklqdqXx(5n, 1n),
    pshufdXxi(4n, 4n, 27n),
    pshufdXxi(5n, 5n, 27n),
    movdquMx(7n, 0n, 4n),
    movdquMx(7n, 16n, 5n),
    pxorXx(0n, 0n),
    pxorXx(1n, 1n),
    pxorXx(2n, 2n),
    pxorXx(3n, 3n),
    pxorXx(4n, 4n),
    pxorXx(5n, 5n),
    pxorXx(6n, 6n),
    pxorXx(7n, 7n),
    pxorXx(8n, 8n),
    pxorXx(9n, 9n),
    pxorXx(10n, 10n),
    pxorXx(11n, 11n),
    pxorXx(12n, 12n),
    pxorXx(13n, 13n),
    pxorXx(14n, 14n),
    label(".Lm4b_shani_ret"),
    ret()
  );
}

/** Emit M4b x86-64 CRC32C and SHA-NI trampolines together (kept for callers that need both). */
export function xaAirM4bTrampShaniIr(acc: unknown): unknown {
  return xaAirM4bTrampShaniOnlyIr(xaRtCrc32cHwOnto(acc));
}

/** Emit only `rt_clone_thread` (Linux `clone`), omitting `rt_sb_longjmp` and `rt_jit_invoke_tramp`. */
export function xaAirM4bTrampCloneOnlyIr(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_clone_thread"),
    andRi(2n, -16n),
    subRi(2n, 32n),
    movMr(2n, 0n, 7n),
    movMr(2n, 8n, 6n),
    movMr(2n, 16n, 1n),
    movRi(0n, 0n),
    movMr(2n, 24n, 0n),
    movRi(7n, 331520n),
    movRr(6n, 2n),
    movRi(2n, 0n),
    movRi(10n, 0n),
    movRi(8n, 0n),
    movRi(0n, 56n),
    syscall(),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_ct_parent"),
    movRm(14n, 4n, 0n),
    movRm(15n, 4n, 8n),
    movRm(3n, 4n, 16n),
    addRi(4n, 32n),
    movRi(7n, 4097n),
    movRr(6n, 3n),
    movRi(0n, 158n),
    syscall(),
    cmpRi(0n, 0n),
    jcc("l", ".Lm4b_ct_fail"),
    movGsr(0n, 3n),
    movRi(5n, 0n),
    movRgs(12n, 16n),
    movRgs(13n, 24n),
    movRgs(0n, 504n),
    cmpRi(0n, 0n),
    jcc("ne", ".Lm4b_ct_slok"),
    movRr(0n, 4n),
    subRi(0n, 262144n),
    movGsr(504n, 0n),
    label(".Lm4b_ct_slok"),
    movRr(0n, 14n),
    movRr(7n, 15n),
    movRi(3n, 7n),
    movRi(14n, 7n),
    movRi(15n, 7n),
    callR(0n),
    xorRr(7n, 7n),
    movRi(0n, 60n),
    syscall(),
    label(".Lm4b_ct_fail"),
    movRi(7n, 1n),
    movRi(0n, 60n),
    syscall(),
    label(".Lm4b_ct_parent"),
    ret()
  );
}

/** Emit compact non-JIT `rt_sb_longjmp` and raw-mode `rt_jit_invoke_tramp` (24 B; denies sandbox modes != 0). */
export function xaAirM4bTrampSbljRawIr(acc: unknown, tcR15P: unknown): unknown {
  const a1 = (
    al_truthy(tcR15P)
      ? xaAsm(
        acc,
        label("rt_sb_longjmp"),
        movRr(0n, 7n),
        movRgs(5n, 344n),
        movRgs(4n, 352n),
        movRgs(3n, 376n),
        movRgs(14n, 384n),
        movRgs(11n, 360n),
        jmpR(11n)
      )
      : xaAsm(
        acc,
        label("rt_sb_longjmp"),
        movRr(0n, 7n),
        movRgs(5n, 344n),
        movRgs(4n, 352n),
        movRgs(3n, 376n),
        movRgs(14n, 384n),
        movRgs(15n, 392n),
        movRgs(11n, 360n),
        jmpR(11n)
      )
  );
  return xaAsm(
    a1,
    label("rt_jit_invoke_tramp"),
    cmpRi(1n, 0n),
    jcc("ne", ".Lm4b_jit_raw_deny"),
    movRi(0n, 0n),
    movGsr(200n, 0n),
    movRr(11n, 7n),
    jmp(".Lm4b_cclo_unpack"),
    label(".Lm4b_jit_raw_deny"),
    movRi(0n, 7n),
    ret()
  );
}

/** Emit shaken x86-64 concurrency/sandbox trampolines for object builds (`--out-obj`). */
export function xaAirM4bTrampParSbIrShaken(acc: unknown, tcR15P: unknown, androidP: unknown, cloneP: unknown, sbljP: unknown, fullSbP: unknown): unknown {
  if (al_truthy(fullSbP)) {
    return xaAirM4bTrampParSbIrTd(acc, tcR15P, androidP);
  } else {
    const a1 = ((!al_truthy(cloneP)) ? acc : (al_truthy(tcR15P) ? xaAsm(acc, label("rt_clone_thread"), movRi(0n, -38n), ret()) : xaAirM4bTrampCloneOnlyIr(acc)));
    if (al_truthy(sbljP)) {
      return xaAirM4bTrampSbljRawIr(a1, tcR15P);
    } else {
      return a1;
    }
  }
}

/**
 * Assemble the x86-64 static ELF startup and trampoline prefix according to bitmask `mask`:
 * 1=cli-main, 2=gc_entry, 4=try/unwind, 8=clone_thread, 16=full-sb-jit, 32=tail_guard, 64=call_clo_vec, 128=dashdash, 256=sblj+raw-jit, 512=crc32c.
 */
export function xaAirM4bTrampolineIrMask(mask: unknown): unknown {
  const cliMainP = al_bool((!((mask & 1n) === 0n)));
  const gcP = al_bool((!((mask & 2n) === 0n)));
  const tryP = al_bool((!((mask & 4n) === 0n)));
  const cloneP = al_bool((!((mask & 8n) === 0n)));
  const fullSbP = al_bool((!((mask & 16n) === 0n)));
  const tguardP = al_bool((!((mask & 32n) === 0n)));
  const cvecP = al_bool((!((mask & 64n) === 0n)));
  const ddP = al_bool((!((mask & 128n) === 0n)));
  const sbljP = al_bool((!((mask & 256n) === 0n)));
  const crcP = al_bool((!((mask & 512n) === 0n)));
  const catchP = al_bool((!((mask & 1024n) === 0n)));
  const wrP = al_bool((!((mask & 2048n) === 0n)));
  const sse41P = al_bool((!((mask & 4096n) === 0n)));
  const a0 = xaAirM4bTrampStartPrefixIrOpts(ddP, sse41P, null);
  const a1 = xaAsm(a0, jcc("e", (al_truthy(cliMainP) ? ".Lm4b_exit0" : ".Lm4b_nocli")));
  const a2 = xaAirM4bTrampStartCustomIr(a1);
  const a3 = (al_truthy(cliMainP) ? a2 : xaAirM4bTrampStartGenericIr(a2));
  const a4 = xaAirM4bTrampCliHelpersIrOpts(ddP, sse41P, xaAirM4bTrampStartExitIr(a3));
  const a5 = (al_truthy(cliMainP) ? a4 : xaAirM4bTrampCliCallIr(a4));
  const a6 = xaAirM4bTrampCloIrShaken(a5, null, gcP, tguardP, cvecP, wrP);
  const a7 = (al_truthy(tryP) ? xaAirM4bTrampTryUnwindIr(a6) : (al_truthy(catchP) ? xaAirM4bTrampCatchOnlyIrTd(a6, null) : a6));
  const a8 = (al_truthy(fullSbP) ? xaAirM4bTrampParSbIr(a7) : (() => {
    const b0 = (al_truthy(cloneP) ? xaAirM4bTrampCloneOnlyIr(a7) : a7);
    if (al_truthy(sbljP)) {
      return xaAirM4bTrampSbljRawIr(b0, null);
    } else {
      return b0;
    }
  })());
  const a9 = (al_truthy(crcP) ? xaRtCrc32cHwOnto(a8) : xaRtCrc32cDetectOnto(a8));
  return reverse(a9);
}

/** Assemble the startup path, leaving out the generic dispatcher only for a proven custom CLI export. */
export function xaAirM4bTrampolineIrOpts(cliMainP: unknown): unknown {
  return xaAirM4bTrampolineIrMask((al_truthy(cliMainP) ? 7167n : 7166n));
}

/** General-purpose trampoline layout used by JIT hosts and by template/self-test tooling. */
export function xaAirM4bTrampolineIr(): unknown {
  return xaAirM4bTrampolineIrOpts(null);
}

/** Concatenate a list of raw byte integers into a binary string for `(ascii ...)`. */
// local
function xaRtBmi2Bytes(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xaRtBmi2Bytes(tail(bs), cons(bytesByte(head(bs)), acc));
  }
}

/** Environment key whose value `1` makes `rt_ffi_bmi2_probe` pick the portable LEB128/ZigZag path (14 bytes). */
export function xaRtBmi2EnvKey(): unknown {
  return "ALIEN_NO_BMI2=";
}

/**
 * Little-endian 32-bit word of env-key bytes `i..i+3`, so the probe's stack copy of the key always spells it
 * (hand-typed immediates once stored "ALIEN_NO?BMI2=" and silently ignored ALIEN_NO_BMI2=1).
 */
// local
function xaRtBmi2KeyLe32(i: unknown): unknown {
  const k = xaRtBmi2EnvKey();
  return (al_at(k, i) | (al_wrap((al_at(k, al_wrap((i + 1n))) << 8n)) | (al_wrap((al_at(k, al_wrap((i + 2n))) << 16n)) | al_wrap((al_at(k, al_wrap((i + 3n))) << 24n)))));
}

/** Emit `rt_ffi_bmi2_probe(rdi=dummy) -> rax` (1=BMI1+BMI2 available, 2=portable fallback). */
// local
function xaRtFfiBmi2ProbeOnto(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_ffi_bmi2_probe"),
    movRrip(8n, "rt_cli_envp"),
    cmpRi(8n, 0n),
    jcc("e", ".Lbmi2_cpuid"),
    subRi(4n, 24n),
    movRi(0n, xaRtBmi2KeyLe32(0n)),
    movMr32(4n, 0n, 0n),
    movRi(0n, xaRtBmi2KeyLe32(4n)),
    movMr32(4n, 4n, 0n),
    movRi(0n, xaRtBmi2KeyLe32(8n)),
    movMr32(4n, 8n, 0n),
    movRi(0n, al_at(xaRtBmi2EnvKey(), 12n)),
    movMr8(4n, 12n, 0n),
    movRi(0n, al_at(xaRtBmi2EnvKey(), 13n)),
    movMr8(4n, 13n, 0n),
    label(".Lbmi2_env_lp"),
    movRm(9n, 8n, 0n),
    cmpRi(9n, 0n),
    jcc("e", ".Lbmi2_env_none"),
    addRi(8n, 8n),
    movRr(10n, 4n),
    movRi(11n, 14n),
    label(".Lbmi2_env_cmp"),
    cmpRi(11n, 0n),
    jcc("e", ".Lbmi2_env_hit"),
    movzxRm8(0n, 9n, 0n),
    movzxRm8(2n, 10n, 0n),
    cmpRr(0n, 2n),
    jcc("ne", ".Lbmi2_env_lp"),
    addRi(9n, 1n),
    addRi(10n, 1n),
    subRi(11n, 1n),
    jmp(".Lbmi2_env_cmp"),
    label(".Lbmi2_env_hit"),
    movzxRm8(0n, 9n, 0n),
    cmpRi(0n, 49n),
    jcc("ne", ".Lbmi2_env_lp"),
    movzxRm8(0n, 9n, 1n),
    cmpRi(0n, 0n),
    jcc("ne", ".Lbmi2_env_lp"),
    addRi(4n, 24n),
    movRi(0n, 2n),
    ret(),
    label(".Lbmi2_env_none"),
    addRi(4n, 24n),
    label(".Lbmi2_cpuid"),
    push(3n),
    movRi(0n, 0n),
    cpuid(),
    cmpRi(0n, 7n),
    jcc("b", ".Lbmi2_no"),
    movRi(0n, 7n),
    xorRr(1n, 1n),
    cpuid(),
    andRi(3n, 264n),
    cmpRi(3n, 264n),
    jcc("ne", ".Lbmi2_no"),
    pop(3n),
    movRi(0n, 1n),
    ret(),
    label(".Lbmi2_no"),
    pop(3n),
    movRi(0n, 2n),
    ret()
  );
}

/** Emit `rt_ffi_leb128_dec_bmi2` part A: frameless 1-byte single fast path + bulk ZigZag array PEXT loop. */
// local
function xaRtFfiBmi2DecArrOnto(acc: unknown): unknown {
  const pextRaxR11 = xaRtBmi2Bytes([196n, 194n, 250n, 245n, 195n], null);
  const pextRaxRbx = xaRtBmi2Bytes([196n, 226n, 250n, 245n, 195n], null);
  return xaAsm(
    acc,
    label("rt_ffi_leb128_dec_bmi2"),
    cmpRi(8n, 0n),
    jcc("ge", ".Lbd_multi"),
    cmpRr(6n, 2n),
    jcc("ae", ".Lbd_err0"),
    movzxRx8(0n, 7n, 6n),
    cmpRi(0n, 128n),
    jcc("ae", ".Lbd_multi"),
    cmpRi(8n, -1n),
    jcc("e", ".Lbd_1b_raw"),
    movRr(10n, 0n),
    shrRi(0n, 1n),
    andRi(10n, 1n),
    negR(10n),
    xorRr(0n, 10n),
    label(".Lbd_1b_raw"),
    movMr(1n, 0n, 0n),
    leaRm(0n, 6n, 1n),
    shlRi(0n, 3n),
    ret(),
    label(".Lbd_err0"),
    movRi(0n, -8n),
    ret(),
    label(".Lbd_multi"),
    push(3n),
    push(12n),
    movRr(12n, 1n),
    addRr(2n, 7n),
    addRr(6n, 7n),
    cmpRi(8n, 0n),
    jcc("e", ".Lbd_done"),
    movRi(9n, -9187201950435737472n),
    movRi(3n, 9187201950435737471n),
    cmpRi(8n, 0n),
    jcc("l", ".Lbd_one"),
    label(".Lbd_arr_lp"),
    movRr(0n, 2n),
    subRr(0n, 6n),
    cmpRi(0n, 10n),
    jcc("b", ".Lbd_arr_tail"),
    movRm(0n, 6n, 0n),
    movRr(10n, 0n),
    notR(10n),
    andRr(10n, 9n),
    jcc("e", ".Lbd_arr_910"),
    leaRm(11n, 10n, -1n),
    xorRr(11n, 10n),
    andRr(11n, 3n),
    ascii(pextRaxR11),
    bsfRr(10n, 10n),
    addRi(10n, 1n),
    shrRi(10n, 3n),
    addRr(6n, 10n),
    label(".Lbd_arr_zz"),
    movRr(11n, 0n),
    shrRi(0n, 1n),
    andRi(11n, 1n),
    negR(11n),
    xorRr(0n, 11n),
    movMr(12n, 0n, 0n),
    addRi(12n, 8n),
    subRi(8n, 1n),
    jcc("ne", ".Lbd_arr_lp"),
    jmp(".Lbd_done"),
    label(".Lbd_arr_910"),
    ascii(pextRaxRbx),
    movzxRm8(10n, 6n, 8n),
    cmpRi(10n, 128n),
    jcc("ae", ".Lbd_arr_10"),
    shlRi(10n, 56n),
    orRr(0n, 10n),
    addRi(6n, 9n),
    jmp(".Lbd_arr_zz"),
    label(".Lbd_arr_10"),
    andRi(10n, 127n),
    shlRi(10n, 56n),
    orRr(0n, 10n),
    movzxRm8(11n, 6n, 9n),
    cmpRi(11n, 1n),
    jcc("a", ".Lbd_err"),
    shlRi(11n, 63n),
    orRr(0n, 11n),
    addRi(6n, 10n),
    jmp(".Lbd_arr_zz"),
    label(".Lbd_arr_tail"),
    xorRr(0n, 0n),
    xorRr(1n, 1n),
    label(".Lbd_at_b"),
    cmpRr(6n, 2n),
    jcc("ae", ".Lbd_err"),
    movzxRm8(10n, 6n, 0n),
    addRi(6n, 1n),
    cmpRi(1n, 63n),
    jcc("e", ".Lbd_at_b9"),
    movRr(11n, 10n),
    andRi(11n, 127n),
    shlRcl(11n),
    orRr(0n, 11n),
    cmpRi(10n, 128n),
    jcc("b", ".Lbd_at_st"),
    addRi(1n, 7n),
    jmp(".Lbd_at_b"),
    label(".Lbd_at_b9"),
    cmpRi(10n, 1n),
    jcc("a", ".Lbd_err"),
    shlRi(10n, 63n),
    orRr(0n, 10n),
    label(".Lbd_at_st"),
    movRr(11n, 0n),
    shrRi(0n, 1n),
    andRi(11n, 1n),
    negR(11n),
    xorRr(0n, 11n),
    movMr(12n, 0n, 0n),
    addRi(12n, 8n),
    subRi(8n, 1n),
    jcc("ne", ".Lbd_arr_tail"),
    jmp(".Lbd_done")
  );
}

/** Emit `rt_ffi_leb128_dec_bmi2` part B: multi-byte single scalar PEXT decoder (-1 unsigned, -2 zigzag) + exit. */
// local
function xaRtFfiBmi2DecOneOnto(acc: unknown): unknown {
  const pextRaxR11 = xaRtBmi2Bytes([196n, 194n, 250n, 245n, 195n], null);
  const pextRaxRbx = xaRtBmi2Bytes([196n, 226n, 250n, 245n, 195n], null);
  return xaAsm(
    acc,
    label(".Lbd_one"),
    movRr(0n, 2n),
    subRr(0n, 6n),
    cmpRi(0n, 10n),
    jcc("b", ".Lbd_one_tail"),
    movRm(0n, 6n, 0n),
    movRr(10n, 0n),
    notR(10n),
    andRr(10n, 9n),
    jcc("e", ".Lbd_one_910"),
    leaRm(11n, 10n, -1n),
    xorRr(11n, 10n),
    andRr(11n, 3n),
    ascii(pextRaxR11),
    bsfRr(10n, 10n),
    addRi(10n, 1n),
    shrRi(10n, 3n),
    addRr(6n, 10n),
    jmp(".Lbd_one_st"),
    label(".Lbd_one_910"),
    ascii(pextRaxRbx),
    movzxRm8(10n, 6n, 8n),
    cmpRi(10n, 128n),
    jcc("ae", ".Lbd_one_10"),
    shlRi(10n, 56n),
    orRr(0n, 10n),
    addRi(6n, 9n),
    jmp(".Lbd_one_st"),
    label(".Lbd_one_10"),
    andRi(10n, 127n),
    shlRi(10n, 56n),
    orRr(0n, 10n),
    movzxRm8(11n, 6n, 9n),
    cmpRi(11n, 1n),
    jcc("a", ".Lbd_err"),
    shlRi(11n, 63n),
    orRr(0n, 11n),
    addRi(6n, 10n),
    jmp(".Lbd_one_st"),
    label(".Lbd_one_tail"),
    xorRr(0n, 0n),
    xorRr(1n, 1n),
    label(".Lbd_ot_b"),
    cmpRr(6n, 2n),
    jcc("ae", ".Lbd_err"),
    movzxRm8(10n, 6n, 0n),
    addRi(6n, 1n),
    cmpRi(1n, 63n),
    jcc("e", ".Lbd_ot_b9"),
    movRr(11n, 10n),
    andRi(11n, 127n),
    shlRcl(11n),
    orRr(0n, 11n),
    cmpRi(10n, 128n),
    jcc("b", ".Lbd_one_st"),
    addRi(1n, 7n),
    jmp(".Lbd_ot_b"),
    label(".Lbd_ot_b9"),
    cmpRi(10n, 1n),
    jcc("a", ".Lbd_err"),
    shlRi(10n, 63n),
    orRr(0n, 10n),
    label(".Lbd_one_st"),
    cmpRi(8n, -1n),
    jcc("e", ".Lbd_one_raw"),
    movRr(11n, 0n),
    shrRi(0n, 1n),
    andRi(11n, 1n),
    negR(11n),
    xorRr(0n, 11n),
    label(".Lbd_one_raw"),
    movMr(12n, 0n, 0n),
    label(".Lbd_done"),
    movRr(0n, 6n),
    subRr(0n, 7n),
    shlRi(0n, 3n),
    pop(12n),
    pop(3n),
    ret(),
    label(".Lbd_err"),
    movRi(0n, -8n),
    pop(12n),
    pop(3n),
    ret()
  );
}

/** Emit `rt_ffi_leb128_enc_bmi2` part A: zero-push frameless array & 1-byte single encoder (atomic on cap full). */
// local
function xaRtFfiBmi2EncArrOnto(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_ffi_leb128_enc_bmi2"),
    cmpRi(6n, 0n),
    jcc("ge", ".Lbe_arr_entry"),
    cmpRr(1n, 8n),
    jcc("ae", ".Lbe_err0"),
    movRr(0n, 7n),
    cmpRi(6n, -1n),
    jcc("e", ".Lbe_1b_chk"),
    movRr(10n, 0n),
    shlRi(0n, 1n),
    sarRi(10n, 63n),
    xorRr(0n, 10n),
    label(".Lbe_1b_chk"),
    cmpRi(0n, 128n),
    jcc("ae", ".Lbe_one_mb"),
    movXr8(2n, 1n, 0n),
    leaRm(0n, 1n, 1n),
    shlRi(0n, 3n),
    ret(),
    label(".Lbe_err0"),
    movRi(0n, -8n),
    ret(),
    label(".Lbe_arr_entry"),
    movRr(11n, 2n),
    addRr(11n, 1n),
    addRr(8n, 2n),
    cmpRi(6n, 0n),
    jcc("e", ".Lbe_done"),
    label(".Lbe_arr_lp"),
    movRr(0n, 8n),
    subRr(0n, 11n),
    cmpRi(0n, 10n),
    jcc("b", ".Lbe_arr_tail"),
    movRm(0n, 7n, 0n),
    addRi(7n, 8n),
    movRr(1n, 0n),
    shlRi(0n, 1n),
    sarRi(1n, 63n),
    xorRr(0n, 1n),
    cmpRi(0n, 128n),
    jcc("ae", ".Lbe_arr_mb"),
    movMr8(11n, 0n, 0n),
    addRi(11n, 1n),
    subRi(6n, 1n),
    jcc("ne", ".Lbe_arr_lp"),
    jmp(".Lbe_done"),
    label(".Lbe_arr_mb"),
    movRr(1n, 0n),
    orRi(1n, 128n),
    movMr8(11n, 0n, 1n),
    shrRi(0n, 7n),
    addRi(11n, 1n),
    cmpRi(0n, 128n),
    jcc("ae", ".Lbe_arr_mb"),
    movMr8(11n, 0n, 0n),
    addRi(11n, 1n),
    subRi(6n, 1n),
    jcc("ne", ".Lbe_arr_lp"),
    jmp(".Lbe_done"),
    label(".Lbe_arr_tail"),
    movRm(0n, 7n, 0n),
    addRi(7n, 8n),
    movRr(1n, 0n),
    shlRi(0n, 1n),
    sarRi(1n, 63n),
    xorRr(0n, 1n),
    movRr(9n, 0n),
    movRi(10n, 1n),
    label(".Lbe_at_cnt"),
    cmpRi(9n, 128n),
    jcc("b", ".Lbe_at_chk"),
    shrRi(9n, 7n),
    addRi(10n, 1n),
    jmp(".Lbe_at_cnt"),
    label(".Lbe_at_chk"),
    movRr(9n, 8n),
    subRr(9n, 11n),
    cmpRr(9n, 10n),
    jcc("b", ".Lbe_err0"),
    label(".Lbe_at_wr"),
    cmpRi(0n, 128n),
    jcc("b", ".Lbe_at_last"),
    movRr(1n, 0n),
    orRi(1n, 128n),
    movMr8(11n, 0n, 1n),
    shrRi(0n, 7n),
    addRi(11n, 1n),
    jmp(".Lbe_at_wr"),
    label(".Lbe_at_last"),
    movMr8(11n, 0n, 0n),
    addRi(11n, 1n),
    subRi(6n, 1n),
    jcc("ne", ".Lbe_arr_tail"),
    jmp(".Lbe_done")
  );
}

/** Emit `rt_ffi_leb128_enc_bmi2` part B: zero-push multi-byte single scalar encoder (atomic on cap full). */
// local
function xaRtFfiBmi2EncOneOnto(acc: unknown): unknown {
  return xaAsm(
    acc,
    label(".Lbe_one_mb"),
    movRr(11n, 2n),
    addRr(11n, 1n),
    addRr(8n, 2n),
    movRr(9n, 8n),
    subRr(9n, 11n),
    cmpRi(9n, 10n),
    jcc("b", ".Lbe_one_tail"),
    label(".Lbe_one_lp"),
    movRr(1n, 0n),
    orRi(1n, 128n),
    movMr8(11n, 0n, 1n),
    shrRi(0n, 7n),
    addRi(11n, 1n),
    cmpRi(0n, 128n),
    jcc("ae", ".Lbe_one_lp"),
    movMr8(11n, 0n, 0n),
    addRi(11n, 1n),
    label(".Lbe_done"),
    movRr(0n, 11n),
    subRr(0n, 2n),
    shlRi(0n, 3n),
    ret(),
    label(".Lbe_one_tail"),
    movRr(9n, 0n),
    movRi(10n, 1n),
    label(".Lbe_ot_cnt"),
    cmpRi(9n, 128n),
    jcc("b", ".Lbe_ot_chk"),
    shrRi(9n, 7n),
    addRi(10n, 1n),
    jmp(".Lbe_ot_cnt"),
    label(".Lbe_ot_chk"),
    movRr(9n, 8n),
    subRr(9n, 11n),
    cmpRr(9n, 10n),
    jcc("b", ".Lbe_err0"),
    jmp(".Lbe_one_lp")
  );
}

/** True when any LEB128/ZigZag FFI runtime routine is in the shaken runtime routine set `rt-names`. */
export function xaRtFfiBmi2NeededP(rtNames: unknown): unknown {
  return (
    al_bool((!(xaSbHasP("rt_ffi_read_leb128_core", rtNames) === null))) ||
    (
      al_bool((!(xaSbHasP("rt_ffi_read_zigzag_arr_core", rtNames) === null))) ||
      (
        al_bool((!(xaSbHasP("rt_ffi_write_leb128_core", rtNames) === null))) ||
        al_bool((!(xaSbHasP("rt_ffi_write_zigzag_arr_core", rtNames) === null)))
      )
    )
  );
}

/** True when any LEB128/ZigZag FFI runtime routine appears in AIR-L function list `fns`. */
export function xaRtFfiBmi2NeededPFns(fns: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else {
    const nm = al_str(xaAirFnName(head(fns)));
    if ((al_equal(nm, "rt_ffi_read_leb128_core") ||
      al_equal(nm, "rt_ffi_read_zigzag_arr_core") ||
      al_equal(nm, "rt_ffi_write_leb128_core") ||
      al_equal(nm, "rt_ffi_write_zigzag_arr_core"))) {
      return true;
    } else {
      return xaRtFfiBmi2NeededPFns(tail(fns));
    }
  }
}

/** Append the x86-64 BMI2 LEB128/ZigZag hardware leaf suite onto `base` if `rt-mod` includes any LEB128 core routine. */
export function xaRtFfiBmi2MaybeAppend(base: unknown, rtMod: unknown): unknown {
  if (al_truthy(xaRtFfiBmi2NeededPFns(xaAirModFuncs(rtMod)))) {
    return xaAppendFast(base, xaRtFfiBmi2X64Ir());
  } else {
    return base;
  }
}

/** Emit the x86-64 BMI1/BMI2 LEB128/ZigZag hardware leaf suite as an xa-asm IR list. */
export function xaRtFfiBmi2X64Ir(): unknown {
  return reverse(
    (() => {
      const __th_1 = null;
      const __th_2 = xaRtFfiBmi2ProbeOnto(__th_1);
      const __th_3 = xaRtFfiBmi2DecArrOnto(__th_2);
      const __th_4 = xaRtFfiBmi2DecOneOnto(__th_3);
      const __th_5 = xaRtFfiBmi2EncArrOnto(__th_4);
      return xaRtFfiBmi2EncOneOnto(__th_5);
    })()
  );
}

/**
 * Skip a feature's set-to-one block if the environment contains an exact override string.
 * Keep r8 (maximum CPUID leaf) and r9 (CPUID.1 ECX) live across the scan.
 */
// local
function xaAirM4bTrampFpxOverride(word: unknown, prefix: unknown, disabled: unknown, acc: unknown): unknown {
  const lp = (prefix + "_next");
  const cmp = (prefix + "_cmp");
  const done = (prefix + "_done");
  return xaAsm(
    acc,
    movRrip(11n, "rt_cli_envp"),
    cmpRi(11n, 0n),
    jcc("e", done),
    label(lp),
    movRm(1n, 11n, 0n),
    addRi(11n, 8n),
    cmpRi(1n, 0n),
    jcc("e", done),
    leaRip(10n, word),
    label(cmp),
    movzxRm8(0n, 1n, 0n),
    movzxRm8(2n, 10n, 0n),
    cmpRr(0n, 2n),
    jcc("ne", lp),
    cmpRi(0n, 0n),
    jcc("e", disabled),
    addRi(1n, 1n),
    addRi(10n, 1n),
    jmp(cmp),
    label(done)
  );
}

/** Detect F16C independently of AVX2 or FMA, including operating system support for XMM/YMM state. */
// local
function xaAirM4bTrampDetectF16c(acc: unknown): unknown {
  const a = xaAsm(
    acc,
    movRr(10n, 9n),
    andRi(10n, 939524096n),
    cmpRi(10n, 939524096n),
    jcc("ne", ".Lm4b_cpu_chk_avx2"),
    xorRr(1n, 1n),
    xgetbv(),
    andRi(0n, 6n),
    cmpRi(0n, 6n),
    jcc("ne", ".Lm4b_cpu_chk_avx2")
  );
  const b = xaAirM4bTrampFpxOverride("m4b_env_force_no_f16c", ".Lm4b_no_f16c", ".Lm4b_cpu_chk_avx2", a);
  return xaAsm(b, movRi(0n, 1n), movRipr("rt_has_f16c", 0n), label(".Lm4b_cpu_chk_avx2"));
}

/**
 * Env key that the emitted `rt_ffi_bmi2_probe` IR stores at `[rsp+0..)` before scanning envp, rebuilt from each
 * `mov-ri rax, imm` and the contiguous 4- or 1-byte rax store after it (self-test guard), or nil when not contiguous.
 */
export function xaRtBmi2ProbeKey(ir: unknown, imm: unknown, acc: unknown, n: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else {
    const ins = head(ir);
    const op = head(ins);
    if (((op === 0n) && al_equal(nth(1n, ins), ".Lbmi2_env_lp"))) {
      return bytesConcat(reverse(acc));
    } else if (((op === 4n) && (nth(1n, ins) === 0n))) {
      return xaRtBmi2ProbeKey(tail(ir), nth(2n, ins), acc, n);
    } else if (((op === 136n) && (nth(1n, ins) === 4n) && (nth(2n, ins) === n) && (nth(3n, ins) === 0n))) {
      return xaRtBmi2ProbeKey(tail(ir), imm, cons(
        bytesByte(((imm >> 24n) & 255n)),
        cons(
          bytesByte(((imm >> 16n) & 255n)),
          cons(bytesByte(((imm >> 8n) & 255n)), cons(bytesByte((imm & 255n)), acc))
        )
      ), al_wrap((n + 4n)));
    } else if (((op === 39n) && (nth(1n, ins) === 4n) && (nth(2n, ins) === n) && (nth(3n, ins) === 0n))) {
      return xaRtBmi2ProbeKey(tail(ir), imm, cons(bytesByte((imm & 255n)), acc), al_wrap((n + 1n)));
    } else {
      return xaRtBmi2ProbeKey(tail(ir), imm, acc, n);
    }
  }
}

/** Report whether target descriptor `td` enables the x86-64 Linux ELF zero-copy `c-str` leaf entry (`gs:` only). */
export function xaFfiCstrLeafTargetP(td: unknown): unknown {
  return (
    (td === null)
      ? true
      : (al_truthy(xaTgtX64P(td)) ? al_bool((!al_truthy(xaTgtTcR15P(td)))) : null)
  );
}

/** Report whether `ret-ty` is a scalar C return type supported by the zero-copy `c-str` leaf wrapper. */
export function xaFfiCstrRetOkP(retTy: unknown): unknown {
  return xaBeX64LeafInP(retTy, ["i64", "int", "u64", "c-ptr", "i32", "u32", "bool", "void"]);
}

/** Report whether `ret-ty` requires the AIR-L closure to prove a tagged fixnum return value. */
export function xaFfiCstrRetFixP(retTy: unknown): unknown {
  return xaBeX64LeafInP(retTy, ["i64", "int", "u64", "c-ptr", "i32", "u32"]);
}

/** Check `export-c` signature eligibility: 1..6 SysV GPR params with at least one `c-str` and a supported scalar return. */
export function xaFfiCstrSigOkP(params: unknown, retTy: unknown, n: unknown, hasCstr: unknown): unknown {
  if ((params === null)) {
    return (al_truthy(hasCstr) ? xaFfiCstrRetOkP(retTy) : null);
  } else {
    const fty = xaBeX64ParamFty(head(params));
    if ((n >= 6n)) {
      return null;
    } else if (al_equal(fty, "c-str")) {
      return xaFfiCstrSigOkP(tail(params), retTy, al_wrap((n + 1n)), true);
    } else if ((al_truthy(xaBeX64LeafIntFtyP(fty)) || al_equal(fty, "bool"))) {
      return xaFfiCstrSigOkP(tail(params), retTy, al_wrap((n + 1n)), hasCstr);
    } else {
      return null;
    }
  }
}

/** Return SysV GPR numbers holding `c-str` parameters at root entry. */
// local
function xaFfiCstrCstrRegs(params: unknown, gi: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    return xaFfiCstrCstrRegs(tail(params), al_wrap((gi + 1n)), (
      al_equal(xaBeX64ParamFty(head(params)), "c-str")
        ? cons(nth(gi, [7n, 6n, 2n, 1n, 8n, 9n]), acc)
        : acc
    ));
  }
}

/** Count `c-str` parameters in `params`. */
// local
function xaFfiCstrCntCstr(params: unknown, n: unknown): unknown {
  if ((params === null)) {
    return n;
  } else {
    return xaFfiCstrCntCstr(tail(params), (al_equal(xaBeX64ParamFty(head(params)), "c-str") ? al_wrap((n + 1n)) : n));
  }
}

/** Compute wrapper stack frame size `W >= raw` with `W % 16 == 8` (24 bytes for single `c-str` arg). */
// local
function xaFfiCstrFrameSize(ng: unknown, nc: unknown): unknown {
  if (((ng === 1n) && (nc === 1n))) {
    return 24n;
  } else {
    const raw = al_wrap((al_wrap((ng * 8n)) + al_wrap((nc * 24n))));
    const rem = (raw & 15n);
    if ((rem <= 8n)) {
      return al_wrap((al_wrap((raw - rem)) + 8n));
    } else {
      return al_wrap((al_wrap((raw - rem)) + 24n));
    }
  }
}

/** Emit NULL checks (`test r, r; je l-slow`) for every `c-str` parameter register onto reversed `acc`. */
// local
function xaFfiCstrNullChks(params: unknown, gi: unknown, lSlow: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const fty = xaBeX64ParamFty(head(params));
    const reg = nth(gi, [7n, 6n, 2n, 1n, 8n, 9n]);
    return xaFfiCstrNullChks(tail(params), al_wrap((gi + 1n)), lSlow, (al_equal(fty, "c-str") ? cons([5n, "e", lSlow], cons([28n, reg, reg], acc)) : acc));
  }
}

/** Save all original SysV C GPR arguments to `[rsp + i*8]` (or `[rsp + 16]` for the single `c-str` fast frame). */
// local
function xaFfiCstrSaveArgs(ng: unknown, nc: unknown, i: unknown, acc: unknown): unknown {
  if (((ng === 1n) && (nc === 1n))) {
    return cons([3n, 4n, 16n, 7n], acc);
  } else if ((i >= ng)) {
    return acc;
  } else {
    return xaFfiCstrSaveArgs(ng, nc, al_wrap((i + 1n)), cons([3n, 4n, al_wrap((i * 8n)), nth(i, [7n, 6n, 2n, 1n, 8n, 9n])], acc));
  }
}

/** Restore all original SysV C GPR arguments from the wrapper frame onto reversed `acc`. */
// local
function xaFfiCstrRestoreArgs(ng: unknown, nc: unknown, i: unknown, acc: unknown): unknown {
  if (((ng === 1n) && (nc === 1n))) {
    return cons([2n, 7n, 4n, 16n], acc);
  } else if ((i >= ng)) {
    return acc;
  } else {
    return xaFfiCstrRestoreArgs(ng, nc, al_wrap((i + 1n)), cons([2n, nth(i, [7n, 6n, 2n, 1n, 8n, 9n]), 4n, al_wrap((i * 8n))], acc));
  }
}

/** Emit `rt_lib_cstr_len` + 24-byte stack descriptor stores for each `c-str` parameter onto reversed `acc`. */
// local
function xaFfiCstrEmitDescs(params: unknown, gi: unknown, ng: unknown, nc: unknown, doff: unknown, lBail: unknown, firstP: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else if ((!(al_equal(xaBeX64ParamFty(head(params)), "c-str")))) {
    return xaFfiCstrEmitDescs(tail(params), al_wrap((gi + 1n)), ng, nc, doff, lBail, firstP, acc);
  } else {
    const oneCstr = (al_bool((ng === 1n)) && al_bool((nc === 1n)));
    const a0 = ((al_truthy(firstP) && (gi === 0n)) ? acc : cons([2n, 7n, 4n, al_wrap((gi * 8n))], acc));
    const a1 = (() => {
      const __th_1 = a0;
      const __th_2 = cons([9n, "rt_lib_cstr_len"], __th_1);
      const __th_3 = cons([28n, 0n, 0n], __th_2);
      const __th_4 = cons([5n, "s", lBail], __th_3);
      const __th_5 = cons([142n, 4n, doff, -1n], __th_4);
      return cons([3n, 4n, al_wrap((doff + 8n)), 0n], __th_5);
    })();
    const a2 = (
      al_truthy(oneCstr)
        ? a1
        : cons([3n, 4n, al_wrap((doff + 16n)), 11n], cons([2n, 11n, 4n, al_wrap((gi * 8n))], a1))
    );
    return xaFfiCstrEmitDescs(tail(params), al_wrap((gi + 1n)), ng, nc, al_wrap((doff + 24n)), lBail, null, a2);
  }
}

/** Load Alien argument registers `rdi..r9` from saved C args and stack borrowed descriptors onto reversed `acc`. */
// local
function xaFfiCstrLoadArgs(params: unknown, gi: unknown, ng: unknown, nc: unknown, doff: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const fty = xaBeX64ParamFty(head(params));
    const reg = nth(gi, [7n, 6n, 2n, 1n, 8n, 9n]);
    if (al_equal(fty, "c-str")) {
      return xaFfiCstrLoadArgs(tail(params), al_wrap((gi + 1n)), ng, nc, al_wrap((doff + 24n)), cons([14n, reg, 4n, al_wrap((doff + 2n))], acc));
    } else if ((al_equal(fty, "i64") || al_equal(fty, "int") || al_equal(fty, "u64") || al_equal(fty, "c-ptr"))) {
      return xaFfiCstrLoadArgs(tail(params), al_wrap((gi + 1n)), ng, nc, doff, cons([34n, reg, 3n], cons([2n, reg, 4n, al_wrap((gi * 8n))], acc)));
    } else if (al_equal(fty, "i32")) {
      return xaFfiCstrLoadArgs(tail(params), al_wrap((gi + 1n)), ng, nc, doff, cons([34n, reg, 3n], cons([145n, 32n, reg, reg], cons([2n, reg, 4n, al_wrap((gi * 8n))], acc))));
    } else if (al_equal(fty, "u32")) {
      return xaFfiCstrLoadArgs(tail(params), al_wrap((gi + 1n)), ng, nc, doff, cons([34n, reg, 3n], cons([56n, reg, reg], cons([2n, reg, 4n, al_wrap((gi * 8n))], acc))));
    } else if (al_equal(fty, "bool")) {
      return xaFfiCstrLoadArgs(tail(params), al_wrap((gi + 1n)), ng, nc, doff, (() => {
        const __th_1 = acc;
        const __th_2 = cons([38n, reg, 4n, al_wrap((gi * 8n))], __th_1);
        const __th_3 = cons([141n, reg], __th_2);
        const __th_4 = cons([28n, reg, reg], __th_3);
        const __th_5 = cons([4n, 11n, 7n], __th_4);
        const __th_6 = cons([16n, 10n, "rt_val_t"], __th_5);
        const __th_7 = cons([76n, "ne", 11n, 10n], __th_6);
        return cons([1n, reg, 11n], __th_7);
      })());
    } else {
      return xaFfiCstrLoadArgs(tail(params), al_wrap((gi + 1n)), ng, nc, doff, acc);
    }
  }
}

/** Emit scalar C return conversion and range-check bailout for `ret-ty` onto reversed `acc`. */
// local
function xaFfiCstrRetConv(retTy: unknown, lBail: unknown, acc: unknown): unknown {
  if ((al_equal(retTy, "i64") || al_equal(retTy, "int"))) {
    return cons([36n, 0n, 3n], acc);
  } else if ((al_equal(retTy, "u64") || al_equal(retTy, "c-ptr"))) {
    return cons([5n, "s", lBail], cons([28n, 0n, 0n], cons([36n, 0n, 3n], acc)));
  } else if (al_equal(retTy, "i32")) {
    const __th_1 = acc;
    const __th_2 = cons([36n, 0n, 3n], __th_1);
    const __th_3 = cons([145n, 32n, 11n, 0n], __th_2);
    const __th_4 = cons([22n, 0n, 11n], __th_3);
    return cons([5n, "ne", lBail], __th_4);
  } else if (al_equal(retTy, "u32")) {
    const __th_1 = acc;
    const __th_2 = cons([36n, 0n, 3n], __th_1);
    const __th_3 = cons([1n, 11n, 0n], __th_2);
    const __th_4 = cons([35n, 11n, 32n], __th_3);
    const __th_5 = cons([28n, 11n, 11n], __th_4);
    return cons([5n, "ne", lBail], __th_5);
  } else if (al_equal(retTy, "bool")) {
    return cons([141n, 0n], cons([140n, "ne", 0n], cons([10n, 0n, 7n], acc)));
  } else {
    return acc;
  }
}

/** Assign unique STB_LOCAL clone symbols `xa_cz_<c-sym>_<k>` so each clone receives its own DWARF FDE. */
// local
function xaFfiCstrClMap(order: unknown, cSym: unknown, k: unknown, m: unknown): unknown {
  if ((order === null)) {
    return m;
  } else {
    return xaFfiCstrClMap(tail(order), cSym, al_wrap((k + 1n)), mapPut(m, head(order), ("xa_cz_" + (cSym + ("_" + al_str(k))))));
  }
}

/** Clone every verified user function in `order`, returning concatenated MIR or nil if any clone fails. */
// local
function xaFfiCstrCloneAll(order: unknown, idx: unknown, clMap: unknown, onlyBor: unknown, rootLbl: unknown, rootCregs: unknown, cSym: unknown, k: unknown, acc: unknown): unknown {
  if ((order === null)) {
    return xaObjFlattenIrsRev(reverse(acc), null);
  } else {
    const hlbl = head(order);
    const hit = (idx.get(hlbl) ?? null);
    const lCl = (clMap.get(hlbl) ?? null);
    const pfx = (".Lcz_b_" + (cSym + ("_" + (al_str(k) + "_"))));
    const cregs = (al_equal(hlbl, rootLbl) ? rootCregs : null);
    const cir = ((hit === null) ? null : xaFfiCstrCloneOne(hlbl, tail(hit), clMap, onlyBor, cregs, lCl, pfx));
    if ((cir === null)) {
      return null;
    } else {
      return xaFfiCstrCloneAll(tail(order), idx, clMap, onlyBor, rootLbl, rootCregs, cSym, al_wrap((k + 1n)), cons(cir, acc));
    }
  }
}

/** Emit inline page-safe 0..32B SSE2 strnlen fast path (3 aligned 16B loads cover 0..32B at any alignment), else call. */
// local
function xaFfiCstrEmitLenFast(lLen0: unknown, lLen1: unknown, lLens: unknown, lDn: unknown, acc: unknown): unknown {
  return xaRevPrepend(
    [
      [1n, 0n, 7n],
      [31n, 0n, -16n],
      [1n, 1n, 7n],
      [31n, 1n, 15n],
      [168n, 0n, 0n],
      [81n, 1n, 0n, 0n],
      [82n, 1n, 0n],
      [84n, 11n, 1n],
      [58n, 11n],
      [28n, 11n, 11n],
      [5n, "ne", lLen0],
      [81n, 1n, 0n, 16n],
      [82n, 1n, 0n],
      [84n, 2n, 1n],
      [28n, 2n, 2n],
      [5n, "ne", lLen1],
      [81n, 1n, 0n, 32n],
      [82n, 1n, 0n],
      [84n, 2n, 1n],
      [28n, 2n, 2n],
      [5n, "e", lLens],
      [189n, 0n, 2n],
      [11n, 0n, 32n],
      [24n, 0n, 1n],
      [0n, lDn],
      [142n, 4n, 0n, -1n],
      [3n, 4n, 8n, 0n]
    ],
    acc
  );
}

/** Emit cold inline-strnlen tails (`l-len0` for chunk 0, `l-len1` for chunk 1, `l-lens` calling `rt_lib_cstr_len`). */
// local
function xaFfiCstrEmitLenTails(lLen0: unknown, lLen1: unknown, lLens: unknown, lDn: unknown, lBail: unknown, acc: unknown): unknown {
  return xaRevPrepend(
    [
      [0n, lLen0],
      [189n, 0n, 11n],
      [7n, lDn],
      [0n, lLen1],
      [189n, 0n, 2n],
      [11n, 0n, 16n],
      [24n, 0n, 1n],
      [7n, lDn],
      [0n, lLens],
      [9n, "rt_lib_cstr_len"],
      [28n, 0n, 0n],
      [5n, "s", lBail],
      [7n, lDn]
    ],
    acc
  );
}

/** Assemble the zero-copy `c-str` leaf-entry trampoline ahead of `slow0`, placing `xa_cz_*` FDEs after `slow0`. */
// local
function xaFfiCstrEmitTramp(cSym: unknown, flbl: unknown, params: unknown, retTy: unknown, onErr: unknown, lCl0: unknown, clones: unknown): unknown {
  const lSlow = (".Ltramp_slow_" + cSym);
  const lBail = (".Lcz_bail_" + cSym);
  const slow0 = xaBeX64EmitExportCTrampSysvV2Err(cSym, flbl, params, retTy, null, onErr);
  const ng = xaListLen(params);
  const nc = xaFfiCstrCntCstr(params, 0n);
  const oneCstr = (al_bool((ng === 1n)) && al_bool((nc === 1n)));
  const w = xaFfiCstrFrameSize(ng, nc);
  const doff0 = (al_truthy(oneCstr) ? 0n : al_wrap((ng * 8n)));
  const lLen0 = (".Lcz_l0_" + cSym);
  const lLen1 = (".Lcz_l1_" + cSym);
  const lLens = (".Lcz_ls_" + cSym);
  const lDn = (".Lcz_ld_" + cSym);
  const g0 = xaRevPrepend(
    [
      [0n, cSym],
      [16n, 11n, "rt_lib_init_state"],
      [33n, 11n, 1n],
      [16n, 10n, "rt_lib_err_active"],
      [25n, 11n, 10n],
      [16n, 10n, "rt_lib_init_errbuf"],
      [31n, 10n, 255n],
      [25n, 11n, 10n]
    ],
    null
  );
  const g1 = xaFfiCstrNullChks(params, 0n, lSlow, cons([5n, "ne", lSlow], xaBeX64LeafChkArgsTd(params, null, g0)));
  const g1b = xaFfiCstrSaveArgs(ng, nc, 0n, cons([12n, 4n, w], g1));
  const g1c = (
    al_truthy(oneCstr)
      ? xaFfiCstrEmitLenFast(lLen0, lLen1, lLens, lDn, g1b)
      : xaFfiCstrEmitDescs(params, 0n, ng, nc, doff0, lBail, true, g1b)
  );
  const g2a = (() => {
    const __th_1 = g1c;
    const __th_2 = xaFfiCstrLoadArgs(params, 0n, ng, nc, doff0, __th_1);
    const __th_3 = cons([9n, lCl0], __th_2);
    const __th_4 = cons([10n, 0n, 15n], __th_3);
    const __th_5 = cons([5n, "e", lBail], __th_4);
    const __th_6 = xaFfiCstrRetConv(retTy, lBail, __th_5);
    const __th_7 = cons([11n, 4n, w], __th_6);
    return cons([21n], __th_7);
  })();
  const g2b = (al_truthy(oneCstr) ? xaFfiCstrEmitLenTails(lLen0, lLen1, lLens, lDn, lBail, g2a) : g2a);
  const g2 = (() => {
    const __th_1 = cons([0n, lBail], g2b);
    const __th_2 = xaFfiCstrRestoreArgs(ng, nc, 0n, __th_1);
    const __th_3 = cons([11n, 4n, w], __th_2);
    return cons([7n, lSlow], __th_3);
  })();
  if (al_equal(head(slow0), [0n, cSym])) {
    return xaRevPrepend(g2, xaAppendFast(cons([0n, lSlow], tail(slow0)), clones));
  } else {
    throw new Error(("xa-ffi-cstr-emit-tramp: general trampoline must start at its C symbol: " + cSym));
  }
}

/** Dispatch x86-64 `--lib` leaf trampoline: scalar/f64 leaf first, falling back to zero-copy borrowed `c-str` leaf. */
export function xaFfiCstrLeafOrScalar(d: unknown, flbl: unknown, fnLblMap: unknown, idx: unknown, td: unknown): unknown {
  const s = xaBeX64LeafTrampTry(d, flbl, idx, td);
  if ((!(s === null))) {
    return s;
  } else {
    return xaFfiCstrLeafTrampTry(d, flbl, fnLblMap, idx, td);
  }
}

/** Try to build a TC-free zero-copy borrowed `c-str` leaf trampoline for export `d`, returning MIR or nil when declined. */
export function xaFfiCstrLeafTrampTry(d: unknown, flbl: unknown, fnLblMap: unknown, idx: unknown, td: unknown): unknown {
  const params = xaFfiExpParams(d);
  const retTy = al_str(xaFfiExpRet(d));
  const cSym = xaFfiExpCSym(d);
  const hit = (idx.get(flbl) ?? null);
  if ((!(al_truthy(xaFfiCstrLeafTargetP(td)) &&
    pairp(hit) &&
    al_truthy(xaFfiCstrSigOkP(params, retTy, 0n, null)) &&
    al_equal(stringDowncase(al_str(xaAirFnName(head(hit)))), stringDowncase(al_str(xaFfiExpAlienFn(d))))))) {
    return null;
  } else {
    const ar = xaFfiCstrAirClosureOk(flbl, params, retTy, fnLblMap, idx);
    if ((ar === null)) {
      return null;
    } else {
      const order = nth(0n, ar);
      const onlyBor = al_bool((!(al_truthy(nth(1n, ar)))));
      const rcalled = nth(2n, ar);
      const clMap = xaFfiCstrClMap(order, cSym, 0n, new Map());
      const cregs = (al_truthy(rcalled) ? null : xaFfiCstrCstrRegs(params, 0n, null));
      const clones = xaFfiCstrCloneAll(order, idx, clMap, onlyBor, flbl, cregs, cSym, 0n, null);
      if ((clones === null)) {
        return null;
      } else {
        return xaFfiCstrEmitTramp(cSym, flbl, params, retTy, xaFfiExpOnError(d), (clMap.get(flbl) ?? null), clones);
      }
    }
  }
}

