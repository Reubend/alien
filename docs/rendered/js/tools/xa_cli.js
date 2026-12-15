// [Alien pure view (js) | 37 fns, 0 structs | 12 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_list_head_or(xs, d) { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Return the compiler module names in Makefile COMPILER_MODULES order for --assemble. */
/** @returns {XacStrlist} */
function xacCompilerModules() {
  return [
    "xa_ir_asm.aln",
    "xa_ir_asm_enc.aln",
    "xa_obj_elf.aln",
    "xa_obj_macho.aln",
    "xa_obj_coff.aln",
    "xa_obj_wasm.aln",
    "xa_stdlib.aln",
    "xa_stdlib_embed.aln",
    "xa_air.aln",
    "xa_air_fmt.aln",
    "xa_air_verify.aln",
    "xa_air_verify_term.aln",
    "xa_air_verify_b.aln",
    "xa_air_lower.aln",
    "xa_air_lower_plan.aln",
    "xa_air_lower_expr.aln",
    "xa_air_lower_mod.aln",
    "xa_air_lower_dual.aln",
    "xa_air_lower_h2l.aln",
    "xa_air_lower_h2l_ops.aln",
    "xa_air_lower_h2l_flow.aln",
    "xa_air_lower_tvec.aln",
    "xa_ffi_abi.aln",
    "xa_air_rt.aln",
    "xa_air_rt_expand.aln",
    "xa_air_rt_core.aln",
    "xa_air_rt_core_str.aln",
    "xa_air_rt_link.aln",
    "xa_air_rt_link_b.aln",
    "xa_air_rt_pal.aln",
    "xa_air_rt_pal_ffi.aln",
    "xa_air_rt_pal_lib.aln",
    "xa_air_rt_pal_win.aln",
    "xa_air_rt_w1_num.aln",
    "xa_air_rt_w1_num_big.aln",
    "xa_air_rt_w1_data.aln",
    "xa_air_rt_w1_data_hamt_a.aln",
    "xa_air_rt_w1_data_hamt_b.aln",
    "xa_air_rt_w1_data_str.aln",
    "xa_air_rt_w1_data_pvec.aln",
    "xa_air_rt_w1_data_bytes.aln",
    "xa_air_rt_w1_data_poly.aln",
    "xa_air_rt_w1_data_aead.aln",
    "xa_air_rt_w1_data_blake2b.aln",
    "xa_air_rt_w1_data_sha1.aln",
    "xa_air_rt_w1_data_hmac.aln",
    "xa_air_rt_w1_data_modexp.aln",
    "xa_air_rt_w1_data_siv.aln",
    "xa_air_rt_w1_sys.aln",
    "xa_air_rt_w1_sys_gc.aln",
    "xa_air_rt_w1_sys_gc_b.aln",
    "xa_air_rt_w1_sys_io.aln",
    "xa_air_rt_w1_fd.aln",
    "xa_air_rt_w1_r5.aln",
    "xa_air_rt_w1_uring.aln",
    "xa_air_rt_w2_sb.aln",
    "xa_air_rt_w2_sb_iso.aln",
    "xa_air_rt_w2_par.aln",
    "xa_air_rt_w2_par_lock.aln",
    "xa_air_rt_w2_par_pool.aln",
    "xa_air_rt_w2_par_tcp.aln",
    "xa_air_rt_x64_tmpl.aln",
    "xa_air_rt_x64_tmpl_core.aln",
    "xa_air_rt_x64_tmpl_num.aln",
    "xa_air_rt_x64_tmpl_data.aln",
    "xa_air_rt_x64_tmpl_sys.aln",
    "xa_air_rt_x64_tmpl_sb.aln",
    "xa_air_rt_x64_tmpl_par.aln",
    "xa_air_rt_x64_tmpl_pal.aln",
    "xa_air_opt.aln",
    "xa_air_opt_b.aln",
    "xa_air_opt_airh.aln",
    "xa_air_opt_sroa.aln",
    "xa_air_opt_ipa.aln",
    "xa_air_opt_ipa_ret.aln",
    "xa_air_opt_airl_a.aln",
    "xa_air_opt_airl_a2.aln",
    "xa_air_opt_licm.aln",
    "xa_air_opt_loop.aln",
    "xa_air_opt_loop_vec.aln",
    "xa_air_opt_loop_vec_u8.aln",
    "xa_air_opt_loop_slp.aln",
    "xa_air_opt_loop_bw.aln",
    "xa_air_opt_kb.aln",
    "xa_air_opt_airl_c.aln",
    "xa_air_opt_airl_b.aln",
    "xa_air_opt_pwf.aln",
    "xa_air_ra.aln",
    "xa_air_ra_live.aln",
    "xa_air_ra_alloc.aln",
    "xa_air_ra_emit.aln",
    "xa_be_x64.aln",
    "xa_be_x64_isel_a.aln",
    "xa_be_x64_isel_a2.aln",
    "xa_be_x64_isel_b.aln",
    "xa_be_x64_isel_c.aln",
    "xa_be_x64_term.aln",
    "xa_be_x64_peep.aln",
    "xa_be_x64_peep_b.aln",
    "xa_be_x64_opts_a.aln",
    "xa_be_x64_opts_a2.aln",
    "xa_be_x64_opts_b.aln",
    "xa_be_x64_api.aln",
    "xa_be_x64_api_b.aln",
    "xa_be_x64_tramp.aln",
    "xa_be_x64_leaf.aln",
    "xa_be_leaf_iv.aln",
    "xa_be_leaf_rw.aln",
    "xa_be_leaf_rw2.aln",
    "xa_be_leaf_rw3.aln",
    "xa_be_leaf_unify.aln",
    "xa_be_leaf_splice.aln",
    "xa_be_leaf_frame.aln",
    "xa_be_leaf_mir.aln",
    "xa_be_leaf_a64.aln",
    "xa_be_leaf_unwind.aln",
    "xa_be_leaf_meta.aln",
    "xa_be_x64_media_leaf.aln",
    "xa_be_x64_r5_leaf.aln",
    "xa_be_a64.aln",
    "xa_be_a64_asm_a.aln",
    "xa_be_a64_asm_b.aln",
    "xa_be_a64_elf.aln",
    "xa_be_a64_abi.aln",
    "xa_be_a64_isel_a.aln",
    "xa_be_a64_isel_b.aln",
    "xa_be_a64_term.aln",
    "xa_be_a64_api_a.aln",
    "xa_be_a64_api_b.aln",
    "xa_be_a64_peep.aln",
    "xa_be_a64_prog_a.aln",
    "xa_be_a64_prog_b.aln",
    "xa_be_a64_media_leaf.aln",
    "xa_be_a64_r5_leaf.aln",
    "xa_be_a64_r5_leaf_b.aln",
    "xa_be_a64_tramp.aln",
    "xa_be_wasm.aln",
    "xa_be_wasm_isel.aln",
    "xa_be_wasm_isel_b.aln",
    "xa_be_wasm_vec.aln",
    "xa_be_wasm_vec_b.aln",
    "xa_be_wasm_diet.aln",
    "xa_be_wasm_cfg.aln",
    "xa_be_wasm_media_leaf.aln",
    "xa_be_wasm_r5_leaf.aln",
    "xa_comp_mac.aln",
    "xa_comp_mac_struct.aln",
    "xa_comp_newtype.aln",
    "xa_comp_mac_match.aln",
    "xa_comp_mpat.aln",
    "xa_comp_mac_expand.aln",
    "xa_comp_mac_expand_b.aln",
    "xa_comp_mac_hygiene.aln",
    "xa_comp_mac_module.aln",
    "xa_comp_traits.aln",
    "xa_comp_traits_mono.aln",
    "xa_comp_traits_prepass.aln",
    "xa_comp_traits_mp.aln",
    "xa_comp_traits_at.aln",
    "xa_comp_traits_xu.aln",
    "xa_comp_tref.aln",
    "xa_comp_trdyn.aln",
    "xa_comp_types.aln",
    "xa_comp_types_unify.aln",
    "xa_comp_types_join.aln",
    "xa_comp_types_bipoly.aln",
    "xa_comp_types_apply.aln",
    "xa_comp_types_chk.aln",
    "xa_comp_types_strict.aln",
    "xa_comp_nt_erase.aln",
    "xa_comp_o2.aln",
    "xa_comp_o2_rewrite.aln",
    "xa_comp_o2_fbip.aln",
    "xa_air_opt_r2.aln",
    "xa_air_opt_r3.aln",
    "xa_air_opt_r4.aln",
    "xa_air_opt_lsr.aln",
    "xa_air_opt_r5.aln",
    "xa_air_opt_r6.aln",
    "xa_air_opt_r7.aln",
    "xa_air_opt_r8.aln",
    "xa_comp_o2_noalloc.aln",
    "xa_comp_caps.aln",
    "xa_comp_caps_check.aln",
    "xa_comp_borrow.aln",
    "xa_comp_effclaim.aln",
    "xa_comp_sym.aln",
    "xa_comp_vecn.aln",
    "xa_comp_vecn_lin.aln",
    "xa_comp_vecn_unify.aln",
    "xa_comp_refine.aln",
    "xa_comp_refine_ctr.aln",
    "xa_comp_rec.aln",
    "xa_comp_rec_ty.aln",
    "xa_comp_mty.aln",
    "xa_comp_mod.aln",
    "xa_comp_mod_b.aln",
    "xa_comp_mod_xao.aln",
    "xa_comp_mod_iface.aln",
    "xa_comp_mod_macro.aln",
    "xa_comp_mod_mprelude.aln",
    "xa_comp_mod_mir.aln",
    "xa_comp_mod_tramp.aln",
    "xa_comp_mod_m4b.aln",
    "xa_comp_mod_m4b_b.aln",
    "xa_comp_mod_obj.aln",
    "xa_comp_mod_freestanding.aln",
    "xa_comp_modscope.aln",
    "xa_comp_word.aln",
    "xa_comp_aead_x64.aln",
    "xa_comp_aead_simd_x64.aln",
    "xa_comp_aead_a64.aln",
    "xa_dwarf_cfi.aln",
    "xa_dwarf.aln",
    "xa_dwarf_obj.aln",
    "xa_dwarf_stmt.aln",
    "xa_dwarf_a64.aln",
    "xa_dwarf_loc.aln",
    "xa_acr_driver.aln",
    "xa_acr_x64_switch.aln",
    "xa_acr_a64_switch.aln",
    "xa_acr_links.aln",
    "xa_acr_runtime.aln",
    "xa_acr_runtime_core.aln",
    "xa_acr_runtime_sched.aln",
    "xa_acr_dirty_io.aln",
    "xa_acr_dirty_io_pool.aln",
    "xa_acr_reactor.aln",
    "xa_acr_reactor_uring.aln",
    "xa_acr_reactor_core.aln",
    "xa_acr_reactor_net.aln",
    "xa_acr_reactor_node.aln",
    "xa_acr_reactor_tcp.aln",
    "xa_acr_uring_pbuf.aln",
    "xa_acr_par.aln",
    "xa_acr_pass.aln",
    "xa_acr_compile.aln",
    "xa_acr_compile_a64.aln"
  ];
}

/** Whitelist option keys permitted alongside --fmt / --fmt-in-place / --fmt-check. */
/** @param {string} k @returns {boolean} */
function xacFmtAllowedKeyP(k) {
  return (
    al_equal(k, "lean-out-flag") ||
    (
      al_equal(k, "fmt") ||
      (
        al_equal(k, "fmt-in-place") ||
        (
          al_equal(k, "fmt-check") ||
          (
            al_equal(k, "fmt-bin") ||
            (
              al_equal(k, "no-letstar") ||
              (
                al_equal(k, "no-thread") ||
                (
                  al_equal(k, "no-cond") ||
                  (
                    al_equal(k, "no-and") ||
                    (al_equal(k, "file") || (al_equal(k, "orig-file") || al_equal(k, "json")))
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

/** Convert an internal options map key back into its user-facing '--flag' spelling for error messages. */
/** @param {XacOpts} opts @param {string} k @returns {string} */
function xacFlagForKey(opts, k) {
  if (al_equal(k, "lean-out")) {
    return al_map_get_or(opts, "lean-out-flag", "--lean-out");
  } else if (al_equal(k, "aln-manifest")) {
    return "--aln-manifest";
  } else if (al_equal(k, "link-libs-rev")) {
    return "--link-lib";
  } else if (al_equal(k, "link-dirs-rev")) {
    return "--link-dir";
  } else if (al_equal(k, "quoted-defs-rev")) {
    return "--quoted-def";
  } else if (al_equal(k, "sources-rev")) {
    return "--source";
  } else if (al_equal(k, "a64-lse")) {
    if (al_equal((opts.get("a64-lse") ?? null), "off")) {
      return "--no-a64-lse";
    } else {
      return "--a64-lse";
    }
  } else if (al_equal(k, "a64-dotprod")) {
    if (al_equal((opts.get("a64-dotprod") ?? null), "off")) {
      return "--no-a64-dotprod";
    } else {
      return "--a64-dotprod";
    }
  } else {
    return ("--" + k);
  }
}

/** Find the first active CLI option key incompatible with --fmt mode. */
/** @param {XacStrlist} ks @param {XacOpts} opts @returns {unknown} */
function xacFmtBadKey(ks, opts) {
  return xacFindBadOptKey(ks, opts, xacFmtAllowedKeyP);
}

/** Reject formatter-only flags (--fmt-bin, --no-letstar/thread/cond/and) when --fmt is not enabled. */
/** @param {XacOpts} opts @returns {unknown} */
function xacFmtOnlyOptErr(opts) {
  if (al_truthy((opts.get("fmt") ?? null))) {
    return null;
  } else if ((!((opts.get("fmt-bin") ?? null) === null))) {
    return "--fmt-bin is only valid with --fmt/--fmt-in-place/--fmt-check";
  } else if (al_truthy((opts.get("no-letstar") ?? null))) {
    return "--no-letstar is only valid with --fmt/--fmt-in-place/--fmt-check";
  } else if (al_truthy((opts.get("no-thread") ?? null))) {
    return "--no-thread is only valid with --fmt/--fmt-in-place/--fmt-check";
  } else if (al_truthy((opts.get("no-cond") ?? null))) {
    return "--no-cond is only valid with --fmt/--fmt-in-place/--fmt-check";
  } else if (al_truthy((opts.get("no-and") ?? null))) {
    return "--no-and is only valid with --fmt/--fmt-in-place/--fmt-check";
  } else {
    return null;
  }
}

/**
 * Reject mode-specific flags (--out/--lean-out/--render-out, --dry-run, --annotate, --module/--lean-module)
 * when their owning mode is not selected so options are never silently ignored.
 */
// local
/** @param {XacOpts} opts @returns {unknown} */
function xacModeOnlyOptErr(opts) {
  if (((!((opts.get("lean-out") ?? null) === null)) &&
    (!(al_truthy((opts.get("fmt") ?? null)))) &&
    (!(al_truthy((opts.get("lean") ?? null)))) &&
    ((opts.get("render") ?? null) === null) &&
    (!(al_truthy((opts.get("expand-macros") ?? null)))) &&
    (!(al_truthy((opts.get("emit-air") ?? null)))) &&
    (!(al_truthy((opts.get("emit-air-l") ?? null)))))) {
    return (xacFlagForKey(opts, "lean-out") + " is only valid with --lean, --render, --expand-macros, or --emit-air/--emit-air-l (use --bin/--out-elf for executables)");
  } else if ((al_truthy((opts.get("dry-run") ?? null)) && ((opts.get("setup-git-diff") ?? null) === null))) {
    return "--dry-run is only valid with --setup-git-diff";
  } else if ((al_truthy((opts.get("annotate") ?? null)) && ((opts.get("render") ?? null) === null))) {
    return "--annotate is only valid with --render";
  } else if (((!((opts.get("lean-module") ?? null) === null)) && (!(al_truthy((opts.get("lean") ?? null)))))) {
    return "--module/--lean-module is only valid with --lean";
  } else {
    return null;
  }
}

/** Reject mutually exclusive or incompatible flag combinations with --fmt mode. */
/** @param {XacOpts} opts @returns {unknown} */
function xacFmtConflictErr(opts) {
  if ((al_truthy((opts.get("fmt-in-place") ?? null)) && al_truthy((opts.get("fmt-check") ?? null)))) {
    return "--fmt-in-place and --fmt-check are mutually exclusive";
  } else if (al_truthy((opts.get("o1-set") ?? null))) {
    return "--fmt cannot be combined with -O1";
  } else if ((!((opts.get("manifest") ?? null) === null))) {
    return "--fmt cannot be combined with --aln-manifest (use --file <path>)";
  } else {
    const badk = xacFmtBadKey(mapKeys(opts), opts);
    if ((badk === null)) {
      return null;
    } else {
      return ("--fmt cannot be combined with " + xacFlagForKey(opts, badk));
    }
  }
}

/** Check for tool modes that bypass AOT compilation, even if a source input is present. */
/** @param {XacOpts} opts @returns {boolean} */
function xacNonCompileModeP(opts) {
  return al_or(
    (opts.get("reader-self-test") ?? null),
    () => al_or(
      (opts.get("verify") ?? null),
      () => al_or(
        (opts.get("verify-native") ?? null),
        () => al_or(
          (opts.get("compile-daemon") ?? null),
          () => al_or(
            (opts.get("daemon-start") ?? null),
            () => al_or(
              (opts.get("daemon-stop") ?? null),
              () => al_or(
                (opts.get("daemon-status") ?? null),
                () => al_or(
                  (opts.get("eval-fast") ?? null),
                  () => al_or(
                    (opts.get("setup-git-diff") ?? null),
                    () => al_or(
                      (opts.get("jit-aln") ?? null),
                      () => al_or(
                        (opts.get("lean") ?? null),
                        () => al_or(
                          (opts.get("expand-macros") ?? null),
                          () => al_or(
                            (opts.get("emit-air") ?? null),
                            () => al_or(
                              (opts.get("emit-air-l") ?? null),
                              () => al_or((opts.get("render") ?? null), () => (opts.get("fmt") ?? null))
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

/** Check whether assembly can chain into another mode or an AOT compile. */
/** @param {XacOpts} opts @returns {boolean} */
function xacHasActionAfterAssemble(opts) {
  return al_or(
    xacNonCompileModeP(opts),
    () => al_or((opts.get("file") ?? null), () => (opts.get("manifest") ?? null))
  );
}

/** Reject incompatible source inputs before dispatch, stream reads, or other side effects. */
/** @param {XacOpts} opts @returns {unknown} */
function xacSourceOutputConflictErr(opts) {
  const fileP = (opts.get("file") ?? null);
  const manP = (opts.get("manifest") ?? null);
  const autoXao = (opts.get("auto-xao") ?? null);
  if ((al_truthy(fileP) && al_truthy(manP))) {
    return "--file and --aln-manifest are mutually exclusive";
  } else if ((al_truthy((opts.get("jit-aln") ?? null)) && (al_truthy(fileP) || al_truthy(manP)))) {
    return "--jit-aln is mutually exclusive with --file and --aln-manifest";
  } else if ((al_truthy(autoXao) && al_truthy(manP))) {
    return "--auto-xao cannot be combined with --aln-manifest (use --file <path>)";
  } else {
    return null;
  }
}

/** Reject --check-only without a source or with any artifact, run, ACR or non-compile mode (it never publishes or runs). */
// local
/** @param {XacOpts} opts @returns {unknown} */
function xacCheckOnlyConflictErr(opts) {
  const nc = xacActiveNonCompileFlag(opts);
  if ((!(al_truthy((opts.get("check-only") ?? null))))) {
    return null;
  } else if ((((opts.get("file") ?? null) === null) && ((opts.get("manifest") ?? null) === null))) {
    return "--check-only requires --file <path> or --aln-manifest <path>";
  } else if ((!(nc === null))) {
    return ("--check-only cannot be combined with " + nc);
  } else if ((xacOutputModeCount(opts) > 0n)) {
    return "--check-only cannot be combined with --bin/--out-elf, --out-obj, --link-exe, --link-shared, or --link-staticlib";
  } else if ((!((opts.get("run") ?? null) === null))) {
    return "--check-only cannot be combined with --run";
  } else if (al_truthy((opts.get("acr") ?? null))) {
    return "--check-only cannot be combined with --acr";
  } else if (al_truthy((opts.get("lib") ?? null))) {
    return "--check-only cannot be combined with --lib";
  } else if ((!((opts.get("lib-tc") ?? null) === null))) {
    return "--check-only cannot be combined with --lib-tc";
  } else if (al_truthy((opts.get("win64-leaf-tier2") ?? null))) {
    return "--check-only cannot be combined with --win64-leaf-tier2";
  } else if (al_truthy((opts.get("strict-c-abi") ?? null))) {
    return "--check-only cannot be combined with --strict-c-abi";
  } else if ((!((opts.get("a64-lse") ?? null) === null))) {
    return ("--check-only cannot be combined with " + (al_equal((opts.get("a64-lse") ?? null), "off") ? "--no-a64-lse" : "--a64-lse"));
  } else if ((!((opts.get("a64-dotprod") ?? null) === null))) {
    return ("--check-only cannot be combined with " + (al_equal((opts.get("a64-dotprod") ?? null), "off") ? "--no-a64-dotprod" : "--a64-dotprod"));
  } else if ((!((opts.get("assemble") ?? null) === null))) {
    return "--check-only cannot be combined with --assemble";
  } else {
    return null;
  }
}

/** Top-level mode dispatcher with optional cached sys-stat tuple for --file. */
// local
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @param {unknown} fileSt @caps (!io !fs !net !exec !try) @returns {bigint} */
function xacDispatchSt(opts, selfDir, t0, fileSt) {
  if (al_truthy((opts.get("help") ?? null))) {
    return xacPrintHelp();
  } else if ((al_truthy(xacFreestandingTargetP(opts)) && (!(al_truthy((opts.get("lean") ?? null)))))) {
    return xacDispatchFreestanding(opts, selfDir, t0);
  } else if ((al_truthy((opts.get("native") ?? null)) &&
    ((opts.get("verify") ?? null) === null) &&
    ((opts.get("verify-native") ?? null) === null))) {
    return xacErrOpts(
      opts,
      "cli",
      "--native is only valid with --verify (use --verify --native or --verify-native)",
      1n,
      t0
    );
  } else if ((al_truthy((opts.get("verify-native") ?? null)) ||
    (al_truthy((opts.get("verify") ?? null)) && al_truthy((opts.get("native") ?? null))))) {
    return xacDoVerifyNative(opts, selfDir, t0);
  } else {
    const asmDir = (opts.get("assemble") ?? null);
    if ((!(asmDir === null))) {
      const hasNext = xacHasActionAfterAssemble(opts);
      const emitAsm = (al_bool(((opts.get("json") ?? null) === null)) || al_bool((!al_truthy(hasNext))));
      const arc = xacDoAssemble(asmDir, opts, emitAsm, t0);
      if (((!(arc === 0n)) || (!al_truthy(hasNext)))) {
        return arc;
      } else {
        return xacDispatchBuildSt(opts, selfDir, t0, null);
      }
    } else {
      return xacDispatchBuildSt(opts, selfDir, t0, fileSt);
    }
  }
}

/** Dispatch parsed CLI options with optional cached sys-stat tuple for --file. */
// local
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @param {unknown} fileSt @caps (!io !fs !net !exec !try) @returns {bigint} */
function xacDispatchBuildSt(opts, selfDir, t0, fileSt) {
  if ((al_truthy(xacFreestandingTargetP(opts)) && (!(al_truthy((opts.get("lean") ?? null)))))) {
    return xacDispatchFreestanding(opts, selfDir, t0);
  } else if (al_truthy((opts.get("reader-self-test") ?? null))) {
    return xacReaderSelfTest();
  } else if ((al_truthy((opts.get("native") ?? null)) &&
    ((opts.get("verify") ?? null) === null) &&
    ((opts.get("verify-native") ?? null) === null))) {
    return xacErrOpts(
      opts,
      "cli",
      "--native is only valid with --verify (use --verify --native or --verify-native)",
      1n,
      t0
    );
  } else if (al_truthy((opts.get("verify-native") ?? null))) {
    return xacDoVerifyNative(opts, selfDir, t0);
  } else if (al_truthy((opts.get("verify") ?? null))) {
    return xacDoVerify(opts, selfDir, t0);
  } else if (al_truthy((opts.get("compile-daemon") ?? null))) {
    return xacDoDaemon(opts, selfDir, t0);
  } else if (al_truthy((opts.get("daemon-start") ?? null))) {
    return xacDoDaemonStart(opts, selfDir, t0);
  } else if (al_truthy((opts.get("daemon-stop") ?? null))) {
    return xacDoDaemonStop(opts, t0);
  } else if (al_truthy((opts.get("daemon-status") ?? null))) {
    return xacDoDaemonStatus(opts, t0);
  } else if ((!((opts.get("eval-fast") ?? null) === null))) {
    return xacDoEvalFast(opts, selfDir, t0);
  } else if ((!((opts.get("setup-git-diff") ?? null) === null))) {
    return xacDoSetupGitDiff(opts, selfDir, t0);
  } else if ((!((opts.get("jit-aln") ?? null) === null))) {
    return xacDoJit(opts, selfDir, t0);
  } else if (al_truthy((opts.get("lean") ?? null))) {
    return xacDoLean(opts, selfDir, t0);
  } else if (al_truthy((opts.get("expand-macros") ?? null))) {
    return xacDoExpandMacros(opts, selfDir, t0);
  } else if ((al_truthy((opts.get("emit-air") ?? null)) || al_truthy((opts.get("emit-air-l") ?? null)))) {
    return xacDoEmitAir(opts, selfDir, t0);
  } else if ((!((opts.get("render") ?? null) === null))) {
    return xacDoRender(opts, selfDir, t0);
  } else if (al_truthy((opts.get("fmt") ?? null))) {
    return xacDoFmt(opts, selfDir, t0);
  } else {
    return xacDoCompileSt(opts, selfDir, t0, fileSt);
  }
}

/** Return embedded reader edge-case snippets (|...| escapes, quasiquote, BOM/NBSP/CR comments, shebang, malformed forms) for --reader-self-test. */
/** @returns {XacStrlist} */
function xacRcSnippets() {
  return [
    "(def f (x) (+ x 1) '|;| (+ x 1000))",
    "(def zz () '|nil)|) (def y () 1)",
    "(a |b c| d) |;| |\"| |)| |(| 1.5 -0.0 1e5 a.b 1. .5",
    "(a . b) (a |.| b) '|x| #(|y| 1.5) ''q",
    "\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
    "; only a comment |\n",
    "`(a ,x ,@xs) `(a `(b ,(c ,d)))",
    "'(a,b a`b a,@b ,,c `,d ,@e x# y#z)",
    "#!/usr/bin/env alien-run\n(+ 1 2)",
    "#!/bin/sh",
    "#!/bin/sh\n; comment\n(list 1 2)",
    "#!/bin/sh (unclosed \"quote\n(+ 3 4)",
    " #!/bin/sh\n(a)",
    "(a)\n#!/bin/sh",
    (bytesByte(239n) + bytesByte(187n) + bytesByte(191n) + "#!/bin/sh\n(a)"),
    " #!/bin/sh (\n1",
    "(a)\n#!/bin/sh (\n",
    ("(a" + bytesByte(12n) + "b" + bytesByte(11n) + "c " + bytesByte(194n) + bytesByte(160n) + "d " + bytesByte(239n) + bytesByte(187n) + bytesByte(191n) + "e)"),
    (bytesByte(239n) + bytesByte(187n) + bytesByte(191n) + "(a) (b)"),
    ("(a) ; c" + bytesByte(13n) + "(b)" + bytesByte(10n) + "(d)"),
    ("(a) ; c" + bytesByte(12n) + "(b)" + bytesByte(11n) + "(c)" + bytesByte(10n) + "(d)"),
    "(a",
    "\"abc",
    "(a |b)",
    ")",
    "#(a . b)",
    "'",
    "(a '(",
    "|"
  ];
}

/**
 * Agreed behaviour (readers review): these must be ACCEPTED by the native reader (agreement alone would also
 * pass if every reader rejected them).  \f, \v, NBSP and the BOM are ordinary symbol bytes; `;` comments end only at \n;
 * `#!` at byte offset 0 skips to `\n` or EOF.
 */
/** @caps !try @returns {boolean} */
function xacRcMustParseP() {
  return xacRcMustParseLoop([
    "`(a ,x ,@xs) `(a `(b ,(c ,d)))",
    "'(a,b a`b a,@b ,,c `,d ,@e x# y#z)",
    "#!/usr/bin/env alien-run\n(+ 1 2)",
    "#!/bin/sh",
    "#!/bin/sh\n; comment\n(list 1 2)",
    "#!/bin/sh (unclosed \"quote\n(+ 3 4)",
    ("(a" + bytesByte(12n) + "b" + bytesByte(11n) + "c)"),
    ("(" + bytesByte(194n) + bytesByte(160n) + "d)"),
    (bytesByte(239n) + bytesByte(187n) + bytesByte(191n) + "(a) (b)"),
    ("(a) ; c" + bytesByte(13n) + "(b)" + bytesByte(10n) + "(d)")
  ]);
}

/** Verify every snippet in the required-acceptance list parses cleanly under builtin parse-lisp. */
/** @param {XacStrlist} items @caps !try @returns {boolean} */
function xacRcMustParseLoop(items) {
  if ((items === null)) {
    return true;
  } else if (al_eq(al_at(xaTry(
    (() => {
      return parseLisp(head(items));
    })
  ), 0n), sym("ok"))) {
    return xacRcMustParseLoop(tail(items));
  } else {
    return null;
  }
}

/** Assert exact parsed form counts for form-feed, CR-in-comment, comma-in-quoted-list, and line-0-only shebang edge cases. */
/** @caps !try @returns {boolean} */
function xacRcFormCountOkP() {
  const a = xaTry(
    (() => {
      return parseLisp(("(a" + bytesByte(12n) + "b)"));
    })
  );
  const c = xaTry(
    (() => {
      return parseLisp(("(a) ; c" + bytesByte(13n) + "(b)" + bytesByte(10n) + "(d)"));
    })
  );
  const q = xaTry(
    (() => {
      return parseLisp("'(a,b)");
    })
  );
  const sb1 = xaTry(
    (() => {
      return parseLisp("#!/usr/bin/env alien-run\n(+ 1 2)");
    })
  );
  const sb0 = xaTry(
    (() => {
      return parseLisp("#!/bin/sh");
    })
  );
  const sbs = xaTry(
    (() => {
      return parseLisp(" #!/bin/sh\n(a)");
    })
  );
  const sb2 = xaTry(
    (() => {
      return parseLisp("(a)\n#!/bin/sh");
    })
  );
  const sbb = xaTry(
    (() => {
      return parseLisp((bytesByte(239n) + bytesByte(187n) + bytesByte(191n) + "#!/bin/sh\n(a)"));
    })
  );
  const sbe1 = xaTry(
    (() => {
      return parseLisp(" #!/bin/sh (\n1");
    })
  );
  const sbe2 = xaTry(
    (() => {
      return parseLisp("(a)\n#!/bin/sh (\n");
    })
  );
  return (
    al_eq(al_at(a, 0n), sym("ok")) &&
    (
      al_eq(al_at(c, 0n), sym("ok")) &&
      (
        al_eq(al_at(q, 0n), sym("ok")) &&
        (
          al_eq(al_at(sb1, 0n), sym("ok")) &&
          (
            al_eq(al_at(sb0, 0n), sym("ok")) &&
            (
              al_eq(al_at(sbs, 0n), sym("ok")) &&
              (
                al_eq(al_at(sb2, 0n), sym("ok")) &&
                (
                  al_eq(al_at(sbb, 0n), sym("ok")) &&
                  (
                    al_bool((!(al_eq(al_at(sbe1, 0n), sym("ok"))))) &&
                    (
                      al_bool((!(al_eq(al_at(sbe2, 0n), sym("ok"))))) &&
                      (
                        al_bool((al_len(head(al_at(a, 1n))) === 1n)) &&
                        (
                          al_bool((al_len(al_at(c, 1n)) === 2n)) &&
                          (
                            al_bool((al_len(head(tail(head(al_at(q, 1n))))) === 2n)) &&
                            (
                              al_bool((al_len(al_at(sb1, 1n)) === 1n)) &&
                              (
                                al_equal(head(al_at(sb1, 1n)), [sym("+"), 1n, 2n]) &&
                                (
                                  al_bool((al_at(sb0, 1n) === null)) &&
                                  (
                                    al_bool((al_len(al_at(sbs, 1n)) === 2n)) &&
                                    (al_bool((al_len(al_at(sb2, 1n)) === 2n)) && al_bool((al_len(al_at(sbb, 1n)) === 2n)))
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

/** Check that two parsed ASTs are structurally equal and format identically via format-program. */
/** @param {unknown} a @param {unknown} b @returns {boolean} */
function xacRcSame(a, b) {
  return (al_equal(a, b) && al_equal(formatProgram(a), formatProgram(b)));
}

/** Compare xac-parse-lisp against builtin parse-lisp on one input, requiring matching accept/reject and AST. */
/** @param {string} txt @caps !try @returns {unknown} */
function xacRcCheck(txt) {
  const b = xaTry(
    (() => {
      return parseLisp(txt);
    })
  );
  const m = xacParseLisp(txt);
  if (al_eq(al_at(b, 0n), sym("ok"))) {
    if ((head(m) === null)) {
      return "tool rejects input the compiler accepts";
    } else if (al_truthy(xacRcSame(al_at(b, 1n), tail(m)))) {
      return null;
    } else {
      return "AST differs from the compiler's reader";
    }
  } else if (al_truthy(head(m))) {
    return "tool accepts input the compiler rejects";
  } else {
    return null;
  }
}

/** Run reader-parity checks over every embedded snippet, returning the first failure message or nil. */
/** @param {XacStrlist} items @param {bigint} i @caps !try @returns {unknown} */
function xacRcCheckAll(items, i) {
  if ((items === null)) {
    return null;
  } else {
    const e = xacRcCheck(head(items));
    if ((e === null)) {
      return xacRcCheckAll(tail(items), al_wrap((i + 1n)));
    } else {
      return ("snippet " + al_str(i) + ": " + e);
    }
  }
}

/** Locate tests/reader_corpus.aln from the repo root or one directory below. */
/** @caps (!fs-ro !try) @returns {unknown} */
function xacRcCorpusPath() {
  if ((!(sysStat("tests/reader_corpus.aln") === null))) {
    return "tests/reader_corpus.aln";
  } else if ((!(sysStat("../tests/reader_corpus.aln") === null))) {
    return "../tests/reader_corpus.aln";
  } else {
    return null;
  }
}

/** Handle --reader-self-test: verify CLI reader parity and import prescan against the compiler's builtin reader. */
/** @caps (!io !fs-ro !try) @returns {bigint} */
function xacReaderSelfTest() {
  const e1 = xacRcCheckAll(xacRcSnippets(), 0n);
  const impOk = (
    al_truthy(xacMayHaveImportP("(def a () '|\"|) (import m)"))
      ? (
        al_truthy(xacMayHaveImportP("(def a () '|;|) (IMPORT m)"))
          ? (
            al_truthy(xacMayHaveImportP("(ImPoRt m)"))
              ? (
                al_truthy(xacMayHaveImportP("(|i\\mport| m)"))
                  ? (
                    al_truthy(xacMayHaveImportP("\\"))
                      ? al_bool((!(al_truthy(xacMayHaveImportP("(def a () 1)")))))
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
  const argsOk = (
    al_truthy(head(xacValidateArgs("")))
      ? (
        al_truthy(head(xacValidateArgs("  ")))
          ? (
            al_truthy(head(xacValidateArgs("; comment")))
              ? (
                al_truthy(head(xacValidateArgs("()")))
                  ? (
                    al_truthy(head(xacValidateArgs("(|a b| 2.5) ; comment")))
                      ? (
                        al_bool((head(xacValidateArgs("(42) (43)")) === null)) &&
                        (
                          al_bool((head(xacValidateArgs("(42) tail")) === null)) &&
                          al_bool((head(xacValidateArgs("(42 . 43)")) === null))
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
  );
  const cp = xacRcCorpusPath();
  const e2 = ((cp === null) ? null : xacRcCheck(readFile(cp)));
  const e3 = (
    (al_truthy(xacRcMustParseP()) && al_truthy(xacRcFormCountOkP()))
      ? null
      : "agreed reader syntax or whitespace bytes not accepted"
  );
  const bOk = (() => {
    const b1 = xacConcatPairContentsLoop(
      [
        cons("a.aln", "(module a (export f) (def f () 1))"),
        cons("b.aln", "#!/usr/bin/env alien\n(import a)\n(def main () (a/f))")
      ],
      null
    );
    const p1 = xaTry(
      (() => {
        return parseLisp(b1);
      })
    );
    const b2 = xacConcatPairContentsLoop([cons("a.aln", "#!/bin/sh\n#!/not-a-shebang\n(a)")], null);
    const p2 = xaTry(
      (() => {
        return parseLisp(b2);
      })
    );
    return (
      al_eq(al_at(p1, 0n), sym("ok")) &&
      (
        al_bool((al_len(al_at(p1, 1n)) === 3n)) &&
        (al_eq(al_at(p2, 0n), sym("ok")) && al_bool((al_len(al_at(p2, 1n)) === 2n)))
      )
    );
  })();
  const dupOk = (() => {
    const f1 = tail(xacParseLisp("(def (gid a) ((x a)) -> a x)"));
    const f2 = tail(xacParseLisp("(def (gid a) ((x a)) -> a x)"));
    const s1 = xacDupScanForms(f1, "a.aln", new Map(), null);
    const r2 = (mapp(s1) ? xacDupScanForms(f2, "b.aln", s1, null) : "");
    return (stringp(r2) && al_bool((stringFind(r2, "Duplicate definition of gid", 0n) >= 0n)));
  })();
  const modeOptOk = (() => {
    const p = ((xs) => {
      const r = xacParseArgsLoop(xs, xacDefaultOpts());
      if (al_truthy(head(r))) {
        return xacModeOnlyOptErr(tail(r));
      } else {
        return "parse-err";
      }
    });
    return (
      stringp(p(["--file", "a.aln", "--out", "b"])) &&
      (
        stringp(p(["--file", "a.aln", "--lean-out", "b"])) &&
        (
          stringp(p(["--file", "a.aln", "--render-out", "b"])) &&
          (
            stringp(p(["--file", "a.aln", "--dry-run"])) &&
            (
              stringp(p(["--file", "a.aln", "--annotate"])) &&
              (
                stringp(p(["--file", "a.aln", "--module", "M"])) &&
                (
                  al_bool((p(["--file", "a.aln", "--lean", "--out", "b", "--module", "M"]) === null)) &&
                  (
                    al_bool((p(["--file", "a.aln", "--render", "py", "--out", "b", "--annotate"]) === null)) &&
                    (
                      al_bool((p(["--file", "a.aln", "--expand-macros", "--out", "b"]) === null)) &&
                      (
                        al_bool((p(["--file", "a.aln", "--emit-air", "--out", "b"]) === null)) &&
                        al_bool((p(["--setup-git-diff", "py", "--dry-run"]) === null))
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
  })();
  if ((cp === null)) {
    print("[SKIP] reader-corpus: tests/reader_corpus.aln not found (run from the repo root)");
  } else {
    print((((e2 === null) ? "[PASS] " : "[FAIL] ") + "reader-corpus " + cp + ((e2 === null) ? "" : (": " + e2))));
  }
  print((((e1 === null) ? "[PASS] " : "[FAIL] ") + "reader-snippets" + ((e1 === null) ? "" : (": " + e1))));
  print((((e3 === null) ? "[PASS] " : "[FAIL] ") + "reader-agreed-syntax" + ((e3 === null) ? "" : (": " + e3))));
  print(((al_truthy(impOk) ? "[PASS] " : "[FAIL] ") + "import-prescan sees import after |...| tokens"));
  print(((al_truthy(bOk) ? "[PASS] " : "[FAIL] ") + "bundle-concat strips per-file byte-0 shebangs safely"));
  print(((al_truthy(argsOk) ? "[PASS] " : "[FAIL] ") + "--args accepts one proper list"));
  print(((al_truthy(dupOk) ? "[PASS] " : "[FAIL] ") + "dup-scan detects cross-file generic (def (f a) ...) duplicates"));
  print(((al_truthy(modeOptOk) ? "[PASS] " : "[FAIL] ") + "mode-only flags fail closed outside their owning modes"));
  if (((e1 === null) &&
    (e2 === null) &&
    (e3 === null) &&
    al_truthy(impOk) &&
    al_truthy(bOk) &&
    al_truthy(argsOk) &&
    al_truthy(dupOk) &&
    al_truthy(modeOptOk))) {
    return 0n;
  } else {
    return 1n;
  }
}

/** Reject --strict-types when combined with --no-typecheck or with non-compiling modes. */
/** @param {XacOpts} opts @returns {unknown} */
function xacStrictTypesConflictErr(opts) {
  if (((opts.get("strict-types") ?? null) === null)) {
    return null;
  } else if (al_truthy((opts.get("no-typecheck") ?? null))) {
    return cons("cli", "--strict-types cannot be combined with --no-typecheck");
  } else if (al_truthy((opts.get("lean") ?? null))) {
    return cons("lean", "--lean cannot be combined with --strict-types");
  } else if ((!((opts.get("render") ?? null) === null))) {
    return cons("render", "--render cannot be combined with --strict-types");
  } else if (al_truthy((opts.get("daemon-start") ?? null))) {
    return cons(
      "daemon-start",
      "--daemon-start cannot be combined with --strict-types (pass --strict-types per request on --fast or --eval-fast)"
    );
  } else if (al_truthy((opts.get("daemon-stop") ?? null))) {
    return cons("daemon-stop", "--daemon-stop cannot be combined with --strict-types");
  } else if (al_truthy((opts.get("daemon-status") ?? null))) {
    return cons("daemon-status", "--daemon-status cannot be combined with --strict-types");
  } else if ((!((opts.get("setup-git-diff") ?? null) === null))) {
    return cons("setup-git-diff", "--setup-git-diff cannot be combined with --strict-types");
  } else if (al_truthy((opts.get("reader-self-test") ?? null))) {
    return cons("cli", "--reader-self-test cannot be combined with --strict-types");
  } else if (((!((opts.get("assemble") ?? null) === null)) && (!al_truthy(xacHasActionAfterAssemble(opts))))) {
    return cons("assemble", "--assemble cannot be combined with --strict-types");
  } else {
    return null;
  }
}

/**
 * Map a stock ACR compile entry onto its `--acr-rt-qos` variant (mirrors xa-acr-rt-qos-entry in
 * src/xa_acr_driver.aln), so the flag swaps exactly the compiler `--call` target and nothing else.
 */
/** @param {string} base @returns {string} */
function xacAcrRtQosEntry(base) {
  if (al_equal(base, "xa-acr-compile-elf-packed")) {
    return "xa-acr-compile-elf-rt-qos-packed";
  } else if (al_equal(base, "xa-acr-compile-elf-o2-packed")) {
    return "xa-acr-compile-elf-o2-rt-qos-packed";
  } else if (al_equal(base, "xa-acr-compile-elf-coop-packed")) {
    return "xa-acr-compile-elf-coop-rt-qos-packed";
  } else if (al_equal(base, "xa-acr-compile-a64-elf-packed")) {
    return "xa-acr-compile-a64-elf-rt-qos-packed";
  } else if (al_equal(base, "xa-acr-compile-a64-elf-o2-packed")) {
    return "xa-acr-compile-a64-elf-o2-rt-qos-packed";
  } else if (al_equal(base, "xa-acr-compile-a64-elf-coop-packed")) {
    return "xa-acr-compile-a64-elf-coop-rt-qos-packed";
  } else {
    throw new Error(("--acr-rt-qos: no rt-qos variant of " + base));
  }
}

/** Reject invalid --acr option combinations and ACR-only flags used without --acr. */
/** @param {XacOpts} opts @returns {unknown} */
function xacAcrConflictErr(opts) {
  if (((opts.get("acr") ?? null) === null)) {
    if (al_truthy((opts.get("acr-coop") ?? null))) {
      return cons("cli", "--acr-coop requires --acr (or --runtime acr)");
    } else if (al_truthy((opts.get("acr-rt-qos") ?? null))) {
      return cons("cli", "--acr-rt-qos requires --acr (or --runtime acr)");
    } else if ((!((opts.get("acr-workers") ?? null) === null))) {
      return cons("cli", "--acr-workers requires --acr (or --runtime acr)");
    } else if (al_truthy((opts.get("no-actor-fastpath") ?? null))) {
      return cons("cli", "--no-actor-fastpath requires --acr (or --runtime acr)");
    } else {
      return null;
    }
  } else if ((!((opts.get("lib-tc") ?? null) === null))) {
    return cons("compile", ("--acr cannot be combined with --lib-tc=" + (opts.get("lib-tc") ?? null)));
  } else if (al_truthy((opts.get("win64-leaf-tier2") ?? null))) {
    return cons("compile", "--acr cannot be combined with --win64-leaf-tier2");
  } else if ((al_truthy(xacAcrObjTargetP(opts)) && (!al_truthy(xacObjModeP(opts))))) {
    return cons(
      "compile",
      ("--acr on " + (opts.get("target") ?? null) + " builds " + xacAcrObjKind(opts) + " object: use --out-obj (or --link-*)")
    );
  } else if ((al_truthy(xacAcrObjTargetP(opts)) &&
    (al_truthy((opts.get("acr-coop") ?? null)) || al_truthy((opts.get("acr-rt-qos") ?? null))))) {
    return cons(
      "compile",
      ("--acr-coop and --acr-rt-qos are not supported for " + (opts.get("target") ?? null) + " ACR objects")
    );
  } else if ((al_truthy(xacAcrObjTargetP(opts)) &&
    ((!((opts.get("acr-workers") ?? null) === null)) ||
      al_truthy((opts.get("no-actor-fastpath") ?? null))))) {
    return cons(
      "cli",
      "--acr-workers / --no-actor-fastpath apply to --acr runs; set ALIEN_ACR_WORKERS in the host process"
    );
  } else if ((al_truthy(xacAcrObjTargetP(opts)) &&
    ((!((opts.get("manifest") ?? null) === null)) ||
      (!((opts.get("minos") ?? null) === null)) ||
      (!((opts.get("sdk-version") ?? null) === null))))) {
    return cons(
      "compile",
      ("--acr on " + (opts.get("target") ?? null) + " supports --file, --lib, --lib-prefix, --emit-header, --emit-modulemap, --gc-size," + " --strict-types, --strict-c-abi and -O2")
    );
  } else if ((al_truthy(xacAcrObjTargetP(opts)) && al_truthy((opts.get("no-typecheck") ?? null)))) {
    return cons("compile", ("--acr on " + (opts.get("target") ?? null) + " does not support --no-typecheck"));
  } else if ((al_truthy(xacAcrObjTargetP(opts)) &&
    (al_truthy((opts.get("check-contracts") ?? null)) ||
      al_truthy((opts.get("debug-info") ?? null)) ||
      ((!((opts.get("caps") ?? null) === null)) && (!(al_equal((opts.get("caps") ?? null), "all"))))))) {
    return cons(
      "compile",
      ("--acr on " + al_or((opts.get("target") ?? null), () => "x86-64-linux") + " does not support --caps (other than all), --check-contracts or -g")
    );
  } else if (((!al_truthy(xacAcrObjTargetP(opts))) && (!al_truthy(xacElfExeTargetP(opts))))) {
    return cons(
      "compile",
      ("--acr is not supported on " + (opts.get("target") ?? null) + " (ACR targets: x86-64-linux, aarch64-linux, and Apple / Android --out-obj objects)")
    );
  } else if (((!al_truthy(xacAcrObjTargetP(opts))) &&
    (al_truthy(xacObjModeP(opts)) || al_truthy((opts.get("lib") ?? null))))) {
    return cons("compile", "--acr can only be used with ELF compilation (--file or --aln-manifest)");
  } else if ((al_truthy((opts.get("acr-coop") ?? null)) && al_truthy((opts.get("o2") ?? null)))) {
    return cons("compile", "--acr-coop cannot be combined with -O2");
  } else if ((!((opts.get("jit-aln") ?? null) === null))) {
    return cons("cli", "--acr cannot be combined with --jit-aln");
  } else if ((al_truthy((opts.get("sandbox") ?? null)) || al_truthy((opts.get("safe-jit") ?? null)))) {
    return cons("cli", "--acr cannot be combined with --sandbox or --safe-jit");
  } else if (al_truthy((opts.get("fast") ?? null))) {
    return cons("compile", "--acr cannot be combined with --fast");
  } else if (((al_truthy((opts.get("xao-cache") ?? null)) || al_truthy((opts.get("auto-xao") ?? null))) &&
    (!(al_equal(xacXaoLinkTarget(opts), "x86_64-linux"))))) {
    return cons("compile", "--acr with --xao-cache or --auto-xao is currently supported for x86-64-linux only");
  } else if (((al_truthy((opts.get("xao-cache") ?? null)) || al_truthy((opts.get("auto-xao") ?? null))) &&
    al_truthy((opts.get("acr-rt-qos") ?? null)))) {
    return cons("compile", "--acr-rt-qos cannot be combined with --xao-cache or --auto-xao");
  } else if ((!((opts.get("eval-fast") ?? null) === null))) {
    return cons("cli", "--acr cannot be combined with --eval-fast");
  } else if ((al_truthy((opts.get("compile-daemon") ?? null)) ||
    al_truthy((opts.get("daemon-start") ?? null)) ||
    al_truthy((opts.get("daemon-stop") ?? null)) ||
    al_truthy((opts.get("daemon-status") ?? null)))) {
    return cons("cli", "--acr cannot be combined with daemon modes");
  } else if ((al_truthy((opts.get("verify") ?? null)) ||
    al_truthy((opts.get("verify-native") ?? null)) ||
    al_truthy((opts.get("lean") ?? null)) ||
    (!((opts.get("render") ?? null) === null)) ||
    al_truthy((opts.get("fmt") ?? null)) ||
    al_truthy((opts.get("expand-macros") ?? null)) ||
    al_truthy((opts.get("emit-air") ?? null)) ||
    al_truthy((opts.get("emit-air-l") ?? null)) ||
    (!((opts.get("setup-git-diff") ?? null) === null)) ||
    al_truthy((opts.get("reader-self-test") ?? null)))) {
    return cons("cli", "--acr can only be used with ELF compilation (--file or --aln-manifest)");
  } else if ((!((opts.get("trace") ?? null) === null))) {
    return cons("compile", "--acr does not support --trace");
  } else if (al_truthy((opts.get("profile") ?? null))) {
    return cons(
      "compile",
      (
        al_truthy((opts.get("profile-json") ?? null))
          ? "--acr does not support --profile-json"
          : "--acr does not support --profile"
      )
    );
  } else {
    return null;
  }
}

/** Name the batch-compile, daemon-control or warm-eval mode selected in opts (the CLI stage label), or nil. */
/** @param {XacOpts} opts @returns {unknown} */
function xacDaemonLikeMode(opts) {
  if (al_truthy((opts.get("compile-daemon") ?? null))) {
    return "compile-daemon";
  } else if (al_truthy((opts.get("daemon-start") ?? null))) {
    return "daemon-start";
  } else if (al_truthy((opts.get("daemon-stop") ?? null))) {
    return "daemon-stop";
  } else if (al_truthy((opts.get("daemon-status") ?? null))) {
    return "daemon-status";
  } else if ((!((opts.get("eval-fast") ?? null) === null))) {
    return "eval-fast";
  } else {
    return null;
  }
}

/**
 * First per-build flag in opts that mode cannot honor, as it would be spelled on the command line, or nil:
 * `--compile-daemon` serves every batch request with the default packed x86-64 `-O1` shaken build and all capabilities,
 * the daemon controls build nothing, and `--eval-fast` runs in the daemon's sandboxed eval worker (which validates
 * `--caps` itself).
 */
/** @param {XacOpts} opts @param {string} mode @returns {unknown} */
function xacDaemonDroppedFlag(opts, mode) {
  const caps = (opts.get("caps") ?? null);
  if (((!(caps === null)) && (!(al_equal(mode, "eval-fast"))) && (!(al_equal(caps, "all"))))) {
    return ("--caps " + caps);
  } else if (al_truthy((opts.get("check-contracts") ?? null))) {
    return "--check-contracts";
  } else if ((!((opts.get("trace") ?? null) === null))) {
    return "--trace";
  } else if (al_truthy((opts.get("profile") ?? null))) {
    if (al_truthy((opts.get("profile-json") ?? null))) {
      return "--profile-json";
    } else {
      return "--profile";
    }
  } else if (al_truthy((opts.get("opt-size") ?? null))) {
    return "-Os";
  } else if (al_truthy((opts.get("o2") ?? null))) {
    return "-O2";
  } else if (al_truthy(xacNonX64TargetP(opts))) {
    return ("--target " + (opts.get("target") ?? null));
  } else if (al_truthy((opts.get("no-shake") ?? null))) {
    return "--no-shake";
  } else if ((al_truthy((opts.get("shake") ?? null)) && (!(al_equal(mode, "compile-daemon"))))) {
    return "--shake";
  } else if (al_truthy((opts.get("debug-info") ?? null))) {
    return "-g";
  } else {
    return null;
  }
}

/**
 * Fail closed instead of silently dropping a capability restriction, contract checks, tracing, profiling, -O2, an
 * AArch64 target or a shake setting that the batch compile daemon, the daemon controls or `--eval-fast` cannot apply.
 */
/** @param {XacOpts} opts @returns {unknown} */
function xacDaemonFlagsConflictErr(opts) {
  const mode = xacDaemonLikeMode(opts);
  const bad = ((mode === null) ? null : xacDaemonDroppedFlag(opts, mode));
  if ((bad === null)) {
    return null;
  } else if (al_equal(mode, "compile-daemon")) {
    return cons(
      mode,
      ("--compile-daemon does not support " + bad + " (batch requests always build the default x86-64 -O1 binary with all capabilities)")
    );
  } else if (al_equal(mode, "eval-fast")) {
    return cons(mode, ("--eval-fast does not support " + bad));
  } else {
    return cons(mode, ("--" + mode + " does not support " + bad + " (pass build flags per request on --fast)"));
  }
}

/** Reject --no-typecheck in verification, extraction, rendering, daemon-control, and non-compiling modes. */
/** @param {XacOpts} opts @returns {unknown} */
function xacNoTypecheckConflictErr(opts) {
  if (((opts.get("no-typecheck") ?? null) === null)) {
    return null;
  } else if (al_truthy((opts.get("verify") ?? null))) {
    return cons(
      "verify",
      "--verify cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program"
    );
  } else if (al_truthy((opts.get("lean") ?? null))) {
    return cons(
      "lean",
      "--lean cannot be combined with --no-typecheck (formal verification/extraction requires full static type checking)"
    );
  } else if ((!((opts.get("render") ?? null) === null))) {
    return cons("render", "--render cannot be combined with --no-typecheck");
  } else if (al_truthy((opts.get("daemon-start") ?? null))) {
    return cons(
      "daemon-start",
      "--daemon-start cannot be combined with --no-typecheck (pass --no-typecheck per request on --fast or --eval-fast)"
    );
  } else if (al_truthy((opts.get("daemon-stop") ?? null))) {
    return cons("daemon-stop", "--daemon-stop cannot be combined with --no-typecheck");
  } else if (al_truthy((opts.get("daemon-status") ?? null))) {
    return cons("daemon-status", "--daemon-status cannot be combined with --no-typecheck");
  } else if ((!((opts.get("setup-git-diff") ?? null) === null))) {
    return cons("setup-git-diff", "--setup-git-diff cannot be combined with --no-typecheck");
  } else if (al_truthy((opts.get("reader-self-test") ?? null))) {
    return cons("cli", "--reader-self-test cannot be combined with --no-typecheck");
  } else if (((!((opts.get("assemble") ?? null) === null)) && (!al_truthy(xacHasActionAfterAssemble(opts))))) {
    return cons("assemble", "--assemble cannot be combined with --no-typecheck");
  } else {
    return null;
  }
}

/** Count how many mutually exclusive primary build output flags are set in opts. */
/** @param {XacOpts} opts @returns {bigint} */
function xacOutputModeCount(opts) {
  return al_wrap((((!((opts.get("bin") ?? null) === null)) ? 1n : 0n) + al_wrap((((!((opts.get("out-obj") ?? null) === null)) ? 1n : 0n) + al_wrap((((!((opts.get("link-exe") ?? null) === null)) ? 1n : 0n) + al_wrap((((!((opts.get("link-shared") ?? null) === null)) ? 1n : 0n) + ((!((opts.get("link-staticlib") ?? null) === null)) ? 1n : 0n)))))))));
}

/** Return the first active `--wasm-*` flag name in opts, or nil if none is set. */
// local
/** @param {XacOpts} opts @returns {unknown} */
function xacFirstWasmFlag(opts) {
  if (al_truthy((opts.get("wasm-no-eh") ?? null))) {
    return "--wasm-no-eh";
  } else if (al_truthy((opts.get("wasm-no-simd") ?? null))) {
    return "--wasm-no-simd";
  } else if (al_truthy((opts.get("wasm-no-tail-call") ?? null))) {
    return "--wasm-no-tail-call";
  } else if (al_truthy((opts.get("wasm-compact") ?? null))) {
    return "--wasm-compact";
  } else if (al_truthy((opts.get("wasm-strip") ?? null))) {
    return "--wasm-strip";
  } else if (al_truthy((opts.get("wasm-embedded") ?? null))) {
    return "--wasm-embedded";
  } else if (al_truthy((opts.get("wasm-import-memory") ?? null))) {
    return "--wasm-import-memory";
  } else if ((!((opts.get("wasm-min-pages") ?? null) === null))) {
    return "--wasm-min-pages";
  } else if ((!((opts.get("wasm-max-pages") ?? null) === null))) {
    return "--wasm-max-pages";
  } else if ((!((opts.get("wasm-stack-size") ?? null) === null))) {
    return "--wasm-stack-size";
  } else {
    return null;
  }
}

/** Return the first active multi-target/object/link flag name in opts, or nil if none is set. */
/** @param {XacOpts} opts @returns {unknown} */
function xacFirstMtFlag(opts) {
  if ((!((opts.get("out-obj") ?? null) === null))) {
    return "--out-obj";
  } else if ((!((opts.get("link-exe") ?? null) === null))) {
    return "--link-exe";
  } else if ((!((opts.get("link-shared") ?? null) === null))) {
    return "--link-shared";
  } else if ((!((opts.get("link-staticlib") ?? null) === null))) {
    return "--link-staticlib";
  } else if (al_truthy((opts.get("lib") ?? null))) {
    return "--lib";
  } else if (al_truthy((opts.get("strict-c-abi") ?? null))) {
    return "--strict-c-abi";
  } else if ((!((opts.get("lib-prefix") ?? null) === null))) {
    return "--lib-prefix";
  } else if ((!((opts.get("lib-tc") ?? null) === null))) {
    return "--lib-tc";
  } else if (al_truthy((opts.get("win64-leaf-tier2") ?? null))) {
    return "--win64-leaf-tier2";
  } else if ((!((opts.get("emit-header") ?? null) === null))) {
    return "--emit-header";
  } else if ((!((opts.get("emit-modulemap") ?? null) === null))) {
    return "--emit-modulemap";
  } else if ((!((opts.get("android-api") ?? null) === null))) {
    return "--android-api";
  } else if ((!((opts.get("minos") ?? null) === null))) {
    return "--minos";
  } else if ((!((opts.get("sdk-version") ?? null) === null))) {
    return "--sdk-version";
  } else if ((!((opts.get("link-libs-rev") ?? null) === null))) {
    return "--link-lib";
  } else if ((!((opts.get("link-dirs-rev") ?? null) === null))) {
    return "--link-dir";
  } else if (al_truthy(xacWasmFlagsP(opts))) {
    return xacFirstWasmFlag(opts);
  } else if ((!((opts.get("a64-lse") ?? null) === null))) {
    if (al_equal((opts.get("a64-lse") ?? null), "off")) {
      return "--no-a64-lse";
    } else {
      return "--a64-lse";
    }
  } else if ((!((opts.get("a64-dotprod") ?? null) === null))) {
    if (al_equal((opts.get("a64-dotprod") ?? null), "off")) {
      return "--no-a64-dotprod";
    } else {
      return "--a64-dotprod";
    }
  } else {
    return null;
  }
}

/** Return the active non-compile mode flag name for conflict diagnostics, or nil. */
/** @param {XacOpts} opts @returns {unknown} */
function xacActiveNonCompileFlag(opts) {
  if (al_truthy((opts.get("emit-air") ?? null))) {
    return "--emit-air";
  } else if (al_truthy((opts.get("emit-air-l") ?? null))) {
    return "--emit-air-l";
  } else if (al_truthy((opts.get("lean") ?? null))) {
    return "--lean";
  } else if ((!((opts.get("render") ?? null) === null))) {
    return "--render";
  } else if (al_truthy((opts.get("fmt") ?? null))) {
    return "--fmt";
  } else if (al_truthy((opts.get("verify") ?? null))) {
    return "--verify";
  } else if (al_truthy((opts.get("verify-native") ?? null))) {
    return "--verify-native";
  } else if (al_truthy((opts.get("expand-macros") ?? null))) {
    return "--expand-macros";
  } else if ((!((opts.get("jit-aln") ?? null) === null))) {
    return "--jit-aln";
  } else if (al_truthy((opts.get("compile-daemon") ?? null))) {
    return "--compile-daemon";
  } else if (al_truthy((opts.get("daemon-start") ?? null))) {
    return "--daemon-start";
  } else if (al_truthy((opts.get("daemon-stop") ?? null))) {
    return "--daemon-stop";
  } else if (al_truthy((opts.get("daemon-status") ?? null))) {
    return "--daemon-status";
  } else if ((!((opts.get("eval-fast") ?? null) === null))) {
    return "--eval-fast";
  } else if ((!((opts.get("setup-git-diff") ?? null) === null))) {
    return "--setup-git-diff";
  } else if (al_truthy((opts.get("reader-self-test") ?? null))) {
    return "--reader-self-test";
  } else {
    return null;
  }
}

/** Reject modes that do not compile user code through a verified backend. */
// local
/** @param {XacOpts} opts @returns {unknown} */
function xacVerifyIrConflictErr(opts) {
  if (al_truthy((opts.get("verify-ir") ?? null))) {
    const other = al_or(
      xacActiveNonCompileFlag(opts),
      () => al_or(
        (al_truthy((opts.get("check-only") ?? null)) ? "--check-only" : null),
        () => al_or(
          (al_truthy((opts.get("assemble") ?? null)) ? "--assemble" : null),
          () => (al_truthy((opts.get("acr") ?? null)) ? "--acr" : null)
        )
      )
    );
    if (al_truthy(other)) {
      return cons("cli", ("--verify-ir cannot be combined with " + other));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Validate multi-target, --out-obj, --lib, Apple version, and --link-* flag combinations fail-closed. */
/** @param {XacOpts} opts @caps !exec @returns {unknown} */
function xacMtConflictErr(opts) {
  const apple = xacAppleTargetP(opts);
  const ios = xacIosTargetP(opts);
  const tgt = xacTargetName(opts);
  const ncFlag = xacActiveNonCompileFlag(opts);
  const mtFlag = xacFirstMtFlag(opts);
  const wasm = xacWasmTargetP(opts);
  const xtgt = al_or(xacAndroidTargetP(opts), () => al_or(xacWindowsTargetP(opts), () => wasm));
  if ((al_truthy(apple) && al_truthy((opts.get("safe-jit") ?? null)))) {
    return cons("jit", ("--safe-jit is not supported on " + tgt));
  } else if ((al_truthy(apple) && al_truthy((opts.get("sandbox") ?? null)))) {
    return cons("jit", ("--sandbox is not supported on " + tgt));
  } else if ((al_truthy(apple) && (!((opts.get("jit-aln") ?? null) === null)))) {
    return cons("jit", ("--jit-aln is not supported on " + tgt));
  } else if ((al_truthy(xtgt) && al_truthy((opts.get("safe-jit") ?? null)))) {
    return cons("jit", ("--safe-jit is not supported on " + tgt));
  } else if ((al_truthy(xtgt) && al_truthy((opts.get("sandbox") ?? null)))) {
    return cons("jit", ("--sandbox is not supported on " + tgt));
  } else if ((al_truthy(xtgt) && (!((opts.get("jit-aln") ?? null) === null)))) {
    return cons("jit", ("--jit-aln is not supported on " + tgt));
  } else if (((!(ncFlag === null)) && (!(mtFlag === null)))) {
    return cons("cli", (mtFlag + " cannot be combined with " + ncFlag));
  } else if (((!((opts.get("assemble") ?? null) === null)) &&
    (!al_truthy(xacHasActionAfterAssemble(opts))) &&
    (!(mtFlag === null)))) {
    return cons("cli", (mtFlag + " cannot be combined with --assemble"));
  } else if (((!al_truthy(xacElfExeTargetP(opts))) &&
    (!((opts.get("bin") ?? null) === null)) &&
    (!(((!((opts.get("xao-cache") ?? null) === null)) || al_truthy((opts.get("auto-xao") ?? null))) &&
      al_truthy(xacXaoTargetP(opts)))))) {
    return cons("compile", ("--out-elf is not supported on " + tgt + " (" + xacObjOnlyHint(opts) + ")"));
  } else if ((al_truthy(wasm) && (!(xacLinkMode(opts) === null)))) {
    return cons(
      "compile",
      ("--" + xacLinkMode(opts) + " is not supported on " + tgt + " (wasm32 has no native link step; the --out-obj <path.wasm> module is the final artifact)")
    );
  } else if ((al_truthy(xtgt) && (!al_truthy(ios)) && (!((opts.get("run") ?? null) === null)))) {
    return cons(
      "run",
      ("--run is not supported on " + tgt + " (cross-compiled artifact; run it on the target host)")
    );
  } else if (((!((opts.get("android-api") ?? null) === null)) && (!al_truthy(xacAndroidTargetP(opts))))) {
    return cons(
      "cli",
      ("--android-api is only supported on Android targets (aarch64-linux-android, x86-64-linux-android); got " + tgt)
    );
  } else if (((!((opts.get("a64-lse") ?? null) === null)) && (!al_truthy(xacAnyA64TargetP(opts))))) {
    return cons(
      "cli",
      ((al_equal((opts.get("a64-lse") ?? null), "off") ? "--no-a64-lse" : "--a64-lse") + " is only supported on AArch64 targets; got " + tgt)
    );
  } else if (((!((opts.get("a64-dotprod") ?? null) === null)) && (!al_truthy(xacAnyA64TargetP(opts))))) {
    return cons(
      "cli",
      ((al_equal((opts.get("a64-dotprod") ?? null), "off") ? "--no-a64-dotprod" : "--a64-dotprod") + " is only supported on AArch64 targets; got " + tgt)
    );
  } else if (((!((opts.get("emit-modulemap") ?? null) === null)) &&
    ((opts.get("emit-header") ?? null) === null))) {
    return cons("cli", "--emit-modulemap requires --emit-header <path>");
  } else if ((al_truthy(ios) && (!((opts.get("link-exe") ?? null) === null)))) {
    return cons(
      "compile",
      ("--link-exe is not supported on " + tgt + " (iOS targets are library-only; use --out-obj or --link-staticlib)")
    );
  } else if ((al_truthy(ios) && (!((opts.get("run") ?? null) === null)))) {
    return cons("run", ("--run is not supported on " + tgt + " (iOS targets are library-only)"));
  } else if ((al_truthy(xacDarwinTargetP(opts)) &&
    (!((opts.get("run") ?? null) === null)) &&
    (!al_truthy(xacHostDarwinP())))) {
    return cons("run", "--run on aarch64-apple-darwin is not supported on a non-Darwin host");
  } else if (((!((opts.get("minos") ?? null) === null)) && (!al_truthy(apple)))) {
    return cons(
      "cli",
      ("--minos is only supported on Apple targets (aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim); got " + tgt)
    );
  } else if (((!((opts.get("sdk-version") ?? null) === null)) && (!al_truthy(apple)))) {
    return cons(
      "cli",
      ("--sdk-version is only supported on Apple targets (aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim); got " + tgt)
    );
  } else if (((!((opts.get("out-obj") ?? null) === null)) && (!((opts.get("bin") ?? null) === null)))) {
    return cons("cli", "--out-obj cannot be combined with --out-elf/--bin");
  } else if ((xacOutputModeCount(opts) > 1n)) {
    return cons(
      "cli",
      "--out-elf/--bin, --out-obj, --link-exe, --link-shared, and --link-staticlib are mutually exclusive"
    );
  } else if ((al_truthy((opts.get("lib") ?? null)) && (!((opts.get("bin") ?? null) === null)))) {
    return cons(
      "cli",
      "--lib cannot be combined with --out-elf (use --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>)"
    );
  } else if ((al_truthy((opts.get("lib") ?? null)) && (!((opts.get("link-exe") ?? null) === null)))) {
    return cons(
      "cli",
      "--lib cannot be combined with --link-exe (use --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>)"
    );
  } else if ((al_truthy((opts.get("lib") ?? null)) && (!al_truthy(xacObjModeP(opts))))) {
    return cons("cli", "--lib requires --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>");
  } else if (((!((opts.get("lib-prefix") ?? null) === null)) && (!al_truthy(xacEffectiveLibP(opts))))) {
    return cons("cli", "--lib-prefix requires --lib (or --link-shared/--link-staticlib, or an iOS target)");
  } else if (((!((opts.get("lib-tc") ?? null) === null)) && (!al_truthy(xacEffectiveLibP(opts))))) {
    return cons("cli", "--lib-tc requires --lib (or --link-shared/--link-staticlib)");
  } else if (((!((opts.get("lib-tc") ?? null) === null)) && (!(al_equal(tgt, "x86-64-linux"))))) {
    return cons("cli", ("--lib-tc is only supported on x86-64-linux --lib; got " + tgt));
  } else if (((!((opts.get("lib-tc") ?? null) === null)) && al_truthy((opts.get("freestanding") ?? null)))) {
    return cons("cli", "--lib-tc cannot be combined with --freestanding");
  } else if ((al_equal((opts.get("lib-tc") ?? null), "r15") &&
    (al_truthy((opts.get("safe-jit") ?? null)) || al_truthy((opts.get("sandbox") ?? null))))) {
    return cons("jit", "--lib-tc=r15 cannot be combined with --safe-jit or --sandbox");
  } else if ((al_truthy((opts.get("win64-leaf-tier2") ?? null)) &&
    (!(al_truthy(xacObjModeP(opts)) && al_truthy(xacEffectiveLibP(opts)))))) {
    return cons("cli", "--win64-leaf-tier2 requires --lib with --out-obj (or --link-shared/--link-staticlib)");
  } else if ((al_truthy((opts.get("win64-leaf-tier2") ?? null)) &&
    (!(al_equal(tgt, "x86-64-pc-windows-msvc"))))) {
    return cons("cli", ("--win64-leaf-tier2 is only supported on x86-64-pc-windows-msvc --lib; got " + tgt));
  } else if ((al_truthy((opts.get("win64-leaf-tier2") ?? null)) &&
    al_truthy((opts.get("freestanding") ?? null)))) {
    return cons("cli", "--win64-leaf-tier2 cannot be combined with --freestanding");
  } else if (((!((opts.get("emit-header") ?? null) === null)) && (!al_truthy(xacObjModeP(opts))))) {
    return cons("cli", "--emit-header requires --out-obj, --link-exe, --link-shared, or --link-staticlib");
  } else if ((al_truthy((opts.get("strict-c-abi") ?? null)) && (!al_truthy(xacObjModeP(opts))))) {
    return cons("cli", "--strict-c-abi requires --out-obj, --link-exe, --link-shared, or --link-staticlib");
  } else if ((((!((opts.get("link-libs-rev") ?? null) === null)) ||
      (!((opts.get("link-dirs-rev") ?? null) === null))) &&
    ((opts.get("link-exe") ?? null) === null) &&
    ((opts.get("link-shared") ?? null) === null))) {
    return cons("cli", "--link-lib and --link-dir require --link-exe or --link-shared");
  } else if (((!((opts.get("run") ?? null) === null)) &&
    ((!((opts.get("out-obj") ?? null) === null)) ||
      (!((opts.get("link-shared") ?? null) === null)) ||
      (!((opts.get("link-staticlib") ?? null) === null)) ||
      al_truthy((opts.get("lib") ?? null))))) {
    return cons("cli", "--run cannot be combined with --out-obj, --lib, --link-shared, or --link-staticlib");
  } else if ((((!((opts.get("xao-cache") ?? null) === null)) || al_truthy((opts.get("auto-xao") ?? null))) &&
    (al_truthy(xacObjModeP(opts)) || (!al_truthy(xacXaoTargetP(opts)))))) {
    return cons(
      "compile",
      "--xao-cache/--auto-xao supports Linux ELF64, Apple Silicon (darwin/ios/ios-sim), and Windows x64 COFF targets (without --out-obj/--link-*/--lib)"
    );
  } else if ((((!((opts.get("xao-cache") ?? null) === null)) || al_truthy((opts.get("auto-xao") ?? null))) &&
    (!al_truthy(xacElfExeTargetP(opts))) &&
    (!((opts.get("gc-size") ?? null) === null)))) {
    return cons(
      "compile",
      "--gc-size cannot be combined with --xao-cache/--auto-xao on Apple Silicon or Windows targets"
    );
  } else if (((!al_truthy(xacElfExeTargetP(opts))) &&
    (ncFlag === null) &&
    (!al_truthy(xacObjModeP(opts))) &&
    (!(((!((opts.get("xao-cache") ?? null) === null)) || al_truthy((opts.get("auto-xao") ?? null))) &&
      al_truthy(xacXaoTargetP(opts)))) &&
    ((!((opts.get("file") ?? null) === null)) || (!((opts.get("manifest") ?? null) === null))))) {
    return cons("compile", ("--out-elf is not supported on " + tgt + " (" + xacObjOnlyHint(opts) + ")"));
  } else {
    return null;
  }
}

/** Apply ALIEN_A64_LSE=1|0 only for AArch64 compile invocations after non-compile mode conflict checks pass. */
// local
/** @param {XacOpts} opts @caps (!fs-ro !exec !try) @returns {XacOpts} */
function xacApplyLseEnv(opts) {
  if ((((opts.get("a64-lse") ?? null) === null) &&
    (xacActiveNonCompileFlag(opts) === null) &&
    (!(al_truthy((opts.get("check-only") ?? null)))) &&
    (!(al_truthy((opts.get("assemble") ?? null)))) &&
    (!(al_truthy((opts.get("help") ?? null)))) &&
    (!al_truthy(xacFreestandingTargetP(opts))) &&
    al_truthy(xacAnyA64TargetP(opts)))) {
    const lseEnv = xacGetenv("ALIEN_A64_LSE");
    if (al_equal(lseEnv, "1")) {
      return mapPut(opts, "a64-lse", "on");
    } else if (al_equal(lseEnv, "0")) {
      return mapPut(opts, "a64-lse", "off");
    } else {
      return opts;
    }
  } else {
    return opts;
  }
}

/** Exported standalone xa_cli entrypoint: handle internal daemon RPC worker, parse/validate args, snapshot streams, and dispatch. */
/** @caps (!io !fs !net !exec !try) @returns {bigint} */
function xaCliMain() {
  const t0 = sysTimeNs();
  const argv = sysArgv();
  const argv0 = al_list_head_or(argv, "");
  const args = ((argv === null) ? null : tail(argv));
  const selfDir = argv0;
  if (al_equal(head(args), "--internal-daemon-rpc")) {
    const ms = xacParseUint(nth(2n, args));
    if (((!(head(tail(args)) === null)) && al_truthy(ms) && (ms >= 1n) && (ms <= 60000n))) {
      return xacUxRpcWorker(
        head(tail(args)),
        ms,
        al_equal(al_list_head_or(tail(tail(tail(args))), null), "pipe")
      );
    } else {
      return 1n;
    }
  } else if ((args === null)) {
    return xacErr("no arguments given (use --help for usage)");
  } else {
    return xacLetOkWith(
      e((al_truthy(xacListContainsP(args, "--json")) ? xacEmitJsonErr("cli", e, 1n, t0) : xacErr(e))),
      (opts0(xacHostDarwinResult(xacParseArgsLoop(args, xacDefaultOpts()))))(_args(xacValidateArgs((opts0.get("args") ?? null)))),
      (() => {
        const sourceOutputErr = xacSourceOutputConflictErr(opts0);
        const irErr = xacVerifyIrConflictErr(opts0);
        const preErr = (al_truthy((opts0.get("help") ?? null)) ? null : ((al_truthy((opts0.get("lean") ?? null)) && al_truthy((opts0.get("alien-s") ?? null))) ? xacLeanAlienSPreErr(opts0) : ((al_truthy(xacFreestandingTargetP(opts0)) && al_truthy((opts0.get("lean") ?? null))) ? cons(
          "lean",
          ("--lean on freestanding target " + (opts0.get("target") ?? null) + " requires --alien-s")
        ) : (al_truthy(xacFreestandingTargetP(opts0)) ? xacFsPreErr(opts0) : ((!(xacHostedFsFlagErr(opts0) === null)) ? xacHostedFsFlagErr(opts0) : ((al_truthy((opts0.get("strict-types") ?? null)) &&
          al_truthy((opts0.get("no-typecheck") ?? null))) ? cons("cli", "--strict-types cannot be combined with --no-typecheck") : (al_truthy(sourceOutputErr) ? cons("cli", sourceOutputErr) : (al_truthy(irErr) ? irErr : ((!(xacCheckOnlyConflictErr(opts0) === null)) ? cons("cli", xacCheckOnlyConflictErr(opts0)) : ((al_truthy((opts0.get("native") ?? null)) &&
          ((opts0.get("verify") ?? null) === null) &&
          ((opts0.get("verify-native") ?? null) === null)) ? cons("cli", "--native is only valid with --verify (use --verify --native or --verify-native)") : ((al_truthy((opts0.get("verify-native") ?? null)) ||
          (al_truthy((opts0.get("verify") ?? null)) && al_truthy((opts0.get("native") ?? null)))) ? (() => {
          const ce = xacVerifyNativeConflictErr(opts0);
          if ((ce === null)) {
            return null;
          } else {
            return cons("verify-native", ce);
          }
        })() : ((!(xacStrictTypesConflictErr(opts0) === null)) ? xacStrictTypesConflictErr(opts0) : ((!(xacAcrConflictErr(opts0) === null)) ? xacAcrConflictErr(opts0) : ((!(xacDebugInfoModeErr(opts0) === null)) ? xacDebugInfoModeErr(opts0) : ((!(xacO0ModeErr(opts0) === null)) ? xacO0ModeErr(opts0) : ((!(xacDaemonFlagsConflictErr(opts0) === null)) ? xacDaemonFlagsConflictErr(opts0) : ((!(xacNoTypecheckConflictErr(opts0) === null)) ? xacNoTypecheckConflictErr(opts0) : ((!(xacFmtOnlyOptErr(opts0) === null)) ? cons("cli", xacFmtOnlyOptErr(opts0)) : ((!(xacModeOnlyOptErr(opts0) === null)) ? cons("cli", xacModeOnlyOptErr(opts0)) : (al_truthy((opts0.get("fmt") ?? null)) ? (() => {
          const ce = xacFmtConflictErr(opts0);
          if ((ce === null)) {
            return null;
          } else {
            return cons("fmt", ce);
          }
        })() : (al_truthy((opts0.get("expand-macros") ?? null)) ? (() => {
          const ce = xacExpandMacrosConflictErr(opts0);
          if ((ce === null)) {
            return null;
          } else {
            return cons("expand-macros", ce);
          }
        })() : ((al_truthy((opts0.get("emit-air") ?? null)) || al_truthy((opts0.get("emit-air-l") ?? null))) ? (() => {
          const ce = xacEmitAirConflictErr(opts0);
          if ((ce === null)) {
            return null;
          } else {
            return cons((al_truthy((opts0.get("emit-air-l") ?? null)) ? "emit-air-l" : "emit-air"), ce);
          }
        })() : ((!(xacMtConflictErr(opts0) === null)) ? xacMtConflictErr(opts0) : null)))))))))))))))))))))));
        if ((!(preErr === null))) {
          return xacErrOpts(opts0, head(preErr), tail(preErr), 1n, t0);
        } else {
          const opts1 = xacApplyLseEnv(opts0);
          const mres = xacMatKeys(
            (
              al_truthy((opts1.get("fmt-in-place") ?? null))
                ? ["file-arg", "aln-file-arg", "jit-aln"]
                : ["file", "file-arg", "aln-file-arg", "jit-aln"]
            ),
            opts1,
            null
          );
          if ((head(mres) === null)) {
            const rc = xacErrOpts(opts1, "cli", head(tail(mres)), 1n, t0);
            xacRmTempDir(tail(tail(mres)));
            return rc;
          } else {
            const mp = tail(mres);
            const rc = xacDispatchSt(al_at(mp, 0n), selfDir, t0, al_at(mp, 2n));
            xacRmTempDir(al_at(mp, 1n));
            return rc;
          }
        }
      })()
    );
  }
}

