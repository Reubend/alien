// [Alien pure view (ts) | 23 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Tail-recursively reverse-prepend elements of rxs onto acc. */
// local
function xaAcrDioRevPrepend(rxs: unknown, acc: unknown): unknown {
  if ((rxs === null)) {
    return acc;
  } else {
    return xaAcrDioRevPrepend(tail(rxs), cons(head(rxs), acc));
  }
}

/** Tail-recursively fold a list of form groups into a single reversed accumulator. */
// local
function xaAcrDioConcatRev(groups: unknown, acc: unknown): unknown {
  if ((groups === null)) {
    return acc;
  } else {
    return xaAcrDioConcatRev(tail(groups), xaAcrDioRevPrepend(head(groups), acc));
  }
}

/** Flatten a list of Alien-S v2 form groups preserving declaration order. */
// local
function xaAcrDioConcat(groups: unknown): unknown {
  return reverse(xaAcrDioConcatRev(groups, null));
}

/** Emit forward normalized .data IR for dirty I/O pool state and first-class builtin closures. */
export function xaAcrDioDataIr(): unknown {
  return reverse(
    (() => {
      const __th_1 = xaAsm(
        null,
        align8(),
        label("acr_dio_inited"),
        quadData(0n),
        label("acr_dio_init_lock"),
        quadData(0n),
        label("acr_dio_nworkers"),
        quadData(0n),
        label("acr_dio_q_lock"),
        quadData(0n),
        label("acr_dio_q_head"),
        quadData(0n),
        label("acr_dio_q_tail"),
        quadData(0n),
        label("acr_dio_q_futex"),
        quadData(0n),
        label("acr_dio_d_head"),
        quadData(0n),
        label("acr_dio_d_tail"),
        quadData(0n),
        label("acr_dio_d_backoff_head"),
        quadData(0n),
        label("acr_dio_d_backoff_tail"),
        quadData(0n),
        label("acr_dio_deferred"),
        quadData(0n),
        label("acr_dio_retry_owner"),
        quadData(0n),
        label("acr_dio_base"),
        quadData(0n),
        label("acr_dio_queued"),
        quadData(0n),
        label("acr_dio_running"),
        quadData(0n),
        label("acr_dio_slow"),
        quadData(0n),
        label("acr_dio_readers"),
        quadData(0n),
        label("acr_dio_stdin_mode"),
        quadData(0n),
        label("acr_dio_proc_refs"),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        quadData(0n),
        label("acr_dio_fast_inited"),
        quadData(0n),
        label("acr_dio_fast_init_lock"),
        quadData(0n),
        label("acr_dio_fast_nworkers"),
        quadData(0n),
        label("acr_dio_fast_q_lock"),
        quadData(0n),
        label("acr_dio_fast_q_head"),
        quadData(0n),
        label("acr_dio_fast_q_tail"),
        quadData(0n),
        label("acr_dio_fast_q_futex"),
        quadData(0n),
        label("acr_dio_fast_base"),
        quadData(0n),
        label("acr_dio_fast_queued"),
        quadData(0n),
        label("acr_dio_fast_running"),
        quadData(0n),
        label("acr_dio_fast_slow"),
        quadData(0n),
        label("acr_dio_fast_readers"),
        quadData(0n)
      );
      const __th_2 = xaRtDataBclo("rt_acr_clo_io_read_file", "rt_acr_io_read_file", 1n, __th_1);
      const __th_3 = xaRtDataBclo("rt_acr_clo_io_write_file", "rt_acr_io_write_file", 2n, __th_2);
      const __th_4 = xaRtDataBclo("rt_acr_clo_io_append_file", "rt_acr_io_append_file", 2n, __th_3);
      const __th_5 = xaRtDataBclo("rt_acr_clo_io_bytes_write_file", "rt_acr_io_bytes_write_file", 3n, __th_4);
      const __th_6 = xaRtDataBclo("rt_acr_clo_io_sys_stat", "rt_acr_io_sys_stat", 1n, __th_5);
      const __th_7 = xaRtDataBclo("rt_acr_clo_io_sys_mkdir", "rt_acr_io_sys_mkdir", 1n, __th_6);
      const __th_8 = xaRtDataBclo("rt_acr_clo_io_sys_rename", "rt_acr_io_sys_rename", 2n, __th_7);
      const __th_9 = xaRtDataBclo("rt_acr_clo_io_sys_unlink", "rt_acr_io_sys_unlink", 1n, __th_8);
      const __th_10 = xaRtDataBclo("rt_acr_clo_io_read_line", "rt_acr_io_read_line", 0n, __th_9);
      const __th_11 = xaRtDataBclo("rt_acr_clo_io_sys_exec", "rt_acr_io_sys_exec", 2n, __th_10);
      const __th_12 = xaRtDataBclo("rt_acr_clo_io_proc_spawn", "rt_acr_io_proc_spawn", 1n, __th_11);
      const __th_13 = xaRtDataBclo("rt_acr_clo_io_proc_write", "rt_acr_io_proc_write", 2n, __th_12);
      const __th_14 = xaRtDataBclo("rt_acr_clo_io_proc_read_line", "rt_acr_io_proc_read_line", 1n, __th_13);
      const __th_15 = xaRtDataBclo("rt_acr_clo_io_proc_wait", "rt_acr_io_proc_wait", 1n, __th_14);
      const __th_16 = xaRtDataBclo("rt_acr_clo_io_sys_lstat", "rt_acr_io_sys_lstat", 1n, __th_15);
      const __th_17 = xaRtDataBclo("rt_acr_clo_io_sys_readlink", "rt_acr_io_sys_readlink", 1n, __th_16);
      const __th_18 = xaRtDataBclo("rt_acr_clo_io_sys_getcwd", "rt_acr_io_sys_getcwd", 0n, __th_17);
      const __th_19 = xaRtDataBclo("rt_acr_clo_io_sys_readdir", "rt_acr_io_sys_readdir", 1n, __th_18);
      const __th_20 = xaRtDataBclo("rt_acr_clo_io_shm_ring_call", "rt_acr_io_shm_ring_call", 3n, __th_19);
      const __th_21 = xaRtDataBclo("rt_acr_clo_io_fd_flock", "rt_acr_io_fd_flock", 2n, __th_20);
      const __th_22 = xaRtDataBclo("rt_acr_clo_io_fd_fdatasync", "rt_acr_io_fd_fdatasync", 1n, __th_21);
      return xaRtDataBclo("rt_acr_clo_io_fd_fsync_dir", "rt_acr_io_fd_fsync_dir", 1n, __th_22);
    })()
  );
}

/** Return the exact list of static .data labels defined by xa-acr-dio-data-ir. */
export function xaAcrDioDataLabels(): unknown {
  return [
    "acr_dio_inited",
    "acr_dio_init_lock",
    "acr_dio_nworkers",
    "acr_dio_q_lock",
    "acr_dio_q_head",
    "acr_dio_q_tail",
    "acr_dio_q_futex",
    "acr_dio_d_head",
    "acr_dio_d_tail",
    "acr_dio_d_backoff_head",
    "acr_dio_d_backoff_tail",
    "acr_dio_deferred",
    "acr_dio_retry_owner",
    "acr_dio_base",
    "acr_dio_queued",
    "acr_dio_running",
    "acr_dio_slow",
    "acr_dio_readers",
    "acr_dio_stdin_mode",
    "acr_dio_proc_refs",
    "acr_dio_fast_inited",
    "acr_dio_fast_init_lock",
    "acr_dio_fast_nworkers",
    "acr_dio_fast_q_lock",
    "acr_dio_fast_q_head",
    "acr_dio_fast_q_tail",
    "acr_dio_fast_q_futex",
    "acr_dio_fast_base",
    "acr_dio_fast_queued",
    "acr_dio_fast_running",
    "acr_dio_fast_slow",
    "acr_dio_fast_readers",
    "rt_acr_clo_io_read_file",
    "rt_acr_clo_io_write_file",
    "rt_acr_clo_io_append_file",
    "rt_acr_clo_io_bytes_write_file",
    "rt_acr_clo_io_sys_stat",
    "rt_acr_clo_io_sys_mkdir",
    "rt_acr_clo_io_sys_rename",
    "rt_acr_clo_io_sys_unlink",
    "rt_acr_clo_io_read_line",
    "rt_acr_clo_io_sys_exec",
    "rt_acr_clo_io_proc_spawn",
    "rt_acr_clo_io_proc_write",
    "rt_acr_clo_io_proc_read_line",
    "rt_acr_clo_io_proc_wait",
    "rt_acr_clo_io_sys_lstat",
    "rt_acr_clo_io_sys_readlink",
    "rt_acr_clo_io_sys_getcwd",
    "rt_acr_clo_io_sys_readdir",
    "rt_acr_clo_io_shm_ring_call",
    "rt_acr_clo_io_fd_flock",
    "rt_acr_clo_io_fd_fdatasync",
    "rt_acr_clo_io_fd_fsync_dir"
  ];
}

/** Return the exact quad-label relocation targets referenced by xa-acr-dio-data-ir. */
export function xaAcrDioRelocTargets(): unknown {
  return [
    "rt_acr_io_read_file",
    "rt_acr_io_write_file",
    "rt_acr_io_append_file",
    "rt_acr_io_bytes_write_file",
    "rt_acr_io_sys_stat",
    "rt_acr_io_sys_mkdir",
    "rt_acr_io_sys_rename",
    "rt_acr_io_sys_unlink",
    "rt_acr_io_read_line",
    "rt_acr_io_sys_exec",
    "rt_acr_io_proc_spawn",
    "rt_acr_io_proc_write",
    "rt_acr_io_proc_read_line",
    "rt_acr_io_proc_wait",
    "rt_acr_io_sys_lstat",
    "rt_acr_io_sys_readlink",
    "rt_acr_io_sys_getcwd",
    "rt_acr_io_sys_readdir",
    "rt_acr_io_shm_ring_call",
    "rt_acr_io_fd_flock",
    "rt_acr_io_fd_fdatasync",
    "rt_acr_io_fd_fsync_dir"
  ];
}

/** Return static AIR (data ...) forms for dirty I/O env key, empty string, and errors. */
// local
function xaAcrDioDataForms(): unknown {
  return [
    [sym("data"), "acr_d_env_dirty_workers", "raw", "ALIEN_ACR_DIRTY_WORKERS="],
    [sym("data"), "acr_d_dio_empty", "string", ""],
    [sym("data"), "acr_d_dio_stdin_path", "raw", "/proc/self/fd/0"],
    [sym("data"), "acr_d_msg_dio_init_err", "string", "ACR dirty I/O pool initialization error\n"],
    [sym("data"), "acr_d_dio_usrbin", "string", "/usr/bin/"],
    [sym("data"), "acr_d_dio_bin", "string", "/bin/"],
    [sym("data"), "acr_d_dio_usrlocbin", "string", "/usr/local/bin/"],
    [sym("data"), "acr_d_dio_sexec_pre", "string", "sys-exec: cannot execute '"],
    [sym("data"), "acr_d_dio_pspawn_pre", "string", "proc-spawn: cannot execute '"],
    [
      sym("data"),
      "acr_d_dio_sexec_post",
      "string",
      "' (bare names resolve only in /usr/bin:/bin:/usr/local/bin; use ./x or an absolute path)"
    ],
    [sym("data"), "acr_d_dio_sexec_post2", "string", "'"],
    [sym("data"), "acr_d_dio_nl", "string", "\n"],
    [sym("data"), "acr_d_dio_rl_toolarge", "string", "read-line exceeded 16 MiB limit\n"],
    [sym("data"), "acr_d_dio_proc_handle", "string", "proc: invalid or closed handle\n"],
    [sym("data"), "acr_d_dio_proc_full", "string", "proc-spawn: process table full\n"],
    [sym("data"), "acr_d_dio_argv_big", "string", "sys-exec/proc-spawn: argv exceeds 1048576 entries\n"],
    [
      sym("data"),
      "acr_d_dio_argv_bytes",
      "string",
      "sys-exec/proc-spawn: argv exceeds 16777216 bytes\n"
    ]
  ];
}

/** Emit the actor-side read-file wrapper that parks the caller during blocking reads. */
// local
function xaAcrDioAbiRead(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_io_read_file",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 2n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("rstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [
          sym("let-mv"),
          [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
          [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16n], sym("plen"), sym("pstack")],
          [
            sym("if"),
            [sym("=="), sym("pbuf"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 1n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("pbuf")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, sym("rstack")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, sym("sb")],
          [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
          [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n], 7n],
            [
              sym("let"),
              [[sym("sfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]]],
              [
                sym("if"),
                [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("close"), sym("sfd")],
                  [sym("call-void"), "rt_w1s_io_err"],
                  [sym("ret"), [null]]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 21n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("sfd")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, sym("rstack")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, sym("sb")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
              [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n], 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [
              [sym("rbuf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]],
              [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n]],
              [sym("rcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("rlen"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_dio_free_buf", sym("rbuf"), sym("rcap")],
                [sym("ret"), [sym("data"), "acr_d_dio_empty"]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sb"), 2n],
              [
                sym("let*"),
                [
                  [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                  [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("rlen"), 24n], -8n]],
                  [
                    sym("used_sb"),
                    sym("i64"),
                    [
                      sym("-"),
                      [sym("hp-get")],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                    ]
                  ],
                  [
                    sym("mlft"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u>"), sym("used_sb"), sym("mlft")],
                    [sym("u>"), sym("totb"), [sym("-"), sym("mlft"), sym("used_sb")]]
                  ],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("rbuf"), sym("rcap")],
                    [sym("call-void"), "rt_w1s_fatal_sb_mem"],
                    [sym("ret"), [null]]
                  ]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("out"), sym("val"), [sym("call"), "rt_w1s_str_alloc_large", sym("rlen"), 0n]],
                [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]
              ],
              [sym("call-void"), "rt_acr_dio_memcpy", [sym("+"), sym("oo"), 16n], sym("rbuf"), sym("rlen")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("oo")], 8n, sym("rlen")],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                sym("rlen"),
                [sym("trunc"), sym("i8"), 0n]
              ],
              [sym("call-void"), "rt_acr_dio_free_buf", sym("rbuf"), sym("rcap")],
              [sym("ret"), sym("out")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the shared slow-lane handoff and the write/append wrappers. */
// local
function xaAcrDioAbiWrite(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_finish_write_handoff",
      [
        [sym("act"), sym("i64")],
        [sym("job"), sym("i64")],
        [sym("pbuf"), sym("i64")],
        [sym("dbuf"), sym("i64")],
        [sym("dlen"), sym("i64")],
        [sym("mflags"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("sfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]],
          [sym("soff"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n]],
          [sym("oflags"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 104n]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n],
            [
              sym("progn"),
              [sym("if"), [sym(">="), sym("sfd"), 0n], [sym("sys-void"), sym("close"), sym("sfd")]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
              [sym("ret")]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 22n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("sfd")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, [sym("+"), sym("dbuf"), sym("soff")]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, [sym("-"), sym("dlen"), sym("soff")]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, sym("mflags")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, -1n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 96n, sym("pbuf")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104n, sym("oflags")],
          [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
          [
            sym("let"),
            [[sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n]]],
            [sym("if"), [sym("!="), sym("err"), 8n], [sym("ret")]],
            [sym("set!"), sym("sfd"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]],
            [
              sym("set!"),
              sym("soff"),
              [sym("+"), sym("soff"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_io_write_file",
      [[sym("path"), sym("val")], [sym("content"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 4n],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("path")], 7n], 2n],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("content")], 7n], 2n],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
      ],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]],
          [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("content")], 2n]],
          [sym("clen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("dstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [
          sym("let-mv"),
          [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
          [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16n], sym("plen"), sym("pstack")],
          [
            sym("if"),
            [sym("=="), sym("pbuf"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [
            sym("let-mv"),
            [[sym("dbuf"), sym("i64")], [sym("dcap"), sym("i64")]],
            [sym("call"), "rt_acr_dio_detach_bytes", [sym("+"), sym("co"), 16n], sym("clen"), sym("dstack")],
            [
              sym("if"),
              [sym("=="), sym("dbuf"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                [sym("call-void"), "rt_w1s_io_err"],
                [sym("ret"), [null]]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 2n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("pbuf")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, sym("dbuf")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, sym("clen")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, sym("sb")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
            [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n], 7n],
              [
                sym("call-void"),
                "rt_acr_dio_finish_write_handoff",
                sym("act"),
                sym("job"),
                sym("pbuf"),
                sym("dbuf"),
                sym("clen"),
                420n
              ]
            ],
            [sym("call-void"), "rt_acr_dio_free_buf", sym("dbuf"), sym("dcap")],
            [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n], 0n],
              [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
            ],
            [sym("ret"), [sym("true")]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_io_append_file",
      [[sym("path"), sym("val")], [sym("content"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 4n],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("path")], 7n], 2n],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("content")], 7n], 2n],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
      ],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]],
          [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("content")], 2n]],
          [sym("clen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("dstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [
          sym("let-mv"),
          [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
          [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16n], sym("plen"), sym("pstack")],
          [
            sym("if"),
            [sym("=="), sym("pbuf"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [
            sym("let-mv"),
            [[sym("dbuf"), sym("i64")], [sym("dcap"), sym("i64")]],
            [sym("call"), "rt_acr_dio_detach_bytes", [sym("+"), sym("co"), 16n], sym("clen"), sym("dstack")],
            [
              sym("if"),
              [sym("=="), sym("dbuf"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                [sym("call-void"), "rt_w1s_io_err"],
                [sym("ret"), [null]]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 3n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("pbuf")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, sym("dbuf")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, sym("clen")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, sym("sb")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
            [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n], 7n],
              [
                sym("call-void"),
                "rt_acr_dio_finish_write_handoff",
                sym("act"),
                sym("job"),
                sym("pbuf"),
                sym("dbuf"),
                sym("clen"),
                420n
              ]
            ],
            [sym("call-void"), "rt_acr_dio_free_buf", sym("dbuf"), sym("dcap")],
            [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n], 0n],
              [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
            ],
            [sym("ret"), [sym("true")]]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the bytes-write-file wrapper, which preserves the requested file mode. */
// local
function xaAcrDioAbiBytesWrite(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_io_bytes_write_file",
      [[sym("data_v"), sym("val")], [sym("path"), sym("val")], [sym("mode"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_sb_chk_cap", 4n],
      [
        sym("let"),
        [
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("wp"), sym("i64"), [sym("val->i64"), sym("path")]],
          [sym("wd"), sym("i64"), [sym("val->i64"), sym("data_v")]],
          [sym("wm"), sym("i64"), [sym("val->i64"), sym("mode")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wp"), 7n], 2n],
            [sym("!="), [sym("and"), sym("wd"), 7n], 2n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wm"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("po"), sym("i64"), [sym("-"), sym("wp"), 2n]],
            [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("plen")],
            [
              sym("if"),
              [
                sym("=="),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("po"), 16n]], sym("i")]
                ],
                0n
              ],
              [sym("progn"), [sym("call-void"), "rt_err_nul"], [sym("ret"), [null]]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [
            sym("let*"),
            [
              [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
              [sym("do_"), sym("i64"), [sym("-"), sym("wd"), 2n]],
              [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("do_")], 8n]],
              [sym("m"), sym("i64"), [sym("and"), [sym("sar"), sym("wm"), 3n], 4095n]],
              [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
              [sym("dstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
              [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
            ],
            [
              sym("let-mv"),
              [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
              [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16n], sym("plen"), sym("pstack")],
              [
                sym("if"),
                [sym("=="), sym("pbuf"), 0n],
                [sym("progn"), [sym("call-void"), "rt_err_io"], [sym("ret"), [null]]]
              ],
              [
                sym("let-mv"),
                [[sym("dbuf"), sym("i64")], [sym("dcap"), sym("i64")]],
                [sym("call"), "rt_acr_dio_detach_bytes", [sym("+"), sym("do_"), 16n], sym("dlen"), sym("dstack")],
                [
                  sym("if"),
                  [sym("=="), sym("dbuf"), 0n],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                    [sym("call-void"), "rt_err_io"],
                    [sym("ret"), [null]]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 4n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("pbuf")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, sym("dbuf")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, sym("dlen")],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("job")],
                  48n,
                  [sym("or"), sym("m"), [sym("shl"), sym("sb"), 16n]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
                [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                [
                  sym("if"),
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n], 7n],
                  [
                    sym("call-void"),
                    "rt_acr_dio_finish_write_handoff",
                    sym("act"),
                    sym("job"),
                    sym("pbuf"),
                    sym("dbuf"),
                    sym("dlen"),
                    [sym("or"), sym("m"), 65536n]
                  ]
                ],
                [sym("call-void"), "rt_acr_dio_free_buf", sym("dbuf"), sym("dcap")],
                [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                [
                  sym("if"),
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n], 0n],
                  [sym("progn"), [sym("call-void"), "rt_err_io"], [sym("ret"), [null]]]
                ],
                [sym("ret"), [sym("true")]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the stat, mkdir, rename, and unlink wrappers. */
// local
function xaAcrDioAbiMetadata(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_io_sys_stat",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 2n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]],
          [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [
          sym("let-mv"),
          [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
          [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16n], sym("plen"), sym("pstack")],
          [
            sym("if"),
            [sym("=="), sym("pbuf"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 5n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("pbuf")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
          [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
          [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
          [
            sym("let"),
            [[sym("rc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]]],
            [
              sym("if"),
              [sym("<"), sym("rc"), 0n],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("rc"), -2n], [sym("=="), sym("rc"), -20n], [sym("=="), sym("rc"), -36n]],
                [sym("ret"), [null]],
                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n]],
                [sym("fsize"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n]],
                [sym("mtime"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 80n]],
                [
                  sym("dir_v"),
                  sym("val"),
                  [sym("if"), [sym("=="), [sym("and"), sym("mode"), 61440n], 16384n], [sym("true")], [null]]
                ],
                [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("dir_v"), [null]]],
                [
                  sym("l2"),
                  sym("val"),
                  [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("mode"), 3n]], sym("l1")]
                ],
                [sym("mt_v"), sym("val"), [sym("call"), "rt_i64_to_val", sym("mtime")]],
                [sym("l3"), sym("val"), [sym("call"), "rt_b_cons", sym("mt_v"), sym("l2")]],
                [sym("sz_v"), sym("val"), [sym("call"), "rt_i64_to_val", sym("fsize")]]
              ],
              [sym("tailcall"), "rt_b_cons", sym("sz_v"), sym("l3")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_io_sys_mkdir",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 4n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]],
          [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [
          sym("let-mv"),
          [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
          [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16n], sym("plen"), sym("pstack")],
          [sym("if"), [sym("=="), sym("pbuf"), 0n], [sym("ret"), [null]]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 6n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("pbuf")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
          [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
          [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
          [
            sym("let"),
            [[sym("rc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]]],
            [
              sym("ret"),
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("rc"), 0n], [sym("=="), sym("rc"), -17n]],
                [sym("true")],
                [null]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_io_sys_rename",
      [[sym("src"), sym("val")], [sym("dst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 4n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("src")],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("dst")],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("so"), sym("i64"), [sym("-"), [sym("val->i64"), sym("src")], 2n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8n]],
          [sym("do_"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 2n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("do_")], 8n]],
          [sym("sstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("dstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [
          sym("let-mv"),
          [[sym("sbuf"), sym("i64")], [sym("scap"), sym("i64")]],
          [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("so"), 16n], sym("slen"), sym("sstack")],
          [sym("if"), [sym("=="), sym("sbuf"), 0n], [sym("ret"), [null]]],
          [
            sym("let-mv"),
            [[sym("dbuf"), sym("i64")], [sym("dcap"), sym("i64")]],
            [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("do_"), 16n], sym("dlen"), sym("dstack")],
            [
              sym("if"),
              [sym("=="), sym("dbuf"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_dio_free_buf", sym("sbuf"), sym("scap")],
                [sym("ret"), [null]]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 7n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("sbuf")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, sym("dbuf")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
            [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
            [sym("call-void"), "rt_acr_dio_free_buf", sym("dbuf"), sym("dcap")],
            [sym("call-void"), "rt_acr_dio_free_buf", sym("sbuf"), sym("scap")],
            [
              sym("ret"),
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n], 0n],
                [sym("true")],
                [null]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_io_sys_unlink",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 4n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]],
          [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [
          sym("let-mv"),
          [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
          [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16n], sym("plen"), sym("pstack")],
          [sym("if"), [sym("=="), sym("pbuf"), 0n], [sym("ret"), [null]]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 8n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("pbuf")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
          [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
          [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
          [
            sym("ret"),
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n], 0n],
              [sym("true")],
              [null]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the lstat, readlink, and getcwd wrappers. */
// local
function xaAcrDioAbiPaths(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_io_sys_lstat",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 2n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]],
          [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [
          sym("let-mv"),
          [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
          [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16n], sym("plen"), sym("pstack")],
          [
            sym("if"),
            [sym("=="), sym("pbuf"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 10n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("pbuf")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
          [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
          [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
          [
            sym("let"),
            [[sym("rc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]]],
            [
              sym("if"),
              [sym("<"), sym("rc"), 0n],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("rc"), -2n], [sym("=="), sym("rc"), -20n], [sym("=="), sym("rc"), -36n]],
                [sym("ret"), [null]],
                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n]],
                [sym("fsize"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n]],
                [sym("mtime"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 80n]],
                [
                  sym("dir_v"),
                  sym("val"),
                  [sym("if"), [sym("=="), [sym("and"), sym("mode"), 61440n], 16384n], [sym("true")], [null]]
                ],
                [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("dir_v"), [null]]],
                [
                  sym("l2"),
                  sym("val"),
                  [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("mode"), 3n]], sym("l1")]
                ],
                [sym("mt_v"), sym("val"), [sym("call"), "rt_i64_to_val", sym("mtime")]],
                [sym("l3"), sym("val"), [sym("call"), "rt_b_cons", sym("mt_v"), sym("l2")]],
                [sym("sz_v"), sym("val"), [sym("call"), "rt_i64_to_val", sym("fsize")]]
              ],
              [sym("tailcall"), "rt_b_cons", sym("sz_v"), sym("l3")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_io_sys_readlink",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 2n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]],
          [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("ostack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [
          sym("let-mv"),
          [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
          [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16n], sym("plen"), sym("pstack")],
          [sym("if"), [sym("=="), sym("pbuf"), 0n], [sym("ret"), [null]]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 11n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("pbuf")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, sym("ostack")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
          [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
          [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
          [
            sym("let"),
            [[sym("rc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]]],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("rc"), 0n], [sym(">="), sym("rc"), 4096n]],
              [sym("ret"), [null]]
            ],
            [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("ostack"), sym("rc")]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_io_sys_getcwd",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 2n],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("ostack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 12n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("ostack")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
        [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("rc"), 2n],
              [
                sym("!="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ostack")], 0n]],
                47n
              ]
            ],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("ostack"), [sym("-"), sym("rc"), 1n]]]
        ]
      ]
    ]
  ];
}

/** Emit the readdir wrapper that unpacks names on the actor heap. */
// local
function xaAcrDioAbiDirectory(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_io_sys_readdir",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 2n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]],
          [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("ostack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [
          sym("let-mv"),
          [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
          [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16n], sym("plen"), sym("pstack")],
          [sym("if"), [sym("=="), sym("pbuf"), 0n], [sym("ret"), [null]]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 13n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("pbuf")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, sym("ostack")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
          [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
          [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
          [
            sym("let"),
            [
              [sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n]],
              [sym("rbuf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]],
              [sym("rused"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n]],
              [sym("rcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("err"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_dio_free_buf", sym("rbuf"), sym("rcap")],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let"),
              [[sym("acc"), sym("val"), [null]], [sym("off"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("off"), sym("rused")],
                [
                  sym("let"),
                  [[sym("nlen"), sym("i64"), 0n], [sym("np"), sym("i64"), [sym("+"), sym("rbuf"), sym("off")]]],
                  [
                    sym("while"),
                    [
                      sym("!="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("np")], sym("nlen")]],
                      0n
                    ],
                    [sym("set!"), sym("nlen"), [sym("+"), sym("nlen"), 1n]]
                  ],
                  [
                    sym("let"),
                    [[sym("s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("np"), sym("nlen")]]],
                    [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("s"), sym("acc")]]
                  ],
                  [sym("set!"), sym("off"), [sym("+"), [sym("+"), sym("off"), sym("nlen")], 1n]]
                ]
              ],
              [sym("call-void"), "rt_acr_dio_free_buf", sym("rbuf"), sym("rcap")],
              [sym("ret"), sym("acc")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit stdin read-line and the shared result conversion for subprocess pipes. */
// local
function xaAcrDioAbiReadLine(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_finish_read_line",
      [[sym("job"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n]],
          [sym("buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n]],
          [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n]],
          [sym("got"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 80n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("err"), 5n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("err"), 3n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_rl_toolarge"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("err"), 2n],
          [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), sym("err"), 0n],
          [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), sym("got"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_acr_dio_free_buf", sym("buf"), sym("cap")],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym(">"), sym("n"), 0n], [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]],
          [
            sym("let*"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [
                sym("used_sb"),
                sym("i64"),
                [
                  sym("-"),
                  [sym("hp-get")],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                ]
              ],
              [
                sym("mlft"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("u>"), sym("used_sb"), sym("mlft")],
                [
                  sym("u>"),
                  [sym("+"), sym("cap"), [sym("and"), [sym("+"), sym("n"), 24n], -8n]],
                  [sym("-"), sym("mlft"), sym("used_sb")]
                ]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_dio_free_buf", sym("buf"), sym("cap")],
                [sym("call-void"), "rt_sandbox_mem_err"],
                [sym("ret"), [null]]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("s"),
              sym("val"),
              [
                sym("if"),
                [sym("=="), sym("n"), 0n],
                [sym("data"), "acr_d_dio_empty"],
                [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("n")]
              ]
            ]
          ],
          [sym("call-void"), "rt_acr_dio_free_buf", sym("buf"), sym("cap")],
          [sym("ret"), sym("s")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_io_read_line",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 1n],
      [
        sym("if"),
        [
          sym("!="),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_rl_stdin_poison"]], 0n],
          0n
        ],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_rl_toolarge"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("sb_rem"), sym("i64"), [sym("call"), "rt_acr_dio_sb_rem"]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 14n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("sb_rem")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80n, 0n],
        [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
        [sym("ret"), [sym("call"), "rt_acr_dio_finish_read_line", sym("job")]]
      ]
    ]
  ];
}

/** Emit the sys-exec wrapper that marshals input and reconstructs the result. */
// local
function xaAcrDioAbiExec(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_io_sys_exec",
      [[sym("argv"), sym("val")], [sym("stdin_str"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 16n],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("stdin_str")], 7n], 2n],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("so"), sym("i64"), [sym("-"), [sym("val->i64"), sym("stdin_str")], 2n]],
          [sym("sin_len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8n]],
          [sym("sb_rem"), sym("i64"), [sym("call"), "rt_acr_dio_sb_rem"]],
          [sym("avstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("instack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [
          sym("let-mv"),
          [[sym("av_buf"), sym("i64")], [sym("av_cap"), sym("i64")]],
          [sym("call"), "rt_acr_dio_detach_argv", sym("argv"), sym("avstack")],
          [
            sym("if"),
            [sym("=="), sym("av_buf"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [
            sym("let-mv"),
            [[sym("in_buf"), sym("i64")], [sym("in_cap"), sym("i64")]],
            [sym("call"), "rt_acr_dio_detach_bytes", [sym("+"), sym("so"), 16n], sym("sin_len"), sym("instack")],
            [
              sym("if"),
              [sym("=="), sym("in_buf"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_dio_free_buf", sym("av_buf"), sym("av_cap")],
                [sym("call-void"), "rt_w1s_io_err"],
                [sym("ret"), [null]]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 15n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("av_buf")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, sym("in_buf")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, sym("sin_len")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, sym("sb_rem")],
            [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
            [sym("call-void"), "rt_acr_dio_free_buf", sym("in_buf"), sym("in_cap")],
            [sym("call-void"), "rt_acr_dio_free_buf", sym("av_buf"), sym("av_cap")],
            [
              sym("let"),
              [[sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n]]],
              [
                sym("if"),
                [sym("=="), sym("err"), 2n],
                [sym("progn"), [sym("call-void"), "rt_w1s_fatal_sb_mem"], [sym("ret"), [null]]]
              ],
              [
                sym("if"),
                [sym("!="), sym("err"), 0n],
                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
              ],
              [
                sym("let"),
                [
                  [sym("code"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]],
                  [sym("out_buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n]],
                  [sym("out_used"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n]],
                  [sym("out_cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 80n]],
                  [sym("err_buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 96n]],
                  [sym("err_used"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 104n]],
                  [sym("err_cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 112n]]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("u>"), sym("out_used"), 536870880n], [sym("u>"), sym("err_used"), 536870880n]],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("out_buf"), sym("out_cap")],
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("err_buf"), sym("err_cap")],
                    [sym("call-void"), "rt_prim_oob"],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                  [
                    sym("let*"),
                    [
                      [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                      [sym("need"), sym("i64"), [sym("+"), [sym("+"), sym("out_used"), sym("err_used")], 256n]],
                      [
                        sym("used_sb"),
                        sym("i64"),
                        [
                          sym("-"),
                          [sym("hp-get")],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                        ]
                      ],
                      [
                        sym("mlft"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
                      ]
                    ],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("u>"), sym("used_sb"), sym("mlft")],
                        [sym("u>"), sym("need"), [sym("-"), sym("mlft"), sym("used_sb")]]
                      ],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_dio_free_buf", sym("out_buf"), sym("out_cap")],
                        [sym("call-void"), "rt_acr_dio_free_buf", sym("err_buf"), sym("err_cap")],
                        [sym("call-void"), "rt_w1s_fatal_sb_mem"],
                        [sym("ret"), [null]]
                      ]
                    ]
                  ]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("out_s"),
                      sym("val"),
                      [
                        sym("if"),
                        [sym("=="), sym("out_used"), 0n],
                        [sym("data"), "acr_d_dio_empty"],
                        [sym("call"), "rt_w1s_str_from_buf", sym("out_buf"), sym("out_used")]
                      ]
                    ]
                  ],
                  [sym("call-void"), "rt_acr_dio_free_buf", sym("out_buf"), sym("out_cap")],
                  [
                    sym("let"),
                    [
                      [
                        sym("err_s"),
                        sym("val"),
                        [
                          sym("if"),
                          [sym("=="), sym("err_used"), 0n],
                          [sym("data"), "acr_d_dio_empty"],
                          [sym("call"), "rt_w1s_str_from_buf", sym("err_buf"), sym("err_used")]
                        ]
                      ]
                    ],
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("err_buf"), sym("err_cap")],
                    [
                      sym("let*"),
                      [
                        [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("err_s"), [null]]],
                        [sym("l2"), sym("val"), [sym("call"), "rt_b_cons", sym("out_s"), sym("l1")]]
                      ],
                      [sym("tailcall"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("code"), 3n]], sym("l2")]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the proc-spawn and proc-write wrappers. */
// local
function xaAcrDioAbiProcInput(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_io_proc_spawn",
      [[sym("argv"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 16n],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("avstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
        ],
        [
          sym("let-mv"),
          [[sym("av_buf"), sym("i64")], [sym("av_cap"), sym("i64")]],
          [sym("call"), "rt_acr_dio_detach_argv", sym("argv"), sym("avstack")],
          [
            sym("if"),
            [sym("=="), sym("av_buf"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 16n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("av_buf")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
          [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
          [sym("call-void"), "rt_acr_dio_free_buf", sym("av_buf"), sym("av_cap")],
          [
            sym("let"),
            [[sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n]]],
            [
              sym("if"),
              [sym("=="), sym("err"), 4n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_full"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("err"), 0n],
              [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
            ],
            [
              sym("ret"),
              [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n], 3n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_io_proc_write",
      [[sym("h"), sym("val")], [sym("data"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 16n],
      [
        sym("let"),
        [
          [sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]],
          [sym("dw"), sym("i64"), [sym("val->i64"), sym("data")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3n]]],
          [
            sym("if"),
            [sym("<"), sym("hi"), 64n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
              [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
            ],
            [
              sym("if"),
              [sym("=="), sym("dw"), 7n],
              [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 17n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("hi")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, -1n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
                [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                [
                  sym("let"),
                  [[sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n]]],
                  [
                    sym("if"),
                    [sym("=="), sym("err"), 5n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
                      [sym("ret"), [null]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("err"), 0n],
                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
                  ],
                  [sym("ret"), [sym("true")]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("dw"), 7n], 2n],
              [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
            ],
            [
              sym("let*"),
              [
                [sym("so"), sym("i64"), [sym("-"), sym("dw"), 2n]],
                [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8n]],
                [sym("dstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]]
              ],
              [
                sym("let-mv"),
                [[sym("dbuf"), sym("i64")], [sym("dcap"), sym("i64")]],
                [sym("call"), "rt_acr_dio_detach_bytes", [sym("+"), sym("so"), 16n], sym("slen"), sym("dstack")],
                [
                  sym("if"),
                  [sym("=="), sym("dbuf"), 0n],
                  [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 17n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("hi")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, sym("dbuf")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, sym("slen")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
                [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                [sym("call-void"), "rt_acr_dio_free_buf", sym("dbuf"), sym("dcap")],
                [
                  sym("let"),
                  [[sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n]]],
                  [
                    sym("if"),
                    [sym("=="), sym("err"), 5n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
                      [sym("ret"), [null]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("err"), 0n],
                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
                  ],
                  [sym("ret"), [sym("true")]]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the proc-read-line and proc-wait wrappers. */
// local
function xaAcrDioAbiProcOutput(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_io_proc_read_line",
      [[sym("h"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 16n],
      [
        sym("let"),
        [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3n]]],
          [
            sym("if"),
            [sym("<"), sym("hi"), 64n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
              [sym("sb_rem"), sym("i64"), [sym("call"), "rt_acr_dio_sb_rem"]],
              [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 18n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("hi")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, sym("sb_rem")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80n, 0n],
            [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
            [sym("ret"), [sym("call"), "rt_acr_dio_finish_read_line", sym("job")]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_io_proc_wait",
      [[sym("h"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 16n],
      [
        sym("let"),
        [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3n]]],
          [
            sym("if"),
            [sym("<"), sym("hi"), 64n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
              [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 19n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("hi")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
            [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
            [
              sym("let"),
              [[sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n]]],
              [
                sym("if"),
                [sym("=="), sym("err"), 5n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("err"), 0n],
                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
              ],
              [
                sym("ret"),
                [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n], 3n]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the SHM call wrapper that parks the actor only for a pending response. */
// local
function xaAcrDioAbiShm(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_io_shm_ring_call",
      [[sym("h"), sym("val")], [sym("req"), sym("val")], [sym("timeout_ms"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [
            sym("idx"),
            sym("i64"),
            [sym("call"), "rt_w1s_shm_call_begin", sym("h"), sym("req"), sym("timeout_ms")]
          ]
        ],
        [sym("if"), [sym("<"), sym("idx"), 0n], [sym("ret"), [null]]],
        [
          sym("let*"),
          [
            [
              sym("dl"),
              sym("i64"),
              [sym("call"), "rt_w1s_shm_deadline", [sym("sar"), [sym("val->i64"), sym("timeout_ms")], 3n]]
            ],
            [sym("wst"), sym("i64"), [sym("call"), "rt_w1s_shm_call_wait", sym("idx"), 256n, -1n]]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("wst"), 0n], [sym(">="), sym("dl"), 0n]],
            [
              sym("let"),
              [[sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 20n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("idx")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, sym("dl")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
              [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
              [sym("set!"), sym("wst"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]]
            ]
          ],
          [
            sym("tailcall"),
            "rt_w1s_shm_call_finish",
            [sym("sar"), [sym("val->i64"), sym("h")], 3n],
            sym("idx"),
            sym("wst")
          ]
        ]
      ]
    ]
  ];
}

/** Emit the fd job submission helper and actor-side fast paths. */
// local
function xaAcrDioAbiFd(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_fd_job",
      [
        [sym("act"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("arg0"), sym("i64")],
        [sym("arg1"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, sym("op")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("arg0")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n, sym("arg1")],
        [
          sym("if"),
          [sym("=="), sym("op"), 23n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_acr_dio_flock_identity", sym("job"), sym("arg0"), 1n], 0n],
              [sym("ret"), [sym("fix-word"), [sym("shl"), -9n, 3n]]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104n, 0n]
          ],
          [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, 0n]
          ]
        ],
        [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("op"), 23n],
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 2n]
          ],
          [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_killed"]]
        ],
        [
          sym("ret"),
          [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n], 3n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_io_fd_flock",
      [[sym("fd_v"), sym("val")], [sym("op_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("act"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n]
          ],
          [sym("opw"), sym("i64"), [sym("val->i64"), sym("op_v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("act"), 0n],
            [sym("and"), [sym("!="), sym("opw"), 8n], [sym("!="), sym("opw"), 16n]]
          ],
          [sym("tailcall"), "rt_b_fd_flock", sym("fd_v"), sym("op_v")]
        ],
        [
          sym("let*"),
          [
            [sym("nb"), sym("i64"), [sym("or"), sym("opw"), 32n]],
            [
              sym("probe"),
              sym("val"),
              [sym("call"), "rt_b_fd_flock", sym("fd_v"), [sym("fix-word"), sym("nb")]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("val->i64"), sym("probe")], [sym("shl"), -11n, 3n]],
            [sym("ret"), sym("probe")]
          ],
          [
            sym("tailcall"),
            "rt_acr_dio_fd_job",
            sym("act"),
            23n,
            [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n],
            [sym("sar"), sym("nb"), 3n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_io_fd_fdatasync",
      [[sym("fd_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("impl"),
        [sym("apple"), [sym("tailcall"), "rt_b_fd_fdatasync", sym("fd_v")]],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("act"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n]
              ]
            ],
            [sym("if"), [sym("=="), sym("act"), 0n], [sym("tailcall"), "rt_b_fd_fdatasync", sym("fd_v")]],
            [sym("call-void"), "rt_w1s_chk_cap", 4n],
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
              [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
            ],
            [
              sym("let"),
              [[sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n]]],
              [
                sym("if"),
                [sym("u>"), sym("fd"), 2147483647n],
                [sym("ret"), [sym("fix-word"), [sym("shl"), -9n, 3n]]]
              ],
              [sym("tailcall"), "rt_acr_dio_fd_job", sym("act"), 24n, sym("fd"), 0n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_io_fd_fsync_dir",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("impl"),
        [sym("apple"), [sym("tailcall"), "rt_b_fd_fsync_dir", sym("path")]],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("act"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n]
              ]
            ],
            [sym("if"), [sym("=="), sym("act"), 0n], [sym("tailcall"), "rt_b_fd_fsync_dir", sym("path")]],
            [sym("call-void"), "rt_w1s_chk_cap", 4n],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
              sym("let*"),
              [
                [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2n]],
                [sym("scratch"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]]
              ],
              [
                sym("let-mv"),
                [[sym("buf"), sym("i64")], [sym("cap"), sym("i64")]],
                [
                  sym("call"),
                  "rt_acr_dio_detach_cstr",
                  [sym("+"), sym("obj"), 16n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n],
                  sym("scratch")
                ],
                [sym("if"), [sym("=="), sym("buf"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), -12n, 3n]]]],
                [
                  sym("let"),
                  [[sym("res"), sym("val"), [sym("call"), "rt_acr_dio_fd_job", sym("act"), 25n, sym("buf"), 0n]]],
                  [sym("call-void"), "rt_acr_dio_free_buf", sym("buf"), sym("cap")],
                  [sym("ret"), sym("res")]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Collect actor-side wrappers in declaration order for both runtime manifests. */
// local
function xaAcrDioAbiRoutines(): unknown {
  return xaAcrDioConcat([
    xaAcrDioAbiRead(),
    xaAcrDioAbiWrite(),
    xaAcrDioAbiBytesWrite(),
    xaAcrDioAbiMetadata(),
    xaAcrDioAbiPaths(),
    xaAcrDioAbiDirectory(),
    xaAcrDioAbiReadLine(),
    xaAcrDioAbiExec(),
    xaAcrDioAbiProcInput(),
    xaAcrDioAbiProcOutput(),
    xaAcrDioAbiShm(),
    xaAcrDioAbiFd()
  ]);
}

/** Return the complete list of trusted Alien-S v2 forms for the ACR dirty I/O module. */
export function xaAcrDioForms(): unknown {
  return xaAcrDioConcat([xaAcrDioDataForms(), xaAcrDioPoolRoutines(), xaAcrDioAbiRoutines()]);
}

/** Return the exact signature allowlist matching every (routine ...) in xa-acr-dio-forms. */
export function xaAcrDioExpectedSigs(): unknown {
  return [
    ["rt_acr_dio_memcpy", ["i64", "i64", "i64"], null],
    ["rt_acr_dio_detach_cstr", ["i64", "i64", "i64"], ["i64", "i64"]],
    ["rt_acr_dio_detach_bytes", ["i64", "i64", "i64"], ["i64", "i64"]],
    ["rt_acr_dio_free_buf", ["i64", "i64"], null],
    ["rt_acr_dio_read_stream", ["i64", "i64"], ["i64", "i64", "i64", "i64"]],
    ["rt_acr_dio_read_stream_slow", ["i64", "i64", "i64"], ["i64", "i64", "i64", "i64"]],
    ["rt_acr_dio_stat_at", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_dio_stat_fd", ["i64", "i64"], ["i64"]],
    ["rt_acr_dio_stat_path", ["i64", "i64"], ["i64"]],
    ["rt_acr_dio_sb_rem", null, ["i64"]],
    ["rt_acr_dio_detach_argv", ["val", "i64"], ["i64", "i64"]],
    ["rt_acr_dio_grow_buf", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_dio_wait_fd", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_dio_rl_lookahead", ["i64", "i64"], ["i64"]],
    ["rt_acr_dio_stdin_mode", null, ["i64"]],
    ["rt_acr_dio_stdin_read1", ["i64", "i64"], ["i64"]],
    ["rt_acr_dio_rl_poison", ["i64"], null],
    ["rt_acr_dio_fd_read_line", ["i64", "i64", "i64", "i64"], null],
    ["rt_acr_dio_exec_readdir", ["i64", "i64", "i64"], null],
    ["rt_acr_dio_exec_fail_job", ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"], null],
    ["rt_acr_dio_exec_sys_exec", ["i64"], null],
    ["rt_acr_dio_publish_child", ["i64", "i64"], ["i64"]],
    ["rt_acr_dio_cancelled", ["i64"], ["i64"]],
    ["rt_acr_dio_unpublish_child", ["i64"], null],
    ["rt_acr_dio_reap_child", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_dio_write_nonblock", ["i64", "i64", "i64"], ["i64", "i64"]],
    ["rt_acr_dio_write_all", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_dio_cancel_proc", ["i64", "i64"], null],
    ["rt_acr_dio_exec_proc_spawn", ["i64"], null],
    ["rt_acr_dio_exec_proc_write", ["i64"], null],
    ["rt_acr_dio_exec_proc_read_line", ["i64"], null],
    ["rt_acr_dio_exec_proc_wait", ["i64"], null],
    ["rt_acr_dio_exec_write_slow", ["i64"], null],
    ["rt_acr_dio_flock_identity", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_dio_flock_wait", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_dio_sync_dir", ["i64"], ["i64"]],
    ["rt_acr_dio_exec_fd", ["i64", "i64", "i64", "i64"], null],
    ["rt_acr_dio_exec_job", ["i64"], null],
    ["rt_acr_dio_op_is_fast", ["i64"], ["i64"]],
    ["rt_acr_dio_spawn_worker", ["i64", "i64"], ["i64"]],
    ["rt_acr_dio_maybe_grow", null, null],
    ["rt_acr_dio_blocked_maybe_grow", null, null],
    ["rt_acr_dio_fast_maybe_grow", null, null],
    ["rt_acr_dio_job_blocking", ["i64"], ["i64"]],
    ["rt_acr_dio_cancel_job", ["i64"], null],
    ["rt_acr_dio_append_locked", ["i64", "i64", "i64"], null],
    ["rt_acr_dio_unlink_locked", ["i64", "i64", "i64", "i64"], null],
    ["rt_acr_dio_retry_head_locked", null, ["i64", "i64", "i64"]],
    ["rt_acr_dio_defer_flock", ["i64"], ["i64"]],
    ["rt_acr_dio_worker_loop", ["i64", "i64"], null],
    ["rt_acr_dio_worker_entry", ["i64"], null],
    ["rt_acr_dio_fast_worker_entry", ["i64"], null],
    ["rt_acr_dio_ensure", null, null],
    ["rt_acr_dio_fast_ensure", null, null],
    ["rt_acr_dio_enqueue", ["i64", "i64"], null],
    ["rt_acr_dio_submit_and_wait", ["i64", "i64"], null],
    ["rt_acr_io_read_file", ["val"], ["val"]],
    ["rt_acr_dio_finish_write_handoff", ["i64", "i64", "i64", "i64", "i64", "i64"], null],
    ["rt_acr_io_write_file", ["val", "val"], ["val"]],
    ["rt_acr_io_append_file", ["val", "val"], ["val"]],
    ["rt_acr_io_bytes_write_file", ["val", "val", "val"], ["val"]],
    ["rt_acr_io_sys_stat", ["val"], ["val"]],
    ["rt_acr_io_sys_mkdir", ["val"], ["val"]],
    ["rt_acr_io_sys_rename", ["val", "val"], ["val"]],
    ["rt_acr_io_sys_unlink", ["val"], ["val"]],
    ["rt_acr_io_sys_lstat", ["val"], ["val"]],
    ["rt_acr_io_sys_readlink", ["val"], ["val"]],
    ["rt_acr_io_sys_getcwd", null, ["val"]],
    ["rt_acr_io_sys_readdir", ["val"], ["val"]],
    ["rt_acr_dio_finish_read_line", ["i64"], ["val"]],
    ["rt_acr_io_read_line", null, ["val"]],
    ["rt_acr_io_sys_exec", ["val", "val"], ["val"]],
    ["rt_acr_io_proc_spawn", ["val"], ["val"]],
    ["rt_acr_io_proc_write", ["val", "val"], ["val"]],
    ["rt_acr_io_proc_read_line", ["val"], ["val"]],
    ["rt_acr_io_proc_wait", ["val"], ["val"]],
    ["rt_acr_io_shm_ring_call", ["val", "val", "val"], ["val"]],
    ["rt_acr_dio_fd_job", ["i64", "i64", "i64", "i64"], ["val"]],
    ["rt_acr_io_fd_flock", ["val", "val"], ["val"]],
    ["rt_acr_io_fd_fdatasync", ["val"], ["val"]],
    ["rt_acr_io_fd_fsync_dir", ["val"], ["val"]]
  ];
}

/** Extend fn-lbl-map with first-class ACR dirty I/O builtin closure mappings. */
export function xaAcrDioBcloFnLbls(fnLblMap: unknown): unknown {
  const __th_1 = fnLblMap;
  const __th_2 = xaSbPut("__acr_b_read_file", ["rt_acr_io_read_file", "rt_acr_clo_io_read_file", 1n], __th_1);
  const __th_3 = xaSbPut("__acr_b_write_file", ["rt_acr_io_write_file", "rt_acr_clo_io_write_file", 2n], __th_2);
  const __th_4 = xaSbPut("__acr_b_append_file", ["rt_acr_io_append_file", "rt_acr_clo_io_append_file", 2n], __th_3);
  const __th_5 = xaSbPut(
    "__acr_b_bytes_write_file",
    ["rt_acr_io_bytes_write_file", "rt_acr_clo_io_bytes_write_file", 3n],
    __th_4
  );
  const __th_6 = xaSbPut("__acr_b_sys_stat", ["rt_acr_io_sys_stat", "rt_acr_clo_io_sys_stat", 1n], __th_5);
  const __th_7 = xaSbPut("__acr_b_sys_mkdir", ["rt_acr_io_sys_mkdir", "rt_acr_clo_io_sys_mkdir", 1n], __th_6);
  const __th_8 = xaSbPut("__acr_b_sys_rename", ["rt_acr_io_sys_rename", "rt_acr_clo_io_sys_rename", 2n], __th_7);
  const __th_9 = xaSbPut("__acr_b_sys_unlink", ["rt_acr_io_sys_unlink", "rt_acr_clo_io_sys_unlink", 1n], __th_8);
  const __th_10 = xaSbPut("__acr_b_read_line", ["rt_acr_io_read_line", "rt_acr_clo_io_read_line", 0n], __th_9);
  const __th_11 = xaSbPut("__acr_b_sys_exec", ["rt_acr_io_sys_exec", "rt_acr_clo_io_sys_exec", 2n], __th_10);
  const __th_12 = xaSbPut("__acr_b_proc_spawn", ["rt_acr_io_proc_spawn", "rt_acr_clo_io_proc_spawn", 1n], __th_11);
  const __th_13 = xaSbPut("__acr_b_proc_write", ["rt_acr_io_proc_write", "rt_acr_clo_io_proc_write", 2n], __th_12);
  const __th_14 = xaSbPut(
    "__acr_b_proc_read_line",
    ["rt_acr_io_proc_read_line", "rt_acr_clo_io_proc_read_line", 1n],
    __th_13
  );
  const __th_15 = xaSbPut("__acr_b_proc_wait", ["rt_acr_io_proc_wait", "rt_acr_clo_io_proc_wait", 1n], __th_14);
  const __th_16 = xaSbPut("__acr_b_sys_lstat", ["rt_acr_io_sys_lstat", "rt_acr_clo_io_sys_lstat", 1n], __th_15);
  const __th_17 = xaSbPut(
    "__acr_b_sys_readlink",
    ["rt_acr_io_sys_readlink", "rt_acr_clo_io_sys_readlink", 1n],
    __th_16
  );
  const __th_18 = xaSbPut("__acr_b_sys_getcwd", ["rt_acr_io_sys_getcwd", "rt_acr_clo_io_sys_getcwd", 0n], __th_17);
  const __th_19 = xaSbPut("__acr_b_sys_readdir", ["rt_acr_io_sys_readdir", "rt_acr_clo_io_sys_readdir", 1n], __th_18);
  const __th_20 = xaSbPut(
    "__acr_b_shm_ring_call",
    ["rt_acr_io_shm_ring_call", "rt_acr_clo_io_shm_ring_call", 3n],
    __th_19
  );
  const __th_21 = xaSbPut("__acr_b_fd_flock", ["rt_acr_io_fd_flock", "rt_acr_clo_io_fd_flock", 2n], __th_20);
  const __th_22 = xaSbPut(
    "__acr_b_fd_fdatasync",
    ["rt_acr_io_fd_fdatasync", "rt_acr_clo_io_fd_fdatasync", 1n],
    __th_21
  );
  return xaSbPut(
    "__acr_b_fd_fsync_dir",
    ["rt_acr_io_fd_fsync_dir", "rt_acr_clo_io_fd_fsync_dir", 1n],
    __th_22
  );
}

