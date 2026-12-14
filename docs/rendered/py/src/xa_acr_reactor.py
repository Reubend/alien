# [Alien pure view (python) | 36 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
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

# Tail-recursively reverse-prepend elements of rxs onto acc.
# local
def xa_acr_reactor_rev_prepend(rxs, acc):
    if (rxs is None):
        return acc
    else:
        return xa_acr_reactor_rev_prepend(tail(rxs), cons(head(rxs), acc))

# Tail-recursively fold a list of form groups into a single reversed accumulator.
# local
def xa_acr_reactor_concat_rev(groups, acc):
    if (groups is None):
        return acc
    else:
        return xa_acr_reactor_concat_rev(tail(groups), xa_acr_reactor_rev_prepend(head(groups), acc))

# Flatten a list of Alien-S v2 form groups preserving declaration order.
def xa_acr_reactor_concat(groups):
    return reverse(xa_acr_reactor_concat_rev(groups, None))

# Append n cache lines (n * 8 zero quads) onto reversed static .data accumulator acc.
# local
def xa_acr_reactor_zero_lines(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_acr_reactor_zero_lines((n - 1), xa_asm(
            acc,
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0)
        ))

# Append the trailing reactor data globals (handle table, control queue, pins, UDP cache, shutdown state) onto acc.
# local
def xa_acr_reactor_data_tail_ir(acc):
    return xa_asm(
        acc,
        label("acr_tcp_fd_tbl"),
        quad_data(0),
        label("acr_tcp_fd_hi"),
        quad_data(0),
        label("acr_node_listen_claimed"),
        quad_data(0),
        label("acr_ctrl_inited"),
        quad_data(0),
        label("acr_ctrl_init_lock"),
        quad_data(0),
        label("acr_ctrl_q_lock"),
        quad_data(0),
        label("acr_ctrl_q_head"),
        quad_data(0),
        label("acr_ctrl_q_tail"),
        quad_data(0),
        label("acr_ctrl_q_futex"),
        quad_data(0),
        label("acr_ctrl_q_len"),
        quad_data(0),
        label("acr_ctrl_fl_lock"),
        quad_data(0),
        label("acr_ctrl_fl_head"),
        quad_data(0),
        label("acr_tcp_rbufs"),
        quad_data(0),
        label("acr_tcp_fd_pins"),
        quad_data(0),
        label("acr_tcp_fd_pins_raw"),
        quad_data(0),
        label("acr_udp_batch_cache"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_shutdown_pending"),
        quad_data(0),
        label("acr_shutdown_armed"),
        quad_data(0),
        label("acr_shutdown_lock"),
        quad_data(0)
    )

# Emit forward normalized static .data IR for reactor state, 8 unix-* closures, and 2 node closures.
def xa_acr_reactor_data_ir():
    return reverse(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        xa_rt_data_bclo("rt_acr_clo_node_connect", "rt_acr_node_connect", 3, __th_12)
                                                                                                )(xa_rt_data_bclo("rt_acr_clo_node_listen", "rt_acr_node_listen", 2, __th_11))
                                                                                        )(xa_rt_data_bclo("rt_acr_clo_unix_close", "rt_acr_unix_close", 1, __th_10))
                                                                                )(xa_rt_data_bclo("rt_acr_clo_unix_write_bounded", "rt_acr_unix_write_bounded", 3, __th_9))
                                                                        )(xa_rt_data_bclo("rt_acr_clo_unix_write", "rt_acr_unix_write", 2, __th_8))
                                                                )(xa_rt_data_bclo("rt_acr_clo_unix_read_line_bounded", "rt_acr_unix_read_line_bounded", 3, __th_7))
                                                        )(xa_rt_data_bclo("rt_acr_clo_unix_read_line", "rt_acr_unix_read_line", 1, __th_6))
                                                )(xa_rt_data_bclo("rt_acr_clo_unix_accept", "rt_acr_unix_accept", 1, __th_5))
                                        )(xa_rt_data_bclo("rt_acr_clo_unix_connect", "rt_acr_unix_connect", 1, __th_4))
                                )(xa_rt_data_bclo("rt_acr_clo_unix_listen", "rt_acr_unix_listen", 1, __th_3))
                        )(xa_acr_reactor_data_tail_ir(__th_2))
                )(xa_acr_reactor_zero_lines(64, __th_1))
        )(xa_asm(
                None,
                align8(),
                label("acr_reactor_inited"),
                quad_data(0),
                label("acr_reactor_init_lock"),
                quad_data(0),
                label("acr_reactor_nshards"),
                quad_data(0),
                label("acr_reactor_shard_base"),
                quad_data(0),
                label("acr_reactor_fdst"),
                quad_data(0),
                label("acr_reactor_rspin"),
                quad_data(0),
                label("acr_reactor_k2n"),
                quad_data(0),
                label("acr_reactor_no_pwait2"),
                quad_data(0),
                label("acr_reactor_home_rr"),
                quad_data(0),
                label("acr_tcp_fd_lock"),
                quad_data(0),
                label("acr_tcp_fd_locks")
            ))
    )

# Return the exact list of static .data labels defined by xa-acr-reactor-data-ir.
def xa_acr_reactor_data_labels():
    return [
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
        "rt_acr_clo_node_connect"
    ]

# Append uring-only state after the existing runtime data to preserve hot epoll offsets.
def xa_acr_uring_data_ir():
    return xa_acr_upb_uring_data_ir()

# Declare the trailing uring-only data for manifest validation.
def xa_acr_uring_data_labels():
    return [
        "acr_uring_eexist",
        "acr_uring_pbuf_on",
        "acr_uring_batch_on",
        "acr_uring_accept_ok",
        "acr_upb_stg_cap",
        "acr_upb_stg_miss",
        "acr_upb_stg_slots",
        "acr_uring_p3_ok",
        "acr_uring_p3_stats"
    ]

# Drop the reversed tail rtail (instruction by instruction) from rev, or return nil on a mismatch.
# local
def xa_acr_uring_drop_tail(rev, rtail):
    if (rtail is None):
        return rev
    elif (pairp(rev) and al_equal(head(rev), head(rtail))):
        return xa_acr_uring_drop_tail(tail(rev), tail(rtail))
    else:
        return None

# Split the uring-only suffix from the normalized manifest so emitters can place it
# after user data without shifting any pre-existing .data symbol.
def xa_acr_uring_split_data(xs):
    tail_ir = xa_norm_insts(xa_acr_uring_data_ir())
    head_2 = xa_acr_uring_drop_tail(reverse(xs), reverse(tail_ir))
    if (head_2 is None):
        raise RuntimeError("acr-compile: missing uring data suffix")
    else:
        return cons(reverse(head_2), cons([xa_op_id("align8")], tail_ir))

# Return the exact quad-label relocation targets referenced by xa-acr-reactor-data-ir.
def xa_acr_reactor_reloc_targets():
    return [
        "rt_acr_unix_listen",
        "rt_acr_unix_connect",
        "rt_acr_unix_accept",
        "rt_acr_unix_read_line",
        "rt_acr_unix_read_line_bounded",
        "rt_acr_unix_write",
        "rt_acr_unix_write_bounded",
        "rt_acr_unix_close",
        "rt_acr_node_listen",
        "rt_acr_node_connect"
    ]

# Emit forward normalized x86-64 ASM IR for raw Linux epoll/eventfd2/getsockname/getpeername/sendmsg syscalls.
# Linux x86-64 numbers: epoll_create1=291, epoll_ctl=233, epoll_pwait=281, eventfd2=290, getsockname=51, getpeername=52,
# sendmsg=46, sendfile=40, splice=275, io_uring setup/enter/register=425/426/427, epoll_pwait2=441.
# SysV 4th arg is rcx (reg 1); Linux syscall ABI expects 4th arg in r10 (reg 10), 5th in r8, 6th in r9.
def xa_acr_reactor_x64_asm_ir():
    return reverse(
        xa_asm(
            None,
            label("rt_acr_signal_return"),
            mov_ri(0, 15),
            syscall(),
            label("rt_acr_signal_return_failed"),
            mov_ri(0, 231),
            mov_ri(7, 127),
            syscall(),
            jmp("rt_acr_signal_return_failed"),
            label("rt_acr_sys_epoll_create1"),
            mov_ri(0, 291),
            syscall(),
            ret(),
            label("rt_acr_sys_epoll_ctl"),
            mov_rr(10, 1),
            mov_ri(0, 233),
            syscall(),
            ret(),
            label("rt_acr_sys_epoll_pwait"),
            mov_rr(10, 1),
            mov_ri(0, 281),
            syscall(),
            ret(),
            label("rt_acr_sys_eventfd2"),
            mov_ri(0, 290),
            syscall(),
            ret(),
            label("rt_acr_sys_getsockname"),
            mov_ri(0, 51),
            syscall(),
            ret(),
            label("rt_acr_sys_getpeername"),
            mov_ri(0, 52),
            syscall(),
            ret(),
            label("rt_acr_sys_sendmsg"),
            mov_ri(0, 46),
            syscall(),
            ret(),
            label("rt_acr_sys_recvmsg"),
            mov_ri(0, 47),
            syscall(),
            ret(),
            label("rt_acr_sys_sendfile"),
            mov_rr(10, 1),
            mov_ri(0, 40),
            syscall(),
            ret(),
            label("rt_acr_sys_splice"),
            mov_rr(10, 1),
            mov_ri(0, 275),
            syscall(),
            ret(),
            label("rt_acr_sys_io_uring_setup"),
            mov_ri(0, 425),
            syscall(),
            ret(),
            label("rt_acr_sys_io_uring_enter"),
            mov_rr(10, 1),
            mov_ri(0, 426),
            syscall(),
            ret(),
            label("rt_acr_sys_io_uring_register"),
            mov_rr(10, 1),
            mov_ri(0, 427),
            syscall(),
            ret(),
            label("rt_acr_sys_epoll_pwait2"),
            mov_rr(10, 1),
            mov_ri(0, 441),
            syscall(),
            ret(),
            label("rt_acr_sys_recvmmsg"),
            mov_rr(10, 1),
            mov_ri(0, 299),
            syscall(),
            ret(),
            label("rt_acr_sys_sendmmsg"),
            mov_rr(10, 1),
            mov_ri(0, 307),
            syscall(),
            ret(),
            label("rt_acr_sys_membarrier"),
            mov_ri(0, 324),
            syscall(),
            ret()
        )
    )

# Emit forward AArch64 ASM IR for raw Linux epoll/eventfd2/getsockname/getpeername/sendmsg syscalls.
# Linux AArch64 numbers: epoll_create1=20, epoll_ctl=21, epoll_pwait=22, eventfd2=19, getsockname=204, getpeername=205,
# sendmsg=211, sendfile=71, splice=76, io_uring setup/enter/register=425/426/427, epoll_pwait2=441.
# On AArch64 Linux syscall ABI, arguments 0..5 are already in x0..x5.
def xa_acr_reactor_a64_asm_ir():
    return [
        [sym("lbl"), "rt_acr_sys_epoll_create1"],
        [sym("movz"), 8, 20, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_epoll_ctl"],
        [sym("movz"), 8, 21, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_epoll_pwait"],
        [sym("movz"), 8, 22, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_eventfd2"],
        [sym("movz"), 8, 19, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_getsockname"],
        [sym("movz"), 8, 204, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_getpeername"],
        [sym("movz"), 8, 205, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_sendmsg"],
        [sym("movz"), 8, 211, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_recvmsg"],
        [sym("movz"), 8, 212, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_sendfile"],
        [sym("movz"), 8, 71, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_splice"],
        [sym("movz"), 8, 76, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_io_uring_setup"],
        [sym("movz"), 8, 425, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_io_uring_enter"],
        [sym("movz"), 8, 426, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_io_uring_register"],
        [sym("movz"), 8, 427, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_epoll_pwait2"],
        [sym("movz"), 8, 441, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_recvmmsg"],
        [sym("movz"), 8, 243, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_sendmmsg"],
        [sym("movz"), 8, 269, 0],
        [sym("svc"), 0],
        [sym("ret")],
        [sym("lbl"), "rt_acr_sys_membarrier"],
        [sym("movz"), 8, 283, 0],
        [sym("svc"), 0],
        [sym("ret")]
    ]

# True for the raw syscall stubs Android app seccomp policy kills with SIGSYS (io_uring setup/enter/register on every
# release, epoll_pwait2 before Android 15, membarrier on older policies); Android objects return -ENOSYS instead.
def xa_acr_android_blocked_stub_p(lbl):
    return (
        al_equal(lbl, "rt_acr_sys_io_uring_setup") or
        (
            al_equal(lbl, "rt_acr_sys_io_uring_enter") or
            (
                al_equal(lbl, "rt_acr_sys_io_uring_register") or
                (al_equal(lbl, "rt_acr_sys_epoll_pwait2") or al_equal(lbl, "rt_acr_sys_membarrier"))
            )
        )
    )

# Drop normalized x86-64 IR up to and including the next ret (op 21).
# local
def xa_acr_x64_drop_to_ret(ir):
    if (ir is None):
        return None
    elif al_num_eq(head(head(ir)), 21):
        return tail(ir)
    else:
        return xa_acr_x64_drop_to_ret(tail(ir))

# Rewrite Android-blocked x86-64 stubs in normalized IR to `mov rax, -38; ret` (zero blocked syscall instructions).
# local
def xa_acr_x64_android_stub_loop(ir, acc):
    if (ir is None):
        return reverse(acc)
    elif (al_num_eq(head(head(ir)), 0) and al_truthy(xa_acr_android_blocked_stub_p(nth(1, head(ir))))):
        return xa_acr_x64_android_stub_loop(xa_acr_x64_drop_to_ret(tail(ir)), cons([21], cons([4, 0, -38], cons(head(ir), acc))))
    else:
        return xa_acr_x64_android_stub_loop(tail(ir), cons(head(ir), acc))

# x86-64 reactor syscall stubs for x86-64 Android: io_uring and epoll_pwait2 return -ENOSYS without a syscall.
def xa_acr_reactor_x64_asm_ir_android():
    return xa_acr_x64_android_stub_loop(xa_acr_reactor_x64_asm_ir(), None)

# Drop AArch64 ASM IR up to and including the next (ret).
# local
def xa_acr_a64_drop_to_ret(ir):
    if (ir is None):
        return None
    elif al_equal(head(ir), [sym("ret")]):
        return tail(ir)
    else:
        return xa_acr_a64_drop_to_ret(tail(ir))

# Rewrite Android-blocked AArch64 stubs to `movn x0, #37; ret` (-ENOSYS, zero blocked svc instructions).
# local
def xa_acr_a64_android_stub_loop(ir, acc):
    if (ir is None):
        return reverse(acc)
    elif (al_eq(head(head(ir)), sym("lbl")) and
        al_truthy(xa_acr_android_blocked_stub_p(nth(1, head(ir))))):
        return xa_acr_a64_android_stub_loop(xa_acr_a64_drop_to_ret(tail(ir)), cons([sym("ret")], cons([sym("movn"), 0, 37, 0], cons(head(ir), acc))))
    else:
        return xa_acr_a64_android_stub_loop(tail(ir), cons(head(ir), acc))

# AArch64 reactor syscall stubs for aarch64-linux-android: io_uring and epoll_pwait2 return -ENOSYS without an svc.
def xa_acr_reactor_a64_asm_ir_android():
    return xa_acr_a64_android_stub_loop(xa_acr_reactor_a64_asm_ir(), None)

# Declare handwritten ASM root signatures; only Linux x86-64 supplies its own signal restorer.
def xa_acr_reactor_asm_roots(x64_p):
    return xa_append_fast(
        ([["rt_acr_signal_return", None, None]] if al_truthy(x64_p) else None),
        [
            ["rt_acr_sys_epoll_create1", ["i64"], ["i64"]],
            ["rt_acr_sys_epoll_ctl", ["i64", "i64", "i64", "i64"], ["i64"]],
            ["rt_acr_sys_epoll_pwait", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
            ["rt_acr_sys_eventfd2", ["i64", "i64"], ["i64"]],
            ["rt_acr_sys_getsockname", ["i64", "i64", "i64"], ["i64"]],
            ["rt_acr_sys_getpeername", ["i64", "i64", "i64"], ["i64"]],
            ["rt_acr_sys_sendmsg", ["i64", "i64", "i64"], ["i64"]],
            ["rt_acr_sys_recvmsg", ["i64", "i64", "i64"], ["i64"]],
            ["rt_acr_sys_sendfile", ["i64", "i64", "i64", "i64"], ["i64"]],
            ["rt_acr_sys_splice", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
            ["rt_acr_sys_io_uring_setup", ["i64", "i64"], ["i64"]],
            ["rt_acr_sys_io_uring_enter", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
            ["rt_acr_sys_io_uring_register", ["i64", "i64", "i64", "i64"], ["i64"]],
            ["rt_acr_sys_epoll_pwait2", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
            ["rt_acr_sys_recvmmsg", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
            ["rt_acr_sys_sendmmsg", ["i64", "i64", "i64", "i64"], ["i64"]],
            ["rt_acr_sys_membarrier", ["i64", "i64"], ["i64"]]
        ]
    )

# Return static AIR (data ...) forms for reactor empty string, localhost, and fatal error message.
# local
def xa_acr_reactor_data_forms():
    return [
        [sym("data"), "acr_d_reactor_empty", "string", ""],
        [sym("data"), "acr_d_reactor_localhost", "raw", "localhost"],
        [sym("data"), "acr_d_tcp_peer_mapped", "raw", "::ffff:"],
        [sym("data"), "acr_d_msg_reactor_init_err", "string", "ACR epoll reactor initialization error\n"],
        [sym("data"), "acr_d_env_reactors", "raw", "ALIEN_ACR_REACTORS="],
        [sym("data"), "acr_d_env_rspin", "raw", "ALIEN_ACR_REACTOR_SPIN="],
        [sym("data"), "acr_d_env_uring", "raw", "ALIEN_ACR_IO_URING="],
        [sym("data"), "acr_d_env_uring_defer", "raw", "ALIEN_ACR_IO_URING_DEFER="],
        [sym("data"), "acr_d_env_uring_test_gen", "raw", "ALIEN_ACR_TEST_URING_GEN="],
        [sym("data"), "acr_d_env_uring_test_fail", "raw", "ALIEN_ACR_TEST_URING_FAIL_AFTER="],
        [sym("data"), "acr_d_r_env_workers", "raw", "ALIEN_ACR_WORKERS="]
    ]

# Emit kevent packing, filter application, fd arming, deletion, wakes and the epoll create/ctl shims.
# local
def xa_acr_reactor_apple_kqueue_routines():
    return [
        [
            sym("routine"),
            "rt_acr_kqueue_pack_ev",
            [
                [sym("kev_ptr"), sym("i64")],
                [sym("ident"), sym("i64")],
                [sym("filter"), sym("i64")],
                [sym("flags"), sym("i64")],
                [sym("fflags"), sym("i64")],
                [sym("udata"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("kp"), sym("ptr"), [sym("i64->ptr"), sym("kev_ptr")]]],
                [sym("store"), sym("i64"), sym("kp"), 0, sym("ident")],
                [sym("store"), sym("i16"), sym("kp"), 8, [sym("trunc"), sym("i16"), sym("filter")]],
                [sym("store"), sym("i16"), sym("kp"), 10, [sym("trunc"), sym("i16"), sym("flags")]],
                [sym("store"), sym("i32"), sym("kp"), 12, [sym("trunc"), sym("i32"), sym("fflags")]],
                [sym("store"), sym("i64"), sym("kp"), 16, 0],
                [sym("store"), sym("i64"), sym("kp"), 24, sym("udata")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_kqueue_apply",
            [[sym("kq"), sym("i64")], [sym("kevs"), sym("i64")], [sym("nch"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                    [sym("rc"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 0],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("set!"),
                        sym("rc"),
                        [
                            sym("sext"),
                            sym("i64"),
                            [
                                sym("trunc"),
                                sym("i32"),
                                [
                                    sym("call-ext-raw"),
                                    "kevent",
                                    0,
                                    sym("kq"),
                                    sym("kevs"),
                                    sym("nch"),
                                    sym("kevs"),
                                    sym("nch"),
                                    sym("ts")
                                ]
                            ]
                        ]
                    ],
                    [sym("if"), [sym(">="), sym("rc"), 0], [sym("break")]],
                    [
                        sym("let"),
                        [[sym("e"), sym("i64"), [sym("call"), "rt_pal_neg_errno"]]],
                        [sym("if"), [sym("!="), sym("e"), -4], [sym("ret"), sym("e")]]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("rc")],
                    [
                        sym("let*"),
                        [
                            [sym("kp"), sym("i64"), [sym("+"), sym("kevs"), [sym("shl"), sym("i"), 5]]],
                            [
                                sym("kfl"),
                                sym("i64"),
                                [
                                    sym("and"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("kp")], 10]],
                                    65535
                                ]
                            ],
                            [sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kp")], 16]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), [sym("and"), sym("kfl"), 16384], 0],
                                [sym("and"), [sym("!="), sym("err"), 0], [sym("!="), sym("err"), 2]]
                            ],
                            [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("err")]]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_arm_fd",
            [
                [sym("kq"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("mask"), sym("i64")],
                [sym("udata"), sym("i64")],
                [sym("persist"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("kevs"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]],
                    [sym("rfl"), sym("i64"), 66],
                    [sym("wfl"), sym("i64"), 66]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("persist"), 0],
                    [sym("progn"), [sym("set!"), sym("rfl"), 97], [sym("set!"), sym("wfl"), 97]],
                    [
                        sym("progn"),
                        [sym("if"), [sym("!="), [sym("and"), sym("mask"), 1], 0], [sym("set!"), sym("rfl"), 81]],
                        [sym("if"), [sym("!="), [sym("and"), sym("mask"), 4], 0], [sym("set!"), sym("wfl"), 81]]
                    ]
                ],
                [sym("call-void"), "rt_acr_kqueue_pack_ev", sym("kevs"), sym("fd"), -1, 66, 0, 0],
                [sym("call-void"), "rt_acr_kqueue_pack_ev", [sym("+"), sym("kevs"), 32], sym("fd"), -2, 66, 0, 0],
                [
                    sym("call-void"),
                    "rt_acr_kqueue_pack_ev",
                    [sym("+"), sym("kevs"), 64],
                    sym("fd"),
                    -1,
                    sym("rfl"),
                    0,
                    sym("udata")
                ],
                [
                    sym("call-void"),
                    "rt_acr_kqueue_pack_ev",
                    [sym("+"), sym("kevs"), 96],
                    sym("fd"),
                    -2,
                    sym("wfl"),
                    0,
                    sym("udata")
                ],
                [sym("ret"), [sym("call"), "rt_acr_kqueue_apply", sym("kq"), sym("kevs"), 4]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_kqueue_del_fd",
            [[sym("kq"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("kevs"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64]]]],
                [sym("call-void"), "rt_acr_kqueue_pack_ev", sym("kevs"), sym("fd"), -1, 66, 0, 0],
                [sym("call-void"), "rt_acr_kqueue_pack_ev", [sym("+"), sym("kevs"), 32], sym("fd"), -2, 66, 0, 0],
                [sym("call-void"), "rt_acr_kqueue_apply", sym("kq"), sym("kevs"), 2],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_kqueue_wake",
            [[sym("kq"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("kev"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]]],
                [sym("call-void"), "rt_acr_kqueue_pack_ev", sym("kev"), 1, -10, 0, 16777216, 0],
                [
                    sym("while"),
                    [
                        sym("<"),
                        [
                            sym("sext"),
                            sym("i64"),
                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "kevent", 0, sym("kq"), sym("kev"), 1, 0, 0, 0]]
                        ],
                        0
                    ],
                    [sym("if"), [sym("!="), [sym("call"), "rt_pal_neg_errno"], -4], [sym("break")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_sys_epoll_create1",
            [[sym("flags"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("kq"), sym("i64"), -1], [sym("kev"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("set!"),
                        sym("kq"),
                        [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "kqueue", 0]]]
                    ],
                    [sym("if"), [sym(">="), sym("kq"), 0], [sym("break")]],
                    [
                        sym("let"),
                        [[sym("e"), sym("i64"), [sym("call"), "rt_pal_neg_errno"]]],
                        [sym("if"), [sym("!="), sym("e"), -4], [sym("ret"), sym("e")]]
                    ]
                ],
                [sym("call-void"), "rt_pal_fcntl_cloexec", sym("kq")],
                [sym("call-void"), "rt_acr_kqueue_pack_ev", sym("kev"), 1, -10, 33, 0, 0],
                [
                    sym("while"),
                    [
                        sym("<"),
                        [
                            sym("sext"),
                            sym("i64"),
                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "kevent", 0, sym("kq"), sym("kev"), 1, 0, 0, 0]]
                        ],
                        0
                    ],
                    [
                        sym("let"),
                        [[sym("e"), sym("i64"), [sym("call"), "rt_pal_neg_errno"]]],
                        [
                            sym("if"),
                            [sym("!="), sym("e"), -4],
                            [sym("progn"), [sym("sys-void"), sym("close"), sym("kq")], [sym("ret"), sym("e")]]
                        ]
                    ]
                ],
                [sym("ret"), sym("kq")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_sys_epoll_ctl",
            [[sym("kq"), sym("i64")], [sym("op"), sym("i64")], [sym("fd"), sym("i64")], [sym("ev"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), sym("op"), 2],
                [sym("tailcall"), "rt_acr_kqueue_del_fd", sym("kq"), sym("fd")]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("em"),
                        sym("i64"),
                        [
                            sym("and"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ev")], 0]],
                            4294967295
                        ]
                    ],
                    [
                        sym("dat"),
                        sym("i64"),
                        [
                            sym("load"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("ev"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 4, 8]]],
                            0
                        ]
                    ]
                ],
                [
                    sym("tailcall"),
                    "rt_acr_reactor_arm_fd",
                    sym("kq"),
                    sym("fd"),
                    sym("em"),
                    sym("dat"),
                    [sym("if"), [sym("!="), [sym("and"), sym("em"), 2147483648], 0], 1, 0]
                ]
            ]
        ]
    ]

# Emit the epoll wait shims and the libSystem syscall bridges.
# local
def xa_acr_reactor_apple_sys_routines():
    return [
        [
            sym("routine"),
            "rt_acr_sys_epoll_pwait",
            [
                [sym("kq"), sym("i64")],
                [sym("buf"), sym("i64")],
                [sym("maxev"), sym("i64")],
                [sym("tmo"), sym("i64")],
                [sym("sm"), sym("i64")],
                [sym("ssz"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ts"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("one"), sym("ptr"), [sym("alloca"), 32]],
                    [sym("ts_i"), sym("i64"), 0],
                    [sym("nk"), sym("i64"), [sym("shr"), sym("maxev"), 1]],
                    [sym("kbuf"), sym("i64"), sym("buf")],
                    [sym("stride"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 12, 16]],
                    [sym("n"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0],
                    [sym("o"), sym("i64"), 0]
                ],
                [sym("if"), [sym("<"), sym("maxev"), 1], [sym("ret"), -22]],
                [
                    sym("if"),
                    [sym(">="), sym("tmo"), 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("ts"), 0, [sym("sdiv"), sym("tmo"), 1000]],
                        [sym("store"), sym("i64"), sym("ts"), 8, [sym("*"), [sym("srem"), sym("tmo"), 1000], 1000000]],
                        [sym("set!"), sym("ts_i"), [sym("ptr->i64"), sym("ts")]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("nk"), 1],
                    [
                        sym("progn"),
                        [sym("set!"), sym("nk"), 1],
                        [sym("set!"), sym("kbuf"), [sym("ptr->i64"), sym("one")]]
                    ]
                ],
                [
                    sym("set!"),
                    sym("n"),
                    [
                        sym("sext"),
                        sym("i64"),
                        [
                            sym("trunc"),
                            sym("i32"),
                            [sym("call-ext-raw"), "kevent", 0, sym("kq"), 0, 0, sym("kbuf"), sym("nk"), sym("ts_i")]
                        ]
                    ]
                ],
                [sym("if"), [sym("<"), sym("n"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let*"),
                        [
                            [sym("kp"), sym("i64"), [sym("+"), sym("kbuf"), [sym("shl"), sym("i"), 5]]],
                            [
                                sym("filt"),
                                sym("i64"),
                                [sym("sext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("kp")], 8]]
                            ],
                            [
                                sym("kfl"),
                                sym("i64"),
                                [
                                    sym("and"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("kp")], 10]],
                                    65535
                                ]
                            ],
                            [
                                sym("kff"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kp")], 12]]
                            ],
                            [sym("ud"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kp")], 24]],
                            [sym("rev"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("filt"), -10],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("filt"), -1],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("rev"), 1],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("kfl"), 32768], 0],
                                            [sym("set!"), sym("rev"), [sym("or"), sym("rev"), 16]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("filt"), -2],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("rev"), 4],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("!="), [sym("and"), sym("kfl"), 32768], 0], [sym("!="), sym("kff"), 0]],
                                            [sym("set!"), sym("rev"), [sym("or"), sym("rev"), 8]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("kfl"), 16384], 0],
                                    [sym("set!"), sym("rev"), [sym("or"), sym("rev"), 8]]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_acr_reactor_pack_ev",
                                    [sym("+"), sym("buf"), [sym("*"), sym("o"), sym("stride")]],
                                    sym("rev"),
                                    sym("ud")
                                ],
                                [sym("set!"), sym("o"), [sym("+"), sym("o"), 1]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("o")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_sys_epoll_pwait2",
            [
                [sym("kq"), sym("i64")],
                [sym("buf"), sym("i64")],
                [sym("maxev"), sym("i64")],
                [sym("ts"), sym("i64")],
                [sym("sm"), sym("i64")],
                [sym("ssz"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_acr_sys_getsockname",
            [[sym("fd"), sym("i64")], [sym("sa"), sym("i64")], [sym("alen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_pal_getsockname", sym("fd"), sym("sa"), sym("alen")]
        ],
        [
            sym("routine"),
            "rt_acr_sys_getpeername",
            [[sym("fd"), sym("i64")], [sym("sa"), sym("i64")], [sym("alen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_pal_getpeername", sym("fd"), sym("sa"), sym("alen")]
        ],
        [
            sym("routine"),
            "rt_acr_sys_sendmsg",
            [[sym("fd"), sym("i64")], [sym("mh"), sym("i64")], [sym("flags"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_pal_sendmsg", sym("fd"), sym("mh"), sym("flags")]
        ],
        [
            sym("routine"),
            "rt_acr_sys_sendfile",
            [
                [sym("fd"), sym("i64")],
                [sym("ffd"), sym("i64")],
                [sym("offp"), sym("i64")],
                [sym("count"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lenp"), sym("ptr"), [sym("alloca"), 8]],
                    [sym("off"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("offp")], 0]]
                ],
                [sym("store"), sym("i64"), sym("lenp"), 0, sym("count")],
                [
                    sym("let*"),
                    [
                        [
                            sym("rc"),
                            sym("i64"),
                            [
                                sym("sext"),
                                sym("i64"),
                                [
                                    sym("trunc"),
                                    sym("i32"),
                                    [
                                        sym("call-ext-raw"),
                                        "sendfile",
                                        0,
                                        sym("ffd"),
                                        sym("fd"),
                                        sym("off"),
                                        [sym("ptr->i64"), sym("lenp")],
                                        0,
                                        0
                                    ]
                                ]
                            ]
                        ],
                        [sym("sent"), sym("i64"), [sym("load"), sym("i64"), sym("lenp"), 0]]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("sent"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("offp")], 0, [sym("+"), sym("off"), sym("sent")]],
                            [sym("ret"), sym("sent")]
                        ]
                    ],
                    [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_sys_splice",
            [
                [sym("fi"), sym("i64")],
                [sym("oi"), sym("i64")],
                [sym("fo"), sym("i64")],
                [sym("oo"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("fl"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_acr_sys_io_uring_setup",
            [[sym("entries"), sym("i64")], [sym("params"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_acr_sys_io_uring_enter",
            [
                [sym("rfd"), sym("i64")],
                [sym("sub"), sym("i64")],
                [sym("minc"), sym("i64")],
                [sym("fl"), sym("i64")],
                [sym("sig"), sym("i64")],
                [sym("ssz"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_acr_sys_io_uring_register",
            [
                [sym("rfd"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("arg"), sym("i64")],
                [sym("nargs"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_acr_sys_recvmmsg",
            [
                [sym("fd"), sym("i64")],
                [sym("mvec"), sym("i64")],
                [sym("vlen"), sym("i64")],
                [sym("fl"), sym("i64")],
                [sym("tmo"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_acr_sys_sendmmsg",
            [
                [sym("fd"), sym("i64")],
                [sym("mvec"), sym("i64")],
                [sym("vlen"), sym("i64")],
                [sym("fl"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_acr_sys_recvmsg",
            [[sym("fd"), sym("i64")], [sym("mh"), sym("i64")], [sym("fl"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_acr_sys_membarrier",
            [[sym("cmd"), sym("i64")], [sym("fl"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ]
    ]

# Return Alien-S v2 routines that replace the Linux epoll/eventfd/socket ASM stubs on Apple targets.
# local
def xa_acr_reactor_apple_routines():
    return xa_acr_reactor_concat([xa_acr_reactor_apple_kqueue_routines(), xa_acr_reactor_apple_sys_routines()])

# Return the signature allowlist for xa-acr-reactor-apple-routines (Apple manifests only).
def xa_acr_reactor_apple_expected_sigs():
    return [
        ["rt_acr_kqueue_pack_ev", ["i64", "i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_kqueue_apply", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_arm_fd", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_kqueue_del_fd", ["i64", "i64"], ["i64"]],
        ["rt_acr_kqueue_wake", ["i64"], None],
        ["rt_acr_sys_epoll_create1", ["i64"], ["i64"]],
        ["rt_acr_sys_epoll_ctl", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sys_epoll_pwait", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sys_epoll_pwait2", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sys_getsockname", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sys_getpeername", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sys_sendmsg", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sys_recvmsg", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sys_sendfile", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sys_splice", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sys_io_uring_setup", ["i64", "i64"], ["i64"]],
        ["rt_acr_sys_io_uring_enter", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sys_io_uring_register", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sys_recvmmsg", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sys_sendmmsg", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sys_membarrier", ["i64", "i64"], ["i64"]]
    ]

# Return the Apple-only reactor forms (kqueue shims) for target descriptor td, or nil for non-Apple targets.
def xa_acr_reactor_apple_forms_for(td):
    if (pairp(td) and al_truthy(xa_tgt_apple_p(td))):
        return xa_acr_reactor_apple_routines()
    else:
        return None

# Return the Apple-only reactor signatures for target descriptor td, or nil for non-Apple targets.
def xa_acr_reactor_apple_sigs_for(td):
    if (pairp(td) and al_truthy(xa_tgt_apple_p(td))):
        return xa_acr_reactor_apple_expected_sigs()
    else:
        return None

# Return the complete list of trusted Alien-S v2 forms for the ACR epoll reactor module.
def xa_acr_reactor_forms():
    return xa_acr_reactor_concat([
        xa_acr_reactor_data_forms(),
        xa_acr_reactor_uring_routines(),
        xa_acr_p3_probe_routines(),
        xa_acr_udp_ring_routines(),
        xa_acr_udp_probe_routines(),
        xa_acr_p3_retire_routines(),
        xa_acr_reactor_udp_fifo_routines(),
        xa_acr_reactor_udp_mshot_routines(),
        xa_acr_reactor_close_routines(),
        xa_acr_reactor_core_routines(),
        xa_acr_reactor_wait_routines(),
        xa_acr_reactor_signal_routines(),
        xa_acr_reactor_unix_routines(),
        xa_acr_reactor_tcp_routines(),
        xa_acr_reactor_tcp_read_routines(),
        xa_acr_reactor_tcp_peer_routines(),
        xa_acr_reactor_v6_udp_routines(),
        xa_acr_reactor_node_data_forms(),
        xa_acr_reactor_node_routines(),
        xa_acr_upb_routines()
    ])

# Return the ring, reactor core and wait signature entries, in their xa-acr-reactor-forms order.
# local
def xa_acr_reactor_core_sigs():
    return [
        ["rt_acr_uring_probe_multi", None, ["i64"]],
        ["rt_acr_uring_choose_mode", None, ["i64"]],
        ["rt_acr_uring_probe_mode", ["i64"], ["i64"]],
        ["rt_acr_uring_enable_locked", ["i64"], ["i64"]],
        ["rt_acr_uring_enter", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_clear_queue", ["i64"], None],
        ["rt_acr_uring_enqueue_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_stage_batch_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_submit_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_poll_submit_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_drain_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_close_sync", ["i64", "i64", "i64"], None],
        ["rt_acr_uring_await_ack", ["i64", "i64", "i64"], None],
        ["rt_acr_uring_local_p", ["i64"], ["i64"]],
        ["rt_acr_uring_kick", ["i64"], None],
        ["rt_acr_reactor_evfd_drain", ["i64"], None],
        ["rt_acr_uring_put_locked", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_pending", ["i64"], ["i64"]],
        ["rt_acr_uring_batch_limit", ["i64"], ["i64"]],
        ["rt_acr_uring_flush_locked", ["i64"], ["i64"]],
        ["rt_acr_uring_unwatch_locked", ["i64", "i64"], None],
        ["rt_acr_uring_forget_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_cancel_token_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_watch_locked", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_refresh_locked", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_uring_writer_left_locked", ["i64", "i64"], None],
        ["rt_acr_uring_migrate_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_retire", ["i64"], None],
        ["rt_acr_uring_harvest_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_bridge_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_cq_ready", ["i64"], ["i64"]],
        ["rt_acr_uring_needs_enter", ["i64"], ["i64"]],
        ["rt_acr_uring_wait", ["i64", "i64"], None],
        ["rt_acr_uring_submit_wait", ["i64", "i64", "i64"], None],
        ["rt_acr_uring_handoff_locked", ["i64"], ["i64"]],
        ["rt_acr_uring_batch_wait_locked", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_uring_spin", ["i64", "i64"], None],
        ["rt_acr_uring_repoll", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_peer_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_inline_poll", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_cache_edge_locked", ["i64", "i64", "i64"], None],
        ["rt_acr_uring_open", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_init_shards", ["i64", "i64"], None],
        ["rt_acr_uring_queue_locked", ["i64", "i64"], None],
        ["rt_acr_uring_cancel_locked", ["i64", "i64", "i64"], None],
        ["rt_acr_uring_cancel_slot", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_cancel_done", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_sqe", ["i64", "i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_uring_find_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_token_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_arm_rel_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_expire_locked", ["i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_reactor_dispatch_locked", ["i64", "i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_uring_stage_locked", ["i64", "i64", "i64", "i64", "i64"], ["i64", "i64", "i64"]],
        ["rt_acr_uring_fail", ["i64", "i64"], None],
        ["rt_acr_uring_entry", ["i64"], None],
        ["rt_acr_uring_shards", None, ["i64"]],
        ["rt_acr_uring_test_stat", ["i64"], ["i64"]],
        ["rt_acr_reactor_shard_ptr", ["i64"], ["i64"]],
        ["rt_acr_reactor_default_shard", ["i64"], ["i64"]],
        ["rt_acr_reactor_timeout_ns", ["i64", "i64"], ["i64"]],
        ["rt_acr_reactor_epoll_wait", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_publish_wait", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_reactor_fdsh_ptr", ["i64"], ["i64"]],
        ["rt_acr_reactor_lock_home", ["i64"], ["i64"]],
        ["rt_acr_reactor_claim_fallback", ["i64"], ["i64"]],
        ["rt_acr_reactor_rehome", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_lock_route", ["i64", "i64"], ["i64"]],
        ["rt_acr_reactor_pack_ev", ["i64", "i64", "i64"], None],
        ["rt_acr_reactor_fdwt_ptr", ["i64"], ["i64"]],
        ["rt_acr_reactor_heap_place", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_reactor_heap_up", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_reactor_heap_down", ["i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_reactor_heap_push", ["i64", "i64"], ["i64"]],
        ["rt_acr_reactor_heap_remove", ["i64", "i64"], None],
        ["rt_acr_reactor_epoll_repoll", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_arm_rel_idle", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_poll_shard_ex", ["i64", "i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_reactor_poll_shard", ["i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_reactor_steal_poll_peers", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_reactor_peer_stalled", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_link_locked", ["i64", "i64"], None],
        ["rt_acr_reactor_unlink_locked", ["i64", "i64"], None],
        ["rt_acr_reactor_fd_iter", ["i64", "i64"], ["i64", "i64"]],
        ["rt_acr_reactor_rearm_or_del_locked", ["i64", "i64", "i64"], None],
        ["rt_acr_reactor_fdst_ptr", ["i64"], ["i64"]],
        ["rt_acr_reactor_fd_et_locked", ["i64"], ["i64"]],
        ["rt_acr_reactor_wake_list", ["i64"], None],
        ["rt_acr_reactor_lock_delete", ["i64"], ["i64"]],
        ["rt_acr_reactor_del_fd", ["i64", "i64"], None],
        ["rt_acr_reactor_cancel_where", ["i64", "i64", "i64"], None],
        ["rt_acr_reactor_cancel_key", ["i64"], None],
        ["rt_acr_reactor_cancel_key_fd", ["i64", "i64"], None],
        ["rt_acr_reactor_cancel_actor", ["i64"], None],
        ["rt_acr_reactor_expire", ["i64", "i64"], ["i64"]],
        ["rt_acr_reactor_dispatch", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_entry", ["i64"], None],
        ["rt_acr_reactor_ensure", None, None],
        ["rt_acr_reactor_wait_fd_key", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_wait_fd_dl", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_wait_op", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_reactor_epoll_link_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_wait_impl", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_wait_fd_tok", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_wait_fd_rel", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_fdep_ptr", ["i64"], ["i64"]],
        ["rt_acr_tcp_fd_publish_stream", ["i64"], ["val"]],
        ["rt_acr_tcp_fd_publish_kind", ["i64", "i64"], ["val"]],
        ["rt_acr_reactor_wait_park", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_wait_park_fast", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_wait_fd", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_epoll_wait_fd", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_signal_record", ["i64"], None],
        ["rt_acr_signal_arm", None, ["val"]],
        ["rt_acr_signal_take", None, ["val"]],
        ["rt_acr_signal_wait", ["val"], ["val"]]
    ]

# Return the Unix-domain, TCP, UDP and node signature entries, in their xa-acr-reactor-forms order.
# local
def xa_acr_reactor_net_sigs():
    return [
        ["rt_acr_ux_lstat", ["i64", "i64"], ["i64"]],
        ["rt_acr_unix_listen", ["val"], ["val"]],
        ["rt_acr_unix_connect", ["val"], ["val"]],
        ["rt_acr_unix_accept", ["val"], ["val"]],
        ["rt_acr_ux_read_line_impl", ["val", "i64", "i64"], ["val"]],
        ["rt_acr_unix_read_line", ["val"], ["val"]],
        ["rt_acr_unix_read_line_bounded", ["val", "val", "val"], ["val"]],
        ["rt_acr_ux_write_impl", ["val", "val", "i64"], ["val"]],
        ["rt_acr_unix_write", ["val", "val"], ["val"]],
        ["rt_acr_unix_write_bounded", ["val", "val", "val"], ["val"]],
        ["rt_acr_unix_close", ["val"], ["val"]],
        ["rt_acr_tcp_fd_lock_ptr", ["i64"], ["i64"]],
        ["rt_acr_tcp_fd_publish", ["i64"], ["val"]],
        ["rt_acr_tcp_fd_slot_locked", ["i64"], ["i64"]],
        ["rt_acr_tcp_fd_live_p", ["i64"], ["i64"]],
        ["rt_acr_tcp_fd_unpin_cur", None, None],
        ["rt_acr_tcp_fd_get", ["i64"], ["i64"]],
        ["rt_acr_tcp_fd_take", ["i64"], ["i64"]],
        ["rt_acr_tcp_fd_put_close", ["i64"], None],
        ["rt_acr_tcp_fd_put", ["i64"], None],
        ["rt_acr_net_wait_dl", ["i64", "i64"], ["i64", "i64"]],
        ["rt_acr_connect_wait", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_monotonic_ns", ["val"], ["val"]],
        ["rt_acr_tcp_listen_publish", ["i64", "i64"], ["val"]],
        ["rt_acr_tcp_listen", ["val"], ["val"]],
        ["rt_acr_tcp_listen_reuseport", ["val"], ["val"]],
        ["rt_acr_tcp_accept", ["val", "val"], ["val"]],
        ["rt_acr_tcp_accept_poll", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_tcp_accept_publish", ["i64"], ["val"]],
        ["rt_acr_tcp_connect", ["val", "val", "val"], ["val"]],
        ["rt_acr_tcp_read", ["val", "val", "val"], ["val"]],
        ["rt_acr_tcp_read_stk", ["val", "val", "val"], ["val"]],
        ["rt_acr_tcp_read_pinned", ["i64", "i64", "i64", "i64"], ["val"]],
        ["rt_acr_upb_read_pinned", ["i64", "i64", "i64", "i64"], ["val"]],
        ["rt_acr_tcp_read_core", ["val", "val", "val", "i64"], ["val"]],
        ["rt_acr_tcp_rbuf", None, ["i64"]],
        ["rt_acr_tcp_peer_format", ["val", "i64", "i64", "i64"], ["val"]],
        ["rt_acr_tcp_peer_addr", ["val"], ["val"]],
        ["rt_acr_tcp_write_slow", ["i64", "val", "i64", "i64"], ["val"]],
        ["rt_acr_tcp_write_pinned", ["i64", "val", "i64", "i64", "i64"], ["val"]],
        ["rt_acr_tcp_write_err", ["i64"], ["val"]],
        ["rt_acr_tcp_write", ["val", "val", "val"], ["val"]],
        ["rt_acr_tcp_owner_cas", ["val", "val", "val", "val"], ["val"]],
        ["rt_acr_tcp_sendfile", ["val", "val", "val"], ["val"]],
        ["rt_acr_xfer_live", ["i64", "i64"], ["i64"]],
        ["rt_acr_xfer_deadline", ["i64"], ["i64"]],
        ["rt_acr_tcp_xfer", ["val", "val", "val", "i64"], ["val"]],
        ["rt_acr_tcp_file_open", ["i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_tcp_sendfile_impl", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_probe", None, ["i64"]],
        ["rt_acr_tcp_close", ["val"], ["val"]],
        ["rt_acr_parse_ipv6", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_fmt_ipv4", ["i64"], ["val"]],
        ["rt_acr_fmt_ipv6", ["i64"], ["val"]],
        ["rt_acr_tcp6_listen", ["val"], ["val"]],
        ["rt_acr_tcp6_listen_reuseport", ["val"], ["val"]],
        ["rt_acr_tcp6_connect", ["val", "val", "val"], ["val"]],
        ["rt_acr_udp_bind", ["val", "val"], ["val"]],
        ["rt_acr_udp_send_to", ["val", "val", "val", "val", "val"], ["val"]],
        ["rt_acr_udp_recv_from", ["val", "val", "val"], ["val"]],
        ["rt_acr_udp_recv_batch", ["val", "val", "val", "val"], ["val"]],
        ["rt_acr_udp_send_batch", ["val", "val", "val", "val", "val"], ["val"]],
        ["rt_acr_udp_set_gro", ["val", "val"], ["val"]],
        ["rt_acr_udp_send_gso", ["val", "val", "val", "val", "val", "val"], ["val"]],
        ["rt_acr_udp_gro_split", ["i64", "i64", "i64", "i64"], ["val"]],
        ["rt_acr_udp_recv_gro", ["val", "val", "val"], ["val"]],
        ["rt_acr_udp_close", ["val"], ["val"]],
        ["rt_acr_node_backoff", ["i64"], None],
        ["rt_acr_node_lock_peer", ["i64", "i64"], ["i64"]],
        ["rt_acr_node_wait_dl", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_node_xfer", ["i64", "i64", "i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_node_client_hs", ["i64"], ["i64"]],
        ["rt_acr_node_dial", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_node_peer_get", ["i64"], ["i64"]],
        ["rt_acr_node_drop_fd_locked", ["i64", "i64"], None],
        ["rt_acr_node_write_frame", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_node_send_remote", ["i64", "i64", "val"], ["val"]],
        ["rt_acr_node_send_mon_req", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_node_read_exact_dl", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_ctrl_write_exact", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_ctrl_alloc", None, ["i64"]],
        ["rt_acr_ctrl_free", ["i64"], None],
        ["rt_acr_ctrl_worker_entry", ["i64"], None],
        ["rt_acr_ctrl_ensure", None, None],
        ["rt_acr_ctrl_submit", ["i64"], ["i64"]],
        ["rt_acr_node_send_down_async", ["i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_node_send_demon_async", ["i64", "i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_peer_watch_read_hdr", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_peer_watch_loop", ["i64"], None],
        ["rt_acr_node_read_hdr", ["i64", "i64"], ["i64"]],
        ["rt_acr_node_conn_loop", ["i64"], None],
        ["rt_acr_node_accept_loop", ["i64"], None],
        ["rt_acr_node_listen", ["val", "val"], ["val"]],
        ["rt_acr_node_connect", ["val", "val", "val"], ["val"]]
    ]

# Return the Phase 3 helpers' signatures for both native emitters.
# local
def xa_acr_reactor_p3_sigs():
    return [
        ["rt_acr_p3_stat", ["i64", "i64", "i64"], None],
        ["rt_acr_p3_stat_retire", ["i64"], None],
        ["rt_acr_p3_stat_read", ["i64"], ["i64"]],
        ["rt_acr_p3_probe", None, ["i64"]],
        ["rt_acr_p3_probe_requested", ["i64", "i64"], ["i64"]],
        ["rt_acr_udp_ring_setup", ["i64"], ["i64"]],
        ["rt_acr_udp_recycle", ["i64", "i64"], None],
        ["rt_acr_udp_sqe", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_ring_dispose", ["i64"], None],
        ["rt_acr_udp_probe", ["i64"], ["i64"]],
        ["rt_acr_udp_probe_fd", ["i64", "i64"], ["i64"]],
        ["rt_acr_udp_probe_cq", ["i64", "i64"], ["i64"]],
        ["rt_acr_p3_discard_sq", ["i64"], None],
        ["rt_acr_p3_cancel", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_p3_cancel_writes", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_p3_retire", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_copy_msg", ["ptr", "ptr", "i64"], None],
        ["rt_acr_udp_reclaim", ["i64"], None],
        ["rt_acr_udp_pop", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_mshot_recv", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_udp_spill_take", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_arm", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_mshot_one", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64", "i64"]]
    ]

# Return the exact signature allowlist matching every (routine ...) in xa-acr-reactor-forms.
def xa_acr_reactor_expected_sigs():
    return xa_acr_reactor_concat([
        xa_acr_upb_expected_sigs(),
        xa_acr_reactor_core_sigs(),
        xa_acr_reactor_net_sigs(),
        xa_acr_reactor_p3_sigs()
    ])

# Extend fn-lbl-map with first-class ACR non-blocking unix-*, and node-* builtin closure mappings.
def xa_acr_reactor_bclo_fn_lbls(fn_lbl_map):
    __th_1 = fn_lbl_map
    __th_2 = xa_sb_put("__acr_b_unix_listen", ["rt_acr_unix_listen", "rt_acr_clo_unix_listen", 1], __th_1)
    __th_3 = xa_sb_put("__acr_b_unix_connect", ["rt_acr_unix_connect", "rt_acr_clo_unix_connect", 1], __th_2)
    __th_4 = xa_sb_put("__acr_b_unix_accept", ["rt_acr_unix_accept", "rt_acr_clo_unix_accept", 1], __th_3)
    __th_5 = xa_sb_put(
        "__acr_b_unix_read_line",
        ["rt_acr_unix_read_line", "rt_acr_clo_unix_read_line", 1],
        __th_4
    )
    __th_6 = xa_sb_put(
        "__acr_b_unix_read_line_bounded",
        ["rt_acr_unix_read_line_bounded", "rt_acr_clo_unix_read_line_bounded", 3],
        __th_5
    )
    __th_7 = xa_sb_put("__acr_b_unix_write", ["rt_acr_unix_write", "rt_acr_clo_unix_write", 2], __th_6)
    __th_8 = xa_sb_put(
        "__acr_b_unix_write_bounded",
        ["rt_acr_unix_write_bounded", "rt_acr_clo_unix_write_bounded", 3],
        __th_7
    )
    __th_9 = xa_sb_put("__acr_b_unix_close", ["rt_acr_unix_close", "rt_acr_clo_unix_close", 1], __th_8)
    __th_10 = xa_sb_put("__acr_b_node_listen", ["rt_acr_node_listen", "rt_acr_clo_node_listen", 2], __th_9)
    return xa_sb_put("__acr_b_node_connect", ["rt_acr_node_connect", "rt_acr_clo_node_connect", 3], __th_10)

# Construct the standalone reactor manifest for a target descriptor or name ("x86-64", "aarch64", a triple).
# Raw Linux syscall stubs are emitted only for Linux-kernel targets; Apple gets the kqueue shims (zero svc).
def xa_acr_reactor_manifest_for(target):
    td = (xa_tgt_lookup(target) if stringp(target) else target)
    _chk = (raise_err(("acr-reactor: unsupported target: " + str(target))) if (td is None) else True)
    linux_k = xa_tgt_linux_kernel_p(td)
    isa = xa_tgt_isa(td)
    asm_ir = (None if (not al_truthy(linux_k)) else (xa_acr_reactor_x64_asm_ir() if al_equal(isa, "x86-64") else (xa_acr_reactor_a64_asm_ir() if al_equal(isa, "aarch64") else raise_err(("acr-reactor: unsupported arch: " + str(target))))))
    return xa_acr_mk_manifest(
        "xa_acr_reactor",
        xa_append_fast(xa_acr_reactor_forms(), xa_acr_reactor_apple_forms_for(td)),
        xa_append_fast(xa_acr_reactor_expected_sigs(), xa_acr_reactor_apple_sigs_for(td)),
        None,
        asm_ir,
        (xa_acr_reactor_asm_roots(al_equal(isa, "x86-64")) if al_truthy(linux_k) else None),
        xa_append_fast(xa_acr_reactor_data_ir(), xa_acr_uring_data_ir()),
        xa_append_fast(xa_acr_reactor_data_labels(), xa_acr_uring_data_labels()),
        xa_acr_reactor_reloc_targets()
    )

