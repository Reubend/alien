# [Alien pure view (python) | 37 fns, 0 structs | 12 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Return the compiler module names in Makefile COMPILER_MODULES order for --assemble.
def xac_compiler_modules() -> XacStrlist:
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
    ]

# Whitelist option keys permitted alongside --fmt / --fmt-in-place / --fmt-check.
def xac_fmt_allowed_key_p(k: str) -> bool:
    return (
        al_equal(k, "lean-out-flag") or
        (
            al_equal(k, "fmt") or
            (
                al_equal(k, "fmt-in-place") or
                (
                    al_equal(k, "fmt-check") or
                    (
                        al_equal(k, "fmt-bin") or
                        (
                            al_equal(k, "no-letstar") or
                            (
                                al_equal(k, "no-thread") or
                                (
                                    al_equal(k, "no-cond") or
                                    (
                                        al_equal(k, "no-and") or
                                        (al_equal(k, "file") or (al_equal(k, "orig-file") or al_equal(k, "json")))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Convert an internal options map key back into its user-facing '--flag' spelling for error messages.
def xac_flag_for_key(opts: XacOpts, k: str) -> str:
    if al_equal(k, "lean-out"):
        return al_map_get_or(opts, "lean-out-flag", "--lean-out")
    elif al_equal(k, "aln-manifest"):
        return "--aln-manifest"
    elif al_equal(k, "link-libs-rev"):
        return "--link-lib"
    elif al_equal(k, "link-dirs-rev"):
        return "--link-dir"
    elif al_equal(k, "quoted-defs-rev"):
        return "--quoted-def"
    elif al_equal(k, "sources-rev"):
        return "--source"
    elif al_equal(k, "a64-lse"):
        if al_equal(opts.get("a64-lse"), "off"):
            return "--no-a64-lse"
        else:
            return "--a64-lse"
    elif al_equal(k, "a64-dotprod"):
        if al_equal(opts.get("a64-dotprod"), "off"):
            return "--no-a64-dotprod"
        else:
            return "--a64-dotprod"
    else:
        return ("--" + k)

# Find the first active CLI option key incompatible with --fmt mode.
def xac_fmt_bad_key(ks: XacStrlist, opts: XacOpts) -> Any:
    return xac_find_bad_opt_key(ks, opts, xac_fmt_allowed_key_p)

# Reject formatter-only flags (--fmt-bin, --no-letstar/thread/cond/and) when --fmt is not enabled.
def xac_fmt_only_opt_err(opts: XacOpts) -> Any:
    if al_truthy(opts.get("fmt")):
        return None
    elif (not (opts.get("fmt-bin") is None)):
        return "--fmt-bin is only valid with --fmt/--fmt-in-place/--fmt-check"
    elif al_truthy(opts.get("no-letstar")):
        return "--no-letstar is only valid with --fmt/--fmt-in-place/--fmt-check"
    elif al_truthy(opts.get("no-thread")):
        return "--no-thread is only valid with --fmt/--fmt-in-place/--fmt-check"
    elif al_truthy(opts.get("no-cond")):
        return "--no-cond is only valid with --fmt/--fmt-in-place/--fmt-check"
    elif al_truthy(opts.get("no-and")):
        return "--no-and is only valid with --fmt/--fmt-in-place/--fmt-check"
    else:
        return None

# Reject mode-specific flags (--out/--lean-out/--render-out, --dry-run, --annotate, --module/--lean-module)
# when their owning mode is not selected so options are never silently ignored.
# local
def xac_mode_only_opt_err(opts: XacOpts) -> Any:
    if ((not (opts.get("lean-out") is None)) and
        (not al_truthy(opts.get("fmt"))) and
        (not al_truthy(opts.get("lean"))) and
        (opts.get("render") is None) and
        (not al_truthy(opts.get("expand-macros"))) and
        (not al_truthy(opts.get("emit-air"))) and
        (not al_truthy(opts.get("emit-air-l")))):
        return (xac_flag_for_key(opts, "lean-out") + " is only valid with --lean, --render, --expand-macros, or --emit-air/--emit-air-l (use --bin/--out-elf for executables)")
    elif (al_truthy(opts.get("dry-run")) and (opts.get("setup-git-diff") is None)):
        return "--dry-run is only valid with --setup-git-diff"
    elif (al_truthy(opts.get("annotate")) and (opts.get("render") is None)):
        return "--annotate is only valid with --render"
    elif ((not (opts.get("lean-module") is None)) and (not al_truthy(opts.get("lean")))):
        return "--module/--lean-module is only valid with --lean"
    else:
        return None

# Reject mutually exclusive or incompatible flag combinations with --fmt mode.
def xac_fmt_conflict_err(opts: XacOpts) -> Any:
    if (al_truthy(opts.get("fmt-in-place")) and al_truthy(opts.get("fmt-check"))):
        return "--fmt-in-place and --fmt-check are mutually exclusive"
    elif al_truthy(opts.get("o1-set")):
        return "--fmt cannot be combined with -O1"
    elif (not (opts.get("manifest") is None)):
        return "--fmt cannot be combined with --aln-manifest (use --file <path>)"
    else:
        badk = xac_fmt_bad_key(map_keys(opts), opts)
        if (badk is None):
            return None
        else:
            return ("--fmt cannot be combined with " + xac_flag_for_key(opts, badk))

# Check for tool modes that bypass AOT compilation, even if a source input is present.
def xac_non_compile_mode_p(opts: XacOpts) -> bool:
    return al_or(
        opts.get("reader-self-test"),
        lambda: al_or(
            opts.get("verify"),
            lambda: al_or(
                opts.get("verify-native"),
                lambda: al_or(
                    opts.get("compile-daemon"),
                    lambda: al_or(
                        opts.get("daemon-start"),
                        lambda: al_or(
                            opts.get("daemon-stop"),
                            lambda: al_or(
                                opts.get("daemon-status"),
                                lambda: al_or(
                                    opts.get("eval-fast"),
                                    lambda: al_or(
                                        opts.get("setup-git-diff"),
                                        lambda: al_or(
                                            opts.get("jit-aln"),
                                            lambda: al_or(
                                                opts.get("lean"),
                                                lambda: al_or(
                                                    opts.get("expand-macros"),
                                                    lambda: al_or(
                                                        opts.get("emit-air"),
                                                        lambda: al_or(opts.get("emit-air-l"), lambda: al_or(opts.get("render"), lambda: opts.get("fmt")))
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

# Check whether assembly can chain into another mode or an AOT compile.
def xac_has_action_after_assemble(opts: XacOpts) -> bool:
    return al_or(
        xac_non_compile_mode_p(opts),
        lambda: al_or(opts.get("file"), lambda: opts.get("manifest"))
    )

# Reject incompatible source inputs before dispatch, stream reads, or other side effects.
def xac_source_output_conflict_err(opts: XacOpts) -> Any:
    file_p = opts.get("file")
    man_p = opts.get("manifest")
    auto_xao = opts.get("auto-xao")
    if (al_truthy(file_p) and al_truthy(man_p)):
        return "--file and --aln-manifest are mutually exclusive"
    elif (al_truthy(opts.get("jit-aln")) and (al_truthy(file_p) or al_truthy(man_p))):
        return "--jit-aln is mutually exclusive with --file and --aln-manifest"
    elif (al_truthy(auto_xao) and al_truthy(man_p)):
        return "--auto-xao cannot be combined with --aln-manifest (use --file <path>)"
    else:
        return None

# Reject --check-only without a source or with any artifact, run, ACR or non-compile mode (it never publishes or runs).
# local
def xac_check_only_conflict_err(opts: XacOpts) -> Any:
    nc = xac_active_non_compile_flag(opts)
    if (not al_truthy(opts.get("check-only"))):
        return None
    elif ((opts.get("file") is None) and (opts.get("manifest") is None)):
        return "--check-only requires --file <path> or --aln-manifest <path>"
    elif (not (nc is None)):
        return ("--check-only cannot be combined with " + nc)
    elif (xac_output_mode_count(opts) > 0):
        return "--check-only cannot be combined with --bin/--out-elf, --out-obj, --link-exe, --link-shared, or --link-staticlib"
    elif (not (opts.get("run") is None)):
        return "--check-only cannot be combined with --run"
    elif al_truthy(opts.get("acr")):
        return "--check-only cannot be combined with --acr"
    elif al_truthy(opts.get("lib")):
        return "--check-only cannot be combined with --lib"
    elif (not (opts.get("lib-tc") is None)):
        return "--check-only cannot be combined with --lib-tc"
    elif al_truthy(opts.get("win64-leaf-tier2")):
        return "--check-only cannot be combined with --win64-leaf-tier2"
    elif al_truthy(opts.get("strict-c-abi")):
        return "--check-only cannot be combined with --strict-c-abi"
    elif (not (opts.get("a64-lse") is None)):
        return ("--check-only cannot be combined with " + ("--no-a64-lse" if al_equal(opts.get("a64-lse"), "off") else "--a64-lse"))
    elif (not (opts.get("a64-dotprod") is None)):
        return ("--check-only cannot be combined with " + ("--no-a64-dotprod" if al_equal(opts.get("a64-dotprod"), "off") else "--a64-dotprod"))
    elif (not (opts.get("assemble") is None)):
        return "--check-only cannot be combined with --assemble"
    else:
        return None

# Top-level mode dispatcher with optional cached sys-stat tuple for --file.
# local
# !caps: (!io !fs !net !exec !try)
def xac_dispatch_st(opts: XacOpts, self_dir: str, t0: int, file_st: Any) -> int:
    if al_truthy(opts.get("help")):
        return xac_print_help()
    elif (al_truthy(xac_freestanding_target_p(opts)) and (not al_truthy(opts.get("lean")))):
        return xac_dispatch_freestanding(opts, self_dir, t0)
    elif (al_truthy(opts.get("native")) and
        (opts.get("verify") is None) and
        (opts.get("verify-native") is None)):
        return xac_err_opts(
            opts,
            "cli",
            "--native is only valid with --verify (use --verify --native or --verify-native)",
            1,
            t0
        )
    elif (al_truthy(opts.get("verify-native")) or
        (al_truthy(opts.get("verify")) and al_truthy(opts.get("native")))):
        return xac_do_verify_native(opts, self_dir, t0)
    else:
        asm_dir = opts.get("assemble")
        if (not (asm_dir is None)):
            has_next = xac_has_action_after_assemble(opts)
            emit_asm = (al_bool((opts.get("json") is None)) or al_bool((not al_truthy(has_next))))
            arc = xac_do_assemble(asm_dir, opts, emit_asm, t0)
            if ((not al_num_eq(arc, 0)) or (not al_truthy(has_next))):
                return arc
            else:
                return xac_dispatch_build_st(opts, self_dir, t0, None)
        else:
            return xac_dispatch_build_st(opts, self_dir, t0, file_st)

# Dispatch parsed CLI options with optional cached sys-stat tuple for --file.
# local
# !caps: (!io !fs !net !exec !try)
def xac_dispatch_build_st(opts: XacOpts, self_dir: str, t0: int, file_st: Any) -> int:
    if (al_truthy(xac_freestanding_target_p(opts)) and (not al_truthy(opts.get("lean")))):
        return xac_dispatch_freestanding(opts, self_dir, t0)
    elif al_truthy(opts.get("reader-self-test")):
        return xac_reader_self_test()
    elif (al_truthy(opts.get("native")) and
        (opts.get("verify") is None) and
        (opts.get("verify-native") is None)):
        return xac_err_opts(
            opts,
            "cli",
            "--native is only valid with --verify (use --verify --native or --verify-native)",
            1,
            t0
        )
    elif al_truthy(opts.get("verify-native")):
        return xac_do_verify_native(opts, self_dir, t0)
    elif al_truthy(opts.get("verify")):
        return xac_do_verify(opts, self_dir, t0)
    elif al_truthy(opts.get("compile-daemon")):
        return xac_do_daemon(opts, self_dir, t0)
    elif al_truthy(opts.get("daemon-start")):
        return xac_do_daemon_start(opts, self_dir, t0)
    elif al_truthy(opts.get("daemon-stop")):
        return xac_do_daemon_stop(opts, t0)
    elif al_truthy(opts.get("daemon-status")):
        return xac_do_daemon_status(opts, t0)
    elif (not (opts.get("eval-fast") is None)):
        return xac_do_eval_fast(opts, self_dir, t0)
    elif (not (opts.get("setup-git-diff") is None)):
        return xac_do_setup_git_diff(opts, self_dir, t0)
    elif (not (opts.get("jit-aln") is None)):
        return xac_do_jit(opts, self_dir, t0)
    elif al_truthy(opts.get("lean")):
        return xac_do_lean(opts, self_dir, t0)
    elif al_truthy(opts.get("expand-macros")):
        return xac_do_expand_macros(opts, self_dir, t0)
    elif (al_truthy(opts.get("emit-air")) or al_truthy(opts.get("emit-air-l"))):
        return xac_do_emit_air(opts, self_dir, t0)
    elif (not (opts.get("render") is None)):
        return xac_do_render(opts, self_dir, t0)
    elif al_truthy(opts.get("fmt")):
        return xac_do_fmt(opts, self_dir, t0)
    else:
        return xac_do_compile_st(opts, self_dir, t0, file_st)

# Return embedded reader edge-case snippets (|...| escapes, quasiquote, BOM/NBSP/CR comments, shebang, malformed forms) for --reader-self-test.
def xac_rc_snippets() -> XacStrlist:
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
        (bytes_byte(239) + bytes_byte(187) + bytes_byte(191) + "#!/bin/sh\n(a)"),
        " #!/bin/sh (\n1",
        "(a)\n#!/bin/sh (\n",
        ("(a" + bytes_byte(12) + "b" + bytes_byte(11) + "c " + bytes_byte(194) + bytes_byte(160) + "d " + bytes_byte(239) + bytes_byte(187) + bytes_byte(191) + "e)"),
        (bytes_byte(239) + bytes_byte(187) + bytes_byte(191) + "(a) (b)"),
        ("(a) ; c" + bytes_byte(13) + "(b)" + bytes_byte(10) + "(d)"),
        ("(a) ; c" + bytes_byte(12) + "(b)" + bytes_byte(11) + "(c)" + bytes_byte(10) + "(d)"),
        "(a",
        "\"abc",
        "(a |b)",
        ")",
        "#(a . b)",
        "'",
        "(a '(",
        "|"
    ]

# Agreed behaviour (readers review): these must be ACCEPTED by the native reader (agreement alone would also
# pass if every reader rejected them).  \f, \v, NBSP and the BOM are ordinary symbol bytes; `;` comments end only at \n;
# `#!` at byte offset 0 skips to `\n` or EOF.
# !caps: !try
def xac_rc_must_parse_p() -> bool:
    return xac_rc_must_parse_loop([
        "`(a ,x ,@xs) `(a `(b ,(c ,d)))",
        "'(a,b a`b a,@b ,,c `,d ,@e x# y#z)",
        "#!/usr/bin/env alien-run\n(+ 1 2)",
        "#!/bin/sh",
        "#!/bin/sh\n; comment\n(list 1 2)",
        "#!/bin/sh (unclosed \"quote\n(+ 3 4)",
        ("(a" + bytes_byte(12) + "b" + bytes_byte(11) + "c)"),
        ("(" + bytes_byte(194) + bytes_byte(160) + "d)"),
        (bytes_byte(239) + bytes_byte(187) + bytes_byte(191) + "(a) (b)"),
        ("(a) ; c" + bytes_byte(13) + "(b)" + bytes_byte(10) + "(d)")
    ])

# Verify every snippet in the required-acceptance list parses cleanly under builtin parse-lisp.
# !caps: !try
def xac_rc_must_parse_loop(items: XacStrlist) -> bool:
    if (items is None):
        return True
    elif al_eq(al_at(xa_try((lambda : parse_lisp(head(items)))), 0), sym("ok")):
        return xac_rc_must_parse_loop(tail(items))
    else:
        return None

# Assert exact parsed form counts for form-feed, CR-in-comment, comma-in-quoted-list, and line-0-only shebang edge cases.
# !caps: !try
def xac_rc_form_count_ok_p() -> bool:
    a = xa_try((lambda : parse_lisp(("(a" + bytes_byte(12) + "b)"))))
    c = xa_try((lambda : parse_lisp(("(a) ; c" + bytes_byte(13) + "(b)" + bytes_byte(10) + "(d)"))))
    q = xa_try((lambda : parse_lisp("'(a,b)")))
    sb1 = xa_try((lambda : parse_lisp("#!/usr/bin/env alien-run\n(+ 1 2)")))
    sb0 = xa_try((lambda : parse_lisp("#!/bin/sh")))
    sbs = xa_try((lambda : parse_lisp(" #!/bin/sh\n(a)")))
    sb2 = xa_try((lambda : parse_lisp("(a)\n#!/bin/sh")))
    sbb = xa_try((lambda : parse_lisp((bytes_byte(239) + bytes_byte(187) + bytes_byte(191) + "#!/bin/sh\n(a)"))))
    sbe1 = xa_try((lambda : parse_lisp(" #!/bin/sh (\n1")))
    sbe2 = xa_try((lambda : parse_lisp("(a)\n#!/bin/sh (\n")))
    return (
        al_eq(al_at(a, 0), sym("ok")) and
        (
            al_eq(al_at(c, 0), sym("ok")) and
            (
                al_eq(al_at(q, 0), sym("ok")) and
                (
                    al_eq(al_at(sb1, 0), sym("ok")) and
                    (
                        al_eq(al_at(sb0, 0), sym("ok")) and
                        (
                            al_eq(al_at(sbs, 0), sym("ok")) and
                            (
                                al_eq(al_at(sb2, 0), sym("ok")) and
                                (
                                    al_eq(al_at(sbb, 0), sym("ok")) and
                                    (
                                        al_bool((not al_eq(al_at(sbe1, 0), sym("ok")))) and
                                        (
                                            al_bool((not al_eq(al_at(sbe2, 0), sym("ok")))) and
                                            (
                                                al_bool(al_num_eq(al_len(head(al_at(a, 1))), 1)) and
                                                (
                                                    al_bool(al_num_eq(al_len(al_at(c, 1)), 2)) and
                                                    (
                                                        al_bool(al_num_eq(al_len(head(tail(head(al_at(q, 1))))), 2)) and
                                                        (
                                                            al_bool(al_num_eq(al_len(al_at(sb1, 1)), 1)) and
                                                            (
                                                                al_equal(head(al_at(sb1, 1)), [sym("+"), 1, 2]) and
                                                                (
                                                                    al_bool((al_at(sb0, 1) is None)) and
                                                                    (
                                                                        al_bool(al_num_eq(al_len(al_at(sbs, 1)), 2)) and
                                                                        (al_bool(al_num_eq(al_len(al_at(sb2, 1)), 2)) and al_bool(al_num_eq(al_len(al_at(sbb, 1)), 2)))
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

# Check that two parsed ASTs are structurally equal and format identically via format-program.
def xac_rc_same(a: Any, b: Any) -> bool:
    return (al_equal(a, b) and al_equal(format_program(a), format_program(b)))

# Compare xac-parse-lisp against builtin parse-lisp on one input, requiring matching accept/reject and AST.
# !caps: !try
def xac_rc_check(txt: str) -> Any:
    b = xa_try((lambda : parse_lisp(txt)))
    m = xac_parse_lisp(txt)
    if al_eq(al_at(b, 0), sym("ok")):
        if (head(m) is None):
            return "tool rejects input the compiler accepts"
        elif al_truthy(xac_rc_same(al_at(b, 1), tail(m))):
            return None
        else:
            return "AST differs from the compiler's reader"
    elif al_truthy(head(m)):
        return "tool accepts input the compiler rejects"
    else:
        return None

# Run reader-parity checks over every embedded snippet, returning the first failure message or nil.
# !caps: !try
def xac_rc_check_all(items: XacStrlist, i: int) -> Any:
    if (items is None):
        return None
    else:
        e = xac_rc_check(head(items))
        if (e is None):
            return xac_rc_check_all(tail(items), al_wrap((i + 1)))
        else:
            return ("snippet " + str(i) + ": " + e)

# Locate tests/reader_corpus.aln from the repo root or one directory below.
# !caps: (!fs-ro !try)
def xac_rc_corpus_path() -> Any:
    if (not (sys_stat("tests/reader_corpus.aln") is None)):
        return "tests/reader_corpus.aln"
    elif (not (sys_stat("../tests/reader_corpus.aln") is None)):
        return "../tests/reader_corpus.aln"
    else:
        return None

# Handle --reader-self-test: verify CLI reader parity and import prescan against the compiler's builtin reader.
# !caps: (!io !fs-ro !try)
def xac_reader_self_test() -> int:
    e1 = xac_rc_check_all(xac_rc_snippets(), 0)
    imp_ok = (
        (
            (
                (
                    (
                        al_bool((not al_truthy(xac_may_have_import_p("(def a () 1)"))))
                        if al_truthy(xac_may_have_import_p("\\"))
                        else None
                    )
                    if al_truthy(xac_may_have_import_p("(|i\\mport| m)"))
                    else None
                )
                if al_truthy(xac_may_have_import_p("(ImPoRt m)"))
                else None
            )
            if al_truthy(xac_may_have_import_p("(def a () '|;|) (IMPORT m)"))
            else None
        )
        if al_truthy(xac_may_have_import_p("(def a () '|\"|) (import m)"))
        else None
    )
    args_ok = (
        (
            (
                (
                    (
                        (
                            al_bool((head(xac_validate_args("(42) (43)")) is None)) and
                            (
                                al_bool((head(xac_validate_args("(42) tail")) is None)) and
                                al_bool((head(xac_validate_args("(42 . 43)")) is None))
                            )
                        )
                        if al_truthy(head(xac_validate_args("(|a b| 2.5) ; comment")))
                        else None
                    )
                    if al_truthy(head(xac_validate_args("()")))
                    else None
                )
                if al_truthy(head(xac_validate_args("; comment")))
                else None
            )
            if al_truthy(head(xac_validate_args("  ")))
            else None
        )
        if al_truthy(head(xac_validate_args("")))
        else None
    )
    cp = xac_rc_corpus_path()
    e2 = (None if (cp is None) else xac_rc_check(read_file(cp)))
    e3 = (
        None
        if (al_truthy(xac_rc_must_parse_p()) and al_truthy(xac_rc_form_count_ok_p()))
        else "agreed reader syntax or whitespace bytes not accepted"
    )
    b_ok = (
        lambda b1:
            (
                lambda p1:
                    (
                        lambda b2:
                            (
                                lambda p2:
                                    (
                                        al_eq(al_at(p1, 0), sym("ok")) and
                                        (
                                            al_bool(al_num_eq(al_len(al_at(p1, 1)), 3)) and
                                            (al_eq(al_at(p2, 0), sym("ok")) and al_bool(al_num_eq(al_len(al_at(p2, 1)), 2)))
                                        )
                                    )
                            )(xa_try((lambda : parse_lisp(b2))))
                    )(xac_concat_pair_contents_loop([cons("a.aln", "#!/bin/sh\n#!/not-a-shebang\n(a)")], None))
            )(xa_try((lambda : parse_lisp(b1))))
    )(xac_concat_pair_contents_loop(
            [
                cons("a.aln", "(module a (export f) (def f () 1))"),
                cons("b.aln", "#!/usr/bin/env alien\n(import a)\n(def main () (a/f))")
            ],
            None
        ))
    dup_ok = (
        lambda f1:
            (
                lambda f2:
                    (
                        lambda s1:
                            (
                                lambda r2:
                                    (stringp(r2) and al_bool((string_find(r2, "Duplicate definition of gid", 0) >= 0)))
                            )((xac_dup_scan_forms(f2, "b.aln", s1, None) if mapp(s1) else ""))
                    )(xac_dup_scan_forms(f1, "a.aln", {}, None))
            )(tail(xac_parse_lisp("(def (gid a) ((x a)) -> a x)")))
    )(tail(xac_parse_lisp("(def (gid a) ((x a)) -> a x)")))
    mode_opt_ok = (
        lambda p:
            (
                stringp(p(["--file", "a.aln", "--out", "b"])) and
                (
                    stringp(p(["--file", "a.aln", "--lean-out", "b"])) and
                    (
                        stringp(p(["--file", "a.aln", "--render-out", "b"])) and
                        (
                            stringp(p(["--file", "a.aln", "--dry-run"])) and
                            (
                                stringp(p(["--file", "a.aln", "--annotate"])) and
                                (
                                    stringp(p(["--file", "a.aln", "--module", "M"])) and
                                    (
                                        al_bool((p(["--file", "a.aln", "--lean", "--out", "b", "--module", "M"]) is None)) and
                                        (
                                            al_bool((p(["--file", "a.aln", "--render", "py", "--out", "b", "--annotate"]) is None)) and
                                            (
                                                al_bool((p(["--file", "a.aln", "--expand-macros", "--out", "b"]) is None)) and
                                                (
                                                    al_bool((p(["--file", "a.aln", "--emit-air", "--out", "b"]) is None)) and
                                                    al_bool((p(["--setup-git-diff", "py", "--dry-run"]) is None))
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
    )((lambda xs: (
            lambda r:
                (xac_mode_only_opt_err(tail(r)) if al_truthy(head(r)) else "parse-err")
        )(xac_parse_args_loop(xs, xac_default_opts()))))
    if (cp is None):
        print("[SKIP] reader-corpus: tests/reader_corpus.aln not found (run from the repo root)")
    else:
        print((("[PASS] " if (e2 is None) else "[FAIL] ") + "reader-corpus " + cp + ("" if (e2 is None) else (": " + e2))))
    print((("[PASS] " if (e1 is None) else "[FAIL] ") + "reader-snippets" + ("" if (e1 is None) else (": " + e1))))
    print((("[PASS] " if (e3 is None) else "[FAIL] ") + "reader-agreed-syntax" + ("" if (e3 is None) else (": " + e3))))
    print((("[PASS] " if al_truthy(imp_ok) else "[FAIL] ") + "import-prescan sees import after |...| tokens"))
    print((("[PASS] " if al_truthy(b_ok) else "[FAIL] ") + "bundle-concat strips per-file byte-0 shebangs safely"))
    print((("[PASS] " if al_truthy(args_ok) else "[FAIL] ") + "--args accepts one proper list"))
    print((("[PASS] " if al_truthy(dup_ok) else "[FAIL] ") + "dup-scan detects cross-file generic (def (f a) ...) duplicates"))
    print((("[PASS] " if al_truthy(mode_opt_ok) else "[FAIL] ") + "mode-only flags fail closed outside their owning modes"))
    if ((e1 is None) and
        (e2 is None) and
        (e3 is None) and
        al_truthy(imp_ok) and
        al_truthy(b_ok) and
        al_truthy(args_ok) and
        al_truthy(dup_ok) and
        al_truthy(mode_opt_ok)):
        return 0
    else:
        return 1

# Reject --strict-types when combined with --no-typecheck or with non-compiling modes.
def xac_strict_types_conflict_err(opts: XacOpts) -> Any:
    if (opts.get("strict-types") is None):
        return None
    elif al_truthy(opts.get("no-typecheck")):
        return cons("cli", "--strict-types cannot be combined with --no-typecheck")
    elif al_truthy(opts.get("lean")):
        return cons("lean", "--lean cannot be combined with --strict-types")
    elif (not (opts.get("render") is None)):
        return cons("render", "--render cannot be combined with --strict-types")
    elif al_truthy(opts.get("daemon-start")):
        return cons(
            "daemon-start",
            "--daemon-start cannot be combined with --strict-types (pass --strict-types per request on --fast or --eval-fast)"
        )
    elif al_truthy(opts.get("daemon-stop")):
        return cons("daemon-stop", "--daemon-stop cannot be combined with --strict-types")
    elif al_truthy(opts.get("daemon-status")):
        return cons("daemon-status", "--daemon-status cannot be combined with --strict-types")
    elif (not (opts.get("setup-git-diff") is None)):
        return cons("setup-git-diff", "--setup-git-diff cannot be combined with --strict-types")
    elif al_truthy(opts.get("reader-self-test")):
        return cons("cli", "--reader-self-test cannot be combined with --strict-types")
    elif ((not (opts.get("assemble") is None)) and (not al_truthy(xac_has_action_after_assemble(opts)))):
        return cons("assemble", "--assemble cannot be combined with --strict-types")
    else:
        return None

# Map a stock ACR compile entry onto its `--acr-rt-qos` variant (mirrors xa-acr-rt-qos-entry in
# src/xa_acr_driver.aln), so the flag swaps exactly the compiler `--call` target and nothing else.
def xac_acr_rt_qos_entry(base: str) -> str:
    if al_equal(base, "xa-acr-compile-elf-packed"):
        return "xa-acr-compile-elf-rt-qos-packed"
    elif al_equal(base, "xa-acr-compile-elf-o2-packed"):
        return "xa-acr-compile-elf-o2-rt-qos-packed"
    elif al_equal(base, "xa-acr-compile-elf-coop-packed"):
        return "xa-acr-compile-elf-coop-rt-qos-packed"
    elif al_equal(base, "xa-acr-compile-a64-elf-packed"):
        return "xa-acr-compile-a64-elf-rt-qos-packed"
    elif al_equal(base, "xa-acr-compile-a64-elf-o2-packed"):
        return "xa-acr-compile-a64-elf-o2-rt-qos-packed"
    elif al_equal(base, "xa-acr-compile-a64-elf-coop-packed"):
        return "xa-acr-compile-a64-elf-coop-rt-qos-packed"
    else:
        raise RuntimeError(("--acr-rt-qos: no rt-qos variant of " + base))

# Reject invalid --acr option combinations and ACR-only flags used without --acr.
def xac_acr_conflict_err(opts: XacOpts) -> Any:
    if (opts.get("acr") is None):
        if al_truthy(opts.get("acr-coop")):
            return cons("cli", "--acr-coop requires --acr (or --runtime acr)")
        elif al_truthy(opts.get("acr-rt-qos")):
            return cons("cli", "--acr-rt-qos requires --acr (or --runtime acr)")
        elif (not (opts.get("acr-workers") is None)):
            return cons("cli", "--acr-workers requires --acr (or --runtime acr)")
        elif al_truthy(opts.get("no-actor-fastpath")):
            return cons("cli", "--no-actor-fastpath requires --acr (or --runtime acr)")
        else:
            return None
    elif (not (opts.get("lib-tc") is None)):
        return cons("compile", ("--acr cannot be combined with --lib-tc=" + opts.get("lib-tc")))
    elif al_truthy(opts.get("win64-leaf-tier2")):
        return cons("compile", "--acr cannot be combined with --win64-leaf-tier2")
    elif (al_truthy(xac_acr_obj_target_p(opts)) and (not al_truthy(xac_obj_mode_p(opts)))):
        return cons(
            "compile",
            ("--acr on " + opts.get("target") + " builds " + xac_acr_obj_kind(opts) + " object: use --out-obj (or --link-*)")
        )
    elif (al_truthy(xac_acr_obj_target_p(opts)) and
        (al_truthy(opts.get("acr-coop")) or al_truthy(opts.get("acr-rt-qos")))):
        return cons(
            "compile",
            ("--acr-coop and --acr-rt-qos are not supported for " + opts.get("target") + " ACR objects")
        )
    elif (al_truthy(xac_acr_obj_target_p(opts)) and
        ((not (opts.get("acr-workers") is None)) or al_truthy(opts.get("no-actor-fastpath")))):
        return cons(
            "cli",
            "--acr-workers / --no-actor-fastpath apply to --acr runs; set ALIEN_ACR_WORKERS in the host process"
        )
    elif (al_truthy(xac_acr_obj_target_p(opts)) and
        ((not (opts.get("manifest") is None)) or
            (not (opts.get("minos") is None)) or
            (not (opts.get("sdk-version") is None)))):
        return cons(
            "compile",
            ("--acr on " + opts.get("target") + " supports --file, --lib, --lib-prefix, --emit-header, --emit-modulemap, --gc-size," + " --strict-types, --strict-c-abi and -O2")
        )
    elif (al_truthy(xac_acr_obj_target_p(opts)) and al_truthy(opts.get("no-typecheck"))):
        return cons("compile", ("--acr on " + opts.get("target") + " does not support --no-typecheck"))
    elif (al_truthy(xac_acr_obj_target_p(opts)) and
        (al_truthy(opts.get("check-contracts")) or
            al_truthy(opts.get("debug-info")) or
            ((not (opts.get("caps") is None)) and (not al_equal(opts.get("caps"), "all"))))):
        return cons(
            "compile",
            ("--acr on " + al_or(opts.get("target"), lambda: "x86-64-linux") + " does not support --caps (other than all), --check-contracts or -g")
        )
    elif ((not al_truthy(xac_acr_obj_target_p(opts))) and (not al_truthy(xac_elf_exe_target_p(opts)))):
        return cons(
            "compile",
            ("--acr is not supported on " + opts.get("target") + " (ACR targets: x86-64-linux, aarch64-linux, and Apple / Android --out-obj objects)")
        )
    elif ((not al_truthy(xac_acr_obj_target_p(opts))) and
        (al_truthy(xac_obj_mode_p(opts)) or al_truthy(opts.get("lib")))):
        return cons("compile", "--acr can only be used with ELF compilation (--file or --aln-manifest)")
    elif (al_truthy(opts.get("acr-coop")) and al_truthy(opts.get("o2"))):
        return cons("compile", "--acr-coop cannot be combined with -O2")
    elif (not (opts.get("jit-aln") is None)):
        return cons("cli", "--acr cannot be combined with --jit-aln")
    elif (al_truthy(opts.get("sandbox")) or al_truthy(opts.get("safe-jit"))):
        return cons("cli", "--acr cannot be combined with --sandbox or --safe-jit")
    elif al_truthy(opts.get("fast")):
        return cons("compile", "--acr cannot be combined with --fast")
    elif ((al_truthy(opts.get("xao-cache")) or al_truthy(opts.get("auto-xao"))) and
        (not al_equal(xac_xao_link_target(opts), "x86_64-linux"))):
        return cons("compile", "--acr with --xao-cache or --auto-xao is currently supported for x86-64-linux only")
    elif ((al_truthy(opts.get("xao-cache")) or al_truthy(opts.get("auto-xao"))) and
        al_truthy(opts.get("acr-rt-qos"))):
        return cons("compile", "--acr-rt-qos cannot be combined with --xao-cache or --auto-xao")
    elif (not (opts.get("eval-fast") is None)):
        return cons("cli", "--acr cannot be combined with --eval-fast")
    elif (al_truthy(opts.get("compile-daemon")) or
        al_truthy(opts.get("daemon-start")) or
        al_truthy(opts.get("daemon-stop")) or
        al_truthy(opts.get("daemon-status"))):
        return cons("cli", "--acr cannot be combined with daemon modes")
    elif (al_truthy(opts.get("verify")) or
        al_truthy(opts.get("verify-native")) or
        al_truthy(opts.get("lean")) or
        (not (opts.get("render") is None)) or
        al_truthy(opts.get("fmt")) or
        al_truthy(opts.get("expand-macros")) or
        al_truthy(opts.get("emit-air")) or
        al_truthy(opts.get("emit-air-l")) or
        (not (opts.get("setup-git-diff") is None)) or
        al_truthy(opts.get("reader-self-test"))):
        return cons("cli", "--acr can only be used with ELF compilation (--file or --aln-manifest)")
    elif (not (opts.get("trace") is None)):
        return cons("compile", "--acr does not support --trace")
    elif al_truthy(opts.get("profile")):
        return cons(
            "compile",
            (
                "--acr does not support --profile-json"
                if al_truthy(opts.get("profile-json"))
                else "--acr does not support --profile"
            )
        )
    else:
        return None

# Name the batch-compile, daemon-control or warm-eval mode selected in opts (the CLI stage label), or nil.
def xac_daemon_like_mode(opts: XacOpts) -> Any:
    if al_truthy(opts.get("compile-daemon")):
        return "compile-daemon"
    elif al_truthy(opts.get("daemon-start")):
        return "daemon-start"
    elif al_truthy(opts.get("daemon-stop")):
        return "daemon-stop"
    elif al_truthy(opts.get("daemon-status")):
        return "daemon-status"
    elif (not (opts.get("eval-fast") is None)):
        return "eval-fast"
    else:
        return None

# First per-build flag in opts that mode cannot honor, as it would be spelled on the command line, or nil:
# `--compile-daemon` serves every batch request with the default packed x86-64 `-O1` shaken build and all capabilities,
# the daemon controls build nothing, and `--eval-fast` runs in the daemon's sandboxed eval worker (which validates
# `--caps` itself).
def xac_daemon_dropped_flag(opts: XacOpts, mode: str) -> Any:
    caps = opts.get("caps")
    if ((not (caps is None)) and (not al_equal(mode, "eval-fast")) and (not al_equal(caps, "all"))):
        return ("--caps " + caps)
    elif al_truthy(opts.get("check-contracts")):
        return "--check-contracts"
    elif (not (opts.get("trace") is None)):
        return "--trace"
    elif al_truthy(opts.get("profile")):
        if al_truthy(opts.get("profile-json")):
            return "--profile-json"
        else:
            return "--profile"
    elif al_truthy(opts.get("opt-size")):
        return "-Os"
    elif al_truthy(opts.get("o2")):
        return "-O2"
    elif al_truthy(xac_non_x64_target_p(opts)):
        return ("--target " + opts.get("target"))
    elif al_truthy(opts.get("no-shake")):
        return "--no-shake"
    elif (al_truthy(opts.get("shake")) and (not al_equal(mode, "compile-daemon"))):
        return "--shake"
    elif al_truthy(opts.get("debug-info")):
        return "-g"
    else:
        return None

# Fail closed instead of silently dropping a capability restriction, contract checks, tracing, profiling, -O2, an
# AArch64 target or a shake setting that the batch compile daemon, the daemon controls or `--eval-fast` cannot apply.
def xac_daemon_flags_conflict_err(opts: XacOpts) -> Any:
    mode = xac_daemon_like_mode(opts)
    bad = (None if (mode is None) else xac_daemon_dropped_flag(opts, mode))
    if (bad is None):
        return None
    elif al_equal(mode, "compile-daemon"):
        return cons(
            mode,
            ("--compile-daemon does not support " + bad + " (batch requests always build the default x86-64 -O1 binary with all capabilities)")
        )
    elif al_equal(mode, "eval-fast"):
        return cons(mode, ("--eval-fast does not support " + bad))
    else:
        return cons(mode, ("--" + mode + " does not support " + bad + " (pass build flags per request on --fast)"))

# Reject --no-typecheck in verification, extraction, rendering, daemon-control, and non-compiling modes.
def xac_no_typecheck_conflict_err(opts: XacOpts) -> Any:
    if (opts.get("no-typecheck") is None):
        return None
    elif al_truthy(opts.get("verify")):
        return cons(
            "verify",
            "--verify cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program"
        )
    elif al_truthy(opts.get("lean")):
        return cons(
            "lean",
            "--lean cannot be combined with --no-typecheck (formal verification/extraction requires full static type checking)"
        )
    elif (not (opts.get("render") is None)):
        return cons("render", "--render cannot be combined with --no-typecheck")
    elif al_truthy(opts.get("daemon-start")):
        return cons(
            "daemon-start",
            "--daemon-start cannot be combined with --no-typecheck (pass --no-typecheck per request on --fast or --eval-fast)"
        )
    elif al_truthy(opts.get("daemon-stop")):
        return cons("daemon-stop", "--daemon-stop cannot be combined with --no-typecheck")
    elif al_truthy(opts.get("daemon-status")):
        return cons("daemon-status", "--daemon-status cannot be combined with --no-typecheck")
    elif (not (opts.get("setup-git-diff") is None)):
        return cons("setup-git-diff", "--setup-git-diff cannot be combined with --no-typecheck")
    elif al_truthy(opts.get("reader-self-test")):
        return cons("cli", "--reader-self-test cannot be combined with --no-typecheck")
    elif ((not (opts.get("assemble") is None)) and (not al_truthy(xac_has_action_after_assemble(opts)))):
        return cons("assemble", "--assemble cannot be combined with --no-typecheck")
    else:
        return None

# Count how many mutually exclusive primary build output flags are set in opts.
def xac_output_mode_count(opts: XacOpts) -> int:
    return al_wrap(((1 if (not (opts.get("bin") is None)) else 0) + al_wrap(((1 if (not (opts.get("out-obj") is None)) else 0) + al_wrap(((1 if (not (opts.get("link-exe") is None)) else 0) + al_wrap(((1 if (not (opts.get("link-shared") is None)) else 0) + (1 if (not (opts.get("link-staticlib") is None)) else 0)))))))))

# Return the first active `--wasm-*` flag name in opts, or nil if none is set.
# local
def xac_first_wasm_flag(opts: XacOpts) -> Any:
    if al_truthy(opts.get("wasm-no-eh")):
        return "--wasm-no-eh"
    elif al_truthy(opts.get("wasm-no-simd")):
        return "--wasm-no-simd"
    elif al_truthy(opts.get("wasm-no-tail-call")):
        return "--wasm-no-tail-call"
    elif al_truthy(opts.get("wasm-compact")):
        return "--wasm-compact"
    elif al_truthy(opts.get("wasm-strip")):
        return "--wasm-strip"
    elif al_truthy(opts.get("wasm-embedded")):
        return "--wasm-embedded"
    elif al_truthy(opts.get("wasm-import-memory")):
        return "--wasm-import-memory"
    elif (not (opts.get("wasm-min-pages") is None)):
        return "--wasm-min-pages"
    elif (not (opts.get("wasm-max-pages") is None)):
        return "--wasm-max-pages"
    elif (not (opts.get("wasm-stack-size") is None)):
        return "--wasm-stack-size"
    else:
        return None

# Return the first active multi-target/object/link flag name in opts, or nil if none is set.
def xac_first_mt_flag(opts: XacOpts) -> Any:
    if (not (opts.get("out-obj") is None)):
        return "--out-obj"
    elif (not (opts.get("link-exe") is None)):
        return "--link-exe"
    elif (not (opts.get("link-shared") is None)):
        return "--link-shared"
    elif (not (opts.get("link-staticlib") is None)):
        return "--link-staticlib"
    elif al_truthy(opts.get("lib")):
        return "--lib"
    elif al_truthy(opts.get("strict-c-abi")):
        return "--strict-c-abi"
    elif (not (opts.get("lib-prefix") is None)):
        return "--lib-prefix"
    elif (not (opts.get("lib-tc") is None)):
        return "--lib-tc"
    elif al_truthy(opts.get("win64-leaf-tier2")):
        return "--win64-leaf-tier2"
    elif (not (opts.get("emit-header") is None)):
        return "--emit-header"
    elif (not (opts.get("emit-modulemap") is None)):
        return "--emit-modulemap"
    elif (not (opts.get("android-api") is None)):
        return "--android-api"
    elif (not (opts.get("minos") is None)):
        return "--minos"
    elif (not (opts.get("sdk-version") is None)):
        return "--sdk-version"
    elif (not (opts.get("link-libs-rev") is None)):
        return "--link-lib"
    elif (not (opts.get("link-dirs-rev") is None)):
        return "--link-dir"
    elif al_truthy(xac_wasm_flags_p(opts)):
        return xac_first_wasm_flag(opts)
    elif (not (opts.get("a64-lse") is None)):
        if al_equal(opts.get("a64-lse"), "off"):
            return "--no-a64-lse"
        else:
            return "--a64-lse"
    elif (not (opts.get("a64-dotprod") is None)):
        if al_equal(opts.get("a64-dotprod"), "off"):
            return "--no-a64-dotprod"
        else:
            return "--a64-dotprod"
    else:
        return None

# Return the active non-compile mode flag name for conflict diagnostics, or nil.
def xac_active_non_compile_flag(opts: XacOpts) -> Any:
    if al_truthy(opts.get("emit-air")):
        return "--emit-air"
    elif al_truthy(opts.get("emit-air-l")):
        return "--emit-air-l"
    elif al_truthy(opts.get("lean")):
        return "--lean"
    elif (not (opts.get("render") is None)):
        return "--render"
    elif al_truthy(opts.get("fmt")):
        return "--fmt"
    elif al_truthy(opts.get("verify")):
        return "--verify"
    elif al_truthy(opts.get("verify-native")):
        return "--verify-native"
    elif al_truthy(opts.get("expand-macros")):
        return "--expand-macros"
    elif (not (opts.get("jit-aln") is None)):
        return "--jit-aln"
    elif al_truthy(opts.get("compile-daemon")):
        return "--compile-daemon"
    elif al_truthy(opts.get("daemon-start")):
        return "--daemon-start"
    elif al_truthy(opts.get("daemon-stop")):
        return "--daemon-stop"
    elif al_truthy(opts.get("daemon-status")):
        return "--daemon-status"
    elif (not (opts.get("eval-fast") is None)):
        return "--eval-fast"
    elif (not (opts.get("setup-git-diff") is None)):
        return "--setup-git-diff"
    elif al_truthy(opts.get("reader-self-test")):
        return "--reader-self-test"
    else:
        return None

# Reject modes that do not compile user code through a verified backend.
# local
def xac_verify_ir_conflict_err(opts: XacOpts) -> Any:
    if al_truthy(opts.get("verify-ir")):
        other = al_or(
            xac_active_non_compile_flag(opts),
            lambda: al_or(
                ("--check-only" if al_truthy(opts.get("check-only")) else None),
                lambda: al_or(
                    ("--assemble" if al_truthy(opts.get("assemble")) else None),
                    lambda: ("--acr" if al_truthy(opts.get("acr")) else None)
                )
            )
        )
        if al_truthy(other):
            return cons("cli", ("--verify-ir cannot be combined with " + other))
        else:
            return None
    else:
        return None

# Validate multi-target, --out-obj, --lib, Apple version, and --link-* flag combinations fail-closed.
# !caps: !exec
def xac_mt_conflict_err(opts: XacOpts) -> Any:
    apple = xac_apple_target_p(opts)
    ios = xac_ios_target_p(opts)
    tgt = xac_target_name(opts)
    nc_flag = xac_active_non_compile_flag(opts)
    mt_flag = xac_first_mt_flag(opts)
    wasm = xac_wasm_target_p(opts)
    xtgt = al_or(xac_android_target_p(opts), lambda: al_or(xac_windows_target_p(opts), lambda: wasm))
    if (al_truthy(apple) and al_truthy(opts.get("safe-jit"))):
        return cons("jit", ("--safe-jit is not supported on " + tgt))
    elif (al_truthy(apple) and al_truthy(opts.get("sandbox"))):
        return cons("jit", ("--sandbox is not supported on " + tgt))
    elif (al_truthy(apple) and (not (opts.get("jit-aln") is None))):
        return cons("jit", ("--jit-aln is not supported on " + tgt))
    elif (al_truthy(xtgt) and al_truthy(opts.get("safe-jit"))):
        return cons("jit", ("--safe-jit is not supported on " + tgt))
    elif (al_truthy(xtgt) and al_truthy(opts.get("sandbox"))):
        return cons("jit", ("--sandbox is not supported on " + tgt))
    elif (al_truthy(xtgt) and (not (opts.get("jit-aln") is None))):
        return cons("jit", ("--jit-aln is not supported on " + tgt))
    elif ((not (nc_flag is None)) and (not (mt_flag is None))):
        return cons("cli", (mt_flag + " cannot be combined with " + nc_flag))
    elif ((not (opts.get("assemble") is None)) and
        (not al_truthy(xac_has_action_after_assemble(opts))) and
        (not (mt_flag is None))):
        return cons("cli", (mt_flag + " cannot be combined with --assemble"))
    elif ((not al_truthy(xac_elf_exe_target_p(opts))) and
        (not (opts.get("bin") is None)) and
        (not (((not (opts.get("xao-cache") is None)) or al_truthy(opts.get("auto-xao"))) and
            al_truthy(xac_xao_target_p(opts))))):
        return cons("compile", ("--out-elf is not supported on " + tgt + " (" + xac_obj_only_hint(opts) + ")"))
    elif (al_truthy(wasm) and (not (xac_link_mode(opts) is None))):
        return cons(
            "compile",
            ("--" + xac_link_mode(opts) + " is not supported on " + tgt + " (wasm32 has no native link step; the --out-obj <path.wasm> module is the final artifact)")
        )
    elif (al_truthy(xtgt) and (not al_truthy(ios)) and (not (opts.get("run") is None))):
        return cons(
            "run",
            ("--run is not supported on " + tgt + " (cross-compiled artifact; run it on the target host)")
        )
    elif ((not (opts.get("android-api") is None)) and (not al_truthy(xac_android_target_p(opts)))):
        return cons(
            "cli",
            ("--android-api is only supported on Android targets (aarch64-linux-android, x86-64-linux-android); got " + tgt)
        )
    elif ((not (opts.get("a64-lse") is None)) and (not al_truthy(xac_any_a64_target_p(opts)))):
        return cons(
            "cli",
            (("--no-a64-lse" if al_equal(opts.get("a64-lse"), "off") else "--a64-lse") + " is only supported on AArch64 targets; got " + tgt)
        )
    elif ((not (opts.get("a64-dotprod") is None)) and (not al_truthy(xac_any_a64_target_p(opts)))):
        return cons(
            "cli",
            (("--no-a64-dotprod" if al_equal(opts.get("a64-dotprod"), "off") else "--a64-dotprod") + " is only supported on AArch64 targets; got " + tgt)
        )
    elif ((not (opts.get("emit-modulemap") is None)) and (opts.get("emit-header") is None)):
        return cons("cli", "--emit-modulemap requires --emit-header <path>")
    elif (al_truthy(ios) and (not (opts.get("link-exe") is None))):
        return cons(
            "compile",
            ("--link-exe is not supported on " + tgt + " (iOS targets are library-only; use --out-obj or --link-staticlib)")
        )
    elif (al_truthy(ios) and (not (opts.get("run") is None))):
        return cons("run", ("--run is not supported on " + tgt + " (iOS targets are library-only)"))
    elif (al_truthy(xac_darwin_target_p(opts)) and
        (not (opts.get("run") is None)) and
        (not al_truthy(xac_host_darwin_p()))):
        return cons("run", "--run on aarch64-apple-darwin is not supported on a non-Darwin host")
    elif ((not (opts.get("minos") is None)) and (not al_truthy(apple))):
        return cons(
            "cli",
            ("--minos is only supported on Apple targets (aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim); got " + tgt)
        )
    elif ((not (opts.get("sdk-version") is None)) and (not al_truthy(apple))):
        return cons(
            "cli",
            ("--sdk-version is only supported on Apple targets (aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim); got " + tgt)
        )
    elif ((not (opts.get("out-obj") is None)) and (not (opts.get("bin") is None))):
        return cons("cli", "--out-obj cannot be combined with --out-elf/--bin")
    elif (xac_output_mode_count(opts) > 1):
        return cons(
            "cli",
            "--out-elf/--bin, --out-obj, --link-exe, --link-shared, and --link-staticlib are mutually exclusive"
        )
    elif (al_truthy(opts.get("lib")) and (not (opts.get("bin") is None))):
        return cons(
            "cli",
            "--lib cannot be combined with --out-elf (use --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>)"
        )
    elif (al_truthy(opts.get("lib")) and (not (opts.get("link-exe") is None))):
        return cons(
            "cli",
            "--lib cannot be combined with --link-exe (use --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>)"
        )
    elif (al_truthy(opts.get("lib")) and (not al_truthy(xac_obj_mode_p(opts)))):
        return cons("cli", "--lib requires --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>")
    elif ((not (opts.get("lib-prefix") is None)) and (not al_truthy(xac_effective_lib_p(opts)))):
        return cons("cli", "--lib-prefix requires --lib (or --link-shared/--link-staticlib, or an iOS target)")
    elif ((not (opts.get("lib-tc") is None)) and (not al_truthy(xac_effective_lib_p(opts)))):
        return cons("cli", "--lib-tc requires --lib (or --link-shared/--link-staticlib)")
    elif ((not (opts.get("lib-tc") is None)) and (not al_equal(tgt, "x86-64-linux"))):
        return cons("cli", ("--lib-tc is only supported on x86-64-linux --lib; got " + tgt))
    elif ((not (opts.get("lib-tc") is None)) and al_truthy(opts.get("freestanding"))):
        return cons("cli", "--lib-tc cannot be combined with --freestanding")
    elif (al_equal(opts.get("lib-tc"), "r15") and
        (al_truthy(opts.get("safe-jit")) or al_truthy(opts.get("sandbox")))):
        return cons("jit", "--lib-tc=r15 cannot be combined with --safe-jit or --sandbox")
    elif (al_truthy(opts.get("win64-leaf-tier2")) and
        (not (al_truthy(xac_obj_mode_p(opts)) and al_truthy(xac_effective_lib_p(opts))))):
        return cons("cli", "--win64-leaf-tier2 requires --lib with --out-obj (or --link-shared/--link-staticlib)")
    elif (al_truthy(opts.get("win64-leaf-tier2")) and (not al_equal(tgt, "x86-64-pc-windows-msvc"))):
        return cons("cli", ("--win64-leaf-tier2 is only supported on x86-64-pc-windows-msvc --lib; got " + tgt))
    elif (al_truthy(opts.get("win64-leaf-tier2")) and al_truthy(opts.get("freestanding"))):
        return cons("cli", "--win64-leaf-tier2 cannot be combined with --freestanding")
    elif ((not (opts.get("emit-header") is None)) and (not al_truthy(xac_obj_mode_p(opts)))):
        return cons("cli", "--emit-header requires --out-obj, --link-exe, --link-shared, or --link-staticlib")
    elif (al_truthy(opts.get("strict-c-abi")) and (not al_truthy(xac_obj_mode_p(opts)))):
        return cons("cli", "--strict-c-abi requires --out-obj, --link-exe, --link-shared, or --link-staticlib")
    elif (((not (opts.get("link-libs-rev") is None)) or (not (opts.get("link-dirs-rev") is None))) and
        (opts.get("link-exe") is None) and
        (opts.get("link-shared") is None)):
        return cons("cli", "--link-lib and --link-dir require --link-exe or --link-shared")
    elif ((not (opts.get("run") is None)) and
        ((not (opts.get("out-obj") is None)) or
            (not (opts.get("link-shared") is None)) or
            (not (opts.get("link-staticlib") is None)) or
            al_truthy(opts.get("lib")))):
        return cons("cli", "--run cannot be combined with --out-obj, --lib, --link-shared, or --link-staticlib")
    elif (((not (opts.get("xao-cache") is None)) or al_truthy(opts.get("auto-xao"))) and
        (al_truthy(xac_obj_mode_p(opts)) or (not al_truthy(xac_xao_target_p(opts))))):
        return cons(
            "compile",
            "--xao-cache/--auto-xao supports Linux ELF64, Apple Silicon (darwin/ios/ios-sim), and Windows x64 COFF targets (without --out-obj/--link-*/--lib)"
        )
    elif (((not (opts.get("xao-cache") is None)) or al_truthy(opts.get("auto-xao"))) and
        (not al_truthy(xac_elf_exe_target_p(opts))) and
        (not (opts.get("gc-size") is None))):
        return cons(
            "compile",
            "--gc-size cannot be combined with --xao-cache/--auto-xao on Apple Silicon or Windows targets"
        )
    elif ((not al_truthy(xac_elf_exe_target_p(opts))) and
        (nc_flag is None) and
        (not al_truthy(xac_obj_mode_p(opts))) and
        (not (((not (opts.get("xao-cache") is None)) or al_truthy(opts.get("auto-xao"))) and
            al_truthy(xac_xao_target_p(opts)))) and
        ((not (opts.get("file") is None)) or (not (opts.get("manifest") is None)))):
        return cons("compile", ("--out-elf is not supported on " + tgt + " (" + xac_obj_only_hint(opts) + ")"))
    else:
        return None

# Apply ALIEN_A64_LSE=1|0 only for AArch64 compile invocations after non-compile mode conflict checks pass.
# local
# !caps: (!fs-ro !exec !try)
def xac_apply_lse_env(opts: XacOpts) -> XacOpts:
    if ((opts.get("a64-lse") is None) and
        (xac_active_non_compile_flag(opts) is None) and
        (not al_truthy(opts.get("check-only"))) and
        (not al_truthy(opts.get("assemble"))) and
        (not al_truthy(opts.get("help"))) and
        (not al_truthy(xac_freestanding_target_p(opts))) and
        al_truthy(xac_any_a64_target_p(opts))):
        lse_env = xac_getenv("ALIEN_A64_LSE")
        if al_equal(lse_env, "1"):
            return map_put(opts, "a64-lse", "on")
        elif al_equal(lse_env, "0"):
            return map_put(opts, "a64-lse", "off")
        else:
            return opts
    else:
        return opts

# Exported standalone xa_cli entrypoint: handle internal daemon RPC worker, parse/validate args, snapshot streams, and dispatch.
# !caps: (!io !fs !net !exec !try)
def xa_cli_main() -> int:
    t0 = sys_time_ns()
    argv = sys_argv()
    argv0 = al_list_head_or(argv, "")
    args = (None if (argv is None) else tail(argv))
    self_dir = argv0
    if al_equal(head(args), "--internal-daemon-rpc"):
        ms = xac_parse_uint(nth(2, args))
        if ((not (head(tail(args)) is None)) and al_truthy(ms) and (ms >= 1) and (ms <= 60000)):
            return xac_ux_rpc_worker(
                head(tail(args)),
                ms,
                al_equal(al_list_head_or(tail(tail(tail(args))), None), "pipe")
            )
        else:
            return 1
    elif (args is None):
        return xac_err("no arguments given (use --help for usage)")
    else:
        return xac_let_ok_with(
            e(
                (
                    xac_emit_json_err("cli", e, 1, t0)
                    if al_truthy(xac_list_contains_p(args, "--json"))
                    else xac_err(e)
                )
            ),
            (opts0(xac_host_darwin_result(xac_parse_args_loop(args, xac_default_opts()))))(_args(xac_validate_args(opts0.get("args")))),
            (
                lambda source_output_err:
                    (
                        lambda ir_err:
                            (
                                lambda pre_err:
                                    (
                                        xac_err_opts(opts0, head(pre_err), tail(pre_err), 1, t0)
                                        if (not (pre_err is None))
                                        else (
                                            lambda opts1:
                                                (
                                                    lambda mres:
                                                        (
                                                            (
                                                                lambda rc:
                                                                    (xac_rm_temp_dir(tail(tail(mres))), rc)[-1]
                                                            )(xac_err_opts(opts1, "cli", head(tail(mres)), 1, t0))
                                                            if (head(mres) is None)
                                                            else (
                                                                lambda mp:
                                                                    (
                                                                        lambda rc:
                                                                            (xac_rm_temp_dir(al_at(mp, 1)), rc)[-1]
                                                                    )(xac_dispatch_st(al_at(mp, 0), self_dir, t0, al_at(mp, 2)))
                                                            )(tail(mres))
                                                        )
                                                )(xac_mat_keys(
                                                        (
                                                            ["file-arg", "aln-file-arg", "jit-aln"]
                                                            if al_truthy(opts1.get("fmt-in-place"))
                                                            else ["file", "file-arg", "aln-file-arg", "jit-aln"]
                                                        ),
                                                        opts1,
                                                        None
                                                    ))
                                        )(xac_apply_lse_env(opts0))
                                    )
                            )((None if al_truthy(opts0.get("help")) else (xac_lean_alien_s_pre_err(opts0) if (al_truthy(opts0.get("lean")) and al_truthy(opts0.get("alien-s"))) else (cons("lean", ("--lean on freestanding target " + opts0.get("target") + " requires --alien-s")) if (al_truthy(xac_freestanding_target_p(opts0)) and al_truthy(opts0.get("lean"))) else (xac_fs_pre_err(opts0) if al_truthy(xac_freestanding_target_p(opts0)) else (xac_hosted_fs_flag_err(opts0) if (not (xac_hosted_fs_flag_err(opts0) is None)) else (cons("cli", "--strict-types cannot be combined with --no-typecheck") if (al_truthy(opts0.get("strict-types")) and al_truthy(opts0.get("no-typecheck"))) else (cons("cli", source_output_err) if al_truthy(source_output_err) else (ir_err if al_truthy(ir_err) else (cons("cli", xac_check_only_conflict_err(opts0)) if (not (xac_check_only_conflict_err(opts0) is None)) else (cons("cli", "--native is only valid with --verify (use --verify --native or --verify-native)") if (al_truthy(opts0.get("native")) and
                                    (opts0.get("verify") is None) and
                                    (opts0.get("verify-native") is None)) else ((
                                    lambda ce:
                                        (None if (ce is None) else cons("verify-native", ce))
                                )(xac_verify_native_conflict_err(opts0)) if (al_truthy(opts0.get("verify-native")) or
                                    (al_truthy(opts0.get("verify")) and al_truthy(opts0.get("native")))) else (xac_strict_types_conflict_err(opts0) if (not (xac_strict_types_conflict_err(opts0) is None)) else (xac_acr_conflict_err(opts0) if (not (xac_acr_conflict_err(opts0) is None)) else (xac_debug_info_mode_err(opts0) if (not (xac_debug_info_mode_err(opts0) is None)) else (xac_o0_mode_err(opts0) if (not (xac_o0_mode_err(opts0) is None)) else (xac_daemon_flags_conflict_err(opts0) if (not (xac_daemon_flags_conflict_err(opts0) is None)) else (xac_no_typecheck_conflict_err(opts0) if (not (xac_no_typecheck_conflict_err(opts0) is None)) else (cons("cli", xac_fmt_only_opt_err(opts0)) if (not (xac_fmt_only_opt_err(opts0) is None)) else (cons("cli", xac_mode_only_opt_err(opts0)) if (not (xac_mode_only_opt_err(opts0) is None)) else ((lambda ce: (None if (ce is None) else cons("fmt", ce)))(xac_fmt_conflict_err(opts0)) if al_truthy(opts0.get("fmt")) else ((
                                    lambda ce:
                                        (None if (ce is None) else cons("expand-macros", ce))
                                )(xac_expand_macros_conflict_err(opts0)) if al_truthy(opts0.get("expand-macros")) else ((
                                    lambda ce:
                                        (
                                            None
                                            if (ce is None)
                                            else cons(("emit-air-l" if al_truthy(opts0.get("emit-air-l")) else "emit-air"), ce)
                                        )
                                )(xac_emit_air_conflict_err(opts0)) if (al_truthy(opts0.get("emit-air")) or al_truthy(opts0.get("emit-air-l"))) else (xac_mt_conflict_err(opts0) if (not (xac_mt_conflict_err(opts0) is None)) else None))))))))))))))))))))))))
                    )(xac_verify_ir_conflict_err(opts0))
            )(xac_source_output_conflict_err(opts0))
        )

