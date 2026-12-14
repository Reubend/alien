// [Alien pure view (go) | 36 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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

// Tail-recursively reverse-prepend elements of rxs onto acc.
// local
func xaAcrReactorRevPrepend(rxs any, acc any) any {
	if (rxs == nil) {
		return acc
	} else {
		return xaAcrReactorRevPrepend(alTail(rxs), alCons(alHead(rxs), acc))
	}
}

// Tail-recursively fold a list of form groups into a single reversed accumulator.
// local
func xaAcrReactorConcatRev(groups any, acc any) any {
	if (groups == nil) {
		return acc
	} else {
		return xaAcrReactorConcatRev(alTail(groups), xaAcrReactorRevPrepend(alHead(groups), acc))
	}
}

// Flatten a list of Alien-S v2 form groups preserving declaration order.
func xaAcrReactorConcat(groups any) any {
	return reverse(xaAcrReactorConcatRev(groups, nil))
}

// Append n cache lines (n * 8 zero quads) onto reversed static .data accumulator acc.
// local
func xaAcrReactorZeroLines(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaAcrReactorZeroLines(
			(n - 1),
			xaAsm(
				acc,
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
			),
		)
	}
}

// Append the trailing reactor data globals (handle table, control queue, pins, UDP cache, shutdown state) onto acc.
// local
func xaAcrReactorDataTailIr(acc any) any {
	return xaAsm(
		acc,
		label("acr_tcp_fd_tbl"),
		quadData(0),
		label("acr_tcp_fd_hi"),
		quadData(0),
		label("acr_node_listen_claimed"),
		quadData(0),
		label("acr_ctrl_inited"),
		quadData(0),
		label("acr_ctrl_init_lock"),
		quadData(0),
		label("acr_ctrl_q_lock"),
		quadData(0),
		label("acr_ctrl_q_head"),
		quadData(0),
		label("acr_ctrl_q_tail"),
		quadData(0),
		label("acr_ctrl_q_futex"),
		quadData(0),
		label("acr_ctrl_q_len"),
		quadData(0),
		label("acr_ctrl_fl_lock"),
		quadData(0),
		label("acr_ctrl_fl_head"),
		quadData(0),
		label("acr_tcp_rbufs"),
		quadData(0),
		label("acr_tcp_fd_pins"),
		quadData(0),
		label("acr_tcp_fd_pins_raw"),
		quadData(0),
		label("acr_udp_batch_cache"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_shutdown_pending"),
		quadData(0),
		label("acr_shutdown_armed"),
		quadData(0),
		label("acr_shutdown_lock"),
		quadData(0),
	)
}

// Emit forward normalized static .data IR for reactor state, 8 unix-* closures, and 2 node closures.
func xaAcrReactorDataIr() any {
	return reverse(
		func() any {
			__th_1 := xaAsm(
				nil,
				align8(),
				label("acr_reactor_inited"),
				quadData(0),
				label("acr_reactor_init_lock"),
				quadData(0),
				label("acr_reactor_nshards"),
				quadData(0),
				label("acr_reactor_shard_base"),
				quadData(0),
				label("acr_reactor_fdst"),
				quadData(0),
				label("acr_reactor_rspin"),
				quadData(0),
				label("acr_reactor_k2n"),
				quadData(0),
				label("acr_reactor_no_pwait2"),
				quadData(0),
				label("acr_reactor_home_rr"),
				quadData(0),
				label("acr_tcp_fd_lock"),
				quadData(0),
				label("acr_tcp_fd_locks"),
			)
			__th_2 := xaAcrReactorZeroLines(64, __th_1)
			__th_3 := xaAcrReactorDataTailIr(__th_2)
			__th_4 := xaRtDataBclo("rt_acr_clo_unix_listen", "rt_acr_unix_listen", 1, __th_3)
			__th_5 := xaRtDataBclo("rt_acr_clo_unix_connect", "rt_acr_unix_connect", 1, __th_4)
			__th_6 := xaRtDataBclo("rt_acr_clo_unix_accept", "rt_acr_unix_accept", 1, __th_5)
			__th_7 := xaRtDataBclo("rt_acr_clo_unix_read_line", "rt_acr_unix_read_line", 1, __th_6)
			__th_8 := xaRtDataBclo("rt_acr_clo_unix_read_line_bounded", "rt_acr_unix_read_line_bounded", 3, __th_7)
			__th_9 := xaRtDataBclo("rt_acr_clo_unix_write", "rt_acr_unix_write", 2, __th_8)
			__th_10 := xaRtDataBclo("rt_acr_clo_unix_write_bounded", "rt_acr_unix_write_bounded", 3, __th_9)
			__th_11 := xaRtDataBclo("rt_acr_clo_unix_close", "rt_acr_unix_close", 1, __th_10)
			__th_12 := xaRtDataBclo("rt_acr_clo_node_listen", "rt_acr_node_listen", 2, __th_11)
			return xaRtDataBclo("rt_acr_clo_node_connect", "rt_acr_node_connect", 3, __th_12)
		}(),
	)
}

// Return the exact list of static .data labels defined by xa-acr-reactor-data-ir.
func xaAcrReactorDataLabels() any {
	return []any{
		"acr_reactor_inited",
		"acr_reactor_init_lock",
		"acr_reactor_nshards",
		"acr_reactor_shard_base",
		"acr_reactor_fdst",
		"acr_reactor_rspin",
		"acr_reactor_k2n",
		"acr_reactor_no_pwait2",
		"acr_reactor_home_rr",
		"acr_tcp_fd_lock",
		"acr_tcp_fd_locks",
		"acr_tcp_fd_tbl",
		"acr_tcp_fd_hi",
		"acr_node_listen_claimed",
		"acr_ctrl_inited",
		"acr_ctrl_init_lock",
		"acr_ctrl_q_lock",
		"acr_ctrl_q_head",
		"acr_ctrl_q_tail",
		"acr_ctrl_q_futex",
		"acr_ctrl_q_len",
		"acr_ctrl_fl_lock",
		"acr_ctrl_fl_head",
		"acr_tcp_rbufs",
		"acr_tcp_fd_pins",
		"acr_tcp_fd_pins_raw",
		"acr_udp_batch_cache",
		"acr_shutdown_pending",
		"acr_shutdown_armed",
		"acr_shutdown_lock",
		"rt_acr_clo_unix_listen",
		"rt_acr_clo_unix_connect",
		"rt_acr_clo_unix_accept",
		"rt_acr_clo_unix_read_line",
		"rt_acr_clo_unix_read_line_bounded",
		"rt_acr_clo_unix_write",
		"rt_acr_clo_unix_write_bounded",
		"rt_acr_clo_unix_close",
		"rt_acr_clo_node_listen",
		"rt_acr_clo_node_connect",
	}
}

// Append uring-only state after the existing runtime data to preserve hot epoll offsets.
func xaAcrUringDataIr() any {
	return xaAcrUpbUringDataIr()
}

// Declare the trailing uring-only data for manifest validation.
func xaAcrUringDataLabels() any {
	return []any{
		"acr_uring_eexist",
		"acr_uring_pbuf_on",
		"acr_uring_batch_on",
		"acr_uring_accept_ok",
		"acr_upb_stg_cap",
		"acr_upb_stg_miss",
		"acr_upb_stg_slots",
		"acr_uring_p3_ok",
		"acr_uring_p3_stats",
	}
}

// Drop the reversed tail rtail (instruction by instruction) from rev, or return nil on a mismatch.
// local
func xaAcrUringDropTail(rev any, rtail any) any {
	if (rtail == nil) {
		return rev
	} else if (pairp(rev) && alEqual(alHead(rev), alHead(rtail))) {
		return xaAcrUringDropTail(alTail(rev), alTail(rtail))
	} else {
		return nil
	}
}

// Split the uring-only suffix from the normalized manifest so emitters can place it
// after user data without shifting any pre-existing .data symbol.
func xaAcrUringSplitData(xs any) any {
	tailIr := xaNormInsts(xaAcrUringDataIr())
	head := xaAcrUringDropTail(reverse(xs), reverse(tailIr))
	if (head == nil) {
		panic("acr-compile: missing uring data suffix")
	} else {
		return alCons(reverse(head), alCons([]any{xaOpId("align8")}, tailIr))
	}
}

// Return the exact quad-label relocation targets referenced by xa-acr-reactor-data-ir.
func xaAcrReactorRelocTargets() any {
	return []any{
		"rt_acr_unix_listen",
		"rt_acr_unix_connect",
		"rt_acr_unix_accept",
		"rt_acr_unix_read_line",
		"rt_acr_unix_read_line_bounded",
		"rt_acr_unix_write",
		"rt_acr_unix_write_bounded",
		"rt_acr_unix_close",
		"rt_acr_node_listen",
		"rt_acr_node_connect",
	}
}

// Emit forward normalized x86-64 ASM IR for raw Linux epoll/eventfd2/getsockname/getpeername/sendmsg syscalls.
// Linux x86-64 numbers: epoll_create1=291, epoll_ctl=233, epoll_pwait=281, eventfd2=290, getsockname=51, getpeername=52,
// sendmsg=46, sendfile=40, splice=275, io_uring setup/enter/register=425/426/427, epoll_pwait2=441.
// SysV 4th arg is rcx (reg 1); Linux syscall ABI expects 4th arg in r10 (reg 10), 5th in r8, 6th in r9.
func xaAcrReactorX64AsmIr() any {
	return reverse(
		xaAsm(
			nil,
			label("rt_acr_signal_return"),
			movRi(0, 15),
			syscall(),
			label("rt_acr_signal_return_failed"),
			movRi(0, 231),
			movRi(7, 127),
			syscall(),
			jmp("rt_acr_signal_return_failed"),
			label("rt_acr_sys_epoll_create1"),
			movRi(0, 291),
			syscall(),
			ret(),
			label("rt_acr_sys_epoll_ctl"),
			movRr(10, 1),
			movRi(0, 233),
			syscall(),
			ret(),
			label("rt_acr_sys_epoll_pwait"),
			movRr(10, 1),
			movRi(0, 281),
			syscall(),
			ret(),
			label("rt_acr_sys_eventfd2"),
			movRi(0, 290),
			syscall(),
			ret(),
			label("rt_acr_sys_getsockname"),
			movRi(0, 51),
			syscall(),
			ret(),
			label("rt_acr_sys_getpeername"),
			movRi(0, 52),
			syscall(),
			ret(),
			label("rt_acr_sys_sendmsg"),
			movRi(0, 46),
			syscall(),
			ret(),
			label("rt_acr_sys_recvmsg"),
			movRi(0, 47),
			syscall(),
			ret(),
			label("rt_acr_sys_sendfile"),
			movRr(10, 1),
			movRi(0, 40),
			syscall(),
			ret(),
			label("rt_acr_sys_splice"),
			movRr(10, 1),
			movRi(0, 275),
			syscall(),
			ret(),
			label("rt_acr_sys_io_uring_setup"),
			movRi(0, 425),
			syscall(),
			ret(),
			label("rt_acr_sys_io_uring_enter"),
			movRr(10, 1),
			movRi(0, 426),
			syscall(),
			ret(),
			label("rt_acr_sys_io_uring_register"),
			movRr(10, 1),
			movRi(0, 427),
			syscall(),
			ret(),
			label("rt_acr_sys_epoll_pwait2"),
			movRr(10, 1),
			movRi(0, 441),
			syscall(),
			ret(),
			label("rt_acr_sys_recvmmsg"),
			movRr(10, 1),
			movRi(0, 299),
			syscall(),
			ret(),
			label("rt_acr_sys_sendmmsg"),
			movRr(10, 1),
			movRi(0, 307),
			syscall(),
			ret(),
			label("rt_acr_sys_membarrier"),
			movRi(0, 324),
			syscall(),
			ret(),
		),
	)
}

// Emit forward AArch64 ASM IR for raw Linux epoll/eventfd2/getsockname/getpeername/sendmsg syscalls.
// Linux AArch64 numbers: epoll_create1=20, epoll_ctl=21, epoll_pwait=22, eventfd2=19, getsockname=204, getpeername=205,
// sendmsg=211, sendfile=71, splice=76, io_uring setup/enter/register=425/426/427, epoll_pwait2=441.
// On AArch64 Linux syscall ABI, arguments 0..5 are already in x0..x5.
func xaAcrReactorA64AsmIr() any {
	return []any{
		[]any{alSym("lbl"), "rt_acr_sys_epoll_create1"},
		[]any{alSym("movz"), 8, 20, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_epoll_ctl"},
		[]any{alSym("movz"), 8, 21, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_epoll_pwait"},
		[]any{alSym("movz"), 8, 22, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_eventfd2"},
		[]any{alSym("movz"), 8, 19, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_getsockname"},
		[]any{alSym("movz"), 8, 204, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_getpeername"},
		[]any{alSym("movz"), 8, 205, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_sendmsg"},
		[]any{alSym("movz"), 8, 211, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_recvmsg"},
		[]any{alSym("movz"), 8, 212, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_sendfile"},
		[]any{alSym("movz"), 8, 71, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_splice"},
		[]any{alSym("movz"), 8, 76, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_io_uring_setup"},
		[]any{alSym("movz"), 8, 425, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_io_uring_enter"},
		[]any{alSym("movz"), 8, 426, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_io_uring_register"},
		[]any{alSym("movz"), 8, 427, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_epoll_pwait2"},
		[]any{alSym("movz"), 8, 441, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_recvmmsg"},
		[]any{alSym("movz"), 8, 243, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_sendmmsg"},
		[]any{alSym("movz"), 8, 269, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_acr_sys_membarrier"},
		[]any{alSym("movz"), 8, 283, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
	}
}

// True for the raw syscall stubs Android app seccomp policy kills with SIGSYS (io_uring setup/enter/register on every
// release, epoll_pwait2 before Android 15, membarrier on older policies); Android objects return -ENOSYS instead.
func xaAcrAndroidBlockedStubP(lbl any) any {
	return (alEqual(lbl, "rt_acr_sys_io_uring_setup") ||
		alEqual(lbl, "rt_acr_sys_io_uring_enter") ||
		alEqual(lbl, "rt_acr_sys_io_uring_register") ||
		alEqual(lbl, "rt_acr_sys_epoll_pwait2") ||
		alEqual(lbl, "rt_acr_sys_membarrier"))
}

// Drop normalized x86-64 IR up to and including the next ret (op 21).
// local
func xaAcrX64DropToRet(ir any) any {
	if (ir == nil) {
		return nil
	} else if (alHead(alHead(ir)) == 21) {
		return alTail(ir)
	} else {
		return xaAcrX64DropToRet(alTail(ir))
	}
}

// Rewrite Android-blocked x86-64 stubs in normalized IR to `mov rax, -38; ret` (zero blocked syscall instructions).
// local
func xaAcrX64AndroidStubLoop(ir any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else if ((alHead(alHead(ir)) == 0) && alTruthy(xaAcrAndroidBlockedStubP(nth(1, alHead(ir))))) {
		return xaAcrX64AndroidStubLoop(
			xaAcrX64DropToRet(alTail(ir)),
			alCons([]any{21}, alCons([]any{4, 0, -38}, alCons(alHead(ir), acc))),
		)
	} else {
		return xaAcrX64AndroidStubLoop(alTail(ir), alCons(alHead(ir), acc))
	}
}

// x86-64 reactor syscall stubs for x86-64 Android: io_uring and epoll_pwait2 return -ENOSYS without a syscall.
func xaAcrReactorX64AsmIrAndroid() any {
	return xaAcrX64AndroidStubLoop(xaAcrReactorX64AsmIr(), nil)
}

// Drop AArch64 ASM IR up to and including the next (ret).
// local
func xaAcrA64DropToRet(ir any) any {
	if (ir == nil) {
		return nil
	} else if alEqual(alHead(ir), []any{alSym("ret")}) {
		return alTail(ir)
	} else {
		return xaAcrA64DropToRet(alTail(ir))
	}
}

// Rewrite Android-blocked AArch64 stubs to `movn x0, #37; ret` (-ENOSYS, zero blocked svc instructions).
// local
func xaAcrA64AndroidStubLoop(ir any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else if (alEq(alHead(alHead(ir)), alSym("lbl")) &&
		alTruthy(xaAcrAndroidBlockedStubP(nth(1, alHead(ir))))) {
		return xaAcrA64AndroidStubLoop(
			xaAcrA64DropToRet(alTail(ir)),
			alCons([]any{alSym("ret")}, alCons([]any{alSym("movn"), 0, 37, 0}, alCons(alHead(ir), acc))),
		)
	} else {
		return xaAcrA64AndroidStubLoop(alTail(ir), alCons(alHead(ir), acc))
	}
}

// AArch64 reactor syscall stubs for aarch64-linux-android: io_uring and epoll_pwait2 return -ENOSYS without an svc.
func xaAcrReactorA64AsmIrAndroid() any {
	return xaAcrA64AndroidStubLoop(xaAcrReactorA64AsmIr(), nil)
}

// Declare handwritten ASM root signatures; only Linux x86-64 supplies its own signal restorer.
func xaAcrReactorAsmRoots(x64P any) any {
	return xaAppendFast(
		func() any { if alTruthy(x64P) { return []any{[]any{"rt_acr_signal_return", nil, nil}} }; return nil }(),
		[]any{
			[]any{"rt_acr_sys_epoll_create1", []any{"i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_epoll_ctl", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_epoll_pwait", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_eventfd2", []any{"i64", "i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_getsockname", []any{"i64", "i64", "i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_getpeername", []any{"i64", "i64", "i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_sendmsg", []any{"i64", "i64", "i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_recvmsg", []any{"i64", "i64", "i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_sendfile", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_splice", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_io_uring_setup", []any{"i64", "i64"}, []any{"i64"}},
			[]any{
				"rt_acr_sys_io_uring_enter",
				[]any{"i64", "i64", "i64", "i64", "i64", "i64"},
				[]any{"i64"},
			},
			[]any{"rt_acr_sys_io_uring_register", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_epoll_pwait2", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_recvmmsg", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_sendmmsg", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
			[]any{"rt_acr_sys_membarrier", []any{"i64", "i64"}, []any{"i64"}},
		},
	)
}

// Return static AIR (data ...) forms for reactor empty string, localhost, and fatal error message.
// local
func xaAcrReactorDataForms() any {
	return []any{
		[]any{alSym("data"), "acr_d_reactor_empty", "string", ""},
		[]any{alSym("data"), "acr_d_reactor_localhost", "raw", "localhost"},
		[]any{alSym("data"), "acr_d_tcp_peer_mapped", "raw", "::ffff:"},
		[]any{
			alSym("data"),
			"acr_d_msg_reactor_init_err",
			"string",
			"ACR epoll reactor initialization error\n",
		},
		[]any{alSym("data"), "acr_d_env_reactors", "raw", "ALIEN_ACR_REACTORS="},
		[]any{alSym("data"), "acr_d_env_rspin", "raw", "ALIEN_ACR_REACTOR_SPIN="},
		[]any{alSym("data"), "acr_d_env_uring", "raw", "ALIEN_ACR_IO_URING="},
		[]any{alSym("data"), "acr_d_env_uring_defer", "raw", "ALIEN_ACR_IO_URING_DEFER="},
		[]any{alSym("data"), "acr_d_env_uring_test_gen", "raw", "ALIEN_ACR_TEST_URING_GEN="},
		[]any{alSym("data"), "acr_d_env_uring_test_fail", "raw", "ALIEN_ACR_TEST_URING_FAIL_AFTER="},
		[]any{alSym("data"), "acr_d_r_env_workers", "raw", "ALIEN_ACR_WORKERS="},
	}
}

// Emit kevent packing, filter application, fd arming, deletion, wakes and the epoll create/ctl shims.
// local
func xaAcrReactorAppleKqueueRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_kqueue_pack_ev",
			[]any{
				[]any{alSym("kev_ptr"), alSym("i64")},
				[]any{alSym("ident"), alSym("i64")},
				[]any{alSym("filter"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
				[]any{alSym("fflags"), alSym("i64")},
				[]any{alSym("udata"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("kp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("kev_ptr")}}},
				[]any{alSym("store"), alSym("i64"), alSym("kp"), 0, alSym("ident")},
				[]any{
					alSym("store"),
					alSym("i16"),
					alSym("kp"),
					8,
					[]any{alSym("trunc"), alSym("i16"), alSym("filter")},
				},
				[]any{
					alSym("store"),
					alSym("i16"),
					alSym("kp"),
					10,
					[]any{alSym("trunc"), alSym("i16"), alSym("flags")},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("kp"),
					12,
					[]any{alSym("trunc"), alSym("i32"), alSym("fflags")},
				},
				[]any{alSym("store"), alSym("i64"), alSym("kp"), 16, 0},
				[]any{alSym("store"), alSym("i64"), alSym("kp"), 24, alSym("udata")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_kqueue_apply",
			[]any{
				[]any{alSym("kq"), alSym("i64")},
				[]any{alSym("kevs"), alSym("i64")},
				[]any{alSym("nch"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					[]any{alSym("rc"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 0},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("set!"),
						alSym("rc"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{
									alSym("call-ext-raw"),
									"kevent",
									0,
									alSym("kq"),
									alSym("kevs"),
									alSym("nch"),
									alSym("kevs"),
									alSym("nch"),
									alSym("ts"),
								},
							},
						},
					},
					[]any{alSym("if"), []any{alSym(">="), alSym("rc"), 0}, []any{alSym("break")}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("e"), alSym("i64"), []any{alSym("call"), "rt_pal_neg_errno"}}},
						[]any{alSym("if"), []any{alSym("!="), alSym("e"), -4}, []any{alSym("ret"), alSym("e")}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("rc")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("kp"),
								alSym("i64"),
								[]any{alSym("+"), alSym("kevs"), []any{alSym("shl"), alSym("i"), 5}},
							},
							[]any{
								alSym("kfl"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("kp")}, 10},
									},
									65535,
								},
							},
							[]any{
								alSym("err"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kp")}, 16},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("and"), alSym("kfl"), 16384}, 0},
								[]any{alSym("and"), []any{alSym("!="), alSym("err"), 0}, []any{alSym("!="), alSym("err"), 2}},
							},
							[]any{
								alSym("ret"),
								[]any{alSym("-"), 0, []any{alSym("call"), "rt_pal_map_os_errno", alSym("err")}},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_arm_fd",
			[]any{
				[]any{alSym("kq"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("mask"), alSym("i64")},
				[]any{alSym("udata"), alSym("i64")},
				[]any{alSym("persist"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("kevs"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
					[]any{alSym("rfl"), alSym("i64"), 66},
					[]any{alSym("wfl"), alSym("i64"), 66},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("persist"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("rfl"), 97},
						[]any{alSym("set!"), alSym("wfl"), 97},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("mask"), 1}, 0},
							[]any{alSym("set!"), alSym("rfl"), 81},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("mask"), 4}, 0},
							[]any{alSym("set!"), alSym("wfl"), 81},
						},
					},
				},
				[]any{alSym("call-void"), "rt_acr_kqueue_pack_ev", alSym("kevs"), alSym("fd"), -1, 66, 0, 0},
				[]any{
					alSym("call-void"),
					"rt_acr_kqueue_pack_ev",
					[]any{alSym("+"), alSym("kevs"), 32},
					alSym("fd"),
					-2,
					66,
					0,
					0,
				},
				[]any{
					alSym("call-void"),
					"rt_acr_kqueue_pack_ev",
					[]any{alSym("+"), alSym("kevs"), 64},
					alSym("fd"),
					-1,
					alSym("rfl"),
					0,
					alSym("udata"),
				},
				[]any{
					alSym("call-void"),
					"rt_acr_kqueue_pack_ev",
					[]any{alSym("+"), alSym("kevs"), 96},
					alSym("fd"),
					-2,
					alSym("wfl"),
					0,
					alSym("udata"),
				},
				[]any{alSym("ret"), []any{alSym("call"), "rt_acr_kqueue_apply", alSym("kq"), alSym("kevs"), 4}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_kqueue_del_fd",
			[]any{[]any{alSym("kq"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("kevs"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 64}}}},
				[]any{alSym("call-void"), "rt_acr_kqueue_pack_ev", alSym("kevs"), alSym("fd"), -1, 66, 0, 0},
				[]any{
					alSym("call-void"),
					"rt_acr_kqueue_pack_ev",
					[]any{alSym("+"), alSym("kevs"), 32},
					alSym("fd"),
					-2,
					66,
					0,
					0,
				},
				[]any{alSym("call-void"), "rt_acr_kqueue_apply", alSym("kq"), alSym("kevs"), 2},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_kqueue_wake",
			[]any{[]any{alSym("kq"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("kev"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}}},
				[]any{alSym("call-void"), "rt_acr_kqueue_pack_ev", alSym("kev"), 1, -10, 0, 16777216, 0},
				[]any{
					alSym("while"),
					[]any{
						alSym("<"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{alSym("call-ext-raw"), "kevent", 0, alSym("kq"), alSym("kev"), 1, 0, 0, 0},
							},
						},
						0,
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_pal_neg_errno"}, -4},
						[]any{alSym("break")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_epoll_create1",
			[]any{[]any{alSym("flags"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("kq"), alSym("i64"), -1},
					[]any{alSym("kev"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("set!"),
						alSym("kq"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "kqueue", 0}},
						},
					},
					[]any{alSym("if"), []any{alSym(">="), alSym("kq"), 0}, []any{alSym("break")}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("e"), alSym("i64"), []any{alSym("call"), "rt_pal_neg_errno"}}},
						[]any{alSym("if"), []any{alSym("!="), alSym("e"), -4}, []any{alSym("ret"), alSym("e")}},
					},
				},
				[]any{alSym("call-void"), "rt_pal_fcntl_cloexec", alSym("kq")},
				[]any{alSym("call-void"), "rt_acr_kqueue_pack_ev", alSym("kev"), 1, -10, 33, 0, 0},
				[]any{
					alSym("while"),
					[]any{
						alSym("<"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{alSym("call-ext-raw"), "kevent", 0, alSym("kq"), alSym("kev"), 1, 0, 0, 0},
							},
						},
						0,
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("e"), alSym("i64"), []any{alSym("call"), "rt_pal_neg_errno"}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("e"), -4},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("close"), alSym("kq")},
								[]any{alSym("ret"), alSym("e")},
							},
						},
					},
				},
				[]any{alSym("ret"), alSym("kq")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_epoll_ctl",
			[]any{
				[]any{alSym("kq"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("ev"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("op"), 2},
				[]any{alSym("tailcall"), "rt_acr_kqueue_del_fd", alSym("kq"), alSym("fd")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("em"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("ev")}, 0},
							},
							4294967295,
						},
					},
					[]any{
						alSym("dat"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("+"),
									alSym("ev"),
									[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 0}, 4, 8},
								},
							},
							0,
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_acr_reactor_arm_fd",
					alSym("kq"),
					alSym("fd"),
					alSym("em"),
					alSym("dat"),
					[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("em"), 2147483648}, 0}, 1, 0},
				},
			},
		},
	}
}

// Emit the epoll wait shims and the libSystem syscall bridges.
// local
func xaAcrReactorAppleSysRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_sys_epoll_pwait",
			[]any{
				[]any{alSym("kq"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("maxev"), alSym("i64")},
				[]any{alSym("tmo"), alSym("i64")},
				[]any{alSym("sm"), alSym("i64")},
				[]any{alSym("ssz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ts"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("one"), alSym("ptr"), []any{alSym("alloca"), 32}},
					[]any{alSym("ts_i"), alSym("i64"), 0},
					[]any{alSym("nk"), alSym("i64"), []any{alSym("shr"), alSym("maxev"), 1}},
					[]any{alSym("kbuf"), alSym("i64"), alSym("buf")},
					[]any{
						alSym("stride"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 0}, 12, 16},
					},
					[]any{alSym("n"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("o"), alSym("i64"), 0},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("maxev"), 1}, []any{alSym("ret"), -22}},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("tmo"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("ts"), 0, []any{alSym("sdiv"), alSym("tmo"), 1000}},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("ts"),
							8,
							[]any{alSym("*"), []any{alSym("srem"), alSym("tmo"), 1000}, 1000000},
						},
						[]any{alSym("set!"), alSym("ts_i"), []any{alSym("ptr->i64"), alSym("ts")}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("nk"), 1},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("nk"), 1},
						[]any{alSym("set!"), alSym("kbuf"), []any{alSym("ptr->i64"), alSym("one")}},
					},
				},
				[]any{
					alSym("set!"),
					alSym("n"),
					[]any{
						alSym("sext"),
						alSym("i64"),
						[]any{
							alSym("trunc"),
							alSym("i32"),
							[]any{
								alSym("call-ext-raw"),
								"kevent",
								0,
								alSym("kq"),
								0,
								0,
								alSym("kbuf"),
								alSym("nk"),
								alSym("ts_i"),
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("n"), 0},
					[]any{alSym("tailcall"), "rt_pal_neg_errno"},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("kp"),
								alSym("i64"),
								[]any{alSym("+"), alSym("kbuf"), []any{alSym("shl"), alSym("i"), 5}},
							},
							[]any{
								alSym("filt"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("kp")}, 8},
								},
							},
							[]any{
								alSym("kfl"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("kp")}, 10},
									},
									65535,
								},
							},
							[]any{
								alSym("kff"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kp")}, 12},
								},
							},
							[]any{
								alSym("ud"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kp")}, 24},
							},
							[]any{alSym("rev"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("filt"), -10},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("filt"), -1},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("rev"), 1},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("kfl"), 32768}, 0},
											[]any{alSym("set!"), alSym("rev"), []any{alSym("or"), alSym("rev"), 16}},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("filt"), -2},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("rev"), 4},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), []any{alSym("and"), alSym("kfl"), 32768}, 0},
												[]any{alSym("!="), alSym("kff"), 0},
											},
											[]any{alSym("set!"), alSym("rev"), []any{alSym("or"), alSym("rev"), 8}},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("kfl"), 16384}, 0},
									[]any{alSym("set!"), alSym("rev"), []any{alSym("or"), alSym("rev"), 8}},
								},
								[]any{
									alSym("call-void"),
									"rt_acr_reactor_pack_ev",
									[]any{alSym("+"), alSym("buf"), []any{alSym("*"), alSym("o"), alSym("stride")}},
									alSym("rev"),
									alSym("ud"),
								},
								[]any{alSym("set!"), alSym("o"), []any{alSym("+"), alSym("o"), 1}},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("o")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_epoll_pwait2",
			[]any{
				[]any{alSym("kq"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("maxev"), alSym("i64")},
				[]any{alSym("ts"), alSym("i64")},
				[]any{alSym("sm"), alSym("i64")},
				[]any{alSym("ssz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_getsockname",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("sa"), alSym("i64")},
				[]any{alSym("alen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_pal_getsockname", alSym("fd"), alSym("sa"), alSym("alen")},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_getpeername",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("sa"), alSym("i64")},
				[]any{alSym("alen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_pal_getpeername", alSym("fd"), alSym("sa"), alSym("alen")},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_sendmsg",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("mh"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_pal_sendmsg", alSym("fd"), alSym("mh"), alSym("flags")},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_sendfile",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("ffd"), alSym("i64")},
				[]any{alSym("offp"), alSym("i64")},
				[]any{alSym("count"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lenp"), alSym("ptr"), []any{alSym("alloca"), 8}},
					[]any{
						alSym("off"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("offp")}, 0},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("lenp"), 0, alSym("count")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("call-ext-raw"),
										"sendfile",
										0,
										alSym("ffd"),
										alSym("fd"),
										alSym("off"),
										[]any{alSym("ptr->i64"), alSym("lenp")},
										0,
										0,
									},
								},
							},
						},
						[]any{alSym("sent"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("lenp"), 0}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("sent"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("offp")},
								0,
								[]any{alSym("+"), alSym("off"), alSym("sent")},
							},
							[]any{alSym("ret"), alSym("sent")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("tailcall"), "rt_pal_neg_errno"},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_splice",
			[]any{
				[]any{alSym("fi"), alSym("i64")},
				[]any{alSym("oi"), alSym("i64")},
				[]any{alSym("fo"), alSym("i64")},
				[]any{alSym("oo"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("fl"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_io_uring_setup",
			[]any{[]any{alSym("entries"), alSym("i64")}, []any{alSym("params"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_io_uring_enter",
			[]any{
				[]any{alSym("rfd"), alSym("i64")},
				[]any{alSym("sub"), alSym("i64")},
				[]any{alSym("minc"), alSym("i64")},
				[]any{alSym("fl"), alSym("i64")},
				[]any{alSym("sig"), alSym("i64")},
				[]any{alSym("ssz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_io_uring_register",
			[]any{
				[]any{alSym("rfd"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("arg"), alSym("i64")},
				[]any{alSym("nargs"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_recvmmsg",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("mvec"), alSym("i64")},
				[]any{alSym("vlen"), alSym("i64")},
				[]any{alSym("fl"), alSym("i64")},
				[]any{alSym("tmo"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_sendmmsg",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("mvec"), alSym("i64")},
				[]any{alSym("vlen"), alSym("i64")},
				[]any{alSym("fl"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_recvmsg",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("mh"), alSym("i64")},
				[]any{alSym("fl"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_acr_sys_membarrier",
			[]any{[]any{alSym("cmd"), alSym("i64")}, []any{alSym("fl"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
	}
}

// Return Alien-S v2 routines that replace the Linux epoll/eventfd/socket ASM stubs on Apple targets.
// local
func xaAcrReactorAppleRoutines() any {
	return xaAcrReactorConcat([]any{xaAcrReactorAppleKqueueRoutines(), xaAcrReactorAppleSysRoutines()})
}

// Return the signature allowlist for xa-acr-reactor-apple-routines (Apple manifests only).
func xaAcrReactorAppleExpectedSigs() any {
	return []any{
		[]any{"rt_acr_kqueue_pack_ev", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_kqueue_apply", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_arm_fd", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_kqueue_del_fd", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_kqueue_wake", []any{"i64"}, nil},
		[]any{"rt_acr_sys_epoll_create1", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_sys_epoll_ctl", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_sys_epoll_pwait", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_sys_epoll_pwait2", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_sys_getsockname", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_sys_getpeername", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_sys_sendmsg", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_sys_recvmsg", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_sys_sendfile", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_sys_splice", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_sys_io_uring_setup", []any{"i64", "i64"}, []any{"i64"}},
		[]any{
			"rt_acr_sys_io_uring_enter",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64"},
		},
		[]any{"rt_acr_sys_io_uring_register", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_sys_recvmmsg", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_sys_sendmmsg", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_sys_membarrier", []any{"i64", "i64"}, []any{"i64"}},
	}
}

// Return the Apple-only reactor forms (kqueue shims) for target descriptor td, or nil for non-Apple targets.
func xaAcrReactorAppleFormsFor(td any) any {
	if (pairp(td) && alTruthy(xaTgtAppleP(td))) {
		return xaAcrReactorAppleRoutines()
	} else {
		return nil
	}
}

// Return the Apple-only reactor signatures for target descriptor td, or nil for non-Apple targets.
func xaAcrReactorAppleSigsFor(td any) any {
	if (pairp(td) && alTruthy(xaTgtAppleP(td))) {
		return xaAcrReactorAppleExpectedSigs()
	} else {
		return nil
	}
}

// Return the complete list of trusted Alien-S v2 forms for the ACR epoll reactor module.
func xaAcrReactorForms() any {
	return xaAcrReactorConcat(
		[]any{
			xaAcrReactorDataForms(),
			xaAcrReactorUringRoutines(),
			xaAcrP3ProbeRoutines(),
			xaAcrUdpRingRoutines(),
			xaAcrUdpProbeRoutines(),
			xaAcrP3RetireRoutines(),
			xaAcrReactorUdpFifoRoutines(),
			xaAcrReactorUdpMshotRoutines(),
			xaAcrReactorCloseRoutines(),
			xaAcrReactorCoreRoutines(),
			xaAcrReactorWaitRoutines(),
			xaAcrReactorSignalRoutines(),
			xaAcrReactorUnixRoutines(),
			xaAcrReactorTcpRoutines(),
			xaAcrReactorTcpReadRoutines(),
			xaAcrReactorTcpPeerRoutines(),
			xaAcrReactorV6UdpRoutines(),
			xaAcrReactorNodeDataForms(),
			xaAcrReactorNodeRoutines(),
			xaAcrUpbRoutines(),
		},
	)
}

// Return the ring, reactor core and wait signature entries, in their xa-acr-reactor-forms order.
// local
func xaAcrReactorCoreSigs() any {
	return []any{
		[]any{"rt_acr_uring_probe_multi", nil, []any{"i64"}},
		[]any{"rt_acr_uring_choose_mode", nil, []any{"i64"}},
		[]any{"rt_acr_uring_probe_mode", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_enable_locked", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_enter", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_clear_queue", []any{"i64"}, nil},
		[]any{"rt_acr_uring_enqueue_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_stage_batch_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_submit_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_poll_submit_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_drain_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_close_sync", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_uring_await_ack", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_uring_local_p", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_kick", []any{"i64"}, nil},
		[]any{"rt_acr_reactor_evfd_drain", []any{"i64"}, nil},
		[]any{"rt_acr_uring_put_locked", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_pending", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_batch_limit", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_flush_locked", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_unwatch_locked", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_uring_forget_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_cancel_token_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_watch_locked", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_refresh_locked", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_uring_writer_left_locked", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_uring_migrate_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_retire", []any{"i64"}, nil},
		[]any{"rt_acr_uring_harvest_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_bridge_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_cq_ready", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_needs_enter", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_wait", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_uring_submit_wait", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_uring_handoff_locked", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_batch_wait_locked", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_uring_spin", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_uring_repoll", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_peer_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_inline_poll", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_cache_edge_locked", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_uring_open", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_init_shards", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_uring_queue_locked", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_uring_cancel_locked", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_uring_cancel_slot", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_cancel_done", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_sqe", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_uring_find_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_token_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_arm_rel_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_expire_locked", []any{"i64", "i64", "i64"}, []any{"i64", "i64"}},
		[]any{"rt_acr_reactor_dispatch_locked", []any{"i64", "i64", "i64", "i64"}, []any{"i64", "i64"}},
		[]any{
			"rt_acr_uring_stage_locked",
			[]any{"i64", "i64", "i64", "i64", "i64"},
			[]any{"i64", "i64", "i64"},
		},
		[]any{"rt_acr_uring_fail", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_uring_entry", []any{"i64"}, nil},
		[]any{"rt_acr_uring_shards", nil, []any{"i64"}},
		[]any{"rt_acr_uring_test_stat", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_shard_ptr", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_default_shard", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_timeout_ns", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_epoll_wait", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_publish_wait", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_reactor_fdsh_ptr", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_lock_home", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_claim_fallback", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_rehome", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_lock_route", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_pack_ev", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_reactor_fdwt_ptr", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_heap_place", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_reactor_heap_up", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_reactor_heap_down", []any{"i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_reactor_heap_push", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_heap_remove", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_reactor_epoll_repoll", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_arm_rel_idle", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_poll_shard_ex", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_reactor_poll_shard", []any{"i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_reactor_steal_poll_peers", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_reactor_peer_stalled", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_link_locked", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_reactor_unlink_locked", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_reactor_fd_iter", []any{"i64", "i64"}, []any{"i64", "i64"}},
		[]any{"rt_acr_reactor_rearm_or_del_locked", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_reactor_fdst_ptr", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_fd_et_locked", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_wake_list", []any{"i64"}, nil},
		[]any{"rt_acr_reactor_lock_delete", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_del_fd", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_reactor_cancel_where", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_reactor_cancel_key", []any{"i64"}, nil},
		[]any{"rt_acr_reactor_cancel_key_fd", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_reactor_cancel_actor", []any{"i64"}, nil},
		[]any{"rt_acr_reactor_expire", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_dispatch", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_entry", []any{"i64"}, nil},
		[]any{"rt_acr_reactor_ensure", nil, nil},
		[]any{"rt_acr_reactor_wait_fd_key", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_wait_fd_dl", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{
			"rt_acr_reactor_wait_op",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64", "i64"},
		},
		[]any{"rt_acr_reactor_epoll_link_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_wait_impl", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_wait_fd_tok", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_wait_fd_rel", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_reactor_fdep_ptr", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_tcp_fd_publish_stream", []any{"i64"}, []any{"val"}},
		[]any{"rt_acr_tcp_fd_publish_kind", []any{"i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_reactor_wait_park", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{
			"rt_acr_reactor_wait_park_fast",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64"},
		},
		[]any{"rt_acr_reactor_wait_fd", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_epoll_wait_fd", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_signal_record", []any{"i64"}, nil},
		[]any{"rt_acr_signal_arm", nil, []any{"val"}},
		[]any{"rt_acr_signal_take", nil, []any{"val"}},
		[]any{"rt_acr_signal_wait", []any{"val"}, []any{"val"}},
	}
}

// Return the Unix-domain, TCP, UDP and node signature entries, in their xa-acr-reactor-forms order.
// local
func xaAcrReactorNetSigs() any {
	return []any{
		[]any{"rt_acr_ux_lstat", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_unix_listen", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_unix_connect", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_unix_accept", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_ux_read_line_impl", []any{"val", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_unix_read_line", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_unix_read_line_bounded", []any{"val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_ux_write_impl", []any{"val", "val", "i64"}, []any{"val"}},
		[]any{"rt_acr_unix_write", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_unix_write_bounded", []any{"val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_unix_close", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_tcp_fd_lock_ptr", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_tcp_fd_publish", []any{"i64"}, []any{"val"}},
		[]any{"rt_acr_tcp_fd_slot_locked", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_tcp_fd_live_p", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_tcp_fd_unpin_cur", nil, nil},
		[]any{"rt_acr_tcp_fd_get", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_tcp_fd_take", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_tcp_fd_put_close", []any{"i64"}, nil},
		[]any{"rt_acr_tcp_fd_put", []any{"i64"}, nil},
		[]any{"rt_acr_net_wait_dl", []any{"i64", "i64"}, []any{"i64", "i64"}},
		[]any{"rt_acr_connect_wait", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_monotonic_ns", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_tcp_listen_publish", []any{"i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_tcp_listen", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_tcp_listen_reuseport", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_tcp_accept", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_tcp_accept_poll", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_tcp_accept_publish", []any{"i64"}, []any{"val"}},
		[]any{"rt_acr_tcp_connect", []any{"val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_tcp_read", []any{"val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_tcp_read_stk", []any{"val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_tcp_read_pinned", []any{"i64", "i64", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_upb_read_pinned", []any{"i64", "i64", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_tcp_read_core", []any{"val", "val", "val", "i64"}, []any{"val"}},
		[]any{"rt_acr_tcp_rbuf", nil, []any{"i64"}},
		[]any{"rt_acr_tcp_peer_format", []any{"val", "i64", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_tcp_peer_addr", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_tcp_write_slow", []any{"i64", "val", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_tcp_write_pinned", []any{"i64", "val", "i64", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_tcp_write_err", []any{"i64"}, []any{"val"}},
		[]any{"rt_acr_tcp_write", []any{"val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_tcp_owner_cas", []any{"val", "val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_tcp_sendfile", []any{"val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_xfer_live", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_xfer_deadline", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_tcp_xfer", []any{"val", "val", "val", "i64"}, []any{"val"}},
		[]any{"rt_acr_tcp_file_open", []any{"i64", "i64", "i64"}, []any{"i64", "i64"}},
		[]any{"rt_acr_tcp_sendfile_impl", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_probe", nil, []any{"i64"}},
		[]any{"rt_acr_tcp_close", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_parse_ipv6", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_fmt_ipv4", []any{"i64"}, []any{"val"}},
		[]any{"rt_acr_fmt_ipv6", []any{"i64"}, []any{"val"}},
		[]any{"rt_acr_tcp6_listen", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_tcp6_listen_reuseport", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_tcp6_connect", []any{"val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_udp_bind", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_udp_send_to", []any{"val", "val", "val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_udp_recv_from", []any{"val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_udp_recv_batch", []any{"val", "val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_udp_send_batch", []any{"val", "val", "val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_udp_set_gro", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_udp_send_gso", []any{"val", "val", "val", "val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_udp_gro_split", []any{"i64", "i64", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_udp_recv_gro", []any{"val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_udp_close", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_node_backoff", []any{"i64"}, nil},
		[]any{"rt_acr_node_lock_peer", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_node_wait_dl", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_node_xfer", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64", "i64"}},
		[]any{"rt_acr_node_client_hs", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_node_dial", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_node_peer_get", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_node_drop_fd_locked", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_node_write_frame", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_node_send_remote", []any{"i64", "i64", "val"}, []any{"val"}},
		[]any{"rt_acr_node_send_mon_req", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_node_read_exact_dl", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_ctrl_write_exact", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_ctrl_alloc", nil, []any{"i64"}},
		[]any{"rt_acr_ctrl_free", []any{"i64"}, nil},
		[]any{"rt_acr_ctrl_worker_entry", []any{"i64"}, nil},
		[]any{"rt_acr_ctrl_ensure", nil, nil},
		[]any{"rt_acr_ctrl_submit", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_node_send_down_async", []any{"i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_node_send_demon_async", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_peer_watch_read_hdr", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_peer_watch_loop", []any{"i64"}, nil},
		[]any{"rt_acr_node_read_hdr", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_node_conn_loop", []any{"i64"}, nil},
		[]any{"rt_acr_node_accept_loop", []any{"i64"}, nil},
		[]any{"rt_acr_node_listen", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_node_connect", []any{"val", "val", "val"}, []any{"val"}},
	}
}

// Return the Phase 3 helpers' signatures for both native emitters.
// local
func xaAcrReactorP3Sigs() any {
	return []any{
		[]any{"rt_acr_p3_stat", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_p3_stat_retire", []any{"i64"}, nil},
		[]any{"rt_acr_p3_stat_read", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_p3_probe", nil, []any{"i64"}},
		[]any{"rt_acr_p3_probe_requested", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_ring_setup", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_recycle", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_udp_sqe", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_ring_dispose", []any{"i64"}, nil},
		[]any{"rt_acr_udp_probe", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_probe_fd", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_probe_cq", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_p3_discard_sq", []any{"i64"}, nil},
		[]any{"rt_acr_p3_cancel", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_p3_cancel_writes", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_p3_retire", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_copy_msg", []any{"ptr", "ptr", "i64"}, nil},
		[]any{"rt_acr_udp_reclaim", []any{"i64"}, nil},
		[]any{"rt_acr_udp_pop", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{
			"rt_acr_udp_mshot_recv",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64", "i64"},
		},
		[]any{"rt_acr_udp_spill_take", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_arm", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{
			"rt_acr_udp_mshot_one",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64", "i64"},
		},
	}
}

// Return the exact signature allowlist matching every (routine ...) in xa-acr-reactor-forms.
func xaAcrReactorExpectedSigs() any {
	return xaAcrReactorConcat(
		[]any{
			xaAcrUpbExpectedSigs(),
			xaAcrReactorCoreSigs(),
			xaAcrReactorNetSigs(),
			xaAcrReactorP3Sigs(),
		},
	)
}

// Extend fn-lbl-map with first-class ACR non-blocking unix-*, and node-* builtin closure mappings.
func xaAcrReactorBcloFnLbls(fnLblMap any) any {
	__th_1 := fnLblMap
	__th_2 := xaSbPut("__acr_b_unix_listen", []any{"rt_acr_unix_listen", "rt_acr_clo_unix_listen", 1}, __th_1)
	__th_3 := xaSbPut(
		"__acr_b_unix_connect",
		[]any{"rt_acr_unix_connect", "rt_acr_clo_unix_connect", 1},
		__th_2,
	)
	__th_4 := xaSbPut("__acr_b_unix_accept", []any{"rt_acr_unix_accept", "rt_acr_clo_unix_accept", 1}, __th_3)
	__th_5 := xaSbPut(
		"__acr_b_unix_read_line",
		[]any{"rt_acr_unix_read_line", "rt_acr_clo_unix_read_line", 1},
		__th_4,
	)
	__th_6 := xaSbPut(
		"__acr_b_unix_read_line_bounded",
		[]any{"rt_acr_unix_read_line_bounded", "rt_acr_clo_unix_read_line_bounded", 3},
		__th_5,
	)
	__th_7 := xaSbPut("__acr_b_unix_write", []any{"rt_acr_unix_write", "rt_acr_clo_unix_write", 2}, __th_6)
	__th_8 := xaSbPut(
		"__acr_b_unix_write_bounded",
		[]any{"rt_acr_unix_write_bounded", "rt_acr_clo_unix_write_bounded", 3},
		__th_7,
	)
	__th_9 := xaSbPut("__acr_b_unix_close", []any{"rt_acr_unix_close", "rt_acr_clo_unix_close", 1}, __th_8)
	__th_10 := xaSbPut("__acr_b_node_listen", []any{"rt_acr_node_listen", "rt_acr_clo_node_listen", 2}, __th_9)
	return xaSbPut(
		"__acr_b_node_connect",
		[]any{"rt_acr_node_connect", "rt_acr_clo_node_connect", 3},
		__th_10,
	)
}

// Construct the standalone reactor manifest for a target descriptor or name ("x86-64", "aarch64", a triple).
// Raw Linux syscall stubs are emitted only for Linux-kernel targets; Apple gets the kqueue shims (zero svc).
func xaAcrReactorManifestFor(target any) any {
	td := func() any { if stringp(target) { return xaTgtLookup(target) }; return target }()
	_chk := func() any { if (td == nil) { return func() any { panic(alCat("acr-reactor: unsupported target: ", alStr(target))) }() }; return true }()
	linuxK := xaTgtLinuxKernelP(td)
	isa := xaTgtIsa(td)
	asmIr := func() any {
		if (!alTruthy(linuxK)) {
			return nil
		} else if alEqual(isa, "x86-64") {
			return xaAcrReactorX64AsmIr()
		} else if alEqual(isa, "aarch64") {
			return xaAcrReactorA64AsmIr()
		} else {
			panic(alCat("acr-reactor: unsupported arch: ", alStr(target)))
		}
	}()
	return xaAcrMkManifest(
		"xa_acr_reactor",
		xaAppendFast(xaAcrReactorForms(), xaAcrReactorAppleFormsFor(td)),
		xaAppendFast(xaAcrReactorExpectedSigs(), xaAcrReactorAppleSigsFor(td)),
		nil,
		asmIr,
		func() any { if alTruthy(linuxK) { return xaAcrReactorAsmRoots(alEqual(isa, "x86-64")) }; return nil }(),
		xaAppendFast(xaAcrReactorDataIr(), xaAcrUringDataIr()),
		xaAppendFast(xaAcrReactorDataLabels(), xaAcrUringDataLabels()),
		xaAcrReactorRelocTargets(),
	)
}

