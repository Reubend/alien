// [Alien pure view (go) | 37 fns, 0 structs | 12 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }
func alEq(a, b any) (eq bool) {
	switch a.(type) {
	case []any, map[any]any:
		return false
	}
	defer func() {
		if recover() != nil {
			eq = false
		}
	}()
	return a == b
}
func alEqual(a, b any) bool { // structural equality
	switch x := a.(type) {
	case []any:
		y, ok := b.([]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for i := range x {
			if !alEqual(x[i], y[i]) {
				return false
			}
		}
		return true
	case map[any]any:
		y, ok := b.(map[any]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for k, v := range x {
			yv, exists := y[k]
			if !exists || !alEqual(v, yv) {
				return false
			}
		}
		return true
	case AlPair:
		y, ok := b.(AlPair)
		return ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)
	default:
		return alEq(a, b)
	}
}
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alAt(v any, i int64) any {
	switch x := v.(type) {
	case string:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []any:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []int64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float32:
		if i < 0 { i += int64(len(x)) }
		return float64(x[i])
	case []int32:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []uint8:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	default:
		return nil
	}
}
func alLen(v any) int64 {
	switch x := v.(type) {
	case string:
		return int64(len(x))
	case []any:
		return int64(len(x))
	case []float64:
		return int64(len(x))
	case []int64:
		return int64(len(x))
	case []float32:
		return int64(len(x))
	case []int32:
		return int64(len(x))
	case []uint8:
		return int64(len(x))
	case map[any]any:
		return int64(len(x))
	case AlPair:
		var n int64
		cur := v
		for p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {
			n++
			cur = p.Tail
		}
		if s, ok := cur.([]any); ok {
			n += int64(len(s))
		}
		return n
	default:
		return 0
	}
}
func alStr(x any) string {
	switch v := x.(type) {
	case string:
		return v
	case int64:
		if v == 0 { return "0" }
		neg := v < 0
		var u uint64
		if neg { u = uint64(-v) } else { u = uint64(v) }
		var buf [20]byte
		i := len(buf)
		for u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }
		if neg { i--; buf[i] = '-' }
		return string(buf[i:])
	case int:
		return alStr(int64(v))
	case bool:
		if v { return "t" }
		return "nil"
	case nil:
		return "nil"
	default:
		return ""
	}
}
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alListHeadOr(xs any, d any) any {
	if xs == nil {
		return d
	}
	switch v := xs.(type) {
	case AlPair:
		return v.Head
	case []any:
		if len(v) == 0 {
			return d
		}
		return v[0]
	default:
		panic("list-head-or: expected list")
	}
}
func alTail(x any) any { return x.(AlPair).Tail }
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
func alMapGetOr(m any, k any, d any) any {
	mp, ok := m.(map[any]any)
	if !ok {
		panic("map-get-or: expected map")
	}
	if v, found := mp[k]; found {
		return v
	}
	return d
}
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// Return the compiler module names in Makefile COMPILER_MODULES order for --assemble.
func xacCompilerModules() XacStrlist {
	return []any{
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
		"xa_acr_compile_a64.aln",
	}
}

// Whitelist option keys permitted alongside --fmt / --fmt-in-place / --fmt-check.
func xacFmtAllowedKeyP(k string) bool {
	return (alEqual(k, "lean-out-flag") ||
		alEqual(k, "fmt") ||
		alEqual(k, "fmt-in-place") ||
		alEqual(k, "fmt-check") ||
		alEqual(k, "fmt-bin") ||
		alEqual(k, "no-letstar") ||
		alEqual(k, "no-thread") ||
		alEqual(k, "no-cond") ||
		alEqual(k, "no-and") ||
		alEqual(k, "file") ||
		alEqual(k, "orig-file") ||
		alEqual(k, "json"))
}

// Convert an internal options map key back into its user-facing '--flag' spelling for error messages.
func xacFlagForKey(opts XacOpts, k string) string {
	if alEqual(k, "lean-out") {
		return alNarrow[string](alMapGetOr(opts, "lean-out-flag", "--lean-out"))
	} else if alEqual(k, "aln-manifest") {
		return "--aln-manifest"
	} else if alEqual(k, "link-libs-rev") {
		return "--link-lib"
	} else if alEqual(k, "link-dirs-rev") {
		return "--link-dir"
	} else if alEqual(k, "quoted-defs-rev") {
		return "--quoted-def"
	} else if alEqual(k, "sources-rev") {
		return "--source"
	} else if alEqual(k, "a64-lse") {
		if alEqual(alGet(opts, "a64-lse"), "off") {
			return "--no-a64-lse"
		} else {
			return "--a64-lse"
		}
	} else if alEqual(k, "a64-dotprod") {
		if alEqual(alGet(opts, "a64-dotprod"), "off") {
			return "--no-a64-dotprod"
		} else {
			return "--a64-dotprod"
		}
	} else {
		return alCat("--", k)
	}
}

// Find the first active CLI option key incompatible with --fmt mode.
func xacFmtBadKey(ks XacStrlist, opts XacOpts) any {
	return xacFindBadOptKey(ks, opts, xacFmtAllowedKeyP)
}

// Reject formatter-only flags (--fmt-bin, --no-letstar/thread/cond/and) when --fmt is not enabled.
func xacFmtOnlyOptErr(opts XacOpts) any {
	if alTruthy(alGet(opts, "fmt")) {
		return nil
	} else if (!(alGet(opts, "fmt-bin") == nil)) {
		return "--fmt-bin is only valid with --fmt/--fmt-in-place/--fmt-check"
	} else if alTruthy(alGet(opts, "no-letstar")) {
		return "--no-letstar is only valid with --fmt/--fmt-in-place/--fmt-check"
	} else if alTruthy(alGet(opts, "no-thread")) {
		return "--no-thread is only valid with --fmt/--fmt-in-place/--fmt-check"
	} else if alTruthy(alGet(opts, "no-cond")) {
		return "--no-cond is only valid with --fmt/--fmt-in-place/--fmt-check"
	} else if alTruthy(alGet(opts, "no-and")) {
		return "--no-and is only valid with --fmt/--fmt-in-place/--fmt-check"
	} else {
		return nil
	}
}

// Reject mode-specific flags (--out/--lean-out/--render-out, --dry-run, --annotate, --module/--lean-module)
// when their owning mode is not selected so options are never silently ignored.
// local
func xacModeOnlyOptErr(opts XacOpts) any {
	if ((!(alGet(opts, "lean-out") == nil)) &&
		(!(alTruthy(alGet(opts, "fmt")))) &&
		(!(alTruthy(alGet(opts, "lean")))) &&
		(alGet(opts, "render") == nil) &&
		(!(alTruthy(alGet(opts, "expand-macros")))) &&
		(!(alTruthy(alGet(opts, "emit-air")))) &&
		(!(alTruthy(alGet(opts, "emit-air-l"))))) {
		return alCat(xacFlagForKey(opts, "lean-out"), " is only valid with --lean, --render, --expand-macros, or --emit-air/--emit-air-l (use --bin/--out-elf for executables)")
	} else if (alTruthy(alGet(opts, "dry-run")) && (alGet(opts, "setup-git-diff") == nil)) {
		return "--dry-run is only valid with --setup-git-diff"
	} else if (alTruthy(alGet(opts, "annotate")) && (alGet(opts, "render") == nil)) {
		return "--annotate is only valid with --render"
	} else if ((!(alGet(opts, "lean-module") == nil)) && (!(alTruthy(alGet(opts, "lean"))))) {
		return "--module/--lean-module is only valid with --lean"
	} else {
		return nil
	}
}

// Reject mutually exclusive or incompatible flag combinations with --fmt mode.
func xacFmtConflictErr(opts XacOpts) any {
	if (alTruthy(alGet(opts, "fmt-in-place")) && alTruthy(alGet(opts, "fmt-check"))) {
		return "--fmt-in-place and --fmt-check are mutually exclusive"
	} else if alTruthy(alGet(opts, "o1-set")) {
		return "--fmt cannot be combined with -O1"
	} else if (!(alGet(opts, "manifest") == nil)) {
		return "--fmt cannot be combined with --aln-manifest (use --file <path>)"
	} else {
		badk := xacFmtBadKey(mapKeys(opts), opts)
		if (badk == nil) {
			return nil
		} else {
			return alCat("--fmt cannot be combined with ", xacFlagForKey(opts, badk))
		}
	}
}

// Check for tool modes that bypass AOT compilation, even if a source input is present.
func xacNonCompileModeP(opts XacOpts) bool {
	return (alTruthy(alGet(opts, "reader-self-test")) ||
		alTruthy(alGet(opts, "verify")) ||
		alTruthy(alGet(opts, "verify-native")) ||
		alTruthy(alGet(opts, "compile-daemon")) ||
		alTruthy(alGet(opts, "daemon-start")) ||
		alTruthy(alGet(opts, "daemon-stop")) ||
		alTruthy(alGet(opts, "daemon-status")) ||
		alTruthy(alGet(opts, "eval-fast")) ||
		alTruthy(alGet(opts, "setup-git-diff")) ||
		alTruthy(alGet(opts, "jit-aln")) ||
		alTruthy(alGet(opts, "lean")) ||
		alTruthy(alGet(opts, "expand-macros")) ||
		alTruthy(alGet(opts, "emit-air")) ||
		alTruthy(alGet(opts, "emit-air-l")) ||
		alTruthy(alGet(opts, "render")) ||
		alTruthy(alGet(opts, "fmt")))
}

// Check whether assembly can chain into another mode or an AOT compile.
func xacHasActionAfterAssemble(opts XacOpts) bool {
	return (alTruthy(xacNonCompileModeP(opts)) ||
		alTruthy(alGet(opts, "file")) ||
		alTruthy(alGet(opts, "manifest")))
}

// Reject incompatible source inputs before dispatch, stream reads, or other side effects.
func xacSourceOutputConflictErr(opts XacOpts) any {
	fileP := alGet(opts, "file")
	manP := alGet(opts, "manifest")
	autoXao := alGet(opts, "auto-xao")
	if (alTruthy(fileP) && alTruthy(manP)) {
		return "--file and --aln-manifest are mutually exclusive"
	} else if (alTruthy(alGet(opts, "jit-aln")) && (alTruthy(fileP) || alTruthy(manP))) {
		return "--jit-aln is mutually exclusive with --file and --aln-manifest"
	} else if (alTruthy(autoXao) && alTruthy(manP)) {
		return "--auto-xao cannot be combined with --aln-manifest (use --file <path>)"
	} else {
		return nil
	}
}

// Reject --check-only without a source or with any artifact, run, ACR or non-compile mode (it never publishes or runs).
// local
func xacCheckOnlyConflictErr(opts XacOpts) any {
	nc := xacActiveNonCompileFlag(opts)
	if (!(alTruthy(alGet(opts, "check-only")))) {
		return nil
	} else if ((alGet(opts, "file") == nil) && (alGet(opts, "manifest") == nil)) {
		return "--check-only requires --file <path> or --aln-manifest <path>"
	} else if (!(nc == nil)) {
		return alCat("--check-only cannot be combined with ", nc)
	} else if (xacOutputModeCount(opts) > 0) {
		return "--check-only cannot be combined with --bin/--out-elf, --out-obj, --link-exe, --link-shared, or --link-staticlib"
	} else if (!(alGet(opts, "run") == nil)) {
		return "--check-only cannot be combined with --run"
	} else if alTruthy(alGet(opts, "acr")) {
		return "--check-only cannot be combined with --acr"
	} else if alTruthy(alGet(opts, "lib")) {
		return "--check-only cannot be combined with --lib"
	} else if (!(alGet(opts, "lib-tc") == nil)) {
		return "--check-only cannot be combined with --lib-tc"
	} else if alTruthy(alGet(opts, "win64-leaf-tier2")) {
		return "--check-only cannot be combined with --win64-leaf-tier2"
	} else if alTruthy(alGet(opts, "strict-c-abi")) {
		return "--check-only cannot be combined with --strict-c-abi"
	} else if (!(alGet(opts, "a64-lse") == nil)) {
		return alCat("--check-only cannot be combined with ", func() any { if alEqual(alGet(opts, "a64-lse"), "off") { return "--no-a64-lse" }; return "--a64-lse" }())
	} else if (!(alGet(opts, "a64-dotprod") == nil)) {
		return alCat("--check-only cannot be combined with ", func() any { if alEqual(alGet(opts, "a64-dotprod"), "off") { return "--no-a64-dotprod" }; return "--a64-dotprod" }())
	} else if (!(alGet(opts, "assemble") == nil)) {
		return "--check-only cannot be combined with --assemble"
	} else {
		return nil
	}
}

// Top-level mode dispatcher with optional cached sys-stat tuple for --file.
// local
// !caps: (!io !fs !net !exec !try)
func xacDispatchSt(opts XacOpts, selfDir string, t0 int64, fileSt any) int64 {
	if alTruthy(alGet(opts, "help")) {
		return xacPrintHelp()
	} else if (alTruthy(xacFreestandingTargetP(opts)) && (!(alTruthy(alGet(opts, "lean"))))) {
		return xacDispatchFreestanding(opts, selfDir, t0)
	} else if (alTruthy(alGet(opts, "native")) &&
		(alGet(opts, "verify") == nil) &&
		(alGet(opts, "verify-native") == nil)) {
		return xacErrOpts(
			opts,
			"cli",
			"--native is only valid with --verify (use --verify --native or --verify-native)",
			1,
			t0,
		)
	} else if (alTruthy(alGet(opts, "verify-native")) ||
		(alTruthy(alGet(opts, "verify")) && alTruthy(alGet(opts, "native")))) {
		return xacDoVerifyNative(opts, selfDir, t0)
	} else {
		asmDir := alGet(opts, "assemble")
		if (!(asmDir == nil)) {
			hasNext := xacHasActionAfterAssemble(opts)
			emitAsm := ((alGet(opts, "json") == nil) || (!alTruthy(hasNext)))
			arc := xacDoAssemble(asmDir, opts, emitAsm, t0)
			if ((!(arc == 0)) || (!alTruthy(hasNext))) {
				return arc
			} else {
				return xacDispatchBuildSt(opts, selfDir, t0, nil)
			}
		} else {
			return xacDispatchBuildSt(opts, selfDir, t0, fileSt)
		}
	}
}

// Dispatch parsed CLI options with optional cached sys-stat tuple for --file.
// local
// !caps: (!io !fs !net !exec !try)
func xacDispatchBuildSt(opts XacOpts, selfDir string, t0 int64, fileSt any) int64 {
	if (alTruthy(xacFreestandingTargetP(opts)) && (!(alTruthy(alGet(opts, "lean"))))) {
		return xacDispatchFreestanding(opts, selfDir, t0)
	} else if alTruthy(alGet(opts, "reader-self-test")) {
		return xacReaderSelfTest()
	} else if (alTruthy(alGet(opts, "native")) &&
		(alGet(opts, "verify") == nil) &&
		(alGet(opts, "verify-native") == nil)) {
		return xacErrOpts(
			opts,
			"cli",
			"--native is only valid with --verify (use --verify --native or --verify-native)",
			1,
			t0,
		)
	} else if alTruthy(alGet(opts, "verify-native")) {
		return xacDoVerifyNative(opts, selfDir, t0)
	} else if alTruthy(alGet(opts, "verify")) {
		return xacDoVerify(opts, selfDir, t0)
	} else if alTruthy(alGet(opts, "compile-daemon")) {
		return xacDoDaemon(opts, selfDir, t0)
	} else if alTruthy(alGet(opts, "daemon-start")) {
		return xacDoDaemonStart(opts, selfDir, t0)
	} else if alTruthy(alGet(opts, "daemon-stop")) {
		return xacDoDaemonStop(opts, t0)
	} else if alTruthy(alGet(opts, "daemon-status")) {
		return xacDoDaemonStatus(opts, t0)
	} else if (!(alGet(opts, "eval-fast") == nil)) {
		return xacDoEvalFast(opts, selfDir, t0)
	} else if (!(alGet(opts, "setup-git-diff") == nil)) {
		return xacDoSetupGitDiff(opts, selfDir, t0)
	} else if (!(alGet(opts, "jit-aln") == nil)) {
		return xacDoJit(opts, selfDir, t0)
	} else if alTruthy(alGet(opts, "lean")) {
		return xacDoLean(opts, selfDir, t0)
	} else if alTruthy(alGet(opts, "expand-macros")) {
		return xacDoExpandMacros(opts, selfDir, t0)
	} else if (alTruthy(alGet(opts, "emit-air")) || alTruthy(alGet(opts, "emit-air-l"))) {
		return xacDoEmitAir(opts, selfDir, t0)
	} else if (!(alGet(opts, "render") == nil)) {
		return xacDoRender(opts, selfDir, t0)
	} else if alTruthy(alGet(opts, "fmt")) {
		return xacDoFmt(opts, selfDir, t0)
	} else {
		return xacDoCompileSt(opts, selfDir, t0, fileSt)
	}
}

// Return embedded reader edge-case snippets (|...| escapes, quasiquote, BOM/NBSP/CR comments, shebang, malformed forms) for --reader-self-test.
func xacRcSnippets() XacStrlist {
	return []any{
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
		alCat(bytesByte(239), bytesByte(187), bytesByte(191), "#!/bin/sh\n(a)"),
		" #!/bin/sh (\n1",
		"(a)\n#!/bin/sh (\n",
		alCat("(a", bytesByte(12), "b", bytesByte(11), "c ", bytesByte(194), bytesByte(160), "d ", bytesByte(239), bytesByte(187), bytesByte(191), "e)"),
		alCat(bytesByte(239), bytesByte(187), bytesByte(191), "(a) (b)"),
		alCat("(a) ; c", bytesByte(13), "(b)", bytesByte(10), "(d)"),
		alCat("(a) ; c", bytesByte(12), "(b)", bytesByte(11), "(c)", bytesByte(10), "(d)"),
		"(a",
		"\"abc",
		"(a |b)",
		")",
		"#(a . b)",
		"'",
		"(a '(",
		"|",
	}
}

// Agreed behaviour (readers review): these must be ACCEPTED by the native reader (agreement alone would also
// pass if every reader rejected them).  \f, \v, NBSP and the BOM are ordinary symbol bytes; `;` comments end only at \n;
// `#!` at byte offset 0 skips to `\n` or EOF.
// !caps: !try
func xacRcMustParseP() bool {
	return xacRcMustParseLoop(
		[]any{
			"`(a ,x ,@xs) `(a `(b ,(c ,d)))",
			"'(a,b a`b a,@b ,,c `,d ,@e x# y#z)",
			"#!/usr/bin/env alien-run\n(+ 1 2)",
			"#!/bin/sh",
			"#!/bin/sh\n; comment\n(list 1 2)",
			"#!/bin/sh (unclosed \"quote\n(+ 3 4)",
			alCat("(a", bytesByte(12), "b", bytesByte(11), "c)"),
			alCat("(", bytesByte(194), bytesByte(160), "d)"),
			alCat(bytesByte(239), bytesByte(187), bytesByte(191), "(a) (b)"),
			alCat("(a) ; c", bytesByte(13), "(b)", bytesByte(10), "(d)"),
		},
	)
}

// Verify every snippet in the required-acceptance list parses cleanly under builtin parse-lisp.
// !caps: !try
func xacRcMustParseLoop(items XacStrlist) bool {
	if (items == nil) {
		return true
	} else if alEq(alAt(xaTry(
		func() any {
			return parseLisp(alHead(items))
		},
	), 0), alSym("ok")) {
		return xacRcMustParseLoop(alTail(items))
	} else {
		return nil
	}
}

// Assert exact parsed form counts for form-feed, CR-in-comment, comma-in-quoted-list, and line-0-only shebang edge cases.
// !caps: !try
func xacRcFormCountOkP() bool {
	a := xaTry(
		func() any {
			return parseLisp(alCat("(a", bytesByte(12), "b)"))
		},
	)
	c := xaTry(
		func() any {
			return parseLisp(alCat("(a) ; c", bytesByte(13), "(b)", bytesByte(10), "(d)"))
		},
	)
	q := xaTry(
		func() any {
			return parseLisp("'(a,b)")
		},
	)
	sb1 := xaTry(
		func() any {
			return parseLisp("#!/usr/bin/env alien-run\n(+ 1 2)")
		},
	)
	sb0 := xaTry(
		func() any {
			return parseLisp("#!/bin/sh")
		},
	)
	sbs := xaTry(
		func() any {
			return parseLisp(" #!/bin/sh\n(a)")
		},
	)
	sb2 := xaTry(
		func() any {
			return parseLisp("(a)\n#!/bin/sh")
		},
	)
	sbb := xaTry(
		func() any {
			return parseLisp(alCat(bytesByte(239), bytesByte(187), bytesByte(191), "#!/bin/sh\n(a)"))
		},
	)
	sbe1 := xaTry(
		func() any {
			return parseLisp(" #!/bin/sh (\n1")
		},
	)
	sbe2 := xaTry(
		func() any {
			return parseLisp("(a)\n#!/bin/sh (\n")
		},
	)
	return (alEq(alAt(a, 0), alSym("ok")) &&
		alEq(alAt(c, 0), alSym("ok")) &&
		alEq(alAt(q, 0), alSym("ok")) &&
		alEq(alAt(sb1, 0), alSym("ok")) &&
		alEq(alAt(sb0, 0), alSym("ok")) &&
		alEq(alAt(sbs, 0), alSym("ok")) &&
		alEq(alAt(sb2, 0), alSym("ok")) &&
		alEq(alAt(sbb, 0), alSym("ok")) &&
		(!(alEq(alAt(sbe1, 0), alSym("ok")))) &&
		(!(alEq(alAt(sbe2, 0), alSym("ok")))) &&
		(alLen(alHead(alAt(a, 1))) == 1) &&
		(alLen(alAt(c, 1)) == 2) &&
		(alLen(alHead(alTail(alHead(alAt(q, 1))))) == 2) &&
		(alLen(alAt(sb1, 1)) == 1) &&
		alEqual(alHead(alAt(sb1, 1)), []any{alSym("+"), 1, 2}) &&
		(alAt(sb0, 1) == nil) &&
		(alLen(alAt(sbs, 1)) == 2) &&
		(alLen(alAt(sb2, 1)) == 2) &&
		(alLen(alAt(sbb, 1)) == 2))
}

// Check that two parsed ASTs are structurally equal and format identically via format-program.
func xacRcSame(a any, b any) bool {
	return (alEqual(a, b) && alEqual(formatProgram(a), formatProgram(b)))
}

// Compare xac-parse-lisp against builtin parse-lisp on one input, requiring matching accept/reject and AST.
// !caps: !try
func xacRcCheck(txt string) any {
	b := xaTry(
		func() any {
			return parseLisp(txt)
		},
	)
	m := xacParseLisp(txt)
	if alEq(alAt(b, 0), alSym("ok")) {
		if (alHead(m) == nil) {
			return "tool rejects input the compiler accepts"
		} else if alTruthy(xacRcSame(alAt(b, 1), alTail(m))) {
			return nil
		} else {
			return "AST differs from the compiler's reader"
		}
	} else if alTruthy(alHead(m)) {
		return "tool accepts input the compiler rejects"
	} else {
		return nil
	}
}

// Run reader-parity checks over every embedded snippet, returning the first failure message or nil.
// !caps: !try
func xacRcCheckAll(items XacStrlist, i int64) any {
	if (items == nil) {
		return nil
	} else {
		e := xacRcCheck(alHead(items))
		if (e == nil) {
			return xacRcCheckAll(alTail(items), alWrap((i + 1)))
		} else {
			return alCat("snippet ", alStr(i), ": ", e)
		}
	}
}

// Locate tests/reader_corpus.aln from the repo root or one directory below.
// !caps: (!fs-ro !try)
func xacRcCorpusPath() any {
	if (!(sysStat("tests/reader_corpus.aln") == nil)) {
		return "tests/reader_corpus.aln"
	} else if (!(sysStat("../tests/reader_corpus.aln") == nil)) {
		return "../tests/reader_corpus.aln"
	} else {
		return nil
	}
}

// Handle --reader-self-test: verify CLI reader parity and import prescan against the compiler's builtin reader.
// !caps: (!io !fs-ro !try)
func xacReaderSelfTest() int64 {
	e1 := xacRcCheckAll(xacRcSnippets(), 0)
	impOk := alAnd(
		xacMayHaveImportP("(def a () '|\"|) (import m)"),
		func() any {
			return alAnd(
				xacMayHaveImportP("(def a () '|;|) (IMPORT m)"),
				func() any {
					return alAnd(
						xacMayHaveImportP("(ImPoRt m)"),
						func() any {
							return alAnd(
								xacMayHaveImportP("(|i\\mport| m)"),
								func() any {
									return alAnd(
										xacMayHaveImportP("\\"),
										func() any {
											return (!(alTruthy(xacMayHaveImportP("(def a () 1)"))))
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
	argsOk := alAnd(
		alHead(xacValidateArgs("")),
		func() any {
			return alAnd(
				alHead(xacValidateArgs("  ")),
				func() any {
					return alAnd(
						alHead(xacValidateArgs("; comment")),
						func() any {
							return alAnd(
								alHead(xacValidateArgs("()")),
								func() any {
									return alAnd(
										alHead(xacValidateArgs("(|a b| 2.5) ; comment")),
										func() any {
											return ((alHead(xacValidateArgs("(42) (43)")) == nil) &&
												(alHead(xacValidateArgs("(42) tail")) == nil) &&
												(alHead(xacValidateArgs("(42 . 43)")) == nil))
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
	cp := xacRcCorpusPath()
	e2 := func() any { if (cp == nil) { return nil }; return xacRcCheck(readFile(cp)) }()
	e3 := func() any { if (alTruthy(xacRcMustParseP()) && alTruthy(xacRcFormCountOkP())) { return nil }; return "agreed reader syntax or whitespace bytes not accepted" }()
	bOk := func() any {
		b1 := xacConcatPairContentsLoop(
			[]any{
				alCons("a.aln", "(module a (export f) (def f () 1))"),
				alCons("b.aln", "#!/usr/bin/env alien\n(import a)\n(def main () (a/f))"),
			},
			nil,
		)
		p1 := xaTry(
			func() any {
				return parseLisp(b1)
			},
		)
		b2 := xacConcatPairContentsLoop([]any{alCons("a.aln", "#!/bin/sh\n#!/not-a-shebang\n(a)")}, nil)
		p2 := xaTry(
			func() any {
				return parseLisp(b2)
			},
		)
		return (alEq(alAt(p1, 0), alSym("ok")) &&
			(alLen(alAt(p1, 1)) == 3) &&
			alEq(alAt(p2, 0), alSym("ok")) &&
			(alLen(alAt(p2, 1)) == 2))
	}()
	dupOk := func() any {
		f1 := alTail(xacParseLisp("(def (gid a) ((x a)) -> a x)"))
		f2 := alTail(xacParseLisp("(def (gid a) ((x a)) -> a x)"))
		s1 := xacDupScanForms(f1, "a.aln", map[any]any{}, nil)
		r2 := func() any { if mapp(s1) { return xacDupScanForms(f2, "b.aln", s1, nil) }; return "" }()
		return (stringp(r2) && (stringFind(r2, "Duplicate definition of gid", 0) >= 0))
	}()
	modeOptOk := func() any {
		p := func(xs XacStrlist) any {
			r := xacParseArgsLoop(xs, xacDefaultOpts())
			if alTruthy(alHead(r)) {
				return xacModeOnlyOptErr(alTail(r))
			} else {
				return "parse-err"
			}
		}
		return (stringp(p([]any{"--file", "a.aln", "--out", "b"})) &&
			stringp(p([]any{"--file", "a.aln", "--lean-out", "b"})) &&
			stringp(p([]any{"--file", "a.aln", "--render-out", "b"})) &&
			stringp(p([]any{"--file", "a.aln", "--dry-run"})) &&
			stringp(p([]any{"--file", "a.aln", "--annotate"})) &&
			stringp(p([]any{"--file", "a.aln", "--module", "M"})) &&
			(p([]any{"--file", "a.aln", "--lean", "--out", "b", "--module", "M"}) == nil) &&
			(p([]any{"--file", "a.aln", "--render", "py", "--out", "b", "--annotate"}) == nil) &&
			(p([]any{"--file", "a.aln", "--expand-macros", "--out", "b"}) == nil) &&
			(p([]any{"--file", "a.aln", "--emit-air", "--out", "b"}) == nil) &&
			(p([]any{"--setup-git-diff", "py", "--dry-run"}) == nil))
	}()
	if (cp == nil) {
		print("[SKIP] reader-corpus: tests/reader_corpus.aln not found (run from the repo root)")
	} else {
		print(alCat(func() any { if (e2 == nil) { return "[PASS] " }; return "[FAIL] " }(), "reader-corpus ", cp, func() any { if (e2 == nil) { return "" }; return alCat(": ", e2) }()))
	}
	print(alCat(func() any { if (e1 == nil) { return "[PASS] " }; return "[FAIL] " }(), "reader-snippets", func() any { if (e1 == nil) { return "" }; return alCat(": ", e1) }()))
	print(alCat(func() any { if (e3 == nil) { return "[PASS] " }; return "[FAIL] " }(), "reader-agreed-syntax", func() any { if (e3 == nil) { return "" }; return alCat(": ", e3) }()))
	print(alCat(func() any { if alTruthy(impOk) { return "[PASS] " }; return "[FAIL] " }(), "import-prescan sees import after |...| tokens"))
	print(alCat(func() any { if alTruthy(bOk) { return "[PASS] " }; return "[FAIL] " }(), "bundle-concat strips per-file byte-0 shebangs safely"))
	print(alCat(func() any { if alTruthy(argsOk) { return "[PASS] " }; return "[FAIL] " }(), "--args accepts one proper list"))
	print(alCat(func() any { if alTruthy(dupOk) { return "[PASS] " }; return "[FAIL] " }(), "dup-scan detects cross-file generic (def (f a) ...) duplicates"))
	print(alCat(func() any { if alTruthy(modeOptOk) { return "[PASS] " }; return "[FAIL] " }(), "mode-only flags fail closed outside their owning modes"))
	if ((e1 == nil) &&
		(e2 == nil) &&
		(e3 == nil) &&
		alTruthy(impOk) &&
		alTruthy(bOk) &&
		alTruthy(argsOk) &&
		alTruthy(dupOk) &&
		alTruthy(modeOptOk)) {
		return 0
	} else {
		return 1
	}
}

// Reject --strict-types when combined with --no-typecheck or with non-compiling modes.
func xacStrictTypesConflictErr(opts XacOpts) any {
	if (alGet(opts, "strict-types") == nil) {
		return nil
	} else if alTruthy(alGet(opts, "no-typecheck")) {
		return alCons("cli", "--strict-types cannot be combined with --no-typecheck")
	} else if alTruthy(alGet(opts, "lean")) {
		return alCons("lean", "--lean cannot be combined with --strict-types")
	} else if (!(alGet(opts, "render") == nil)) {
		return alCons("render", "--render cannot be combined with --strict-types")
	} else if alTruthy(alGet(opts, "daemon-start")) {
		return alCons("daemon-start", "--daemon-start cannot be combined with --strict-types (pass --strict-types per request on --fast or --eval-fast)")
	} else if alTruthy(alGet(opts, "daemon-stop")) {
		return alCons("daemon-stop", "--daemon-stop cannot be combined with --strict-types")
	} else if alTruthy(alGet(opts, "daemon-status")) {
		return alCons("daemon-status", "--daemon-status cannot be combined with --strict-types")
	} else if (!(alGet(opts, "setup-git-diff") == nil)) {
		return alCons("setup-git-diff", "--setup-git-diff cannot be combined with --strict-types")
	} else if alTruthy(alGet(opts, "reader-self-test")) {
		return alCons("cli", "--reader-self-test cannot be combined with --strict-types")
	} else if ((!(alGet(opts, "assemble") == nil)) && (!alTruthy(xacHasActionAfterAssemble(opts)))) {
		return alCons("assemble", "--assemble cannot be combined with --strict-types")
	} else {
		return nil
	}
}

// Map a stock ACR compile entry onto its `--acr-rt-qos` variant (mirrors xa-acr-rt-qos-entry in
// src/xa_acr_driver.aln), so the flag swaps exactly the compiler `--call` target and nothing else.
func xacAcrRtQosEntry(base string) string {
	if alEqual(base, "xa-acr-compile-elf-packed") {
		return "xa-acr-compile-elf-rt-qos-packed"
	} else if alEqual(base, "xa-acr-compile-elf-o2-packed") {
		return "xa-acr-compile-elf-o2-rt-qos-packed"
	} else if alEqual(base, "xa-acr-compile-elf-coop-packed") {
		return "xa-acr-compile-elf-coop-rt-qos-packed"
	} else if alEqual(base, "xa-acr-compile-a64-elf-packed") {
		return "xa-acr-compile-a64-elf-rt-qos-packed"
	} else if alEqual(base, "xa-acr-compile-a64-elf-o2-packed") {
		return "xa-acr-compile-a64-elf-o2-rt-qos-packed"
	} else if alEqual(base, "xa-acr-compile-a64-elf-coop-packed") {
		return "xa-acr-compile-a64-elf-coop-rt-qos-packed"
	} else {
		panic(alCat("--acr-rt-qos: no rt-qos variant of ", base))
	}
}

// Reject invalid --acr option combinations and ACR-only flags used without --acr.
func xacAcrConflictErr(opts XacOpts) any {
	if (alGet(opts, "acr") == nil) {
		if alTruthy(alGet(opts, "acr-coop")) {
			return alCons("cli", "--acr-coop requires --acr (or --runtime acr)")
		} else if alTruthy(alGet(opts, "acr-rt-qos")) {
			return alCons("cli", "--acr-rt-qos requires --acr (or --runtime acr)")
		} else if (!(alGet(opts, "acr-workers") == nil)) {
			return alCons("cli", "--acr-workers requires --acr (or --runtime acr)")
		} else if alTruthy(alGet(opts, "no-actor-fastpath")) {
			return alCons("cli", "--no-actor-fastpath requires --acr (or --runtime acr)")
		} else {
			return nil
		}
	} else if (!(alGet(opts, "lib-tc") == nil)) {
		return alCons("compile", alCat("--acr cannot be combined with --lib-tc=", alGet(opts, "lib-tc")))
	} else if alTruthy(alGet(opts, "win64-leaf-tier2")) {
		return alCons("compile", "--acr cannot be combined with --win64-leaf-tier2")
	} else if (alTruthy(xacAcrObjTargetP(opts)) && (!alTruthy(xacObjModeP(opts)))) {
		return alCons("compile", alCat("--acr on ", alGet(opts, "target"), " builds ", xacAcrObjKind(opts), " object: use --out-obj (or --link-*)"))
	} else if (alTruthy(xacAcrObjTargetP(opts)) &&
		(alTruthy(alGet(opts, "acr-coop")) || alTruthy(alGet(opts, "acr-rt-qos")))) {
		return alCons("compile", alCat("--acr-coop and --acr-rt-qos are not supported for ", alGet(opts, "target"), " ACR objects"))
	} else if (alTruthy(xacAcrObjTargetP(opts)) &&
		((!(alGet(opts, "acr-workers") == nil)) || alTruthy(alGet(opts, "no-actor-fastpath")))) {
		return alCons("cli", "--acr-workers / --no-actor-fastpath apply to --acr runs; set ALIEN_ACR_WORKERS in the host process")
	} else if (alTruthy(xacAcrObjTargetP(opts)) &&
		((!(alGet(opts, "manifest") == nil)) ||
			(!(alGet(opts, "minos") == nil)) ||
			(!(alGet(opts, "sdk-version") == nil)))) {
		return alCons("compile", alCat("--acr on ", alGet(opts, "target"), " supports --file, --lib, --lib-prefix, --emit-header, --emit-modulemap, --gc-size,", " --strict-types, --strict-c-abi and -O2"))
	} else if (alTruthy(xacAcrObjTargetP(opts)) && alTruthy(alGet(opts, "no-typecheck"))) {
		return alCons("compile", alCat("--acr on ", alGet(opts, "target"), " does not support --no-typecheck"))
	} else if (alTruthy(xacAcrObjTargetP(opts)) &&
		(alTruthy(alGet(opts, "check-contracts")) ||
			alTruthy(alGet(opts, "debug-info")) ||
			((!(alGet(opts, "caps") == nil)) && (!(alEqual(alGet(opts, "caps"), "all")))))) {
		return alCons("compile", alCat("--acr on ", alOr(alGet(opts, "target"), func() any { return "x86-64-linux" }), " does not support --caps (other than all), --check-contracts or -g"))
	} else if ((!alTruthy(xacAcrObjTargetP(opts))) && (!alTruthy(xacElfExeTargetP(opts)))) {
		return alCons("compile", alCat("--acr is not supported on ", alGet(opts, "target"), " (ACR targets: x86-64-linux, aarch64-linux, and Apple / Android --out-obj objects)"))
	} else if ((!alTruthy(xacAcrObjTargetP(opts))) &&
		(alTruthy(xacObjModeP(opts)) || alTruthy(alGet(opts, "lib")))) {
		return alCons("compile", "--acr can only be used with ELF compilation (--file or --aln-manifest)")
	} else if (alTruthy(alGet(opts, "acr-coop")) && alTruthy(alGet(opts, "o2"))) {
		return alCons("compile", "--acr-coop cannot be combined with -O2")
	} else if (!(alGet(opts, "jit-aln") == nil)) {
		return alCons("cli", "--acr cannot be combined with --jit-aln")
	} else if (alTruthy(alGet(opts, "sandbox")) || alTruthy(alGet(opts, "safe-jit"))) {
		return alCons("cli", "--acr cannot be combined with --sandbox or --safe-jit")
	} else if alTruthy(alGet(opts, "fast")) {
		return alCons("compile", "--acr cannot be combined with --fast")
	} else if ((alTruthy(alGet(opts, "xao-cache")) || alTruthy(alGet(opts, "auto-xao"))) &&
		(!(alEqual(xacXaoLinkTarget(opts), "x86_64-linux")))) {
		return alCons("compile", "--acr with --xao-cache or --auto-xao is currently supported for x86-64-linux only")
	} else if ((alTruthy(alGet(opts, "xao-cache")) || alTruthy(alGet(opts, "auto-xao"))) &&
		alTruthy(alGet(opts, "acr-rt-qos"))) {
		return alCons("compile", "--acr-rt-qos cannot be combined with --xao-cache or --auto-xao")
	} else if (!(alGet(opts, "eval-fast") == nil)) {
		return alCons("cli", "--acr cannot be combined with --eval-fast")
	} else if (alTruthy(alGet(opts, "compile-daemon")) ||
		alTruthy(alGet(opts, "daemon-start")) ||
		alTruthy(alGet(opts, "daemon-stop")) ||
		alTruthy(alGet(opts, "daemon-status"))) {
		return alCons("cli", "--acr cannot be combined with daemon modes")
	} else if (alTruthy(alGet(opts, "verify")) ||
		alTruthy(alGet(opts, "verify-native")) ||
		alTruthy(alGet(opts, "lean")) ||
		(!(alGet(opts, "render") == nil)) ||
		alTruthy(alGet(opts, "fmt")) ||
		alTruthy(alGet(opts, "expand-macros")) ||
		alTruthy(alGet(opts, "emit-air")) ||
		alTruthy(alGet(opts, "emit-air-l")) ||
		(!(alGet(opts, "setup-git-diff") == nil)) ||
		alTruthy(alGet(opts, "reader-self-test"))) {
		return alCons("cli", "--acr can only be used with ELF compilation (--file or --aln-manifest)")
	} else if (!(alGet(opts, "trace") == nil)) {
		return alCons("compile", "--acr does not support --trace")
	} else if alTruthy(alGet(opts, "profile")) {
		return alCons("compile", func() any { if alTruthy(alGet(opts, "profile-json")) { return "--acr does not support --profile-json" }; return "--acr does not support --profile" }())
	} else {
		return nil
	}
}

// Name the batch-compile, daemon-control or warm-eval mode selected in opts (the CLI stage label), or nil.
func xacDaemonLikeMode(opts XacOpts) any {
	if alTruthy(alGet(opts, "compile-daemon")) {
		return "compile-daemon"
	} else if alTruthy(alGet(opts, "daemon-start")) {
		return "daemon-start"
	} else if alTruthy(alGet(opts, "daemon-stop")) {
		return "daemon-stop"
	} else if alTruthy(alGet(opts, "daemon-status")) {
		return "daemon-status"
	} else if (!(alGet(opts, "eval-fast") == nil)) {
		return "eval-fast"
	} else {
		return nil
	}
}

// First per-build flag in opts that mode cannot honor, as it would be spelled on the command line, or nil:
// `--compile-daemon` serves every batch request with the default packed x86-64 `-O1` shaken build and all capabilities,
// the daemon controls build nothing, and `--eval-fast` runs in the daemon's sandboxed eval worker (which validates
// `--caps` itself).
func xacDaemonDroppedFlag(opts XacOpts, mode string) any {
	caps := alGet(opts, "caps")
	if ((!(caps == nil)) && (!(alEqual(mode, "eval-fast"))) && (!(alEqual(caps, "all")))) {
		return alCat("--caps ", caps)
	} else if alTruthy(alGet(opts, "check-contracts")) {
		return "--check-contracts"
	} else if (!(alGet(opts, "trace") == nil)) {
		return "--trace"
	} else if alTruthy(alGet(opts, "profile")) {
		if alTruthy(alGet(opts, "profile-json")) {
			return "--profile-json"
		} else {
			return "--profile"
		}
	} else if alTruthy(alGet(opts, "opt-size")) {
		return "-Os"
	} else if alTruthy(alGet(opts, "o2")) {
		return "-O2"
	} else if alTruthy(xacNonX64TargetP(opts)) {
		return alCat("--target ", alGet(opts, "target"))
	} else if alTruthy(alGet(opts, "no-shake")) {
		return "--no-shake"
	} else if (alTruthy(alGet(opts, "shake")) && (!(alEqual(mode, "compile-daemon")))) {
		return "--shake"
	} else if alTruthy(alGet(opts, "debug-info")) {
		return "-g"
	} else {
		return nil
	}
}

// Fail closed instead of silently dropping a capability restriction, contract checks, tracing, profiling, -O2, an
// AArch64 target or a shake setting that the batch compile daemon, the daemon controls or `--eval-fast` cannot apply.
func xacDaemonFlagsConflictErr(opts XacOpts) any {
	mode := xacDaemonLikeMode(opts)
	bad := func() any { if (mode == nil) { return nil }; return xacDaemonDroppedFlag(opts, mode) }()
	if (bad == nil) {
		return nil
	} else if alEqual(mode, "compile-daemon") {
		return alCons(mode, alCat("--compile-daemon does not support ", bad, " (batch requests always build the default x86-64 -O1 binary with all capabilities)"))
	} else if alEqual(mode, "eval-fast") {
		return alCons(mode, alCat("--eval-fast does not support ", bad))
	} else {
		return alCons(mode, alCat("--", mode, " does not support ", bad, " (pass build flags per request on --fast)"))
	}
}

// Reject --no-typecheck in verification, extraction, rendering, daemon-control, and non-compiling modes.
func xacNoTypecheckConflictErr(opts XacOpts) any {
	if (alGet(opts, "no-typecheck") == nil) {
		return nil
	} else if alTruthy(alGet(opts, "verify")) {
		return alCons("verify", "--verify cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program")
	} else if alTruthy(alGet(opts, "lean")) {
		return alCons("lean", "--lean cannot be combined with --no-typecheck (formal verification/extraction requires full static type checking)")
	} else if (!(alGet(opts, "render") == nil)) {
		return alCons("render", "--render cannot be combined with --no-typecheck")
	} else if alTruthy(alGet(opts, "daemon-start")) {
		return alCons("daemon-start", "--daemon-start cannot be combined with --no-typecheck (pass --no-typecheck per request on --fast or --eval-fast)")
	} else if alTruthy(alGet(opts, "daemon-stop")) {
		return alCons("daemon-stop", "--daemon-stop cannot be combined with --no-typecheck")
	} else if alTruthy(alGet(opts, "daemon-status")) {
		return alCons("daemon-status", "--daemon-status cannot be combined with --no-typecheck")
	} else if (!(alGet(opts, "setup-git-diff") == nil)) {
		return alCons("setup-git-diff", "--setup-git-diff cannot be combined with --no-typecheck")
	} else if alTruthy(alGet(opts, "reader-self-test")) {
		return alCons("cli", "--reader-self-test cannot be combined with --no-typecheck")
	} else if ((!(alGet(opts, "assemble") == nil)) && (!alTruthy(xacHasActionAfterAssemble(opts)))) {
		return alCons("assemble", "--assemble cannot be combined with --no-typecheck")
	} else {
		return nil
	}
}

// Count how many mutually exclusive primary build output flags are set in opts.
func xacOutputModeCount(opts XacOpts) int64 {
	return alWrap((func() any { if (!(alGet(opts, "bin") == nil)) { return 1 }; return 0 }() + alWrap((func() any { if (!(alGet(opts, "out-obj") == nil)) { return 1 }; return 0 }() + alWrap((func() any { if (!(alGet(opts, "link-exe") == nil)) { return 1 }; return 0 }() + alWrap((func() any { if (!(alGet(opts, "link-shared") == nil)) { return 1 }; return 0 }() + func() any { if (!(alGet(opts, "link-staticlib") == nil)) { return 1 }; return 0 }()))))))))
}

// Return the first active `--wasm-*` flag name in opts, or nil if none is set.
// local
func xacFirstWasmFlag(opts XacOpts) any {
	if alTruthy(alGet(opts, "wasm-no-eh")) {
		return "--wasm-no-eh"
	} else if alTruthy(alGet(opts, "wasm-no-simd")) {
		return "--wasm-no-simd"
	} else if alTruthy(alGet(opts, "wasm-no-tail-call")) {
		return "--wasm-no-tail-call"
	} else if alTruthy(alGet(opts, "wasm-compact")) {
		return "--wasm-compact"
	} else if alTruthy(alGet(opts, "wasm-strip")) {
		return "--wasm-strip"
	} else if alTruthy(alGet(opts, "wasm-embedded")) {
		return "--wasm-embedded"
	} else if alTruthy(alGet(opts, "wasm-import-memory")) {
		return "--wasm-import-memory"
	} else if (!(alGet(opts, "wasm-min-pages") == nil)) {
		return "--wasm-min-pages"
	} else if (!(alGet(opts, "wasm-max-pages") == nil)) {
		return "--wasm-max-pages"
	} else if (!(alGet(opts, "wasm-stack-size") == nil)) {
		return "--wasm-stack-size"
	} else {
		return nil
	}
}

// Return the first active multi-target/object/link flag name in opts, or nil if none is set.
func xacFirstMtFlag(opts XacOpts) any {
	if (!(alGet(opts, "out-obj") == nil)) {
		return "--out-obj"
	} else if (!(alGet(opts, "link-exe") == nil)) {
		return "--link-exe"
	} else if (!(alGet(opts, "link-shared") == nil)) {
		return "--link-shared"
	} else if (!(alGet(opts, "link-staticlib") == nil)) {
		return "--link-staticlib"
	} else if alTruthy(alGet(opts, "lib")) {
		return "--lib"
	} else if alTruthy(alGet(opts, "strict-c-abi")) {
		return "--strict-c-abi"
	} else if (!(alGet(opts, "lib-prefix") == nil)) {
		return "--lib-prefix"
	} else if (!(alGet(opts, "lib-tc") == nil)) {
		return "--lib-tc"
	} else if alTruthy(alGet(opts, "win64-leaf-tier2")) {
		return "--win64-leaf-tier2"
	} else if (!(alGet(opts, "emit-header") == nil)) {
		return "--emit-header"
	} else if (!(alGet(opts, "emit-modulemap") == nil)) {
		return "--emit-modulemap"
	} else if (!(alGet(opts, "android-api") == nil)) {
		return "--android-api"
	} else if (!(alGet(opts, "minos") == nil)) {
		return "--minos"
	} else if (!(alGet(opts, "sdk-version") == nil)) {
		return "--sdk-version"
	} else if (!(alGet(opts, "link-libs-rev") == nil)) {
		return "--link-lib"
	} else if (!(alGet(opts, "link-dirs-rev") == nil)) {
		return "--link-dir"
	} else if alTruthy(xacWasmFlagsP(opts)) {
		return xacFirstWasmFlag(opts)
	} else if (!(alGet(opts, "a64-lse") == nil)) {
		if alEqual(alGet(opts, "a64-lse"), "off") {
			return "--no-a64-lse"
		} else {
			return "--a64-lse"
		}
	} else if (!(alGet(opts, "a64-dotprod") == nil)) {
		if alEqual(alGet(opts, "a64-dotprod"), "off") {
			return "--no-a64-dotprod"
		} else {
			return "--a64-dotprod"
		}
	} else {
		return nil
	}
}

// Return the active non-compile mode flag name for conflict diagnostics, or nil.
func xacActiveNonCompileFlag(opts XacOpts) any {
	if alTruthy(alGet(opts, "emit-air")) {
		return "--emit-air"
	} else if alTruthy(alGet(opts, "emit-air-l")) {
		return "--emit-air-l"
	} else if alTruthy(alGet(opts, "lean")) {
		return "--lean"
	} else if (!(alGet(opts, "render") == nil)) {
		return "--render"
	} else if alTruthy(alGet(opts, "fmt")) {
		return "--fmt"
	} else if alTruthy(alGet(opts, "verify")) {
		return "--verify"
	} else if alTruthy(alGet(opts, "verify-native")) {
		return "--verify-native"
	} else if alTruthy(alGet(opts, "expand-macros")) {
		return "--expand-macros"
	} else if (!(alGet(opts, "jit-aln") == nil)) {
		return "--jit-aln"
	} else if alTruthy(alGet(opts, "compile-daemon")) {
		return "--compile-daemon"
	} else if alTruthy(alGet(opts, "daemon-start")) {
		return "--daemon-start"
	} else if alTruthy(alGet(opts, "daemon-stop")) {
		return "--daemon-stop"
	} else if alTruthy(alGet(opts, "daemon-status")) {
		return "--daemon-status"
	} else if (!(alGet(opts, "eval-fast") == nil)) {
		return "--eval-fast"
	} else if (!(alGet(opts, "setup-git-diff") == nil)) {
		return "--setup-git-diff"
	} else if alTruthy(alGet(opts, "reader-self-test")) {
		return "--reader-self-test"
	} else {
		return nil
	}
}

// Reject modes that do not compile user code through a verified backend.
// local
func xacVerifyIrConflictErr(opts XacOpts) any {
	if alTruthy(alGet(opts, "verify-ir")) {
		other := alOr(
			xacActiveNonCompileFlag(opts),
			func() any {
				return alOr(
					func() any { if alTruthy(alGet(opts, "check-only")) { return "--check-only" }; return nil }(),
					func() any {
						return alOr(
							func() any { if alTruthy(alGet(opts, "assemble")) { return "--assemble" }; return nil }(),
							func() any {
								return func() any { if alTruthy(alGet(opts, "acr")) { return "--acr" }; return nil }()
							},
						)
					},
				)
			},
		)
		if alTruthy(other) {
			return alCons("cli", alCat("--verify-ir cannot be combined with ", other))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Validate multi-target, --out-obj, --lib, Apple version, and --link-* flag combinations fail-closed.
// !caps: !exec
func xacMtConflictErr(opts XacOpts) any {
	apple := xacAppleTargetP(opts)
	ios := xacIosTargetP(opts)
	tgt := xacTargetName(opts)
	ncFlag := xacActiveNonCompileFlag(opts)
	mtFlag := xacFirstMtFlag(opts)
	wasm := xacWasmTargetP(opts)
	xtgt := alOr(
		xacAndroidTargetP(opts),
		func() any {
			return alOr(xacWindowsTargetP(opts), func() any { return wasm })
		},
	)
	if (alTruthy(apple) && alTruthy(alGet(opts, "safe-jit"))) {
		return alCons("jit", alCat("--safe-jit is not supported on ", tgt))
	} else if (alTruthy(apple) && alTruthy(alGet(opts, "sandbox"))) {
		return alCons("jit", alCat("--sandbox is not supported on ", tgt))
	} else if (alTruthy(apple) && (!(alGet(opts, "jit-aln") == nil))) {
		return alCons("jit", alCat("--jit-aln is not supported on ", tgt))
	} else if (alTruthy(xtgt) && alTruthy(alGet(opts, "safe-jit"))) {
		return alCons("jit", alCat("--safe-jit is not supported on ", tgt))
	} else if (alTruthy(xtgt) && alTruthy(alGet(opts, "sandbox"))) {
		return alCons("jit", alCat("--sandbox is not supported on ", tgt))
	} else if (alTruthy(xtgt) && (!(alGet(opts, "jit-aln") == nil))) {
		return alCons("jit", alCat("--jit-aln is not supported on ", tgt))
	} else if ((!(ncFlag == nil)) && (!(mtFlag == nil))) {
		return alCons("cli", alCat(mtFlag, " cannot be combined with ", ncFlag))
	} else if ((!(alGet(opts, "assemble") == nil)) &&
		(!alTruthy(xacHasActionAfterAssemble(opts))) &&
		(!(mtFlag == nil))) {
		return alCons("cli", alCat(mtFlag, " cannot be combined with --assemble"))
	} else if ((!alTruthy(xacElfExeTargetP(opts))) &&
		(!(alGet(opts, "bin") == nil)) &&
		(!(((!(alGet(opts, "xao-cache") == nil)) || alTruthy(alGet(opts, "auto-xao"))) &&
			alTruthy(xacXaoTargetP(opts))))) {
		return alCons("compile", alCat("--out-elf is not supported on ", tgt, " (", xacObjOnlyHint(opts), ")"))
	} else if (alTruthy(wasm) && (!(xacLinkMode(opts) == nil))) {
		return alCons("compile", alCat("--", xacLinkMode(opts), " is not supported on ", tgt, " (wasm32 has no native link step; the --out-obj <path.wasm> module is the final artifact)"))
	} else if (alTruthy(xtgt) && (!alTruthy(ios)) && (!(alGet(opts, "run") == nil))) {
		return alCons("run", alCat("--run is not supported on ", tgt, " (cross-compiled artifact; run it on the target host)"))
	} else if ((!(alGet(opts, "android-api") == nil)) && (!alTruthy(xacAndroidTargetP(opts)))) {
		return alCons("cli", alCat("--android-api is only supported on Android targets (aarch64-linux-android, x86-64-linux-android); got ", tgt))
	} else if ((!(alGet(opts, "a64-lse") == nil)) && (!alTruthy(xacAnyA64TargetP(opts)))) {
		return alCons("cli", alCat(func() any { if alEqual(alGet(opts, "a64-lse"), "off") { return "--no-a64-lse" }; return "--a64-lse" }(), " is only supported on AArch64 targets; got ", tgt))
	} else if ((!(alGet(opts, "a64-dotprod") == nil)) && (!alTruthy(xacAnyA64TargetP(opts)))) {
		return alCons("cli", alCat(func() any { if alEqual(alGet(opts, "a64-dotprod"), "off") { return "--no-a64-dotprod" }; return "--a64-dotprod" }(), " is only supported on AArch64 targets; got ", tgt))
	} else if ((!(alGet(opts, "emit-modulemap") == nil)) && (alGet(opts, "emit-header") == nil)) {
		return alCons("cli", "--emit-modulemap requires --emit-header <path>")
	} else if (alTruthy(ios) && (!(alGet(opts, "link-exe") == nil))) {
		return alCons("compile", alCat("--link-exe is not supported on ", tgt, " (iOS targets are library-only; use --out-obj or --link-staticlib)"))
	} else if (alTruthy(ios) && (!(alGet(opts, "run") == nil))) {
		return alCons("run", alCat("--run is not supported on ", tgt, " (iOS targets are library-only)"))
	} else if (alTruthy(xacDarwinTargetP(opts)) &&
		(!(alGet(opts, "run") == nil)) &&
		(!alTruthy(xacHostDarwinP()))) {
		return alCons("run", "--run on aarch64-apple-darwin is not supported on a non-Darwin host")
	} else if ((!(alGet(opts, "minos") == nil)) && (!alTruthy(apple))) {
		return alCons("cli", alCat("--minos is only supported on Apple targets (aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim); got ", tgt))
	} else if ((!(alGet(opts, "sdk-version") == nil)) && (!alTruthy(apple))) {
		return alCons("cli", alCat("--sdk-version is only supported on Apple targets (aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim); got ", tgt))
	} else if ((!(alGet(opts, "out-obj") == nil)) && (!(alGet(opts, "bin") == nil))) {
		return alCons("cli", "--out-obj cannot be combined with --out-elf/--bin")
	} else if (xacOutputModeCount(opts) > 1) {
		return alCons("cli", "--out-elf/--bin, --out-obj, --link-exe, --link-shared, and --link-staticlib are mutually exclusive")
	} else if (alTruthy(alGet(opts, "lib")) && (!(alGet(opts, "bin") == nil))) {
		return alCons("cli", "--lib cannot be combined with --out-elf (use --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>)")
	} else if (alTruthy(alGet(opts, "lib")) && (!(alGet(opts, "link-exe") == nil))) {
		return alCons("cli", "--lib cannot be combined with --link-exe (use --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>)")
	} else if (alTruthy(alGet(opts, "lib")) && (!alTruthy(xacObjModeP(opts)))) {
		return alCons("cli", "--lib requires --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>")
	} else if ((!(alGet(opts, "lib-prefix") == nil)) && (!alTruthy(xacEffectiveLibP(opts)))) {
		return alCons("cli", "--lib-prefix requires --lib (or --link-shared/--link-staticlib, or an iOS target)")
	} else if ((!(alGet(opts, "lib-tc") == nil)) && (!alTruthy(xacEffectiveLibP(opts)))) {
		return alCons("cli", "--lib-tc requires --lib (or --link-shared/--link-staticlib)")
	} else if ((!(alGet(opts, "lib-tc") == nil)) && (!(alEqual(tgt, "x86-64-linux")))) {
		return alCons("cli", alCat("--lib-tc is only supported on x86-64-linux --lib; got ", tgt))
	} else if ((!(alGet(opts, "lib-tc") == nil)) && alTruthy(alGet(opts, "freestanding"))) {
		return alCons("cli", "--lib-tc cannot be combined with --freestanding")
	} else if (alEqual(alGet(opts, "lib-tc"), "r15") &&
		(alTruthy(alGet(opts, "safe-jit")) || alTruthy(alGet(opts, "sandbox")))) {
		return alCons("jit", "--lib-tc=r15 cannot be combined with --safe-jit or --sandbox")
	} else if (alTruthy(alGet(opts, "win64-leaf-tier2")) &&
		(!(alTruthy(xacObjModeP(opts)) && alTruthy(xacEffectiveLibP(opts))))) {
		return alCons("cli", "--win64-leaf-tier2 requires --lib with --out-obj (or --link-shared/--link-staticlib)")
	} else if (alTruthy(alGet(opts, "win64-leaf-tier2")) && (!(alEqual(tgt, "x86-64-pc-windows-msvc")))) {
		return alCons("cli", alCat("--win64-leaf-tier2 is only supported on x86-64-pc-windows-msvc --lib; got ", tgt))
	} else if (alTruthy(alGet(opts, "win64-leaf-tier2")) && alTruthy(alGet(opts, "freestanding"))) {
		return alCons("cli", "--win64-leaf-tier2 cannot be combined with --freestanding")
	} else if ((!(alGet(opts, "emit-header") == nil)) && (!alTruthy(xacObjModeP(opts)))) {
		return alCons("cli", "--emit-header requires --out-obj, --link-exe, --link-shared, or --link-staticlib")
	} else if (alTruthy(alGet(opts, "strict-c-abi")) && (!alTruthy(xacObjModeP(opts)))) {
		return alCons("cli", "--strict-c-abi requires --out-obj, --link-exe, --link-shared, or --link-staticlib")
	} else if (((!(alGet(opts, "link-libs-rev") == nil)) || (!(alGet(opts, "link-dirs-rev") == nil))) &&
		(alGet(opts, "link-exe") == nil) &&
		(alGet(opts, "link-shared") == nil)) {
		return alCons("cli", "--link-lib and --link-dir require --link-exe or --link-shared")
	} else if ((!(alGet(opts, "run") == nil)) &&
		((!(alGet(opts, "out-obj") == nil)) ||
			(!(alGet(opts, "link-shared") == nil)) ||
			(!(alGet(opts, "link-staticlib") == nil)) ||
			alTruthy(alGet(opts, "lib")))) {
		return alCons("cli", "--run cannot be combined with --out-obj, --lib, --link-shared, or --link-staticlib")
	} else if (((!(alGet(opts, "xao-cache") == nil)) || alTruthy(alGet(opts, "auto-xao"))) &&
		(alTruthy(xacObjModeP(opts)) || (!alTruthy(xacXaoTargetP(opts))))) {
		return alCons("compile", "--xao-cache/--auto-xao supports Linux ELF64, Apple Silicon (darwin/ios/ios-sim), and Windows x64 COFF targets (without --out-obj/--link-*/--lib)")
	} else if (((!(alGet(opts, "xao-cache") == nil)) || alTruthy(alGet(opts, "auto-xao"))) &&
		(!alTruthy(xacElfExeTargetP(opts))) &&
		(!(alGet(opts, "gc-size") == nil))) {
		return alCons("compile", "--gc-size cannot be combined with --xao-cache/--auto-xao on Apple Silicon or Windows targets")
	} else if ((!alTruthy(xacElfExeTargetP(opts))) &&
		(ncFlag == nil) &&
		(!alTruthy(xacObjModeP(opts))) &&
		(!(((!(alGet(opts, "xao-cache") == nil)) || alTruthy(alGet(opts, "auto-xao"))) &&
			alTruthy(xacXaoTargetP(opts)))) &&
		((!(alGet(opts, "file") == nil)) || (!(alGet(opts, "manifest") == nil)))) {
		return alCons("compile", alCat("--out-elf is not supported on ", tgt, " (", xacObjOnlyHint(opts), ")"))
	} else {
		return nil
	}
}

// Apply ALIEN_A64_LSE=1|0 only for AArch64 compile invocations after non-compile mode conflict checks pass.
// local
// !caps: (!fs-ro !exec !try)
func xacApplyLseEnv(opts XacOpts) XacOpts {
	if ((alGet(opts, "a64-lse") == nil) &&
		(xacActiveNonCompileFlag(opts) == nil) &&
		(!(alTruthy(alGet(opts, "check-only")))) &&
		(!(alTruthy(alGet(opts, "assemble")))) &&
		(!(alTruthy(alGet(opts, "help")))) &&
		(!alTruthy(xacFreestandingTargetP(opts))) &&
		alTruthy(xacAnyA64TargetP(opts))) {
		lseEnv := xacGetenv("ALIEN_A64_LSE")
		if alEqual(lseEnv, "1") {
			return alNarrow[XacOpts](alPut(opts, "a64-lse", "on"))
		} else if alEqual(lseEnv, "0") {
			return alNarrow[XacOpts](alPut(opts, "a64-lse", "off"))
		} else {
			return opts
		}
	} else {
		return opts
	}
}

// Exported standalone xa_cli entrypoint: handle internal daemon RPC worker, parse/validate args, snapshot streams, and dispatch.
// !caps: (!io !fs !net !exec !try)
func xaCliMain() int64 {
	t0 := sysTimeNs()
	argv := sysArgv()
	argv0 := alListHeadOr(argv, "")
	args := func() any { if (argv == nil) { return nil }; return alTail(argv) }()
	selfDir := argv0
	if alEqual(alHead(args), "--internal-daemon-rpc") {
		ms := xacParseUint(nth(2, args))
		if ((!(alHead(alTail(args)) == nil)) && alTruthy(ms) && (ms >= 1) && (ms <= 60000)) {
			return xacUxRpcWorker(
				alHead(alTail(args)),
				ms,
				alEqual(alListHeadOr(alTail(alTail(alTail(args))), nil), "pipe"),
			)
		} else {
			return 1
		}
	} else if (args == nil) {
		return xacErr("no arguments given (use --help for usage)")
	} else {
		return xacLetOkWith(
			e(func() any { if alTruthy(xacListContainsP(args, "--json")) { return xacEmitJsonErr("cli", e, 1, t0) }; return xacErr(e) }()),
			(opts0(xacHostDarwinResult(xacParseArgsLoop(args, xacDefaultOpts()))))(_args(xacValidateArgs(alGet(opts0, "args")))),
			func() any {
				sourceOutputErr := xacSourceOutputConflictErr(opts0)
				irErr := xacVerifyIrConflictErr(opts0)
				preErr := func() any {
					if alTruthy(alGet(opts0, "help")) {
						return nil
					} else if (alTruthy(alGet(opts0, "lean")) && alTruthy(alGet(opts0, "alien-s"))) {
						return xacLeanAlienSPreErr(opts0)
					} else if (alTruthy(xacFreestandingTargetP(opts0)) && alTruthy(alGet(opts0, "lean"))) {
						return alCons("lean", alCat("--lean on freestanding target ", alGet(opts0, "target"), " requires --alien-s"))
					} else if alTruthy(xacFreestandingTargetP(opts0)) {
						return xacFsPreErr(opts0)
					} else if (!(xacHostedFsFlagErr(opts0) == nil)) {
						return xacHostedFsFlagErr(opts0)
					} else if (alTruthy(alGet(opts0, "strict-types")) && alTruthy(alGet(opts0, "no-typecheck"))) {
						return alCons("cli", "--strict-types cannot be combined with --no-typecheck")
					} else if alTruthy(sourceOutputErr) {
						return alCons("cli", sourceOutputErr)
					} else if alTruthy(irErr) {
						return irErr
					} else if (!(xacCheckOnlyConflictErr(opts0) == nil)) {
						return alCons("cli", xacCheckOnlyConflictErr(opts0))
					} else if (alTruthy(alGet(opts0, "native")) &&
						(alGet(opts0, "verify") == nil) &&
						(alGet(opts0, "verify-native") == nil)) {
						return alCons("cli", "--native is only valid with --verify (use --verify --native or --verify-native)")
					} else if (alTruthy(alGet(opts0, "verify-native")) ||
						(alTruthy(alGet(opts0, "verify")) && alTruthy(alGet(opts0, "native")))) {
						ce := xacVerifyNativeConflictErr(opts0)
						if (ce == nil) {
							return nil
						} else {
							return alCons("verify-native", ce)
						}
					} else if (!(xacStrictTypesConflictErr(opts0) == nil)) {
						return xacStrictTypesConflictErr(opts0)
					} else if (!(xacAcrConflictErr(opts0) == nil)) {
						return xacAcrConflictErr(opts0)
					} else if (!(xacDebugInfoModeErr(opts0) == nil)) {
						return xacDebugInfoModeErr(opts0)
					} else if (!(xacO0ModeErr(opts0) == nil)) {
						return xacO0ModeErr(opts0)
					} else if (!(xacDaemonFlagsConflictErr(opts0) == nil)) {
						return xacDaemonFlagsConflictErr(opts0)
					} else if (!(xacNoTypecheckConflictErr(opts0) == nil)) {
						return xacNoTypecheckConflictErr(opts0)
					} else if (!(xacFmtOnlyOptErr(opts0) == nil)) {
						return alCons("cli", xacFmtOnlyOptErr(opts0))
					} else if (!(xacModeOnlyOptErr(opts0) == nil)) {
						return alCons("cli", xacModeOnlyOptErr(opts0))
					} else if alTruthy(alGet(opts0, "fmt")) {
						ce := xacFmtConflictErr(opts0)
						if (ce == nil) {
							return nil
						} else {
							return alCons("fmt", ce)
						}
					} else if alTruthy(alGet(opts0, "expand-macros")) {
						ce := xacExpandMacrosConflictErr(opts0)
						if (ce == nil) {
							return nil
						} else {
							return alCons("expand-macros", ce)
						}
					} else if (alTruthy(alGet(opts0, "emit-air")) || alTruthy(alGet(opts0, "emit-air-l"))) {
						ce := xacEmitAirConflictErr(opts0)
						if (ce == nil) {
							return nil
						} else {
							return alCons(func() any { if alTruthy(alGet(opts0, "emit-air-l")) { return "emit-air-l" }; return "emit-air" }(), ce)
						}
					} else if (!(xacMtConflictErr(opts0) == nil)) {
						return xacMtConflictErr(opts0)
					} else {
						return nil
					}
				}()
				if (!(preErr == nil)) {
					return xacErrOpts(opts0, alHead(preErr), alTail(preErr), 1, t0)
				} else {
					opts1 := xacApplyLseEnv(opts0)
					mres := xacMatKeys(
						func() any { if alTruthy(alGet(opts1, "fmt-in-place")) { return []any{"file-arg", "aln-file-arg", "jit-aln"} }; return []any{"file", "file-arg", "aln-file-arg", "jit-aln"} }(),
						opts1,
						nil,
					)
					if (alHead(mres) == nil) {
						rc := xacErrOpts(opts1, "cli", alHead(alTail(mres)), 1, t0)
						xacRmTempDir(alTail(alTail(mres)))
						return rc
					} else {
						mp := alTail(mres)
						rc := xacDispatchSt(alAt(mp, 0), selfDir, t0, alAt(mp, 2))
						xacRmTempDir(alAt(mp, 1))
						return rc
					}
				}
			}(),
		)
	}
}

