// [Alien pure view (ts) | 36 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a: any, b: any): any { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}

/** Tail-recursively reverse-prepend elements of rxs onto acc. */
// local
function xaAcrReactorRevPrepend(rxs: unknown, acc: unknown): unknown {
  if ((rxs === null)) {
    return acc;
  } else {
    return xaAcrReactorRevPrepend(tail(rxs), cons(head(rxs), acc));
  }
}

/** Tail-recursively fold a list of form groups into a single reversed accumulator. */
// local
function xaAcrReactorConcatRev(groups: unknown, acc: unknown): unknown {
  if ((groups === null)) {
    return acc;
  } else {
    return xaAcrReactorConcatRev(tail(groups), xaAcrReactorRevPrepend(head(groups), acc));
  }
}

/** Flatten a list of Alien-S v2 form groups preserving declaration order. */
export function xaAcrReactorConcat(groups: unknown): unknown {
  return reverse(xaAcrReactorConcatRev(groups, null));
}

/** Append n cache lines (n * 8 zero quads) onto reversed static .data accumulator acc. */
// local
function xaAcrReactorZeroLines(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaAcrReactorZeroLines((n - 1n), xaAsm(
      acc,
      quadData(0n),
      quadData(0n),
      quadData(0n),
      quadData(0n),
      quadData(0n),
      quadData(0n),
      quadData(0n),
      quadData(0n)
    ));
  }
}

/** Append the trailing reactor data globals (handle table, control queue, pins, UDP cache, shutdown state) onto acc. */
// local
function xaAcrReactorDataTailIr(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("acr_tcp_fd_tbl"),
    quadData(0n),
    label("acr_tcp_fd_hi"),
    quadData(0n),
    label("acr_node_listen_claimed"),
    quadData(0n),
    label("acr_ctrl_inited"),
    quadData(0n),
    label("acr_ctrl_init_lock"),
    quadData(0n),
    label("acr_ctrl_q_lock"),
    quadData(0n),
    label("acr_ctrl_q_head"),
    quadData(0n),
    label("acr_ctrl_q_tail"),
    quadData(0n),
    label("acr_ctrl_q_futex"),
    quadData(0n),
    label("acr_ctrl_q_len"),
    quadData(0n),
    label("acr_ctrl_fl_lock"),
    quadData(0n),
    label("acr_ctrl_fl_head"),
    quadData(0n),
    label("acr_tcp_rbufs"),
    quadData(0n),
    label("acr_tcp_fd_pins"),
    quadData(0n),
    label("acr_tcp_fd_pins_raw"),
    quadData(0n),
    label("acr_udp_batch_cache"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_shutdown_pending"),
    quadData(0n),
    label("acr_shutdown_armed"),
    quadData(0n),
    label("acr_shutdown_lock"),
    quadData(0n)
  );
}

/** Emit forward normalized static .data IR for reactor state, 8 unix-* closures, and 2 node closures. */
export function xaAcrReactorDataIr(): unknown {
  return reverse(
    (() => {
      const __th_1 = xaAsm(
        null,
        align8(),
        label("acr_reactor_inited"),
        quadData(0n),
        label("acr_reactor_init_lock"),
        quadData(0n),
        label("acr_reactor_nshards"),
        quadData(0n),
        label("acr_reactor_shard_base"),
        quadData(0n),
        label("acr_reactor_fdst"),
        quadData(0n),
        label("acr_reactor_rspin"),
        quadData(0n),
        label("acr_reactor_k2n"),
        quadData(0n),
        label("acr_reactor_no_pwait2"),
        quadData(0n),
        label("acr_reactor_home_rr"),
        quadData(0n),
        label("acr_tcp_fd_lock"),
        quadData(0n),
        label("acr_tcp_fd_locks")
      );
      const __th_2 = xaAcrReactorZeroLines(64n, __th_1);
      const __th_3 = xaAcrReactorDataTailIr(__th_2);
      const __th_4 = xaRtDataBclo("rt_acr_clo_unix_listen", "rt_acr_unix_listen", 1n, __th_3);
      const __th_5 = xaRtDataBclo("rt_acr_clo_unix_connect", "rt_acr_unix_connect", 1n, __th_4);
      const __th_6 = xaRtDataBclo("rt_acr_clo_unix_accept", "rt_acr_unix_accept", 1n, __th_5);
      const __th_7 = xaRtDataBclo("rt_acr_clo_unix_read_line", "rt_acr_unix_read_line", 1n, __th_6);
      const __th_8 = xaRtDataBclo("rt_acr_clo_unix_read_line_bounded", "rt_acr_unix_read_line_bounded", 3n, __th_7);
      const __th_9 = xaRtDataBclo("rt_acr_clo_unix_write", "rt_acr_unix_write", 2n, __th_8);
      const __th_10 = xaRtDataBclo("rt_acr_clo_unix_write_bounded", "rt_acr_unix_write_bounded", 3n, __th_9);
      const __th_11 = xaRtDataBclo("rt_acr_clo_unix_close", "rt_acr_unix_close", 1n, __th_10);
      const __th_12 = xaRtDataBclo("rt_acr_clo_node_listen", "rt_acr_node_listen", 2n, __th_11);
      return xaRtDataBclo("rt_acr_clo_node_connect", "rt_acr_node_connect", 3n, __th_12);
    })()
  );
}

/** Return the exact list of static .data labels defined by xa-acr-reactor-data-ir. */
export function xaAcrReactorDataLabels(): unknown {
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
  ];
}

/** Append uring-only state after the existing runtime data to preserve hot epoll offsets. */
export function xaAcrUringDataIr(): unknown {
  return xaAcrUpbUringDataIr();
}

/** Declare the trailing uring-only data for manifest validation. */
export function xaAcrUringDataLabels(): unknown {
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
  ];
}

/** Drop the reversed tail rtail (instruction by instruction) from rev, or return nil on a mismatch. */
// local
function xaAcrUringDropTail(rev: unknown, rtail: unknown): unknown {
  if ((rtail === null)) {
    return rev;
  } else if ((pairp(rev) && al_equal(head(rev), head(rtail)))) {
    return xaAcrUringDropTail(tail(rev), tail(rtail));
  } else {
    return null;
  }
}

/**
 * Split the uring-only suffix from the normalized manifest so emitters can place it
 * after user data without shifting any pre-existing .data symbol.
 */
export function xaAcrUringSplitData(xs: unknown): unknown {
  const tailIr = xaNormInsts(xaAcrUringDataIr());
  const head_2 = xaAcrUringDropTail(reverse(xs), reverse(tailIr));
  if ((head_2 === null)) {
    throw new Error("acr-compile: missing uring data suffix");
  } else {
    return cons(reverse(head_2), cons([xaOpId("align8")], tailIr));
  }
}

/** Return the exact quad-label relocation targets referenced by xa-acr-reactor-data-ir. */
export function xaAcrReactorRelocTargets(): unknown {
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
  ];
}

/**
 * Emit forward normalized x86-64 ASM IR for raw Linux epoll/eventfd2/getsockname/getpeername/sendmsg syscalls.
 * Linux x86-64 numbers: epoll_create1=291, epoll_ctl=233, epoll_pwait=281, eventfd2=290, getsockname=51, getpeername=52,
 * sendmsg=46, sendfile=40, splice=275, io_uring setup/enter/register=425/426/427, epoll_pwait2=441.
 * SysV 4th arg is rcx (reg 1); Linux syscall ABI expects 4th arg in r10 (reg 10), 5th in r8, 6th in r9.
 */
export function xaAcrReactorX64AsmIr(): unknown {
  return reverse(
    xaAsm(
      null,
      label("rt_acr_signal_return"),
      movRi(0n, 15n),
      syscall(),
      label("rt_acr_signal_return_failed"),
      movRi(0n, 231n),
      movRi(7n, 127n),
      syscall(),
      jmp("rt_acr_signal_return_failed"),
      label("rt_acr_sys_epoll_create1"),
      movRi(0n, 291n),
      syscall(),
      ret(),
      label("rt_acr_sys_epoll_ctl"),
      movRr(10n, 1n),
      movRi(0n, 233n),
      syscall(),
      ret(),
      label("rt_acr_sys_epoll_pwait"),
      movRr(10n, 1n),
      movRi(0n, 281n),
      syscall(),
      ret(),
      label("rt_acr_sys_eventfd2"),
      movRi(0n, 290n),
      syscall(),
      ret(),
      label("rt_acr_sys_getsockname"),
      movRi(0n, 51n),
      syscall(),
      ret(),
      label("rt_acr_sys_getpeername"),
      movRi(0n, 52n),
      syscall(),
      ret(),
      label("rt_acr_sys_sendmsg"),
      movRi(0n, 46n),
      syscall(),
      ret(),
      label("rt_acr_sys_recvmsg"),
      movRi(0n, 47n),
      syscall(),
      ret(),
      label("rt_acr_sys_sendfile"),
      movRr(10n, 1n),
      movRi(0n, 40n),
      syscall(),
      ret(),
      label("rt_acr_sys_splice"),
      movRr(10n, 1n),
      movRi(0n, 275n),
      syscall(),
      ret(),
      label("rt_acr_sys_io_uring_setup"),
      movRi(0n, 425n),
      syscall(),
      ret(),
      label("rt_acr_sys_io_uring_enter"),
      movRr(10n, 1n),
      movRi(0n, 426n),
      syscall(),
      ret(),
      label("rt_acr_sys_io_uring_register"),
      movRr(10n, 1n),
      movRi(0n, 427n),
      syscall(),
      ret(),
      label("rt_acr_sys_epoll_pwait2"),
      movRr(10n, 1n),
      movRi(0n, 441n),
      syscall(),
      ret(),
      label("rt_acr_sys_recvmmsg"),
      movRr(10n, 1n),
      movRi(0n, 299n),
      syscall(),
      ret(),
      label("rt_acr_sys_sendmmsg"),
      movRr(10n, 1n),
      movRi(0n, 307n),
      syscall(),
      ret(),
      label("rt_acr_sys_membarrier"),
      movRi(0n, 324n),
      syscall(),
      ret()
    )
  );
}

/**
 * Emit forward AArch64 ASM IR for raw Linux epoll/eventfd2/getsockname/getpeername/sendmsg syscalls.
 * Linux AArch64 numbers: epoll_create1=20, epoll_ctl=21, epoll_pwait=22, eventfd2=19, getsockname=204, getpeername=205,
 * sendmsg=211, sendfile=71, splice=76, io_uring setup/enter/register=425/426/427, epoll_pwait2=441.
 * On AArch64 Linux syscall ABI, arguments 0..5 are already in x0..x5.
 */
export function xaAcrReactorA64AsmIr(): unknown {
  return [
    [sym("lbl"), "rt_acr_sys_epoll_create1"],
    [sym("movz"), 8n, 20n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_epoll_ctl"],
    [sym("movz"), 8n, 21n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_epoll_pwait"],
    [sym("movz"), 8n, 22n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_eventfd2"],
    [sym("movz"), 8n, 19n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_getsockname"],
    [sym("movz"), 8n, 204n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_getpeername"],
    [sym("movz"), 8n, 205n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_sendmsg"],
    [sym("movz"), 8n, 211n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_recvmsg"],
    [sym("movz"), 8n, 212n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_sendfile"],
    [sym("movz"), 8n, 71n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_splice"],
    [sym("movz"), 8n, 76n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_io_uring_setup"],
    [sym("movz"), 8n, 425n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_io_uring_enter"],
    [sym("movz"), 8n, 426n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_io_uring_register"],
    [sym("movz"), 8n, 427n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_epoll_pwait2"],
    [sym("movz"), 8n, 441n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_recvmmsg"],
    [sym("movz"), 8n, 243n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_sendmmsg"],
    [sym("movz"), 8n, 269n, 0n],
    [sym("svc"), 0n],
    [sym("ret")],
    [sym("lbl"), "rt_acr_sys_membarrier"],
    [sym("movz"), 8n, 283n, 0n],
    [sym("svc"), 0n],
    [sym("ret")]
  ];
}

/**
 * True for the raw syscall stubs Android app seccomp policy kills with SIGSYS (io_uring setup/enter/register on every
 * release, epoll_pwait2 before Android 15, membarrier on older policies); Android objects return -ENOSYS instead.
 */
export function xaAcrAndroidBlockedStubP(lbl: unknown): unknown {
  return (
    al_equal(lbl, "rt_acr_sys_io_uring_setup") ||
    (
      al_equal(lbl, "rt_acr_sys_io_uring_enter") ||
      (
        al_equal(lbl, "rt_acr_sys_io_uring_register") ||
        (al_equal(lbl, "rt_acr_sys_epoll_pwait2") || al_equal(lbl, "rt_acr_sys_membarrier"))
      )
    )
  );
}

/** Drop normalized x86-64 IR up to and including the next ret (op 21). */
// local
function xaAcrX64DropToRet(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((head(head(ir)) === 21n)) {
    return tail(ir);
  } else {
    return xaAcrX64DropToRet(tail(ir));
  }
}

/** Rewrite Android-blocked x86-64 stubs in normalized IR to `mov rax, -38; ret` (zero blocked syscall instructions). */
// local
function xaAcrX64AndroidStubLoop(ir: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else if (((head(head(ir)) === 0n) && al_truthy(xaAcrAndroidBlockedStubP(nth(1n, head(ir)))))) {
    return xaAcrX64AndroidStubLoop(xaAcrX64DropToRet(tail(ir)), cons([21n], cons([4n, 0n, -38n], cons(head(ir), acc))));
  } else {
    return xaAcrX64AndroidStubLoop(tail(ir), cons(head(ir), acc));
  }
}

/** x86-64 reactor syscall stubs for x86-64 Android: io_uring and epoll_pwait2 return -ENOSYS without a syscall. */
export function xaAcrReactorX64AsmIrAndroid(): unknown {
  return xaAcrX64AndroidStubLoop(xaAcrReactorX64AsmIr(), null);
}

/** Drop AArch64 ASM IR up to and including the next (ret). */
// local
function xaAcrA64DropToRet(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if (al_equal(head(ir), [sym("ret")])) {
    return tail(ir);
  } else {
    return xaAcrA64DropToRet(tail(ir));
  }
}

/** Rewrite Android-blocked AArch64 stubs to `movn x0, #37; ret` (-ENOSYS, zero blocked svc instructions). */
// local
function xaAcrA64AndroidStubLoop(ir: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else if ((al_eq(head(head(ir)), sym("lbl")) && al_truthy(xaAcrAndroidBlockedStubP(nth(1n, head(ir)))))) {
    return xaAcrA64AndroidStubLoop(xaAcrA64DropToRet(tail(ir)), cons([sym("ret")], cons([sym("movn"), 0n, 37n, 0n], cons(head(ir), acc))));
  } else {
    return xaAcrA64AndroidStubLoop(tail(ir), cons(head(ir), acc));
  }
}

/** AArch64 reactor syscall stubs for aarch64-linux-android: io_uring and epoll_pwait2 return -ENOSYS without an svc. */
export function xaAcrReactorA64AsmIrAndroid(): unknown {
  return xaAcrA64AndroidStubLoop(xaAcrReactorA64AsmIr(), null);
}

/** Declare handwritten ASM root signatures; only Linux x86-64 supplies its own signal restorer. */
export function xaAcrReactorAsmRoots(x64P: unknown): unknown {
  return xaAppendFast(
    (al_truthy(x64P) ? [["rt_acr_signal_return", null, null]] : null),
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
  );
}

/** Return static AIR (data ...) forms for reactor empty string, localhost, and fatal error message. */
// local
function xaAcrReactorDataForms(): unknown {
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
  ];
}

/** Emit kevent packing, filter application, fd arming, deletion, wakes and the epoll create/ctl shims. */
// local
function xaAcrReactorAppleKqueueRoutines(): unknown {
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
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("kp"), sym("ptr"), [sym("i64->ptr"), sym("kev_ptr")]]],
        [sym("store"), sym("i64"), sym("kp"), 0n, sym("ident")],
        [sym("store"), sym("i16"), sym("kp"), 8n, [sym("trunc"), sym("i16"), sym("filter")]],
        [sym("store"), sym("i16"), sym("kp"), 10n, [sym("trunc"), sym("i16"), sym("flags")]],
        [sym("store"), sym("i32"), sym("kp"), 12n, [sym("trunc"), sym("i32"), sym("fflags")]],
        [sym("store"), sym("i64"), sym("kp"), 16n, 0n],
        [sym("store"), sym("i64"), sym("kp"), 24n, sym("udata")]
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
          [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
          [sym("rc"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 0n],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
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
                  0n,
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
          [sym("if"), [sym(">="), sym("rc"), 0n], [sym("break")]],
          [
            sym("let"),
            [[sym("e"), sym("i64"), [sym("call"), "rt_pal_neg_errno"]]],
            [sym("if"), [sym("!="), sym("e"), -4n], [sym("ret"), sym("e")]]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("rc")],
          [
            sym("let*"),
            [
              [sym("kp"), sym("i64"), [sym("+"), sym("kevs"), [sym("shl"), sym("i"), 5n]]],
              [
                sym("kfl"),
                sym("i64"),
                [
                  sym("and"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("kp")], 10n]],
                  65535n
                ]
              ],
              [sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kp")], 16n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), [sym("and"), sym("kfl"), 16384n], 0n],
                [sym("and"), [sym("!="), sym("err"), 0n], [sym("!="), sym("err"), 2n]]
              ],
              [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("err")]]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), 0n]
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
          [sym("kevs"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]],
          [sym("rfl"), sym("i64"), 66n],
          [sym("wfl"), sym("i64"), 66n]
        ],
        [
          sym("if"),
          [sym("!="), sym("persist"), 0n],
          [sym("progn"), [sym("set!"), sym("rfl"), 97n], [sym("set!"), sym("wfl"), 97n]],
          [
            sym("progn"),
            [sym("if"), [sym("!="), [sym("and"), sym("mask"), 1n], 0n], [sym("set!"), sym("rfl"), 81n]],
            [sym("if"), [sym("!="), [sym("and"), sym("mask"), 4n], 0n], [sym("set!"), sym("wfl"), 81n]]
          ]
        ],
        [sym("call-void"), "rt_acr_kqueue_pack_ev", sym("kevs"), sym("fd"), -1n, 66n, 0n, 0n],
        [
          sym("call-void"),
          "rt_acr_kqueue_pack_ev",
          [sym("+"), sym("kevs"), 32n],
          sym("fd"),
          -2n,
          66n,
          0n,
          0n
        ],
        [
          sym("call-void"),
          "rt_acr_kqueue_pack_ev",
          [sym("+"), sym("kevs"), 64n],
          sym("fd"),
          -1n,
          sym("rfl"),
          0n,
          sym("udata")
        ],
        [
          sym("call-void"),
          "rt_acr_kqueue_pack_ev",
          [sym("+"), sym("kevs"), 96n],
          sym("fd"),
          -2n,
          sym("wfl"),
          0n,
          sym("udata")
        ],
        [sym("ret"), [sym("call"), "rt_acr_kqueue_apply", sym("kq"), sym("kevs"), 4n]]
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
        [[sym("kevs"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64n]]]],
        [sym("call-void"), "rt_acr_kqueue_pack_ev", sym("kevs"), sym("fd"), -1n, 66n, 0n, 0n],
        [
          sym("call-void"),
          "rt_acr_kqueue_pack_ev",
          [sym("+"), sym("kevs"), 32n],
          sym("fd"),
          -2n,
          66n,
          0n,
          0n
        ],
        [sym("call-void"), "rt_acr_kqueue_apply", sym("kq"), sym("kevs"), 2n],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_kqueue_wake",
      [[sym("kq"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("kev"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]]],
        [sym("call-void"), "rt_acr_kqueue_pack_ev", sym("kev"), 1n, -10n, 0n, 16777216n, 0n],
        [
          sym("while"),
          [
            sym("<"),
            [
              sym("sext"),
              sym("i64"),
              [
                sym("trunc"),
                sym("i32"),
                [sym("call-ext-raw"), "kevent", 0n, sym("kq"), sym("kev"), 1n, 0n, 0n, 0n]
              ]
            ],
            0n
          ],
          [sym("if"), [sym("!="), [sym("call"), "rt_pal_neg_errno"], -4n], [sym("break")]]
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
        [[sym("kq"), sym("i64"), -1n], [sym("kev"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("set!"),
            sym("kq"),
            [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "kqueue", 0n]]]
          ],
          [sym("if"), [sym(">="), sym("kq"), 0n], [sym("break")]],
          [
            sym("let"),
            [[sym("e"), sym("i64"), [sym("call"), "rt_pal_neg_errno"]]],
            [sym("if"), [sym("!="), sym("e"), -4n], [sym("ret"), sym("e")]]
          ]
        ],
        [sym("call-void"), "rt_pal_fcntl_cloexec", sym("kq")],
        [sym("call-void"), "rt_acr_kqueue_pack_ev", sym("kev"), 1n, -10n, 33n, 0n, 0n],
        [
          sym("while"),
          [
            sym("<"),
            [
              sym("sext"),
              sym("i64"),
              [
                sym("trunc"),
                sym("i32"),
                [sym("call-ext-raw"), "kevent", 0n, sym("kq"), sym("kev"), 1n, 0n, 0n, 0n]
              ]
            ],
            0n
          ],
          [
            sym("let"),
            [[sym("e"), sym("i64"), [sym("call"), "rt_pal_neg_errno"]]],
            [
              sym("if"),
              [sym("!="), sym("e"), -4n],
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
        [sym("=="), sym("op"), 2n],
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
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ev")], 0n]],
              4294967295n
            ]
          ],
          [
            sym("dat"),
            sym("i64"),
            [
              sym("load"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("ev"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 4n, 8n]]],
              0n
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
          [sym("if"), [sym("!="), [sym("and"), sym("em"), 2147483648n], 0n], 1n, 0n]
        ]
      ]
    ]
  ];
}

/** Emit the epoll wait shims and the libSystem syscall bridges. */
// local
function xaAcrReactorAppleSysRoutines(): unknown {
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
          [sym("ts"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("one"), sym("ptr"), [sym("alloca"), 32n]],
          [sym("ts_i"), sym("i64"), 0n],
          [sym("nk"), sym("i64"), [sym("shr"), sym("maxev"), 1n]],
          [sym("kbuf"), sym("i64"), sym("buf")],
          [sym("stride"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 12n, 16n]],
          [sym("n"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n],
          [sym("o"), sym("i64"), 0n]
        ],
        [sym("if"), [sym("<"), sym("maxev"), 1n], [sym("ret"), -22n]],
        [
          sym("if"),
          [sym(">="), sym("tmo"), 0n],
          [
            sym("progn"),
            [sym("store"), sym("i64"), sym("ts"), 0n, [sym("sdiv"), sym("tmo"), 1000n]],
            [sym("store"), sym("i64"), sym("ts"), 8n, [sym("*"), [sym("srem"), sym("tmo"), 1000n], 1000000n]],
            [sym("set!"), sym("ts_i"), [sym("ptr->i64"), sym("ts")]]
          ]
        ],
        [
          sym("if"),
          [sym("<"), sym("nk"), 1n],
          [
            sym("progn"),
            [sym("set!"), sym("nk"), 1n],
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
              [sym("call-ext-raw"), "kevent", 0n, sym("kq"), 0n, 0n, sym("kbuf"), sym("nk"), sym("ts_i")]
            ]
          ]
        ],
        [sym("if"), [sym("<"), sym("n"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let*"),
            [
              [sym("kp"), sym("i64"), [sym("+"), sym("kbuf"), [sym("shl"), sym("i"), 5n]]],
              [
                sym("filt"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("kp")], 8n]]
              ],
              [
                sym("kfl"),
                sym("i64"),
                [
                  sym("and"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("kp")], 10n]],
                  65535n
                ]
              ],
              [
                sym("kff"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kp")], 12n]]
              ],
              [sym("ud"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kp")], 24n]],
              [sym("rev"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("!="), sym("filt"), -10n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), sym("filt"), -1n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("rev"), 1n],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("kfl"), 32768n], 0n],
                      [sym("set!"), sym("rev"), [sym("or"), sym("rev"), 16n]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("filt"), -2n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("rev"), 4n],
                    [
                      sym("if"),
                      [sym("and"), [sym("!="), [sym("and"), sym("kfl"), 32768n], 0n], [sym("!="), sym("kff"), 0n]],
                      [sym("set!"), sym("rev"), [sym("or"), sym("rev"), 8n]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("kfl"), 16384n], 0n],
                  [sym("set!"), sym("rev"), [sym("or"), sym("rev"), 8n]]
                ],
                [
                  sym("call-void"),
                  "rt_acr_reactor_pack_ev",
                  [sym("+"), sym("buf"), [sym("*"), sym("o"), sym("stride")]],
                  sym("rev"),
                  sym("ud")
                ],
                [sym("set!"), sym("o"), [sym("+"), sym("o"), 1n]]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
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
      [sym("ret"), -38n]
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
          [sym("lenp"), sym("ptr"), [sym("alloca"), 8n]],
          [sym("off"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("offp")], 0n]]
        ],
        [sym("store"), sym("i64"), sym("lenp"), 0n, sym("count")],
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
                    0n,
                    sym("ffd"),
                    sym("fd"),
                    sym("off"),
                    [sym("ptr->i64"), sym("lenp")],
                    0n,
                    0n
                  ]
                ]
              ]
            ],
            [sym("sent"), sym("i64"), [sym("load"), sym("i64"), sym("lenp"), 0n]]
          ],
          [
            sym("if"),
            [sym(">"), sym("sent"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("offp")], 0n, [sym("+"), sym("off"), sym("sent")]],
              [sym("ret"), sym("sent")]
            ]
          ],
          [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
          [sym("ret"), 0n]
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
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_acr_sys_io_uring_setup",
      [[sym("entries"), sym("i64")], [sym("params"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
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
      [sym("ret"), -38n]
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
      [sym("ret"), -38n]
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
      [sym("ret"), -38n]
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
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_acr_sys_recvmsg",
      [[sym("fd"), sym("i64")], [sym("mh"), sym("i64")], [sym("fl"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_acr_sys_membarrier",
      [[sym("cmd"), sym("i64")], [sym("fl"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ]
  ];
}

/** Return Alien-S v2 routines that replace the Linux epoll/eventfd/socket ASM stubs on Apple targets. */
// local
function xaAcrReactorAppleRoutines(): unknown {
  return xaAcrReactorConcat([xaAcrReactorAppleKqueueRoutines(), xaAcrReactorAppleSysRoutines()]);
}

/** Return the signature allowlist for xa-acr-reactor-apple-routines (Apple manifests only). */
export function xaAcrReactorAppleExpectedSigs(): unknown {
  return [
    ["rt_acr_kqueue_pack_ev", ["i64", "i64", "i64", "i64", "i64", "i64"], null],
    ["rt_acr_kqueue_apply", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_reactor_arm_fd", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_kqueue_del_fd", ["i64", "i64"], ["i64"]],
    ["rt_acr_kqueue_wake", ["i64"], null],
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
  ];
}

/** Return the Apple-only reactor forms (kqueue shims) for target descriptor td, or nil for non-Apple targets. */
export function xaAcrReactorAppleFormsFor(td: unknown): unknown {
  if ((pairp(td) && al_truthy(xaTgtAppleP(td)))) {
    return xaAcrReactorAppleRoutines();
  } else {
    return null;
  }
}

/** Return the Apple-only reactor signatures for target descriptor td, or nil for non-Apple targets. */
export function xaAcrReactorAppleSigsFor(td: unknown): unknown {
  if ((pairp(td) && al_truthy(xaTgtAppleP(td)))) {
    return xaAcrReactorAppleExpectedSigs();
  } else {
    return null;
  }
}

/** Return the complete list of trusted Alien-S v2 forms for the ACR epoll reactor module. */
export function xaAcrReactorForms(): unknown {
  return xaAcrReactorConcat([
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
    xaAcrUpbRoutines()
  ]);
}

/** Return the ring, reactor core and wait signature entries, in their xa-acr-reactor-forms order. */
// local
function xaAcrReactorCoreSigs(): unknown {
  return [
    ["rt_acr_uring_probe_multi", null, ["i64"]],
    ["rt_acr_uring_choose_mode", null, ["i64"]],
    ["rt_acr_uring_probe_mode", ["i64"], ["i64"]],
    ["rt_acr_uring_enable_locked", ["i64"], ["i64"]],
    ["rt_acr_uring_enter", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_uring_clear_queue", ["i64"], null],
    ["rt_acr_uring_enqueue_locked", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_uring_stage_batch_locked", ["i64", "i64"], ["i64"]],
    ["rt_acr_uring_submit_locked", ["i64", "i64"], ["i64"]],
    ["rt_acr_uring_poll_submit_locked", ["i64", "i64"], ["i64"]],
    ["rt_acr_uring_drain_locked", ["i64", "i64"], ["i64"]],
    ["rt_acr_uring_close_sync", ["i64", "i64", "i64"], null],
    ["rt_acr_uring_await_ack", ["i64", "i64", "i64"], null],
    ["rt_acr_uring_local_p", ["i64"], ["i64"]],
    ["rt_acr_uring_kick", ["i64"], null],
    ["rt_acr_reactor_evfd_drain", ["i64"], null],
    ["rt_acr_uring_put_locked", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_uring_pending", ["i64"], ["i64"]],
    ["rt_acr_uring_batch_limit", ["i64"], ["i64"]],
    ["rt_acr_uring_flush_locked", ["i64"], ["i64"]],
    ["rt_acr_uring_unwatch_locked", ["i64", "i64"], null],
    ["rt_acr_uring_forget_locked", ["i64", "i64"], ["i64"]],
    ["rt_acr_uring_cancel_token_locked", ["i64", "i64"], ["i64"]],
    ["rt_acr_uring_watch_locked", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_uring_refresh_locked", ["i64", "i64", "i64", "i64"], null],
    ["rt_acr_uring_writer_left_locked", ["i64", "i64"], null],
    ["rt_acr_uring_migrate_locked", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_uring_retire", ["i64"], null],
    ["rt_acr_uring_harvest_locked", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_uring_bridge_locked", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_uring_cq_ready", ["i64"], ["i64"]],
    ["rt_acr_uring_needs_enter", ["i64"], ["i64"]],
    ["rt_acr_uring_wait", ["i64", "i64"], null],
    ["rt_acr_uring_submit_wait", ["i64", "i64", "i64"], null],
    ["rt_acr_uring_handoff_locked", ["i64"], ["i64"]],
    ["rt_acr_uring_batch_wait_locked", ["i64", "i64", "i64", "i64"], null],
    ["rt_acr_uring_spin", ["i64", "i64"], null],
    ["rt_acr_uring_repoll", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_uring_peer_locked", ["i64", "i64"], ["i64"]],
    ["rt_acr_uring_inline_poll", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_reactor_cache_edge_locked", ["i64", "i64", "i64"], null],
    ["rt_acr_uring_open", ["i64", "i64"], ["i64"]],
    ["rt_acr_uring_init_shards", ["i64", "i64"], null],
    ["rt_acr_uring_queue_locked", ["i64", "i64"], null],
    ["rt_acr_uring_cancel_locked", ["i64", "i64", "i64"], null],
    ["rt_acr_uring_cancel_slot", ["i64", "i64"], ["i64"]],
    ["rt_acr_uring_cancel_done", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_uring_sqe", ["i64", "i64", "i64", "i64", "i64", "i64"], null],
    ["rt_acr_uring_find_locked", ["i64", "i64"], ["i64"]],
    ["rt_acr_uring_token_locked", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_reactor_arm_rel_locked", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_reactor_expire_locked", ["i64", "i64", "i64"], ["i64", "i64"]],
    ["rt_acr_reactor_dispatch_locked", ["i64", "i64", "i64", "i64"], ["i64", "i64"]],
    ["rt_acr_uring_stage_locked", ["i64", "i64", "i64", "i64", "i64"], ["i64", "i64", "i64"]],
    ["rt_acr_uring_fail", ["i64", "i64"], null],
    ["rt_acr_uring_entry", ["i64"], null],
    ["rt_acr_uring_shards", null, ["i64"]],
    ["rt_acr_uring_test_stat", ["i64"], ["i64"]],
    ["rt_acr_reactor_shard_ptr", ["i64"], ["i64"]],
    ["rt_acr_reactor_default_shard", ["i64"], ["i64"]],
    ["rt_acr_reactor_timeout_ns", ["i64", "i64"], ["i64"]],
    ["rt_acr_reactor_epoll_wait", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_reactor_publish_wait", ["i64", "i64", "i64", "i64"], null],
    ["rt_acr_reactor_fdsh_ptr", ["i64"], ["i64"]],
    ["rt_acr_reactor_lock_home", ["i64"], ["i64"]],
    ["rt_acr_reactor_claim_fallback", ["i64"], ["i64"]],
    ["rt_acr_reactor_rehome", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_reactor_lock_route", ["i64", "i64"], ["i64"]],
    ["rt_acr_reactor_pack_ev", ["i64", "i64", "i64"], null],
    ["rt_acr_reactor_fdwt_ptr", ["i64"], ["i64"]],
    ["rt_acr_reactor_heap_place", ["i64", "i64", "i64", "i64"], null],
    ["rt_acr_reactor_heap_up", ["i64", "i64", "i64", "i64"], null],
    ["rt_acr_reactor_heap_down", ["i64", "i64", "i64", "i64", "i64"], null],
    ["rt_acr_reactor_heap_push", ["i64", "i64"], ["i64"]],
    ["rt_acr_reactor_heap_remove", ["i64", "i64"], null],
    ["rt_acr_reactor_epoll_repoll", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_reactor_arm_rel_idle", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_reactor_poll_shard_ex", ["i64", "i64", "i64", "i64", "i64", "i64"], null],
    ["rt_acr_reactor_poll_shard", ["i64", "i64", "i64", "i64", "i64"], null],
    ["rt_acr_reactor_steal_poll_peers", ["i64", "i64", "i64", "i64"], null],
    ["rt_acr_reactor_peer_stalled", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_reactor_link_locked", ["i64", "i64"], null],
    ["rt_acr_reactor_unlink_locked", ["i64", "i64"], null],
    ["rt_acr_reactor_fd_iter", ["i64", "i64"], ["i64", "i64"]],
    ["rt_acr_reactor_rearm_or_del_locked", ["i64", "i64", "i64"], null],
    ["rt_acr_reactor_fdst_ptr", ["i64"], ["i64"]],
    ["rt_acr_reactor_fd_et_locked", ["i64"], ["i64"]],
    ["rt_acr_reactor_wake_list", ["i64"], null],
    ["rt_acr_reactor_lock_delete", ["i64"], ["i64"]],
    ["rt_acr_reactor_del_fd", ["i64", "i64"], null],
    ["rt_acr_reactor_cancel_where", ["i64", "i64", "i64"], null],
    ["rt_acr_reactor_cancel_key", ["i64"], null],
    ["rt_acr_reactor_cancel_key_fd", ["i64", "i64"], null],
    ["rt_acr_reactor_cancel_actor", ["i64"], null],
    ["rt_acr_reactor_expire", ["i64", "i64"], ["i64"]],
    ["rt_acr_reactor_dispatch", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_reactor_entry", ["i64"], null],
    ["rt_acr_reactor_ensure", null, null],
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
    ["rt_acr_signal_record", ["i64"], null],
    ["rt_acr_signal_arm", null, ["val"]],
    ["rt_acr_signal_take", null, ["val"]],
    ["rt_acr_signal_wait", ["val"], ["val"]]
  ];
}

/** Return the Unix-domain, TCP, UDP and node signature entries, in their xa-acr-reactor-forms order. */
// local
function xaAcrReactorNetSigs(): unknown {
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
    ["rt_acr_tcp_fd_unpin_cur", null, null],
    ["rt_acr_tcp_fd_get", ["i64"], ["i64"]],
    ["rt_acr_tcp_fd_take", ["i64"], ["i64"]],
    ["rt_acr_tcp_fd_put_close", ["i64"], null],
    ["rt_acr_tcp_fd_put", ["i64"], null],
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
    ["rt_acr_tcp_rbuf", null, ["i64"]],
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
    ["rt_acr_uring_probe", null, ["i64"]],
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
    ["rt_acr_node_backoff", ["i64"], null],
    ["rt_acr_node_lock_peer", ["i64", "i64"], ["i64"]],
    ["rt_acr_node_wait_dl", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_node_xfer", ["i64", "i64", "i64", "i64", "i64"], ["i64", "i64"]],
    ["rt_acr_node_client_hs", ["i64"], ["i64"]],
    ["rt_acr_node_dial", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_node_peer_get", ["i64"], ["i64"]],
    ["rt_acr_node_drop_fd_locked", ["i64", "i64"], null],
    ["rt_acr_node_write_frame", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_node_send_remote", ["i64", "i64", "val"], ["val"]],
    ["rt_acr_node_send_mon_req", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_node_read_exact_dl", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_ctrl_write_exact", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_ctrl_alloc", null, ["i64"]],
    ["rt_acr_ctrl_free", ["i64"], null],
    ["rt_acr_ctrl_worker_entry", ["i64"], null],
    ["rt_acr_ctrl_ensure", null, null],
    ["rt_acr_ctrl_submit", ["i64"], ["i64"]],
    ["rt_acr_node_send_down_async", ["i64", "i64", "i64", "i64", "i64"], null],
    ["rt_acr_node_send_demon_async", ["i64", "i64", "i64", "i64", "i64", "i64"], null],
    ["rt_acr_peer_watch_read_hdr", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_peer_watch_loop", ["i64"], null],
    ["rt_acr_node_read_hdr", ["i64", "i64"], ["i64"]],
    ["rt_acr_node_conn_loop", ["i64"], null],
    ["rt_acr_node_accept_loop", ["i64"], null],
    ["rt_acr_node_listen", ["val", "val"], ["val"]],
    ["rt_acr_node_connect", ["val", "val", "val"], ["val"]]
  ];
}

/** Return the Phase 3 helpers' signatures for both native emitters. */
// local
function xaAcrReactorP3Sigs(): unknown {
  return [
    ["rt_acr_p3_stat", ["i64", "i64", "i64"], null],
    ["rt_acr_p3_stat_retire", ["i64"], null],
    ["rt_acr_p3_stat_read", ["i64"], ["i64"]],
    ["rt_acr_p3_probe", null, ["i64"]],
    ["rt_acr_p3_probe_requested", ["i64", "i64"], ["i64"]],
    ["rt_acr_udp_ring_setup", ["i64"], ["i64"]],
    ["rt_acr_udp_recycle", ["i64", "i64"], null],
    ["rt_acr_udp_sqe", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_udp_ring_dispose", ["i64"], null],
    ["rt_acr_udp_probe", ["i64"], ["i64"]],
    ["rt_acr_udp_probe_fd", ["i64", "i64"], ["i64"]],
    ["rt_acr_udp_probe_cq", ["i64", "i64"], ["i64"]],
    ["rt_acr_p3_discard_sq", ["i64"], null],
    ["rt_acr_p3_cancel", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_p3_cancel_writes", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_p3_retire", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_udp_copy_msg", ["ptr", "ptr", "i64"], null],
    ["rt_acr_udp_reclaim", ["i64"], null],
    ["rt_acr_udp_pop", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_udp_mshot_recv", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64", "i64"]],
    ["rt_acr_udp_spill_take", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_udp_arm", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_udp_mshot_one", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64", "i64"]]
  ];
}

/** Return the exact signature allowlist matching every (routine ...) in xa-acr-reactor-forms. */
export function xaAcrReactorExpectedSigs(): unknown {
  return xaAcrReactorConcat([xaAcrUpbExpectedSigs(), xaAcrReactorCoreSigs(), xaAcrReactorNetSigs(), xaAcrReactorP3Sigs()]);
}

/** Extend fn-lbl-map with first-class ACR non-blocking unix-*, and node-* builtin closure mappings. */
export function xaAcrReactorBcloFnLbls(fnLblMap: unknown): unknown {
  const __th_1 = fnLblMap;
  const __th_2 = xaSbPut("__acr_b_unix_listen", ["rt_acr_unix_listen", "rt_acr_clo_unix_listen", 1n], __th_1);
  const __th_3 = xaSbPut("__acr_b_unix_connect", ["rt_acr_unix_connect", "rt_acr_clo_unix_connect", 1n], __th_2);
  const __th_4 = xaSbPut("__acr_b_unix_accept", ["rt_acr_unix_accept", "rt_acr_clo_unix_accept", 1n], __th_3);
  const __th_5 = xaSbPut(
    "__acr_b_unix_read_line",
    ["rt_acr_unix_read_line", "rt_acr_clo_unix_read_line", 1n],
    __th_4
  );
  const __th_6 = xaSbPut(
    "__acr_b_unix_read_line_bounded",
    ["rt_acr_unix_read_line_bounded", "rt_acr_clo_unix_read_line_bounded", 3n],
    __th_5
  );
  const __th_7 = xaSbPut("__acr_b_unix_write", ["rt_acr_unix_write", "rt_acr_clo_unix_write", 2n], __th_6);
  const __th_8 = xaSbPut(
    "__acr_b_unix_write_bounded",
    ["rt_acr_unix_write_bounded", "rt_acr_clo_unix_write_bounded", 3n],
    __th_7
  );
  const __th_9 = xaSbPut("__acr_b_unix_close", ["rt_acr_unix_close", "rt_acr_clo_unix_close", 1n], __th_8);
  const __th_10 = xaSbPut("__acr_b_node_listen", ["rt_acr_node_listen", "rt_acr_clo_node_listen", 2n], __th_9);
  return xaSbPut("__acr_b_node_connect", ["rt_acr_node_connect", "rt_acr_clo_node_connect", 3n], __th_10);
}

/**
 * Construct the standalone reactor manifest for a target descriptor or name ("x86-64", "aarch64", a triple).
 * Raw Linux syscall stubs are emitted only for Linux-kernel targets; Apple gets the kqueue shims (zero svc).
 */
export function xaAcrReactorManifestFor(target: unknown): unknown {
  const td = (stringp(target) ? xaTgtLookup(target) : target);
  const _chk = (
    (td === null)
      ? (() => { throw new Error(("acr-reactor: unsupported target: " + al_str(target))); })()
      : true
  );
  const linuxK = xaTgtLinuxKernelP(td);
  const isa = xaTgtIsa(td);
  const asmIr = ((!al_truthy(linuxK)) ? null : (al_equal(isa, "x86-64") ? xaAcrReactorX64AsmIr() : (al_equal(isa, "aarch64") ? xaAcrReactorA64AsmIr() : (() => { throw new Error(("acr-reactor: unsupported arch: " + al_str(target))); })())));
  return xaAcrMkManifest(
    "xa_acr_reactor",
    xaAppendFast(xaAcrReactorForms(), xaAcrReactorAppleFormsFor(td)),
    xaAppendFast(xaAcrReactorExpectedSigs(), xaAcrReactorAppleSigsFor(td)),
    null,
    asmIr,
    (al_truthy(linuxK) ? xaAcrReactorAsmRoots(al_equal(isa, "x86-64")) : null),
    xaAppendFast(xaAcrReactorDataIr(), xaAcrUringDataIr()),
    xaAppendFast(xaAcrReactorDataLabels(), xaAcrUringDataLabels()),
    xaAcrReactorRelocTargets()
  );
}

