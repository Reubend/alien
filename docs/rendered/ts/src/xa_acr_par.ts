// [Alien pure view (ts) | 21 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Tail-recursively reverse-prepend elements of rxs onto acc. */
// local
function xaAcrParRevPrepend(rxs: unknown, acc: unknown): unknown {
  if ((rxs === null)) {
    return acc;
  } else {
    return xaAcrParRevPrepend(tail(rxs), cons(head(rxs), acc));
  }
}

/** Tail-recursively fold a list of form groups into a single reversed accumulator. */
// local
function xaAcrParConcatRev(groups: unknown, acc: unknown): unknown {
  if ((groups === null)) {
    return acc;
  } else {
    return xaAcrParConcatRev(tail(groups), xaAcrParRevPrepend(head(groups), acc));
  }
}

/** Flatten a list of Alien-S v2 form groups preserving declaration order. */
// local
function xaAcrParConcat(groups: unknown): unknown {
  return reverse(xaAcrParConcatRev(groups, null));
}

/** Emit forward normalized x86-64 .data IR for the 6 ACR parallel builtin closures. */
export function xaAcrParDataIr(): unknown {
  return reverse(
    (() => {
      const __th_1 = xaAsm(null, align8());
      const __th_2 = xaRtDataBclo("rt_acr_clo_future", "rt_acr_future", 1n, __th_1);
      const __th_3 = xaRtDataBclo("rt_acr_clo_force", "rt_acr_force", 1n, __th_2);
      const __th_4 = xaRtDataBclo("rt_acr_clo_pmap", "rt_acr_pmap", 2n, __th_3);
      const __th_5 = xaRtDataBclo("rt_acr_clo_pmap_vec", "rt_acr_pmap_vec", 2n, __th_4);
      const __th_6 = xaRtDataBclo("rt_acr_clo_pfold", "rt_acr_pfold", 4n, __th_5);
      return xaRtDataBclo("rt_acr_clo_par_run", "rt_acr_par_run", 1n, __th_6);
    })()
  );
}

/** Return the exact list of static .data labels defined by xa-acr-par-data-ir. */
export function xaAcrParDataLabels(): unknown {
  return [
    "rt_acr_clo_future",
    "rt_acr_clo_force",
    "rt_acr_clo_pmap",
    "rt_acr_clo_pmap_vec",
    "rt_acr_clo_pfold",
    "rt_acr_clo_par_run"
  ];
}

/** Return the exact quad-label relocation targets referenced by xa-acr-par-data-ir. */
export function xaAcrParRelocTargets(): unknown {
  return [
    "rt_acr_future",
    "rt_acr_force",
    "rt_acr_pmap",
    "rt_acr_pmap_vec",
    "rt_acr_pfold",
    "rt_acr_par_run"
  ];
}

/** Return Alien-S v2 static string data forms for ACR parallel error messages. */
// local
function xaAcrParDataForms(): unknown {
  return [
    [sym("data"), "acr_d_par_msg_not_fut", "string", "Expected future\n"],
    [sym("data"), "acr_d_par_msg_sb_fut", "string", "Cannot force pending future inside sandbox"],
    [
      sym("data"),
      "acr_d_par_msg_xfer_cell",
      "string",
      "Task value holds a mutable cell and cannot be transferred between threads\n"
    ]
  ];
}

/** Provide green-worker startup without requiring the public actor capability. */
// local
function xaAcrParSpawnRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_par_spawn_green",
      [[sym("fn"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let*"),
        [
          [sym("fn_keep"), sym("val"), sym("fn")],
          [sym("lid"), sym("i64"), [sym("call"), "rt_w2p_alloc_local_id"]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("lid"), 0n], [sym("u>="), sym("lid"), 4294967295n]],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [
            [
              sym("max_l"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_max_live"]], 0n]
            ]
          ],
          [sym("if"), [sym("<"), [sym("call"), "rt_acr_live_take", 0n, sym("max_l")], 0n], [sym("ret"), 0n]],
          [
            sym("let"),
            [[sym("act"), sym("i64"), [sym("call"), "rt_acr_desc_alloc"]]],
            [
              sym("if"),
              [sym("=="), sym("act"), 0n],
              [
                sym("progn"),
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n, -1n],
                [sym("ret"), 0n]
              ]
            ],
            [
              sym("let*"),
              [
                [
                  sym("nw"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]
                ],
                [
                  sym("warr"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0n]
                ],
                [sym("widx"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym(">"), sym("nw"), 1n],
                [
                  sym("let*"),
                  [
                    [
                      sym("s"),
                      sym("i64"),
                      [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_rr_seed"]], 0n, 1n]
                    ],
                    [sym("i1"), sym("i64"), [sym("urem"), sym("s"), sym("nw")]],
                    [sym("h"), sym("i64"), [sym("shr"), [sym("*"), sym("s"), 2654435761n], 16n]],
                    [
                      sym("i2"),
                      sym("i64"),
                      [
                        sym("urem"),
                        [sym("+"), [sym("+"), sym("i1"), 1n], [sym("urem"), sym("h"), [sym("-"), sym("nw"), 1n]]],
                        sym("nw")
                      ]
                    ],
                    [
                      sym("l1"),
                      sym("i64"),
                      [
                        sym("load-acq"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("warr"), [sym("*"), sym("i1"), 192n]]],
                        56n
                      ]
                    ],
                    [
                      sym("l2"),
                      sym("i64"),
                      [
                        sym("load-acq"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("warr"), [sym("*"), sym("i2"), 192n]]],
                        56n
                      ]
                    ]
                  ],
                  [sym("set!"), sym("widx"), [sym("if"), [sym("<="), sym("l1"), sym("l2")], sym("i1"), sym("i2")]]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("w"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192n]]],
                  [
                    sym("stk_bytes"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stack_bytes"]], 0n]
                  ],
                  [
                    sym("nur_bytes"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0n]
                  ],
                  [
                    sym("slab"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0n]
                  ],
                  [sym("stk"), sym("i64"), 0n],
                  [sym("tc"), sym("i64"), 0n],
                  [sym("ns0"), sym("i64"), 0n],
                  [sym("rb0"), sym("i64"), 0n]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("slab"), 0n],
                    [
                      sym(">"),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0n],
                      0n
                    ],
                    [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 136n], 0n]
                  ],
                  [
                    sym("let-mv"),
                    [
                      [sym("ptc"), sym("i64")],
                      [sym("psb"), sym("i64")],
                      [sym("pns"), sym("i64")],
                      [sym("prb"), sym("i64")]
                    ],
                    [sym("call"), "rt_acr_pool_pop", sym("w"), sym("stk_bytes")],
                    [
                      sym("if"),
                      [sym("!="), sym("ptc"), 0n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("tc"), sym("ptc")],
                        [sym("set!"), sym("stk"), sym("psb")],
                        [sym("set!"), sym("ns0"), sym("pns")],
                        [sym("set!"), sym("rb0"), sym("prb")]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("tc"), 0n],
                  [
                    sym("let-mv"),
                    [
                      [sym("astk"), sym("i64")],
                      [sym("atc"), sym("i64")],
                      [sym("ans"), sym("i64")],
                      [sym("arb"), sym("i64")]
                    ],
                    [sym("call"), "rt_acr_alloc_actor_region"],
                    [sym("set!"), sym("stk"), sym("astk")],
                    [sym("set!"), sym("tc"), sym("atc")],
                    [sym("set!"), sym("ns0"), sym("ans")],
                    [sym("set!"), sym("rb0"), sym("arb")],
                    [
                      sym("if"),
                      [sym("=="), sym("stk"), 0n],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_desc_release", sym("act")],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n, -1n],
                        [sym("ret"), 0n]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("slab"), 0n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("ns0"), [sym("+"), sym("tc"), 123008n]],
                    [sym("set!"), sym("rb0"), [sym("+"), sym("ns0"), sym("nur_bytes")]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_acr_fn_needs_tc", sym("fn_keep")], 0n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("tc"), [sym("call"), "rt_acr_tc_fresh"]],
                      [
                        sym("if"),
                        [sym("=="), sym("tc"), 0n],
                        [
                          sym("progn"),
                          [
                            sym("call-void"),
                            "rt_acr_free_actor_region",
                            sym("stk"),
                            0n,
                            sym("ns0"),
                            sym("rb0"),
                            sym("stk_bytes")
                          ],
                          [sym("call-void"), "rt_acr_desc_release", sym("act")],
                          [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n, -1n],
                          [sym("ret"), 0n]
                        ]
                      ]
                    ]
                  ]
                ],
                [
                  sym("let-mv"),
                  [
                    [sym("c_fn"), sym("val")],
                    [sym("cap_b"), sym("i64")],
                    [sym("cap_bump"), sym("i64")],
                    [sym("cap_e"), sym("i64")]
                  ],
                  [sym("call"), "rt_acr_copy_capture", sym("fn_keep"), sym("tc")],
                  [
                    sym("if"),
                    [sym("<"), sym("cap_b"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("!="), sym("tc"), 0n],
                        [
                          sym("progn"),
                          [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1n],
                          [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0n],
                          [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                          [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
                          [sym("if"), [sym("!="), sym("slab"), 0n], [sym("call-void"), "rt_acr_tc_put", sym("tc")]]
                        ]
                      ],
                      [
                        sym("call-void"),
                        "rt_acr_free_actor_region",
                        sym("stk"),
                        sym("tc"),
                        sym("ns0"),
                        sym("rb0"),
                        sym("stk_bytes")
                      ],
                      [sym("call-void"), "rt_acr_desc_release", sym("act")],
                      [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n, -1n],
                      [sym("ret"), [sym("if"), [sym("=="), sym("cap_b"), -3n], 0n, -2n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("cap_b"), 0n],
                    [
                      sym("let"),
                      [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]],
                      [sym("store"), sym("i64"), sym("tp"), 40n, sym("cap_b")],
                      [sym("store"), sym("i64"), sym("tp"), 48n, sym("cap_e")],
                      [sym("store"), sym("i64"), sym("tp"), 56n, sym("cap_bump")],
                      [sym("store"), sym("i64"), sym("tp"), 64n, 0n],
                      [sym("store"), sym("i64"), sym("tp"), 72n, 0n]
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]]],
                    [sym("store"), sym("i64"), sym("ap"), 0n, sym("lid")],
                    [sym("store"), sym("i64"), sym("ap"), 8n, sym("widx")],
                    [sym("store"), sym("i64"), sym("ap"), 16n, 0n],
                    [sym("store"), sym("i64"), sym("ap"), 32n, sym("tc")],
                    [sym("store"), sym("i64"), sym("ap"), 40n, sym("stk")],
                    [sym("store"), sym("i64"), sym("ap"), 48n, sym("stk_bytes")],
                    [sym("store-rel"), sym("i64"), sym("ap"), 88n, 1n],
                    [sym("store"), sym("val"), sym("ap"), 104n, sym("c_fn")],
                    [sym("store"), sym("i64"), sym("ap"), 112n, 0n],
                    [
                      sym("if"),
                      [sym("!="), sym("slab"), 0n],
                      [sym("store"), sym("i64"), sym("ap"), 24n, 0n],
                      [
                        sym("let"),
                        [
                          [
                            sym("srsp"),
                            sym("i64"),
                            [sym("call"), "rt_acr_init_tc", sym("act"), sym("w"), sym("ns0"), sym("rb0")]
                          ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 24n, sym("srsp")]
                      ]
                    ],
                    [sym("call-void"), "rt_acr_tbl_insert", sym("act")],
                    [
                      sym("let"),
                      [[sym("wake_peer"), sym("i64"), 0n], [sym("need_wake"), sym("i64"), 0n]],
                      [sym("call-void"), "rt_spin_lock", sym("w")],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("w")],
                        56n,
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 56n], 1n]
                      ],
                      [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")],
                      [
                        sym("if"),
                        [
                          sym("!="),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 8n],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16n]
                        ],
                        [sym("set!"), sym("wake_peer"), 1n]
                      ],
                      [sym("set!"), sym("need_wake"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]],
                      [sym("call-void"), "rt_spin_unlock", sym("w")],
                      [
                        sym("if"),
                        [sym("!="), sym("need_wake"), 0n],
                        [sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("need_wake")]
                      ],
                      [
                        sym("if"),
                        [sym("or"), [sym("!="), sym("wake_peer"), 0n], [sym("=="), sym("need_wake"), 0n]],
                        [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]
                      ]
                    ],
                    [sym("ret"), 1n]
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

/** Collect future completion, ownership and result-caching helpers. */
// local
function xaAcrParWorkerRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_par_fut_worker",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("self"), sym("val"), [sym("clo-self")]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4n]]],
          [sym("thunk"), sym("val"), [sym("load"), sym("val"), sym("sp"), 40n]],
          [
            sym("lo32"),
            sym("i64"),
            [sym("shr"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 48n]], 3n]
          ],
          [
            sym("hi32"),
            sym("i64"),
            [sym("shr"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 56n]], 3n]
          ],
          [
            sym("cell"),
            sym("i64"),
            [sym("or"), [sym("and"), sym("lo32"), 4294967295n], [sym("shl"), sym("hi32"), 32n]]
          ],
          [sym("res"), sym("val"), [sym("call-rt"), "rt_b_xa_try", sym("thunk")]],
          [sym("rp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res")], 5n]]],
          [sym("tag"), sym("val"), [sym("load"), sym("val"), sym("rp"), 16n]],
          [sym("payload"), sym("val"), [sym("load"), sym("val"), sym("rp"), 24n]],
          [
            sym("is_err"),
            sym("i64"),
            [sym("if"), [sym("!="), [sym("call"), "rt_w2p_is_ok_sym", sym("tag")], 0n], 0n, 1n]
          ]
        ],
        [
          sym("let-mv"),
          [[sym("enc"), sym("i64")], [sym("eok"), sym("i64")]],
          [sym("call"), "rt_w2p_pool_try_enc", sym("payload"), sym("is_err")],
          [
            sym("let"),
            [
              [
                sym("final_st"),
                sym("i64"),
                [sym("if"), [sym("and"), [sym("=="), sym("is_err"), 0n], [sym("!="), sym("eok"), 0n]], 1n, 2n]
              ],
              [sym("lk"), sym("i64"), [sym("+"), sym("cell"), 8n]],
              [sym("whead"), sym("i64"), 0n]
            ],
            [sym("call-void"), "rt_spin_lock", sym("lk")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cell")], 40n, sym("enc")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0n, sym("final_st")],
            [sym("set!"), sym("whead"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cell")], 16n]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cell")], 16n, 0n],
            [sym("call-void"), "rt_spin_unlock", sym("lk")],
            [
              sym("let"),
              [[sym("cur"), sym("i64"), sym("whead")]],
              [
                sym("while"),
                [sym("!="), sym("cur"), 0n],
                [
                  sym("let"),
                  [
                    [sym("wact"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                    [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
                  ],
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n, 1n],
                  [sym("call-void"), "rt_acr_wake_from_io", sym("wact")],
                  [sym("call-void"), "rt_acr_desc_release", sym("wact")],
                  [sym("set!"), sym("cur"), sym("nxt")]
                ]
              ]
            ],
            [sym("call-void"), "rt_w2p_fut_release_blk", sym("cell")],
            [sym("ret"), [null]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_par_owner_key",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("act"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n]
          ]
        ],
        [
          sym("ret"),
          [
            sym("if"),
            [sym("=="), sym("act"), 0n],
            sym("tc"),
            [sym("or"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0n], 1n], 1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_par_can_cache",
      [[sym("fobj"), sym("i64")], [sym("cell"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("progn"),
        [sym("if"), [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n], [sym("ret"), 0n]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("cell"), 0n],
            [
              sym("or"),
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cell")], 24n],
                [sym("call"), "rt_acr_par_owner_key"]
              ],
              [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cell"), 64n]], 0n], 0n]
            ]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [
            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
            [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
            [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [
                sym("and"),
                [sym("!="), sym("ns"), 0n],
                [sym("u>="), sym("fobj"), sym("ns")],
                [sym("u<"), sym("fobj"), sym("ne")]
              ],
              [
                sym("and"),
                [sym("!="), sym("os"), 0n],
                [sym("u>="), sym("fobj"), sym("os")],
                [sym("u<"), sym("fobj"), sym("oe")]
              ]
            ],
            [sym("ret"), 1n]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_par_cache_and_free",
      [
        [sym("fut"), sym("val")],
        [sym("res"), sym("val")],
        [sym("cell"), sym("i64")],
        [sym("is_err"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("fobj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5n]]],
        [
          sym("if"),
          [sym("=="), [sym("call"), "rt_acr_par_can_cache", sym("fobj0"), sym("cell")], 0n],
          [sym("ret"), sym("res")]
        ],
        [
          sym("let"),
          [[sym("flk"), sym("i64"), [sym("sym-addr"), "rt_pool_fut_lock"]], [sym("freed"), sym("i64"), 0n]],
          [sym("call-void"), "rt_spin_lock", sym("flk")],
          [sym("call-void"), "rt_w2p_tc_lock_set", 32n],
          [
            sym("let"),
            [[sym("fobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5n]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fobj")], 16n], sym("cell")],
                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cell"), 64n]], 0n], 0n]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fobj"), 8n], [sym("val->i64"), sym("res")]],
                [
                  sym("store-rel"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("fobj")],
                  16n,
                  [sym("if"), [sym("=="), sym("is_err"), 0n], 0n, 2n]
                ],
                [sym("set!"), sym("freed"), 1n]
              ]
            ]
          ],
          [sym("call-void"), "rt_w2p_tc_lock_clr", 32n],
          [sym("call-void"), "rt_spin_unlock", sym("flk")],
          [
            sym("if"),
            [sym("!="), sym("freed"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1s_fut_weak_unreg", sym("cell")],
              [sym("call-void"), "rt_w2p_fut_release_blk", sym("cell")]
            ]
          ],
          [sym("ret"), sym("res")]
        ]
      ]
    ]
  ];
}

/** Collect the chunk entry and vector slicing helpers for parallel thunk execution. */
// local
function xaAcrParChunkRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_par_run_chunk_entry",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("self"), sym("val"), [sym("clo-self")]],
          [
            sym("subv"),
            sym("val"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4n]], 40n]
          ],
          [
            sym("cnt"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subv")], 5n]], 8n]
          ],
          [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("cnt")]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
          [
            sym("let*"),
            [
              [
                sym("th"),
                sym("val"),
                [
                  sym("loadx"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subv")], 5n]],
                  sym("i"),
                  8n,
                  16n
                ]
              ],
              [sym("rv"), sym("val"), [sym("call-clo"), sym("th")]]
            ],
            [
              sym("call-void"),
              "rt_rem_slot",
              [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], [sym("+"), 16n, [sym("*"), sym("i"), 8n]]],
              [sym("val->i64"), sym("rv")]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_par_slice_vec",
      [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("cnt"), sym("i64"), [sym("-"), sym("hi"), sym("lo")]],
          [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("cnt")]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
          [
            sym("let"),
            [
              [
                sym("el"),
                sym("val"),
                [
                  sym("loadx"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                  [sym("+"), sym("lo"), sym("i")],
                  8n,
                  16n
                ]
              ]
            ],
            [
              sym("call-void"),
              "rt_rem_slot",
              [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], [sym("+"), 16n, [sym("*"), sym("i"), 8n]]],
              [sym("val->i64"), sym("el")]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("out")]
      ]
    ]
  ];
}

/** Return the internal parallel worker and future support routines in manifest order. */
// local
function xaAcrParHelperRoutines(): unknown {
  return xaAppendFast(
    xaAcrParSpawnRoutines(),
    xaAppendFast(xaAcrParWorkerRoutines(), xaAcrParChunkRoutines())
  );
}

/** Collect the public future creation and force routines. */
// local
function xaAcrParFutureAbi(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_future",
      [[sym("thunk"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("thunk")], 7n], 4n],
        [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]
      ],
      [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("thunk")]],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("let"),
          [[sym("fp"), sym("i64"), [sym("call"), "rt_alloc", 24n]]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, 6320n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 16n, 1n],
          [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fp"), 8n], [sym("val->i64"), sym("thunk")]],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("fp"), 5n]]]
        ]
      ],
      [sym("call-void"), "rt_acr_ensure_sched"],
      [sym("call-void"), "rt_w2p_fut_gc_pressure"],
      [
        sym("let*"),
        [
          [sym("fp0"), sym("i64"), [sym("call"), "rt_alloc", 24n]],
          [sym("fval"), sym("val"), [sym("i64->val"), [sym("or"), sym("fp0"), 5n]]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp0")], 0n, 6320n],
        [sym("store"), sym("val"), [sym("i64->ptr"), sym("fp0")], 8n, [null]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp0")], 16n, 1n],
        [
          sym("let"),
          [[sym("cell"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", 0n]]],
          [
            sym("if"),
            [sym("=="), sym("cell"), 0n],
            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]
          ],
          [
            sym("let*"),
            [
              [sym("owner"), sym("i64"), [sym("call"), "rt_acr_par_owner_key"]],
              [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cell")]]
            ],
            [sym("store"), sym("i64"), sym("cp"), 0n, 0n],
            [sym("store"), sym("i64"), sym("cp"), 8n, 0n],
            [sym("store"), sym("i64"), sym("cp"), 16n, 0n],
            [sym("store"), sym("i64"), sym("cp"), 24n, sym("owner")],
            [sym("store"), sym("i64"), sym("cp"), 32n, 0n],
            [sym("store"), sym("i64"), sym("cp"), 40n, 0n],
            [sym("store"), sym("i64"), sym("cp"), 48n, 0n],
            [sym("store"), sym("i64"), sym("cp"), 56n, 2n],
            [sym("store"), sym("i64"), sym("cp"), 64n, 0n]
          ],
          [
            sym("let"),
            [
              [
                sym("wreg"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_w1s_fut_weak_reg",
                  [sym("-"), [sym("val->i64"), sym("fval")], 5n],
                  sym("cell"),
                  0n
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("wreg"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("wclo"),
                    sym("val"),
                    [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_acr_par_fut_worker"], 0n, 3n, [null]]
                  ]
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
                  48n,
                  [sym("fix-word"), [sym("shl"), [sym("and"), sym("cell"), 4294967295n], 3n]]
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
                  56n,
                  [sym("fix-word"), [sym("shl"), [sym("shr"), sym("cell"), 32n], 3n]]
                ],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n], 40n],
                  [sym("val->i64"), sym("thunk")]
                ],
                [
                  sym("let"),
                  [[sym("sp_rc"), sym("i64"), [sym("call"), "rt_acr_par_spawn_green", sym("wclo")]]],
                  [
                    sym("if"),
                    [sym("=="), sym("sp_rc"), 1n],
                    [
                      sym("progn"),
                      [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("fval")], 5n]],
                        16n,
                        sym("cell")
                      ],
                      [sym("ret"), sym("fval")]
                    ]
                  ],
                  [sym("call-void"), "rt_w1s_fut_weak_unreg", sym("cell")],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("cell")],
                    8n,
                    [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cell")], 16n, 0n],
                  [sym("call-void"), "rt_w2p_msg_free", sym("cell")],
                  [
                    sym("if"),
                    [sym("=="), sym("sp_rc"), -2n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_par_msg_xfer_cell"]],
                      [sym("ret"), [null]]
                    ]
                  ]
                ]
              ],
              [
                sym("progn"),
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("cell")],
                  8n,
                  [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cell")], 16n, 0n],
                [sym("call-void"), "rt_w2p_msg_free", sym("cell")]
              ]
            ],
            [
              sym("let"),
              [[sym("fp"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fval")], 5n]]],
              [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fp"), 8n], [sym("val->i64"), sym("thunk")]],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("fp")], 16n, 1n],
              [sym("ret"), sym("fval")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_force",
      [[sym("fut"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w2p_fut_drain_dead", [sym("tc-load"), sym("base")]],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("fut")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("w"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              176n
            ]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_par_msg_not_fut"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("st"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 16n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("st"), 0n],
            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("st"), 2n],
            [
              sym("let"),
              [
                [
                  sym("emsg"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]
                ]
              ],
              [sym("call-void"), "rt_fatal_str", sym("emsg")],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("st"), 1n],
            [
              sym("let*"),
              [
                [sym("th"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]],
                [sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task", sym("th"), 0n, 0n]],
                [sym("fobj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5n]]
              ],
              [
                sym("if"),
                [sym("!="), [sym("call"), "rt_acr_par_can_cache", sym("fobj0"), 0n], 0n],
                [
                  sym("let"),
                  [[sym("flk"), sym("i64"), [sym("sym-addr"), "rt_pool_fut_lock"]]],
                  [sym("call-void"), "rt_spin_lock", sym("flk")],
                  [sym("call-void"), "rt_w2p_tc_lock_set", 32n],
                  [
                    sym("let"),
                    [[sym("fobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5n]]],
                    [
                      sym("if"),
                      [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fobj")], 16n], 1n],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fobj"), 8n], [sym("val->i64"), sym("rv")]],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("fobj")], 16n, 0n]
                      ]
                    ]
                  ],
                  [sym("call-void"), "rt_w2p_tc_lock_clr", 32n],
                  [sym("call-void"), "rt_spin_unlock", sym("flk")]
                ]
              ],
              [sym("ret"), sym("rv")]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("cell"), sym("i64"), sym("st")],
              [sym("cst"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("cst"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_par_msg_sb_fut"]],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("let"),
                  [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("wnode"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24n]]],
                    [sym("lk"), sym("i64"), [sym("+"), sym("cell"), 8n]],
                    [sym("enqueued"), sym("i64"), 0n]
                  ],
                  [sym("call-void"), "rt_spin_lock", sym("lk")],
                  [sym("set!"), sym("cst"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0n]],
                  [
                    sym("if"),
                    [sym("=="), sym("cst"), 0n],
                    [
                      sym("progn"),
                      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n, 0n],
                      [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 208n, 1n],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wnode")], 0n, sym("act")],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("wnode")],
                        8n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cell")], 16n]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wnode")], 16n, 0n],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cell")], 16n, sym("wnode")],
                      [sym("set!"), sym("enqueued"), 1n]
                    ]
                  ],
                  [sym("call-void"), "rt_spin_unlock", sym("lk")],
                  [
                    sym("if"),
                    [sym("!="), sym("enqueued"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("while"),
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("wnode")], 16n], 0n],
                        [sym("call-void"), "rt_acr_park_wait_io", sym("act")]
                      ],
                      [sym("set!"), sym("cst"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0n]]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("enc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cell")], 40n]]],
              [
                sym("if"),
                [sym("=="), sym("cst"), 1n],
                [
                  sym("let"),
                  [[sym("dv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("enc"), 1n]]],
                  [sym("tailcall"), "rt_acr_par_cache_and_free", sym("fut"), sym("dv"), sym("cell"), 0n]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("err_msg"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("enc"), 1n]],
                  [
                    sym("emsg"),
                    sym("val"),
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), [sym("val->i64"), sym("err_msg")], 7n], 2n],
                      sym("err_msg"),
                      [sym("call"), "rt_b_format_sexp", sym("err_msg")]
                    ]
                  ]
                ],
                [sym("call"), "rt_acr_par_cache_and_free", sym("fut"), sym("emsg"), sym("cell"), 1n],
                [sym("call-void"), "rt_fatal_str", sym("emsg")],
                [sym("ret"), [null]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Collect the vector and list parallel mapping entry points. */
// local
function xaAcrParMapAbi(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_pmap_vec",
      [[sym("fn"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fn")], 7n], 4n],
        [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]
      ],
      [
        sym("let"),
        [[sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 0n], 248n],
              104n
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
        ],
        [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("fn")]],
        [sym("call-void"), "rt_ext_bytes_prescan_no_host", sym("wv")],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 8n]]],
          [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), [sym("call"), "rt_w2p_alloc_vec_nil", 0n]]],
          [
            sym("if"),
            [sym("or"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym("<"), sym("n"), 4n]],
            [
              sym("let"),
              [
                [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                [sym("av"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1n]],
                [sym("i"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("n")],
                [sym("call-void"), "rt_w1s_sb_tick"],
                [
                  sym("let"),
                  [
                    [
                      sym("el"),
                      sym("val"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                        sym("i"),
                        8n,
                        16n
                      ]
                    ]
                  ],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("av")], 5n], 16n],
                    [sym("val->i64"), sym("el")]
                  ],
                  [
                    sym("let"),
                    [[sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task_vec", sym("fn"), sym("av")]]],
                    [
                      sym("call-void"),
                      "rt_rem_slot",
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], [sym("+"), 16n, [sym("*"), sym("i"), 8n]]],
                      [sym("val->i64"), sym("rv")]
                    ]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("ret"), sym("out")]
            ]
          ],
          [sym("call-void"), "rt_acr_ensure_sched"],
          [
            sym("let*"),
            [
              [
                sym("nw"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]
              ],
              [sym("nc0"), sym("i64"), [sym("shl"), sym("nw"), 2n]],
              [
                sym("nc1"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("<"), sym("nc0"), 2n],
                  2n,
                  [sym("if"), [sym(">"), sym("nc0"), 256n], 256n, sym("nc0")]
                ]
              ],
              [sym("nchunks"), sym("i64"), [sym("if"), [sym(">"), sym("nc1"), sym("n")], sym("n"), sym("nc1")]],
              [sym("cfuts"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("nchunks")]],
              [sym("c"), sym("i64"), 1n]
            ],
            [
              sym("while"),
              [sym("<"), sym("c"), sym("nchunks")],
              [
                sym("let*"),
                [
                  [sym("lo"), sym("i64"), [sym("udiv"), [sym("*"), sym("c"), sym("n")], sym("nchunks")]],
                  [
                    sym("hi"),
                    sym("i64"),
                    [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1n], sym("n")], sym("nchunks")]
                  ],
                  [sym("subv"), sym("val"), [sym("call"), "rt_acr_par_slice_vec", sym("v"), sym("lo"), sym("hi")]],
                  [
                    sym("cclo"),
                    sym("val"),
                    [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_pmap_chunk_entry"], 0n, 4n, [null]]
                  ]
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cclo")], 4n]],
                  56n,
                  [sym("fix-word"), 0n]
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cclo")], 4n]],
                  64n,
                  [sym("fix-word"), [sym("shl"), [sym("-"), sym("hi"), sym("lo")], 3n]]
                ],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4n], 40n],
                  [sym("val->i64"), sym("fn")]
                ],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4n], 48n],
                  [sym("val->i64"), sym("subv")]
                ],
                [
                  sym("let"),
                  [[sym("f"), sym("val"), [sym("call"), "rt_acr_future", sym("cclo")]]],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [
                      sym("+"),
                      [sym("-"), [sym("val->i64"), sym("cfuts")], 5n],
                      [sym("+"), 16n, [sym("*"), sym("c"), 8n]]
                    ],
                    [sym("val->i64"), sym("f")]
                  ]
                ]
              ],
              [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
            ],
            [
              sym("let*"),
              [
                [sym("hi0"), sym("i64"), [sym("udiv"), sym("n"), sym("nchunks")]],
                [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                [sym("av"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1n]],
                [sym("i"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("hi0")],
                [
                  sym("let"),
                  [
                    [
                      sym("el"),
                      sym("val"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                        sym("i"),
                        8n,
                        16n
                      ]
                    ]
                  ],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("av")], 5n], 16n],
                    [sym("val->i64"), sym("el")]
                  ],
                  [
                    sym("let"),
                    [[sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task_vec", sym("fn"), sym("av")]]],
                    [
                      sym("call-void"),
                      "rt_rem_slot",
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], [sym("+"), 16n, [sym("*"), sym("i"), 8n]]],
                      [sym("val->i64"), sym("rv")]
                    ]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [
                sym("let"),
                [[sym("wp"), sym("i64"), sym("hi0")], [sym("ci"), sym("i64"), 1n]],
                [
                  sym("while"),
                  [sym("<"), sym("ci"), sym("nchunks")],
                  [
                    sym("let*"),
                    [
                      [
                        sym("f"),
                        sym("val"),
                        [
                          sym("loadx"),
                          sym("val"),
                          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cfuts")], 5n]],
                          sym("ci"),
                          8n,
                          16n
                        ]
                      ],
                      [sym("subres"), sym("val"), [sym("call"), "rt_acr_force", sym("f")]],
                      [
                        sym("sn"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subres")], 5n]], 8n]
                      ],
                      [sym("si"), sym("i64"), 0n]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("si"), sym("sn")],
                      [
                        sym("let"),
                        [
                          [
                            sym("el"),
                            sym("val"),
                            [
                              sym("loadx"),
                              sym("val"),
                              [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subres")], 5n]],
                              sym("si"),
                              8n,
                              16n
                            ]
                          ]
                        ],
                        [
                          sym("call-void"),
                          "rt_rem_slot",
                          [
                            sym("+"),
                            [sym("-"), [sym("val->i64"), sym("out")], 5n],
                            [sym("+"), 16n, [sym("*"), sym("wp"), 8n]]
                          ],
                          [sym("val->i64"), sym("el")]
                        ]
                      ],
                      [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1n]],
                      [sym("set!"), sym("si"), [sym("+"), sym("si"), 1n]]
                    ]
                  ],
                  [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1n]]
                ]
              ],
              [sym("ret"), sym("out")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_pmap",
      [[sym("fn"), sym("val")], [sym("xs"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("progn"), [sym("call-void"), "rt_sb_cap_err"], [sym("ret"), [null]]]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fn")], 7n], 4n],
        [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]
      ],
      [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("fn")]],
      [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("xs")]],
      [sym("if"), [sym("=="), [sym("val->i64"), sym("xs")], 7n], [sym("ret"), [null]]],
      [
        sym("let"),
        [[sym("cur"), sym("val"), sym("xs")], [sym("cnt"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("!="), [sym("val->i64"), sym("cur")], 7n],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
            [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
          ],
          [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
          ]
        ],
        [
          sym("if"),
          [sym("<"), sym("cnt"), 4n],
          [
            sym("let"),
            [
              [sym("racc"), sym("val"), [null]],
              [sym("c3"), sym("val"), sym("xs")],
              [sym("av"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1n]]
            ],
            [
              sym("while"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("c3")], 7n], 1n],
              [
                sym("let"),
                [
                  [
                    sym("hd"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c3")], 1n]], 8n]
                  ],
                  [
                    sym("tl"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c3")], 1n]], 16n]
                  ]
                ],
                [sym("set!"), sym("c3"), sym("tl")],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("av")], 5n], 16n],
                  [sym("val->i64"), sym("hd")]
                ],
                [
                  sym("let"),
                  [[sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task_vec", sym("fn"), sym("av")]]],
                  [sym("set!"), sym("racc"), [sym("call"), "rt_b_cons", sym("rv"), sym("racc")]]
                ]
              ]
            ],
            [sym("ret"), [sym("call"), "rt_b_reverse", sym("racc")]]
          ]
        ],
        [
          sym("let"),
          [
            [sym("v"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("cnt")]],
            [sym("c2"), sym("val"), sym("xs")],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("cnt")],
            [
              sym("let"),
              [
                [
                  sym("hd"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 8n]
                ],
                [
                  sym("tl"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 16n]
                ]
              ],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("v")], 5n], [sym("+"), 16n, [sym("*"), sym("i"), 8n]]],
                [sym("val->i64"), sym("hd")]
              ],
              [sym("set!"), sym("c2"), sym("tl")]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [
            sym("let"),
            [
              [sym("rv"), sym("val"), [sym("call"), "rt_acr_pmap_vec", sym("fn"), sym("v")]],
              [sym("acc"), sym("val"), [null]],
              [sym("k"), sym("i64"), [sym("-"), sym("cnt"), 1n]]
            ],
            [
              sym("while"),
              [sym(">="), sym("k"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("el"),
                    sym("val"),
                    [
                      sym("loadx"),
                      sym("val"),
                      [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("rv")], 5n]],
                      sym("k"),
                      8n,
                      16n
                    ]
                  ]
                ],
                [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("el"), sym("acc")]]
              ],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("ret"), sym("acc")]
          ]
        ]
      ]
    ]
  ];
}

/** Provide the parallel map-reduce entry point. */
// local
function xaAcrParFoldAbi(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_pfold",
      [
        [sym("map_fn"), sym("val")],
        [sym("combine"), sym("val")],
        [sym("init"), sym("val")],
        [sym("xs"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), [sym("val->i64"), sym("map_fn")], 7n], 4n],
          [sym("!="), [sym("and"), [sym("val->i64"), sym("combine")], 7n], 4n]
        ],
        [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]
      ],
      [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("map_fn")]],
      [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("combine")]],
      [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("init")]],
      [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("xs")]],
      [sym("if"), [sym("=="), [sym("val->i64"), sym("xs")], 7n], [sym("ret"), sym("init")]],
      [
        sym("let"),
        [
          [sym("is_list"), sym("i64"), 0n],
          [sym("sub"), sym("i64"), 0n],
          [sym("n"), sym("i64"), 0n],
          [sym("wx"), sym("i64"), [sym("val->i64"), sym("xs")]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("and"), sym("wx"), 7n], 1n],
          [
            sym("let"),
            [[sym("cur"), sym("val"), sym("xs")]],
            [sym("set!"), sym("is_list"), 1n],
            [
              sym("while"),
              [sym("!="), [sym("val->i64"), sym("cur")], 7n],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
                [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
              ],
              [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
              [
                sym("set!"),
                sym("cur"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("wx"), 7n], 5n],
            [
              sym("progn"),
              [
                sym("set!"),
                sym("sub"),
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5n]], 0n], 248n]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("sub"), 104n],
                  [sym("=="), sym("sub"), 136n],
                  [sym("=="), sym("sub"), 56n],
                  [sym("=="), sym("sub"), 88n],
                  [sym("=="), sym("sub"), 184n],
                  [sym("=="), sym("sub"), 248n]
                ],
                [sym("set!"), sym("n"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5n]], 8n]],
                [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
              ]
            ],
            [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
          ]
        ],
        [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), sym("init")]],
        [
          sym("if"),
          [sym("or"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym("<"), sym("n"), 64n]],
          [
            sym("let*"),
            [
              [sym("k0"), sym("i64"), [sym("shr"), sym("n"), 5n]],
              [
                sym("nchunks"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("<"), sym("k0"), 1n],
                  1n,
                  [sym("if"), [sym(">"), sym("k0"), 4096n], 4096n, sym("k0")]
                ]
              ],
              [sym("c"), sym("i64"), 0n],
              [sym("idx"), sym("i64"), 0n],
              [sym("cur"), sym("val"), sym("xs")],
              [sym("total"), sym("val"), sym("init")],
              [sym("av1"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1n]],
              [sym("av2"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 2n]]
            ],
            [
              sym("while"),
              [sym("<"), sym("c"), sym("nchunks")],
              [
                sym("let"),
                [
                  [
                    sym("hi"),
                    sym("i64"),
                    [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1n], sym("n")], sym("nchunks")]
                  ],
                  [sym("cacc"), sym("val"), sym("init")]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("idx"), sym("hi")],
                  [sym("call-void"), "rt_w1s_sb_tick"],
                  [
                    sym("let"),
                    [[sym("el"), sym("val"), [null]]],
                    [
                      sym("if"),
                      [sym("!="), sym("is_list"), 0n],
                      [
                        sym("progn"),
                        [
                          sym("set!"),
                          sym("el"),
                          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                        ],
                        [
                          sym("set!"),
                          sym("cur"),
                          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
                        ]
                      ],
                      [sym("set!"), sym("el"), [sym("call"), "rt_w2p_coll_elem", sym("xs"), sym("idx")]]
                    ],
                    [
                      sym("call-void"),
                      "rt_rem_slot",
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("av1")], 5n], 16n],
                      [sym("val->i64"), sym("el")]
                    ],
                    [
                      sym("let"),
                      [[sym("mv"), sym("val"), [sym("call"), "rt_call_clo_task_vec", sym("map_fn"), sym("av1")]]],
                      [
                        sym("call-void"),
                        "rt_rem_slot",
                        [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 16n],
                        [sym("val->i64"), sym("cacc")]
                      ],
                      [
                        sym("call-void"),
                        "rt_rem_slot",
                        [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 24n],
                        [sym("val->i64"), sym("mv")]
                      ],
                      [sym("set!"), sym("cacc"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]]
                    ]
                  ],
                  [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("c"), 0n],
                  [sym("set!"), sym("total"), sym("cacc")],
                  [
                    sym("progn"),
                    [
                      sym("call-void"),
                      "rt_rem_slot",
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 16n],
                      [sym("val->i64"), sym("total")]
                    ],
                    [
                      sym("call-void"),
                      "rt_rem_slot",
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 24n],
                      [sym("val->i64"), sym("cacc")]
                    ],
                    [sym("set!"), sym("total"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]]
                  ]
                ]
              ],
              [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
            ],
            [sym("ret"), sym("total")]
          ]
        ],
        [sym("call-void"), "rt_acr_ensure_sched"],
        [
          sym("let"),
          [[sym("coll"), sym("val"), sym("xs")]],
          [
            sym("if"),
            [sym("!="), sym("is_list"), 0n],
            [
              sym("let"),
              [
                [sym("v"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                [sym("c2"), sym("val"), sym("xs")],
                [sym("i"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("n")],
                [
                  sym("let"),
                  [
                    [
                      sym("hd"),
                      sym("val"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 8n]
                    ],
                    [
                      sym("tl"),
                      sym("val"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 16n]
                    ]
                  ],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("v")], 5n], [sym("+"), 16n, [sym("*"), sym("i"), 8n]]],
                    [sym("val->i64"), sym("hd")]
                  ],
                  [sym("set!"), sym("c2"), sym("tl")]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("set!"), sym("coll"), sym("v")],
              [sym("set!"), sym("sub"), 104n]
            ]
          ],
          [
            sym("tailcall"),
            "rt_acr_pfold_par",
            sym("map_fn"),
            sym("combine"),
            sym("init"),
            sym("coll"),
            sym("n"),
            sym("sub")
          ]
        ]
      ]
    ]
  ];
}

/** Provide the chunk-group distribution of a large pfold. */
// local
function xaAcrParFoldPar(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_pfold_par",
      [
        [sym("map_fn"), sym("val")],
        [sym("combine"), sym("val")],
        [sym("init"), sym("val")],
        [sym("coll"), sym("val")],
        [sym("n"), sym("i64")],
        [sym("sub"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("nw"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]
          ],
          [sym("max_g0"), sym("i64"), [sym("shl"), sym("nw"), 2n]],
          [
            sym("max_g"),
            sym("i64"),
            [
              sym("if"),
              [sym("<"), sym("max_g0"), 2n],
              2n,
              [sym("if"), [sym(">"), sym("max_g0"), 256n], 256n, sym("max_g0")]
            ]
          ],
          [sym("k0"), sym("i64"), [sym("shr"), sym("n"), 5n]],
          [
            sym("nchunks"),
            sym("i64"),
            [
              sym("if"),
              [sym("<"), sym("k0"), 1n],
              1n,
              [sym("if"), [sym(">"), sym("k0"), 4096n], 4096n, sym("k0")]
            ]
          ],
          [
            sym("ngroups"),
            sym("i64"),
            [sym("if"), [sym(">"), sym("nchunks"), sym("max_g")], sym("max_g"), sym("nchunks")]
          ],
          [sym("gfuts"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("ngroups")]],
          [sym("g"), sym("i64"), 1n]
        ],
        [
          sym("while"),
          [sym("<"), sym("g"), sym("ngroups")],
          [
            sym("let*"),
            [
              [sym("c_lo"), sym("i64"), [sym("udiv"), [sym("*"), sym("g"), sym("nchunks")], sym("ngroups")]],
              [
                sym("c_hi"),
                sym("i64"),
                [sym("udiv"), [sym("*"), [sym("+"), sym("g"), 1n], sym("nchunks")], sym("ngroups")]
              ],
              [sym("e_lo"), sym("i64"), [sym("udiv"), [sym("*"), sym("c_lo"), sym("n")], sym("nchunks")]],
              [sym("g_coll"), sym("val"), sym("coll")],
              [sym("base"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 104n],
              [
                sym("progn"),
                [
                  sym("set!"),
                  sym("g_coll"),
                  [
                    sym("call"),
                    "rt_acr_par_slice_vec",
                    sym("coll"),
                    sym("e_lo"),
                    [sym("udiv"), [sym("*"), sym("c_hi"), sym("n")], sym("nchunks")]
                  ]
                ],
                [sym("set!"), sym("base"), sym("e_lo")]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("gclo"),
                  sym("val"),
                  [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_acr_pfold_group_entry"], 0n, 9n, [null]]
                ]
              ],
              [
                sym("store"),
                sym("val"),
                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("gclo")], 4n]],
                72n,
                [sym("fix-word"), [sym("shl"), sym("c_lo"), 3n]]
              ],
              [
                sym("store"),
                sym("val"),
                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("gclo")], 4n]],
                80n,
                [sym("fix-word"), [sym("shl"), sym("c_hi"), 3n]]
              ],
              [
                sym("store"),
                sym("val"),
                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("gclo")], 4n]],
                88n,
                [sym("fix-word"), [sym("shl"), sym("n"), 3n]]
              ],
              [
                sym("store"),
                sym("val"),
                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("gclo")], 4n]],
                96n,
                [sym("fix-word"), [sym("shl"), sym("nchunks"), 3n]]
              ],
              [
                sym("store"),
                sym("val"),
                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("gclo")], 4n]],
                104n,
                [sym("fix-word"), [sym("shl"), sym("base"), 3n]]
              ],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("gclo")], 4n], 40n],
                [sym("val->i64"), sym("map_fn")]
              ],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("gclo")], 4n], 48n],
                [sym("val->i64"), sym("combine")]
              ],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("gclo")], 4n], 56n],
                [sym("val->i64"), sym("init")]
              ],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("gclo")], 4n], 64n],
                [sym("val->i64"), sym("g_coll")]
              ],
              [
                sym("let"),
                [[sym("f"), sym("val"), [sym("call"), "rt_acr_future", sym("gclo")]]],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [
                    sym("+"),
                    [sym("-"), [sym("val->i64"), sym("gfuts")], 5n],
                    [sym("+"), 16n, [sym("*"), sym("g"), 8n]]
                  ],
                  [sym("val->i64"), sym("f")]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("g"), [sym("+"), sym("g"), 1n]]
        ],
        [
          sym("let"),
          [
            [sym("acc"), sym("val"), sym("init")],
            [sym("av2"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 2n]],
            [sym("c"), sym("i64"), 0n],
            [sym("c0_hi"), sym("i64"), [sym("udiv"), sym("nchunks"), sym("ngroups")]]
          ],
          [
            sym("while"),
            [sym("<"), sym("c"), sym("c0_hi")],
            [
              sym("let"),
              [
                [
                  sym("r"),
                  sym("val"),
                  [
                    sym("call"),
                    "rt_acr_pfold_chunk_inline",
                    sym("map_fn"),
                    sym("combine"),
                    sym("init"),
                    sym("coll"),
                    sym("sub"),
                    [sym("udiv"), [sym("*"), sym("c"), sym("n")], sym("nchunks")],
                    [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1n], sym("n")], sym("nchunks")]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("c"), 0n],
                [sym("set!"), sym("acc"), sym("r")],
                [
                  sym("progn"),
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 16n],
                    [sym("val->i64"), sym("acc")]
                  ],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 24n],
                    [sym("val->i64"), sym("r")]
                  ],
                  [sym("set!"), sym("acc"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]]
                ]
              ]
            ],
            [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
          ],
          [
            sym("let"),
            [[sym("gi"), sym("i64"), 1n]],
            [
              sym("while"),
              [sym("<"), sym("gi"), sym("ngroups")],
              [
                sym("let*"),
                [
                  [
                    sym("rv"),
                    sym("val"),
                    [
                      sym("call"),
                      "rt_acr_force",
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("gfuts")], 5n]],
                        sym("gi"),
                        8n,
                        16n
                      ]
                    ]
                  ],
                  [
                    sym("k"),
                    sym("i64"),
                    [
                      sym("sar"),
                      [
                        sym("val->i64"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("rv")], 5n]], 16n]
                      ],
                      3n
                    ]
                  ],
                  [
                    sym("m"),
                    sym("i64"),
                    [
                      sym("-"),
                      [sym("udiv"), [sym("*"), [sym("+"), sym("gi"), 1n], sym("nchunks")], sym("ngroups")],
                      [sym("udiv"), [sym("*"), sym("gi"), sym("nchunks")], sym("ngroups")]
                    ]
                  ],
                  [sym("j"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("j"), sym("k")],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 16n],
                    [sym("val->i64"), sym("acc")]
                  ],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 24n],
                    [
                      sym("val->i64"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("rv")], 5n]],
                        [sym("+"), sym("j"), 2n],
                        8n,
                        16n
                      ]
                    ]
                  ],
                  [sym("set!"), sym("acc"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("k"), sym("m")],
                  [
                    sym("let*"),
                    [
                      [
                        sym("err"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("rv")], 5n]], 24n]
                      ],
                      [
                        sym("emsg"),
                        sym("val"),
                        [
                          sym("if"),
                          [sym("=="), [sym("and"), [sym("val->i64"), sym("err")], 7n], 2n],
                          sym("err"),
                          [sym("call"), "rt_b_format_sexp", sym("err")]
                        ]
                      ]
                    ],
                    [sym("call-void"), "rt_fatal_str", sym("emsg")],
                    [sym("ret"), [null]]
                  ]
                ]
              ],
              [sym("set!"), sym("gi"), [sym("+"), sym("gi"), 1n]]
            ]
          ],
          [sym("ret"), sym("acc")]
        ]
      ]
    ]
  ];
}

/** Provide the per-chunk folds of a large pfold. */
// local
function xaAcrParFoldChunks(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_pfold_group_entry",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("self"), sym("val"), [sym("clo-self")]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4n]]],
          [sym("map_fn"), sym("val"), [sym("load"), sym("val"), sym("sp"), 40n]],
          [sym("comb"), sym("val"), [sym("load"), sym("val"), sym("sp"), 48n]],
          [sym("init"), sym("val"), [sym("load"), sym("val"), sym("sp"), 56n]],
          [sym("coll"), sym("val"), [sym("load"), sym("val"), sym("sp"), 64n]],
          [
            sym("c_lo"),
            sym("i64"),
            [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 72n]], 3n]
          ],
          [
            sym("c_hi"),
            sym("i64"),
            [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 80n]], 3n]
          ],
          [
            sym("n"),
            sym("i64"),
            [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 88n]], 3n]
          ],
          [
            sym("nchunks"),
            sym("i64"),
            [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 96n]], 3n]
          ],
          [
            sym("base"),
            sym("i64"),
            [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 104n]], 3n]
          ],
          [
            sym("out"),
            sym("val"),
            [sym("call"), "rt_w2p_alloc_vec_nil", [sym("+"), [sym("-"), sym("c_hi"), sym("c_lo")], 2n]]
          ],
          [sym("c"), sym("i64"), sym("c_lo")],
          [sym("k"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("c"), sym("c_hi")],
          [
            sym("let"),
            [
              [
                sym("cclo"),
                sym("val"),
                [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_pfold_chunk_entry"], 0n, 6n, [null]]
              ]
            ],
            [
              sym("store"),
              sym("val"),
              [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cclo")], 4n]],
              72n,
              [
                sym("fix-word"),
                [
                  sym("shl"),
                  [sym("-"), [sym("udiv"), [sym("*"), sym("c"), sym("n")], sym("nchunks")], sym("base")],
                  3n
                ]
              ]
            ],
            [
              sym("store"),
              sym("val"),
              [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cclo")], 4n]],
              80n,
              [
                sym("fix-word"),
                [
                  sym("shl"),
                  [
                    sym("-"),
                    [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1n], sym("n")], sym("nchunks")],
                    sym("base")
                  ],
                  3n
                ]
              ]
            ],
            [
              sym("call-void"),
              "rt_rem_slot",
              [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4n], 40n],
              [sym("val->i64"), sym("map_fn")]
            ],
            [
              sym("call-void"),
              "rt_rem_slot",
              [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4n], 48n],
              [sym("val->i64"), sym("comb")]
            ],
            [
              sym("call-void"),
              "rt_rem_slot",
              [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4n], 56n],
              [sym("val->i64"), sym("init")]
            ],
            [
              sym("call-void"),
              "rt_rem_slot",
              [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4n], 64n],
              [sym("val->i64"), sym("coll")]
            ],
            [
              sym("let*"),
              [
                [sym("res"), sym("val"), [sym("call-rt"), "rt_b_xa_try", sym("cclo")]],
                [
                  sym("tag"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res")], 5n]], 16n]
                ],
                [
                  sym("payload"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res")], 5n]], 24n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w2p_is_ok_sym", sym("tag")], 0n],
                [
                  sym("progn"),
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], 24n],
                    [sym("val->i64"), sym("payload")]
                  ],
                  [sym("set!"), sym("c"), sym("c_hi")]
                ],
                [
                  sym("progn"),
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], [sym("+"), 32n, [sym("*"), sym("k"), 8n]]],
                    [sym("val->i64"), sym("payload")]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]],
                  [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
                ]
              ]
            ]
          ]
        ],
        [
          sym("store"),
          sym("val"),
          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("out")], 5n]],
          16n,
          [sym("fix-word"), [sym("shl"), sym("k"), 3n]]
        ],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_pfold_chunk_inline",
      [
        [sym("map_fn"), sym("val")],
        [sym("combine"), sym("val")],
        [sym("init"), sym("val")],
        [sym("coll"), sym("val")],
        [sym("sub"), sym("i64")],
        [sym("lo"), sym("i64")],
        [sym("hi"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("acc"), sym("val"), sym("init")],
          [sym("av1"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1n]],
          [sym("av2"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 2n]],
          [sym("i"), sym("i64"), sym("lo")]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("hi")],
          [
            sym("let"),
            [
              [
                sym("el"),
                sym("val"),
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 104n],
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("coll")], 5n]],
                    sym("i"),
                    8n,
                    16n
                  ],
                  [sym("call"), "rt_w2p_coll_elem", sym("coll"), sym("i")]
                ]
              ]
            ],
            [
              sym("call-void"),
              "rt_rem_slot",
              [sym("+"), [sym("-"), [sym("val->i64"), sym("av1")], 5n], 16n],
              [sym("val->i64"), sym("el")]
            ],
            [
              sym("let"),
              [[sym("mv"), sym("val"), [sym("call"), "rt_call_clo_task_vec", sym("map_fn"), sym("av1")]]],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 16n],
                [sym("val->i64"), sym("acc")]
              ],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 24n],
                [sym("val->i64"), sym("mv")]
              ],
              [sym("set!"), sym("acc"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("acc")]
      ]
    ]
  ];
}

/** Provide the parallel thunk-vector entry point. */
// local
function xaAcrParRunAbi(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_par_run",
      [[sym("thunks"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("wt"), sym("i64"), [sym("val->i64"), sym("thunks")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wt"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wt"), 5n]], 0n], 248n],
              104n
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
        ],
        [sym("call-void"), "rt_ext_bytes_prescan_no_host", sym("wt")],
        [
          sym("let"),
          [
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wt"), 5n]], 8n]],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let"),
              [
                [
                  sym("th"),
                  sym("val"),
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5n]],
                    sym("i"),
                    8n,
                    16n
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("th")], 7n], 4n],
                [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), [sym("call"), "rt_w2p_alloc_vec_nil", 0n]]],
          [
            sym("if"),
            [sym("or"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym("=="), sym("n"), 1n]],
            [
              sym("let"),
              [
                [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                [sym("k"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("k"), sym("n")],
                [sym("call-void"), "rt_w1s_sb_tick"],
                [
                  sym("let*"),
                  [
                    [
                      sym("th"),
                      sym("val"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5n]],
                        sym("k"),
                        8n,
                        16n
                      ]
                    ],
                    [sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task", sym("th"), 0n, 0n]]
                  ],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], [sym("+"), 16n, [sym("*"), sym("k"), 8n]]],
                    [sym("val->i64"), sym("rv")]
                  ]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
              ],
              [sym("ret"), sym("out")]
            ]
          ],
          [sym("call-void"), "rt_acr_ensure_sched"],
          [
            sym("let*"),
            [
              [
                sym("nw"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]
              ],
              [sym("max_dir0"), sym("i64"), [sym("shl"), sym("nw"), 2n]],
              [
                sym("max_dir"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("<"), sym("max_dir0"), 16n],
                  16n,
                  [sym("if"), [sym(">"), sym("max_dir0"), 256n], 256n, sym("max_dir0")]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<="), sym("n"), sym("max_dir")],
              [
                sym("let"),
                [
                  [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                  [sym("k"), sym("i64"), 1n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("n")],
                  [
                    sym("let*"),
                    [
                      [
                        sym("th"),
                        sym("val"),
                        [
                          sym("loadx"),
                          sym("val"),
                          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5n]],
                          sym("k"),
                          8n,
                          16n
                        ]
                      ],
                      [sym("f"), sym("val"), [sym("call"), "rt_acr_future", sym("th")]]
                    ],
                    [
                      sym("call-void"),
                      "rt_rem_slot",
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], [sym("+"), 16n, [sym("*"), sym("k"), 8n]]],
                      [sym("val->i64"), sym("f")]
                    ]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [
                  sym("let*"),
                  [
                    [
                      sym("th0"),
                      sym("val"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5n]], 16n]
                    ],
                    [sym("r0"), sym("val"), [sym("call"), "rt_call_clo_task", sym("th0"), 0n, 0n]]
                  ],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], 16n],
                    [sym("val->i64"), sym("r0")]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("m"), sym("i64"), 1n]],
                  [
                    sym("while"),
                    [sym("<"), sym("m"), sym("n")],
                    [
                      sym("let*"),
                      [
                        [
                          sym("f"),
                          sym("val"),
                          [
                            sym("loadx"),
                            sym("val"),
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("out")], 5n]],
                            sym("m"),
                            8n,
                            16n
                          ]
                        ],
                        [sym("rm"), sym("val"), [sym("call"), "rt_acr_force", sym("f")]]
                      ],
                      [
                        sym("call-void"),
                        "rt_rem_slot",
                        [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], [sym("+"), 16n, [sym("*"), sym("m"), 8n]]],
                        [sym("val->i64"), sym("rm")]
                      ]
                    ],
                    [sym("set!"), sym("m"), [sym("+"), sym("m"), 1n]]
                  ]
                ],
                [sym("ret"), sym("out")]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("nchunks"), sym("i64"), sym("max_dir")],
                [sym("cfuts"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("nchunks")]],
                [sym("c"), sym("i64"), 1n]
              ],
              [
                sym("while"),
                [sym("<"), sym("c"), sym("nchunks")],
                [
                  sym("let*"),
                  [
                    [sym("lo"), sym("i64"), [sym("udiv"), [sym("*"), sym("c"), sym("n")], sym("nchunks")]],
                    [
                      sym("hi"),
                      sym("i64"),
                      [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1n], sym("n")], sym("nchunks")]
                    ],
                    [
                      sym("subv"),
                      sym("val"),
                      [sym("call"), "rt_acr_par_slice_vec", sym("thunks"), sym("lo"), sym("hi")]
                    ],
                    [
                      sym("cclo"),
                      sym("val"),
                      [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_acr_par_run_chunk_entry"], 0n, 1n, [null]]
                    ]
                  ],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4n], 40n],
                    [sym("val->i64"), sym("subv")]
                  ],
                  [
                    sym("let"),
                    [[sym("f"), sym("val"), [sym("call"), "rt_acr_future", sym("cclo")]]],
                    [
                      sym("call-void"),
                      "rt_rem_slot",
                      [
                        sym("+"),
                        [sym("-"), [sym("val->i64"), sym("cfuts")], 5n],
                        [sym("+"), 16n, [sym("*"), sym("c"), 8n]]
                      ],
                      [sym("val->i64"), sym("f")]
                    ]
                  ]
                ],
                [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
              ],
              [
                sym("let*"),
                [
                  [sym("hi0"), sym("i64"), [sym("udiv"), sym("n"), sym("nchunks")]],
                  [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                  [sym("k"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("hi0")],
                  [
                    sym("let*"),
                    [
                      [
                        sym("th"),
                        sym("val"),
                        [
                          sym("loadx"),
                          sym("val"),
                          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5n]],
                          sym("k"),
                          8n,
                          16n
                        ]
                      ],
                      [sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task", sym("th"), 0n, 0n]]
                    ],
                    [
                      sym("call-void"),
                      "rt_rem_slot",
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], [sym("+"), 16n, [sym("*"), sym("k"), 8n]]],
                      [sym("val->i64"), sym("rv")]
                    ]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [
                  sym("let"),
                  [[sym("wp"), sym("i64"), sym("hi0")], [sym("ci"), sym("i64"), 1n]],
                  [
                    sym("while"),
                    [sym("<"), sym("ci"), sym("nchunks")],
                    [
                      sym("let*"),
                      [
                        [
                          sym("f"),
                          sym("val"),
                          [
                            sym("loadx"),
                            sym("val"),
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cfuts")], 5n]],
                            sym("ci"),
                            8n,
                            16n
                          ]
                        ],
                        [sym("subres"), sym("val"), [sym("call"), "rt_acr_force", sym("f")]],
                        [
                          sym("sn"),
                          sym("i64"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subres")], 5n]], 8n]
                        ],
                        [sym("si"), sym("i64"), 0n]
                      ],
                      [
                        sym("while"),
                        [sym("<"), sym("si"), sym("sn")],
                        [
                          sym("let"),
                          [
                            [
                              sym("el"),
                              sym("val"),
                              [
                                sym("loadx"),
                                sym("val"),
                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subres")], 5n]],
                                sym("si"),
                                8n,
                                16n
                              ]
                            ]
                          ],
                          [
                            sym("call-void"),
                            "rt_rem_slot",
                            [
                              sym("+"),
                              [sym("-"), [sym("val->i64"), sym("out")], 5n],
                              [sym("+"), 16n, [sym("*"), sym("wp"), 8n]]
                            ],
                            [sym("val->i64"), sym("el")]
                          ]
                        ],
                        [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1n]],
                        [sym("set!"), sym("si"), [sym("+"), sym("si"), 1n]]
                      ]
                    ],
                    [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1n]]
                  ]
                ],
                [sym("ret"), sym("out")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Return the public structured-parallelism ABI routines in manifest order. */
// local
function xaAcrParAbiRoutines(): unknown {
  return xaAppendFast(
    xaAcrParFutureAbi(),
    xaAppendFast(
      xaAcrParMapAbi(),
      xaAppendFast(
        xaAcrParFoldAbi(),
        xaAppendFast(xaAcrParFoldPar(), xaAppendFast(xaAcrParFoldChunks(), xaAcrParRunAbi()))
      )
    )
  );
}

/** Return the complete list of trusted Alien-S v2 forms for the ACR structured parallelism module. */
export function xaAcrParForms(): unknown {
  return xaAcrParConcat([xaAcrParDataForms(), xaAcrParHelperRoutines(), xaAcrParAbiRoutines()]);
}

/** Return the exact signature allowlist matching every (routine ...) in xa-acr-par-forms. */
export function xaAcrParExpectedSigs(): unknown {
  return [
    ["rt_acr_par_spawn_green", ["val"], ["i64"]],
    ["rt_acr_par_fut_worker", null, ["val"]],
    ["rt_acr_par_owner_key", null, ["i64"]],
    ["rt_acr_par_can_cache", ["i64", "i64"], ["i64"]],
    ["rt_acr_par_cache_and_free", ["val", "val", "i64", "i64"], ["val"]],
    ["rt_acr_par_run_chunk_entry", null, ["val"]],
    ["rt_acr_par_slice_vec", ["val", "i64", "i64"], ["val"]],
    ["rt_acr_future", ["val"], ["val"]],
    ["rt_acr_force", ["val"], ["val"]],
    ["rt_acr_pmap_vec", ["val", "val"], ["val"]],
    ["rt_acr_pmap", ["val", "val"], ["val"]],
    ["rt_acr_pfold", ["val", "val", "val", "val"], ["val"]],
    ["rt_acr_pfold_par", ["val", "val", "val", "val", "i64", "i64"], ["val"]],
    ["rt_acr_pfold_group_entry", null, ["val"]],
    ["rt_acr_pfold_chunk_inline", ["val", "val", "val", "val", "i64", "i64", "i64"], ["val"]],
    ["rt_acr_par_run", ["val"], ["val"]]
  ];
}

/** Extend fn-lbl-map with first-class ACR parallel builtin closure mappings. */
export function xaAcrParBcloFnLbls(fnLblMap: unknown): unknown {
  const __th_1 = fnLblMap;
  const __th_2 = xaSbPut("__acr_b_future", ["rt_acr_future", "rt_acr_clo_future", 1n], __th_1);
  const __th_3 = xaSbPut("__acr_b_force", ["rt_acr_force", "rt_acr_clo_force", 1n], __th_2);
  const __th_4 = xaSbPut("__acr_b_pmap", ["rt_acr_pmap", "rt_acr_clo_pmap", 2n], __th_3);
  const __th_5 = xaSbPut("__acr_b_pmap_vec", ["rt_acr_pmap_vec", "rt_acr_clo_pmap_vec", 2n], __th_4);
  const __th_6 = xaSbPut("__acr_b_pfold", ["rt_acr_pfold", "rt_acr_clo_pfold", 4n], __th_5);
  return xaSbPut("__acr_b_par_run", ["rt_acr_par_run", "rt_acr_clo_par_run", 1n], __th_6);
}

