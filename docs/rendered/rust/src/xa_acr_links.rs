// [Alien pure view (rust) | 32 fns, 0 structs | 0 effectful]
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

/// Return static AIR (data ...) forms for supervision exit symbols and error diagnostics.
pub fn xa_acr_links_data_forms() -> Val {
    vec![
        vec![sym("data"), "acr_d_sym_exit", "string", "exit"],
        vec![sym("data"), "acr_d_sym_kill", "string", "kill"],
        vec![sym("data"), "acr_d_msg_noproc", "string", "link: target process does not exist\n"],
        vec![sym("data"), "acr_d_msg_killed", "string", "actor exited by signal\n"]
    ]
}

/// Collect the locked link-list operations that manage peer pins and in-flight nodes.
// local
fn xa_acr_links_link_nodes() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_otp_link_has_locked",
            vec![vec![sym("act"), sym("i64")], vec![sym("peer"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 176]]],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], sym("peer")],
                        vec![sym("ret"), 1]
                    ],
                    vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_otp_link_remove_locked",
            vec![vec![sym("act"), sym("i64")], vec![sym("peer"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 176]],
                    vec![sym("prev"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], sym("peer")],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("prev"), 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 176, sym("nxt")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 8, sym("nxt")]
                                ],
                                vec![sym("call-void"), "rt_w2p_mon_free", sym("cur")],
                                vec![sym("call-void"), "rt_acr_desc_release", sym("peer")],
                                vec![sym("ret"), 1]
                            ]
                        ],
                        vec![sym("set!"), sym("prev"), sym("cur")],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_otp_link_remove_lid_locked",
            vec![vec![sym("act"), sym("i64")], vec![sym("lid"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 176]],
                    vec![sym("prev"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]],
                            vec![sym("praw"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                            vec![sym("peer"), sym("i64"), vec![sym("and"), sym("praw"), -2]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("peer"), 0],
                                vec![
                                    sym("=="),
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 0], 4294967295],
                                    sym("lid")
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("praw"), 1], 0], vec![sym("ret"), 2]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("prev"), 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 176, sym("nxt")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 8, sym("nxt")]
                                ],
                                vec![sym("call-void"), "rt_w2p_mon_free", sym("cur")],
                                vec![sym("call-void"), "rt_acr_desc_release", sym("peer")],
                                vec![sym("ret"), 1]
                            ]
                        ],
                        vec![sym("set!"), sym("prev"), sym("cur")],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_otp_link_mark_locked",
            vec![vec![sym("act"), sym("i64")], vec![sym("peer"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 176]]],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], sym("peer")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("cur")],
                                0,
                                vec![sym("or"), sym("peer"), 1]
                            ],
                            vec![sym("ret"), 1]
                        ]
                    ],
                    vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_otp_link_unmark_locked",
            vec![vec![sym("act"), sym("i64")], vec![sym("peer"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 176]],
                    vec![sym("prev"), sym("i64"), 0],
                    vec![sym("tag"), sym("i64"), vec![sym("or"), sym("peer"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], sym("tag")],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("prev"), 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 176, sym("nxt")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 8, sym("nxt")]
                                ],
                                vec![sym("call-void"), "rt_w2p_mon_free", sym("cur")],
                                vec![sym("call-void"), "rt_acr_desc_release", sym("peer")],
                                vec![sym("ret"), 1]
                            ]
                        ],
                        vec![sym("set!"), sym("prev"), sym("cur")],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Collect helpers to force a local exit or deliver a detached exit message.
// local
fn xa_acr_links_exit_delivery() -> Val {
    vec![vec![sym("routine"), "rt_acr_otp_force_exit", vec![vec![sym("target"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![
        sym("let"),
        vec![
            vec![
                sym("widx"),
                sym("i64"),
                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 8]
            ]
        ],
        vec![sym("if"), vec![sym("<"), sym("widx"), 0], vec![sym("ret")]],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("warr"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_workers_ptr"]],
                        0
                    ]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("warr"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![
                    vec![sym("mlk"), sym("i64"), vec![sym("+"), sym("target"), 64]],
                    vec![sym("w"), sym("i64"), 0],
                    vec![sym("need_wake"), sym("i64"), 0],
                    vec![sym("pushed"), sym("i64"), 0],
                    vec![sym("marked"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("mlk")],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 88], 0],
                    vec![
                        sym("progn"),
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 192, 2],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("tc"),
                                    sym("i64"),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 32]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("tc"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("job"),
                                            sym("i64"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122984]], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("job"), 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("child_pid"),
                                                    sym("i64"),
                                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("job")], 120]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("child_pid"), 1],
                                                vec![sym("sys-void"), sym("kill"), sym("child_pid"), 9]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("marked"), 1],
                        vec![
                            sym("set!"),
                            sym("widx"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 8]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("widx"), 0],
                            vec![
                                sym("while"),
                                vec![sym("=="), 1, 1],
                                vec![sym("set!"), sym("w"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("widx"), 192]]],
                                vec![sym("call-void"), "rt_spin_lock", sym("w")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("widx2"),
                                            sym("i64"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 8]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("widx2"), sym("widx")],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 16], 4],
                                                vec![
                                                    sym("let-mv"),
                                                    vec![vec![sym("_old_fe"), sym("i64")], vec![sym("fe_ok"), sym("b1")]],
                                                    vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 16, 4, 0],
                                                    vec![
                                                        sym("if"),
                                                        sym("fe_ok"),
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("target")],
                                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 128, 0],
                                                            vec![sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("target")],
                                                            vec![sym("set!"), sym("pushed"), 1],
                                                            vec![sym("set!"), sym("need_wake"), vec![sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("call-void"), "rt_spin_unlock", sym("w")],
                                            vec![sym("break")]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_spin_unlock", sym("w")],
                                            vec![sym("set!"), sym("widx"), sym("widx2")],
                                            vec![sym("if"), vec![sym("<"), sym("widx"), 0], vec![sym("break")]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("mlk")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("need_wake"), 0],
                    vec![sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("need_wake")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("pushed"), 0],
                        vec![sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("marked"), 0],
                    vec![sym("call-void"), "rt_acr_reactor_cancel_actor", sym("target")]
                ]
            ]
        ]
    ]], vec![
        sym("routine"),
        "rt_acr_otp_deliver_exit_sym",
        vec![
            vec![sym("dst_act"), sym("i64")],
            vec![sym("raw_pid"), sym("i64")],
            vec![sym("kind"), sym("i64")]
        ],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("enc"), sym("i64"), vec![sym("call"), "rt_w2p_msg_alloc", 0]]],
            vec![sym("if"), vec![sym("=="), sym("enc"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("enc"), 24]]],
                    vec![sym("plen"), sym("i64"), 33]
                ],
                vec![sym("store"), sym("i8"), sym("p"), 0, vec![sym("trunc"), sym("i8"), 5]],
                vec![sym("store"), sym("i8"), sym("p"), 1, vec![sym("trunc"), sym("i8"), 4]],
                vec![sym("store"), sym("i32"), sym("p"), 2, vec![sym("trunc"), sym("i32"), 4]],
                vec![sym("store"), sym("i8"), sym("p"), 6, vec![sym("trunc"), sym("i8"), 101]],
                vec![sym("store"), sym("i8"), sym("p"), 7, vec![sym("trunc"), sym("i8"), 120]],
                vec![sym("store"), sym("i8"), sym("p"), 8, vec![sym("trunc"), sym("i8"), 105]],
                vec![sym("store"), sym("i8"), sym("p"), 9, vec![sym("trunc"), sym("i8"), 116]],
                vec![sym("store"), sym("i8"), sym("p"), 10, vec![sym("trunc"), sym("i8"), 5]],
                vec![sym("store"), sym("i8"), sym("p"), 11, vec![sym("trunc"), sym("i8"), 8]],
                vec![sym("store"), sym("i64"), sym("p"), 12, sym("raw_pid")],
                vec![sym("store"), sym("i8"), sym("p"), 20, vec![sym("trunc"), sym("i8"), 5]],
                vec![sym("store"), sym("i8"), sym("p"), 21, vec![sym("trunc"), sym("i8"), 4]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("kind"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i32"), sym("p"), 22, vec![sym("trunc"), sym("i32"), 6]],
                        vec![sym("store"), sym("i8"), sym("p"), 26, vec![sym("trunc"), sym("i8"), 110]],
                        vec![sym("store"), sym("i8"), sym("p"), 27, vec![sym("trunc"), sym("i8"), 111]],
                        vec![sym("store"), sym("i8"), sym("p"), 28, vec![sym("trunc"), sym("i8"), 114]],
                        vec![sym("store"), sym("i8"), sym("p"), 29, vec![sym("trunc"), sym("i8"), 109]],
                        vec![sym("store"), sym("i8"), sym("p"), 30, vec![sym("trunc"), sym("i8"), 97]],
                        vec![sym("store"), sym("i8"), sym("p"), 31, vec![sym("trunc"), sym("i8"), 108]],
                        vec![sym("store"), sym("i8"), sym("p"), 32, vec![sym("trunc"), sym("i8"), 0]],
                        vec![sym("set!"), sym("plen"), 33]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("kind"), 3],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i32"), sym("p"), 22, vec![sym("trunc"), sym("i32"), 6]],
                            vec![sym("store"), sym("i8"), sym("p"), 26, vec![sym("trunc"), sym("i8"), 110]],
                            vec![sym("store"), sym("i8"), sym("p"), 27, vec![sym("trunc"), sym("i8"), 111]],
                            vec![sym("store"), sym("i8"), sym("p"), 28, vec![sym("trunc"), sym("i8"), 112]],
                            vec![sym("store"), sym("i8"), sym("p"), 29, vec![sym("trunc"), sym("i8"), 114]],
                            vec![sym("store"), sym("i8"), sym("p"), 30, vec![sym("trunc"), sym("i8"), 111]],
                            vec![sym("store"), sym("i8"), sym("p"), 31, vec![sym("trunc"), sym("i8"), 99]],
                            vec![sym("store"), sym("i8"), sym("p"), 32, vec![sym("trunc"), sym("i8"), 0]],
                            vec![sym("set!"), sym("plen"), 33]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i32"), sym("p"), 22, vec![sym("trunc"), sym("i32"), 5]],
                            vec![sym("store"), sym("i8"), sym("p"), 26, vec![sym("trunc"), sym("i8"), 101]],
                            vec![sym("store"), sym("i8"), sym("p"), 27, vec![sym("trunc"), sym("i8"), 114]],
                            vec![sym("store"), sym("i8"), sym("p"), 28, vec![sym("trunc"), sym("i8"), 114]],
                            vec![sym("store"), sym("i8"), sym("p"), 29, vec![sym("trunc"), sym("i8"), 111]],
                            vec![sym("store"), sym("i8"), sym("p"), 30, vec![sym("trunc"), sym("i8"), 114]],
                            vec![sym("store"), sym("i8"), sym("p"), 31, vec![sym("trunc"), sym("i8"), 0]],
                            vec![sym("set!"), sym("plen"), 32]
                        ]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("enc")], 16, sym("plen")],
                vec![
                    sym("if"),
                    vec![sym("<="), vec![sym("call"), "rt_acr_deliver_msg", sym("dst_act"), sym("enc"), 0], 0],
                    vec![sym("call-void"), "rt_w2p_msg_free", sym("enc")]
                ]
            ]
        ]
    ]]
}

/// Collect local link, unlink, liveness and trap-exit entry points.
// local
fn xa_acr_links_link_api() -> Val {
    vec![vec![sym("routine"), "rt_acr_link", vec![vec![sym("target_pid_val"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_chk_cap", 32], vec![
        sym("let"),
        vec![vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("target_pid_val")]]],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("and"), sym("wp"), 7], 5],
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 5]], 0],
                        248
                    ],
                    72
                ]
            ],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_not_pid"]],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![sym("call-void"), "rt_w2p_enter_multicore"],
        vec![
            sym("let*"),
            vec![
                vec![sym("self_act"), sym("i64"), vec![sym("call"), "rt_acr_current_actor"]],
                vec![
                    sym("raw_pid"),
                    sym("i64"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("target_pid_val")], 5]],
                        8
                    ]
                ],
                vec![sym("dst_node"), sym("i64"), vec![sym("shr"), sym("raw_pid"), 32]],
                vec![sym("dst_local"), sym("i64"), vec![sym("and"), sym("raw_pid"), 4294967295]],
                vec![
                    sym("my_node"),
                    sym("i64"),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("dst_node"), sym("my_node")],
                    vec![sym("=="), sym("dst_node"), 0]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("target"), sym("i64"), vec![sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("target"), sym("self_act")],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_desc_release", sym("target")],
                            vec![sym("ret"), vec![sym("true")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("target"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("n1"), sym("i64"), vec![sym("call"), "rt_w2p_mon_alloc"]],
                                vec![sym("n2"), sym("i64"), vec![sym("call"), "rt_w2p_mon_alloc"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("n1"), 0], vec![sym("=="), sym("n2"), 0]],
                                vec![
                                    sym("progn"),
                                    vec![sym("if"), vec![sym("!="), sym("n1"), 0], vec![sym("call-void"), "rt_w2p_mon_free", sym("n1")]],
                                    vec![sym("if"), vec![sym("!="), sym("n2"), 0], vec![sym("call-void"), "rt_w2p_mon_free", sym("n2")]],
                                    vec![sym("call-void"), "rt_acr_desc_release", sym("target")],
                                    vec![sym("call-void"), "rt_gc_oom"],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("lo"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym("u<"), sym("self_act"), sym("target")], sym("self_act"), sym("target")]
                                    ],
                                    vec![
                                        sym("hi"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym("u<"), sym("self_act"), sym("target")], sym("target"), sym("self_act")]
                                    ],
                                    vec![sym("lo_lk"), sym("i64"), vec![sym("+"), sym("lo"), 64]],
                                    vec![sym("hi_lk"), sym("i64"), vec![sym("+"), sym("hi"), 64]],
                                    vec![sym("linked"), sym("i64"), 0]
                                ],
                                vec![sym("call-void"), "rt_spin_lock", sym("lo_lk")],
                                vec![sym("call-void"), "rt_spin_lock", sym("hi_lk")],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 88], 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("linked"), 1],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("call"), "rt_acr_otp_link_has_locked", sym("self_act"), sym("target")], 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("self_act")], 208, 1],
                                                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 208, 1],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n1")], 0, sym("target")],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("n1")],
                                                    8,
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("self_act")], 176]
                                                ],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("self_act")], 176, sym("n1")],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n2")], 0, sym("self_act")],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("n2")],
                                                    8,
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 176]
                                                ],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 176, sym("n2")],
                                                vec![sym("set!"), sym("n1"), 0],
                                                vec![sym("set!"), sym("n2"), 0]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_spin_unlock", sym("hi_lk")],
                                vec![sym("call-void"), "rt_spin_unlock", sym("lo_lk")],
                                vec![sym("if"), vec![sym("!="), sym("n1"), 0], vec![sym("call-void"), "rt_w2p_mon_free", sym("n1")]],
                                vec![sym("if"), vec![sym("!="), sym("n2"), 0], vec![sym("call-void"), "rt_w2p_mon_free", sym("n2")]],
                                vec![sym("call-void"), "rt_acr_desc_release", sym("target")],
                                vec![sym("if"), vec![sym("!="), sym("linked"), 0], vec![sym("ret"), vec![sym("true")]]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("self_act")], 184], 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_acr_otp_deliver_exit_sym", sym("self_act"), sym("raw_pid"), 3],
                    vec![sym("ret"), vec![sym("true")]]
                ],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_noproc"]],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ]
    ]], vec![
        sym("routine"),
        "rt_acr_unlink",
        vec![vec![sym("target_pid_val"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 32],
        vec![
            sym("let"),
            vec![vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("target_pid_val")]]],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("wp"), 7], 5],
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 5]], 0],
                            248
                        ],
                        72
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_not_pid"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![sym("call-void"), "rt_w2p_enter_multicore"],
            vec![
                sym("let*"),
                vec![
                    vec![sym("self_act"), sym("i64"), vec![sym("call"), "rt_acr_current_actor"]],
                    vec![
                        sym("raw_pid"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("target_pid_val")], 5]],
                            8
                        ]
                    ],
                    vec![sym("dst_node"), sym("i64"), vec![sym("shr"), sym("raw_pid"), 32]],
                    vec![sym("dst_local"), sym("i64"), vec![sym("and"), sym("raw_pid"), 4294967295]],
                    vec![
                        sym("my_node"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("dst_node"), sym("my_node")],
                        vec![sym("=="), sym("dst_node"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("target"), sym("i64"), vec![sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("target"), 0], vec![sym("!="), sym("target"), sym("self_act")]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("lo"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym("u<"), sym("self_act"), sym("target")], sym("self_act"), sym("target")]
                                    ],
                                    vec![
                                        sym("hi"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym("u<"), sym("self_act"), sym("target")], sym("target"), sym("self_act")]
                                    ],
                                    vec![sym("lo_lk"), sym("i64"), vec![sym("+"), sym("lo"), 64]],
                                    vec![sym("hi_lk"), sym("i64"), vec![sym("+"), sym("hi"), 64]]
                                ],
                                vec![sym("call-void"), "rt_spin_lock", sym("lo_lk")],
                                vec![sym("call-void"), "rt_spin_lock", sym("hi_lk")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("_r1"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_acr_otp_link_remove_locked", sym("self_act"), sym("target")]
                                        ],
                                        vec![
                                            sym("_r2"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_acr_otp_link_remove_locked", sym("target"), sym("self_act")]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_spin_unlock", sym("hi_lk")],
                                    vec![sym("call-void"), "rt_spin_unlock", sym("lo_lk")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("target"), 0],
                            vec![sym("call-void"), "rt_acr_desc_release", sym("target")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("target"), sym("self_act")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("mlk"), sym("i64"), vec![sym("+"), sym("self_act"), 64]],
                                    vec![sym("st"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("=="), 1, 1],
                                    vec![sym("call-void"), "rt_spin_lock", sym("mlk")],
                                    vec![
                                        sym("set!"),
                                        sym("st"),
                                        vec![sym("call"), "rt_acr_otp_link_remove_lid_locked", sym("self_act"), sym("dst_local")]
                                    ],
                                    vec![sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                    vec![sym("if"), vec![sym("!="), sym("st"), 2], vec![sym("break")]],
                                    vec![sym("sys-void"), sym("sched_yield")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("true")]]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_pid_alive",
        vec![vec![sym("target_pid_val"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 32],
        vec![
            sym("let"),
            vec![vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("target_pid_val")]]],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("wp"), 7], 5],
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 5]], 0],
                            248
                        ],
                        72
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_not_pid"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("raw_pid"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 5]], 8]
                    ],
                    vec![sym("dst_node"), sym("i64"), vec![sym("shr"), sym("raw_pid"), 32]],
                    vec![sym("dst_local"), sym("i64"), vec![sym("and"), sym("raw_pid"), 4294967295]],
                    vec![
                        sym("my_node"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("dst_node"), sym("my_node")],
                        vec![sym("!="), sym("dst_node"), 0]
                    ],
                    vec![sym("ret"), vec![sym("true")]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("lf"), sym("i64"), vec![sym("call"), "rt_acr_tbl_alive_lf", sym("dst_local")]]],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("lf"), 0],
                        vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("lf"), 0], vec![sym("true")], vec![None]]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("target"), sym("i64"), vec![sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]],
                    vec![sym("if"), vec![sym("=="), sym("target"), 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("live"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 88]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_desc_release", sym("target")],
                        vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("live"), 0], vec![sym("true")], vec![None]]]
                    ]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_trap_exit",
        vec![vec![sym("flag_val"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![sym("self_act"), sym("i64"), vec![sym("call"), "rt_acr_current_actor"]],
                vec![
                    sym("new_f"),
                    sym("i64"),
                    vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("flag_val")], 7], 0, 1]
                ],
                vec![sym("mlk"), sym("i64"), vec![sym("+"), sym("self_act"), 64]],
                vec![sym("prev"), sym("i64"), 0]
            ],
            vec![sym("call-void"), "rt_spin_lock", sym("mlk")],
            vec![
                sym("set!"),
                sym("prev"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("self_act")], 184]
            ],
            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("self_act")], 184, sym("new_f")],
            vec![sym("call-void"), "rt_spin_unlock", sym("mlk")],
            vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("prev"), 0], vec![sym("true")], vec![None]]]
        ]
    ]]
}

/// Collect the explicit exit-signal entry point and the reaper propagation hook.
// local
fn xa_acr_links_exit_propagation() -> Val {
    vec![vec![sym("routine"), "rt_acr_exit_signal", vec![vec![sym("target_pid_val"), sym("val")], vec![sym("reason_val"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_chk_cap", 32], vec![sym("let"), vec![vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("target_pid_val")]]], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("!="), vec![sym("and"), sym("wp"), 7], 5],
            vec![
                sym("!="),
                vec![
                    sym("and"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 5]], 0],
                    248
                ],
                72
            ]
        ],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_not_pid"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![sym("call-void"), "rt_w2p_enter_multicore"], vec![
        sym("let*"),
        vec![
            vec![sym("pid_keep"), sym("val"), sym("target_pid_val")],
            vec![sym("reason_keep"), sym("val"), sym("reason_val")],
            vec![
                sym("kill_sym"),
                sym("val"),
                vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "acr_d_sym_kill"]]
            ],
            vec![
                sym("norm_sym"),
                sym("val"),
                vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "acr_d_sym_normal"]]
            ],
            vec![
                sym("is_kill"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("reason_keep")], vec![sym("val->i64"), sym("kill_sym")]],
                    1,
                    0
                ]
            ],
            vec![
                sym("is_norm"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("reason_keep")], vec![sym("val->i64"), sym("norm_sym")]],
                    1,
                    0
                ]
            ],
            vec![
                sym("raw_pid"),
                sym("i64"),
                vec![
                    sym("load"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pid_keep")], 5]],
                    8
                ]
            ],
            vec![sym("dst_node"), sym("i64"), vec![sym("shr"), sym("raw_pid"), 32]],
            vec![sym("dst_local"), sym("i64"), vec![sym("and"), sym("raw_pid"), 4294967295]],
            vec![
                sym("my_node"),
                sym("i64"),
                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("self_act"), sym("i64"), vec![sym("call"), "rt_acr_current_actor"]]],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("dst_node"), sym("my_node")],
                    vec![sym("!="), sym("dst_node"), 0]
                ],
                vec![sym("ret"), vec![sym("true")]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("target"), sym("i64"), vec![sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]],
                vec![sym("if"), vec![sym("=="), sym("target"), 0], vec![sym("ret"), vec![sym("true")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("is_kill"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("target"), sym("self_act")],
                                vec![sym(">="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 8], 0]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_desc_release", sym("target")],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_killed"]],
                                vec![sym("ret"), vec![sym("true")]]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_otp_force_exit", sym("target")],
                        vec![sym("call-void"), "rt_acr_desc_release", sym("target")],
                        vec![sym("ret"), vec![sym("true")]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("trap"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 184]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("trap"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("is_norm"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), sym("target"), sym("self_act")],
                                            vec![sym(">="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 8], 0]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_acr_desc_release", sym("target")],
                                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_killed"]],
                                            vec![sym("ret"), vec![sym("true")]]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_acr_otp_force_exit", sym("target")]
                                ]
                            ],
                            vec![sym("call-void"), "rt_acr_desc_release", sym("target")],
                            vec![sym("ret"), vec![sym("true")]]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_desc_release", sym("target")],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sender_pid"), sym("val"), vec![sym("call"), "rt_acr_self"]],
                        vec![
                            sym("exit_sym"),
                            sym("val"),
                            vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "acr_d_sym_exit"]]
                        ],
                        vec![sym("tail1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("reason_keep"), vec![None]]],
                        vec![sym("tail2"), sym("val"), vec![sym("call"), "rt_b_cons", sym("sender_pid"), sym("tail1")]],
                        vec![sym("msg_val"), sym("val"), vec![sym("call"), "rt_b_cons", sym("exit_sym"), sym("tail2")]],
                        vec![sym("enc"), sym("i64"), vec![sym("call"), "rt_wire_encode", sym("msg_val"), 256]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("enc"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("dst"), sym("i64"), vec![sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]],
                                vec![sym("delivered"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("dst"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("dst")], 184], 0],
                                        vec![
                                            sym("set!"),
                                            sym("delivered"),
                                            vec![sym("call"), "rt_acr_deliver_msg", sym("dst"), sym("enc"), 0]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("is_norm"), 0],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("=="), sym("dst"), sym("self_act")],
                                                    vec![sym(">="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("dst")], 8], 0]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("call-void"), "rt_w2p_msg_free", sym("enc")],
                                                    vec![sym("set!"), sym("enc"), 0],
                                                    vec![sym("call-void"), "rt_acr_desc_release", sym("dst")],
                                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_killed"]],
                                                    vec![sym("ret"), vec![sym("true")]]
                                                ],
                                                vec![sym("call-void"), "rt_acr_otp_force_exit", sym("dst")]
                                            ]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_acr_desc_release", sym("dst")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("enc"), 0], vec![sym("<="), sym("delivered"), 0]],
                                vec![sym("call-void"), "rt_w2p_msg_free", sym("enc")]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("true")]]
                ]
            ]
        ]
    ]]], vec![
        sym("routine"),
        "rt_acr_propagate_links",
        vec![vec![sym("dying_act"), sym("i64")], vec![sym("is_err"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("mlk"), sym("i64"), vec![sym("+"), sym("dying_act"), 64]],
                vec![sym("links"), sym("i64"), 0]
            ],
            vec![sym("call-void"), "rt_spin_lock", sym("mlk")],
            vec![
                sym("set!"),
                sym("links"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dying_act")], 176]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("dying_act")], 176, 0],
            vec![sym("call-void"), "rt_spin_unlock", sym("mlk")],
            vec![sym("if"), vec![sym("=="), sym("links"), 0], vec![sym("ret")]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("nid"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
                    ],
                    vec![
                        sym("lid"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dying_act")], 0],
                            4294967295
                        ]
                    ],
                    vec![sym("raw_pid"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("nid"), 32], sym("lid")]],
                    vec![sym("cur"), sym("i64"), sym("links")]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("peer"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], -2]
                            ],
                            vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]
                        ],
                        vec![sym("call-void"), "rt_w2p_mon_free", sym("cur")],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("peer"), 0], vec![sym("!="), sym("peer"), sym("dying_act")]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("plk"), sym("i64"), vec![sym("+"), sym("peer"), 64]],
                                    vec![sym("marked"), sym("i64"), 0],
                                    vec![sym("palive"), sym("i64"), 0],
                                    vec![sym("ptrap"), sym("i64"), 0]
                                ],
                                vec![sym("call-void"), "rt_spin_lock", sym("plk")],
                                vec![
                                    sym("set!"),
                                    sym("marked"),
                                    vec![sym("call"), "rt_acr_otp_link_mark_locked", sym("peer"), sym("dying_act")]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("palive"),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 88]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("ptrap"),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 184]
                                ],
                                vec![sym("call-void"), "rt_spin_unlock", sym("plk")],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("marked"), 0], vec![sym("!="), sym("palive"), 0]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("ptrap"), 0],
                                        vec![
                                            sym("call-void"),
                                            "rt_acr_otp_deliver_exit_sym",
                                            sym("peer"),
                                            sym("raw_pid"),
                                            vec![sym("if"), vec![sym("=="), sym("is_err"), 0], 0, 1]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("is_err"), 0],
                                            vec![sym("call-void"), "rt_acr_otp_force_exit", sym("peer")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("marked"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_spin_lock", sym("plk")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("_r"),
                                                    sym("i64"),
                                                    vec![sym("call"), "rt_acr_otp_link_unmark_locked", sym("peer"), sym("dying_act")]
                                                ]
                                            ],
                                            vec![sym("call-void"), "rt_spin_unlock", sym("plk")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_desc_release", sym("peer")],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ]
            ]
        ]
    ]]
}

/// Collect connection lifecycle and outgoing remote-monitor bookkeeping routines.
// local
fn xa_acr_links_remote_monitor_nodes() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_conn_alloc",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_conn_fl_lock"]],
                    vec![sym("fl"), sym("i64"), vec![sym("sym-addr"), "acr_conn_fl_head"]],
                    vec![sym("n"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![sym("set!"), sym("n"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fl")], 0]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("n"), 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("fl")],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 0]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 0],
                    vec![sym("set!"), sym("n"), vec![sym("call"), "rt_perm_alloc_try", 48]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("n"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), sym("n")]]],
                        vec![sym("store"), sym("i64"), sym("np"), 0, 0],
                        vec![sym("store-rel"), sym("i64"), sym("np"), 8, -1],
                        vec![sym("store-rel"), sym("i64"), sym("np"), 16, 1],
                        vec![sym("store"), sym("i64"), sym("np"), 24, -1],
                        vec![sym("store"), sym("i64"), sym("np"), 32, 0],
                        vec![sym("store"), sym("i64"), sym("np"), 40, 0]
                    ]
                ],
                vec![sym("ret"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_conn_release",
            vec![vec![sym("conn"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("conn"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("prev"),
                        sym("i64"),
                        vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 16, -1]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("prev"), 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_conn_fl_lock"]],
                            vec![sym("fl"), sym("i64"), vec![sym("sym-addr"), "acr_conn_fl_head"]]
                        ],
                        vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("conn")],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fl")], 0]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fl")], 0, sym("conn")],
                        vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_conn_close",
            vec![vec![sym("conn"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("conn"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![vec![sym("old_fd"), sym("i64"), -1]],
                vec![sym("call-void"), "rt_spin_lock", sym("conn")],
                vec![
                    sym("set!"),
                    sym("old_fd"),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 8]
                ],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 8, -1],
                vec![sym("call-void"), "rt_spin_unlock", sym("conn")],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("old_fd"), 0],
                    vec![sym("sys-void"), sym("close"), sym("old_fd")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_rmon_alloc",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_fl_lock"]],
                    vec![sym("fl"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_fl_head"]],
                    vec![sym("n"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![sym("set!"), sym("n"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fl")], 0]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("n"), 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("fl")],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 0]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 0],
                    vec![sym("set!"), sym("n"), vec![sym("call"), "rt_perm_alloc_try", 64]]
                ],
                vec![sym("ret"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_rmon_free",
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_fl_lock"]],
                    vec![sym("fl"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_fl_head"]]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("n")],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fl")], 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fl")], 0, sym("n")],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_rmon_add",
            vec![
                vec![sym("ref"), sym("i64")],
                vec![sym("watcher_node"), sym("i64")],
                vec![sym("watcher_lid"), sym("i64")],
                vec![sym("remote_pid"), sym("i64")],
                vec![sym("target_node"), sym("i64")],
                vec![sym("conn_gen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), vec![sym("call"), "rt_acr_rmon_alloc"]]],
                vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_lock"]],
                        vec![sym("hd"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_head"]]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 8, sym("ref")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 16, sym("watcher_lid")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 24, sym("remote_pid")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 32, sym("target_node")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 40, sym("conn_gen")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 48, sym("watcher_node")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 56, 0],
                    vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("n")],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]
                    ],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, sym("n")],
                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_rmon_take_node",
            vec![vec![sym("ref"), sym("i64")], vec![sym("req_owner"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_lock"]],
                    vec![sym("hd"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_head"]],
                    vec![sym("node"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]],
                        vec![sym("prev"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8], sym("ref")],
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("req_owner"), 0],
                                        vec![
                                            sym("=="),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16],
                                            sym("req_owner")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("prev"), 0],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, sym("nxt")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    vec![sym("set!"), sym("node"), sym("cur")],
                                    vec![sym("break")]
                                ]
                            ],
                            vec![sym("set!"), sym("prev"), sym("cur")],
                            vec![sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                vec![sym("ret"), sym("node")]
            ]
        ]
    ]
}

/// Collect the encoding and authenticated delivery routines for remote DOWN messages.
// local
fn xa_acr_links_remote_monitor_delivery() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_deliver_rmon_down",
            vec![
                vec![sym("dst_act"), sym("i64")],
                vec![sym("ref"), sym("i64")],
                vec![sym("remote_pid"), sym("i64")],
                vec![sym("reason_code"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("enc"), sym("i64"), vec![sym("call"), "rt_w2p_msg_alloc", 0]]],
                vec![sym("if"), vec![sym("=="), sym("enc"), 0], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("enc"), 24]]],
                        vec![sym("plen"), sym("i64"), 44]
                    ],
                    vec![sym("store"), sym("i8"), sym("p"), 0, vec![sym("trunc"), sym("i8"), 5]],
                    vec![sym("store"), sym("i8"), sym("p"), 1, vec![sym("trunc"), sym("i8"), 4]],
                    vec![sym("store"), sym("i32"), sym("p"), 2, vec![sym("trunc"), sym("i32"), 5]],
                    vec![sym("store"), sym("i8"), sym("p"), 6, vec![sym("trunc"), sym("i8"), 58]],
                    vec![sym("store"), sym("i8"), sym("p"), 7, vec![sym("trunc"), sym("i8"), 100]],
                    vec![sym("store"), sym("i8"), sym("p"), 8, vec![sym("trunc"), sym("i8"), 111]],
                    vec![sym("store"), sym("i8"), sym("p"), 9, vec![sym("trunc"), sym("i8"), 119]],
                    vec![sym("store"), sym("i8"), sym("p"), 10, vec![sym("trunc"), sym("i8"), 110]],
                    vec![sym("store"), sym("i8"), sym("p"), 11, vec![sym("trunc"), sym("i8"), 5]],
                    vec![sym("store"), sym("i8"), sym("p"), 12, vec![sym("trunc"), sym("i8"), 1]],
                    vec![sym("store"), sym("i64"), sym("p"), 13, sym("ref")],
                    vec![sym("store"), sym("i8"), sym("p"), 21, vec![sym("trunc"), sym("i8"), 5]],
                    vec![sym("store"), sym("i8"), sym("p"), 22, vec![sym("trunc"), sym("i8"), 8]],
                    vec![sym("store"), sym("i64"), sym("p"), 23, sym("remote_pid")],
                    vec![sym("store"), sym("i8"), sym("p"), 31, vec![sym("trunc"), sym("i8"), 5]],
                    vec![sym("store"), sym("i8"), sym("p"), 32, vec![sym("trunc"), sym("i8"), 4]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("reason_code"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i32"), sym("p"), 33, vec![sym("trunc"), sym("i32"), 6]],
                            vec![sym("store"), sym("i8"), sym("p"), 37, vec![sym("trunc"), sym("i8"), 110]],
                            vec![sym("store"), sym("i8"), sym("p"), 38, vec![sym("trunc"), sym("i8"), 111]],
                            vec![sym("store"), sym("i8"), sym("p"), 39, vec![sym("trunc"), sym("i8"), 114]],
                            vec![sym("store"), sym("i8"), sym("p"), 40, vec![sym("trunc"), sym("i8"), 109]],
                            vec![sym("store"), sym("i8"), sym("p"), 41, vec![sym("trunc"), sym("i8"), 97]],
                            vec![sym("store"), sym("i8"), sym("p"), 42, vec![sym("trunc"), sym("i8"), 108]],
                            vec![sym("store"), sym("i8"), sym("p"), 43, vec![sym("trunc"), sym("i8"), 0]],
                            vec![sym("set!"), sym("plen"), 44]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("reason_code"), 1],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i32"), sym("p"), 33, vec![sym("trunc"), sym("i32"), 5]],
                                vec![sym("store"), sym("i8"), sym("p"), 37, vec![sym("trunc"), sym("i8"), 101]],
                                vec![sym("store"), sym("i8"), sym("p"), 38, vec![sym("trunc"), sym("i8"), 114]],
                                vec![sym("store"), sym("i8"), sym("p"), 39, vec![sym("trunc"), sym("i8"), 114]],
                                vec![sym("store"), sym("i8"), sym("p"), 40, vec![sym("trunc"), sym("i8"), 111]],
                                vec![sym("store"), sym("i8"), sym("p"), 41, vec![sym("trunc"), sym("i8"), 114]],
                                vec![sym("store"), sym("i8"), sym("p"), 42, vec![sym("trunc"), sym("i8"), 0]],
                                vec![sym("set!"), sym("plen"), 43]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("reason_code"), 2],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i32"), sym("p"), 33, vec![sym("trunc"), sym("i32"), 6]],
                                    vec![sym("store"), sym("i8"), sym("p"), 37, vec![sym("trunc"), sym("i8"), 110]],
                                    vec![sym("store"), sym("i8"), sym("p"), 38, vec![sym("trunc"), sym("i8"), 111]],
                                    vec![sym("store"), sym("i8"), sym("p"), 39, vec![sym("trunc"), sym("i8"), 112]],
                                    vec![sym("store"), sym("i8"), sym("p"), 40, vec![sym("trunc"), sym("i8"), 114]],
                                    vec![sym("store"), sym("i8"), sym("p"), 41, vec![sym("trunc"), sym("i8"), 111]],
                                    vec![sym("store"), sym("i8"), sym("p"), 42, vec![sym("trunc"), sym("i8"), 99]],
                                    vec![sym("store"), sym("i8"), sym("p"), 43, vec![sym("trunc"), sym("i8"), 0]],
                                    vec![sym("set!"), sym("plen"), 44]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i32"), sym("p"), 33, vec![sym("trunc"), sym("i32"), 13]],
                                    vec![sym("store"), sym("i8"), sym("p"), 37, vec![sym("trunc"), sym("i8"), 58]],
                                    vec![sym("store"), sym("i8"), sym("p"), 38, vec![sym("trunc"), sym("i8"), 110]],
                                    vec![sym("store"), sym("i8"), sym("p"), 39, vec![sym("trunc"), sym("i8"), 111]],
                                    vec![sym("store"), sym("i8"), sym("p"), 40, vec![sym("trunc"), sym("i8"), 99]],
                                    vec![sym("store"), sym("i8"), sym("p"), 41, vec![sym("trunc"), sym("i8"), 111]],
                                    vec![sym("store"), sym("i8"), sym("p"), 42, vec![sym("trunc"), sym("i8"), 110]],
                                    vec![sym("store"), sym("i8"), sym("p"), 43, vec![sym("trunc"), sym("i8"), 110]],
                                    vec![sym("store"), sym("i8"), sym("p"), 44, vec![sym("trunc"), sym("i8"), 101]],
                                    vec![sym("store"), sym("i8"), sym("p"), 45, vec![sym("trunc"), sym("i8"), 99]],
                                    vec![sym("store"), sym("i8"), sym("p"), 46, vec![sym("trunc"), sym("i8"), 116]],
                                    vec![sym("store"), sym("i8"), sym("p"), 47, vec![sym("trunc"), sym("i8"), 105]],
                                    vec![sym("store"), sym("i8"), sym("p"), 48, vec![sym("trunc"), sym("i8"), 111]],
                                    vec![sym("store"), sym("i8"), sym("p"), 49, vec![sym("trunc"), sym("i8"), 110]],
                                    vec![sym("store"), sym("i8"), sym("p"), 50, vec![sym("trunc"), sym("i8"), 0]],
                                    vec![sym("set!"), sym("plen"), 51]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("enc")], 16, sym("plen")],
                    vec![
                        sym("if"),
                        vec![sym("<="), vec![sym("call"), "rt_acr_deliver_msg", sym("dst_act"), sym("enc"), 0], 0],
                        vec![sym("call-void"), "rt_w2p_msg_free", sym("enc")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_rmon_handle_down",
            vec![
                vec![sym("peer_node"), sym("i64")],
                vec![sym("conn_gen"), sym("i64")],
                vec![sym("ref"), sym("i64")],
                vec![sym("remote_pid"), sym("i64")],
                vec![sym("reason_code"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("<"), sym("reason_code"), 0],
                    vec![sym(">"), sym("reason_code"), 3],
                    vec![sym("!="), vec![sym("shr"), sym("remote_pid"), 32], sym("peer_node")]
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_lock"]],
                    vec![sym("hd"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_head"]],
                    vec![sym("wl"), sym("i64"), 0],
                    vec![sym("node"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]],
                        vec![sym("prev"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 8], sym("ref")],
                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 24], sym("remote_pid")],
                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 32], sym("peer_node")],
                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 40], sym("conn_gen")]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("prev"), 0],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, sym("nxt")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    vec![sym("set!"), sym("wl"), vec![sym("load"), sym("i64"), sym("cp"), 16]],
                                    vec![sym("set!"), sym("node"), sym("cur")],
                                    vec![sym("break")]
                                ]
                            ],
                            vec![sym("set!"), sym("prev"), sym("cur")],
                            vec![sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("node"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_acr_rmon_free", sym("node")],
                        vec![
                            sym("let"),
                            vec![vec![sym("wact"), sym("i64"), vec![sym("call"), "rt_acr_tbl_lookup", sym("wl")]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("wact"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("call-void"),
                                        "rt_acr_deliver_rmon_down",
                                        sym("wact"),
                                        sym("ref"),
                                        sym("remote_pid"),
                                        sym("reason_code")
                                    ],
                                    vec![sym("call-void"), "rt_acr_desc_release", sym("wact")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Collect generation-scoped remote-monitor cleanup and incoming watcher allocation.
// local
fn xa_acr_links_remote_monitor_cleanup() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_rmon_flush_node_gen",
            vec![vec![sym("peer_node"), sym("i64")], vec![sym("conn_gen"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_rmon_head"]], 0],
                    0
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_lock"]],
                    vec![sym("hd"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_head"]],
                    vec![sym("detached"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]],
                        vec![sym("prev"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("=="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 32],
                                        sym("peer_node")
                                    ],
                                    vec![
                                        sym("=="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 40],
                                        sym("conn_gen")
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("prev"), 0],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, sym("nxt")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("detached")],
                                    vec![sym("set!"), sym("detached"), sym("cur")]
                                ],
                                vec![sym("set!"), sym("prev"), sym("cur")]
                            ],
                            vec![sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                vec![
                    sym("let"),
                    vec![vec![sym("c"), sym("i64"), sym("detached")]],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("c"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 0]],
                                vec![sym("ref"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 8]],
                                vec![sym("wl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 16]],
                                vec![sym("rp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 24]]
                            ],
                            vec![sym("call-void"), "rt_acr_rmon_free", sym("c")],
                            vec![
                                sym("let"),
                                vec![vec![sym("wact"), sym("i64"), vec![sym("call"), "rt_acr_tbl_lookup", sym("wl")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("wact"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_acr_deliver_rmon_down", sym("wact"), sym("ref"), sym("rp"), 3],
                                        vec![sym("call-void"), "rt_acr_desc_release", sym("wact")]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("c"), sym("nxt")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_rmon_purge_watcher",
            vec![vec![sym("watcher_lid"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_lock"]],
                    vec![sym("hd"), sym("i64"), vec![sym("sym-addr"), "acr_rmon_head"]],
                    vec![sym("detached"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]],
                        vec![sym("prev"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16],
                                    sym("watcher_lid")
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("prev"), 0],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, sym("nxt")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("detached")],
                                    vec![sym("set!"), sym("detached"), sym("cur")]
                                ],
                                vec![sym("set!"), sym("prev"), sym("cur")]
                            ],
                            vec![sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                vec![
                    sym("let"),
                    vec![vec![sym("c"), sym("i64"), sym("detached")]],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("c"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("c")]],
                                vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                                vec![sym("ref"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]],
                                vec![sym("rp"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 24]],
                                vec![sym("tn"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 32]],
                                vec![sym("cgen"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 40]],
                                vec![sym("wn"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 48]]
                            ],
                            vec![sym("call-void"), "rt_acr_rmon_free", sym("c")],
                            vec![
                                sym("call-void"),
                                "rt_acr_node_send_demon_async",
                                sym("rp"),
                                sym("tn"),
                                sym("wn"),
                                sym("watcher_lid"),
                                sym("ref"),
                                sym("cgen")
                            ],
                            vec![sym("set!"), sym("c"), sym("nxt")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_rwatch_alloc",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_rwatch_fl_lock"]],
                    vec![sym("fl"), sym("i64"), vec![sym("sym-addr"), "acr_rwatch_fl_head"]],
                    vec![sym("n"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![sym("set!"), sym("n"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fl")], 0]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("n"), 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("fl")],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 0]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 0],
                    vec![sym("set!"), sym("n"), vec![sym("call"), "rt_perm_alloc_try", 64]]
                ],
                vec![sym("ret"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_rwatch_free",
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_rwatch_fl_lock"]],
                    vec![sym("fl"), sym("i64"), vec![sym("sym-addr"), "acr_rwatch_fl_head"]]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("n")],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fl")], 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fl")], 0, sym("n")],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ]
    ]
}

/// Collect the operations that attach, remove and purge incoming watchers.
// local
fn xa_acr_links_remote_watcher_registry() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_rwatch_attach",
            vec![
                vec![sym("target_lid"), sym("i64")],
                vec![sym("remote_pid"), sym("i64")],
                vec![sym("watcher_node"), sym("i64")],
                vec![sym("watcher_lid"), sym("i64")],
                vec![sym("ref"), sym("i64")],
                vec![sym("conn"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("conn"), 0], vec![sym("ret"), -1]],
            vec![
                sym("let"),
                vec![vec![sym("target"), sym("i64"), vec![sym("call"), "rt_acr_tbl_lookup", sym("target_lid")]]],
                vec![sym("if"), vec![sym("=="), sym("target"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("rn"), sym("i64"), vec![sym("call"), "rt_acr_rwatch_alloc"]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("rn"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_desc_release", sym("target")],
                            vec![sym("ret"), -1]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("mlk"), sym("i64"), vec![sym("+"), sym("target"), 64]],
                            vec![sym("status"), sym("i64"), 0]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rn")], 8, sym("target_lid")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rn")], 16, sym("remote_pid")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rn")], 24, sym("watcher_node")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rn")], 32, sym("watcher_lid")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rn")], 40, sym("ref")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rn")], 48, sym("conn")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rn")], 56, 0],
                        vec![sym("call-void"), "rt_spin_lock", sym("mlk")],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 88], 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("rlk"), sym("i64"), vec![sym("sym-addr"), "acr_rwatch_lock"]],
                                    vec![sym("rhd"), sym("i64"), vec![sym("sym-addr"), "acr_rwatch_head"]],
                                    vec![sym("dup"), sym("i64"), 0]
                                ],
                                vec![sym("call-void"), "rt_spin_lock", sym("rlk")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rhd")], 0]]],
                                    vec![
                                        sym("while"),
                                        vec![sym("!="), sym("cur"), 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 24], sym("watcher_node")],
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 32], sym("watcher_lid")],
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 40], sym("ref")]
                                                ],
                                                vec![sym("progn"), vec![sym("set!"), sym("dup"), 1], vec![sym("break")]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("dup"), 0],
                                    vec![sym("set!"), sym("status"), 2],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("gcnt"),
                                                sym("i64"),
                                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_rwatch_cnt"]], 0]
                                            ],
                                            vec![sym("ccnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 32]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym(">="), sym("ccnt"), 4096], vec![sym(">="), sym("gcnt"), 16384]],
                                            vec![sym("set!"), sym("status"), -1],
                                            vec![
                                                sym("progn"),
                                                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 16, 1],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("conn")],
                                                    32,
                                                    vec![sym("+"), sym("ccnt"), 1]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("rn")],
                                                    0,
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rhd")], 0]
                                                ],
                                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("rhd")], 0, sym("rn")],
                                                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_rwatch_cnt"]], 0, 1],
                                                vec![sym("set!"), sym("status"), 1]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_spin_unlock", sym("rlk")]
                            ]
                        ],
                        vec![sym("call-void"), "rt_spin_unlock", sym("mlk")],
                        vec![sym("call-void"), "rt_acr_desc_release", sym("target")],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("status"), 1],
                            vec![sym("call-void"), "rt_acr_rwatch_free", sym("rn")]
                        ],
                        vec![sym("ret"), sym("status")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_rwatch_remove",
            vec![
                vec![sym("conn"), sym("i64")],
                vec![sym("target_lid"), sym("i64")],
                vec![sym("watcher_node"), sym("i64")],
                vec![sym("watcher_lid"), sym("i64")],
                vec![sym("ref"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("conn"), 0],
                    vec![
                        sym("=="),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_rwatch_cnt"]], 0],
                        0
                    ]
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("rlk"), sym("i64"), vec![sym("sym-addr"), "acr_rwatch_lock"]],
                    vec![sym("rhd"), sym("i64"), vec![sym("sym-addr"), "acr_rwatch_head"]],
                    vec![sym("found"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("rlk")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rhd")], 0]],
                        vec![sym("prev"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 48], sym("conn")],
                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 8], sym("target_lid")],
                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 24], sym("watcher_node")],
                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 32], sym("watcher_lid")],
                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 40], sym("ref")]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("prev"), 0],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("rhd")], 0, sym("nxt")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("conn")],
                                        32,
                                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 32], 1]
                                    ],
                                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_rwatch_cnt"]], 0, -1],
                                    vec![sym("set!"), sym("found"), sym("cur")],
                                    vec![sym("break")]
                                ]
                            ],
                            vec![sym("set!"), sym("prev"), sym("cur")],
                            vec![sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("rlk")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("found"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_acr_rwatch_free", sym("found")],
                        vec![sym("call-void"), "rt_acr_conn_release", sym("conn")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_rwatch_purge_conn",
            vec![vec![sym("conn"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("conn"), 0],
                    vec![
                        sym("=="),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_rwatch_cnt"]], 0],
                        0
                    ]
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("rlk"), sym("i64"), vec![sym("sym-addr"), "acr_rwatch_lock"]],
                    vec![sym("rhd"), sym("i64"), vec![sym("sym-addr"), "acr_rwatch_head"]],
                    vec![sym("detached"), sym("i64"), 0],
                    vec![sym("removed"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("rlk")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rhd")], 0]],
                        vec![sym("prev"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 48], sym("conn")],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("prev"), 0],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("rhd")], 0, sym("nxt")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("detached")],
                                    vec![sym("set!"), sym("detached"), sym("cur")],
                                    vec![sym("set!"), sym("removed"), vec![sym("+"), sym("removed"), 1]]
                                ],
                                vec![sym("set!"), sym("prev"), sym("cur")]
                            ],
                            vec![sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("removed"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("conn")],
                            32,
                            vec![
                                sym("-"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 32],
                                sym("removed")
                            ]
                        ],
                        vec![
                            sym("xadd"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_rwatch_cnt"]],
                            0,
                            vec![sym("-"), 0, sym("removed")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("rlk")],
                vec![
                    sym("let"),
                    vec![vec![sym("c"), sym("i64"), sym("detached")]],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("c"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 0]]],
                            vec![sym("call-void"), "rt_acr_rwatch_free", sym("c")],
                            vec![sym("call-void"), "rt_acr_conn_release", sym("conn")],
                            vec![sym("set!"), sym("c"), sym("nxt")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Collect the reaper notification and outgoing demonitor routines.
// local
fn xa_acr_links_remote_watch_exit() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_rwatch_on_exit",
            vec![vec![sym("target_lid"), sym("i64")], vec![sym("is_err"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("rlk"), sym("i64"), vec![sym("sym-addr"), "acr_rwatch_lock"]],
                    vec![sym("rhd"), sym("i64"), vec![sym("sym-addr"), "acr_rwatch_head"]],
                    vec![sym("detached"), sym("i64"), 0],
                    vec![sym("removed"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("rlk")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rhd")], 0]],
                        vec![sym("prev"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8],
                                    sym("target_lid")
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("cn"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 48]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("prev"), 0],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("rhd")], 0, sym("nxt")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("cn"), 0],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("cn")],
                                            32,
                                            vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cn")], 32], 1]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("detached")],
                                    vec![sym("set!"), sym("detached"), sym("cur")],
                                    vec![sym("set!"), sym("removed"), vec![sym("+"), sym("removed"), 1]]
                                ],
                                vec![sym("set!"), sym("prev"), sym("cur")]
                            ],
                            vec![sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("removed"), 0],
                    vec![
                        sym("xadd"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_rwatch_cnt"]],
                        0,
                        vec![sym("-"), 0, sym("removed")]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("rlk")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("c"), sym("i64"), sym("detached")],
                        vec![sym("rc"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("is_err"), 0], 0, 1]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("c"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 0]],
                                vec![sym("rpid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 16]],
                                vec![sym("wl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 32]],
                                vec![sym("ref"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 40]],
                                vec![sym("conn"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 48]]
                            ],
                            vec![sym("call-void"), "rt_acr_rwatch_free", sym("c")],
                            vec![
                                sym("call-void"),
                                "rt_acr_node_send_down_async",
                                sym("conn"),
                                sym("rpid"),
                                sym("wl"),
                                sym("ref"),
                                sym("rc")
                            ],
                            vec![sym("set!"), sym("c"), sym("nxt")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_demonitor",
            vec![vec![sym("ref_val"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 32],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("ref_val")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 0],
                    vec![sym("ret"), vec![sym("true")]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("ref"), sym("i64"), vec![sym("sar"), sym("w"), 3]]],
                    vec![sym("if"), vec![sym("<="), sym("ref"), 0], vec![sym("ret"), vec![sym("true")]]],
                    vec![sym("call-void"), "rt_w2p_enter_multicore"],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("self_act"), sym("i64"), vec![sym("call"), "rt_acr_current_actor"]],
                            vec![
                                sym("my_lid"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("self_act")], 0],
                                    4294967295
                                ]
                            ],
                            vec![sym("node"), sym("i64"), vec![sym("call"), "rt_acr_rmon_take_node", sym("ref"), sym("my_lid")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("node"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), sym("node")]],
                                    vec![sym("rpid"), sym("i64"), vec![sym("load"), sym("i64"), sym("np"), 24]],
                                    vec![sym("tn"), sym("i64"), vec![sym("load"), sym("i64"), sym("np"), 32]],
                                    vec![sym("cgen"), sym("i64"), vec![sym("load"), sym("i64"), sym("np"), 40]],
                                    vec![sym("wn"), sym("i64"), vec![sym("load"), sym("i64"), sym("np"), 48]]
                                ],
                                vec![sym("call-void"), "rt_acr_rmon_free", sym("node")],
                                vec![
                                    sym("call-void"),
                                    "rt_acr_node_send_demon_async",
                                    sym("rpid"),
                                    sym("tn"),
                                    sym("wn"),
                                    sym("my_lid"),
                                    sym("ref"),
                                    sym("cgen")
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("true")]]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit the per-word delta pack and relative-word recheck routines for template-delta parked images.
pub fn xa_acr_links_dimg_pack() -> Val {
    vec![vec![sym("routine"), "rt_acr_dimg_pack", vec![
        vec![sym("p"), sym("i64")],
        vec![sym("n"), sym("i64")],
        vec![sym("bit0"), sym("i64")],
        vec![sym("d"), sym("i64")],
        vec![sym("ctx"), sym("i64")]
    ], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("=="), sym("d"), 0], vec![sym("ret"), 0]], vec![sym("let"), vec![
        vec![true, sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 16]],
        vec![sym("i"), sym("i64"), 0],
        vec![sym("q"), sym("i64"), sym("d")]
    ], vec![sym("while"), vec![sym("<"), sym("i"), sym("n")], vec![
        sym("let*"),
        vec![
            vec![sym("idx"), sym("i64"), vec![sym("+"), sym("bit0"), sym("i")]],
            vec![sym("sh"), sym("i64"), vec![sym("and"), sym("idx"), 63]],
            vec![sym("room"), sym("i64"), vec![sym("-"), 64, sym("sh")]],
            vec![
                sym("take"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("<"), vec![sym("-"), sym("n"), sym("i")], sym("room")],
                    vec![sym("-"), sym("n"), sym("i")],
                    sym("room")
                ]
            ],
            vec![
                sym("msk"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("<"), sym("take"), 64],
                    vec![sym("-"), vec![sym("shl"), 1, sym("take")], 1],
                    -1
                ]
            ],
            vec![
                sym("wo"),
                sym("i64"),
                vec![sym("+"), true, vec![sym("shl"), vec![sym("shr"), sym("idx"), 6], 3]]
            ],
            vec![
                sym("rtw"),
                sym("i64"),
                vec![
                    sym("and"),
                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wo")], 32], sym("sh")],
                    sym("msk")
                ]
            ],
            vec![
                sym("raw"),
                sym("i64"),
                vec![
                    sym("and"),
                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wo")], 80], sym("sh")],
                    sym("msk")
                ]
            ],
            vec![sym("mm"), sym("i64"), 0],
            vec![sym("k"), sym("i64"), 0],
            vec![sym("pp"), sym("i64"), vec![sym("+"), sym("p"), vec![sym("shl"), sym("i"), 3]]],
            vec![
                sym("tp"),
                sym("i64"),
                vec![sym("+"), vec![sym("+"), true, 176], vec![sym("shl"), sym("idx"), 3]]
            ],
            vec![sym("bit"), sym("i64"), 1]
        ],
        vec![
            sym("while"),
            vec![sym("<="), vec![sym("+"), sym("k"), 4], sym("take")],
            vec![
                sym("let"),
                vec![
                    vec![sym("pp_p"), sym("ptr"), vec![sym("i64->ptr"), sym("pp")]],
                    vec![sym("tp_p"), sym("ptr"), vec![sym("i64->ptr"), sym("tp")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("or"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("xor"),
                                    vec![sym("load"), sym("i64"), sym("pp_p"), 0],
                                    vec![sym("load"), sym("i64"), sym("tp_p"), 0]
                                ],
                                vec![
                                    sym("xor"),
                                    vec![sym("load"), sym("i64"), sym("pp_p"), 8],
                                    vec![sym("load"), sym("i64"), sym("tp_p"), 8]
                                ]
                            ],
                            vec![
                                sym("or"),
                                vec![
                                    sym("xor"),
                                    vec![sym("load"), sym("i64"), sym("pp_p"), 16],
                                    vec![sym("load"), sym("i64"), sym("tp_p"), 16]
                                ],
                                vec![
                                    sym("xor"),
                                    vec![sym("load"), sym("i64"), sym("pp_p"), 24],
                                    vec![sym("load"), sym("i64"), sym("tp_p"), 24]
                                ]
                            ]
                        ],
                        0
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), sym("pp_p"), 0],
                                vec![sym("load"), sym("i64"), sym("tp_p"), 0]
                            ],
                            vec![sym("set!"), sym("mm"), vec![sym("or"), sym("mm"), sym("bit")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), sym("pp_p"), 8],
                                vec![sym("load"), sym("i64"), sym("tp_p"), 8]
                            ],
                            vec![sym("set!"), sym("mm"), vec![sym("or"), sym("mm"), vec![sym("shl"), sym("bit"), 1]]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), sym("pp_p"), 16],
                                vec![sym("load"), sym("i64"), sym("tp_p"), 16]
                            ],
                            vec![sym("set!"), sym("mm"), vec![sym("or"), sym("mm"), vec![sym("shl"), sym("bit"), 2]]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), sym("pp_p"), 24],
                                vec![sym("load"), sym("i64"), sym("tp_p"), 24]
                            ],
                            vec![sym("set!"), sym("mm"), vec![sym("or"), sym("mm"), vec![sym("shl"), sym("bit"), 3]]]
                        ]
                    ]
                ]
            ],
            vec![sym("set!"), sym("pp"), vec![sym("+"), sym("pp"), 32]],
            vec![sym("set!"), sym("tp"), vec![sym("+"), sym("tp"), 32]],
            vec![sym("set!"), sym("bit"), vec![sym("shl"), sym("bit"), 4]],
            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 4]]
        ],
        vec![
            sym("while"),
            vec![sym("<"), sym("k"), sym("take")],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pp")], 0],
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 0]
                ],
                vec![sym("set!"), sym("mm"), vec![sym("or"), sym("mm"), sym("bit")]]
            ],
            vec![sym("set!"), sym("pp"), vec![sym("+"), sym("pp"), 8]],
            vec![sym("set!"), sym("tp"), vec![sym("+"), sym("tp"), 8]],
            vec![sym("set!"), sym("bit"), vec![sym("shl"), sym("bit"), 1]],
            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("rtw"), 0],
            vec![
                sym("let"),
                vec![
                    vec![sym("otop"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 24]],
                    vec![
                        sym("pp0"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("p"), vec![sym("shl"), sym("i"), 3]]]
                    ],
                    vec![
                        sym("tp0"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), true, 176], vec![sym("shl"), sym("idx"), 3]]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("rtw"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("rk"), sym("i64"), vec![sym("ctz"), sym("rtw")]],
                            vec![sym("rb"), sym("i64"), vec![sym("shl"), 1, sym("rk")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("loadx"), sym("i64"), sym("pp0"), sym("rk"), 8, 0],
                                vec![sym("+"), vec![sym("loadx"), sym("i64"), sym("tp0"), sym("rk"), 8, 0], sym("otop")]
                            ],
                            vec![sym("set!"), sym("mm"), vec![sym("and"), sym("mm"), vec![sym("xor"), sym("rb"), -1]]],
                            vec![sym("set!"), sym("mm"), vec![sym("or"), sym("mm"), sym("rb")]]
                        ],
                        vec![sym("set!"), sym("rtw"), vec![sym("and"), sym("rtw"), vec![sym("-"), sym("rtw"), 1]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("raw"), 0],
            vec![
                sym("let"),
                vec![
                    vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 32]],
                    vec![
                        sym("pp0"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("p"), vec![sym("shl"), sym("i"), 3]]]
                    ],
                    vec![
                        sym("tp0"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), true, 176], vec![sym("shl"), sym("idx"), 3]]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("raw"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("rk"), sym("i64"), vec![sym("ctz"), sym("raw")]],
                            vec![sym("rb"), sym("i64"), vec![sym("shl"), 1, sym("rk")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("loadx"), sym("i64"), sym("pp0"), sym("rk"), 8, 0],
                                vec![sym("+"), vec![sym("loadx"), sym("i64"), sym("tp0"), sym("rk"), 8, 0], sym("act")]
                            ],
                            vec![sym("set!"), sym("mm"), vec![sym("and"), sym("mm"), vec![sym("xor"), sym("rb"), -1]]],
                            vec![sym("set!"), sym("mm"), vec![sym("or"), sym("mm"), sym("rb")]]
                        ],
                        vec![sym("set!"), sym("raw"), vec![sym("and"), sym("raw"), vec![sym("-"), sym("raw"), 1]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("mm"), 0],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("bp"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![
                                sym("+"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 0],
                                vec![sym("shl"), vec![sym("shr"), sym("idx"), 6], 3]
                            ]
                        ]
                    ],
                    vec![sym("lim"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 8]],
                    vec![
                        sym("pp0"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("p"), vec![sym("shl"), sym("i"), 3]]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("bp"),
                    0,
                    vec![sym("or"), vec![sym("load"), sym("i64"), sym("bp"), 0], vec![sym("shl"), sym("mm"), sym("sh")]]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("mm"), 0],
                    vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("q"), 8], sym("lim")], vec![sym("ret"), 0]],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("q")],
                        0,
                        vec![sym("loadx"), sym("i64"), sym("pp0"), vec![sym("ctz"), sym("mm")], 8, 0]
                    ],
                    vec![sym("set!"), sym("q"), vec![sym("+"), sym("q"), 8]],
                    vec![sym("set!"), sym("mm"), vec![sym("and"), sym("mm"), vec![sym("-"), sym("mm"), 1]]]
                ]
            ]
        ],
        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("take")]]
    ]], vec![sym("ret"), sym("q")]]]]
}

/// Emit the per-word delta unpack and whole-image trial pack for template-delta parked images.
pub fn xa_acr_links_dimg_unpack() -> Val {
    vec![vec![sym("routine"), "rt_acr_dimg_unpack", vec![
        vec![sym("p"), sym("i64")],
        vec![sym("n"), sym("i64")],
        vec![sym("bit0"), sym("i64")],
        vec![sym("q0"), sym("i64")],
        vec![sym("ctx"), sym("i64")],
        vec![sym("skipz"), sym("i64")]
    ], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![
        vec![true, sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 16]],
        vec![sym("i"), sym("i64"), 0],
        vec![sym("q"), sym("i64"), sym("q0")]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("skipz"), 0],
        vec![
            sym("if"),
            vec![sym(">="), sym("n"), 16],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), sym("p")],
                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), true, 176], vec![sym("shl"), sym("bit0"), 3]]],
                vec![sym("shl"), sym("n"), 3]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("dst"), sym("i64"), sym("p")],
                    vec![
                        sym("src"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("+"), true, 176], vec![sym("shl"), sym("bit0"), 3]]
                    ],
                    vec![sym("rem"), sym("i64"), sym("n")]
                ],
                vec![
                    sym("while"),
                    vec![sym(">="), sym("rem"), 4],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]],
                            vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("src")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("dp"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                        vec![sym("store"), sym("i64"), sym("dp"), 8, vec![sym("load"), sym("i64"), sym("sp"), 8]],
                        vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("sp"), 16]],
                        vec![sym("store"), sym("i64"), sym("dp"), 24, vec![sym("load"), sym("i64"), sym("sp"), 24]]
                    ],
                    vec![sym("set!"), sym("dst"), vec![sym("+"), sym("dst"), 32]],
                    vec![sym("set!"), sym("src"), vec![sym("+"), sym("src"), 32]],
                    vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 4]]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("rem"), 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("dst")],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("src")], 0]
                    ],
                    vec![sym("set!"), sym("dst"), vec![sym("+"), sym("dst"), 8]],
                    vec![sym("set!"), sym("src"), vec![sym("+"), sym("src"), 8]],
                    vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 1]]
                ]
            ]
        ]
    ], vec![
        sym("while"),
        vec![sym("<"), sym("i"), sym("n")],
        vec![
            sym("let*"),
            vec![
                vec![sym("idx"), sym("i64"), vec![sym("+"), sym("bit0"), sym("i")]],
                vec![sym("sh"), sym("i64"), vec![sym("and"), sym("idx"), 63]],
                vec![sym("room"), sym("i64"), vec![sym("-"), 64, sym("sh")]],
                vec![
                    sym("take"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("<"), vec![sym("-"), sym("n"), sym("i")], sym("room")],
                        vec![sym("-"), sym("n"), sym("i")],
                        sym("room")
                    ]
                ],
                vec![
                    sym("msk"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("take"), 64],
                        vec![sym("-"), vec![sym("shl"), 1, sym("take")], 1],
                        -1
                    ]
                ],
                vec![sym("widx"), sym("i64"), vec![sym("shl"), vec![sym("shr"), sym("idx"), 6], 3]],
                vec![sym("wo"), sym("i64"), vec![sym("+"), true, sym("widx")]],
                vec![
                    sym("bw"),
                    sym("i64"),
                    vec![
                        sym("and"),
                        vec![
                            sym("shr"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 0], sym("widx")]
                                ],
                                0
                            ],
                            sym("sh")
                        ],
                        sym("msk")
                    ]
                ],
                vec![sym("nbw"), sym("i64"), vec![sym("xor"), sym("bw"), -1]],
                vec![
                    sym("rtw"),
                    sym("i64"),
                    vec![
                        sym("and"),
                        vec![
                            sym("and"),
                            vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wo")], 32], sym("sh")],
                            sym("msk")
                        ],
                        sym("nbw")
                    ]
                ],
                vec![
                    sym("raw"),
                    sym("i64"),
                    vec![
                        sym("and"),
                        vec![
                            sym("and"),
                            vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wo")], 80], sym("sh")],
                            sym("msk")
                        ],
                        sym("nbw")
                    ]
                ],
                vec![
                    sym("pp"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("p"), vec![sym("shl"), sym("i"), 3]]]
                ],
                vec![
                    sym("tp"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), true, 176], vec![sym("shl"), sym("idx"), 3]]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("skipz"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("nzw"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("and"),
                                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wo")], 128], sym("sh")],
                                    sym("msk")
                                ],
                                sym("nbw")
                            ]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("nzw"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("k"), sym("i64"), vec![sym("ctz"), sym("nzw")]]],
                            vec![
                                sym("storex"),
                                sym("i64"),
                                sym("pp"),
                                sym("k"),
                                8,
                                0,
                                vec![sym("loadx"), sym("i64"), sym("tp"), sym("k"), 8, 0]
                            ],
                            vec![sym("set!"), sym("nzw"), vec![sym("and"), sym("nzw"), vec![sym("-"), sym("nzw"), 1]]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("or"), vec![sym("or"), sym("rtw"), sym("raw")], sym("bw")], 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("rtw"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("otop"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 24]]],
                            vec![
                                sym("while"),
                                vec![sym("!="), sym("rtw"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("k"), sym("i64"), vec![sym("ctz"), sym("rtw")]]],
                                    vec![
                                        sym("storex"),
                                        sym("i64"),
                                        sym("pp"),
                                        sym("k"),
                                        8,
                                        0,
                                        vec![sym("+"), vec![sym("loadx"), sym("i64"), sym("tp"), sym("k"), 8, 0], sym("otop")]
                                    ],
                                    vec![sym("set!"), sym("rtw"), vec![sym("and"), sym("rtw"), vec![sym("-"), sym("rtw"), 1]]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("raw"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 32]]],
                            vec![
                                sym("while"),
                                vec![sym("!="), sym("raw"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("k"), sym("i64"), vec![sym("ctz"), sym("raw")]]],
                                    vec![
                                        sym("storex"),
                                        sym("i64"),
                                        sym("pp"),
                                        sym("k"),
                                        8,
                                        0,
                                        vec![sym("+"), vec![sym("loadx"), sym("i64"), sym("tp"), sym("k"), 8, 0], sym("act")]
                                    ],
                                    vec![sym("set!"), sym("raw"), vec![sym("and"), sym("raw"), vec![sym("-"), sym("raw"), 1]]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("bw"), 0],
                        vec![
                            sym("storex"),
                            sym("i64"),
                            sym("pp"),
                            vec![sym("ctz"), sym("bw")],
                            8,
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("q")], 0]
                        ],
                        vec![sym("set!"), sym("q"), vec![sym("+"), sym("q"), 8]],
                        vec![sym("set!"), sym("bw"), vec![sym("and"), sym("bw"), vec![sym("-"), sym("bw"), 1]]]
                    ]
                ]
            ],
            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("take")]]
        ]
    ], vec![sym("ret"), sym("q")]]], vec![
        sym("routine"),
        "rt_acr_dimg_try",
        vec![
            vec![true, sym("i64")],
            vec![sym("tc"), sym("i64")],
            vec![sym("srsp"), sym("i64")],
            vec![sym("used"), sym("i64")],
            vec![sym("bm"), sym("i64")],
            vec![sym("nbw"), sym("i64")],
            vec![sym("lim"), sym("i64")],
            vec![sym("otop"), sym("i64")],
            vec![sym("act"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("memset"),
            vec![sym("i64->ptr"), sym("bm")],
            vec![sym("trunc"), sym("i8"), 0],
            vec![sym("shl"), sym("nbw"), 3]
        ],
        vec![
            sym("let"),
            vec![vec![sym("ctx"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 40]]]],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 0, sym("bm")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 8, sym("lim")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 16, true],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 24, sym("otop")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 32, sym("act")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("q0"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_acr_dimg_pack",
                            vec![sym("+"), sym("tc"), 122880],
                            14,
                            0,
                            vec![sym("+"), sym("bm"), vec![sym("shl"), sym("nbw"), 3]],
                            sym("ctx")
                        ]
                    ],
                    vec![
                        sym("q1"),
                        sym("i64"),
                        vec![sym("call"), "rt_acr_dimg_pack", vec![sym("+"), sym("tc"), 8], 63, 14, sym("q0"), sym("ctx")]
                    ],
                    vec![
                        sym("q2"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_acr_dimg_pack",
                            vec![sym("+"), sym("tc"), 63392],
                            4,
                            77,
                            sym("q1"),
                            sym("ctx")
                        ]
                    ],
                    vec![
                        sym("q3"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_acr_dimg_pack",
                            vec![sym("+"), sym("tc"), 65472],
                            8,
                            81,
                            sym("q2"),
                            sym("ctx")
                        ]
                    ],
                    vec![
                        sym("q4"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_acr_dimg_pack",
                            vec![sym("+"), sym("tc"), 69632],
                            21,
                            89,
                            sym("q3"),
                            sym("ctx")
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("call"),
                        "rt_acr_dimg_pack",
                        sym("srsp"),
                        vec![sym("shr"), sym("used"), 3],
                        110,
                        sym("q4"),
                        sym("ctx")
                    ]
                ]
            ]
        ]
    ]]
}

/// Emit the lock-free fan-in lane of native main's mailbox: green senders on workers push single immediate words onto
/// a Treiber stack instead of contending for main's mailbox lock. Every locked delivery to main first spills the lane
/// into the queue, and main takes the lane under its lock only once the queue is empty. The head word packs the
/// newest node with the lane depth in bits 48..63; nodes are 16 bytes (+0 next, +8 word) from worker magazines
/// (sched TC+127696) refilled from the worker return batch (slot+8) or the shared free stack acr_mlane_free.
pub fn xa_acr_links_mlane() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_mlane_node",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("mw"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                            0
                        ]
                    ],
                    vec![
                        sym("slot"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("mw"), 0],
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mw")], 48], 127696],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("slot"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("h"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("h"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("h"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 16, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 24, 0]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("h"),
                                    vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_mlane_free"]], 0, 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("h"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 65536, 3, 34, -1, 0]],
                                        vec![sym("i"), sym("i64"), 1]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("i"), 4096],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("m"), vec![sym("shl"), sym("i"), 4]]],
                                            0,
                                            vec![
                                                sym("if"),
                                                vec![sym("<"), sym("i"), 4095],
                                                vec![sym("+"), sym("m"), vec![sym("shl"), vec![sym("+"), sym("i"), 1], 4]],
                                                0
                                            ]
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 0, vec![sym("+"), sym("m"), 16]],
                                    vec![sym("set!"), sym("h"), sym("m")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("slot")],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 0]
                    ],
                    vec![sym("ret"), sym("h")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_mlane_free_chain",
            vec![vec![sym("first"), sym("i64")], vec![sym("last"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("fp"), sym("i64"), vec![sym("sym-addr"), "acr_mlane_free"]],
                    vec![sym("done"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), sym("done"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("old"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]]],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("last")], 0, sym("old")],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("_seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, sym("old"), sym("first")],
                            vec![sym("if"), sym("ok"), vec![sym("set!"), sym("done"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_mlane_push",
            vec![vec![sym("act"), sym("i64")], vec![sym("word"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("impl"), vec![sym("acr-lib"), vec![sym("ret"), 0]]],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sim_seed"]], 0],
                    0
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("mcap"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_max_mbox"]], 0]
                    ],
                    vec![sym("hp"), sym("i64"), vec![sym("sym-addr"), "acr_mlane_head"]],
                    vec![sym("h"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("mcap"), 65536],
                        vec![
                            sym(">="),
                            vec![
                                sym("+"),
                                vec![
                                    sym("+"),
                                    vec![
                                        sym("+"),
                                        vec![sym("shr"), sym("h"), 48],
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168]
                                    ],
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 224]
                                ],
                                8192
                            ],
                            sym("mcap")
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), vec![sym("shr"), sym("h"), 48], 64],
                    vec![
                        sym("let"),
                        vec![vec![sym("mlk"), sym("i64"), vec![sym("+"), sym("act"), 64]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 1], 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("sr"), sym("i64"), vec![sym("call"), "rt_acr_mlane_spill_locked", sym("act")]]],
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0],
                                vec![sym("if"), vec![sym("<"), sym("sr"), 0], vec![sym("ret"), 0]],
                                vec![sym("set!"), sym("h"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0]]
                            ]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym(">="), vec![sym("shr"), sym("h"), 48], 4096], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("n"), sym("i64"), vec![sym("call"), "rt_acr_mlane_node"]],
                        vec![sym("done"), sym("i64"), 0]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), 0]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 8, sym("word")],
                    vec![
                        sym("while"),
                        vec![sym("=="), sym("done"), 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("n")],
                            0,
                            vec![sym("and"), sym("h"), 281474976710655]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![
                                sym("cas"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("hp")],
                                0,
                                sym("h"),
                                vec![sym("or"), sym("n"), vec![sym("shl"), vec![sym("+"), vec![sym("shr"), sym("h"), 48], 1], 48]]
                            ],
                            vec![
                                sym("if"),
                                sym("ok"),
                                vec![sym("set!"), sym("done"), 1],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("h"), sym("seen")],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), vec![sym("shr"), sym("h"), 48], 4096],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("slot"), sym("i64"), vec![sym("call"), "rt_acr_mag_slot", 127696]]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("n")],
                                                0,
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]
                                            ],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, sym("n")],
                                            vec![sym("ret"), 0]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("h"), 0],
                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 120], 0]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 152, 1],
                            vec![sym("sys-void"), sym("futex"), vec![sym("+"), sym("act"), 152], 129, 1, 0, 0, 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_wake_stats"]], 0],
                            1
                        ],
                        vec![sym("call-void"), "rt_acr_wake_stat_k", 6]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ]
    ]
}

/// Emit lock-free per-green-actor immediate fan-in lane (act+152) and worker return-batch helpers.
// local
fn xa_acr_links_glane_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_mlane_ret_one",
            vec![vec![sym("node"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("mw"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                            0
                        ]
                    ],
                    vec![
                        sym("slot"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("mw"), 0],
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mw")], 48], 127696],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("slot"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_acr_mlane_free_chain", sym("node"), sym("node")],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8]],
                        vec![
                            sym("cnt"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 24], 1]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("node")], 0, sym("hd")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8, sym("node")],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("hd"), 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 16, sym("node")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("cnt"), 256],
                        vec![
                            sym("let"),
                            vec![vec![sym("tl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 16]]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 16, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 24, 0],
                            vec![sym("call-void"), "rt_acr_mlane_free_chain", sym("node"), sym("tl")]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 24, sym("cnt")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_mlane_free_list",
            vec![vec![sym("first"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("first"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("i64"), sym("first")], vec![sym("last"), sym("i64"), sym("first")]],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("p"), 0],
                    vec![sym("set!"), sym("last"), sym("p")],
                    vec![sym("set!"), sym("p"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]]
                ],
                vec![sym("call-void"), "rt_acr_mlane_free_chain", sym("first"), sym("last")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_glane_wake",
            vec![vec![sym("act"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("mlk"), sym("i64"), vec![sym("+"), sym("act"), 64]],
                    vec![
                        sym("warr"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_workers_ptr"]],
                            0
                        ]
                    ],
                    vec![
                        sym("cur_w"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                            0
                        ]
                    ],
                    vec![sym("w"), sym("i64"), 0],
                    vec![sym("need_wake"), sym("i64"), 0],
                    vec![sym("wake_peer"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 1], 0],
                    vec![sym("call-void"), "rt_spin_lock", sym("mlk")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 88], 0],
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16], 4],
                        vec![sym("!="), sym("warr"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("widx"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">="), sym("widx"), 0],
                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128], 0],
                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 144], 0],
                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16], 4],
                                vec![
                                    sym("=="),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sim_seed"]], 0],
                                    0
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("tw"), sym("i64"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("widx"), 192]]],
                                    vec![
                                        sym("tstc"),
                                        sym("i64"),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tw")], 48]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("tstc"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16, 0],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("ir"), sym("i64"), vec![sym("call"), "rt_acr_inbox_push", sym("tw"), sym("act"), 0]]],
                                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0],
                                            vec![sym("call-void"), "rt_acr_inbox_wake", sym("tw"), sym("ir")],
                                            vec![sym("ret")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">="), sym("widx"), 0],
                            vec![sym("set!"), sym("w"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("widx"), 192]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 1], 0],
                                vec![sym("call-void"), "rt_spin_lock", sym("w")]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("widx2"),
                                        sym("i64"),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 8]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("widx2"), sym("widx")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16], 4],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 144], 0],
                                                    vec![sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("act")]
                                                ],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16, 0],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, 0],
                                                vec![sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")],
                                                vec![sym("set!"), sym("wake_peer"), 1],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("w"), sym("cur_w")],
                                                    vec![sym("set!"), sym("need_wake"), vec![sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]]
                                                ]
                                            ]
                                        ],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 0],
                                        vec![sym("break")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 0],
                                        vec![sym("set!"), sym("widx"), sym("widx2")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("need_wake"), 0],
                    vec![sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("need_wake")]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("wake_peer"), 0], vec![sym("=="), sym("need_wake"), 0]],
                    vec![sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_glane_push",
            vec![vec![sym("act"), sym("i64")], vec![sym("word"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("impl"), vec![sym("acr-lib"), vec![sym("ret"), 0]]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("mcap"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_max_mbox"]], 0]
                    ],
                    vec![sym("hp"), sym("i64"), vec![sym("+"), sym("act"), 152]],
                    vec![sym("h"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0]]
                ],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("h"), 1], 0], vec![sym("ret"), -3]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("and"), sym("h"), 2], 0],
                        vec![sym("<"), sym("mcap"), 65536],
                        vec![sym(">="), vec![sym("shr"), sym("h"), 48], 4096]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("dm"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("shr"), sym("h"), 48],
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), vec![sym("+"), sym("dm"), 12288], sym("mcap")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("plen"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 112], 0],
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 224],
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), vec![sym("+"), vec![sym("+"), sym("dm"), sym("plen")], 8192], sym("mcap")],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("mw"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                                0
                            ]
                        ],
                        vec![
                            sym("slot"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("mw"), 0],
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mw")], 48], 127696],
                                0
                            ]
                        ],
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("slot"), 0],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0],
                                0
                            ]
                        ],
                        vec![sym("done"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("n"), 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("slot")],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 0]
                        ],
                        vec![sym("set!"), sym("n"), vec![sym("call"), "rt_acr_mlane_node"]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), 0]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 8, sym("word")],
                    vec![
                        sym("while"),
                        vec![sym("=="), sym("done"), 0],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("h"), 3], 2],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("n")],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, sym("n")],
                                vec![sym("ret"), vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("h"), 1], 0], -3, 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), vec![sym("shr"), sym("h"), 48], 4096],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("n")],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, sym("n")],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("n")],
                            0,
                            vec![sym("and"), sym("h"), 281474976710652]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![
                                sym("cas"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("hp")],
                                0,
                                sym("h"),
                                vec![
                                    sym("or"),
                                    vec![sym("or"), sym("n"), 2],
                                    vec![sym("shl"), vec![sym("+"), vec![sym("shr"), sym("h"), 48], 1], 48]
                                ]
                            ],
                            vec![
                                sym("if"),
                                sym("ok"),
                                vec![sym("set!"), sym("done"), 1],
                                vec![sym("progn"), vec![sym("spin-hint")], vec![sym("set!"), sym("h"), sym("seen")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16], 4],
                        vec![sym("call-void"), "rt_acr_glane_wake", sym("act")]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_glane_spill_locked",
            vec![vec![sym("act"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("hp"), sym("i64"), vec![sym("+"), sym("act"), 152]],
                    vec![sym("h0"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("shr"), sym("h0"), 48], 0],
                        vec![sym("!="), vec![sym("and"), sym("h0"), 1], 0]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("c"), sym("i64"), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0, 2]]],
                    vec![sym("if"), vec![sym("=="), vec![sym("shr"), sym("c"), 48], 0], vec![sym("ret"), 0]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rem"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_acr_mlane_append_chain",
                                    sym("act"),
                                    vec![sym("call"), "rt_acr_mlane_reverse", vec![sym("and"), sym("c"), 281474976710652]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rem"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_mlane_free_list", sym("rem")],
                                vec![sym("ret"), -2]
                            ]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit batched worker local ID allocation and worker send-target cache helpers.
// local
fn xa_acr_links_fast_helpers() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_alloc_lid",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![
                        sym(">"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]], 0],
                        256
                    ],
                    vec![
                        sym("=="),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sim_seed"]], 0],
                        0
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("mw"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                                0
                            ]
                        ],
                        vec![
                            sym("slot"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("mw"), 0],
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mw")], 48], 127552],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("slot"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]],
                                vec![sym("end"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("cur"), sym("end")],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, vec![sym("+"), sym("cur"), 1]],
                                    vec![sym("ret"), sym("cur")]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("ap"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_next_local_id"]]]],
                                vec![
                                    sym("while"),
                                    vec![sym("=="), 1, 1],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("g"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("ap"), 0]],
                                            vec![sym("base"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("g"), 2], 2, sym("g")]]
                                        ],
                                        vec![sym("if"), vec![sym("u>="), sym("base"), 4294967230], vec![sym("break")]],
                                        vec![
                                            sym("let-mv"),
                                            vec![vec![sym("_old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                            vec![sym("cas"), sym("i64"), sym("ap"), 0, sym("g"), vec![sym("+"), sym("base"), 64]],
                                            vec![
                                                sym("if"),
                                                sym("ok"),
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), sym("slot")],
                                                        0,
                                                        vec![sym("+"), sym("base"), 1]
                                                    ],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), sym("slot")],
                                                        8,
                                                        vec![sym("+"), sym("base"), 64]
                                                    ],
                                                    vec![sym("ret"), sym("base")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("tailcall"), "rt_w2p_alloc_local_id"]
        ],
        vec![
            sym("routine"),
            "rt_acr_wsc_set",
            vec![vec![sym("w"), sym("i64")], vec![sym("act"), sym("i64")], vec![sym("lid"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("stc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]],
                    vec![
                        sym("old"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127536]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("old"), sym("act")],
                    vec![sym("progn"), vec![sym("call-void"), "rt_acr_desc_release", sym("act")], vec![sym("ret")]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127536]],
                    0,
                    sym("act")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127544]],
                    0,
                    sym("lid")
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("old"), 0],
                    vec![sym("call-void"), "rt_acr_desc_release", sym("old")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_wsc_clear",
            vec![vec![sym("stc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("old"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127536]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("old"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127536]], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127544]], 0, 0],
                        vec![sym("call-void"), "rt_acr_desc_release", sym("old")]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit zero-GC scheduler-side direct park evacuation for small pid/pair-only nurseries (inverse of park_heap_direct).
// local
fn xa_acr_links_park_direct() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_nursery_direct_p",
        vec![vec![sym("tc"), sym("i64")], vec![sym("cns"), sym("i64")], vec![sym("used"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("<"), sym("used"), 0],
                vec![sym(">"), sym("used"), 128],
                vec![sym("!="), vec![sym("and"), sym("used"), 7], 0]
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("let"),
            vec![vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("tc")]]],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 40], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 64], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 72], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 96], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 104], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 112], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 128], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 200], 0],
                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("tp"), 272], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 280], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 320], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 400], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 480], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 65496], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 69648], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 69720], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 70056], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 73696], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 73704], 0]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![sym("p"), sym("i64"), sym("cns")],
                vec![sym("end"), sym("i64"), vec![sym("+"), sym("cns"), sym("used")]]
            ],
            vec![
                sym("while"),
                vec![sym("u<"), sym("p"), sym("end")],
                vec![
                    sym("let"),
                    vec![vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("h"), 4168],
                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 16]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("h"), 6152],
                            vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 24]],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("p"), sym("end")], 1, 0]]
        ]
    ], vec![sym("routine"), "rt_acr_park_evac_direct", vec![vec![sym("act"), sym("i64")], vec![sym("atc"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![sym("stk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 40]],
        vec![sym("ssz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 48]],
        vec![sym("srsp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 24]],
        vec![sym("top"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("stk"), sym("ssz")], 2560]],
        vec![sym("cns"), sym("i64"), vec![sym("+"), sym("top"), 896]],
        vec![
            sym("nsz"),
            sym("i64"),
            vec![
                sym("load-acq"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_bytes"]],
                0
            ]
        ],
        vec![sym("x64"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 0], 1, 0]]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("=="), sym("stk"), 0],
            vec![sym("=="), sym("srsp"), 0],
            vec![sym("=="), sym("atc"), vec![sym("+"), sym("stk"), sym("ssz")]]
        ],
        vec![sym("ret"), 0]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("atc")], 16], sym("cns")],
            vec![
                sym("!="),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("atc")], 24],
                vec![sym("+"), sym("cns"), sym("nsz")]
            ],
            vec![
                sym("!="),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("atc")], 120],
                vec![sym("+"), sym("cns"), sym("nsz")]
            ],
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("atc")], 136], 512]
        ],
        vec![sym("ret"), 0]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("atc")], 344], 0],
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("atc")], 352], 0],
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("atc")], 360], 0],
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("atc")], 376], 0],
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("atc")], 384], 0],
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("atc")], 392], 0]
        ],
        vec![sym("ret"), 0]
    ], vec![
        sym("let"),
        vec![
            vec![
                sym("sv"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("atc"), 122920]], 0]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("u<"), sym("sv"), sym("srsp")],
                vec![sym("u>"), vec![sym("+"), sym("sv"), 48], sym("top")]
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sv")], 0], 0],
                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sv")], 8], 0],
                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sv")], 16], 0],
                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sv")], 24], 0],
                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sv")], 32], 0],
                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sv")], 40], 0]
            ],
            vec![sym("ret"), 0]
        ]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("hp_off"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("x64"), 0], 24, 80]],
            vec![
                sym("saved_hp"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("srsp"), sym("hp_off")]], 0]
            ],
            vec![sym("hlen"), sym("i64"), vec![sym("-"), sym("saved_hp"), sym("cns")]],
            vec![sym("stk_u"), sym("i64"), vec![sym("-"), sym("top"), sym("srsp")]]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("<="), sym("stk_u"), 0],
                vec![sym(">"), vec![sym("+"), 96, sym("stk_u")], 2048],
                vec![sym("!="), vec![sym("and"), sym("stk_u"), 7], 0]
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("if"),
            vec![
                sym("=="),
                vec![sym("call"), "rt_acr_nursery_direct_p", sym("atc"), sym("cns"), sym("hlen")],
                0
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("soff"),
                    sym("i64"),
                    vec![sym("+"), 64, vec![sym("and"), vec![sym("+"), sym("hlen"), 15], -16]]
                ],
                vec![sym("hkey"), sym("i64"), vec![sym("+"), vec![sym("shl"), sym("stk_u"), 16], sym("hlen")]],
                vec![sym("hc"), sym("i64"), vec![sym("call"), "rt_acr_dimg_hint", sym("hkey"), 32]],
                vec![
                    sym("cls"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("hc"), 32],
                        sym("hc"),
                        vec![
                            sym("shr"),
                            vec![
                                sym("-"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), sym("soff"), vec![sym("call"), "rt_acr_park_snap_bytes", sym("atc")]],
                                    sym("stk_u")
                                ],
                                1
                            ],
                            6
                        ]
                    ]
                ],
                vec![
                    sym("blk"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("cls"), 31],
                        vec![sym("call"), "rt_acr_cblk_alloc", sym("cls")],
                        0
                    ]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("blk"), 0], vec![sym("ret"), 0]],
            vec![
                sym("if"),
                vec![sym(">"), sym("hlen"), 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("hb"), sym("i64"), vec![sym("+"), sym("blk"), 64]],
                        vec![sym("delta"), sym("i64"), vec![sym("-"), sym("hb"), sym("cns")]],
                        vec![
                            sym("rs"),
                            sym("i64"),
                            vec![sym("+"), sym("srsp"), vec![sym("if"), vec![sym("!="), sym("x64"), 0], 0, 16]]
                        ],
                        vec![
                            sym("fp"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![sym("+"), sym("srsp"), vec![sym("if"), vec![sym("!="), sym("x64"), 0], 40, 0]]
                                ],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), sym("hb")],
                        vec![sym("i64->ptr"), sym("cns")],
                        sym("hlen")
                    ],
                    vec![
                        sym("call-void"),
                        "rt_acr_rebase_range",
                        sym("rs"),
                        vec![sym("+"), sym("rs"), vec![sym("if"), vec![sym("!="), sym("x64"), 0], 16, 32]],
                        sym("cns"),
                        sym("hlen"),
                        sym("delta")
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("x64"), 0],
                        vec![
                            sym("call-void"),
                            "rt_acr_rebase_range",
                            vec![sym("+"), sym("srsp"), 32],
                            vec![sym("+"), sym("srsp"), 40],
                            sym("cns"),
                            sym("hlen"),
                            sym("delta")
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("and"), vec![sym("!="), sym("fp"), 0], vec![sym("=="), vec![sym("and"), sym("fp"), 7], 0]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("n"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("fp"), 8]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">"), sym("n"), 0], vec![sym("<"), sym("n"), 65536]],
                                vec![
                                    sym("call-void"),
                                    "rt_acr_rebase_range",
                                    vec![sym("-"), sym("fp"), vec![sym("shl"), vec![sym("+"), sym("n"), 1], 3]],
                                    vec![sym("-"), sym("fp"), 8],
                                    sym("cns"),
                                    sym("hlen"),
                                    sym("delta")
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("fp"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_acr_rebase_range",
                        vec![sym("+"), sym("atc"), 232],
                        vec![sym("+"), sym("atc"), 264],
                        sym("cns"),
                        sym("hlen"),
                        sym("delta")
                    ],
                    vec![
                        sym("call-void"),
                        "rt_acr_rebase_range",
                        vec![sym("+"), sym("atc"), 65480],
                        vec![sym("+"), sym("atc"), 65488],
                        sym("cns"),
                        sym("hlen"),
                        sym("delta")
                    ],
                    vec![
                        sym("call-void"),
                        "rt_acr_rebase_range",
                        vec![sym("+"), sym("atc"), 69744],
                        vec![sym("+"), sym("atc"), 69800],
                        sym("cns"),
                        sym("hlen"),
                        sym("delta")
                    ],
                    vec![
                        sym("call-void"),
                        "rt_acr_rebase_pairs",
                        sym("hb"),
                        vec![sym("+"), sym("hb"), sym("hlen")],
                        sym("cns"),
                        sym("hlen"),
                        sym("delta")
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("srsp"), sym("hp_off")]],
                        0,
                        sym("cns")
                    ]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 0, sym("cls")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 8, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 16, sym("hlen")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 24, 0],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("blk")],
                56,
                vec![
                    sym("or"),
                    sym("hkey"),
                    vec![sym("if"), vec![sym("<"), sym("hc"), 32], vec![sym("shl"), 1, 40], 0]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248, sym("blk")],
            vec![sym("ret"), sym("blk")]
        ]
    ]]]]
}

/// Emit frameless leaf local green immediate delivery and dTLB-clean recv-match stash helpers.
// local
fn xa_acr_links_fast_msg() -> Val {
    vec![vec![sym("routine"), "rt_acr_deliver_imm_wake", vec![vec![sym("cur_w"), sym("i64")], vec![sym("mlk"), sym("i64")], vec![sym("old_rn"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("!="), sym("old_rn"), 0], vec![sym("progn"), xa_acr_cl_push_pub_form(sym("cur_w"), sym("old_rn"), None), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0], vec![sym("call-void"), "rt_acr_wake_sleeping_peer", sym("cur_w")], vec![sym("ret"), 1]]], vec![sym("call-void"), "rt_acr_signal_sleeping_peer", sym("cur_w")], vec![sym("ret"), 1]], vec![sym("routine"), "rt_acr_deliver_imm_fast", vec![vec![sym("act"), sym("i64")], vec![sym("payload"), sym("i64")], vec![sym("cur_w"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("or"), vec![sym("=="), sym("cur_w"), 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_glane_any"]], 0], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sim_seed"]], 0], 0], vec![sym("<="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_max_mbox"]], 0], 1], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 80], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 8], 0]], vec![sym("tailcall"), "rt_acr_deliver_msg", sym("act"), sym("payload"), 1]], vec![sym("let"), vec![vec![sym("cl_em0"), sym("i64"), 0]], xa_acr_cl_owner_empty_form(sym("cur_w"), sym("cl_em0")), vec![sym("if"), vec![sym("=="), sym("cl_em0"), 0], vec![sym("tailcall"), "rt_acr_deliver_msg", sym("act"), sym("payload"), 1]]], vec![sym("let"), vec![vec![sym("mlk"), sym("i64"), vec![sym("+"), sym("act"), 64]]], vec![sym("if"), vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 1], 0], vec![sym("tailcall"), "rt_acr_deliver_msg", sym("act"), sym("payload"), 1]], vec![sym("let"), vec![vec![sym("btc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 32]]], vec![sym("if"), vec![sym("or"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 88], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16], 4], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168], 0], vec![sym("and"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 112], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 224], 0]], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 144], 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128], -2], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 8], vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 72]], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 152], 0], vec![sym("=="), sym("btc"), 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 24], 0], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248], 0], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("btc"), 122960]], 0], 0]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0], vec![sym("tailcall"), "rt_acr_deliver_msg", sym("act"), sym("payload"), 1]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("btc"), 122960]], 0, vec![sym("xor"), sym("payload"), 3]], vec![sym("let"), vec![vec![sym("old_rn"), sym("i64"), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 80, sym("act")]]], vec![sym("if"), vec![sym("!="), sym("old_rn"), 0], vec![sym("tailcall"), "rt_acr_deliver_imm_wake", sym("cur_w"), sym("mlk"), sym("old_rn")]], vec![sym("let"), vec![vec![sym("wake_i"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_nappers"]], 0], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0]], 1, 0]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0], vec![sym("if"), vec![sym("!="), sym("wake_i"), 0], vec![sym("tailcall"), "rt_acr_deliver_imm_wake", sym("cur_w"), 0, 0]], vec![sym("ret"), 1]]]]]], vec![sym("routine"), "rt_acr_recv_stash_take", None, sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2], vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 32], 0]], vec![sym("tailcall"), "rt_w2p_sb_cap_err_val"]], vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122968]], 0], 0], vec![sym("ret"), vec![None]]], vec![sym("let"), vec![vec![sym("st"), sym("val"), vec![sym("tc-load"), sym("root-stash")]]], vec![sym("tc-store"), sym("root-stash"), vec![None]], vec![sym("ret"), vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("st")], 0], vec![None], sym("st")]]]], vec![sym("routine"), "rt_acr_recv_stash_put", vec![vec![sym("lst"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2], vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 32], 0]], vec![sym("tailcall"), "rt_w2p_sb_cap_err_val"]], vec![sym("let"), vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]], vec![sym("if"), vec![sym("!="), vec![sym("val->i64"), sym("lst")], 7], vec![sym("progn"), vec![sym("if"), vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("lst")], 7], 1], vec![sym("tailcall"), "rt_w2p_err_type_val"]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122968]], 0, 1], vec![sym("let"), vec![vec![sym("ad"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]]], vec![sym("if"), vec![sym(">"), sym("ad"), 0], vec![sym("let"), vec![vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("lst")], 1]], vec![sym("a0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 63424]], 0]], vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]]], vec![sym("if"), vec![sym("and"), vec![sym("u>="), sym("obj"), sym("a0")], vec![sym("u<"), sym("obj"), sym("cur_hp")]], vec![sym("let"), vec![vec![sym("top"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("tc"), 63424], vec![sym("shl"), vec![sym("-"), sym("ad"), 1], 5]]]]], vec![sym("store"), sym("i64"), sym("top"), 16, vec![sym("or"), vec![sym("load"), sym("i64"), sym("top"), 16], 1]]]]]]]]], vec![sym("if"), vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122968]], 0], 0], vec![sym("tc-store"), sym("root-stash"), sym("lst")]], vec![sym("ret"), vec![None]]]], vec![sym("routine"), "rt_acr_pool_lock", vec![vec![sym("lk"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), sym("lk")]]], vec![sym("if"), vec![sym("=="), vec![sym("xchg"), sym("i64"), sym("lp"), 0, 1], 0], vec![sym("ret")]], vec![sym("let"), vec![vec![sym("sp"), sym("i64"), 0]], vec![sym("while"), vec![sym("=="), 1, 1], vec![sym("while"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), sym("lp"), 0], 0], vec![sym("set!"), sym("sp"), vec![sym("+"), sym("sp"), 1]], vec![sym("if"), vec![sym(">="), sym("sp"), 64], vec![sym("progn"), vec![sym("sys-void"), sym("sched_yield")], vec![sym("set!"), sym("sp"), 0]], vec![sym("spin-hint")]]], vec![sym("if"), vec![sym("=="), vec![sym("xchg"), sym("i64"), sym("lp"), 0, 1], 0], vec![sym("ret")]]]]]]]
}

/// Emit native-main actor bootstrap and current-actor lookup (shared by xa-acr-rt-core-routines).
pub fn xa_acr_rt_core_main_actor() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_no_thp_main",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("linux-kernel"),
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 123000]],
                        0,
                        1
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![
                                sym("=="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_opt_sbworker"]], 0],
                                0
                            ],
                            vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                                vec![
                                    sym("rb"),
                                    sym("i64"),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_base"]],
                                        0
                                    ]
                                ],
                                vec![
                                    sym("re"),
                                    sym("i64"),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_end"]], 0]
                                ],
                                vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                                vec![sym("oe"), sym("i64"), vec![sym("tc-load"), sym("old-end")]],
                                vec![sym("as"), sym("i64"), vec![sym("tc-load"), sym("old-alt-start")]],
                                vec![sym("ae"), sym("i64"), vec![sym("tc-load"), sym("old-alt-end")]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("rb"), 0],
                                    vec![sym("=="), sym("rb"), sym("ns")],
                                    vec![sym("u>"), sym("re"), sym("rb")]
                                ],
                                vec![sym("sys-void"), sym("madvise"), sym("rb"), vec![sym("-"), sym("re"), sym("rb")], 15]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("as"), 1], 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("sb"), sym("i64"), vec![sym("and"), sym("as"), -2]],
                                        vec![sym("rr"), sym("i64"), vec![sym("-"), sym("ae"), sym("sb")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("rr"), 0]],
                                        vec![sym("sys-void"), sym("madvise"), sym("os"), sym("rr"), 15]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("sb"), 0], vec![sym("u>"), sym("rr"), 0]],
                                        vec![sym("sys-void"), sym("madvise"), sym("sb"), sym("rr"), 15]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("oe"), sym("os")]],
                                    vec![sym("sys-void"), sym("madvise"), sym("os"), vec![sym("-"), sym("oe"), sym("os")], 15]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_ensure_main",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("mp"), sym("i64"), vec![sym("sym-addr"), "acr_main_act"]],
                    vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("mp")], 0]]
                ],
                vec![sym("if"), vec![sym("!="), sym("cur"), 0], vec![sym("ret"), sym("cur")]],
                vec![
                    sym("let"),
                    vec![vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_main_lock"]]],
                    vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                    vec![
                        sym("set!"),
                        sym("cur"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("mp")], 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("ret"), sym("cur")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("act"), sym("i64"), vec![sym("call"), "rt_acr_desc_alloc"]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("act"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                vec![sym("call-void"), "rt_gc_oom"],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("ap"), sym("ptr"), vec![sym("i64->ptr"), sym("act")]]],
                            vec![sym("store"), sym("i64"), sym("ap"), 0, 1],
                            vec![sym("store"), sym("i64"), sym("ap"), 8, -1],
                            vec![sym("store"), sym("i64"), sym("ap"), 16, 7],
                            vec![sym("store"), sym("i64"), sym("ap"), 32, 0],
                            vec![sym("store-rel"), sym("i64"), sym("ap"), 88, 1],
                            vec![sym("store"), sym("val"), sym("ap"), 104, vec![None]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("tk"), sym("i64"), vec![sym("tc-load"), sym("thread-kind")]]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("tk"), 4294967295], 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("nid"),
                                            sym("i64"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
                                        ]
                                    ],
                                    vec![sym("tc-store"), sym("thread-kind"), vec![sym("or"), vec![sym("shl"), sym("nid"), 32], 1]]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_tbl_insert", sym("act")],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mp")], 0, sym("act")],
                        vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                        vec![sym("call-void"), "rt_acr_no_thp_main"],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_cap"]], 0],
                                0
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("mdef"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 1024, 4096]],
                                    vec![
                                        sym("mcap"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_acr_parse_env_u64",
                                            vec![sym("val->i64"), vec![sym("data"), "acr_d_env_msg_pool_cap"]],
                                            23,
                                            sym("mdef"),
                                            0,
                                            65536
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_cap"]],
                                    0,
                                    vec![sym("+"), sym("mcap"), 1]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("<="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_cap"]],
                                    0
                                ],
                                0
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ocap"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_acr_parse_env_u64",
                                            vec![sym("val->i64"), vec![sym("data"), "acr_d_env_old_pool_cap"]],
                                            23,
                                            67108864,
                                            0,
                                            1073741824
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_cap"]],
                                    0,
                                    vec![sym("+"), sym("ocap"), 1]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("act")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_current_actor",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("act"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("act"), 0], vec![sym("ret"), sym("act")]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122896]], 0],
                            0
                        ],
                        vec![
                            sym("and"),
                            vec![sym("!="), vec![sym("tc-load"), sym("thread-kind")], 0],
                            vec![sym("!="), vec![sym("and"), vec![sym("tc-load"), sym("thread-kind")], 4294967295], 1]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_not_actor"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("tailcall"), "rt_acr_ensure_main"]
            ]
        ]
    ]
}

/// Emit rt_acr_stpl_alloc with mmap outside acr_stpl_lock so 128..256 workers never convoy on first detach.
pub fn xa_acr_links_stpl_alloc() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_stpl_alloc",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_stpl_lock"]],
                    vec![sym("r"), sym("i64"), 0],
                    vec![sym("drop_m"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("p"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stpl_ptr"]], 0]
                        ],
                        vec![
                            sym("e"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stpl_end"]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("p"), 0],
                            vec![sym("u>"), vec![sym("+"), sym("p"), sym("sz")], sym("e")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("<"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stpl_bytes"]], 0],
                                4194304
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 65536, 3, 34, -1, 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                                    vec![
                                        sym("set!"),
                                        sym("p"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stpl_ptr"]], 0]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("e"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stpl_end"]], 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("p"), 0],
                                            vec![sym("u<="), vec![sym("+"), sym("p"), sym("sz")], sym("e")]
                                        ],
                                        vec![sym("set!"), sym("drop_m"), sym("m")],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("<"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stpl_bytes"]], 0],
                                                4194304
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("impl"), vec![sym("acr-lib"), vec![sym("call-void"), "rt_acr_lib_track", sym("m"), 65536]]],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stpl_bytes"]],
                                                    0,
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stpl_bytes"]], 0],
                                                        65536
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("p"), sym("m")],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stpl_end"]],
                                                    0,
                                                    vec![sym("+"), sym("m"), 65536]
                                                ]
                                            ],
                                            vec![sym("progn"), vec![sym("set!"), sym("drop_m"), sym("m")], vec![sym("set!"), sym("p"), 0]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("p"), 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("p"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stpl_ptr"]],
                                0,
                                vec![sym("+"), sym("p"), sym("sz")]
                            ],
                            vec![sym("set!"), sym("r"), sym("p")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("drop_m"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("drop_m"), 65536]
                ],
                vec![sym("ret"), sym("r")]
            ]
        ]
    ]
}

/// Emit static .data globals for the grown-nursery slab pool, chunk-grow serialization and idle-trim hysteresis.
pub fn xa_acr_links_data_ir(acc: Val) -> Val {
    xa_asm(
        acc,
        label("acr_slab_growing"),
        quad_data(0),
        label("acr_tcp_growing"),
        quad_data(0),
        label("acr_slab_act"),
        quad_data(0),
        label("acr_slab_trim_seen"),
        quad_data(0),
        label("acr_slab_trim_ns"),
        quad_data(0),
        label("acr_cap_act"),
        quad_data(0),
        label("acr_cap_trim_seen"),
        quad_data(0),
        label("acr_cap_trim_ns"),
        quad_data(0),
        label("acr_nur_pool_lock"),
        quad_data(0),
        label("acr_nur_pool_free"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_nur_pool_cnt"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_nur_pool_cap"),
        quad_data(0),
        label("acr_nur_pool_bytes"),
        quad_data(0),
        label("acr_nur_bkt_act"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_nur_bkt_seen"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_nur_bkt_ns"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0)
    )
}

/// Return the static .data labels emitted by xa-acr-links-data-ir.
pub fn xa_acr_links_data_labels() -> Val {
    vec![
        "acr_slab_growing",
        "acr_tcp_growing",
        "acr_slab_act",
        "acr_slab_trim_seen",
        "acr_slab_trim_ns",
        "acr_cap_act",
        "acr_cap_trim_seen",
        "acr_cap_trim_ns",
        "acr_nur_pool_lock",
        "acr_nur_pool_free",
        "acr_nur_pool_cnt",
        "acr_nur_pool_cap",
        "acr_nur_pool_bytes",
        "acr_nur_bkt_act",
        "acr_nur_bkt_seen",
        "acr_nur_bkt_ns"
    ]
}

/// Emit grown-nursery pool allocation and release (32K, 64K, 128K, 256K; lock-free worker mags at TC+130176).
// local
fn xa_acr_links_nur_pool_core() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_nur_bucket",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("sz"), 32768], vec![sym("ret"), 0]],
            vec![sym("if"), vec![sym("=="), sym("sz"), 65536], vec![sym("ret"), 1]],
            vec![sym("if"), vec![sym("=="), sym("sz"), 131072], vec![sym("ret"), 2]],
            vec![sym("if"), vec![sym("=="), sym("sz"), 262144], vec![sym("ret"), 3]],
            vec![sym("ret"), -1]
        ],
        vec![
            sym("routine"),
            "rt_acr_nur_pool_cap",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("<"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_pool_cap"]],
                        0
                    ],
                    0
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("if"),
                vec![
                    sym("<="),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_pool_cap"]], 0],
                    0
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("bud"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_budget"]], 0]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("bud"), 33554432],
                        33554432,
                        vec![sym("if"), vec![sym(">"), sym("bud"), 268435456], 268435456, sym("bud")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_nur_pool_reserve",
            vec![vec![sym("sz"), sym("i64")], vec![sym("cap"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_pool_bytes"]]]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("bp"), 0]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("cur"), 0],
                                vec![sym("u>"), vec![sym("+"), sym("cur"), sym("sz")], sym("cap")]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("_old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![sym("cas"), sym("i64"), sym("bp"), 0, sym("cur"), vec![sym("+"), sym("cur"), sym("sz")]],
                            vec![sym("if"), sym("ok"), vec![sym("ret"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_nur_alloc",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("b"), sym("i64"), vec![sym("call"), "rt_acr_nur_bucket", sym("sz")]],
                    vec![
                        sym("cap"),
                        sym("i64"),
                        vec![sym("if"), vec![sym(">="), sym("b"), 0], vec![sym("call"), "rt_acr_nur_pool_cap"], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">="), sym("b"), 0], vec![sym(">"), sym("cap"), 0]],
                    vec![
                        sym("progn"),
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("mslot"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_acr_mag_slot", vec![sym("+"), 130176, vec![sym("shl"), sym("b"), 4]]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("mslot"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("hd"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("mslot")],
                                                0,
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("mslot")],
                                                8,
                                                vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8], 1]
                                            ],
                                            vec![sym("ret"), sym("hd")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_nur_pool_lock"]],
                                vec![
                                    sym("fp"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("sym-addr"), "acr_nur_pool_free"], vec![sym("shl"), sym("b"), 3]]
                                ],
                                vec![
                                    sym("cp"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("sym-addr"), "acr_nur_pool_cnt"], vec![sym("shl"), sym("b"), 3]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0], 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                        vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("hd"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("fp")],
                                                    0,
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("cp")],
                                                    0,
                                                    vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0], 1]
                                                ],
                                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0],
                                                vec![
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_pool_bytes"]],
                                                    0,
                                                    vec![sym("-"), 0, sym("sz")]
                                                ],
                                                vec![
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("i64->ptr"),
                                                        vec![sym("+"), vec![sym("sym-addr"), "acr_nur_bkt_act"], vec![sym("shl"), sym("b"), 3]]
                                                    ],
                                                    0,
                                                    1
                                                ],
                                                vec![sym("ret"), sym("hd")]
                                            ]
                                        ]
                                    ],
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("xadd"),
                            sym("i64"),
                            vec![
                                sym("i64->ptr"),
                                vec![sym("+"), vec![sym("sym-addr"), "acr_nur_bkt_act"], vec![sym("shl"), sym("b"), 3]]
                            ],
                            0,
                            1
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("sys"), sym("mmap"), 0, sym("sz"), 3, 34, -1, 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_nur_free",
            vec![vec![sym("p"), sym("i64")], vec![sym("sz"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("p"), 0], vec![sym("<="), sym("sz"), 0]],
                vec![sym("ret")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("b"), sym("i64"), vec![sym("call"), "rt_acr_nur_bucket", sym("sz")]],
                    vec![
                        sym("cap"),
                        sym("i64"),
                        vec![sym("if"), vec![sym(">="), sym("b"), 0], vec![sym("call"), "rt_acr_nur_pool_cap"], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">="), sym("b"), 0], vec![sym(">"), sym("cap"), 0]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("mslot"),
                                sym("i64"),
                                vec![sym("call"), "rt_acr_mag_slot", vec![sym("+"), 130176, vec![sym("shl"), sym("b"), 4]]]
                            ],
                            vec![sym("wcap"), sym("i64"), vec![sym("shr"), 8, sym("b")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("mslot"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8]]],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("cnt"), sym("wcap")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("p")],
                                            0,
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0]
                                        ],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0, sym("p")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("mslot")],
                                            8,
                                            vec![sym("+"), sym("cnt"), 1]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("cnt"), vec![sym("if"), vec![sym("=="), sym("b"), 0], 1, 0]],
                                            vec![
                                                sym("xadd"),
                                                sym("i64"),
                                                vec![
                                                    sym("i64->ptr"),
                                                    vec![sym("+"), vec![sym("sym-addr"), "acr_nur_bkt_act"], vec![sym("shl"), sym("b"), 3]]
                                                ],
                                                0,
                                                1
                                            ]
                                        ],
                                        vec![sym("ret")]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_acr_nur_pool_reserve", sym("sz"), sym("cap")], 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_nur_pool_lock"]],
                                    vec![
                                        sym("fp"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("sym-addr"), "acr_nur_pool_free"], vec![sym("shl"), sym("b"), 3]]
                                    ],
                                    vec![
                                        sym("cp"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("sym-addr"), "acr_nur_pool_cnt"], vec![sym("shl"), sym("b"), 3]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                    vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("p")],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, sym("p")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("cp")],
                                    0,
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0], 1]
                                ],
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0],
                                vec![
                                    sym("xadd"),
                                    sym("i64"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), vec![sym("sym-addr"), "acr_nur_bkt_act"], vec![sym("shl"), sym("b"), 3]]
                                    ],
                                    0,
                                    1
                                ],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ],
                vec![sym("sys-void"), sym("munmap"), sym("p"), sym("sz")],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Emit grown-nursery pool idle trimming (250 ms hysteresis) and --lib no-TC drain.
// local
fn xa_acr_links_nur_pool_maint() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_nur_keep_floor",
        None,
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("pcap"),
                    sym("i64"),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_pool_cap"]], 0]
                ]
            ],
            vec![sym("ret"), vec![sym("if"), vec![sym("<="), sym("pcap"), 16], 0, 2097152]]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_nur_bkt_idle",
        vec![vec![sym("b"), sym("i64")], vec![sym("now"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("o"), sym("i64"), vec![sym("shl"), sym("b"), 3]],
                vec![
                    sym("act"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "acr_nur_bkt_act"], sym("o")]],
                        0
                    ]
                ],
                vec![sym("sp"), sym("i64"), vec![sym("+"), vec![sym("sym-addr"), "acr_nur_bkt_seen"], sym("o")]],
                vec![sym("tp"), sym("i64"), vec![sym("+"), vec![sym("sym-addr"), "acr_nur_bkt_ns"], sym("o")]],
                vec![sym("ts"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 0]]
            ],
            vec![sym("if"), vec![sym("<="), sym("now"), 0], vec![sym("ret"), 1]],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("ts"), 0],
                    vec![sym("!="), sym("act"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0]]
                ],
                vec![
                    sym("progn"),
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0, sym("act")],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 0, sym("now")],
                    vec![sym("ret"), 0]
                ]
            ],
            vec![
                sym("ret"),
                vec![sym("if"), vec![sym(">="), vec![sym("-"), sym("now"), sym("ts")], 250000000], 1, 0]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_nur_trim_due",
        None,
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("keep_b"), sym("i64"), vec![sym("call"), "rt_acr_nur_keep_floor"]],
                vec![
                    sym("bytes"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_pool_bytes"]],
                        0
                    ]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("keep_b"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![vec![sym("b"), sym("i64"), 0], vec![sym("ts"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("b"), 4],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("bt"),
                                sym("i64"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), vec![sym("sym-addr"), "acr_nur_bkt_ns"], vec![sym("shl"), sym("b"), 3]]
                                    ],
                                    0
                                ]
                            ],
                            vec![
                                sym("ms"),
                                sym("i64"),
                                vec![sym("call"), "rt_acr_mag_slot", vec![sym("+"), 130176, vec![sym("shl"), sym("b"), 4]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("bt"), 0],
                                vec![sym("or"), vec![sym("=="), sym("ts"), 0], vec![sym("<"), sym("bt"), sym("ts")]],
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("and"),
                                        vec![sym(">"), sym("bytes"), sym("keep_b")],
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("load-acq"),
                                                sym("i64"),
                                                vec![
                                                    sym("i64->ptr"),
                                                    vec![sym("+"), vec![sym("sym-addr"), "acr_nur_pool_cnt"], vec![sym("shl"), sym("b"), 3]]
                                                ],
                                                0
                                            ],
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("ms"), 0],
                                        vec![
                                            sym(">"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ms")], 8],
                                            vec![sym("if"), vec![sym("=="), sym("b"), 0], 1, 0]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("ts"), sym("bt")]
                        ]
                    ],
                    vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                ],
                vec![sym("if"), vec![sym("=="), sym("ts"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]],
                        vec![sym("due"), sym("i64"), vec![sym("+"), sym("ts"), 251000000]]
                    ],
                    vec![sym("if"), vec![sym("<="), sym("now"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("due"), sym("now")],
                            sym("due"),
                            vec![sym("+"), sym("now"), 10000000]
                        ]
                    ]
                ]
            ]
        ]
    ], vec![sym("routine"), "rt_acr_nur_pool_trim_idle", vec![
        vec![sym("w"), sym("i64")],
        vec![sym("wseq_s"), sym("i64")],
        vec![sym("dl"), sym("i64")],
        vec![sym("epfd"), sym("i64")]
    ], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![
        sym("let*"),
        vec![
            vec![sym("keep_b"), sym("i64"), vec![sym("call"), "rt_acr_nur_keep_floor"]],
            vec![sym("ba"), sym("i64"), vec![sym("sym-addr"), "acr_nur_pool_bytes"]],
            vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_nur_pool_lock"]],
            vec![sym("now"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("!="), sym("keep_b"), 0],
                vec![
                    sym("<="),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ba")], 0],
                    sym("keep_b")
                ]
            ],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("!="), sym("w"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("has_m"), sym("i64"), 0], vec![sym("bm"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("bm"), 4],
                            vec![
                                sym("if"),
                                vec![
                                    sym(">"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![
                                            sym("i64->ptr"),
                                            vec![
                                                sym("+"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48],
                                                vec![sym("+"), 130176, vec![sym("shl"), sym("bm"), 4]]
                                            ]
                                        ],
                                        8
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("bm"), 0], 1, 0]
                                ],
                                vec![sym("set!"), sym("has_m"), 1]
                            ],
                            vec![sym("set!"), sym("bm"), vec![sym("+"), sym("bm"), 1]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("has_m"), 0], vec![sym("ret")]]
                    ],
                    vec![sym("ret")]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("keep_b"), 0],
            vec![sym("set!"), sym("now"), vec![sym("call"), "rt_acr_now_ns"]]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("!="), sym("w"), 0],
                vec![sym("or"), vec![sym("=="), sym("keep_b"), 0], vec![sym("!="), sym("now"), 0]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("b"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("b"), 4],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("mslot"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48],
                                    vec![sym("+"), 130176, vec![sym("shl"), sym("b"), 4]]
                                ]
                            ],
                            vec![sym("sz"), sym("i64"), vec![sym("shl"), 32768, sym("b")]],
                            vec![
                                sym("mkeep"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("keep_b"), 0], vec![sym(">"), sym("b"), 0]],
                                    0,
                                    1
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8], sym("mkeep")],
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("keep_b"), 0],
                                    vec![sym("!="), vec![sym("call"), "rt_acr_nur_bkt_idle", sym("b"), sym("now")], 0]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![
                                    sym("and"),
                                    vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8], sym("mkeep")],
                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0], 0],
                                    vec![
                                        sym("=="),
                                        vec![sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")],
                                        0
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0]],
                                        vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0, sym("nx")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("mslot")],
                                        8,
                                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8], 1]
                                    ],
                                    vec![sym("sys-void"), sym("munmap"), sym("hd"), sym("sz")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                ]
            ]
        ],
        vec![
            sym("while"),
            vec![
                sym(">"),
                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ba")], 0],
                sym("keep_b")
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("w"), 0],
                    vec![
                        sym("!="),
                        vec![sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")],
                        0
                    ]
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("b"), sym("i64"), 3], vec![sym("popped"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym(">="), sym("b"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sz"), sym("i64"), vec![sym("shl"), 32768, sym("b")]],
                            vec![
                                sym("fp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("sym-addr"), "acr_nur_pool_free"], vec![sym("shl"), sym("b"), 3]]
                            ],
                            vec![
                                sym("cp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("sym-addr"), "acr_nur_pool_cnt"], vec![sym("shl"), sym("b"), 3]]
                            ],
                            vec![sym("batch"), sym("i64"), 0],
                            vec![sym("n"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0], 0],
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("keep_b"), 0],
                                    vec![sym("!="), vec![sym("call"), "rt_acr_nur_bkt_idle", sym("b"), sym("now")], 0]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                    vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("cur_b"),
                                            sym("i64"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ba")], 0]
                                        ],
                                        vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]],
                                        vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("w"), 0],
                                            vec![
                                                sym("=="),
                                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32],
                                                sym("wseq_s")
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![
                                                sym("and"),
                                                vec![sym(">"), sym("cur_b"), sym("keep_b")],
                                                vec![sym("!="), sym("cur"), 0],
                                                vec![sym("<"), sym("n"), 8]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("batch")],
                                                vec![sym("set!"), sym("batch"), sym("cur")],
                                                vec![sym("set!"), sym("cur"), sym("nx")],
                                                vec![sym("set!"), sym("cnt"), vec![sym("-"), sym("cnt"), 1]],
                                                vec![sym("set!"), sym("cur_b"), vec![sym("-"), sym("cur_b"), sym("sz")]],
                                                vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, sym("cur")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0, sym("cnt")]
                                ],
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("n"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("xadd"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("ba")],
                                            0,
                                            vec![sym("-"), 0, vec![sym("*"), sym("n"), sym("sz")]]
                                        ],
                                        vec![sym("set!"), sym("popped"), vec![sym("+"), sym("popped"), sym("n")]],
                                        vec![
                                            sym("while"),
                                            vec![sym("!="), sym("batch"), 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("batch")], 0]]],
                                                vec![sym("sys-void"), sym("munmap"), sym("batch"), sym("sz")],
                                                vec![sym("set!"), sym("batch"), sym("nx")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("b"), vec![sym("-"), sym("b"), 1]]
                ],
                vec![sym("if"), vec![sym("=="), sym("popped"), 0], vec![sym("ret")]]
            ]
        ]
    ]], vec![
        sym("routine"),
        "rt_acr_nur_pool_drain",
        None,
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard"), sym("no-tc")],
        vec![
            sym("let*"),
            vec![
                vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_pool_lock"]]],
                vec![sym("fbase"), sym("i64"), vec![sym("sym-addr"), "acr_nur_pool_free"]],
                vec![sym("cbase"), sym("i64"), vec![sym("sym-addr"), "acr_nur_pool_cnt"]],
                vec![sym("hds"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
                vec![sym("b"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("lp"), 0, 1], 0],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), sym("lp"), 0], 0],
                    vec![sym("spin-hint")]
                ]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("b"), 4],
                vec![
                    sym("storex"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("hds")],
                    sym("b"),
                    8,
                    0,
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("fbase"), vec![sym("shl"), sym("b"), 3]]],
                        0
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("fbase"), vec![sym("shl"), sym("b"), 3]]],
                    0,
                    0
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("cbase"), vec![sym("shl"), sym("b"), 3]]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![
                        sym("i64->ptr"),
                        vec![sym("+"), vec![sym("sym-addr"), "acr_nur_bkt_seen"], vec![sym("shl"), sym("b"), 3]]
                    ],
                    0,
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![
                            sym("i64->ptr"),
                            vec![sym("+"), vec![sym("sym-addr"), "acr_nur_bkt_act"], vec![sym("shl"), sym("b"), 3]]
                        ],
                        0
                    ]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![
                        sym("i64->ptr"),
                        vec![sym("+"), vec![sym("sym-addr"), "acr_nur_bkt_ns"], vec![sym("shl"), sym("b"), 3]]
                    ],
                    0,
                    0
                ],
                vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_pool_bytes"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_pool_cap"]],
                0,
                -1
            ],
            vec![sym("store-rel"), sym("i64"), sym("lp"), 0, 0],
            vec![sym("set!"), sym("b"), 0],
            vec![
                sym("while"),
                vec![sym("<"), sym("b"), 4],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cur"),
                            sym("i64"),
                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("hds")], sym("b"), 8, 0]
                        ],
                        vec![sym("sz"), sym("i64"), vec![sym("shl"), 32768, sym("b")]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                            vec![sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("sz")],
                            vec![sym("set!"), sym("cur"), sym("nx")]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
            ],
            vec![sym("ret")]
        ]
    ]]
}

/// Emit idle-trim hysteresis for slab slots/TC batches (20 ms), capture blocks (250 ms), and combined trim deadline.
// local
fn xa_acr_links_slab_hyst() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_slab_trim_ready",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("<="),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_pool_cap"]], 0],
                    16
                ],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("act"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_act"]], 0]
                    ],
                    vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]],
                    vec![
                        sym("ts"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_trim_ns"]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("<="), sym("now"), 0], vec![sym("ret"), 1]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("ts"), 0],
                        vec![
                            sym("!="),
                            sym("act"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_trim_seen"]],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_trim_seen"]],
                            0,
                            sym("act")
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_trim_ns"]],
                            0,
                            sym("now")
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym(">="), vec![sym("-"), sym("now"), sym("ts")], 20000000], 1, 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_slab_trim_due",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("pcap"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_pool_cap"]], 0]
                    ],
                    vec![
                        sym("nw"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
                    ],
                    vec![
                        sym("keep"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("pcap"), 16],
                            0,
                            vec![sym("if"), vec![sym(">"), sym("nw"), 16], vec![sym("shl"), sym("nw"), 2], 64]
                        ]
                    ],
                    vec![
                        sym("ts"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_trim_ns"]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("ts"), 0], vec![sym("<="), sym("pcap"), 16]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("<="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_warm_count"]],
                                0
                            ],
                            sym("keep")
                        ],
                        vec![
                            sym("=="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_batches"]],
                                0
                            ],
                            0
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]],
                        vec![sym("due"), sym("i64"), vec![sym("+"), sym("ts"), 21000000]]
                    ],
                    vec![sym("if"), vec![sym("<="), sym("now"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("due"), sym("now")],
                            sym("due"),
                            vec![sym("+"), sym("now"), 10000000]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_cap_trim_ready",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("<="),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_pool_cap"]], 0],
                    16
                ],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("act"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_act"]], 0]
                    ],
                    vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]],
                    vec![
                        sym("ts"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_trim_ns"]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("<="), sym("now"), 0], vec![sym("ret"), 1]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("ts"), 0],
                        vec![
                            sym("!="),
                            sym("act"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_trim_seen"]],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_trim_seen"]],
                            0,
                            sym("act")
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_trim_ns"]],
                            0,
                            sym("now")
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym(">="), vec![sym("-"), sym("now"), sym("ts")], 250000000], 1, 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_cap_trim_due",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("pcap"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_pool_cap"]], 0]
                    ],
                    vec![
                        sym("ts"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_trim_ns"]],
                            0
                        ]
                    ],
                    vec![sym("ms"), sym("i64"), vec![sym("call"), "rt_acr_mag_slot", 127520]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("ts"), 0], vec![sym("<="), sym("pcap"), 16]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("<="),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_cnt"]], 0],
                            4
                        ],
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("ms"), 0],
                            vec![sym("<="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ms")], 8], 4]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]],
                        vec![sym("due"), sym("i64"), vec![sym("+"), sym("ts"), 251000000]]
                    ],
                    vec![sym("if"), vec![sym("<="), sym("now"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("due"), sym("now")],
                            sym("due"),
                            vec![sym("+"), sym("now"), 10000000]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_all_trim_due",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("best"), sym("i64"), vec![sym("call"), "rt_acr_msg_trim_due"]],
                    vec![sym("d1"), sym("i64"), vec![sym("call"), "rt_acr_old_trim_due"]],
                    vec![sym("d2"), sym("i64"), vec![sym("call"), "rt_acr_nur_trim_due"]],
                    vec![sym("d3"), sym("i64"), vec![sym("call"), "rt_acr_slab_trim_due"]],
                    vec![sym("d4"), sym("i64"), vec![sym("call"), "rt_acr_cap_trim_due"]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">"), sym("d1"), 0],
                        vec![sym("or"), vec![sym("=="), sym("best"), 0], vec![sym("<"), sym("d1"), sym("best")]]
                    ],
                    vec![sym("set!"), sym("best"), sym("d1")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">"), sym("d2"), 0],
                        vec![sym("or"), vec![sym("=="), sym("best"), 0], vec![sym("<"), sym("d2"), sym("best")]]
                    ],
                    vec![sym("set!"), sym("best"), sym("d2")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">"), sym("d3"), 0],
                        vec![sym("or"), vec![sym("=="), sym("best"), 0], vec![sym("<"), sym("d3"), sym("best")]]
                    ],
                    vec![sym("set!"), sym("best"), sym("d3")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">"), sym("d4"), 0],
                        vec![sym("or"), vec![sym("=="), sym("best"), 0], vec![sym("<"), sym("d4"), sym("best")]]
                    ],
                    vec![sym("set!"), sym("best"), sym("d4")]
                ],
                vec![sym("ret"), sym("best")]
            ]
        ]
    ]
}

/// Return the shared lock-free Treiber MPSC inbox CAS push form (sets res_sym to 1 on 0->non-empty, 2 otherwise).
// local
fn xa_acr_links_inbox_push_form(stc_sym: Val, act_sym: Val, ld_sym: Val, res_sym: Val) -> Val {
    vec![sym("progn"), vec![sym("if"), vec![sym("!="), ld_sym, 0], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), stc_sym, 130312]], 0, ld_sym]], vec![sym("let*"), vec![vec![sym("hp"), sym("i64"), vec![sym("+"), stc_sym, 130304]], vec![sym("old"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0]]], vec![sym("while"), vec![sym("=="), 1, 1], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), act_sym], 56, sym("old")], vec![sym("let-mv"), vec![vec![sym("seen"), sym("i64")], vec![sym("ok"), sym("b1")]], vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0, sym("old"), act_sym], vec![sym("if"), sym("ok"), vec![sym("progn"), vec![sym("set!"), res_sym, vec![sym("if"), vec![sym("=="), sym("old"), 0], 1, 2]], vec![sym("break")]]], vec![sym("spin-hint")], vec![sym("set!"), sym("old"), sym("seen")]]]]]
}

/// Emit lock-free intrusive MPSC remote inbox push, wake, owner drain, and work-stealing routines (sched TC +130304/+130312).
// local
fn xa_acr_links_inbox_core() -> Val {
    vec![vec![sym("routine"), "rt_acr_inbox_push", vec![vec![sym("w"), sym("i64")], vec![sym("act"), sym("i64")], vec![sym("ld"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("stc"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]], vec![sym("ires"), sym("i64"), -1]], vec![sym("if"), vec![sym("=="), sym("stc"), 0], vec![sym("ret"), -1]], xa_acr_links_inbox_push_form(sym("stc"), sym("act"), sym("ld"), sym("ires")), vec![sym("ret"), sym("ires")]]], vec![sym("routine"), "rt_acr_inbox_wake", vec![vec![sym("w"), sym("i64")], vec![sym("ires"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("<="), sym("ires"), 0], vec![sym("ret")]], vec![sym("fence")], vec![sym("let"), vec![vec![sym("need"), sym("i64"), 0]], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 176], 0], vec![sym("set!"), sym("need"), vec![sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]]], vec![sym("if"), vec![sym("!="), sym("need"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("need")], vec![sym("ret")]]], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], vec![sym("call-void"), "rt_acr_signal_sleeping_peer", sym("w")]]]], vec![sym("routine"), "rt_acr_inbox_drain", vec![vec![sym("w"), sym("i64")], vec![sym("tc"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("hp"), sym("i64"), vec![sym("+"), sym("tc"), 130304]]], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0], 0], vec![sym("ret"), 0]], vec![sym("let"), vec![vec![sym("raw"), sym("i64"), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0, 0]]], vec![sym("if"), vec![sym("=="), sym("raw"), 0], vec![sym("ret"), 0]], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 130312]], 0], 0], vec![sym("let"), vec![vec![sym("ld"), sym("i64"), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 130312]], 0, 0]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 127576]], 0, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 127576]], 0], sym("ld")]]]], vec![sym("let"), vec![vec![sym("prev"), sym("i64"), 0], vec![sym("p"), sym("i64"), sym("raw")], vec![sym("cnt"), sym("i64"), 0]], vec![sym("while"), vec![sym("!="), sym("p"), 0], vec![sym("let"), vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 56]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 56, sym("prev")], vec![sym("set!"), sym("prev"), sym("p")], vec![sym("set!"), sym("p"), sym("nx")], vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]]]], vec![sym("let*"), vec![vec![sym("first"), sym("i64"), sym("prev")], vec![sym("rest"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("first")], 56]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("first")], 56, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("first")], 16, 1], vec![sym("if"), vec![sym("=="), sym("rest"), 0], vec![sym("progn"), vec![sym("if"), vec![sym("and"), vec![sym("<="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 128064]], 0], vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 128072]], 0]], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 152], 0]], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 160, 1]], vec![sym("ret"), sym("first")]]], vec![sym("let*"), vec![vec![sym("cl_b"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 128064]], 0]], vec![sym("cl_t"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 128072]], 0]]], vec![sym("if"), vec![sym("<"), vec![sym("-"), 256, vec![sym("-"), sym("cl_b"), sym("cl_t")]], vec![sym("-"), sym("cnt"), 1]], vec![sym("progn"), vec![sym("set!"), sym("cl_t"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 127936]], 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 128072]], 0, sym("cl_t")]]], vec![sym("let"), vec![vec![sym("room"), sym("i64"), vec![sym("-"), 256, vec![sym("-"), sym("cl_b"), sym("cl_t")]]], vec![sym("pushed"), sym("i64"), 0]], vec![sym("while"), vec![sym("and"), vec![sym("!="), sym("rest"), 0], vec![sym("<"), sym("pushed"), sym("room")]], vec![sym("let"), vec![vec![sym("nx2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rest")], 56]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rest")], 56, 0], vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 128128]], vec![sym("and"), vec![sym("+"), sym("cl_b"), sym("pushed")], 255], 8, 0, sym("rest")], vec![sym("set!"), sym("pushed"), vec![sym("+"), sym("pushed"), 1]], vec![sym("set!"), sym("rest"), sym("nx2")]]], vec![sym("if"), vec![sym(">"), sym("pushed"), 0], vec![sym("let"), vec![vec![sym("nb"), sym("i64"), vec![sym("+"), sym("cl_b"), sym("pushed")]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 128064]], 0, sym("nb")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 128000]], 0, sym("nb")]]]]], vec![sym("if"), vec![sym("!="), sym("rest"), 0], vec![sym("let"), vec![vec![sym("rtail"), sym("i64"), sym("rest")], vec![sym("rcnt"), sym("i64"), 1]], vec![sym("while"), vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rtail")], 56], 0], vec![sym("set!"), sym("rtail"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rtail")], 56]], vec![sym("set!"), sym("rcnt"), vec![sym("+"), sym("rcnt"), 1]]], vec![sym("if"), vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 1], 0], vec![sym("call-void"), "rt_spin_lock", sym("w")]], vec![sym("let"), vec![vec![sym("tl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]]], vec![sym("if"), vec![sym("=="), sym("tl"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8, sym("rest")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tl")], 56, sym("rest")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16, sym("rtail")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 152, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 152], sym("rcnt")]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 0]]], vec![sym("fence")], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], vec![sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]], vec![sym("ret"), sym("first")]]]]]], vec![sym("routine"), "rt_acr_inbox_steal", vec![vec![sym("w"), sym("i64")], vec![sym("wid"), sym("i64")], vec![sym("victim"), sym("i64")], vec![sym("v_stc"), sym("i64")], vec![sym("snap"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("raw"), sym("i64"), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("v_stc"), 130304]], 0, 0]]], vec![sym("if"), vec![sym("=="), sym("raw"), 0], vec![sym("ret"), 0]], vec![sym("let"), vec![vec![sym("prev"), sym("i64"), 0], vec![sym("p"), sym("i64"), sym("raw")], vec![sym("got"), sym("i64"), 0]], vec![sym("while"), vec![sym("!="), sym("p"), 0], vec![sym("let"), vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 56]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8, sym("wid")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 56, sym("prev")], vec![sym("set!"), sym("prev"), sym("p")], vec![sym("set!"), sym("p"), sym("nx")], vec![sym("set!"), sym("got"), vec![sym("+"), sym("got"), 1]]]], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("v_stc"), 127944]], 0, sym("got")], vec![sym("let"), vec![vec![sym("ldp"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48], 127576]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ldp")], 0, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ldp")], 0], sym("got")]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("snap")], 8, 0], vec![sym("let*"), vec![vec![sym("first"), sym("i64"), sym("prev")], vec![sym("rest"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("first")], 56]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("first")], 56, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("first")], 16, 1], vec![sym("while"), vec![sym("!="), sym("rest"), 0], vec![sym("let"), vec![vec![sym("nx2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rest")], 56]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rest")], 56, 0], xa_acr_cl_push_pub_form(sym("w"), sym("rest"), None), vec![sym("set!"), sym("rest"), sym("nx2")]]], vec![sym("if"), vec![sym(">"), sym("got"), 1], vec![sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]], vec![sym("ret"), sym("first")]]]]]]
}

/// Emit lock-free remote delivery wake and spawn enqueue helpers using the MPSC remote inbox.
// local
fn xa_acr_links_inbox_ops() -> Val {
    vec![vec![sym("routine"), "rt_acr_deliver_remote_lf", vec![vec![sym("act"), sym("i64")], vec![sym("mlk"), sym("i64")], vec![sym("w"), sym("i64")], vec![sym("cur_w"), sym("i64")], vec![sym("cur_act"), sym("i64")], vec![sym("can_direct"), sym("i64")], vec![sym("payload"), sym("i64")], vec![sym("offload"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("steal_en"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_steal_enabled"]], 0]], vec![sym("tw"), sym("i64"), sym("w")], vec![sym("ld"), sym("i64"), 0]], vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("offload"), 0], vec![sym("!="), sym("cur_act"), 0], vec![sym("!="), sym("cur_w"), 0], vec![sym("!="), sym("steal_en"), 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 80], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 8], 0]], vec![sym("let"), vec![vec![sym("cl_em"), sym("i64"), 0], vec![sym("w_stc"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]]], xa_acr_cl_owner_empty_form(sym("cur_w"), sym("cl_em")), vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("cl_em"), 0], vec![sym("!="), sym("w_stc"), 0]], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, 0], vec![sym("if"), vec![sym("!="), sym("can_direct"), 0], vec![sym("let"), vec![vec![sym("btc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 32]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("btc"), 0], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 24], 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248], 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("btc"), 122960]], 0], 0]], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("btc"), 122960]], 0, vec![sym("xor"), sym("payload"), 3]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 200, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168, 0]]]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 8, vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 72]], vec![sym("let"), vec![vec![sym("ldp"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 48], 127576]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ldp")], 0, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ldp")], 0], 1]]], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w_stc"), 127944]], 0, 1], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 56, 0], vec![sym("let"), vec![vec![sym("old_rn"), sym("i64"), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 80, sym("act")]]], vec![sym("if"), vec![sym("!="), sym("old_rn"), 0], xa_acr_cl_push_pub_form(sym("cur_w"), sym("old_rn"), None)], vec![sym("let"), vec![vec![sym("wake_i"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_nappers"]], 0], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0]], 1, 0]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0], vec![sym("if"), vec![sym("!="), sym("old_rn"), 0], vec![sym("call-void"), "rt_acr_wake_sleeping_peer", sym("cur_w")], vec![sym("if"), vec![sym("!="), sym("wake_i"), 0], vec![sym("call-void"), "rt_acr_signal_sleeping_peer", sym("cur_w")]]], vec![sym("ret"), 1]]]]]]], vec![sym("let"), vec![vec![sym("tstc"), sym("i64"), 0]], vec![sym("if"), vec![sym("!="), sym("offload"), 0], vec![sym("let*"), vec![vec![sym("nw"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]], vec![sym("warr"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_workers_ptr"]], 0]]], vec![sym("if"), vec![sym("<="), sym("nw"), 1], vec![sym("ret"), 0]], vec![sym("let*"), vec![vec![sym("cidx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 72]], vec![sym("aid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 0]], vec![sym("nmask"), sym("i64"), vec![sym("-"), sym("nw"), 1]], vec![sym("r"), sym("i64"), vec![sym("and"), sym("aid"), sym("nmask")]], vec![sym("oidx"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("nw"), sym("nmask")], 0], vec![sym("if"), vec![sym("=="), sym("r"), sym("cidx")], vec![sym("and"), vec![sym("+"), sym("r"), 1], sym("nmask")], sym("r")], vec![sym("urem"), vec![sym("+"), vec![sym("+"), sym("cidx"), 1], vec![sym("urem"), sym("aid"), sym("nmask")]], sym("nw")]]]], vec![sym("set!"), sym("tw"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("oidx"), 192]]], vec![sym("set!"), sym("tstc"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tw")], 48]], vec![sym("if"), vec![sym("=="), sym("tstc"), 0], vec![sym("ret"), 0]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 8, sym("oidx")], vec![sym("let"), vec![vec![sym("ldp"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 48], 127576]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ldp")], 0, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ldp")], 0], 1]]], vec![sym("set!"), sym("ld"), 1]]], vec![sym("progn"), vec![sym("set!"), sym("tstc"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tw")], 48]], vec![sym("if"), vec![sym("=="), sym("tstc"), 0], vec![sym("ret"), 0]]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, 0], vec![sym("if"), vec![sym("!="), sym("can_direct"), 0], vec![sym("let"), vec![vec![sym("btc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 32]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("btc"), 0], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 24], 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248], 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("btc"), 122960]], 0], 0]], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("btc"), 122960]], 0, vec![sym("xor"), sym("payload"), 3]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 200, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168, 0]]]]], vec![sym("let"), vec![vec![sym("ir"), sym("i64"), 0]], xa_acr_links_inbox_push_form(sym("tstc"), sym("act"), sym("ld"), sym("ir")), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0], vec![sym("fence")], vec![sym("let"), vec![vec![sym("need"), sym("i64"), 0]], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tw")], 176], 0], vec![sym("set!"), sym("need"), vec![sym("call"), "rt_acr_claim_worker_wake_ex", sym("tw")]]], vec![sym("if"), vec![sym("!="), sym("need"), 0], vec![sym("call-void"), "rt_acr_signal_worker", sym("tw"), sym("need")], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], vec![sym("call-void"), "rt_acr_signal_sleeping_peer", sym("tw")]]]], vec![sym("ret"), 1]]]]], vec![sym("routine"), "rt_acr_spawn_enqueue", vec![vec![sym("w"), sym("i64")], vec![sym("cur_w"), sym("i64")], vec![sym("act"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("cur_w"), 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sim_seed"]], 0], 0]], vec![sym("if"), vec![sym("=="), sym("w"), sym("cur_w")], vec![sym("let"), vec![vec![sym("ldp"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 48], 127576]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ldp")], 0, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ldp")], 0], 1]], xa_acr_cl_push_pub_form(sym("cur_w"), sym("act"), None), vec![sym("let"), vec![vec![sym("ql_s"), sym("i64"), 0]], xa_acr_cl_len_set_form(sym("cur_w"), sym("ql_s")), vec![sym("if"), vec![sym("or"), vec![sym("=="), sym("ql_s"), 1], vec![sym("=="), sym("ql_s"), 2], vec![sym("and"), vec![sym(">="), sym("ql_s"), 256], vec![sym("=="), vec![sym("and"), sym("ql_s"), 255], 0]]], vec![sym("progn"), vec![sym("fence")], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], vec![sym("call-void"), "rt_acr_signal_sleeping_peer", sym("cur_w")]]]]], vec![sym("ret")]], vec![sym("let"), vec![vec![sym("ir"), sym("i64"), vec![sym("call"), "rt_acr_inbox_push", sym("w"), sym("act"), 1]]], vec![sym("if"), vec![sym(">"), sym("ir"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_acr_inbox_wake", sym("w"), sym("ir")], vec![sym("ret")]]]]]], vec![sym("if"), vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 1], 0], vec![sym("call-void"), "rt_spin_lock", sym("w")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 56, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 56], 1]], vec![sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")], vec![sym("let"), vec![vec![sym("sim_main"), sym("b1"), vec![sym("and"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sim_seed"]], 0], 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122888]], 0], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sim_started"]], 0], 0]]], vec![sym("ql"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 152]]], vec![sym("let"), vec![vec![sym("wake"), sym("i64"), vec![sym("if"), vec![sym("or"), sym("sim_main"), vec![sym("=="), sym("w"), sym("cur_w")], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 176], 0]], 0, vec![sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 0], vec![sym("if"), vec![sym("!="), sym("wake"), 0], vec![sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("wake")]], vec![sym("if"), vec![sym("and"), vec![sym("or"), vec![sym(">"), sym("ql"), 1], vec![sym("=="), sym("wake"), 0]], vec![sym("or"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], vec![sym("if"), vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]], 0], 256], vec![sym("or"), vec![sym("<="), sym("ql"), 2], vec![sym("=="), vec![sym("and"), sym("ql"), 255], 0]], vec![sym("or"), vec![sym("<="), sym("ql"), 4], vec![sym("=="), vec![sym("and"), sym("ql"), 15], 0]]]]], vec![sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]]]]]]
}

/// Return the lock-free glane private-batch pop form (odd-tagged act+232 chain); mv_p selects (ret v 1) vs (ret v).
pub fn xa_acr_links_recv_pbatch_form(mv_p: Val) -> Val {
    vec![sym("let"), vec![vec![sym("sp_r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 232]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("sp_r"), 0], vec![sym("!="), vec![sym("and"), sym("sp_r"), 1], 0]], vec![sym("let*"), vec![vec![sym("c_r"), sym("i64"), vec![sym("-"), sym("sp_r"), 1]], vec![sym("w_r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c_r")], 8]], vec![sym("nx_r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c_r")], 0]]], vec![sym("if"), vec![sym("!="), sym("nx_r"), 0], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 232, vec![sym("or"), sym("nx_r"), 1]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 224, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 224], 1]]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 224, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 232, 0]]], vec![sym("call-void"), "rt_acr_mlane_ret_one", sym("c_r")], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("w_r"), 7], 0], if al_truthy(&(mv_p)) {
        vec![sym("ret"), vec![sym("i64->val"), sym("w_r")], 1]
    } else {
        vec![sym("ret"), vec![sym("i64->val"), sym("w_r")]]
    }], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("w_r"), 7], 2], if al_truthy(&(mv_p)) {
        vec![sym("ret"), vec![sym("call"), "rt_acr_decode_local_down", sym("w_r")], 1]
    } else {
        vec![sym("ret"), vec![sym("call"), "rt_acr_decode_local_down", sym("w_r")]]
    }], if al_truthy(&(mv_p)) {
        vec![
            sym("ret"),
            vec![
                sym("if"),
                vec![sym("=="), sym("w_r"), 6],
                vec![sym("true")],
                vec![sym("i64->val"), sym("w_r")]
            ],
            1
        ]
    } else {
        vec![
            sym("ret"),
            vec![
                sym("if"),
                vec![sym("=="), sym("w_r"), 6],
                vec![sym("true")],
                vec![sym("i64->val"), sym("w_r")]
            ]
        ]
    }]]]
}

/// Return the shared inline w+8 direct actor->actor handoff form for I/O waiters (max_slm caps consecutive handoffs).
pub fn xa_acr_links_io_fast_handoff_form(max_slm: Val) -> Val {
    vec![sym("let"), vec![vec![sym("handed_io"), sym("i64"), 0]], vec![sym("if"), vec![sym("and"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 8], 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 184], 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 144], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216], 0]], vec![sym("let*"), vec![vec![sym("stc_io"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 48]], vec![sym("th_io"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 24]], vec![sym("stk_io"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 120]], vec![sym("slm_io"), sym("i64"), vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc_io"), 126472]], 0], 0], vec![sym("and"), vec![sym("!="), sym("th_io"), 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("th_io")], 0], 0]]], 15, vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 80], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc_io"), 130304]], 0], 0]], max_slm, 63]]]], vec![sym("if"), vec![sym("<"), sym("stk_io"), sym("slm_io")], vec![sym("progn"), vec![sym("if"), vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 0, 1], 0], vec![sym("call-void"), "rt_spin_lock", sym("cw")]], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216], 0], vec![sym("let"), vec![vec![sym("nx_a"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 8]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("nx_a"), 0], vec![sym("!="), sym("nx_a"), sym("act")], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("nx_a")], 24], 0], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("nx_a")], 32], 0]], vec![sym("let*"), vec![vec![sym("nx2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("nx_a")], 56]], vec![sym("ql_io"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 152], 1]], vec![sym("ntc_io"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("nx_a")], 32]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nx_a")], 56, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 8, sym("nx2")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 152, sym("ql_io")], vec![sym("if"), vec![sym("=="), sym("ql_io"), 0], vec![sym("if"), vec![sym("and"), vec![sym("<="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc_io"), 128064]], 0], vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc_io"), 127936]], 0]], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc_io"), 130304]], 0], 0]], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 160, 1]]], vec![sym("if"), vec![sym("=="), sym("nx2"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 16, 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16, 5], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 120, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 120], 1]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc_io"), 122896]], 0, sym("cw")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nx_a")], 16, 1], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc_io"), 122912]], 0, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc_io"), 122928]], 0, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc_io"), 122880]], 0, vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("nx_a")], 192], 2], 0, vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slice_budget"]], 0]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 88, sym("nx_a")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 96, vec![sym("-"), sym("cw"), 64]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 120, vec![sym("+"), sym("stk_io"), 1]], vec![sym("set!"), sym("handed_io"), 1], vec![sym("call-void"), "rt_acr_ctx_switch", vec![sym("+"), sym("act"), 24], vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("nx_a")], 24], sym("ntc_io")], vec![sym("let"), vec![vec![sym("w2_io"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]], 0]]], vec![sym("if"), vec![sym("!="), sym("w2_io"), 0], vec![sym("let"), vec![vec![sym("pr_io"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w2_io")], 96]]], vec![sym("if"), vec![sym("!="), sym("pr_io"), 0], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w2_io")], 96, 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("pr_io")], 64, 0]]]]]], vec![sym("if"), vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128], 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, 0], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216], 0], vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216, 0]]], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122880]], 0, 0]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 0, 0]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 0, 0]]]]]], vec![sym("if"), vec![sym("=="), sym("handed_io"), 0], vec![sym("call-void"), "rt_acr_park_wait_io", sym("act")]]]
}

/// Return the adaptive post-run spin form (brief <=8w pre-spin + single-spinner acr_idle_spinner slot).
pub fn xa_acr_links_worker_spin() -> Val {
    vec![
        sym("if"),
        vec![
            sym("and"),
            vec![sym("=="), sym("act"), 0],
            vec![sym("!="), sym("ran"), 0],
            vec![sym("=="), sym("sim"), 0]
        ],
        vec![
            sym("let"),
            vec![vec![sym("spin_ok"), sym("i64"), 1]],
            vec![
                sym("impl"),
                vec![sym("acr-no-reactor"), vec![sym("progn")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("call"), "rt_acr_reactor_shard_has_waiters", sym("w")], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pdl_i")], 0], 0]
                        ],
                        vec![sym("set!"), sym("spin_ok"), 0]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("spin_ok"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("sp"), sym("i64"), 0],
                        vec![
                            sym("nw_sp"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
                        ],
                        vec![sym("spa"), sym("i64"), vec![sym("sym-addr"), "acr_idle_spinner"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym(">"), sym("nw_sp"), 1], vec![sym("<="), sym("nw_sp"), 8]],
                        vec![
                            sym("let"),
                            vec![vec![sym("ps"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("ps"), 512],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 80], 0],
                                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8], 0],
                                        vec![
                                            sym("!="),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 130304]], 0],
                                            0
                                        ],
                                        vec![
                                            sym(">"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 128064]], 0],
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 127936]], 0]
                                        ]
                                    ],
                                    vec![sym("break")]
                                ],
                                vec![sym("spin-hint")],
                                vec![sym("set!"), sym("ps"), vec![sym("+"), sym("ps"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 80], 0],
                                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8], 0],
                                    vec![
                                        sym("!="),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 130304]], 0],
                                        0
                                    ],
                                    vec![
                                        sym(">"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 128064]], 0],
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 127936]], 0]
                                    ]
                                ],
                                vec![sym("continue")]
                            ]
                        ]
                    ],
                    vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("spa")], 0, sym("w")],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("sp"), 4096],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 80], 0],
                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8], 0],
                                vec![
                                    sym("!="),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 130304]], 0],
                                    0
                                ],
                                vec![
                                    sym(">"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 128064]], 0],
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 127936]], 0]
                                ],
                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("spa")], 0], sym("w")]
                            ],
                            vec![sym("break")]
                        ],
                        vec![sym("spin-hint")],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("sp"), 255], 255],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("act"), vec![sym("call"), "rt_acr_try_steal", sym("w"), 0]],
                                vec![sym("if"), vec![sym("!="), sym("act"), 0], vec![sym("break")]]
                            ]
                        ],
                        vec![sym("set!"), sym("sp"), vec![sym("+"), sym("sp"), 1]]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("_sp_old"), sym("i64")], vec![sym("_sp_ok"), sym("b1")]],
                        vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("spa")], 0, sym("w"), 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("act"), 0],
                                vec![
                                    sym("or"),
                                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 80], 0],
                                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8], 0],
                                    vec![
                                        sym("!="),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 130304]], 0],
                                        0
                                    ],
                                    vec![
                                        sym(">"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 128064]], 0],
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 127936]], 0]
                                    ]
                                ]
                            ],
                            vec![sym("continue")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Return the ACR supervision and remote-monitor runtime routines in manifest order.
pub fn xa_acr_links_routines() -> Val {
    xa_append_fast(
        xa_acr_links_link_nodes(),
        xa_append_fast(
            xa_acr_links_exit_delivery(),
            xa_append_fast(
                xa_acr_links_link_api(),
                xa_append_fast(
                    xa_acr_links_exit_propagation(),
                    xa_append_fast(
                        xa_acr_links_remote_monitor_nodes(),
                        xa_append_fast(
                            xa_acr_links_remote_monitor_delivery(),
                            xa_append_fast(
                                xa_acr_links_remote_monitor_cleanup(),
                                xa_append_fast(
                                    xa_acr_links_remote_watcher_registry(),
                                    xa_append_fast(
                                        xa_acr_links_remote_watch_exit(),
                                        xa_append_fast(
                                            xa_acr_links_glane_routines(),
                                            xa_append_fast(
                                                xa_acr_links_fast_helpers(),
                                                xa_append_fast(
                                                    xa_acr_links_park_direct(),
                                                    xa_append_fast(
                                                        xa_acr_links_fast_msg(),
                                                        xa_append_fast(
                                                            xa_acr_links_nur_pool_core(),
                                                            xa_append_fast(
                                                                xa_acr_links_nur_pool_maint(),
                                                                xa_append_fast(
                                                                    xa_acr_links_slab_hyst(),
                                                                    xa_append_fast(xa_acr_links_inbox_core(), xa_acr_links_inbox_ops())
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Return the exact signature allowlist matching every (routine ...) in xa-acr-links-routines.
pub fn xa_acr_links_expected_sigs() -> Val {
    vec![
        vec!["rt_acr_otp_link_has_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_otp_link_remove_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_otp_link_remove_lid_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_otp_link_mark_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_otp_link_unmark_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_otp_force_exit", vec!["i64"], None],
        vec!["rt_acr_otp_deliver_exit_sym", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_link", vec!["val"], vec!["val"]],
        vec!["rt_acr_unlink", vec!["val"], vec!["val"]],
        vec!["rt_acr_pid_alive", vec!["val"], vec!["val"]],
        vec!["rt_acr_trap_exit", vec!["val"], vec!["val"]],
        vec!["rt_acr_exit_signal", vec!["val", "val"], vec!["val"]],
        vec!["rt_acr_propagate_links", vec!["i64", "i64"], None],
        vec!["rt_acr_conn_alloc", None, vec!["i64"]],
        vec!["rt_acr_conn_release", vec!["i64"], None],
        vec!["rt_acr_conn_close", vec!["i64"], None],
        vec!["rt_acr_rmon_alloc", None, vec!["i64"]],
        vec!["rt_acr_rmon_free", vec!["i64"], None],
        vec!["rt_acr_rmon_add", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_rmon_take_node", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_deliver_rmon_down", vec!["i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_rmon_handle_down", vec!["i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_rmon_flush_node_gen", vec!["i64", "i64"], None],
        vec!["rt_acr_rmon_purge_watcher", vec!["i64"], None],
        vec!["rt_acr_rwatch_alloc", None, vec!["i64"]],
        vec!["rt_acr_rwatch_free", vec!["i64"], None],
        vec!["rt_acr_rwatch_attach", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_rwatch_remove", vec!["i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_rwatch_purge_conn", vec!["i64"], None],
        vec!["rt_acr_rwatch_on_exit", vec!["i64", "i64"], None],
        vec!["rt_acr_demonitor", vec!["val"], vec!["val"]],
        vec!["rt_acr_mlane_ret_one", vec!["i64"], None],
        vec!["rt_acr_mlane_free_list", vec!["i64"], None],
        vec!["rt_acr_glane_wake", vec!["i64"], None],
        vec!["rt_acr_glane_push", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_glane_spill_locked", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_alloc_lid", None, vec!["i64"]],
        vec!["rt_acr_wsc_set", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_wsc_clear", vec!["i64"], None],
        vec!["rt_acr_nursery_direct_p", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_park_evac_direct", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_deliver_imm_wake", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_deliver_imm_fast", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_recv_stash_take", None, vec!["val"]],
        vec!["rt_acr_recv_stash_put", vec!["val"], vec!["val"]],
        vec!["rt_acr_pool_lock", vec!["i64"], None],
        vec!["rt_acr_nur_bucket", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_nur_pool_cap", None, vec!["i64"]],
        vec!["rt_acr_nur_pool_reserve", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_nur_alloc", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_nur_free", vec!["i64", "i64"], None],
        vec!["rt_acr_nur_keep_floor", None, vec!["i64"]],
        vec!["rt_acr_nur_bkt_idle", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_nur_trim_due", None, vec!["i64"]],
        vec!["rt_acr_nur_pool_trim_idle", vec!["i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_nur_pool_drain", None, None],
        vec!["rt_acr_slab_trim_ready", None, vec!["i64"]],
        vec!["rt_acr_slab_trim_due", None, vec!["i64"]],
        vec!["rt_acr_cap_trim_ready", None, vec!["i64"]],
        vec!["rt_acr_cap_trim_due", None, vec!["i64"]],
        vec!["rt_acr_all_trim_due", None, vec!["i64"]],
        vec!["rt_acr_inbox_push", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_inbox_wake", vec!["i64", "i64"], None],
        vec!["rt_acr_inbox_drain", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_inbox_steal", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec![
            "rt_acr_deliver_remote_lf",
            vec!["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"],
            vec!["i64"]
        ],
        vec!["rt_acr_spawn_enqueue", vec!["i64", "i64", "i64"], None]
    ]
}

