// [Alien pure view (rust) | 36 fns, 0 structs | 0 effectful]
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }

/// Tail-recursively reverse-prepend elements of rxs onto acc.
// local
fn xa_acr_reactor_rev_prepend(rxs: Val, acc: Val) -> Val {
    if rxs.is_none() {
        acc
    } else {
        xa_acr_reactor_rev_prepend(tail(rxs), cons(head(rxs), acc))
    }
}

/// Tail-recursively fold a list of form groups into a single reversed accumulator.
// local
fn xa_acr_reactor_concat_rev(groups: Val, acc: Val) -> Val {
    if groups.is_none() {
        acc
    } else {
        xa_acr_reactor_concat_rev(tail(groups), xa_acr_reactor_rev_prepend(head(groups), acc))
    }
}

/// Flatten a list of Alien-S v2 form groups preserving declaration order.
pub fn xa_acr_reactor_concat(groups: Val) -> Val {
    reverse(xa_acr_reactor_concat_rev(groups, None))
}

/// Append n cache lines (n * 8 zero quads) onto reversed static .data accumulator acc.
// local
fn xa_acr_reactor_zero_lines(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_acr_reactor_zero_lines((n - 1), xa_asm(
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
    }
}

/// Append the trailing reactor data globals (handle table, control queue, pins, UDP cache, shutdown state) onto acc.
// local
fn xa_acr_reactor_data_tail_ir(acc: Val) -> Val {
    xa_asm(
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
}

/// Emit forward normalized static .data IR for reactor state, 8 unix-* closures, and 2 node closures.
pub fn xa_acr_reactor_data_ir() -> Val {
    reverse(
        {
            let __th_1 = xa_asm(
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
            );
            let __th_2 = xa_acr_reactor_zero_lines(64, __th_1);
            let __th_3 = xa_acr_reactor_data_tail_ir(__th_2);
            let __th_4 = xa_rt_data_bclo("rt_acr_clo_unix_listen", "rt_acr_unix_listen", 1, __th_3);
            let __th_5 = xa_rt_data_bclo("rt_acr_clo_unix_connect", "rt_acr_unix_connect", 1, __th_4);
            let __th_6 = xa_rt_data_bclo("rt_acr_clo_unix_accept", "rt_acr_unix_accept", 1, __th_5);
            let __th_7 = xa_rt_data_bclo("rt_acr_clo_unix_read_line", "rt_acr_unix_read_line", 1, __th_6);
            let __th_8 = xa_rt_data_bclo("rt_acr_clo_unix_read_line_bounded", "rt_acr_unix_read_line_bounded", 3, __th_7);
            let __th_9 = xa_rt_data_bclo("rt_acr_clo_unix_write", "rt_acr_unix_write", 2, __th_8);
            let __th_10 = xa_rt_data_bclo("rt_acr_clo_unix_write_bounded", "rt_acr_unix_write_bounded", 3, __th_9);
            let __th_11 = xa_rt_data_bclo("rt_acr_clo_unix_close", "rt_acr_unix_close", 1, __th_10);
            let __th_12 = xa_rt_data_bclo("rt_acr_clo_node_listen", "rt_acr_node_listen", 2, __th_11);
            xa_rt_data_bclo("rt_acr_clo_node_connect", "rt_acr_node_connect", 3, __th_12)
        }
    )
}

/// Return the exact list of static .data labels defined by xa-acr-reactor-data-ir.
pub fn xa_acr_reactor_data_labels() -> Val {
    vec![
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
}

/// Append uring-only state after the existing runtime data to preserve hot epoll offsets.
pub fn xa_acr_uring_data_ir() -> Val {
    xa_acr_upb_uring_data_ir()
}

/// Declare the trailing uring-only data for manifest validation.
pub fn xa_acr_uring_data_labels() -> Val {
    vec![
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
}

/// Drop the reversed tail rtail (instruction by instruction) from rev, or return nil on a mismatch.
// local
fn xa_acr_uring_drop_tail(rev: Val, rtail: Val) -> Val {
    if rtail.is_none() {
        rev
    } else if (pairp(rev) && (head(rev) == head(rtail))) {
        xa_acr_uring_drop_tail(tail(rev), tail(rtail))
    } else {
        None
    }
}

/// Split the uring-only suffix from the normalized manifest so emitters can place it
/// after user data without shifting any pre-existing .data symbol.
pub fn xa_acr_uring_split_data(xs: Val) -> Val {
    let tail_ir = xa_norm_insts(xa_acr_uring_data_ir());
    let head_2 = xa_acr_uring_drop_tail(reverse(xs), reverse(tail_ir));
    if head_2.is_none() {
        panic!("{}", "acr-compile: missing uring data suffix");
    } else {
        cons(reverse(head_2), cons(vec![xa_op_id("align8")], tail_ir))
    }
}

/// Return the exact quad-label relocation targets referenced by xa-acr-reactor-data-ir.
pub fn xa_acr_reactor_reloc_targets() -> Val {
    vec![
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
}

/// Emit forward normalized x86-64 ASM IR for raw Linux epoll/eventfd2/getsockname/getpeername/sendmsg syscalls.
/// Linux x86-64 numbers: epoll_create1=291, epoll_ctl=233, epoll_pwait=281, eventfd2=290, getsockname=51, getpeername=52,
/// sendmsg=46, sendfile=40, splice=275, io_uring setup/enter/register=425/426/427, epoll_pwait2=441.
/// SysV 4th arg is rcx (reg 1); Linux syscall ABI expects 4th arg in r10 (reg 10), 5th in r8, 6th in r9.
pub fn xa_acr_reactor_x64_asm_ir() -> Val {
    reverse(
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
}

/// Emit forward AArch64 ASM IR for raw Linux epoll/eventfd2/getsockname/getpeername/sendmsg syscalls.
/// Linux AArch64 numbers: epoll_create1=20, epoll_ctl=21, epoll_pwait=22, eventfd2=19, getsockname=204, getpeername=205,
/// sendmsg=211, sendfile=71, splice=76, io_uring setup/enter/register=425/426/427, epoll_pwait2=441.
/// On AArch64 Linux syscall ABI, arguments 0..5 are already in x0..x5.
pub fn xa_acr_reactor_a64_asm_ir() -> Val {
    vec![
        vec![sym("lbl"), "rt_acr_sys_epoll_create1"],
        vec![sym("movz"), 8, 20, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_epoll_ctl"],
        vec![sym("movz"), 8, 21, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_epoll_pwait"],
        vec![sym("movz"), 8, 22, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_eventfd2"],
        vec![sym("movz"), 8, 19, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_getsockname"],
        vec![sym("movz"), 8, 204, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_getpeername"],
        vec![sym("movz"), 8, 205, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_sendmsg"],
        vec![sym("movz"), 8, 211, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_recvmsg"],
        vec![sym("movz"), 8, 212, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_sendfile"],
        vec![sym("movz"), 8, 71, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_splice"],
        vec![sym("movz"), 8, 76, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_io_uring_setup"],
        vec![sym("movz"), 8, 425, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_io_uring_enter"],
        vec![sym("movz"), 8, 426, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_io_uring_register"],
        vec![sym("movz"), 8, 427, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_epoll_pwait2"],
        vec![sym("movz"), 8, 441, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_recvmmsg"],
        vec![sym("movz"), 8, 243, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_sendmmsg"],
        vec![sym("movz"), 8, 269, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")],
        vec![sym("lbl"), "rt_acr_sys_membarrier"],
        vec![sym("movz"), 8, 283, 0],
        vec![sym("svc"), 0],
        vec![sym("ret")]
    ]
}

/// True for the raw syscall stubs Android app seccomp policy kills with SIGSYS (io_uring setup/enter/register on every
/// release, epoll_pwait2 before Android 15, membarrier on older policies); Android objects return -ENOSYS instead.
pub fn xa_acr_android_blocked_stub_p(lbl: Val) -> Val {
    (
        (lbl == "rt_acr_sys_io_uring_setup") ||
        (
            (lbl == "rt_acr_sys_io_uring_enter") ||
            (
                (lbl == "rt_acr_sys_io_uring_register") ||
                ((lbl == "rt_acr_sys_epoll_pwait2") || (lbl == "rt_acr_sys_membarrier"))
            )
        )
    )
}

/// Drop normalized x86-64 IR up to and including the next ret (op 21).
// local
fn xa_acr_x64_drop_to_ret(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if (head(head(ir)) == 21) {
        tail(ir)
    } else {
        xa_acr_x64_drop_to_ret(tail(ir))
    }
}

/// Rewrite Android-blocked x86-64 stubs in normalized IR to `mov rax, -38; ret` (zero blocked syscall instructions).
// local
fn xa_acr_x64_android_stub_loop(ir: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else if ((head(head(ir)) == 0) && al_truthy(&(xa_acr_android_blocked_stub_p(nth(1, head(ir)))))) {
        xa_acr_x64_android_stub_loop(xa_acr_x64_drop_to_ret(tail(ir)), cons(vec![21], cons(vec![4, 0, -38], cons(head(ir), acc))))
    } else {
        xa_acr_x64_android_stub_loop(tail(ir), cons(head(ir), acc))
    }
}

/// x86-64 reactor syscall stubs for x86-64 Android: io_uring and epoll_pwait2 return -ENOSYS without a syscall.
pub fn xa_acr_reactor_x64_asm_ir_android() -> Val {
    xa_acr_x64_android_stub_loop(xa_acr_reactor_x64_asm_ir(), None)
}

/// Drop AArch64 ASM IR up to and including the next (ret).
// local
fn xa_acr_a64_drop_to_ret(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if (head(ir) == vec![sym("ret")]) {
        tail(ir)
    } else {
        xa_acr_a64_drop_to_ret(tail(ir))
    }
}

/// Rewrite Android-blocked AArch64 stubs to `movn x0, #37; ret` (-ENOSYS, zero blocked svc instructions).
// local
fn xa_acr_a64_android_stub_loop(ir: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else if (al_eq(head(head(ir)), sym("lbl")) &&
        al_truthy(&(xa_acr_android_blocked_stub_p(nth(1, head(ir)))))) {
        xa_acr_a64_android_stub_loop(xa_acr_a64_drop_to_ret(tail(ir)), cons(vec![sym("ret")], cons(vec![sym("movn"), 0, 37, 0], cons(head(ir), acc))))
    } else {
        xa_acr_a64_android_stub_loop(tail(ir), cons(head(ir), acc))
    }
}

/// AArch64 reactor syscall stubs for aarch64-linux-android: io_uring and epoll_pwait2 return -ENOSYS without an svc.
pub fn xa_acr_reactor_a64_asm_ir_android() -> Val {
    xa_acr_a64_android_stub_loop(xa_acr_reactor_a64_asm_ir(), None)
}

/// Declare handwritten ASM root signatures; only Linux x86-64 supplies its own signal restorer.
pub fn xa_acr_reactor_asm_roots(x64_p: Val) -> Val {
    xa_append_fast(
        (if al_truthy(&(x64_p)) { vec![vec!["rt_acr_signal_return", None, None]] } else { None }),
        vec![
            vec!["rt_acr_sys_epoll_create1", vec!["i64"], vec!["i64"]],
            vec!["rt_acr_sys_epoll_ctl", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_epoll_pwait", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_eventfd2", vec!["i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_getsockname", vec!["i64", "i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_getpeername", vec!["i64", "i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_sendmsg", vec!["i64", "i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_recvmsg", vec!["i64", "i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_sendfile", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_splice", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_io_uring_setup", vec!["i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_io_uring_enter", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_io_uring_register", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_epoll_pwait2", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_recvmmsg", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_sendmmsg", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
            vec!["rt_acr_sys_membarrier", vec!["i64", "i64"], vec!["i64"]]
        ]
    )
}

/// Return static AIR (data ...) forms for reactor empty string, localhost, and fatal error message.
// local
fn xa_acr_reactor_data_forms() -> Val {
    vec![
        vec![sym("data"), "acr_d_reactor_empty", "string", ""],
        vec![sym("data"), "acr_d_reactor_localhost", "raw", "localhost"],
        vec![sym("data"), "acr_d_tcp_peer_mapped", "raw", "::ffff:"],
        vec![
            sym("data"),
            "acr_d_msg_reactor_init_err",
            "string",
            "ACR epoll reactor initialization error\n"
        ],
        vec![sym("data"), "acr_d_env_reactors", "raw", "ALIEN_ACR_REACTORS="],
        vec![sym("data"), "acr_d_env_rspin", "raw", "ALIEN_ACR_REACTOR_SPIN="],
        vec![sym("data"), "acr_d_env_uring", "raw", "ALIEN_ACR_IO_URING="],
        vec![sym("data"), "acr_d_env_uring_defer", "raw", "ALIEN_ACR_IO_URING_DEFER="],
        vec![sym("data"), "acr_d_env_uring_test_gen", "raw", "ALIEN_ACR_TEST_URING_GEN="],
        vec![sym("data"), "acr_d_env_uring_test_fail", "raw", "ALIEN_ACR_TEST_URING_FAIL_AFTER="],
        vec![sym("data"), "acr_d_r_env_workers", "raw", "ALIEN_ACR_WORKERS="]
    ]
}

/// Emit kevent packing, filter application, fd arming, deletion, wakes and the epoll create/ctl shims.
// local
fn xa_acr_reactor_apple_kqueue_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_kqueue_pack_ev",
            vec![
                vec![sym("kev_ptr"), sym("i64")],
                vec![sym("ident"), sym("i64")],
                vec![sym("filter"), sym("i64")],
                vec![sym("flags"), sym("i64")],
                vec![sym("fflags"), sym("i64")],
                vec![sym("udata"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("kp"), sym("ptr"), vec![sym("i64->ptr"), sym("kev_ptr")]]],
                vec![sym("store"), sym("i64"), sym("kp"), 0, sym("ident")],
                vec![sym("store"), sym("i16"), sym("kp"), 8, vec![sym("trunc"), sym("i16"), sym("filter")]],
                vec![sym("store"), sym("i16"), sym("kp"), 10, vec![sym("trunc"), sym("i16"), sym("flags")]],
                vec![sym("store"), sym("i32"), sym("kp"), 12, vec![sym("trunc"), sym("i32"), sym("fflags")]],
                vec![sym("store"), sym("i64"), sym("kp"), 16, 0],
                vec![sym("store"), sym("i64"), sym("kp"), 24, sym("udata")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_kqueue_apply",
            vec![vec![sym("kq"), sym("i64")], vec![sym("kevs"), sym("i64")], vec![sym("nch"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                    vec![sym("rc"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 8, 0],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("set!"),
                        sym("rc"),
                        vec![
                            sym("sext"),
                            sym("i64"),
                            vec![
                                sym("trunc"),
                                sym("i32"),
                                vec![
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
                    vec![sym("if"), vec![sym(">="), sym("rc"), 0], vec![sym("break")]],
                    vec![
                        sym("let"),
                        vec![vec![sym("e"), sym("i64"), vec![sym("call"), "rt_pal_neg_errno"]]],
                        vec![sym("if"), vec![sym("!="), sym("e"), -4], vec![sym("ret"), sym("e")]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("rc")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("kp"), sym("i64"), vec![sym("+"), sym("kevs"), vec![sym("shl"), sym("i"), 5]]],
                            vec![
                                sym("kfl"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("kp")], 10]],
                                    65535
                                ]
                            ],
                            vec![sym("err"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kp")], 16]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("and"), sym("kfl"), 16384], 0],
                                vec![sym("and"), vec![sym("!="), sym("err"), 0], vec![sym("!="), sym("err"), 2]]
                            ],
                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("err")]]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_arm_fd",
            vec![
                vec![sym("kq"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("mask"), sym("i64")],
                vec![sym("udata"), sym("i64")],
                vec![sym("persist"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("kevs"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 128]]],
                    vec![sym("rfl"), sym("i64"), 66],
                    vec![sym("wfl"), sym("i64"), 66]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("persist"), 0],
                    vec![sym("progn"), vec![sym("set!"), sym("rfl"), 97], vec![sym("set!"), sym("wfl"), 97]],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("mask"), 1], 0],
                            vec![sym("set!"), sym("rfl"), 81]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("mask"), 4], 0],
                            vec![sym("set!"), sym("wfl"), 81]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_kqueue_pack_ev", sym("kevs"), sym("fd"), -1, 66, 0, 0],
                vec![
                    sym("call-void"),
                    "rt_acr_kqueue_pack_ev",
                    vec![sym("+"), sym("kevs"), 32],
                    sym("fd"),
                    -2,
                    66,
                    0,
                    0
                ],
                vec![
                    sym("call-void"),
                    "rt_acr_kqueue_pack_ev",
                    vec![sym("+"), sym("kevs"), 64],
                    sym("fd"),
                    -1,
                    sym("rfl"),
                    0,
                    sym("udata")
                ],
                vec![
                    sym("call-void"),
                    "rt_acr_kqueue_pack_ev",
                    vec![sym("+"), sym("kevs"), 96],
                    sym("fd"),
                    -2,
                    sym("wfl"),
                    0,
                    sym("udata")
                ],
                vec![sym("ret"), vec![sym("call"), "rt_acr_kqueue_apply", sym("kq"), sym("kevs"), 4]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_kqueue_del_fd",
            vec![vec![sym("kq"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("kevs"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 64]]]],
                vec![sym("call-void"), "rt_acr_kqueue_pack_ev", sym("kevs"), sym("fd"), -1, 66, 0, 0],
                vec![
                    sym("call-void"),
                    "rt_acr_kqueue_pack_ev",
                    vec![sym("+"), sym("kevs"), 32],
                    sym("fd"),
                    -2,
                    66,
                    0,
                    0
                ],
                vec![sym("call-void"), "rt_acr_kqueue_apply", sym("kq"), sym("kevs"), 2],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_kqueue_wake",
            vec![vec![sym("kq"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("kev"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]]],
                vec![sym("call-void"), "rt_acr_kqueue_pack_ev", sym("kev"), 1, -10, 0, 16777216, 0],
                vec![
                    sym("while"),
                    vec![
                        sym("<"),
                        vec![
                            sym("sext"),
                            sym("i64"),
                            vec![
                                sym("trunc"),
                                sym("i32"),
                                vec![sym("call-ext-raw"), "kevent", 0, sym("kq"), sym("kev"), 1, 0, 0, 0]
                            ]
                        ],
                        0
                    ],
                    vec![sym("if"), vec![sym("!="), vec![sym("call"), "rt_pal_neg_errno"], -4], vec![sym("break")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_epoll_create1",
            vec![vec![sym("flags"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("kq"), sym("i64"), -1],
                    vec![sym("kev"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("set!"),
                        sym("kq"),
                        vec![
                            sym("sext"),
                            sym("i64"),
                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "kqueue", 0]]
                        ]
                    ],
                    vec![sym("if"), vec![sym(">="), sym("kq"), 0], vec![sym("break")]],
                    vec![
                        sym("let"),
                        vec![vec![sym("e"), sym("i64"), vec![sym("call"), "rt_pal_neg_errno"]]],
                        vec![sym("if"), vec![sym("!="), sym("e"), -4], vec![sym("ret"), sym("e")]]
                    ]
                ],
                vec![sym("call-void"), "rt_pal_fcntl_cloexec", sym("kq")],
                vec![sym("call-void"), "rt_acr_kqueue_pack_ev", sym("kev"), 1, -10, 33, 0, 0],
                vec![
                    sym("while"),
                    vec![
                        sym("<"),
                        vec![
                            sym("sext"),
                            sym("i64"),
                            vec![
                                sym("trunc"),
                                sym("i32"),
                                vec![sym("call-ext-raw"), "kevent", 0, sym("kq"), sym("kev"), 1, 0, 0, 0]
                            ]
                        ],
                        0
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("e"), sym("i64"), vec![sym("call"), "rt_pal_neg_errno"]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("e"), -4],
                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("kq")], vec![sym("ret"), sym("e")]]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("kq")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_epoll_ctl",
            vec![
                vec![sym("kq"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("ev"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("op"), 2],
                vec![sym("tailcall"), "rt_acr_kqueue_del_fd", sym("kq"), sym("fd")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("em"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("ev")], 0]],
                            4294967295
                        ]
                    ],
                    vec![
                        sym("dat"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![
                                sym("i64->ptr"),
                                vec![sym("+"), sym("ev"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 0], 4, 8]]
                            ],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_acr_reactor_arm_fd",
                    sym("kq"),
                    sym("fd"),
                    sym("em"),
                    sym("dat"),
                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("em"), 2147483648], 0], 1, 0]
                ]
            ]
        ]
    ]
}

/// Emit the epoll wait shims and the libSystem syscall bridges.
// local
fn xa_acr_reactor_apple_sys_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_sys_epoll_pwait",
            vec![
                vec![sym("kq"), sym("i64")],
                vec![sym("buf"), sym("i64")],
                vec![sym("maxev"), sym("i64")],
                vec![sym("tmo"), sym("i64")],
                vec![sym("sm"), sym("i64")],
                vec![sym("ssz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("one"), sym("ptr"), vec![sym("alloca"), 32]],
                    vec![sym("ts_i"), sym("i64"), 0],
                    vec![sym("nk"), sym("i64"), vec![sym("shr"), sym("maxev"), 1]],
                    vec![sym("kbuf"), sym("i64"), sym("buf")],
                    vec![sym("stride"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 0], 12, 16]],
                    vec![sym("n"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("o"), sym("i64"), 0]
                ],
                vec![sym("if"), vec![sym("<"), sym("maxev"), 1], vec![sym("ret"), -22]],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("tmo"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), sym("ts"), 0, vec![sym("sdiv"), sym("tmo"), 1000]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("ts"),
                            8,
                            vec![sym("*"), vec![sym("srem"), sym("tmo"), 1000], 1000000]
                        ],
                        vec![sym("set!"), sym("ts_i"), vec![sym("ptr->i64"), sym("ts")]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("nk"), 1],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("nk"), 1],
                        vec![sym("set!"), sym("kbuf"), vec![sym("ptr->i64"), sym("one")]]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("n"),
                    vec![
                        sym("sext"),
                        sym("i64"),
                        vec![
                            sym("trunc"),
                            sym("i32"),
                            vec![sym("call-ext-raw"), "kevent", 0, sym("kq"), 0, 0, sym("kbuf"), sym("nk"), sym("ts_i")]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("<"), sym("n"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("kp"), sym("i64"), vec![sym("+"), sym("kbuf"), vec![sym("shl"), sym("i"), 5]]],
                            vec![
                                sym("filt"),
                                sym("i64"),
                                vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("kp")], 8]]
                            ],
                            vec![
                                sym("kfl"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("kp")], 10]],
                                    65535
                                ]
                            ],
                            vec![
                                sym("kff"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("kp")], 12]]
                            ],
                            vec![sym("ud"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kp")], 24]],
                            vec![sym("rev"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("filt"), -10],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("filt"), -1],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("rev"), 1],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("kfl"), 32768], 0],
                                            vec![sym("set!"), sym("rev"), vec![sym("or"), sym("rev"), 16]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("filt"), -2],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("rev"), 4],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), vec![sym("and"), sym("kfl"), 32768], 0],
                                                vec![sym("!="), sym("kff"), 0]
                                            ],
                                            vec![sym("set!"), sym("rev"), vec![sym("or"), sym("rev"), 8]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("kfl"), 16384], 0],
                                    vec![sym("set!"), sym("rev"), vec![sym("or"), sym("rev"), 8]]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_acr_reactor_pack_ev",
                                    vec![sym("+"), sym("buf"), vec![sym("*"), sym("o"), sym("stride")]],
                                    sym("rev"),
                                    sym("ud")
                                ],
                                vec![sym("set!"), sym("o"), vec![sym("+"), sym("o"), 1]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("o")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_epoll_pwait2",
            vec![
                vec![sym("kq"), sym("i64")],
                vec![sym("buf"), sym("i64")],
                vec![sym("maxev"), sym("i64")],
                vec![sym("ts"), sym("i64")],
                vec![sym("sm"), sym("i64")],
                vec![sym("ssz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_getsockname",
            vec![vec![sym("fd"), sym("i64")], vec![sym("sa"), sym("i64")], vec![sym("alen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_pal_getsockname", sym("fd"), sym("sa"), sym("alen")]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_getpeername",
            vec![vec![sym("fd"), sym("i64")], vec![sym("sa"), sym("i64")], vec![sym("alen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_pal_getpeername", sym("fd"), sym("sa"), sym("alen")]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_sendmsg",
            vec![vec![sym("fd"), sym("i64")], vec![sym("mh"), sym("i64")], vec![sym("flags"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_pal_sendmsg", sym("fd"), sym("mh"), sym("flags")]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_sendfile",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("ffd"), sym("i64")],
                vec![sym("offp"), sym("i64")],
                vec![sym("count"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lenp"), sym("ptr"), vec![sym("alloca"), 8]],
                    vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("offp")], 0]]
                ],
                vec![sym("store"), sym("i64"), sym("lenp"), 0, sym("count")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "sendfile",
                                        0,
                                        sym("ffd"),
                                        sym("fd"),
                                        sym("off"),
                                        vec![sym("ptr->i64"), sym("lenp")],
                                        0,
                                        0
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("sent"), sym("i64"), vec![sym("load"), sym("i64"), sym("lenp"), 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("sent"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("offp")],
                                0,
                                vec![sym("+"), sym("off"), sym("sent")]
                            ],
                            vec![sym("ret"), sym("sent")]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_splice",
            vec![
                vec![sym("fi"), sym("i64")],
                vec![sym("oi"), sym("i64")],
                vec![sym("fo"), sym("i64")],
                vec![sym("oo"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("fl"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_io_uring_setup",
            vec![vec![sym("entries"), sym("i64")], vec![sym("params"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_io_uring_enter",
            vec![
                vec![sym("rfd"), sym("i64")],
                vec![sym("sub"), sym("i64")],
                vec![sym("minc"), sym("i64")],
                vec![sym("fl"), sym("i64")],
                vec![sym("sig"), sym("i64")],
                vec![sym("ssz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_io_uring_register",
            vec![
                vec![sym("rfd"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("arg"), sym("i64")],
                vec![sym("nargs"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_recvmmsg",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("mvec"), sym("i64")],
                vec![sym("vlen"), sym("i64")],
                vec![sym("fl"), sym("i64")],
                vec![sym("tmo"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_sendmmsg",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("mvec"), sym("i64")],
                vec![sym("vlen"), sym("i64")],
                vec![sym("fl"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_recvmsg",
            vec![vec![sym("fd"), sym("i64")], vec![sym("mh"), sym("i64")], vec![sym("fl"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_acr_sys_membarrier",
            vec![vec![sym("cmd"), sym("i64")], vec![sym("fl"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ]
    ]
}

/// Return Alien-S v2 routines that replace the Linux epoll/eventfd/socket ASM stubs on Apple targets.
// local
fn xa_acr_reactor_apple_routines() -> Val {
    xa_acr_reactor_concat(vec![xa_acr_reactor_apple_kqueue_routines(), xa_acr_reactor_apple_sys_routines()])
}

/// Return the signature allowlist for xa-acr-reactor-apple-routines (Apple manifests only).
pub fn xa_acr_reactor_apple_expected_sigs() -> Val {
    vec![
        vec!["rt_acr_kqueue_pack_ev", vec!["i64", "i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_kqueue_apply", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_arm_fd", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_kqueue_del_fd", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_kqueue_wake", vec!["i64"], None],
        vec!["rt_acr_sys_epoll_create1", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_sys_epoll_ctl", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_epoll_pwait", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_epoll_pwait2", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_getsockname", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_getpeername", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_sendmsg", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_recvmsg", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_sendfile", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_splice", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_io_uring_setup", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_io_uring_enter", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_io_uring_register", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_recvmmsg", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_sendmmsg", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_sys_membarrier", vec!["i64", "i64"], vec!["i64"]]
    ]
}

/// Return the Apple-only reactor forms (kqueue shims) for target descriptor td, or nil for non-Apple targets.
pub fn xa_acr_reactor_apple_forms_for(td: Val) -> Val {
    if (pairp(td) && al_truthy(&(xa_tgt_apple_p(td)))) {
        xa_acr_reactor_apple_routines()
    } else {
        None
    }
}

/// Return the Apple-only reactor signatures for target descriptor td, or nil for non-Apple targets.
pub fn xa_acr_reactor_apple_sigs_for(td: Val) -> Val {
    if (pairp(td) && al_truthy(&(xa_tgt_apple_p(td)))) {
        xa_acr_reactor_apple_expected_sigs()
    } else {
        None
    }
}

/// Return the complete list of trusted Alien-S v2 forms for the ACR epoll reactor module.
pub fn xa_acr_reactor_forms() -> Val {
    xa_acr_reactor_concat(vec![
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
}

/// Return the ring, reactor core and wait signature entries, in their xa-acr-reactor-forms order.
// local
fn xa_acr_reactor_core_sigs() -> Val {
    vec![
        vec!["rt_acr_uring_probe_multi", None, vec!["i64"]],
        vec!["rt_acr_uring_choose_mode", None, vec!["i64"]],
        vec!["rt_acr_uring_probe_mode", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_uring_enable_locked", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_uring_enter", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_clear_queue", vec!["i64"], None],
        vec!["rt_acr_uring_enqueue_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_stage_batch_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_submit_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_poll_submit_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_drain_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_close_sync", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_uring_await_ack", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_uring_local_p", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_uring_kick", vec!["i64"], None],
        vec!["rt_acr_reactor_evfd_drain", vec!["i64"], None],
        vec!["rt_acr_uring_put_locked", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_pending", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_uring_batch_limit", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_uring_flush_locked", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_uring_unwatch_locked", vec!["i64", "i64"], None],
        vec!["rt_acr_uring_forget_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_cancel_token_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_watch_locked", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_refresh_locked", vec!["i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_uring_writer_left_locked", vec!["i64", "i64"], None],
        vec!["rt_acr_uring_migrate_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_retire", vec!["i64"], None],
        vec!["rt_acr_uring_harvest_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_bridge_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_cq_ready", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_uring_needs_enter", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_uring_wait", vec!["i64", "i64"], None],
        vec!["rt_acr_uring_submit_wait", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_uring_handoff_locked", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_uring_batch_wait_locked", vec!["i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_uring_spin", vec!["i64", "i64"], None],
        vec!["rt_acr_uring_repoll", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_peer_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_inline_poll", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_cache_edge_locked", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_uring_open", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_init_shards", vec!["i64", "i64"], None],
        vec!["rt_acr_uring_queue_locked", vec!["i64", "i64"], None],
        vec!["rt_acr_uring_cancel_locked", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_uring_cancel_slot", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_cancel_done", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_sqe", vec!["i64", "i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_uring_find_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_token_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_arm_rel_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_expire_locked", vec!["i64", "i64", "i64"], vec!["i64", "i64"]],
        vec!["rt_acr_reactor_dispatch_locked", vec!["i64", "i64", "i64", "i64"], vec!["i64", "i64"]],
        vec![
            "rt_acr_uring_stage_locked",
            vec!["i64", "i64", "i64", "i64", "i64"],
            vec!["i64", "i64", "i64"]
        ],
        vec!["rt_acr_uring_fail", vec!["i64", "i64"], None],
        vec!["rt_acr_uring_entry", vec!["i64"], None],
        vec!["rt_acr_uring_shards", None, vec!["i64"]],
        vec!["rt_acr_uring_test_stat", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_reactor_shard_ptr", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_reactor_default_shard", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_reactor_timeout_ns", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_epoll_wait", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_publish_wait", vec!["i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_reactor_fdsh_ptr", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_reactor_lock_home", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_reactor_claim_fallback", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_reactor_rehome", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_lock_route", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_pack_ev", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_reactor_fdwt_ptr", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_reactor_heap_place", vec!["i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_reactor_heap_up", vec!["i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_reactor_heap_down", vec!["i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_reactor_heap_push", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_heap_remove", vec!["i64", "i64"], None],
        vec!["rt_acr_reactor_epoll_repoll", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_arm_rel_idle", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_poll_shard_ex", vec!["i64", "i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_reactor_poll_shard", vec!["i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_reactor_steal_poll_peers", vec!["i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_reactor_peer_stalled", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_link_locked", vec!["i64", "i64"], None],
        vec!["rt_acr_reactor_unlink_locked", vec!["i64", "i64"], None],
        vec!["rt_acr_reactor_fd_iter", vec!["i64", "i64"], vec!["i64", "i64"]],
        vec!["rt_acr_reactor_rearm_or_del_locked", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_reactor_fdst_ptr", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_reactor_fd_et_locked", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_reactor_wake_list", vec!["i64"], None],
        vec!["rt_acr_reactor_lock_delete", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_reactor_del_fd", vec!["i64", "i64"], None],
        vec!["rt_acr_reactor_cancel_where", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_reactor_cancel_key", vec!["i64"], None],
        vec!["rt_acr_reactor_cancel_key_fd", vec!["i64", "i64"], None],
        vec!["rt_acr_reactor_cancel_actor", vec!["i64"], None],
        vec!["rt_acr_reactor_expire", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_dispatch", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_entry", vec!["i64"], None],
        vec!["rt_acr_reactor_ensure", None, None],
        vec!["rt_acr_reactor_wait_fd_key", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_wait_fd_dl", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_wait_op", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64", "i64"]],
        vec!["rt_acr_reactor_epoll_link_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_wait_impl", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_wait_fd_tok", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_wait_fd_rel", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_fdep_ptr", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_tcp_fd_publish_stream", vec!["i64"], vec!["val"]],
        vec!["rt_acr_tcp_fd_publish_kind", vec!["i64", "i64"], vec!["val"]],
        vec!["rt_acr_reactor_wait_park", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_wait_park_fast", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_reactor_wait_fd", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_epoll_wait_fd", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_signal_record", vec!["i64"], None],
        vec!["rt_acr_signal_arm", None, vec!["val"]],
        vec!["rt_acr_signal_take", None, vec!["val"]],
        vec!["rt_acr_signal_wait", vec!["val"], vec!["val"]]
    ]
}

/// Return the Unix-domain, TCP, UDP and node signature entries, in their xa-acr-reactor-forms order.
// local
fn xa_acr_reactor_net_sigs() -> Val {
    vec![
        vec!["rt_acr_ux_lstat", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_unix_listen", vec!["val"], vec!["val"]],
        vec!["rt_acr_unix_connect", vec!["val"], vec!["val"]],
        vec!["rt_acr_unix_accept", vec!["val"], vec!["val"]],
        vec!["rt_acr_ux_read_line_impl", vec!["val", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_unix_read_line", vec!["val"], vec!["val"]],
        vec!["rt_acr_unix_read_line_bounded", vec!["val", "val", "val"], vec!["val"]],
        vec!["rt_acr_ux_write_impl", vec!["val", "val", "i64"], vec!["val"]],
        vec!["rt_acr_unix_write", vec!["val", "val"], vec!["val"]],
        vec!["rt_acr_unix_write_bounded", vec!["val", "val", "val"], vec!["val"]],
        vec!["rt_acr_unix_close", vec!["val"], vec!["val"]],
        vec!["rt_acr_tcp_fd_lock_ptr", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_tcp_fd_publish", vec!["i64"], vec!["val"]],
        vec!["rt_acr_tcp_fd_slot_locked", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_tcp_fd_live_p", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_tcp_fd_unpin_cur", None, None],
        vec!["rt_acr_tcp_fd_get", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_tcp_fd_take", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_tcp_fd_put_close", vec!["i64"], None],
        vec!["rt_acr_tcp_fd_put", vec!["i64"], None],
        vec!["rt_acr_net_wait_dl", vec!["i64", "i64"], vec!["i64", "i64"]],
        vec!["rt_acr_connect_wait", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_monotonic_ns", vec!["val"], vec!["val"]],
        vec!["rt_acr_tcp_listen_publish", vec!["i64", "i64"], vec!["val"]],
        vec!["rt_acr_tcp_listen", vec!["val"], vec!["val"]],
        vec!["rt_acr_tcp_listen_reuseport", vec!["val"], vec!["val"]],
        vec!["rt_acr_tcp_accept", vec!["val", "val"], vec!["val"]],
        vec!["rt_acr_tcp_accept_poll", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_tcp_accept_publish", vec!["i64"], vec!["val"]],
        vec!["rt_acr_tcp_connect", vec!["val", "val", "val"], vec!["val"]],
        vec!["rt_acr_tcp_read", vec!["val", "val", "val"], vec!["val"]],
        vec!["rt_acr_tcp_read_stk", vec!["val", "val", "val"], vec!["val"]],
        vec!["rt_acr_tcp_read_pinned", vec!["i64", "i64", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_upb_read_pinned", vec!["i64", "i64", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_tcp_read_core", vec!["val", "val", "val", "i64"], vec!["val"]],
        vec!["rt_acr_tcp_rbuf", None, vec!["i64"]],
        vec!["rt_acr_tcp_peer_format", vec!["val", "i64", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_tcp_peer_addr", vec!["val"], vec!["val"]],
        vec!["rt_acr_tcp_write_slow", vec!["i64", "val", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_tcp_write_pinned", vec!["i64", "val", "i64", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_tcp_write_err", vec!["i64"], vec!["val"]],
        vec!["rt_acr_tcp_write", vec!["val", "val", "val"], vec!["val"]],
        vec!["rt_acr_tcp_owner_cas", vec!["val", "val", "val", "val"], vec!["val"]],
        vec!["rt_acr_tcp_sendfile", vec!["val", "val", "val"], vec!["val"]],
        vec!["rt_acr_xfer_live", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_xfer_deadline", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_tcp_xfer", vec!["val", "val", "val", "i64"], vec!["val"]],
        vec!["rt_acr_tcp_file_open", vec!["i64", "i64", "i64"], vec!["i64", "i64"]],
        vec!["rt_acr_tcp_sendfile_impl", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_uring_probe", None, vec!["i64"]],
        vec!["rt_acr_tcp_close", vec!["val"], vec!["val"]],
        vec!["rt_acr_parse_ipv6", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_fmt_ipv4", vec!["i64"], vec!["val"]],
        vec!["rt_acr_fmt_ipv6", vec!["i64"], vec!["val"]],
        vec!["rt_acr_tcp6_listen", vec!["val"], vec!["val"]],
        vec!["rt_acr_tcp6_listen_reuseport", vec!["val"], vec!["val"]],
        vec!["rt_acr_tcp6_connect", vec!["val", "val", "val"], vec!["val"]],
        vec!["rt_acr_udp_bind", vec!["val", "val"], vec!["val"]],
        vec!["rt_acr_udp_send_to", vec!["val", "val", "val", "val", "val"], vec!["val"]],
        vec!["rt_acr_udp_recv_from", vec!["val", "val", "val"], vec!["val"]],
        vec!["rt_acr_udp_recv_batch", vec!["val", "val", "val", "val"], vec!["val"]],
        vec!["rt_acr_udp_send_batch", vec!["val", "val", "val", "val", "val"], vec!["val"]],
        vec!["rt_acr_udp_set_gro", vec!["val", "val"], vec!["val"]],
        vec!["rt_acr_udp_send_gso", vec!["val", "val", "val", "val", "val", "val"], vec!["val"]],
        vec!["rt_acr_udp_gro_split", vec!["i64", "i64", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_udp_recv_gro", vec!["val", "val", "val"], vec!["val"]],
        vec!["rt_acr_udp_close", vec!["val"], vec!["val"]],
        vec!["rt_acr_node_backoff", vec!["i64"], None],
        vec!["rt_acr_node_lock_peer", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_node_wait_dl", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_node_xfer", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64", "i64"]],
        vec!["rt_acr_node_client_hs", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_node_dial", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_node_peer_get", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_node_drop_fd_locked", vec!["i64", "i64"], None],
        vec!["rt_acr_node_write_frame", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_node_send_remote", vec!["i64", "i64", "val"], vec!["val"]],
        vec!["rt_acr_node_send_mon_req", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_node_read_exact_dl", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_ctrl_write_exact", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_ctrl_alloc", None, vec!["i64"]],
        vec!["rt_acr_ctrl_free", vec!["i64"], None],
        vec!["rt_acr_ctrl_worker_entry", vec!["i64"], None],
        vec!["rt_acr_ctrl_ensure", None, None],
        vec!["rt_acr_ctrl_submit", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_node_send_down_async", vec!["i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_node_send_demon_async", vec!["i64", "i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_peer_watch_read_hdr", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_peer_watch_loop", vec!["i64"], None],
        vec!["rt_acr_node_read_hdr", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_node_conn_loop", vec!["i64"], None],
        vec!["rt_acr_node_accept_loop", vec!["i64"], None],
        vec!["rt_acr_node_listen", vec!["val", "val"], vec!["val"]],
        vec!["rt_acr_node_connect", vec!["val", "val", "val"], vec!["val"]]
    ]
}

/// Return the Phase 3 helpers' signatures for both native emitters.
// local
fn xa_acr_reactor_p3_sigs() -> Val {
    vec![
        vec!["rt_acr_p3_stat", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_p3_stat_retire", vec!["i64"], None],
        vec!["rt_acr_p3_stat_read", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_p3_probe", None, vec!["i64"]],
        vec!["rt_acr_p3_probe_requested", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_ring_setup", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_udp_recycle", vec!["i64", "i64"], None],
        vec!["rt_acr_udp_sqe", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_ring_dispose", vec!["i64"], None],
        vec!["rt_acr_udp_probe", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_udp_probe_fd", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_probe_cq", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_p3_discard_sq", vec!["i64"], None],
        vec!["rt_acr_p3_cancel", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_p3_cancel_writes", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_p3_retire", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_copy_msg", vec!["ptr", "ptr", "i64"], None],
        vec!["rt_acr_udp_reclaim", vec!["i64"], None],
        vec!["rt_acr_udp_pop", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_mshot_recv", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64", "i64"]],
        vec!["rt_acr_udp_spill_take", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_arm", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_mshot_one", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64", "i64"]]
    ]
}

/// Return the exact signature allowlist matching every (routine ...) in xa-acr-reactor-forms.
pub fn xa_acr_reactor_expected_sigs() -> Val {
    xa_acr_reactor_concat(vec![
        xa_acr_upb_expected_sigs(),
        xa_acr_reactor_core_sigs(),
        xa_acr_reactor_net_sigs(),
        xa_acr_reactor_p3_sigs()
    ])
}

/// Extend fn-lbl-map with first-class ACR non-blocking unix-*, and node-* builtin closure mappings.
pub fn xa_acr_reactor_bclo_fn_lbls(fn_lbl_map: Val) -> Val {
    let __th_1 = fn_lbl_map;
    let __th_2 = xa_sb_put("__acr_b_unix_listen", vec!["rt_acr_unix_listen", "rt_acr_clo_unix_listen", 1], __th_1);
    let __th_3 = xa_sb_put("__acr_b_unix_connect", vec!["rt_acr_unix_connect", "rt_acr_clo_unix_connect", 1], __th_2);
    let __th_4 = xa_sb_put("__acr_b_unix_accept", vec!["rt_acr_unix_accept", "rt_acr_clo_unix_accept", 1], __th_3);
    let __th_5 = xa_sb_put(
        "__acr_b_unix_read_line",
        vec!["rt_acr_unix_read_line", "rt_acr_clo_unix_read_line", 1],
        __th_4
    );
    let __th_6 = xa_sb_put(
        "__acr_b_unix_read_line_bounded",
        vec!["rt_acr_unix_read_line_bounded", "rt_acr_clo_unix_read_line_bounded", 3],
        __th_5
    );
    let __th_7 = xa_sb_put("__acr_b_unix_write", vec!["rt_acr_unix_write", "rt_acr_clo_unix_write", 2], __th_6);
    let __th_8 = xa_sb_put(
        "__acr_b_unix_write_bounded",
        vec!["rt_acr_unix_write_bounded", "rt_acr_clo_unix_write_bounded", 3],
        __th_7
    );
    let __th_9 = xa_sb_put("__acr_b_unix_close", vec!["rt_acr_unix_close", "rt_acr_clo_unix_close", 1], __th_8);
    let __th_10 = xa_sb_put("__acr_b_node_listen", vec!["rt_acr_node_listen", "rt_acr_clo_node_listen", 2], __th_9);
    xa_sb_put(
        "__acr_b_node_connect",
        vec!["rt_acr_node_connect", "rt_acr_clo_node_connect", 3],
        __th_10
    )
}

/// Construct the standalone reactor manifest for a target descriptor or name ("x86-64", "aarch64", a triple).
/// Raw Linux syscall stubs are emitted only for Linux-kernel targets; Apple gets the kqueue shims (zero svc).
pub fn xa_acr_reactor_manifest_for(target: Val) -> Val {
    let td = (if stringp(target) { xa_tgt_lookup(target) } else { target });
    let _chk = if td.is_none() {
        panic!("{}", concat("acr-reactor: unsupported target: ", target.to_string()))
    } else {
        true
    };
    let linux_k = xa_tgt_linux_kernel_p(td);
    let isa = xa_tgt_isa(td);
    let asm_ir = (if (!al_truthy(&(linux_k))) { None } else { (if (isa == "x86-64") { xa_acr_reactor_x64_asm_ir() } else { (if (isa == "aarch64") { xa_acr_reactor_a64_asm_ir() } else { panic!("{}", concat("acr-reactor: unsupported arch: ", target.to_string())) }) }) });
    xa_acr_mk_manifest(
        "xa_acr_reactor",
        xa_append_fast(xa_acr_reactor_forms(), xa_acr_reactor_apple_forms_for(td)),
        xa_append_fast(xa_acr_reactor_expected_sigs(), xa_acr_reactor_apple_sigs_for(td)),
        None,
        asm_ir,
        (if al_truthy(&(linux_k)) { xa_acr_reactor_asm_roots((isa == "x86-64")) } else { None }),
        xa_append_fast(xa_acr_reactor_data_ir(), xa_acr_uring_data_ir()),
        xa_append_fast(xa_acr_reactor_data_labels(), xa_acr_uring_data_labels()),
        xa_acr_reactor_reloc_targets()
    )
}

