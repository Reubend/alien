// [Alien pure view (go) | 182 fns, 0 structs | 0 effectful]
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
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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
func alTail(x any) any { return x.(AlPair).Tail }
func alList(xs ...any) []any { return xs }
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
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alValues(xs ...any) []any { return xs }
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

// `(arch version)` of a MIR dump root: the `-v1` roots `xa-air-mir-dump` / `xa-air-a64-mir-dump` and their versioned
// `-v2` successors (whose entries carry a mandatory 7th evidence element), nil for any other head.
func xavMirDumpRootInfo(root any) any {
	id := xavAirId(root)
	if alEqual(id, "xa-air-mir-dump") {
		return []any{"x64", 1}
	} else if alEqual(id, "xa-air-mir-dump-v2") {
		return []any{"x64", 2}
	} else if alEqual(id, "xa-air-a64-mir-dump") {
		return []any{"a64", 1}
	} else if alEqual(id, "xa-air-a64-mir-dump-v2") {
		return []any{"a64", 2}
	} else {
		return nil
	}
}

// True for a function entry's evidence element `(ev 1 SECTION ...)` (Section 5.5 of the W13 design).
func xavMirEvElemP(x any) bool {
	return (pairp(x) &&
		(xavListLen(x) >= 2) &&
		alEqual(xavAirId(alHead(x)), "ev") &&
		alEqual(nth(1, x), 1))
}

// MIR function entry without its evidence element: a 7-element entry ending in `(ev ...)` keeps its first six
// elements (models that do not read the evidence see a `-v1` entry); any other entry is returned unchanged.
func xavMirDumpStripEv(fe any) any {
	if (pairp(fe) && (xavListLen(fe) == 7) && alTruthy(xavMirEvElemP(nth(6, fe)))) {
		return []any{nth(0, fe), nth(1, fe), nth(2, fe), nth(3, fe), nth(4, fe), nth(5, fe)}
	} else {
		return fe
	}
}

// Every entry of a MIR function list with its evidence element stripped (xav-mir-dump-strip-ev); a dotted or empty
// list is returned as is so the callers' shape checks still see it.
func xavMirDumpStripEvFns(fents any) any {
	if (pairp(fents) && (xavListLen(fents) >= 0)) {
		return xavMirDumpStripEvLoop(fents, nil)
	} else {
		return fents
	}
}

// Tail loop of xav-mir-dump-strip-ev-fns over a proper entry list.
// local
func xavMirDumpStripEvLoop(fents any, acc any) any {
	if pairp(fents) {
		return xavMirDumpStripEvLoop(alTail(fents), alCons(xavMirDumpStripEv(alHead(fents)), acc))
	} else {
		return reverse(acc)
	}
}

// First diagnostic for an entry of a `-v2` dump (`version` 2) that lacks the evidence element, or nil; `-v1` dumps
// carry none and always pass.
func xavMirDumpEvErr(version any, fents any) *string {
	if (!(alEqual(version, 2))) {
		return nil
	} else if (!pairp(fents)) {
		return nil
	} else if (!(pairp(alHead(fents)) &&
		(xavListLen(alHead(fents)) == 7) &&
		alTruthy(xavMirEvElemP(nth(6, alHead(fents)))))) {
		return alCat("-v2 MIR dump entry lacks its (ev 1 ...) evidence element: ", func() any { if (pairp(alHead(fents)) && stringp(alHead(alHead(fents)))) { return alHead(alHead(fents)) }; return "?" }())
	} else {
		return xavMirDumpEvErr(version, alTail(fents))
	}
}

// `(arch version)` (xav-mir-dump-root-info) of dump form `form` when its root is a `-v1` or `-v2` root of `arch`
// ("x64" or "a64"), else nil.
func xavMirDumpRootOf(form any, arch string) any {
	ri := func() any { if pairp(form) { return xavMirDumpRootInfo(alHead(form)) }; return nil }()
	if (pairp(ri) && alEqual(alHead(ri), arch)) {
		return ri
	} else {
		return nil
	}
}

// Constrain the root to five elements, except for the x86-64 v2 linked-image extension. Readers must bind it or reject.
func xavMirDumpLenOkP(ri any, form any) bool {
	n := xavListLen(form)
	return ((n == 5) || (pairp(ri) && alEqual(alHead(ri), "x64") && alEqual(nth(1, ri), 2) && (n == 6)))
}

// `-v2` evidence diagnostic (xav-mir-dump-ev-err) of a dump form whose root names `arch`, or nil.
func xavMirDumpFormEvErr(form any, arch string) *string {
	ri := xavMirDumpRootOf(form, arch)
	if pairp(ri) {
		return xavMirDumpEvErr(nth(1, ri), nth(4, form))
	} else {
		panic("non-exhaustive")
	}
}

// True when label `lbl` lies in a namespace the runtime, its M4b trampolines or the assembler define labels in (besides
// `rt_*`, which xav-check-inst-bounds refuses): `_start` and every `_`-prefixed name, `xa_*`, `m4b_*`, `acr_*`, the
// trampoline dot-labels `.Lm4b_*`, `.Lrt_*` and `.Lxa_*`, the C `main` wrapper and JIT veneer labels `.Lx64_*`
// and `.Ljit_*`, and the backend's switch-lowering labels `.Lswd_*` / `.Lswdr_*` (the ACR pass recognizes a dispatch
// by them) and legacy case tables `.Lctbl_*` (a local code label table, xav-amir-code-ref-p). The direct ELF assembler
// resolves every label through one table for the whole program, where a later definition overwrites an earlier one
// (xa-lbl-put), so a dump may define none of them: its block could take over a runtime label (the entry point, an
// internal jump of rt_unwind_return) or its own jumps could land in the runtime.
// local
func xavAmirRtReservedLblP(lbl any) bool {
	return (stringp(lbl) &&
		(alTruthy(xavStrStartsWithP(lbl, "_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xa_")) ||
			alTruthy(xavStrStartsWithP(lbl, "m4b_")) ||
			alTruthy(xavStrStartsWithP(lbl, "acr_")) ||
			alTruthy(xavStrStartsWithP(lbl, ".Lm4b_")) ||
			alTruthy(xavStrStartsWithP(lbl, ".Lrt_")) ||
			alTruthy(xavStrStartsWithP(lbl, ".Lxa_")) ||
			alTruthy(xavStrStartsWithP(lbl, ".Lx64_")) ||
			alTruthy(xavStrStartsWithP(lbl, ".Ljit_")) ||
			alTruthy(xavStrStartsWithP(lbl, ".Lswd_")) ||
			alTruthy(xavStrStartsWithP(lbl, ".Lswdr_")) ||
			alTruthy(xavStrStartsWithP(lbl, ".Lctbl_"))))
}

// True when a dump may define the string label `lbl` in .text: function entries (`xfn_*`, `xfn:*`, bare or behind an
// XAO object prefix, xav-amir-user-ns-p) are admitted only as a function's first label (`entry-p`); later labels must
// be jump-table arm/default labels (`xjta_*`, `xjtd_*`), local `.L*` labels outside the runtime's dot namespaces
// (xav-amir-rt-reserved-lbl-p) without `#`, or numeric block labels. Disallowing mid-function `xfn_*` / `xfn:*`
// definitions prevents another unit from entering mid-body via `lea-rip` + `jmp-r` past entry guards.
// local
func xavAmirTextLblOkP(lbl any, entryP bool) bool {
	return (stringp(lbl) &&
		((alTruthy(entryP) &&
				(alTruthy(xavAmirUserNsP(lbl, "xfn_")) || alTruthy(xavAmirUserNsP(lbl, "xfn:")))) ||
			alTruthy(xavStrStartsWithP(lbl, "xjta_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xjtd_")) ||
			(alTruthy(xavStrStartsWithP(lbl, ".L")) && (!(alTruthy(xavStrContainsP(lbl, "#")))))))
}

// True when `lbl` names an 8-byte .data slot the AIR backend loads a tagged Alien value from with `mov-rrip` (op 16):
// the `t` symbol and empty-string singletons and the program's interned symbol, bigint and quoted-constant slots,
// also behind an XAO object prefix (xav-rrip-nonfx-lbl-p, by exact namespace), never a code label of the dump, a C-ABI
// or M4b trampoline entry (`alien_*`, `main`, xav-amir-rt-tramp-code-lbl-p) nor a label of a runtime-reserved
// namespace dressed up as one (`rt_*`, `_*`, `xa_*`, `m4b_*`, `acr_*`, dot-labels).
// local
func xavAmirRripValLblP(lbl any, codeLbls XaiStrSet) bool {
	return (stringp(lbl) &&
		alTruthy(xavRripNonfxLblP(lbl)) &&
		(!((!(codeLbls == nil)) && alHas(codeLbls, lbl))) &&
		(alEqual(lbl, "rt_val_t") ||
			alEqual(lbl, "rt_val_empty_str") ||
			(!(alTruthy(xavStrStartsWithP(lbl, "rt_")) ||
				alTruthy(xavAmirRtReservedLblP(lbl)) ||
				alTruthy(xavAmirRtTrampCodeLblP(lbl)) ||
				alTruthy(xavStrStartsWithP(lbl, "."))))))
}

// True when `lbl` names a raw data word user MIR may read rip-relative (op 16, value kind raw): the CPU feature flags
// the backend tests before AVX2/FMA and FSGSBASE paths, and the profiling counters `xpc_<fid>_c` / `xpc_<fid>_t`, which
// are also the only labels mov-ripr (op 17) may write.
// local
func xavAmirRripRawLblP(lbl any, codeLbls XaiStrSet) bool {
	return (stringp(lbl) &&
		(!((!(codeLbls == nil)) && alHas(codeLbls, lbl))) &&
		(alEqual(lbl, "rt_has_avx2_fma") ||
			alEqual(lbl, "rt_has_f16c") ||
			alEqual(lbl, "rt_has_sse41") ||
			alEqual(lbl, "rt_has_avx512vl_dq") ||
			alEqual(lbl, "rt_has_fsgsbase") ||
			alEqual(lbl, "rt_hash_seed") ||
			alTruthy(xavStrStartsWithP(lbl, "xpc_"))))
}

// True when label `lbl` names code of the M4b trampolines entered only by the runtime itself (`_start`, the `m4b_*`
// helpers, `xa_init_program` and the static-quote fixups `xa_qs_*`) or a C-ABI entry the backend wraps around the
// program (`main` and the `--lib` exports `alien_*`), whose address unprivileged MIR may not take.
// local
func xavAmirRtTrampCodeLblP(lbl any) bool {
	return (stringp(lbl) &&
		(alTruthy(xavStrStartsWithP(lbl, "_")) ||
			alTruthy(xavStrStartsWithP(lbl, "m4b_")) ||
			alEqual(lbl, "xa_init_program") ||
			alTruthy(xavStrStartsWithP(lbl, "xa_qs_")) ||
			alEqual(lbl, "main") ||
			alTruthy(xavStrStartsWithP(lbl, "alien_"))))
}

// Internal runtime unwind, barrier, catch-hook, thread-start, context-switch and return-guard labels unprivileged MIR
// may never branch to, call, or address: each runs on a frame, register or thread layout only the runtime sets up
// (rt_try_catch / rt_sb_catch and the actor catch hooks rt_w2p_actor_catch / rt_acr_actor_catch reload the xa-try,
// sandbox or actor unwind state; rt_m4b_ur_arena_r15 is rt_unwind_return's arena step on the record in r9; the thread,
// worker and pool-job entries (`rt_*_entry`, `rt_*_main`, `rt_*_job`), the OS-thread and GC loops (`rt_*_loop`:
// rt_acr_node_conn_loop, rt_w2p_tcp_accept_loop, rt_w1s_gc_scan_minor_loop, ...) and the ACR worker routines
// (`rt_*_worker`: rt_acr_par_fut_worker, rt_acr_dio_spawn_worker, rt_acr_signal_worker, ...) expect a fresh stack,
// start descriptor or worker record; the ACR green-thread switch `rt_acr_ctx_*` and every `rt_lib_*` routine of the
// `--lib` C ABI (rt_lib_enter, rt_lib_run_init_on_tc, ...) load rsp/rbp/rip from memory, write the GS base or call a
// code pointer they are handed; the ACR thread-context and descriptor lifecycle wipes, frees, parks or finishes the
// context it is handed (rt_acr_clear_tc and rt_acr_clear_desc `rep stosq` at rdi, rt_acr_scrub_tc /
// rt_acr_scrub_qwords, every `rt_acr_tc_*` and `rt_acr_desc_*` routine, rt_acr_init_tc, the parks `rt_acr_park_*`
// and rt_acr_reactor_wait_park, rt_acr_actor_finish, rt_acr_finish_handoff, and the raw remap wrappers
// rt_acr_sys_mremap / rt_acr_madvise); the Tier-1 JIT installers (every `rt_w2s_jit_*` routine, such as
// rt_w2s_jit_cli_exec and rt_w2s_jit_cli_cleanup, rt_w2s_install_jit, rt_w2s_unpack_chunks and
// rt_w2s_cleanup_jit_chain) write and map code; rt_init_main_tc / rt_init_main_stk / rt_pal_init_fsgsbase set up the
// thread context), and every runtime-internal sublabel (an `rt_*` label with a dot, such as
// `rt_acr_ctx_switch.gs_done`). Audited by name against src/xa_acr*.aln and src/xa_air_rt*.aln.
// local
func xavAmirInternalUnwindP(lbl any) bool {
	if (!(stringp(lbl) && (alLen(lbl) >= 6) && alTruthy(stringEqAt(lbl, 0, "rt_")))) {
		return nil
	} else {
		return (alTruthy(func() any {
				__xar_case_k := alAt(lbl, 3)
				switch __xar_case_k {
				case 97:
					return alOr(
						stringEqAt(lbl, 0, "rt_acr_ctx_"),
						func() any {
							return alOr(
								stringEqAt(lbl, 0, "rt_acr_tc_"),
								func() any {
									return alOr(
										stringEqAt(lbl, 0, "rt_acr_desc_"),
										func() any {
											return alOr(
												stringEqAt(lbl, 0, "rt_acr_scrub_"),
												func() any {
													return alOr(
														stringEqAt(lbl, 0, "rt_acr_park_"),
														func() any {
															return (alEqual(lbl, "rt_acr_actor_catch") ||
																alEqual(lbl, "rt_acr_clear_tc") ||
																alEqual(lbl, "rt_acr_clear_desc") ||
																alEqual(lbl, "rt_acr_init_tc") ||
																alEqual(lbl, "rt_acr_reactor_wait_park") ||
																alEqual(lbl, "rt_acr_actor_finish") ||
																alEqual(lbl, "rt_acr_finish_handoff") ||
																alEqual(lbl, "rt_acr_sys_mremap") ||
																alEqual(lbl, "rt_acr_madvise"))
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
				case 99:
					return alEqual(lbl, "rt_catch_barrier")
				case 105:
					return (alEqual(lbl, "rt_init_main_tc") || alEqual(lbl, "rt_init_main_stk"))
				case 108:
					return stringEqAt(lbl, 0, "rt_lib_")
				case 109:
					return alEqual(lbl, "rt_m4b_ur_arena_r15")
				case 112:
					return (alEqual(lbl, "rt_pal_pthread_trampoline") ||
						alEqual(lbl, "rt_pal_pthread_trampoline_prep") ||
						alEqual(lbl, "rt_pal_pthread_trampoline_fini") ||
						alEqual(lbl, "rt_pal_init_fsgsbase"))
				case 115:
					return (alEqual(lbl, "rt_sb_longjmp") || alEqual(lbl, "rt_sb_catch"))
				case 116:
					return (alEqual(lbl, "rt_try_catch") ||
						alEqual(lbl, "rt_tail_guard_ret") ||
						alEqual(lbl, "rt_thr_pthread_start"))
				case 119:
					return alOr(
						stringEqAt(lbl, 0, "rt_w2s_jit_"),
						func() any {
							return (alEqual(lbl, "rt_w2p_actor_catch") ||
								alEqual(lbl, "rt_w2s_install_jit") ||
								alEqual(lbl, "rt_w2s_unpack_chunks") ||
								alEqual(lbl, "rt_w2s_cleanup_jit_chain"))
						},
					)
				default:
					return nil
				}
			}()) ||
			alTruthy(xavStrContainsP(lbl, ".")) ||
			alTruthy(xavStrEndsWithP(lbl, "_entry")) ||
			alTruthy(xavStrEndsWithP(lbl, "_main")) ||
			alTruthy(xavStrEndsWithP(lbl, "_job")) ||
			alTruthy(xavStrEndsWithP(lbl, "_loop")) ||
			alTruthy(xavStrEndsWithP(lbl, "_worker")))
	}
}

// Labels whose address unprivileged MIR may never materialize via `lea-rip` (op 15) or a quad-label data word (op 47):
// non-returning trap/unwind trampolines (including `rt_unwind_return`, `rt_bad_ret`, `rt_b_error`, `rt_err_*`,
// `rt_sb_do_longjmp`), internal unwind/barrier/catch-hook/thread-start/return-guard labels, the trampolines that
// transfer to a code address passed in a register (xav-amir-tramp-target-reg, so no indirect call bypasses that
// register's check), M4b trampoline code only the runtime enters (xav-amir-rt-tramp-code-lbl-p), and non-local
// dot-labels (e.g. `.Lm4b_ur_noar` inside `rt_unwind_return`).
// local
func xavAmirForbidLripP[V any](lbl any, localLbls map[string]V) bool {
	if alTruthy(xavTrapLabelP(lbl)) {
		return true
	} else if alTruthy(xavAmirInternalUnwindP(lbl)) {
		return true
	} else if (!stringp(lbl)) {
		return nil
	} else if (alEqual(lbl, "rt_tail_guard") ||
		alEqual(lbl, "rt_tail_guard_chk") ||
		alEqual(lbl, "rt_x64_wr_slow")) {
		return true
	} else if alTruthy(xavAmirRtTrampCodeLblP(lbl)) {
		return true
	} else if (xavAmirTrampTargetReg(lbl) >= 0) {
		return true
	} else if (alTruthy(xavStrStartsWithP(lbl, ".")) && (!(alHas(localLbls, xavLblKey(lbl))))) {
		return true
	} else {
		return nil
	}
}

// True when `lbl` is a code label some function of the dump defines in its instruction stream (code-lbls) that is
// neither a function entry nor defined in the current function (local-lbls): the inside of another function, which
// no rip-relative reference may name (its blocks are verified only in that function's own states).
// local
func xavAmirForeignCodeLblP[V any](lbl any, localLbls map[string]V, fnEntries XaiStrSet, codeLbls XaiStrSet) bool {
	return ((stringp(lbl) || numberp(lbl)) &&
		alTruthy(func() any {
			k := xavLblKey(lbl)
			return (alHas(codeLbls, k) && (!(alHas(fnEntries, k))) && (!(alHas(localLbls, k))))
		}()))
}

// True when byte `c` is an ASCII letter or digit, the bytes of an XAO object prefix (xav-amir-objpfx-len).
// local
func xavAmirAlnumByteP(c int64) bool {
	return (((c >= 48) && (c <= 57)) || ((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)))
}

// Index of the first byte of `s` at or after `i` (below `n`) that is no ASCII letter or digit, or `n`.
// local
func xavAmirAlnumEnd(s string, i int64, n int64) int64 {
	if ((i < n) && alTruthy(xavAmirAlnumByteP(alAt(s, i)))) {
		return xavAmirAlnumEnd(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Index of the first byte of `s` at or after `i` (below `n`) that is no ASCII digit, or `n`.
// local
func xavAmirDigitEnd(s string, i int64, n int64) int64 {
	if ((i < n) && (alAt(s, i) >= 48) && (alAt(s, i) <= 57)) {
		return xavAmirDigitEnd(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Index past the `_`-ended all-digit groups of `s` from `i` (below `n`): the `<idx>_` suffix the linker appends to an
// object prefix whose hash another unit already took (`o<hash>_<idx>_`).
// local
func xavAmirDigitGroupsEnd(s string, i int64, n int64) int64 {
	e := xavAmirDigitEnd(s, i, n)
	if ((e > i) && (e < n) && (alAt(s, e) == 95)) {
		return xavAmirDigitGroupsEnd(s, alWrap((e + 1)), n)
	} else {
		return i
	}
}

// Length of the XAO object prefix label `lbl` starts with, or 0 when it has none: xa-obj-sym, xa-fn-lbl-of and
// xa-clo-lbl-of spell a unit's labels `<prefix><ns><rest>` with an object prefix of letters and digits ended by `_`,
// behind at most one leading `_` and followed by any `_`-ended all-digit groups (`std_`, `o<hash>_`, `o<hash>_2_`,
// `_rt_`). A prefix never holds the `:` that ends a function namespace (`xfn:<name>`, `xclo:<name>`), never starts
// with `x` (a namespace of its own: `xfn_<id>`, `xclo_lam_*`) and is never the C export namespace `alien_`, whose rest
// is a user function name.
// local
func xavAmirObjpfxLen(lbl string) int64 {
	n := alLen(lbl)
	s := func() any { if ((n > 0) && (alAt(lbl, 0) == 95)) { return 1 }; return 0 }()
	e := xavAmirAlnumEnd(lbl, s, n)
	if ((e > s) &&
		(e < n) &&
		(alAt(lbl, e) == 95) &&
		(!(alAt(lbl, s) == 120)) &&
		(!((alWrap((e - s)) == 5) && alTruthy(stringEqAt(lbl, s, "alien"))))) {
		return xavAmirDigitGroupsEnd(lbl, alWrap((e + 1)), n)
	} else {
		return 0
	}
}

// True when label `lbl` lies in the user namespace `ns` (`xstr_`, `xfn_`, `xfn:`, ...): `ns` starts the label, bare or
// right behind its XAO object prefix (xav-amir-objpfx-len). A namespace spelled anywhere else, inside a user function
// name (`xclo:foo_xfn_1`, `xfn:foo_xsym_1`, `alien_xq_1`) or after another namespace (`xfn_foo_xbig_1`), never counts,
// so a label lies in one namespace at most.
// local
func xavAmirUserNsP(lbl string, ns string) bool {
	return stringEqAt(lbl, xavAmirObjpfxLen(lbl), ns)
}

// True when label `lbl` names a static data object the AIR backend materializes with lea-rip only to tag it at once: a
// string or byte vector `xstr_*` / `xbx_*` (the raw `xbx_dr_*` bytes included, which are never tagged), a closure
// `xclo_*` / `xclo:*` (by exact namespace, xav-amir-user-ns-p, so the closure `xclo:foo_xfn_1` of a function named
// `foo_xfn_1` is one) or a static builtin closure `rt_clo_*` (but the code routines rt_clo_name and
// rt_clo_name_in_table), never a code label of the dump, a function entry name or another runtime-reserved label. Its
// raw address counts as a local code label (fpm key 36, xav-amir-llbl-step) until its static-object tag
// (xav-static-data-tag-p) makes it a value, so no call, jump, trampoline, store, delivery or catch handler takes it
// as code and every word read through it is marked too (data bytes are never code).
// local
func xavAmirStaticObjLblP(lbl any, codeLbls XaiStrSet) bool {
	return (stringp(lbl) &&
		(!((!(codeLbls == nil)) && alHas(codeLbls, xavLblKey(lbl)))) &&
		(!(alTruthy(xavAmirUserNsP(lbl, "xfn_")))) &&
		(!(alTruthy(xavAmirUserNsP(lbl, "xfn:")))) &&
		((alTruthy(xavStrStartsWithP(lbl, "rt_clo_")) &&
				(!(alEqual(lbl, "rt_clo_name"))) &&
				(!(alEqual(lbl, "rt_clo_name_in_table")))) ||
			((!(alTruthy(xavStrStartsWithP(lbl, "rt_")))) &&
				(!(alTruthy(xavStrStartsWithP(lbl, ".")))) &&
				(!alTruthy(xavAmirRtReservedLblP(lbl))) &&
				(alTruthy(xavAmirUserNsP(lbl, "xstr_")) ||
					alTruthy(xavAmirUserNsP(lbl, "xbx_")) ||
					alTruthy(xavAmirUserNsP(lbl, "xclo_")) ||
					alTruthy(xavAmirUserNsP(lbl, "xclo:"))))))
}

// True when lea-rip (op 15) may materialize label `lbl`, the classes AIR MIR takes the address of: a label of the
// current function (local-lbls: a catch handler, jump-table arm or the own entry), a function entry of the dump or, by
// name, an externally callable entry of another unit (xav-env-ext-call-p: `xfn:*`, `<pfx>xfn:*`, non-lambda
// `<pfx>xfn_*`; never bare `xfn_*` or any `xfn_lam_*`), a jump table (`xjtbl_*`), a static data object
// (xav-amir-static-obj-lbl-p) and the two dispatchers a ret-guarded `tailcall.rt` hands rt_tail_guard in r11
// (rt_b_apply, rt_b_funcall). Never any other runtime routine or data word (`rt_sa_main_tc`, `rt_val_t`,
// `rt_has_fsgsbase`, `rt_b_cons`, ...), a value slot or counter (`xsym_*`, `xq_*`, `xpc_*`), a runtime-reserved
// namespace (`acr_*`, `xa_*`, `m4b_*`, `_*`, dot-labels) or a numeric label the current function does not define.
// local
func xavAmirLripLblOkP[V any](lbl any, localLbls map[string]V, fnEntries XaiStrSet, codeLbls XaiStrSet) bool {
	if (!(stringp(lbl) || numberp(lbl))) {
		return nil
	} else if alHas(localLbls, xavLblKey(lbl)) {
		return true
	} else if alHas(fnEntries, xavLblKey(lbl)) {
		return true
	} else if numberp(lbl) {
		return nil
	} else if (alEqual(lbl, "rt_b_apply") || alEqual(lbl, "rt_b_funcall")) {
		return true
	} else if alTruthy(xavAmirStaticObjLblP(lbl, codeLbls)) {
		return true
	} else if (alTruthy(xavStrStartsWithP(lbl, "rt_")) ||
		alTruthy(xavStrStartsWithP(lbl, ".")) ||
		alTruthy(xavAmirRtReservedLblP(lbl))) {
		return nil
	} else {
		return (alTruthy(xavEnvExtCallP(lbl)) || alTruthy(xavAmirUserNsP(lbl, "xjtbl_")))
	}
}

// True when string `s` is an element of the string list `xs`.
// local
func xavAmirStrInP(s string, xs []any) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), s) {
		return true
	} else {
		return xavAmirStrInP(s, alTail(xs))
	}
}

// O(1) byte-dispatched membership test for the `rt_p*` runtime data globals (split out to stay compact).
// local
func xavAmirRtDataGlobalPP(lbl string) bool {
	return (alEqual(lbl, "rt_perm_lock") ||
		alEqual(lbl, "rt_perm_ptr") ||
		alEqual(lbl, "rt_perm_end") ||
		alEqual(lbl, "rt_perm_chunk_head") ||
		alEqual(lbl, "rt_pool_lock") ||
		alEqual(lbl, "rt_pool_inited") ||
		alEqual(lbl, "rt_pool_nworkers") ||
		alEqual(lbl, "rt_pool_wake_seq") ||
		alEqual(lbl, "rt_pool_stop") ||
		alEqual(lbl, "rt_pool_l0_lock") ||
		alEqual(lbl, "rt_pool_l0_job") ||
		alEqual(lbl, "rt_pool_l0_gen") ||
		alEqual(lbl, "rt_pool_l0_done") ||
		alEqual(lbl, "rt_pool_l0_scratch") ||
		alEqual(lbl, "rt_pool_l0_inline_job") ||
		alEqual(lbl, "rt_pool_l1_lock") ||
		alEqual(lbl, "rt_pool_l1_job") ||
		alEqual(lbl, "rt_pool_l1_done") ||
		alEqual(lbl, "rt_pool_l1_helpers") ||
		alEqual(lbl, "rt_pool_l1_inline_job") ||
		alEqual(lbl, "rt_pool_fut_lock") ||
		alEqual(lbl, "rt_pool_fut_ring") ||
		alEqual(lbl, "rt_pool_fut_head") ||
		alEqual(lbl, "rt_pool_fut_tail") ||
		alEqual(lbl, "rt_peer_lock") ||
		alEqual(lbl, "rt_peer_buckets") ||
		alEqual(lbl, "rt_proc_lock") ||
		alEqual(lbl, "rt_proc_generation") ||
		alEqual(lbl, "rt_proc_tab") ||
		alEqual(lbl, "rt_pal_futex_table"))
}

// O(1) byte-dispatched membership test for runtime .data/.bss globals outside the prefix families of xav-amir-rt-data-lbl-p.
// local
func xavAmirRtDataGlobalP(lbl string, c3 int64) bool {
	__xar_case_k := c3
	switch __xar_case_k {
	case 97:
		return (alEqual(lbl, "rt_arena_stack") ||
			alEqual(lbl, "rt_actor_lock") ||
			alEqual(lbl, "rt_actor_buckets"))
	case 99:
		return (alEqual(lbl, "rt_cli_call_args") ||
			alEqual(lbl, "rt_cli_argc") ||
			alEqual(lbl, "rt_cli_argv") ||
			alEqual(lbl, "rt_cli_envp") ||
			alEqual(lbl, "rt_const_roots_head") ||
			alEqual(lbl, "rt_const_frozen") ||
			alEqual(lbl, "rt_cpend_next") ||
			alEqual(lbl, "rt_conn_pend"))
	case 100:
		return (alEqual(lbl, "rt_dyn_roots_head") ||
			alEqual(lbl, "rt_dead_thr_lock") ||
			alEqual(lbl, "rt_dead_thr_head"))
	case 104:
		return (alEqual(lbl, "rt_hash_seed") || alEqual(lbl, "rt_hs_next") || alEqual(lbl, "rt_hs_slots"))
	case 106:
		return alEqual(lbl, "rt_jit_symtab")
	case 108:
		return (alEqual(lbl, "rt_listen_fd") || alEqual(lbl, "rt_listen_port"))
	case 109:
		return (alEqual(lbl, "rt_mut_roots_head") ||
			alEqual(lbl, "rt_main_stk_limit") ||
			alEqual(lbl, "rt_multicore_active") ||
			alEqual(lbl, "rt_mon_fl_lock") ||
			alEqual(lbl, "rt_mon_freelist") ||
			alEqual(lbl, "rt_msg_slab_lock") ||
			alEqual(lbl, "rt_msg_slab_head") ||
			alEqual(lbl, "rt_msg_slab_cnt") ||
			alEqual(lbl, "rt_mmap_tab") ||
			alEqual(lbl, "rt_media_hw_flags"))
	case 110:
		return (alEqual(lbl, "rt_node_id") ||
			alEqual(lbl, "rt_next_local_id") ||
			alEqual(lbl, "rt_nur_rsv_base") ||
			alEqual(lbl, "rt_nur_rsv_end"))
	case 112:
		return xavAmirRtDataGlobalPP(lbl)
	case 114:
		return (alEqual(lbl, "rt_rem_head") ||
			alEqual(lbl, "rt_remote_pend") ||
			alEqual(lbl, "rt_rl_stdin_poison"))
	case 115:
		return (alEqual(lbl, "rt_static_roots_start") ||
			alEqual(lbl, "rt_static_roots_end") ||
			alEqual(lbl, "rt_str_empty") ||
			alEqual(lbl, "rt_sym_lock") ||
			alEqual(lbl, "rt_sym_buckets") ||
			alEqual(lbl, "rt_semi_size") ||
			alEqual(lbl, "rt_shm_generation") ||
			alEqual(lbl, "rt_shm_tab"))
	case 116:
		return alEqual(lbl, "rt_tcp_conn_cnt")
	case 117:
		return (alEqual(lbl, "rt_user_cli_list") ||
			alEqual(lbl, "rt_ux_fd_lock") ||
			alEqual(lbl, "rt_ux_fd_generation") ||
			alEqual(lbl, "rt_unix_fd_tab") ||
			alEqual(lbl, "rt_uring_tab"))
	case 119:
		return alEqual(lbl, "rt_weak_swept")
	case 120:
		return (alEqual(lbl, "rt_xf_blk_lock") ||
			alEqual(lbl, "rt_xf_blk_head") ||
			alEqual(lbl, "rt_xf_blk_cnt"))
	default:
		return nil
	}
}

// True when label `lbl` names a runtime data word or static object rather than code, which no direct call or jump may
// target (its bytes are no instructions): the data tables `rt_d_*` (every `'data` declaration of the AIR runtime), the
// feature flags `rt_has_*`, the main thread-context saves `rt_sa_*`, the option words `rt_opt_*`, the static builtin
// closures `rt_clo_*` (but the code routines rt_clo_name and rt_clo_name_in_table) and `rt_acr_clo_*`, the value
// slots rt_val_t and rt_val_empty_str, and the runtime data globals. Audited by name against src/xa_air_rt*.aln,
// src/xa_acr_runtime.aln and src/xa_comp_mod*.aln.
// local
func xavAmirRtDataLblP(lbl any) bool {
	if (!(stringp(lbl) && (alLen(lbl) >= 5) && alTruthy(stringEqAt(lbl, 0, "rt_")))) {
		return nil
	} else {
		c3 := alAt(lbl, 3)
		return (alTruthy(func() any {
				__xar_case_k := c3
				switch __xar_case_k {
				case 97:
					return stringEqAt(lbl, 0, "rt_acr_clo_")
				case 99:
					return alAnd(
						stringEqAt(lbl, 0, "rt_clo_"),
						func() any {
							return ((!(alEqual(lbl, "rt_clo_name"))) && (!(alEqual(lbl, "rt_clo_name_in_table"))))
						},
					)
				case 100:
					return stringEqAt(lbl, 0, "rt_d_")
				case 104:
					return stringEqAt(lbl, 0, "rt_has_")
				case 111:
					return stringEqAt(lbl, 0, "rt_opt_")
				case 115:
					return stringEqAt(lbl, 0, "rt_sa_")
				case 118:
					return (alEqual(lbl, "rt_val_t") || alEqual(lbl, "rt_val_empty_str"))
				default:
					return nil
				}
			}()) ||
			alTruthy(xavAmirRtDataGlobalP(lbl, c3)))
	}
}

// True when x86-64 MIR opcode `op` is a D4a privileged ISA instruction (`in`/`out` 227..232, `rdmsr`/`wrmsr` 233..234, `hlt` 237).
// local
func xavAmirD4aPrivOpP(op int64) bool {
	return (((op >= 227) && (op <= 234)) || (op == 237))
}

// Scan one MIR instruction list `insts` for D4a privileged ISA opcodes (`227..234`, `237`) with zero helper calls.
// local
func xavAmirUnprivD4aInsts(insts any, fnName string, idx int64) *string {
	if (insts == nil) {
		return nil
	} else {
		ins := alHead(insts)
		if (pairp(ins) &&
			alTruthy(func() any {
				op := alHead(ins)
				return alAnd(fixnump(op), func() any { return ((op >= 227) && ((op <= 234) || (op == 237))) })
			}())) {
			return alCat(fnName, "@", alStr(idx), ": forbidden privileged ISA op in unprivileged AIR-bound MIR: ", alStr(alHead(ins)))
		} else {
			return xavAmirUnprivD4aInsts(alTail(insts), fnName, alWrap((idx + 1)))
		}
	}
}

// Reject any D4a privileged ISA opcode (`227..234`, `237`) across all MIR entries of an unprivileged AIR-bound dump.
func xavAmirCheckUnprivD4aFns(mirFns any) *string {
	if (mirFns == nil) {
		return nil
	} else {
		fe := alHead(mirFns)
		t4 := func() any {
			if (pairp(fe) &&
				pairp(alTail(fe)) &&
				pairp(alTail(alTail(fe))) &&
				pairp(alTail(alTail(alTail(fe))))) {
				return alTail(alTail(alTail(alTail(fe))))
			} else {
				return nil
			}
		}()
		e := func() any { if (pairp(t4) && pairp(alHead(t4))) { return xavAmirUnprivD4aInsts(alHead(t4), alStr(alHead(fe)), 0) }; return nil }()
		if (!(e == nil)) {
			return e
		} else {
			return xavAmirCheckUnprivD4aFns(alTail(mirFns))
		}
	}
}

// True when x86-64 bounds-option value `bopts` enables linked-image CPU-feature FMA/F16C opcodes (`t` or odd bitmask).
// local
func xavBoptsFpxP(bopts any) bool {
	return (alEq(bopts, true) || (alTruthy(fixnump(bopts)) && (!((bopts & 1) == 0))))
}

// True when x86-64 bounds-option value `bopts` enables the narrow Typed Alien-S `l.isa` matrix under `--strict-unpriv`.
// local
func xavBoptsPrivP(bopts any) bool {
	return (alTruthy(fixnump(bopts)) && (!((bopts & 2) == 0)))
}

// Validate D4a privileged & entropy x86-64 MIR opcodes `227..237` (rejecting privileged ops under `--strict-unpriv`
// unless `--allow-priv-isa` is also active).
// local
func xavAmirCheckD4aIsa(ins any, fnName string, idx int64, strictP bool, allowPriv bool, op int64, alen int64) *string {
	if ((op == 235) || (op == 236)) {
		if ((alen == 2) && alTruthy(xavRegOkP(xavI1(ins)))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid rdrand/rdseed operand in op ", alStr(op))
		}
	} else if (alTruthy(strictP) && (!alTruthy(allowPriv))) {
		return alCat(fnName, "@", alStr(idx), ": forbidden privileged ISA op under --strict-unpriv: ", alStr(op))
	} else if (!(alen == 1)) {
		return alCat(fnName, "@", alStr(idx), ": unexpected operands on 0-arg op ", alStr(op))
	} else {
		return nil
	}
}

// Validate 128-bit lane-selector AVX2 opcodes `257` (`vinserti128 y, y, x, 0|1`) and `258` (`vextracti128 x, y, 0|1`).
// local
func xavAmirCheckAvx2Lane(ins any, fnName string, idx int64, op int64, alen int64) *string {
	if (op == 257) {
		if ((alen == 5) &&
			alTruthy(xavRegOkP(xavI1(ins))) &&
			alTruthy(xavRegOkP(xavI2(ins))) &&
			alTruthy(xavRegOkP(xavI3(ins))) &&
			alTruthy(fixnump(xavI4(ins))) &&
			((xavI4(ins) == 0) || (xavI4(ins) == 1))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid vinserti128 operand in op 257")
		}
	} else if ((alen == 4) &&
		alTruthy(xavRegOkP(xavI1(ins))) &&
		alTruthy(xavRegOkP(xavI2(ins))) &&
		alTruthy(fixnump(xavI3(ins))) &&
		((xavI3(ins) == 0) || (xavI3(ins) == 1))) {
		return nil
	} else {
		return alCat(fnName, "@", alStr(idx), ": invalid vextracti128 operand in op 258")
	}
}

// Check structure and operand bounds for AIR-emitted x86-64 MIR via O(1) `case op` dispatch.
// Handles extended opcodes (AIR SIMD 164..176, FSGSBASE 177..178, paddb 179, movdqu-xrip 180, pcmpgtb 181, ror r64 183,
// minsd/maxsd 184..185, I/O fences 186, scale-1 SIB qword load/store 187/188, tzcnt 189, SIB qword read-modify-write 190, align32 191,
// SSE SIB movsd/movss 196/197, SIB vector moves 210/211, AVX2 int 249..260; rejects Win64
// probe 182); label ops route to `xav-amir-check-inst-labels`.
func xavAmirCheckInstBounds[V any](ins any, fnName string, idx int64, localLbls map[string]V, fnEntries XaiStrSet, codeLbls XaiStrSet, strictP bool, bopts any) any {
	if (!pairp(ins)) {
		return alCat(fnName, "@", alStr(idx), ": MIR instruction is not a list")
	} else {
		op := alHead(ins)
		alen := xavListLen(ins)
		if ((!numberp(op)) ||
			(op < 0) ||
			(op > 265) ||
			(op == 146) ||
			(op == 147) ||
			(op == 149) ||
			(op == 182)) {
			return alCat(fnName, "@", alStr(idx), ": MIR opcode out of range 0..265: ", alStr(op))
		} else {
			__xar_case_k := op
			switch __xar_case_k {
			case 0, 5, 6, 7, 8, 9, 15, 16, 17, 47, 180:
				return xavAmirCheckInstLabels(ins, fnName, idx, localLbls, fnEntries, codeLbls, strictP, op, alen)
			case 177, 178:
				if (!((alen == 2) && alTruthy(xavRegOkP(xavI1(ins))))) {
					return alCat(fnName, "@", alStr(idx), ": invalid FSGSBASE reg operand in op ", alStr(op))
				} else if (op == 177) {
					return alCat(fnName, "@", alStr(idx), ": forbidden rdgsbase: the GS base is the thread-context pointer")
				} else {
					return alCat(fnName, "@", alStr(idx), ": forbidden wrgsbase: the GS base is the thread-context pointer")
				}
			case 164, 165, 166, 167, 168, 169, 170, 173, 214, 256, 259, 260:
				if ((alen == 3) && alTruthy(xavRegOkP(xavI1(ins))) && alTruthy(xavRegOkP(xavI2(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid SIMD reg-reg operand in op ", alStr(op))
				}
			case 263:
				if ((alen == 3) && alTruthy(xavRegOkP(xavI1(ins))) && alTruthy(xavRegOkP(xavI2(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid reg-reg operand in op 263")
				}
			case 171:
				if ((alen == 4) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavRegOkP(xavI2(ins))) &&
					alTruthy(xavI32OkP(xavI3(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid vpmovsxdq-ym operand in op 171")
				}
			case 215, 216, 225, 226:
				return xavCheckFpxInst(ins, fnName, idx, op, alen)
			case 217, 218, 219, 220, 221, 222, 223, 224:
				return xavCheckFpxInst(ins, fnName, idx, op, alen)
			case 172, 174, 175, 176, 212, 213, 249, 250, 251, 252, 264:
				if ((alen == 4) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavRegOkP(xavI2(ins))) &&
					alTruthy(xavRegOkP(xavI3(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid VEX yyy operand in op ", alStr(op))
				}
			case 40, 42, 44, 187, 120, 246, 247:
				if (!(((alen == 4) || (alen == 5)) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavRegOkP(xavI2(ins))) &&
					alTruthy(xavRegOkP(xavI3(ins))) &&
					((alen == 4) || alTruthy(xavI32OkP(xavI4(ins)))))) {
					return alCat(fnName, "@", alStr(idx), ": invalid SIB load operand in op ", alStr(op))
				} else if (xavI3(ins) == 4) {
					return alCat(fnName, "@", alStr(idx), ": forbidden rsp (reg 4) as SIB index in op ", alStr(op))
				} else {
					return nil
				}
			case 196, 197:
				if (!((alen == 6) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavRegOkP(xavI2(ins))) &&
					alTruthy(xavRegOkP(xavI3(ins))) &&
					alTruthy(xavI32OkP(xavI4(ins))) &&
					alTruthy(fixnump(nth(5, ins))) &&
					(nth(5, ins) >= 0) &&
					(nth(5, ins) <= 3))) {
					return alCat(fnName, "@", alStr(idx), ": invalid SSE SIB load operand in op ", alStr(op))
				} else if (xavI3(ins) == 4) {
					return alCat(fnName, "@", alStr(idx), ": forbidden rsp (reg 4) as SIB index in op ", alStr(op))
				} else {
					return nil
				}
			case 210, 211:
				if (!((alen == 7) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavRegOkP(xavI2(ins))) &&
					alTruthy(xavRegOkP(xavI3(ins))) &&
					alTruthy(xavI32OkP(xavI4(ins))) &&
					alTruthy(fixnump(xavI5(ins))) &&
					(xavI5(ins) >= 0) &&
					(xavI5(ins) <= 3) &&
					alTruthy(fixnump(nth(6, ins))) &&
					(nth(6, ins) >= 0) &&
					(nth(6, ins) <= 3))) {
					return alCat(fnName, "@", alStr(idx), ": invalid SIB vector move operand in op ", alStr(op))
				} else if (func() any { if (op == 211) { return xavI2(ins) }; return xavI3(ins) }() == 4) {
					return alCat(fnName, "@", alStr(idx), ": forbidden rsp (reg 4) as SIB index in op ", alStr(op))
				} else {
					return nil
				}
			case 41, 43, 45, 188, 248:
				if (!(((alen == 4) || (alen == 5)) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavRegOkP(xavI2(ins))) &&
					alTruthy(xavRegOkP(xavI3(ins))) &&
					((alen == 4) || alTruthy(xavI32OkP(xavI4(ins)))))) {
					return alCat(fnName, "@", alStr(idx), ": invalid SIB store operand in op ", alStr(op))
				} else if (xavI2(ins) == 4) {
					return alCat(fnName, "@", alStr(idx), ": forbidden rsp (reg 4) as SIB index in op ", alStr(op))
				} else {
					return nil
				}
			case 140:
				if ((alen == 3) && alTruthy(xavValidCcP(xavI1(ins))) && alTruthy(xavRegOkP(xavI2(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid setcc operand in op 140")
				}
			case 141:
				if ((alen == 2) && alTruthy(xavRegOkP(xavI1(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid movzx-rb operand in op 141")
				}
			case 142:
				if ((alen == 4) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavI32OkP(xavI2(ins))) &&
					alTruthy(xavI32OkP(xavI3(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid mov-mi64 operand in op 142")
				}
			case 143, 245, 261:
				if ((alen == 4) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavRegOkP(xavI2(ins))) &&
					alTruthy(xavI32OkP(xavI3(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid movsx/movzx-rm operand in op ", alStr(op))
				}
			case 144:
				if ((alen == 4) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavI32OkP(xavI2(ins))) &&
					alTruthy(xavRegOkP(xavI3(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid mov-mr16 operand in op 144")
				}
			case 145:
				if ((alen == 4) &&
					alTruthy(fixnump(xavI1(ins))) &&
					((xavI1(ins) == 8) || (xavI1(ins) == 16) || (xavI1(ins) == 32)) &&
					alTruthy(xavRegOkP(xavI2(ins))) &&
					alTruthy(xavRegOkP(xavI3(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid movsx-rr operand in op 145")
				}
			case 148:
				if (!((alen == 6) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavRegOkP(xavI2(ins))) &&
					alTruthy(xavRegOkP(xavI3(ins))) &&
					alTruthy(fixnump(xavI4(ins))) &&
					(xavI4(ins) >= 0) &&
					(xavI4(ins) <= 3) &&
					alTruthy(xavI32OkP(xavI5(ins))))) {
					return alCat(fnName, "@", alStr(idx), ": invalid lea-sib operand in op 148")
				} else if (xavI3(ins) == 4) {
					return alCat(fnName, "@", alStr(idx), ": forbidden rsp (reg 4) as lea-sib index in op 148")
				} else {
					return nil
				}
			case 150:
				if ((alen == 3) && alTruthy(xavI32OkP(xavI1(ins))) && alTruthy(xavI32OkP(xavI2(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid mov-gsi64 operand in op 150")
				}
			case 151:
				if ((alen == 4) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavI32OkP(xavI2(ins))) &&
					alTruthy(xavRegOkP(xavI3(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid movdqu-mx operand in op 151")
				}
			case 152, 153, 154, 156, 158, 159, 160, 179, 181, 184, 185, 192, 193, 194, 195, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 240, 241, 242:
				if ((alen == 3) && alTruthy(xavRegOkP(xavI1(ins))) && alTruthy(xavRegOkP(xavI2(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid SSE/SHA-NI reg-reg operand in op ", alStr(op))
				}
			case 155, 157, 239, 253, 254, 255, 262, 265:
				if ((alen == 4) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavRegOkP(xavI2(ins))) &&
					alTruthy(fixnump(xavI3(ins))) &&
					(xavI3(ins) >= 0) &&
					(xavI3(ins) <= 255)) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid SSE/SSSE3 xxi imm8 operand in op ", alStr(op))
				}
			case 257, 258:
				return xavAmirCheckAvx2Lane(ins, fnName, idx, op, alen)
			case 161, 162:
				if ((alen == 4) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavRegOkP(xavI2(ins))) &&
					alTruthy(xavRegOkP(xavI3(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid scalar FMA operands")
				}
			case 163:
				if ((alen == 3) && alTruthy(xavRegOkP(xavI1(ins))) && alTruthy(xavRegOkP(xavI2(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid xor-rr32 operands")
				}
			case 53:
				if alTruthy(strictP) {
					return alCat(fnName, "@", alStr(idx), ": forbidden raw syscall under --strict-unpriv")
				} else {
					return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries)
				}
			case 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237:
				return xavAmirCheckD4aIsa(ins, fnName, idx, strictP, xavBoptsPrivP(bopts), op, alen)
			case 183:
				if ((alen == 3) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(fixnump(xavI2(ins))) &&
					(xavI2(ins) >= 0) &&
					(xavI2(ins) <= 63)) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": rotate immediate out of 0..63 in op 183")
				}
			case 186:
				if ((alen == 2) && alTruthy(fixnump(xavI1(ins))) && (xavI1(ins) >= 0) && (xavI1(ins) <= 2)) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": fence kind out of 0..2 in op 186")
				}
			case 190:
				if (!((alen == 6) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavRegOkP(xavI2(ins))) &&
					alTruthy(xavRegOkP(xavI3(ins))) &&
					alTruthy(xavI32OkP(xavI4(ins))) &&
					alTruthy(fixnump(xavI5(ins))) &&
					(xavI5(ins) >= 23) &&
					(xavI5(ins) <= 27))) {
					return alCat(fnName, "@", alStr(idx), ": invalid SIB read-modify-write operand in op 190")
				} else if (xavI2(ins) == 4) {
					return alCat(fnName, "@", alStr(idx), ": forbidden rsp (reg 4) as SIB index in op 190")
				} else {
					return nil
				}
			case 191:
				if ((alen == 1) ||
					((alen == 2) && alTruthy(fixnump(xavI1(ins))) && (xavI1(ins) >= 0) && (xavI1(ins) <= 31))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid align32 operand in op 191")
				}
			case 189:
				if ((alen == 3) && alTruthy(xavRegOkP(xavI1(ins))) && alTruthy(xavRegOkP(xavI2(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid tzcnt-rr operands")
				}
			case 207, 238:
				if ((alen == 2) && alTruthy(xavRegOkP(xavI1(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid unary reg operand in op ", alStr(op))
				}
			default:
				return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries)
			}
		}
	}
}

// Label, branch-target and rip-relative checks of xav-amir-check-inst-bounds via O(1) `case op` dispatch.
// local
func xavAmirCheckInstLabels[V any](ins []any, fnName string, idx int64, localLbls map[string]V, fnEntries XaiStrSet, codeLbls XaiStrSet, strictP bool, op any, alen int64) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 0:
		if ((alen == 2) && alTruthy(xavAmirRtReservedLblP(xavI1(ins)))) {
			return alCat(fnName, "@", alStr(idx), ": forbidden label definition in a runtime-reserved namespace: ", alStr(xavI1(ins)))
		} else if ((alen == 2) &&
			stringp(xavI1(ins)) &&
			(!(alTruthy(stringEqAt(xavI1(ins), 0, "rt_")))) &&
			(!(alTruthy(xavAmirTextLblOkP(xavI1(ins), (idx == 0)))))) {
			return alCat(fnName, "@", alStr(idx), ": forbidden label definition outside the user code namespaces: ", alStr(xavI1(ins)))
		} else {
			return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries)
		}
	case 5, 6:
		if ((alen == 3) &&
			alTruthy(xavValidCcP(xavI1(ins))) &&
			alTruthy(xavLblOperandOkP(xavI2(ins))) &&
			(!(alHas(localLbls, xavLblKey(xavI2(ins))))) &&
			alHas(fnEntries, xavLblKey(xavI2(ins)))) {
			return nil
		} else if ((alen == 3) && stringp(xavI2(ins))) {
			tgt := xavI2(ins)
			if alTruthy(stringEqAt(tgt, 0, "rt_")) {
				if alEqual(tgt, "rt_x64_wr_slow") {
					return alCat(fnName, "@", alStr(idx), ": forbidden conditional branch to call-only runtime leaf: ", tgt)
				} else if (!(alTruthy(func() any { if alTruthy(strictP) { return xavAmirRtStrictUnprivP(tgt) }; return xavAmirRtCallableP(tgt) }()))) {
					return alCat(fnName, "@", alStr(idx), ": forbidden conditional branch to non-user-callable runtime routine: ", tgt)
				} else {
					return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries)
				}
			} else if (alTruthy(strictP) && alTruthy(xavAmirStrictCrossUnitLblP(tgt, fnEntries))) {
				return alCat(fnName, "@", alStr(idx), ": forbidden cross-unit conditional branch under --strict-unpriv: ", tgt)
			} else {
				return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries)
			}
		} else {
			return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries)
		}
	case 7, 8, 9:
		if ((alen == 2) && stringp(xavI1(ins))) {
			tgt := xavI1(ins)
			if alTruthy(stringEqAt(tgt, 0, "rt_")) {
				if alTruthy(xavAmirInternalUnwindP(tgt)) {
					return alCat(fnName, "@", alStr(idx), ": forbidden branch/call to internal runtime unwind trampoline: ", tgt)
				} else if alTruthy(xavAmirRtDataLblP(tgt)) {
					return alCat(fnName, "@", alStr(idx), ": forbidden branch/call to a runtime data label: ", tgt)
				} else if ((!(op == 9)) && alEqual(tgt, "rt_x64_wr_slow")) {
					return alCat(fnName, "@", alStr(idx), ": forbidden tail jump to call-only runtime leaf: ", tgt)
				} else if (!alTruthy(xavAmirRtCallableFastP(tgt))) {
					return alCat(fnName, "@", alStr(idx), ": forbidden branch/call to non-user-callable runtime routine: ", tgt)
				} else if (alTruthy(strictP) && (!alTruthy(xavAmirRtStrictUnprivFastP(tgt)))) {
					return alCat(fnName, "@", alStr(idx), ": forbidden effectful runtime routine under --strict-unpriv: ", tgt)
				} else {
					return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries)
				}
			} else if (alTruthy(strictP) && alTruthy(xavAmirStrictCrossUnitLblP(tgt, fnEntries))) {
				return alCat(fnName, "@", alStr(idx), ": forbidden cross-unit call/jump under --strict-unpriv: ", tgt)
			} else {
				return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries)
			}
		} else {
			return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries)
		}
	case 15:
		if (!((alen == 3) && alTruthy(xavRegOkP(xavI1(ins))) && alTruthy(xavLblOperandOkP(xavI2(ins))))) {
			return alCat(fnName, "@", alStr(idx), ": invalid rip-load operand in op 15")
		} else if alTruthy(xavAmirForbidLripP(xavI2(ins), localLbls)) {
			return alCat(fnName, "@", alStr(idx), ": forbidden lea-rip of trap/unwind/non-local label: ", alStr(xavI2(ins)))
		} else if alTruthy(xavAmirForeignCodeLblP(xavI2(ins), localLbls, fnEntries, codeLbls)) {
			return alCat(fnName, "@", alStr(idx), ": rip-relative reference to another function's internal code label: ", alStr(xavI2(ins)))
		} else if (!(alTruthy(xavAmirLripLblOkP(xavI2(ins), localLbls, fnEntries, codeLbls)))) {
			return alCat(fnName, "@", alStr(idx), ": forbidden lea-rip of a label outside the user code and static data namespaces: ", alStr(xavI2(ins)))
		} else if (alTruthy(strictP) && (!alTruthy(xavAmirCloStrictUnprivP(xavI2(ins))))) {
			return alCat(fnName, "@", alStr(idx), ": forbidden lea-rip of effectful builtin closure under --strict-unpriv: ", alStr(xavI2(ins)))
		} else if (alTruthy(strictP) && alTruthy(xavAmirStrictCrossUnitLblP(xavI2(ins), fnEntries))) {
			return alCat(fnName, "@", alStr(idx), ": forbidden cross-unit lea-rip under --strict-unpriv: ", alStr(xavI2(ins)))
		} else {
			return nil
		}
	case 16:
		if ((alen == 3) && alTruthy(xavAmirForeignCodeLblP(xavI2(ins), localLbls, fnEntries, codeLbls))) {
			return alCat(fnName, "@", alStr(idx), ": rip-relative reference to another function's internal code label: ", alStr(xavI2(ins)))
		} else if ((alen == 3) &&
			(!(alTruthy(xavAmirRripValLblP(xavI2(ins), codeLbls)))) &&
			(!(alTruthy(xavAmirRripRawLblP(xavI2(ins), codeLbls))))) {
			return alCat(fnName, "@", alStr(idx), ": forbidden mov-rrip of a label that is no value slot, flag or counter: ", alStr(xavI2(ins)))
		} else if (alTruthy(strictP) &&
			(alen == 3) &&
			alTruthy(xavAmirStrictCrossUnitLblP(xavI2(ins), fnEntries))) {
			return alCat(fnName, "@", alStr(idx), ": forbidden cross-unit mov-rrip under --strict-unpriv: ", alStr(xavI2(ins)))
		} else {
			return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries)
		}
	case 17:
		if ((alen == 3) && alTruthy(xavAmirForeignCodeLblP(xavI1(ins), localLbls, fnEntries, codeLbls))) {
			return alCat(fnName, "@", alStr(idx), ": rip-relative reference to another function's internal code label: ", alStr(xavI1(ins)))
		} else if ((alen == 3) && (!(stringp(xavI1(ins)) && alTruthy(stringEqAt(xavI1(ins), 0, "xpc_"))))) {
			return alCat(fnName, "@", alStr(idx), ": forbidden mov-ripr to a label that is no profiling counter: ", alStr(xavI1(ins)))
		} else {
			return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries)
		}
	case 47:
		if ((alen == 2) &&
			alTruthy(xavLblOperandOkP(xavI1(ins))) &&
			(alTruthy(func() any {
					k := xavLblKey(xavI1(ins))
					return (alHas(codeLbls, k) && (!(alHas(fnEntries, k))))
				}()) ||
				(stringp(xavI1(ins)) && alTruthy(xavAmirUserNsP(xavI1(ins), "xjtbl_"))) ||
				alTruthy(xavAmirForbidLripP(xavI1(ins), localLbls)) ||
				(!(alTruthy(xavAmirLripLblOkP(xavI1(ins), localLbls, fnEntries, codeLbls)))) ||
				(alTruthy(strictP) && (!alTruthy(xavAmirCloStrictUnprivP(xavI1(ins))))) ||
				(alTruthy(strictP) && alTruthy(xavAmirStrictCrossUnitLblP(xavI1(ins), fnEntries))))) {
			return alCat(fnName, "@", alStr(idx), ": quad-label data word names a non-entry code label or forbidden runtime label: ", alStr(xavI1(ins)))
		} else {
			return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries)
		}
	case 180:
		if (!((alen == 3) && alTruthy(xavRegOkP(xavI1(ins))) && alTruthy(xavLblOperandOkP(xavI2(ins))))) {
			return alCat(fnName, "@", alStr(idx), ": invalid movdqu-xrip operand in op 180")
		} else if (!(alTruthy(xavAmirStaticObjLblP(xavI2(ins), codeLbls)))) {
			return alCat(fnName, "@", alStr(idx), ": forbidden movdqu-xrip of a non-static-data label: ", alStr(xavI2(ins)))
		} else if (alTruthy(strictP) && alTruthy(xavAmirStrictCrossUnitLblP(xavI2(ins), fnEntries))) {
			return alCat(fnName, "@", alStr(idx), ": forbidden cross-unit movdqu-xrip under --strict-unpriv: ", alStr(xavI2(ins)))
		} else {
			return nil
		}
	default:
		return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries)
	}
}

// Validate register indices, immediates, and jump/call targets for every lowered x86-64 MIR instruction in a function.
func xavAmirCheckBoundsLoop[V any](insts []any, idx int64, fnName string, localLbls map[string]V, fnEntries XaiStrSet, codeLbls XaiStrSet, strictP bool, bopts any) any {
	if (insts == nil) {
		return nil
	} else {
		e := xavAmirCheckInstBounds(
			alHead(insts),
			fnName,
			idx,
			localLbls,
			fnEntries,
			codeLbls,
			strictP,
			bopts,
		)
		if (!(e == nil)) {
			return e
		} else {
			return xavAmirCheckBoundsLoop(
				alTail(insts),
				alWrap((idx + 1)),
				fnName,
				localLbls,
				fnEntries,
				codeLbls,
				strictP,
				bopts,
			)
		}
	}
}

// True when `insts` contains any FMA3/F16C/SSE4.1/AVX-512VL+DQ opcode (`215`, `216`, `225`, `226`, `262`, `264`, `265`) requiring CPU feature guard proof.
// local
func xavAmirHasFpxOpP(insts []any) bool {
	if (insts == nil) {
		return nil
	} else if alTruthy(func() any {
		op := alHead(alHead(insts))
		return ((op == 215) ||
			(op == 216) ||
			(op == 225) ||
			(op == 226) ||
			(op == 262) ||
			(op == 264) ||
			(op == 265))
	}()) {
		return true
	} else {
		return xavAmirHasFpxOpP(alTail(insts))
	}
}

// Read GPR `r`'s 3-bit feature-flag tag (`0` none, `1` `rt_has_avx2_fma`, `2` `rt_has_f16c`, `3` `rt_has_sse41`, `4` `rt_has_avx512vl_dq`) from packed mask `rm`.
// local
func xavFpxRmGet(rm int64, r int64) int64 {
	return (alShr(rm, alWrap((r * 3))) & 7)
}

// Set GPR `r`'s 3-bit feature-flag tag in packed mask `rm` to `v` (`0..4`).
// local
func xavFpxRmSet(rm int64, r int64, v int64) int64 {
	sh := alWrap((r * 3))
	return ((rm & (alWrap(alShl(7, sh)) ^ 281474976710655)) | alWrap(alShl(v, sh)))
}

// Clear every GPR in `wmask` from packed 32-bit feature-flag register map `rm`.
// local
func xavFpxRmClrMask(rm int64, wmask int64, r int64) int64 {
	if ((rm == 0) || (wmask == 0) || (r >= 16)) {
		return rm
	} else if ((wmask & 1) == 0) {
		return xavFpxRmClrMask(rm, alShr(wmask, 1), alWrap((r + 1)))
	} else {
		return xavFpxRmClrMask(xavFpxRmSet(rm, r, 0), alShr(wmask, 1), alWrap((r + 1)))
	}
}

// Pointwise intersection of two packed feature-flag register maps `ra` and `rb`.
// local
func xavFpxRmMeet(ra int64, rb int64, r int64, acc int64) int64 {
	if ((ra == 0) || (rb == 0) || (r >= 16)) {
		return acc
	} else {
		va := xavFpxRmGet(ra, r)
		vb := xavFpxRmGet(rb, r)
		return xavFpxRmMeet(
			ra,
			rb,
			alWrap((r + 1)),
			func() any { if ((va > 0) && (va == vb)) { return xavFpxRmSet(acc, r, va) }; return acc }(),
		)
	}
}

// Intersect two `[rbp+disp] -> flag-id` spill-slot maps at a CFG merge point.
// local
func xavFpxSmMeet(a map[any]any, b map[any]any, ks []any, acc map[any]any) map[any]any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		va := alGet(a, k)
		vb := alGet(b, k)
		return xavFpxSmMeet(
			a,
			b,
			alTail(ks),
			func() any { if ((!(va == nil)) && alEqual(va, vb)) { return alPut(acc, k, va) }; return acc }(),
		)
	}
}

// Drop every 8-byte spill slot in `sm` overlapping `[wdisp, wdisp + 8)`.
// local
func xavFpxSmKill(sm map[any]any, ks []any, wdisp int64, acc map[any]any) map[any]any {
	if (ks == nil) {
		return acc
	} else {
		d := alHead(ks)
		return xavFpxSmKill(
			sm,
			alTail(ks),
			wdisp,
			func() any { if ((d < alWrap((wdisp + 8))) && (alWrap((d + 8)) > wdisp)) { return acc }; return alPut(acc, d, alGet(sm, d)) }(),
		)
	}
}

// True when MIR opcode `op` never modifies EFLAGS on x86-64.
// local
func xavFpxKeepFlagsP(op int64) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 1, 2, 3, 4, 5, 6, 7, 14, 15, 16, 17, 18, 19, 79, 80, 142:
		return true
	default:
		return nil
	}
}

// True when MIR opcode `op` writes no stack memory (safe to preserve `[rbp+disp]` spill-slot facts).
// local
func xavFpxKeepSmP(op int64) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 1, 2, 4, 5, 6, 7, 10, 11, 12, 13, 14, 15, 16, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 76, 79, 80, 82, 83, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 97, 140, 141, 163, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 260, 262, 263, 264, 265:
		return true
	default:
		return nil
	}
}

// Sound abstract step of MIR feature-guard state `#(gm rm sm cc)` across one x86-64 MIR instruction `ins`.
// local
func xavAmirFpxStep(st []any, ins []any) []any {
	op := alHead(ins)
	gm := alAt(st, 0)
	rm := alAt(st, 1)
	sm := alAt(st, 2)
	cc := alAt(st, 3)
	__xar_case_k := op
	switch __xar_case_k {
	case 0:
		return st
	case 16:
		d := xavI1(ins)
		lbl := xavI2(ins)
		fid := func() any {
			if alEqual(lbl, "rt_has_avx2_fma") {
				return 1
			} else if alEqual(lbl, "rt_has_f16c") {
				return 2
			} else if alEqual(lbl, "rt_has_sse41") {
				return 3
			} else if alEqual(lbl, "rt_has_avx512vl_dq") {
				return 4
			} else {
				return 0
			}
		}()
		sm1 := func() any { if ((d == 4) || (d == 5)) { return map[any]any{} }; return sm }()
		return []any{gm, xavFpxRmSet(rm, d, fid), sm1, cc}
	case 1:
		d := xavI1(ins)
		s := xavI2(ins)
		sm1 := func() any { if ((d == 4) || (d == 5)) { return map[any]any{} }; return sm }()
		return []any{gm, xavFpxRmSet(rm, d, xavFpxRmGet(rm, s)), sm1, cc}
	case 3:
		b := xavI1(ins)
		disp := xavI2(ins)
		s := xavI3(ins)
		if ((b == 5) && alTruthy(fixnump(disp))) {
			v := xavFpxRmGet(rm, s)
			sm0 := func() any { if (alLen(sm) == 0) { return sm }; return xavFpxSmKill(sm, mapKeys(sm), disp, map[any]any{}) }()
			return []any{gm, rm, func() any { if (v > 0) { return alPut(sm0, disp, v) }; return sm0 }(), cc}
		} else {
			return []any{gm, rm, map[any]any{}, cc}
		}
	case 2:
		d := xavI1(ins)
		b := xavI2(ins)
		disp := xavI3(ins)
		v := func() any { if ((b == 5) && alTruthy(fixnump(disp))) { return alMapGetOr(sm, disp, 0) }; return 0 }()
		sm1 := func() any { if ((d == 4) || (d == 5)) { return map[any]any{} }; return sm }()
		return []any{gm, xavFpxRmSet(rm, d, v), sm1, cc}
	case 28:
		r1 := xavI1(ins)
		r2 := xavI2(ins)
		return []any{gm, rm, sm, func() any { if alEqual(r1, r2) { return xavFpxRmGet(rm, r1) }; return 0 }()}
	case 10:
		return []any{
			gm,
			rm,
			sm,
			func() any { if alEqual(xavI2(ins), 0) { return xavFpxRmGet(rm, xavI1(ins)) }; return 0 }(),
		}
	case 9, 59:
		return []any{gm, 0, map[any]any{}, 0}
	default:
		_, wmask, _, _ := xavAmirRwMasks(ins)
		rm1 := xavFpxRmClrMask(rm, wmask, 0)
		sm1 := func() any { if (((wmask & 48) == 0) && alTruthy(xavFpxKeepSmP(op))) { return sm }; return map[any]any{} }()
		cc1 := func() any { if alTruthy(xavFpxKeepFlagsP(op)) { return cc }; return 0 }()
		return []any{gm, rm1, sm1, cc1}
	}
}

// Meet two MIR feature-guard states `#(gm rm sm cc)` and propagate to instruction index `dst`.
// local
func xavAmirFpxProp(dst int64, st []any, states []any, wl []any) struct{ Head []any; Tail []any } {
	if ((dst < 0) || (dst >= alLen(states))) {
		return struct{ Head []any; Tail []any }{Head: states, Tail: wl}
	} else {
		cur := alAt(states, dst)
		if (cur == nil) {
			return struct{ Head []any; Tail []any }{Head: vecSet(states, dst, st), Tail: alCons(dst, wl)}
		} else {
			gm := (alAt(cur, 0) & alAt(st, 0))
			rm := xavFpxRmMeet(alAt(cur, 1), alAt(st, 1), 0, 0)
			sm := func() any { if ((alLen(alAt(cur, 2)) == 0) || (alLen(alAt(st, 2)) == 0)) { return map[any]any{} }; return xavFpxSmMeet(alAt(cur, 2), alAt(st, 2), mapKeys(alAt(cur, 2)), map[any]any{}) }()
			cc := func() any { if (alAt(cur, 3) == alAt(st, 3)) { return alAt(cur, 3) }; return 0 }()
			jn := []any{gm, rm, sm, cc}
			if alEqual(jn, cur) {
				return struct{ Head []any; Tail []any }{Head: states, Tail: wl}
			} else {
				return struct{ Head []any; Tail []any }{Head: vecSet(states, dst, jn), Tail: alCons(dst, wl)}
			}
		}
	}
}

// Propagate `st` to every target index in `tgts`, returning `(states1 . wl1)`.
// local
func xavAmirFpxPropList(tgts []any, st []any, states []any, wl []any) struct{ Head []any; Tail []any } {
	if (tgts == nil) {
		return struct{ Head []any; Tail []any }{Head: states, Tail: wl}
	} else {
		r := xavAmirFpxProp(alHead(tgts), st, states, wl)
		return xavAmirFpxPropList(alTail(tgts), st, alHead(r), alTail(r))
	}
}

// Collect instruction indices of all jump-table targets listed in `jtbls`.
// local
func xavAmirFpxJtblIdxs(jtbls any, l2i map[any]any, acc []any) []any {
	if (!pairp(jtbls)) {
		return acc
	} else {
		jt := alHead(jtbls)
		return xavAmirFpxJtblIdxs(
			alTail(jtbls),
			l2i,
			func() any { if pairp(jt) { return xavAmirFpxJtblLbls(alTail(jt), l2i, acc) }; return acc }(),
		)
	}
}

// Append resolved local indices for one jump table's target label list `lbls`.
// local
func xavAmirFpxJtblLbls(lbls any, l2i map[any]any, acc []any) []any {
	if (!pairp(lbls)) {
		return acc
	} else {
		k := xavLblKey(alHead(lbls))
		return xavAmirFpxJtblLbls(
			alTail(lbls),
			l2i,
			func() any { if alHas(l2i, k) { return alCons(alGet(l2i, k), acc) }; return acc }(),
		)
	}
}

// Build label->index map `l2i` over instruction vector `iv[i..n)`.
// local
func xavAmirFpxIndexLbls(iv []any, i int64, n int64, l2i map[any]any) map[any]any {
	if (i >= n) {
		return l2i
	} else {
		ins := alAt(iv, i)
		return xavAmirFpxIndexLbls(
			iv,
			alWrap((i + 1)),
			n,
			func() any { if (alHead(ins) == 0) { return alPut(l2i, xavLblKey(xavI1(ins)), i) }; return l2i }(),
		)
	}
}

// Collect local label indices whose address is taken via `(15 r lbl)` (conservative extra entries, e.g. catch handlers).
// local
func xavAmirFpxExtraEntries(iv []any, i int64, n int64, l2i map[any]any, acc []any) []any {
	if (i >= n) {
		return acc
	} else {
		ins := alAt(iv, i)
		if (alHead(ins) == 15) {
			k := xavLblKey(xavI2(ins))
			return xavAmirFpxExtraEntries(
				iv,
				alWrap((i + 1)),
				n,
				l2i,
				func() any { if alHas(l2i, k) { return alCons(alGet(l2i, k), acc) }; return acc }(),
			)
		} else {
			return xavAmirFpxExtraEntries(iv, alWrap((i + 1)), n, l2i, acc)
		}
	}
}

// Fixed-point forward MUST-analysis computing proven CPU-feature guard masks `(rt_has_avx2_fma=1, rt_has_f16c=2)`.
// local
func xavAmirFpxWl(wl []any, iv []any, n int64, l2i map[any]any, jtIdxs []any, states []any) []any {
	if (wl == nil) {
		return states
	} else {
		i := alHead(wl)
		rem := alTail(wl)
		st := alAt(states, i)
		ins := alAt(iv, i)
		op := alHead(ins)
		st1 := xavAmirFpxStep(st, ins)
		cc0 := alAt(st, 3)
		if (op == 21) {
			return xavAmirFpxWl(rem, iv, n, l2i, jtIdxs, states)
		} else if (op == 7) {
			k := xavLblKey(xavI1(ins))
			r := func() any { if alHas(l2i, k) { return xavAmirFpxProp(alGet(l2i, k), st1, states, rem) }; return alCons(states, rem) }()
			return xavAmirFpxWl(alTail(r), iv, n, l2i, jtIdxs, alHead(r))
		} else if ((op == 8) || (op == 60)) {
			r := xavAmirFpxPropList(jtIdxs, st1, states, rem)
			return xavAmirFpxWl(alTail(r), iv, n, l2i, jtIdxs, alHead(r))
		} else if ((op == 5) || (op == 6)) {
			ccs := xavI1(ins)
			k := xavLblKey(xavI2(ins))
			gbit := func() any { if (cc0 > 0) { return alWrap(alShl(1, alWrap((cc0 - 1)))) }; return 0 }()
			stT := func() any { if (alEqual(ccs, "ne") && (gbit > 0)) { return []any{(alAt(st1, 0) | gbit), alAt(st1, 1), alAt(st1, 2), 0} }; return st1 }()
			stF := func() any { if (alEqual(ccs, "e") && (gbit > 0)) { return []any{(alAt(st1, 0) | gbit), alAt(st1, 1), alAt(st1, 2), 0} }; return st1 }()
			r1 := xavAmirFpxProp(alWrap((i + 1)), stF, states, rem)
			r2 := func() any { if alHas(l2i, k) { return xavAmirFpxProp(alGet(l2i, k), stT, alHead(r1), alTail(r1)) }; return r1 }()
			return xavAmirFpxWl(alTail(r2), iv, n, l2i, jtIdxs, alHead(r2))
		} else if ((op == 9) && alTruthy(xavTrapLabelP(xavI1(ins)))) {
			return xavAmirFpxWl(rem, iv, n, l2i, jtIdxs, states)
		} else {
			r := xavAmirFpxProp(alWrap((i + 1)), st1, states, rem)
			return xavAmirFpxWl(alTail(r), iv, n, l2i, jtIdxs, alHead(r))
		}
	}
}

// Scan `iv[i..n)` verifying that every `215/216` (FMA3), `225/226` (F16C), `262` (SSE4.1), and `264/265` (AVX-512VL+DQ) instruction is dominated by its flag guard.
// local
func xavAmirFpxCheckSites(iv []any, states []any, i int64, n int64, fnName string) *string {
	if (i >= n) {
		return nil
	} else {
		op := alHead(alAt(iv, i))
		need := func() any {
			if ((op == 215) || (op == 216)) {
				return 1
			} else if ((op == 225) || (op == 226)) {
				return 2
			} else if (op == 262) {
				return 4
			} else if ((op == 264) || (op == 265)) {
				return 8
			} else {
				return 0
			}
		}()
		if (need == 0) {
			return xavAmirFpxCheckSites(iv, states, alWrap((i + 1)), n, fnName)
		} else {
			st := alAt(states, i)
			gm := func() any { if (st == nil) { return 0 }; return alAt(st, 0) }()
			if (!((gm & need) == 0)) {
				return xavAmirFpxCheckSites(iv, states, alWrap((i + 1)), n, fnName)
			} else {
				return alCat(fnName, "@", alStr(i), ": numeric SIMD opcode ", alStr(op), " requires proven ", func() any {
					if (need == 1) {
						return "rt_has_avx2_fma"
					} else if (need == 2) {
						return "rt_has_f16c"
					} else if (need == 4) {
						return "rt_has_sse41"
					} else {
						return "rt_has_avx512vl_dq"
					}
				}(), " guard or byte-grounded CPU feature evidence")
			}
		}
	}
}

// Fill vector `v` from list `xs` starting at index `i`.
// local
// !unique: v: (!vec any)
func xavAmirFpxL2v(xs []any, v []any, i int64) []any {
	if (xs == nil) {
		return v
	} else {
		return xavAmirFpxL2v(alTail(xs), alPut(v, i, alHead(xs)), alWrap((i + 1)))
	}
}

// Verify MIR-level CPU feature guards for FMA3 (`215`/`216`) and F16C (`225`/`226`) ops when `--image` is not active.
func xavAmirFpxGuardErr(insts []any, fnName string, jtbls any) *string {
	if (!alTruthy(xavAmirHasFpxOpP(insts))) {
		return nil
	} else {
		n := xavListLen(insts)
		iv := xavAmirFpxL2v(insts, vecMake(n, nil), 0)
		l2i := xavAmirFpxIndexLbls(iv, 0, n, map[any]any{})
		jtIdxs := xavAmirFpxJtblIdxs(jtbls, l2i, nil)
		seeds := alCons(0, xavAmirFpxExtraEntries(iv, 0, n, l2i, nil))
		r0 := xavAmirFpxPropList(seeds, []any{0, 0, map[any]any{}, 0}, vecMake(n, nil), nil)
		states := xavAmirFpxWl(alTail(r0), iv, n, l2i, jtIdxs, alHead(r0))
		return xavAmirFpxCheckSites(iv, states, 0, n, fnName)
	}
}

// RW masks extending xav-inst-rw-masks for R5 opcodes 140..150 with direct O(1) handling of the top hot MIR opcodes
// (avoiding a second dispatch into xav-inst-rw-masks on ~90% of instructions).
func xavAmirRwMasks(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 5, 6, 7, 8, 9, 20, 21, 75, 150, 186, 191:
		return alValues(0, 0, 0, 0)
	case 1, 2, 14:
		return alValues(xavBitm(xavI2(ins)), xavBitm(xavI1(ins)), 0, 0)
	case 3:
		return alValues((xavBitm(xavI1(ins)) | xavBitm(xavI3(ins))), 0, 0, 0)
	case 4, 15, 16, 19, 70:
		return alValues(0, xavBitm(xavI1(ins)), 0, 0)
	case 10, 13, 18, 142:
		return alValues(xavBitm(xavI1(ins)), 0, 0, 0)
	case 11, 12, 31, 32, 33, 34, 35, 36:
		b := xavBitm(xavI1(ins))
		return alValues(b, b, 0, 0)
	case 22, 28, 263:
		return alValues((xavBitm(xavI1(ins)) | xavBitm(xavI2(ins))), 0, 0, 0)
	case 140:
		b := xavBitm(xavI2(ins))
		return alValues(b, b, 0, 0)
	case 141:
		b := xavBitm(xavI1(ins))
		return alValues(b, b, 0, 0)
	case 143, 245, 261:
		return alValues(xavBitm(xavI2(ins)), xavBitm(xavI1(ins)), 0, 0)
	case 144:
		return alValues((xavBitm(xavI1(ins)) | xavBitm(xavI3(ins))), 0, 0, 0)
	case 145:
		return alValues(xavBitm(xavI3(ins)), xavBitm(xavI2(ins)), 0, 0)
	case 148:
		return alValues((xavBitm(xavI2(ins)) | xavBitm(xavI3(ins))), xavBitm(xavI1(ins)), 0, 0)
	default:
		return xavInstRwMasks(ins)
	}
}

// Memory access classification extending xav-mem-access-info for R5 opcodes 142..144 with direct hot-op fast paths.
func xavAmirMemInfo(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 1, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 263, 31, 32, 33, 34, 35, 36, 37, 70, 71, 75, 76, 77, 140, 141, 145, 148, 150, 163, 186, 191:
		return alValues(0, 0, 0, 0)
	case 2:
		return alValues(1, xavI2(ins), xavI3(ins), 8)
	case 3, 142:
		return alValues(3, xavI1(ins), xavI2(ins), 8)
	case 143, 245:
		return alValues(1, xavI2(ins), xavI3(ins), 2)
	case 144:
		return alValues(4, xavI1(ins), xavI2(ins), 2)
	default:
		return xavMemAccessInfo(ins)
	}
}

// AIR MIR abstract state (14-element flat vector for O(1) indexed access):
//   0: rsp           (int <= 0, multiple of 8)
//   1: nslots        (int >= 0 from prologue push-i)
//   2: flags         (bit 0=framed, 1=has-pushi, 2=rbp-saved, 3=rbx-saved, 4=r14-saved, 5=r15-saved,
//                     6=rbx-dirty, 7=r14-dirty, 8=r15-dirty, 9=in-gc-pro, 10=running-count frame: prologue
//                     header below meta-ngc, count stores (142 rbp -8 c) before safepoints, see xa-be-x64-gcd;
//                     11=r9-catch-ptr: r9 holds a checked non-null catch-frame pointer from gs:[208];
//                     12=mv-marker-ok: gs:[224]==rsp proven; 13=r11-mv-cnt: r11==gs:[216] while bit 12 set;
//                     14=mv-regs-clean: rdx/rcx/r8 untouched since user call or catch-handler entry)
//   3: alloc-mask    (16-bit mask of GPRs holding fresh heap ptrs from r12/rt_alloc or r12+8k)
//   4: r12-bump      (16-bit mask of GPRs holding r12+8k / alloc+8k)
//   5: vk            (32-bit packed value-kind: 0=uninit, 1=tagged, 2=raw, 3=any)
//   6: raw-slots     (packed rbp-off -> t|'alloc|'nfx|'nfx-nil|'fx|'uninit|'clob|'adr slot tags, xav-rs-get / xav-rs-put)
//   7: saved-offs    (nil when empty, or 5-element i64 vec [o3 o12 o13 o14 o15], 0 = absent)
//   8: aux           (60-bit packed provenance masks: bits 0..15 = hdr-mask, bits 16..31 = fx-mask, bits 32..47 = untag-mask,
//                     bits 48..59 = dec-mask of rax..r11, xav-amir-dec-has-p)
//   9: nfx           (16-bit mask of GPRs holding known non-fixnum tagged values: nil=7, pointers, symbols)
//  10: fp-map        (HAMT map of GPR -> entry_rsp-relative i64 offset or 'raw for rbp/rsp-derived pointer copies;
//                     keys 16..31 hold the catch-record provenance of GPR key-16, see xav-fpm-tc-kind; keys 32..34
//                     the catch-chain facts, xav-fpm-drop-catch-facts; key 35 the catch stack, xav-amir-cstack-step;
//                     keys 36 and 37 the local-code-label and exact-label-address GPR masks, xav-amir-llbl-step;
//                     keys 38 and 39 no-heap-regs metadata/state, key 40 the function's allocated but unwritten stack
//                     bytes, xav-fpm-us; never holds ubnds or slot-13 `cd`/R2-03 fields)
//  11: ubnds         (HAMT map of GPR 0..15 -> exclusive unsigned upper bound u > 0)
//  12: um            (16-bit bitmask of GPRs present in ubnds)
//  13: cd            (57-bit packed call-clobber & R2-03 word, kept out of fp-map so P3's empty-fpm fast paths survive:
//                     bits 0..15 call-clobbered dead GPR mask, 16..19 multi-value publication word `count | 8*bad`,
//                     bit 20 sticky 'clob-spill marker, bits 21..36 R2-03 extra address-provenance GPR mask (`adr`),
//                     bits 37..52 known non-nil non-fixnum GPR mask (`ptr60`), bit 53 sticky XMM taint (`k57`),
//                     bit 54 sticky `xpc_*` counter taint (`k58`), bit 55 sticky writable-TC-word taint (`k59`),
//                     bit 56 function-constant `need-ptr60` gate enabling `ptr60` / `'nfx-nil` refinement)
//  14..17: cfa, cfb, cfm, cfe (closure CFI provenance, closure-environment identity and sandbox fuel facts, Section
//                     9d in xa_irv_mir_policy.aln): built fail-closed here (every GPR forged and static-derived, no guard,
//                     code-word, entry, environment or fuel proof, every frame and TC word forged) and set exactly by
//                     xav-amir-mk-stf after each instruction.
func xavAmirMkSt(rsp int64, nslots int64, flags int64, amask int64, r12b int64, vk int64, rslots XaiRslotsMap, soffs any, aux int64, nfx int64, fpm XaiFpMap, ubnds XaiIntIntMap, um int64, cd int64) XaiAmirSt {
	return []any{
		rsp,
		nslots,
		flags,
		amask,
		r12b,
		vk,
		rslots,
		soffs,
		aux,
		nfx,
		fpm,
		ubnds,
		um,
		cd,
		4294967295,
		0,
		alSym("all"),
		0,
	}
}

// Call-clobbered dead GPR mask (bits 0..15) of a packed state slot-13 word (xav-amir-mk-st).
// macro
func xavCdDead(cd any) any {
	return alQuasiquote(alList(alSym("fxand"), alUnquote(cd), 65535))
}

// Multi-value publication word `count | 8*bad` (bits 16..19) of a packed state slot-13 word.
// macro
func xavCdMv(cd any) any {
	return alQuasiquote(alList(alSym("fxand"), alList(alSym("fxshr"), alUnquote(cd), 16), 15))
}

// Pack a state slot-13 word from its dead GPR mask, multi-value publication word, sticky `'clob`-spill bit 20, R2-03 bits 21..56, and bt-rr CF-only bit 57.
func xavCdPack(dead int64, mv int64, hi int64) int64 {
	return (dead | (alWrap(alShl(mv, 16)) | (hi & 288230376150663168)))
}

// Join two slot-13 words at a CFG merge: dead masks, spill bit, and R2-03 `adr`/`ptr60`/taint bits unite, while
// multi-value publication words keep the larger proven count (more registers checked at `ret`) and either bad flag.
func xavCdJoin(a int64, b int64) int64 {
	if (a == b) {
		return a
	} else {
		ma := xavCdMv(a)
		mb := xavCdMv(b)
		ka := (ma & 7)
		kb := (mb & 7)
		mv := (func() any { if (ka > kb) { return ka }; return kb }() | ((ma | mb) & 8))
		return xavCdPack((xavCdDead(a) | xavCdDead(b)), mv, (a | b))
	}
}

// Construct the initial AIR MIR abstract state at function entry: `rsp=0`, `r12` marked alloc-pointer, `rsp`/`rbp`/`r12`/`r13` raw (`2`) and all other GPRs tagged (`1`), and empty raw/saved/fp/ubnd state.
// CFI (Section 9d): the parameters are unforged values, rax and r11 (scratch, no parameter) forged, and r10 a guarded
// closure (every verified transfer into a function that reads r10 passes one, xav-amir-cfi-env-err).
func xavAmirEntrySt() XaiAmirSt {
	return xavAmirStCfi(
		xavAmirMkSt(0, 0, 0, 4096, 0, 1515543125, 0, nil, 0, 0, map[any]any{}, map[any]any{}, 0, 0),
		2049,
		1024,
		nil,
	)
}

// Test whether register `r` is marked as holding a loaded heap-object header word in packed provenance mask `aux`.
func xavAmirHdrHasP(aux int64, r int64) bool {
	return (!((aux & xavBit(r)) == 0))
}

// Test whether register `r` is proven to hold a fixnum (low 3 bits zero) in packed provenance mask `aux`.
func xavAmirFxHasP(aux int64, r int64) bool {
	return (!((alShr(aux, 16) & xavBit(r)) == 0))
}

// Test whether register `r` holds a proven untagged heap-object header pointer (`obj - 5|-2|-1`) in packed provenance mask `aux`.
func xavAmirUntagHasP(aux int64, r int64) bool {
	return (!((alShr(aux, 32) & xavBit(r)) == 0))
}

// Test whether register `r` (rax..r11 only) holds a decoded fixnum in packed provenance mask `aux` (bits 48..59): the
// `sar r, 3` of a fixnum candidate (xav-amir-fx-cand-p), or a `mov` copy of one, not rewritten since.
func xavAmirDecHasP(aux int64, r int64) bool {
	return ((r < 12) && (!((alShr(aux, 48) & xavBit(r)) == 0)))
}

// True when GPR `r` holds a tagged or any (1/3) word not known to be a non-fixnum (nfx): the operand the legacy
// `sar d, 3; imul d, s` fixnum-product idiom (xav-update-vkind) trusts to be a fixnum.
func xavAmirFxCandP(vk int64, nfx int64, r int64) bool {
	k := xavVkGet(vk, r)
	return (((k == 1) || (k == 3)) && (!(alTruthy(xavNfxP(nfx, r)))))
}

// True when `imul d, s` multiplies a decoded fixnum (xav-amir-dec-has-p) by a fixnum candidate: the product of the
// legacy idiom, now also when the decoded operand was copied or other instructions ran between the `sar` and `imul`.
func xavAmirDecProdP(aux int64, vk int64, nfx int64, d int64, s int64) bool {
	return ((alTruthy(xavAmirDecHasP(aux, d)) && alTruthy(xavAmirFxCandP(vk, nfx, s))) ||
		(alTruthy(xavAmirDecHasP(aux, s)) && alTruthy(xavAmirFxCandP(vk, nfx, d))))
}

// Decoded-fixnum mask (rax..r11 as bits 0..11) after `ins`: every register it writes loses its bit, then a
// `sar r, 3` of a fixnum candidate sets r and a `mov d, s` copies s's bit to d (`notw`: the unwritten GPRs).
func xavAmirStepDec(ins []any, aux int64, vk int64, nfx int64, notw int64) int64 {
	op := alHead(ins)
	d0 := (alShr(aux, 48) & (notw & 4095))
	r := func() any { if ((op == 36) || (op == 1)) { return xavI1(ins) }; return -1 }()
	if ((!alTruthy(fixnump(r))) || (r < 0) || (r >= 12)) {
		return d0
	} else if (op == 36) {
		if (alEqual(xavI2(ins), 3) && alTruthy(xavAmirFxCandP(vk, nfx, r))) {
			return (d0 | xavBit(r))
		} else {
			return d0
		}
	} else if (alTruthy(fixnump(xavI2(ins))) && alTruthy(xavAmirDecHasP(aux, xavI2(ins)))) {
		return (d0 | xavBit(r))
	} else {
		return d0
	}
}

// Pack 16-bit header-word (`hdr`), proven-fixnum (`fx`), and untagged header-pointer (`untag`) masks into one 48-bit `aux` word.
func xavAmirPackAux(hdr int64, fx_2 int64, untag int64) int64 {
	return ((hdr & 65535) | (alWrap(alShl((fx_2 & 65535), 16)) | alWrap(alShl((untag & 65535), 32))))
}

// Check whether register `r` is a valid tagged heap-object pointer base for header untagging: tagged (1) or any (3)
// kind (raw-classified non-heap words, see xav-amir-raw-load-p, never qualify) and not a stack, nursery or limit
// register, a fresh allocation, a proven fixnum, a loaded header word or an already-untagged header pointer (R2-03).
func xavAmirTagPtrBaseP(r int64, vk int64, amask int64, aux int64) bool {
	k := xavVkGet(vk, r)
	return ((!(r == 4)) &&
		(!(r == 5)) &&
		(!(r == 12)) &&
		(!(r == 13)) &&
		((amask & xavBit(r)) == 0) &&
		((k == 1) || (k == 3)) &&
		(!(alTruthy(xavAmirHdrHasP(aux, r)))) &&
		(!(alTruthy(xavAmirUntagHasP(aux, r)))) &&
		(!(alTruthy(xavAmirFxHasP(aux, r)))))
}

// Update packed header-word (`hdr`), proven-fixnum (`fx`), untagged header-pointer (`untag`), and decoded-fixnum (`dec`,
// xav-amir-step-dec) register provenance masks across one MIR instruction to soundly allow fixnum math while blocking tag laundering.
func xavAmirStepAux(ins []any, prevIns any, prevAux int64, st XaiAmirSt, wmask int64) int64 {
	op := alHead(ins)
	amask := alAt(st, 3)
	vk := alAt(st, 5)
	aux := alAt(st, 8)
	nfx := alAt(st, 9)
	fpm := alAt(st, 10)
	cd := alAt(st, 13)
	notw := ((wmask ^ 65535) & 65535)
	h0 := (aux & notw)
	fx0 := (alShr(aux, 16) & notw)
	u0 := (alShr(aux, 32) & notw)
	h1 := func() any {
		if ((op == 2) &&
			((xavI3(ins) == -5) || (xavI3(ins) == -2) || (xavI3(ins) == -1)) &&
			alTruthy(xavAmirTagPtrBaseP(xavI2(ins), vk, amask, aux))) {
			return (h0 | xavBitm(xavI1(ins)))
		} else if ((op == 2) && (xavI3(ins) == 0) && alTruthy(xavAmirUntagHasP(aux, xavI2(ins)))) {
			return (h0 | xavBitm(xavI1(ins)))
		} else if ((op == 1) && alTruthy(xavAmirHdrHasP(aux, xavI2(ins)))) {
			return (h0 | xavBitm(xavI1(ins)))
		} else {
			return h0
		}
	}()
	u1 := func() any {
		if ((op == 11) &&
			((xavI2(ins) == -5) || (xavI2(ins) == -2) || (xavI2(ins) == -1)) &&
			alTruthy(xavAmirTagPtrBaseP(xavI1(ins), vk, amask, aux))) {
			return (u0 | xavBitm(xavI1(ins)))
		} else if ((op == 12) &&
			((xavI2(ins) == 5) || (xavI2(ins) == 2) || (xavI2(ins) == 1)) &&
			alTruthy(xavAmirTagPtrBaseP(xavI1(ins), vk, amask, aux))) {
			return (u0 | xavBitm(xavI1(ins)))
		} else if ((op == 14) &&
			((xavI3(ins) == -5) || (xavI3(ins) == -2) || (xavI3(ins) == -1)) &&
			alTruthy(xavAmirTagPtrBaseP(xavI2(ins), vk, amask, aux))) {
			return (u0 | xavBitm(xavI1(ins)))
		} else if ((op == 1) && alTruthy(xavAmirUntagHasP(aux, xavI2(ins)))) {
			return (u0 | xavBitm(xavI1(ins)))
		} else {
			return u0
		}
	}()
	fx1 := func() any {
		if ((op == 34) &&
			(((xavI2(ins) & 63) >= 3) || alTruthy(xavAmirFxHasP(aux, xavI1(ins)))) &&
			(!(alTruthy(xavAmirAdrRegP(xavI1(ins), amask, aux, fpm, cd))))) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else if ((op == 4) && alEqual(alMod(xavI2(ins), 8), 0)) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else if ((op == 31) &&
			((xavI2(ins) & 7) == 0) &&
			(alEqual(xavI2(ins), 0) ||
				((!(alTruthy(xavAmirNfxPtrP(nfx, cd, xavI1(ins))))) &&
					(!(alTruthy(xavAmirAdrRegP(xavI1(ins), amask, aux, fpm, cd))))))) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else if (((op == 24) || (op == 27) || (op == 163)) && (xavI1(ins) == xavI2(ins))) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else if ((op == 77) &&
			(alEqual(alMod(xavI3(ins), 8), 0) || alTruthy(xavAmirFxHasP(aux, xavI2(ins)))) &&
			(!(alTruthy(xavAmirAdrRegP(xavI2(ins), amask, aux, fpm, cd))))) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else if ((op == 1) && alTruthy(xavAmirFxHasP(aux, xavI2(ins)))) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else if ((op == 37) &&
			(!(alTruthy(xavAmirAdrRegP(xavI1(ins), amask, aux, fpm, cd)))) &&
			(!(alTruthy(xavAmirAdrRegP(xavI2(ins), amask, aux, fpm, cd)))) &&
			(alTruthy(xavAmirFxHasP(aux, xavI1(ins))) || alTruthy(xavAmirFxHasP(aux, xavI2(ins))))) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else if ((op == 26) &&
			(!(alTruthy(xavAmirNfxPtrP(nfx, cd, xavI1(ins))))) &&
			(!(alTruthy(xavAmirNfxPtrP(nfx, cd, xavI2(ins))))) &&
			(!(alTruthy(xavAmirAdrRegP(xavI1(ins), amask, aux, fpm, cd)))) &&
			(!(alTruthy(xavAmirAdrRegP(xavI2(ins), amask, aux, fpm, cd)))) &&
			(alTruthy(xavAmirFxHasP(aux, xavI1(ins))) || alTruthy(xavAmirFxHasP(aux, xavI2(ins))))) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else if (((op == 23) || (op == 24) || (op == 25) || (op == 27)) &&
			alTruthy(xavAmirFxHasP(aux, xavI1(ins))) &&
			alTruthy(xavAmirFxHasP(aux, xavI2(ins)))) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else if (((op == 11) || (op == 12)) &&
			((xavI2(ins) & 7) == 0) &&
			alTruthy(xavAmirFxHasP(aux, xavI1(ins)))) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else if ((op == 14) && ((xavI3(ins) & 7) == 0) && alTruthy(xavAmirFxHasP(aux, xavI2(ins)))) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else if ((op == 148) &&
			((xavI5(ins) & 7) == 0) &&
			alTruthy(xavAmirFxHasP(aux, xavI2(ins))) &&
			(((xavI4(ins) == 3) && (!(alTruthy(xavAmirAdrRegP(xavI3(ins), amask, aux, fpm, cd))))) ||
				alTruthy(xavAmirFxHasP(aux, xavI3(ins))))) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else if ((op == 12) &&
			(xavI2(ins) == 8) &&
			(!(prevIns == nil)) &&
			(alHead(prevIns) == 35) &&
			(xavI1(prevIns) == xavI1(ins)) &&
			(xavI2(prevIns) == 8) &&
			alTruthy(xavAmirHdrHasP(prevAux, xavI1(ins)))) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else if ((op == 14) &&
			(xavI3(ins) == -8) &&
			(!(prevIns == nil)) &&
			(alHead(prevIns) == 35) &&
			(xavI1(prevIns) == xavI2(ins)) &&
			(xavI2(prevIns) == 8) &&
			alTruthy(xavAmirHdrHasP(prevAux, xavI2(ins)))) {
			return (fx0 | xavBitm(xavI1(ins)))
		} else {
			return fx0
		}
	}()
	return (xavAmirPackAux(h1, fx1, u1) | alWrap(alShl(xavAmirStepDec(ins, aux, vk, nfx, notw), 48)))
}

// Proven-fixnum provenance through the frame: an 8-byte `mov-rm` reload of an aligned slot tagged 'fx (last written
// with a proven fixnum, see the AIR mov-mr rule) sets the destination's `fx` bit in packed provenance mask `aux`.
func xavAmirFxSlotLoad(aux int64, ins []any, rsp int64, framed bool, rslots XaiRslotsMap, fpm XaiFpMap) int64 {
	if ((!alTruthy(framed)) || (!(alHead(ins) == 2)) || alEq(rslots, 0)) {
		return aux
	} else {
		be := xavFpBaseEa(xavI2(ins), rsp, framed, fpm)
		if (!numberp(be)) {
			return aux
		} else {
			roff := alWrap((alWrap((be + xavI3(ins))) + 8))
			if (((roff & 7) == 0) && alEq(xavRsGet(rslots, roff), alSym("fx"))) {
				return (aux | alWrap(alShl(xavBitm(xavI1(ins)), 16)))
			} else {
				return aux
			}
		}
	}
}

// Map a callee-saved root register (`rbx`=3, `r14`=14, `r15`=15) to its saved-status bit in the MIR abstract state flags.
func xavAmirCsSavedBit(r int64) int64 {
	__xar_case_k := r
	switch __xar_case_k {
	case 3:
		return 8
	case 14:
		return 16
	case 15:
		return 32
	default:
		return 0
	}
}

// Map a callee-saved root register (`rbx`=3, `r14`=14, `r15`=15) to its dirty-status bit in the MIR abstract state flags.
func xavAmirCsDirtyBit(r int64) int64 {
	__xar_case_k := r
	switch __xar_case_k {
	case 3:
		return 64
	case 14:
		return 128
	case 15:
		return 256
	default:
		return 0
	}
}

// Expected negative rbp save offset for `r12` or `r13` declared by `fpm` key 38 (`nhr-meta`), or `0` when undeclared.
func xavAmirNhrExpOff(fpm XaiFpMap, r int64) int64 {
	if (alLen(fpm) == 0) {
		return 0
	} else {
		meta := alMapGetOr(fpm, 38, 0)
		q := func() any {
			if (r == 12) {
				return (alShr(meta, 4) & 15)
			} else if (r == 13) {
				return (meta & 15)
			} else {
				return 0
			}
		}()
		if (q == 0) {
			return 0
		} else {
			return alWrap((0 - alWrap(alShl(q, 3))))
		}
	}
}

// True when `r12` (`r=12`) or `r13` (`r=13`) has been saved into its declared no-heap-regs frame slot.
func xavAmirNhrSavedP(fpm XaiFpMap, r int64) bool {
	return ((alLen(fpm) > 0) &&
		(!((alMapGetOr(fpm, 39, 0) & func() any { if (r == 12) { return 1 }; return 2 }()) == 0)))
}

// True when either `r12` or `r13` is currently dirty (written since save and not yet restored).
func xavAmirNhrDirtyP(fpm XaiFpMap) bool {
	return ((alLen(fpm) > 0) && (!((alMapGetOr(fpm, 39, 0) & 12) == 0)))
}

// True when `r` (`12` or `13`) is currently dirty in `fpm` key 39.
func xavAmirNhrRegDirtyP(fpm XaiFpMap, r int64) bool {
	return ((alLen(fpm) > 0) &&
		(!((alMapGetOr(fpm, 39, 0) & func() any { if (r == 12) { return 4 }; return 8 }()) == 0)))
}

// True when `r` (`12` or `13`) may still hold bits of the caller's heap register on some path: set by its save and by
// a reload from its save slot, kept by a partial 8-bit `setcc` write (bits 8..63 stay the caller's), cleared by a full
// 64-bit write (`(141 r)` zext included) and unioned at joins (xav-fpm-merge ORs key 39), so a branch that skips the
// write still blocks the read after the join.
func xavAmirNhrRegPartialP(fpm XaiFpMap, r int64) bool {
	return ((alLen(fpm) > 0) &&
		(!((alMapGetOr(fpm, 39, 0) & func() any { if (r == 12) { return 16 }; return 32 }()) == 0)))
}

// True when `fpm` declares an `r12` or `r13` no-heap-regs save slot (`fpm` key 38) that has not yet been saved.
func xavAmirNhrUnsavedDeclP(fpm XaiFpMap) bool {
	return ((alLen(fpm) > 0) &&
		alHas(fpm, 38) &&
		(((!(xavAmirNhrExpOff(fpm, 12) == 0)) && (!(alTruthy(xavAmirNhrSavedP(fpm, 12))))) ||
			((!(xavAmirNhrExpOff(fpm, 13) == 0)) && (!(alTruthy(xavAmirNhrSavedP(fpm, 13)))))))
}

// True when runtime symbol `tgt` is proven non-allocating and free of `r12`/`r13` reads/writes.
func xavAmirRtNhrSafeP(tgt string, strictNoalloc XaiStrSet) bool {
	return ((alLen(tgt) >= 3) &&
		alTruthy(stringEqAt(tgt, 0, "rt_")) &&
		alHas(strictNoalloc, tgt) &&
		(!(alEqual(tgt, "rt_rem_slot"))) &&
		(!(alEqual(tgt, "rt_w1d_in_nursery"))) &&
		(!(alEqual(tgt, "rt_w1d_vec_writable"))) &&
		(!(alEqual(tgt, "rt_x64_wr_slow"))) &&
		(!(alEqual(tgt, "rt_w1d_hash_seed"))) &&
		(!(alTruthy(stringEqAt(tgt, 0, "rt_arena_")))))
}

// Collect local label definitions `(0 lbl)` of one MIR function into a lookup map.
// local
func xavAmirNhrLocalLbls(insts []any, m XaiStrSet) XaiStrSet {
	if (insts == nil) {
		return m
	} else {
		ins := alHead(insts)
		return xavAmirNhrLocalLbls(
			alTail(insts),
			func() any { if (pairp(ins) && (alHead(ins) == 0)) { return alPut(m, xavLblKey(nth(1, ins)), true) }; return m }(),
		)
	}
}

// Explicit audited allow-list of strictly non-returning pure hardware/bounds fatal traps: every routine in this list
// tailcalls `rt_fatal_str` (`src/xa_air_rt_core.aln` / `src/xa_air_rt_w2_sb_iso.aln`), which unconditionally calls
// `exit_group(1)` (uncatchable) when `tc.sandbox == 0` and `act_catch == 0` (guaranteed in closed-world `--strict-unpriv`
// no-TC dumps where `xav-amir-dump-no-tc-p` holds) and never resumes any caller on Tier-A unwinds either. Compact
// unframed `push r12/r13` callers are gated strictly to closed-world no-TC dumps (`closed-fatal-ok`).
func xavAmirIpraNoreturnP(tgt string) bool {
	return (alEqual(tgt, "rt_prim_oob") ||
		alEqual(tgt, "rt_prim_oob_val") ||
		alEqual(tgt, "rt_div_zero") ||
		alEqual(tgt, "rt_gc_oom") ||
		alEqual(tgt, "rt_fatal") ||
		alEqual(tgt, "rt_fatal_str") ||
		alEqual(tgt, "rt_err_pair") ||
		alEqual(tgt, "rt_err_pair_val") ||
		alEqual(tgt, "rt_err_not_num") ||
		alEqual(tgt, "rt_err_not_num_val") ||
		alEqual(tgt, "rt_err_not_str") ||
		alEqual(tgt, "rt_err_not_str_val") ||
		alEqual(tgt, "rt_err_not_vec") ||
		alEqual(tgt, "rt_err_arity") ||
		alEqual(tgt, "rt_err_notfn") ||
		alEqual(tgt, "rt_err_type") ||
		alEqual(tgt, "rt_err_type_val") ||
		alEqual(tgt, "rt_err_i64raw_ovf") ||
		alEqual(tgt, "rt_err_not_map") ||
		alEqual(tgt, "rt_err_not_slice") ||
		alEqual(tgt, "rt_err_i32_rng") ||
		alEqual(tgt, "rt_err_u8_rng") ||
		alEqual(tgt, "rt_err_depth"))
}

// Explicit audited allow-list of strictly non-returning `rt_fatal_str`-backed traps (which always call
// `rt_restore_heap_regs` before any unwind or exit; excludes `rt_unwind_return`, `rt_b_error*`, `rt_sb_do_longjmp`,
// `rt_sb_unwind*`, `rt_err_user`, and returning helpers like `rt_err_i64_msg`).
func xavAmirNhrFatalTrapP(tgt string) bool {
	return (alTruthy(xavAmirIpraNoreturnP(tgt)) ||
		alEqual(tgt, "rt_sb_stack_err") ||
		alEqual(tgt, "rt_sandbox_fuel_err") ||
		alEqual(tgt, "rt_sandbox_stack_err") ||
		alEqual(tgt, "rt_sandbox_mem_err") ||
		alEqual(tgt, "rt_sb_cap_err") ||
		alEqual(tgt, "rt_err_str_big") ||
		alEqual(tgt, "rt_err_str_big_val") ||
		alEqual(tgt, "rt_err_i64_val") ||
		alEqual(tgt, "rt_err_expects") ||
		alEqual(tgt, "rt_err_arity_clo") ||
		alEqual(tgt, "rt_err_len_type") ||
		alEqual(tgt, "rt_err_vsz") ||
		alEqual(tgt, "rt_err_not_f64") ||
		alEqual(tgt, "rt_err_not_i64v") ||
		alEqual(tgt, "rt_err_not_f64v") ||
		alEqual(tgt, "rt_err_not_f32v") ||
		alEqual(tgt, "rt_err_not_i32v") ||
		alEqual(tgt, "rt_err_not_u8v") ||
		alEqual(tgt, "rt_err_f32add_len") ||
		alEqual(tgt, "rt_err_i32add_len") ||
		alEqual(tgt, "rt_err_nul") ||
		alEqual(tgt, "rt_err_io") ||
		alEqual(tgt, "rt_err_f64_int") ||
		alEqual(tgt, "rt_err_arena_depth") ||
		alEqual(tgt, "rt_err_catch_depth") ||
		alEqual(tgt, "rt_bad_ret") ||
		alEqual(tgt, "rt_type_err") ||
		alEqual(tgt, "rt_fx_ovf") ||
		alEqual(tgt, "rt_oob_err") ||
		alEqual(tgt, "rt_cap_err") ||
		alEqual(tgt, "rt_contract_err") ||
		alEqual(tgt, "rt_io_err") ||
		alEqual(tgt, "rt_oom") ||
		alEqual(tgt, "rt_bytes_notstr"))
}

// True when every target label string in `tgts` is a defined local label in `l2b`.
// local
func xavAmirJtblTgtsLocalP(tgts any, l2b any) bool {
	if (tgts == nil) {
		return true
	} else if ((!pairp(tgts)) || (!stringp(alHead(tgts))) || (!(alHas(l2b, xavLblKey(alHead(tgts)))))) {
		return nil
	} else {
		return xavAmirJtblTgtsLocalP(alTail(tgts), l2b)
	}
}

// True when jump-table `tlbl` (in this unit's `xjtbl_` namespace) appears in function metadata `jtbls` and every
// target label in that table is a local label in `l2b`.
func xavAmirJtblMetaLocalP(jtbls any, tlbl any, l2b any) bool {
	if ((!stringp(tlbl)) || (!(alTruthy(stringEqAt(tlbl, 0, "xjtbl_")))) || (!pairp(jtbls))) {
		return nil
	} else if (pairp(alHead(jtbls)) && alEqual(alHead(alHead(jtbls)), tlbl)) {
		return (pairp(alTail(alHead(jtbls))) && alTruthy(xavAmirJtblTgtsLocalP(alTail(alHead(jtbls)), l2b)))
	} else {
		return xavAmirJtblMetaLocalP(alTail(jtbls), tlbl, l2b)
	}
}

// Exact 2-element instruction predicate `(op a1)` for frame prologue matching.
// local
func xavAmirIns2P(ins any, op int64, a1 any) bool {
	return (pairp(ins) &&
		(alHead(ins) == op) &&
		pairp(alTail(ins)) &&
		alEqual(nth(1, ins), a1) &&
		(alTail(alTail(ins)) == nil))
}

// Exact 3-element instruction predicate `(op a1 a2)` for frame prologue matching.
// local
func xavAmirIns3P(ins any, op int64, a1 any, a2 any) bool {
	return (pairp(ins) &&
		(alHead(ins) == op) &&
		pairp(alTail(ins)) &&
		pairp(alTail(alTail(ins))) &&
		alEqual(nth(1, ins), a1) &&
		alEqual(nth(2, ins), a2) &&
		(alTail(alTail(alTail(ins))) == nil))
}

// Payload bits (OR of every `(q12<<4)|q13`) of the valid framed `0x5A5A5A__` NHR headers that the frame prologues
// `push rbp; mov rbp, rsp; push-i imm` of `insts` push, wherever they sit: at entry, behind the entry stack and fuel
// guards, after a shrink-wrapped prefix of argument checks and early exits (xa-be-x64-shrink-wrap-ex) or on a cold-call
// bridge (xa-be-x64-cold-call-wrap); 0 when there is none. Each header still binds only its own frame on its own paths:
// fpm key 38 is set only by a header pushed in prologue position (xav-amir-step-pushi-pro), and the path-sensitive
// step checks refuse every heap-register use outside such a frame.
// local
func xavAmirNhrProHdr(insts []any) int64 {
	return xavAmirNhrProHdrLoop(insts, 0)
}

// Loop of xav-amir-nhr-pro-hdr over every 3-instruction window of `insts`, OR-ing header payloads into `acc`.
// local
func xavAmirNhrProHdrLoop(insts []any, acc int64) int64 {
	if (!(pairp(insts) && pairp(alTail(insts)) && pairp(alTail(alTail(insts))))) {
		return acc
	} else {
		i2 := alHead(alTail(alTail(insts)))
		return xavAmirNhrProHdrLoop(
			alTail(insts),
			func() any {
				if (alTruthy(xavAmirIns2P(alHead(insts), 18, 5)) &&
					alTruthy(xavAmirIns3P(alHead(alTail(insts)), 1, 5, 4)) &&
					pairp(i2) &&
					(alHead(i2) == 20) &&
					pairp(alTail(i2)) &&
					alTruthy(fixnump(nth(1, i2))) &&
					(alTail(alTail(i2)) == nil)) {
					return (acc | xavAmirNhrHdrMeta(nth(1, i2)))
				} else {
					return acc
				}
			}(),
		)
	}
}

// Scan unframed `insts` for ordered compact `push -> pop` pairs of `r12`/`r13` (rejecting any function containing
// `push rbp`). Exact path-sensitive save-before-read/write and restore-before-exit enforcement runs unconditionally
// in `xav-amir-verify-fn` (`xav-amir-step-regs` / `soffs` / `xav-amir-st-merge`).
// local
func xavAmirNhrCompactMask(insts []any, p12 int64, p13 int64) int64 {
	if (!pairp(insts)) {
		return (func() any { if (p12 == 3) { return 4096 }; return 0 }() | func() any { if (p13 == 3) { return 8192 }; return 0 }())
	} else {
		ins := alHead(insts)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		a1 := func() any { if (pairp(ins) && pairp(alTail(ins))) { return nth(1, ins) }; return nil }()
		if ((op == 18) && alEqual(a1, 5)) {
			return 0
		} else {
			return xavAmirNhrCompactMask(
				alTail(insts),
				func() any {
					if ((op == 18) && alEqual(a1, 12)) {
						return (p12 | 1)
					} else if ((op == 19) && alEqual(a1, 12) && (!((p12 & 1) == 0))) {
						return (p12 | 2)
					} else {
						return p12
					}
				}(),
				func() any {
					if ((op == 18) && alEqual(a1, 13)) {
						return (p13 | 1)
					} else if ((op == 19) && alEqual(a1, 13) && (!((p13 & 1) == 0))) {
						return (p13 | 2)
					} else {
						return p13
					}
				}(),
			)
		}
	}
}

// Determine which heap registers (`r12`=4096, `r13`=8192) a function is eligible to borrow for `mir-nhr`: the
// framed `0x5A5A5A__` header bits `q12`/`q13` (xav-amir-nhr-pro-hdr), or ordered unframed compact `push`/`pop` pairs.
// local
func xavAmirNhrAllowedMask(insts []any) int64 {
	hm := xavAmirNhrProHdr(insts)
	if (hm > 0) {
		return (func() any { if ((alShr(hm, 4) & 15) == 0) { return 0 }; return 4096 }() | func() any { if ((hm & 15) == 0) { return 0 }; return 8192 }())
	} else {
		return xavAmirNhrCompactMask(insts, 0, 0)
	}
}

// True when `insts` opens with the canonical pre-prologue entry stack guard
// `@0: (0 nm) @1: (70 11 504) @2: (22 4 11) @3: (5 "be" "rt_sb_stack_err")` before any `r12`/`r13` save or write.
// local
func xavAmirNhrEntrySguardP(insts []any, nm string) bool {
	return (pairp(insts) &&
		pairp(alTail(insts)) &&
		pairp(alTail(alTail(insts))) &&
		pairp(alTail(alTail(alTail(insts)))) &&
		alTruthy(xavAmirIns2P(nth(0, insts), 0, nm)) &&
		alTruthy(xavAmirIns3P(nth(1, insts), 70, 11, 504)) &&
		alTruthy(xavAmirIns3P(nth(2, insts), 22, 4, 11)) &&
		alTruthy(xavAmirIns3P(nth(3, insts), 5, "be", "rt_sb_stack_err")))
}

// Scan one MIR function's instruction stream for independent MIR-level no-heap-regs eligibility; returns
// `(values deps trap-kind)` where `deps` is `t` (no user-call deps), a callee-label list, or `nil` if disqualified,
// and `trap-kind` is `0` (trap-free), `1` (pure IPRA-noreturn fatal traps only), or `2` (framed-NHR fatal traps).
// Rejects out-of-range/reserved opcodes, syscall/`rep`/indirect-call/FSGSBASE ops, cross-block `op 60` jump tables
// (`icache` `imap` uses 0-based `insts` indexing and `xav-amir-jtbl-find-mov` aborts on `op 9` or any dst write),
// and `tk=2` header-dependent traps in functions lacking a framed `0x5A5A5A__` header (`has-framed-hdr`), except
// the canonical pre-prologue entry stack guard at `@3` (`has-entry-sg`, whose caller-visible `tk=2` is still
// enforced via `entry-sg-set` and whose post-push reachability is still rejected path-sensitively by `nhr-call-err`).
// local
func xavAmirNhrScanInsts(insts []any, idx int64, blkStart int64, imap any, l2b XaiStrSet, strictNoalloc XaiStrSet, allowR1213 int64, hasFramedHdr bool, hasEntrySg bool, jtbls any, deps any, tk int64) any {
	if ((deps == nil) || (insts == nil)) {
		return alValues(deps, tk)
	} else if (!pairp(alHead(insts))) {
		return alValues(nil, 0)
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		nextBs := func() any {
			if (numberp(op) &&
				((op == 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 21) || (op == 60))) {
				return alWrap((idx + 1))
			} else {
				return blkStart
			}
		}()
		if ((!numberp(op)) ||
			(op < 0) ||
			(op > 265) ||
			(op == 146) ||
			(op == 147) ||
			(op == 149) ||
			(op == 182)) {
			return alValues(nil, 0)
		} else {
			rmask, wmask, _, _ := xavAmirRwMasks(ins)
			d1, tk1 := func() any {
	if ((op == 53) ||
		(op == 54) ||
		(op == 55) ||
		(op == 243) ||
		(op == 244) ||
		(op == 59) ||
		(op == 177) ||
		(op == 178)) {
		return alValues(nil, 0)
	} else if (op == 60) {
		tlbl := func() any { if (pairp(jtbls) && (!(imap == nil))) { return xavAmirJtblFindMov(imap, blkStart, alWrap((idx - 1)), xavI1(ins), 3) }; return nil }()
		if ((!(tlbl == nil)) && alTruthy(xavAmirJtblMetaLocalP(jtbls, tlbl, l2b))) {
			return alValues(deps, tk)
		} else {
			return alValues(nil, 0)
		}
	} else if ((op == 20) && numberp(nth(1, ins)) && (nth(1, ins) > 0) && (nth(1, ins) < 65536)) {
		return alValues(nil, 0)
	} else if (!((((rmask | wmask) & 12288) & (allowR1213 ^ 65535)) == 0)) {
		return alValues(nil, 0)
	} else if (((op == 71) || (op == 150)) &&
		numberp(nth(1, ins)) &&
		((nth(1, ins) == 208) || (nth(1, ins) == 70016) || (nth(1, ins) == 70024))) {
		return alValues(nil, 0)
	} else if ((op == 9) || (op == 7) || (op == 8) || (op == 5) || (op == 6)) {
		tgt := func() any { if ((op == 5) || (op == 6)) { return nth(2, ins) }; return nth(1, ins) }()
		if ((!(op == 9)) && alHas(l2b, xavLblKey(tgt))) {
			return alValues(deps, tk)
		} else if (!stringp(tgt)) {
			return alValues(nil, 0)
		} else if alTruthy(xavAmirIpraNoreturnP(tgt)) {
			return alValues(deps, func() any { if (tk > 1) { return tk }; return 1 }())
		} else if alTruthy(xavAmirNhrFatalTrapP(tgt)) {
			if (alTruthy(hasFramedHdr) || (allowR1213 == 0)) {
				return alValues(deps, 2)
			} else if (alTruthy(hasEntrySg) && (idx == 3) && alEqual(tgt, "rt_sb_stack_err")) {
				return alValues(deps, tk)
			} else {
				return alValues(nil, 0)
			}
		} else if ((alLen(tgt) >= 3) && alTruthy(stringEqAt(tgt, 0, "rt_"))) {
			if ((alTruthy(hasFramedHdr) || (allowR1213 == 0)) &&
				alTruthy(xavAmirRtNhrSafeP(tgt, strictNoalloc))) {
				return alValues(deps, 2)
			} else {
				return alValues(nil, 0)
			}
		} else {
			return alValues(alCons(tgt, func() any { if alEq(deps, true) { return nil }; return deps }()), tk)
		}
	} else {
		return alValues(deps, tk)
	}
}()
			return xavAmirNhrScanInsts(
				alTail(insts),
				alWrap((idx + 1)),
				nextBs,
				imap,
				l2b,
				strictNoalloc,
				allowR1213,
				hasFramedHdr,
				hasEntrySg,
				jtbls,
				d1,
				tk1,
			)
		}
	}
}

// Collect optimistic MIR no-heap-regs candidates (`cands`: fn -> body trap-kind `0`/`1`/`2`), user-callee edges,
// `compact-set` (compact unframed candidates that borrow `r12`/`r13` without a framed `0x5A5A5A__` header), and
// `entry-sg-set` (compact candidates with a canonical pre-prologue `rt_sb_stack_err` guard, caller-visible `tk=2`).
// local
func xavAmirNhrInit(fents []any, strictNoalloc XaiStrSet, icache map[any]any, cands XaiStrIntMap, edges []any, compactSet XaiStrSet, entrySgSet XaiStrSet) (XaiStrIntMap, []any, XaiStrSet, XaiStrSet) {
	if (fents == nil) {
		return cands, edges, compactSet, entrySgSet
	} else {
		fe := alHead(fents)
		flen := func() any { if pairp(fe) { return xavListLen(fe) }; return -1 }()
		nm := func() any { if (flen >= 5) { return alStr(nth(0, fe)) }; return nil }()
		ngc := func() any { if (flen >= 5) { return nth(1, fe) }; return 1 }()
		insts := func() any { if (flen >= 5) { return nth(4, fe) }; return nil }()
		jtbls := func() any { if (flen == 6) { return nth(5, fe) }; return nil }()
		imap := func() any { if ((!(nm == nil)) && (!(icache == nil)) && alHas(icache, nm)) { return nth(1, alGet(icache, nm)) }; return nil }()
		if ((nm == nil) || (!(ngc == 0))) {
			return xavAmirNhrInit(alTail(fents), strictNoalloc, icache, cands, edges, compactSet, entrySgSet)
		} else {
			hasFramedHdr := (xavAmirNhrProHdr(insts) > 0)
			allowR1213 := xavAmirNhrAllowedMask(insts)
			isCompact := ((!alTruthy(hasFramedHdr)) && (!(allowR1213 == 0)))
			hasEntrySg := alAnd(isCompact, func() any { return xavAmirNhrEntrySguardP(insts, nm) })
			deps, tk := xavAmirNhrScanInsts(
	insts,
	0,
	0,
	imap,
	xavAmirNhrLocalLbls(insts, map[any]any{}),
	strictNoalloc,
	allowR1213,
	hasFramedHdr,
	hasEntrySg,
	jtbls,
	true,
	0,
)
			return xavAmirNhrInit(
				alTail(fents),
				strictNoalloc,
				icache,
				func() any { if alTruthy(deps) { return alPut(cands, nm, tk) }; return cands }(),
				func() any { if pairp(deps) { return alCons(alCons(nm, deps), edges) }; return edges }(),
				func() any { if (alTruthy(deps) && alTruthy(isCompact)) { return alPut(compactSet, nm, true) }; return compactSet }(),
				func() any { if (alTruthy(deps) && alTruthy(hasEntrySg)) { return alPut(entrySgSet, nm, true) }; return entrySgSet }(),
			)
		}
	}
}

// True when every callee label in `ds` remains in `cands`.
// local
func xavAmirNhrDepsOkP(ds []any, cands XaiStrIntMap) bool {
	if (ds == nil) {
		return true
	} else if (!(alHas(cands, alHead(ds)))) {
		return nil
	} else {
		return xavAmirNhrDepsOkP(alTail(ds), cands)
	}
}

// One GFP pruning sweep over MIR no-heap-regs call-graph edges.
// local
func xavAmirNhrPrunePass(edges []any, cands XaiStrIntMap, keep []any, chg bool) any {
	if (edges == nil) {
		return []any{cands, keep, chg}
	} else {
		e := alHead(edges)
		nm := alHead(e)
		if (!(alHas(cands, nm))) {
			return xavAmirNhrPrunePass(alTail(edges), cands, keep, chg)
		} else if alTruthy(xavAmirNhrDepsOkP(alTail(e), cands)) {
			return xavAmirNhrPrunePass(alTail(edges), cands, alCons(e, keep), chg)
		} else {
			return xavAmirNhrPrunePass(alTail(edges), alDel(cands, nm), keep, true)
		}
	}
}

// Iterate MIR no-heap-regs GFP pruning to convergence, returning `(values surviving-cands surviving-edges)`.
// local
func xavAmirNhrFix(edges []any, cands XaiStrIntMap) (XaiStrIntMap, []any) {
	pr := xavAmirNhrPrunePass(edges, cands, nil, nil)
	if alTruthy(nth(2, pr)) {
		return xavAmirNhrFix(nth(1, pr), nth(0, pr))
	} else {
		return nth(0, pr), nth(1, pr)
	}
}

// Maximum caller-visible transitive trap kind (`0` < `1` < `2`) across callee labels `ds` in `cands`; callees
// carrying a pre-prologue entry stack guard (`entry-sg-set`) expose caller-visible `tk=2`.
// local
func xavAmirNhrMaxTk(ds []any, cands XaiStrIntMap, entrySgSet XaiStrSet, acc int64) int64 {
	if (ds == nil) {
		return acc
	} else {
		v := func() any { if alHas(entrySgSet, alHead(ds)) { return 2 }; return alMapGetOr(cands, alHead(ds), 2) }()
		return xavAmirNhrMaxTk(
			alTail(ds),
			cands,
			entrySgSet,
			func() any { if (v > acc) { return v }; return acc }(),
		)
	}
}

// One LFP pass propagating caller-visible transitive trap kinds (`0`=trap-free, `1`=IPRA-noreturn fatal, `2`=framed-NHR fatal).
// local
func xavAmirNhrTkPass(edges []any, cands XaiStrIntMap, entrySgSet XaiStrSet, chg bool) (XaiStrIntMap, bool) {
	if (edges == nil) {
		return cands, chg
	} else {
		e := alHead(edges)
		nm := alHead(e)
		ov := alMapGetOr(cands, nm, 2)
		nv := xavAmirNhrMaxTk(alTail(e), cands, entrySgSet, ov)
		if (nv == ov) {
			return xavAmirNhrTkPass(alTail(edges), cands, entrySgSet, chg)
		} else {
			return xavAmirNhrTkPass(alTail(edges), alPut(cands, nm, nv), entrySgSet, true)
		}
	}
}

// Iterate NHR trap-kind LFP to convergence, failing closed to empty map if step cap expires.
// local
func xavAmirNhrTkFix(edges []any, cands XaiStrIntMap, entrySgSet XaiStrSet, steps int64) XaiStrIntMap {
	if (steps <= 0) {
		return map[any]any{}
	} else {
		c2, chg := xavAmirNhrTkPass(edges, cands, entrySgSet, nil)
		if alTruthy(chg) {
			return xavAmirNhrTkFix(edges, c2, entrySgSet, alWrap((steps - 1)))
		} else {
			return c2
		}
	}
}

// Prune any compact `r12`/`r13`-borrowing candidate in `ks` whose converged body trap kind reached `2`
// (header-dependent traps / `rt-nhr-safe`), returning `(values pruned-cands changed-p)`.
// local
func xavAmirNhrDropCompactTk2(ks []any, cands XaiStrIntMap, chg bool) (XaiStrIntMap, bool) {
	if (ks == nil) {
		return cands, chg
	} else if (alHas(cands, alHead(ks)) && (alMapGetOr(cands, alHead(ks), 0) >= 2)) {
		return xavAmirNhrDropCompactTk2(alTail(ks), alDel(cands, alHead(ks)), true)
	} else {
		return xavAmirNhrDropCompactTk2(alTail(ks), cands, chg)
	}
}

// Promote every surviving entry-stack-guard function in `ks` to caller-visible `tk=2` in the final `mir-nhr` map
// so `xav-amir-nhr-call-err` allows framed NHR callers while rejecting compact unframed `push r12/r13` callers.
// local
func xavAmirNhrMarkEntrySgTk2(ks []any, cands XaiStrIntMap) XaiStrIntMap {
	if (ks == nil) {
		return cands
	} else if alHas(cands, alHead(ks)) {
		return xavAmirNhrMarkEntrySgTk2(alTail(ks), alPut(cands, alHead(ks), 2))
	} else {
		return xavAmirNhrMarkEntrySgTk2(alTail(ks), cands)
	}
}

// Joint GFP+LFP fixpoint: prune unreachable/disqualified callees, propagate transitive trap kinds, then drop any
// compact `r12`/`r13` candidate with body `tk == 2` and re-prune cascading callers until convergence (fail closed on cap).
// local
func xavAmirNhrJointFix(edges []any, cands XaiStrIntMap, compactSet XaiStrSet, entrySgSet XaiStrSet, steps int64) XaiStrIntMap {
	if (steps <= 0) {
		return map[any]any{}
	} else {
		c1, e1 := xavAmirNhrFix(edges, cands)
		c2 := func() any { if (e1 == nil) { return c1 }; return xavAmirNhrTkFix(e1, c1, entrySgSet, alWrap((2 + alWrap((4 * alLen(c1)))))) }()
		if (alLen(compactSet) == 0) {
			return c2
		} else {
			c3, chg := xavAmirNhrDropCompactTk2(mapKeys(compactSet), c2, nil)
			if alTruthy(chg) {
				return xavAmirNhrJointFix(e1, c3, compactSet, entrySgSet, alWrap((steps - 1)))
			} else {
				return c3
			}
		}
	}
}

// Independently compute the map of MIR functions in `fents` proven free of allocation, unwinding traps, and unsaved
// `r12`/`r13` use, mapping each qualifying function name to its caller-visible transitive trap kind (`0`=trap-free,
// `1`=IPRA-noreturn fatal traps only, `2`=framed-NHR fatal traps or pre-prologue entry stack guard). Compact unframed
// `r12`/`r13` candidates whose body transitive trap kind reaches `2` (and their cascading callers) are pruned.
func xavAmirComputeNhrSet(fents []any, strictNoalloc XaiStrSet, icache map[any]any) XaiStrIntMap {
	c0, e0, cmp0, esg0 := xavAmirNhrInit(fents, strictNoalloc, icache, map[any]any{}, nil, map[any]any{}, map[any]any{})
	res := func() any {
		if (e0 == nil) {
			if (alLen(cmp0) == 0) {
				return c0
			} else {
				c1, _ := xavAmirNhrDropCompactTk2(mapKeys(cmp0), c0, nil)
				return c1
			}
		} else {
			return xavAmirNhrJointFix(e0, c0, cmp0, esg0, alWrap((2 + alLen(c0))))
		}
	}()
	if (alLen(esg0) == 0) {
		return res
	} else {
		return xavAmirNhrMarkEntrySgTk2(mapKeys(esg0), res)
	}
}

// True when no instruction in `insts` writes `gs:` (TC/catch/sandbox state) or calls any sandbox/unwind routine.
// local
func xavAmirInstsNoTcP(insts []any) bool {
	if (insts == nil) {
		return true
	} else if (!pairp(alHead(insts))) {
		return nil
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		tgt := func() any {
			if ((op == 5) || (op == 6)) {
				return xavI2(ins)
			} else if ((op == 7) || (op == 8) || (op == 9)) {
				return xavI1(ins)
			} else {
				return nil
			}
		}()
		if ((op == 71) ||
			(op == 150) ||
			(stringp(tgt) &&
				(alEqual(tgt, "rt_unwind_return") ||
					alEqual(tgt, "rt_b_error") ||
					alEqual(tgt, "rt_b_error_sb") ||
					alTruthy(stringEqAt(tgt, 0, "rt_sb_")) ||
					alTruthy(stringEqAt(tgt, 0, "rt_sandbox_")) ||
					alTruthy(stringEqAt(tgt, 0, "rt_b_xa_jit_sandbox"))))) {
			return nil
		} else {
			return xavAmirInstsNoTcP(alTail(insts))
		}
	}
}

// True when the entire MIR dump contains zero `gs:` writes and zero sandbox/unwind calls (closed-world `no-tc` dump).
func xavAmirDumpNoTcP(fents []any) bool {
	if (fents == nil) {
		return true
	} else if (!(pairp(alHead(fents)) && (xavListLen(alHead(fents)) >= 5))) {
		return nil
	} else if (!(alTruthy(xavAmirInstsNoTcP(nth(4, alHead(fents)))))) {
		return nil
	} else {
		return xavAmirDumpNoTcP(alTail(fents))
	}
}

// Drop frame-local no-heap-regs metadata on frame teardown while retaining any unrestored `r12`/`r13` dirty bits.
func xavAmirNhrTeardownFpm(fpm XaiFpMap) XaiFpMap {
	f1 := func() any { if alHas(fpm, 38) { return alDel(fpm, 38) }; return fpm }()
	cs := (alMapGetOr(f1, 39, 0) & 12)
	if (cs == 0) {
		if alHas(f1, 39) {
			return alNarrow[XaiFpMap](alDel(f1, 39))
		} else {
			return f1
		}
	} else {
		return alNarrow[XaiFpMap](alPut(f1, 39, cs))
	}
}

// AIR GC-slot range: [-8*(nslots+1) .. -16] (slots 0..nslots-1; saved roots occupy first k slots!)
func xavAmirIsGcSlotP(framed bool, hasPushi bool, nslots int64, off int64) bool {
	return (alTruthy(framed) &&
		alTruthy(hasPushi) &&
		(nslots > 0) &&
		(off <= -16) &&
		(off >= alWrap((-8 * alWrap((nslots + 1))))))
}

// Taint every 8-byte aligned GC root slot overlapping `[lo, hi)` within `[gc-lo, -8)` as holding raw/unrooted data.
func xavAmirTaintGcRange(lo int64, hi int64, gcLo int64, rslots XaiRslotsMap) XaiRslotsMap {
	alo := func() any { if (lo > gcLo) { return lo }; return gcLo }()
	ahi := func() any { if (hi < -8) { return hi }; return -8 }()
	if (alo >= ahi) {
		return rslots
	} else {
		return xavTaintGcLoop(xavAlignDown8(alo), xavAlignDown8(alWrap((ahi - 1))), rslots)
	}
}

// Clip an AIR stack store span [lo, hi) below the frame header (-8) and apply coverage-aware raw tainting at any depth
// (no floor: a raw spill far below the GC window must not leave a stale clean tag that a later 8-byte reload trusts).
func xavAmirTaintStoreRange(lo int64, hi int64, rslots XaiRslotsMap) XaiRslotsMap {
	ahi := func() any { if (hi < -8) { return hi }; return -8 }()
	if (lo >= ahi) {
		return rslots
	} else {
		return xavTaintStoreLoop(xavAlignDown8(lo), xavAlignDown8(alWrap((ahi - 1))), lo, hi, rslots)
	}
}

// Check whether any tainted stack offset in overflow map `ov` falls inside the active GC root-slot range.
func xavAmirRslotsHasGcLoop(ks XaiIntList, ov XaiRslotsOv, framed bool, hasPushi bool, nslots int64) bool {
	if (ks == nil) {
		return nil
	} else if alTruthy(func() any {
		v := alGet(ov, alHead(ks))
		return alAnd(
			(!(alEq(v, alSym("nfx")))),
			func() any {
				return alAnd(
					(!(alEq(v, alSym("nfx-nil")))),
					func() any {
						return alAnd(
							(!(alEq(v, alSym("fx")))),
							func() any {
								return xavAmirIsGcSlotP(framed, hasPushi, nslots, alHead(ks))
							},
						)
					},
				)
			},
		)
	}()) {
		return true
	} else {
		return xavAmirRslotsHasGcLoop(alTail(ks), ov, framed, hasPushi, nslots)
	}
}

// Fast-path check for whether any active GC root slot is currently tainted with raw/uninitialized data at a safepoint.
func xavAmirRslotsHasGcP(rslots XaiRslotsMap, framed bool, hasPushi bool, nslots int64) bool {
	if ((!alTruthy(framed)) || (!alTruthy(hasPushi)) || (nslots <= 0) || alEq(rslots, 0)) {
		return nil
	} else if numberp(rslots) {
		return xavRsWordBadP(rslots, 0, 19, nslots, nslots)
	} else {
		return (alTruthy(xavRsWordBadP(alHead(rslots), 0, 19, nslots, nslots)) ||
			((nslots > 19) && alTruthy(xavRsWordBadP(alHead(alTail(rslots)), 19, 19, nslots, nslots))) ||
			alTruthy(func() any {
				ov := alTail(alTail(rslots))
				return alAnd(
					(alLen(ov) > 0),
					func() any {
						return xavAmirRslotsHasGcLoop(mapKeys(ov), ov, framed, hasPushi, nslots)
					},
				)
			}()))
	}
}

// Map a callee-saved register (`3, 12, 13, 14, 15`) to its slot index `0..4` in the compact `soffs` vector, or `-1`.
// local
func xavAmirSoffsIdx(r int64) int64 {
	__xar_case_k := r
	switch __xar_case_k {
	case 3:
		return 0
	case 12:
		return 1
	case 13:
		return 2
	case 14:
		return 3
	case 15:
		return 4
	default:
		return -1
	}
}

// Return the saved rbp-relative negative offset of callee-saved register `r` in `soffs`, or `0` if unsaved.
func xavAmirSoffsGet(soffs any, r int64) int64 {
	if (soffs == nil) {
		return 0
	} else {
		si := xavAmirSoffsIdx(r)
		if (si < 0) {
			return 0
		} else {
			return alAt(soffs, si)
		}
	}
}

// Record saved strictly negative offset `off < 0` for callee-saved register `r` in the 5-slot `soffs` vector.
// Fails closed if a non-negative offset is ever passed (0 is reserved as the absent sentinel).
func xavAmirSoffsPut(soffs any, r int64, off int64) any {
	if (off >= 0) {
		panic(alCat("xav-amir-soffs-put: non-negative save offset ", alStr(off)))
	} else {
		o0 := func() any { if (soffs == nil) { return 0 }; return alAt(soffs, 0) }()
		o1 := func() any { if (soffs == nil) { return 0 }; return alAt(soffs, 1) }()
		o2 := func() any { if (soffs == nil) { return 0 }; return alAt(soffs, 2) }()
		o3 := func() any { if (soffs == nil) { return 0 }; return alAt(soffs, 3) }()
		o4 := func() any { if (soffs == nil) { return 0 }; return alAt(soffs, 4) }()
		__xar_case_k := r
		switch __xar_case_k {
		case 3:
			return []any{off, o1, o2, o3, o4}
		case 12:
			return []any{o0, off, o2, o3, o4}
		case 13:
			return []any{o0, o1, off, o3, o4}
		case 14:
			return []any{o0, o1, o2, off, o4}
		case 15:
			return []any{o0, o1, o2, o3, off}
		default:
			return soffs
		}
	}
}

// Clear saved slot `r` from the 5-slot `soffs` vector, collapsing to `nil` when all five slots are absent.
func xavAmirSoffsDel(soffs any, r int64) any {
	if (soffs == nil) {
		return nil
	} else {
		o0 := func() any { if (r == 3) { return 0 }; return alAt(soffs, 0) }()
		o1 := func() any { if (r == 12) { return 0 }; return alAt(soffs, 1) }()
		o2 := func() any { if (r == 13) { return 0 }; return alAt(soffs, 2) }()
		o3 := func() any { if (r == 14) { return 0 }; return alAt(soffs, 3) }()
		o4 := func() any { if (r == 15) { return 0 }; return alAt(soffs, 4) }()
		if ((o0 == 0) && (o1 == 0) && (o2 == 0) && (o3 == 0) && (o4 == 0)) {
			return nil
		} else {
			return []any{o0, o1, o2, o3, o4}
		}
	}
}

// Count how many callee-saved registers are recorded in `soffs` (`0..5`).
func xavAmirSoffsCount(soffs any) int64 {
	if (soffs == nil) {
		return 0
	} else {
		return alWrap((func() any { if (alAt(soffs, 0) == 0) { return 0 }; return 1 }() + alWrap((func() any { if (alAt(soffs, 1) == 0) { return 0 }; return 1 }() + alWrap((func() any { if (alAt(soffs, 2) == 0) { return 0 }; return 1 }() + alWrap((func() any { if (alAt(soffs, 3) == 0) { return 0 }; return 1 }() + func() any { if (alAt(soffs, 4) == 0) { return 0 }; return 1 }()))))))))
	}
}

// True when single saved slot `off` (0 = absent) overlaps half-open `[lo, hi)`.
// local
func xavSoffsSlotOvP(off int64, lo int64, hi int64) bool {
	return ((!(off == 0)) && (lo < alWrap((off + 8))) && (hi > off))
}

// Check whether a stack write spanning `[lo, hi)` overlaps any 8-byte slot holding a saved callee-saved register.
func xavAmirSoffsOverlapP(soffs any, lo int64, hi int64) bool {
	if (soffs == nil) {
		return nil
	} else {
		return (alTruthy(xavSoffsSlotOvP(alAt(soffs, 0), lo, hi)) ||
			alTruthy(xavSoffsSlotOvP(alAt(soffs, 1), lo, hi)) ||
			alTruthy(xavSoffsSlotOvP(alAt(soffs, 2), lo, hi)) ||
			alTruthy(xavSoffsSlotOvP(alAt(soffs, 3), lo, hi)) ||
			alTruthy(xavSoffsSlotOvP(alAt(soffs, 4), lo, hi)))
	}
}

// Check whether a stack access spanning `[lo, hi)` overlaps any 8-byte slot holding saved `r12` or `r13`.
func xavAmirSoffsR1213OverlapP(soffs any, lo int64, hi int64) bool {
	if (soffs == nil) {
		return nil
	} else {
		return (alTruthy(xavSoffsSlotOvP(alAt(soffs, 1), lo, hi)) ||
			alTruthy(xavSoffsSlotOvP(alAt(soffs, 2), lo, hi)))
	}
}

// True if any saved callee-saved slot [rbp+off..off+8) lies below nrsp (i.e. off < nrsp + 8).
func xavAmirSoffsPoppedP(soffs any, nrspRbp int64) bool {
	if (soffs == nil) {
		return nil
	} else {
		return (((!(alAt(soffs, 0) == 0)) && (alAt(soffs, 0) < nrspRbp)) ||
			((!(alAt(soffs, 1) == 0)) && (alAt(soffs, 1) < nrspRbp)) ||
			((!(alAt(soffs, 2) == 0)) && (alAt(soffs, 2) < nrspRbp)) ||
			((!(alAt(soffs, 3) == 0)) && (alAt(soffs, 3) < nrspRbp)) ||
			((!(alAt(soffs, 4) == 0)) && (alAt(soffs, 4) < nrspRbp)))
	}
}

// Return true when two compact `soffs` representations hold identical saved-register offsets.
func xavAmirSoffsEqP(a any, b any) bool {
	if alEq(a, b) {
		return true
	} else if ((a == nil) || (b == nil)) {
		return nil
	} else {
		return ((alAt(a, 0) == alAt(b, 0)) &&
			(alAt(a, 1) == alAt(b, 1)) &&
			(alAt(a, 2) == alAt(b, 2)) &&
			(alAt(a, 3) == alAt(b, 3)) &&
			(alAt(a, 4) == alAt(b, 4)))
	}
}

// Check structural equality of two 18-slot AIR MIR abstract state vectors to detect worklist fixed-point convergence.
func xavAmirStEqP(s1 XaiAmirSt, s2 XaiAmirSt) bool {
	return (alEq(s1, s2) ||
		((alAt(s1, 0) == alAt(s2, 0)) &&
			(alAt(s1, 14) == alAt(s2, 14)) &&
			(alAt(s1, 15) == alAt(s2, 15)) &&
			(alAt(s1, 17) == alAt(s2, 17)) &&
			alTruthy(xavCfmEqP(alAt(s1, 16), alAt(s2, 16))) &&
			(alAt(s1, 1) == alAt(s2, 1)) &&
			(alAt(s1, 2) == alAt(s2, 2)) &&
			(alAt(s1, 3) == alAt(s2, 3)) &&
			(alAt(s1, 4) == alAt(s2, 4)) &&
			(alAt(s1, 5) == alAt(s2, 5)) &&
			(alAt(s1, 8) == alAt(s2, 8)) &&
			(alAt(s1, 9) == alAt(s2, 9)) &&
			(alAt(s1, 12) == alAt(s2, 12)) &&
			(alAt(s1, 13) == alAt(s2, 13)) &&
			alTruthy(xavAmirSoffsEqP(alAt(s1, 7), alAt(s2, 7))) &&
			alTruthy(xavRslotsEqP(alAt(s1, 6), alAt(s2, 6))) &&
			alTruthy(xavFpmEqP(alAt(s1, 10), alAt(s2, 10))) &&
			alTruthy(xavUbndEqP(alAt(s1, 11), alAt(s1, 12), alAt(s2, 11), alAt(s2, 12)))))
}

// Merge AIR MIR states at CFG join: rsp, framed(1), has-pushi(2), rbp-saved(4), saved-cs(56), nslots and the catch
// records this function installed (fpm key 35) MUST match! The dirty bits (448) and the freed-header flag (32768, set
// by `mov rsp, rbp`) join by union.
func xavAmirStMerge(old XaiAmirSt, new_2 XaiAmirSt, fnName string, blk int64) (bool, any) {
	rsp1 := alAt(old, 0)
	rsp2 := alAt(new_2, 0)
	ns1 := alAt(old, 1)
	ns2 := alAt(new_2, 1)
	fl1 := alAt(old, 2)
	fl2 := alAt(new_2, 2)
	fpm1 := alAt(old, 10)
	fpm2 := alAt(new_2, 10)
	if (!(rsp1 == rsp2)) {
		return nil, alCat(fnName, " blk#", alStr(blk), ": MIR stack depth mismatch at merge (", alStr(rsp1), " vs ", alStr(rsp2), ")")
	} else if (!((fl1 & 1087) == (fl2 & 1087))) {
		return nil, alCat(fnName, " blk#", alStr(blk), ": MIR frame state mismatch at merge (", alStr((fl1 & 1087)), " vs ", alStr((fl2 & 1087)), ")")
	} else if (alTruthy(xavFlagPm(fl1, 2)) && (!(ns1 == ns2)) && (!(alTruthy(xavFlagPm(fl1, 1024))))) {
		return nil, alCat(fnName, " blk#", alStr(blk), ": MIR nslots mismatch at merge (", alStr(ns1), " vs ", alStr(ns2), ")")
	} else if (!(alTruthy(xavAmirSoffsEqP(alAt(old, 7), alAt(new_2, 7))))) {
		return nil, alCat(fnName, " blk#", alStr(blk), ": MIR saved-root slot offsets mismatch at merge")
	} else if ((!(alEq(fpm1, fpm2))) &&
		(!((alLen(fpm1) == 0) && (alLen(fpm2) == 0))) &&
		(!(alEqual(alMapGetOr(fpm1, 35, nil), alMapGetOr(fpm2, 35, nil))))) {
		return nil, alCat(fnName, " blk#", alStr(blk), ": MIR catch record nesting mismatch at merge")
	} else if ((!(alEq(fpm1, fpm2))) &&
		(!((alLen(fpm1) == 0) && (alLen(fpm2) == 0))) &&
		(!(alMapGetOr(fpm1, 38, 0) == alMapGetOr(fpm2, 38, 0)))) {
		return nil, alCat(fnName, " blk#", alStr(blk), ": MIR no-heap-regs frame header mismatch at merge")
	} else if ((!(alEq(fpm1, fpm2))) &&
		(!((alLen(fpm1) == 0) && (alLen(fpm2) == 0))) &&
		(!((alMapGetOr(fpm1, 39, 0) & 3) == (alMapGetOr(fpm2, 39, 0) & 3)))) {
		return nil, alCat(fnName, " blk#", alStr(blk), ": MIR no-heap-regs saved-reg state mismatch at merge")
	} else {
		structFl := (fl1 & 1087)
		dirtyFl := ((fl1 | fl2) & 33216)
		proFl := ((fl1 & fl2) & 31232)
		mfl := ((structFl | (dirtyFl | proFl)) | alWrap(alShl(func() any { if (xavHi(fl1) > xavHi(fl2)) { return xavHi(fl1) }; return xavHi(fl2) }(), 16)))
		mns := func() any { if (ns2 < ns1) { return ns2 }; return ns1 }()
		mam := (alAt(old, 3) & alAt(new_2, 3))
		mb1 := (alAt(old, 4) & alAt(new_2, 4))
		mvk := xavVkJoin(alAt(old, 5), alAt(new_2, 5))
		mrs := xavRslotsMerge(alAt(old, 6), alAt(new_2, 6))
		maux := (alAt(old, 8) & alAt(new_2, 8))
		mnfx := (alAt(old, 9) | alAt(new_2, 9))
		mfpm := xavFpmMerge(fpm1, fpm2)
		mcd := xavCdJoin(alAt(old, 13), alAt(new_2, 13))
		mub, mum := xavUbndMerge(alAt(old, 11), alAt(old, 12), alAt(new_2, 11), alAt(new_2, 12))
		mca, mcb, mcm, mce := xavAmirCfiJoin(old, new_2)
		if ((mns == ns1) &&
			(mfl == fl1) &&
			(mam == alAt(old, 3)) &&
			(mb1 == alAt(old, 4)) &&
			(mvk == alAt(old, 5)) &&
			(maux == alAt(old, 8)) &&
			(mnfx == alAt(old, 9)) &&
			(mum == alAt(old, 12)) &&
			(mcd == alAt(old, 13)) &&
			alEq(mrs, alAt(old, 6)) &&
			alEq(mfpm, fpm1) &&
			alEq(mub, alAt(old, 11)) &&
			(mca == alAt(old, 14)) &&
			(mcb == alAt(old, 15)) &&
			alEq(mcm, alAt(old, 16)) &&
			(mce == alAt(old, 17))) {
			return true, old
		} else {
			return true, []any{
				rsp1,
				mns,
				mfl,
				mam,
				mb1,
				mvk,
				mrs,
				alAt(old, 7),
				maux,
				mnfx,
				mfpm,
				mub,
				mum,
				mcd,
				mca,
				mcb,
				mcm,
				mce,
			}
		}
	}
}

// Running-count AIR frames (xa-be-x64-gcd, flag bit 1024): mark the slots of rbp-offset range [lo, hi) below the
// active GC window (slots start at -16) and no deeper than -408 as 'uninit, freshly reserved or left unscanned across
// a GC-capable call; with KEEP-RAW, slots known raw stay raw.
func xavAmirUninitBelowWindow(lo any, hi any, nslots any, rslots any, keepRaw any) any {
	top := func() any { if (nslots > 0) { return alWrap((-8 * alWrap((nslots + 1)))) }; return -8 }()
	h := func() any { if (hi < top) { return hi }; return top }()
	l := func() any { if (lo > -408) { return lo }; return -408 }()
	if (l >= h) {
		return rslots
	} else {
		return xavUninitRangeLoop(xavAlignDown8(alWrap((h - 1))), (alWrap((l + 7)) & -8), rslots, keepRaw)
	}
}

// True when the rbp-offset byte range [lo, lo+w) overlaps a GC slot of an n-slot AIR frame (slot i at -16-8i)
// marked 'uninit: never written since reserved, or left unscanned across a GC-capable call.
func xavAmirUninitGcReadP(rslots any, lo any, w any, n any) any {
	if alEq(rslots, 0) {
		return nil
	} else {
		s := xavAlignDown8(lo)
		if (s >= alWrap((lo + w))) {
			return nil
		} else if ((s <= -16) &&
			(s >= alWrap((-8 * alWrap((n + 1))))) &&
			alEq(xavRsGet(rslots, s), alSym("uninit"))) {
			return true
		} else {
			return xavAmirUninitGcReadP(rslots, alWrap((s + 8)), alWrap((w - alWrap((alWrap((s + 8)) - lo)))), n)
		}
	}
}

// AIR GC-root window check at a GC call on overflow map `ov`.
func xavAmirRslotsBadLoop(ks any, ov XaiRslotsOv, framed any, hasPushi any, lo any, hi any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(func() any {
		v := alGet(ov, alHead(ks))
		if (alEq(v, alSym("nfx")) || alEq(v, alSym("nfx-nil")) || alEq(v, alSym("fx"))) {
			return nil
		} else if alEq(v, alSym("uninit")) {
			return xavAmirIsGcSlotP(framed, hasPushi, lo, alHead(ks))
		} else {
			return xavAmirIsGcSlotP(framed, hasPushi, hi, alHead(ks))
		}
	}()) {
		return true
	} else {
		return xavAmirRslotsBadLoop(alTail(ks), ov, framed, hasPushi, lo, hi)
	}
}

// True when an AIR GC call would scan a bad slot (see xav-amir-rslots-bad-loop); HI below LO counts as LO.
func xavAmirRslotsBadP(rslots any, framed any, hasPushi any, lo any, hi any) any {
	h := func() any { if (hi > lo) { return hi }; return lo }()
	if ((!alTruthy(framed)) || (!alTruthy(hasPushi)) || (h <= 0) || alEq(rslots, 0)) {
		return nil
	} else if numberp(rslots) {
		return xavRsWordBadP(rslots, 0, 19, lo, h)
	} else {
		return alOr(
			xavRsWordBadP(alHead(rslots), 0, 19, lo, h),
			func() any {
				return alOr(
					alAnd((h > 19), func() any { return xavRsWordBadP(alHead(alTail(rslots)), 19, 19, lo, h) }),
					func() any {
						return func() any {
							ov := alTail(alTail(rslots))
							return alAnd(
								(alLen(ov) > 0),
								func() any {
									return xavAmirRslotsBadLoop(mapKeys(ov), ov, framed, hasPushi, lo, h)
								},
							)
						}()
					},
				)
			},
		)
	}
}

// AIR running GC slot count store (142 rbp -8 c): only in a running-count frame body (bit 1024, prologue done), never
// below its saved callee roots, within the allocated stack, and never covering a raw/uninit slot (all slots below the
// new count must hold GC-safe values).
func xavAmirCountStore(ins any, st XaiAmirSt, fnName any, idx any) any {
	c := xavI3(ins)
	rsp := alAt(st, 0)
	flags := alAt(st, 2)
	soffs := alAt(st, 7)
	framed := xavFlagPm(flags, 1)
	hasPushi := xavFlagPm(flags, 2)
	if (!(alTruthy(framed) &&
		alTruthy(hasPushi) &&
		alTruthy(xavFlagPm(flags, 1024)) &&
		(!(alTruthy(xavFlagPm(flags, 512)))))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": GC slot count store outside a running-count frame body"))
	} else if (c < xavAmirSoffsCount(soffs)) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": GC slot count ", alStr(c), " below the saved callee roots"))
	} else if (c > 50) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": GC slot count ", alStr(c), " above the running-count limit 50"))
	} else if (rsp > alWrap((-8 * alWrap((c + 2))))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": GC slot count ", alStr(c), " exceeds allocated stack rsp=", alStr(rsp)))
	} else if alTruthy(xavAmirRslotsHasGcP(alAt(st, 6), framed, hasPushi, c)) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": GC slot count ", alStr(c), " covers a raw/uninit slot"))
	} else {
		return alValues(true, xavAmirMkSt(
			rsp,
			c,
			xavHiSet(flags, c),
			alAt(st, 3),
			alAt(st, 4),
			alAt(st, 5),
			alAt(st, 6),
			soffs,
			alAt(st, 8),
			alAt(st, 9),
			alAt(st, 10),
			alAt(st, 11),
			alAt(st, 12),
			alAt(st, 13),
		), nil)
	}
}

// Thread-context words that hold Alien values: aligned 8-byte slots in the GC-scanned mv-roots (232..263), root-stash
// (65480) and JEV/parse cache (69744..69799) regions plus the extra-args buffer (512..8703). Every unaligned offset
// and every other gs: word (TC base, nursery/old-space bounds, stack limit, catch chain, MV count/marker, JIT root
// table pointers, sandbox state, counters) is a raw machine word (R2-03).
func xavTcValueOffP(off int64) bool {
	return (((off & 7) == 0) &&
		(((off >= 232) && (off < 264)) ||
			((off >= 512) && (off < 8704)) ||
			((off >= 65480) && (off < 65488)) ||
			((off >= 69744) && (off < 69800))))
}

// True when a 64-bit load of `[base+disp]` through TC provenance `p` does not read an aligned Alien-value word
// (xav-tc-value-off-p through the exact TC base 'tcb): raw TC words (gs:[328] fuel, gs:[216] mv-count, nursery/FFI
// heap bounds, catch-record fields including `[ctop+24]`), unaligned TC slices and unknown offsets all load raw (2).
// local
func xavTcRawLoadP(p any, disp any) bool {
	if (p == nil) {
		return nil
	} else if (pairp(p) &&
		alEq(alHead(p), alSym("tcb")) &&
		numberp(alTail(p)) &&
		numberp(disp) &&
		(disp >= -1000000000) &&
		(disp <= 1000000000)) {
		return (!(alTruthy(xavTcValueOffP(alWrap((alTail(p) + disp))))))
	} else {
		return true
	}
}

// True when an AIR MIR load leaves a word that is never an Alien value in its destination, which must then be raw (2)
// rather than "any" (3), so it can neither enter a GC root nor serve as a header-untag base (R2-03): a frame header or
// caller-frame word (the [rbp-8] slot count, saved rbp, return address, anything above, an unaligned frame word, or any
// unframed rbp/rsp/fp-copy stack load), a frame slot still marked 'uninit since `sub rsp` reserved it (`rc-frame` nil:
// outside running-count frames, where 'uninit only ever means never written; a running-count frame also marks slots
// left unscanned across a GC call 'uninit, and the compiler legitimately keeps fixnums there), a loaded heap-object
// header word (`aux1`: provenance after the load), or a thread-context word outside xav-tc-value-off-p (both direct
// gs: and 'tcb-based loads, unaligned offsets, catch-record words and unknown TC offsets included, plus any SIB load
// with a frame- or TC-derived base or index). Covers mov-rm (2), mov-rgs (70), SIB loads (44) and lock xadd / xchg /
// cmpxchg (72..74). A load through any other raw base stays "any": the backend addresses heap fields through raw
// `lea r, [obj + off - tag]` pointers.
func xavAmirRawLoadP(ins []any, st XaiAmirSt, rcFrame bool, aux1 int64) bool {
	rsp := alAt(st, 0)
	framed := xavFlagPm(alAt(st, 2), 1)
	rslots := alAt(st, 6)
	fpm := alAt(st, 10)
	cd := alAt(st, 13)
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 70:
		return (!(alTruthy(xavTcValueOffP(nth(2, ins)))))
	case 2:
		base := nth(2, ins)
		off := nth(3, ins)
		be := xavFpBaseEa(base, rsp, framed, fpm)
		if alEq(be, alSym("raw")) {
			return true
		} else if (alTruthy(framed) && numberp(be)) {
			roff := alWrap((alWrap((be + off)) + 8))
			return ((!((roff & 7) == 0)) ||
				(roff > -16) ||
				(((!alTruthy(rcFrame)) || alTruthy(xavCdK57P(cd))) &&
					alEq(xavRsGet(rslots, roff), alSym("uninit"))))
		} else if numberp(be) {
			return true
		} else if alTruthy(xavTcRawLoadP(xavFpmTcProv(fpm, base), off)) {
			return true
		} else {
			return xavAmirHdrHasP(aux1, nth(1, ins))
		}
	case 44, 187:
		return ((!(xavFpBaseEa(nth(2, ins), rsp, framed, fpm) == nil)) ||
			(!(xavFpBaseEa(nth(3, ins), rsp, framed, fpm) == nil)) ||
			(!(xavFpmTcProv(fpm, nth(2, ins)) == nil)) ||
			(!(xavFpmTcProv(fpm, nth(3, ins)) == nil)))
	case 72, 73, 74:
		return ((!(xavFpBaseEa(nth(1, ins), rsp, framed, fpm) == nil)) ||
			alTruthy(xavTcRawLoadP(xavFpmTcProv(fpm, nth(1, ins)), nth(2, ins))))
	default:
		return nil
	}
}

// Runtime helpers proven to always return a tagged 61-bit fixnum (low 3 bits == 0, never nil, pointer, or BigInt),
// so AIR MIR sets `aux.fx` on `rax` after calling them (allowing `imul` by an odd immediate to stay tagged).
func xavRtFxRetP(tgt any) bool {
	if (!(stringp(tgt) && (alLen(tgt) >= 8) && alTruthy(stringEqAt(tgt, 0, "rt_b_")))) {
		return nil
	} else {
		__xar_case_k := alAt(tgt, 5)
		switch __xar_case_k {
		case 99:
			return alEqual(tgt, "rt_b_char_code_at")
		case 102:
			return (alEqual(tgt, "rt_b_f64_vec_len") ||
				alEqual(tgt, "rt_b_f32_vec_len") ||
				alEqual(tgt, "rt_b_fx_add") ||
				alEqual(tgt, "rt_b_fx_sub") ||
				alEqual(tgt, "rt_b_fx_mul") ||
				alEqual(tgt, "rt_b_fx_div") ||
				alEqual(tgt, "rt_b_fx_mod") ||
				alEqual(tgt, "rt_b_fxand") ||
				alEqual(tgt, "rt_b_fxor") ||
				alEqual(tgt, "rt_b_fxxor") ||
				alEqual(tgt, "rt_b_fxshl") ||
				alEqual(tgt, "rt_b_fxshr"))
		case 105:
			return (alEqual(tgt, "rt_b_i64_vec_len") ||
				alEqual(tgt, "rt_b_i32_vec_len") ||
				alEqual(tgt, "rt_b_i32_vec_ref"))
		case 108:
			return (alEqual(tgt, "rt_b_len") || alEqual(tgt, "rt_b_length"))
		case 109:
			return alEqual(tgt, "rt_b_map_len")
		case 112:
			return alEqual(tgt, "rt_b_pvec_len")
		case 115:
			return (alEqual(tgt, "rt_b_string_length") ||
				alEqual(tgt, "rt_b_slice_len") ||
				alEqual(tgt, "rt_b_slice_ref"))
		case 117:
			return (alEqual(tgt, "rt_b_u8_vec_len") || alEqual(tgt, "rt_b_u8_vec_ref"))
		case 118:
			return alEqual(tgt, "rt_b_vec_len")
		default:
			return nil
		}
	}
}

// Destination register of an xav-amir-raw-load-p load: cmpxchg (74) leaves the old value in rax.
func xavAmirLoadDst(ins []any) int64 {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 74:
		return 0
	case 72, 73:
		return nth(3, ins)
	default:
		return nth(1, ins)
	}
}

// Update value-kind, raw-slots & nfx for AIR MIR non-call instructions (handles R5 140..150 & l.tag add-ri on alloc-ptr!)
func xavAmirUpdateVkind(ins []any, prevIns any, prevVk int64, prevAux int64, prevNfx int64, rsp int64, framed bool, hasPushi bool, nslots int64, amask int64, aux int64, vk int64, rslots XaiRslotsMap, nfx int64, codeLbls XaiStrSet, fpm XaiFpMap, cd int64) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1:
		d := xavI1(ins)
		s := xavI2(ins)
		return alValues(xavVkSet(vk, d, xavVkGet(vk, s)), rslots, xavNfxPut(nfx, d, xavNfxP(nfx, s)))
	case 4:
		d := xavI1(ins)
		imm := xavI2(ins)
		isNil := alEqual(imm, 7)
		return alValues(xavVkSet(
			vk,
			d,
			func() any { if (alTruthy(isNil) || alEqual(alMod(imm, 8), 0)) { return 1 }; return 2 }(),
		), rslots, xavNfxPut(nfx, d, isNil))
	case 140:
		d := xavI2(ins)
		return alValues(xavVkSet(vk, d, 2), rslots, xavNfxClr(nfx, d))
	case 141, 143, 245:
		d := xavI1(ins)
		return alValues(xavVkSet(vk, d, 2), rslots, xavNfxClr(nfx, d))
	case 145:
		d := xavI2(ins)
		return alValues(xavVkSet(vk, d, 2), rslots, xavNfxClr(nfx, d))
	case 16:
		d := xavI1(ins)
		lbl := xavI2(ins)
		if alTruthy(xavAmirRripValLblP(lbl, codeLbls)) {
			return xavUpdateVkind(
				ins,
				prevIns,
				prevVk,
				prevNfx,
				rsp,
				framed,
				nslots,
				vk,
				rslots,
				nil,
				nfx,
				codeLbls,
				fpm,
			)
		} else {
			return alValues(xavVkSet(vk, d, 2), rslots, xavNfxClr(nfx, d))
		}
	case 142:
		base := xavI1(ins)
		off := xavI2(ins)
		imm := xavI3(ins)
		be := xavFpBaseEa(base, rsp, framed, fpm)
		if (alTruthy(framed) && numberp(be)) {
			roff := alWrap((alWrap((be + off)) + 8))
			if (((roff & 7) == 0) && (roff <= -16)) {
				nv := func() any {
					if alEqual(imm, 7) {
						if alTruthy(xavCdNp60P(cd)) {
							return alSym("nfx-nil")
						} else {
							return alSym("nfx")
						}
					} else if alEqual(alMod(imm, 8), 0) {
						return alSym("fx")
					} else {
						return true
					}
				}()
				return alValues(vk, xavRsPut(rslots, roff, nv), nfx)
			} else {
				return alValues(vk, xavAmirTaintStoreRange(roff, alWrap((roff + 8)), rslots), nfx)
			}
		} else {
			return alValues(vk, rslots, nfx)
		}
	case 148:
		dst := xavI1(ins)
		base := xavI2(ins)
		idx := xavI3(ins)
		scale := xavI4(ins)
		disp := xavI5(ins)
		bk := xavVkGet(vk, base)
		sh3 := ((scale == 3) && (!(alTruthy(xavAmirAdrRegP(idx, amask, aux, fpm, cd)))))
		ik := func() any { if alTruthy(sh3) { return 1 }; return xavVkGet(vk, idx) }()
		infx := func() any { if alTruthy(sh3) { return nil }; return xavNfxP(nfx, idx) }()
		k := func() any {
			if ((bk == 2) ||
				(ik == 2) ||
				alTruthy(xavNfxP(nfx, base)) ||
				alTruthy(infx) ||
				(!((disp & 7) == 0))) {
				return 2
			} else if ((bk == 1) && (ik == 1)) {
				return 1
			} else {
				return 3
			}
		}()
		return alValues(xavVkSet(vk, dst, k), rslots, xavNfxClr(nfx, dst))
	case 150:
		return alValues(vk, rslots, nfx)
	case 31:
		d := xavI1(ins)
		imm := xavI2(ins)
		if ((!(alEqual(imm, 0))) &&
			(alTruthy(xavAmirNfxPtrP(nfx, cd, d)) || alTruthy(xavAmirAdrRegP(d, amask, aux, fpm, cd)))) {
			return alValues(xavVkSet(vk, d, 2), rslots, xavNfxClr(nfx, d))
		} else {
			return xavUpdateVkind(
				ins,
				prevIns,
				prevVk,
				prevNfx,
				rsp,
				framed,
				nslots,
				vk,
				rslots,
				nil,
				nfx,
				codeLbls,
				fpm,
			)
		}
	case 34:
		d := xavI1(ins)
		cnt := (xavI2(ins) & 63)
		if ((!(cnt == 0)) && alTruthy(xavAmirAdrRegP(d, amask, aux, fpm, cd))) {
			return alValues(xavVkSet(vk, d, 2), rslots, xavNfxClr(nfx, d))
		} else {
			return xavUpdateVkind(
				ins,
				prevIns,
				prevVk,
				prevNfx,
				rsp,
				framed,
				nslots,
				vk,
				rslots,
				nil,
				nfx,
				codeLbls,
				fpm,
			)
		}
	case 77:
		d := xavI1(ins)
		s := xavI2(ins)
		imm := xavI3(ins)
		if ((!(alEqual(imm, 0))) && alTruthy(xavAmirAdrRegP(s, amask, aux, fpm, cd))) {
			return alValues(xavVkSet(vk, d, 2), rslots, xavNfxClr(nfx, d))
		} else {
			return xavUpdateVkind(
				ins,
				prevIns,
				prevVk,
				prevNfx,
				rsp,
				framed,
				nslots,
				vk,
				rslots,
				nil,
				nfx,
				codeLbls,
				fpm,
			)
		}
	case 12:
		dst := xavI1(ins)
		imm := xavI2(ins)
		if ((imm == 8) &&
			(!(prevIns == nil)) &&
			(alHead(prevIns) == 35) &&
			(xavI1(prevIns) == dst) &&
			(xavI2(prevIns) == 8) &&
			alTruthy(xavAmirHdrHasP(prevAux, dst))) {
			return alValues(xavVkSet(vk, dst, 1), rslots, xavNfxClr(nfx, dst))
		} else {
			return xavUpdateVkind(
				ins,
				prevIns,
				prevVk,
				prevNfx,
				rsp,
				framed,
				nslots,
				vk,
				rslots,
				nil,
				nfx,
				codeLbls,
				fpm,
			)
		}
	case 26:
		d := xavI1(ins)
		s := xavI2(ins)
		isBad := alOr(
			xavAmirNfxPtrP(nfx, cd, d),
			func() any {
				return alOr(
					xavAmirNfxPtrP(nfx, cd, s),
					func() any {
						return alOr(
							xavAmirAdrRegP(d, amask, aux, fpm, cd),
							func() any {
								return xavAmirAdrRegP(s, amask, aux, fpm, cd)
							},
						)
					},
				)
			},
		)
		isFxAnd := alAnd(
			(!alTruthy(isBad)),
			func() any {
				return alOr(xavAmirFxHasP(aux, d), func() any { return xavAmirFxHasP(aux, s) })
			},
		)
		if alTruthy(isBad) {
			return alValues(xavVkSet(vk, d, 2), rslots, xavNfxClr(nfx, d))
		} else if alTruthy(isFxAnd) {
			return alValues(xavVkSet(vk, d, 1), rslots, xavNfxClr(nfx, d))
		} else {
			return xavUpdateVkind(
				ins,
				prevIns,
				prevVk,
				prevNfx,
				rsp,
				framed,
				nslots,
				vk,
				rslots,
				nil,
				nfx,
				codeLbls,
				fpm,
			)
		}
	case 37:
		d := xavI1(ins)
		s := xavI2(ins)
		isAdr := alOr(
			xavAmirAdrRegP(d, amask, aux, fpm, cd),
			func() any {
				return xavAmirAdrRegP(s, amask, aux, fpm, cd)
			},
		)
		isFxProd := alAnd(
			(!alTruthy(isAdr)),
			func() any {
				return alOr(
					xavAmirFxHasP(aux, d),
					func() any {
						return alOr(xavAmirFxHasP(aux, s), func() any { return xavAmirDecProdP(aux, vk, nfx, d, s) })
					},
				)
			},
		)
		if alTruthy(isAdr) {
			return alValues(xavVkSet(vk, d, 2), rslots, xavNfxClr(nfx, d))
		} else if alTruthy(isFxProd) {
			return alValues(xavVkSet(vk, d, 1), rslots, xavNfxClr(nfx, d))
		} else {
			return xavUpdateVkind(
				ins,
				prevIns,
				prevVk,
				prevNfx,
				rsp,
				framed,
				nslots,
				vk,
				rslots,
				nil,
				nfx,
				codeLbls,
				fpm,
			)
		}
	case 11:
		dst := xavI1(ins)
		imm := xavI2(ins)
		if ((!((amask & xavBitm(dst)) == 0)) && (imm >= 1) && (imm <= 6)) {
			return alValues(xavVkSet(vk, dst, 1), rslots, xavNfxSet(nfx, dst))
		} else {
			return xavUpdateVkind(
				ins,
				prevIns,
				prevVk,
				prevNfx,
				rsp,
				framed,
				nslots,
				vk,
				rslots,
				nil,
				nfx,
				codeLbls,
				fpm,
			)
		}
	case 14:
		dst := xavI1(ins)
		base := xavI2(ins)
		disp := xavI3(ins)
		if ((!((amask & xavBitm(base)) == 0)) && numberp(disp) && (disp >= 1) && (disp <= 6)) {
			return alValues(xavVkSet(vk, dst, 1), rslots, xavNfxSet(nfx, dst))
		} else if ((disp == -8) &&
			(!(prevIns == nil)) &&
			(alHead(prevIns) == 35) &&
			(xavI1(prevIns) == base) &&
			(xavI2(prevIns) == 8) &&
			alTruthy(xavAmirHdrHasP(prevAux, base))) {
			return alValues(xavVkSet(vk, dst, 1), rslots, xavNfxClr(nfx, dst))
		} else if ((base == 12) && ((amask & 4096) == 0)) {
			return xavAmirVkLeaBorrowedR12(dst, disp, prevIns, vk, rslots, nfx, codeLbls)
		} else {
			return xavUpdateVkind(
				ins,
				prevIns,
				prevVk,
				prevNfx,
				rsp,
				framed,
				nslots,
				vk,
				rslots,
				nil,
				nfx,
				codeLbls,
				fpm,
			)
		}
	case 2:
		dst := xavI1(ins)
		base := xavI2(ins)
		off := xavI3(ins)
		be := xavFpBaseEa(base, rsp, framed, fpm)
		if alEq(be, alSym("raw")) {
			return alValues(xavVkSet(vk, dst, 2), rslots, xavNfxClr(nfx, dst))
		} else if (alTruthy(framed) && numberp(be)) {
			roff := alWrap((alWrap((be + off)) + 8))
			return alValues(xavVkSet(
				vk,
				dst,
				xavFrameLoadKind(roff, -16, rslots, xavAmirIsGcSlotP(framed, hasPushi, nslots, roff)),
			), rslots, xavNfxPut(
				nfx,
				dst,
				alAnd(
					((roff & 7) == 0),
					func() any {
						return func() any {
							rt := xavRsGet(rslots, roff)
							return (alEq(rt, alSym("nfx")) || alEq(rt, alSym("nfx-nil")))
						}()
					},
				),
			))
		} else if numberp(be) {
			return alValues(xavVkSet(vk, dst, 2), rslots, xavNfxClr(nfx, dst))
		} else {
			return alValues(xavVkSet(vk, dst, 3), rslots, xavNfxClr(nfx, dst))
		}
	case 3:
		b := xavI1(ins)
		if (alTruthy(xavFpmBareP(fpm)) && (!(b == 4)) && (!(b == 5))) {
			return alValues(vk, rslots, nfx)
		} else {
			return xavAmirVkMovMr(ins, rsp, framed, amask, aux, vk, rslots, nfx, fpm, cd)
		}
	default:
		return xavAmirUpdateVkindB(
			ins,
			prevIns,
			prevVk,
			prevAux,
			prevNfx,
			rsp,
			framed,
			hasPushi,
			nslots,
			amask,
			aux,
			vk,
			rslots,
			nfx,
			codeLbls,
			fpm,
			cd,
		)
	}
}

// Continues xav-amir-update-vkind for partial, lock RMW and float/SIMD stores over AIR slots; others defer to xav-update-vkind.
// local
func xavAmirUpdateVkindB(ins []any, prevIns any, prevVk int64, prevAux int64, prevNfx int64, rsp int64, framed bool, hasPushi bool, nslots int64, amask int64, aux int64, vk int64, rslots XaiRslotsMap, nfx int64, codeLbls XaiStrSet, fpm XaiFpMap, cd int64) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 39, 144, 136:
		return xavAmirVkPartialMr(
			ins,
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 136:
					return 4
				case 144:
					return 2
				default:
					return 1
				}
			}(),
			rsp,
			framed,
			amask,
			aux,
			vk,
			rslots,
			nfx,
			fpm,
			cd,
		)
	case 72, 73, 74:
		base := xavI1(ins)
		off := xavI2(ins)
		src := xavI3(ins)
		d := func() any { if (op == 74) { return 0 }; return src }()
		be := xavFpBaseEa(base, rsp, framed, fpm)
		fp := alAnd(framed, func() any { return numberp(be) })
		roff := func() any { if alTruthy(fp) { return alWrap((alWrap((be + off)) + 8)) }; return 0 }()
		lk := func() any {
			if alEq(be, alSym("raw")) {
				return 2
			} else if alTruthy(fp) {
				return xavFrameLoadKind(roff, -16, rslots, xavAmirIsGcSlotP(framed, hasPushi, nslots, roff))
			} else if numberp(be) {
				return 2
			} else {
				return 3
			}
		}()
		dk := func() any { if (op == 74) { return xavVkJoin1(lk, xavVkGet(vk, 0)) }; return lk }()
		ln := alAnd(
			fp,
			func() any {
				return alAnd(
					((roff & 7) == 0),
					func() any {
						return func() any {
							rt := xavRsGet(rslots, roff)
							return (alEq(rt, alSym("nfx")) || alEq(rt, alSym("nfx-nil")))
						}()
					},
				)
			},
		)
		dnfx := func() any { if (op == 74) { return alOr(ln, func() any { return xavNfxP(nfx, 0) }) }; return ln }()
		nrslots := func() any { if alTruthy(fp) { return xavAmirRmwRslots(op, roff, src, amask, aux, nfx, rslots, fpm, cd) }; return rslots }()
		return alValues(xavVkSet(vk, d, dk), nrslots, xavNfxPut(nfx, d, dnfx))
	case 96, 98, 107, 115, 122, 128, 151:
		base := xavI1(ins)
		off := xavI2(ins)
		width := func() any {
			__xar_case_k_2 := op
			switch __xar_case_k_2 {
			case 115:
				return 4
			case 96:
				return 8
			case 98, 151:
				return 16
			default:
				return 32
			}
		}()
		be := xavFpBaseEa(base, rsp, framed, fpm)
		if (alTruthy(framed) && numberp(be)) {
			roff := alWrap((alWrap((be + off)) + 8))
			if ((op == 96) && ((roff & 7) == 0) && (roff <= -16)) {
				return alValues(vk, xavRsPut(
					rslots,
					roff,
					func() any { if alTruthy(xavCdK57P(cd)) { return alSym("adr") }; return true }(),
				), nfx)
			} else {
				r1 := xavAmirTaintStoreRange(roff, alWrap((roff + width)), rslots)
				return alValues(vk, func() any { if (!alTruthy(xavCdK57P(cd))) { return r1 }; return xavAmirAdrStoreRange(xavAlignDown8(roff), alWrap((roff + width)), r1) }(), nfx)
			}
		} else {
			return alValues(vk, rslots, nfx)
		}
	case 63, 64:
		r := xavI1(ins)
		if (alTruthy(xavAmirAdrRegP(0, amask, aux, fpm, cd)) ||
			alTruthy(xavAmirAdrRegP(r, amask, aux, fpm, cd))) {
			return alValues(xavVkSet(xavVkSet(vk, 0, 2), 2, 2), rslots, xavNfxClr(xavNfxClr(nfx, 0), 2))
		} else {
			return xavUpdateVkind(
				ins,
				prevIns,
				prevVk,
				prevNfx,
				rsp,
				framed,
				nslots,
				vk,
				rslots,
				nil,
				nfx,
				codeLbls,
				fpm,
			)
		}
	default:
		return xavUpdateVkind(
			ins,
			prevIns,
			prevVk,
			prevNfx,
			rsp,
			framed,
			nslots,
			vk,
			rslots,
			nil,
			nfx,
			codeLbls,
			fpm,
		)
	}
}

// GPR whose value `ins` copies out of the general registers into memory, a push slot or an XMM register, or -1:
// every GPR store (qword, dword, word and byte, rip-relative, gs:, indexed, xadd/xchg/cmpxchg), push, and the
// GPR-to-XMM movq/cvtsi2sd (79/92). A frame address copied there would reload with no frame provenance.
func xavAmirEscapeSrc(ins []any) int64 {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 3, 39, 41, 43, 45, 188, 190, 248, 72, 73, 74, 136, 144:
		return xavI3(ins)
	case 17, 71, 79, 92, 259:
		return xavI2(ins)
	case 18:
		return xavI1(ins)
	case 243, 244:
		return 0
	default:
		return -1
	}
}

// The only frame addresses a GPR may hand out: the canonical prologue `push rbp` (the caller's frame pointer, checked
// by the push rules), rbp and rsp saved into the free catch record h.catch.enter fills (`[slot+8]` and `[slot+16]`
// through an exact 'cslot base, see xav-fpm-tc-kind; never a copy, a lea result or another register), and the
// multi-value marker `gs:[224]` set to the caller's post-return rsp (exactly entry_rsp + 8).
func xavAmirEscapeAllowedP(ins []any, rsp int64, framed bool, fpm XaiFpMap) bool {
	op := alHead(ins)
	if (op == 18) {
		return (xavI1(ins) == 5)
	} else if (op == 3) {
		return (alEq(xavFpmTcKind(fpm, xavI1(ins)), alSym("cslot")) &&
			((alEqual(xavI2(ins), 8) && (xavI3(ins) == 5)) ||
				(alEqual(xavI2(ins), 16) && (xavI3(ins) == 4))))
	} else if (op == 71) {
		return (alEqual(xavI1(ins), 224) && alEqual(xavFpBaseEa(xavI2(ins), rsp, framed, fpm), 8))
	} else {
		return nil
	}
}

// Frame-escape check: "", or why `ins` copies a frame-derived GPR out of the register file outside
// xav-amir-escape-allowed-p (its reload, pop or XMM round trip would carry no frame provenance).
func xavAmirEscapeErr(ins []any, rsp int64, framed bool, fpm XaiFpMap) string {
	src := xavAmirEscapeSrc(ins)
	if (src < 0) {
		return ""
	} else if (xavFpBaseEa(src, rsp, framed, fpm) == nil) {
		return ""
	} else if alTruthy(xavAmirEscapeAllowedP(ins, rsp, framed, fpm)) {
		return ""
	} else if (alHead(ins) == 18) {
		return "frame-derived address escapes through push"
	} else if ((alHead(ins) == 79) || (alHead(ins) == 92) || (alHead(ins) == 259)) {
		return "frame-derived address escapes into an XMM register"
	} else {
		return "frame-derived address escapes through a memory store"
	}
}

// TC escape check: "" or why `ins` copies a TC-derived GPR (any kind, offset or 'raw) out of the register file,
// where a reload, pop or XMM round trip would carry no TC provenance. The only exits are the h.catch.enter prev link
// (an exact 'ctop stored at `[cslot+0]`) and gs:[208] (xav-amir-implicit-mem-err admits only an exact 'cslot or
// 'cprev there).
func xavAmirTcEscapeErr(ins []any, fpm XaiFpMap) string {
	if alTruthy(xavFpmBareP(fpm)) {
		return ""
	} else {
		src := xavAmirEscapeSrc(ins)
		op := alHead(ins)
		if (src < 0) {
			return ""
		} else if (xavFpmTcProv(fpm, src) == nil) {
			return ""
		} else if ((op == 3) &&
			alEq(xavFpmTcKind(fpm, xavI1(ins)), alSym("cslot")) &&
			alEqual(xavI2(ins), 0) &&
			alEq(xavFpmTcKind(fpm, src), alSym("ctop"))) {
			return ""
		} else if ((op == 71) && alEqual(xavI1(ins), 208)) {
			return ""
		} else if (op == 18) {
			return "thread-context address escapes through push"
		} else if ((op == 79) || (op == 92) || (op == 259)) {
			return "thread-context address escapes into an XMM register"
		} else {
			return "thread-context address escapes through a memory store"
		}
	}
}

// True when unprivileged MIR store `ins` (through a 'tcb base, or directly with `gs:` op 71/150) may write the
// thread-context bytes `[off, off+w)`: mv-count and mv-marker gs:[216..232) (a write there forgets the multi-value
// proofs, xav-amir-step-inst), mv-roots gs:[232..264), the sandbox fuel gs:[328] only as the direct qword `mov` the
// fuel tick makes (whose value xav-amir-cfi-sink-err requires to be the current fuel minus a positive immediate, so
// guest code can never reset or raise its budget), extra-args gs:[512..8704),
// extra-argc gs:[200] only as an immediate qword count in 0..1024 (every collection scans gs:[512 .. 512 + 8*count) as
// roots, so a larger count would make it scan the catch records, the arena stack and memory past the TC block), and,
// as the direct qword stores of exactly r12 / r13 that `call.ext` makes, the FFI heap pointer and limit gs:[70016] /
// gs:[70024]. Every other byte is runtime state no unprivileged code may write: the TC base, the GC heap words, the
// sandbox mode, budgets and xa-try / rt_sb_longjmp unwind record gs:[320..512) (saved rbp, rsp, rip, rbx, r14, r15),
// the capability mask, the stack limits, the actor hook and arena words, both catch-record stacks and the FFI frame
// chain; gs:[208] has its own catch-record rules.
func xavTcWritableP(ins []any, off int64, w int64) bool {
	op := alHead(ins)
	end := alWrap((off + w))
	imm := func() any {
		if (op == 150) {
			return nth(2, ins)
		} else if (op == 142) {
			return nth(3, ins)
		} else {
			return nil
		}
	}()
	return (((off >= 216) && (end <= 264)) ||
		((op == 71) && (off == 328)) ||
		((off >= 512) && (end <= 8704)) ||
		((off == 200) && (w == 8) && numberp(imm) && (imm >= 0) && (imm <= 1024)) ||
		((op == 71) && (off == 70016) && alEqual(nth(2, ins), 12)) ||
		((op == 71) && (off == 70024) && alEqual(nth(2, ins), 13)))
}

// True when the `w` thread-context bytes at `off` overlap extra-argc gs:[200], the GC root count of extra-args.
// local
func xavTcArgcOverlapP(off int64, w int64) bool {
	return ((off < 208) && (alWrap((off + w)) > 200))
}

// Write check for a `w`-byte store at `[base+disp]` through a TC-derived base: "" or why it is refused. An unknown
// base, offset or displacement fails closed, and so does any write into an active catch record ('ctop, 'cprev);
// through 'tcb a write may not touch gs:[0], the catch chain gs:[208], either catch-record stack, bytes outside the
// 128 KiB TC block or any other word outside xav-tc-writable-p; through 'cslot it must fill one field of the free
// record as h.catch.enter does (xav-amir-cslot-write-err).
func xavAmirTcWriteErr(ins []any, base int64, disp any, w int64, fpm XaiFpMap, hlblP bool) string {
	p := xavFpmTcProv(fpm, base)
	if (p == nil) {
		return ""
	} else if ((!pairp(p)) ||
		(!numberp(alTail(p))) ||
		(!(numberp(disp) && (disp >= -1000000000) && (disp <= 1000000000)))) {
		return "store through thread-context address of unknown offset"
	} else {
		e := alWrap((alTail(p) + disp))
		end := alWrap((e + w))
		if alEq(alHead(p), alSym("tcb")) {
			if ((e < 8) && (end > 0)) {
				return "forbidden write to thread-context base gs:[0]"
			} else if ((e < 216) && (end > 208)) {
				return "catch chain gs:[208] set to a value that is not a catch record"
			} else if alTruthy(xavTcCatchStackOverlapP(e, w)) {
				return "forbidden write into the catch-record stack through gs:[0]"
			} else if ((e < 0) || (end > 131072)) {
				return "store through thread-context address outside the TC block"
			} else if alTruthy(xavTcWritableP(ins, e, w)) {
				return ""
			} else if alTruthy(xavTcArgcOverlapP(e, w)) {
				return "extra-argc gs:[200] set to anything but an immediate count in 0..1024"
			} else {
				return alCat("forbidden write to private thread-context slot gs:[", alStr(e), "] through gs:[0]")
			}
		} else if alEq(alHead(p), alSym("cslot")) {
			return xavAmirCslotWriteErr(ins, e, w, fpm, hlblP)
		} else {
			return "forbidden write into an active catch record"
		}
	}
}

// Free catch-record write check at record offset `e` (`w` bytes) through 'cslot: only a qword `mov` filling one of the
// four h.catch.enter fields with its value, the prev link (an exact 'ctop), rbp, rsp or the handler (`hlbl-p`: a local
// code label materialized by lea-rip earlier in the block, which xav-amir-exec-blk gives a catch edge), so an unwind
// can neither restore a forged rbp/rsp nor resume at an unverified address on this frame's stack; and only once the
// free slot is proven inside the catch-record stack (fpm key 34 'cbound: the chain is empty, or the h.catch.enter
// depth check passed, xav-amir-cbound-blk), so a record never lands on the TC words past the stack's end.
func xavAmirCslotWriteErr(ins []any, e int64, w int64, fpm XaiFpMap, hlblP bool) string {
	src := func() any { if (alHead(ins) == 3) { return nth(3, ins) }; return -1 }()
	if ((src < 0) || (!(w == 8))) {
		return "malformed write into the free catch record"
	} else if ((e == 0) && (!(alEq(xavFpmTcKind(fpm, src), alSym("ctop"))))) {
		return "catch record prev link is not the catch chain top"
	} else if ((e == 8) && (!(src == 5))) {
		return "catch record saved rbp is not rbp"
	} else if ((e == 16) && (!(src == 4))) {
		return "catch record saved rsp is not rsp"
	} else if ((e == 24) && (!alTruthy(hlblP))) {
		return "catch record handler is not a local code label"
	} else if (!((e == 0) || (e == 8) || (e == 16) || (e == 24))) {
		return "malformed write into the free catch record"
	} else if (!(alEq(alMapGetOr(fpm, 34, nil), alSym("cbound")))) {
		return "catch record slot not proven inside the catch-record stack (missing catch depth check)"
	} else {
		return ""
	}
}

// Install check for gs:[208] := the free 'cslot: "" when all four h.catch.enter fields of this record were written
// since gs:[208] last changed (fpm key 33, xav-amir-cslot-fill-step) and its saved rsp is the rsp at the lea-rip of
// its handler; else why not, since an unwind would restore a stale rbp/rsp/handler or an rsp the handler was not
// materialized for.
func xavAmirCslotInstallErr(fpm XaiFpMap) string {
	fs := alMapGetOr(fpm, 33, nil)
	if (!(pairp(fs) && alEqual(nth(0, fs), 15))) {
		return "catch record installed before its four h.catch.enter fields were written"
	} else if (!(alEqual(nth(1, fs), nth(2, fs)))) {
		return "catch record saved rsp differs from the rsp of its handler's catch edge"
	} else {
		return ""
	}
}

// Fill state of the free catch record after `ins` (fpm key 33, `(mask saved-rsp handler-rsp handler-label)`), from the
// state `fpm` before it into `fpm1`: a `mov` through a 'cslot base (already checked by xav-amir-cslot-write-err)
// records the h.catch.enter field it filled (bit 1 prev link, 2 rbp, 4 rsp, 8 handler), the rsp it saved, and for the
// handler the rsp at its lea-rip and its local label (the 4th and 3rd elements of the synthetic lea-rip `prev-ins`,
// xav-amir-lrip-prev), which xav-amir-cstack-step pushes on the catch stack at the install.
func xavAmirCslotFillStep(ins []any, prevIns any, rsp int64, fpm XaiFpMap, fpm1 XaiFpMap) XaiFpMap {
	p := func() any { if (alHead(ins) == 3) { return xavFpmTcProv(fpm, nth(1, ins)) }; return nil }()
	disp := nth(2, ins)
	if (!(pairp(p) &&
		alEq(alHead(p), alSym("cslot")) &&
		numberp(alTail(p)) &&
		numberp(disp) &&
		(disp >= -1000000000) &&
		(disp <= 1000000000))) {
		return fpm1
	} else {
		e := alWrap((alTail(p) + disp))
		old := alMapGetOr(fpm, 33, nil)
		fs := func() any { if pairp(old) { return old }; return []any{0, nil, nil, nil} }()
		mask := nth(0, fs)
		if (e == 0) {
			return alNarrow[XaiFpMap](alPut(fpm1, 33, []any{(mask | 1), nth(1, fs), nth(2, fs), nth(3, fs)}))
		} else if (e == 8) {
			return alNarrow[XaiFpMap](alPut(fpm1, 33, []any{(mask | 2), nth(1, fs), nth(2, fs), nth(3, fs)}))
		} else if (e == 16) {
			return alNarrow[XaiFpMap](alPut(fpm1, 33, []any{(mask | 4), rsp, nth(2, fs), nth(3, fs)}))
		} else if (e == 24) {
			return alNarrow[XaiFpMap](alPut(fpm1, 33, []any{
				(mask | 8),
				nth(1, fs),
				func() any { if (pairp(prevIns) && (xavListLen(prevIns) >= 4)) { return nth(3, prevIns) }; return rsp }(),
				func() any { if pairp(prevIns) { return nth(2, prevIns) }; return nil }(),
			}))
		} else {
			return fpm1
		}
	}
}

// Catch stack after `ins` (fpm key 35: the records this function installed and has not popped, innermost first, each
// `(handler-label . saved-rsp)`), from the state `fpm` before it into `fpm1`: gs:[208] := the free 'cslot (its install
// check passed) pushes the record, gs:[208] := 'cprev pops the innermost one (xav-amir-implicit-mem-err refuses a pop
// of a record this function did not install). Every verified function returns or tail-jumps with an empty catch stack,
// so a call leaves gs:[208] as it was and an unwind into a handler of this function comes only from its own throw
// points (xav-amir-throw-edge).
func xavAmirCstackStep(ins []any, fpm XaiFpMap, fpm1 XaiFpMap) XaiFpMap {
	if (!((alHead(ins) == 71) && alEqual(nth(1, ins), 208))) {
		return fpm1
	} else {
		kind := xavFpmTcKind(fpm, nth(2, ins))
		cs := alMapGetOr(fpm, 35, nil)
		if alEq(kind, alSym("cslot")) {
			fs := alMapGetOr(fpm, 33, nil)
			return alNarrow[XaiFpMap](alPut(fpm1, 35, alCons(alCons(nth(3, fs), nth(1, fs)), cs)))
		} else if (alEq(kind, alSym("cprev")) && pairp(cs)) {
			if pairp(alTail(cs)) {
				return alNarrow[XaiFpMap](alPut(fpm1, 35, alTail(cs)))
			} else if alHas(fpm1, 35) {
				return alNarrow[XaiFpMap](alDel(fpm1, 35))
			} else {
				return fpm1
			}
		} else {
			return fpm1
		}
	}
}

// True when mov-mr `ins` stores the register that `prev-ins` (the same-block lea-rip provenance, xav-amir-lrip-prev)
// just loaded with the address of a non-entry local block label: the only handler a catch record may name (the entry
// block is entered only by calls and tail transfers, so it gets no handler registration edge, xav-amir-exec-blk).
func xavAmirHlblP(ins []any, prevIns any, l2b XaiStrIntMap) bool {
	return ((alHead(ins) == 3) &&
		pairp(prevIns) &&
		alEq(alHead(prevIns), 15) &&
		alEqual(nth(1, prevIns), nth(3, ins)) &&
		(stringp(nth(2, prevIns)) || numberp(nth(2, prevIns))) &&
		alTruthy(func() any {
			k := xavLblKey(nth(2, prevIns))
			return (alHas(l2b, k) && (alGet(l2b, k) > 0))
		}()))
}

// Direct `gs:` store check (op 71/150) at an offset outside gs:[0..8) and the catch chain gs:[201..216), which
// xav-amir-implicit-mem-err checks first: "" or why it is refused (either catch-record stack, bytes outside the TC
// block, or any word outside xav-tc-writable-p).
func xavAmirGsStoreErr(ins []any) string {
	off := nth(1, ins)
	if (!numberp(off)) {
		return "direct gs: write at a non-constant offset"
	} else if alTruthy(xavTcCatchStackOverlapP(off, 8)) {
		return "forbidden direct gs: write into the catch-record stack"
	} else if ((off < 0) || (alWrap((off + 8)) > 131072)) {
		return "direct gs: write outside the 128 KiB thread-context block"
	} else if alTruthy(xavTcWritableP(ins, off, 8)) {
		return ""
	} else if alTruthy(xavTcArgcOverlapP(off, 8)) {
		return "extra-argc gs:[200] set to anything but an immediate count in 0..1024"
	} else {
		return alCat("forbidden direct gs: write to private thread-context slot gs:[", alStr(off), "]")
	}
}

// Memory written behind the frame checks' back: a frame or thread-context address, or a local code label or jump-table
// address (fpm key 36), handed to an instruction that copies or writes through it on its own (`rep movs` via rsi and
// rdi; `syscall` via the pointer arguments rdi, rsi, rdx, r10, r8 and r9), an exact label address (fpm key 37) as a
// `rep movs` pointer (the destination rdi or the source rsi) or a `syscall` argument (whose result the kernel may set
// to it, unmarked), and direct `gs:` stores (op 71/150),
// checked like stores through 'tcb: never the thread-context self-pointer `gs:[0]`, a catch chain `gs:[208]` written
// unaligned or set to anything but a catch record ('cprev popping a record this function installed, or a 'cslot
// record whose four fields are written and consistent, xav-amir-cslot-install-err; never 0, which would drop the
// callers' records), which would turn the catch-record save of rbp/rsp into a store anywhere, and no other word
// outside xav-tc-writable-p (xav-amir-gs-store-err). "", or why.
func xavAmirImplicitMemErr(ins []any, fpm XaiFpMap) string {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 54, 55:
		if (!((xavFpMask(fpm) & 192) == 0)) {
			return "rep movs through a frame-derived rsi/rdi"
		} else if alTruthy(xavTcAnyP(fpm, 192, 0)) {
			return "rep movs through a thread-context rsi/rdi"
		} else if ((alLen(fpm) > 0) && (!((alMapGetOr(fpm, 36, 0) & 192) == 0))) {
			return "rep movs through a local code label or jump-table rsi/rdi"
		} else if ((alLen(fpm) > 0) && (!((alMapGetOr(fpm, 37, 0) & 128) == 0))) {
			return "rep movs writes through a rip-relative label address in rdi"
		} else if ((alLen(fpm) > 0) && (!((alMapGetOr(fpm, 37, 0) & 64) == 0))) {
			return "rep movs reads through a rip-relative label address in rsi"
		} else {
			return ""
		}
	case 243, 244:
		if (!((xavFpMask(fpm) & 128) == 0)) {
			return "rep stos through a frame-derived rdi"
		} else if alTruthy(xavTcAnyP(fpm, 128, 0)) {
			return "rep stos through a thread-context rdi"
		} else if ((alLen(fpm) > 0) && (!((alMapGetOr(fpm, 36, 0) & 128) == 0))) {
			return "rep stos through a local code label or jump-table rdi"
		} else if ((alLen(fpm) > 0) && (!((alMapGetOr(fpm, 37, 0) & 128) == 0))) {
			return "rep stos writes through a rip-relative label address in rdi"
		} else {
			return ""
		}
	case 53:
		if (!((xavFpMask(fpm) & 1988) == 0)) {
			return "frame-derived address passed to syscall"
		} else if alTruthy(xavTcAnyP(fpm, 1988, 0)) {
			return "thread-context address passed to syscall"
		} else if ((alLen(fpm) > 0) && (!((alMapGetOr(fpm, 36, 0) & 1988) == 0))) {
			return "local code label passed to syscall"
		} else if ((alLen(fpm) > 0) && (!((alMapGetOr(fpm, 37, 0) & 1988) == 0))) {
			return "rip-relative label address passed to syscall"
		} else {
			return ""
		}
	case 71, 150:
		off := xavI1(ins)
		if (numberp(off) && (off > -8) && (off < 8)) {
			return "forbidden write to thread-context base gs:[0]"
		} else if ((op == 71) &&
			numberp(off) &&
			(off > 200) &&
			(off < 216) &&
			((!(alEqual(off, 208))) ||
				((!(alEq(xavFpmTcKind(fpm, xavI2(ins)), alSym("cslot")))) &&
					(!(alEq(xavFpmTcKind(fpm, xavI2(ins)), alSym("cprev"))))))) {
			return "catch chain gs:[208] set to a value that is not a catch record"
		} else if ((op == 150) && numberp(off) && (off > 200) && (off < 216)) {
			return "catch chain gs:[208] cleared or set to a value that is not a catch record"
		} else if ((op == 71) && alEqual(off, 208) && alEq(xavFpmTcKind(fpm, xavI2(ins)), alSym("cslot"))) {
			return xavAmirCslotInstallErr(fpm)
		} else if ((op == 71) && alEqual(off, 208) && (alMapGetOr(fpm, 35, nil) == nil)) {
			return "catch chain gs:[208] popped below the catch records this function installed"
		} else if alEqual(off, 208) {
			return ""
		} else {
			return xavAmirGsStoreErr(ins)
		}
	default:
		return ""
	}
}

// Running-count frames: return the rbp-relative offset if `ins` computes an address inside an uncounted GC slot
// `[-8*(meta-ngc+1) .. gc-lo)` in a non-rbp/rsp GPR via `lea` (14), `add` (11), `sub` (12), `mov` (1), or `cmovcc` (76).
// local
func xavAmirUncountedGcAddrOff(ins []any, rsp int64, framed bool, fpm XaiFpMap, metaNgc int64, gcLo int64) *int64 {
	op := alHead(ins)
	fea := func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case 14:
			d := nth(1, ins)
			if ((d == 4) || (d == 5)) {
				return nil
			} else {
				be := xavFpBaseEa(nth(2, ins), rsp, framed, fpm)
				if numberp(be) {
					return xavFpmAddOff(be, nth(3, ins))
				} else {
					return nil
				}
			}
		case 11:
			d := nth(1, ins)
			if ((!(d == 4)) && (!(d == 5)) && alHas(fpm, d)) {
				be := alGet(fpm, d)
				if numberp(be) {
					return xavFpmAddOff(be, nth(2, ins))
				} else {
					return nil
				}
			} else {
				return nil
			}
		case 12:
			d := nth(1, ins)
			imm := nth(2, ins)
			if ((!(d == 4)) &&
				(!(d == 5)) &&
				alHas(fpm, d) &&
				numberp(imm) &&
				(imm >= -1000000000) &&
				(imm <= 1000000000)) {
				be := alGet(fpm, d)
				if numberp(be) {
					return xavFpmAddOff(be, alWrap((0 - imm)))
				} else {
					return nil
				}
			} else {
				return nil
			}
		case 1:
			d := nth(1, ins)
			if ((d == 4) || (d == 5)) {
				return nil
			} else {
				return xavFpBaseEa(nth(2, ins), rsp, framed, fpm)
			}
		case 76:
			d := nth(2, ins)
			if ((d == 4) || (d == 5)) {
				return nil
			} else {
				return xavFpBaseEa(nth(3, ins), rsp, framed, fpm)
			}
		default:
			return nil
		}
	}()
	if numberp(fea) {
		loff := alWrap((fea + 8))
		if ((loff >= alWrap((-8 * alWrap((metaNgc + 1))))) && (loff < gcLo)) {
			return loff
		} else {
			panic("non-exhaustive")
		}
	} else {
		panic("non-exhaustive")
	}
}

// Running-count frames: return an error suffix (or `""`) if any GPR in `fpm` points into an uncounted GC slot
// `[-8*(meta-ngc+1) .. gc-lo)` (address formed at a higher count and kept across a count-lowering store) or if a
// SysV call-argument register (`rax/rcx/rdx/rsi/rdi/r8/r9`) holds a frame address of unknown offset (`'raw`) while
// uncounted GC slots exist (`nslots < meta-ngc`), blocking ALU/`lea-sib` bypasses of the uncounted GC-slot check.
// local
func xavAmirFpmUncountedGcErr(fpm XaiFpMap, r int64, nslots int64, metaNgc int64, gcLo int64) string {
	if ((r >= 16) || alTruthy(xavFpmBareP(fpm))) {
		return ""
	} else if alHas(fpm, r) {
		v := alGet(fpm, r)
		if numberp(v) {
			loff := alWrap((v + 8))
			if ((loff >= alWrap((-8 * alWrap((metaNgc + 1))))) && (loff < gcLo)) {
				return alCat("address of GC slot [rbp", alStr(loff), "] escapes outside the counted window (nslots=", alStr(nslots), ")")
			} else {
				return xavAmirFpmUncountedGcErr(fpm, alWrap((r + 1)), nslots, metaNgc, gcLo)
			}
		} else if (alEq(v, alSym("raw")) && (nslots < metaNgc) && (!((967 & xavBit(r)) == 0))) {
			return alCat("frame-derived address of unknown offset in ", xavRegName(r), " escapes at GC call outside the counted window (nslots=", alStr(nslots), ")")
		} else {
			return xavAmirFpmUncountedGcErr(fpm, alWrap((r + 1)), nslots, metaNgc, gcLo)
		}
	} else {
		return xavAmirFpmUncountedGcErr(fpm, alWrap((r + 1)), nslots, metaNgc, gcLo)
	}
}

// True when a `w`-byte store at `[base+disp]` goes through a 'tcb base into the multi-value words gs:[208..232)
// (mv-count gs:[216], mv-marker gs:[224]), whose proofs (flags 4096/8192/16384) assume only a callee's return set
// them, so the store must forget them like a direct `gs:` store does.
func xavAmirTcbMvWriteP(fpm XaiFpMap, base int64, disp any, w int64) bool {
	p := xavFpmTcProv(fpm, base)
	return (pairp(p) &&
		alEq(alHead(p), alSym("tcb")) &&
		numberp(alTail(p)) &&
		numberp(disp) &&
		(disp >= -1000000000) &&
		(disp <= 1000000000) &&
		alTruthy(func() any {
			e := alWrap((alTail(p) + disp))
			return ((e < 232) && (alWrap((e + w)) > 208))
		}()))
}

// Provenance state in which `ins` is stepped when it completes a pair whose result never depends on the old value of
// its destination `d`: `setcc d` + `movzx d` (0 or 1), and `bsf`/`bsr d, s` + `cmove d, t` with `s` and `t` both
// distinct from `d` (a zero source, the only case where bsf/bsr keep `d`, takes `t`). `d` then carries only what the
// first instruction derived from `s` ('raw of each kind `s` has), so the destination read of xav-amir-rw-masks taints
// only where the old value can survive; any other instruction is stepped in `fpm` itself.
func xavAmirPairFpm(ins []any, prevIns any, fpm XaiFpMap) XaiFpMap {
	op := alHead(ins)
	if alTruthy(xavAmirBsxNzP(ins, fpm)) {
		d := nth(1, ins)
		s := nth(2, ins)
		f0 := xavFpmDelMask(fpm, xavBit(d))
		f1 := func() any { if ((xavFpMask(fpm) & xavBit(s)) == 0) { return f0 }; return alPut(f0, d, alSym("raw")) }()
		if alHas(fpm, alWrap((s + 16))) {
			return alNarrow[XaiFpMap](alPut(f1, alWrap((d + 16)), alSym("raw")))
		} else {
			return f1
		}
	} else if (!pairp(prevIns)) {
		return fpm
	} else if ((op == 141) && alEq(alHead(prevIns), 140) && alEqual(nth(2, prevIns), nth(1, ins))) {
		return xavFpmDelMask(fpm, xavBit(nth(1, ins)))
	} else if alTruthy(xavAmirBsxCmoveP(ins, prevIns)) {
		d := nth(2, ins)
		s := nth(2, prevIns)
		f0 := xavFpmDelMask(fpm, xavBit(d))
		f1 := func() any { if ((xavFpMask(fpm) & xavBit(s)) == 0) { return f0 }; return alPut(f0, d, alSym("raw")) }()
		if alHas(fpm, alWrap((s + 16))) {
			return alNarrow[XaiFpMap](alPut(f1, alWrap((d + 16)), alSym("raw")))
		} else {
			return f1
		}
	} else {
		return fpm
	}
}

// `fpm` at an unwind for every GPR of `mask` from `r` up (the caller-saved GPRs a runtime call on the unwind path may
// write): such a register holds either its old value or a runtime one, so one that held a frame or TC pointer becomes
// a pointer of that kind and unknown offset ('raw) rather than untracked (a handler must not receive an rbp copy or the
// TC base laundered), and an untracked one stays untracked.
func xavFpmCallClobber(fpm XaiFpMap, mask int64, r int64) XaiFpMap {
	if ((r >= 16) || alTruthy(xavFpmBareP(fpm))) {
		return fpm
	} else if ((mask & xavBit(r)) == 0) {
		return xavFpmCallClobber(fpm, mask, alWrap((r + 1)))
	} else {
		f1 := func() any { if alHas(fpm, r) { return alPut(fpm, r, alSym("raw")) }; return fpm }()
		f2 := func() any { if alHas(f1, alWrap((r + 16))) { return alPut(f1, alWrap((r + 16)), alSym("raw")) }; return f1 }()
		return xavFpmCallClobber(f2, mask, alWrap((r + 1)))
	}
}

// True when GPR `r` of state `st` may be handed to a catch handler as a catch-return value: no frame or TC provenance,
// no local code label or exact label address (fpm keys 36, 37), no defense-in-depth R2-03 extra address mark (`cd.adr`,
// where all current `cd.adr` producers also leave vk raw: the handler receives it in an unmarked rax, see
// xav-amir-handler-st), no call-clobbered dead value (`cd.dead`), and a value the handler may root (tagged or any),
// never a raw or uninitialized word (a forged word stays forged in the handler, xav-amir-handler-dlv-cfi).
func xavAmirDeliverOkP(st XaiAmirSt, r int64) bool {
	fpm := alAt(st, 10)
	cd := alAt(st, 13)
	b := xavBitm(r)
	k := xavVkGet(alAt(st, 5), r)
	return ((alTruthy(xavFpmBareP(fpm)) ||
			((!(alHas(fpm, r))) &&
				(!(alHas(fpm, alWrap((r + 16))))) &&
				(((alMapGetOr(fpm, 36, 0) | alMapGetOr(fpm, 37, 0)) & b) == 0))) &&
		(((xavCdDead(cd) | xavCdAdr(cd)) & b) == 0) &&
		((k == 1) || (k == 3)))
}

// "" or why state `st` may not deliver a `k`-value h.catch-ret: the handler takes rdi (copied into rax) as a tagged
// value with no provenance or code-label mark and, once its multi-value count check passes, rdx, rcx and r8 as the
// 2nd..4th values (xav-amir-handler-st), so each delivered register must pass xav-amir-deliver-ok-p (rt_unwind_return
// delivers rdi alone and clears the multi-value marker).
func xavAmirDeliverErr(st XaiAmirSt, k int64) string {
	r := func() any {
		if (!(alTruthy(xavAmirDeliverOkP(st, 7)))) {
			return 7
		} else if ((k >= 2) && (!(alTruthy(xavAmirDeliverOkP(st, 2))))) {
			return 2
		} else if ((k >= 3) && (!(alTruthy(xavAmirDeliverOkP(st, 1))))) {
			return 1
		} else if ((k >= 4) && (!(alTruthy(xavAmirDeliverOkP(st, 8))))) {
			return 8
		} else {
			return -1
		}
	}()
	if (r < 0) {
		return ""
	} else if (!(((alMapGetOr(alAt(st, 10), 36, 0) | alMapGetOr(alAt(st, 10), 37, 0)) & xavBitm(r)) == 0)) {
		return alCat("catch-return value ", xavRegName(r), " is a local code label or label address")
	} else if (!((xavCdDead(alAt(st, 13)) & xavBitm(r)) == 0)) {
		return alCat("catch-return value ", xavRegName(r), " is a call-clobbered dead register")
	} else {
		return alCat("catch-return value ", xavRegName(r), " is a frame or thread-context pointer or a raw word")
	}
}

// Clear the GPR bits of `mask` from the local-code-label and exact-label-address register masks (fpm keys 36 and 37),
// removing a key when it becomes zero.
// local
func xavAmirLlblClr(fpm XaiFpMap, mask int64) XaiFpMap {
	if alTruthy(xavFpmBareP(fpm)) {
		return fpm
	} else {
		keep := ((mask ^ 65535) & 65535)
		m0 := alMapGetOr(fpm, 36, 0)
		e0 := alMapGetOr(fpm, 37, 0)
		m1 := (m0 & keep)
		e1 := (e0 & keep)
		f1 := func() any {
			if (m0 == m1) {
				return fpm
			} else if (m1 == 0) {
				return alDel(fpm, 36)
			} else {
				return alPut(fpm, 36, m1)
			}
		}()
		if (e0 == e1) {
			return f1
		} else if (e1 == 0) {
			return alNarrow[XaiFpMap](alDel(f1, 37))
		} else {
			return alNarrow[XaiFpMap](alPut(f1, 37, e1))
		}
	}
}

// True when GPR `r` holds a local code label or a pointer into a jump table or a local label (fpm key 36): such a
// register may not reach an indirect transfer, be stored, or serve as a load or store address (xav-amir-llbl-step).
// local
func xavAmirLlblRegP(fpm XaiFpMap, r any) bool {
	return ((alLen(fpm) > 0) &&
		numberp(r) &&
		(r >= 0) &&
		(r < 16) &&
		(!((alMapGetOr(fpm, 36, 0) & xavBitm(r)) == 0)))
}

// True when GPR `r` may hold the exact address of a rip-relative label (fpm key 37): user code never reads or writes
// through one (xav-amir-step-inst; AIR MIR reads a static object only through its tagged pointer), so no runtime
// `.data`/`.bss` word, static object header or code byte is a user load or store target.
// local
func xavAmirElblRegP(fpm XaiFpMap, r any) bool {
	return ((alLen(fpm) > 0) &&
		numberp(r) &&
		(r >= 0) &&
		(r < 16) &&
		(!((alMapGetOr(fpm, 37, 0) & xavBitm(r)) == 0)))
}

// True when the rip-relative label `lbl` names a non-entry local block label (`l2b[lbl] > 0`, e.g. a catch handler)
// or a jump table (`xjtbl_*`, bare or behind an XAO object prefix such as `std_xjtbl_1` (xav-amir-user-ns-p), whose
// words are local block labels of the function that dispatches through it, and the legacy `.Lctbl_*` case tables,
// which AIR MIR never emits), so its address and every word read through it count as local code labels (fpm key 36).
// local
func xavAmirCodeRefP(lbl any, l2b XaiStrIntMap) bool {
	if (!(stringp(lbl) || numberp(lbl))) {
		return nil
	} else if (stringp(lbl) &&
		(alTruthy(xavAmirUserNsP(lbl, "xjtbl_")) || alTruthy(xavStrContainsP(lbl, ".Lctbl_")))) {
		return true
	} else {
		k := xavLblKey(lbl)
		return (alHas(l2b, k) && (alGet(l2b, k) > 0))
	}
}

// Runtime trampolines that transfer control to a code address passed in a register (`rt_tail_guard`: r11, the target
// it jumps or calls after the epilogue; `rt_clone_thread`, `rt_jit_invoke_tramp` and the PAL thread wrappers around
// rt_clone_thread / pthread_create, `rt_pal_spawn_thread` and every `rt_pal_thread_spawn*` routine
// (rt_pal_thread_spawn, rt_pal_thread_spawn_tc, rt_pal_thread_spawn_tc_opts, which rt_pal_thread_spawn_tc tail-calls,
// and rt_pal_thread_spawn_tc_lib, each taking its entry first): rdi, the entry they run; `rt_alloc_clo`: rdi, the code
// pointer of the closure it returns, which rt_call_clo jumps to and which reloads unmarked from the closure), or -1: a
// direct call or jump to one is an indirect transfer through that register (xav-amir-step-inst), and none of them may
// be materialized (xav-amir-forbid-lrip-p).
// local
func xavAmirTrampTargetReg(lbl any) int64 {
	if (!stringp(lbl)) {
		return -1
	} else if alEqual(lbl, "rt_tail_guard") {
		return 11
	} else if (alEqual(lbl, "rt_clone_thread") ||
		alEqual(lbl, "rt_jit_invoke_tramp") ||
		alEqual(lbl, "rt_pal_spawn_thread") ||
		alTruthy(xavStrStartsWithP(lbl, "rt_pal_thread_spawn")) ||
		alEqual(lbl, "rt_alloc_clo")) {
		return 7
	} else {
		return -1
	}
}

// True when the TC bytes `[off, off+w)` lie inside one word that never holds a code address, so a load of them may
// leave fpm key 36 clear: the plain-data words (xav-tc-clean-p), the TC self pointer gs:[0], the catch chain
// gs:[208], the multi-value marker gs:[224] (a stack address) and the stack limit gs:[504]. Every other word may: the
// xa-try / sandbox unwind rip gs:[360] (rt_try_catch or rt_sb_catch), the actor catch hook gs:[63392]
// (rt_w2p_actor_catch or rt_acr_actor_catch), the handlers of both catch-record stacks, and any word not audited.
// local
func xavTcCodeFreeP(off int64, w int64) bool {
	end := alWrap((off + w))
	return (alTruthy(xavTcCleanP(off, w)) ||
		((off >= 0) && (end <= 8)) ||
		((off >= 208) && (end <= 216)) ||
		((off >= 224) && (end <= 232)) ||
		((off >= 504) && (end <= 512)))
}

// True when loading `w` bytes at `[base+disp]` through TC provenance `p` may read a code address: any byte outside
// `[0..24)` of a catch record (its handler word `[24..32)`, and the neighbouring records of the contiguous
// catch-record stack, e.g. `[cslot-8]` is `[ctop+24]` and `[ctop-8]` the previous record's handler), any TC word
// outside xav-tc-code-free-p through the TC base, and an unknown TC base, kind or offset.
// local
func xavTcHandlerLoadP(p any, disp any, w int64) bool {
	if (p == nil) {
		return nil
	} else if ((!pairp(p)) ||
		(!numberp(alTail(p))) ||
		(!(numberp(disp) && (disp >= -1000000000) && (disp <= 1000000000)))) {
		return true
	} else {
		e := alWrap((alTail(p) + disp))
		if alEq(alHead(p), alSym("tcb")) {
			return (!(alTruthy(xavTcCodeFreeP(e, w))))
		} else {
			return ((e < 0) || (alWrap((e + w)) > 24))
		}
	}
}

// True when the direct `gs:` load `(70 d off)` may read a code address (fpm key 36): an offset that is not an i32
// constant or a word outside xav-tc-code-free-p.
// local
func xavTcGsCodeLoadP(off any) bool {
	return (!(numberp(off) &&
		(off >= -2147483648) &&
		(off <= 2147483647) &&
		alTruthy(xavTcCodeFreeP(off, 8))))
}

// Advance the internal-local-label register mask (fpm key 36) across one non-call instruction: a rip-relative `lea` or
// `mov` (15/16) of a non-entry local block label or a jump table (xav-amir-code-ref-p) or a `lea` of a static data
// object (xav-amir-static-obj-lbl-p), a load that may read a code address from the thread context (a catch-record
// handler or neighbouring record, xav-tc-handler-load-p, or a direct `gs:` word outside xav-tc-code-free-p), any GPR
// load (plain, partial or indexed) whose base or index is itself marked (a word of a jump table, of a local label or
// of an untagged static object), and arithmetic on an exact label address (fpm key 37, below) set bit `d`;
// copies/ALU propagate any read bit into `wmask`, constants/clean loads/zeroing idioms clear `wmask`, and the
// static-object tag right after a static object's `lea` (xav-static-data-tag-p via the synthetic lea-rip `prev-ins`)
// makes an ordinary value. Key 37 marks a register that may hold the exact address of a rip-relative `lea` label that
// is not itself marked (a function entry, or rt_b_apply / rt_b_funcall for rt_tail_guard): copies and `cmovcc` keep
// it, and every other computation from it marks its result with key 36 instead, so `entry + offset` never reaches an
// indirect transfer. No XMM register ever holds a marked word: xav-amir-step-inst rejects an XMM load of a handler
// word or through a marked base, and xav-amir-llbl-escape-err a GPR-to-XMM move of a marked GPR.
// local
func xavAmirLlblStep(ins []any, prevIns any, fpm XaiFpMap, fpm1 XaiFpMap, l2b XaiStrIntMap, rmask int64, wmask int64, codeLbls XaiStrSet) XaiFpMap {
	op := alHead(ins)
	m0 := alMapGetOr(fpm, 36, 0)
	m1 := func() any {
		if ((op == 15) || (op == 16)) {
			b := xavBit(nth(1, ins))
			if (alTruthy(xavAmirCodeRefP(nth(2, ins), l2b)) ||
				((op == 15) && alTruthy(xavAmirStaticObjLblP(nth(2, ins), codeLbls)))) {
				return (m0 | b)
			} else {
				return (m0 & ((b ^ 65535) & 65535))
			}
		} else if (op == 70) {
			b := xavBit(nth(1, ins))
			if alTruthy(xavTcGsCodeLoadP(nth(2, ins))) {
				return (m0 | b)
			} else {
				return (m0 & ((b ^ 65535) & 65535))
			}
		} else if ((op == 2) || (op == 38) || (op == 135) || (op == 143) || (op == 245)) {
			b := xavBit(nth(1, ins))
			w := func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case 38:
					return 1
				case 143, 245:
					return 2
				case 135:
					return 4
				default:
					return 8
				}
			}()
			if (alTruthy(xavAmirLlblRegP(fpm, nth(2, ins))) ||
				alTruthy(xavTcHandlerLoadP(xavFpmTcProv(fpm, nth(2, ins)), nth(3, ins), w))) {
				return (m0 | b)
			} else {
				return (m0 & ((b ^ 65535) & 65535))
			}
		} else if (op == 261) {
			b := xavBit(nth(1, ins))
			if (alTruthy(xavAmirLlblRegP(fpm, nth(2, ins))) || (!(xavFpmTcProv(fpm, nth(2, ins)) == nil))) {
				return (m0 | b)
			} else {
				return (m0 & ((b ^ 65535) & 65535))
			}
		} else if ((op == 40) ||
			(op == 42) ||
			(op == 44) ||
			(op == 187) ||
			(op == 120) ||
			(op == 246) ||
			(op == 247)) {
			b := xavBit(nth(1, ins))
			if (alTruthy(xavAmirLlblRegP(fpm, nth(2, ins))) ||
				alTruthy(xavAmirLlblRegP(fpm, nth(3, ins))) ||
				(!(xavFpmTcProv(fpm, nth(2, ins)) == nil)) ||
				(!(xavFpmTcProv(fpm, nth(3, ins)) == nil))) {
				return (m0 | b)
			} else {
				return (m0 & ((b ^ 65535) & 65535))
			}
		} else if (op == 53) {
			return ((m0 & ((2051 ^ 65535) & 65535)) | 2)
		} else if ((m0 == 0) || (wmask == 0)) {
			return m0
		} else if ((op == 9) || (op == 59)) {
			return m0
		} else if ((op == 4) ||
			(op == 80) ||
			(op == 93) ||
			(op == 260) ||
			alTruthy(xavAmirSetccZextP(ins, prevIns)) ||
			(((op == 24) || (op == 27) || (op == 163)) && alEqual(nth(1, ins), nth(2, ins)))) {
			return (m0 & ((wmask ^ 65535) & 65535))
		} else if (((op == 11) && alTruthy(xavAmirStaticTagP(prevIns, nth(1, ins), nth(2, ins), codeLbls))) ||
			((op == 14) && alTruthy(xavAmirStaticTagP(prevIns, nth(2, ins), nth(3, ins), codeLbls)))) {
			return (m0 & ((wmask ^ 65535) & 65535))
		} else if (op == 1) {
			b := xavBit(nth(1, ins))
			if ((m0 & xavBit(nth(2, ins))) == 0) {
				return (m0 & ((b ^ 65535) & 65535))
			} else {
				return (m0 | b)
			}
		} else if alTruthy(xavAmirBsxNzP(ins, fpm)) {
			b := xavBit(nth(1, ins))
			s := nth(2, ins)
			if ((m0 & xavBit(s)) == 0) {
				return (m0 & ((b ^ 65535) & 65535))
			} else {
				return (m0 | b)
			}
		} else if alTruthy(xavAmirBsxCmoveP(ins, prevIns)) {
			b := xavBit(nth(2, ins))
			s := nth(2, prevIns)
			treg := nth(3, ins)
			if ((m0 & (xavBit(s) | xavBit(treg))) == 0) {
				return (m0 & ((b ^ 65535) & 65535))
			} else {
				return (m0 | b)
			}
		} else if (op == 76) {
			d := nth(2, ins)
			s := nth(3, ins)
			if ((!((m0 & xavBit(d)) == 0)) || (!((m0 & xavBit(s)) == 0))) {
				return (m0 | xavBit(d))
			} else {
				return m0
			}
		} else if (!((rmask & m0) == 0)) {
			return (m0 | wmask)
		} else {
			return (m0 & ((wmask ^ 65535) & 65535))
		}
	}()
	e0 := alMapGetOr(fpm, 37, 0)
	e1, pm := xavAmirElblStep(ins, prevIns, e0, rmask, wmask, l2b, codeLbls, xavAmirBsxNzP(ins, fpm))
	m2 := (m1 | pm)
	e2 := (e1 & ((m2 ^ 65535) & 65535))
	f1 := func() any { if (m2 == 0) { return func() any { if alHas(fpm1, 36) { return alDel(fpm1, 36) }; return fpm1 }() }; return alPut(fpm1, 36, m2) }()
	if (e2 == 0) {
		if alHas(f1, 37) {
			return alNarrow[XaiFpMap](alDel(f1, 37))
		} else {
			return f1
		}
	} else {
		return alNarrow[XaiFpMap](alPut(f1, 37, e2))
	}
}

// True when `ins` is `movzx-rb r` (141) right after `setcc cc, r` (140) in the same block: r becomes the flag value
// 0 or 1 whatever it held before, so no local code label or exact label address mark survives in it.
func xavAmirSetccZextP(ins []any, prevIns any) bool {
	return ((alHead(ins) == 141) &&
		pairp(prevIns) &&
		alEq(alHead(prevIns), 140) &&
		alEqual(nth(2, prevIns), nth(1, ins)))
}

// True when `ins` is `cmove d, t` (76 "e") right after `bsf`/`bsr d, s` (78 / 139) `prev-ins` with `s` and `t` both
// distinct from `d`: a zero source, the only case where bsf/bsr keep `d`, sets ZF and the cmove then takes `t`, so the
// pair reads `s` and `t` and fully defines `d` (the clz/ctz lowering, any allocatable `d` including r10). `cmovne`,
// `s == d` (bsf/bsr then read `d` as its source) and `t == d` all let the old `d` survive.
func xavAmirBsxCmoveP(ins []any, prevIns any) bool {
	return ((alHead(ins) == 76) &&
		alEqual(nth(1, ins), "e") &&
		pairp(prevIns) &&
		(alEq(alHead(prevIns), 78) || alEq(alHead(prevIns), 139)) &&
		alEqual(nth(1, prevIns), nth(2, ins)) &&
		(!(alEqual(nth(2, prevIns), nth(1, prevIns)))) &&
		(!(alEqual(nth(3, ins), nth(2, ins)))))
}

// True when `ins` reads GPRs only as memory addresses or leaves its written GPRs independent of their values (loads
// of every width, xadd / xchg, which load their register from memory, pop, syscall): such a read of an exact label
// address (fpm key 37) computes no code address in a register (a load or store through one is rejected outright,
// xav-amir-step-inst, and a word stored or modified in memory is untracked, docs/internals.md). Never `rep movs`
// (54/55), which leaves `rsi + n*rcx` and `rdi + n*rcx` in rsi and rdi (the
// marked address itself with rcx = 0, touching no memory), so a marked rcx, rsi or rdi marks all three key 36, nor
// `lock cmpxchg` (74), which keeps rax when the memory word equals it (xav-amir-elbl-step keeps rax's own mark).
// local
func xavAmirAddrReadOpP(op int64) bool {
	return ((op == 2) ||
		(op == 16) ||
		(op == 19) ||
		(op == 38) ||
		(op == 40) ||
		(op == 42) ||
		(op == 44) ||
		(op == 187) ||
		(op == 53) ||
		(op == 70) ||
		(op == 72) ||
		(op == 73) ||
		(op == 120) ||
		(op == 135) ||
		(op == 143) ||
		(op == 245) ||
		(op == 246) ||
		(op == 247) ||
		(op == 261))
}

// True when `prev-ins` (the synthetic same-block lea-rip of xav-amir-lrip-prev) shows register `r` still holding the
// raw address of a static .rodata object that `tag` tags (xav-static-data-tag-p): the only arithmetic AIR code does on
// a rip-relative label address, which turns the object's raw address (fpm key 36, xav-amir-static-obj-lbl-p) into a
// value.
// local
func xavAmirStaticTagP(prevIns any, r int64, tag any, codeLbls XaiStrSet) bool {
	return (pairp(prevIns) &&
		alEq(alHead(prevIns), 15) &&
		alEqual(nth(1, prevIns), r) &&
		numberp(tag) &&
		(tag >= 1) &&
		(tag <= 7) &&
		alTruthy(xavStaticDataTagP(nth(2, prevIns), tag, codeLbls)))
}

// Exact-label-address mask (fpm key 37) after `ins` from `e0`, with the GPRs whose result must be marked a local code
// label (key 36) instead: (values e1 promoted). A rip-relative `lea` of a label that is neither a local code label nor
// a static data object (both key 36, xav-amir-llbl-step) sets its register, `mov`, `cmovcc` and `lea r, [s+0]` copy
// the bit, `lock cmpxchg` keeps rax's own bit (rax is unchanged when the memory word equals it, else that untracked
// word), every write that does not compute from a marked register clears it, and every other computation from a marked
// register (add/sub of any immediate, `lea` with a displacement, reg-reg ALU, partial moves, shifts, lea-sib,
// `rep movs`, ...) promotes its written GPRs to key 36.
// local
func xavAmirElblStep(ins []any, prevIns any, e0 int64, rmask int64, wmask int64, l2b XaiStrIntMap, codeLbls XaiStrSet, nzBsxP bool) any {
	op := alHead(ins)
	notw := ((wmask ^ 65535) & 65535)
	if (op == 15) {
		b := xavBit(nth(1, ins))
		if (alTruthy(xavAmirCodeRefP(nth(2, ins), l2b)) ||
			alTruthy(xavAmirStaticObjLblP(nth(2, ins), codeLbls))) {
			return alValues((e0 & ((b ^ 65535) & 65535)), 0)
		} else {
			return alValues(((e0 & ((b ^ 65535) & 65535)) | b), 0)
		}
	} else if (e0 == 0) {
		return alValues(0, 0)
	} else if (op == 74) {
		return alValues(e0, 0)
	} else if alTruthy(xavAmirSetccZextP(ins, prevIns)) {
		return alValues((e0 & notw), 0)
	} else if (op == 1) {
		b := xavBit(nth(1, ins))
		e1 := (e0 & notw)
		return alValues(func() any { if ((e0 & xavBit(nth(2, ins))) == 0) { return e1 }; return (e1 | b) }(), 0)
	} else if alTruthy(nzBsxP) {
		b := xavBit(nth(1, ins))
		s := nth(2, ins)
		e1 := (e0 & notw)
		return alValues(e1, func() any { if ((e0 & xavBit(s)) == 0) { return 0 }; return b }())
	} else if alTruthy(xavAmirBsxCmoveP(ins, prevIns)) {
		b := xavBit(nth(2, ins))
		s := nth(2, prevIns)
		treg := nth(3, ins)
		e1 := (e0 & notw)
		sE := (!((e0 & xavBit(s)) == 0))
		tE := (!((e0 & xavBit(treg)) == 0))
		return alValues(func() any { if alTruthy(tE) { return (e1 | b) }; return e1 }(), func() any { if alTruthy(sE) { return b }; return 0 }())
	} else if (op == 76) {
		b := xavBit(nth(2, ins))
		return alValues(func() any { if ((e0 & (b | xavBit(nth(3, ins)))) == 0) { return e0 }; return (e0 | b) }(), 0)
	} else if ((op == 14) && (!((e0 & xavBit(nth(2, ins))) == 0))) {
		b := xavBit(nth(1, ins))
		e1 := (e0 & notw)
		if alEqual(nth(3, ins), 0) {
			return alValues((e1 | b), 0)
		} else {
			return alValues(e1, b)
		}
	} else if (((op == 11) || (op == 12)) && (!((e0 & xavBit(nth(1, ins))) == 0))) {
		if alEqual(nth(2, ins), 0) {
			return alValues(e0, 0)
		} else {
			return alValues((e0 & notw), xavBit(nth(1, ins)))
		}
	} else if ((wmask == 0) || ((rmask & e0) == 0) || alTruthy(xavAmirAddrReadOpP(op))) {
		return alValues((e0 & notw), 0)
	} else {
		return alValues((e0 & notw), wmask)
	}
}

// Local-code-label escape check: "", or why `ins` copies a local code label (fpm key 36) out of the register file
// outside the h.catch.enter handler slot `[cslot+24]`, preventing spill-and-reload indirect jumps to local labels.
// local
func xavAmirLlblEscapeErr(ins []any, prevIns any, fpm XaiFpMap, l2b XaiStrIntMap) string {
	if alTruthy(xavFpmBareP(fpm)) {
		return ""
	} else {
		src := xavAmirEscapeSrc(ins)
		m0 := alMapGetOr(fpm, 36, 0)
		if ((src < 0) || ((m0 & xavBitm(src)) == 0)) {
			return ""
		} else if ((alHead(ins) == 3) &&
			alEq(xavFpmTcKind(fpm, xavI1(ins)), alSym("cslot")) &&
			alEqual(xavI2(ins), 24) &&
			alTruthy(xavAmirHlblP(ins, prevIns, l2b))) {
			return ""
		} else {
			return "local code label escapes register file outside h.catch.enter handler slot"
		}
	}
}

// Exact-label-address escape check: "", or why `ins` copies an exact label address (fpm key 37) where the verifier
// would lose its mark although it tracks the destination: an XMM register, a frame slot (push, or a store whose base
// is rbp, rsp or a frame copy, `be` non-nil) or a thread-context word (a direct `gs:` store, or a store through a TC
// pointer, `tcbp` non-nil: the multi-value words take any value and reload unmarked from the code-free
// allowlist), from which a reload or round trip could take arithmetic unmarked (MED-1: `entry + offset`), or a global
// (mov-ripr, whose only target, a profiling counter, mov-rrip reloads raw and unmarked). A store to other memory is
// allowed (a closure's code pointer) and reloads untracked, like every word read through an untracked pointer
// (docs/internals.md).
// local
func xavAmirElblEscapeErr(ins []any, be any, tcbp any, fpm XaiFpMap) string {
	if alTruthy(xavFpmBareP(fpm)) {
		return ""
	} else {
		src := xavAmirEscapeSrc(ins)
		op := alHead(ins)
		if ((src < 0) || ((alMapGetOr(fpm, 37, 0) & xavBitm(src)) == 0)) {
			return ""
		} else if ((op == 79) || (op == 92) || (op == 259)) {
			return "rip-relative label address escapes into an XMM register"
		} else if ((op == 18) || (!(be == nil))) {
			return "rip-relative label address escapes into a frame slot"
		} else if ((op == 71) || (!(tcbp == nil))) {
			return "rip-relative label address escapes into the thread context"
		} else if (op == 17) {
			return "rip-relative label address escapes into a global"
		} else {
			return ""
		}
	}
}

// Entry state of the handler of the catch record `(label . rsp-h)` on top of this function's catch stack for an unwind
// from throw state `s` (xav-amir-throw-edge): the frame as `s` holds it (slots, GC count, saved roots), rsp and rbp
// restored from the record (rsp-h), the record popped (catch stack `rest`); rax the delivered value (tagged and
// unmarked: both unwind paths copy rdi into rax, and every delivery site refuses an rdi with provenance or an fpm key
// 36/37/56 mark, xav-amir-deliver-err), r9 and r10 the popped record and its prev link (TC pointers of unknown
// offset), r11 the handler address (both unwind paths enter through `jmp r11`, so r11 is a local code label, fpm key
// 36, and the handler can never call or jump back into itself in an unchecked state), rbx/r14/r15 what the thrower
// left (raw, dirty, frame and TC pointers of unknown offset), the other caller-saved GPRs raw with the provenance `s`
// gives them, rcx/rdx/rsi/r8 dead (state slot 13: the unwinder or a throwing callee may leave anything there; the
// multi-value receiver's verified count check revives rdx/rcx/r8, xav-amir-make-edges-fx), and the multi-value
// registers clean for that count check (rt_unwind_return clears the marker; a catch-ret tail checks every value it
// delivers).
func xavAmirHandlerSt(s XaiAmirSt, rspH int64, rest []any) XaiAmirSt {
	fc := xavAmirLlblClr(xavFpmCatchChanged(alAt(s, 10)), 1537)
	f0 := alPut(fc, 36, (alMapGetOr(fc, 36, 0) | 2048))
	f1 := xavFpmTcTaintMask(xavFpmDelMask(f0, 3585), 1536, 0)
	f2 := xavFpmTcTaintMask(xavFpmTaintMask(f1, 49160, 0), 49160, 0)
	f3 := func() any {
		if pairp(rest) {
			return alPut(f2, 35, rest)
		} else if alHas(f2, 35) {
			return alDel(f2, 35)
		} else {
			return f2
		}
	}()
	scd := alAt(s, 13)
	hcd0 := xavCdPack((326 | (xavCdDead(scd) & ((3585 ^ 65535) & 65535))), 0, scd)
	hcd := xavCdClrPtr60(xavCdClrAdr(hcd0, 1), 61439)
	return xavAmirStCfi(
		xavAmirMkSt(
			rspH,
			alAt(s, 1),
			xavFlagSet(xavFlagSet(xavFlagClr(alAt(s, 2), 14848), 16384), 448),
			4096,
			0,
			xavVkSet(xavVkClobberMaskLoop(alAt(s, 5), 53198, 0), 0, 1),
			alAt(s, 6),
			alAt(s, 7),
			xavAmirPackAux(0, 0, 0),
			(alAt(s, 9) & 4096),
			f3,
			map[any]any{},
			0,
			hcd,
		),
		4294901758,
		0,
		alAt(s, 16),
	)
}

// Catch edge of throw point `ins` at index `idx`, stepped from `st` to `nst`: when this function's catch stack (fpm key
// 35, xav-amir-cstack-step) is non-empty, every call (a callee may execute h.catch-ret) and every call, jump or
// conditional jump to a trap label (rt_unwind_return unwinds; the others are fatal, counted all the same) may unwind
// into the handler of the innermost record, which is entered in xav-amir-handler-st of the state after the call (or at
// the trap), with each caller-saved GPR that held a frame or TC pointer before it tainted (the thrower may leave it as
// it was, xav-fpm-call-clobber); the inline catch-ret tail passes its own state as `nst` with `tail-p`. The throw
// point's rsp may not lie above the record's saved rsp, whose frame the call's return address, a callee's frame or
// rt_unwind_return's saves would overwrite, nor may the record's saved rsp lie above the active GC root window
// `-8*(nhi+2)` (running-count HI). Returns (values ok edges err).
func xavAmirThrowEdge(ins []any, st XaiAmirSt, nst XaiAmirSt, tailP bool, l2b XaiStrIntMap, fnName string, idx int64, edges XaiEdgeList) (any, any, any) {
	fpmSt := alAt(st, 10)
	if (alLen(fpmSt) == 0) {
		return true, edges, ""
	} else {
		cs := alMapGetOr(fpmSt, 35, nil)
		if (!pairp(cs)) {
			return true, edges, ""
		} else {
			op := alHead(ins)
			tgt := func() any {
				if ((op == 9) || (op == 7) || (op == 8)) {
					return xavI1(ins)
				} else if ((op == 5) || (op == 6)) {
					return xavI2(ins)
				} else {
					return nil
				}
			}()
			trap := alAnd((!(tgt == nil)), func() any { return xavTrapLabelP(tgt) })
			s := func() any {
				if alTruthy(tailP) {
					return nst
				} else if alEqual(tgt, "rt_x64_wr_slow") {
					return nil
				} else if (alTruthy(trap) || (op == 9) || (op == 59)) {
					return xavAmirStCfiOf(
						xavAmirMkSt(
							alAt(nst, 0),
							alAt(nst, 1),
							alAt(nst, 2),
							alAt(nst, 3),
							alAt(nst, 4),
							alAt(nst, 5),
							alAt(nst, 6),
							alAt(nst, 7),
							alAt(nst, 8),
							alAt(nst, 9),
							xavFpmCallClobber(fpmSt, 4039, 0),
							alAt(nst, 11),
							alAt(nst, 12),
							alAt(nst, 13),
						),
						nst,
					)
				} else {
					return nil
				}
			}()
			top := alHead(cs)
			sNs := func() any { if (s == nil) { return 0 }; return alAt(s, 1) }()
			sFl := func() any { if (s == nil) { return 0 }; return alAt(s, 2) }()
			sNhi := func() any { if (xavHi(sFl) > sNs) { return xavHi(sFl) }; return sNs }()
			if (s == nil) {
				return true, edges, ""
			} else if (alAt(st, 0) > alTail(top)) {
				return nil, edges, alCat(fnName, "@", alStr(idx), ": unwind from rsp=", alStr(alAt(st, 0)), " above the saved rsp=", alStr(alTail(top)), " of the catch record it targets")
			} else if (alTruthy(xavFlagPm(sFl, 1)) &&
				alTruthy(xavFlagPm(sFl, 2)) &&
				(sNhi > 0) &&
				(alTail(top) > alWrap((-8 * alWrap((sNhi + 2)))))) {
				return nil, edges, alCat(fnName, "@", alStr(idx), ": unwind to saved rsp=", alStr(alTail(top)), " above active GC root slots (nhi=", alStr(sNhi), ")")
			} else if (alHas(fpmSt, 38) || (!(alMapGetOr(fpmSt, 39, 0) == 0))) {
				return nil, edges, alCat(fnName, "@", alStr(idx), ": R4 violation: unwind into catch handler while r12/r13 borrowed")
			} else if ((!(alTruthy(xavFlagPm(sFl, 1)))) && (!(alAt(st, 7) == nil))) {
				return nil, edges, alCat(fnName, "@", alStr(idx), ": R3 violation: unwind with live compact callee-save slot")
			} else {
				return true, alCons(alCons(alGet(l2b, xavLblKey(alHead(top))), xavAmirHandlerDlvCfi(
					xavAmirHandlerSt(s, alTail(top), alTail(cs)),
					func() any { if alTruthy(tailP) { return nst }; return st }(),
					tailP,
					((!alTruthy(tailP)) && alEqual(tgt, "rt_unwind_return")),
				)), edges), ""
			}
		}
	}
}

// Handler entry state `hst` (xav-amir-handler-st) for a delivery from throw state `s` of this function (the state
// before the transfer: a `call rt_unwind_return` step already clobbers rdi's marks): rax takes the F/S marks of the
// delivered rdi (an rt_unwind_return transfer `uw-p`, or the inline catch-ret tail `tail-p`, which
// also delivers rdx, rcx and r8 with their own marks), so a forged word never comes back as a clean value.
func xavAmirHandlerDlvCfi(hst XaiAmirSt, s XaiAmirSt, tailP bool, uwP bool) XaiAmirSt {
	if (!(alTruthy(tailP) || alTruthy(uwP))) {
		return hst
	} else {
		as := alAt(s, 14)
		a1 := xavCfaPut(alAt(hst, 14), 0, xavCfiHasP(as, 0, 7), xavCfiHasP(as, 16, 7), nil)
		a2 := func() any {
			if alTruthy(tailP) {
				return xavCfaPut(
					xavCfaPut(
						xavCfaPut(a1, 2, xavCfiHasP(as, 0, 2), xavCfiHasP(as, 16, 2), nil),
						1,
						xavCfiHasP(as, 0, 1),
						xavCfiHasP(as, 16, 1),
						nil,
					),
					8,
					xavCfiHasP(as, 0, 8),
					xavCfiHasP(as, 16, 8),
					nil,
				)
			} else {
				return a1
			}
		}()
		return xavAmirStCfi(hst, a2, alAt(hst, 15), alAt(hst, 16))
	}
}

// GC-root check of a store of `w` bytes into the thread context at offset `off` (direct gs: or through the exact TC
// base) by `ins` in value-kind state `vk`: every collection scans mv-roots gs:[232..264) and extra-args
// gs:[512 .. 512 + 8*gs:[200]) as roots, and multi-value receivers, catch handlers and callees load them as tagged
// values, so a store overlapping gs:[232..264) or gs:[512..8704) must be an aligned qword of a value (a GPR of kind
// tagged or any, an immediate fixnum or nil), never a raw or uninitialized word or a partial, XMM or atomic store.
// "" or why.
func xavAmirRootWordStoreErr(ins []any, off any, w int64, vk int64) string {
	rgn := func() any {
		if (!numberp(off)) {
			return ""
		} else if ((off < 264) && (alWrap((off + w)) > 232)) {
			return "mv-roots gs:[232..264)"
		} else if ((off < 8704) && (alWrap((off + w)) > 512)) {
			return "extra-args gs:[512..8704)"
		} else {
			return ""
		}
	}()
	if alEqual(rgn, "") {
		return ""
	} else if (!((w == 8) && ((off & 7) == 0))) {
		return alCat("partial or unaligned store into the GC-scanned ", rgn)
	} else {
		op := alHead(ins)
		if ((op == 71) || (op == 3)) {
			k := xavVkGet(vk, func() any { if (op == 71) { return nth(2, ins) }; return nth(3, ins) }())
			if ((k == 1) || (k == 3)) {
				return ""
			} else {
				return alCat("raw word stored into the GC-scanned ", rgn)
			}
		} else if ((op == 150) || (op == 142)) {
			imm := func() any { if (op == 150) { return nth(2, ins) }; return nth(3, ins) }()
			if (alEqual(imm, 7) || alEqual(alMod(imm, 8), 0)) {
				return ""
			} else {
				return alCat("raw immediate stored into the GC-scanned ", rgn)
			}
		} else {
			return alCat("XMM or atomic store into the GC-scanned ", rgn)
		}
	}
}

