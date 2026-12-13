// [Alien pure view (ts) | 67 fns, 0 structs | 0 effectful]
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

/** Update cmod :data slot (index 16) cleanly without forward macro xa-cmod-upd */
export function xaBeA64CmodSetData(mod: unknown, dacc: unknown): unknown {
  const v = tail(tail(tail(mod)));
  return xaCmodWithV(mod, mapPut(v, 13n, dacc));
}

/** Clear hot/cold code accumulators on `cmod` while keeping interned symbols, strings, quotes, and data. */
export function xaBeA64CmodResetCode(mod: unknown): unknown {
  return cons(null, cons(null, tail(tail(mod))));
}

/** Convert x86 assembler data ops (0, 46..51) or AArch64 forms into AArch64 data forms */
export function xaBeA64X86dataToA64Loop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const f = head(xs);
    const op = (pairp(f) ? head(f) : null);
    const nf = (numberp(op) ? (() => {
      switch (op) {
        case 0n:
        {
          return [sym("lbl"), nth(1n, f)];
        }
        case 46n:
        {
          return [sym("u64"), nth(1n, f)];
        }
        case 47n:
        {
          return [sym("addr"), nth(1n, f)];
        }
        case 48n:
        {
          return [sym("bytes"), nth(1n, f)];
        }
        case 49n:
        {
          return [sym("zeros"), nth(1n, f)];
        }
        case 50n:
        {
          return [sym("align8")];
        }
        case 51n:
        {
          return [sym("align16")];
        }
        default:
        {
          throw new Error(("Unsupported x86 data opcode for A64: " + al_str(op)));
        }
      }
    })() : f);
    return xaBeA64X86dataToA64Loop(tail(xs), cons(nf, acc));
  }
}

/** Concatenate a list of IR instruction lists in reverse accumulator order. */
export function xaBeA64FlattenIrs(irs: unknown, acc: unknown): unknown {
  if ((irs === null)) {
    return acc;
  } else {
    return xaBeA64FlattenIrs(tail(irs), xaRevPrepend(head(irs), acc));
  }
}

/** Build static AArch64 data forms for an Alien heap-formatted string object (header + len + bytes + 8B pad). */
export function xaBeA64RtStrData(lbl: unknown, s: unknown): unknown {
  const n = al_len(s);
  const aligned = xaBeA64AlignUp((17n + n), 8n);
  const hdr = (16n + (aligned * 256n));
  const pad = (aligned - (16n + n));
  return [[sym("lbl"), lbl], [sym("u64"), hdr], [sym("u64"), n], [sym("bytes"), s], [sym("zeros"), pad]];
}

/** Build static AArch64 data forms for an 8B-aligned NUL-terminated C string. */
export function xaBeA64RtCstrData(lbl: unknown, s: unknown): unknown {
  const n = al_len(s);
  const pad = al_wrap((xaBeA64AlignUp((n + 1n), 8n) - n));
  return [[sym("lbl"), lbl], [sym("bytes"), s], [sym("zeros"), pad]];
}

/** Build static AArch64 data forms for a tightly packed NUL-terminated C string (1-byte aligned). */
export function xaBeA64RtPackedCstrData(lbl: unknown, s: unknown): unknown {
  return [[sym("lbl"), lbl], [sym("bytes"), s], [sym("zeros"), 1n]];
}

/** Emit static 40-byte builtin closure structs (header 10272, fn addr, arity, 0 env, nil) for referenced builtins. */
export function xaBeA64RtBcloDataLoop(refs: unknown, bcloTbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((refs === null)) {
    return reverse(acc);
  } else {
    const clbl = head(refs);
    if (seen.has(clbl)) {
      return xaBeA64RtBcloDataLoop(tail(refs), bcloTbl, seen, acc);
    } else {
      const info = (bcloTbl.get(clbl) ?? null);
      if ((info === null)) {
        return xaBeA64RtBcloDataLoop(tail(refs), bcloTbl, mapPut(seen, clbl, true), acc);
      } else {
        const flbl = nth(0n, info);
        const arity = nth(1n, info);
        const acc1 = (() => {
          const __th_1 = acc;
          const __th_2 = cons([sym("align8")], __th_1);
          const __th_3 = cons([sym("lbl"), clbl], __th_2);
          const __th_4 = cons([sym("u64"), 10272n], __th_3);
          const __th_5 = cons([sym("addr"), flbl], __th_4);
          const __th_6 = cons([sym("u64"), arity], __th_5);
          const __th_7 = cons([sym("u64"), 0n], __th_6);
          return cons([sym("u64"), 7n], __th_7);
        })();
        return xaBeA64RtBcloDataLoop(tail(refs), bcloTbl, mapPut(seen, clbl, true), acc1);
      }
    }
  }
}

/** Emit static runtime error messages, CLI flag strings, and benchmark/GC-stats formatting labels. */
export function xaBeA64RtDataStrs(): unknown {
  return reverse(
    xaBeA64FlattenIrs([
      xaBeA64RtStrData("a64_d_msg_bad_try", "xa-try expects a 0-arg function\n"),
      xaBeA64RtStrData("a64_d_msg_sb_try", "xa-try is not available inside a sandbox"),
      xaBeA64RtStrData("a64_d_msg_bad_ret", "return-val outside catch-return\n"),
      xaBeA64RtPackedCstrData("a64_fl_sbworker", "--sandbox-worker"),
      xaBeA64RtPackedCstrData("a64_fl_gcsize", "--gc-size"),
      xaBeA64RtPackedCstrData("a64_fl_gcthresh", "--gc-thresh"),
      xaBeA64RtPackedCstrData("a64_fl_call", "--call"),
      xaBeA64RtPackedCstrData("a64_fl_arg", "--arg"),
      xaBeA64RtPackedCstrData("a64_fl_intarg", "--int-arg"),
      xaBeA64RtPackedCstrData("a64_fl_args", "--args"),
      xaBeA64RtPackedCstrData("a64_fl_filearg", "--file-arg"),
      xaBeA64RtPackedCstrData("a64_fl_filearg2", "--file-arg2"),
      xaBeA64RtPackedCstrData("a64_fl_alnfilearg", "--aln-file-arg"),
      xaBeA64RtPackedCstrData("a64_fl_alnmanifest", "--aln-manifest"),
      xaBeA64RtPackedCstrData("a64_fl_out", "--out"),
      xaBeA64RtPackedCstrData("a64_fl_outelf", "--out-elf"),
      xaBeA64RtPackedCstrData("a64_fl_outelfhex", "--out-elf-hex"),
      xaBeA64RtPackedCstrData("a64_fl_jitaln", "--jit-aln"),
      xaBeA64RtPackedCstrData("a64_fl_bench", "--bench"),
      xaBeA64RtPackedCstrData("a64_fl_gcstats", "--gc-stats"),
      xaBeA64RtPackedCstrData("a64_fl_raw", "--raw"),
      xaBeA64RtPackedCstrData("a64_fl_fmtprog", "--format-program"),
      xaBeA64RtPackedCstrData("a64_fl_profile", "--profile"),
      xaBeA64RtPackedCstrData("a64_fl_profjson", "--profile-json"),
      xaBeA64RtPackedCstrData("a64_fl_compd", "--compile-daemon"),
      xaBeA64RtPackedCstrData("a64_fl_rinit", "--repl-init"),
      xaBeA64RtPackedCstrData("a64_fl_rstep", "--repl-step"),
      xaBeA64RtPackedCstrData("a64_fl_rreply", "--repl-reply"),
      xaBeA64RtPackedCstrData("a64_fl_tsep", "--turn-sep"),
      xaBeA64RtPackedCstrData("a64_fl_sfile", "--script-file"),
      xaBeA64RtPackedCstrData("a64_fl_dashdash", "--"),
      xaBeA64RtPackedCstrData("a64_cstr_xa_cli_main", "xa-cli-main"),
      xaBeA64RtPackedCstrData("a64_msg_bench_pfx", "BENCH_MS="),
      xaBeA64RtPackedCstrData("a64_msg_gccoll_pfx", "GC_COLLECTIONS="),
      xaBeA64RtPackedCstrData("a64_msg_gc_minor", " MINOR="),
      xaBeA64RtPackedCstrData("a64_msg_gc_major", " MAJOR="),
      xaBeA64RtPackedCstrData("a64_msg_gc_alloc", " ALLOC_BYTES="),
      xaBeA64RtPackedCstrData("a64_msg_gc_live", " LIVE_BYTES="),
      xaBeA64RtPackedCstrData("a64_msg_gc_wswept", " WEAK_SWEPT="),
      xaBeA64RtPackedCstrData("a64_msg_dot", "."),
      xaBeA64RtPackedCstrData("a64_msg_nl", "\n"),
      xaBeA64RtPackedCstrData("a64_msg_bad_call", "Unknown --call function\n"),
      xaBeA64RtPackedCstrData("a64_msg_init_oom", "Out of memory: cannot map the GC heap (try a smaller --gc-size)\n"),
      xaBeA64RtPackedCstrData("a64_msg_bad_cli", "Invalid CLI option\n")
    ], null)
  );
}

/** Pack a list of 32-bit unsigned words into little-endian raw bytes (tail-recursive helper). */
// local
function xaBeA64U32ListBytesLoop(ws: unknown, acc: unknown): unknown {
  if ((ws === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xaBeA64U32ListBytesLoop(tail(ws), cons(bytesU32(head(ws)), acc));
  }
}

/** Return the 256-byte packed SHA-256 K64 round constant table in little-endian u32 order for ARMv8 SHA2. */
// local
function xaBeA64Sha256K64Bytes(): unknown {
  return xaBeA64U32ListBytesLoop([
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
  ], null);
}

/**
 * Return true when `tgt-desc` and `minos` statically guarantee optional ARMv8.0 / mandatory ARMv8.1 CRC32
 * (macOS, iOS simulator, or iOS with `--minos >= 16`; iOS `< 16` includes A7/A8/A9 which lack CRC32).
 */
// local
function xaBeA64StaticCrc32P(tgtDesc: unknown, minos: unknown): unknown {
  if ((tgtDesc === null)) {
    return null;
  } else {
    const os = xaTgtOs(tgtDesc);
    if ((al_equal(os, "darwin") || al_equal(os, "ios-sim"))) {
      return true;
    } else if (al_equal(os, "ios")) {
      return al_bool((xaBeA64MinosMajor(minos) >= 16n));
    } else {
      return null;
    }
  }
}

/** Emit AArch64 hardware feature flags, optional SHA-256 K64 table, and CPU-override env prefixes. */
// local
function xaBeA64RtDataHwTailOpts(tgtDesc: unknown, minos: unknown, shaniP: unknown): unknown {
  const appleP = ((!(tgtDesc === null)) ? xaTgtAppleP(tgtDesc) : null);
  const crc32P = xaBeA64StaticCrc32P(tgtDesc, minos);
  return xaAppendFast(
    [
      [sym("lbl"), "rt_has_avx2_fma"],
      [sym("u64"), 1n],
      [sym("lbl"), "rt_has_sha_ni"],
      [sym("u64"), (al_truthy(appleP) ? 1n : 0n)],
      [sym("lbl"), "rt_has_sse42"],
      [
        sym("u64"),
        (al_truthy(crc32P) ? 1n : (((!(tgtDesc === null)) && al_truthy(xaTgtLinuxKernelP(tgtDesc))) ? 0n : 2n))
      ]
    ],
    xaAppendFast(
      (
        al_truthy(shaniP)
          ? [[sym("align16")], [sym("lbl"), "a64_sha256_k64"], [sym("bytes"), xaBeA64Sha256K64Bytes()]]
          : null
      ),
      xaAppendFast(
        xaBeA64RtPackedCstrData("a64_env_crc32", "ALIEN_A64_CRC32="),
        xaAppendFast(
          xaBeA64RtPackedCstrData("a64_env_sha2", "ALIEN_A64_SHA2="),
          xaBeA64RtPackedCstrData("a64_env_noshani", "ALIEN_NO_SHA_NI=")
        )
      )
    )
  );
}

/**
 * Emit AArch64 hardware feature flags, SHA-256 K64 table, and Linux/Android CPU-override env prefixes for
 * `tgt-desc` and `minos` (`rt_has_sha_ni=1` on Apple arm64; `rt_has_sse42=1` only when static CRC32 is guaranteed).
 */
// local
function xaBeA64RtDataHwTail(tgtDesc: unknown, minos: unknown): unknown {
  return xaBeA64RtDataHwTailOpts(tgtDesc, minos, true);
}

/** Emit core RW runtime data layout parameterized by `tgt-desc` and `minos` for static Apple HW feature baselines. */
export function xaBeA64RtDataGlobalsBaseTgt(tgtDesc: unknown, minos: unknown): unknown {
  return xaAppendFast(xaBeA64RtDataGlobalsBaseCore(), xaBeA64RtDataHwTail(tgtDesc, minos));
}

/** Emit core RW runtime data layout with default Linux/Android conservative HW flags (probed at startup). */
export function xaBeA64RtDataGlobalsBase(): unknown {
  return xaBeA64RtDataGlobalsBaseTgt(null, null);
}

/**
 * Emit the core RW runtime data layout: GC-scanned static root slots (`rt_static_roots_start..end`),
 * symbol/actor/peer/unix-fd tables, thread-pool state, and CLI option globals.
 */
// local
function xaBeA64RtDataGlobalsBaseCore(): unknown {
  return [
    [sym("align8")],
    [sym("lbl"), "a64_static_roots_start"],
    [sym("lbl"), "rt_static_roots_start"],
    [sym("lbl"), "rt_val_t"],
    [sym("u64"), 7n],
    [sym("lbl"), "rt_user_cli_list"],
    [sym("u64"), 7n],
    [sym("lbl"), "rt_cli_call_args"],
    [sym("u64"), 7n],
    [sym("lbl"), "rt_ffi_state_root"],
    [sym("u64"), 7n],
    [sym("lbl"), "rt_static_roots_end"],
    [sym("lbl"), "rt_cli_argc"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_cli_argv"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_cli_envp"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_main_stk_limit"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_nur_rsv_base"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_nur_rsv_end"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_arena_epoch_gen"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_const_frozen"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_perm_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_perm_ptr"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_perm_end"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_sym_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_sym_buckets"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_hash_seed"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_semi_size"],
    [sym("u64"), 33554432n],
    [sym("lbl"), "rt_multicore_active"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_weak_swept"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_node_id"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_next_local_id"],
    [sym("u64"), 2n],
    [sym("lbl"), "rt_ffi_handle_next_gen"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_actor_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_actor_buckets"],
    [sym("zeros"), 8192n],
    [sym("lbl"), "rt_mon_fl_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_mon_freelist"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_msg_slab_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_msg_slab_head"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_msg_slab_cnt"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_xf_blk_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_xf_blk_head"],
    [sym("zeros"), 40n],
    [sym("lbl"), "rt_xf_blk_cnt"],
    [sym("zeros"), 40n],
    [sym("lbl"), "rt_dead_thr_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_dead_thr_head"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_inited"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_nworkers"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_wake_seq"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_l0_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_l0_job"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_l0_gen"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_l0_done"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_l0_scratch"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_l0_inline_job"],
    [sym("zeros"), 2112n],
    [sym("lbl"), "rt_pool_l1_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_l1_job"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_l1_done"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_l1_helpers"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_l1_inline_job"],
    [sym("zeros"), 320n],
    [sym("lbl"), "rt_pool_fut_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_fut_ring"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_fut_head"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_pool_fut_tail"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_peer_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_peer_buckets"],
    [sym("zeros"), 2048n],
    [sym("lbl"), "rt_listen_fd"],
    [sym("u64"), -1n],
    [sym("lbl"), "rt_ext_bytes_default_reg"],
    [sym("bytes"), "TYBTXE2R"],
    [sym("u64"), 549755813889n],
    [sym("u64"), 0n],
    [sym("u64"), 1n],
    [sym("u64"), 1n],
    [sym("u64"), 536870912n],
    [sym("u64"), 0n],
    [sym("zeros"), 24n],
    [sym("u64"), 1n],
    [sym("zeros"), 40n],
    [sym("lbl"), "rt_ext_bytes_reg_ptr"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_ext_bytes_state"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_mut_bytes_gen"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_listen_port"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_tcp_conn_cnt"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_remote_pend"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_cpend_next"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_conn_pend"],
    [sym("zeros"), 2048n],
    [sym("lbl"), "rt_hs_next"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_hs_slots"],
    [sym("zeros"), 256n],
    [sym("lbl"), "rt_ux_fd_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_ux_fd_generation"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_unix_fd_tab"],
    [sym("zeros"), 32768n],
    [sym("lbl"), "rt_shm_generation"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_shm_tab"],
    [sym("zeros"), 2048n],
    [sym("lbl"), "rt_proc_lock"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_proc_generation"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_rl_stdin_poison"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_media_hw_flags"],
    [sym("u64"), 0n],
    [sym("lbl"), "rt_proc_tab"],
    [sym("zeros"), 2048n],
    [sym("lbl"), "rt_mmap_tab"],
    [sym("zeros"), 8208n],
    [sym("lbl"), "rt_uring_tab"],
    [sym("zeros"), 8208n],
    [sym("lbl"), "rt_slab_pool"],
    [sym("zeros"), 536n],
    [sym("lbl"), "rt_opt_sbworker"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_call_cstr"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_out_cstr"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_outelf_cstr"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_outelfhex_cstr"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_jit_cstr"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_bench"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_gcstats"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_raw"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_fmtprog"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_profile"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_profjson"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_compd"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_rinit"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_rstep"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_rreply"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_tsep"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_opt_sfile"],
    [sym("u64"), 0n],
    [sym("lbl"), "a64_bench_t0"],
    [sym("zeros"), 16n],
    [sym("lbl"), "a64_bench_t1"],
    [sym("zeros"), 16n]
  ];
}

/** Emit core runtime globals followed by an empty `rt_jit_symtab` terminator. */
export function xaBeA64RtDataGlobals(): unknown {
  return xaAppendFast(
    xaBeA64RtDataGlobalsBase(),
    [[sym("lbl"), "rt_jit_symtab"], [sym("u64"), 0n], [sym("u64"), 0n]]
  );
}

/** Emit NUL-terminated C string names for every exported symbol in `rt_jit_symtab`. */
export function xaBeA64RtJsymStrsLoop(syms: unknown, idx: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    const cstr = xaBeA64RtCstrData((".La_jsym_" + al_str(idx)), head(syms));
    return xaBeA64RtJsymStrsLoop(tail(syms), al_wrap((idx + 1n)), xaRevPrepend(cstr, acc));
  }
}

/** Emit `(name-ptr, symbol-addr)` pairs terminated by `(0, 0)` for the in-process AArch64 JIT symbol table. */
export function xaBeA64RtJsymEntsLoop(syms: unknown, idx: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return reverse(cons([sym("u64"), 0n], cons([sym("u64"), 0n], acc)));
  } else {
    const clbl = (".La_jsym_" + al_str(idx));
    return xaBeA64RtJsymEntsLoop(tail(syms), al_wrap((idx + 1n)), cons([sym("addr"), head(syms)], cons([sym("addr"), clbl], acc)));
  }
}

/** Build the complete `rt_jit_symtab` data section prefixed with the `__xa_arch_a64` architecture sentinel. */
export function xaBeA64RtJitSymtabData(syms: unknown): unknown {
  const s0 = xaRevPrepend(xaBeA64RtCstrData(".La_jsym_arch", "__xa_arch_a64"), null);
  const s1 = reverse(xaBeA64RtJsymStrsLoop(syms, 0n, s0));
  const hdr = [[sym("align8")], [sym("lbl"), "rt_jit_symtab"], [sym("addr"), ".La_jsym_arch"], [sym("u64"), 1n]];
  const ents = xaBeA64RtJsymEntsLoop(syms, 0n, null);
  return xaAppendFast(s1, xaAppendFast(hdr, ents));
}

/**
 * Assemble all static runtime `.data` forms (core strings, empty string, globals, builtin closures, and JIT symtab)
 * with `tgt-desc` and `minos` selecting static Apple HW feature baselines.
 */
export function xaBeA64RtDataForOptsTgt(bcloRefs: unknown, jitSyms: unknown, tgtDesc: unknown, minos: unknown): unknown {
  const bcloData = (
    (bcloRefs === null)
      ? null
      : xaBeA64RtBcloDataLoop(bcloRefs, xaAirRtBcloTable(), new Map(), null)
  );
  const symtabData = (
    (jitSyms === null)
      ? [[sym("align8")], [sym("lbl"), "rt_jit_symtab"], [sym("u64"), 0n], [sym("u64"), 0n]]
      : xaBeA64RtJitSymtabData(jitSyms)
  );
  return xaAppendFast(
    [
      [sym("align8")],
      [sym("lbl"), "a64_str_t_raw"],
      [sym("bytes"), "t"],
      [sym("zeros"), 7n],
      [sym("lbl"), "a64_str_ok_raw"],
      [sym("bytes"), "ok"],
      [sym("zeros"), 6n],
      [sym("lbl"), "a64_str_err_raw"],
      [sym("bytes"), "err"],
      [sym("zeros"), 5n],
      [sym("lbl"), "rt_str_empty"],
      [sym("u64"), 6160n],
      [sym("u64"), 0n],
      [sym("u64"), 0n],
      [sym("lbl"), "rt_val_empty_str"],
      [sym("u64"), 7n]
    ],
    xaAppendFast(
      xaBeA64RtDataStrs(),
      xaAppendFast(xaBeA64RtDataGlobalsBaseTgt(tgtDesc, minos), xaAppendFast(bcloData, symtabData))
    )
  );
}

/** Assemble all static runtime `.data` forms with default Linux/Android conservative HW flags. */
export function xaBeA64RtDataForOpts(bcloRefs: unknown, jitSyms: unknown): unknown {
  return xaBeA64RtDataForOptsTgt(bcloRefs, jitSyms, null, null);
}

/**
 * Emit the PAL-only `.data` globals (tracked perm slabs, --lib lifecycle and library-thread state, pool worker
 * handle table, init error buffer) for relocatable AArch64 objects; the 8 KiB futex parking table only on Apple
 * targets. Static zero-libc ELF binaries never reference any of them.
 */
export function xaBeA64RtDataPal(appleP: unknown): unknown {
  return xaAppendFast(
    [
      [sym("align8")],
      [sym("lbl"), "rt_perm_chunk_head"],
      [sym("u64"), 0n],
      [sym("lbl"), "rt_lib_lifecycle_lock"],
      [sym("u64"), 0n],
      [sym("lbl"), "rt_lib_init_state"],
      [sym("u64"), 0n],
      [sym("lbl"), "rt_lib_err_active"],
      [sym("u64"), 0n],
      [sym("lbl"), "rt_lib_init_owner"],
      [sym("u64"), 0n],
      [sym("lbl"), "rt_lib_tc_count"],
      [sym("u64"), 0n],
      [sym("lbl"), "rt_lib_tc_key"],
      [sym("u64"), 0n],
      [sym("lbl"), "rt_lib_thr_live"],
      [sym("u64"), 0n],
      [sym("lbl"), "rt_lib_stopping"],
      [sym("u64"), 0n],
      [sym("lbl"), "rt_pool_stop"],
      [sym("u64"), 0n],
      [sym("lbl"), "rt_lib_orphan_msgs"],
      [sym("u64"), 0n],
      [sym("lbl"), "rt_has_fsgsbase"],
      [sym("u64"), 0n],
      [sym("lbl"), "rt_lib_pool_thr"],
      [sym("zeros"), 128n],
      [sym("lbl"), "rt_lib_init_errbuf"],
      [sym("zeros"), 256n]
    ],
    (
      al_truthy(appleP)
        ? [[sym("align16")], [sym("lbl"), "rt_pal_futex_table"], [sym("zeros"), 8192n]]
        : null
    )
  );
}

/** Assemble static runtime `.data` forms for a given builtin closure set without JIT symbols. */
export function xaBeA64RtDataFor(bcloRefs: unknown): unknown {
  return xaBeA64RtDataForOpts(bcloRefs, null);
}

/** Assemble minimal static runtime `.data` forms with no extra builtin closures or JIT symbols. */
export function xaBeA64RtData(): unknown {
  return xaBeA64RtDataFor(null);
}

/**
 * Emit the Linux AArch64 `_start` entrypoint and raw CLI helpers: parses `--gc-size`/`--sandbox-worker`,
 * mmaps TC (`x28`/TPIDR_EL0) and 4 MiB nursery, runs `xa_init_program`, and dispatches `xa-cli-main` or `--call`/`--jit-aln`/`--bench`/`--gc-stats`.
 */
export function xaBeA64TrampStartIr(): unknown {
  return xaBeA64TrampStartIrOpts(null);
}

/** Emit `_start` and the CLI dispatcher for AArch64 Linux ELFs (`cli-main-p` drops generic CLI, `dd-p` keeps `--` scan). */
export function xaBeA64TrampStartIrOptsDd(cliMainP: unknown, ddP: unknown): unknown {
  return xaAppendFast(
    xaBeA64TrampStartIrP1(),
    xaAppendFast(
      xaBeA64TrampStartIrP2(),
      xaAppendFast(
        xaBeA64TrampStartIrP3Opts(cliMainP, ddP),
        (
          al_truthy(cliMainP)
            ? xaBeA64TrampStartExitIr()
            : xaAppendFast(
              xaBeA64TrampStartCliScanIr(),
              xaAppendFast(
                xaBeA64TrampStartIrP4(),
                xaAppendFast(
                  xaBeA64TrampStartIrP5(),
                  xaAppendFast(
                    xaBeA64TrampStartIrP6(),
                    xaAppendFast(
                      xaBeA64TrampStartIrP7(),
                      xaAppendFast(xaBeA64TrampStartIrP8(), xaBeA64TrampStartIrP9())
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

/** Omit generic dispatch when the export table is known to contain the custom CLI entry. */
export function xaBeA64TrampStartIrOpts(cliMainP: unknown): unknown {
  return xaBeA64TrampStartIrOptsDd(cliMainP, true);
}

/** Part 1 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: Helper: a64_cstr_eq(x0=s1, x1=s2) -> x0=1|0. */
// local
function xaBeA64TrampStartIrP1(): unknown {
  return [
    [sym("lbl"), "a64_cstr_eq"],
    [sym("movz"), 2n, 0n, 0n],
    [sym("lbl"), ".La_ceq_lp"],
    [sym("ldr-rb"), 3n, 0n, 2n, 0n],
    [sym("ldr-rb"), 4n, 1n, 2n, 0n],
    [sym("cmp-r"), 3n, 4n],
    [sym("bcond"), "ne", ".La_ceq_no"],
    [sym("add-i"), 2n, 2n, 1n],
    [sym("cbnz"), 3n, ".La_ceq_lp"],
    [sym("movz"), 0n, 1n, 0n],
    [sym("ret")],
    [sym("lbl"), ".La_ceq_no"],
    [sym("movz"), 0n, 0n, 0n],
    [sym("ret")],
    [sym("lbl"), "a64_write_cstr_raw"],
    [sym("movn"), 2n, 0n, 0n],
    [sym("lbl"), ".La_wcr_lp"],
    [sym("add-i"), 2n, 2n, 1n],
    [sym("ldr-rb"), 3n, 1n, 2n, 0n],
    [sym("cbnz"), 3n, ".La_wcr_lp"],
    [sym("movz"), 8n, 64n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "a64_write_u64"],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("sub-i"), 31n, 31n, 48n],
    [sym("str-x"), 0n, 31n, 0n],
    [sym("mov-rr"), 3n, 29n],
    [sym("movz"), 4n, 10n, 0n],
    [sym("movz"), 5n, 0n, 0n],
    [sym("lbl"), ".La_wu_lp"],
    [sym("udiv"), 6n, 1n, 4n],
    [sym("msub"), 7n, 6n, 4n, 1n],
    [sym("add-i"), 7n, 7n, 48n],
    [sym("sub-i"), 3n, 3n, 1n],
    [sym("str-b"), 7n, 3n, 0n],
    [sym("add-i"), 5n, 5n, 1n],
    [sym("mov-rr"), 1n, 6n],
    [sym("cbnz"), 1n, ".La_wu_lp"],
    [sym("lbl"), ".La_wu_pad"],
    [sym("cmp-r"), 5n, 2n],
    [sym("bcond"), "ge", ".La_wu_wr"],
    [sym("movz"), 7n, 48n, 0n],
    [sym("sub-i"), 3n, 3n, 1n],
    [sym("str-b"), 7n, 3n, 0n],
    [sym("add-i"), 5n, 5n, 1n],
    [sym("b"), ".La_wu_pad"],
    [sym("lbl"), ".La_wu_wr"],
    [sym("ldr-x"), 0n, 31n, 0n],
    [sym("mov-rr"), 1n, 3n],
    [sym("mov-rr"), 2n, 5n],
    [sym("movz"), 8n, 64n, 0n],
    [sym("svc"), 0n],
    [sym("mov-rr"), 31n, 29n],
    [sym("ldp-post"), 29n, 30n, 31n, 2n],
    [sym("ret")],
    [sym("lbl"), "_start"],
    [sym("ldr-x"), 19n, 31n, 0n],
    [sym("add-i"), 20n, 31n, 8n],
    [sym("adr-lbl"), 16n, "rt_cli_argc"],
    [sym("str-x"), 19n, 16n, 0n],
    [sym("adr-lbl"), 16n, "rt_cli_argv"],
    [sym("str-x"), 20n, 16n, 0n],
    [sym("add-i"), 0n, 19n, 1n],
    [sym("add-r-lsl"), 0n, 20n, 0n, 3n],
    [sym("adr-lbl"), 16n, "rt_cli_envp"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("bl"), "a64_detect_cpu_features"],
    [sym("movz"), 21n, 64n, 1n],
    [sym("movz"), 23n, 0n, 0n],
    [sym("movz"), 22n, 1n, 0n],
    [sym("lbl"), ".La_m4a_arg_lp"],
    [sym("cmp-r"), 22n, 19n],
    [sym("bcond"), "ge", ".La_m4a_arg_dn"],
    [sym("add-r-lsl"), 9n, 20n, 22n, 3n],
    [sym("ldr-x"), 9n, 9n, 0n],
    [sym("cmp-i"), 9n, 0n],
    [sym("bcond"), "eq", ".La_m4a_arg_dn"],
    [sym("ldr-b"), 0n, 9n, 0n],
    [sym("cmp-i"), 0n, 45n],
    [sym("bcond"), "ne", ".La_m4a_arg_nx"],
    [sym("ldr-b"), 0n, 9n, 1n],
    [sym("cmp-i"), 0n, 45n],
    [sym("bcond"), "eq", ".La_m4a_arg_dd"],
    [sym("cmp-i"), 0n, 115n],
    [sym("bcond"), "ne", ".La_m4a_arg_nx"],
    [sym("ldr-b"), 0n, 9n, 2n],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_m4a_arg_sz"],
    [sym("b"), ".La_m4a_arg_nx"],
    [sym("lbl"), ".La_m4a_arg_dd"],
    [sym("ldr-b"), 0n, 9n, 2n],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_m4a_arg_dn"],
    [sym("mov-rr"), 0n, 9n],
    [sym("adr-lbl"), 1n, "a64_fl_sbworker"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_m4a_chk_gcsz"],
    [sym("movz"), 16n, 1n, 0n],
    [sym("adr-lbl"), 17n, "rt_opt_sbworker"],
    [sym("str-x"), 16n, 17n, 0n],
    [sym("b"), ".La_m4a_arg_nx"],
    [sym("lbl"), ".La_m4a_chk_gcsz"],
    [sym("mov-rr"), 0n, 9n],
    [sym("adr-lbl"), 1n, "a64_fl_gcsize"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "ne", ".La_m4a_arg_sz"],
    [sym("mov-rr"), 0n, 9n],
    [sym("adr-lbl"), 1n, "a64_fl_gcthresh"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "ne", ".La_m4a_arg_sz"],
    [sym("b"), ".La_m4a_arg_nx"],
    [sym("lbl"), ".La_m4a_arg_sz"],
    [sym("add-i"), 22n, 22n, 1n],
    [sym("cmp-r"), 22n, 19n],
    [sym("bcond"), "ge", ".La_m4a_arg_dn"],
    [sym("add-r-lsl"), 9n, 20n, 22n, 3n]
  ];
}

/** Part 2 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), continuing into: Allocate 131072B TC via mmap (syscall 222 on Linux AArch64). */
// local
function xaBeA64TrampStartIrP2(): unknown {
  return [
    [sym("ldr-x"), 9n, 9n, 0n],
    [sym("cmp-i"), 9n, 0n],
    [sym("bcond"), "eq", ".La_m4a_arg_dn"],
    [sym("movz"), 0n, 0n, 0n],
    [sym("movz"), 1n, 0n, 0n],
    [sym("movz"), 3n, 10n, 0n],
    [sym("movz"), 4n, 16384n, 1n],
    [sym("lbl"), ".La_m4a_num_lp"],
    [sym("add-r"), 16n, 9n, 1n],
    [sym("ldr-b"), 2n, 16n, 0n],
    [sym("cmp-i"), 2n, 48n],
    [sym("bcond"), "lt", ".La_m4a_num_dn"],
    [sym("cmp-i"), 2n, 57n],
    [sym("bcond"), "gt", ".La_m4a_num_dn"],
    [sym("cmp-i"), 1n, 18n],
    [sym("bcond"), "lt", ".La_m4a_num_dig"],
    [sym("mov-rr"), 0n, 4n],
    [sym("b"), ".La_m4a_num_nx"],
    [sym("lbl"), ".La_m4a_num_dig"],
    [sym("sub-i"), 2n, 2n, 48n],
    [sym("mul"), 0n, 0n, 3n],
    [sym("add-r"), 0n, 0n, 2n],
    [sym("cmp-r"), 0n, 4n],
    [sym("bcond"), "le", ".La_m4a_num_nx"],
    [sym("mov-rr"), 0n, 4n],
    [sym("lbl"), ".La_m4a_num_nx"],
    [sym("add-i"), 1n, 1n, 1n],
    [sym("b"), ".La_m4a_num_lp"],
    [sym("lbl"), ".La_m4a_num_dn"],
    [sym("cmp-i"), 1n, 0n],
    [sym("bcond"), "eq", ".La_m4a_arg_nx"],
    [sym("movz"), 3n, 1n, 1n],
    [sym("cmp-r"), 0n, 3n],
    [sym("bcond"), "cs", ".La_m4a_num_ok"],
    [sym("mov-rr"), 0n, 3n],
    [sym("lbl"), ".La_m4a_num_ok"],
    [sym("add-i"), 0n, 0n, 4095n],
    [sym("and-bm"), 21n, 0n, 52n, 51n],
    [sym("movz"), 23n, 1n, 0n],
    [sym("lbl"), ".La_m4a_arg_nx"],
    [sym("add-i"), 22n, 22n, 1n],
    [sym("b"), ".La_m4a_arg_lp"],
    [sym("lbl"), ".La_m4a_arg_dn"],
    [sym("movz"), 0n, 0n, 0n],
    [sym("movz"), 1n, 2n, 1n],
    [sym("movz"), 2n, 3n, 0n],
    [sym("movz"), 3n, 34n, 0n],
    [sym("movn"), 4n, 0n, 0n],
    [sym("movz"), 5n, 0n, 0n],
    [sym("movz"), 8n, 222n, 0n],
    [sym("svc"), 0n],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "le", ".La_m4a_oom"],
    [sym("mov-rr"), 28n, 0n],
    [sym("str-x"), 28n, 28n, 0n],
    [sym("msr-tpidr"), 28n],
    [sym("add-i12"), 16n, 28n, 15n],
    [sym("movz"), 17n, 7n, 0n],
    [sym("str-x"), 17n, 16n, 4040n],
    [sym("mov-rr"), 0n, 21n],
    [sym("bl"), "rt_w1s_init_heap"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "le", ".La_m4a_oom"],
    [sym("add-r"), 1n, 0n, 21n],
    [sym("str-x"), 0n, 28n, 16n],
    [sym("str-x"), 1n, 28n, 24n],
    [sym("str-x"), 21n, 28n, 32n],
    [sym("mov-rr"), 27n, 0n],
    [sym("mov-rr"), 26n, 1n],
    [sym("cmp-i"), 23n, 0n],
    [sym("bcond"), "eq", ".La_m4a_semi_ok"],
    [sym("adr-lbl"), 16n, "rt_semi_size"],
    [sym("str-x"), 21n, 16n, 0n],
    [sym("lbl"), ".La_m4a_semi_ok"],
    [sym("mov-rr"), 0n, 31n],
    [sym("sub-i12"), 0n, 0n, 1536n],
    [sym("str-x"), 0n, 28n, 504n],
    [sym("adr-lbl"), 0n, "rt_str_empty"],
    [sym("add-i"), 0n, 0n, 2n],
    [sym("adr-lbl"), 16n, "rt_val_empty_str"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("movz"), 29n, 0n, 0n],
    [sym("movz"), 30n, 0n, 0n],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("sub-i"), 31n, 31n, 48n],
    [sym("movz"), 16n, 4n, 0n],
    [sym("stur-x"), 16n, 29n, -8n],
    [sym("movz"), 16n, 7n, 0n],
    [sym("stur-x"), 16n, 29n, -16n],
    [sym("stur-x"), 16n, 29n, -24n],
    [sym("stur-x"), 16n, 29n, -32n],
    [sym("stur-x"), 16n, 29n, -40n],
    [sym("movz"), 19n, 7n, 0n],
    [sym("movz"), 20n, 7n, 0n],
    [sym("movz"), 21n, 7n, 0n],
    [sym("movz"), 22n, 7n, 0n]
  ];
}

/** Initialize telemetry, the top-level program and argv, then look up the custom CLI entry. */
// local
function xaBeA64TrampStartIrP3Opts(cliMainP: unknown, ddP: unknown): unknown {
  return xaAppendFast(
    [
      [sym("bl"), "rt_sigaction_ign_pipe"],
      [sym("bl"), "rt_init_main_stk"],
      [sym("bl"), "rt_cli_env_telemetry"],
      [sym("tbz"), 0n, 0n, ".La_env_nogc"],
      [sym("movz"), 16n, 1n, 0n],
      [sym("adr-lbl"), 17n, "a64_opt_gcstats"],
      [sym("str-x"), 16n, 17n, 0n],
      [sym("lbl"), ".La_env_nogc"],
      [sym("tbz"), 0n, 1n, ".La_env_noprof"],
      [sym("movz"), 16n, 1n, 0n],
      [sym("adr-lbl"), 17n, "a64_opt_profile"],
      [sym("str-x"), 16n, 17n, 0n],
      [sym("adr-lbl"), 17n, "a64_opt_profjson"],
      [sym("str-x"), 16n, 17n, 0n],
      [sym("lbl"), ".La_env_noprof"],
      [sym("adr-lbl"), 0n, "a64_str_t_raw"],
      [sym("movz"), 1n, 1n, 0n],
      [sym("bl"), "rt_intern_buf"],
      [sym("adr-lbl"), 16n, "rt_val_t"],
      [sym("str-x"), 0n, 16n, 0n]
    ],
    xaAppendFast(
      (
        al_truthy(ddP)
          ? [
            [sym("movz"), 23n, 1n, 0n],
            [sym("adr-lbl"), 16n, "rt_cli_argc"],
            [sym("ldr-x"), 24n, 16n, 0n],
            [sym("adr-lbl"), 16n, "rt_cli_argv"],
            [sym("ldr-x"), 25n, 16n, 0n],
            [sym("lbl"), ".La_cli_dd_find"],
            [sym("cmp-r"), 23n, 24n],
            [sym("bcond"), "ge", ".La_cli_dd_done"],
            [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
            [sym("ldr-x"), 0n, 16n, 0n],
            [sym("cmp-i"), 0n, 0n],
            [sym("bcond"), "eq", ".La_cli_dd_done"],
            [sym("adr-lbl"), 1n, "a64_fl_dashdash"],
            [sym("bl"), "a64_cstr_eq"],
            [sym("cmp-i"), 0n, 0n],
            [sym("bcond"), "ne", ".La_cli_dd_found"],
            [sym("add-i"), 23n, 23n, 1n],
            [sym("b"), ".La_cli_dd_find"],
            [sym("lbl"), ".La_cli_dd_found"],
            [sym("add-i"), 23n, 23n, 1n],
            [sym("sub-i"), 24n, 24n, 1n],
            [sym("lbl"), ".La_cli_dd_build"],
            [sym("cmp-r"), 24n, 23n],
            [sym("bcond"), "lt", ".La_cli_dd_done"],
            [sym("add-r-lsl"), 16n, 25n, 24n, 3n],
            [sym("ldr-x"), 0n, 16n, 0n],
            [sym("bl"), "rt_w1s_str_from_cstr"],
            [sym("adr-lbl"), 16n, "rt_user_cli_list"],
            [sym("ldr-x"), 1n, 16n, 0n],
            [sym("bl"), "rt_b_cons"],
            [sym("adr-lbl"), 16n, "rt_user_cli_list"],
            [sym("str-x"), 0n, 16n, 0n],
            [sym("sub-i"), 24n, 24n, 1n],
            [sym("b"), ".La_cli_dd_build"],
            [sym("lbl"), ".La_cli_dd_done"]
          ]
          : null
      ),
      [
        [sym("bl"), "xa_init_program"],
        [sym("bl"), "rt_freeze_const_globals"],
        [sym("adr-lbl"), 16n, "rt_opt_sbworker"],
        [sym("ldr-x"), 16n, 16n, 0n],
        [sym("cmp-i"), 16n, 0n],
        [sym("bcond"), "eq", ".La_cli_sbw_done"],
        [sym("bl"), "rt_sandbox_worker_main"],
        [sym("b"), ".La_cli_exit0"],
        [sym("lbl"), ".La_cli_sbw_done"],
        [sym("adr-lbl"), 0n, "xa_exports_table"],
        [sym("adr-lbl"), 1n, "a64_cstr_xa_cli_main"],
        [sym("bl"), "rt_find_export"],
        [sym("cmp-i"), 0n, 0n],
        [sym("bcond"), "eq", (al_truthy(cliMainP) ? ".La_cli_exit0" : ".La_cli_nocli")],
        [sym("movz"), 1n, 0n, 0n],
        [sym("mov-rr"), 2n, 31n],
        [sym("bl"), "rt_call_clo"],
        [sym("mov-rr"), 25n, 0n],
        [sym("b"), ".La_cli_after_call"]
      ]
    )
  );
}

/** Without a custom CLI, validate and scan the native runtime options. */
// local
function xaBeA64TrampStartCliScanIr(): unknown {
  return [
    [sym("lbl"), ".La_cli_nocli"],
    [sym("bl"), "rt_cli_validate_flags"],
    [sym("movz"), 23n, 1n, 0n],
    [sym("adr-lbl"), 16n, "rt_cli_argc"],
    [sym("ldr-x"), 24n, 16n, 0n],
    [sym("adr-lbl"), 16n, "rt_cli_argv"],
    [sym("ldr-x"), 25n, 16n, 0n],
    [sym("lbl"), ".La_cli_fl_lp"],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_fl_dn"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_fl_dn"],
    [sym("adr-lbl"), 1n, "a64_fl_dashdash"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "ne", ".La_cli_fl_dn"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_gcstats"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_gcsz"],
    [sym("movz"), 16n, 1n, 0n],
    [sym("adr-lbl"), 17n, "a64_opt_gcstats"],
    [sym("str-x"), 16n, 17n, 0n],
    [sym("b"), ".La_cli_fl_nx"]
  ];
}

/** Part 4 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: --gc-size / --gc-thresh / -s (skip value). */
// local
function xaBeA64TrampStartIrP4(): unknown {
  return [
    [sym("lbl"), ".La_cli_chk_gcsz"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 9n, 16n, 0n],
    [sym("ldr-b"), 0n, 9n, 0n],
    [sym("cmp-i"), 0n, 45n],
    [sym("bcond"), "ne", ".La_cli_chk_raw"],
    [sym("ldr-b"), 0n, 9n, 1n],
    [sym("cmp-i"), 0n, 115n],
    [sym("bcond"), "ne", ".La_cli_chk_gcsz2"],
    [sym("ldr-b"), 0n, 9n, 2n],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_skip_val"],
    [sym("b"), ".La_cli_chk_raw"],
    [sym("lbl"), ".La_cli_chk_gcsz2"],
    [sym("mov-rr"), 0n, 9n],
    [sym("adr-lbl"), 1n, "a64_fl_gcsize"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "ne", ".La_cli_skip_val"],
    [sym("mov-rr"), 0n, 9n],
    [sym("adr-lbl"), 1n, "a64_fl_gcthresh"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_raw"],
    [sym("lbl"), ".La_cli_skip_val"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_raw"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_raw"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_call"],
    [sym("movz"), 16n, 1n, 0n],
    [sym("adr-lbl"), 17n, "a64_opt_raw"],
    [sym("str-x"), 16n, 17n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_call"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_call"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_arg"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_call_cstr"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_arg"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_arg"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_iarg"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("bl"), "rt_w1s_str_from_cstr"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("bl"), "rt_b_cons"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_iarg"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_intarg"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_args"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("bl"), "rt_w1s_str_from_cstr"],
    [sym("bl"), "rt_b_string_to_number"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("bl"), "rt_b_cons"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"]
  ];
}

/** Part 5 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: --args. */
// local
function xaBeA64TrampStartIrP5(): unknown {
  return [
    [sym("lbl"), ".La_cli_chk_args"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_args"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_bench"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("bl"), "rt_w1s_str_from_cstr"],
    [sym("bl"), "rt_b_parse_lisp"],
    [sym("bl"), "rt_cli_args_list"],
    [sym("stur-x"), 0n, 29n, -32n],
    [sym("lbl"), ".La_cli_args_lp"],
    [sym("ldur-x"), 0n, 29n, -32n],
    [sym("and-bm"), 16n, 0n, 0n, 2n],
    [sym("cmp-i"), 16n, 1n],
    [sym("bcond"), "ne", ".La_cli_fl_nx"],
    [sym("bl"), "rt_b_car"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("bl"), "rt_b_cons"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("ldur-x"), 0n, 29n, -32n],
    [sym("bl"), "rt_b_cdr"],
    [sym("stur-x"), 0n, 29n, -32n],
    [sym("b"), ".La_cli_args_lp"],
    [sym("lbl"), ".La_cli_chk_bench"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_bench"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_filearg"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 9n, 16n, 0n],
    [sym("movz"), 0n, 0n, 0n],
    [sym("movz"), 1n, 0n, 0n],
    [sym("movz"), 3n, 10n, 0n],
    [sym("lbl"), ".La_cli_bn_lp"],
    [sym("add-r"), 16n, 9n, 1n],
    [sym("ldr-b"), 2n, 16n, 0n],
    [sym("cmp-i"), 2n, 0n],
    [sym("bcond"), "eq", ".La_cli_bn_dn"],
    [sym("sub-i"), 2n, 2n, 48n],
    [sym("cmp-i"), 2n, 9n],
    [sym("bcond"), "hi", ".La_cli_bad"],
    [sym("mul"), 0n, 0n, 3n],
    [sym("add-r"), 0n, 0n, 2n],
    [sym("add-i"), 1n, 1n, 1n],
    [sym("cmp-i"), 1n, 18n],
    [sym("bcond"), "hi", ".La_cli_bad"],
    [sym("b"), ".La_cli_bn_lp"],
    [sym("lbl"), ".La_cli_bn_dn"],
    [sym("cmp-i"), 1n, 0n],
    [sym("bcond"), "eq", ".La_cli_bad"],
    [sym("adr-lbl"), 16n, "a64_opt_bench"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_filearg"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_filearg"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "ne", ".La_cli_do_filearg"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_filearg2"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_alnfilearg"],
    [sym("lbl"), ".La_cli_do_filearg"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("bl"), "rt_cli_file_arg"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("bl"), "rt_b_cons"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_alnfilearg"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_alnfilearg"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_alnmanifest"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("bl"), "rt_cli_aln_file_arg"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("bl"), "rt_b_cons"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"]
  ];
}

/** Part 6 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: --aln-manifest. */
// local
function xaBeA64TrampStartIrP6(): unknown {
  return [
    [sym("lbl"), ".La_cli_chk_alnmanifest"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_alnmanifest"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_out"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("bl"), "rt_cli_aln_manifest"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("bl"), "rt_b_cons"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_out"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_out"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_outelf"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_out_cstr"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_outelf"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_outelf"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_outelfhex"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_outelf_cstr"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_outelfhex"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_outelfhex"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_jitaln"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_outelfhex_cstr"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_jitaln"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_jitaln"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_prof"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_jit_cstr"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_prof"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_profile"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_profj"],
    [sym("movz"), 16n, 1n, 0n],
    [sym("adr-lbl"), 17n, "a64_opt_profile"],
    [sym("str-x"), 16n, 17n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_profj"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_profjson"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_fmtprog"],
    [sym("movz"), 16n, 1n, 0n],
    [sym("adr-lbl"), 17n, "a64_opt_profile"],
    [sym("str-x"), 16n, 17n, 0n],
    [sym("adr-lbl"), 17n, "a64_opt_profjson"],
    [sym("str-x"), 16n, 17n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_fmtprog"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_fmtprog"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_compd"],
    [sym("movz"), 16n, 1n, 0n],
    [sym("adr-lbl"), 17n, "a64_opt_fmtprog"],
    [sym("str-x"), 16n, 17n, 0n],
    [sym("b"), ".La_cli_fl_nx"]
  ];
}

/** Part 7 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: --compile-daemon. */
// local
function xaBeA64TrampStartIrP7(): unknown {
  return [
    [sym("lbl"), ".La_cli_chk_compd"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_compd"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_rinit"],
    [sym("movz"), 16n, 1n, 0n],
    [sym("adr-lbl"), 17n, "a64_opt_compd"],
    [sym("str-x"), 16n, 17n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_rinit"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_rinit"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_rstep"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_rinit"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_rstep"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_rstep"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_rreply"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_rstep"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_rreply"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_rreply"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_tsep"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_rreply"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_tsep"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_tsep"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_sfile"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_tsep"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("b"), ".La_cli_fl_nx"],
    [sym("lbl"), ".La_cli_chk_sfile"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 1n, "a64_fl_sfile"],
    [sym("bl"), "a64_cstr_eq"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_fl_nx"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("cmp-r"), 23n, 24n],
    [sym("bcond"), "ge", ".La_cli_bad"],
    [sym("add-r-lsl"), 16n, 25n, 23n, 3n],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_sfile"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("lbl"), ".La_cli_fl_nx"],
    [sym("add-i"), 23n, 23n, 1n],
    [sym("b"), ".La_cli_fl_lp"],
    [sym("lbl"), ".La_cli_fl_dn"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("bl"), "rt_b_reverse"],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("movz"), 25n, 7n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_compd"],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_dorepl"],
    [sym("bl"), "rt_cli_run_comp_daemon"],
    [sym("b"), ".La_cli_after_call"]
  ];
}

/** Part 8 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: Dispatch --repl-init if specified. */
// local
function xaBeA64TrampStartIrP8(): unknown {
  return [
    [sym("lbl"), ".La_cli_chk_dorepl"],
    [sym("adr-lbl"), 16n, "a64_opt_rinit"],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_dojit"],
    [sym("adr-lbl"), 16n, "a64_opt_rstep"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_rreply"],
    [sym("ldr-x"), 2n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_tsep"],
    [sym("ldr-x"), 3n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_sfile"],
    [sym("ldr-x"), 4n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_raw"],
    [sym("ldr-x"), 5n, 16n, 0n],
    [sym("bl"), "rt_cli_run_repl"],
    [sym("b"), ".La_cli_after_call"],
    [sym("lbl"), ".La_cli_chk_dojit"],
    [sym("adr-lbl"), 16n, "a64_opt_jit_cstr"],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_docall"],
    [sym("bl"), "rt_cli_aln_file_arg"],
    [sym("adr-lbl"), 16n, "a64_opt_call_cstr"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("ldr-x"), 2n, 16n, 0n],
    [sym("bl"), "rt_w2s_jit_cli_exec"],
    [sym("stur-x"), 0n, 29n, -24n],
    [sym("adr-lbl"), 16n, "a64_opt_call_cstr"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("cmp-i"), 1n, 0n],
    [sym("bcond"), "eq", ".La_cli_after_call"],
    [sym("b"), ".La_cli_print_res"],
    [sym("lbl"), ".La_cli_chk_docall"],
    [sym("adr-lbl"), 16n, "a64_opt_call_cstr"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("cmp-i"), 1n, 0n],
    [sym("bcond"), "eq", ".La_cli_after_call"],
    [sym("adr-lbl"), 0n, "xa_exports_table"],
    [sym("bl"), "rt_find_export"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_bad_call"],
    [sym("stur-x"), 0n, 29n, -16n],
    [sym("adr-lbl"), 16n, "a64_opt_bench"],
    [sym("ldr-x"), 23n, 16n, 0n],
    [sym("cmp-i"), 23n, 0n],
    [sym("bcond"), "gt", ".La_cli_have_it"],
    [sym("movz"), 23n, 1n, 0n],
    [sym("lbl"), ".La_cli_have_it"],
    [sym("mov-rr"), 24n, 23n],
    [sym("adr-lbl"), 16n, "a64_opt_bench"],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "le", ".La_cli_blp"],
    [sym("movz"), 0n, 1n, 0n],
    [sym("adr-lbl"), 1n, "a64_bench_t0"],
    [sym("movz"), 8n, 113n, 0n],
    [sym("svc"), 0n],
    [sym("lbl"), ".La_cli_blp"],
    [sym("ldur-x"), 0n, 29n, -16n],
    [sym("adr-lbl"), 16n, "rt_cli_call_args"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("bl"), "rt_apply_list"],
    [sym("stur-x"), 0n, 29n, -24n],
    [sym("sub-i"), 23n, 23n, 1n],
    [sym("cmp-i"), 23n, 0n],
    [sym("bcond"), "gt", ".La_cli_blp"],
    [sym("adr-lbl"), 16n, "a64_opt_bench"],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "le", ".La_cli_print_res"],
    [sym("movz"), 0n, 1n, 0n],
    [sym("adr-lbl"), 1n, "a64_bench_t1"],
    [sym("movz"), 8n, 113n, 0n],
    [sym("svc"), 0n],
    [sym("adr-lbl"), 16n, "a64_bench_t0"],
    [sym("adr-lbl"), 17n, "a64_bench_t1"],
    [sym("ldr-x"), 0n, 17n, 0n],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("sub-r"), 0n, 0n, 1n],
    [sym("movz"), 2n, 51712n, 0n],
    [sym("movk"), 2n, 15258n, 1n],
    [sym("mul"), 0n, 0n, 2n],
    [sym("ldr-x"), 1n, 17n, 8n],
    [sym("ldr-x"), 2n, 16n, 8n],
    [sym("sub-r"), 1n, 1n, 2n],
    [sym("add-r"), 0n, 0n, 1n],
    [sym("movz"), 2n, 1000n, 0n],
    [sym("mul"), 1n, 24n, 2n],
    [sym("udiv"), 0n, 0n, 1n],
    [sym("udiv"), 23n, 0n, 2n],
    [sym("msub"), 24n, 23n, 2n, 0n],
    [sym("movz"), 0n, 2n, 0n],
    [sym("adr-lbl"), 1n, "a64_msg_bench_pfx"],
    [sym("bl"), "a64_write_cstr_raw"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("mov-rr"), 1n, 23n],
    [sym("movz"), 2n, 1n, 0n],
    [sym("bl"), "a64_write_u64"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("adr-lbl"), 1n, "a64_msg_dot"],
    [sym("bl"), "a64_write_cstr_raw"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("mov-rr"), 1n, 24n],
    [sym("movz"), 2n, 3n, 0n],
    [sym("bl"), "a64_write_u64"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("adr-lbl"), 1n, "a64_msg_nl"],
    [sym("bl"), "a64_write_cstr_raw"]
  ];
}

/** Emit/print the generic call result, clean up any JIT buffer, then emit the common epilogue. */
// local
function xaBeA64TrampStartIrP9(): unknown {
  return xaAppendFast(xaBeA64TrampStartResultIr(), xaBeA64TrampStartExitIr());
}

/** Emit the generic dispatcher's result and release any CLI-owned JIT buffer. */
// local
function xaBeA64TrampStartResultIr(): unknown {
  return [
    [sym("lbl"), ".La_cli_print_res"],
    [sym("ldur-x"), 0n, 29n, -24n],
    [sym("adr-lbl"), 16n, "a64_opt_fmtprog"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("cmp-i"), 1n, 0n],
    [sym("bcond"), "eq", ".La_cli_use_raw"],
    [sym("movz"), 1n, 2n, 0n],
    [sym("b"), ".La_cli_raw_ok"],
    [sym("lbl"), ".La_cli_use_raw"],
    [sym("adr-lbl"), 16n, "a64_opt_raw"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("lbl"), ".La_cli_raw_ok"],
    [sym("adr-lbl"), 16n, "a64_opt_out_cstr"],
    [sym("ldr-x"), 2n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_outelf_cstr"],
    [sym("ldr-x"), 3n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_outelfhex_cstr"],
    [sym("ldr-x"), 4n, 16n, 0n],
    [sym("bl"), "rt_cli_emit_result"],
    [sym("bl"), "rt_w2s_jit_cli_cleanup"]
  ];
}

/** Share profile/GC reports, process exit, and startup failure handling across CLI layouts. */
// local
function xaBeA64TrampStartExitIr(): unknown {
  return [
    [sym("lbl"), ".La_cli_after_call"],
    [sym("adr-lbl"), 16n, "a64_opt_profile"],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("adr-lbl"), 16n, "a64_opt_profjson"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("orr-r"), 16n, 0n, 1n],
    [sym("cmp-i"), 16n, 0n],
    [sym("bcond"), "eq", ".La_cli_chk_gcst"],
    [sym("mov-rr"), 0n, 1n],
    [sym("bl"), "rt_print_profile"],
    [sym("lbl"), ".La_cli_chk_gcst"],
    [sym("adr-lbl"), 16n, "a64_opt_gcstats"],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_cli_exit_ret"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("adr-lbl"), 1n, "a64_msg_gccoll_pfx"],
    [sym("bl"), "a64_write_cstr_raw"],
    [sym("ldr-x"), 1n, 28n, 144n],
    [sym("ldr-x"), 2n, 28n, 152n],
    [sym("add-r"), 1n, 1n, 2n],
    [sym("movz"), 0n, 2n, 0n],
    [sym("movz"), 2n, 1n, 0n],
    [sym("bl"), "a64_write_u64"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("adr-lbl"), 1n, "a64_msg_gc_minor"],
    [sym("bl"), "a64_write_cstr_raw"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("ldr-x"), 1n, 28n, 144n],
    [sym("movz"), 2n, 1n, 0n],
    [sym("bl"), "a64_write_u64"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("adr-lbl"), 1n, "a64_msg_gc_major"],
    [sym("bl"), "a64_write_cstr_raw"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("ldr-x"), 1n, 28n, 152n],
    [sym("movz"), 2n, 1n, 0n],
    [sym("bl"), "a64_write_u64"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("adr-lbl"), 1n, "a64_msg_gc_alloc"],
    [sym("bl"), "a64_write_cstr_raw"],
    [sym("ldr-x"), 1n, 28n, 160n],
    [sym("ldr-x"), 2n, 28n, 16n],
    [sym("sub-r"), 3n, 27n, 2n],
    [sym("add-r"), 1n, 1n, 3n],
    [sym("movz"), 0n, 2n, 0n],
    [sym("movz"), 2n, 1n, 0n],
    [sym("bl"), "a64_write_u64"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("adr-lbl"), 1n, "a64_msg_gc_live"],
    [sym("bl"), "a64_write_cstr_raw"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("ldr-x"), 1n, 28n, 168n],
    [sym("movz"), 2n, 1n, 0n],
    [sym("bl"), "a64_write_u64"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("adr-lbl"), 1n, "a64_msg_gc_wswept"],
    [sym("bl"), "a64_write_cstr_raw"],
    [sym("adr-lbl"), 16n, "rt_weak_swept"],
    [sym("ldr-x"), 1n, 16n, 0n],
    [sym("movz"), 0n, 2n, 0n],
    [sym("movz"), 2n, 1n, 0n],
    [sym("bl"), "a64_write_u64"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("adr-lbl"), 1n, "a64_msg_nl"],
    [sym("bl"), "a64_write_cstr_raw"],
    [sym("lbl"), ".La_cli_exit_ret"],
    [sym("and-bm"), 16n, 25n, 0n, 2n],
    [sym("cmp-i"), 16n, 0n],
    [sym("bcond"), "ne", ".La_cli_exit0"],
    [sym("movz"), 16n, 3n, 0n],
    [sym("asrv"), 0n, 25n, 16n],
    [sym("movz"), 8n, 94n, 0n],
    [sym("svc"), 0n],
    [sym("lbl"), ".La_cli_exit0"],
    [sym("movz"), 0n, 0n, 0n],
    [sym("movz"), 8n, 94n, 0n],
    [sym("svc"), 0n],
    [sym("lbl"), ".La_cli_bad_call"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("adr-lbl"), 1n, "a64_msg_bad_call"],
    [sym("bl"), "a64_write_cstr_raw"],
    [sym("movz"), 0n, 1n, 0n],
    [sym("movz"), 8n, 94n, 0n],
    [sym("svc"), 0n],
    [sym("lbl"), ".La_cli_bad"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("adr-lbl"), 1n, "a64_msg_bad_cli"],
    [sym("bl"), "a64_write_cstr_raw"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("movz"), 8n, 94n, 0n],
    [sym("svc"), 0n],
    [sym("lbl"), ".La_m4a_oom"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("adr-lbl"), 1n, "a64_msg_init_oom"],
    [sym("bl"), "a64_write_cstr_raw"],
    [sym("movz"), 0n, 1n, 0n],
    [sym("movz"), 8n, 94n, 0n],
    [sym("svc"), 0n]
  ];
}

/**
 * Emit hand-written AArch64 low-level runtime trampolines: `rt_gc_entry`, `rt_call_clo`,
 * `rt_call_clo_vec` (fixed tail-jump + variadic counted frame), and `rt_clone_thread` (Linux clone syscall 220).
 */
export function xaBeA64TrampCoreIr(): unknown {
  return xaAppendFast(
    xaBeA64TrampCoreIrP1(),
    xaAppendFast(
      xaBeA64TrampCoreIrP2(),
      xaAppendFast(xaBeA64TrampCoreIrP3(), xaAppendFast(xaBeA64TrampCoreIrP4(), xaBeA64TrampCoreIrP5()))
    )
  );
}

/** Part 1 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), starting at: GC entrypoint (counted N=4 frame saving x19..x22). */
// local
function xaBeA64TrampCoreIrP1(): unknown {
  return [
    [sym("lbl"), "rt_gc_entry"],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("sub-i"), 31n, 31n, 48n],
    [sym("movz"), 16n, 4n, 0n],
    [sym("stp-off"), 19n, 16n, 29n, -2n],
    [sym("stp-off"), 21n, 20n, 29n, -4n],
    [sym("stur-x"), 22n, 29n, -40n],
    [sym("bl"), "rt_gc_run"],
    [sym("ldp-off"), 20n, 19n, 29n, -3n],
    [sym("ldp-off"), 22n, 21n, 29n, -5n],
    [sym("mov-rr"), 31n, 29n],
    [sym("ldp-post"), 29n, 30n, 31n, 2n],
    [sym("ret")],
    [sym("lbl"), "rt_call_clo"],
    [sym("and-bm"), 16n, 0n, 0n, 2n],
    [sym("cmp-i"), 16n, 4n],
    [sym("bcond"), "ne", "rt_err_notfn"],
    [sym("ldur-x"), 10n, 0n, 4n],
    [sym("ldur-x"), 11n, 0n, 12n],
    [sym("cmn-i"), 11n, 1n],
    [sym("bcond"), "ne", ".La_cclo_fixed"],
    [sym("mov-rr"), 9n, 0n],
    [sym("mov-rr"), 0n, 1n],
    [sym("mov-rr"), 1n, 2n],
    [sym("br"), 10n],
    [sym("lbl"), ".La_cclo_fixed"],
    [sym("cmp-r"), 1n, 11n],
    [sym("bcond"), "ne", "rt_err_arity_clo"],
    [sym("mov-rr"), 9n, 0n],
    [sym("cmp-i"), 1n, 8n],
    [sym("bcond"), "le", ".La_cclo_regs"],
    [sym("sub-i"), 12n, 1n, 8n],
    [sym("cmp-i"), 12n, 1024n],
    [sym("bcond"), "hi", "rt_err_arity"],
    [sym("str-x"), 12n, 28n, 200n],
    [sym("add-i"), 13n, 28n, 512n],
    [sym("add-i"), 14n, 2n, 64n],
    [sym("movz"), 15n, 0n, 0n],
    [sym("lbl"), ".La_cclo_xloop"],
    [sym("cmp-r"), 15n, 12n],
    [sym("bcond"), "cs", ".La_cclo_regs"],
    [sym("add-r-lsl"), 16n, 14n, 15n, 3n],
    [sym("ldr-x"), 17n, 16n, 0n],
    [sym("add-r-lsl"), 16n, 13n, 15n, 3n],
    [sym("str-x"), 17n, 16n, 0n],
    [sym("add-i"), 15n, 15n, 1n],
    [sym("b"), ".La_cclo_xloop"],
    [sym("lbl"), ".La_cclo_regs"],
    [sym("mov-rr"), 12n, 2n],
    [sym("mov-rr"), 13n, 1n],
    [sym("cmp-i"), 13n, 1n],
    [sym("bcond"), "lt", ".La_cclo_go"],
    [sym("ldr-x"), 0n, 12n, 0n],
    [sym("cmp-i"), 13n, 2n],
    [sym("bcond"), "lt", ".La_cclo_go"],
    [sym("ldr-x"), 1n, 12n, 8n],
    [sym("cmp-i"), 13n, 3n],
    [sym("bcond"), "lt", ".La_cclo_go"],
    [sym("ldr-x"), 2n, 12n, 16n],
    [sym("cmp-i"), 13n, 4n],
    [sym("bcond"), "lt", ".La_cclo_go"],
    [sym("ldr-x"), 3n, 12n, 24n],
    [sym("cmp-i"), 13n, 5n],
    [sym("bcond"), "lt", ".La_cclo_go"],
    [sym("ldr-x"), 4n, 12n, 32n],
    [sym("cmp-i"), 13n, 6n],
    [sym("bcond"), "lt", ".La_cclo_go"],
    [sym("ldr-x"), 5n, 12n, 40n],
    [sym("cmp-i"), 13n, 7n],
    [sym("bcond"), "lt", ".La_cclo_go"],
    [sym("ldr-x"), 6n, 12n, 48n],
    [sym("cmp-i"), 13n, 8n],
    [sym("bcond"), "lt", ".La_cclo_go"],
    [sym("ldr-x"), 7n, 12n, 56n],
    [sym("lbl"), ".La_cclo_go"],
    [sym("br"), 10n],
    [sym("lbl"), "rt_tail_guard"],
    [sym("adr-lbl"), 12n, "rt_tail_guard_ret"],
    [sym("cmp-r"), 30n, 12n],
    [sym("bcond"), "ne", ".La_tg_push_new"],
    [sym("cbz"), 11n, ".La_tg_go"],
    [sym("cmp-i"), 11n, 1n],
    [sym("bcond"), "ne", ".La_tg_upd_b"],
    [sym("ldur-x"), 14n, 29n, -16n],
    [sym("movz"), 15n, 65532n, 0n],
    [sym("movk"), 15n, 255n, 1n],
    [sym("and-r"), 13n, 14n, 15n],
    [sym("ubfm"), 13n, 13n, 39n, 38n],
    [sym("ubfm"), 14n, 14n, 24n, 63n],
    [sym("ubfm"), 14n, 14n, 40n, 39n],
    [sym("orr-r"), 14n, 14n, 13n],
    [sym("movz"), 15n, 256n, 1n],
    [sym("orr-r"), 14n, 14n, 15n],
    [sym("stur-x"), 14n, 29n, -16n],
    [sym("b"), ".La_tg_go"],
    [sym("lbl"), ".La_tg_upd_b"]
  ];
}

/** Part 2 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), starting at: code in 2..23: set bit `code` in mask_B. */
// local
function xaBeA64TrampCoreIrP2(): unknown {
  return [
    [sym("movz"), 13n, 1n, 0n],
    [sym("lslv"), 13n, 13n, 11n],
    [sym("ldur-x"), 14n, 29n, -16n],
    [sym("orr-r"), 14n, 14n, 13n],
    [sym("stur-x"), 14n, 29n, -16n],
    [sym("lbl"), ".La_tg_go"],
    [sym("br"), 10n],
    [sym("lbl"), ".La_tg_push_new"],
    [sym("cbz"), 11n, ".La_tg_push"],
    [sym("cmp-i"), 11n, 1n],
    [sym("bcond"), "ne", ".La_tg_init_b"],
    [sym("movz"), 11n, 256n, 1n],
    [sym("b"), ".La_tg_push"],
    [sym("lbl"), ".La_tg_init_b"],
    [sym("movz"), 13n, 1n, 0n],
    [sym("lslv"), 11n, 13n, 11n],
    [sym("lbl"), ".La_tg_push"],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("sub-i"), 31n, 31n, 16n],
    [sym("movz"), 16n, 0n, 0n],
    [sym("stur-x"), 16n, 29n, -8n],
    [sym("stur-x"), 11n, 29n, -16n],
    [sym("blr"), 10n],
    [sym("lbl"), "rt_tail_guard_ret"],
    [sym("ldur-x"), 14n, 29n, -16n],
    [sym("movz"), 15n, 65532n, 0n],
    [sym("movk"), 15n, 255n, 1n],
    [sym("and-r"), 12n, 14n, 15n],
    [sym("movz"), 11n, 0n, 0n],
    [sym("lbl"), ".La_tg_p1_lp"],
    [sym("cbz"), 12n, ".La_tg_p2"],
    [sym("tbz"), 12n, 0n, ".La_tg_p1_sk"],
    [sym("bl"), "rt_tail_guard_chk"],
    [sym("lbl"), ".La_tg_p1_sk"],
    [sym("ubfm"), 12n, 12n, 1n, 63n],
    [sym("add-i"), 11n, 11n, 1n],
    [sym("b"), ".La_tg_p1_lp"],
    [sym("lbl"), ".La_tg_p2"],
    [sym("tbz"), 14n, 24n, ".La_tg_p3"],
    [sym("movz"), 11n, 1n, 0n],
    [sym("bl"), "rt_tail_guard_chk"],
    [sym("lbl"), ".La_tg_p3"],
    [sym("ubfm"), 12n, 14n, 25n, 63n],
    [sym("movz"), 11n, 0n, 0n],
    [sym("lbl"), ".La_tg_p3_lp"],
    [sym("cbz"), 12n, ".La_tg_done"],
    [sym("tbz"), 12n, 0n, ".La_tg_p3_sk"],
    [sym("bl"), "rt_tail_guard_chk"],
    [sym("lbl"), ".La_tg_p3_sk"],
    [sym("ubfm"), 12n, 12n, 1n, 63n],
    [sym("add-i"), 11n, 11n, 1n],
    [sym("b"), ".La_tg_p3_lp"],
    [sym("lbl"), ".La_tg_done"],
    [sym("str-x"), 31n, 28n, 224n],
    [sym("mov-rr"), 31n, 29n],
    [sym("ldp-post"), 29n, 30n, 31n, 2n],
    [sym("ret")],
    [sym("lbl"), "rt_tail_guard_chk"],
    [sym("str-x"), 31n, 28n, 224n],
    [sym("cbz"), 11n, ".La_tg_ok"],
    [sym("cmp-i"), 11n, 1n],
    [sym("bcond"), "ne", ".La_tg_c6"],
    [sym("and-bm"), 17n, 0n, 0n, 2n],
    [sym("cbz"), 17n, ".La_tg_ok"],
    [sym("b"), "rt_err_i64_val"],
    [sym("lbl"), ".La_tg_c6"],
    [sym("cmp-i"), 11n, 6n],
    [sym("bcond"), "ne", ".La_tg_c17"],
    [sym("cmp-i"), 0n, 7n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("and-bm"), 17n, 0n, 0n, 2n],
    [sym("cmp-i"), 17n, 1n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_c17"],
    [sym("cmp-i"), 11n, 17n],
    [sym("bcond"), "ne", ".La_tg_c7"],
    [sym("and-bm"), 17n, 0n, 0n, 2n],
    [sym("cbz"), 17n, ".La_tg_ok"],
    [sym("cmp-i"), 17n, 6n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("cmp-i"), 17n, 5n],
    [sym("bcond"), "ne", "rt_err_type"],
    [sym("ldur-x"), 17n, 0n, -5n],
    [sym("and-bm"), 17n, 17n, 61n, 4n],
    [sym("cmp-i"), 17n, 216n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_c7"],
    [sym("cmp-i"), 11n, 7n],
    [sym("bcond"), "ne", ".La_tg_tags"],
    [sym("and-bm"), 17n, 0n, 0n, 2n],
    [sym("cmp-i"), 17n, 5n],
    [sym("bcond"), "ne", "rt_err_type"],
    [sym("ldur-x"), 17n, 0n, -5n],
    [sym("and-bm"), 17n, 17n, 61n, 4n],
    [sym("cmp-i"), 17n, 104n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("cmp-i"), 17n, 120n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("cmp-i"), 17n, 152n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_tags"],
    [sym("and-bm"), 17n, 0n, 0n, 2n],
    [sym("cmp-i"), 11n, 3n],
    [sym("bcond"), "ne", ".La_tg_t4"],
    [sym("cmp-i"), 17n, 2n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_t4"],
    [sym("cmp-i"), 11n, 4n],
    [sym("bcond"), "ne", ".La_tg_t5"],
    [sym("cmp-i"), 17n, 3n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_t5"],
    [sym("cmp-i"), 11n, 5n],
    [sym("bcond"), "ne", ".La_tg_t9"]
  ];
}

/** Part 3 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), continuing into: Vector closure trampoline: rt_call_clo_vec(x0=clo, x1=args_vec) -> x0... */
// local
function xaBeA64TrampCoreIrP3(): unknown {
  return [
    [sym("cmp-i"), 17n, 1n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_t9"],
    [sym("cmp-i"), 11n, 9n],
    [sym("bcond"), "ne", ".La_tg_t18"],
    [sym("cmp-i"), 17n, 4n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_t18"],
    [sym("cmp-i"), 11n, 18n],
    [sym("bcond"), "ne", ".La_tg_sub"],
    [sym("cmp-i"), 17n, 6n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_sub"],
    [sym("cmp-i"), 17n, 5n],
    [sym("bcond"), "ne", "rt_err_type"],
    [sym("ldur-x"), 17n, 0n, -5n],
    [sym("and-bm"), 17n, 17n, 61n, 4n],
    [sym("cmp-i"), 11n, 2n],
    [sym("bcond"), "ne", ".La_tg_s8"],
    [sym("cmp-i"), 17n, 216n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_s8"],
    [sym("cmp-i"), 11n, 8n],
    [sym("bcond"), "ne", ".La_tg_s10"],
    [sym("cmp-i"), 17n, 168n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_s10"],
    [sym("cmp-i"), 11n, 10n],
    [sym("bcond"), "ne", ".La_tg_s11"],
    [sym("cmp-i"), 17n, 200n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_s11"],
    [sym("cmp-i"), 11n, 11n],
    [sym("bcond"), "ne", ".La_tg_s12"],
    [sym("cmp-i"), 17n, 72n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_s12"],
    [sym("cmp-i"), 11n, 12n],
    [sym("bcond"), "ne", ".La_tg_s13"],
    [sym("cmp-i"), 17n, 136n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_s13"],
    [sym("cmp-i"), 11n, 13n],
    [sym("bcond"), "ne", ".La_tg_s14"],
    [sym("cmp-i"), 17n, 56n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_s14"],
    [sym("cmp-i"), 11n, 14n],
    [sym("bcond"), "ne", ".La_tg_s15"],
    [sym("cmp-i"), 17n, 88n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_s15"],
    [sym("cmp-i"), 11n, 15n],
    [sym("bcond"), "ne", ".La_tg_s16"],
    [sym("cmp-i"), 17n, 184n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_s16"],
    [sym("cmp-i"), 11n, 16n],
    [sym("bcond"), "ne", ".La_tg_s19"],
    [sym("cmp-i"), 17n, 248n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_s19"],
    [sym("cmp-i"), 11n, 19n],
    [sym("bcond"), "ne", ".La_tg_s20"],
    [sym("cmp-i"), 17n, 176n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_s20"],
    [sym("cmp-i"), 11n, 20n],
    [sym("bcond"), "ne", ".La_tg_s21"],
    [sym("cmp-i"), 17n, 120n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_s21"],
    [sym("cmp-i"), 11n, 21n],
    [sym("bcond"), "ne", ".La_tg_s22"],
    [sym("cmp-i"), 17n, 152n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_s22"],
    [sym("cmp-i"), 11n, 22n],
    [sym("bcond"), "ne", ".La_tg_s23"],
    [sym("cmp-i"), 17n, 64n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_s23"],
    [sym("cmp-i"), 11n, 23n],
    [sym("bcond"), "ne", "rt_err_type"],
    [sym("cmp-i"), 17n, 96n],
    [sym("bcond"), "eq", ".La_tg_ok"],
    [sym("b"), "rt_err_type"],
    [sym("lbl"), ".La_tg_ok"],
    [sym("ret")],
    [sym("lbl"), "rt_call_clo_vec"],
    [sym("and-bm"), 16n, 0n, 0n, 2n],
    [sym("cmp-i"), 16n, 4n],
    [sym("bcond"), "ne", "rt_err_notfn"],
    [sym("and-bm"), 16n, 1n, 0n, 2n],
    [sym("cmp-i"), 16n, 5n],
    [sym("bcond"), "ne", "rt_err_not_vec"],
    [sym("ldur-x"), 16n, 1n, -5n],
    [sym("and-bm"), 16n, 16n, 61n, 4n],
    [sym("cmp-i"), 16n, 104n],
    [sym("bcond"), "ne", "rt_err_not_vec"],
    [sym("ldur-x"), 10n, 0n, 4n],
    [sym("ldur-x"), 11n, 0n, 12n],
    [sym("ldur-x"), 12n, 1n, 3n],
    [sym("add-i"), 13n, 1n, 11n],
    [sym("cmp-i"), 12n, 1032n],
    [sym("bcond"), "hi", "rt_err_arity"],
    [sym("cmn-i"), 11n, 1n],
    [sym("bcond"), "eq", ".La_ccv_var"]
  ];
}

/** Part 4 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), starting at: Fixed-arity tail-jump path. */
// local
function xaBeA64TrampCoreIrP4(): unknown {
  return [
    [sym("cmp-r"), 12n, 11n],
    [sym("bcond"), "ne", ".La_ccv_arerr"],
    [sym("mov-rr"), 9n, 0n],
    [sym("cmp-i"), 12n, 8n],
    [sym("bcond"), "le", ".La_ccv_regs"],
    [sym("sub-i"), 14n, 12n, 8n],
    [sym("str-x"), 14n, 28n, 200n],
    [sym("add-i"), 15n, 28n, 512n],
    [sym("add-i"), 16n, 13n, 64n],
    [sym("movz"), 17n, 0n, 0n],
    [sym("lbl"), ".La_ccv_xlp"],
    [sym("cmp-r"), 17n, 14n],
    [sym("bcond"), "cs", ".La_ccv_regs"],
    [sym("add-r-lsl"), 0n, 16n, 17n, 3n],
    [sym("ldr-x"), 1n, 0n, 0n],
    [sym("add-r-lsl"), 0n, 15n, 17n, 3n],
    [sym("str-x"), 1n, 0n, 0n],
    [sym("add-i"), 17n, 17n, 1n],
    [sym("b"), ".La_ccv_xlp"],
    [sym("lbl"), ".La_ccv_regs"],
    [sym("cmp-i"), 12n, 1n],
    [sym("bcond"), "lt", ".La_ccv_go"],
    [sym("ldr-x"), 0n, 13n, 0n],
    [sym("cmp-i"), 12n, 2n],
    [sym("bcond"), "lt", ".La_ccv_go"],
    [sym("ldr-x"), 1n, 13n, 8n],
    [sym("cmp-i"), 12n, 3n],
    [sym("bcond"), "lt", ".La_ccv_go"],
    [sym("ldr-x"), 2n, 13n, 16n],
    [sym("cmp-i"), 12n, 4n],
    [sym("bcond"), "lt", ".La_ccv_go"],
    [sym("ldr-x"), 3n, 13n, 24n],
    [sym("cmp-i"), 12n, 5n],
    [sym("bcond"), "lt", ".La_ccv_go"],
    [sym("ldr-x"), 4n, 13n, 32n],
    [sym("cmp-i"), 12n, 6n],
    [sym("bcond"), "lt", ".La_ccv_go"],
    [sym("ldr-x"), 5n, 13n, 40n],
    [sym("cmp-i"), 12n, 7n],
    [sym("bcond"), "lt", ".La_ccv_go"],
    [sym("ldr-x"), 6n, 13n, 48n],
    [sym("cmp-i"), 12n, 8n],
    [sym("bcond"), "lt", ".La_ccv_go"],
    [sym("ldr-x"), 7n, 13n, 56n],
    [sym("lbl"), ".La_ccv_go"],
    [sym("br"), 10n],
    [sym("lbl"), ".La_ccv_arerr"],
    [sym("mov-rr"), 1n, 12n],
    [sym("b"), "rt_err_arity_clo"],
    [sym("lbl"), ".La_ccv_var"],
    [sym("orr-bm"), 14n, 12n, 0n, 0n],
    [sym("add-i"), 15n, 14n, 1n],
    [sym("movz"), 16n, 3n, 0n],
    [sym("lslv"), 15n, 15n, 16n],
    [sym("ldr-x"), 16n, 28n, 504n],
    [sym("cmp-i"), 16n, 0n],
    [sym("bcond"), "eq", ".La_ccv_stk_ok"],
    [sym("add-i"), 16n, 16n, 16n],
    [sym("add-r"), 16n, 16n, 15n],
    [sym("cmp-sp"), 31n, 16n],
    [sym("bcond"), "ls", "rt_sb_stack_err"],
    [sym("lbl"), ".La_ccv_stk_ok"],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("sub-ext"), 31n, 31n, 15n],
    [sym("stur-x"), 14n, 29n, -8n],
    [sym("movz"), 16n, 7n, 0n],
    [sym("stur-x"), 16n, 29n, -16n],
    [sym("movz"), 15n, 0n, 0n],
    [sym("lbl"), ".La_ccv_vlp"],
    [sym("cmp-r"), 15n, 12n],
    [sym("bcond"), "cs", ".La_ccv_vcall"],
    [sym("add-r-lsl"), 16n, 13n, 15n, 3n],
    [sym("ldr-x"), 17n, 16n, 0n],
    [sym("movz"), 16n, 3n, 0n],
    [sym("lslv"), 16n, 15n, 16n],
    [sym("add-ext"), 16n, 31n, 16n],
    [sym("str-x"), 17n, 16n, 0n],
    [sym("add-i"), 15n, 15n, 1n],
    [sym("b"), ".La_ccv_vlp"],
    [sym("lbl"), ".La_ccv_vcall"],
    [sym("mov-rr"), 9n, 0n],
    [sym("mov-rr"), 0n, 12n],
    [sym("mov-rr"), 1n, 31n],
    [sym("blr"), 10n],
    [sym("ldr-x"), 16n, 28n, 224n],
    [sym("cmp-r"), 16n, 29n],
    [sym("bcond"), "ne", ".La_ccv_nomv"],
    [sym("ldr-x"), 16n, 29n, 0n],
    [sym("str-x"), 16n, 28n, 224n],
    [sym("lbl"), ".La_ccv_nomv"],
    [sym("mov-rr"), 31n, 29n],
    [sym("ldp-post"), 29n, 30n, 31n, 2n],
    [sym("ret")],
    [sym("lbl"), "rt_clone_thread"],
    [sym("and-bm"), 2n, 2n, 60n, 59n],
    [sym("sub-i"), 9n, 2n, 32n],
    [sym("str-x"), 0n, 9n, 0n],
    [sym("str-x"), 1n, 9n, 8n],
    [sym("str-x"), 3n, 9n, 16n],
    [sym("str-x"), 31n, 9n, 24n]
  ];
}

/** Part 5 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), starting at: clone(CLONE_VM|CLONE_FS|CLONE_FILES|CLONE_SIGHAND|CLONE_THREAD|CLONE_... */
// local
function xaBeA64TrampCoreIrP5(): unknown {
  return [
    [sym("movz"), 0n, 3840n, 0n],
    [sym("movk"), 0n, 5n, 1n],
    [sym("mov-rr"), 1n, 9n],
    [sym("movz"), 2n, 0n, 0n],
    [sym("movz"), 3n, 0n, 0n],
    [sym("movz"), 4n, 0n, 0n],
    [sym("movz"), 8n, 220n, 0n],
    [sym("svc"), 0n],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "eq", ".La_clone_child"],
    [sym("ret")],
    [sym("lbl"), ".La_clone_child"],
    [sym("ldr-x"), 9n, 31n, 0n],
    [sym("ldr-x"), 0n, 31n, 8n],
    [sym("ldr-x"), 28n, 31n, 16n],
    [sym("add-i"), 31n, 31n, 32n],
    [sym("msr-tpidr"), 28n],
    [sym("str-x"), 28n, 28n, 0n],
    [sym("movz"), 29n, 0n, 0n],
    [sym("movz"), 19n, 7n, 0n],
    [sym("movz"), 20n, 7n, 0n],
    [sym("movz"), 21n, 7n, 0n],
    [sym("movz"), 22n, 7n, 0n],
    [sym("ldr-x"), 27n, 28n, 16n],
    [sym("ldr-x"), 26n, 28n, 24n],
    [sym("ldr-x"), 16n, 28n, 504n],
    [sym("cmp-i"), 16n, 0n],
    [sym("bcond"), "ne", ".La_clone_sg_ok"],
    [sym("sub-i12"), 16n, 31n, 64n],
    [sym("str-x"), 16n, 28n, 504n],
    [sym("lbl"), ".La_clone_sg_ok"],
    [sym("blr"), 9n],
    [sym("movz"), 0n, 0n, 0n],
    [sym("movz"), 8n, 93n, 0n],
    [sym("svc"), 0n]
  ];
}

/**
 * Emit AArch64 error-boundary and non-local return trampolines: `rt_b_xa_try`, `rt_try_catch`,
 * `rt_bad_ret`, and `rt_unwind_return` (saving/restoring callee regs, catch barrier, and arena depth).
 */
export function xaBeA64TrampTryIr(): unknown {
  return xaBeA64TrampTryIrOpts(null);
}

/**
 * Emit the AArch64 try trampolines. ffi-p (relocatable objects with C FFI or --lib) also saves TC[70064]
 * (ffi-cleanup-top) at try entry in the free frame slot [x29-248] and, when the try catches a trap, unwinds the
 * c-str buffers marshaled inside the thunk back to that saved top (static builds keep the plain trampoline).
 */
export function xaBeA64TrampTryIrOpts(ffiP: unknown): unknown {
  return xaAppendFast(
    xaBeA64TrampTryIrA(),
    xaAppendFast(
      (
        al_truthy(ffiP)
          ? [[sym("add-i12"), 16n, 28n, 17n], [sym("ldr-x"), 16n, 16n, 432n], [sym("stur-x"), 16n, 29n, -248n]]
          : null
      ),
      xaAppendFast(
        xaBeA64TrampTryIrB(),
        xaAppendFast((al_truthy(ffiP) ? xaBeA64TrampTryFfiUnwind() : null), xaBeA64TrampTryIrC())
      )
    )
  );
}

/** On a caught trap, unwind the c-str cleanup list (TC[70064]) back to the top saved at try entry. */
export function xaBeA64TrampTryFfiUnwind(): unknown {
  return [
    [sym("add-i12"), 16n, 28n, 17n],
    [sym("ldr-x"), 16n, 16n, 432n],
    [sym("ldur-x"), 0n, 29n, -248n],
    [sym("cmp-r"), 16n, 0n],
    [sym("bcond"), "eq", ".La_try_noffi"],
    [sym("bl"), "rt_ffi_cleanup_unwind"],
    [sym("lbl"), ".La_try_noffi"]
  ];
}

/** Try trampoline segment A: rt_b_xa_try entry, frame setup, and the callee-saved register and TC state saves. */
export function xaBeA64TrampTryIrA(): unknown {
  return [
    [sym("lbl"), "rt_b_xa_try"],
    [sym("ldr-x"), 16n, 28n, 320n],
    [sym("cmp-i"), 16n, 0n],
    [sym("bcond"), "eq", ".La_try_mok"],
    [sym("cmp-i"), 16n, 3n],
    [sym("bcond"), "ne", ".La_try_nested_err"],
    [sym("lbl"), ".La_try_mok"],
    [sym("and-bm"), 16n, 0n, 0n, 2n],
    [sym("cmp-i"), 16n, 4n],
    [sym("bcond"), "ne", ".La_try_notfn"],
    [sym("ldr-x"), 16n, 28n, 504n],
    [sym("cmp-sp"), 31n, 16n],
    [sym("bcond"), "ls", "rt_sb_stack_err"],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("sub-i"), 31n, 31n, 320n],
    [sym("movz"), 16n, 6n, 0n],
    [sym("stur-x"), 16n, 29n, -8n],
    [sym("stur-x"), 19n, 29n, -16n],
    [sym("stur-x"), 20n, 29n, -24n],
    [sym("stur-x"), 21n, 29n, -32n],
    [sym("stur-x"), 22n, 29n, -40n],
    [sym("stur-x"), 0n, 29n, -48n],
    [sym("movz"), 16n, 7n, 0n],
    [sym("stur-x"), 16n, 29n, -56n],
    [sym("stur-x"), 23n, 29n, -64n],
    [sym("stur-x"), 24n, 29n, -72n],
    [sym("stur-x"), 25n, 29n, -80n],
    [sym("stur-d"), 8n, 29n, -88n],
    [sym("stur-d"), 9n, 29n, -96n],
    [sym("stur-d"), 10n, 29n, -104n],
    [sym("stur-d"), 11n, 29n, -112n],
    [sym("stur-d"), 12n, 29n, -120n],
    [sym("stur-d"), 13n, 29n, -128n],
    [sym("stur-d"), 14n, 29n, -136n],
    [sym("stur-d"), 15n, 29n, -144n],
    [sym("ldr-x"), 16n, 28n, 320n],
    [sym("stur-x"), 16n, 29n, -152n],
    [sym("ldr-x"), 16n, 28n, 344n],
    [sym("stur-x"), 16n, 29n, -160n],
    [sym("ldr-x"), 16n, 28n, 352n],
    [sym("stur-x"), 16n, 29n, -168n],
    [sym("ldr-x"), 16n, 28n, 360n],
    [sym("stur-x"), 16n, 29n, -176n],
    [sym("ldr-x"), 16n, 28n, 376n],
    [sym("stur-x"), 16n, 29n, -184n],
    [sym("ldr-x"), 16n, 28n, 384n],
    [sym("stur-x"), 16n, 29n, -192n],
    [sym("ldr-x"), 16n, 28n, 392n],
    [sym("stur-x"), 16n, 29n, -200n],
    [sym("ldr-x"), 16n, 28n, 208n],
    [sym("stur-x"), 16n, 29n, -208n],
    [sym("ldr-x"), 16n, 28n, 224n],
    [sym("stur-x"), 16n, 29n, -216n],
    [sym("ldr-x"), 16n, 28n, 504n],
    [sym("stur-x"), 16n, 29n, -224n],
    [sym("ldr-x"), 16n, 28n, 496n],
    [sym("stur-x"), 16n, 29n, -240n],
    [sym("add-i12"), 17n, 28n, 15n],
    [sym("ldr-x"), 16n, 17n, 4056n],
    [sym("stur-x"), 16n, 29n, -232n]
  ];
}

/**
 * Try trampoline segment B: catch barrier and handler install, thunk call, normal-return restore, and the
 * rt_try_catch TC restore.
 */
export function xaBeA64TrampTryIrB(): unknown {
  return xaAppendFast(xaBeA64TrampTryIrBP1(), xaBeA64TrampTryIrBP2());
}

/** Part 1 of 2 of the `xa-be-a64-tramp-try-ir-b` instruction list (concatenated in order), continuing into: Install catch barrier record on [x28+208] BEFORE publishing new unwin... */
// local
function xaBeA64TrampTryIrBP1(): unknown {
  return [
    [sym("ldr-x"), 16n, 17n, 1960n],
    [sym("str-x"), 16n, 31n, 0n],
    [sym("ldr-x"), 16n, 17n, 4088n],
    [sym("str-x"), 16n, 31n, 8n],
    [sym("ldr-x"), 16n, 17n, 1968n],
    [sym("str-x"), 16n, 31n, 24n],
    [sym("add-i12"), 17n, 28n, 17n],
    [sym("ldr-x"), 16n, 17n, 64n],
    [sym("str-x"), 16n, 31n, 16n],
    [sym("ldr-x"), 16n, 17n, 24n],
    [sym("str-x"), 16n, 31n, 32n],
    [sym("ldr-x"), 16n, 17n, 32n],
    [sym("str-x"), 16n, 31n, 40n],
    [sym("ldr-x"), 16n, 17n, 40n],
    [sym("str-x"), 16n, 31n, 48n],
    [sym("ldr-x"), 16n, 17n, 48n],
    [sym("str-x"), 16n, 31n, 56n],
    [sym("ldr-x"), 16n, 17n, 56n],
    [sym("str-x"), 16n, 31n, 64n],
    [sym("ldr-x"), 9n, 28n, 208n],
    [sym("cmp-i"), 9n, 0n],
    [sym("bcond"), "eq", ".La_try_cb_zero"],
    [sym("add-i"), 10n, 9n, 32n],
    [sym("add-i12"), 11n, 28n, 15n],
    [sym("add-i"), 11n, 11n, 1952n],
    [sym("cmp-r"), 10n, 11n],
    [sym("bcond"), "ne", ".La_try_cb_nj"],
    [sym("add-i12"), 10n, 28n, 16n],
    [sym("add-i"), 10n, 10n, 1088n],
    [sym("b"), ".La_try_cb_push"],
    [sym("lbl"), ".La_try_cb_nj"],
    [sym("add-i12"), 11n, 28n, 17n],
    [sym("cmp-r"), 10n, 11n],
    [sym("bcond"), "cs", "rt_err_catch_depth"],
    [sym("b"), ".La_try_cb_push"],
    [sym("lbl"), ".La_try_cb_zero"],
    [sym("add-i12"), 10n, 28n, 2n],
    [sym("add-i"), 10n, 10n, 512n],
    [sym("lbl"), ".La_try_cb_push"],
    [sym("str-x"), 9n, 10n, 0n],
    [sym("str-x"), 29n, 10n, 8n],
    [sym("mov-rr"), 16n, 31n],
    [sym("str-x"), 16n, 10n, 16n],
    [sym("adr-lbl"), 16n, "rt_bad_ret"],
    [sym("str-x"), 16n, 10n, 24n],
    [sym("str-x"), 10n, 28n, 208n],
    [sym("str-x"), 29n, 28n, 344n],
    [sym("mov-rr"), 16n, 31n],
    [sym("str-x"), 16n, 28n, 352n],
    [sym("adr-lbl"), 16n, "rt_try_catch"],
    [sym("str-x"), 16n, 28n, 360n],
    [sym("str-x"), 23n, 28n, 376n],
    [sym("str-x"), 24n, 28n, 384n],
    [sym("str-x"), 25n, 28n, 392n],
    [sym("add-i12"), 17n, 28n, 17n],
    [sym("str-x"), 31n, 17n, 24n],
    [sym("str-x"), 31n, 17n, 32n],
    [sym("str-x"), 31n, 17n, 40n],
    [sym("str-x"), 31n, 17n, 48n],
    [sym("str-x"), 31n, 17n, 56n],
    [sym("str-x"), 31n, 17n, 64n],
    [sym("ldr-x"), 16n, 28n, 400n],
    [sym("add-i12"), 17n, 28n, 15n],
    [sym("str-x"), 16n, 17n, 1968n],
    [sym("sub-i12"), 16n, 31n, 256n],
    [sym("mov-rr"), 17n, 31n],
    [sym("cmp-r"), 16n, 17n],
    [sym("bcond"), "cc", ".La_try_nw"],
    [sym("movz"), 16n, 0n, 0n],
    [sym("lbl"), ".La_try_nw"],
    [sym("ldr-x"), 17n, 28n, 504n],
    [sym("cmp-i"), 17n, 0n],
    [sym("bcond"), "eq", ".La_try_fok"],
    [sym("cmp-r"), 16n, 17n],
    [sym("bcond"), "cs", ".La_try_fok"],
    [sym("mov-rr"), 16n, 17n],
    [sym("lbl"), ".La_try_fok"],
    [sym("str-x"), 16n, 28n, 504n],
    [sym("movz"), 16n, 3n, 0n],
    [sym("str-x"), 16n, 28n, 320n],
    [sym("ldur-x"), 0n, 29n, -48n],
    [sym("movz"), 1n, 0n, 0n],
    [sym("mov-rr"), 2n, 31n],
    [sym("bl"), "rt_call_clo"]
  ];
}

/** Part 2 of 2 of the `xa-be-a64-tramp-try-ir-b` instruction list (concatenated in order), starting at: Normal return. */
// local
function xaBeA64TrampTryIrBP2(): unknown {
  return [
    [sym("stur-x"), 0n, 29n, -48n],
    [sym("ldur-x"), 16n, 29n, -152n],
    [sym("str-x"), 16n, 28n, 320n],
    [sym("ldur-x"), 16n, 29n, -160n],
    [sym("str-x"), 16n, 28n, 344n],
    [sym("ldur-x"), 16n, 29n, -168n],
    [sym("str-x"), 16n, 28n, 352n],
    [sym("ldur-x"), 16n, 29n, -176n],
    [sym("str-x"), 16n, 28n, 360n],
    [sym("ldur-x"), 16n, 29n, -184n],
    [sym("str-x"), 16n, 28n, 376n],
    [sym("ldur-x"), 16n, 29n, -192n],
    [sym("str-x"), 16n, 28n, 384n],
    [sym("ldur-x"), 16n, 29n, -200n],
    [sym("str-x"), 16n, 28n, 392n],
    [sym("ldur-x"), 16n, 29n, -208n],
    [sym("str-x"), 16n, 28n, 208n],
    [sym("ldur-x"), 16n, 29n, -216n],
    [sym("str-x"), 16n, 28n, 224n],
    [sym("ldur-x"), 16n, 29n, -224n],
    [sym("str-x"), 16n, 28n, 504n],
    [sym("ldur-x"), 16n, 29n, -240n],
    [sym("str-x"), 16n, 28n, 496n],
    [sym("add-i12"), 17n, 28n, 15n],
    [sym("ldr-x"), 16n, 31n, 0n],
    [sym("str-x"), 16n, 17n, 1960n],
    [sym("ldr-x"), 16n, 31n, 8n],
    [sym("str-x"), 16n, 17n, 4088n],
    [sym("ldr-x"), 16n, 31n, 24n],
    [sym("str-x"), 16n, 17n, 1968n],
    [sym("add-i12"), 17n, 28n, 17n],
    [sym("ldr-x"), 16n, 31n, 16n],
    [sym("str-x"), 16n, 17n, 64n],
    [sym("ldr-x"), 16n, 31n, 32n],
    [sym("str-x"), 16n, 17n, 24n],
    [sym("ldr-x"), 16n, 31n, 40n],
    [sym("str-x"), 16n, 17n, 32n],
    [sym("ldr-x"), 16n, 31n, 48n],
    [sym("str-x"), 16n, 17n, 40n],
    [sym("ldr-x"), 16n, 31n, 56n],
    [sym("str-x"), 16n, 17n, 48n],
    [sym("ldr-x"), 16n, 31n, 64n],
    [sym("str-x"), 16n, 17n, 56n],
    [sym("str-x"), 31n, 28n, 200n],
    [sym("adr-lbl"), 0n, "a64_str_ok_raw"],
    [sym("movz"), 1n, 2n, 0n],
    [sym("bl"), "rt_intern_buf"],
    [sym("stur-x"), 0n, 29n, -56n],
    [sym("b"), ".La_try_mkvec"],
    [sym("lbl"), "rt_try_catch"],
    [sym("ldr-x"), 29n, 28n, 344n],
    [sym("ldr-x"), 16n, 28n, 352n],
    [sym("mov-rr"), 31n, 16n],
    [sym("ldur-x"), 19n, 29n, -16n],
    [sym("ldur-x"), 20n, 29n, -24n],
    [sym("ldur-x"), 21n, 29n, -32n],
    [sym("ldur-x"), 22n, 29n, -40n],
    [sym("stur-x"), 0n, 29n, -48n],
    [sym("ldur-x"), 16n, 29n, -152n],
    [sym("str-x"), 16n, 28n, 320n],
    [sym("ldur-x"), 16n, 29n, -160n],
    [sym("str-x"), 16n, 28n, 344n],
    [sym("ldur-x"), 16n, 29n, -168n],
    [sym("str-x"), 16n, 28n, 352n],
    [sym("ldur-x"), 16n, 29n, -176n],
    [sym("str-x"), 16n, 28n, 360n],
    [sym("ldur-x"), 16n, 29n, -184n],
    [sym("str-x"), 16n, 28n, 376n],
    [sym("ldur-x"), 16n, 29n, -192n],
    [sym("str-x"), 16n, 28n, 384n],
    [sym("ldur-x"), 16n, 29n, -200n],
    [sym("str-x"), 16n, 28n, 392n],
    [sym("ldur-x"), 16n, 29n, -208n],
    [sym("str-x"), 16n, 28n, 208n],
    [sym("ldur-x"), 16n, 29n, -216n],
    [sym("str-x"), 16n, 28n, 224n],
    [sym("ldur-x"), 16n, 29n, -224n],
    [sym("str-x"), 16n, 28n, 504n],
    [sym("ldur-x"), 16n, 29n, -240n],
    [sym("str-x"), 16n, 28n, 496n],
    [sym("add-i12"), 17n, 28n, 15n],
    [sym("ldr-x"), 16n, 31n, 0n],
    [sym("str-x"), 16n, 17n, 1960n],
    [sym("ldr-x"), 16n, 31n, 8n],
    [sym("str-x"), 16n, 17n, 4088n],
    [sym("ldr-x"), 16n, 31n, 24n],
    [sym("str-x"), 16n, 17n, 1968n],
    [sym("add-i12"), 17n, 28n, 17n],
    [sym("ldr-x"), 16n, 31n, 16n],
    [sym("str-x"), 16n, 17n, 64n],
    [sym("ldr-x"), 16n, 31n, 32n],
    [sym("str-x"), 16n, 17n, 24n],
    [sym("ldr-x"), 16n, 31n, 40n],
    [sym("str-x"), 16n, 17n, 32n],
    [sym("ldr-x"), 16n, 31n, 48n],
    [sym("str-x"), 16n, 17n, 40n],
    [sym("ldr-x"), 16n, 31n, 56n],
    [sym("str-x"), 16n, 17n, 48n],
    [sym("ldr-x"), 16n, 31n, 64n],
    [sym("str-x"), 16n, 17n, 56n],
    [sym("str-x"), 31n, 28n, 200n]
  ];
}

/** Try trampoline segment C: arena unwind, result vector build, epilogue, rt_bad_ret, and rt_unwind_return. */
export function xaBeA64TrampTryIrC(): unknown {
  return [
    [sym("add-i12"), 16n, 28n, 15n],
    [sym("ldr-x"), 16n, 16n, 4056n],
    [sym("ldur-x"), 17n, 29n, -232n],
    [sym("cmp-r"), 16n, 17n],
    [sym("bcond"), "ls", ".La_try_noar"],
    [sym("mov-rr"), 0n, 29n],
    [sym("movz"), 1n, 0n, 0n],
    [sym("bl"), "rt_arena_unwind_to"],
    [sym("lbl"), ".La_try_noar"],
    [sym("adr-lbl"), 0n, "a64_str_err_raw"],
    [sym("movz"), 1n, 3n, 0n],
    [sym("bl"), "rt_intern_buf"],
    [sym("stur-x"), 0n, 29n, -56n],
    [sym("lbl"), ".La_try_mkvec"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("sub-i"), 1n, 29n, 56n],
    [sym("bl"), "rt_b_vec"],
    [sym("ldp-off"), 20n, 19n, 29n, -3n],
    [sym("ldp-off"), 22n, 21n, 29n, -5n],
    [sym("ldur-x"), 23n, 29n, -64n],
    [sym("ldp-off"), 25n, 24n, 29n, -10n],
    [sym("ldp-d-off"), 9n, 8n, 29n, -12n],
    [sym("ldp-d-off"), 11n, 10n, 29n, -14n],
    [sym("ldp-d-off"), 13n, 12n, 29n, -16n],
    [sym("ldp-d-off"), 15n, 14n, 29n, -18n],
    [sym("mov-rr"), 31n, 29n],
    [sym("ldp-post"), 29n, 30n, 31n, 2n],
    [sym("ret")],
    [sym("lbl"), ".La_try_notfn"],
    [sym("adr-lbl"), 0n, "a64_d_msg_bad_try"],
    [sym("add-i"), 0n, 0n, 2n],
    [sym("b"), "rt_fatal_str"],
    [sym("lbl"), ".La_try_nested_err"],
    [sym("adr-lbl"), 0n, "a64_d_msg_sb_try"],
    [sym("add-i"), 0n, 0n, 2n],
    [sym("b"), "rt_fatal_str"],
    [sym("lbl"), "rt_bad_ret"],
    [sym("adr-lbl"), 0n, "a64_d_msg_bad_ret"],
    [sym("add-i"), 0n, 0n, 2n],
    [sym("b"), "rt_fatal_str"],
    [sym("lbl"), "rt_unwind_return"],
    [sym("ldr-x"), 9n, 28n, 208n],
    [sym("cmp-i"), 9n, 0n],
    [sym("bcond"), "eq", "rt_bad_ret"],
    [sym("add-i12"), 16n, 28n, 15n],
    [sym("ldr-x"), 16n, 16n, 4056n],
    [sym("cmp-i"), 16n, 0n],
    [sym("bcond"), "eq", ".La_ur_noarena"],
    [sym("stp-pre"), 0n, 9n, 31n, -2n],
    [sym("ldr-x"), 0n, 9n, 8n],
    [sym("mov-rr"), 1n, 9n],
    [sym("bl"), "rt_arena_unwind_to"],
    [sym("ldp-post"), 0n, 9n, 31n, 2n],
    [sym("lbl"), ".La_ur_noarena"],
    [sym("ldr-x"), 10n, 9n, 0n],
    [sym("str-x"), 10n, 28n, 208n],
    [sym("ldr-x"), 29n, 9n, 8n],
    [sym("ldr-x"), 16n, 9n, 16n],
    [sym("mov-rr"), 31n, 16n],
    [sym("str-x"), 31n, 28n, 224n],
    [sym("ldr-x"), 16n, 9n, 24n],
    [sym("br"), 16n]
  ];
}

/** Compact non-JIT AArch64 `rt_sb_longjmp` + raw-mode `rt_jit_invoke_tramp` (omits 1.6 KB sandbox JIT handler). */
export function xaBeA64TrampSbRawIr(sbljP: unknown, shaniP: unknown, crc32cP: unknown, cpuDetP: unknown): unknown {
  return xaAppendFast(
    (
      al_truthy(sbljP)
        ? [
          [sym("lbl"), "rt_jit_invoke_tramp"],
          [sym("cbnz"), 3n, ".La_jit_raw_deny"],
          [sym("mov-rr"), 10n, 0n],
          [sym("movz"), 16n, 0n, 0n],
          [sym("str-x"), 16n, 28n, 200n],
          [sym("cmp-i"), 1n, 8n],
          [sym("bcond"), "gt", "rt_err_arity"],
          [sym("b"), ".La_cclo_regs"],
          [sym("lbl"), ".La_jit_raw_deny"],
          [sym("movz"), 0n, 7n, 0n],
          [sym("ret")],
          [sym("lbl"), "rt_sb_longjmp"],
          [sym("ldr-x"), 29n, 28n, 344n],
          [sym("ldr-x"), 16n, 28n, 352n],
          [sym("mov-rr"), 31n, 16n],
          [sym("ldr-x"), 23n, 28n, 376n],
          [sym("ldr-x"), 24n, 28n, 384n],
          [sym("ldr-x"), 25n, 28n, 392n],
          [sym("ldr-x"), 16n, 28n, 360n],
          [sym("br"), 16n]
        ]
        : null
    ),
    xaAppendFast(
      (al_truthy(shaniP) ? xaBeA64TrampSha256HwIr() : null),
      xaAppendFast(
        (al_truthy(crc32cP) ? xaBeA64TrampCrc32cHwIr() : null),
        (al_truthy(cpuDetP) ? xaBeA64TrampCpuDetectIr() : null)
      )
    )
  );
}

/** Emit AArch64 JIT/sandbox invocation and unwind trampolines plus optional hardware SHA-256, CRC32C, and CPU detect. */
export function xaBeA64TrampSbIrOptsCpu(shaniP: unknown, crc32cP: unknown, cpuDetP: unknown): unknown {
  return xaAppendFast(
    xaBeA64TrampSbIrP1(),
    xaAppendFast(
      xaBeA64TrampSbIrP2(),
      xaAppendFast(
        xaBeA64TrampSbIrP3(),
        xaAppendFast(
          xaBeA64TrampSbIrP4(),
          xaAppendFast(
            (al_truthy(shaniP) ? xaBeA64TrampSha256HwIr() : null),
            xaAppendFast(
              (al_truthy(crc32cP) ? xaBeA64TrampCrc32cHwIr() : null),
              (al_truthy(cpuDetP) ? xaBeA64TrampCpuDetectIr() : null)
            )
          )
        )
      )
    )
  );
}

/** Emit AArch64 JIT/sandbox invocation and unwind trampolines plus optional hardware SHA-256 and CRC32C leaves. */
export function xaBeA64TrampSbIrOpts(shaniP: unknown, crc32cP: unknown): unknown {
  return xaBeA64TrampSbIrOptsCpu(shaniP, crc32cP, true);
}

/**
 * Emit AArch64 JIT/sandbox invocation and unwind trampolines (`rt_jit_invoke_tramp`, `rt_sb_catch_a64`,
 * `rt_sb_longjmp`) plus hardware SHA-256, CRC32C, and CPU feature detection.
 */
export function xaBeA64TrampSbIr(): unknown {
  return xaBeA64TrampSbIrOpts(true, true);
}

/** Part 1 of 4 of the `xa-be-a64-tramp-sb-ir` instruction list (concatenated in order), starting at: rt_jit_invoke_tramp(x0=entry, x1=argc, x2=argv_i, x3=sb_mode, x4=fuel... */
// local
function xaBeA64TrampSbIrP1(): unknown {
  return [
    [sym("lbl"), "rt_jit_invoke_tramp"],
    [sym("cmp-i"), 3n, 0n],
    [sym("bcond"), "ne", ".La_jit_sb"],
    [sym("mov-rr"), 9n, 0n],
    [sym("mov-rr"), 13n, 1n],
    [sym("mov-rr"), 12n, 2n],
    [sym("cmp-i"), 13n, 8n],
    [sym("bcond"), "le", ".La_jit0_regs"],
    [sym("sub-i"), 14n, 13n, 8n],
    [sym("cmp-i"), 14n, 1024n],
    [sym("bcond"), "hi", "rt_err_arity"],
    [sym("str-x"), 14n, 28n, 200n],
    [sym("add-i"), 15n, 28n, 512n],
    [sym("add-i"), 16n, 12n, 64n],
    [sym("movz"), 17n, 0n, 0n],
    [sym("lbl"), ".La_jit0_xlp"],
    [sym("cmp-r"), 17n, 14n],
    [sym("bcond"), "cs", ".La_jit0_regs"],
    [sym("add-r-lsl"), 0n, 16n, 17n, 3n],
    [sym("ldr-x"), 1n, 0n, 0n],
    [sym("add-r-lsl"), 0n, 15n, 17n, 3n],
    [sym("str-x"), 1n, 0n, 0n],
    [sym("add-i"), 17n, 17n, 1n],
    [sym("b"), ".La_jit0_xlp"],
    [sym("lbl"), ".La_jit0_regs"],
    [sym("cmp-i"), 13n, 1n],
    [sym("bcond"), "lt", ".La_jit0_go"],
    [sym("ldr-x"), 0n, 12n, 0n],
    [sym("cmp-i"), 13n, 2n],
    [sym("bcond"), "lt", ".La_jit0_go"],
    [sym("ldr-x"), 1n, 12n, 8n],
    [sym("cmp-i"), 13n, 3n],
    [sym("bcond"), "lt", ".La_jit0_go"],
    [sym("ldr-x"), 2n, 12n, 16n],
    [sym("cmp-i"), 13n, 4n],
    [sym("bcond"), "lt", ".La_jit0_go"],
    [sym("ldr-x"), 3n, 12n, 24n],
    [sym("cmp-i"), 13n, 5n],
    [sym("bcond"), "lt", ".La_jit0_go"],
    [sym("ldr-x"), 4n, 12n, 32n],
    [sym("cmp-i"), 13n, 6n],
    [sym("bcond"), "lt", ".La_jit0_go"],
    [sym("ldr-x"), 5n, 12n, 40n],
    [sym("cmp-i"), 13n, 7n],
    [sym("bcond"), "lt", ".La_jit0_go"],
    [sym("ldr-x"), 6n, 12n, 48n],
    [sym("cmp-i"), 13n, 8n],
    [sym("bcond"), "lt", ".La_jit0_go"],
    [sym("ldr-x"), 7n, 12n, 56n],
    [sym("lbl"), ".La_jit0_go"],
    [sym("br"), 9n],
    [sym("lbl"), ".La_jit_sb"],
    [sym("ldr-x"), 16n, 28n, 504n],
    [sym("cmp-sp"), 31n, 16n],
    [sym("bcond"), "ls", "rt_sb_stack_err"],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("sub-i"), 31n, 31n, 336n],
    [sym("movz"), 16n, 6n, 0n],
    [sym("stp-off"), 19n, 16n, 29n, -2n],
    [sym("stp-off"), 21n, 20n, 29n, -4n],
    [sym("movz"), 16n, 7n, 0n],
    [sym("stp-off"), 16n, 22n, 29n, -6n],
    [sym("stp-off"), 23n, 16n, 29n, -8n],
    [sym("stp-off"), 25n, 24n, 29n, -10n],
    [sym("stp-d-off"), 9n, 8n, 29n, -12n],
    [sym("stp-d-off"), 11n, 10n, 29n, -14n],
    [sym("stp-d-off"), 13n, 12n, 29n, -16n],
    [sym("stp-d-off"), 15n, 14n, 29n, -18n],
    [sym("ldr-x"), 16n, 28n, 320n],
    [sym("stur-x"), 16n, 29n, -152n],
    [sym("ldr-x"), 16n, 28n, 344n],
    [sym("stur-x"), 16n, 29n, -160n],
    [sym("ldr-x"), 16n, 28n, 352n],
    [sym("stur-x"), 16n, 29n, -168n],
    [sym("ldr-x"), 16n, 28n, 360n],
    [sym("stur-x"), 16n, 29n, -176n],
    [sym("ldr-x"), 16n, 28n, 376n],
    [sym("stur-x"), 16n, 29n, -184n],
    [sym("ldr-x"), 16n, 28n, 384n],
    [sym("stur-x"), 16n, 29n, -192n],
    [sym("ldr-x"), 16n, 28n, 392n],
    [sym("stur-x"), 16n, 29n, -200n],
    [sym("ldr-x"), 16n, 28n, 208n],
    [sym("stur-x"), 16n, 29n, -208n],
    [sym("ldr-x"), 16n, 28n, 224n],
    [sym("stur-x"), 16n, 29n, -216n],
    [sym("ldr-x"), 16n, 28n, 496n],
    [sym("stur-x"), 16n, 29n, -224n],
    [sym("ldr-x"), 16n, 28n, 504n],
    [sym("stur-x"), 16n, 29n, -232n],
    [sym("add-i12"), 16n, 28n, 15n],
    [sym("ldr-x"), 16n, 16n, 4056n],
    [sym("stur-x"), 16n, 29n, -240n],
    [sym("ldr-x"), 16n, 28n, 368n],
    [sym("stur-x"), 16n, 29n, -248n],
    [sym("str-x"), 0n, 31n, 0n],
    [sym("str-x"), 1n, 31n, 8n],
    [sym("str-x"), 2n, 31n, 16n],
    [sym("str-x"), 3n, 31n, 24n],
    [sym("ldr-x"), 16n, 28n, 408n],
    [sym("str-x"), 16n, 31n, 32n],
    [sym("ldr-x"), 16n, 28n, 416n],
    [sym("str-x"), 16n, 31n, 40n],
    [sym("ldr-x"), 16n, 28n, 424n],
    [sym("str-x"), 16n, 31n, 48n],
    [sym("str-x"), 4n, 31n, 56n],
    [sym("str-x"), 5n, 31n, 64n],
    [sym("str-x"), 6n, 31n, 72n]
  ];
}

/** Part 2 of 4 of the `xa-be-a64-tramp-sb-ir` instruction list (concatenated in order), starting at: Push catch barrier on [x28+208] (continues into overflow segment TC+6... */
// local
function xaBeA64TrampSbIrP2(): unknown {
  return [
    [sym("ldr-x"), 9n, 28n, 208n],
    [sym("cmp-i"), 9n, 0n],
    [sym("bcond"), "eq", ".La_jit_cb_zero"],
    [sym("add-i"), 10n, 9n, 32n],
    [sym("add-i12"), 11n, 28n, 15n],
    [sym("add-i"), 11n, 11n, 1952n],
    [sym("cmp-r"), 10n, 11n],
    [sym("bcond"), "ne", ".La_jit_cb_nj"],
    [sym("add-i12"), 10n, 28n, 16n],
    [sym("add-i"), 10n, 10n, 1088n],
    [sym("b"), ".La_jit_cb_push"],
    [sym("lbl"), ".La_jit_cb_nj"],
    [sym("add-i12"), 11n, 28n, 17n],
    [sym("cmp-r"), 10n, 11n],
    [sym("bcond"), "cs", "rt_err_catch_depth"],
    [sym("b"), ".La_jit_cb_push"],
    [sym("lbl"), ".La_jit_cb_zero"],
    [sym("add-i12"), 10n, 28n, 2n],
    [sym("add-i"), 10n, 10n, 512n],
    [sym("lbl"), ".La_jit_cb_push"],
    [sym("str-x"), 9n, 10n, 0n],
    [sym("str-x"), 29n, 10n, 8n],
    [sym("mov-rr"), 16n, 31n],
    [sym("str-x"), 16n, 10n, 16n],
    [sym("adr-lbl"), 16n, "rt_bad_ret"],
    [sym("str-x"), 16n, 10n, 24n],
    [sym("str-x"), 10n, 28n, 208n],
    [sym("str-x"), 29n, 28n, 344n],
    [sym("mov-rr"), 16n, 31n],
    [sym("str-x"), 16n, 28n, 352n],
    [sym("adr-lbl"), 16n, "rt_sb_catch_a64"],
    [sym("str-x"), 16n, 28n, 360n],
    [sym("str-x"), 23n, 28n, 376n],
    [sym("str-x"), 24n, 28n, 384n],
    [sym("str-x"), 25n, 28n, 392n],
    [sym("ldr-x"), 16n, 31n, 56n],
    [sym("str-x"), 16n, 28n, 328n],
    [sym("ldr-x"), 16n, 31n, 64n],
    [sym("str-x"), 16n, 28n, 336n],
    [sym("ldr-x"), 16n, 31n, 72n],
    [sym("str-x"), 16n, 28n, 496n],
    [sym("ldr-x"), 16n, 31n, 24n],
    [sym("str-x"), 16n, 28n, 320n],
    [sym("cmp-i"), 16n, 2n],
    [sym("bcond"), "ne", ".La_jit_no_m2"],
    [sym("str-x"), 27n, 28n, 408n],
    [sym("str-x"), 26n, 28n, 368n],
    [sym("str-x"), 31n, 28n, 416n],
    [sym("str-x"), 31n, 28n, 424n],
    [sym("ldr-x"), 16n, 31n, 64n],
    [sym("add-r"), 17n, 27n, 16n],
    [sym("cmp-r"), 17n, 27n],
    [sym("bcond"), "cc", ".La_jit_no_m2"],
    [sym("cmp-r"), 17n, 26n],
    [sym("bcond"), "cs", ".La_jit_no_m2"],
    [sym("mov-rr"), 26n, 17n],
    [sym("lbl"), ".La_jit_no_m2"],
    [sym("ldr-x"), 9n, 31n, 0n],
    [sym("ldr-x"), 13n, 31n, 8n],
    [sym("ldr-x"), 12n, 31n, 16n],
    [sym("add-i12"), 16n, 28n, 15n],
    [sym("ldr-x"), 16n, 16n, 4032n],
    [sym("cmp-i"), 16n, 0n],
    [sym("bcond"), "eq", ".La_jit_nosbstk"],
    [sym("str-x"), 16n, 28n, 504n],
    [sym("movz"), 17n, 65520n, 0n],
    [sym("movk"), 17n, 253n, 1n],
    [sym("add-r"), 16n, 16n, 17n],
    [sym("mov-rr"), 31n, 16n],
    [sym("b"), ".La_jit_stk_ok"],
    [sym("lbl"), ".La_jit_nosbstk"],
    [sym("mov-rr"), 16n, 31n],
    [sym("sub-i12"), 16n, 16n, 256n],
    [sym("cmp-sp"), 31n, 16n],
    [sym("bcond"), "hi", ".La_jit_nw"],
    [sym("movz"), 16n, 0n, 0n],
    [sym("lbl"), ".La_jit_nw"],
    [sym("ldr-x"), 17n, 28n, 504n],
    [sym("cmp-i"), 17n, 0n],
    [sym("bcond"), "eq", ".La_jit_set_sg"],
    [sym("cmp-r"), 16n, 17n],
    [sym("bcond"), "ls", ".La_jit_stk_ok"],
    [sym("lbl"), ".La_jit_set_sg"],
    [sym("str-x"), 16n, 28n, 504n],
    [sym("lbl"), ".La_jit_stk_ok"]
  ];
}

/** Part 3 of 4 of the `xa-be-a64-tramp-sb-ir` instruction list (concatenated in order), starting at: Unpack args from x12/x13 and invoke x9. */
// local
function xaBeA64TrampSbIrP3(): unknown {
  return [
    [sym("cmp-i"), 13n, 8n],
    [sym("bcond"), "le", ".La_jit_regs"],
    [sym("sub-i"), 14n, 13n, 8n],
    [sym("cmp-i"), 14n, 1024n],
    [sym("bcond"), "hi", "rt_err_arity"],
    [sym("str-x"), 14n, 28n, 200n],
    [sym("add-i"), 15n, 28n, 512n],
    [sym("add-i"), 16n, 12n, 64n],
    [sym("movz"), 17n, 0n, 0n],
    [sym("lbl"), ".La_jit_xlp"],
    [sym("cmp-r"), 17n, 14n],
    [sym("bcond"), "cs", ".La_jit_regs"],
    [sym("add-r-lsl"), 0n, 16n, 17n, 3n],
    [sym("ldr-x"), 1n, 0n, 0n],
    [sym("add-r-lsl"), 0n, 15n, 17n, 3n],
    [sym("str-x"), 1n, 0n, 0n],
    [sym("add-i"), 17n, 17n, 1n],
    [sym("b"), ".La_jit_xlp"],
    [sym("lbl"), ".La_jit_regs"],
    [sym("cmp-i"), 13n, 1n],
    [sym("bcond"), "lt", ".La_jit_go"],
    [sym("ldr-x"), 0n, 12n, 0n],
    [sym("cmp-i"), 13n, 2n],
    [sym("bcond"), "lt", ".La_jit_go"],
    [sym("ldr-x"), 1n, 12n, 8n],
    [sym("cmp-i"), 13n, 3n],
    [sym("bcond"), "lt", ".La_jit_go"],
    [sym("ldr-x"), 2n, 12n, 16n],
    [sym("cmp-i"), 13n, 4n],
    [sym("bcond"), "lt", ".La_jit_go"],
    [sym("ldr-x"), 3n, 12n, 24n],
    [sym("cmp-i"), 13n, 5n],
    [sym("bcond"), "lt", ".La_jit_go"],
    [sym("ldr-x"), 4n, 12n, 32n],
    [sym("cmp-i"), 13n, 6n],
    [sym("bcond"), "lt", ".La_jit_go"],
    [sym("ldr-x"), 5n, 12n, 40n],
    [sym("cmp-i"), 13n, 7n],
    [sym("bcond"), "lt", ".La_jit_go"],
    [sym("ldr-x"), 6n, 12n, 48n],
    [sym("cmp-i"), 13n, 8n],
    [sym("bcond"), "lt", ".La_jit_go"],
    [sym("ldr-x"), 7n, 12n, 56n],
    [sym("lbl"), ".La_jit_go"],
    [sym("blr"), 9n],
    [sym("ldr-x"), 16n, 28n, 352n],
    [sym("mov-rr"), 31n, 16n],
    [sym("stur-x"), 0n, 29n, -48n],
    [sym("ldr-x"), 16n, 31n, 24n],
    [sym("cmp-i"), 16n, 2n],
    [sym("bcond"), "ne", ".La_jit_n2"],
    [sym("ldr-x"), 16n, 28n, 368n],
    [sym("cmp-i"), 16n, 0n],
    [sym("bcond"), "eq", ".La_jit_n2"],
    [sym("mov-rr"), 26n, 16n],
    [sym("lbl"), ".La_jit_n2"],
    [sym("ldur-x"), 16n, 29n, -152n],
    [sym("str-x"), 16n, 28n, 320n],
    [sym("ldur-x"), 16n, 29n, -160n],
    [sym("str-x"), 16n, 28n, 344n],
    [sym("ldur-x"), 16n, 29n, -168n],
    [sym("str-x"), 16n, 28n, 352n],
    [sym("ldur-x"), 16n, 29n, -176n],
    [sym("str-x"), 16n, 28n, 360n],
    [sym("ldur-x"), 16n, 29n, -184n],
    [sym("str-x"), 16n, 28n, 376n],
    [sym("ldur-x"), 16n, 29n, -192n],
    [sym("str-x"), 16n, 28n, 384n],
    [sym("ldur-x"), 16n, 29n, -200n],
    [sym("str-x"), 16n, 28n, 392n],
    [sym("ldur-x"), 16n, 29n, -208n],
    [sym("str-x"), 16n, 28n, 208n],
    [sym("ldur-x"), 16n, 29n, -216n],
    [sym("str-x"), 16n, 28n, 224n],
    [sym("ldur-x"), 16n, 29n, -224n],
    [sym("str-x"), 16n, 28n, 496n],
    [sym("ldur-x"), 16n, 29n, -232n],
    [sym("str-x"), 16n, 28n, 504n],
    [sym("ldur-x"), 16n, 29n, -248n],
    [sym("str-x"), 16n, 28n, 368n],
    [sym("str-x"), 31n, 28n, 200n],
    [sym("add-i12"), 16n, 28n, 15n],
    [sym("ldr-x"), 16n, 16n, 4056n],
    [sym("ldur-x"), 17n, 29n, -240n],
    [sym("cmp-r"), 16n, 17n],
    [sym("bcond"), "ls", ".La_jit_noar1"],
    [sym("ldur-x"), 0n, 29n, -240n],
    [sym("movz"), 1n, 0n, 0n],
    [sym("bl"), "rt_arena_unwind_to_depth"],
    [sym("lbl"), ".La_jit_noar1"],
    [sym("adr-lbl"), 0n, "a64_str_ok_raw"],
    [sym("movz"), 1n, 2n, 0n],
    [sym("bl"), "rt_intern_buf"],
    [sym("stur-x"), 0n, 29n, -56n],
    [sym("b"), ".La_jit_mkvec"],
    [sym("lbl"), "rt_sb_catch_a64"]
  ];
}

/** Part 4 of 4 of the `xa-be-a64-tramp-sb-ir` instruction list (concatenated in order), starting at: Reload GC-updated callee-saved roots from our counted frame BEFORE an... */
// local
function xaBeA64TrampSbIrP4(): unknown {
  return [
    [sym("ldur-x"), 19n, 29n, -16n],
    [sym("ldur-x"), 20n, 29n, -24n],
    [sym("ldur-x"), 21n, 29n, -32n],
    [sym("ldur-x"), 22n, 29n, -40n],
    [sym("stur-x"), 0n, 29n, -48n],
    [sym("ldr-x"), 16n, 31n, 24n],
    [sym("cmp-i"), 16n, 2n],
    [sym("bcond"), "ne", ".La_jit_c2"],
    [sym("ldr-x"), 16n, 28n, 368n],
    [sym("cmp-i"), 16n, 0n],
    [sym("bcond"), "eq", ".La_jit_c2"],
    [sym("mov-rr"), 26n, 16n],
    [sym("lbl"), ".La_jit_c2"],
    [sym("ldur-x"), 16n, 29n, -152n],
    [sym("str-x"), 16n, 28n, 320n],
    [sym("ldur-x"), 16n, 29n, -160n],
    [sym("str-x"), 16n, 28n, 344n],
    [sym("ldur-x"), 16n, 29n, -168n],
    [sym("str-x"), 16n, 28n, 352n],
    [sym("ldur-x"), 16n, 29n, -176n],
    [sym("str-x"), 16n, 28n, 360n],
    [sym("ldur-x"), 16n, 29n, -184n],
    [sym("str-x"), 16n, 28n, 376n],
    [sym("ldur-x"), 16n, 29n, -192n],
    [sym("str-x"), 16n, 28n, 384n],
    [sym("ldur-x"), 16n, 29n, -200n],
    [sym("str-x"), 16n, 28n, 392n],
    [sym("ldur-x"), 16n, 29n, -208n],
    [sym("str-x"), 16n, 28n, 208n],
    [sym("ldur-x"), 16n, 29n, -216n],
    [sym("str-x"), 16n, 28n, 224n],
    [sym("ldur-x"), 16n, 29n, -224n],
    [sym("str-x"), 16n, 28n, 496n],
    [sym("ldur-x"), 16n, 29n, -232n],
    [sym("str-x"), 16n, 28n, 504n],
    [sym("ldur-x"), 16n, 29n, -248n],
    [sym("str-x"), 16n, 28n, 368n],
    [sym("str-x"), 31n, 28n, 200n],
    [sym("add-i12"), 16n, 28n, 15n],
    [sym("ldr-x"), 16n, 16n, 4056n],
    [sym("ldur-x"), 17n, 29n, -240n],
    [sym("cmp-r"), 16n, 17n],
    [sym("bcond"), "ls", ".La_jit_noar2"],
    [sym("ldur-x"), 0n, 29n, -240n],
    [sym("movz"), 1n, 0n, 0n],
    [sym("bl"), "rt_arena_unwind_to_depth"],
    [sym("lbl"), ".La_jit_noar2"],
    [sym("adr-lbl"), 0n, "a64_str_err_raw"],
    [sym("movz"), 1n, 3n, 0n],
    [sym("bl"), "rt_intern_buf"],
    [sym("stur-x"), 0n, 29n, -56n],
    [sym("lbl"), ".La_jit_mkvec"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("sub-i"), 1n, 29n, 56n],
    [sym("bl"), "rt_b_vec"],
    [sym("ldp-off"), 20n, 19n, 29n, -3n],
    [sym("ldp-off"), 22n, 21n, 29n, -5n],
    [sym("ldur-x"), 23n, 29n, -64n],
    [sym("ldp-off"), 25n, 24n, 29n, -10n],
    [sym("ldp-d-off"), 9n, 8n, 29n, -12n],
    [sym("ldp-d-off"), 11n, 10n, 29n, -14n],
    [sym("ldp-d-off"), 13n, 12n, 29n, -16n],
    [sym("ldp-d-off"), 15n, 14n, 29n, -18n],
    [sym("mov-rr"), 31n, 29n],
    [sym("ldp-post"), 29n, 30n, 31n, 2n],
    [sym("ret")],
    [sym("lbl"), "rt_sb_longjmp"],
    [sym("ldr-x"), 29n, 28n, 344n],
    [sym("ldr-x"), 16n, 28n, 352n],
    [sym("mov-rr"), 31n, 16n],
    [sym("ldr-x"), 23n, 28n, 376n],
    [sym("ldr-x"), 24n, 28n, 384n],
    [sym("ldr-x"), 25n, 28n, 392n],
    [sym("ldr-x"), 16n, 28n, 360n],
    [sym("br"), 16n]
  ];
}

/** Emit the 16 unrolled 4-round groups (64 rounds) of ARMv8 hardware SHA-256 compression. */
// local
function xaBeA64Sha256RoundsIr(g: unknown, acc: unknown): unknown {
  if ((g >= 16n)) {
    return reverse(acc);
  } else {
    const vm = al_wrap((4n + (g & 3n)));
    const a1 = (() => {
      const __th_1 = acc;
      const __th_2 = cons([sym("ldr-q"), 18n, 3n, al_wrap((g * 16n))], __th_1);
      const __th_3 = cons([sym("v-add"), sym("s4"), 16n, vm, 18n], __th_2);
      const __th_4 = cons([sym("v-mov"), 17n, 0n], __th_3);
      const __th_5 = cons([sym("v-sha256h"), 0n, 1n, 16n], __th_4);
      return cons([sym("v-sha256h2"), 1n, 17n, 16n], __th_5);
    })();
    const a2 = (
      (g < 12n)
        ? (() => {
          const vm1 = al_wrap((4n + (al_wrap((g + 1n)) & 3n)));
          const vm2 = al_wrap((4n + (al_wrap((g + 2n)) & 3n)));
          const vm3 = al_wrap((4n + (al_wrap((g + 3n)) & 3n)));
          return cons([sym("v-sha256su1"), vm, vm2, vm3], cons([sym("v-sha256su0"), vm, vm1], a1));
        })()
        : a1
    );
    return xaBeA64Sha256RoundsIr(al_wrap((g + 1n)), a2);
  }
}

/**
 * Emit the frameless ARMv8 hardware SHA-256 multi-block compressor `rt_sha256_blocks_shani(x0=st, x1=blk, x2=nblocks)`;
 * the state, message and scratch vector registers are zeroed before return.
 */
// local
function xaBeA64TrampSha256HwIr(): unknown {
  return xaAppendFast(
    [
      [sym("lbl"), "rt_sha256_blocks_shani"],
      [sym("cmp-i"), 2n, 0n],
      [sym("bcond"), "le", ".La_sha256_done"],
      [sym("adr-lbl"), 3n, "a64_sha256_k64"],
      [sym("ldr-q"), 0n, 0n, 0n],
      [sym("ldr-q"), 1n, 0n, 16n],
      [sym("lbl"), ".La_sha256_blk"],
      [sym("v-mov"), 2n, 0n],
      [sym("v-mov"), 3n, 1n],
      [sym("ldr-q"), 4n, 1n, 0n],
      [sym("v-rev32"), 4n, 4n],
      [sym("ldr-q"), 5n, 1n, 16n],
      [sym("v-rev32"), 5n, 5n],
      [sym("ldr-q"), 6n, 1n, 32n],
      [sym("v-rev32"), 6n, 6n],
      [sym("ldr-q"), 7n, 1n, 48n],
      [sym("v-rev32"), 7n, 7n],
      [sym("add-i"), 1n, 1n, 64n]
    ],
    xaAppendFast(
      xaBeA64Sha256RoundsIr(0n, null),
      [
        [sym("v-add"), sym("s4"), 0n, 0n, 2n],
        [sym("v-add"), sym("s4"), 1n, 1n, 3n],
        [sym("subs-i"), 2n, 2n, 1n],
        [sym("bcond"), "ne", ".La_sha256_blk"],
        [sym("str-q"), 0n, 0n, 0n],
        [sym("str-q"), 1n, 0n, 16n],
        [sym("v-movi0"), 0n],
        [sym("v-movi0"), 1n],
        [sym("v-movi0"), 2n],
        [sym("v-movi0"), 3n],
        [sym("v-movi0"), 4n],
        [sym("v-movi0"), 5n],
        [sym("v-movi0"), 6n],
        [sym("v-movi0"), 7n],
        [sym("v-movi0"), 16n],
        [sym("v-movi0"), 17n],
        [sym("v-movi0"), 18n],
        [sym("lbl"), ".La_sha256_done"],
        [sym("ret")]
      ]
    )
  );
}

/** Emit the frameless ARMv8.0 optional / ARMv8.1 mandatory CRC32C leaf `rt_crc32c_hw(x0=seed_u32, x1=ptr, x2=len) -> x0=crc_u32`. */
// local
function xaBeA64TrampCrc32cHwIr(): unknown {
  return [
    [sym("lbl"), "rt_crc32c_hw"],
    [sym("tbnz"), 2n, 63n, ".La_crc32c_probe"],
    [sym("mvn-r"), 0n, 0n],
    [sym("cmp-i"), 2n, 8n],
    [sym("bcond"), "lo", ".La_crc32c_t4"],
    [sym("lbl"), ".La_crc32c_q"],
    [sym("ldr-x"), 3n, 1n, 0n],
    [sym("crc32cx"), 0n, 0n, 3n],
    [sym("add-i"), 1n, 1n, 8n],
    [sym("sub-i"), 2n, 2n, 8n],
    [sym("cmp-i"), 2n, 8n],
    [sym("bcond"), "hs", ".La_crc32c_q"],
    [sym("lbl"), ".La_crc32c_t4"],
    [sym("tbz"), 2n, 2n, ".La_crc32c_t2"],
    [sym("ldr-w"), 3n, 1n, 0n],
    [sym("crc32cw"), 0n, 0n, 3n],
    [sym("add-i"), 1n, 1n, 4n],
    [sym("lbl"), ".La_crc32c_t2"],
    [sym("tbz"), 2n, 1n, ".La_crc32c_t1"],
    [sym("ldr-h"), 3n, 1n, 0n],
    [sym("crc32ch"), 0n, 0n, 3n],
    [sym("add-i"), 1n, 1n, 2n],
    [sym("lbl"), ".La_crc32c_t1"],
    [sym("tbz"), 2n, 0n, ".La_crc32c_done"],
    [sym("ldr-b"), 3n, 1n, 0n],
    [sym("crc32cb"), 0n, 0n, 3n],
    [sym("lbl"), ".La_crc32c_done"],
    [sym("mvn-r"), 0n, 0n],
    [sym("ubfm"), 0n, 0n, 0n, 31n],
    [sym("ret")],
    [sym("lbl"), ".La_crc32c_probe"],
    [sym("adr-lbl"), 16n, "rt_has_sse42"],
    [sym("ldr-x"), 0n, 16n, 0n],
    [sym("cbnz"), 0n, ".La_crc32c_pret"],
    [sym("movz"), 0n, 2n, 0n],
    [sym("str-x"), 0n, 16n, 0n],
    [sym("lbl"), ".La_crc32c_pret"],
    [sym("ret")]
  ];
}

/**
 * Emit `a64_env_prefix_val(x0=entry, x1=prefix) -> x0` (0 for '0', 1 for '1', -1 otherwise) and
 * `a64_detect_cpu_features(x0=envp)` for Linux/Android executables: probes `AT_HWCAP` CRC32/SHA2 bits and
 * honors `ALIEN_A64_CRC32=0/1`, `ALIEN_A64_SHA2=0/1` (gated by `AT_HWCAP`), and `ALIEN_NO_SHA_NI=1` (always wins).
 */
// local
function xaBeA64TrampCpuDetectIr(): unknown {
  return [
    [sym("lbl"), "a64_env_prefix_val"],
    [sym("lbl"), ".La_epv_lp"],
    [sym("ldr-b"), 2n, 1n, 0n],
    [sym("cbz"), 2n, ".La_epv_val"],
    [sym("ldr-b"), 3n, 0n, 0n],
    [sym("cmp-r"), 3n, 2n],
    [sym("bcond"), "ne", ".La_epv_no"],
    [sym("add-i"), 0n, 0n, 1n],
    [sym("add-i"), 1n, 1n, 1n],
    [sym("b"), ".La_epv_lp"],
    [sym("lbl"), ".La_epv_val"],
    [sym("ldr-b"), 2n, 0n, 0n],
    [sym("cbz"), 2n, ".La_epv_no"],
    [sym("ldr-b"), 3n, 0n, 1n],
    [sym("cbnz"), 3n, ".La_epv_no"],
    [sym("cmp-i"), 2n, 48n],
    [sym("bcond"), "eq", ".La_epv_z"],
    [sym("cmp-i"), 2n, 49n],
    [sym("bcond"), "eq", ".La_epv_o"],
    [sym("lbl"), ".La_epv_no"],
    [sym("movn"), 0n, 0n, 0n],
    [sym("ret")],
    [sym("lbl"), ".La_epv_z"],
    [sym("movz"), 0n, 0n, 0n],
    [sym("ret")],
    [sym("lbl"), ".La_epv_o"],
    [sym("movz"), 0n, 1n, 0n],
    [sym("ret")],
    [sym("lbl"), "a64_detect_cpu_features"],
    [sym("cbz"), 0n, ".La_cpu_ret_imm"],
    [sym("mov-rr"), 4n, 0n],
    [sym("movn"), 5n, 0n, 0n],
    [sym("movn"), 6n, 0n, 0n],
    [sym("movz"), 9n, 0n, 0n],
    [sym("mov-rr"), 7n, 30n],
    [sym("lbl"), ".La_cpu_env_lp"],
    [sym("ldr-x"), 8n, 4n, 0n],
    [sym("add-i"), 4n, 4n, 8n],
    [sym("cbz"), 8n, ".La_cpu_auxv"],
    [sym("mov-rr"), 0n, 8n],
    [sym("adr-lbl"), 1n, "a64_env_crc32"],
    [sym("bl"), "a64_env_prefix_val"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "lt", ".La_cpu_chk_sha"],
    [sym("movz"), 5n, 1n, 0n],
    [sym("cbnz"), 0n, ".La_cpu_env_lp"],
    [sym("movz"), 5n, 2n, 0n],
    [sym("b"), ".La_cpu_env_lp"],
    [sym("lbl"), ".La_cpu_chk_sha"],
    [sym("mov-rr"), 0n, 8n],
    [sym("adr-lbl"), 1n, "a64_env_sha2"],
    [sym("bl"), "a64_env_prefix_val"],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "lt", ".La_cpu_chk_noshani"],
    [sym("mov-rr"), 6n, 0n],
    [sym("b"), ".La_cpu_env_lp"],
    [sym("lbl"), ".La_cpu_chk_noshani"],
    [sym("mov-rr"), 0n, 8n],
    [sym("adr-lbl"), 1n, "a64_env_noshani"],
    [sym("bl"), "a64_env_prefix_val"],
    [sym("cmp-i"), 0n, 1n],
    [sym("bcond"), "ne", ".La_cpu_env_lp"],
    [sym("movz"), 9n, 1n, 0n],
    [sym("b"), ".La_cpu_env_lp"],
    [sym("lbl"), ".La_cpu_auxv"],
    [sym("movz"), 8n, 0n, 0n],
    [sym("lbl"), ".La_cpu_aux_lp"],
    [sym("ldr-x"), 0n, 4n, 0n],
    [sym("ldr-x"), 1n, 4n, 8n],
    [sym("add-i"), 4n, 4n, 16n],
    [sym("cbz"), 0n, ".La_cpu_apply"],
    [sym("cmp-i"), 0n, 16n],
    [sym("bcond"), "ne", ".La_cpu_aux_lp"],
    [sym("mov-rr"), 8n, 1n],
    [sym("b"), ".La_cpu_aux_lp"],
    [sym("lbl"), ".La_cpu_apply"],
    [sym("cmp-i"), 5n, 2n],
    [sym("bcond"), "eq", ".La_cpu_crc_st"],
    [sym("movz"), 5n, 2n, 0n],
    [sym("tbz"), 8n, 7n, ".La_cpu_crc_st"],
    [sym("movz"), 5n, 1n, 0n],
    [sym("lbl"), ".La_cpu_crc_st"],
    [sym("adr-lbl"), 16n, "rt_has_sse42"],
    [sym("str-x"), 5n, 16n, 0n],
    [sym("cbnz"), 9n, ".La_cpu_sha_off"],
    [sym("cbz"), 6n, ".La_cpu_sha_st"],
    [sym("tbz"), 8n, 6n, ".La_cpu_sha_off"],
    [sym("movz"), 6n, 2n, 0n],
    [sym("tbz"), 8n, 5n, ".La_cpu_sha_st"],
    [sym("movz"), 6n, 1n, 0n],
    [sym("b"), ".La_cpu_sha_st"],
    [sym("lbl"), ".La_cpu_sha_off"],
    [sym("movz"), 6n, 0n, 0n],
    [sym("lbl"), ".La_cpu_sha_st"],
    [sym("adr-lbl"), 16n, "rt_has_sha_ni"],
    [sym("str-x"), 6n, 16n, 0n],
    [sym("mov-rr"), 30n, 7n],
    [sym("lbl"), ".La_cpu_ret_imm"],
    [sym("ret")]
  ];
}

