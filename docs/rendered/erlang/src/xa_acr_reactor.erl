% [Alien pure view (erlang) | 36 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_acr_reactor_concat/1, xa_acr_reactor_data_ir/0, xa_acr_reactor_data_labels/0, xa_acr_uring_data_ir/0, xa_acr_uring_data_labels/0, xa_acr_uring_split_data/1, xa_acr_reactor_reloc_targets/0, xa_acr_reactor_x64_asm_ir/0, xa_acr_reactor_a64_asm_ir/0, xa_acr_android_blocked_stub_p/1, xa_acr_reactor_x64_asm_ir_android/0, xa_acr_reactor_a64_asm_ir_android/0, xa_acr_reactor_asm_roots/1, xa_acr_reactor_apple_expected_sigs/0, xa_acr_reactor_apple_forms_for/1, xa_acr_reactor_apple_sigs_for/1, xa_acr_reactor_forms/0, xa_acr_reactor_expected_sigs/0, xa_acr_reactor_bclo_fn_lbls/1, xa_acr_reactor_manifest_for/1]).

%% Tail-recursively reverse-prepend elements of rxs onto acc.
% local
xa_acr_reactor_rev_prepend(Rxs, Acc) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Acc;
        false -> xa_acr_reactor_rev_prepend(al_cdr(Rxs), al_cons(al_car(Rxs), Acc))
    end.

%% Tail-recursively fold a list of form groups into a single reversed accumulator.
% local
xa_acr_reactor_concat_rev(Groups, Acc) ->
    case (Groups =:= nil orelse Groups =:= []) of
        true -> Acc;
        false -> xa_acr_reactor_concat_rev(al_cdr(Groups), xa_acr_reactor_rev_prepend(al_car(Groups), Acc))
    end.

%% Flatten a list of Alien-S v2 form groups preserving declaration order.
xa_acr_reactor_concat(Groups) ->
    lists:reverse(xa_acr_reactor_concat_rev(Groups, nil)).

%% Append n cache lines (n * 8 zero quads) onto reversed static .data accumulator acc.
% local
xa_acr_reactor_zero_lines(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            xa_acr_reactor_zero_lines(
                (N - 1),
                xa_asm(
                    Acc,
                    quad_data(0),
                    quad_data(0),
                    quad_data(0),
                    quad_data(0),
                    quad_data(0),
                    quad_data(0),
                    quad_data(0),
                    quad_data(0)
                )
            )
    end.

%% Append the trailing reactor data globals (handle table, control queue, pins, UDP cache, shutdown state) onto acc.
% local
xa_acr_reactor_data_tail_ir(Acc) ->
    xa_asm(
        Acc,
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
    ).

%% Emit forward normalized static .data IR for reactor state, 8 unix-* closures, and 2 node closures.
xa_acr_reactor_data_ir() ->
    lists:reverse(begin
    _Th1 = xa_asm(
        nil,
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
    ),
    _Th2 = xa_acr_reactor_zero_lines(64, _Th1),
    _Th3 = xa_acr_reactor_data_tail_ir(_Th2),
    _Th4 = xa_rt_data_bclo("rt_acr_clo_unix_listen", "rt_acr_unix_listen", 1, _Th3),
    _Th5 = xa_rt_data_bclo("rt_acr_clo_unix_connect", "rt_acr_unix_connect", 1, _Th4),
    _Th6 = xa_rt_data_bclo("rt_acr_clo_unix_accept", "rt_acr_unix_accept", 1, _Th5),
    _Th7 = xa_rt_data_bclo("rt_acr_clo_unix_read_line", "rt_acr_unix_read_line", 1, _Th6),
    _Th8 = xa_rt_data_bclo("rt_acr_clo_unix_read_line_bounded", "rt_acr_unix_read_line_bounded", 3, _Th7),
    _Th9 = xa_rt_data_bclo("rt_acr_clo_unix_write", "rt_acr_unix_write", 2, _Th8),
    _Th10 = xa_rt_data_bclo("rt_acr_clo_unix_write_bounded", "rt_acr_unix_write_bounded", 3, _Th9),
    _Th11 = xa_rt_data_bclo("rt_acr_clo_unix_close", "rt_acr_unix_close", 1, _Th10),
    _Th12 = xa_rt_data_bclo("rt_acr_clo_node_listen", "rt_acr_node_listen", 2, _Th11),
    xa_rt_data_bclo("rt_acr_clo_node_connect", "rt_acr_node_connect", 3, _Th12)
end).

%% Return the exact list of static .data labels defined by xa-acr-reactor-data-ir.
xa_acr_reactor_data_labels() ->
    [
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
    ].

%% Append uring-only state after the existing runtime data to preserve hot epoll offsets.
xa_acr_uring_data_ir() ->
    xa_acr_upb_uring_data_ir().

%% Declare the trailing uring-only data for manifest validation.
xa_acr_uring_data_labels() ->
    [
        "acr_uring_eexist",
        "acr_uring_pbuf_on",
        "acr_uring_batch_on",
        "acr_uring_accept_ok",
        "acr_upb_stg_cap",
        "acr_upb_stg_miss",
        "acr_upb_stg_slots",
        "acr_uring_p3_ok",
        "acr_uring_p3_stats"
    ].

%% Drop the reversed tail rtail (instruction by instruction) from rev, or return nil on a mismatch.
% local
xa_acr_uring_drop_tail(Rev, Rtail) ->
    case (Rtail =:= nil orelse Rtail =:= []) of
        true -> Rev;
        false -> case ((is_list(Rev) andalso Rev =/= []) andalso (al_car(Rev) =:= al_car(Rtail))) of
            true -> xa_acr_uring_drop_tail(al_cdr(Rev), al_cdr(Rtail));
            false -> nil
        end
    end.

%% Split the uring-only suffix from the normalized manifest so emitters can place it
%% after user data without shifting any pre-existing .data symbol.
xa_acr_uring_split_data(Xs) ->
    TailIr = xa_norm_insts(xa_acr_uring_data_ir()),
    Head = xa_acr_uring_drop_tail(lists:reverse(Xs), lists:reverse(TailIr)),
    case (Head =:= nil orelse Head =:= []) of
        true -> error("acr-compile: missing uring data suffix");
        false -> [lists:reverse(Head) | al_cons([xa_op_id("align8")], TailIr)]
    end.

%% Return the exact quad-label relocation targets referenced by xa-acr-reactor-data-ir.
xa_acr_reactor_reloc_targets() ->
    [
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
    ].

%% Emit forward normalized x86-64 ASM IR for raw Linux epoll/eventfd2/getsockname/getpeername/sendmsg syscalls.
%% Linux x86-64 numbers: epoll_create1=291, epoll_ctl=233, epoll_pwait=281, eventfd2=290, getsockname=51, getpeername=52,
%% sendmsg=46, sendfile=40, splice=275, io_uring setup/enter/register=425/426/427, epoll_pwait2=441.
%% SysV 4th arg is rcx (reg 1); Linux syscall ABI expects 4th arg in r10 (reg 10), 5th in r8, 6th in r9.
xa_acr_reactor_x64_asm_ir() ->
    lists:reverse(xa_asm(
    nil,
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
)).

%% Emit forward AArch64 ASM IR for raw Linux epoll/eventfd2/getsockname/getpeername/sendmsg syscalls.
%% Linux AArch64 numbers: epoll_create1=20, epoll_ctl=21, epoll_pwait=22, eventfd2=19, getsockname=204, getpeername=205,
%% sendmsg=211, sendfile=71, splice=76, io_uring setup/enter/register=425/426/427, epoll_pwait2=441.
%% On AArch64 Linux syscall ABI, arguments 0..5 are already in x0..x5.
xa_acr_reactor_a64_asm_ir() ->
    [
        [lbl, "rt_acr_sys_epoll_create1"],
        [movz, 8, 20, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_epoll_ctl"],
        [movz, 8, 21, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_epoll_pwait"],
        [movz, 8, 22, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_eventfd2"],
        [movz, 8, 19, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_getsockname"],
        [movz, 8, 204, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_getpeername"],
        [movz, 8, 205, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_sendmsg"],
        [movz, 8, 211, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_recvmsg"],
        [movz, 8, 212, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_sendfile"],
        [movz, 8, 71, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_splice"],
        [movz, 8, 76, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_io_uring_setup"],
        [movz, 8, 425, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_io_uring_enter"],
        [movz, 8, 426, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_io_uring_register"],
        [movz, 8, 427, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_epoll_pwait2"],
        [movz, 8, 441, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_recvmmsg"],
        [movz, 8, 243, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_sendmmsg"],
        [movz, 8, 269, 0],
        [svc, 0],
        [ret],
        [lbl, "rt_acr_sys_membarrier"],
        [movz, 8, 283, 0],
        [svc, 0],
        [ret]
    ].

%% True for the raw syscall stubs Android app seccomp policy kills with SIGSYS (io_uring setup/enter/register on every
%% release, epoll_pwait2 before Android 15, membarrier on older policies); Android objects return -ENOSYS instead.
xa_acr_android_blocked_stub_p(Lbl) ->
    ((Lbl =:= "rt_acr_sys_io_uring_setup") orelse
        (Lbl =:= "rt_acr_sys_io_uring_enter") orelse
        (Lbl =:= "rt_acr_sys_io_uring_register") orelse
        (Lbl =:= "rt_acr_sys_epoll_pwait2") orelse
        (Lbl =:= "rt_acr_sys_membarrier")).

%% Drop normalized x86-64 IR up to and including the next ret (op 21).
% local
xa_acr_x64_drop_to_ret(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Ir)) =:= 21) of
            true -> al_cdr(Ir);
            false -> xa_acr_x64_drop_to_ret(al_cdr(Ir))
        end
    end.

%% Rewrite Android-blocked x86-64 stubs in normalized IR to `mov rax, -38; ret` (zero blocked syscall instructions).
% local
xa_acr_x64_android_stub_loop(Ir, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(al_car(Ir)) =:= 0) andalso
            al_truthy(xa_acr_android_blocked_stub_p(al_nth(1, al_car(Ir))))) of
            true -> xa_acr_x64_android_stub_loop(
                xa_acr_x64_drop_to_ret(al_cdr(Ir)),
                [[21] | [[4, 0, -38] | al_cons(al_car(Ir), Acc)]]
            );
            false -> xa_acr_x64_android_stub_loop(al_cdr(Ir), al_cons(al_car(Ir), Acc))
        end
    end.

%% x86-64 reactor syscall stubs for x86-64 Android: io_uring and epoll_pwait2 return -ENOSYS without a syscall.
xa_acr_reactor_x64_asm_ir_android() ->
    xa_acr_x64_android_stub_loop(xa_acr_reactor_x64_asm_ir(), nil).

%% Drop AArch64 ASM IR up to and including the next (ret).
% local
xa_acr_a64_drop_to_ret(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_car(Ir) =:= [ret]) of
            true -> al_cdr(Ir);
            false -> xa_acr_a64_drop_to_ret(al_cdr(Ir))
        end
    end.

%% Rewrite Android-blocked AArch64 stubs to `movn x0, #37; ret` (-ENOSYS, zero blocked svc instructions).
% local
xa_acr_a64_android_stub_loop(Ir, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(al_car(Ir)) =:= lbl) andalso
            al_truthy(xa_acr_android_blocked_stub_p(al_nth(1, al_car(Ir))))) of
            true -> xa_acr_a64_android_stub_loop(
                xa_acr_a64_drop_to_ret(al_cdr(Ir)),
                [[ret] | [[movn, 0, 37, 0] | al_cons(al_car(Ir), Acc)]]
            );
            false -> xa_acr_a64_android_stub_loop(al_cdr(Ir), al_cons(al_car(Ir), Acc))
        end
    end.

%% AArch64 reactor syscall stubs for aarch64-linux-android: io_uring and epoll_pwait2 return -ENOSYS without an svc.
xa_acr_reactor_a64_asm_ir_android() ->
    xa_acr_a64_android_stub_loop(xa_acr_reactor_a64_asm_ir(), nil).

%% Declare handwritten ASM root signatures; only Linux x86-64 supplies its own signal restorer.
xa_acr_reactor_asm_roots(X64P) ->
    xa_append_fast(
        case al_truthy(X64P) of
            true -> [["rt_acr_signal_return", nil, nil]];
            false -> nil
        end,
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
    ).

%% Return static AIR (data ...) forms for reactor empty string, localhost, and fatal error message.
% local
xa_acr_reactor_data_forms() ->
    [
        [data, "acr_d_reactor_empty", "string", ""],
        [data, "acr_d_reactor_localhost", "raw", "localhost"],
        [data, "acr_d_tcp_peer_mapped", "raw", "::ffff:"],
        [data, "acr_d_msg_reactor_init_err", "string", "ACR epoll reactor initialization error\n"],
        [data, "acr_d_env_reactors", "raw", "ALIEN_ACR_REACTORS="],
        [data, "acr_d_env_rspin", "raw", "ALIEN_ACR_REACTOR_SPIN="],
        [data, "acr_d_env_uring", "raw", "ALIEN_ACR_IO_URING="],
        [data, "acr_d_env_uring_defer", "raw", "ALIEN_ACR_IO_URING_DEFER="],
        [data, "acr_d_env_uring_test_gen", "raw", "ALIEN_ACR_TEST_URING_GEN="],
        [data, "acr_d_env_uring_test_fail", "raw", "ALIEN_ACR_TEST_URING_FAIL_AFTER="],
        [data, "acr_d_r_env_workers", "raw", "ALIEN_ACR_WORKERS="]
    ].

%% Emit kevent packing, filter application, fd arming, deletion, wakes and the epoll create/ctl shims.
% local
xa_acr_reactor_apple_kqueue_routines() ->
    [
        [
            routine,
            "rt_acr_kqueue_pack_ev",
            [[kev_ptr, i64], [ident, i64], [filter, i64], [flags, i64], [fflags, i64], [udata, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[kp, ptr, ['i64->ptr', kev_ptr]]],
                [store, i64, kp, 0, ident],
                [store, i16, kp, 8, [trunc, i16, filter]],
                [store, i16, kp, 10, [trunc, i16, flags]],
                [store, i32, kp, 12, [trunc, i32, fflags]],
                [store, i64, kp, 16, 0],
                [store, i64, kp, 24, udata]
            ]
        ],
        [
            routine,
            "rt_acr_kqueue_apply",
            [[kq, i64], [kevs, i64], [nch, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[ts, i64, ['ptr->i64', [alloca, 16]]], [rc, i64, 0], [i, i64, 0]],
                [store, i64, ['i64->ptr', ts], 0, 0],
                [store, i64, ['i64->ptr', ts], 8, 0],
                [
                    while,
                    ['==', 1, 1],
                    ['set!', rc, [sext, i64, [trunc, i32, ['call-ext-raw', "kevent", 0, kq, kevs, nch, kevs, nch, ts]]]],
                    ['if', ['>=', rc, 0], [break]],
                    ['let', [[e, i64, [call, "rt_pal_neg_errno"]]], ['if', ['!=', e, -4], [ret, e]]]
                ],
                [
                    while,
                    ['<', i, rc],
                    [
                        'let*',
                        [
                            [kp, i64, ['+', kevs, [shl, i, 5]]],
                            [kfl, i64, ['and', [zext, i64, [load, i16, ['i64->ptr', kp], 10]], 65535]],
                            [err, i64, [load, i64, ['i64->ptr', kp], 16]]
                        ],
                        [
                            'if',
                            ['and', ['!=', ['and', kfl, 16384], 0], ['and', ['!=', err, 0], ['!=', err, 2]]],
                            [ret, ['-', 0, [call, "rt_pal_map_os_errno", err]]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_arm_fd",
            [[kq, i64], [fd, i64], [mask, i64], [udata, i64], [persist, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[kevs, i64, ['ptr->i64', [alloca, 128]]], [rfl, i64, 66], [wfl, i64, 66]],
                [
                    'if',
                    ['!=', persist, 0],
                    [progn, ['set!', rfl, 97], ['set!', wfl, 97]],
                    [
                        progn,
                        ['if', ['!=', ['and', mask, 1], 0], ['set!', rfl, 81]],
                        ['if', ['!=', ['and', mask, 4], 0], ['set!', wfl, 81]]
                    ]
                ],
                ['call-void', "rt_acr_kqueue_pack_ev", kevs, fd, -1, 66, 0, 0],
                ['call-void', "rt_acr_kqueue_pack_ev", ['+', kevs, 32], fd, -2, 66, 0, 0],
                ['call-void', "rt_acr_kqueue_pack_ev", ['+', kevs, 64], fd, -1, rfl, 0, udata],
                ['call-void', "rt_acr_kqueue_pack_ev", ['+', kevs, 96], fd, -2, wfl, 0, udata],
                [ret, [call, "rt_acr_kqueue_apply", kq, kevs, 4]]
            ]
        ],
        [
            routine,
            "rt_acr_kqueue_del_fd",
            [[kq, i64], [fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[kevs, i64, ['ptr->i64', [alloca, 64]]]],
                ['call-void', "rt_acr_kqueue_pack_ev", kevs, fd, -1, 66, 0, 0],
                ['call-void', "rt_acr_kqueue_pack_ev", ['+', kevs, 32], fd, -2, 66, 0, 0],
                ['call-void', "rt_acr_kqueue_apply", kq, kevs, 2],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_kqueue_wake",
            [[kq, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[kev, i64, ['ptr->i64', [alloca, 32]]]],
                ['call-void', "rt_acr_kqueue_pack_ev", kev, 1, -10, 0, 16777216, 0],
                [
                    while,
                    ['<', [sext, i64, [trunc, i32, ['call-ext-raw', "kevent", 0, kq, kev, 1, 0, 0, 0]]], 0],
                    ['if', ['!=', [call, "rt_pal_neg_errno"], -4], [break]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_sys_epoll_create1",
            [[flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[kq, i64, -1], [kev, i64, ['ptr->i64', [alloca, 32]]]],
                [
                    while,
                    ['==', 1, 1],
                    ['set!', kq, [sext, i64, [trunc, i32, ['call-ext-raw', "kqueue", 0]]]],
                    ['if', ['>=', kq, 0], [break]],
                    ['let', [[e, i64, [call, "rt_pal_neg_errno"]]], ['if', ['!=', e, -4], [ret, e]]]
                ],
                ['call-void', "rt_pal_fcntl_cloexec", kq],
                ['call-void', "rt_acr_kqueue_pack_ev", kev, 1, -10, 33, 0, 0],
                [
                    while,
                    ['<', [sext, i64, [trunc, i32, ['call-ext-raw', "kevent", 0, kq, kev, 1, 0, 0, 0]]], 0],
                    [
                        'let',
                        [[e, i64, [call, "rt_pal_neg_errno"]]],
                        ['if', ['!=', e, -4], [progn, ['sys-void', close, kq], [ret, e]]]
                    ]
                ],
                [ret, kq]
            ]
        ],
        [
            routine,
            "rt_acr_sys_epoll_ctl",
            [[kq, i64], [op, i64], [fd, i64], [ev, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', op, 2], [tailcall, "rt_acr_kqueue_del_fd", kq, fd]],
            [
                'let*',
                [
                    [em, i64, ['and', [zext, i64, [load, i32, ['i64->ptr', ev], 0]], 4294967295]],
                    [dat, i64, [load, i64, ['i64->ptr', ['+', ev, ['if', ['==', ['arch-id'], 0], 4, 8]]], 0]]
                ],
                [
                    tailcall,
                    "rt_acr_reactor_arm_fd",
                    kq,
                    fd,
                    em,
                    dat,
                    ['if', ['!=', ['and', em, 2147483648], 0], 1, 0]
                ]
            ]
        ]
    ].

%% Emit the epoll wait shims and the libSystem syscall bridges.
% local
xa_acr_reactor_apple_sys_routines() ->
    [
        [
            routine,
            "rt_acr_sys_epoll_pwait",
            [[kq, i64], [buf, i64], [maxev, i64], [tmo, i64], [sm, i64], [ssz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [ts, ptr, [alloca, 16]],
                    [one, ptr, [alloca, 32]],
                    [ts_i, i64, 0],
                    [nk, i64, [shr, maxev, 1]],
                    [kbuf, i64, buf],
                    [stride, i64, ['if', ['==', ['arch-id'], 0], 12, 16]],
                    [n, i64, 0],
                    [i, i64, 0],
                    [o, i64, 0]
                ],
                ['if', ['<', maxev, 1], [ret, -22]],
                [
                    'if',
                    ['>=', tmo, 0],
                    [
                        progn,
                        [store, i64, ts, 0, [sdiv, tmo, 1000]],
                        [store, i64, ts, 8, ['*', [srem, tmo, 1000], 1000000]],
                        ['set!', ts_i, ['ptr->i64', ts]]
                    ]
                ],
                ['if', ['<', nk, 1], [progn, ['set!', nk, 1], ['set!', kbuf, ['ptr->i64', one]]]],
                ['set!', n, [sext, i64, [trunc, i32, ['call-ext-raw', "kevent", 0, kq, 0, 0, kbuf, nk, ts_i]]]],
                ['if', ['<', n, 0], [tailcall, "rt_pal_neg_errno"]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let*',
                        [
                            [kp, i64, ['+', kbuf, [shl, i, 5]]],
                            [filt, i64, [sext, i64, [load, i16, ['i64->ptr', kp], 8]]],
                            [kfl, i64, ['and', [zext, i64, [load, i16, ['i64->ptr', kp], 10]], 65535]],
                            [kff, i64, [zext, i64, [load, i32, ['i64->ptr', kp], 12]]],
                            [ud, i64, [load, i64, ['i64->ptr', kp], 24]],
                            [rev, i64, 0]
                        ],
                        [
                            'if',
                            ['!=', filt, -10],
                            [
                                progn,
                                [
                                    'if',
                                    ['==', filt, -1],
                                    [progn, ['set!', rev, 1], ['if', ['!=', ['and', kfl, 32768], 0], ['set!', rev, ['or', rev, 16]]]]
                                ],
                                [
                                    'if',
                                    ['==', filt, -2],
                                    [
                                        progn,
                                        ['set!', rev, 4],
                                        ['if', ['and', ['!=', ['and', kfl, 32768], 0], ['!=', kff, 0]], ['set!', rev, ['or', rev, 8]]]
                                    ]
                                ],
                                ['if', ['!=', ['and', kfl, 16384], 0], ['set!', rev, ['or', rev, 8]]],
                                ['call-void', "rt_acr_reactor_pack_ev", ['+', buf, ['*', o, stride]], rev, ud],
                                ['set!', o, ['+', o, 1]]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, o]
            ]
        ],
        [
            routine,
            "rt_acr_sys_epoll_pwait2",
            [[kq, i64], [buf, i64], [maxev, i64], [ts, i64], [sm, i64], [ssz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_acr_sys_getsockname",
            [[fd, i64], [sa, i64], [alen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_pal_getsockname", fd, sa, alen]
        ],
        [
            routine,
            "rt_acr_sys_getpeername",
            [[fd, i64], [sa, i64], [alen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_pal_getpeername", fd, sa, alen]
        ],
        [
            routine,
            "rt_acr_sys_sendmsg",
            [[fd, i64], [mh, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_pal_sendmsg", fd, mh, flags]
        ],
        [
            routine,
            "rt_acr_sys_sendfile",
            [[fd, i64], [ffd, i64], [offp, i64], [count, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[lenp, ptr, [alloca, 8]], [off, i64, [load, i64, ['i64->ptr', offp], 0]]],
                [store, i64, lenp, 0, count],
                [
                    'let*',
                    [
                        [
                            rc,
                            i64,
                            [sext, i64, [trunc, i32, ['call-ext-raw', "sendfile", 0, ffd, fd, off, ['ptr->i64', lenp], 0, 0]]]
                        ],
                        [sent, i64, [load, i64, lenp, 0]]
                    ],
                    ['if', ['>', sent, 0], [progn, [store, i64, ['i64->ptr', offp], 0, ['+', off, sent]], [ret, sent]]],
                    ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_sys_splice",
            [[fi, i64], [oi, i64], [fo, i64], [oo, i64], [n, i64], [fl, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_acr_sys_io_uring_setup",
            [[entries, i64], [params, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_acr_sys_io_uring_enter",
            [[rfd, i64], [sub, i64], [minc, i64], [fl, i64], [sig, i64], [ssz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_acr_sys_io_uring_register",
            [[rfd, i64], [op, i64], [arg, i64], [nargs, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_acr_sys_recvmmsg",
            [[fd, i64], [mvec, i64], [vlen, i64], [fl, i64], [tmo, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_acr_sys_sendmmsg",
            [[fd, i64], [mvec, i64], [vlen, i64], [fl, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_acr_sys_recvmsg",
            [[fd, i64], [mh, i64], [fl, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_acr_sys_membarrier",
            [[cmd, i64], [fl, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ]
    ].

%% Return Alien-S v2 routines that replace the Linux epoll/eventfd/socket ASM stubs on Apple targets.
% local
xa_acr_reactor_apple_routines() ->
    xa_acr_reactor_concat([xa_acr_reactor_apple_kqueue_routines(), xa_acr_reactor_apple_sys_routines()]).

%% Return the signature allowlist for xa-acr-reactor-apple-routines (Apple manifests only).
xa_acr_reactor_apple_expected_sigs() ->
    [
        ["rt_acr_kqueue_pack_ev", ["i64", "i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_kqueue_apply", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_arm_fd", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_kqueue_del_fd", ["i64", "i64"], ["i64"]],
        ["rt_acr_kqueue_wake", ["i64"], nil],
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
    ].

%% Return the Apple-only reactor forms (kqueue shims) for target descriptor td, or nil for non-Apple targets.
xa_acr_reactor_apple_forms_for(Td) ->
    case ((is_list(Td) andalso Td =/= []) andalso al_truthy(xa_tgt_apple_p(Td))) of
        true -> xa_acr_reactor_apple_routines();
        false -> nil
    end.

%% Return the Apple-only reactor signatures for target descriptor td, or nil for non-Apple targets.
xa_acr_reactor_apple_sigs_for(Td) ->
    case ((is_list(Td) andalso Td =/= []) andalso al_truthy(xa_tgt_apple_p(Td))) of
        true -> xa_acr_reactor_apple_expected_sigs();
        false -> nil
    end.

%% Return the complete list of trusted Alien-S v2 forms for the ACR epoll reactor module.
xa_acr_reactor_forms() ->
    xa_acr_reactor_concat(
        [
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
        ]
    ).

%% Return the ring, reactor core and wait signature entries, in their xa-acr-reactor-forms order.
% local
xa_acr_reactor_core_sigs() ->
    [
        ["rt_acr_uring_probe_multi", nil, ["i64"]],
        ["rt_acr_uring_choose_mode", nil, ["i64"]],
        ["rt_acr_uring_probe_mode", ["i64"], ["i64"]],
        ["rt_acr_uring_enable_locked", ["i64"], ["i64"]],
        ["rt_acr_uring_enter", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_clear_queue", ["i64"], nil],
        ["rt_acr_uring_enqueue_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_stage_batch_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_submit_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_poll_submit_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_drain_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_close_sync", ["i64", "i64", "i64"], nil],
        ["rt_acr_uring_await_ack", ["i64", "i64", "i64"], nil],
        ["rt_acr_uring_local_p", ["i64"], ["i64"]],
        ["rt_acr_uring_kick", ["i64"], nil],
        ["rt_acr_reactor_evfd_drain", ["i64"], nil],
        ["rt_acr_uring_put_locked", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_pending", ["i64"], ["i64"]],
        ["rt_acr_uring_batch_limit", ["i64"], ["i64"]],
        ["rt_acr_uring_flush_locked", ["i64"], ["i64"]],
        ["rt_acr_uring_unwatch_locked", ["i64", "i64"], nil],
        ["rt_acr_uring_forget_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_cancel_token_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_watch_locked", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_refresh_locked", ["i64", "i64", "i64", "i64"], nil],
        ["rt_acr_uring_writer_left_locked", ["i64", "i64"], nil],
        ["rt_acr_uring_migrate_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_retire", ["i64"], nil],
        ["rt_acr_uring_harvest_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_bridge_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_cq_ready", ["i64"], ["i64"]],
        ["rt_acr_uring_needs_enter", ["i64"], ["i64"]],
        ["rt_acr_uring_wait", ["i64", "i64"], nil],
        ["rt_acr_uring_submit_wait", ["i64", "i64", "i64"], nil],
        ["rt_acr_uring_handoff_locked", ["i64"], ["i64"]],
        ["rt_acr_uring_batch_wait_locked", ["i64", "i64", "i64", "i64"], nil],
        ["rt_acr_uring_spin", ["i64", "i64"], nil],
        ["rt_acr_uring_repoll", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_peer_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_inline_poll", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_cache_edge_locked", ["i64", "i64", "i64"], nil],
        ["rt_acr_uring_open", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_init_shards", ["i64", "i64"], nil],
        ["rt_acr_uring_queue_locked", ["i64", "i64"], nil],
        ["rt_acr_uring_cancel_locked", ["i64", "i64", "i64"], nil],
        ["rt_acr_uring_cancel_slot", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_cancel_done", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_uring_sqe", ["i64", "i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_uring_find_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_uring_token_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_arm_rel_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_expire_locked", ["i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_reactor_dispatch_locked", ["i64", "i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_uring_stage_locked", ["i64", "i64", "i64", "i64", "i64"], ["i64", "i64", "i64"]],
        ["rt_acr_uring_fail", ["i64", "i64"], nil],
        ["rt_acr_uring_entry", ["i64"], nil],
        ["rt_acr_uring_shards", nil, ["i64"]],
        ["rt_acr_uring_test_stat", ["i64"], ["i64"]],
        ["rt_acr_reactor_shard_ptr", ["i64"], ["i64"]],
        ["rt_acr_reactor_default_shard", ["i64"], ["i64"]],
        ["rt_acr_reactor_timeout_ns", ["i64", "i64"], ["i64"]],
        ["rt_acr_reactor_epoll_wait", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_publish_wait", ["i64", "i64", "i64", "i64"], nil],
        ["rt_acr_reactor_fdsh_ptr", ["i64"], ["i64"]],
        ["rt_acr_reactor_lock_home", ["i64"], ["i64"]],
        ["rt_acr_reactor_claim_fallback", ["i64"], ["i64"]],
        ["rt_acr_reactor_rehome", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_lock_route", ["i64", "i64"], ["i64"]],
        ["rt_acr_reactor_pack_ev", ["i64", "i64", "i64"], nil],
        ["rt_acr_reactor_fdwt_ptr", ["i64"], ["i64"]],
        ["rt_acr_reactor_heap_place", ["i64", "i64", "i64", "i64"], nil],
        ["rt_acr_reactor_heap_up", ["i64", "i64", "i64", "i64"], nil],
        ["rt_acr_reactor_heap_down", ["i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_reactor_heap_push", ["i64", "i64"], ["i64"]],
        ["rt_acr_reactor_heap_remove", ["i64", "i64"], nil],
        ["rt_acr_reactor_epoll_repoll", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_arm_rel_idle", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_poll_shard_ex", ["i64", "i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_reactor_poll_shard", ["i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_reactor_steal_poll_peers", ["i64", "i64", "i64", "i64"], nil],
        ["rt_acr_reactor_peer_stalled", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_link_locked", ["i64", "i64"], nil],
        ["rt_acr_reactor_unlink_locked", ["i64", "i64"], nil],
        ["rt_acr_reactor_fd_iter", ["i64", "i64"], ["i64", "i64"]],
        ["rt_acr_reactor_rearm_or_del_locked", ["i64", "i64", "i64"], nil],
        ["rt_acr_reactor_fdst_ptr", ["i64"], ["i64"]],
        ["rt_acr_reactor_fd_et_locked", ["i64"], ["i64"]],
        ["rt_acr_reactor_wake_list", ["i64"], nil],
        ["rt_acr_reactor_lock_delete", ["i64"], ["i64"]],
        ["rt_acr_reactor_del_fd", ["i64", "i64"], nil],
        ["rt_acr_reactor_cancel_where", ["i64", "i64", "i64"], nil],
        ["rt_acr_reactor_cancel_key", ["i64"], nil],
        ["rt_acr_reactor_cancel_key_fd", ["i64", "i64"], nil],
        ["rt_acr_reactor_cancel_actor", ["i64"], nil],
        ["rt_acr_reactor_expire", ["i64", "i64"], ["i64"]],
        ["rt_acr_reactor_dispatch", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_reactor_entry", ["i64"], nil],
        ["rt_acr_reactor_ensure", nil, nil],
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
        ["rt_acr_signal_record", ["i64"], nil],
        ["rt_acr_signal_arm", nil, ["val"]],
        ["rt_acr_signal_take", nil, ["val"]],
        ["rt_acr_signal_wait", ["val"], ["val"]]
    ].

%% Return the Unix-domain, TCP, UDP and node signature entries, in their xa-acr-reactor-forms order.
% local
xa_acr_reactor_net_sigs() ->
    [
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
        ["rt_acr_tcp_fd_unpin_cur", nil, nil],
        ["rt_acr_tcp_fd_get", ["i64"], ["i64"]],
        ["rt_acr_tcp_fd_take", ["i64"], ["i64"]],
        ["rt_acr_tcp_fd_put_close", ["i64"], nil],
        ["rt_acr_tcp_fd_put", ["i64"], nil],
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
        ["rt_acr_tcp_rbuf", nil, ["i64"]],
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
        ["rt_acr_uring_probe", nil, ["i64"]],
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
        ["rt_acr_node_backoff", ["i64"], nil],
        ["rt_acr_node_lock_peer", ["i64", "i64"], ["i64"]],
        ["rt_acr_node_wait_dl", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_node_xfer", ["i64", "i64", "i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_node_client_hs", ["i64"], ["i64"]],
        ["rt_acr_node_dial", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_node_peer_get", ["i64"], ["i64"]],
        ["rt_acr_node_drop_fd_locked", ["i64", "i64"], nil],
        ["rt_acr_node_write_frame", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_node_send_remote", ["i64", "i64", "val"], ["val"]],
        ["rt_acr_node_send_mon_req", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_node_read_exact_dl", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_ctrl_write_exact", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_ctrl_alloc", nil, ["i64"]],
        ["rt_acr_ctrl_free", ["i64"], nil],
        ["rt_acr_ctrl_worker_entry", ["i64"], nil],
        ["rt_acr_ctrl_ensure", nil, nil],
        ["rt_acr_ctrl_submit", ["i64"], ["i64"]],
        ["rt_acr_node_send_down_async", ["i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_node_send_demon_async", ["i64", "i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_peer_watch_read_hdr", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_peer_watch_loop", ["i64"], nil],
        ["rt_acr_node_read_hdr", ["i64", "i64"], ["i64"]],
        ["rt_acr_node_conn_loop", ["i64"], nil],
        ["rt_acr_node_accept_loop", ["i64"], nil],
        ["rt_acr_node_listen", ["val", "val"], ["val"]],
        ["rt_acr_node_connect", ["val", "val", "val"], ["val"]]
    ].

%% Return the Phase 3 helpers' signatures for both native emitters.
% local
xa_acr_reactor_p3_sigs() ->
    [
        ["rt_acr_p3_stat", ["i64", "i64", "i64"], nil],
        ["rt_acr_p3_stat_retire", ["i64"], nil],
        ["rt_acr_p3_stat_read", ["i64"], ["i64"]],
        ["rt_acr_p3_probe", nil, ["i64"]],
        ["rt_acr_p3_probe_requested", ["i64", "i64"], ["i64"]],
        ["rt_acr_udp_ring_setup", ["i64"], ["i64"]],
        ["rt_acr_udp_recycle", ["i64", "i64"], nil],
        ["rt_acr_udp_sqe", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_ring_dispose", ["i64"], nil],
        ["rt_acr_udp_probe", ["i64"], ["i64"]],
        ["rt_acr_udp_probe_fd", ["i64", "i64"], ["i64"]],
        ["rt_acr_udp_probe_cq", ["i64", "i64"], ["i64"]],
        ["rt_acr_p3_discard_sq", ["i64"], nil],
        ["rt_acr_p3_cancel", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_p3_cancel_writes", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_p3_retire", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_copy_msg", ["ptr", "ptr", "i64"], nil],
        ["rt_acr_udp_reclaim", ["i64"], nil],
        ["rt_acr_udp_pop", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_mshot_recv", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_udp_spill_take", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_arm", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_mshot_one", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64", "i64"]]
    ].

%% Return the exact signature allowlist matching every (routine ...) in xa-acr-reactor-forms.
xa_acr_reactor_expected_sigs() ->
    xa_acr_reactor_concat(
        [
            xa_acr_upb_expected_sigs(),
            xa_acr_reactor_core_sigs(),
            xa_acr_reactor_net_sigs(),
            xa_acr_reactor_p3_sigs()
        ]
    ).

%% Extend fn-lbl-map with first-class ACR non-blocking unix-*, and node-* builtin closure mappings.
xa_acr_reactor_bclo_fn_lbls(FnLblMap) ->
    _Th1 = FnLblMap,
    _Th2 = xa_sb_put("__acr_b_unix_listen", ["rt_acr_unix_listen", "rt_acr_clo_unix_listen", 1], _Th1),
    _Th3 = xa_sb_put("__acr_b_unix_connect", ["rt_acr_unix_connect", "rt_acr_clo_unix_connect", 1], _Th2),
    _Th4 = xa_sb_put("__acr_b_unix_accept", ["rt_acr_unix_accept", "rt_acr_clo_unix_accept", 1], _Th3),
    _Th5 = xa_sb_put("__acr_b_unix_read_line", ["rt_acr_unix_read_line", "rt_acr_clo_unix_read_line", 1], _Th4),
    _Th6 = xa_sb_put(
        "__acr_b_unix_read_line_bounded",
        ["rt_acr_unix_read_line_bounded", "rt_acr_clo_unix_read_line_bounded", 3],
        _Th5
    ),
    _Th7 = xa_sb_put("__acr_b_unix_write", ["rt_acr_unix_write", "rt_acr_clo_unix_write", 2], _Th6),
    _Th8 = xa_sb_put(
        "__acr_b_unix_write_bounded",
        ["rt_acr_unix_write_bounded", "rt_acr_clo_unix_write_bounded", 3],
        _Th7
    ),
    _Th9 = xa_sb_put("__acr_b_unix_close", ["rt_acr_unix_close", "rt_acr_clo_unix_close", 1], _Th8),
    _Th10 = xa_sb_put("__acr_b_node_listen", ["rt_acr_node_listen", "rt_acr_clo_node_listen", 2], _Th9),
    xa_sb_put("__acr_b_node_connect", ["rt_acr_node_connect", "rt_acr_clo_node_connect", 3], _Th10).

%% Construct the standalone reactor manifest for a target descriptor or name ("x86-64", "aarch64", a triple).
%% Raw Linux syscall stubs are emitted only for Linux-kernel targets; Apple gets the kqueue shims (zero svc).
xa_acr_reactor_manifest_for(Target) ->
    Td = case is_list(Target) of
        true -> xa_tgt_lookup(Target);
        false -> Target
    end,
    _Chk = case (Td =:= nil orelse Td =:= []) of
        true -> error(("acr-reactor: unsupported target: " ++ al_str(Target)));
        false -> true
    end,
    LinuxK = xa_tgt_linux_kernel_p(Td),
    Isa = xa_tgt_isa(Td),
    AsmIr = case (not al_truthy(LinuxK)) of
        true -> nil;
        false -> case (Isa =:= "x86-64") of
            true -> xa_acr_reactor_x64_asm_ir();
            false -> case (Isa =:= "aarch64") of
                true -> xa_acr_reactor_a64_asm_ir();
                false -> error(("acr-reactor: unsupported arch: " ++ al_str(Target)))
            end
        end
    end,
    xa_acr_mk_manifest(
        "xa_acr_reactor",
        xa_append_fast(xa_acr_reactor_forms(), xa_acr_reactor_apple_forms_for(Td)),
        xa_append_fast(xa_acr_reactor_expected_sigs(), xa_acr_reactor_apple_sigs_for(Td)),
        nil,
        AsmIr,
        case al_truthy(LinuxK) of
            true -> xa_acr_reactor_asm_roots((Isa =:= "x86-64"));
            false -> nil
        end,
        xa_append_fast(xa_acr_reactor_data_ir(), xa_acr_uring_data_ir()),
        xa_append_fast(xa_acr_reactor_data_labels(), xa_acr_uring_data_labels()),
        xa_acr_reactor_reloc_targets()
    ).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

