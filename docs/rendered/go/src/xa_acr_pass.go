// [Alien pure view (go) | 133 fns, 0 structs | 1 effectful]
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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
func alSub(s any, i, j int64) any {
	switch x := s.(type) {
	case string:
		return x[i:j]
	case []any:
		return x[i:j]
	default:
		return nil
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
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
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

// Compare internal label prefixes without allocating slices for every audit or branch.
func xaAcrPStartsWithP(s any, pfx any) any {
	return alAnd(stringp(s), func() any { return stringEqAt(s, 0, pfx) })
}

// Index of the last "/" in nm at or before byte i, or -1 when nm has no module qualifier there.
// local
func xaAcrPLastSlash(nm any, i any) any {
	if (i < 0) {
		return -1
	} else if (alAt(nm, i) == 47) {
		return i
	} else {
		return xaAcrPLastSlash(nm, alWrap((i - 1)))
	}
}

// Base name of a possibly module-qualified AIR function name: the part after its last "/"
// (`acr_net/__acr_rt_tcp_listen` -> `__acr_rt_tcp_listen`).
// local
func xaAcrPBaseName(nm any) any {
	i := xaAcrPLastSlash(nm, alWrap((alLen(nm) - 1)))
	if (i < 0) {
		return nm
	} else {
		return alSub(nm, alWrap((i + 1)), alLen(nm))
	}
}

// Map a hook stub name to its (rt_acr_* routine, capability, exact arity) triple, or nil. Only a base name
// that is exactly `__acr_rt_<hook>` (optionally module-qualified) is a hook: `my__acr_rt_tcp_close` and the
// retired raw-i64 `__acr_rt_epoll_wait_fd` stay ordinary functions. The capability is the one the trusted stubs
// declare (lib/acr_supervisor.aln: !actors, lib/acr_net.aln: !io, or the list ("io" "fs-ro") for the file
// transfer hook, which opens paths) and the arity is the rt_acr_* routine's. Every routine here takes and
// returns tagged vals only.
// local
func xaAcrPHookInfo(nm any) any {
	if (!stringp(nm)) {
		return nil
	} else {
		b := xaAcrPBaseName(nm)
		if alEqual(b, "__acr_rt_link") {
			return []any{"rt_acr_link", "actors", 1}
		} else if alEqual(b, "__acr_rt_unlink") {
			return []any{"rt_acr_unlink", "actors", 1}
		} else if alEqual(b, "__acr_rt_pid_alive") {
			return []any{"rt_acr_pid_alive", "actors", 1}
		} else if alEqual(b, "__acr_rt_trap_exit") {
			return []any{"rt_acr_trap_exit", "actors", 1}
		} else if alEqual(b, "__acr_rt_exit_signal") {
			return []any{"rt_acr_exit_signal", "actors", 2}
		} else if alEqual(b, "__acr_rt_demonitor") {
			return []any{"rt_acr_demonitor", "actors", 1}
		} else if alEqual(b, "__acr_rt_make_ref") {
			return []any{"rt_acr_make_ref", "actors", 0}
		} else if alEqual(b, "__acr_rt_monotonic_ns") {
			return []any{"rt_acr_monotonic_ns", "io", 1}
		} else if alEqual(b, "__acr_rt_tcp_listen") {
			return []any{"rt_acr_tcp_listen", "io", 1}
		} else if alEqual(b, "__acr_rt_tcp_listen_reuseport") {
			return []any{"rt_acr_tcp_listen_reuseport", "io", 1}
		} else if alEqual(b, "__acr_rt_tcp_accept") {
			return []any{"rt_acr_tcp_accept", "io", 2}
		} else if alEqual(b, "__acr_rt_tcp_connect") {
			return []any{"rt_acr_tcp_connect", "io", 3}
		} else if alEqual(b, "__acr_rt_tcp_read") {
			return []any{"rt_acr_tcp_read", "io", 3}
		} else if alEqual(b, "__acr_rt_tcp_write") {
			return []any{"rt_acr_tcp_write", "io", 3}
		} else if alEqual(b, "__acr_rt_tcp_sendfile") {
			return []any{"rt_acr_tcp_sendfile", []any{"io", "fs-ro"}, 3}
		} else if alEqual(b, "__acr_rt_tcp_close") {
			return []any{"rt_acr_tcp_close", "io", 1}
		} else if alEqual(b, "__acr_rt_tcp_peer_addr") {
			return []any{"rt_acr_tcp_peer_addr", "io", 1}
		} else if alEqual(b, "__acr_rt_signal_arm") {
			return []any{"rt_acr_signal_arm", "io", 0}
		} else if alEqual(b, "__acr_rt_signal_wait") {
			return []any{"rt_acr_signal_wait", "io", 1}
		} else if alEqual(b, "__acr_rt_tcp_owner_cas") {
			return []any{"rt_acr_tcp_owner_cas", "io", 4}
		} else if alEqual(b, "__acr_rt_tcp6_listen") {
			return []any{"rt_acr_tcp6_listen", "io", 1}
		} else if alEqual(b, "__acr_rt_tcp6_listen_reuseport") {
			return []any{"rt_acr_tcp6_listen_reuseport", "io", 1}
		} else if alEqual(b, "__acr_rt_tcp6_connect") {
			return []any{"rt_acr_tcp6_connect", "io", 3}
		} else if alEqual(b, "__acr_rt_udp_bind") {
			return []any{"rt_acr_udp_bind", "io", 2}
		} else if alEqual(b, "__acr_rt_udp_send_to") {
			return []any{"rt_acr_udp_send_to", "io", 5}
		} else if alEqual(b, "__acr_rt_udp_recv_from") {
			return []any{"rt_acr_udp_recv_from", "io", 3}
		} else if alEqual(b, "__acr_rt_udp_recv_batch") {
			return []any{"rt_acr_udp_recv_batch", "io", 4}
		} else if alEqual(b, "__acr_rt_udp_send_batch") {
			return []any{"rt_acr_udp_send_batch", "io", 5}
		} else if alEqual(b, "__acr_rt_udp_set_gro") {
			return []any{"rt_acr_udp_set_gro", "io", 2}
		} else if alEqual(b, "__acr_rt_udp_send_gso") {
			return []any{"rt_acr_udp_send_gso", "io", 6}
		} else if alEqual(b, "__acr_rt_udp_recv_gro") {
			return []any{"rt_acr_udp_recv_gro", "io", 3}
		} else if alEqual(b, "__acr_rt_udp_close") {
			return []any{"rt_acr_udp_close", "io", 1}
		} else if alEqual(b, "__acr_rt_recv_i64_vec") {
			return []any{"rt_acr_recv_i64_vec", "actors", 1}
		} else if alEqual(b, "__acr_rt_recv_f64_vec") {
			return []any{"rt_acr_recv_f64_vec", "actors", 1}
		} else {
			return nil
		}
	}
}

// Map a direct call/tailcall target to the hook triple of a stub that xa-acr-p-fn-name-set approved, or nil
// for an ordinary function (user-fns maps ordinary functions to t and approved stubs to their triple).
// local
func xaAcrPRewriteLinkHook(nm any, userFns any) any {
	if stringp(nm) {
		v := xaSbGetVal(nm, userFns)
		if pairp(v) {
			return v
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Return t iff AIR type ty (a string or symbol) is the tagged `val` representation.
// local
func xaAcrPValTypeP(ty any) any {
	return ((!(ty == nil)) && alEqual(alStr(ty), "val"))
}

// Return t iff every parameter entry in params is AIR type `val` (no raw i64/f64/ptr representation).
// local
func xaAcrPAllValParamsP(params any) any {
	if (params == nil) {
		return true
	} else if (!pairp(params)) {
		return nil
	} else if alTruthy(xaAcrPValTypeP(xaAirVParamType(alHead(params)))) {
		return xaAcrPAllValParamsP(alTail(params))
	} else {
		return nil
	}
}

// Return t iff every call-site operand in ops is a `val` SSA value or a nil/t/symbol/string immediate; raw
// i64/f64 immediates and imm-data words fail, since a hook's rt_acr_* routine reads tagged words only.
// local
func xaAcrPAllValOpsP(ops any, valtbl any) any {
	if (ops == nil) {
		return true
	} else if (!pairp(ops)) {
		return nil
	} else if ((!(alEq(xaAirVOpTag(alHead(ops)), alSym("imm-data")))) &&
		alTruthy(xaAcrPValTypeP(xaAirVOpType(alHead(ops), valtbl)))) {
		return xaAcrPAllValOpsP(alTail(ops), valtbl)
	} else {
		return nil
	}
}

// Return t iff an instruction's destination list is empty or one `val`, the only shapes a val-returning
// rt_acr_* routine can fill.
// local
func xaAcrPValDstsP(dsts any) any {
	return alOr(
		(dsts == nil),
		func() any {
			return alAnd(
				pairp(dsts),
				func() any {
					return alAnd((alTail(dsts) == nil), func() any { return xaAcrPValTypeP(xaAirVDstType(alHead(dsts))) })
				},
			)
		},
	)
}

// Return t iff a function return list rets is exactly one `val`.
// local
func xaAcrPValRetsP(rets any) any {
	return alAnd(
		pairp(rets),
		func() any {
			return alAnd((alTail(rets) == nil), func() any { return xaAcrPValTypeP(alHead(rets)) })
		},
	)
}

// Runtime capabilities required by hook triple hk under a module `--caps` allowlist: TCP/TCP6/UDP hooks
// perform socket I/O and require `net` in addition to the stub's declared `!io` / `!fs-ro` capabilities.
// local
func xaAcrPHookModCaps(hk any) any {
	rt := nth(0, hk)
	sc := nth(1, hk)
	if alEqual(rt, "rt_acr_tcp_sendfile") {
		return []any{"io", "net", "fs-ro"}
	} else if (alTruthy(xaAcrPStartsWithP(rt, "rt_acr_tcp")) || alTruthy(xaAcrPStartsWithP(rt, "rt_acr_udp"))) {
		return []any{"io", "net"}
	} else if pairp(sc) {
		return sc
	} else {
		return []any{sc}
	}
}

// First capability in cs not permitted by `--caps` allowlist allowed, or nil when every capability holds.
// local
func xaAcrPFirstMissingCap(cs any, allowed any) any {
	if (cs == nil) {
		return nil
	} else if (xaCapAllowedP(alHead(cs), allowed) == nil) {
		return alHead(cs)
	} else {
		return xaAcrPFirstMissingCap(alTail(cs), allowed)
	}
}

// Fail closed unless a direct call/tailcall of hook hk passes the module `--caps` allowlist, passes exactly
// hk's arity of `val` operands and (for a call) binds at most one `val` (for a tailcall dsts-ok-p says the
// caller returns one `val`), so the rt_acr_* routine never bypasses `--caps`, reads an unset argument register,
// or returns into the wrong register class.
// local
func xaAcrPCheckHookSite(hk any, tgt any, ops any, dstsOkP any, valtbl any, fnName any, opstr any) any {
	if pairp(alTail(alTail(alTail(hk)))) {
		panic(alCat("Capability error in ", fnName, ": ", tgt, " requires capability ", nth(3, hk)))
	} else if (!(xaListLen(ops) == nth(2, hk))) {
		panic(alCat("acr-pass: hook stub ", tgt, " called with ", alStr(xaListLen(ops)), " argument(s) in ", fnName, " (", opstr, "), expected ", alStr(nth(2, hk))))
	} else if (!(alTruthy(xaAcrPAllValOpsP(ops, valtbl)))) {
		panic(alCat("acr-pass: hook stub ", tgt, " called with a non-val argument in ", fnName, " (", opstr, ")"))
	} else if (!alTruthy(dstsOkP)) {
		panic(alCat("acr-pass: hook stub ", tgt, " result is not a single val in ", fnName, " (", opstr, ")"))
	} else {
		return true
	}
}

// Fold the capability bits of hook capability names cs onto acc (tail-recursive).
// local
func xaAcrPHookCapMaskAcc(cs any, acc any) any {
	if pairp(cs) {
		return xaAcrPHookCapMaskAcc(alTail(cs), (acc | xaAirCapBit(alHead(cs))))
	} else {
		return acc
	}
}

// Capability bitmask of a hook capability field: one capability name, or a list of names that must all hold.
// local
func xaAcrPHookCapMask(c any) any {
	if (c == nil) {
		return 0
	} else if pairp(c) {
		return xaAcrPHookCapMaskAcc(c, 0)
	} else {
		return xaAirCapBit(c)
	}
}

// Append " !<name>" for every remaining hook capability name in cs onto acc (tail-recursive).
// local
func xaAcrPHookCapStrAcc(cs any, acc any) any {
	if pairp(cs) {
		return xaAcrPHookCapStrAcc(alTail(cs), xaCat3(acc, " !", alHead(cs)))
	} else {
		return acc
	}
}

// Display form ("io" or "io !fs-ro") of a hook capability field for diagnostics.
// local
func xaAcrPHookCapStr(c any) any {
	if (c == nil) {
		return ""
	} else if pairp(c) {
		return xaAcrPHookCapStrAcc(alTail(c), alHead(c))
	} else {
		return c
	}
}

// Prefix the hook capability attribute ((cap <c>), or (caps <mask>) for a multi-capability hook) to a
// rewritten call.rt/tailcall.rt attribute list, so the final AIR verification still requires the caller to
// hold every capability the replaced stub call needed.
// local
func xaAcrPHookAttrs(attrs any, hk any) any {
	if pairp(nth(1, hk)) {
		return alCons([]any{"caps", xaAcrPHookCapMask(nth(1, hk))}, attrs)
	} else {
		return alCons([]any{"cap", nth(1, hk)}, attrs)
	}
}

// Strip the internal __xa_b_ builtin-alias prefix when present.
// local
func xaAcrPStripBPfx(nm any) any {
	if (stringp(nm) && (alLen(nm) >= 7) && alEqual(alSub(nm, 0, 7), "__xa_b_")) {
		return alSub(nm, 7, alLen(nm))
	} else {
		return nm
	}
}

// Return t iff rt-name is a stock runtime routine forbidden under the ACR green-actor runtime.
// local
func xaAcrPForbiddenRtP(nm any) any {
	return (alEqual(nm, "rt_b_xa_jit_call") ||
		alEqual(nm, "rt_b_xa_jit_sandbox") ||
		alEqual(nm, "rt_b_xa_jit_sandbox_stats") ||
		alEqual(nm, "rt_b_xa_jit_sandbox_isolated") ||
		alEqual(nm, "rt_b_mmap_file"))
}

// Return t iff lbl is a stock builtin-closure label forbidden under the ACR runtime.
// local
func xaAcrPForbiddenCloP(lbl any) any {
	return (alEqual(lbl, "rt_clo_xa_jit_call") ||
		alEqual(lbl, "rt_clo_xa_jit_sandbox") ||
		alEqual(lbl, "rt_clo_xa_jit_sandbox_stats") ||
		alEqual(lbl, "rt_clo_xa_jit_sandbox_isolated") ||
		alEqual(lbl, "rt_clo_mmap_file"))
}

// Return t iff bare builtin name nm (after stripping __xa_b_) is forbidden under ACR.
// local
func xaAcrPForbiddenBareP(nm any) any {
	return (alEqual(nm, "xa-jit-call") ||
		alEqual(nm, "xa-jit-sandbox") ||
		alEqual(nm, "xa-jit-sandbox-stats") ||
		alEqual(nm, "xa-jit-sandbox-isolated") ||
		alEqual(nm, "mmap-file"))
}

// Return t iff symbol/label nm is a forbidden rt_b_* or rt_clo_* runtime label.
// local
func xaAcrPForbiddenSymP(nm any) any {
	return alAnd(
		xaAcrPStartsWithP(nm, "rt_"),
		func() any {
			return alOr(xaAcrPForbiddenRtP(nm), func() any { return xaAcrPForbiddenCloP(nm) })
		},
	)
}

// Map a stock actor, dirty-I/O or clock (vDSO) call.rt/tailcall.rt target to its rt_acr_* replacement, or nil.
// local
func xaAcrPRewriteActorRt(nm any) any {
	if alEqual(nm, "rt_b_self") {
		return "rt_acr_self"
	} else if alEqual(nm, "rt_b_spawn") {
		return "rt_acr_spawn"
	} else if alEqual(nm, "rt_b_send") {
		return "rt_acr_send"
	} else if alEqual(nm, "rt_b_recv") {
		return "rt_acr_recv"
	} else if alEqual(nm, "rt_b_recv_timeout") {
		return "rt_acr_recv_timeout"
	} else if alEqual(nm, "rt_b_recv_deadline") {
		return "rt_acr_recv_deadline"
	} else if alEqual(nm, "rt_b_recv_mbox_raw") {
		return "rt_acr_recv_mbox_raw"
	} else if alEqual(nm, "rt_b_monitor") {
		return "rt_acr_monitor"
	} else if alEqual(nm, "rt_b_read_file") {
		return "rt_acr_io_read_file"
	} else if alEqual(nm, "rt_b_write_file") {
		return "rt_acr_io_write_file"
	} else if alEqual(nm, "rt_b_append_file") {
		return "rt_acr_io_append_file"
	} else if alEqual(nm, "rt_b_bytes_write_file") {
		return "rt_acr_io_bytes_write_file"
	} else if alEqual(nm, "rt_b_fd_flock") {
		return "rt_acr_io_fd_flock"
	} else if alEqual(nm, "rt_b_fd_fdatasync") {
		return "rt_acr_io_fd_fdatasync"
	} else if alEqual(nm, "rt_b_fd_fsync_dir") {
		return "rt_acr_io_fd_fsync_dir"
	} else if alEqual(nm, "rt_b_sys_stat") {
		return "rt_acr_io_sys_stat"
	} else if alEqual(nm, "rt_b_sys_mkdir") {
		return "rt_acr_io_sys_mkdir"
	} else if alEqual(nm, "rt_b_sys_rename") {
		return "rt_acr_io_sys_rename"
	} else if alEqual(nm, "rt_b_sys_unlink") {
		return "rt_acr_io_sys_unlink"
	} else if alEqual(nm, "rt_b_read_line") {
		return "rt_acr_io_read_line"
	} else if alEqual(nm, "rt_b_sys_exec") {
		return "rt_acr_io_sys_exec"
	} else if alEqual(nm, "rt_b_proc_spawn") {
		return "rt_acr_io_proc_spawn"
	} else if alEqual(nm, "rt_b_proc_write") {
		return "rt_acr_io_proc_write"
	} else if alEqual(nm, "rt_b_proc_read_line") {
		return "rt_acr_io_proc_read_line"
	} else if alEqual(nm, "rt_b_proc_wait") {
		return "rt_acr_io_proc_wait"
	} else if alEqual(nm, "rt_b_sys_lstat") {
		return "rt_acr_io_sys_lstat"
	} else if alEqual(nm, "rt_b_sys_readlink") {
		return "rt_acr_io_sys_readlink"
	} else if alEqual(nm, "rt_b_sys_getcwd") {
		return "rt_acr_io_sys_getcwd"
	} else if alEqual(nm, "rt_b_sys_readdir") {
		return "rt_acr_io_sys_readdir"
	} else if alEqual(nm, "rt_b_unix_listen") {
		return "rt_acr_unix_listen"
	} else if alEqual(nm, "rt_b_unix_connect") {
		return "rt_acr_unix_connect"
	} else if alEqual(nm, "rt_b_unix_accept") {
		return "rt_acr_unix_accept"
	} else if alEqual(nm, "rt_b_unix_read_line") {
		return "rt_acr_unix_read_line"
	} else if alEqual(nm, "rt_b_unix_read_line_bounded") {
		return "rt_acr_unix_read_line_bounded"
	} else if alEqual(nm, "rt_b_unix_write") {
		return "rt_acr_unix_write"
	} else if alEqual(nm, "rt_b_unix_write_bounded") {
		return "rt_acr_unix_write_bounded"
	} else if alEqual(nm, "rt_b_unix_close") {
		return "rt_acr_unix_close"
	} else if alEqual(nm, "rt_b_future") {
		return "rt_acr_future"
	} else if alEqual(nm, "rt_b_force") {
		return "rt_acr_force"
	} else if alEqual(nm, "rt_b_pmap") {
		return "rt_acr_pmap"
	} else if alEqual(nm, "rt_b_pmap_vec") {
		return "rt_acr_pmap_vec"
	} else if alEqual(nm, "rt_b_pfold") {
		return "rt_acr_pfold"
	} else if alEqual(nm, "rt_b_par_run") {
		return "rt_acr_par_run"
	} else if alEqual(nm, "rt_b_node_listen") {
		return "rt_acr_node_listen"
	} else if alEqual(nm, "rt_b_node_connect") {
		return "rt_acr_node_connect"
	} else if alEqual(nm, "rt_b_shm_ring_call") {
		return "rt_acr_io_shm_ring_call"
	} else if alEqual(nm, "rt_b_sys_time_ns") {
		return "rt_acr_sys_time_ns"
	} else if alEqual(nm, "rt_b_sys_wall_seconds") {
		return "rt_acr_sys_wall_seconds"
	} else {
		return nil
	}
}

// Map a stock actor or dirty-I/O h.clo.new target (bare, __xa_b_*, rt_b_*, or rt_clo_*) to __acr_b_*, or nil.
// local
func xaAcrPRewriteActorClo(nm any) any {
	s := xaAcrPStripBPfx(nm)
	if (alEqual(s, "self") || alEqual(s, "rt_b_self") || alEqual(s, "rt_clo_self")) {
		return "__acr_b_self"
	} else if (alEqual(s, "spawn") || alEqual(s, "rt_b_spawn") || alEqual(s, "rt_clo_spawn")) {
		return "__acr_b_spawn"
	} else if (alEqual(s, "send") || alEqual(s, "rt_b_send") || alEqual(s, "rt_clo_send")) {
		return "__acr_b_send"
	} else if (alEqual(s, "recv") || alEqual(s, "rt_b_recv") || alEqual(s, "rt_clo_recv")) {
		return "__acr_b_recv"
	} else if (alEqual(s, "recv-timeout") ||
		alEqual(s, "recv_timeout") ||
		alEqual(s, "rt_b_recv_timeout") ||
		alEqual(s, "rt_clo_recv_timeout")) {
		return "__acr_b_recv_timeout"
	} else if (alEqual(s, "__xa_recv_mbox_raw") ||
		alEqual(s, "recv-mbox-raw") ||
		alEqual(s, "recv_mbox_raw") ||
		alEqual(s, "rt_b_recv_mbox_raw") ||
		alEqual(s, "rt_clo_recv_mbox_raw")) {
		return "__acr_b_recv_mbox_raw"
	} else if (alEqual(s, "monitor") || alEqual(s, "rt_b_monitor") || alEqual(s, "rt_clo_monitor")) {
		return "__acr_b_monitor"
	} else if (alEqual(s, "read-file") ||
		alEqual(s, "read_file") ||
		alEqual(s, "rt_b_read_file") ||
		alEqual(s, "rt_clo_read_file")) {
		return "__acr_b_read_file"
	} else if (alEqual(s, "write-file") ||
		alEqual(s, "write_file") ||
		alEqual(s, "rt_b_write_file") ||
		alEqual(s, "rt_clo_write_file")) {
		return "__acr_b_write_file"
	} else if (alEqual(s, "append-file") ||
		alEqual(s, "append_file") ||
		alEqual(s, "rt_b_append_file") ||
		alEqual(s, "rt_clo_append_file")) {
		return "__acr_b_append_file"
	} else if (alEqual(s, "bytes-write-file") ||
		alEqual(s, "bytes_write_file") ||
		alEqual(s, "rt_b_bytes_write_file") ||
		alEqual(s, "rt_clo_bytes_write_file")) {
		return "__acr_b_bytes_write_file"
	} else if (alEqual(s, "fd-flock") ||
		alEqual(s, "fd_flock") ||
		alEqual(s, "rt_b_fd_flock") ||
		alEqual(s, "rt_clo_fd_flock")) {
		return "__acr_b_fd_flock"
	} else if (alEqual(s, "fd-fdatasync") ||
		alEqual(s, "fd_fdatasync") ||
		alEqual(s, "rt_b_fd_fdatasync") ||
		alEqual(s, "rt_clo_fd_fdatasync")) {
		return "__acr_b_fd_fdatasync"
	} else if (alEqual(s, "fd-fsync-dir") ||
		alEqual(s, "fd_fsync_dir") ||
		alEqual(s, "rt_b_fd_fsync_dir") ||
		alEqual(s, "rt_clo_fd_fsync_dir")) {
		return "__acr_b_fd_fsync_dir"
	} else if (alEqual(s, "sys-stat") ||
		alEqual(s, "sys_stat") ||
		alEqual(s, "rt_b_sys_stat") ||
		alEqual(s, "rt_clo_sys_stat")) {
		return "__acr_b_sys_stat"
	} else if (alEqual(s, "sys-mkdir") ||
		alEqual(s, "sys_mkdir") ||
		alEqual(s, "rt_b_sys_mkdir") ||
		alEqual(s, "rt_clo_sys_mkdir")) {
		return "__acr_b_sys_mkdir"
	} else if (alEqual(s, "sys-rename") ||
		alEqual(s, "sys_rename") ||
		alEqual(s, "rt_b_sys_rename") ||
		alEqual(s, "rt_clo_sys_rename")) {
		return "__acr_b_sys_rename"
	} else if (alEqual(s, "sys-unlink") ||
		alEqual(s, "sys_unlink") ||
		alEqual(s, "rt_b_sys_unlink") ||
		alEqual(s, "rt_clo_sys_unlink")) {
		return "__acr_b_sys_unlink"
	} else if (alEqual(s, "read-line") ||
		alEqual(s, "read_line") ||
		alEqual(s, "rt_b_read_line") ||
		alEqual(s, "rt_clo_read_line")) {
		return "__acr_b_read_line"
	} else if (alEqual(s, "sys-exec") ||
		alEqual(s, "sys_exec") ||
		alEqual(s, "rt_b_sys_exec") ||
		alEqual(s, "rt_clo_sys_exec")) {
		return "__acr_b_sys_exec"
	} else if (alEqual(s, "proc-spawn") ||
		alEqual(s, "proc_spawn") ||
		alEqual(s, "rt_b_proc_spawn") ||
		alEqual(s, "rt_clo_proc_spawn")) {
		return "__acr_b_proc_spawn"
	} else if (alEqual(s, "proc-write") ||
		alEqual(s, "proc_write") ||
		alEqual(s, "rt_b_proc_write") ||
		alEqual(s, "rt_clo_proc_write")) {
		return "__acr_b_proc_write"
	} else if (alEqual(s, "proc-read-line") ||
		alEqual(s, "proc_read_line") ||
		alEqual(s, "rt_b_proc_read_line") ||
		alEqual(s, "rt_clo_proc_read_line")) {
		return "__acr_b_proc_read_line"
	} else if (alEqual(s, "proc-wait") ||
		alEqual(s, "proc_wait") ||
		alEqual(s, "rt_b_proc_wait") ||
		alEqual(s, "rt_clo_proc_wait")) {
		return "__acr_b_proc_wait"
	} else if (alEqual(s, "sys-lstat") ||
		alEqual(s, "sys_lstat") ||
		alEqual(s, "rt_b_sys_lstat") ||
		alEqual(s, "rt_clo_sys_lstat")) {
		return "__acr_b_sys_lstat"
	} else if (alEqual(s, "sys-readlink") ||
		alEqual(s, "sys_readlink") ||
		alEqual(s, "rt_b_sys_readlink") ||
		alEqual(s, "rt_clo_sys_readlink")) {
		return "__acr_b_sys_readlink"
	} else if (alEqual(s, "sys-getcwd") ||
		alEqual(s, "sys_getcwd") ||
		alEqual(s, "rt_b_sys_getcwd") ||
		alEqual(s, "rt_clo_sys_getcwd")) {
		return "__acr_b_sys_getcwd"
	} else if (alEqual(s, "sys-readdir") ||
		alEqual(s, "sys_readdir") ||
		alEqual(s, "rt_b_sys_readdir") ||
		alEqual(s, "rt_clo_sys_readdir")) {
		return "__acr_b_sys_readdir"
	} else if (alEqual(s, "unix-listen") ||
		alEqual(s, "unix_listen") ||
		alEqual(s, "rt_b_unix_listen") ||
		alEqual(s, "rt_clo_unix_listen")) {
		return "__acr_b_unix_listen"
	} else if (alEqual(s, "unix-connect") ||
		alEqual(s, "unix_connect") ||
		alEqual(s, "rt_b_unix_connect") ||
		alEqual(s, "rt_clo_unix_connect")) {
		return "__acr_b_unix_connect"
	} else if (alEqual(s, "unix-accept") ||
		alEqual(s, "unix_accept") ||
		alEqual(s, "rt_b_unix_accept") ||
		alEqual(s, "rt_clo_unix_accept")) {
		return "__acr_b_unix_accept"
	} else if (alEqual(s, "unix-read-line") ||
		alEqual(s, "unix_read_line") ||
		alEqual(s, "rt_b_unix_read_line") ||
		alEqual(s, "rt_clo_unix_read_line")) {
		return "__acr_b_unix_read_line"
	} else if (alEqual(s, "unix-read-line-bounded") ||
		alEqual(s, "unix_read_line_bounded") ||
		alEqual(s, "rt_b_unix_read_line_bounded") ||
		alEqual(s, "rt_clo_unix_read_line_bounded")) {
		return "__acr_b_unix_read_line_bounded"
	} else if (alEqual(s, "unix-write") ||
		alEqual(s, "unix_write") ||
		alEqual(s, "rt_b_unix_write") ||
		alEqual(s, "rt_clo_unix_write")) {
		return "__acr_b_unix_write"
	} else if (alEqual(s, "unix-write-bounded") ||
		alEqual(s, "unix_write_bounded") ||
		alEqual(s, "rt_b_unix_write_bounded") ||
		alEqual(s, "rt_clo_unix_write_bounded")) {
		return "__acr_b_unix_write_bounded"
	} else if (alEqual(s, "unix-close") ||
		alEqual(s, "unix_close") ||
		alEqual(s, "rt_b_unix_close") ||
		alEqual(s, "rt_clo_unix_close")) {
		return "__acr_b_unix_close"
	} else if (alEqual(s, "future") ||
		alEqual(s, "__xa_future") ||
		alEqual(s, "rt_b_future") ||
		alEqual(s, "rt_clo_future")) {
		return "__acr_b_future"
	} else if (alEqual(s, "force") || alEqual(s, "rt_b_force") || alEqual(s, "rt_clo_force")) {
		return "__acr_b_force"
	} else if (alEqual(s, "pmap") || alEqual(s, "rt_b_pmap") || alEqual(s, "rt_clo_pmap")) {
		return "__acr_b_pmap"
	} else if (alEqual(s, "pmap-vec") ||
		alEqual(s, "pmap_vec") ||
		alEqual(s, "rt_b_pmap_vec") ||
		alEqual(s, "rt_clo_pmap_vec")) {
		return "__acr_b_pmap_vec"
	} else if (alEqual(s, "pfold") || alEqual(s, "rt_b_pfold") || alEqual(s, "rt_clo_pfold")) {
		return "__acr_b_pfold"
	} else if (alEqual(s, "par-run") ||
		alEqual(s, "par_run") ||
		alEqual(s, "__xa_par_run") ||
		alEqual(s, "rt_b_par_run") ||
		alEqual(s, "rt_clo_par_run")) {
		return "__acr_b_par_run"
	} else if (alEqual(s, "node-listen") ||
		alEqual(s, "node_listen") ||
		alEqual(s, "rt_b_node_listen") ||
		alEqual(s, "rt_clo_node_listen")) {
		return "__acr_b_node_listen"
	} else if (alEqual(s, "node-connect") ||
		alEqual(s, "node_connect") ||
		alEqual(s, "rt_b_node_connect") ||
		alEqual(s, "rt_clo_node_connect")) {
		return "__acr_b_node_connect"
	} else if (alEqual(s, "shm-ring-call") ||
		alEqual(s, "shm_ring_call") ||
		alEqual(s, "rt_b_shm_ring_call") ||
		alEqual(s, "rt_clo_shm_ring_call")) {
		return "__acr_b_shm_ring_call"
	} else {
		return nil
	}
}

// Return t iff lbl is a stock actor or dirty-I/O rt_clo_* label replaced by rt_acr_clo_*.
func xaAcrPActorStockCloP(lbl any) any {
	return (alEqual(lbl, "rt_clo_self") ||
		alEqual(lbl, "rt_clo_spawn") ||
		alEqual(lbl, "rt_clo_send") ||
		alEqual(lbl, "rt_clo_recv") ||
		alEqual(lbl, "rt_clo_recv_timeout") ||
		alEqual(lbl, "rt_clo_recv_mbox_raw") ||
		alEqual(lbl, "rt_clo_monitor") ||
		alEqual(lbl, "rt_clo_read_file") ||
		alEqual(lbl, "rt_clo_write_file") ||
		alEqual(lbl, "rt_clo_append_file") ||
		alEqual(lbl, "rt_clo_bytes_write_file") ||
		alEqual(lbl, "rt_clo_sys_stat") ||
		alEqual(lbl, "rt_clo_sys_mkdir") ||
		alEqual(lbl, "rt_clo_sys_rename") ||
		alEqual(lbl, "rt_clo_sys_unlink") ||
		alEqual(lbl, "rt_clo_read_line") ||
		alEqual(lbl, "rt_clo_sys_exec") ||
		alEqual(lbl, "rt_clo_proc_spawn") ||
		alEqual(lbl, "rt_clo_proc_write") ||
		alEqual(lbl, "rt_clo_proc_read_line") ||
		alEqual(lbl, "rt_clo_proc_wait") ||
		alEqual(lbl, "rt_clo_sys_lstat") ||
		alEqual(lbl, "rt_clo_sys_readlink") ||
		alEqual(lbl, "rt_clo_sys_getcwd") ||
		alEqual(lbl, "rt_clo_sys_readdir") ||
		alEqual(lbl, "rt_clo_unix_listen") ||
		alEqual(lbl, "rt_clo_unix_connect") ||
		alEqual(lbl, "rt_clo_unix_accept") ||
		alEqual(lbl, "rt_clo_unix_read_line") ||
		alEqual(lbl, "rt_clo_unix_read_line_bounded") ||
		alEqual(lbl, "rt_clo_unix_write") ||
		alEqual(lbl, "rt_clo_unix_write_bounded") ||
		alEqual(lbl, "rt_clo_unix_close") ||
		alEqual(lbl, "rt_clo_future") ||
		alEqual(lbl, "rt_clo_force") ||
		alEqual(lbl, "rt_clo_pmap") ||
		alEqual(lbl, "rt_clo_pmap_vec") ||
		alEqual(lbl, "rt_clo_pfold") ||
		alEqual(lbl, "rt_clo_par_run") ||
		alEqual(lbl, "rt_clo_node_listen") ||
		alEqual(lbl, "rt_clo_node_connect") ||
		alEqual(lbl, "rt_clo_shm_ring_call"))
}

// Test whether an h.clo.new target name resolves to a forbidden builtin (respecting user shadowing).
// local
func xaAcrPForbiddenHcloP(nm any, userFns any) any {
	if (!stringp(nm)) {
		return nil
	} else {
		prefixedP := xaAcrPStartsWithP(nm, "__xa_b_")
		shadowedP := alAnd((!alTruthy(prefixedP)), func() any { return xaSbHasP(nm, userFns) })
		if alTruthy(xaAcrPForbiddenSymP(nm)) {
			return true
		} else if alTruthy(shadowedP) {
			return nil
		} else {
			subnm := xaAcrPStripBPfx(nm)
			bi := xaBuiltinInfo(subnm)
			return alOr(
				xaAcrPForbiddenBareP(subnm),
				func() any {
					return alAnd(
						(!(bi == nil)),
						func() any {
							return alOr(xaAcrPForbiddenRtP(nth(1, bi)), func() any { return xaAcrPForbiddenCloP(nth(2, bi)) })
						},
					)
				},
			)
		}
	}
}

// Push all elements of vector v onto an explicit iterative scan stack.
// local
func xaAcrPPushVec(v any, i any, n any, stk any) any {
	if (i >= n) {
		return stk
	} else {
		return xaAcrPPushVec(v, alWrap((i + 1)), n, alCons(alAt(v, i), stk))
	}
}

// Iteratively audit arbitrary S-expression data/quotes for forbidden rt_b_* or rt_clo_* symbols.
// local
func xaAcrPAuditSexpStk(stk any, where any) any {
	if (stk == nil) {
		return true
	} else {
		x := alHead(stk)
		rest := alTail(stk)
		if stringp(x) {
			if alTruthy(xaAcrPForbiddenSymP(x)) {
				panic(xaCat4("acr-pass: unsupported runtime reference in ", where, ": ", x))
			} else {
				return xaAcrPAuditSexpStk(rest, where)
			}
		} else if symbolp(x) {
			s := alStr(x)
			if alTruthy(xaAcrPForbiddenSymP(s)) {
				panic(xaCat4("acr-pass: unsupported runtime reference in ", where, ": ", s))
			} else {
				return xaAcrPAuditSexpStk(rest, where)
			}
		} else if pairp(x) {
			return xaAcrPAuditSexpStk(alCons(alHead(x), alCons(alTail(x), rest)), where)
		} else if vecp(x) {
			return xaAcrPAuditSexpStk(xaAcrPPushVec(x, 0, alLen(x), rest), where)
		} else {
			return xaAcrPAuditSexpStk(rest, where)
		}
	}
}

// Audit bclo-refs0 for forbidden closures and drop the 7 stock actor rt_clo_* entries.
// local
func xaAcrPFilterBcloRefs(refs any, acc any) any {
	if (refs == nil) {
		return reverse(acc)
	} else {
		r := alHead(refs)
		if alTruthy(xaAcrPForbiddenSymP(r)) {
			panic(alCat("acr-pass: unsupported builtin closure reference: ", r))
		} else if alTruthy(xaAcrPActorStockCloP(r)) {
			return xaAcrPFilterBcloRefs(alTail(refs), acc)
		} else {
			return xaAcrPFilterBcloRefs(alTail(refs), alCons(r, acc))
		}
	}
}

// Return t iff AIR function fn declares capability cap, or every capability of a cap list (its caps mask,
// which lowering takes from the source effect tags of every non-entry function, holds those bits).
// local
func xaAcrPFnDeclaresCapP(fn any, cap_2 any) any {
	c := xaAirFnCaps(fn)
	b := xaAcrPHookCapMask(cap_2)
	return alAnd(
		numberp(c),
		func() any {
			return alAnd((b > 0), func() any { return xaAirCapAllowedP(b, c) })
		},
	)
}

// Return t iff a function attribute list attrs carries var-results (the function returns a variable number of values).
// local
func xaAcrPVarResultsP(attrs any) any {
	if (attrs == nil) {
		return nil
	} else if (!pairp(attrs)) {
		return nil
	} else if alEqual(alStr(alHead(attrs)), "var-results") {
		return true
	} else {
		return xaAcrPVarResultsP(alTail(attrs))
	}
}

// Fail closed unless hook stub fn (hook triple hk) declares hk's capability, takes exactly hk's arity of
// `val` parameters and returns one `val`. The stock effect checker then has required that capability of
// every direct caller, and a wrong-arity or unboxed f64 stub can no longer hand the rt_acr_* routine an
// unset or wrong-class argument register (or read its result from the wrong register class).
// local
func xaAcrPCheckHookStub(fn any, hk any) any {
	nm := xaAirFnName(fn)
	params := xaAirFnParams(fn)
	if (!(alTruthy(xaAcrPFnDeclaresCapP(fn, nth(1, hk))))) {
		panic(xaCat4("acr-pass: hook stub ", nm, " must declare !", xaAcrPHookCapStr(nth(1, hk))))
	} else if (!(xaListLen(params) == nth(2, hk))) {
		panic(alCat("acr-pass: hook stub ", nm, " takes ", alStr(xaListLen(params)), " parameter(s), expected ", alStr(nth(2, hk))))
	} else if (!alTruthy(xaAcrPAllValParamsP(params))) {
		panic(xaCat3(
	"acr-pass: hook stub ",
	nm,
	" must take only val parameters (no raw i64/f64 representation)",
))
	} else if ((!alTruthy(xaAcrPValRetsP(xaAirFnRets(fn)))) || alTruthy(xaAcrPVarResultsP(xaAirFnAttrs(fn)))) {
		panic(xaCat3("acr-pass: hook stub ", nm, " must return a single val (no raw i64/f64 representation)"))
	} else {
		return true
	}
}

// Build a membership map of all user-defined AIR-L function names in lmod. A function whose base name is a
// supervision/TCP/UDP hook stub maps to its (rt_acr_* routine, capability, arity[, denied-cap]) tuple once
// xa-acr-p-check-hook-stub approves it (a malformed stub fails closed); every other function maps to t.
// local
func xaAcrPFnNameSet(fns any, modCaps any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		hk := xaAcrPHookInfo(nm)
		if (hk == nil) {
			return xaAcrPFnNameSet(alTail(fns), modCaps, xaSbPut(nm, true, acc))
		} else {
			_ok := xaAcrPCheckHookStub(fn, hk)
			miss := func() any { if (modCaps == nil) { return nil }; return xaAcrPFirstMissingCap(xaAcrPHookModCaps(hk), alTail(modCaps)) }()
			entry := func() any { if (miss == nil) { return hk }; return []any{nth(0, hk), nth(1, hk), nth(2, hk), miss} }()
			return xaAcrPFnNameSet(alTail(fns), modCaps, xaSbPut(nm, entry, acc))
		}
	}
}

// Audit every operand in an instruction or terminator for forbidden rt_b_* / rt_clo_* imm-sym refs.
// local
func xaAcrPAuditOpsStk(stk any, fnName any, opstr any) any {
	if (stk == nil) {
		return true
	} else {
		a := alHead(stk)
		rest := alTail(stk)
		tag := xaAirVOpTag(a)
		if alEq(tag, alSym("imm-sym")) {
			s := alStr(xaAirVOpArg1(a))
			if alTruthy(xaAcrPForbiddenSymP(s)) {
				panic(xaCat3("acr-pass: unsupported runtime symbol in ", fnName, xaCat4(" (", opstr, "): ", s)))
			} else {
				return xaAcrPAuditOpsStk(rest, fnName, opstr)
			}
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAcrPAuditOpsStk(xaAppendFast(xaAirVOpArg2(a), rest), fnName, opstr)
		} else if alEq(tag, alSym("sw-arm")) {
			bref := xaAirVOpArg2(a)
			return xaAcrPAuditOpsStk(
				func() any { if pairp(bref) { return alCons(bref, rest) }; return rest }(),
				fnName,
				opstr,
			)
		} else {
			return xaAcrPAuditOpsStk(rest, fnName, opstr)
		}
	}
}

// True when a call.rt attribute list carries the lowering's (send-move "i64-vec"|"f64-vec") mark, i.e. its
// message is a uniquely owned (`!i64-vec` / `!f64-vec`) packed vector the sender can no longer reach.
// local
func xaAcrPSendMoveAttrP(attrs any) any {
	if (!pairp(attrs)) {
		return nil
	} else if (pairp(alHead(attrs)) &&
		alEqual(alStr(alHead(alHead(attrs))), "send-move") &&
		pairp(alTail(alHead(attrs))) &&
		(alEqual(nth(1, alHead(attrs)), "i64-vec") || alEqual(nth(1, alHead(attrs)), "f64-vec"))) {
		return true
	} else {
		return xaAcrPSendMoveAttrP(alTail(attrs))
	}
}

// Audit and rewrite one AIR-L instruction of a function whose SSA value table is valtbl; returns
// (cons new-inst delta-rewrites).
// local
func xaAcrPRwInst(ins any, fnName any, userFns any, valtbl any) any {
	op := xaAirInstOp(ins)
	opstr := alStr(op)
	args := xaAirInstArgs(ins)
	if alEqual(opstr, "call.rt") {
		tgt := xaAirVCalleeName(args)
		if alTruthy(xaAcrPForbiddenSymP(tgt)) {
			panic(xaCat4("acr-pass: unsupported runtime call in ", fnName, ": ", tgt))
		} else {
			rw := func() any { if (alEqual(tgt, "rt_b_send") && alTruthy(xaAcrPSendMoveAttrP(xaAirInstAttrs(ins)))) { return "rt_acr_send_move" }; return xaAcrPRewriteActorRt(tgt) }()
			xaAcrPAuditOpsStk(
				func() any { if pairp(args) { return alTail(args) }; return nil }(),
				fnName,
				opstr,
			)
			if (rw == nil) {
				return alCons(ins, 0)
			} else {
				return alCons(xaAirMkInst(
					xaAirInstDsts(ins),
					op,
					alCons([]any{alSym("imm-sym"), rw}, alTail(args)),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				), 1)
			}
		}
	} else if (alEqual(opstr, "call") || alEqual(opstr, "call.u")) {
		tgt := xaAirVCalleeName(args)
		xaAcrPAuditOpsStk(
			func() any { if pairp(args) { return alTail(args) }; return nil }(),
			fnName,
			opstr,
		)
		hk := xaAcrPRewriteLinkHook(tgt, userFns)
		if (hk == nil) {
			return alCons(ins, 0)
		} else {
			_ok := xaAcrPCheckHookSite(
				hk,
				tgt,
				func() any { if pairp(args) { return alTail(args) }; return nil }(),
				xaAcrPValDstsP(xaAirInstDsts(ins)),
				valtbl,
				fnName,
				opstr,
			)
			return alCons(xaAirMkInst(
				xaAirInstDsts(ins),
				"call.rt",
				alCons([]any{alSym("imm-sym"), nth(0, hk)}, alTail(args)),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAcrPHookAttrs(xaAirInstAttrs(ins), hk),
			), 1)
		}
	} else if alEqual(opstr, "h.clo.new") {
		tgt := xaAirVCalleeName(args)
		if alTruthy(xaAcrPForbiddenHcloP(tgt, userFns)) {
			panic(xaCat4("acr-pass: unsupported closure target in ", fnName, ": ", tgt))
		} else if (!(xaAcrPRewriteLinkHook(tgt, userFns) == nil)) {
			panic(xaCat4("acr-pass: hook stub used as a first-class value in ", fnName, ": ", tgt))
		} else {
			prefixedP := xaAcrPStartsWithP(tgt, "__xa_b_")
			shadowedP := alAnd((!alTruthy(prefixedP)), func() any { return xaSbHasP(tgt, userFns) })
			rw := func() any { if alTruthy(shadowedP) { return nil }; return xaAcrPRewriteActorClo(tgt) }()
			xaAcrPAuditOpsStk(
				func() any { if pairp(args) { return alTail(args) }; return nil }(),
				fnName,
				opstr,
			)
			if (rw == nil) {
				return alCons(ins, 0)
			} else {
				return alCons(xaAirMkInst(
					xaAirInstDsts(ins),
					op,
					alCons([]any{alSym("imm-sym"), rw}, alTail(args)),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				), 1)
			}
		}
	} else if (alEqual(opstr, "l.sym.addr") || alEqual(opstr, "l.sym-addr")) {
		tgt := func() any { if pairp(args) { return alStr(xaAirVOpArg1(alHead(args))) }; return "" }()
		if alTruthy(xaAcrPForbiddenSymP(tgt)) {
			panic(xaCat4("acr-pass: unsupported l.sym.addr target in ", fnName, ": ", tgt))
		} else if (!(xaAcrPRewriteLinkHook(tgt, userFns) == nil)) {
			panic(xaCat4("acr-pass: hook stub used as a first-class value in ", fnName, ": ", tgt))
		} else {
			xaAcrPAuditOpsStk(args, fnName, opstr)
			return alCons(ins, 0)
		}
	} else {
		xaAcrPAuditOpsStk(args, fnName, opstr)
		return alCons(ins, 0)
	}
}

// Audit and rewrite one AIR-L terminator of a function with SSA value table valtbl and return list rets;
// returns (cons new-term delta-rewrites).
// local
func xaAcrPRwTerm(term any, fnName any, userFns any, valtbl any, rets any) any {
	if (term == nil) {
		return alCons(nil, 0)
	} else {
		op := xaAirTermOp(term)
		opstr := alStr(op)
		args := xaAirTermArgs(term)
		if alEqual(opstr, "tailcall.rt") {
			tgt := xaAirVCalleeName(args)
			if alTruthy(xaAcrPForbiddenSymP(tgt)) {
				panic(xaCat4("acr-pass: unsupported runtime tailcall in ", fnName, ": ", tgt))
			} else {
				rw := xaAcrPRewriteActorRt(tgt)
				xaAcrPAuditOpsStk(
					func() any { if pairp(args) { return alTail(args) }; return nil }(),
					fnName,
					opstr,
				)
				if (rw == nil) {
					return alCons(term, 0)
				} else {
					return alCons(xaAirMkTerm(
						op,
						alCons([]any{alSym("imm-sym"), rw}, alTail(args)),
						xaAirTermSrc(term),
						xaAirTermAttrs(term),
					), 1)
				}
			}
		} else if (alEqual(opstr, "tailcall") || alEqual(opstr, "tailcall.u")) {
			tgt := xaAirVCalleeName(args)
			xaAcrPAuditOpsStk(
				func() any { if pairp(args) { return alTail(args) }; return nil }(),
				fnName,
				opstr,
			)
			hk := xaAcrPRewriteLinkHook(tgt, userFns)
			if (hk == nil) {
				return alCons(term, 0)
			} else {
				_ok := xaAcrPCheckHookSite(
					hk,
					tgt,
					func() any { if pairp(args) { return alTail(args) }; return nil }(),
					xaAcrPValRetsP(rets),
					valtbl,
					fnName,
					opstr,
				)
				return alCons(xaAirMkTerm(
					"tailcall.rt",
					alCons([]any{alSym("imm-sym"), nth(0, hk)}, alTail(args)),
					xaAirTermSrc(term),
					xaAcrPHookAttrs(xaAirTermAttrs(term), hk),
				), 1)
			}
		} else {
			xaAcrPAuditOpsStk(args, fnName, opstr)
			return alCons(term, 0)
		}
	}
}

// Rewrite all instructions in a block; returns (cons new-insts-list rewrite-count).
// local
func xaAcrPRwInstsLoop(insts any, i any, n any, fnName any, userFns any, valtbl any, acc any, nRw any) any {
	if (i >= n) {
		return alCons(reverse(acc), nRw)
	} else {
		r := xaAcrPRwInst(xaAirVInstAt(insts, i), fnName, userFns, valtbl)
		return xaAcrPRwInstsLoop(
			insts,
			alWrap((i + 1)),
			n,
			fnName,
			userFns,
			valtbl,
			alCons(alHead(r), acc),
			alWrap((nRw + alTail(r))),
		)
	}
}

// Construct a fresh block-name to block-index map for an AIR-L function.
// local
func xaAcrPBuildBlkidx(blocks any, i any, nb any, acc any) any {
	if (i >= nb) {
		return acc
	} else {
		return xaAcrPBuildBlkidx(
			blocks,
			alWrap((i + 1)),
			nb,
			xaSbPut(xaAirBlkName(xaAirVBlkAt(blocks, i)), i, acc),
		)
	}
}

// Extract deduplicated target block IDs from blk-ref and sw-arm operands.
// local
func xaAcrPCollectSuccArgs(args any, blkidx any, seen any, acc any) any {
	if (args == nil) {
		return alCons(seen, acc)
	} else {
		a := alHead(args)
		tag := xaAirVOpTag(a)
		bname := func() any {
			if alEq(tag, alSym("blk-ref")) {
				return xaAirVOpArg1(a)
			} else if alEq(tag, alSym("sw-arm")) {
				bref := xaAirVOpArg2(a)
				if alEq(xaAirVOpTag(bref), alSym("blk-ref")) {
					return xaAirVOpArg1(bref)
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		bhit := func() any { if (bname == nil) { return nil }; return xaSbGet(bname, blkidx) }()
		if ((bhit == nil) || alTruthy(xaSbHasP(alTail(bhit), seen))) {
			return xaAcrPCollectSuccArgs(alTail(args), blkidx, seen, acc)
		} else {
			bid := alTail(bhit)
			return xaAcrPCollectSuccArgs(alTail(args), blkidx, xaSbPut(bid, true, seen), alCons(bid, acc))
		}
	}
}

// Scan block instructions for h.catch.enter and h.case outgoing block edges.
// local
func xaAcrPCollectSuccInsts(insts any, i any, n any, blkidx any, seen any, acc any) any {
	if (i >= n) {
		return alCons(seen, acc)
	} else {
		ins := xaAirVInstAt(insts, i)
		opstr := alStr(xaAirInstOp(ins))
		if (alEqual(opstr, "h.catch.enter") || alEqual(opstr, "h.case")) {
			r := xaAcrPCollectSuccArgs(xaAirInstArgs(ins), blkidx, seen, acc)
			return xaAcrPCollectSuccInsts(insts, alWrap((i + 1)), n, blkidx, alHead(r), alTail(r))
		} else {
			return xaAcrPCollectSuccInsts(insts, alWrap((i + 1)), n, blkidx, seen, acc)
		}
	}
}

// Collect deduplicated successor block IDs for one AIR-L basic block.
// local
func xaAcrPBlkSuccs(blk any, blkidx any) any {
	term := xaAirBlkTerm(blk)
	r0 := func() any { if (term == nil) { return alCons(map[any]any{}, nil) }; return xaAcrPCollectSuccArgs(xaAirTermArgs(term), blkidx, map[any]any{}, nil) }()
	insts := xaAirBlkInsts(blk)
	r1 := xaAcrPCollectSuccInsts(insts, 0, xaAirVNinsts(insts), blkidx, alHead(r0), alTail(r0))
	return reverse(alTail(r1))
}

// Build a map bid -> successor-bid-list for every block in an AIR-L function.
// local
func xaAcrPBuildSuccsMap(blocks any, i any, nb any, blkidx any, acc any) any {
	if (i >= nb) {
		return acc
	} else {
		return xaAcrPBuildSuccsMap(
			blocks,
			alWrap((i + 1)),
			nb,
			blkidx,
			xaSbPut(i, xaAcrPBlkSuccs(xaAirVBlkAt(blocks, i), blkidx), acc),
		)
	}
}

// Explicit-stack 3-color DFS recording every back-edge target in headers, returning (cons state headers).
// local
func xaAcrPFindHeadersDfs(stk any, state any, headers any, succsM any) any {
	if (stk == nil) {
		return alCons(state, headers)
	} else {
		top := alHead(stk)
		u := alHead(top)
		rem := alTail(top)
		if (rem == nil) {
			return xaAcrPFindHeadersDfs(alTail(stk), xaSbPut(u, 2, state), headers, succsM)
		} else {
			v := alHead(rem)
			stk1 := alCons(alCons(u, alTail(rem)), alTail(stk))
			vhit := xaSbGet(v, state)
			if (vhit == nil) {
				vs := xaSbGetVal(v, succsM)
				return xaAcrPFindHeadersDfs(alCons(alCons(v, vs), stk1), xaSbPut(v, 1, state), headers, succsM)
			} else if (alTail(vhit) == 1) {
				return xaAcrPFindHeadersDfs(stk1, state, xaSbPut(v, true, headers), succsM)
			} else {
				return xaAcrPFindHeadersDfs(stk1, state, headers, succsM)
			}
		}
	}
}

// Run header discovery across every block 0..nb-1 so catch-handler/unlinked regions are also covered.
// local
func xaAcrPFindAllHeaders(b any, nb any, state any, headers any, succsM any) any {
	if (b >= nb) {
		return headers
	} else if alTruthy(xaSbHasP(b, state)) {
		return xaAcrPFindAllHeaders(alWrap((b + 1)), nb, state, headers, succsM)
	} else {
		sb := xaSbGetVal(b, succsM)
		r := xaAcrPFindHeadersDfs([]any{alCons(b, sb)}, xaSbPut(b, 1, state), headers, succsM)
		return xaAcrPFindAllHeaders(alWrap((b + 1)), nb, alHead(r), alTail(r), succsM)
	}
}

// Fail closed if a cycle-header block carries any raw ptr-typed block parameter.
// local
func xaAcrPCheckNoPtrParams(params any, fnName any, blkName any) any {
	if (params == nil) {
		return true
	} else {
		pty := alStr(xaAirVParamType(alHead(params)))
		if alEqual(pty, "ptr") {
			panic(xaCat4("acr-pass: cycle header has raw ptr block parameter in ", fnName, " block ", blkName))
		} else {
			return xaAcrPCheckNoPtrParams(alTail(params), fnName, blkName)
		}
	}
}

// Construct the canonical AIR-L rt_acr_poll call instruction (0 dsts, GC safepoint).
// local
func xaAcrPMkPollInst() any {
	return xaAirMkInst(nil, "call.rt", []any{[]any{alSym("imm-sym"), "rt_acr_poll"}}, nil, nil, nil)
}

// Insert poll-inst immediately after any leading l.clo.self instructions in entry block 0.
// local
func xaAcrPInsertAfterCloSelf(insts any, pollInst any, acc any) any {
	if (insts == nil) {
		return reverse(alCons(pollInst, acc))
	} else {
		ins := alHead(insts)
		opstr := alStr(xaAirInstOp(ins))
		if alEqual(opstr, "l.clo.self") {
			return xaAcrPInsertAfterCloSelf(alTail(insts), pollInst, alCons(ins, acc))
		} else {
			return xaRevPrepend(acc, alCons(pollInst, insts))
		}
	}
}

// Audit, rewrite, and optionally insert preemption polls across all blocks of one AIR-L function (SSA value
// table valtbl and return list rets feed the hook call-site checks).
// local
func xaAcrPProcBlks(blocks any, i any, nb any, fnName any, userFns any, valtbl any, rets any, preemptP any, headers any, pollInst any, acc any, nRw any, nPolls any) any {
	if (i >= nb) {
		return []any{xaAirListToVec(reverse(acc)), nRw, nPolls}
	} else {
		blk := xaAirVBlkAt(blocks, i)
		bname := xaAirBlkName(blk)
		bparams := xaAirBlkParams(blk)
		insts := xaAirBlkInsts(blk)
		isHdr := alAnd(preemptP, func() any { return xaSbHasP(i, headers) })
		_ = func() any { if alTruthy(isHdr) { return xaAcrPCheckNoPtrParams(bparams, fnName, bname) }; return true }()
		ir := xaAcrPRwInstsLoop(insts, 0, xaAirVNinsts(insts), fnName, userFns, valtbl, nil, 0)
		insts1 := alHead(ir)
		rwI := alTail(ir)
		tr := xaAcrPRwTerm(xaAirBlkTerm(blk), fnName, userFns, valtbl, rets)
		term1 := alHead(tr)
		rwT := alTail(tr)
		needPoll := alAnd(preemptP, func() any { return alOr((i == 0), func() any { return isHdr }) })
		insts2 := func() any {
			if (!alTruthy(needPoll)) {
				return insts1
			} else if (i == 0) {
				return xaAcrPInsertAfterCloSelf(insts1, pollInst, nil)
			} else {
				return alCons(pollInst, insts1)
			}
		}()
		nblk := xaAirMkBlk(i, bname, bparams, xaAirListToVec(insts2), term1, xaAirBlkAttrs(blk))
		return xaAcrPProcBlks(
			blocks,
			alWrap((i + 1)),
			nb,
			fnName,
			userFns,
			valtbl,
			rets,
			preemptP,
			headers,
			pollInst,
			alCons(nblk, acc),
			alWrap((nRw + alWrap((rwI + rwT)))),
			alWrap((nPolls + func() any { if alTruthy(needPoll) { return 1 }; return 0 }())),
		)
	}
}

// True when an instruction attribute list carries the `(cap ffi)` foreign-pointer marker.
// local
func xaAcrPRmFfiAttrP(attrs any) any {
	if (!pairp(attrs)) {
		return nil
	} else if alEqual(alHead(attrs), []any{"cap", "ffi"}) {
		return true
	} else {
		return xaAcrPRmFfiAttrP(alTail(attrs))
	}
}

// The single `ptr` destination name of a `(l.i64.to.ptr x) (cap ffi)` instruction, or nil.
// local
func xaAcrPRmDefName(ins any) any {
	ds := xaAirInstDsts(ins)
	d0 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alHead(ds) }; return nil }()
	if (pairp(d0) &&
		alEqual(alStr(nth(1, d0)), "ptr") &&
		alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.i64.to.ptr") &&
		alTruthy(xaAcrPRmFfiAttrP(xaAirInstAttrs(ins)))) {
		return alHead(d0)
	} else {
		return nil
	}
}

// Map from each foreign `ptr` name defined in insts[i..n) of block b to `(b . defining-inst)`.
// local
func xaAcrPRmDefsInsts(insts any, i int64, n int64, b int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := xaAirVInstAt(insts, i)
		nm := xaAcrPRmDefName(ins)
		return xaAcrPRmDefsInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			func() any { if (nm == nil) { return m }; return alPut(m, nm, alCons(b, ins)) }(),
		)
	}
}

// Foreign `ptr` definitions of blocks[b..nb) (see xa-acr-p-rm-defs-insts).
// local
func xaAcrPRmDefs(blocks any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blocks, b))
		return xaAcrPRmDefs(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAcrPRmDefsInsts(insts, 0, xaAirVNinsts(insts), b, m),
		)
	}
}

// Walks operand list ops (then the pending lists of stk) and adds each foreign `ptr` defined outside block b to
// acc `(seen . names-in-first-use-order)`; descends into `blk-ref` edge arguments and `sw-arm` targets.
// local
func xaAcrPRmOps(ops any, stk any, defs any, b int64, acc any) any {
	if (!pairp(ops)) {
		if (stk == nil) {
			return acc
		} else {
			return xaAcrPRmOps(alHead(stk), alTail(stk), defs, b, acc)
		}
	} else if (!pairp(alHead(ops))) {
		return xaAcrPRmOps(alTail(ops), stk, defs, b, acc)
	} else if alEq(alHead(alHead(ops)), alSym("var")) {
		nm := nth(1, alHead(ops))
		d := alGet(defs, nm)
		return xaAcrPRmOps(
			alTail(ops),
			stk,
			defs,
			b,
			func() any { if ((d == nil) || (alHead(d) == b) || alHas(alHead(acc), nm)) { return acc }; return alCons(alPut(alHead(acc), nm, true), alCons(nm, alTail(acc))) }(),
		)
	} else if alEq(alHead(alHead(ops)), alSym("blk-ref")) {
		return xaAcrPRmOps(nth(2, alHead(ops)), alCons(alTail(ops), stk), defs, b, acc)
	} else if alEq(alHead(alHead(ops)), alSym("sw-arm")) {
		return xaAcrPRmOps([]any{nth(2, alHead(ops))}, alCons(alTail(ops), stk), defs, b, acc)
	} else {
		return xaAcrPRmOps(alTail(ops), stk, defs, b, acc)
	}
}

// Foreign pointers used by insts[i..n) of block b but defined elsewhere, accumulated as in xa-acr-p-rm-ops.
// local
func xaAcrPRmUses(insts any, i int64, n int64, defs any, b int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAcrPRmUses(
			insts,
			alWrap((i + 1)),
			n,
			defs,
			b,
			xaAcrPRmOps(xaAirInstArgs(xaAirVInstAt(insts, i)), nil, defs, b, acc),
		)
	}
}

// The block-local copies of the pointers names (reversed onto acc) plus the substitution old -> copy.
// local
func xaAcrPRmCopies(names any, defs any, b int64, acc any, subst any) any {
	if (names == nil) {
		return alCons(acc, subst)
	} else {
		ins := alTail(alGet(defs, alHead(names)))
		d0 := alHead(xaAirInstDsts(ins))
		nn := alCat(alStr(alHead(names)), "_acrm", alStr(b))
		cp := xaAirMkInst(
			[]any{alCons(nn, alTail(d0))},
			xaAirInstOp(ins),
			xaAirInstArgs(ins),
			xaAirInstFacts(ins),
			xaAirInstSrc(ins),
			xaAirInstAttrs(ins),
		)
		return xaAcrPRmCopies(
			alTail(names),
			defs,
			b,
			alCons(cp, acc),
			alPut(subst, alHead(names), []any{alSym("var"), nn}),
		)
	}
}

// insts[i..n) appended to the reversed list acc, as a vector.
// local
func xaAcrPRmCat(insts any, i int64, n int64, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAcrPRmCat(insts, alWrap((i + 1)), n, alCons(xaAirVInstAt(insts, i), acc))
	}
}

// Block b with its cross-block foreign-pointer uses rematerialized at its top, or blk itself when it has none.
// local
func xaAcrPRmBlk(blk any, b int64, defs any) any {
	insts := xaAirBlkInsts(blk)
	n := xaAirVNinsts(insts)
	term := xaAirBlkTerm(blk)
	u0 := xaAcrPRmUses(insts, 0, n, defs, b, alCons(map[any]any{}, nil))
	u1 := func() any { if (term == nil) { return u0 }; return xaAcrPRmOps(xaAirTermArgs(term), nil, defs, b, u0) }()
	if ((b == 0) || (alTail(u1) == nil)) {
		return blk
	} else {
		cs := xaAcrPRmCopies(reverse(alTail(u1)), defs, b, nil, map[any]any{})
		sinsts := xaAirOptSubstInstsIfChanged(xaAcrPRmCat(insts, 0, n, nil), 0, n, alTail(cs))
		return xaAirMkBlk(
			xaAirBlkId(blk),
			xaAirBlkName(blk),
			xaAirBlkParams(blk),
			xaAcrPRmCat(sinsts, 0, n, alHead(cs)),
			xaAirOptSubstTerm(term, alTail(cs)),
			xaAirBlkAttrs(blk),
		)
	}
}

// blocks[b..nb) through xa-acr-p-rm-blk, as a reversed-then-restored list.
// local
func xaAcrPRmBlks(blocks any, b int64, nb int64, defs any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		return xaAcrPRmBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			defs,
			alCons(xaAcrPRmBlk(xaAirVBlkAt(blocks, b), b, defs), acc),
		)
	}
}

// fn with every foreign `ptr` read outside its defining block rematerialized there (see the section header);
// fn itself when it defines no foreign pointer.
// local
func xaAcrPRematFfiFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	defs := xaAcrPRmDefs(blocks, 0, nb, map[any]any{})
	if (alLen(defs) == 0) {
		return fn
	} else {
		return xaAirOptRebuildFn(fn, xaAirListToVec(xaAcrPRmBlks(blocks, 0, nb, defs, nil)))
	}
}

// Process one AIR-L function: audit, rewrite actor ops, insert entry/loop polls, and rebuild via xa-air-opt-rebuild-fn.
// Preemption first revokes the writable-versioned fast loops (xa-air-opt-loop-unforce-fn) and the loop-carried
// writable flags (xa-air-pwf-uncarry-fn): a cycle-header poll is a GC safepoint, so no in-place store may rely on an
// ownership proof made before it, and hoisted foreign pointers are rematerialized (xa-acr-p-remat-ffi-fn).
// local
func xaAcrPProcFn(fn0 any, userFns any, preemptP any, pollInst any) any {
	fn := func() any { if alTruthy(preemptP) { return xaAcrPRematFfiFn(xaAirPwfUncarryFn(xaAirOptLoopUnforceFn(fn0))) }; return fn0 }()
	fname := xaAirFnName(fn)
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	if (nb <= 0) {
		return []any{fn, 0, 0}
	} else {
		headers := func() any {
			if alTruthy(preemptP) {
				blkidx := xaAcrPBuildBlkidx(blocks, 0, nb, map[any]any{})
				succsM := xaAcrPBuildSuccsMap(blocks, 0, nb, blkidx, map[any]any{})
				return xaAcrPFindAllHeaders(0, nb, map[any]any{}, map[any]any{}, succsM)
			} else {
				return map[any]any{}
			}
		}()
		br := xaAcrPProcBlks(
			blocks,
			0,
			nb,
			fname,
			userFns,
			xaAirFnValtbl(fn),
			xaAirFnRets(fn),
			preemptP,
			headers,
			pollInst,
			nil,
			0,
			0,
		)
		nfn := xaAirOptRebuildFn(fn, nth(0, br))
		return []any{nfn, nth(1, br), nth(2, br)}
	}
}

// Process every function in lmod, accumulating rebuilt functions and rewrite/poll counts.
// local
func xaAcrPProcFns(fns any, userFns any, preemptP any, pollInst any, acc any, nFns any, nRw any, nPolls any) any {
	if (fns == nil) {
		return []any{reverse(acc), nFns, nRw, nPolls}
	} else {
		r := xaAcrPProcFn(alHead(fns), userFns, preemptP, pollInst)
		return xaAcrPProcFns(
			alTail(fns),
			userFns,
			preemptP,
			pollInst,
			alCons(nth(0, r), acc),
			alWrap((nFns + 1)),
			alWrap((nRw + nth(1, r))),
			alWrap((nPolls + nth(2, r))),
		)
	}
}

// Minimum function count before an ACR phase pays for the worker pool; smaller modules stay sequential.
func xaAcrPgMinFns() any {
	return 48
}

// Target number of weight-balanced groups per phase: enough to balance the 8 pool threads while staying
// below pmap-vec's 126-task direct dispatch limit (a group-split pass yields at most 2x + 1 groups).
func xaAcrPgNtasks() any {
	return 48
}

// Pair every AIR function with its size weight (2 + instruction count per block) in order: (witems . total).
func xaAcrPgWeighFns(fns any, acc any, tot any) any {
	if (fns == nil) {
		return alCons(reverse(acc), tot)
	} else {
		w := xaAirHfnWeight(alHead(fns))
		return xaAcrPgWeighFns(alTail(fns), alCons(alCons(w, alHead(fns)), acc), alWrap((tot + w)))
	}
}

// Split weighted items into contiguous groups in order: a group closes once it reaches cap, and an item that would
// push a non-empty group past cap opens a new group, so heavy items run alone. Returns the groups in order.
func xaAcrPgGroupLoop(witems any, cap_2 any, cur any, curW any, acc any) any {
	if (witems == nil) {
		return reverse(func() any { if (cur == nil) { return acc }; return alCons(reverse(cur), acc) }())
	} else {
		w := alHead(alHead(witems))
		it := alTail(alHead(witems))
		nw := alWrap((curW + w))
		if ((!(cur == nil)) && (nw > cap_2)) {
			if (w >= cap_2) {
				return xaAcrPgGroupLoop(alTail(witems), cap_2, nil, 0, alCons([]any{it}, alCons(reverse(cur), acc)))
			} else {
				return xaAcrPgGroupLoop(alTail(witems), cap_2, []any{it}, w, alCons(reverse(cur), acc))
			}
		} else if (nw >= cap_2) {
			return xaAcrPgGroupLoop(alTail(witems), cap_2, nil, 0, alCons(reverse(alCons(it, cur)), acc))
		} else {
			return xaAcrPgGroupLoop(alTail(witems), cap_2, alCons(it, cur), nw, acc)
		}
	}
}

// Group cap for a total weight: total / ntasks, at least 1.
func xaAcrPgCap(tot any, ntasks any) any {
	c := alWrap(alDiv(tot, ntasks))
	if (c < 1) {
		return 1
	} else {
		return c
	}
}

// Partition AIR functions into contiguous weight-balanced groups for ordered pmap-vec dispatch.
func xaAcrPgFnGroups(fns any, ntasks any) any {
	wr := xaAcrPgWeighFns(fns, nil, 0)
	return xaAcrPgGroupLoop(alHead(wr), xaAcrPgCap(alTail(wr), ntasks), nil, 0, nil)
}

// True when a function list is large enough for a parallel ACR phase.
func xaAcrPgP(fns any) any {
	return (xaListLen(fns) >= xaAcrPgMinFns())
}

// pmap-vec worker: audit, rewrite and poll one contiguous group of functions; returns (fns n-fns n-rw n-polls).
// local
func xaAcrPProcChunk(task any) any {
	return xaAcrPProcFns(nth(0, task), nth(1, task), nth(2, task), nth(3, task), nil, 0, 0, 0)
}

// Build the proc-chunk task vector (group user-fns preempt-p poll-inst), one task per group in order.
// local
func xaAcrPMkProcTasks(groups any, userFns any, preemptP any, pollInst any, acc any) any {
	if (groups == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAcrPMkProcTasks(
			alTail(groups),
			userFns,
			preemptP,
			pollInst,
			alCons([]any{alHead(groups), userFns, preemptP, pollInst}, acc),
		)
	}
}

// Concatenate proc-chunk results in group order and sum their function, rewrite and poll counts.
// local
func xaAcrPMergeProc(resVec any, i any, n any, accRev any, nFns any, nRw any, nPolls any) any {
	if (i >= n) {
		return []any{reverse(accRev), nFns, nRw, nPolls}
	} else {
		r := alAt(resVec, i)
		return xaAcrPMergeProc(
			resVec,
			alWrap((i + 1)),
			n,
			xaRevPrepend(nth(0, r), accRev),
			alWrap((nFns + nth(1, r))),
			alWrap((nRw + nth(2, r))),
			alWrap((nPolls + nth(3, r))),
		)
	}
}

// xa-acr-p-proc-fns over contiguous weight-balanced groups in parallel: the same functions, counts and first error.
// local
func xaAcrPProcFnsPar(fns any, userFns any, preemptP any, pollInst any) any {
	if (!alTruthy(xaAcrPgP(fns))) {
		return xaAcrPProcFns(fns, userFns, preemptP, pollInst, nil, 0, 0, 0)
	} else {
		tasks := xaAcrPMkProcTasks(xaAcrPgFnGroups(fns, xaAcrPgNtasks()), userFns, preemptP, pollInst, nil)
		resVec := pmapVec(xaAcrPProcChunk, tasks)
		return xaAcrPMergeProc(resVec, 0, alLen(resVec), nil, 0, 0, 0)
	}
}

// pmap-vec worker: verify one contiguous group of AIR functions against the shared module context, returning
// the reversed diagnostic accumulator xa-air-v-verify-funcs-loop builds.
// local
func xaAcrVerifyChunk(task any) any {
	return xaAirVVerifyFuncsLoop(nth(0, task), nth(1, task), nth(2, task), nth(3, task), nth(4, task), nil)
}

// Build the verify-chunk task vector (group mod-attrs fn-map data-map allow-priv-p) in group order.
// local
func xaAcrMkVerifyTasks(groups any, modAttrs any, fnMap any, dataMap any, allowPrivP any, acc any) any {
	if (groups == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAcrMkVerifyTasks(
			alTail(groups),
			modAttrs,
			fnMap,
			dataMap,
			allowPrivP,
			alCons([]any{alHead(groups), modAttrs, fnMap, dataMap, allowPrivP}, acc),
		)
	}
}

// Stack the reversed per-group accumulators onto acc in group order, as the sequential loop would.
// local
func xaAcrVerifyMerge(resVec any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAcrVerifyMerge(resVec, alWrap((i + 1)), n, xaAppendFast(alAt(resVec, i), acc))
	}
}

// Parallel twin of xa-air-verify-mod-opts: the same module-level data, name and entry-alias checks, then every
// function verified in contiguous parallel groups, returning the identical (ok-p errors) result in order.
func xaAcrVerifyModPar(mod any, allowPrivP any) any {
	funcs := xaAirModFuncs(mod)
	if (!alTruthy(xaAcrPgP(funcs))) {
		return xaAirVerifyModOpts(mod, allowPrivP)
	} else {
		modAttrs := xaAirModAttrs(mod)
		ep := func() any { if ((allowPrivP == nil) && alTruthy(xaAirVHasAttrP(modAttrs, "privileged"))) { return []any{alCat("[AIR verify] ", alCat(alStr(xaAirModName(mod)), ": Module declares privileged attr without allow-privileged-p"))} }; return nil }()
		modPrivP := alAnd(allowPrivP, func() any { return xaAirVHasAttrP(modAttrs, "privileged") })
		dmRes := xaAirVBuildDataMapOpts(xaAirModData(mod), map[any]any{}, modPrivP, ep)
		dataMap := alHead(dmRes)
		fmRes := xaAirVBuildFnMap(funcs, map[any]any{}, alTail(dmRes))
		fnMap := xaAirVAttachEffCaps(funcs, alHead(fmRes), modPrivP)
		e1b := xaAirVCheckAllEntryAliases(funcs, fnMap, map[any]any{}, alTail(fmRes))
		tasks := xaAcrMkVerifyTasks(
			xaAcrPgFnGroups(funcs, xaAcrPgNtasks()),
			modAttrs,
			fnMap,
			dataMap,
			allowPrivP,
			nil,
		)
		resVec := pmapVec(xaAcrVerifyChunk, tasks)
		errs := reverse(xaAcrVerifyMerge(resVec, 0, alLen(resVec), e1b))
		return []any{(errs == nil), errs}
	}
}

// Audit lmod/cmod0b/bclo-refs0 for unsupported features, rewrite actor ops/closures, optionally
// insert entry and loop-header rt_acr_poll calls, fix effects, and verify via stock AIR verifier.
// Large modules audit/rewrite and verify in ordered parallel groups (same result and first error).
func xaAcrAuditAndRewriteMod(lmod any, cmod0b any, bcloRefs0 any, preemptP any) any {
	_d0 := xaAcrPAuditSexpStk([]any{xaAirModData(lmod)}, "lmod-data")
	_d1 := func() any { if (cmod0b == nil) { return true }; return xaAcrPAuditSexpStk([]any{xaCmodXcmdata(cmod0b)}, "cmod-data") }()
	_d2 := func() any { if (cmod0b == nil) { return true }; return xaAcrPAuditSexpStk([]any{xaCmodXcmquos(cmod0b)}, "cmod-quotes") }()
	bcloNew := xaAcrPFilterBcloRefs(bcloRefs0, nil)
	fns0 := xaAirModFuncs(lmod)
	modCaps := func() any { if (cmod0b == nil) { return nil }; return xaCmodCaps(cmod0b) }()
	userFns := xaAcrPFnNameSet(fns0, modCaps, map[any]any{})
	pollInst := xaAcrPMkPollInst()
	pr := xaAcrPProcFnsPar(fns0, userFns, preemptP, pollInst)
	fns1 := xaAirLFixEffectsOpts(nth(0, pr), nil)
	lmodNew := xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), fns1, xaAirModAttrs(lmod))
	ver := xaAcrVerifyModPar(lmodNew, nil)
	if (nth(0, ver) == nil) {
		panic(alCat("acr-pass: AIR verification failed: ", xaBeX64JoinErrs(nth(1, ver))))
	} else {
		return []any{lmodNew, bcloNew, []any{nth(1, pr), nth(2, pr), nth(3, pr)}}
	}
}

// Lower the 8 stage-1 def chunks in order on this thread, as xa-air-m4b-par-vhl-chunk lowers each chunk, raising
// a chunk's lowering error; returns a list of (hfuncs chunk-data data-kinds) in chunk order.
// local
func xaAcrFrLowerChunks(tasks any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		task := alAt(tasks, i)
		st0 := xaAirLMkSt(nth(2, task), map[any]any{}, nil, nth(0, task))
		st0a := xaAirLStSetOpts(st0, nth(4, task), nil, nil, nth(3, task))
		lr := xaAirLLowerDefsLoop(nth(1, task), st0a, nil)
		if alTruthy(xaAirErrP(lr)) {
			panic(alTail(lr))
		} else {
			chunkData := alTail(alTail(lr))
			return xaAcrFrLowerChunks(
				tasks,
				alWrap((i + 1)),
				n,
				alCons([]any{alHead(alTail(lr)), chunkData, xaAirH2lBuildDataKinds(chunkData, map[any]any{})}, acc),
			)
		}
	}
}

// Concatenate every chunk's lowered functions in chunk order.
// local
func xaAcrFrAllHfns(chunks any, accRev any) any {
	if (chunks == nil) {
		return reverse(accRev)
	} else {
		return xaAcrFrAllHfns(alTail(chunks), xaRevPrepend(nth(0, alHead(chunks)), accRev))
	}
}

// Concatenate every chunk's AIR data in chunk order (the stage-1 module data).
// local
func xaAcrFrAllData(chunks any, accRev any) any {
	if (chunks == nil) {
		return reverse(accRev)
	} else {
		return xaAcrFrAllData(alTail(chunks), xaRevPrepend(nth(1, alHead(chunks)), accRev))
	}
}

// Total size weight of one function group.
// local
func xaAcrFrGroupWeight(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		return xaAcrFrGroupWeight(alTail(fns), alWrap((acc + xaAirHfnWeight(alHead(fns)))))
	}
}

// Push (weight . (canonical-index . task)) for every group of one chunk; returns (next-index . acc).
// local
func xaAcrFrPushGroups(groups any, dk any, ctx any, idx any, acc any) any {
	if (groups == nil) {
		return alCons(idx, acc)
	} else {
		return xaAcrFrPushGroups(
			alTail(groups),
			dk,
			ctx,
			alWrap((idx + 1)),
			alCons(alCons(xaAcrFrGroupWeight(alHead(groups), 0), alCons(idx, alCons(alHead(groups), alCons(dk, ctx)))), acc),
		)
	}
}

// Build the weighted fused-pass tasks of all chunks in canonical (chunk, group) order.
// local
func xaAcrFrMkTasks(chunks any, cap_2 any, ctx any, idx any, acc any) any {
	if (chunks == nil) {
		return reverse(acc)
	} else {
		c := alHead(chunks)
		groups := xaAcrPgGroupLoop(alHead(xaAcrPgWeighFns(nth(0, c), nil, 0)), cap_2, nil, 0, nil)
		r := xaAcrFrPushGroups(groups, nth(2, c), ctx, idx, acc)
		return xaAcrFrMkTasks(alTail(chunks), cap_2, ctx, alHead(r), alTail(r))
	}
}

// Name set of the fused pass, built before the functions are optimized: every function name maps to t, or to its
// hook triple when its base name is a hook stub. It equals the xa-acr-p-fn-name-set map of the canonical path
// whenever every stub passes xa-acr-p-check-hook-stub, which xa-acr-fr-check-stubs applies in the pool.
// local
func xaAcrFrNameSet(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		nm := xaAirFnName(alHead(fns))
		hk := xaAcrPHookInfo(nm)
		return xaAcrFrNameSet(
			alTail(fns),
			xaSbPut(nm, func() any { if (hk == nil) { return true }; return hk }(), acc),
		)
	}
}

// Apply xa-acr-p-check-hook-stub to every optimized, not yet rewritten function of a group that user-fns maps to a
// hook triple (the same function form xa-acr-p-fn-name-set checks on the canonical path); raises on a bad stub.
// local
func xaAcrFrCheckStubs(fns any, userFns any) any {
	if (fns == nil) {
		return true
	} else if pairp(xaSbGetVal(xaAirFnName(alHead(fns)), userFns)) {
		_ok := xaAcrPCheckHookStub(alHead(fns), xaSbGetVal(xaAirFnName(alHead(fns)), userFns))
		return xaAcrFrCheckStubs(alTail(fns), userFns)
	} else {
		return xaAcrFrCheckStubs(alTail(fns), userFns)
	}
}

// pmap-vec worker of the fused pass over one group (fns data-kinds user-fns preempt-p poll-inst bclo-tbl): stock
// AIR-H opt -> H2L -> AIR-L opt, the stage-1 JIT/builtin-closure scans of the optimized functions, the hook-stub
// checks, then the ACR audit/rewrite/poll. Returns (rewritten-fns n-fns n-rw n-polls jit-p bclo-refs-in-first-use-order).
// local
func xaAcrFrChunk(task any) any {
	lfns := xaAirParVhlList(nth(0, task), nth(1, task), nil, nil)
	jitP := alOr(
		xaAirRtAnyJitFnP(lfns),
		func() any {
			return xaAirRtAnyJitRefP(xaAirRtShakeScanModFns(lfns, nil))
		},
	)
	br := xaAirRtCollectFnsBclos(lfns, nth(5, task), map[any]any{}, nil)
	_stubs := xaAcrFrCheckStubs(lfns, nth(2, task))
	pr := xaAcrPProcFns(lfns, nth(2, task), nth(3, task), nth(4, task), nil, 0, 0, 0)
	return []any{nth(0, pr), nth(1, pr), nth(2, pr), nth(3, pr), jitP, reverse(alTail(br))}
}

// Strip weights and canonical indices from LPT-sorted tasks: (task-vec . canonical-index-list).
// local
func xaAcrFrUnzip(sorted any, tasksRev any, idxsRev any) any {
	if (sorted == nil) {
		return alCons(xaAirListToVec(reverse(tasksRev)), reverse(idxsRev))
	} else {
		it := alTail(alHead(sorted))
		return xaAcrFrUnzip(alTail(sorted), alCons(alTail(it), tasksRev), alCons(alHead(it), idxsRev))
	}
}

// Index pool results by canonical task index.
// local
func xaAcrFrIndexRes(resVec any, p any, idxs any, m any) any {
	if (idxs == nil) {
		return m
	} else {
		return xaAcrFrIndexRes(
			resVec,
			alWrap((p + 1)),
			alTail(idxs),
			xaSbPut(alHead(idxs), alAt(resVec, p), m),
		)
	}
}

// Add the builtin-closure labels of one group (in first-use order) to the running first-use set.
// local
func xaAcrFrMergeRefs(refs any, seen any, acc any) any {
	if (refs == nil) {
		return alCons(seen, acc)
	} else if alTruthy(xaSbHasP(alHead(refs), seen)) {
		return xaAcrFrMergeRefs(alTail(refs), seen, acc)
	} else {
		return xaAcrFrMergeRefs(alTail(refs), xaSbPut(alHead(refs), true, seen), alCons(alHead(refs), acc))
	}
}

// Fold group results in canonical order: (rewritten-fns n-fns n-rw n-polls jit-p bclo-seen bclo-acc-rev).
// local
func xaAcrFrFold(rm any, i any, n any, accRev any, nFns any, nRw any, nPolls any, jitP any, seen any, bacc any) any {
	if (i >= n) {
		return []any{reverse(accRev), nFns, nRw, nPolls, jitP, seen, bacc}
	} else {
		r := xaSbGetVal(i, rm)
		mr := xaAcrFrMergeRefs(nth(5, r), seen, bacc)
		return xaAcrFrFold(
			rm,
			alWrap((i + 1)),
			n,
			xaRevPrepend(nth(0, r), accRev),
			alWrap((nFns + nth(1, r))),
			alWrap((nRw + nth(2, r))),
			alWrap((nPolls + nth(3, r))),
			alOr(jitP, func() any { return nth(4, r) }),
			alHead(mr),
			alTail(mr),
		)
	}
}

// Fused parallel front half for a parallel-size stage 1 (see the section comment); raises on any error, which
// xa-acr-front answers by replaying the canonical front half.
func xaAcrFrFast(cmod0 any, topFn any, fnLblMap0 any, preemptP any, jitMsg any) any {
	sr := xaAirLScanCmod(cmod0, topFn, nil)
	if alTruthy(xaAirErrP(sr)) {
		panic(alTail(sr))
	} else {
		defs := nth(1, alTail(sr))
		nDefs := xaListLen(defs)
		tasks := xaAirSplitChunksLoop(
			defs,
			0,
			8,
			alDiv(nDefs, 8),
			alMod(nDefs, 8),
			0,
			1000000,
			nth(0, alTail(sr)),
			topFn,
			xaAirLCmodPureCloP(cmod0, true),
			nil,
			nil,
			nil,
		)
		chunks := xaAcrFrLowerChunks(tasks, 0, alLen(tasks), nil)
		hfns := xaAcrFrAllHfns(chunks, nil)
		modData := xaAcrFrAllData(chunks, nil)
		bcloTbl := xaAirRtBcloTable()
		ctx := []any{xaAcrFrNameSet(hfns, map[any]any{}), preemptP, xaAcrPMkPollInst(), bcloTbl}
		cap_2 := xaAcrPgCap(alTail(xaAcrPgWeighFns(hfns, nil, 0)), xaAcrPgNtasks())
		wtasks := xaAcrFrMkTasks(chunks, cap_2, ctx, 0, nil)
		uz := xaAcrFrUnzip(xaAirWsortDesc(wtasks), nil, nil)
		resVec := pmapVec(xaAcrFrChunk, alHead(uz))
		fr := xaAcrFrFold(
			xaAcrFrIndexRes(resVec, 0, alTail(uz), map[any]any{}),
			0,
			alLen(resVec),
			nil,
			0,
			0,
			0,
			nil,
			map[any]any{},
			nil,
		)
		lfns := nth(0, fr)
		fnLblMap := xaAirRegLiftedLamsLoop(lfns, fnLblMap0, 0)
		cmod0b := xaAirEmitLamClos(lfns, fnLblMap, topFn, cmod0)
		dataMap := xaAirBuildDataMapLoop(modData, map[any]any{})
		b1 := xaAirRtScanSexpBclos(modData, bcloTbl, nth(5, fr), nth(6, fr))
		if (alTruthy(nth(4, fr)) || alTruthy(xaAirRtAnyJitRefP(alTail(b1)))) {
			panic(jitMsg)
		} else {
			b2 := xaAirRtScanSexpBclos(xaCmodXcmdata(cmod0b), bcloTbl, alHead(b1), alTail(b1))
			b3 := xaAirRtScanSexpBclos(xaCmodXcmquos(cmod0b), bcloTbl, alHead(b2), alTail(b2))
			_d0 := xaAcrPAuditSexpStk([]any{modData}, "lmod-data")
			_d1 := xaAcrPAuditSexpStk([]any{xaCmodXcmdata(cmod0b)}, "cmod-data")
			_d2 := xaAcrPAuditSexpStk([]any{xaCmodXcmquos(cmod0b)}, "cmod-quotes")
			bcloNew := xaAcrPFilterBcloRefs(reverse(alTail(b3)), nil)
			lmod1 := xaAirMkMod("module", modData, xaAirLFixEffectsOpts(lfns, nil), []any{"target-independent"})
			ver := xaAcrVerifyModPar(lmod1, nil)
			if (nth(0, ver) == nil) {
				panic(alCat("acr-pass: AIR verification failed: ", xaBeX64JoinErrs(nth(1, ver))))
			} else {
				return []any{
					topFn,
					fnLblMap,
					cmod0b,
					dataMap,
					lmod1,
					bcloNew,
					[]any{nth(1, fr), nth(2, fr), nth(3, fr)},
				}
			}
		}
	}
}

// Canonical front half from a prepared module: the stock stage-1 body after frontend preparation (parallel
// 8-chunk or sequential lowering exactly as xa-air-m4b-stage1-user), the JIT-host rejection with jit-msg, and
// xa-acr-audit-and-rewrite-mod. Returns (top-fn fn-lbl-map cmod0b data-map lmod1 bclo-refs1 stats).
func xaAcrFrSeq(cmod0 any, topFn any, fnLblMap0 any, parP any, preemptP any, jitMsg any) any {
	resPr := func() any {
		if alTruthy(parP) {
			sr := xaAirLScanCmod(cmod0, topFn, nil)
			if alTruthy(xaAirErrP(sr)) {
				panic(alTail(sr))
			} else {
				fnSigs := nth(0, alTail(sr))
				defs := nth(1, alTail(sr))
				pureClo := xaAirLCmodPureCloP(cmod0, true)
				nDefs := xaListLen(defs)
				nworkers := 8
				qd := alDiv(nDefs, nworkers)
				rd := alMod(nDefs, nworkers)
				tasks := xaAirSplitChunksLoop(
					defs,
					0,
					nworkers,
					qd,
					rd,
					0,
					1000000,
					fnSigs,
					topFn,
					pureClo,
					nil,
					nil,
					nil,
				)
				resVec := pmapVec(xaAirM4bParVhlChunk, tasks)
				mpr := xaAirMergeLowerChunks(resVec, 0, nil, nil)
				lfuncs := alHead(mpr)
				modData := alTail(mpr)
				fnLblMap := xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0)
				cmod0b := xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0)
				dataMap := xaAirBuildDataMapLoop(modData, map[any]any{})
				lmod := xaAirMkMod("module", modData, lfuncs, []any{"target-independent"})
				return []any{fnLblMap, cmod0b, dataMap, lmod}
			}
		} else {
			lr := xaAirLLowerModCmodOpts(cmod0, topFn, []any{"module", true, nil})
			hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
			modData := xaAirModData(hmod)
			dataMap := xaAirBuildDataMapLoop(modData, map[any]any{})
			lmod := xaAirOptCompileHmod(nil, hmod)
			lfuncs := xaAirModFuncs(lmod)
			fnLblMap := xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0)
			cmod0b := xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0)
			return []any{fnLblMap, cmod0b, dataMap, lmod}
		}
	}()
	fnLblMap := nth(0, resPr)
	cmod0b := nth(1, resPr)
	lmod := nth(3, resPr)
	if alTruthy(xaAirRtModUsesJitP(lmod)) {
		panic(jitMsg)
	} else {
		passRes := xaAcrAuditAndRewriteMod(lmod, cmod0b, xaAirRtCollectBcloRefs(lmod, cmod0b), preemptP)
		return []any{topFn, fnLblMap, cmod0b, nth(2, resPr), nth(0, passRes), nth(1, passRes), nth(2, passRes)}
	}
}

// ACR front half shared by the x86-64 and AArch64 pipelines: prepare the user module once (as stock stage 1 does),
// then take the fused parallel fast path for parallel-size programs, replaying the canonical front half on any
// fast-path error; returns (top-fn fn-lbl-map cmod0b data-map lmod1 bclo-refs1 stats).
// !caps: (!jit !io !try)
func xaAcrFront(forms any, o2P any, preemptP any, jitMsg any) any {
	cmod00 := xaAirPrepCmodOpts(forms, "all", true, nil, true, o2P, nil, nil, true)
	cmod0 := func() any { if alTruthy(preemptP) { return xaCmodWithAcrPreempt(cmod00) }; return cmod00 }()
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0)
	nF0 := alWrap((xaListLen(xaCmodXcmfunord(cmod0)) + xaListLen(xaCmodXcmtops(cmod0))))
	fnLblMap0 := xaAirBuildFnLblMap(cmod0, topFn)
	sb := xaCmodSandboxP(cmod0)
	parP := ((sb == nil) &&
		(xaCmodCaps(cmod0) == nil) &&
		(nF0 >= 160) &&
		(xaAirWproofModuleProposalsP(cmod0) == nil))
	if (!alTruthy(parP)) {
		return xaAcrFrSeq(cmod0, topFn, fnLblMap0, nil, preemptP, jitMsg)
	} else {
		r := xaTry(
			func() any {
				return xaAcrFrFast(cmod0, topFn, fnLblMap0, preemptP, jitMsg)
			},
		)
		if alEq(alAt(r, 0), alSym("ok")) {
			return alAt(r, 1)
		} else {
			return xaAcrFrSeq(cmod0, topFn, fnLblMap0, true, preemptP, jitMsg)
		}
	}
}

// Return t iff external jump target lbl is a known noreturn error trap or unwind/guard exit.
// local
func xaAcrCfgKnownTrapP(lbl any) any {
	return alAnd(
		stringp(lbl),
		func() any {
			return alAnd(
				(!(alEqual(lbl, "rt_err_i64_msg"))),
				func() any {
					return alOr(
						xaAcrPStartsWithP(lbl, "rt_err_"),
						func() any {
							return alOr(
								xaAcrPStartsWithP(lbl, "rt_prim_oob"),
								func() any {
									return alOr(
										xaAcrPStartsWithP(lbl, "rt_tail_guard"),
										func() any {
											return (alEqual(lbl, "rt_div_zero") ||
												alEqual(lbl, "rt_fatal_str") ||
												alEqual(lbl, "rt_gc_oom") ||
												alEqual(lbl, "rt_sb_stack_err") ||
												alEqual(lbl, "rt_sb_cap_err") ||
												alEqual(lbl, "rt_sandbox_fuel_err") ||
												alEqual(lbl, "rt_b_error") ||
												alEqual(lbl, "rt_unwind_return"))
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
}

// Update jump-table register tracking state across one non-terminating instruction using a strict
// whitelist matching xa-be-x64-emit-switch-jtbl so no clobber can spoof a jump-table dispatch.
// local
func xaAcrCfgStepJtbl(op any, ins any, jst any, tpfx any) any {
	if (op == 15) {
		r := nth(1, ins)
		lbl := nth(2, ins)
		if (stringp(lbl) && alTruthy(xaAcrPStartsWithP(lbl, tpfx))) {
			return []any{alSym("lea"), r, lbl}
		} else {
			return nil
		}
	} else if (op == 44) {
		dst := nth(1, ins)
		base := nth(2, ins)
		if (pairp(jst) && alEq(alHead(jst), alSym("lea")) && (nth(1, jst) == dst) && (nth(1, jst) == base)) {
			return []any{alSym("loaded"), dst, nth(2, jst)}
		} else {
			return nil
		}
	} else if ((op == 1) ||
		((op == 2) && (nth(2, ins) == 5)) ||
		(op == 4) ||
		(((op == 163) || (op == 27)) && (nth(1, ins) == nth(2, ins)))) {
		if (pairp(jst) && alEq(alHead(jst), alSym("loaded")) && (!(nth(1, jst) == nth(1, ins)))) {
			return jst
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Exact 10-byte x86-64 GS-mode reduction decrement: sub qword ptr gs:[122880], 1.
func xaAcrInlineDecBytesGs() any {
	return bytesConcat([]any{bytesU32(746801253), bytesByte(37), bytesU32(122880), bytesByte(1)})
}

// Exact 8-byte x86-64 tc-r15 reduction decrement: sub qword ptr [r15 + 122880], 1.
func xaAcrInlineDecBytesR15() any {
	return bytesConcat([]any{bytesByte(73), bytesByte(131), bytesByte(175), bytesU32(122880), bytesByte(1)})
}

// Extract the function's entry label string for globally unique inline-poll local labels, falling back to fname.
// local
func xaAcrFnPollTag(ir any, fname any) any {
	if (pairp(ir) &&
		pairp(alHead(ir)) &&
		(alEqual(alHead(alHead(ir)), 0) || alEq(alHead(alHead(ir)), alSym("lbl"))) &&
		pairp(alTail(alHead(ir))) &&
		stringp(nth(1, alHead(ir)))) {
		return nth(1, alHead(ir))
	} else {
		return fname
	}
}

// Rewrite every (9 "rt_acr_poll") in normalized x86-64 IR into an inline 2-instruction decrement+jcc
// fast path with a cold (call "rt_acr_poll_slow") stub appended at the function tail.
// local
func xaAcrInlinePollX64Loop(xs any, tag any, decB any, idx any, acc any, stubs any, orig any) any {
	if (xs == nil) {
		if (stubs == nil) {
			return orig
		} else {
			return xaAppendFast(reverse(acc), reverse(stubs))
		}
	} else {
		ins := alHead(xs)
		if (pairp(ins) &&
			alEqual(alHead(ins), 9) &&
			pairp(alTail(ins)) &&
			alEqual(nth(1, ins), "rt_acr_poll")) {
			sfx := alCat(tag, alCat("_", alStr(idx)))
			coldLbl := alCat(".Lacr_p_", sfx)
			resLbl := alCat(".Lacr_pr_", sfx)
			acc1 := alCons([]any{0, resLbl}, alCons([]any{5, "le", coldLbl}, alCons([]any{48, decB}, acc)))
			st1 := alCons([]any{7, resLbl}, alCons([]any{9, "rt_acr_poll_slow"}, alCons([]any{0, coldLbl}, stubs)))
			return xaAcrInlinePollX64Loop(alTail(xs), tag, decB, alWrap((idx + 1)), acc1, st1, orig)
		} else {
			return xaAcrInlinePollX64Loop(alTail(xs), tag, decB, idx, alCons(ins, acc), stubs, orig)
		}
	}
}

// Inline preemption fast paths in compiled x86-64 user function IR (GS mode when r15-p is nil, tc-r15 when truthy).
func xaAcrInlinePollX64(ir any, fname any, r15P any) any {
	return xaAcrInlinePollX64Loop(
		ir,
		xaAcrFnPollTag(ir, fname),
		func() any { if alTruthy(r15P) { return xaAcrInlineDecBytesR15() }; return xaAcrInlineDecBytesGs() }(),
		0,
		nil,
		nil,
		ir,
	)
}

// Rewrite every (bl "rt_acr_poll") in AArch64 user IR into an inline TC+122880 decrement+bcond fast path
// using IP0/IP1 scratch regs (x16/x17) with a cold (bl "rt_acr_poll_slow") stub appended at the function tail.
// local
func xaAcrInlinePollA64Loop(xs any, tag any, idx any, acc any, stubs any, orig any) any {
	if (xs == nil) {
		if (stubs == nil) {
			return orig
		} else {
			return xaAppendFast(reverse(acc), reverse(stubs))
		}
	} else {
		ins := alHead(xs)
		if (pairp(ins) &&
			alEq(alHead(ins), alSym("bl")) &&
			pairp(alTail(ins)) &&
			alEqual(nth(1, ins), "rt_acr_poll")) {
			sfx := alCat(tag, alCat("_", alStr(idx)))
			coldLbl := alCat(".Lacr_p_", sfx)
			resLbl := alCat(".Lacr_pr_", sfx)
			acc1 := alCons([]any{alSym("lbl"), resLbl}, alCons([]any{alSym("bcond"), "le", coldLbl}, alCons([]any{alSym("str-x"), 17, 16, 0}, alCons([]any{alSym("subs-i"), 17, 17, 1}, alCons([]any{alSym("ldr-x"), 17, 16, 0}, alCons([]any{alSym("add-i12"), 16, 28, 30}, acc))))))
			st1 := alCons([]any{alSym("b"), resLbl}, alCons([]any{alSym("bl"), "rt_acr_poll_slow"}, alCons([]any{alSym("lbl"), coldLbl}, stubs)))
			return xaAcrInlinePollA64Loop(alTail(xs), tag, alWrap((idx + 1)), acc1, st1, orig)
		} else {
			return xaAcrInlinePollA64Loop(alTail(xs), tag, idx, alCons(ins, acc), stubs, orig)
		}
	}
}

// Inline preemption fast paths in compiled AArch64 user function IR.
func xaAcrInlinePollA64(ir any, fname any) any {
	return xaAcrInlinePollA64Loop(ir, xaAcrFnPollTag(ir, fname), 0, nil, nil, ir)
}

// True iff normalized x86-64 instruction ins is the exact active-mode reduction decrement byte sequence.
// local
func xaAcrCfgInlineDecP(ins any, decB any) any {
	return (pairp(ins) &&
		(alHead(ins) == 48) &&
		pairp(alTail(ins)) &&
		stringp(nth(1, ins)) &&
		alEqual(nth(1, ins), decB))
}

// Pre-scan normalized x86-64 IR for exact cold poll stubs: (0 .L...) (9 "rt_acr_poll_slow") (7|8 resume-lbl).
// Duplicate or malformed label definitions are marked 'bad so no spoofed stub can ever validate a poll site.
// local
func xaAcrCfgScanColdStubs(xs any, addrRefs any, cm any) any {
	if (xs == nil) {
		return cm
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		if (pairp(ins) && (alHead(ins) == 0) && pairp(alTail(ins))) {
			lbl := nth(1, ins)
			if alTruthy(xaSbHasP(lbl, cm)) {
				return xaAcrCfgScanColdStubs(rest, addrRefs, xaSbPut(lbl, alSym("bad"), cm))
			} else if (stringp(lbl) &&
				alTruthy(xaAcrPStartsWithP(lbl, ".L")) &&
				(!(alTruthy(xaSbHasP(lbl, addrRefs)))) &&
				pairp(rest) &&
				pairp(alTail(rest)) &&
				alEqual(alHead(rest), []any{9, "rt_acr_poll_slow"}) &&
				pairp(alHead(alTail(rest))) &&
				(alEqual(alHead(alHead(alTail(rest))), 7) || alEqual(alHead(alHead(alTail(rest))), 8)) &&
				pairp(alTail(alHead(alTail(rest)))) &&
				alTruthy(xaAcrCfgLocalLblP(nth(1, alHead(alTail(rest)))))) {
				return xaAcrCfgScanColdStubs(
					rest,
					addrRefs,
					xaSbPut(lbl, alCons(alSym("ok"), nth(1, alHead(alTail(rest)))), cm),
				)
			} else {
				return xaAcrCfgScanColdStubs(rest, addrRefs, xaSbPut(lbl, alSym("bad"), cm))
			}
		} else {
			return xaAcrCfgScanColdStubs(rest, addrRefs, cm)
		}
	}
}

// Match a verified x86-64 inline poll fast path: exact dec + (5|6 "le" cold) + (0 resume) with matching cold stub.
// Returns resume-lbl on exact match, or nil.
// local
func xaAcrCfgMatchInlinePoll(ins any, rest any, coldMap any, decB any) any {
	if (alTruthy(xaAcrCfgInlineDecP(ins, decB)) && pairp(rest) && pairp(alTail(rest))) {
		jins := alHead(rest)
		lins := alHead(alTail(rest))
		if (pairp(jins) &&
			(alEqual(alHead(jins), 5) || alEqual(alHead(jins), 6)) &&
			pairp(alTail(jins)) &&
			alEqual(nth(1, jins), "le") &&
			pairp(alTail(alTail(jins))) &&
			pairp(lins) &&
			alEqual(alHead(lins), 0) &&
			pairp(alTail(lins))) {
			coldLbl := nth(2, jins)
			resLbl := nth(1, lins)
			st := xaSbGetVal(coldLbl, coldMap)
			if (pairp(st) && alEq(alHead(st), alSym("ok")) && alEqual(alTail(st), resLbl)) {
				return resLbl
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Construct a raw machine basic block record before local-label resolution:
// (list bid icnt poll-p term-kind term-arg fall-p lbls-rev).
// local
func xaAcrCfgMkRaw(bid any, icnt any, pollP any, tkind any, targ any, fallP any, lblsRev any) any {
	return []any{bid, icnt, pollP, tkind, targ, fallP, lblsRev}
}

// Partition normalized x86-64 IR into machine basic blocks, splitting immediately after every
// (call "rt_acr_poll") or verified inline decrement+jcc+cold-stub poll so every poll-free path is exact.
// local
func xaAcrCfgSplit(xs any, bid any, icnt any, jst any, lblsRev any, lblMap any, rawAcc any, coldMap any, decB any, tpfx any) any {
	if (xs == nil) {
		if ((icnt > 0) || (!(lblsRev == nil))) {
			return alCons(reverse(alCons(xaAcrCfgMkRaw(bid, icnt, nil, alSym("none"), nil, nil, lblsRev), rawAcc)), lblMap)
		} else {
			return alCons(reverse(rawAcc), lblMap)
		}
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		inRes := func() any { if (op == 48) { return xaAcrCfgMatchInlinePoll(ins, rest, coldMap, decB) }; return nil }()
		if (!(inRes == nil)) {
			blk := xaAcrCfgMkRaw(bid, alWrap((icnt + 2)), true, alSym("poll"), nil, nil, lblsRev)
			nbid := alWrap((bid + 1))
			return xaAcrCfgSplit(
				alTail(alTail(rest)),
				nbid,
				0,
				nil,
				[]any{inRes},
				xaSbPut(inRes, nbid, lblMap),
				alCons(blk, rawAcc),
				coldMap,
				decB,
				tpfx,
			)
		} else if (op == 0) {
			lbl := nth(1, ins)
			if (icnt > 0) {
				blk := xaAcrCfgMkRaw(bid, icnt, nil, alSym("fall"), nil, true, lblsRev)
				nbid := alWrap((bid + 1))
				return xaAcrCfgSplit(
					rest,
					nbid,
					0,
					nil,
					[]any{lbl},
					xaSbPut(lbl, nbid, lblMap),
					alCons(blk, rawAcc),
					coldMap,
					decB,
					tpfx,
				)
			} else {
				return xaAcrCfgSplit(
					rest,
					bid,
					0,
					nil,
					alCons(lbl, lblsRev),
					xaSbPut(lbl, bid, lblMap),
					rawAcc,
					coldMap,
					decB,
					tpfx,
				)
			}
		} else if ((op == 50) || (op == 51) || (op == 191)) {
			return xaAcrCfgSplit(rest, bid, icnt, jst, lblsRev, lblMap, rawAcc, coldMap, decB, tpfx)
		} else if (op == 9) {
			tgt := nth(1, ins)
			nic := alWrap((icnt + 1))
			if alEqual(tgt, "rt_acr_poll") {
				blk := xaAcrCfgMkRaw(bid, nic, true, alSym("poll"), nil, nil, lblsRev)
				return xaAcrCfgSplit(
					rest,
					alWrap((bid + 1)),
					0,
					nil,
					nil,
					lblMap,
					alCons(blk, rawAcc),
					coldMap,
					decB,
					tpfx,
				)
			} else if alTruthy(xaAcrCfgKnownTrapP(tgt)) {
				hasUd2 := (pairp(rest) && pairp(alHead(rest)) && (alHead(alHead(rest)) == 75))
				rest1 := func() any { if alTruthy(hasUd2) { return alTail(rest) }; return rest }()
				nic1 := func() any { if alTruthy(hasUd2) { return alWrap((nic + 1)) }; return nic }()
				blk := xaAcrCfgMkRaw(bid, nic1, nil, alSym("trap"), tgt, nil, lblsRev)
				return xaAcrCfgSplit(
					rest1,
					alWrap((bid + 1)),
					0,
					nil,
					nil,
					lblMap,
					alCons(blk, rawAcc),
					coldMap,
					decB,
					tpfx,
				)
			} else {
				return xaAcrCfgSplit(rest, bid, nic, nil, lblsRev, lblMap, rawAcc, coldMap, decB, tpfx)
			}
		} else if ((op == 5) || (op == 6)) {
			blk := xaAcrCfgMkRaw(bid, alWrap((icnt + 1)), nil, alSym("jcc"), nth(2, ins), true, lblsRev)
			return xaAcrCfgSplit(
				rest,
				alWrap((bid + 1)),
				0,
				nil,
				nil,
				lblMap,
				alCons(blk, rawAcc),
				coldMap,
				decB,
				tpfx,
			)
		} else if ((op == 7) || (op == 8)) {
			blk := xaAcrCfgMkRaw(bid, alWrap((icnt + 1)), nil, alSym("jmp"), nth(1, ins), nil, lblsRev)
			return xaAcrCfgSplit(
				rest,
				alWrap((bid + 1)),
				0,
				nil,
				nil,
				lblMap,
				alCons(blk, rawAcc),
				coldMap,
				decB,
				tpfx,
			)
		} else if (op == 21) {
			blk := xaAcrCfgMkRaw(bid, alWrap((icnt + 1)), nil, alSym("ret"), nil, nil, lblsRev)
			return xaAcrCfgSplit(
				rest,
				alWrap((bid + 1)),
				0,
				nil,
				nil,
				lblMap,
				alCons(blk, rawAcc),
				coldMap,
				decB,
				tpfx,
			)
		} else if (op == 60) {
			r := nth(1, ins)
			isJtbl := (pairp(jst) && alEq(alHead(jst), alSym("loaded")) && (nth(1, jst) == r))
			blk := xaAcrCfgMkRaw(
				bid,
				alWrap((icnt + 1)),
				nil,
				func() any { if alTruthy(isJtbl) { return alSym("jtbl") }; return alSym("jmp-r") }(),
				func() any { if alTruthy(isJtbl) { return nth(2, jst) }; return r }(),
				nil,
				lblsRev,
			)
			return xaAcrCfgSplit(
				rest,
				alWrap((bid + 1)),
				0,
				nil,
				nil,
				lblMap,
				alCons(blk, rawAcc),
				coldMap,
				decB,
				tpfx,
			)
		} else {
			return xaAcrCfgSplit(
				rest,
				bid,
				alWrap((icnt + 1)),
				xaAcrCfgStepJtbl(op, ins, jst, tpfx),
				lblsRev,
				lblMap,
				rawAcc,
				coldMap,
				decB,
				tpfx,
			)
		}
	}
}

// True iff any label in lbls starts with pfx.
// local
func xaAcrCfgLblsHasPfxP(lbls any, pfx any) any {
	if (lbls == nil) {
		return nil
	} else if alTruthy(xaAcrPStartsWithP(alHead(lbls), pfx)) {
		return true
	} else {
		return xaAcrCfgLblsHasPfxP(alTail(lbls), pfx)
	}
}

// Collect local block IDs for one switch jump table starting immediately after its jmp-r block:
// contiguous <objpfx>xjta_* trampoline blocks up through the switch's <objpfx>xjtd_* default block.
// local
func xaAcrCfgScanLocalJtbl(rawVec any, i any, nb any, apfx any, dpfx any, acc any) any {
	if (i >= nb) {
		return reverse(acc)
	} else {
		lbls := nth(6, alAt(rawVec, i))
		if alTruthy(xaAcrCfgLblsHasPfxP(lbls, apfx)) {
			return xaAcrCfgScanLocalJtbl(rawVec, alWrap((i + 1)), nb, apfx, dpfx, alCons(i, acc))
		} else if alTruthy(xaAcrCfgLblsHasPfxP(lbls, dpfx)) {
			return reverse(alCons(i, acc))
		} else if alTruthy(xaAcrCfgLblsHasPfxP(lbls, ".Lswdr_")) {
			return xaAcrCfgScanLocalJtbl(rawVec, alWrap((i + 1)), nb, apfx, dpfx, acc)
		} else {
			return reverse(acc)
		}
	}
}

// Fallback: collect all block IDs in the function carrying any <objpfx>xjta_* or <objpfx>xjtd_* label.
// local
func xaAcrCfgAllJtblTargets(rawVec any, i any, nb any, apfx any, dpfx any, acc any) any {
	if (i >= nb) {
		return reverse(acc)
	} else {
		lbls := nth(6, alAt(rawVec, i))
		if (alTruthy(xaAcrCfgLblsHasPfxP(lbls, apfx)) || alTruthy(xaAcrCfgLblsHasPfxP(lbls, dpfx))) {
			return xaAcrCfgAllJtblTargets(rawVec, alWrap((i + 1)), nb, apfx, dpfx, alCons(i, acc))
		} else {
			return xaAcrCfgAllJtblTargets(rawVec, alWrap((i + 1)), nb, apfx, dpfx, acc)
		}
	}
}

// Append block ID dst to succs if not already present.
// local
func xaAcrCfgAddSucc(dst any, succs any) any {
	if alTruthy(xaAirVInListP(dst, succs)) {
		return succs
	} else {
		return alCons(dst, succs)
	}
}

// Walk newly prepended cmod .data entries (from cur down to stop-tail) and map each <tpfx>* label
// to its list of target label strings for exact post-RA x86-64 jump-table CFG verification.
func xaAcrExtractJtblsPfx(cur any, stopTail any, tgts any, acc any, tpfx any) any {
	if ((cur == nil) || alEq(cur, stopTail)) {
		return acc
	} else {
		it := alHead(cur)
		op := func() any { if (pairp(it) && numberp(alHead(it))) { return alHead(it) }; return -1 }()
		if ((op == 47) && pairp(alTail(it)) && stringp(nth(1, it))) {
			return xaAcrExtractJtblsPfx(alTail(cur), stopTail, alCons(nth(1, it), tgts), acc, tpfx)
		} else if ((op == 0) &&
			pairp(alTail(it)) &&
			stringp(nth(1, it)) &&
			alTruthy(xaAcrPStartsWithP(nth(1, it), tpfx))) {
			return xaAcrExtractJtblsPfx(alTail(cur), stopTail, nil, xaSbPut(nth(1, it), tgts, acc), tpfx)
		} else {
			return xaAcrExtractJtblsPfx(alTail(cur), stopTail, nil, acc, tpfx)
		}
	}
}

// Whole-program wrapper for `xa-acr-extract-jtbls-pfx` matching unprefixed `xjtbl_*` labels.
func xaAcrExtractJtbls(cur any, stopTail any, tgts any, acc any) any {
	return xaAcrExtractJtblsPfx(cur, stopTail, tgts, acc, "xjtbl_")
}

// Resolve a table's target labels to unique blocks, including repeated default slots and aliases.
// local
func xaAcrCfgResolveJtblTgts(tgts any, lblMap any, fnName any, tlbl any, seen any, acc any) any {
	if (tgts == nil) {
		return reverse(acc)
	} else {
		bid := xaSbGetVal(alHead(tgts), lblMap)
		if (bid == nil) {
			panic(xaCat4("acr-cfg: jump table ", tlbl, " references unknown label in ", fnName))
		} else if alTruthy(xaSbHasP(bid, seen)) {
			return xaAcrCfgResolveJtblTgts(alTail(tgts), lblMap, fnName, tlbl, seen, acc)
		} else {
			return xaAcrCfgResolveJtblTgts(
				alTail(tgts),
				lblMap,
				fnName,
				tlbl,
				xaSbPut(bid, true, seen),
				alCons(bid, acc),
			)
		}
	}
}

// Resolve raw machine blocks into (list icnt-vec succs-vec ext-vec) representing the poll-free CFG.
// local
func xaAcrCfgResolve(rawVec any, i any, nb any, lblMap any, jtblMap any, fnName any, apfx any, dpfx any, icAcc any, scAcc any, exAcc any) any {
	if (i >= nb) {
		return []any{
			xaAirListToVec(reverse(icAcc)),
			xaAirListToVec(reverse(scAcc)),
			xaAirListToVec(reverse(exAcc)),
		}
	} else {
		rb := alAt(rawVec, i)
		icnt := nth(1, rb)
		pollP := nth(2, rb)
		tkind := nth(3, rb)
		targ := nth(4, rb)
		fallP := nth(5, rb)
		nextBid := alWrap((i + 1))
		s0 := func() any { if ((!alTruthy(pollP)) && alTruthy(fallP) && (nextBid < nb)) { return []any{nextBid} }; return nil }()
		res := func() any {
			if alTruthy(pollP) {
				return alCons(nil, nil)
			} else if (alEq(tkind, alSym("jmp")) || alEq(tkind, alSym("jcc"))) {
				hit := xaSbGet(targ, lblMap)
				if (!(hit == nil)) {
					return alCons(xaAcrCfgAddSucc(alTail(hit), s0), nil)
				} else if alTruthy(xaAcrCfgKnownTrapP(targ)) {
					return alCons(s0, nil)
				} else {
					return alCons(s0, targ)
				}
			} else if alEq(tkind, alSym("jtbl")) {
				jhit := func() any { if (jtblMap == nil) { return nil }; return xaSbGet(targ, jtblMap) }()
				if (!(jhit == nil)) {
					tgts := xaAcrCfgResolveJtblTgts(alTail(jhit), lblMap, fnName, alStr(targ), nil, nil)
					if (tgts == nil) {
						panic(alCat("acr-cfg: empty jump table ", alCat(alStr(targ), alCat(" in ", fnName))))
					} else {
						return alCons(tgts, nil)
					}
				} else if (!(jtblMap == nil)) {
					panic(xaCat4("acr-cfg: jump table ", alStr(targ), " missing from .data metadata in ", fnName))
				} else {
					loc := xaAcrCfgScanLocalJtbl(rawVec, nextBid, nb, apfx, dpfx, nil)
					tgts := func() any { if (!(loc == nil)) { return loc }; return xaAcrCfgAllJtblTargets(rawVec, 0, nb, apfx, dpfx, nil) }()
					if (tgts == nil) {
						panic(alCat("acr-cfg: switch jump table has no local xjta_/xjtd_ targets in ", fnName))
					} else {
						return alCons(tgts, nil)
					}
				}
			} else if alEq(tkind, alSym("jmp-r")) {
				return alCons(nil, alCat("jmp-r:", alStr(targ)))
			} else {
				return alCons(s0, nil)
			}
		}()
		return xaAcrCfgResolve(
			rawVec,
			alWrap((i + 1)),
			nb,
			lblMap,
			jtblMap,
			fnName,
			apfx,
			dpfx,
			alCons(icnt, icAcc),
			alCons(alHead(res), scAcc),
			alCons(alTail(res), exAcc),
		)
	}
}

// Mark every target in succs as having at least one incoming CFG edge.
// local
func xaAcrCfgMarkSuccs(succs any, hasIn any) any {
	if (succs == nil) {
		return hasIn
	} else {
		return xaAcrCfgMarkSuccs(alTail(succs), xaSbPut(alHead(succs), true, hasIn))
	}
}

// Build set of blocks with at least one incoming edge (including fallthrough from poll blocks).
// local
func xaAcrCfgCollectIndeg(rawVec any, succsV any, i any, nb any, hasIn any) any {
	if (i >= nb) {
		return hasIn
	} else {
		rb := alAt(rawVec, i)
		pollP := nth(2, rb)
		has1 := xaAcrCfgMarkSuccs(alAt(succsV, i), hasIn)
		has2 := func() any { if (alTruthy(pollP) && (alWrap((i + 1)) < nb)) { return xaSbPut(alWrap((i + 1)), true, has1) }; return has1 }()
		return xaAcrCfgCollectIndeg(rawVec, succsV, alWrap((i + 1)), nb, has2)
	}
}

// True iff lbl is function-local: a number (the encoder resolves numeric labels only inside their own
// function) or a ".L" string. Any other string label is global and can be entered from outside.
// local
func xaAcrCfgLocalLblP(lbl any) any {
	return alOr(numberp(lbl), func() any { return xaAcrPStartsWithP(lbl, ".L") })
}

// True iff a block's labels include a global entry label other than an <objpfx>xjta_/<objpfx>xjtd_ jump-table target,
// which is entered only through a jtbl edge (enforced by xa-acr-cfg-check-jtbl-covered).
// local
func xaAcrCfgLblsGlobalP(lbls any, apfx any, dpfx any) any {
	if (lbls == nil) {
		return nil
	} else if ((!alTruthy(xaAcrCfgLocalLblP(alHead(lbls)))) &&
		(!(alTruthy(xaAcrPStartsWithP(alHead(lbls), apfx)))) &&
		(!(alTruthy(xaAcrPStartsWithP(alHead(lbls), dpfx))))) {
		return true
	} else {
		return xaAcrCfgLblsGlobalP(alTail(lbls), apfx, dpfx)
	}
}

// Add every string operand of one instruction to refs. A string always names a label; a number in a non-label
// op is a register or an immediate that the encoder never resolves as a label.
// local
func xaAcrCfgAddStrOperands(ops any, refs any) any {
	if (ops == nil) {
		return refs
	} else if stringp(alHead(ops)) {
		return xaAcrCfgAddStrOperands(alTail(ops), xaSbPut(alHead(ops), true, refs))
	} else {
		return xaAcrCfgAddStrOperands(alTail(ops), refs)
	}
}

// Collect address-taken labels over every instruction, dead blocks included: the label operand of each non-branch
// label op (call 9, lea/load/store-rip 15-17, quad-label 47) plus any string operand of other non-label ops. A
// catch frame's handler lea makes its landing pad enterable by runtime unwind. Branch targets (ops 5-8) are CFG
// edges, not entries, and label definitions (op 0) are not references.
// local
func xaAcrCfgAddrRefs(xs any, refs any) any {
	if (xs == nil) {
		return refs
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		if ((op <= 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8)) {
			return xaAcrCfgAddrRefs(alTail(xs), refs)
		} else if ((op == 15) || (op == 16)) {
			return xaAcrCfgAddrRefs(alTail(xs), xaSbPut(nth(2, ins), true, refs))
		} else if ((op == 9) || (op == 17) || (op == 47)) {
			return xaAcrCfgAddrRefs(alTail(xs), xaSbPut(nth(1, ins), true, refs))
		} else {
			return xaAcrCfgAddrRefs(alTail(xs), xaAcrCfgAddStrOperands(alTail(ins), refs))
		}
	}
}

// True iff any label in lbls is in the address-taken label set refs.
// local
func xaAcrCfgLblsInRefsP(lbls any, refs any) any {
	if (lbls == nil) {
		return nil
	} else if alTruthy(xaSbHasP(alHead(lbls), refs)) {
		return true
	} else {
		return xaAcrCfgLblsInRefsP(alTail(lbls), refs)
	}
}

// Collect the poll-free entry roots: block 0, every block with a global entry label, and every block with an
// address-taken label, regardless of incoming edges. An edge from a dead block or a polled path never shields a
// landing pad that runtime unwind enters directly. An unreferenced local label (dead code left behind by -O2
// jump threading) never executes, so its block is not a root.
// local
func xaAcrCfgCollectRoots(rawVec any, i any, nb any, refs any, apfx any, dpfx any, acc any) any {
	if (i >= nb) {
		return reverse(acc)
	} else {
		lbls := nth(6, alAt(rawVec, i))
		if ((i == 0) ||
			alTruthy(xaAcrCfgLblsGlobalP(lbls, apfx, dpfx)) ||
			alTruthy(xaAcrCfgLblsInRefsP(lbls, refs))) {
			return xaAcrCfgCollectRoots(rawVec, alWrap((i + 1)), nb, refs, apfx, dpfx, alCons(i, acc))
		} else {
			return xaAcrCfgCollectRoots(rawVec, alWrap((i + 1)), nb, refs, apfx, dpfx, acc)
		}
	}
}

// Fail closed if any <objpfx>xjta_/<objpfx>xjtd_ jump-table target block was not claimed by at least one jtbl edge.
// local
func xaAcrCfgCheckJtblCovered(rawVec any, i any, nb any, hasIn any, fnName any, apfx any, dpfx any) any {
	if (i >= nb) {
		return true
	} else {
		lbls := nth(6, alAt(rawVec, i))
		if ((alTruthy(xaAcrCfgLblsHasPfxP(lbls, apfx)) || alTruthy(xaAcrCfgLblsHasPfxP(lbls, dpfx))) &&
			(!(alTruthy(xaSbHasP(i, hasIn))))) {
			panic(xaCat4("acr-cfg: unclaimed jump-table target in ", fnName, " at block ", alStr(i)))
		} else {
			return xaAcrCfgCheckJtblCovered(rawVec, alWrap((i + 1)), nb, hasIn, fnName, apfx, dpfx)
		}
	}
}

// Iterative reachability from root blocks over the poll-free CFG; fail closed on any external tail-jump.
// local
func xaAcrCfgCheckEntryTail(stk any, seen any, succsV any, extV any, fnName any) any {
	if (stk == nil) {
		return true
	} else {
		u := alHead(stk)
		rest := alTail(stk)
		if alTruthy(xaSbHasP(u, seen)) {
			return xaAcrCfgCheckEntryTail(rest, seen, succsV, extV, fnName)
		} else {
			ext := alAt(extV, u)
			if (!(ext == nil)) {
				panic(xaCat4("acr-cfg: unpolled external tail-jump in ", fnName, " -> ", ext))
			} else {
				return xaAcrCfgCheckEntryTail(
					xaAppendFast(alAt(succsV, u), rest),
					xaSbPut(u, true, seen),
					succsV,
					extV,
					fnName,
				)
			}
		}
	}
}

// Reject a poll-free cycle and compute longest paths in one DFS. A node absent from state is
// unvisited, -1 is on the current DFS stack, and a nonnegative entry is its finished path length.
// local
func xaAcrCfgDfsPaths(stk any, state any, mx any, icntV any, succsV any, fnName any, prefix any) any {
	if (stk == nil) {
		return alCons(state, mx)
	} else {
		top := alHead(stk)
		u := alHead(top)
		best := nth(1, top)
		rem := alTail(alTail(top))
		rest := alTail(stk)
		if (rem == nil) {
			du := alWrap((alAt(icntV, u) + best))
			parent := func() any { if (rest == nil) { return nil }; return alHead(rest) }()
			next := func() any { if ((!(parent == nil)) && (du > nth(1, parent))) { return alCons(alCons(alHead(parent), alCons(du, alTail(alTail(parent)))), alTail(rest)) }; return rest }()
			return xaAcrCfgDfsPaths(
				next,
				xaSbPut(u, du, state),
				func() any { if (du > mx) { return du }; return mx }(),
				icntV,
				succsV,
				fnName,
				prefix,
			)
		} else {
			v := alHead(rem)
			dv := xaSbGetVal(v, state)
			if (dv == nil) {
				return xaAcrCfgDfsPaths(
					alCons(alCons(v, alCons(0, alAt(succsV, v))), alCons(alCons(u, alCons(best, alTail(rem))), rest)),
					xaSbPut(v, -1, state),
					mx,
					icntV,
					succsV,
					fnName,
					prefix,
				)
			} else if (dv == -1) {
				panic(xaCat4(prefix, fnName, " at block ", alStr(v)))
			} else {
				return xaAcrCfgDfsPaths(
					alCons(alCons(u, alCons(func() any { if (dv > best) { return dv }; return best }(), alTail(rem))), rest),
					state,
					mx,
					icntV,
					succsV,
					fnName,
					prefix,
				)
			}
		}
	}
}

// Verify every block, not just entry-reachable blocks, and return the longest poll-free path.
func xaAcrCfgAllPaths(b any, nb any, state any, mx any, icntV any, succsV any, fnName any, prefix any) any {
	if (b >= nb) {
		return mx
	} else if alTruthy(xaSbHasP(b, state)) {
		return xaAcrCfgAllPaths(alWrap((b + 1)), nb, state, mx, icntV, succsV, fnName, prefix)
	} else {
		r := xaAcrCfgDfsPaths(
			[]any{alCons(b, alCons(0, alAt(succsV, b)))},
			xaSbPut(b, -1, state),
			mx,
			icntV,
			succsV,
			fnName,
			prefix,
		)
		return xaAcrCfgAllPaths(alWrap((b + 1)), nb, alHead(r), alTail(r), icntV, succsV, fnName, prefix)
	}
}

// Verify post-RA numeric IR from the peepholer with an explicit unit label prefix (`""` for whole-program builds,
// `objid` for XAO units) so `<objpfx>xjtbl_*` / `<objpfx>xjta_*` / `<objpfx>xjtd_*` switch tables verify fail-closed.
func xaAcrVerifyPostRaCfgNormPfx(fnName any, insts any, jtblMap any, r15P any, pfx any) any {
	insts_2 := insts
	if (insts_2 == nil) {
		panic(alCat("acr-cfg: empty IR for ", fnName))
	} else {
		tpfx := alCat(pfx, "xjtbl_")
		apfx := alCat(pfx, "xjta_")
		dpfx := alCat(pfx, "xjtd_")
		addrRefs := xaAcrCfgAddrRefs(insts_2, map[any]any{})
		coldMap := xaAcrCfgScanColdStubs(insts_2, addrRefs, map[any]any{})
		decB := func() any { if alTruthy(r15P) { return xaAcrInlineDecBytesR15() }; return xaAcrInlineDecBytesGs() }()
		sr := xaAcrCfgSplit(insts_2, 0, 0, nil, nil, map[any]any{}, nil, coldMap, decB, tpfx)
		rawBlks := alHead(sr)
		lblMap := alTail(sr)
		rawVec := xaAirListToVec(rawBlks)
		nb := alLen(rawVec)
		if (nb <= 0) {
			panic(alCat("acr-cfg: no machine blocks for ", fnName))
		} else {
			rr := xaAcrCfgResolve(rawVec, 0, nb, lblMap, jtblMap, fnName, apfx, dpfx, nil, nil, nil)
			icntV := nth(0, rr)
			succsV := nth(1, rr)
			extV := nth(2, rr)
			hasIn := xaAcrCfgCollectIndeg(rawVec, succsV, 0, nb, map[any]any{})
			_jcov := xaAcrCfgCheckJtblCovered(rawVec, 0, nb, hasIn, fnName, apfx, dpfx)
			roots := xaAcrCfgCollectRoots(rawVec, 0, nb, addrRefs, apfx, dpfx, nil)
			_e := xaAcrCfgCheckEntryTail(roots, map[any]any{}, succsV, extV, fnName)
			mx := xaAcrCfgAllPaths(0, nb, nil, 0, icntV, succsV, fnName, "acr-cfg: poll-free cycle detected in ")
			if (mx > 100000) {
				panic(xaCat4("acr-cfg: straight-line non-poll bound exceeded in ", fnName, " max=", alStr(mx)))
			} else {
				return alCons(true, mx)
			}
		}
	}
}

// Verify post-RA numeric IR from the peepholer, which has already normalized every opcode.
// r15-p selects the sole accepted inline decrement encoding (nil = GS-mode ELF, truthy = tc-r15 Android obj).
// An exact .data jump-table map, when supplied, still controls all indirect-switch edges.
func xaAcrVerifyPostRaCfgNorm(fnName any, insts any, jtblMap any, r15P any) any {
	return xaAcrVerifyPostRaCfgNormPfx(fnName, insts, jtblMap, r15P, "")
}

// Normalize symbolic and mixed-opcode fixtures before using the numeric verifier (defaults to GS mode).
func xaAcrVerifyPostRaCfgOpts(fnName any, irList any, jtblMap any) any {
	return xaAcrVerifyPostRaCfgNorm(fnName, xaNormInsts(irList), jtblMap, nil)
}

// Verify post-RA x86-64 machine CFG of one user function using fallback jump-table target discovery.
func xaAcrVerifyPostRaCfg(fnName any, irList any) any {
	return xaAcrVerifyPostRaCfgOpts(fnName, irList, nil)
}

