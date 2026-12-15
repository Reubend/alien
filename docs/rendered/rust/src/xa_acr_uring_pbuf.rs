// [Alien pure view (rust) | 28 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Return the environment key read once when the DEFER ring mode is chosen.
// local
fn xa_acr_upb_data_forms() -> Val {
    vec![
        vec![sym("data"), "acr_d_env_uring_pbuf", "raw", "ALIEN_ACR_URING_PBUF="],
        vec![sym("data"), "acr_d_env_uring_send_all", "raw", "ALIEN_ACR_URING_SEND_ALL="],
        vec![sym("data"), "acr_d_env_uring_accept", "raw", "ALIEN_ACR_URING_ACCEPT="],
        vec![sym("data"), "acr_d_env_uring_batch", "raw", "ALIEN_ACR_URING_BATCH="],
        vec![sym("data"), "acr_d_env_uring_send_pool_cap", "raw", "ALIEN_ACR_URING_SEND_POOL_CAP="],
        vec![sym("data"), "acr_d_env_uring_udp_mshot", "raw", "ALIEN_ACR_URING_UDP_MSHOT="],
        vec![sym("data"), "acr_d_env_uring_send_zc", "raw", "ALIEN_ACR_URING_SEND_ZC="]
    ]
}

/// Return the provided-buffer-ring lifecycle routines: mode choice, setup, teardown and
/// buffer return. Setup runs on the enabled ring owner under the shard lock.
// local
fn xa_acr_upb_ring_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_upb_choose",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("v"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_acr_parse_env_u64",
                            vec![sym("val->i64"), vec![sym("data"), "acr_d_env_uring_pbuf"]],
                            21,
                            1,
                            0,
                            256
                        ]
                    ],
                    vec![
                        sym("sa"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_acr_parse_env_u64",
                            vec![sym("val->i64"), vec![sym("data"), "acr_d_env_uring_send_all"]],
                            25,
                            0,
                            0,
                            1
                        ]
                    ],
                    vec![sym("n"), sym("i64"), 2]
                ],
                vec![sym("if"), vec![sym("=="), sym("v"), 1], vec![sym("set!"), sym("v"), 256]],
                vec![
                    sym("while"),
                    vec![sym("<="), vec![sym("shl"), sym("n"), 1], sym("v")],
                    vec![sym("set!"), sym("n"), vec![sym("shl"), sym("n"), 1]]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_pbuf_on"]],
                    0,
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("v"), 2],
                        0,
                        vec![sym("or"), sym("n"), vec![sym("shl"), sym("sa"), 16]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("batch"),
                            sym("i64"),
                            vec![
                                sym("call"),
                                "rt_acr_parse_env_u64",
                                vec![sym("val->i64"), vec![sym("data"), "acr_d_env_uring_batch"]],
                                22,
                                0,
                                0,
                                1
                            ]
                        ],
                        vec![
                            sym("accept"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_acr_parse_env_u64",
                                        vec![sym("val->i64"), vec![sym("data"), "acr_d_env_uring_accept"]],
                                        23,
                                        1,
                                        0,
                                        1
                                    ],
                                    0
                                ],
                                vec![sym("call"), "rt_acr_upb_accept_probe"],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_batch_on"]],
                        0,
                        sym("batch")
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_accept_ok"]],
                        0,
                        sym("accept")
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("pc"),
                            sym("i64"),
                            vec![
                                sym("call"),
                                "rt_acr_parse_env_u64",
                                vec![sym("val->i64"), vec![sym("data"), "acr_d_env_uring_send_pool_cap"]],
                                30,
                                4194304,
                                0,
                                8388608
                            ]
                        ]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_upb_stg_cap"]],
                        0,
                        vec![sym("+"), vec![sym("shr"), sym("pc"), 16], 1]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("p3"), sym("i64"), vec![sym("call"), "rt_acr_p3_probe"]]],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_p3_ok"]],
                        0,
                        vec![sym("and"), sym("p3"), vec![sym("if"), vec![sym("<"), sym("v"), 2], 2, 6]]
                    ]
                ],
                vec![sym("ret"), 12801]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_setup",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_pbuf_on"]],
                                0
                            ],
                            65535
                        ]
                    ],
                    vec![
                        sym("st"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("n"), 2],
                            0,
                            vec![sym("sys"), sym("mmap"), 0, 2105344, 3, 34, -1, 0]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("st"), 0], vec![sym("u>"), sym("st"), -4096]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("base"),
                            sym("i64"),
                            vec![sym("sys"), sym("mmap"), 0, vec![sym("shl"), sym("n"), 12], 3, 34, -1, 0]
                        ],
                        vec![sym("reg"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 40]]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("base"), 0], vec![sym("u>"), sym("base"), -4096]],
                        vec![sym("progn"), vec![sym("sys-void"), sym("munmap"), sym("st"), 2105344], vec![sym("ret"), 0]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![
                            sym("let"),
                            vec![vec![sym("e"), sym("i64"), vec![sym("+"), sym("st"), vec![sym("shl"), sym("i"), 4]]]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("e")],
                                0,
                                vec![sym("+"), sym("base"), vec![sym("shl"), sym("i"), 12]]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("e")],
                                8,
                                vec![sym("trunc"), sym("i32"), 4096]
                            ],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("e")],
                                12,
                                vec![sym("trunc"), sym("i16"), sym("i")]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i16"),
                        vec![sym("i64->ptr"), sym("st")],
                        14,
                        vec![sym("trunc"), sym("i16"), sym("n")]
                    ],
                    vec![sym("memset"), vec![sym("i64->ptr"), sym("reg")], 0, 40],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 0, sym("st")],
                    vec![
                        sym("store"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("reg")],
                        8,
                        vec![sym("trunc"), sym("i32"), sym("n")]
                    ],
                    vec![
                        sym("store"),
                        sym("i16"),
                        vec![sym("i64->ptr"), sym("reg")],
                        12,
                        vec![sym("trunc"), sym("i16"), 1]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("<"),
                            vec![
                                sym("call"),
                                "rt_acr_sys_io_uring_register",
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 0],
                                22,
                                sym("reg"),
                                1
                            ],
                            0
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("sys-void"), sym("munmap"), sym("base"), vec![sym("shl"), sym("n"), 12]],
                            vec![sym("sys-void"), sym("munmap"), sym("st"), 2105344],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4072, sym("base")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4080, sym("n")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4088, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4208, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4216, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064, sym("st")],
                    vec![sym("ret"), sym("n")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_dispose",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("sq"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 8]],
                    vec![sym("cq"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 16]],
                    vec![sym("es"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 24]],
                    vec![sym("st"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("st"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("reg"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 40]]]],
                        vec![sym("memset"), vec![sym("i64->ptr"), sym("reg")], 0, 40],
                        vec![
                            sym("store"),
                            sym("i16"),
                            vec![sym("i64->ptr"), sym("reg")],
                            12,
                            vec![sym("trunc"), sym("i16"), 1]
                        ],
                        vec![
                            sym("call"),
                            "rt_acr_sys_io_uring_register",
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 0],
                            23,
                            sym("reg"),
                            1
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064, 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("es"), 0],
                    vec![
                        sym("sys-void"),
                        sym("munmap"),
                        sym("es"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 48]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("cq"), 0], vec![sym("!="), sym("cq"), sym("sq")]],
                    vec![
                        sym("sys-void"),
                        sym("munmap"),
                        sym("cq"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 40]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("sq"), 0],
                    vec![
                        sym("sys-void"),
                        sym("munmap"),
                        sym("sq"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 32]
                    ]
                ],
                vec![
                    sym("sys-void"),
                    sym("close"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("st"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("sys-void"),
                            sym("munmap"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4072],
                            vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 376], 12]
                        ],
                        vec![sym("sys-void"), sym("munmap"), sym("st"), 2105344]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_uring_clear_queue", sym("r")],
                vec![
                    sym("let"),
                    vec![vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4096]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("m"), 0],
                        vec![sym("sys-void"), sym("munmap"), sym("m"), 524288]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_udp_ring_dispose", sym("r")],
                vec![sym("call-void"), "rt_acr_zc_abandon", sym("r")],
                vec![sym("call-void"), "rt_acr_p3_stat_retire", sym("r")],
                vec![sym("call-void"), "rt_acr_upb_stg_drain"],
                vec![sym("sys-void"), sym("munmap"), sym("r"), 8192]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_recycle_locked",
            vec![vec![sym("r"), sym("i64")], vec![sym("bid"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ring"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064]],
                    vec![sym("tail"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4080]],
                    vec![
                        sym("e"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            sym("ring"),
                            vec![
                                sym("shl"),
                                vec![
                                    sym("and"),
                                    sym("tail"),
                                    vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 376], 1]
                                ],
                                4
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("e")],
                    0,
                    vec![
                        sym("+"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4072],
                        vec![sym("shl"), sym("bid"), 12]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("e")],
                    8,
                    vec![sym("trunc"), sym("i32"), 4096]
                ],
                vec![
                    sym("store"),
                    sym("i16"),
                    vec![sym("i64->ptr"), sym("e")],
                    12,
                    vec![sym("trunc"), sym("i16"), sym("bid")]
                ],
                vec![sym("set!"), sym("tail"), vec![sym("and"), vec![sym("+"), sym("tail"), 1], 65535]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4080, sym("tail")],
                vec![
                    sym("store-rel"),
                    sym("i16"),
                    vec![sym("i64->ptr"), sym("ring")],
                    14,
                    vec![sym("trunc"), sym("i16"), sym("tail")]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    344,
                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 344], 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_ent",
            vec![vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("+"),
                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064], 8192],
                    vec![sym("shl"), sym("fd"), 5]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_pinned",
            vec![vec![sym("sb"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64], 0],
                    vec![sym("u>="), sym("fd"), 65536]
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]]],
                vec![sym("if"), vec![sym("=="), sym("r"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")], 0],
                    vec![sym("ret"), 1]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064], 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("e"), sym("i64"), vec![sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("or"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 8]
                                    ],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24]
                                ],
                                0
                            ],
                            vec![sym("ret"), 1]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("idx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4272]]],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("idx"), 0],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("idx"), vec![sym("shl"), sym("fd"), 3]]],
                                        0
                                    ],
                                    0
                                ]
                            ],
                            1,
                            0
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit the private live ACCEPT probe; no listener state is installed on its test ring.
// local
fn xa_acr_upb_accept_probe_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_upb_accept_probe",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("apple"), vec![sym("ret"), 0]],
                vec![sym("android"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("r"), sym("i64"), vec![sym("call"), "rt_acr_uring_open", 1, 12800]],
                            vec![sym("ok"), sym("i64"), 0]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("r"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_acr_uring_enable_locked", sym("r")], 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("lfd"), sym("i64"), vec![sym("sys"), sym("socket"), 2, 526337, 0]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("lfd"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("ok"),
                                            vec![sym("call"), "rt_acr_upb_accept_probe_connect", sym("r"), sym("lfd")]
                                        ],
                                        vec![sym("call-void"), "rt_acr_uring_dispose", sym("r")],
                                        vec![sym("sys-void"), sym("close"), sym("lfd")],
                                        vec![sym("ret"), sym("ok")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_uring_dispose", sym("r")],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_probe_connect",
            vec![vec![sym("r"), sym("i64")], vec![sym("lfd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("sa"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                    vec![sym("alen"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("ok"), sym("i64"), 0]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("sa")],
                    0,
                    vec![sym("or"), 2, vec![sym("shl"), 16777343, 32]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 8, 0],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("alen")],
                    0,
                    vec![sym("trunc"), sym("i32"), 16]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), vec![sym("sys"), sym("bind"), sym("lfd"), sym("sa"), 16], 0],
                        vec![sym("<"), vec![sym("sys"), sym("listen"), sym("lfd"), 1], 0],
                        vec![sym("<"), vec![sym("call"), "rt_acr_sys_getsockname", sym("lfd"), sym("sa"), sym("alen")], 0]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("fd"), sym("i64"), vec![sym("sys"), sym("socket"), 2, 526337, 0]]],
                    vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("let"),
                        vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("connect"), sym("fd"), sym("sa"), 16]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("=="), sym("rc"), 0], vec![sym("=="), sym("rc"), -115]],
                                vec![sym("!="), vec![sym("call"), "rt_acr_uring_put_locked", sym("r"), 13, sym("lfd"), 1, 1], 0]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_uring_submit_wait", sym("r"), 1, 100000000],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("call"), "rt_acr_uring_put_locked", sym("r"), 14, -1, 1, -2], 0],
                                    vec![
                                        sym("call-void"),
                                        "rt_acr_uring_submit_wait",
                                        sym("r"),
                                        vec![sym("call"), "rt_acr_uring_pending", sym("r")],
                                        0
                                    ]
                                ],
                                vec![sym("set!"), sym("ok"), vec![sym("call"), "rt_acr_upb_accept_probe_drain", sym("r")]]
                            ]
                        ]
                    ],
                    vec![sym("sys-void"), sym("close"), sym("fd")]
                ],
                vec![sym("ret"), sym("ok")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_probe_drain",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("head"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 96]],
                    vec![sym("tail"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 104]],
                    vec![sym("cq"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 112]],
                    vec![sym("mask"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 120]],
                    vec![sym("ok"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("h"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("head")], 0]]
                            ],
                            vec![
                                sym("end"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("tail")], 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("h"), sym("end")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("c"),
                                        sym("ptr"),
                                        vec![
                                            sym("i64->ptr"),
                                            vec![sym("+"), sym("cq"), vec![sym("shl"), vec![sym("and"), sym("h"), sym("mask")], 4]]
                                        ]
                                    ],
                                    vec![
                                        sym("fd"),
                                        sym("i64"),
                                        vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), sym("c"), 8]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("c"), 0], 1],
                                        vec![sym(">="), sym("fd"), 0]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("c"), 12]], 2],
                                                0
                                            ],
                                            vec![sym("set!"), sym("ok"), 1]
                                        ],
                                        vec![sym("sys-void"), sym("close"), sym("fd")]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("h"), vec![sym("and"), vec![sym("+"), sym("h"), 1], 4294967295]]
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("head")],
                            0,
                            vec![sym("trunc"), sym("i32"), sym("h")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_acr_uring_needs_enter", sym("r")], 0],
                        vec![sym("ret"), sym("ok")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_acr_uring_enter", sym("r"), 0, 0, 1, 0, 0]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("<"), sym("rc"), 0],
                                vec![sym("!="), sym("rc"), -4],
                                vec![sym("!="), sym("rc"), -16],
                                vec![sym("!="), sym("rc"), -11]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("ok")]
            ]
        ]
    ]
}

/// Emit the listener table protected by each home shard's lock.
// local
fn xa_acr_upb_accept_table_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_upb_accept_state",
            vec![vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4096]]],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("m"), 0], vec![sym("u>="), sym("fd"), 65535]],
                        0,
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("m"), vec![sym("shl"), sym("fd"), 3]]],
                            0
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_new_locked",
            vec![vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")], vec![sym("h"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("old"), sym("i64"), vec![sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")]]],
                vec![sym("if"), vec![sym("!="), sym("old"), 0], vec![sym("ret"), sym("old")]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4096]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("m"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("m"), vec![sym("sys"), sym("mmap"), 0, 524288, 3, 34, -1, 0]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("r")],
                                    4192,
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4192], 1]
                                ],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4096, sym("m")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("a"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 266240, 3, 34, -1, 0]],
                        vec![sym("head"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4104]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("a"), 0], vec![sym("u>"), sym("a"), -4096]],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("r")],
                                4192,
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4192], 1]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 0, sym("head")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("head"), 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("head")], 8, sym("a")]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 16, sym("fd")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 56, sym("h")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4104, sym("a")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("m"), vec![sym("shl"), sym("fd"), 3]]],
                        0,
                        sym("a")
                    ],
                    vec![sym("ret"), sym("a")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_pop_locked",
            vec![vec![sym("r"), sym("i64")], vec![sym("a"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("head"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40]],
                    vec![sym("end"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48]]
                ],
                vec![sym("if"), vec![sym("=="), sym("head"), sym("end")], vec![sym("ret"), -1]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("+"), sym("head"), 1], sym("end")],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48, 0]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40, vec![sym("+"), sym("head"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("r"), 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("r")],
                        4176,
                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4176], 1]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i32"),
                            vec![
                                sym("i64->ptr"),
                                vec![sym("+"), sym("a"), vec![sym("shl"), vec![sym("and"), sym("head"), 65535], 2]]
                            ],
                            64
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_push_locked",
            vec![vec![sym("r"), sym("i64")], vec![sym("a"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("head"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40]],
                    vec![sym("tail"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), vec![sym("-"), sym("tail"), sym("head")], 65536],
                    vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![
                        sym("i64->ptr"),
                        vec![sym("+"), sym("a"), vec![sym("shl"), vec![sym("and"), sym("tail"), 65535], 2]]
                    ],
                    64,
                    vec![sym("trunc"), sym("i32"), sym("fd")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48, vec![sym("+"), sym("tail"), 1]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("r"), 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("r")],
                        4176,
                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4176], 1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_detach_locked",
            vec![vec![sym("r"), sym("i64")], vec![sym("a"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("next"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 0]],
                    vec![sym("prev"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 8]],
                    vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("prev"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4104, sym("next")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 0, sym("next")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("next"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 8, sym("prev")]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![
                        sym("i64->ptr"),
                        vec![
                            sym("+"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4096],
                            vec![sym("shl"), sym("fd"), 3]
                        ]
                    ],
                    0,
                    0
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_clear_locked",
            vec![vec![sym("r"), sym("i64")], vec![sym("a"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("while"),
                vec![sym("=="), 1, 1],
                vec![
                    sym("let"),
                    vec![vec![sym("cfd"), sym("i64"), vec![sym("call"), "rt_acr_upb_accept_pop_locked", sym("r"), sym("a")]]],
                    vec![sym("if"), vec![sym("<"), sym("cfd"), 0], vec![sym("ret")]],
                    vec![sym("sys-void"), sym("close"), sym("cfd")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_drop_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("a"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_acr_upb_accept_detach_locked", sym("r"), sym("a")],
            vec![sym("call-void"), "rt_acr_upb_accept_clear_locked", sym("r"), sym("a")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32], 8],
                    0
                ],
                vec![sym("sys-void"), sym("munmap"), sym("a"), 266240],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("a")],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 56]
                    ],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 56, sym("a")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_release",
            vec![vec![sym("sb"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64], 0],
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 56], 0]
                ],
                vec![sym("ret")]
            ],
            vec![sym("call-void"), "rt_spin_lock", sym("sb")],
            vec![
                sym("let"),
                vec![vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 56]]],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 56, 0],
                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("a"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("next"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 0]],
                            vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 56]]
                        ],
                        vec![sym("sys-void"), sym("munmap"), sym("a"), 266240],
                        vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("h")],
                        vec![sym("set!"), sym("a"), sym("next")]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit listener token publication and CQE delivery. A waiter owns a raw fd only after unlinking.
// local
fn xa_acr_upb_accept_cqe_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_upb_accept_arm_locked",
        vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("a"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24], 0],
            vec![sym("ret"), 1]
        ],
        vec![
            sym("if"),
            vec![
                sym("!="),
                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32], 2],
                0
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("id"),
                    sym("i64"),
                    vec![
                        sym("or"),
                        65536,
                        vec![
                            sym("call"),
                            "rt_acr_upb_token_locked",
                            sym("r"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 16],
                            0
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("id"), 65536],
                    vec![sym("=="), vec![sym("call"), "rt_acr_uring_enqueue_locked", sym("r"), sym("id"), 0], 0]
                ],
                vec![sym("ret"), 0]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24, sym("id")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")]
            ],
            vec![sym("ret"), 1]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_accept_sqe_locked",
        vec![vec![sym("r"), sym("i64")], vec![sym("id"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("fd"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("id"), 131071], 65537]],
                vec![sym("a"), sym("i64"), vec![sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("a"), 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24], sym("id")],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32], 2],
                        0
                    ]
                ],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("mode"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4232]],
                    vec![sym("f"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("call"),
                            "rt_acr_uring_put_locked",
                            sym("r"),
                            13,
                            sym("fd"),
                            vec![sym("if"), vec![sym("=="), sym("mode"), 0], 1, 0],
                            sym("id")
                        ],
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("mode"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4232, 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("f"), 4], 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("r")],
                        4144,
                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4144], 1]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("a")],
                    32,
                    vec![sym("or"), sym("f"), vec![sym("if"), vec![sym("=="), sym("mode"), 2], 69, 5]]
                ]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("r")],
                4120,
                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4120], 1]
            ],
            vec![sym("ret"), 1]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_accept_disarm_locked",
        vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("a"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("id"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24]],
                vec![sym("f"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32]]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("id"), 0], vec![sym("!="), vec![sym("and"), sym("f"), 18], 0]],
                vec![sym("ret")]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("and"), sym("f"), 1], 0],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24, 0],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("id")], 0],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32, vec![sym("or"), sym("f"), 16]],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("r")],
                        4152,
                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4152], 1]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                        vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                    ]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_accept_has_waiter",
        vec![vec![sym("fd"), sym("i64")], vec![sym("backend"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("w"),
                    sym("i64"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]],
                        0
                    ]
                ]
            ],
            vec![
                sym("while"),
                vec![sym("!="), sym("w"), 0],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], sym("backend")],
                    vec![sym("ret"), 1]
                ],
                vec![sym("set!"), sym("w"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120]]
            ]
        ],
        vec![sym("ret"), 0]
    ], vec![
        sym("routine"),
        "rt_acr_upb_accept_idle_locked",
        vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4200], 0],
            vec![sym("ret")]
        ],
        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4200, 0],
        vec![
            sym("let"),
            vec![vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4104]]],
            vec![
                sym("while"),
                vec![sym("!="), sym("a"), 0],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24], 0],
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                "rt_acr_upb_accept_has_waiter",
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 16],
                                6
                            ],
                            0
                        ]
                    ],
                    vec![sym("call-void"), "rt_acr_upb_accept_disarm_locked", sym("sb"), sym("r"), sym("a")]
                ],
                vec![sym("set!"), sym("a"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 0]]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_accept_deliver_locked",
        vec![
            vec![sym("sb"), sym("i64")],
            vec![sym("fd"), sym("i64")],
            vec![sym("res"), sym("i64")],
            vec![sym("all"), sym("i64")],
            vec![sym("wake0"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64"), sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("wake"), sym("i64"), sym("wake0")]],
            vec![
                sym("let-mv"),
                vec![vec![sym("c0"), sym("i64")], vec![sym("off"), sym("i64")]],
                vec![sym("call"), "rt_acr_reactor_fd_iter", vec![sym("+"), sym("sb"), 24], sym("fd")],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), sym("c0")]],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("w"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("next"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("off")]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16], sym("fd")],
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 6]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_acr_reactor_unlink_locked", vec![sym("+"), sym("sb"), 24], sym("w")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, sym("res")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                    vec![sym("set!"), sym("wake"), sym("w")],
                                    vec![sym("if"), vec![sym("=="), sym("all"), 0], vec![sym("ret"), sym("wake"), 1]]
                                ]
                            ],
                            vec![sym("set!"), sym("w"), sym("next")]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), sym("wake"), 0]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_accept_offer_locked",
        vec![
            vec![sym("sb"), sym("i64")],
            vec![sym("r"), sym("i64")],
            vec![sym("a"), sym("i64")],
            vec![sym("cfd"), sym("i64")],
            vec![sym("wake0"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let-mv"),
            vec![vec![sym("wake"), sym("i64")], vec![sym("taken"), sym("i64")]],
            vec![
                sym("call"),
                "rt_acr_upb_accept_deliver_locked",
                sym("sb"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 16],
                vec![sym("+"), sym("cfd"), 1],
                0,
                sym("wake0")
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("taken"), 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_acr_upb_accept_push_locked", sym("r"), sym("a"), sym("cfd")],
                    vec![
                        sym("if"),
                        vec![
                            sym(">="),
                            vec![
                                sym("-"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40]
                            ],
                            128
                        ],
                        vec![sym("call-void"), "rt_acr_upb_accept_disarm_locked", sym("sb"), sym("r"), sym("a")]
                    ]
                ]
            ],
            vec![sym("ret"), sym("wake")]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_accept_cqe_locked",
        vec![
            vec![sym("sb"), sym("i64")],
            vec![sym("r"), sym("i64")],
            vec![sym("id"), sym("i64")],
            vec![sym("result"), sym("i64")],
            vec![sym("flags"), sym("i64")],
            vec![sym("wake0"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("fd"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("id"), 131071], 65537]],
                vec![sym("a"), sym("i64"), vec![sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")]],
                vec![
                    sym("terminal"),
                    sym("i64"),
                    vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("flags"), 2], 0], 1, 0]
                ],
                vec![sym("wake"), sym("i64"), sym("wake0")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("a"), 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24], sym("id")]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("result"), 0],
                        vec![sym("sys-void"), sym("close"), sym("result")]
                    ],
                    vec![sym("ret"), sym("wake")]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("f"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32]],
                    vec![sym("res"), sym("i64"), sym("result")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("terminal"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24, 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("a")],
                            32,
                            vec![sym("and"), sym("f"), -114]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), vec![sym("and"), sym("f"), 64], 0], vec![sym(">="), sym("res"), 0]],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("close"), sym("res")],
                                vec![sym("set!"), sym("res"), -24]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("f"), 2], 0],
                        vec![sym("=="), sym("res"), -9],
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                "rt_acr_tcp_fd_live_p",
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 56]
                            ],
                            0
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym(">="), sym("res"), 0], vec![sym("sys-void"), sym("close"), sym("res")]],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("w"), sym("i64")], vec![sym("_taken"), sym("i64")]],
                            vec![sym("call"), "rt_acr_upb_accept_deliver_locked", sym("sb"), sym("fd"), -9, 1, sym("wake")],
                            vec![sym("set!"), sym("wake"), sym("w")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("terminal"), 0],
                                vec![sym("!="), vec![sym("and"), sym("f"), 8], 0],
                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                            ],
                            vec![sym("call-void"), "rt_acr_upb_accept_drop_locked", sym("sb"), sym("r"), sym("a")]
                        ],
                        vec![sym("ret"), sym("wake")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("res"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("r")],
                            4128,
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4128], 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("terminal"), 0],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("r")],
                                4224,
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4224], 1]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 272, 1],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("res"), 1048576],
                            vec![sym("sys-void"), sym("close"), sym("res")],
                            vec![
                                sym("set!"),
                                sym("wake"),
                                vec![
                                    sym("call"),
                                    "rt_acr_upb_accept_offer_locked",
                                    sym("sb"),
                                    sym("r"),
                                    sym("a"),
                                    sym("res"),
                                    sym("wake")
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("terminal"), 0],
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym(">="), sym("res"), 0],
                            vec![sym("=="), sym("res"), -11],
                            vec![sym("=="), sym("res"), -103],
                            vec![sym("=="), sym("res"), -4],
                            vec![sym("=="), sym("res"), -125]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("call"), "rt_acr_upb_accept_has_waiter", sym("fd"), 6], 0],
                                vec![
                                    sym("and"),
                                    vec![sym("!="), vec![sym("and"), sym("f"), 32], 0],
                                    vec![
                                        sym("<"),
                                        vec![
                                            sym("-"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40]
                                        ],
                                        64
                                    ]
                                ]
                            ],
                            vec![sym("call"), "rt_acr_upb_accept_arm_locked", sym("sb"), sym("r"), sym("a")]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("w"), sym("i64")], vec![sym("_taken"), sym("i64")]],
                            vec![
                                sym("call"),
                                "rt_acr_upb_accept_deliver_locked",
                                sym("sb"),
                                sym("fd"),
                                sym("res"),
                                0,
                                sym("wake")
                            ],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("retry"), sym("i64")], vec![sym("_taken"), sym("i64")]],
                                vec![sym("call"), "rt_acr_upb_accept_deliver_locked", sym("sb"), sym("fd"), -1000, 1, sym("w")],
                                vec![sym("set!"), sym("wake"), sym("retry")]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), sym("wake")]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_accept_stat_locked",
        vec![vec![sym("r"), sym("i64")], vec![sym("which"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("off"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("which"), 32],
                        vec![sym("+"), 4120, vec![sym("shl"), vec![sym("-"), sym("which"), 27], 3]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("which"), 32],
                            4176,
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("which"), 33],
                                4192,
                                vec![sym("+"), 4160, vec![sym("shl"), vec![sym("-"), sym("which"), 34], 3]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("which"), 38],
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4224],
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], sym("off")]
                ]
            ]
        ]
    ]]
}

/// Emit listener registration and the accept entry point, both using the handle's existing borrow.
// local
fn xa_acr_upb_accept_actor_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_upb_accept_kind",
            vec![vec![sym("h"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("h"), 1048575], 6]]
                                ],
                                24
                            ],
                            0
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_ring_locked",
            vec![vec![sym("sb"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64], 0],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]]],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("r"), 0],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 240], 8192],
                                0
                            ]
                        ],
                        sym("r"),
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept",
            vec![
                vec![sym("h"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("tmo"), sym("i64")],
                vec![sym("dp"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("u>="), sym("fd"), 65535],
                    vec![sym("=="), vec![sym("call"), "rt_acr_upb_accept_kind", sym("h")], 0]
                ],
                vec![sym("ret"), -1000]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("tmo"), 0],
                    vec![
                        sym("=="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_inited"]],
                            0
                        ],
                        0
                    ],
                    vec![
                        sym("!="),
                        vec![
                            sym("call"),
                            "rt_acr_parse_env_u64",
                            vec![sym("val->i64"), vec![sym("data"), "acr_d_env_uring"]],
                            19,
                            0,
                            0,
                            1
                        ],
                        0
                    ]
                ],
                vec![sym("call-void"), "rt_acr_reactor_ensure"]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![
                        sym("=="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_inited"]],
                            0
                        ],
                        0
                    ],
                    vec![
                        sym("=="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_accept_ok"]],
                            0
                        ],
                        0
                    ]
                ],
                vec![sym("ret"), -1000]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                    ],
                    vec![
                        sym("slot"),
                        sym("i64"),
                        vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("h"), 1048575], 6]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 32], 0],
                        vec![sym("ret"), -1000]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sb"), sym("i64"), vec![sym("call"), "rt_acr_reactor_lock_route", sym("fd"), 1]],
                            vec![sym("r"), sym("i64"), vec![sym("call"), "rt_acr_upb_accept_ring_locked", sym("sb")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("call"), "rt_acr_tcp_fd_live_p", sym("h")], 0],
                            vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("sb")], vec![sym("ret"), -9]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("r"), 0],
                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 32], 0]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("sb")], vec![sym("ret"), -1000]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_acr_upb_accept_wait_locked",
                                        sym("sb"),
                                        sym("r"),
                                        sym("h"),
                                        sym("fd"),
                                        sym("tmo"),
                                        sym("dp")
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("rc"), -1001], vec![sym("ret"), sym("rc")]]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), -1000]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_resume_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("a"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("f"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32]]],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("-"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48],
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40]
                        ],
                        63
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("f"), 16], 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32, vec![sym("or"), sym("f"), 32]],
                            vec![sym("call"), "rt_acr_upb_accept_arm_locked", sym("sb"), sym("r"), sym("a")]
                        ],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4200, 1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_wait_locked",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("r"), sym("i64")],
                vec![sym("h"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("tmo"), sym("i64")],
                vec![sym("dp"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("a"), sym("i64"), vec![sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")]],
                    vec![
                        sym("act"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122888]],
                            0
                        ]
                    ],
                    vec![sym("cfd"), sym("i64"), -1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("act"), 0],
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("sb")], vec![sym("ret"), -4]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("a"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("cfd"), vec![sym("call"), "rt_acr_upb_accept_pop_locked", sym("r"), sym("a")]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("cfd"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("r")],
                                    4136,
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4136], 1]
                                ],
                                vec![sym("call-void"), "rt_acr_upb_accept_resume_locked", sym("sb"), sym("r"), sym("a")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("cfd"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("cfd"), vec![sym("sys"), sym("accept4"), sym("fd"), 0, 0, 526336]],
                        vec![
                            sym("while"),
                            vec![sym("=="), sym("cfd"), -4],
                            vec![sym("set!"), sym("cfd"), vec![sym("sys"), sym("accept4"), sym("fd"), 0, 0, 526336]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("!="), sym("cfd"), -11], vec![sym("=="), sym("tmo"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                        vec![sym("if"), vec![sym("<"), sym("cfd"), 0], vec![sym("ret"), sym("cfd")]],
                        vec![
                            sym("tailcall"),
                            "rt_acr_upb_accept_result",
                            sym("act"),
                            sym("h"),
                            sym("fd"),
                            vec![sym("+"), sym("cfd"), 1]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("a"), 0],
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0],
                            vec![sym("!="), vec![sym("call"), "rt_acr_upb_accept_has_waiter", sym("fd"), 0], 0],
                            vec![sym("!="), vec![sym("call"), "rt_acr_upb_accept_has_waiter", sym("fd"), 2], 0]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("sb")], vec![sym("ret"), -1000]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("a"), 0],
                    vec![
                        sym("set!"),
                        sym("a"),
                        vec![sym("call"), "rt_acr_upb_accept_new_locked", sym("r"), sym("fd"), sym("h")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("a"), 0],
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24], 0],
                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("sb")], vec![sym("ret"), -1000]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("w"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 208]]],
                        vec![sym("dl"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("tmo"), 0],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("deadline"), sym("i64")], vec![sym("end"), sym("i64")]],
                            vec![
                                sym("call"),
                                "rt_acr_net_wait_dl",
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], 0],
                                sym("tmo")
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("end"), 0],
                                vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("sb")], vec![sym("ret"), -11]]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], 0, sym("deadline")],
                            vec![sym("set!"), sym("dl"), sym("end")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_acr_upb_accept_arm_locked", sym("sb"), sym("r"), sym("a")], 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("sb")], vec![sym("ret"), -1000]]
                    ],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4200, 1],
                    vec![sym("call-void"), "rt_acr_upb_fill", sym("w"), sym("fd"), sym("h"), 13, 0, sym("dl")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112, 6],
                    vec![
                        sym("let"),
                        vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_acr_upb_park", sym("sb"), sym("w"), 0]]],
                        vec![sym("if"), vec![sym("=="), sym("rc"), -1000], vec![sym("ret"), -1001]],
                        vec![sym("tailcall"), "rt_acr_upb_accept_result", sym("act"), sym("h"), sym("fd"), sym("rc")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_result",
            vec![
                vec![sym("act"), sym("i64")],
                vec![sym("h"), sym("i64")],
                vec![sym("lfd"), sym("i64")],
                vec![sym("rc"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("<="), sym("rc"), 0],
                vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("rc"), 0], -11, sym("rc")]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("fd"), sym("i64"), vec![sym("-"), sym("rc"), 1]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("act"), 0],
                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2]
                    ],
                    vec![sym("ret"), sym("fd")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sb"), sym("i64"), vec![sym("call"), "rt_acr_reactor_lock_home", sym("lfd")]],
                        vec![sym("r"), sym("i64"), vec![sym("call"), "rt_acr_upb_accept_ring_locked", sym("sb")]],
                        vec![
                            sym("a"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("r"), 0],
                                0,
                                vec![sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("lfd")]
                            ]
                        ],
                        vec![sym("wake"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u<"), sym("fd"), 1048576],
                            vec![sym("=="), vec![sym("call"), "rt_acr_tcp_fd_live_p", sym("h")], 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_acr_upb_accept_saved", sym("h"), sym("fd")], -1],
                            vec![sym("set!"), sym("fd"), -1],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("a"), 0],
                                        vec![sym("!="), sym("r"), 0],
                                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0],
                                        vec![sym("=="), vec![sym("call"), "rt_acr_upb_accept_has_waiter", sym("lfd"), 0], 0],
                                        vec![sym("=="), vec![sym("call"), "rt_acr_upb_accept_has_waiter", sym("lfd"), 2], 0]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("a"),
                                        vec![sym("call"), "rt_acr_upb_accept_new_locked", sym("r"), sym("lfd"), sym("h")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("a"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("wake"),
                                            vec![sym("call"), "rt_acr_upb_accept_offer_locked", sym("sb"), sym("r"), sym("a"), sym("fd"), 0]
                                        ],
                                        vec![sym("set!"), sym("fd"), -1]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wake")],
                    vec![sym("if"), vec![sym(">="), sym("fd"), 0], vec![sym("sys-void"), sym("close"), sym("fd")]]
                ],
                vec![sym("ret"), -4]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_saved",
            vec![vec![sym("h"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                    ],
                    vec![
                        sym("ep"),
                        sym("i64"),
                        vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("h"), 1048575], 6]]
                    ],
                    vec![sym("out"), sym("i64"), -1]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32], 0],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("lk"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("h")]]],
                    vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                    vec![
                        sym("let"),
                        vec![vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("a"), 0],
                                vec![sym("!="), vec![sym("call"), "rt_acr_tcp_fd_slot_locked", sym("h")], 0],
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 24], 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("fd"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("out"), vec![sym("call"), "rt_acr_upb_accept_pop_locked", 0, sym("a")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("out"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32, 0],
                                            vec![sym("sys-void"), sym("munmap"), sym("a"), 266240]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_acr_upb_accept_push_locked", 0, sym("a"), sym("fd")],
                                    vec![sym("set!"), sym("out"), sym("fd")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ]
    ]
}

/// Emit strict listener cancellation and retirement. Only terminal CQEs release active tokens.
// local
fn xa_acr_upb_accept_close_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_upb_accept_close",
            vec![vec![sym("h"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![
                        sym("=="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_inited"]],
                            0
                        ],
                        0
                    ],
                    vec![
                        sym("=="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_accept_ok"]],
                            0
                        ],
                        0
                    ],
                    vec![sym("=="), vec![sym("call"), "rt_acr_upb_accept_kind", sym("h")], 0]
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![vec![sym("sb"), sym("i64"), vec![sym("call"), "rt_acr_reactor_lock_home", sym("fd")]]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("r"), sym("i64"), vec![sym("call"), "rt_acr_upb_accept_ring_locked", sym("sb")]],
                        vec![
                            sym("a"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("r"), 0],
                                0,
                                vec![sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("a"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("sb")], vec![sym("ret"), 0]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("bits"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32]],
                            vec![sym("id"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("id"), 0], vec![sym("=="), vec![sym("and"), sym("bits"), 1], 0]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_upb_accept_drop_locked", sym("sb"), sym("r"), sym("a")],
                                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32, vec![sym("or"), sym("bits"), 2]],
                        vec![sym("call-void"), "rt_acr_upb_accept_clear_locked", sym("r"), sym("a")],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("bits"), 16], 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("r")],
                                    4152,
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4152], 1]
                                ],
                                vec![sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("id")]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("sb")]
                ],
                vec![sym("call-void"), "rt_acr_uring_close_sync", sym("sb"), 0, 1],
                vec![sym("tailcall"), "rt_acr_upb_accept_await", sym("sb"), sym("fd")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_await",
            vec![vec![sym("sb"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("cw"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                            0
                        ]
                    ],
                    vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                    vec![sym("tries"), sym("i64"), 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 8, 20000],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![sym("call-void"), "rt_spin_lock", sym("sb")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("r"), sym("i64"), vec![sym("call"), "rt_acr_upb_accept_ring_locked", sym("sb")]],
                            vec![
                                sym("a"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("r"), 0],
                                    0,
                                    vec![sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("a"), 0],
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24], 0]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("a"), 0],
                                    vec![sym("call-void"), "rt_acr_upb_accept_drop_locked", sym("sb"), sym("r"), sym("a")]
                                ],
                                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("tries"), 64],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("shutdown"), sym("fd"), 2],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("a")],
                                    32,
                                    vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32], 8]
                                ],
                                vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")],
                                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                                vec![sym("ret"), 1]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("tries"), 15], 0],
                        vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("cw"), 0],
                        vec![sym("call-void"), "rt_acr_reactor_poll_shard", sym("cw"), 0, 0, 0, 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("tries"), 8],
                        vec![sym("sys-void"), sym("nanosleep"), sym("ts"), 0]
                    ],
                    vec![sym("set!"), sym("tries"), vec![sym("+"), sym("tries"), 1]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_retire_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("wake0"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4104]],
                    vec![sym("wake"), sym("i64"), sym("wake0")]
                ],
                vec![sym("if"), vec![sym("=="), sym("a"), 0], vec![sym("ret"), sym("wake")]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("tailp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 64]],
                        vec![sym("headp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 56]]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("tailp")],
                        0,
                        vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("headp")], 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("a"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 16]],
                                vec![sym("id"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24]],
                                vec![
                                    sym("tail"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("headp")], 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("id"), 0],
                                    vec![
                                        sym("!="),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32], 1],
                                        0
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("call-void"),
                                        "rt_acr_uring_sqe",
                                        sym("r"),
                                        sym("tail"),
                                        14,
                                        -1,
                                        sym("id"),
                                        vec![sym("xor"), sym("id"), -1]
                                    ],
                                    vec![
                                        sym("store-rel"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), sym("tailp")],
                                        0,
                                        vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("tail"), 1]]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("wake"),
                                        vec![sym("call"), "rt_acr_upb_accept_retire_cancel_locked", sym("sb"), sym("r"), sym("wake")]
                                    ],
                                    vec![
                                        sym("store-rel"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), sym("tailp")],
                                        0,
                                        vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("headp")], 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("w"), sym("i64")], vec![sym("_taken"), sym("i64")]],
                                vec![sym("call"), "rt_acr_upb_accept_deliver_locked", sym("sb"), sym("fd"), -1000, 1, sym("wake")],
                                vec![sym("set!"), sym("wake"), sym("w")]
                            ]
                        ],
                        vec![sym("set!"), sym("a"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 0]]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("wake"),
                    vec![sym("call"), "rt_acr_upb_accept_drain_locked", sym("sb"), sym("r"), sym("wake"), 6]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4104], 0],
                    vec![
                        sym("call-void"),
                        "rt_acr_upb_accept_save_locked",
                        sym("sb"),
                        sym("r"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4104]
                    ]
                ],
                vec![sym("ret"), sym("wake")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_save_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("a"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 56]],
                    vec![sym("lk"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("h")]]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("let"),
                    vec![vec![sym("ep"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_slot_locked", sym("h")]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("ep"), 0],
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 24], 0]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_upb_accept_detach_locked", sym("r"), sym("a")],
                            vec![
                                sym("let"),
                                vec![vec![sym("old"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("old"), 0],
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32, sym("a")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_upb_accept_pop_locked", sym("r"), sym("a")]]],
                                            vec![
                                                sym("while"),
                                                vec![sym(">="), sym("fd"), 0],
                                                vec![sym("call-void"), "rt_acr_upb_accept_push_locked", 0, sym("old"), sym("fd")],
                                                vec![sym("set!"), sym("fd"), vec![sym("call"), "rt_acr_upb_accept_pop_locked", sym("r"), sym("a")]]
                                            ]
                                        ],
                                        vec![sym("sys-void"), sym("munmap"), sym("a"), 266240]
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("ret")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                vec![sym("call-void"), "rt_acr_upb_accept_drop_locked", sym("sb"), sym("r"), sym("a")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_retire_cancel_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("wake0"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("wake"), sym("i64"), sym("wake0")]],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("call"), "rt_acr_uring_pending", sym("r")], 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_acr_uring_enter", sym("r"), 1, 0, 1, 0, 0]]],
                        vec![
                            sym("set!"),
                            sym("wake"),
                            vec![sym("call"), "rt_acr_upb_accept_drain_locked", sym("sb"), sym("r"), sym("wake"), 2]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("<"), sym("rc"), 0],
                                vec![sym("!="), sym("rc"), -4],
                                vec![sym("!="), sym("rc"), -16],
                                vec![sym("!="), sym("rc"), -11]
                            ],
                            vec![sym("break")]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("wake")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_accept_drain_locked",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("r"), sym("i64")],
                vec![sym("wake0"), sym("i64")],
                vec![sym("mask"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("wake"), sym("i64"), sym("wake0")]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("while"),
                        vec![sym("!="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                        vec![
                            sym("set!"),
                            sym("wake"),
                            vec![sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("call"), "rt_acr_uring_needs_enter", sym("r")], sym("mask")],
                            0
                        ],
                        vec![sym("ret"), sym("wake")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_acr_uring_enter", sym("r"), 0, 0, 1, 0, 0]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("<"), sym("rc"), 0],
                                vec![sym("!="), sym("rc"), -4],
                                vec![sym("!="), sym("rc"), -16],
                                vec![sym("!="), sym("rc"), -11]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("while"),
                                    vec![sym("!="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                                    vec![
                                        sym("set!"),
                                        sym("wake"),
                                        vec![sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                                    ]
                                ],
                                vec![sym("ret"), sym("wake")]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("wake")]
            ]
        ]
    ]
}

/// Emit ordinary SEND/RECV SQE staging without touching SEND_ZC ownership or test state.
/// The zero-copy variant shares the same SQ layout but publishes an independent slab.
// local
fn xa_acr_upb_put_sqe_form(zc: Val) -> Val {
    vec![sym("routine"), (if al_truthy(&(zc)) { "rt_acr_upb_put_zc_sqe" } else { "rt_acr_upb_put_sqe" }), vec![vec![sym("r"), sym("i64")], vec![sym("id"), sym("i64")], vec![sym("w"), sym("i64")], vec![sym("ms"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("and"), vec![sym(">="), vec![sym("call"), "rt_acr_uring_pending", sym("r")], vec![sym("call"), "rt_acr_uring_batch_limit", sym("r")]], vec![sym("=="), vec![sym("call"), "rt_acr_uring_flush_locked", sym("r")], 0]], vec![sym("ret"), 0]], vec![sym("let*"), vec![vec![sym("st"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 64]]], vec![sym("tail"), sym("i64"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 0]]], vec![sym("slot"), sym("i64"), vec![sym("and"), sym("tail"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 80]]], vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 24], vec![sym("shl"), sym("slot"), 6]]]]], unquote_splicing(if al_truthy(&(zc)) {
        vec![vec![sym("call-void"), "rt_acr_zc_publish", sym("r"), sym("id"), sym("w")]]
    } else {
        None
    }), vec![sym("store"), sym("i64"), sym("p"), 0, vec![sym("or"), if al_truthy(&(zc)) {
        524335
    } else {
        vec![sym("if"), vec![sym("!="), sym("ms"), 0], 204827, 26]
    }, vec![sym("shl"), vec![sym("-"), vec![sym("and"), sym("id"), 131071], 1], 32]]], vec![sym("store"), sym("i64"), sym("p"), 8, 0], vec![sym("store"), sym("i64"), sym("p"), 16, vec![sym("if"), vec![sym("!="), sym("ms"), 0], 0, vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 184]]], vec![sym("store"), sym("i64"), sym("p"), 24, vec![sym("if"), vec![sym("!="), sym("ms"), 0], 0, vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 192], vec![sym("shl"), 16384, 32]]]], vec![sym("store"), sym("i64"), sym("p"), 32, sym("id")], vec![sym("store"), sym("i64"), sym("p"), 40, sym("ms")], vec![sym("store"), sym("i64"), sym("p"), 48, 0], vec![sym("store"), sym("i64"), sym("p"), 56, 0], vec![sym("store"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 72], vec![sym("shl"), sym("slot"), 2]]], 0, vec![sym("trunc"), sym("i32"), sym("slot")]], vec![sym("store-rel"), sym("i32"), sym("st"), 0, vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("tail"), 1]]], vec![sym("let"), vec![vec![sym("off"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("ms"), 0], 320, 328]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], sym("off"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], sym("off")], 1]]], unquote_splicing(if al_truthy(&(zc)) {
        vec![
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4320], 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4320], 3],
                        vec![sym("call"), "rt_acr_uring_flush_locked", sym("r")]
                    ],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216, 1],
                    vec![sym("ret"), 0]
                ]
            ]
        ]
    } else {
        None
    }), vec![sym("ret"), 1]]]
}

/// Return the SQE and stash routines, including the forget hook for a closing fd.
// local
fn xa_acr_upb_stash_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_upb_sqe_locked", vec![vec![sym("r"), sym("i64")], vec![sym("id"), sym("i64")], vec![sym("w"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0], vec![sym("ret"), 0]], vec![sym("let"), vec![vec![sym("kind"), sym("i64"), vec![sym("shr"), sym("id"), 60]]], vec![sym("if"), vec![sym("=="), sym("kind"), 6], vec![sym("progn"), vec![sym("if"), vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("call"), "rt_acr_upb_ent", sym("r"), vec![sym("-"), vec![sym("and"), sym("id"), 131071], 1]]], 0], sym("id")], vec![sym("ret"), 1]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 192, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 192], 1]], vec![sym("tailcall"), "rt_acr_upb_put_sqe", sym("r"), sym("id"), sym("w"), 1]]], vec![sym("if"), vec![sym("=="), sym("kind"), 4], vec![sym("if"), vec![sym("u>"), vec![sym("and"), sym("id"), 131071], 65536], vec![sym("tailcall"), "rt_acr_upb_accept_sqe_locked", sym("r"), sym("id")], vec![sym("tailcall"), "rt_acr_upb_put_sqe", sym("r"), sym("id"), sym("w"), 0]]], vec![sym("if"), vec![sym("=="), sym("kind"), 5], vec![sym("tailcall"), "rt_acr_udp_stage", sym("r"), sym("id")]], vec![sym("tailcall"), "rt_acr_upb_put_zc_sqe", sym("r"), sym("id"), sym("w"), 0]]], xa_acr_upb_put_sqe_form(None), xa_acr_upb_put_sqe_form(true), vec![sym("routine"), "rt_acr_upb_push_locked", vec![vec![sym("r"), sym("i64")], vec![sym("e"), sym("i64")], vec![sym("bid"), sym("i64")], vec![sym("n"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![vec![sym("meta"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064], 4096]], vec![sym("m"), sym("i64"), vec![sym("+"), sym("meta"), vec![sym("shl"), sym("bid"), 3]]], vec![sym("tail"), sym("i64"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 12]]]], vec![sym("store"), sym("i32"), vec![sym("i64->ptr"), sym("m")], 0, vec![sym("trunc"), sym("i32"), 0]], vec![sym("store"), sym("i32"), vec![sym("i64->ptr"), sym("m")], 4, vec![sym("trunc"), sym("i32"), sym("n")]], vec![sym("if"), vec![sym("!="), sym("tail"), 0], vec![sym("store"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("meta"), vec![sym("shl"), vec![sym("-"), sym("tail"), 1], 3]]], 0, vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("bid"), 1]]], vec![sym("store"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 8, vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("bid"), 1]]]], vec![sym("store"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 12, vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("bid"), 1]]]]], vec![sym("routine"), "rt_acr_upb_take_locked", vec![vec![sym("r"), sym("i64")], vec![sym("e"), sym("i64")], vec![sym("dst"), sym("i64")], vec![sym("max"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("got"), sym("i64"), 0], vec![sym("meta"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064], 4096]], vec![sym("base"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4072]]], vec![sym("while"), vec![sym("and"), vec![sym("<"), sym("got"), sym("max")], vec![sym("!="), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 8], vec![sym("trunc"), sym("i32"), 0]]], vec![sym("let*"), vec![vec![sym("bid"), sym("i64"), vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 8]], 1]], vec![sym("m"), sym("i64"), vec![sym("+"), sym("meta"), vec![sym("shl"), sym("bid"), 3]]], vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16]], vec![sym("left"), sym("i64"), vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("m")], 4]], sym("off")]], vec![sym("k"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("left"), vec![sym("-"), sym("max"), sym("got")]], vec![sym("-"), sym("max"), sym("got")], sym("left")]]], vec![sym("if"), vec![sym(">"), sym("k"), 0], vec![sym("memcpy"), vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), sym("got")]], vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("bid"), 12]], sym("off")]], sym("k")]], vec![sym("set!"), sym("got"), vec![sym("+"), sym("got"), sym("k")]], vec![sym("if"), vec![sym("=="), sym("k"), sym("left")], vec![sym("progn"), vec![sym("store"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 8, vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("m")], 0]], vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 8], vec![sym("trunc"), sym("i32"), 0]], vec![sym("store"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 12, vec![sym("trunc"), sym("i32"), 0]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16, 0], vec![sym("call-void"), "rt_acr_upb_recycle_locked", sym("r"), sym("bid")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16, vec![sym("+"), sym("off"), sym("k")]]]]], vec![sym("ret"), sym("got")]]], vec![sym("routine"), "rt_acr_upb_forget_locked", vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("or"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064], 0], vec![sym("u>="), sym("fd"), 65536]], vec![sym("ret"), 0]], vec![sym("let*"), vec![vec![sym("e"), sym("i64"), vec![sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]], vec![sym("id"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0]], vec![sym("meta"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064], 4096]]], vec![sym("while"), vec![sym("!="), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 8], vec![sym("trunc"), sym("i32"), 0]], vec![sym("let"), vec![vec![sym("bid"), sym("i64"), vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 8]], 1]]], vec![sym("store"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 8, vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("meta"), vec![sym("shl"), sym("bid"), 3]]], 0]], vec![sym("call-void"), "rt_acr_upb_recycle_locked", sym("r"), sym("bid")]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 8, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24, 0], vec![sym("if"), vec![sym("!="), sym("id"), 0], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 208, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 208], 1]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 360, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 360], 1]], vec![sym("if"), vec![sym("=="), vec![sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("id")], 0], vec![sym("ret"), 2]], vec![sym("if"), vec![sym("!="), vec![sym("call"), "rt_acr_uring_local_p", sym("sb")], 0], vec![sym("ret"), 1]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 248, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 248], 1]], vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")]]], vec![sym("ret"), 0]]]]
}

/// Return the direct single-reader CQE->waiter fast-delivery form for rt_acr_upb_ms_cqe_locked.
// local
fn xa_acr_upb_ms_cqe_fast_form() -> Val {
    vec![
        sym("if"),
        vec![
            sym("and"),
            vec![sym("!="), sym("buf"), 0],
            vec![sym(">"), sym("res"), 0],
            vec![
                sym("=="),
                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 8],
                vec![sym("trunc"), sym("i32"), 0]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("fdst"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]],
                        0
                    ]
                ],
                vec![
                    sym("slot"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("fdst"), 0],
                        vec![sym("+"), sym("fdst"), vec![sym("shl"), sym("fd"), 6]],
                        0
                    ]
                ],
                vec![
                    sym("w"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("slot"), 0],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8],
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("w"), 0],
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 4],
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120], 0],
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 88], 0],
                    vec![sym("<="), sym("res"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 192]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("base"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4072]],
                        vec![sym("ring"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064]],
                        vec![sym("tail"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4080]],
                        vec![
                            sym("re"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                sym("ring"),
                                vec![
                                    sym("shl"),
                                    vec![
                                        sym("and"),
                                        sym("tail"),
                                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 376], 1]
                                    ],
                                    4
                                ]
                            ]
                        ],
                        vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0]],
                        vec![sym("prv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8]],
                        vec![
                            sym("rem"),
                            sym("i64"),
                            vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32], 1]
                        ]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 184]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("bid"), 12]]],
                        sym("res")
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("re")],
                        0,
                        vec![sym("+"), sym("base"), vec![sym("shl"), sym("bid"), 12]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("re")],
                        8,
                        vec![sym("trunc"), sym("i32"), 4096]
                    ],
                    vec![
                        sym("store"),
                        sym("i16"),
                        vec![sym("i64->ptr"), sym("re")],
                        12,
                        vec![sym("trunc"), sym("i16"), sym("bid")]
                    ],
                    vec![sym("set!"), sym("tail"), vec![sym("and"), vec![sym("+"), sym("tail"), 1], 65535]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4080, sym("tail")],
                    vec![
                        sym("store-rel"),
                        sym("i16"),
                        vec![sym("i64->ptr"), sym("ring")],
                        14,
                        vec![sym("trunc"), sym("i16"), sym("tail")]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("r")],
                        344,
                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 344], 1]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("flags"), 2], 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0, 0]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 272, 1],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("flags"), 2], 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("r")],
                            200,
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 200], 1]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("prv"), 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prv")], 0, sym("nxt")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 24, sym("nxt")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("nxt"), 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nxt")], 8, sym("prv")]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 128, 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 280], sym("w")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 280, sym("nxt")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("rem"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 80, 0],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 40, 0]
                        ]
                    ],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32, sym("rem")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, sym("res")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake0")],
                    vec![sym("ret"), sym("w")]
                ]
            ]
        ]
    ]
}

/// Return the completion-side routines: multishot RECV and SEND CQE delivery, SEND
/// cancellation and ring teardown. Each keeps kernel-visible memory reserved until it is safe.
// local
fn xa_acr_upb_cqe_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_upb_dirty_mark_locked", vec![vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("e"), sym("i64"), vec![sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]]], vec![sym("if"), vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16], -4294967296], 0], vec![sym("ret")]], vec![sym("let"), vec![vec![sym("tail"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4216]]], vec![sym("if"), vec![sym("=="), sym("tail"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4208, vec![sym("+"), sym("fd"), 1]], vec![sym("let"), vec![vec![sym("te"), sym("i64"), vec![sym("call"), "rt_acr_upb_ent", sym("r"), vec![sym("-"), sym("tail"), 1]]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("te")], 16, vec![sym("or"), vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("te")], 16], 4294967295], vec![sym("shl"), vec![sym("+"), sym("fd"), 2], 32]]]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4216, vec![sym("+"), sym("fd"), 1]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16, vec![sym("or"), vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16], 4294967295], vec![sym("shl"), 1, 32]]]]]], vec![sym("routine"), "rt_acr_upb_ms_cqe_locked", vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("id"), sym("i64")], vec![sym("res"), sym("i64")], vec![sym("flags"), sym("i64")], vec![sym("wake0"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![vec![sym("fd"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("id"), 131071], 1]], vec![sym("e"), sym("i64"), vec![sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]], vec![sym("bid"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("flags"), 16], 65535]], vec![sym("buf"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym("!="), vec![sym("and"), sym("flags"), 1], 0], vec![sym("!="), sym("res"), -105], vec![sym("u<"), sym("bid"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 376]]], 1, 0]]], vec![sym("if"), vec![sym("!="), sym("buf"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 336, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 336], 1]]], vec![sym("if"), vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0], sym("id")], vec![sym("progn"), vec![sym("if"), vec![sym("!="), sym("buf"), 0], vec![sym("call-void"), "rt_acr_upb_recycle_locked", sym("r"), sym("bid")]], vec![sym("ret"), sym("wake0")]]], xa_acr_upb_ms_cqe_fast_form(), vec![sym("if"), vec![sym("!="), sym("buf"), 0], vec![sym("if"), vec![sym(">"), sym("res"), 0], vec![sym("call-void"), "rt_acr_upb_push_locked", sym("r"), sym("e"), sym("bid"), sym("res")], vec![sym("call-void"), "rt_acr_upb_recycle_locked", sym("r"), sym("bid")]]], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("flags"), 2], 0], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0, 0], vec![sym("if"), vec![sym("=="), sym("res"), -105], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 352, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 352], 1]]], vec![sym("if"), vec![sym("or"), vec![sym("=="), sym("res"), 0], vec![sym("and"), vec![sym("<"), sym("res"), 0], vec![sym("!="), sym("res"), -105], vec![sym("!="), sym("res"), -125]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24, vec![sym("if"), vec![sym("=="), sym("res"), 0], 1, sym("res")]]]]], vec![sym("if"), vec![sym(">"), sym("res"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 272, 1]], vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("flags"), 2], 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 200, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 200], 1]]], vec![sym("call-void"), "rt_acr_upb_dirty_mark_locked", sym("r"), sym("fd")], vec![sym("ret"), sym("wake0")]]], vec![sym("routine"), "rt_acr_upb_deliver_locked", vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")], vec![sym("wake0"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("e"), sym("i64"), vec![sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]], vec![sym("wake"), sym("i64"), sym("wake0")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16, vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16], 4294967295]], vec![sym("let-mv"), vec![vec![sym("c0"), sym("i64")], vec![sym("noff"), sym("i64")]], vec![sym("call"), "rt_acr_reactor_fd_iter", vec![sym("+"), sym("sb"), 24], sym("fd")], vec![sym("let"), vec![vec![sym("w"), sym("i64"), sym("c0")]], vec![sym("while"), vec![sym("!="), sym("w"), 0], vec![sym("let"), vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("noff")]], 0]]], vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 4], vec![sym("let"), vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_acr_upb_take_locked", sym("r"), sym("e"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 184], vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 192]]]], vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("let"), vec![vec![sym("end"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24, 0], vec![sym("set!"), sym("rc"), vec![sym("if"), vec![sym("=="), sym("end"), 1], -2000, vec![sym("if"), vec![sym("!="), sym("end"), 0], sym("end"), vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0], 0], -105, 0]]]]]], vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("ret"), sym("wake")]], vec![sym("call-void"), "rt_acr_reactor_unlink_locked", vec![sym("+"), sym("sb"), 24], sym("w")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, sym("rc")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")], vec![sym("set!"), sym("wake"), sym("w")]]], vec![sym("set!"), sym("w"), sym("n")]]]]], vec![sym("ret"), sym("wake")]]], vec![sym("routine"), "rt_acr_upb_flush_dirty_locked", vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("wake0"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064], 0], vec![sym("ret"), sym("wake0")]], vec![sym("let"), vec![vec![sym("wake"), sym("i64"), sym("wake0")]], vec![sym("while"), vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4208], 0], vec![sym("let*"), vec![vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4208]], vec![sym("fd"), sym("i64"), vec![sym("-"), sym("cur"), 1]], vec![sym("e"), sym("i64"), vec![sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]], vec![sym("code"), sym("i64"), vec![sym("and"), vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16], 32], 4294967295]], vec![sym("next"), sym("i64"), vec![sym("if"), vec![sym("<="), sym("code"), 1], 0, vec![sym("-"), sym("code"), 1]]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16, vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16], 4294967295]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4208, sym("next")], vec![sym("if"), vec![sym("=="), sym("next"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4216, 0]], vec![sym("set!"), sym("wake"), vec![sym("call"), "rt_acr_upb_deliver_locked", sym("sb"), sym("r"), sym("fd"), sym("wake")]]]], vec![sym("ret"), sym("wake")]]], vec![sym("routine"), "rt_acr_upb_find_locked", vec![vec![sym("whd"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")], vec![sym("id"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let-mv"), vec![vec![sym("c0"), sym("i64")], vec![sym("noff"), sym("i64")]], vec![sym("call"), "rt_acr_reactor_fd_iter", sym("whd"), sym("fd")], vec![sym("let"), vec![vec![sym("w"), sym("i64"), sym("c0")]], vec![sym("while"), vec![sym("!="), sym("w"), 0], vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104], sym("id")], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 3]], vec![sym("ret"), sym("w")]], vec![sym("set!"), sym("w"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("noff")]], 0]]]]], vec![sym("let"), vec![vec![sym("slot"), sym("i64"), vec![sym("+"), sym("r"), 4088]]], vec![sym("while"), vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0], 0], vec![sym("let"), vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]]], vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104], sym("id")], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0]], vec![sym("ret"), vec![sym("-"), 0, sym("w")]]]], vec![sym("set!"), sym("slot"), sym("w")]]]], vec![sym("ret"), 0]], vec![sym("routine"), "rt_acr_upb_cqe_locked", vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("id"), sym("i64")], vec![sym("res"), sym("i64")], vec![sym("flags"), sym("i64")], vec![sym("wake0"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("kind"), sym("i64"), vec![sym("shr"), sym("id"), 60]], vec![sym("rc"), sym("i64"), sym("res")]], vec![sym("if"), vec![sym("=="), sym("kind"), 6], vec![sym("tailcall"), "rt_acr_upb_ms_cqe_locked", sym("sb"), sym("r"), sym("id"), sym("res"), sym("flags"), sym("wake0")]], vec![sym("if"), vec![sym("=="), sym("kind"), 4], vec![sym("if"), vec![sym("u>"), vec![sym("and"), sym("id"), 131071], 65536], vec![sym("tailcall"), "rt_acr_upb_accept_cqe_locked", sym("sb"), sym("r"), sym("id"), sym("res"), sym("flags"), sym("wake0")]], vec![sym("if"), vec![sym("=="), sym("kind"), 5], vec![sym("tailcall"), "rt_acr_udp_cqe", sym("sb"), sym("r"), sym("id"), sym("res"), sym("flags"), sym("wake0")], vec![sym("progn"), vec![sym("set!"), sym("rc"), vec![sym("call"), "rt_acr_zc_cqe", sym("r"), sym("id"), sym("res"), sym("flags")]], vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("flags"), 8], 0], vec![sym("ret"), sym("wake0")]]]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 368, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 368], 1]], vec![sym("let*"), vec![vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sb"), 24]], vec![sym("w0"), sym("i64"), vec![sym("call"), "rt_acr_upb_find_locked", sym("whd"), sym("r"), vec![sym("-"), vec![sym("and"), sym("id"), 131071], 1], sym("id")]], vec![sym("w"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("w0"), 0], vec![sym("-"), 0, sym("w0")], sym("w0")]]], vec![sym("if"), vec![sym("=="), sym("w"), 0], vec![sym("ret"), sym("wake0")]], vec![sym("if"), vec![sym(">"), sym("w0"), 0], vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, vec![sym("if"), vec![sym("and"), vec![sym("<"), sym("w0"), 0], vec![sym("<="), sym("rc"), 0]], -125, sym("rc")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 176, sym("flags")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake0")], vec![sym("ret"), sym("w")]]]]]
}

/// Return the cancellation and teardown routines: reserved-waiter cancellation (oneshot ADDs and SEND
/// ops), ring retirement, and the test counters. None releases memory the kernel may still touch.
// local
fn xa_acr_upb_cancel_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_uring_cancel_locked",
        vec![vec![sym("sb"), sym("i64")], vec![sym("w"), sym("i64")], vec![sym("res"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 3],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_acr_upb_cancel_locked", sym("sb"), sym("w"), sym("res")],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("id"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104]]],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, sym("res")],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("w")],
                104,
                vec![sym("xor"), sym("id"), -1]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("id"), 0],
                vec![
                    sym("let"),
                    vec![vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 40]]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72, 7],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("w")],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 144]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 144, sym("w")],
                    vec![sym("call-void"), "rt_acr_uring_queue_locked", sym("sb"), sym("w")]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_cancel_locked",
        vec![vec![sym("sb"), sym("i64")], vec![sym("w"), sym("i64")], vec![sym("res"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]]],
            vec![sym("if"), vec![sym("=="), sym("r"), 0], vec![sym("ret")]],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 160, 1],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 168, sym("res")],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("w")],
                0,
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4088]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4088, sym("w")],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("r")],
                360,
                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 360], 1]
            ],
            vec![
                sym("call"),
                "rt_acr_uring_cancel_token_locked",
                sym("r"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_retire_locked",
        vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("wake0"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4304, 1],
        vec![sym("call-void"), "rt_acr_p3_discard_sq", sym("r")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("wake1"),
                    sym("i64"),
                    vec![sym("call"), "rt_acr_upb_accept_retire_locked", sym("sb"), sym("r"), sym("wake0")]
                ]
            ],
            vec![
                sym("set!"),
                sym("wake1"),
                vec![sym("call"), "rt_acr_p3_retire", sym("sb"), sym("r"), sym("wake1")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sb"), 24]],
                    vec![
                        sym("wake"),
                        sym("i64"),
                        vec![sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake1")]
                    ],
                    vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("whd")], 0]]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("w"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 3],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("e"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_acr_upb_ent",
                                            sym("r"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]
                                        ]
                                    ],
                                    vec![sym("kind"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112]],
                                    vec![
                                        sym("got"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("kind"), 4],
                                            0,
                                            vec![
                                                sym("call"),
                                                "rt_acr_upb_take_locked",
                                                sym("r"),
                                                sym("e"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 184],
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 192]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("end"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym(">"), sym("got"), 0], vec![sym("!="), sym("kind"), 4]],
                                            0,
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("end"), 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24, 0]
                                ],
                                vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("w")],
                                    48,
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), sym("kind"), 3],
                                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 152], 47],
                                            vec![
                                                sym("!="),
                                                vec![
                                                    sym("call"),
                                                    "rt_acr_zc_owned_p",
                                                    sym("r"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104]
                                                ],
                                                0
                                            ]
                                        ],
                                        -5,
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("got"), 0],
                                            sym("got"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("end"), 1],
                                                -2000,
                                                vec![sym("if"), vec![sym("!="), sym("end"), 0], sym("end"), -1000]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                vec![sym("set!"), sym("wake"), sym("w")]
                            ]
                        ],
                        vec![sym("set!"), sym("w"), sym("n")]
                    ]
                ],
                vec![sym("set!"), sym("w"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4088]],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("w"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0]]],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, -125],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                        vec![sym("set!"), sym("wake"), sym("w")],
                        vec![sym("set!"), sym("w"), sym("n")]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4088, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 368, 0],
                vec![sym("call-void"), "rt_acr_upb_spill_all_locked", sym("r")],
                vec![sym("ret"), sym("wake")]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_test_stat",
        vec![vec![sym("which"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("<"), sym("which"), 16],
            vec![sym("tailcall"), "rt_acr_uring_test_stat", sym("which")]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("which"), 25],
            vec![
                sym("ret"),
                vec![
                    sym("and"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_pbuf_on"]],
                        0
                    ],
                    65535
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("which"), 36],
            vec![
                sym("ret"),
                vec![
                    sym("load-acq"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_accept_ok"]],
                    0
                ]
            ]
        ],
        vec![sym("if"), vec![sym("=="), sym("which"), 40], vec![sym("tailcall"), "rt_acr_upb_stg_cached"]],
        vec![
            sym("if"),
            vec![sym("=="), sym("which"), 41],
            vec![
                sym("ret"),
                vec![
                    sym("load-acq"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_upb_stg_miss"]],
                    0
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("which"), 42],
            vec![
                sym("ret"),
                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_cnt"]], 0]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("and"), vec![sym(">="), sym("which"), 43], vec![sym("<="), sym("which"), 52]],
                vec![sym("=="), sym("which"), 55],
                vec![sym("=="), sym("which"), 56]
            ],
            vec![sym("tailcall"), "rt_acr_p3_stat_read", sym("which")]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("u>"), sym("which"), 58],
                vec![sym("and"), vec![sym("u>"), sym("which"), 39], vec![sym("u<"), sym("which"), 53]],
                vec![
                    sym("=="),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_inited"]],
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
                vec![
                    sym("ws"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                        0
                    ]
                ],
                vec![
                    sym("nw"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                        0
                    ]
                ],
                vec![sym("i"), sym("i64"), 0],
                vec![sym("n"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("and"), vec![sym("!="), sym("ws"), 0], vec![sym("<"), sym("i"), sym("nw")]],
                vec![
                    sym("let"),
                    vec![vec![sym("sb"), sym("i64"), vec![sym("+"), sym("ws"), vec![sym("shl"), sym("i"), 7]]]],
                    vec![sym("call-void"), "rt_spin_lock", sym("sb")],
                    vec![
                        sym("let"),
                        vec![vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("which"), 54],
                                    vec![sym("=="), sym("which"), 57],
                                    vec![sym("=="), sym("which"), 58]
                                ],
                                vec![sym("!="), sym("r"), 0],
                                vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 160], 0]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("r")],
                                    4320,
                                    vec![sym("if"), vec![sym("=="), sym("which"), 54], 1, vec![sym("-"), sym("which"), 55]]
                                ],
                                vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("=="), sym("which"), 26], vec![sym("=="), sym("which"), 53]],
                                vec![sym("!="), sym("r"), 0],
                                vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 160], 0]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("which"), 53],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4312, 1]
                                ],
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216, 1],
                                vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")],
                                vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("<"), sym("which"), 26],
                                vec![sym("!="), sym("r"), 0],
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064], 0]
                            ],
                            vec![
                                sym("set!"),
                                sym("n"),
                                vec![
                                    sym("+"),
                                    sym("n"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("which"), 16],
                                        1,
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("r")],
                                            vec![sym("+"), 320, vec![sym("shl"), vec![sym("-"), sym("which"), 17], 3]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">="), sym("which"), 27],
                                vec![sym("<"), sym("which"), 40],
                                vec![sym("!="), sym("r"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("which"), 37], vec![sym("=="), sym("which"), 39]],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("r")],
                                        4232,
                                        vec![sym("if"), vec![sym("=="), sym("which"), 39], 2, 1]
                                    ],
                                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("n"),
                                    vec![sym("+"), sym("n"), vec![sym("call"), "rt_acr_upb_accept_stat_locked", sym("r"), sym("which")]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("sb")]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ],
            vec![sym("ret"), sym("n")]
        ]
    ]]
}

/// Return the actor-side routing routines that acquire and enable the home ring.
// local
fn xa_acr_upb_begin_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_upb_begin",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_acr_upb_begin_mode", sym("fd"), 1]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_begin_mode",
            vec![vec![sym("fd"), sym("i64")], vec![sym("persist"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("u>="), sym("fd"), 65536], vec![sym("ret"), 0]],
            vec![sym("call-void"), "rt_acr_reactor_ensure"],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("sb"),
                        sym("i64"),
                        vec![sym("call"), "rt_acr_reactor_lock_route", sym("fd"), sym("persist")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_acr_upb_pinned", sym("sb"), sym("fd")], 0],
                            vec![sym("ret"), sym("sb")]
                        ],
                        vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("r"), 0],
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0],
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 232], 0],
                            vec![sym(">="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 160], 0],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 240], 8192],
                                0
                            ]
                        ],
                        vec![sym("call"), "rt_acr_uring_enable_locked", sym("r")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("r"), 0],
                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0],
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 232], 0],
                            vec![
                                sym("=="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 240], 8192],
                                0
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("r"), 0],
                                    vec![sym("!="), vec![sym("call"), "rt_acr_upb_pinned", sym("sb"), sym("fd")], 0]
                                ],
                                vec![sym("ret"), sym("sb")]
                            ],
                            vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 376], 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("call"), "rt_acr_upb_setup", sym("r")]]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("r")],
                                376,
                                vec![sym("if"), vec![sym("=="), sym("n"), 0], -1, sym("n")]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 376], 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("sb")], vec![sym("ret"), 0]]
                    ],
                    vec![sym("ret"), vec![sym("or"), sym("sb"), 1]]
                ]
            ]
        ]
    ]
}

/// Return the actor-side parking, token allocation, stream check and waiter fill routines.
// local
fn xa_acr_upb_op_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_upb_park",
        vec![vec![sym("sb"), sym("i64")], vec![sym("w"), sym("i64")], vec![sym("subtype"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("tailcall"), "rt_acr_upb_park_wk", sym("sb"), sym("w"), sym("subtype"), 0]
    ], vec![sym("routine"), "rt_acr_upb_park_wk", vec![
        vec![sym("sb"), sym("i64")],
        vec![sym("w"), sym("i64")],
        vec![sym("subtype"), sym("i64")],
        vec![sym("wk"), sym("i64")]
    ], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![
        sym("let*"),
        vec![
            vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]],
            vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 40]],
            vec![sym("dl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32]],
            vec![sym("kind"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112]],
            vec![sym("op"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("kind"), 3], 1, 0]],
            vec![sym("owner"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64]],
            vec![
                sym("cw"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("op"), 0], vec![sym("!="), sym("owner"), 0]],
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                        0
                    ],
                    0
                ]
            ],
            vec![
                sym("local"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("cw"), 0],
                        vec![
                            sym("=="),
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72], 1],
                            sym("owner")
                        ]
                    ],
                    1,
                    0
                ]
            ],
            vec![
                sym("defer_rel"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("local"), 0],
                        vec![sym("or"), vec![sym("=="), sym("kind"), 4], vec![sym("=="), sym("kind"), 6]],
                        vec![sym(">="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144], 50000000]
                    ],
                    1,
                    0
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("kind"), 8],
                    vec![
                        sym("call-void"),
                        "rt_acr_udp_wait_cancelled",
                        sym("sb"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                vec![sym("ret"), -4]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("=="),
                vec![
                    sym("call"),
                    "rt_acr_tcp_fd_live_p",
                    vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 64], 1]
                ],
                0
            ],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("kind"), 8],
                    vec![
                        sym("call-void"),
                        "rt_acr_udp_wait_cancelled",
                        sym("sb"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                vec![sym("ret"), -9]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("defer_rel"), 0],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("dl"), 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32, 0]
            ]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 56, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 80, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 88, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 160, 0],
        vec![
            sym("if"),
            vec![sym("!="), sym("op"), 0],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tok"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_acr_upb_token_locked",
                            sym("r"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16],
                            sym("subtype")
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tok"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                        vec![sym("ret"), -1000]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104, sym("tok")]
            ]
        ],
        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216, 0],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("!="), sym("dl"), 0],
                vec![sym("<"), vec![sym("call"), "rt_acr_reactor_heap_push", sym("sb"), sym("w")], 0]
            ],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("kind"), 8],
                    vec![
                        sym("call-void"),
                        "rt_acr_udp_wait_cancelled",
                        sym("sb"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                vec![sym("ret"), -12]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("!="), sym("op"), 0],
                vec![
                    sym("=="),
                    vec![
                        sym("call"),
                        "rt_acr_uring_enqueue_locked",
                        sym("r"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104],
                        sym("w")
                    ],
                    0
                ]
            ],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_acr_reactor_heap_remove", sym("sb"), sym("w")],
                vec![sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                vec![sym("ret"), -1000]
            ]
        ],
        vec![sym("call-void"), "rt_acr_reactor_link_locked", vec![sym("+"), sym("sb"), 24], sym("w")],
        vec![
            sym("if"),
            vec![sym("!="), sym("op"), 0],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("r")],
                368,
                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 368], 1]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("defer_rel"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("let"),
                    vec![vec![sym("sbf"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 80]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("sbf"), 2], 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("stc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 48]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]], 0],
                                    0
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("ln"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126464]], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]],
                                        0,
                                        vec![sym("if"), vec![sym(">"), sym("ln"), 0], sym("ln"), 1]
                                    ]
                                ]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("sb")],
                                80,
                                vec![sym("or"), sym("sbf"), 2]
                            ]
                        ]
                    ]
                ],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0]
            ],
            vec![sym("call-void"), "rt_acr_reactor_publish_wait", sym("sb"), sym("owner"), sym("dl"), 2]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("wk"), 0],
            vec![sym("call-void"), "rt_acr_reactor_wake_list", sym("wk")]
        ],
        vec![sym("call-void"), "rt_acr_park_wait_io", sym("act")],
        vec![
            sym("while"),
            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 56], 0],
            vec![sym("call-void"), "rt_acr_park_wait_io", sym("act")]
        ],
        vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]]
    ]], vec![
        sym("routine"),
        "rt_acr_upb_token_locked",
        vec![vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")], vec![sym("kind"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("gen"),
                    sym("i64"),
                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 128], 1]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("gen"), 8796093022208],
                vec![
                    sym("progn"),
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216, 1],
                    vec![sym("ret"), 0]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 128, sym("gen")],
            vec![
                sym("ret"),
                vec![
                    sym("or"),
                    vec![
                        sym("or"),
                        vec![sym("shl"), vec![sym("+"), 4, sym("kind")], 60],
                        vec![sym("shl"), sym("gen"), 17]
                    ],
                    vec![sym("+"), sym("fd"), 1]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_stream_p",
        vec![vec![sym("th"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("tbl"),
                    sym("i64"),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                ]
            ],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("tbl"), 0],
                        vec![
                            sym("=="),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]]
                                ],
                                24
                            ],
                            1
                        ]
                    ],
                    1,
                    0
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_fill",
        vec![
            vec![sym("w"), sym("i64")],
            vec![sym("fd"), sym("i64")],
            vec![sym("th"), sym("i64")],
            vec![sym("op"), sym("i64")],
            vec![sym("rel"), sym("i64")],
            vec![sym("dl"), sym("i64")]
        ],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("act"), sym("i64"), vec![sym("call"), "rt_acr_current_actor"]]],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16, sym("fd")],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("w")],
                24,
                vec![sym("if"), vec![sym("=="), sym("op"), 27], 1, 4]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("w")],
                32,
                vec![sym("if"), vec![sym("!="), sym("rel"), 0], 1, sym("dl")]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 40, sym("act")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 64, vec![sym("+"), sym("th"), 1]],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("w")],
                112,
                vec![sym("if"), vec![sym("=="), sym("op"), 27], 4, 3]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144, sym("rel")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 152, sym("op")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 168, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 176, 0]
        ]
    ]]
}

/// Return the read routines: stash drain or RECV arm and park under the home shard lock, and the
/// rt_acr_tcp_read hook that turns the result into an Alien string or hands over to epoll.
// local
fn xa_acr_upb_read_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_upb_unlock_wake",
        vec![vec![sym("sb"), sym("i64")], vec![sym("wake"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
        vec![
            sym("if"),
            vec![sym("!="), sym("wake"), 0],
            vec![sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_recv_locked",
        vec![
            vec![sym("sb"), sym("i64")],
            vec![sym("w"), sym("i64")],
            vec![sym("fd"), sym("i64")],
            vec![sym("local"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]],
                vec![sym("e"), sym("i64"), vec![sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]],
                vec![sym("detach"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 168]],
                vec![sym("wk"), sym("i64"), 0]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("local"), 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0], 0],
                    vec![
                        sym("=="),
                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 8],
                        vec![sym("trunc"), sym("i32"), 0]
                    ],
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24], 0],
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                            vec![sym("!="), vec![sym("call"), "rt_acr_uring_needs_enter", sym("r")], 0]
                        ],
                        vec![sym("call-void"), "rt_acr_uring_wait", sym("r"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                        ],
                        vec![
                            sym("set!"),
                            sym("wk"),
                            vec![sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), 0]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("got"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_acr_upb_take_locked",
                            sym("r"),
                            sym("e"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 184],
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 192]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("got"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                        vec![sym("ret"), sym("got")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("end"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("end"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24, 0],
                            vec![sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                            vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("end"), 1], -2000, sym("end")]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32], -1],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                        vec![
                            sym("ret"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0], 0],
                                -1000,
                                -11
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("detach"), 0],
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0], 0]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                        vec![sym("ret"), -1000]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0], 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("tok"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("local"), 0],
                                    0,
                                    vec![sym("call"), "rt_acr_upb_token_locked", sym("r"), sym("fd"), 2]
                                ]
                            ],
                            vec![sym("sp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("tok"), 0],
                                vec![sym("=="), vec![sym("call"), "rt_acr_uring_enqueue_locked", sym("r"), sym("tok"), 0], 0]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                                vec![sym("ret"), -1000]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0, sym("tok")],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24], 0],
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]],
                                        0
                                    ],
                                    0
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("wid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24]],
                                    vec![sym("armed"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 48]]
                                ],
                                vec![sym("call-void"), "rt_acr_uring_unwatch_locked", sym("r"), sym("sp")],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("armed"), 0],
                                    vec![sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("wid")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("local"), 0], vec![sym("!="), sym("detach"), 0]],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call"),
                            "rt_acr_uring_cancel_token_locked",
                            sym("r"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("local"), 0],
                            vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_acr_upb_park_wk", sym("sb"), sym("w"), 0, sym("wk")]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_ring_read",
        vec![
            vec![sym("sbl"), sym("i64")],
            vec![sym("w"), sym("i64")],
            vec![sym("fd"), sym("i64")],
            vec![sym("th"), sym("i64")],
            vec![sym("stg"), sym("i64")],
            vec![sym("max_b"), sym("i64")],
            vec![sym("tmo_ms"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("rel"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("tmo_ms"), 0],
                        vec![
                            sym("*"),
                            vec![sym("if"), vec![sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")],
                            1000000
                        ],
                        0
                    ]
                ]
            ],
            vec![sym("call-void"), "rt_acr_upb_fill", sym("w"), sym("fd"), sym("th"), 27, sym("rel"), 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 184, sym("stg")],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("w")],
                192,
                vec![sym("if"), vec![sym(">"), sym("max_b"), 65536], 65536, sym("max_b")]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("tmo_ms"), 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32, -1]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("and"), sym("sbl"), 1], 0],
                    vec![sym("!="), sym("rel"), 0]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144, 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("w")],
                        32,
                        vec![sym("if"), vec![sym("<"), sym("now"), 0], 1, vec![sym("+"), sym("now"), sym("rel")]]
                    ]
                ]
            ],
            vec![
                sym("tailcall"),
                "rt_acr_upb_recv_locked",
                vec![sym("and"), sym("sbl"), -2],
                sym("w"),
                sym("fd"),
                vec![sym("and"), sym("sbl"), 1]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_read_result",
        vec![vec![sym("th"), sym("i64")], vec![sym("rc0"), sym("i64")], vec![sym("stg"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("rc"), sym("i64"), sym("rc0")],
                vec![
                    sym("tslot"),
                    sym("i64"),
                    vec![
                        sym("+"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                        vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), sym("rc"), -2000],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 8], 2097152],
                        0
                    ]
                ],
                vec![sym("set!"), sym("rc"), -1]
            ],
            vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
            vec![
                sym("if"),
                vec![sym("=="), sym("rc"), -2000],
                vec![sym("ret"), vec![sym("data"), "acr_d_reactor_empty"]]
            ],
            vec![sym("if"), vec![sym("<="), sym("rc"), 0], vec![sym("ret"), vec![None]]],
            vec![
                sym("let"),
                vec![vec![sym("out"), sym("val"), vec![sym("call"), "rt_w1s_str_from_buf", sym("stg"), sym("rc")]]],
                vec![sym("ret"), sym("out")]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_read_staged",
        vec![
            vec![sym("th"), sym("i64")],
            vec![sym("fd"), sym("i64")],
            vec![sym("stg"), sym("i64")],
            vec![sym("limit"), sym("i64")],
            vec![sym("tmo_ms"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("rc"),
                    sym("i64"),
                    vec![sym("call"), "rt_acr_upb_spill_take", sym("th"), sym("stg"), sym("limit")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("rc"), 0],
                vec![sym("tailcall"), "rt_acr_upb_read_result", sym("th"), sym("rc"), sym("stg")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("sbl"), sym("i64"), vec![sym("call"), "rt_acr_upb_begin", sym("fd")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("sbl"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("w"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 208]]],
                            vec![
                                sym("tslot"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                                    vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 16, 0],
                        vec![
                            sym("set!"),
                            sym("rc"),
                            vec![
                                sym("call"),
                                "rt_acr_upb_ring_read",
                                sym("sbl"),
                                sym("w"),
                                sym("fd"),
                                sym("th"),
                                sym("stg"),
                                sym("limit"),
                                sym("tmo_ms")
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("rc"), -1000], vec![sym("!="), sym("rc"), -105]],
                            vec![sym("tailcall"), "rt_acr_upb_read_result", sym("th"), sym("rc"), sym("stg")]
                        ]
                    ]
                ]
            ],
            vec![
                sym("set!"),
                sym("rc"),
                vec![sym("call"), "rt_acr_upb_spill_take", sym("th"), sym("stg"), sym("limit")]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("rc"), 0],
                vec![sym("tailcall"), "rt_acr_upb_read_result", sym("th"), sym("rc"), sym("stg")]
            ],
            vec![sym("ret"), vec![sym("fix-word"), 0]]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_read_large",
        vec![
            vec![sym("th"), sym("i64")],
            vec![sym("fd"), sym("i64")],
            vec![sym("limit"), sym("i64")],
            vec![sym("tmo_ms"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![vec![sym("stg"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 65536]]]],
            vec![
                sym("ret"),
                vec![
                    sym("call"),
                    "rt_acr_upb_read_staged",
                    sym("th"),
                    sym("fd"),
                    sym("stg"),
                    sym("limit"),
                    sym("tmo_ms")
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_read",
        vec![
            vec![sym("th"), sym("i64")],
            vec![sym("fd"), sym("i64")],
            vec![sym("max_b"), sym("i64")],
            vec![sym("tmo_ms"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![
                    sym("=="),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_pbuf_on"]],
                        0
                    ],
                    0
                ],
                vec![sym("=="), vec![sym("call"), "rt_acr_upb_stream_p", sym("th")], 0]
            ],
            vec![sym("ret"), vec![sym("fix-word"), 0]]
        ],
        vec![
            sym("let"),
            vec![vec![sym("sbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]]],
            vec![
                sym("if"),
                vec![sym(">"), sym("max_b"), 4096],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("floor"), sym("i64"), vec![sym("tc-load"), sym("stack-limit")]],
                        vec![
                            sym("limit"),
                            sym("i64"),
                            vec![sym("if"), vec![sym(">"), sym("max_b"), 65536], 65536, sym("max_b")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("floor"), 0],
                            vec![sym("u>"), sym("sbuf"), vec![sym("+"), sym("floor"), 98304]]
                        ],
                        vec![sym("tailcall"), "rt_acr_upb_read_large", sym("th"), sym("fd"), sym("limit"), sym("tmo_ms")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("call"), "rt_acr_upb_stg_get"]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("m"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("v"),
                                        sym("val"),
                                        vec![
                                            sym("call"),
                                            "rt_acr_upb_read_staged",
                                            sym("th"),
                                            sym("fd"),
                                            sym("m"),
                                            sym("limit"),
                                            sym("tmo_ms")
                                        ]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_acr_upb_stg_put", sym("m")],
                                vec![sym("ret"), sym("v")]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("ret"),
                vec![
                    sym("call"),
                    "rt_acr_upb_read_staged",
                    sym("th"),
                    sym("fd"),
                    sym("sbuf"),
                    vec![sym("if"), vec![sym(">"), sym("max_b"), 4096], 4096, sym("max_b")],
                    sym("tmo_ms")
                ]
            ]
        ]
    ]]
}

/// Return the spill routines: a retired ring hands every undelivered stash and end to its handle's
/// slot +32 so the next read (or splice) of that handle consumes them before the socket.
// local
fn xa_acr_upb_spill_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_upb_spill_all_locked",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                    ],
                    vec![
                        sym("hi0"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_hi"]], 0]
                    ],
                    vec![
                        sym("hi"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("u>"), sym("hi0"), 1048576], 1048576, sym("hi0")]
                    ],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("tbl"), 0],
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064], 0]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("hi")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ep"), sym("i64"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("i"), 6]]],
                            vec![
                                sym("fd"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8], 2097151],
                                    1
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">="), sym("fd"), 0], vec![sym("u<"), sym("fd"), 65536]],
                            vec![
                                sym("let"),
                                vec![vec![sym("e"), sym("i64"), vec![sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("!="),
                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 8],
                                            vec![sym("trunc"), sym("i32"), 0]
                                        ],
                                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24], 0]
                                    ],
                                    vec![sym("call-void"), "rt_acr_upb_spill_put_locked", sym("r"), sym("e"), sym("i"), sym("fd")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_spill_put_locked",
            vec![
                vec![sym("r"), sym("i64")],
                vec![sym("e"), sym("i64")],
                vec![sym("i"), sym("i64")],
                vec![sym("fd"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("meta"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064], 4096]
                    ],
                    vec![
                        sym("bid"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 8]]
                    ],
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![sym("-"), 0, vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16]]
                    ],
                    vec![
                        sym("ep"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                            vec![sym("shl"), sym("i"), 6]
                        ]
                    ],
                    vec![sym("lk"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("i")]],
                    vec![sym("end"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24]]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("bid"), 0],
                    vec![
                        sym("set!"),
                        sym("n"),
                        vec![
                            sym("+"),
                            sym("n"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i32"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), sym("meta"), vec![sym("shl"), vec![sym("-"), sym("bid"), 1], 3]]
                                    ],
                                    4
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("bid"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i32"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![sym("+"), sym("meta"), vec![sym("shl"), vec![sym("-"), sym("bid"), 1], 3]]
                                ],
                                0
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8], 2097151],
                            vec![sym("+"), sym("fd"), 1]
                        ],
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 24], 1]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret")]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("old"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32]],
                        vec![
                            sym("olen"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("old"), 1],
                                vec![
                                    sym("-"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("old")], 8],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("old")], 16]
                                ],
                                0
                            ]
                        ],
                        vec![
                            sym("sz"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("+"), vec![sym("+"), sym("n"), sym("olen")], 4127], -4096]
                        ],
                        vec![
                            sym("p"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("old"), 1],
                                0,
                                vec![sym("sys"), sym("mmap"), 0, sym("sz"), 3, 34, -1, 0]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("p"), 0], vec![sym("u>"), sym("p"), -4096]],
                        vec![
                            sym("progn"),
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32, 1],
                            vec![sym("set!"), sym("p"), 0]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0, sym("sz")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("p")],
                                8,
                                vec![sym("+"), sym("n"), sym("olen")]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 16, 0],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("p")],
                                24,
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("end"), 0],
                                    sym("end"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), sym("old"), 1],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("old")], 24],
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("olen"), 0],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 32]],
                                    vec![
                                        sym("i64->ptr"),
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), sym("old"), 32],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("old")], 16]
                                        ]
                                    ],
                                    sym("olen")
                                ]
                            ],
                            vec![
                                sym("call"),
                                "rt_acr_upb_take_locked",
                                sym("r"),
                                sym("e"),
                                vec![sym("+"), vec![sym("+"), sym("p"), 32], sym("olen")],
                                sym("n")
                            ],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32, sym("p")]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24, 0],
                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("old"), 1],
                        vec![
                            sym("sys-void"),
                            sym("munmap"),
                            sym("old"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("old")], 0]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_spill_take",
            vec![vec![sym("th"), sym("i64")], vec![sym("dst"), sym("i64")], vec![sym("max"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ep"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                            vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32], 0],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("lk"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("th")]],
                        vec![sym("rc"), sym("i64"), 0],
                        vec![sym("dead"), sym("i64"), 0]
                    ],
                    vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                    vec![
                        sym("let"),
                        vec![vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32]]],
                        vec![sym("if"), vec![sym("=="), sym("p"), 1], vec![sym("set!"), sym("rc"), -5]],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("p"), 1],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 16]],
                                    vec![
                                        sym("left"),
                                        sym("i64"),
                                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8], sym("off")]
                                    ],
                                    vec![
                                        sym("k"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym(">"), sym("left"), sym("max")], sym("max"), sym("left")]
                                    ],
                                    vec![sym("end"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 24]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("k"), 0],
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("i64->ptr"), sym("dst")],
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("p"), 32], sym("off")]],
                                        sym("k")
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("p")],
                                    16,
                                    vec![sym("+"), sym("off"), sym("k")]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("rc"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("k"), 0],
                                        sym("k"),
                                        vec![sym("if"), vec![sym("=="), sym("end"), 1], -2000, sym("end")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("k"), 0],
                                        vec![sym("and"), vec![sym("=="), sym("k"), sym("left")], vec![sym("=="), sym("end"), 0]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32, 0],
                                        vec![sym("set!"), sym("dead"), sym("p")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("dead"), 0],
                        vec![
                            sym("sys-void"),
                            sym("munmap"),
                            sym("dead"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dead")], 0]
                        ]
                    ],
                    vec![sym("ret"), sym("rc")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_spill_drop",
            vec![vec![sym("ep"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("kind"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 24]],
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 40, 0],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("kind"), 0],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("p"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_upb_accept_clear_locked", 0, sym("p")],
                            vec![sym("sys-void"), sym("munmap"), sym("p"), 266240]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("p"), 1],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("kind"), 2],
                            vec![sym("call-void"), "rt_acr_udp_free_fifo", sym("p")],
                            vec![
                                sym("sys-void"),
                                sym("munmap"),
                                sym("p"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Return the splice routines: rt_acr_tcp_xfer op 2's relay, which first hands the source's
/// completion-path bytes over and disarms its RECV so splice(2) never skips or races them.
// local
fn xa_acr_upb_splice_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_upb_relay",
        vec![
            vec![sym("th"), sym("i64")],
            vec![sym("fd"), sym("i64")],
            vec![sym("sh"), sym("i64")],
            vec![sym("stg"), sym("i64")],
            vec![sym("n"), sym("i64")],
            vec![sym("stp"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("off"), sym("i64"), 0],
                vec![sym("tmo_ms"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 0]]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("off"), sym("n")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sys"),
                                sym("sendto"),
                                sym("fd"),
                                vec![sym("+"), sym("stg"), sym("off")],
                                vec![sym("-"), sym("n"), sym("off")],
                                16448,
                                0,
                                0
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("rc"), -11],
                        vec![
                            sym("progn"),
                            vec![sym("if"), vec![sym("=="), sym("tmo_ms"), 0], vec![sym("ret"), 0]],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("wr"), sym("i64")], vec![sym("d2"), sym("i64")]],
                                vec![
                                    sym("call"),
                                    "rt_acr_reactor_wait_op",
                                    sym("fd"),
                                    4,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 8],
                                    sym("tmo_ms"),
                                    vec![sym("+"), sym("th"), 1],
                                    vec![sym("+"), sym("sh"), 1]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 8, sym("d2")],
                                vec![sym("if"), vec![sym("<="), sym("wr"), 0], vec![sym("ret"), 0]]
                            ],
                            vec![sym("continue")]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<="), sym("rc"), 0], vec![sym("ret"), 0]],
                    vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                ]
            ],
            vec![sym("ret"), 1]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_detach_read",
        vec![
            vec![sym("sh"), sym("i64")],
            vec![sym("sfd"), sym("i64")],
            vec![sym("w"), sym("i64")],
            vec![sym("stg"), sym("i64")],
            vec![sym("want"), sym("i64")],
            vec![sym("stp"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("sbl"), sym("i64"), vec![sym("call"), "rt_acr_upb_begin", sym("sfd")]],
                vec![sym("dl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 8]]
            ],
            vec![sym("if"), vec![sym("=="), sym("sbl"), 0], vec![sym("ret"), -1000]],
            vec![
                sym("call-void"),
                "rt_acr_upb_fill",
                sym("w"),
                sym("sfd"),
                sym("sh"),
                27,
                0,
                vec![sym("if"), vec![sym("<"), sym("dl"), 0], 0, sym("dl")]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 168, 1],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 184, sym("stg")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 192, sym("want")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 0], 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32, -1]
            ],
            vec![
                sym("tailcall"),
                "rt_acr_upb_recv_locked",
                vec![sym("and"), sym("sbl"), -2],
                sym("w"),
                sym("sfd"),
                vec![sym("and"), sym("sbl"), 1]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_upb_splice_pre",
        vec![
            vec![sym("th"), sym("i64")],
            vec![sym("fd"), sym("i64")],
            vec![sym("sh"), sym("i64")],
            vec![sym("sfd"), sym("i64")],
            vec![sym("cnt"), sym("i64")],
            vec![sym("stp"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64"), sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![
                    sym("=="),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_pbuf_on"]],
                        0
                    ],
                    0
                ],
                vec![sym("=="), vec![sym("call"), "rt_acr_upb_stream_p", sym("sh")], 0]
            ],
            vec![sym("ret"), 0, 0]
        ],
        vec![
            sym("let"),
            vec![
                vec![sym("w"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 208]]],
                vec![sym("stg"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]],
                vec![sym("act"), sym("i64"), vec![sym("call"), "rt_acr_current_actor"]],
                vec![
                    sym("ep"),
                    sym("i64"),
                    vec![
                        sym("+"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                        vec![sym("shl"), vec![sym("and"), sym("sh"), 1048575], 6]
                    ]
                ],
                vec![sym("tot"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("or"), vec![sym("<"), sym("cnt"), 0], vec![sym("<"), sym("tot"), sym("cnt")]],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("call"),
                            "rt_acr_xfer_live",
                            sym("act"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 8]
                        ],
                        0
                    ],
                    vec![sym("ret"), sym("tot"), 2]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("want"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("cnt"), 0],
                                    vec![sym(">"), vec![sym("-"), sym("cnt"), sym("tot")], 4096]
                                ],
                                4096,
                                vec![sym("-"), sym("cnt"), sym("tot")]
                            ]
                        ],
                        vec![
                            sym("sp"),
                            sym("i64"),
                            vec![sym("call"), "rt_acr_upb_spill_take", sym("sh"), sym("stg"), sym("want")]
                        ],
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("sp"), 0],
                                sym("sp"),
                                vec![
                                    sym("call"),
                                    "rt_acr_upb_detach_read",
                                    sym("sh"),
                                    sym("sfd"),
                                    sym("w"),
                                    sym("stg"),
                                    sym("want"),
                                    sym("stp")
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("rc"), -1000], vec![sym("=="), sym("rc"), -105]],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32], 0],
                                vec![sym("ret"), sym("tot"), 0]
                            ],
                            vec![sym("continue")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("rc"), -2000],
                        vec![
                            sym("ret"),
                            sym("tot"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("call"), "rt_acr_tcp_fd_live_p", sym("sh")], 0],
                                    vec![sym("=="), vec![sym("call"), "rt_acr_tcp_fd_live_p", sym("th")], 0]
                                ],
                                2,
                                1
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<="), sym("rc"), 0], vec![sym("ret"), sym("tot"), 2]],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                "rt_acr_upb_relay",
                                sym("th"),
                                sym("fd"),
                                sym("sh"),
                                sym("stg"),
                                sym("rc"),
                                sym("stp")
                            ],
                            0
                        ],
                        vec![sym("ret"), sym("tot"), 2]
                    ],
                    vec![sym("set!"), sym("tot"), vec![sym("+"), sym("tot"), sym("rc")]]
                ]
            ],
            vec![sym("ret"), sym("tot"), 1]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_tcp_splice_impl",
        vec![
            vec![sym("th"), sym("i64")],
            vec![sym("fd"), sym("i64")],
            vec![sym("sh"), sym("i64")],
            vec![sym("sfd"), sym("i64")],
            vec![sym("cnt"), sym("i64")],
            vec![sym("tmo_ms"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("stp"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 24]]],
                vec![sym("dl"), sym("i64"), vec![sym("call"), "rt_acr_xfer_deadline", sym("tmo_ms")]]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 0, sym("tmo_ms")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 8, sym("dl")],
            vec![
                sym("let-mv"),
                vec![vec![sym("pre"), sym("i64")], vec![sym("pst"), sym("i64")]],
                vec![
                    sym("call"),
                    "rt_acr_upb_splice_pre",
                    sym("th"),
                    sym("fd"),
                    sym("sh"),
                    sym("sfd"),
                    sym("cnt"),
                    sym("stp")
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("pst"), 0],
                    vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("pst"), 1], sym("pre"), -1]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 16, sym("pre")],
                vec![
                    sym("ret"),
                    vec![
                        sym("call"),
                        "rt_acr_upb_splice_pipe",
                        sym("th"),
                        sym("fd"),
                        sym("sh"),
                        sym("sfd"),
                        sym("cnt"),
                        sym("stp")
                    ]
                ]
            ]
        ]
    ], vec![sym("routine"), "rt_acr_upb_splice_pipe", vec![
        vec![sym("th"), sym("i64")],
        vec![sym("fd"), sym("i64")],
        vec![sym("sh"), sym("i64")],
        vec![sym("sfd"), sym("i64")],
        vec![sym("cnt"), sym("i64")],
        vec![sym("stp"), sym("i64")]
    ], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![
        sym("let*"),
        vec![
            vec![sym("pfds"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
            vec![sym("tmo_ms"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 0]],
            vec![
                sym("deadline"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 8]
            ],
            vec![sym("act"), sym("i64"), vec![sym("call"), "rt_acr_current_actor"]],
            vec![sym("prc"), sym("i64"), vec![sym("sys"), sym("pipe2"), sym("pfds"), 526336]]
        ],
        vec![sym("if"), vec![sym("<"), sym("prc"), 0], vec![sym("ret"), -1]],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("pr"),
                    sym("i64"),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pfds")], 0]]
                ],
                vec![
                    sym("pw"),
                    sym("i64"),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pfds")], 4]]
                ],
                vec![sym("tot"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 16]],
                vec![sym("inpipe"), sym("i64"), 0],
                vec![sym("eof"), sym("i64"), 0],
                vec![sym("ok"), sym("i64"), 1]
            ],
            vec![
                sym("while"),
                vec![sym("!="), sym("ok"), 0],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0],
                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("inpipe"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), sym("eof"), 0],
                                vec![sym("and"), vec![sym(">="), sym("cnt"), 0], vec![sym(">="), sym("tot"), sym("cnt")]]
                            ],
                            vec![sym("break")]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("want"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("<"), sym("cnt"), 0],
                                            vec![sym(">"), vec![sym("-"), sym("cnt"), sym("tot")], 65536]
                                        ],
                                        65536,
                                        vec![sym("-"), sym("cnt"), sym("tot")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_acr_sys_splice", sym("sfd"), 0, sym("pw"), 0, sym("want"), 3]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("rc"), -11],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("tmo_ms"), 0],
                                            vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                        ],
                                        vec![
                                            sym("let-mv"),
                                            vec![vec![sym("wr"), sym("i64")], vec![sym("d2"), sym("i64")]],
                                            vec![
                                                sym("call"),
                                                "rt_acr_reactor_wait_op",
                                                sym("sfd"),
                                                1,
                                                sym("deadline"),
                                                sym("tmo_ms"),
                                                vec![sym("+"), sym("sh"), 1],
                                                vec![sym("+"), sym("th"), 1]
                                            ],
                                            vec![sym("set!"), sym("deadline"), sym("d2")],
                                            vec![sym("if"), vec![sym("<="), sym("wr"), 0], vec![sym("set!"), sym("ok"), 0]]
                                        ],
                                        vec![sym("continue")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("rc"), 0],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), vec![sym("call"), "rt_acr_tcp_fd_live_p", sym("sh")], 0],
                                            vec![sym("=="), vec![sym("call"), "rt_acr_tcp_fd_live_p", sym("th")], 0]
                                        ],
                                        vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]],
                                        vec![sym("progn"), vec![sym("set!"), sym("eof"), 1], vec![sym("continue")]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("rc"), 0],
                                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                ],
                                vec![sym("set!"), sym("inpipe"), sym("rc")]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![sym("call"), "rt_acr_sys_splice", sym("pr"), 0, sym("fd"), 0, sym("inpipe"), 3]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("rc"), -11],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tmo_ms"), 0],
                                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                ],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("wr"), sym("i64")], vec![sym("d2"), sym("i64")]],
                                    vec![
                                        sym("call"),
                                        "rt_acr_reactor_wait_op",
                                        sym("fd"),
                                        4,
                                        sym("deadline"),
                                        sym("tmo_ms"),
                                        vec![sym("+"), sym("th"), 1],
                                        vec![sym("+"), sym("sh"), 1]
                                    ],
                                    vec![sym("set!"), sym("deadline"), sym("d2")],
                                    vec![sym("if"), vec![sym("<="), sym("wr"), 0], vec![sym("set!"), sym("ok"), 0]]
                                ],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("rc"), 0],
                            vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                        ],
                        vec![sym("set!"), sym("inpipe"), vec![sym("-"), sym("inpipe"), sym("rc")]],
                        vec![sym("set!"), sym("tot"), vec![sym("+"), sym("tot"), sym("rc")]]
                    ]
                ]
            ],
            vec![sym("sys-void"), sym("close"), sym("pr")],
            vec![sym("sys-void"), sym("close"), sym("pw")],
            vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("ok"), 0], sym("tot"), -1]]
        ]
    ]]]
}

/// Return the staging slab pool: a lock-free array of up to 128 cached 64 KiB mappings (default 4 MiB, set by
/// ALIEN_ACR_URING_SEND_POOL_CAP in bytes, 0 disables) so > 4 KiB io_uring writes and large reads map nothing per call.
// local
fn xa_acr_upb_stg_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_upb_stg_get",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![
                            sym("-"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_upb_stg_cap"]],
                                0
                            ],
                            1
                        ]
                    ],
                    vec![sym("base"), sym("i64"), vec![sym("sym-addr"), "acr_upb_stg_slots"]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let"),
                        vec![vec![sym("sp"), sym("i64"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("i"), 3]]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0], 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("p"), sym("i64"), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0, 0]]],
                                vec![sym("if"), vec![sym("!="), sym("p"), 0], vec![sym("ret"), sym("p")]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 65536, 3, 34, -1, 0]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("xadd"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_upb_stg_miss"]],
                        0,
                        1
                    ],
                    vec![sym("ret"), sym("m")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_stg_put",
            vec![vec![sym("p"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("p"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![
                            sym("-"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_upb_stg_cap"]],
                                0
                            ],
                            1
                        ]
                    ],
                    vec![sym("base"), sym("i64"), vec![sym("sym-addr"), "acr_upb_stg_slots"]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let"),
                        vec![vec![sym("sp"), sym("i64"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("i"), 3]]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0], 0],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("_old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0, 0, sym("p")],
                                vec![sym("if"), sym("ok"), vec![sym("ret")]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("sys-void"), sym("munmap"), sym("p"), 65536]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_stg_drain",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("base"), sym("i64"), vec![sym("sym-addr"), "acr_upb_stg_slots"]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 128],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("p"),
                                sym("i64"),
                                vec![
                                    sym("xchg"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("i"), 3]]],
                                    0,
                                    0
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("p"), 0], vec![sym("sys-void"), sym("munmap"), sym("p"), 65536]]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_stg_cached",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("base"), sym("i64"), vec![sym("sym-addr"), "acr_upb_stg_slots"]],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("c"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 128],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("i"), 3]]],
                                0
                            ],
                            0
                        ],
                        vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ]
    ]
}

/// Return the SEND routines: staged chunk loop, the write hook and the synchronous tail
/// that finishes a write whose ring retired mid-transfer without resending any byte.
// local
fn xa_acr_upb_send_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_upb_send_loop",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("th"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("data"), sym("val")],
                vec![sym("tmo_ms"), sym("i64")],
                vec![sym("stg"), sym("i64")],
                vec![sym("off0"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("slen"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("data")], 2]],
                            8
                        ]
                    ],
                    vec![
                        sym("cap"),
                        sym("i64"),
                        vec![sym("if"), vec![sym(">"), vec![sym("-"), sym("slen"), sym("off0")], 4096], 65536, 4096]
                    ],
                    vec![sym("w"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 208]]],
                    vec![sym("lk"), sym("i64"), sym("sb")],
                    vec![sym("off"), sym("i64"), sym("off0")],
                    vec![sym("deadline"), sym("i64"), -1],
                    vec![sym("first"), sym("i64"), 1]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("off"), sym("slen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("chunk"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym(">"), vec![sym("-"), sym("slen"), sym("off")], sym("cap")],
                                    sym("cap"),
                                    vec![sym("-"), sym("slen"), sym("off")]
                                ]
                            ],
                            vec![sym("sent"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("off"), sym("off0")],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), sym("stg")],
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("data")], 2], 16],
                                        sym("off")
                                    ]
                                ],
                                sym("chunk")
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("sent"), sym("chunk")],
                            vec![
                                sym("let"),
                                vec![vec![sym("rel"), sym("i64"), 0], vec![sym("dl"), sym("i64"), 0]],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("tmo_ms"), 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("first"), 0],
                                        vec![
                                            sym("set!"),
                                            sym("rel"),
                                            vec![
                                                sym("*"),
                                                vec![sym("if"), vec![sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")],
                                                1000000
                                            ]
                                        ],
                                        vec![
                                            sym("let-mv"),
                                            vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                                            vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                                            vec![sym("set!"), sym("deadline"), sym("d2")],
                                            vec![sym("set!"), sym("dl"), sym("w2")]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("first"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("dl"), 0],
                                    vec![sym("ret"), vec![sym("+"), sym("off"), sym("sent")], 1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("lk"), 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("b"), sym("i64"), vec![sym("call"), "rt_acr_upb_begin_mode", sym("fd"), 2]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("b"), 1], 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("if"), vec![sym("!="), sym("b"), 0], vec![sym("call-void"), "rt_spin_unlock", sym("b")]],
                                                vec![sym("ret"), vec![sym("+"), sym("off"), sym("sent")], 2]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("lk"), vec![sym("and"), sym("b"), -2]]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_acr_upb_fill", sym("w"), sym("fd"), sym("th"), 26, sym("rel"), sym("dl")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("w")],
                                    184,
                                    vec![sym("+"), sym("stg"), sym("sent")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("w")],
                                    192,
                                    vec![sym("-"), sym("chunk"), sym("sent")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_acr_upb_park", sym("lk"), sym("w"), 0]]],
                                    vec![sym("set!"), sym("lk"), 0],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("rel"), 0],
                                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144], 0]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("deadline"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("rc"), -1000],
                                        vec![sym("ret"), vec![sym("+"), sym("off"), sym("sent")], 2]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("rc"), 0],
                                        vec![sym("ret"), vec![sym("+"), sym("off"), sym("sent")], 1]
                                    ],
                                    vec![sym("set!"), sym("sent"), vec![sym("+"), sym("sent"), sym("rc")]]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("chunk")]]
                    ]
                ],
                vec![sym("ret"), sym("off"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_send_sync",
            vec![
                vec![sym("th"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("data"), sym("val")],
                vec![sym("off0"), sym("i64")],
                vec![sym("tmo_ms"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("slen"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("data")], 2]],
                            8
                        ]
                    ],
                    vec![sym("off"), sym("i64"), sym("off0")],
                    vec![sym("deadline"), sym("i64"), -1]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("off"), sym("slen")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("p"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("data")], 2], 16],
                                    sym("off")
                                ]
                            ],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sys"),
                                    sym("sendto"),
                                    sym("fd"),
                                    sym("p"),
                                    vec![sym("-"), sym("slen"), sym("off")],
                                    16448,
                                    0,
                                    0
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("rc"), -11],
                            vec![
                                sym("let"),
                                vec![vec![sym("wdl"), sym("i64"), -1]],
                                vec![sym("if"), vec![sym("=="), sym("tmo_ms"), 0], vec![sym("ret"), -1]],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("tmo_ms"), 0],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                                        vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                                        vec![sym("set!"), sym("deadline"), sym("d2")],
                                        vec![sym("set!"), sym("wdl"), sym("w2")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">"), sym("tmo_ms"), 0], vec![sym("<"), sym("wdl"), 0]],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("<="),
                                        vec![
                                            sym("call"),
                                            "rt_acr_reactor_wait_fd_dl",
                                            sym("fd"),
                                            4,
                                            sym("wdl"),
                                            vec![sym("+"), sym("th"), 1]
                                        ],
                                        0
                                    ],
                                    vec![sym("ret"), -1]
                                ],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<="), sym("rc"), 0], vec![sym("ret"), -1]],
                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                vec![sym("ret"), sym("off")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_write_sync",
            vec![
                vec![sym("th"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("data"), sym("val")],
                vec![sym("off0"), sym("i64")],
                vec![sym("tmo_ms"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("if"), vec![sym("=="), sym("off0"), 0], vec![sym("ret"), vec![sym("fix-word"), -8]]],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("total"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_acr_upb_send_sync",
                            sym("th"),
                            sym("fd"),
                            sym("data"),
                            sym("off0"),
                            sym("tmo_ms")
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("total"), 0],
                        vec![sym("fix-word"), vec![sym("shl"), sym("total"), 3]],
                        vec![None]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_write_ops",
            vec![
                vec![sym("th"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("data"), sym("val")],
                vec![sym("tmo_ms"), sym("i64")],
                vec![sym("off0"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("slen"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("data")], 2]],
                            8
                        ]
                    ],
                    vec![
                        sym("big"),
                        sym("i64"),
                        vec![sym("if"), vec![sym(">"), vec![sym("-"), sym("slen"), sym("off0")], 4096], 1, 0]
                    ],
                    vec![sym("sbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]],
                    vec![
                        sym("tslot"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                            vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]
                        ]
                    ],
                    vec![
                        sym("stg"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("big"), 0],
                            vec![sym("call"), "rt_acr_upb_stg_get"],
                            sym("sbuf")
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("stg"), 0],
                    vec![
                        sym("tailcall"),
                        "rt_acr_upb_write_sync",
                        sym("th"),
                        sym("fd"),
                        sym("data"),
                        sym("off0"),
                        sym("tmo_ms")
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("chunk"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym(">"),
                                    vec![sym("-"), sym("slen"), sym("off0")],
                                    vec![sym("if"), vec![sym("!="), sym("big"), 0], 65536, 4096]
                                ],
                                vec![sym("if"), vec![sym("!="), sym("big"), 0], 65536, 4096],
                                vec![sym("-"), sym("slen"), sym("off0")]
                            ]
                        ]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), sym("stg")],
                        vec![
                            sym("i64->ptr"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("data")], 2], 16],
                                sym("off0")
                            ]
                        ],
                        sym("chunk")
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("sbl"), sym("i64"), vec![sym("call"), "rt_acr_upb_begin_mode", sym("fd"), 2]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("sbl"), 1], 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("sbl"), 0],
                                vec![sym("call-void"), "rt_spin_unlock", sym("sbl")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("big"), 0],
                                vec![sym("call-void"), "rt_acr_upb_stg_put", sym("stg")]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_acr_upb_write_sync",
                                sym("th"),
                                sym("fd"),
                                sym("data"),
                                sym("off0"),
                                sym("tmo_ms")
                            ]
                        ]
                    ],
                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 40, 1],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("off"), sym("i64")], vec![sym("status"), sym("i64")]],
                        vec![
                            sym("call"),
                            "rt_acr_upb_send_loop",
                            vec![sym("and"), sym("sbl"), -2],
                            sym("th"),
                            sym("fd"),
                            sym("data"),
                            sym("tmo_ms"),
                            sym("stg"),
                            sym("off0")
                        ],
                        vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 40, -1],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("big"), 0],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("status"), 0],
                                vec![sym("call-void"), "rt_acr_upb_stg_put", sym("stg")],
                                vec![sym("sys-void"), sym("munmap"), sym("stg"), 65536]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("total"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("status"), 0],
                                        sym("off"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("status"), 2],
                                            vec![
                                                sym("call"),
                                                "rt_acr_upb_send_sync",
                                                sym("th"),
                                                sym("fd"),
                                                sym("data"),
                                                sym("off"),
                                                sym("tmo_ms")
                                            ],
                                            -1
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("total"), 0],
                                    vec![sym("fix-word"), vec![sym("shl"), sym("total"), 3]],
                                    vec![None]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_upb_write",
            vec![
                vec![sym("th"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("data"), sym("val")],
                vec![sym("tmo_ms"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("on"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_pbuf_on"]],
                            0
                        ]
                    ],
                    vec![
                        sym("slen"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("data")], 2]],
                            8
                        ]
                    ],
                    vec![
                        sym("tslot"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                            vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("on"), 0],
                        vec![sym("=="), sym("tmo_ms"), 0],
                        vec![sym("=="), sym("slen"), 0],
                        vec![sym(">"), sym("slen"), 1048576],
                        vec![sym("u>="), sym("fd"), 65536],
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 24], 1]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), -8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">="), sym("slen"), 16384],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_p3_ok"]],
                                    0
                                ],
                                4
                            ],
                            0
                        ]
                    ],
                    vec![sym("tailcall"), "rt_acr_zc_write", sym("th"), sym("fd"), sym("data"), sym("tmo_ms")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym(">"), sym("slen"), 65536],
                        vec![sym("!="), vec![sym("and"), sym("on"), 65536], 0],
                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 40], 0]
                    ],
                    vec![sym("tailcall"), "rt_acr_upb_write_ops", sym("th"), sym("fd"), sym("data"), sym("tmo_ms"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sys"),
                                sym("sendto"),
                                sym("fd"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("data")], 2], 16],
                                sym("slen"),
                                16448,
                                0,
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("rc"), -11], vec![sym("=="), sym("rc"), -4]],
                        vec![sym("tailcall"), "rt_acr_upb_write_ops", sym("th"), sym("fd"), sym("data"), sym("tmo_ms"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym(">"), sym("rc"), 0], vec![sym("<"), sym("rc"), sym("slen")]],
                        vec![
                            sym("tailcall"),
                            "rt_acr_upb_write_ops",
                            sym("th"),
                            sym("fd"),
                            sym("data"),
                            sym("tmo_ms"),
                            sym("rc")
                        ]
                    ],
                    vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("rc"), 0],
                            vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]],
                            vec![None]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit ring-owned SEND_ZC slab accounting. The first 32 bytes are reactor-only metadata.
// local
fn xa_acr_upb_zc_cqe_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_zc_publish",
            vec![vec![sym("r"), sym("i64")], vec![sym("id"), sym("i64")], vec![sym("w"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("p"),
                        sym("i64"),
                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 184], 32]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("p")],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4240]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8, sym("id")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 16, 1],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 24, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4240, sym("p")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    4248,
                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4248], 1]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 200, 1],
                vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 48, 1],
                vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 51, 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_zc_cqe",
            vec![
                vec![sym("r"), sym("i64")],
                vec![sym("id"), sym("i64")],
                vec![sym("res"), sym("i64")],
                vec![sym("flags"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("link"), sym("i64"), vec![sym("+"), sym("r"), 4240]],
                    vec![sym("rc"), sym("i64"), sym("res")]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("link")], 0], 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("link")], 0]],
                            vec![sym("refs"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 16]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8], sym("id")],
                            vec![sym("progn"), vec![sym("set!"), sym("link"), sym("p")], vec![sym("continue")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("flags"), 8], 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4304], 0],
                                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4320], 2]
                                    ],
                                    vec![sym("ret"), sym("res")]
                                ],
                                vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 49, 1],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("res"), 2147483648], 0],
                                    vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 50, 1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4304], 0],
                                    vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 55, 1]
                                ],
                                vec![sym("set!"), sym("refs"), vec![sym("or"), vec![sym("and"), sym("refs"), 1], 4]]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4304], 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("flags"), 2], 0],
                                            vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 56, 1]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("=="), sym("res"), -125],
                                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 24], 1]
                                            ],
                                            vec![sym("set!"), sym("rc"), -1000]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), vec![sym("and"), sym("flags"), 2], 0],
                                        vec![sym("=="), vec![sym("and"), sym("refs"), 4], 0]
                                    ],
                                    vec![sym("set!"), sym("refs"), 2],
                                    vec![sym("set!"), sym("refs"), 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("refs"), 3], 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 16, sym("refs")],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("link")],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("r")],
                                    4248,
                                    vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4248], 1]
                                ],
                                vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 51, -1],
                                vec![sym("call-void"), "rt_acr_upb_stg_put", sym("p")]
                            ]
                        ],
                        vec![sym("ret"), sym("rc")]
                    ]
                ],
                vec![sym("ret"), sym("rc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_zc_owned_p",
            vec![vec![sym("r"), sym("i64")], vec![sym("id"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4240]]],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("p"), 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8], sym("id")],
                        vec![
                            sym("ret"),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 16], 1]
                        ]
                    ],
                    vec![sym("set!"), sym("p"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_zc_abandon",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4248]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("n"), 0],
                    vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 52, sym("n")]
                ]
            ]
        ]
    ]
}

/// Emit the TCP write path that stages a different slab for each SEND_ZC attempt.
// local
fn xa_acr_upb_zc_write_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_zc_write",
            vec![
                vec![sym("th"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("data"), sym("val")],
                vec![sym("tmo"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("total"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("data")], 2]],
                            8
                        ]
                    ],
                    vec![sym("off"), sym("i64"), 0],
                    vec![sym("deadline"), sym("i64"), -1],
                    vec![sym("dl"), sym("i64"), 0],
                    vec![sym("result"), sym("i64"), -1],
                    vec![sym("w"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 208]]],
                    vec![
                        sym("tslot"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                            vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]
                        ]
                    ]
                ],
                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 40, 1],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("off"), sym("total")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("tmo"), 0],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("next"), sym("i64")], vec![sym("wdl"), sym("i64")]],
                            vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo")],
                            vec![sym("set!"), sym("deadline"), sym("next")],
                            vec![sym("set!"), sym("dl"), sym("wdl")]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("dl"), 0], vec![sym("break")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("n"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym(">"), vec![sym("-"), sym("total"), sym("off")], 65504],
                                    65504,
                                    vec![sym("-"), sym("total"), sym("off")]
                                ]
                            ],
                            vec![
                                sym("p"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("<"), sym("n"), 16384], 0, vec![sym("call"), "rt_acr_upb_stg_get"]]
                            ],
                            vec![sym("rc"), sym("i64"), -1000]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("p"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 32]],
                                    vec![
                                        sym("i64->ptr"),
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("data")], 2], 16],
                                            sym("off")
                                        ]
                                    ],
                                    sym("n")
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("sb"), sym("i64"), vec![sym("call"), "rt_acr_upb_begin_mode", sym("fd"), 2]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("sb"), 0],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), vec![sym("and"), sym("sb"), 1], 0],
                                                vec![sym("<"), vec![sym("call"), "rt_acr_zc_pressure", vec![sym("and"), sym("sb"), -2]], 128]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("call-void"), "rt_acr_upb_fill", sym("w"), sym("fd"), sym("th"), 47, 0, sym("dl")],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 184, vec![sym("+"), sym("p"), 32]],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 192, sym("n")],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 200, 0],
                                                vec![
                                                    sym("set!"),
                                                    sym("rc"),
                                                    vec![sym("call"), "rt_acr_upb_park", vec![sym("and"), sym("sb"), -2], sym("w"), 3]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 200], 0],
                                                    vec![sym("set!"), sym("p"), 0]
                                                ]
                                            ],
                                            vec![sym("call-void"), "rt_spin_unlock", vec![sym("and"), sym("sb"), -2]]
                                        ]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_acr_upb_stg_put", sym("p")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("rc"), -1000],
                                vec![sym("=="), sym("rc"), -11],
                                vec![sym("=="), sym("rc"), -12],
                                vec![sym("=="), sym("rc"), -22],
                                vec![sym("=="), sym("rc"), -95],
                                vec![sym("=="), sym("rc"), -105]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("result"),
                                    vec![sym("call"), "rt_acr_zc_sync", sym("th"), sym("fd"), sym("data"), sym("off"), sym("deadline")]
                                ],
                                vec![sym("break")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("rc"), 0], vec![sym(">"), sym("rc"), sym("n")]],
                            vec![sym("break")]
                        ],
                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 40, -1],
                vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("off"), sym("total")],
                    vec![sym("set!"), sym("result"), sym("off")]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("result"), 0],
                        vec![sym("fix-word"), vec![sym("shl"), sym("result"), 3]],
                        vec![None]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_zc_pressure",
            vec![vec![sym("sb"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]]],
                vec![
                    sym("ret"),
                    vec![
                        sym("+"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4248],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 368]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_zc_sync",
            vec![
                vec![sym("th"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("data"), sym("val")],
                vec![sym("off"), sym("i64")],
                vec![sym("deadline"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("<"), sym("deadline"), 0],
                vec![sym("tailcall"), "rt_acr_upb_send_sync", sym("th"), sym("fd"), sym("data"), sym("off"), -1]
            ],
            vec![
                sym("let"),
                vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("deadline")]],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("tailcall"),
                    "rt_acr_upb_send_sync",
                    sym("th"),
                    sym("fd"),
                    sym("data"),
                    sym("off"),
                    vec![sym("sdiv"), vec![sym("+"), vec![sym("-"), sym("deadline"), sym("now")], 999999], 1000000]
                ]
            ]
        ]
    ]
}

/// Emit UDP socket records and cancellation transitions under the shard lock.
// local
fn xa_acr_upb_udp_state_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_udp_state",
            vec![vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("idx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4272]]],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("idx"), 0], vec![sym("u>="), sym("fd"), 65536]],
                        0,
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("idx"), vec![sym("shl"), sym("fd"), 3]]],
                            0
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_new",
            vec![vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")], vec![sym("th"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("u>="), sym("fd"), 65536], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![vec![sym("idx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4272]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("idx"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("idx"), vec![sym("sys"), sym("mmap"), 0, 524288, 3, 34, -1, 0]],
                        vec![sym("if"), vec![sym("<="), sym("idx"), 0], vec![sym("ret"), 0]],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4272, sym("idx")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("a"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 4460544, 3, 34, -1, 0]],
                        vec![sym("first"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4256]]
                    ],
                    vec![sym("if"), vec![sym("<="), sym("a"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("m"), 0],
                            vec![sym("progn"), vec![sym("call-void"), "rt_acr_udp_free_fifo", sym("a")], vec![sym("ret"), 0]]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("m")],
                            8,
                            vec![sym("trunc"), sym("i32"), 28]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 64, sym("m")]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 0, sym("first")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("first"), 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("first")], 8, sym("a")]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 16, sym("fd")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 56, sym("th")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4256, sym("a")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("idx"), vec![sym("shl"), sym("fd"), 3]]],
                        0,
                        sym("a")
                    ],
                    vec![sym("ret"), sym("a")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_unlink",
            vec![vec![sym("r"), sym("i64")], vec![sym("a"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("next"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 0]],
                    vec![sym("prev"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("prev"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4256, sym("next")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 0, sym("next")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("next"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 8, sym("prev")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_drop",
            vec![vec![sym("r"), sym("i64")], vec![sym("a"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_acr_udp_unlink", sym("r"), sym("a")],
            vec![sym("call-void"), "rt_acr_udp_release_msg", sym("a")],
            vec![sym("call-void"), "rt_acr_udp_free_fifo", sym("a")]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_free_fifo",
            vec![vec![sym("a"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("sys-void"), sym("munmap"), sym("a"), 4460544]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_release_msg",
            vec![vec![sym("a"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32], 1],
                    0
                ],
                vec![
                    sym("sys-void"),
                    sym("munmap"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 64],
                    4096
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_cancel",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("a"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("id"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24]],
                    vec![sym("f"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("id"), 0], vec![sym("!="), vec![sym("and"), sym("f"), 2], 0]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("f"), 1], 0],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24, 0],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("id")], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")], vec![sym("ret"), 2]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32, vec![sym("or"), sym("f"), 2]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    208,
                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 208], 1]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                    vec![sym("ret"), 1]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    248,
                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 248], 1]
                ],
                vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_forget",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("a"), sym("i64"), vec![sym("call"), "rt_acr_udp_state", sym("r"), sym("fd")]]],
                vec![sym("if"), vec![sym("=="), sym("a"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![
                        sym("i64->ptr"),
                        vec![
                            sym("+"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4272],
                            vec![sym("shl"), sym("fd"), 3]
                        ]
                    ],
                    0,
                    0
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("a")],
                    32,
                    vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32], 4]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("q"), sym("i64"), vec![sym("call"), "rt_acr_udp_cancel", sym("sb"), sym("r"), sym("a")]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24], 0],
                        vec![sym("call-void"), "rt_acr_udp_drop", sym("r"), sym("a")]
                    ],
                    vec![sym("ret"), sym("q")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_wait_cancelled",
            vec![vec![sym("sb"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]]],
                vec![sym("if"), vec![sym("=="), sym("r"), 0], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![vec![sym("a"), sym("i64"), vec![sym("call"), "rt_acr_udp_state", sym("r"), sym("fd")]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("a"), 0],
                            vec![sym("=="), vec![sym("call"), "rt_acr_upb_accept_has_waiter", sym("fd"), 8], 0]
                        ],
                        vec![sym("call"), "rt_acr_udp_cancel", sym("sb"), sym("r"), sym("a")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_stage",
            vec![vec![sym("r"), sym("i64")], vec![sym("id"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fd"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("id"), 131071], 1]],
                    vec![sym("a"), sym("i64"), vec![sym("call"), "rt_acr_udp_state", sym("r"), sym("fd")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("a"), 0],
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24], sym("id")]
                    ],
                    vec![sym("ret"), 1]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("call"), "rt_acr_udp_ring_setup", sym("r")], 0],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32, 8],
                        vec![
                            sym("ret"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_acr_uring_put_locked", sym("r"), 0, -1, 0, sym("id")], 0],
                                0,
                                1
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("call"),
                            "rt_acr_udp_sqe",
                            sym("r"),
                            sym("fd"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 64],
                            sym("id")
                        ],
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32, 1],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    4264,
                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4264], 1]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    192,
                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 192], 1]
                ],
                vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 43, 1],
                vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 46, 1],
                vec![sym("ret"), 1]
            ]
        ]
    ]
}

/// Emit UDP completion handlers that validate bounds and preserve whole datagrams in FIFO order.
// local
fn xa_acr_upb_udp_cqe_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_udp_stash",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("r"), sym("i64")],
                vec![sym("a"), sym("i64")],
                vec![sym("src"), sym("ptr")],
                vec![sym("res"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("res"), 44], vec![sym(">"), sym("res"), 69632]],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("name"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("src"), 0]]
                    ],
                    vec![
                        sym("control"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("src"), 4]]
                    ],
                    vec![
                        sym("payload"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("src"), 8]]
                    ],
                    vec![
                        sym("flags"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("src"), 12]]
                    ],
                    vec![
                        sym("family"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("src"), 16]]
                    ],
                    vec![sym("tail"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("and"),
                            vec![
                                sym("not"),
                                vec![sym("and"), vec![sym("=="), sym("name"), 16], vec![sym("=="), sym("family"), 2]]
                            ],
                            vec![
                                sym("not"),
                                vec![sym("and"), vec![sym("=="), sym("name"), 28], vec![sym("=="), sym("family"), 10]]
                            ]
                        ],
                        vec![sym("!="), sym("control"), 0],
                        vec![sym("!="), vec![sym("and"), sym("flags"), 40], 0],
                        vec![sym(">"), sym("payload"), vec![sym("-"), sym("res"), 44]]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("call-void"), "rt_acr_udp_mark", sym("sb"), sym("r"), sym("a")],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 80]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("w"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 176]]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("n"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 192]],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("call-void"),
                                        "rt_acr_udp_copy_msg",
                                        sym("src"),
                                        vec![
                                            sym("i64->ptr"),
                                            vec![
                                                sym("+"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 184],
                                                vec![sym("shl"), sym("n"), 6]
                                            ]
                                        ],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 168]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 176, vec![sym("+"), sym("n"), 1]],
                                    vec![sym("ret"), 1]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym(">="),
                        vec![sym("-"), sym("tail"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40]],
                        64
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("off"), sym("i64"), vec![sym("*"), vec![sym("and"), sym("tail"), 63], 69632]],
                        vec![sym("bytes"), sym("i64"), vec![sym("+"), 44, sym("payload")]],
                        vec![sym("hi"), sym("i64"), vec![sym("+"), sym("off"), sym("bytes")]]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("a"), 4096], sym("off")]],
                        sym("src"),
                        sym("bytes")
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("hi"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 88]],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 88, sym("hi")]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48, vec![sym("+"), sym("tail"), 1]],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_cqe_record",
            vec![vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")], vec![sym("id"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("a"), sym("i64"), vec![sym("call"), "rt_acr_udp_state", sym("r"), sym("fd")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("a"), 0],
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24], sym("id")]
                    ],
                    vec![sym("ret"), sym("a")]
                ],
                vec![sym("set!"), sym("a"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4256]],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("a"), 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24], sym("id")],
                        vec![sym("ret"), sym("a")]
                    ],
                    vec![sym("set!"), sym("a"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 0]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_mark",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("a"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 72], 0],
                vec![sym("ret")]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("a")],
                72,
                vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4328], 1]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4328, sym("a")],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40],
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48]
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let-mv"),
                vec![vec![sym("first"), sym("i64")], vec![sym("noff"), sym("i64")]],
                vec![
                    sym("call"),
                    "rt_acr_reactor_fd_iter",
                    vec![sym("+"), sym("sb"), 24],
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 16]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), sym("first")]],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("w"), 0],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 8],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 80, sym("w")],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("w"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("noff")]], 0]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_flush",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("wake0"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4328]],
                    vec![sym("wake"), sym("i64"), sym("wake0")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4328, 0],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("a"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("next"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 72], -2]
                            ],
                            vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 80]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 72, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 80, 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("w"), 0],
                                vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 176], 0]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_reactor_unlink_locked", vec![sym("+"), sym("sb"), 24], sym("w")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, 1],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                vec![sym("set!"), sym("wake"), sym("w")]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("queued"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">"), sym("queued"), 0],
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4304], 0],
                                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("a")],
                                        32,
                                        vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32], 16]
                                    ],
                                    vec![sym("call"), "rt_acr_udp_cancel", sym("sb"), sym("r"), sym("a")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym(">"), sym("queued"), 0],
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24], 0]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("wake"),
                                    vec![
                                        sym("call"),
                                        "rt_acr_udp_wake",
                                        sym("sb"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 16],
                                        sym("wake")
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("a"), sym("next")]
                    ]
                ],
                vec![sym("ret"), sym("wake")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_wake",
            vec![vec![sym("sb"), sym("i64")], vec![sym("fd"), sym("i64")], vec![sym("wake0"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("first"), sym("i64")], vec![sym("noff"), sym("i64")]],
                vec![sym("call"), "rt_acr_reactor_fd_iter", vec![sym("+"), sym("sb"), 24], sym("fd")],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), sym("first")], vec![sym("wake"), sym("i64"), sym("wake0")]],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("w"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("next"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("noff")]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 8],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_acr_reactor_unlink_locked", vec![sym("+"), sym("sb"), 24], sym("w")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, 1],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                    vec![sym("set!"), sym("wake"), sym("w")]
                                ]
                            ],
                            vec![sym("set!"), sym("w"), sym("next")]
                        ]
                    ],
                    vec![sym("ret"), sym("wake")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_cqe",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("r"), sym("i64")],
                vec![sym("id"), sym("i64")],
                vec![sym("res"), sym("i64")],
                vec![sym("flags"), sym("i64")],
                vec![sym("wake"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fd"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("id"), 131071], 1]],
                    vec![
                        sym("a"),
                        sym("i64"),
                        vec![sym("call"), "rt_acr_udp_cqe_record", sym("r"), sym("fd"), sym("id")]
                    ],
                    vec![
                        sym("f"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("a"), 0],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32]
                        ]
                    ],
                    vec![sym("bid"), sym("i64"), vec![sym("shr"), sym("flags"), 16]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), vec![sym("and"), sym("flags"), 1], 0],
                        vec![sym("u<"), sym("bid"), 256],
                        vec![sym("!="), sym("res"), -105]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 47, 1],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("a"), 0], vec![sym("=="), vec![sym("and"), sym("f"), 4], 0]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("src"),
                                        sym("ptr"),
                                        vec![
                                            sym("i64->ptr"),
                                            vec![
                                                sym("+"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4288],
                                                vec![sym("*"), sym("bid"), 69632]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("taken"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_acr_udp_stash", sym("sb"), sym("r"), sym("a"), sym("src"), sym("res")]
                                    ]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_acr_p3_stat",
                                    sym("r"),
                                    vec![sym("if"), vec![sym("=="), sym("taken"), 0], 45, 44],
                                    1
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_udp_recycle", sym("r"), sym("bid")],
                        vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 47, -1]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("a"), 0], vec![sym("ret"), sym("wake")]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("flags"), 2], 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("r")],
                        200,
                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 200], 1]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("flags"), 2], 0],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24, 0],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("f"), 1], 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("r")],
                                    4264,
                                    vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4264], 1]
                                ],
                                vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 46, -1]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("a")],
                            32,
                            vec![
                                sym("or"),
                                vec![sym("and"), sym("f"), 28],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("<"), sym("res"), 0],
                                        vec![sym("!="), sym("res"), -105],
                                        vec![sym("!="), sym("res"), -125]
                                    ],
                                    8,
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("f"), 4], 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4304], 0],
                                    vec![sym("call-void"), "rt_acr_udp_drop", sym("r"), sym("a")]
                                ],
                                vec![sym("ret"), sym("wake")]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_udp_mark", sym("sb"), sym("r"), sym("a")]
                    ]
                ],
                vec![sym("ret"), sym("wake")]
            ]
        ]
    ]
}

/// Emit the UDP FIFO transfer to a live handle and safe stalled-owner fallback.
// local
fn xa_acr_upb_udp_spill_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_udp_spill_all",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4256]]],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("a"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("next"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 0]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("=="),
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32], 4],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("th"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 56]],
                                    vec![sym("lk"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("th")]]
                                ],
                                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("ep"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_slot_locked", sym("th")]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("ep"), 0],
                                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 24], 2]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_acr_udp_unlink", sym("r"), sym("a")],
                                            vec![sym("call-void"), "rt_acr_udp_release_msg", sym("a")],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 64, 0],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![
                                                    sym("i64->ptr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4272],
                                                        vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 16], 3]
                                                    ]
                                                ],
                                                0,
                                                0
                                            ],
                                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32, sym("a")],
                                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 16, 1]
                                        ]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
                            ]
                        ],
                        vec![sym("set!"), sym("a"), sym("next")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_peer_p",
            vec![vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("a"), sym("i64"), vec![sym("call"), "rt_acr_udp_state", sym("r"), sym("fd")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("a"), 0],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32], 1],
                            0
                        ],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40],
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("w"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]],
                                0
                            ]
                        ],
                        vec![sym("n"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("w"), 0],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 8],
                            vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                        ],
                        vec![sym("if"), vec![sym(">"), sym("n"), 1], vec![sym("ret"), 0]],
                        vec![sym("set!"), sym("w"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120]]
                    ],
                    vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("n"), 1], 1, 0]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_peer_fallback",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("r"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("th"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ep"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                            vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]
                        ]
                    ]
                ],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 16, 1],
                vec![sym("call"), "rt_acr_udp_forget", sym("sb"), sym("r"), sym("fd")]
            ]
        ]
    ]
}

/// Return every completion I/O Alien-S v2 form, appended to the reactor's form list.
pub fn xa_acr_upb_routines() -> Val {
    xa_acr_reactor_concat(
        vec![
            xa_acr_upb_data_forms(),
            xa_acr_upb_ring_routines(),
            xa_acr_upb_accept_probe_routines(),
            xa_acr_upb_accept_table_routines(),
            xa_acr_upb_accept_cqe_routines(),
            xa_acr_upb_accept_actor_routines(),
            xa_acr_upb_accept_close_routines(),
            xa_acr_upb_stash_routines(),
            xa_acr_upb_cqe_routines(),
            xa_acr_upb_cancel_routines(),
            xa_acr_upb_begin_routines(),
            xa_acr_upb_op_routines(),
            xa_acr_upb_read_routines(),
            xa_acr_upb_spill_routines(),
            xa_acr_upb_splice_routines(),
            xa_acr_upb_stg_routines(),
            xa_acr_upb_send_routines(),
            xa_acr_upb_zc_cqe_routines(),
            xa_acr_upb_zc_write_routines(),
            xa_acr_upb_udp_state_routines(),
            xa_acr_upb_udp_cqe_routines(),
            xa_acr_upb_udp_spill_routines()
        ]
    )
}

/// Return the exact signature allowlist for every routine in xa-acr-upb-routines.
pub fn xa_acr_upb_expected_sigs() -> Val {
    vec![
        vec!["rt_acr_upb_choose", None, vec!["i64"]],
        vec!["rt_acr_upb_setup", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_uring_dispose", vec!["i64"], None],
        vec!["rt_acr_upb_recycle_locked", vec!["i64", "i64"], None],
        vec!["rt_acr_upb_ent", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_pinned", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_probe", None, vec!["i64"]],
        vec!["rt_acr_upb_accept_probe_connect", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_probe_drain", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_state", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_new_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_pop_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_push_locked", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_upb_accept_detach_locked", vec!["i64", "i64"], None],
        vec!["rt_acr_upb_accept_clear_locked", vec!["i64", "i64"], None],
        vec!["rt_acr_upb_accept_drop_locked", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_upb_accept_release", vec!["i64"], None],
        vec!["rt_acr_upb_accept_arm_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_sqe_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_disarm_locked", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_upb_accept_has_waiter", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_idle_locked", vec!["i64", "i64"], None],
        vec![
            "rt_acr_upb_accept_deliver_locked",
            vec!["i64", "i64", "i64", "i64", "i64"],
            vec!["i64", "i64"]
        ],
        vec!["rt_acr_upb_accept_offer_locked", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_cqe_locked", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_stat_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_kind", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_ring_locked", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_resume_locked", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_upb_accept_wait_locked", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_result", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_saved", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_close", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_await", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_retire_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_save_locked", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_upb_accept_retire_cancel_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_accept_drain_locked", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_sqe_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_put_sqe", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_put_zc_sqe", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_push_locked", vec!["i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_upb_take_locked", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_forget_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_dirty_mark_locked", vec!["i64", "i64"], None],
        vec!["rt_acr_upb_ms_cqe_locked", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_deliver_locked", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_flush_dirty_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_find_locked", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_cqe_locked", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_cancel_locked", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_upb_retire_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_test_stat", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_upb_begin", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_upb_begin_mode", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_park", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_park_wk", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_token_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_stream_p", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_upb_fill", vec!["i64", "i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_upb_unlock_wake", vec!["i64", "i64"], None],
        vec!["rt_acr_upb_recv_locked", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_ring_read", vec!["i64", "i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_read_result", vec!["i64", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_upb_read_staged", vec!["i64", "i64", "i64", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_upb_read_large", vec!["i64", "i64", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_upb_read", vec!["i64", "i64", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_upb_spill_all_locked", vec!["i64"], None],
        vec!["rt_acr_upb_spill_put_locked", vec!["i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_upb_spill_take", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_spill_drop", vec!["i64"], None],
        vec!["rt_acr_upb_relay", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_detach_read", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_splice_pre", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64", "i64"]],
        vec!["rt_acr_tcp_splice_impl", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_splice_pipe", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_stg_get", None, vec!["i64"]],
        vec!["rt_acr_upb_stg_put", vec!["i64"], None],
        vec!["rt_acr_upb_stg_drain", None, None],
        vec!["rt_acr_upb_stg_cached", None, vec!["i64"]],
        vec![
            "rt_acr_upb_send_loop",
            vec!["i64", "i64", "i64", "val", "i64", "i64", "i64"],
            vec!["i64", "i64"]
        ],
        vec!["rt_acr_upb_send_sync", vec!["i64", "i64", "val", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_upb_write_sync", vec!["i64", "i64", "val", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_upb_write_ops", vec!["i64", "i64", "val", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_upb_write", vec!["i64", "i64", "val", "i64"], vec!["val"]],
        vec!["rt_acr_zc_publish", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_zc_cqe", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_zc_owned_p", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_zc_abandon", vec!["i64"], None],
        vec!["rt_acr_zc_write", vec!["i64", "i64", "val", "i64"], vec!["val"]],
        vec!["rt_acr_zc_pressure", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_zc_sync", vec!["i64", "i64", "val", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_state", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_new", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_unlink", vec!["i64", "i64"], None],
        vec!["rt_acr_udp_drop", vec!["i64", "i64"], None],
        vec!["rt_acr_udp_free_fifo", vec!["i64"], None],
        vec!["rt_acr_udp_release_msg", vec!["i64"], None],
        vec!["rt_acr_udp_cancel", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_forget", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_wait_cancelled", vec!["i64", "i64"], None],
        vec!["rt_acr_udp_stage", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_stash", vec!["i64", "i64", "i64", "ptr", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_mark", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_udp_flush", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_cqe_record", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_wake", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_cqe", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_spill_all", vec!["i64"], None],
        vec!["rt_acr_udp_peer_p", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_udp_peer_fallback", vec!["i64", "i64", "i64", "i64"], None]
    ]
}

/// Prepend n zero quads to the reversed data IR acc (the staging slab pool slots).
// local
fn xa_acr_upb_zero_quads(acc: Val, n: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_acr_upb_zero_quads(xa_asm(acc, quad_data(0)), al_wrap((n - 1)))
    }
}

/// Return the trailing uring-only .data IR: the issuer-rejection counter, the requested buffer count, and the
/// staging slab pool (slot count + 1, map count, 128 slots). Emitters place it after all other data so no epoll
/// offset moves.
pub fn xa_acr_upb_uring_data_ir() -> Val {
    reverse(
        xa_acr_upb_zero_quads(xa_asm(
            None,
            label("acr_uring_eexist"),
            quad_data(0),
            label("acr_uring_pbuf_on"),
            quad_data(0),
            label("acr_uring_batch_on"),
            quad_data(0),
            label("acr_uring_accept_ok"),
            quad_data(0),
            label("acr_upb_stg_cap"),
            quad_data(0),
            label("acr_upb_stg_miss"),
            quad_data(0),
            label("acr_uring_p3_ok"),
            quad_data(0),
            label("acr_uring_p3_stats"),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            label("acr_upb_stg_slots")
        ), 128)
    )
}

