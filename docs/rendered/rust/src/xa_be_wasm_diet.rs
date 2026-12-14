// [Alien pure view (rust) | 122 fns, 0 structs | 0 effectful]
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Compact Wasm32 no-op Linux/multicore GC hook overrides, tight MCU old-gen sizing, and 2-gen weak-symbol sweeper.
/// Preserves the portable 2-generation GC so peak linear memory, large-live-heap churn, and `alien_wasm_gc_stress` match.
// local
fn xa_be_wasm_diet_gc_hooks(uses_syms: Val, rt_set: Val, compact_p: Val) -> Val {
    let h0 = vec![
        if al_truthy(&(uses_syms)) {
            vec![
                sym("routine"),
                "rt_w1s_gc_sweep_syms_2gen",
                vec![
                    vec![sym("tc"), sym("i64")],
                    vec![sym("ns"), sym("i64")],
                    vec![sym("ne"), sym("i64")],
                    vec![sym("os"), sym("i64")],
                    vec![sym("oe"), sym("i64")],
                    vec![sym("is_maj"), sym("i64")]
                ],
                sym("->"),
                None,
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![vec![sym("dirty"), sym("i64"), vec![sym("tc-load"), sym("weak-sym-dirty")]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("is_maj"), 0],
                        vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("dirty"), 1], 0], vec![sym("ret")]],
                        vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("dirty"), 3], 0], vec![sym("ret")]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("bkts"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("bkts"), 0], vec![sym("ret")]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("nsz"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("ns"), 0], vec![sym("u>"), sym("ne"), sym("ns")]],
                                        vec![sym("-"), sym("ne"), sym("ns")],
                                        0
                                    ]
                                ],
                                vec![
                                    sym("osz"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("is_maj"), 0],
                                            vec![sym("!="), sym("os"), 0],
                                            vec![sym("u>"), sym("oe"), sym("os")]
                                        ],
                                        vec![sym("-"), sym("oe"), sym("os")],
                                        0
                                    ]
                                ],
                                vec![sym("bp"), sym("i64"), sym("bkts")],
                                vec![sym("bend"), sym("i64"), vec![sym("+"), sym("bkts"), 131072]],
                                vec![sym("any_surv"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("u<"), sym("bp"), sym("bend")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp")], 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("cur"), 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("pa"), sym("i64"), sym("bp")]],
                                            vec![
                                                sym("while"),
                                                vec![sym("!="), sym("cur"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("u<"), vec![sym("-"), sym("cur"), sym("ns")], sym("nsz")],
                                                            vec![sym("u<"), vec![sym("-"), sym("cur"), sym("os")], sym("osz")]
                                                        ],
                                                        vec![
                                                            sym("let"),
                                                            vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0],
                                                                vec![
                                                                    sym("let"),
                                                                    vec![vec![sym("mv"), sym("i64"), vec![sym("-"), sym("hdr"), 1]]],
                                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pa")], 0, sym("mv")],
                                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mv")], 24, sym("nxt")],
                                                                    vec![sym("set!"), sym("pa"), vec![sym("+"), sym("mv"), 24]],
                                                                    vec![sym("set!"), sym("any_surv"), 1]
                                                                ],
                                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pa")], 0, sym("nxt")]
                                                            ]
                                                        ],
                                                        vec![sym("set!"), sym("pa"), vec![sym("+"), sym("cur"), 24]]
                                                    ],
                                                    vec![sym("set!"), sym("cur"), sym("nxt")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("bp"), vec![sym("+"), sym("bp"), 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("is_maj"), 0],
                                vec![
                                    sym("tc-store"),
                                    sym("weak-sym-dirty"),
                                    vec![sym("if"), vec![sym("!="), sym("any_surv"), 0], 2, 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("tc-load"), sym("old-start")], 0],
                                    vec![
                                        sym("tc-store"),
                                        sym("weak-sym-dirty"),
                                        vec![sym("if"), vec![sym("!="), sym("any_surv"), 0], 1, 0]
                                    ],
                                    vec![
                                        sym("tc-store"),
                                        sym("weak-sym-dirty"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("!="), sym("any_surv"), 0],
                                                vec![sym("!="), vec![sym("and"), sym("dirty"), 2], 0]
                                            ],
                                            2,
                                            0
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        } else {
            vec![
                sym("routine"),
                "rt_w1s_gc_sweep_syms_2gen",
                vec![
                    vec![sym("tc"), sym("i64")],
                    vec![sym("ns"), sym("i64")],
                    vec![sym("ne"), sym("i64")],
                    vec![sym("os"), sym("i64")],
                    vec![sym("oe"), sym("i64")],
                    vec![sym("is_maj"), sym("i64")]
                ],
                sym("->"),
                None,
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret")]
            ]
        },
        vec![
            sym("routine"),
            "rt_w1s_fut_weak_sweep",
            vec![
                vec![sym("tc"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("ne"), sym("i64")],
                vec![sym("os"), sym("i64")],
                vec![sym("oe"), sym("i64")],
                vec![sym("is_maj"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_sbin_sweep",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_slab_pool_op",
            vec![vec![sym("op"), sym("i64")], vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1s_slab_drop_tc",
            vec![vec![sym("tc"), sym("i64")], vec![sym("m"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_worker_slab_alloc",
            vec![vec![sym("totb"), sym("i64")], vec![sym("sub"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1s_sbin_mark",
            vec![vec![sym("m"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_sbin_mark_in",
            vec![vec![sym("tab"), sym("i64")], vec![sym("m"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_ring_ok",
            vec![vec![sym("ns"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1s_pfree_large_alloc",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_alloc", sym("sz")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_ring_leave",
            vec![vec![sym("os"), sym("i64")], vec![sym("oe"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_ring_cap",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1s_thp_hint",
            vec![vec![sym("base"), sym("i64")], vec![sym("sz"), sym("i64")], vec![sym("skip"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_thp_hint_heap",
            vec![vec![sym("base"), sym("i64")], vec![sym("sz"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_env_old_va_cap",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -1]
        ],
        vec![
            sym("routine"),
            "rt_w1s_max_heap_cap_tc",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1s_max_heap_cap",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_soft0",
            vec![vec![sym("nsz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), sym("nsz")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_soft_end",
            vec![vec![sym("ns"), sym("i64")], vec![sym("ne"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), sym("ne")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_next_end",
            vec![vec![sym("ns"), sym("i64")], vec![sym("ne"), sym("i64")], vec![sym("surv"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), sym("ne")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_lift",
            vec![vec![sym("need"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_unsoft",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), vec![sym("hl-get")]]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_grow_pf",
            vec![vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_unmap",
            vec![vec![sym("ns"), sym("i64")], vec![sym("ne"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("!="), sym("ns"), 0], vec![sym("u>"), sym("ne"), sym("ns")]],
                vec![sym("sys-void"), sym("munmap"), sym("ns"), vec![sym("-"), sym("ne"), sym("ns")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_old_soft_oe",
            vec![
                vec![sym("tc"), sym("i64")],
                vec![sym("os"), sym("i64")],
                vec![sym("oe"), sym("i64")],
                vec![sym("ob"), sym("i64")],
                vec![sym("sz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), sym("oe")]
        ],
        if al_truthy(&(compact_p)) {
            vec![
                sym("routine"),
                "rt_w1s_old_init_sz",
                vec![vec![sym("sz"), sym("i64")], vec![sym("nsz"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("need_sz"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("sz"), 4095], -4096]],
                        vec![sym("b0"), sym("i64"), vec![sym("shl"), sym("nsz"), 1]],
                        vec![
                            sym("base_sz"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u>"), sym("b0"), 131072], sym("b0"), 131072]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("if"), vec![sym("u<"), sym("base_sz"), sym("need_sz")], sym("need_sz"), sym("base_sz")]
                    ]
                ]
            ]
        } else {
            vec![
                sym("routine"),
                "rt_w1s_old_init_sz",
                vec![vec![sym("sz"), sym("i64")], vec![sym("nsz"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("need_sz"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("sz"), 4095], -4096]],
                        vec![
                            sym("base_sz"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u>"), sym("nsz"), 1048576], sym("nsz"), 1048576]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("if"), vec![sym("u<"), sym("base_sz"), sym("need_sz")], sym("need_sz"), sym("base_sz")]
                    ]
                ]
            ]
        },
        if al_truthy(&(compact_p)) {
            vec![
                sym("routine"),
                "rt_w1s_req_room",
                vec![vec![sym("req"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), sym("req")]
            ]
        } else {
            vec![
                sym("routine"),
                "rt_w1s_req_room",
                vec![vec![sym("req"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), vec![sym("shl"), sym("req"), 2]]
            ]
        },
        vec![
            sym("routine"),
            "rt_w1s_old_keep",
            vec![
                vec![sym("new_sz"), sym("i64")],
                vec![sym("live_o"), sym("i64")],
                vec![sym("req"), sym("i64")],
                vec![sym("young"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("nsz"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]],
                    vec![
                        sym("yz"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("u>"), sym("young"), sym("nsz")], sym("young"), sym("nsz")]
                    ],
                    vec![
                        sym("k0"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("shl"), sym("live_o"), 1], vec![sym("call"), "rt_w1s_req_room", sym("req")]],
                            4096
                        ]
                    ],
                    vec![sym("semi"), sym("i64"), vec![sym("tc-load"), sym("semi-size")]],
                    vec![
                        sym("k1"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("if"), vec![sym("u>"), sym("semi"), sym("k0")], sym("semi"), sym("k0")],
                            sym("yz")
                        ]
                    ],
                    vec![sym("keep0"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("k1"), 4095], -4096]],
                    vec![
                        sym("min_k"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("+"), vec![sym("+"), sym("live_o"), sym("req")], 4095], -4096]
                    ],
                    vec![
                        sym("keep"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("u<"), sym("keep0"), sym("min_k")], sym("min_k"), sym("keep0")]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("u<"), sym("keep"), sym("new_sz")], sym("keep"), sym("new_sz")]
                ]
            ]
        ]
    ];
    if (!rt_set.get("rt_w1s_gc_scan_major_loop").is_none()) {
        cons(
            vec![
                sym("routine"),
                "rt_w1s_gc_scan_major_loop_sbin",
                vec![
                    vec![sym("scan_s"), sym("i64")],
                    vec![sym("to_p_in"), sym("i64")],
                    vec![sym("ns"), sym("i64")],
                    vec![sym("nsz"), sym("i64")],
                    vec![sym("os"), sym("i64")],
                    vec![sym("osz"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("tailcall"),
                    "rt_w1s_gc_scan_major_loop",
                    sym("scan_s"),
                    sym("to_p_in"),
                    sym("ns"),
                    sym("nsz"),
                    sym("os"),
                    sym("osz")
                ]
            ],
            h0
        )
    } else {
        h0
    }
}

/// Compact single-threaded Wasm32 symbol interner core routines (hash, hit probe, arena-safe old-gen alloc, `rt_intern_buf*`).
// local
fn xa_be_wasm_diet_sym_core() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_wasm_sym_hash",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("h"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                    ],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("c0"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("i")]
                                ]
                            ],
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">="), sym("c0"), 65], vec![sym("<="), sym("c0"), 90]],
                                    vec![sym("+"), sym("c0"), 32],
                                    sym("c0")
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("h"), vec![sym("*"), vec![sym("xor"), sym("h"), sym("c")], 1099511628211]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), vec![sym("xor"), sym("h"), vec![sym("shr"), sym("h"), 33]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_intern_hit",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")], vec![sym("h"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("bkts"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                    ],
                    vec![
                        sym("cur"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![
                                sym("i64->ptr"),
                                vec![sym("+"), sym("bkts"), vec![sym("shl"), vec![sym("and"), sym("h"), 16383], 3]]
                            ],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16], sym("h")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("nm"),
                                    sym("i64"),
                                    vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8], 2]
                                ],
                                vec![sym("nlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("nm")], 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("nlen"), sym("n")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("k"), sym("i64"), 0], vec![sym("eqp"), sym("i64"), 1]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("k"), sym("n")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("c0"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("k")]
                                                    ]
                                                ],
                                                vec![
                                                    sym("c"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("and"), vec![sym(">="), sym("c0"), 65], vec![sym("<="), sym("c0"), 90]],
                                                        vec![sym("+"), sym("c0"), 32],
                                                        sym("c0")
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("!="),
                                                    sym("c"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("nm"), 16]], sym("k")]
                                                    ]
                                                ],
                                                vec![sym("progn"), vec![sym("set!"), sym("eqp"), 0], vec![sym("break")]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("eqp"), 0],
                                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 3]]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24]]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_intern_str_wasm",
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                vec![sym("tailcall"), "rt_str_alloc", sym("n")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sz"), sym("i64"), vec![sym("and"), vec![sym("+"), vec![sym("+"), sym("n"), 16], 7], -8]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_old_alloc", sym("sz")]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("sz"), 8], 16]],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 2]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_intern_link_wasm",
            vec![vec![sym("nm"), sym("val")], vec![sym("h"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("in_ar"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0], 1, 0]
                    ],
                    vec![
                        sym("p"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("in_ar"), 0],
                            vec![sym("call"), "rt_old_alloc", 32],
                            vec![sym("call"), "rt_alloc", 32]
                        ]
                    ],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                    vec![
                        sym("slot_a"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0],
                            vec![sym("shl"), vec![sym("and"), sym("h"), 16383], 3]
                        ]
                    ],
                    vec![
                        sym("head"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot_a")], 0]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, 8216],
                vec![sym("store"), sym("val"), sym("pp"), 8, sym("nm")],
                vec![sym("store"), sym("i64"), sym("pp"), 16, sym("h")],
                vec![sym("store"), sym("i64"), sym("pp"), 24, sym("head")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot_a")], 0, sym("p")],
                vec![
                    sym("tc-store"),
                    sym("weak-sym-dirty"),
                    vec![
                        sym("or"),
                        vec![sym("tc-load"), sym("weak-sym-dirty")],
                        vec![sym("if"), vec![sym("!="), sym("in_ar"), 0], 2, 1]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 3]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_intern_buf_ptr",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("h"), sym("i64"), vec![sym("call"), "rt_wasm_sym_hash", sym("buf"), sym("n")]],
                    vec![
                        sym("hit"),
                        sym("val"),
                        vec![sym("call"), "rt_wasm_intern_hit", sym("buf"), sym("n"), sym("h")]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), vec![sym("val->i64"), sym("hit")], 7], vec![sym("ret"), sym("hit")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 0],
                    vec![
                        sym("tailcall"),
                        "rt_intern_link_wasm",
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_empty_str"]], 0],
                        sym("h")
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<="), sym("n"), 512],
                    vec![
                        sym("let"),
                        vec![vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 512]], vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("n")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("c0"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("i")]
                                        ]
                                    ],
                                    vec![
                                        sym("c"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym(">="), sym("c0"), 65], vec![sym("<="), sym("c0"), 90]],
                                            vec![sym("+"), sym("c0"), 32],
                                            sym("c0")
                                        ]
                                    ]
                                ],
                                vec![sym("store"), sym("i8"), sym("tmp"), sym("i"), vec![sym("trunc"), sym("i8"), sym("c")]],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("nm"), sym("val"), vec![sym("call"), "rt_intern_str_wasm", sym("n")]]],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nm")], 2], 16]],
                                sym("tmp"),
                                sym("n")
                            ],
                            vec![sym("tailcall"), "rt_intern_link_wasm", sym("nm"), sym("h")]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("nm"), sym("val"), vec![sym("call"), "rt_intern_str_wasm", sym("n")]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("c0"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("i")]
                                    ]
                                ],
                                vec![
                                    sym("c"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym(">="), sym("c0"), 65], vec![sym("<="), sym("c0"), 90]],
                                        vec![sym("+"), sym("c0"), 32],
                                        sym("c0")
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nm")], 2], 16]],
                                sym("i"),
                                vec![sym("trunc"), sym("i8"), sym("c")]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_intern_link_wasm", sym("nm"), sym("h")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_intern_buf",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("tailcall"), "rt_intern_buf_ptr", sym("buf"), sym("n")]
        ]
    ]
}

/// Compact single-threaded Wasm32 symbol string/range entrypoints and startup blob initializers.
// local
fn xa_be_wasm_diet_sym_routines(has_cstr_num: Val) -> Val {
    let tail_2 = vec![
        vec![
            sym("routine"),
            "rt_b_string_to_symbol",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("slen"), 512],
                        vec![
                            sym("tailcall"),
                            "rt_intern_buf_ptr",
                            vec![sym("+"), vec![sym("-"), sym("ws"), 2], 16],
                            sym("slen")
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("h"),
                                sym("i64"),
                                vec![sym("call"), "rt_wasm_sym_hash", vec![sym("+"), vec![sym("-"), sym("ws"), 2], 16], sym("slen")]
                            ],
                            vec![
                                sym("hit"),
                                sym("val"),
                                vec![
                                    sym("call"),
                                    "rt_wasm_intern_hit",
                                    vec![sym("+"), vec![sym("-"), sym("ws"), 2], 16],
                                    sym("slen"),
                                    sym("h")
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), vec![sym("val->i64"), sym("hit")], 7], vec![sym("ret"), sym("hit")]],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("nm"), sym("val"), vec![sym("call"), "rt_intern_str_wasm", sym("slen")]],
                                vec![sym("i"), sym("i64"), 0]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("src"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]],
                                    vec![
                                        sym("dst"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nm")], 2], 16]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("slen")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("c0"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("src")], sym("i")]
                                                ]
                                            ],
                                            vec![
                                                sym("c"),
                                                sym("i64"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym(">="), sym("c0"), 65], vec![sym("<="), sym("c0"), 90]],
                                                    vec![sym("+"), sym("c0"), 32],
                                                    sym("c0")
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("dst")],
                                            sym("i"),
                                            vec![sym("trunc"), sym("i8"), sym("c")]
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_intern_link_wasm", sym("nm"), sym("h")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_str_range_to_sym",
            vec![vec![sym("s"), sym("val")], vec![sym("i"), sym("val")], vec![sym("j"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("i")]],
                    vec![sym("wj"), sym("i64"), vec![sym("val->i64"), sym("j")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wj"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("si"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                        vec![sym("sj"), sym("i64"), vec![sym("sar"), sym("wj"), 3]],
                        vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                        vec![sym("ts"), sym("i64"), vec![sym("and"), sym("ws"), 7]],
                        vec![sym("bstr"), sym("val"), sym("s")],
                        vec![sym("off"), sym("i64"), 0],
                        vec![sym("slen"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ts"), 2],
                        vec![
                            sym("set!"),
                            sym("slen"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("ts"), 5],
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("and"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 5]], 0],
                                        248
                                    ],
                                    200
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 5]]]],
                                vec![sym("set!"), sym("bstr"), vec![sym("load"), sym("val"), sym("sp"), 8]],
                                vec![sym("set!"), sym("off"), vec![sym("load"), sym("i64"), sym("sp"), 16]],
                                vec![sym("set!"), sym("slen"), vec![sym("load"), sym("i64"), sym("sp"), 24]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("si"), 0],
                            vec![sym(">"), sym("si"), sym("sj")],
                            vec![sym(">"), sym("sj"), sym("slen")]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("rlen"), sym("i64"), vec![sym("-"), sym("sj"), sym("si")]]],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("rlen"), 512],
                            vec![
                                sym("tailcall"),
                                "rt_intern_buf_ptr",
                                vec![
                                    sym("+"),
                                    vec![
                                        sym("+"),
                                        vec![sym("-"), vec![sym("val->i64"), sym("bstr")], 2],
                                        vec![sym("+"), 16, sym("off")]
                                    ],
                                    sym("si")
                                ],
                                sym("rlen")
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("tmp"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("rlen")]]],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("tmp")], 2], 16]],
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), sym("bstr")], 2],
                                            vec![sym("+"), 16, sym("off")]
                                        ],
                                        sym("si")
                                    ]
                                ],
                                sym("rlen")
                            ],
                            vec![sym("tailcall"), "rt_b_string_to_symbol", sym("tmp")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_init_syms_wasm",
            vec![vec![sym("slots"), sym("i64")], vec![sym("cnt"), sym("i64")], vec![sym("blob"), sym("i64")]],
            sym("->"),
            None,
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0], vec![sym("p"), sym("i64"), sym("blob")]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("cnt")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("n"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 0]]
                            ],
                            vec![
                                sym("sv"),
                                sym("val"),
                                vec![sym("call"), "rt_intern_buf_ptr", vec![sym("+"), sym("p"), 4], sym("n")]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("slots"), vec![sym("shl"), sym("i"), 3]]],
                            0,
                            sym("sv")
                        ],
                        vec![sym("set!"), sym("p"), vec![sym("+"), vec![sym("+"), sym("p"), 4], sym("n")]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ]
            ]
        ]
    ];
    xa_append_fast(
        xa_be_wasm_diet_sym_core(),
        if al_truthy(&(has_cstr_num)) {
            cons(
                vec![
                    sym("routine"),
                    "rt_init_bigs_wasm",
                    vec![vec![sym("slots"), sym("i64")], vec![sym("cnt"), sym("i64")], vec![sym("blob"), sym("i64")]],
                    sym("->"),
                    None,
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), 0], vec![sym("p"), sym("i64"), sym("blob")]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("cnt")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("n"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 0]]
                                    ],
                                    vec![
                                        sym("bv"),
                                        sym("val"),
                                        vec![sym("call"), "rt_cstr_to_num", vec![sym("+"), sym("p"), 4], sym("n")]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("slots"), vec![sym("shl"), sym("i"), 3]]],
                                    0,
                                    sym("bv")
                                ],
                                vec![sym("set!"), sym("p"), vec![sym("+"), vec![sym("+"), sym("p"), 4], sym("n")]],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ]
                ],
                tail_2
            )
        } else {
            tail_2
        }
    )
}

/// Compact Wasm32 `rt_init_main_tc` routine: skips `rt_sym_buckets`/`rt_intern_buf` when `uses-syms` is nil,
/// skips unused nursery mmap when `uses-heap` is nil, and skips high-TC (>4 KiB) FFI slots in 1-page MCU mode.
// local
fn xa_be_wasm_diet_init_tc_routine(uses_syms: Val, uses_heap: Val, mcu_p: Val) -> Val {
    xa_append_fast(
        vec![
            sym("routine"),
            "rt_init_main_tc",
            vec![
                vec![sym("argc"), sym("i64")],
                vec![sym("argv"), sym("i64")],
                vec![sym("nursery_bytes"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            if al_truthy(&(uses_heap)) {
                vec![
                    sym("let"),
                    vec![vec![sym("nur"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon_raw", sym("nursery_bytes")]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("nur"), 0], vec![sym("u>"), sym("nur"), -4096]],
                        vec![sym("call-void"), "rt_pal_exit", 1]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_semi_size"]],
                        0,
                        sym("nursery_bytes")
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("end"), sym("i64"), vec![sym("+"), sym("nur"), sym("nursery_bytes")]]],
                        vec![sym("tc-store"), sym("nursery-start"), sym("nur")],
                        vec![sym("tc-store"), sym("nursery-end"), sym("end")],
                        vec![sym("tc-store"), sym("nursery-size"), sym("nursery_bytes")],
                        vec![sym("tc-store"), sym("semi-size"), sym("nursery_bytes")],
                        vec![sym("tc-store"), sym("ffi-saved-hp"), sym("nur")],
                        vec![sym("tc-store"), sym("ffi-saved-hl"), sym("end")],
                        vec![sym("hp-set"), sym("nur")],
                        vec![sym("hl-set"), sym("end")]
                    ]
                ]
            } else {
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_semi_size"]],
                    0,
                    sym("nursery_bytes")
                ]
            },
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]],
                0,
                -7046029254386353131
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_empty_str"]],
                0,
                vec![sym("+"), vec![sym("sym-addr"), "rt_str_empty"], 2]
            ],
            if al_truthy(&(uses_syms)) {
                vec![
                    sym("progn"),
                    vec![
                        sym("let"),
                        vec![vec![sym("tab"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon_raw", 135168]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("tab"), 0], vec![sym("u>"), sym("tab"), -4096]],
                            vec![sym("call-void"), "rt_pal_exit", 1]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]],
                            0,
                            sym("tab")
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("tv"),
                                sym("val"),
                                vec![
                                    sym("call"),
                                    "rt_intern_buf_ptr",
                                    vec![sym("+"), vec![sym("sym-addr"), "rt_wasm_static_str_t"], 16],
                                    1
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]],
                            0,
                            sym("tv")
                        ]
                    ]
                ]
            } else {
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_wasm_static_sym_t"]],
                        8,
                        vec![sym("+"), vec![sym("sym-addr"), "rt_wasm_static_str_t"], 2]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]],
                        0,
                        vec![sym("+"), vec![sym("sym-addr"), "rt_wasm_static_sym_t"], 3]
                    ]
                ]
            }
        ],
        if al_truthy(&(mcu_p)) {
            None
        } else {
            vec![
                vec![sym("tc-store"), sym("ffi-saved-hp"), vec![sym("hp-get")]],
                vec![sym("tc-store"), sym("ffi-saved-hl"), vec![sym("hl-get")]],
                vec![sym("tc-store"), sym("ffi-tramp-prev"), 1]
            ]
        }
    )
}

/// Compact `rt_b_number_to_string` (dropping the 2.4 KiB `rt_d_w1n_i100_strs` table and pruning `rt_w1n_fmt_big` when
/// `has-big` is false), plus a compact loop `rt_w1n_fmt_u64` under `--wasm-compact` (dropping ~4.4 KiB of unrolled helpers).
// local
fn xa_be_wasm_diet_fmt_num_routines(has_big: Val, compact_p: Val) -> Val {
    let n2s = vec![
        sym("routine"),
        "rt_b_number_to_string",
        vec![vec![sym("n"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("n")]]],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("and"), sym("w"), 7], 0],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("mask"), sym("i64"), vec![sym("sar"), sym("w"), 63]],
                        vec![sym("x"), sym("i64"), vec![sym("sar"), sym("w"), 3]]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1n_fmt_u64",
                        vec![sym("-"), vec![sym("xor"), sym("x"), sym("mask")], sym("mask")],
                        vec![sym("and"), sym("mask"), 1]
                    ]
                ]
            ],
            if al_truthy(&(has_big)) {
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("w"), 7], 6],
                    vec![sym("tailcall"), "rt_w1n_fmt_big", sym("n")]
                ]
            } else {
                vec![sym("set!"), sym("w"), sym("w")]
            },
            vec![sym("call-void"), "rt_err_not_num"],
            vec![sym("ret"), vec![None]]
        ]
    ];
    if (!al_truthy(&(compact_p))) {
        vec![n2s]
    } else {
        vec![
            n2s,
            vec![
                sym("routine"),
                "rt_w1n_fmt_u64",
                vec![vec![sym("u"), sym("i64")], vec![sym("neg"), sym("i64")]],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("tmp"), sym("i64"), sym("u")],
                        vec![sym("nd"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("neg"), 0], 2, 1]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("u>="), sym("tmp"), 10],
                        vec![sym("set!"), sym("nd"), vec![sym("+"), sym("nd"), 1]],
                        vec![sym("set!"), sym("tmp"), vec![sym("udiv"), sym("tmp"), 10]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("nd")]],
                            vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]],
                            vec![sym("rem"), sym("i64"), sym("u")],
                            vec![sym("idx"), sym("i64"), vec![sym("-"), sym("nd"), 1]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u>="), sym("rem"), 10],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                                sym("idx"),
                                vec![sym("trunc"), sym("i8"), vec![sym("+"), vec![sym("urem"), sym("rem"), 10], 48]]
                            ],
                            vec![sym("set!"), sym("rem"), vec![sym("udiv"), sym("rem"), 10]],
                            vec![sym("set!"), sym("idx"), vec![sym("-"), sym("idx"), 1]]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                            sym("idx"),
                            vec![sym("trunc"), sym("i8"), vec![sym("+"), sym("rem"), 48]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("neg"), 0],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                                0,
                                vec![sym("trunc"), sym("i8"), 45]
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    }
}

/// Compact Wasm32 `rt_crc32c_sw` building its 4x256 slice-by-4 Castagnoli table lazily in BSS (0 B in `.data`, full speed).
// local
fn xa_be_wasm_diet_crc32c_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_crc32c_sw",
            vec![vec![sym("seed"), sym("i64")], vec![sym("base"), sym("i64")], vec![sym("len"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tab"), sym("i64"), vec![sym("sym-addr"), "rt_wasm_crc32c_tab"]]],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_wasm_crc32c_init"]],
                            0
                        ],
                        0
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 256],
                            vec![
                                sym("let"),
                                vec![vec![sym("c"), sym("i64"), sym("i")], vec![sym("k"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), 8],
                                    vec![
                                        sym("set!"),
                                        sym("c"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("c"), 1], 0],
                                            vec![sym("xor"), vec![sym("shr"), sym("c"), 1], 2197175160],
                                            vec![sym("shr"), sym("c"), 1]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), sym("tab")],
                                    vec![sym("shl"), sym("i"), 2],
                                    vec![sym("trunc"), sym("i32"), sym("c")]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("set!"), sym("i"), 0],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 256],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("c0"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("tab")], vec![sym("shl"), sym("i"), 2]]
                                        ]
                                    ],
                                    vec![
                                        sym("c1"),
                                        sym("i64"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("shr"), sym("c0"), 8],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![
                                                    sym("load"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), sym("tab")],
                                                    vec![sym("shl"), vec![sym("and"), sym("c0"), 255], 2]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("c2"),
                                        sym("i64"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("shr"), sym("c1"), 8],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![
                                                    sym("load"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), sym("tab")],
                                                    vec![sym("shl"), vec![sym("and"), sym("c1"), 255], 2]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("c3"),
                                        sym("i64"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("shr"), sym("c2"), 8],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![
                                                    sym("load"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), sym("tab")],
                                                    vec![sym("shl"), vec![sym("and"), sym("c2"), 255], 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), 1024]],
                                    vec![sym("shl"), sym("i"), 2],
                                    vec![sym("trunc"), sym("i32"), sym("c1")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), 2048]],
                                    vec![sym("shl"), sym("i"), 2],
                                    vec![sym("trunc"), sym("i32"), sym("c2")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), 3072]],
                                    vec![sym("shl"), sym("i"), 2],
                                    vec![sym("trunc"), sym("i32"), sym("c3")]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_wasm_crc32c_init"]],
                            0,
                            1
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("crc"),
                            sym("i64"),
                            vec![sym("xor"), vec![sym("and"), sym("seed"), 4294967295], 4294967295]
                        ],
                        vec![sym("pos"), sym("i64"), 0],
                        vec![sym("lim4"), sym("i64"), vec![sym("-"), sym("len"), 3]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("pos"), sym("lim4")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("w"),
                                    sym("i64"),
                                    vec![
                                        sym("xor"),
                                        sym("crc"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("base")], sym("pos")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("t3"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![
                                            sym("load"),
                                            sym("i32"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), 3072]],
                                            vec![sym("shl"), vec![sym("and"), sym("w"), 255], 2]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("t2"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![
                                            sym("load"),
                                            sym("i32"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), 2048]],
                                            vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("w"), 8], 255], 2]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("t1"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![
                                            sym("load"),
                                            sym("i32"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), 1024]],
                                            vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("w"), 16], 255], 2]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("t0"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![
                                            sym("load"),
                                            sym("i32"),
                                            vec![sym("i64->ptr"), sym("tab")],
                                            vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("w"), 24], 255], 2]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("crc"),
                                vec![sym("xor"), vec![sym("xor"), sym("t3"), sym("t2")], vec![sym("xor"), sym("t1"), sym("t0")]]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 4]]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("pos"), sym("len")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("b"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("base")], sym("pos")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("crc"),
                                vec![
                                    sym("xor"),
                                    vec![sym("shr"), sym("crc"), 8],
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![
                                            sym("load"),
                                            sym("i32"),
                                            vec![sym("i64->ptr"), sym("tab")],
                                            vec![sym("shl"), vec![sym("and"), vec![sym("xor"), sym("crc"), sym("b")], 255], 2]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("xor"), vec![sym("and"), sym("crc"), 4294967295], 4294967295]]
                ]
            ]
        ]
    ]
}

/// Compact Wasm32 `rt_b_error` formatting multi-argument user errors without native actor/JIT sandbox hooks,
/// plus `rt_wasm_error_str` and compact outlined guard helpers.
// local
fn xa_be_wasm_diet_error_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_wasm_error_str",
            vec![vec![sym("msg"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_restore_heap_regs"],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_err_pfx"]],
            vec![sym("call-void"), "rt_write_cstr", 2, sym("msg")],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_nl"]],
            vec![sym("sys-void"), sym("exit_group"), 1],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_wasm_chk_tag2",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("v")], 7], 2],
                vec![sym("call-void"), "rt_err_type"]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_wasm_chk_pair",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("v")], 7], 1],
                vec![sym("call-void"), "rt_err_pair"]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_wasm_chk_sub",
            vec![vec![sym("v"), sym("val")], vec![sym("sub"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ],
                            sym("sub")
                        ]
                    ],
                    vec![sym("call-void"), "rt_err_type"]
                ]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_wasm_vref0",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), 0], 248], 104],
                    vec![sym("ret"), vec![sym("load"), sym("val"), sym("p"), 16]],
                    vec![sym("ret"), vec![sym("load"), sym("val"), sym("p"), 8]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_vref1",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_b_vec_ref", sym("v"), vec![sym("i64->val"), 8]]
        ],
        vec![
            sym("routine"),
            "rt_wasm_match_adt2",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("vlen"), sym("val")],
                vec![sym("t0"), sym("i64")],
                vec![sym("t1"), sym("i64")],
                vec![sym("ma"), sym("val")],
                vec![sym("mf"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("lf"), sym("i64"), vec![sym("val->i64"), sym("vlen")]]],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("lf"), 8],
                    vec![sym("call-void"), "rt_wasm_error_str", sym("mf")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("tg"), sym("i64"), vec![sym("val->i64"), vec![sym("call"), "rt_wasm_vref0", sym("v")]]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tg"), sym("t0")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("lf"), 16],
                                vec![sym("call-void"), "rt_wasm_error_str", sym("ma")]
                            ],
                            vec![sym("ret"), 1]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tg"), sym("t1")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("lf"), 16],
                                vec![sym("call-void"), "rt_wasm_error_str", sym("ma")]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![sym("call-void"), "rt_wasm_error_str", sym("mf")],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_chk_i64",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("v")], 7], 0],
                vec![sym("call-void"), "rt_err_i64_val", sym("v")]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_wasm_chk_int",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("v")], 7], 0],
                vec![sym("call-void"), "rt_err_not_num"]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_wasm_chk_tag_msg",
            vec![vec![sym("v"), sym("val")], vec![sym("tg"), sym("i64")], vec![sym("msg"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("v")], 7], sym("tg")],
                vec![sym("call-void"), "rt_wasm_error_str", sym("msg")]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_wasm_chk_struct",
            vec![vec![sym("v"), sym("val")], vec![sym("len_fx"), sym("i64")], vec![sym("sym"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), sym("w"), 7], 5],
                        vec![
                            sym("=="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ],
                            104
                        ],
                        vec![
                            sym("=="),
                            vec![
                                sym("shl"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8],
                                3
                            ],
                            sym("len_fx")
                        ],
                        vec![
                            sym("=="),
                            vec![
                                sym("val->i64"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 16]
                            ],
                            vec![sym("val->i64"), sym("sym")]
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![sym("call-void"), "rt_wasm_error_str", vec![sym("data"), "rt_d_msg_type"]],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_chk_adt",
            vec![vec![sym("v"), sym("val")], vec![sym("lo_w"), sym("i64")], vec![sym("hi_w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), sym("w"), 7], 5],
                        vec![
                            sym("=="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ],
                            104
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("lfx"),
                                sym("i64"),
                                vec![
                                    sym("shl"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8],
                                    3
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("lfx"), 8],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("t0"),
                                        sym("i64"),
                                        vec![
                                            sym("val->i64"),
                                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 16]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), vec![sym("and"), sym("t0"), 7], 0],
                                        vec![sym(">="), sym("t0"), sym("lo_w")],
                                        vec![sym("<"), sym("t0"), sym("hi_w")]
                                    ],
                                    vec![sym("ret"), sym("lfx")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_wasm_error_str", vec![sym("data"), "rt_d_msg_type"]],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_f64_from_num",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![sym("tailcall"), "rt_f64_box", vec![sym("i64->f64"), vec![sym("sar"), sym("w"), 3]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                    248
                                ],
                                216
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![sym("ret"), sym("x")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 6],
                    vec![
                        sym("let"),
                        vec![vec![sym("f"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("x")]]],
                        vec![sym("tailcall"), "rt_f64_box", sym("f")]
                    ]
                ],
                vec![sym("call-void"), "rt_err_not_num"],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_error",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("let"),
                vec![vec![sym("av"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]], vec![sym("i"), sym("i64"), 0]],
                vec![sym("call-void"), "rt_restore_heap_regs"],
                vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_err_pfx"]],
                vec![
                    sym("if"),
                    vec![sym("<="), sym("argc"), 0],
                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_msg_error"]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("argc")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("i"), 0],
                        vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_sp"]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("a"),
                                sym("val"),
                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], sym("i"), 8, 0]
                            ],
                            vec![
                                sym("s"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("a")], 7], 2],
                                    sym("a"),
                                    vec![sym("call"), "rt_b_format_sexp", sym("a")]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_write_cstr", 2, sym("s")]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_nl"]],
                vec![sym("sys-void"), sym("exit_group"), 1],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_err_vsz",
            vec![vec![sym("mx"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_restore_heap_regs"],
            vec![
                sym("if"),
                vec![
                    sym("not"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("mx"), 33554432],
                        vec![sym("=="), sym("mx"), 134217724],
                        vec![sym("=="), sym("mx"), 268435456]
                    ]
                ],
                vec![sym("tailcall"), "rt_prim_oob"]
            ],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_err_pfx"]],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_ef_vsz1"]],
            vec![
                sym("let"),
                vec![
                    vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("idx"), sym("i64"), 16],
                    vec![sym("u"), sym("i64"), sym("mx")]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("u"), 0],
                    vec![sym("set!"), sym("idx"), vec![sym("-"), sym("idx"), 1]],
                    vec![
                        sym("store"),
                        sym("i8"),
                        sym("buf"),
                        sym("idx"),
                        vec![sym("trunc"), sym("i8"), vec![sym("+"), vec![sym("urem"), sym("u"), 10], 48]]
                    ],
                    vec![sym("set!"), sym("u"), vec![sym("udiv"), sym("u"), 10]]
                ],
                vec![
                    sym("call-void"),
                    "rt_write_all",
                    2,
                    vec![sym("+"), vec![sym("ptr->i64"), sym("buf")], sym("idx")],
                    vec![sym("-"), 16, sym("idx")]
                ]
            ],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_ef_vsz2"]],
            vec![sym("sys-void"), sym("exit_group"), 1],
            vec![sym("ret")]
        ]
    ]
}

/// Build one subtype branch for `rt_err_i64_msg` when `caps` has `k`, else a no-op.
// local
fn xa_be_wasm_i64_sub_arms(spec: Val, caps: Val, acc: Val) -> Val {
    if spec.is_none() {
        reverse(cons(vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_obj"]], acc))
    } else {
        let e = head(spec);
        xa_be_wasm_i64_sub_arms(tail(spec), caps, if al_truthy(&(caps.get(nth(0, e)))) {
            cons(
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sub"), nth(1, e)],
                    vec![sym("ret"), vec![sym("data"), nth(2, e)]]
                ],
                acc
            )
        } else {
            acc
        })
    }
}

/// Subtype-pruned `rt_err_i64_msg` omitting unconstructible subtype error strings from closed-world `.data`.
// local
fn xa_be_wasm_diet_err_i64_routine(caps: Val) -> Val {
    let st_arm = if (al_truthy(&(caps.get("has-f64s"))) || al_truthy(&(caps.get("has-i64s")))) {
        vec![
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_struct"]]
            ]
        ]
    } else {
        None
    };
    let subs = xa_be_wasm_i64_sub_arms(vec![
        vec!["has-vec", 104, "rt_d_msg_i64ty_vec"],
        vec!["has-f32v", 88, "rt_d_msg_i64ty_f32v"],
        vec!["has-i64v", 136, "rt_d_msg_i64ty_i64v"],
        vec!["has-map", 168, "rt_d_msg_i64ty_map"],
        vec!["has-i32v", 184, "rt_d_msg_i64ty_i32v"],
        vec!["has-slice", 200, "rt_d_msg_i64ty_slice"],
        vec!["has-f64", 216, "rt_d_msg_i64ty_f64"],
        vec!["has-u8v", 248, "rt_d_msg_i64ty_u8v"],
        vec!["has-f64v", 56, "rt_d_msg_i64ty_f64v"],
        vec!["has-pid", 72, "rt_d_msg_i64ty_pid"]
    ], caps, st_arm);
    vec![
        sym("routine"),
        "rt_err_i64_msg",
        vec![vec![sym("w"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]],
            if al_truthy(&(caps.get("has-big"))) {
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 6],
                    vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ovf"]]
                ]
            } else {
                vec![sym("set!"), sym("tg"), sym("tg")]
            },
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 0],
                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_int"]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 1],
                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_pair"]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 2],
                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_str"]]
            ],
            if al_truthy(&(caps.get("uses-syms"))) {
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 3],
                    vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_sym"]]
                ]
            } else {
                vec![sym("set!"), sym("tg"), sym("tg")]
            },
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 4],
                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_fn"]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 5],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("w"), 4096],
                    vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_obj"]],
                    cons(
                        sym("let"),
                        cons(
                            vec![
                                vec![
                                    sym("sub"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                        248
                                    ]
                                ]
                            ],
                            subs
                        )
                    )
                ]
            ],
            vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_nil"]]
        ]
    ]
}

/// Compact Wasm32 `rt_w1d_has_nan` (returns 0 when no float subtypes exist; DAG/cycle-safe compact scan otherwise).
// local
fn xa_be_wasm_diet_has_nan_routines(has_flt: Val) -> Val {
    if (!al_truthy(&(has_flt))) {
        vec![
            vec![
                sym("routine"),
                "rt_w1d_has_nan",
                vec![vec![sym("root_w"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_w1d_eq_self_fast",
                vec![vec![sym("w"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 1]
            ]
        ]
    } else {
        vec![
            vec![
                sym("routine"),
                "rt_wasm_nan_vis",
                vec![vec![sym("w"), sym("i64")], vec![sym("st"), sym("ptr")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("vp"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 0]],
                        vec![sym("vc"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 8]],
                        vec![sym("vl"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), vec![sym("+"), sym("vl"), sym("vl")], sym("vc")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("nc"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("=="), sym("vc"), 64], 512, vec![sym("shl"), sym("vc"), 1]]
                                ],
                                vec![
                                    sym("nv"),
                                    sym("i64"),
                                    vec![sym("sys"), sym("mmap"), 0, vec![sym("shl"), sym("nc"), 3], 3, 34, -1, 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<="), sym("nv"), 0], vec![sym("u>"), sym("nv"), -4096]],
                                vec![sym("ret"), -1]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("j"), sym("i64"), 0], vec![sym("nm"), sym("i64"), vec![sym("-"), sym("nc"), 1]]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), sym("vc")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("k"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("vp")], sym("j"), 8, 0]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("k"), 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("sl"),
                                                        sym("i64"),
                                                        vec![sym("and"), vec![sym("*"), vec![sym("shr"), sym("k"), 3], -7046029254386353131], sym("nm")]
                                                    ]
                                                ],
                                                vec![
                                                    sym("while"),
                                                    vec![
                                                        sym("!="),
                                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("nv")], sym("sl"), 8, 0],
                                                        0
                                                    ],
                                                    vec![sym("set!"), sym("sl"), vec![sym("and"), vec![sym("+"), sym("sl"), 1], sym("nm")]]
                                                ],
                                                vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("nv")], sym("sl"), 8, 0, sym("k")]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("vc"), 64],
                                vec![sym("sys-void"), sym("munmap"), sym("vp"), vec![sym("shl"), sym("vc"), 3]]
                            ],
                            vec![sym("set!"), sym("vp"), sym("nv")],
                            vec![sym("set!"), sym("vc"), sym("nc")],
                            vec![sym("store"), sym("i64"), sym("st"), 0, sym("vp")],
                            vec![sym("store"), sym("i64"), sym("st"), 8, sym("vc")]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("msk"), sym("i64"), vec![sym("-"), sym("vc"), 1]],
                            vec![
                                sym("sl"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("*"), vec![sym("shr"), sym("w"), 3], -7046029254386353131], sym("msk")]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("e"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("vp")], sym("sl"), 8, 0]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("e"), sym("w")], vec![sym("ret"), 1]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("e"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("vp")], sym("sl"), 8, 0, sym("w")],
                                        vec![sym("store"), sym("i64"), sym("st"), 16, vec![sym("+"), sym("vl"), 1]],
                                        vec![sym("ret"), 0]
                                    ]
                                ],
                                vec![sym("set!"), sym("sl"), vec![sym("and"), vec![sym("+"), sym("sl"), 1], sym("msk")]]
                            ]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_wasm_nan_push",
                vec![vec![sym("w"), sym("i64")], vec![sym("st"), sym("ptr")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("tg"), 1], vec![sym("!="), sym("tg"), 5]],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("sp"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 24]],
                            vec![sym("sc"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 32]],
                            vec![sym("sl"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 40]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("sl"), sym("sc")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("nc"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym("=="), sym("sc"), 64], 512, vec![sym("shl"), sym("sc"), 1]]
                                    ],
                                    vec![
                                        sym("ns"),
                                        sym("i64"),
                                        vec![sym("sys"), sym("mmap"), 0, vec![sym("shl"), sym("nc"), 3], 3, 34, -1, 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<="), sym("ns"), 0], vec![sym("u>"), sym("ns"), -4096]],
                                    vec![sym("ret"), 1]
                                ],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("ns")],
                                    vec![sym("i64->ptr"), sym("sp")],
                                    vec![sym("shl"), sym("sl"), 3]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("sc"), 64],
                                    vec![sym("sys-void"), sym("munmap"), sym("sp"), vec![sym("shl"), sym("sc"), 3]]
                                ],
                                vec![sym("set!"), sym("sp"), sym("ns")],
                                vec![sym("set!"), sym("sc"), sym("nc")],
                                vec![sym("store"), sym("i64"), sym("st"), 24, sym("sp")],
                                vec![sym("store"), sym("i64"), sym("st"), 32, sym("sc")]
                            ]
                        ],
                        vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], sym("sl"), 8, 0, sym("w")],
                        vec![sym("store"), sym("i64"), sym("st"), 40, vec![sym("+"), sym("sl"), 1]],
                        vec![sym("ret"), 0]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_w1d_has_nan",
                vec![vec![sym("root_w"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![vec![sym("tg0"), sym("i64"), vec![sym("and"), sym("root_w"), 7]]],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("tg0"), 1], vec![sym("!="), sym("tg0"), 5]],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("vbuf"), sym("ptr"), vec![sym("alloca"), 512]],
                            vec![sym("sbuf"), sym("ptr"), vec![sym("alloca"), 512]],
                            vec![sym("st"), sym("ptr"), vec![sym("alloca"), 48]],
                            vec![sym("res"), sym("i64"), 0]
                        ],
                        vec![sym("memset"), sym("vbuf"), vec![sym("trunc"), sym("i8"), 0], 512],
                        vec![sym("store"), sym("i64"), sym("st"), 0, vec![sym("ptr->i64"), sym("vbuf")]],
                        vec![sym("store"), sym("i64"), sym("st"), 8, 64],
                        vec![sym("store"), sym("i64"), sym("st"), 16, 0],
                        vec![sym("store"), sym("i64"), sym("st"), 24, vec![sym("ptr->i64"), sym("sbuf")]],
                        vec![sym("store"), sym("i64"), sym("st"), 32, 64],
                        vec![sym("store"), sym("i64"), sym("st"), 40, 1],
                        vec![sym("store"), sym("i64"), sym("sbuf"), 0, sym("root_w")],
                        vec![
                            sym("while"),
                            vec![sym(">"), vec![sym("load"), sym("i64"), sym("st"), 40], 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("sl"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), sym("st"), 40], 1]],
                                    vec![
                                        sym("cur"),
                                        sym("i64"),
                                        vec![
                                            sym("loadx"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), sym("st"), 24]],
                                            sym("sl"),
                                            8,
                                            0
                                        ]
                                    ],
                                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("cur"), 7]]
                                ],
                                vec![sym("store"), sym("i64"), sym("st"), 40, sym("sl")],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tg"), 1],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("vr"), sym("i64"), vec![sym("call"), "rt_wasm_nan_vis", sym("cur"), sym("st")]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("vr"), 0],
                                            vec![sym("progn"), vec![sym("set!"), sym("res"), 4], vec![sym("break")]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("vr"), 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]]]],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![
                                                            sym("!="),
                                                            vec![sym("call"), "rt_wasm_nan_push", vec![sym("load"), sym("i64"), sym("pp"), 16], sym("st")],
                                                            0
                                                        ],
                                                        vec![
                                                            sym("!="),
                                                            vec![sym("call"), "rt_wasm_nan_push", vec![sym("load"), sym("i64"), sym("pp"), 8], sym("st")],
                                                            0
                                                        ]
                                                    ],
                                                    vec![sym("progn"), vec![sym("set!"), sym("res"), 4], vec![sym("break")]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("tg"), 5],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 5]]],
                                                vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 0]],
                                                vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("sub"), 216],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("fv"), sym("f64"), vec![sym("load"), sym("f64"), sym("op"), 8]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]],
                                                        vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("=="), sym("sub"), 56],
                                                        vec![sym("=="), sym("sub"), 88],
                                                        vec![sym("=="), sym("sub"), 120]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("vr"), sym("i64"), vec![sym("call"), "rt_wasm_nan_vis", sym("cur"), sym("st")]]],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("<"), sym("vr"), 0],
                                                            vec![sym("progn"), vec![sym("set!"), sym("res"), 4], vec![sym("break")]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), sym("vr"), 0],
                                                            vec![
                                                                sym("let"),
                                                                vec![
                                                                    vec![
                                                                        sym("n"),
                                                                        sym("i64"),
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![sym("=="), sym("sub"), 120],
                                                                            vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 16], 3],
                                                                            vec![sym("load"), sym("i64"), sym("op"), 8]
                                                                        ]
                                                                    ],
                                                                    vec![sym("k"), sym("i64"), 0]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![sym("=="), sym("sub"), 120],
                                                                        vec![
                                                                            sym("!="),
                                                                            vec![sym("call"), "rt_wasm_nan_push", vec![sym("load"), sym("i64"), sym("op"), 8], sym("st")],
                                                                            0
                                                                        ]
                                                                    ],
                                                                    vec![sym("progn"), vec![sym("set!"), sym("res"), 4], vec![sym("break")]]
                                                                ],
                                                                vec![
                                                                    sym("while"),
                                                                    vec![sym("<"), sym("k"), sym("n")],
                                                                    vec![
                                                                        sym("let"),
                                                                        vec![
                                                                            vec![
                                                                                sym("fv"),
                                                                                sym("f64"),
                                                                                vec![
                                                                                    sym("if"),
                                                                                    vec![sym("=="), sym("sub"), 88],
                                                                                    vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("op"), sym("k"), 4, 16]],
                                                                                    vec![sym("loadx"), sym("f64"), sym("op"), sym("k"), 8, 16]
                                                                                ]
                                                                            ]
                                                                        ],
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]],
                                                                            vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                                                                        ]
                                                                    ],
                                                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                                ],
                                                                vec![sym("if"), vec![sym("!="), sym("res"), 0], vec![sym("break")]]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("sub"), 168],
                                                        vec![
                                                            sym("let"),
                                                            vec![vec![sym("rh"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 16]]],
                                                            vec![
                                                                sym("if"),
                                                                vec![
                                                                    sym("and"),
                                                                    vec![sym(">"), vec![sym("load"), sym("i64"), sym("op"), 8], 0],
                                                                    vec![sym("!="), sym("rh"), 7]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("!="), vec![sym("call"), "rt_wasm_nan_push", sym("rh"), sym("st")], 0],
                                                                    vec![sym("progn"), vec![sym("set!"), sym("res"), 4], vec![sym("break")]]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("or"), vec![sym("=="), sym("sub"), 104], vec![sym("=="), sym("sub"), 232]],
                                                            vec![
                                                                sym("let"),
                                                                vec![vec![sym("vr"), sym("i64"), vec![sym("call"), "rt_wasm_nan_vis", sym("cur"), sym("st")]]],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("<"), sym("vr"), 0],
                                                                    vec![sym("progn"), vec![sym("set!"), sym("res"), 4], vec![sym("break")]]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("=="), sym("vr"), 0],
                                                                    vec![
                                                                        sym("let"),
                                                                        vec![
                                                                            vec![
                                                                                sym("n"),
                                                                                sym("i64"),
                                                                                vec![
                                                                                    sym("if"),
                                                                                    vec![sym("=="), sym("sub"), 104],
                                                                                    vec![sym("load"), sym("i64"), sym("op"), 8],
                                                                                    vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 16], 3]
                                                                                ]
                                                                            ],
                                                                            vec![sym("k"), sym("i64"), 0]
                                                                        ],
                                                                        vec![
                                                                            sym("while"),
                                                                            vec![sym("<"), sym("k"), sym("n")],
                                                                            vec![
                                                                                sym("if"),
                                                                                vec![
                                                                                    sym("!="),
                                                                                    vec![
                                                                                        sym("call"),
                                                                                        "rt_wasm_nan_push",
                                                                                        vec![sym("loadx"), sym("i64"), sym("op"), sym("k"), 8, 16],
                                                                                        sym("st")
                                                                                    ],
                                                                                    0
                                                                                ],
                                                                                vec![sym("progn"), vec![sym("set!"), sym("res"), 4], vec![sym("break")]]
                                                                            ],
                                                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                                        ],
                                                                        vec![sym("if"), vec![sym("!="), sym("res"), 0], vec![sym("break")]]
                                                                    ]
                                                                ]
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
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("st"), 8], 64],
                            vec![
                                sym("sys-void"),
                                sym("munmap"),
                                vec![sym("load"), sym("i64"), sym("st"), 0],
                                vec![sym("shl"), vec![sym("load"), sym("i64"), sym("st"), 8], 3]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("st"), 32], 64],
                            vec![
                                sym("sys-void"),
                                sym("munmap"),
                                vec![sym("load"), sym("i64"), sym("st"), 24],
                                vec![sym("shl"), vec![sym("load"), sym("i64"), sym("st"), 32], 3]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("res"), 4],
                            vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), 0]]
                        ],
                        vec![sym("ret"), sym("res")]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_w1d_eq_self_fast",
                vec![vec![sym("w"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("tg"), 1], vec![sym("!="), sym("tg"), 5]],
                        vec![sym("ret"), 1]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("if"), vec![sym("=="), vec![sym("call"), "rt_w1d_has_nan", sym("w")], 0], 1, 0]
                    ]
                ]
            ]
        ]
    }
}

/// Prepend `form` to `acc` when `cond-p` holds and runtime routine `rnm` exists in `rt-set`.
// local
fn xa_be_wasm_diet_arm(cond_p: Val, rt_set: Val, rnm: Val, form: Val, acc: Val) -> Val {
    if (al_truthy(&(cond_p)) && (!rt_set.get(rnm).is_none())) {
        cons(form, acc)
    } else {
        acc
    }
}

/// Build a subtype-guarded `rt_w1d_fmt_tag_len` arm when `cap-k` is set in `caps`, else a no-op.
// local
fn xa_be_wasm_diet_fmt_tag_arm(caps: Val, cap_k: Val, sub_id: Val, pfx_lbl: Val, off: Val) -> Val {
    if al_truthy(&(caps.get(cap_k))) {
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), sub_id],
            vec![
                sym("tailcall"),
                "rt_w1d_fmt_tag_len",
                vec![sym("data"), pfx_lbl],
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], off]
            ]
        ]
    } else {
        vec![sym("set!"), sym("sub"), sym("sub")]
    }
}

/// Subtype-pruned `rt_b_put` omitting unreachable typed-vector / map arms proven unconstructible in `caps`.
// local
fn xa_be_wasm_diet_put_routine(caps: Val, rt_set: Val) -> Val {
    let a0 = xa_be_wasm_diet_arm(caps.get("has-u8v"), rt_set, "rt_b_u8_vec_set", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 248],
        vec![sym("tailcall"), "rt_b_u8_vec_set", sym("col"), sym("k"), sym("v")]
    ], None);
    let a1 = xa_be_wasm_diet_arm(caps.get("has-i32v"), rt_set, "rt_b_i32_vec_set", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 184],
        vec![sym("tailcall"), "rt_b_i32_vec_set", sym("col"), sym("k"), sym("v")]
    ], a0);
    let a2 = xa_be_wasm_diet_arm(caps.get("has-f32v"), rt_set, "rt_b_f32_vec_set", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 88],
        vec![sym("tailcall"), "rt_b_f32_vec_set", sym("col"), sym("k"), sym("v")]
    ], a1);
    let a3 = xa_be_wasm_diet_arm(caps.get("has-f64v"), rt_set, "rt_b_f64_vec_set", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 56],
        vec![sym("tailcall"), "rt_b_f64_vec_set", sym("col"), sym("k"), sym("v")]
    ], a2);
    let a4 = xa_be_wasm_diet_arm(caps.get("has-i64v"), rt_set, "rt_b_i64_vec_set", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 136],
        vec![sym("tailcall"), "rt_b_i64_vec_set", sym("col"), sym("k"), sym("v")]
    ], a3);
    let a5 = xa_be_wasm_diet_arm(al_or(caps.get("has-vec"), || al_or(caps.get("has-f64s"), || caps.get("has-i64s"))), rt_set, "rt_b_vec_set", vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("=="), sym("sub"), 104],
            vec![sym("=="), sym("sub"), 120],
            vec![sym("=="), sym("sub"), 152]
        ],
        vec![sym("tailcall"), "rt_b_vec_set", sym("col"), sym("k"), sym("v")]
    ], a4);
    let a6 = xa_be_wasm_diet_arm(caps.get("has-map"), rt_set, "rt_w1d_map_put_unchecked", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 168],
        vec![sym("tailcall"), "rt_w1d_map_put_unchecked", sym("col"), sym("k"), sym("v")]
    ], a5);
    vec![
        sym("routine"),
        "rt_b_put",
        vec![vec![sym("col"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("col")]],
                vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
            ],
            if a6.is_none() {
                vec![sym("set!"), sym("tg"), sym("tg")]
            } else {
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    cons(
                        sym("let"),
                        cons(
                            vec![
                                vec![
                                    sym("sub"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                        248
                                    ]
                                ]
                            ],
                            a6
                        )
                    )
                ]
            },
            vec![sym("tailcall"), "rt_w1d_err_expects_val", vec![sym("data"), "rt_d_ef_put"], sym("w")]
        ]
    ]
}

/// Subtype-pruned `rt_b_at` omitting unreachable typed-vector / slice / raw-struct arms proven unconstructible in `caps`.
// local
fn xa_be_wasm_diet_at_routine(caps: Val, rt_set: Val) -> Val {
    let a0 = xa_be_wasm_diet_arm(caps.get("has-u8v"), rt_set, "rt_b_u8_vec_ref", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 248],
        vec![sym("tailcall"), "rt_b_u8_vec_ref", sym("col"), sym("idx")]
    ], None);
    let a1 = xa_be_wasm_diet_arm(caps.get("has-i32v"), rt_set, "rt_b_i32_vec_ref", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 184],
        vec![sym("tailcall"), "rt_b_i32_vec_ref", sym("col"), sym("idx")]
    ], a0);
    let a2 = xa_be_wasm_diet_arm(caps.get("has-f32v"), rt_set, "rt_b_f32_vec_ref", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 88],
        vec![sym("tailcall"), "rt_b_f32_vec_ref", sym("col"), sym("idx")]
    ], a1);
    let a3 = xa_be_wasm_diet_arm(caps.get("has-f64v"), rt_set, "rt_b_f64_vec_ref", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 56],
        vec![sym("tailcall"), "rt_b_f64_vec_ref", sym("col"), sym("idx")]
    ], a2);
    let a4 = xa_be_wasm_diet_arm(caps.get("has-i64v"), rt_set, "rt_b_i64_vec_ref", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 136],
        vec![sym("tailcall"), "rt_b_i64_vec_ref", sym("col"), sym("idx")]
    ], a3);
    let a5 = xa_be_wasm_diet_arm(caps.get("has-slice"), rt_set, "rt_b_slice_ref", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 200],
        vec![sym("tailcall"), "rt_b_slice_ref", sym("col"), sym("idx")]
    ], a4);
    let a6 = xa_be_wasm_diet_arm(caps.get("has-i64s"), rt_set, "rt_w1d_raws_at", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 152],
        vec![sym("tailcall"), "rt_w1d_raws_at", sym("col"), sym("idx"), 1]
    ], a5);
    let a7 = xa_be_wasm_diet_arm(caps.get("has-f64s"), rt_set, "rt_w1d_raws_at", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 120],
        vec![sym("tailcall"), "rt_w1d_raws_at", sym("col"), sym("idx"), 0]
    ], a6);
    let a8 = xa_be_wasm_diet_arm(caps.get("has-vec"), rt_set, "rt_b_vec_ref", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 104],
        vec![sym("tailcall"), "rt_b_vec_ref", sym("col"), sym("idx")]
    ], a7);
    vec![
        sym("routine"),
        "rt_b_at",
        vec![vec![sym("col"), sym("val")], vec![sym("idx"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("col")]],
                vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 2],
                vec![sym("tailcall"), "rt_b_char_code_at", sym("col"), sym("idx")]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("tg"), 1], vec![sym("=="), sym("w"), 7]],
                vec![sym("tailcall"), "rt_b_nth", sym("idx"), sym("col")]
            ],
            if a8.is_none() {
                vec![sym("set!"), sym("tg"), sym("tg")]
            } else {
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    cons(
                        sym("let"),
                        cons(
                            vec![
                                vec![
                                    sym("sub"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                        248
                                    ]
                                ]
                            ],
                            a8
                        )
                    )
                ]
            },
            vec![sym("tailcall"), "rt_w1d_err_expects_val", vec![sym("data"), "rt_d_ef_at"], sym("w")]
        ]
    ]
}

/// Subtype-pruned `rt_b_str` omitting `rt_b_f64_to_str` and `rt_b_slice_to_string` when unconstructible.
// local
fn xa_be_wasm_diet_str_routine(caps: Val, rt_set: Val) -> Val {
    let a0 = xa_be_wasm_diet_arm(caps.get("has-f64"), rt_set, "rt_b_f64_to_str", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 216],
        vec![sym("tailcall"), "rt_b_f64_to_str", sym("x")]
    ], None);
    let a1 = xa_be_wasm_diet_arm(caps.get("has-slice"), rt_set, "rt_b_slice_to_string", vec![
        sym("if"),
        vec![sym("=="), sym("sub"), 200],
        vec![sym("tailcall"), "rt_b_slice_to_string", sym("x")]
    ], a0);
    vec![
        sym("routine"),
        "rt_b_str",
        vec![vec![sym("x"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
            ],
            vec![sym("if"), vec![sym("=="), sym("tg"), 2], vec![sym("ret"), sym("x")]],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("tg"), 0], vec![sym("=="), sym("tg"), 6]],
                vec![sym("tailcall"), "rt_b_number_to_string", sym("x")]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("tg"), 3], vec![sym("=="), sym("w"), 7]],
                vec![sym("tailcall"), "rt_b_symbol_to_string", sym("x")]
            ],
            if a1.is_none() {
                vec![sym("set!"), sym("tg"), sym("tg")]
            } else {
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    cons(
                        sym("let"),
                        cons(
                            vec![
                                vec![
                                    sym("sub"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                        248
                                    ]
                                ]
                            ],
                            a1
                        )
                    )
                ]
            },
            vec![sym("tailcall"), "rt_b_format_sexp", sym("x")]
        ]
    ]
}

/// Subtype-pruned `rt_w1d_fmt_inner` omitting unreachable float, symbol, slice, typed-vec, map, pid, and vec arms.
// local
fn xa_be_wasm_diet_fmt_inner_routine(caps: Val, rt_set: Val) -> Val {
    let noop = vec![sym("set!"), sym("sub"), sym("sub")];
    let f64_arm = if (al_truthy(&(caps.get("has-f64"))) && (!rt_set.get("rt_b_f64_to_str").is_none())) {
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 216],
            vec![sym("ret"), vec![sym("call-rt"), "rt_b_f64_to_str", sym("x")]]
        ]
    } else {
        noop
    };
    let sym_arm = if al_truthy(&(caps.get("uses-syms"))) {
        vec![sym("if"), vec![sym("=="), sym("tg"), 3], vec![sym("tailcall"), "rt_w1d_fmt_sym", sym("x")]]
    } else {
        vec![sym("set!"), sym("tg"), sym("tg")]
    };
    let slc_arm = if al_truthy(&(caps.get("has-slice"))) {
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 200],
            vec![sym("tailcall"), "rt_w1d_quote_bytes", sym("x"), 1]
        ]
    } else {
        noop
    };
    let map_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-map", 168, "rt_d_fmt_map_pfx", 8);
    let i64v_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-i64v", 136, "rt_d_fmt_i64v_pfx", 8);
    let f64v_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-f64v", 56, "rt_d_fmt_f64v_pfx", 8);
    let f32v_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-f32v", 88, "rt_d_fmt_f32v_pfx", 8);
    let i32v_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-i32v", 184, "rt_d_fmt_i32v_pfx", 8);
    let u8v_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-u8v", 248, "rt_d_fmt_u8v_pfx", 8);
    let pid_arm = if al_truthy(&(caps.get("has-pid"))) {
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 72],
            vec![
                sym("let*"),
                vec![
                    vec![sym("pv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], 8]],
                    vec![sym("ns"), sym("val"), vec![sym("call"), "rt_w1d_u64_to_str", vec![sym("shr"), sym("pv"), 32]]],
                    vec![
                        sym("ls"),
                        sym("val"),
                        vec![sym("call"), "rt_w1d_u64_to_str", vec![sym("and"), sym("pv"), 4294967295]]
                    ],
                    vec![
                        sym("s1"),
                        sym("val"),
                        vec![sym("call"), "rt_str_append2", vec![sym("data"), "rt_d_fmt_pid_pfx"], sym("ns")]
                    ],
                    vec![
                        sym("s2"),
                        sym("val"),
                        vec![sym("call"), "rt_str_append2", sym("s1"), vec![sym("data"), "rt_d_fmt_dotch"]]
                    ],
                    vec![sym("s3"), sym("val"), vec![sym("call"), "rt_str_append2", sym("s2"), sym("ls")]]
                ],
                vec![sym("tailcall"), "rt_str_append2", sym("s3"), vec![sym("data"), "rt_d_fmt_gt"]]
            ]
        ]
    } else {
        noop
    };
    let eb_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-ext-bytes", 64, "rt_d_fmt_eb_pfx", 24);
    let mb_arm = if al_truthy(&(caps.get("has-mut-bytes"))) {
        vec![sym("if"), vec![sym("=="), sym("sub"), 96], vec![sym("ret"), vec![sym("data"), "rt_d_fmt_mb"]]]
    } else {
        noop
    };
    let vec_arm = if al_truthy(&(caps.get("has-vec"))) {
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 104],
            vec![
                sym("let"),
                vec![
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], 8]],
                    vec![
                        sym("rchunks"),
                        sym("val"),
                        vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_vec_open"], vec![None]]
                    ],
                    vec![sym("tot"), sym("i64"), 2],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("i"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("set!"),
                                sym("rchunks"),
                                vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_sp"], sym("rchunks")]
                            ],
                            vec![sym("set!"), sym("tot"), vec![sym("+"), sym("tot"), 1]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("el"),
                                sym("val"),
                                vec![
                                    sym("loadx"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("x")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            vec![sym("es"), sym("val"), vec![sym("call"), "rt_b_format_sexp", sym("el")]]
                        ],
                        vec![sym("set!"), sym("rchunks"), vec![sym("call"), "rt_b_cons", sym("es"), sym("rchunks")]],
                        vec![
                            sym("set!"),
                            sym("tot"),
                            vec![
                                sym("+"),
                                sym("tot"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("es")], 2]],
                                    8
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("rchunks"),
                    vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_rparen"], sym("rchunks")]
                ],
                vec![sym("tailcall"), "rt_w1d_join_rev_chunks", sym("rchunks"), vec![sym("+"), sym("tot"), 1]]
            ]
        ]
    } else {
        noop
    };
    let raws_arm = if ((al_truthy(&(caps.get("has-f64s"))) || al_truthy(&(caps.get("has-i64s")))) &&
            (!rt_set.get("rt_w1d_i64_to_val").is_none())) {
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
            vec![
                sym("let"),
                vec![
                    vec![sym("n"), sym("i64"), vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8], 3]],
                    vec![
                        sym("rchunks"),
                        sym("val"),
                        vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_vec_open"], vec![None]]
                    ],
                    vec![sym("tot"), sym("i64"), 2],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("i"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("set!"),
                                sym("rchunks"),
                                vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_sp"], sym("rchunks")]
                            ],
                            vec![sym("set!"), sym("tot"), vec![sym("+"), sym("tot"), 1]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("oc"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("x")], 5]],
                            vec![
                                sym("el"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("i"), 0],
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("oc")], 8],
                                    if (al_truthy(&(caps.get("has-f64s"))) && (!rt_set.get("rt_f64_box").is_none())) {
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("sub"), 120],
                                            vec![
                                                sym("call"),
                                                "rt_f64_box",
                                                vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                                            ],
                                            vec![
                                                sym("call"),
                                                "rt_w1d_i64_to_val",
                                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                                            ]
                                        ]
                                    } else {
                                        vec![
                                            sym("call"),
                                            "rt_w1d_i64_to_val",
                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                                        ]
                                    }
                                ]
                            ],
                            vec![sym("es"), sym("val"), vec![sym("call"), "rt_b_format_sexp", sym("el")]]
                        ],
                        vec![sym("set!"), sym("rchunks"), vec![sym("call"), "rt_b_cons", sym("es"), sym("rchunks")]],
                        vec![
                            sym("set!"),
                            sym("tot"),
                            vec![
                                sym("+"),
                                sym("tot"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("es")], 2]],
                                    8
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("rchunks"),
                    vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_rparen"], sym("rchunks")]
                ],
                vec![sym("tailcall"), "rt_w1d_join_rev_chunks", sym("rchunks"), vec![sym("+"), sym("tot"), 1]]
            ]
        ]
    } else {
        noop
    };
    vec![
        sym("routine"),
        "rt_w1d_fmt_inner",
        vec![vec![sym("x"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
            ],
            vec![sym("if"), vec![sym("=="), sym("w"), 7], vec![sym("ret"), vec![sym("data"), "rt_d_nil"]]],
            vec![
                sym("if"),
                vec![sym("=="), sym("w"), vec![sym("val->i64"), vec![sym("true")]]],
                vec![sym("ret"), vec![sym("data"), "rt_d_t"]]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("tg"), 0], vec![sym("=="), sym("tg"), 6]],
                vec![sym("tailcall"), "rt_b_number_to_string", sym("x")]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 2],
                vec![sym("tailcall"), "rt_w1d_quote_bytes", sym("x"), 0]
            ],
            sym_arm,
            vec![sym("if"), vec![sym("=="), sym("tg"), 4], vec![sym("ret"), vec![sym("data"), "rt_d_clo_str"]]],
            vec![sym("if"), vec![sym("=="), sym("tg"), 1], vec![sym("tailcall"), "rt_w1d_fmt_list", sym("x")]],
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 5],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("op_i"), sym("i64"), vec![sym("-"), sym("w"), 5]],
                        vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], 0]],
                        vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
                    ],
                    f64_arm,
                    slc_arm,
                    map_arm,
                    i64v_arm,
                    f64v_arm,
                    f32v_arm,
                    i32v_arm,
                    u8v_arm,
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 176],
                        vec![sym("ret"), vec![sym("data"), "rt_d_fmt_fut"]]
                    ],
                    eb_arm,
                    mb_arm,
                    pid_arm,
                    vec_arm,
                    raws_arm
                ]
            ],
            vec![sym("ret"), vec![sym("data"), "rt_d_obj_str"]]
        ]
    ]
}

/// Build one zero-float stub routine `(a val) (b val) -> val` raising `rt_err_not_num`.
// local
fn xa_be_wasm_diet_no_f64_one(nm: Val) -> Val {
    vec![
        sym("routine"),
        nm,
        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("call-void"), "rt_err_not_num"],
        vec![sym("ret"), vec![None]]
    ]
}

/// Zero-float stubs for `rt_b_f64_{add,sub,mul,div}` when `has-f64` is provably false.
// local
fn xa_be_wasm_diet_no_f64_arith(rt_set: Val) -> Val {
    let r0 = if (!rt_set.get("rt_b_f64_div").is_none()) {
        vec![xa_be_wasm_diet_no_f64_one("rt_b_f64_div")]
    } else {
        None
    };
    let r1 = if (!rt_set.get("rt_b_f64_mul").is_none()) {
        cons(xa_be_wasm_diet_no_f64_one("rt_b_f64_mul"), r0)
    } else {
        r0
    };
    let r2 = if (!rt_set.get("rt_b_f64_sub").is_none()) {
        cons(xa_be_wasm_diet_no_f64_one("rt_b_f64_sub"), r1)
    } else {
        r1
    };
    if (!rt_set.get("rt_b_f64_add").is_none()) {
        cons(xa_be_wasm_diet_no_f64_one("rt_b_f64_add"), r2)
    } else {
        r2
    }
}

/// Compact HAMT map entrypoints delegating to the generic `rt_w1d_map_put_slow` / `rt_w1d_map_find_slow` routines,
/// dropping ~16 KiB of duplicated 2-level unrolled native-x64 HAMT specializations while keeping exact semantics.
// local
fn xa_be_wasm_diet_hamt_routines(rt_set: Val) -> Val {
    let has_err = (!rt_set.get("rt_w1d_err_not_map_val").is_none());
    let p0 = if (al_truthy(&(has_err)) && (!rt_set.get("rt_w1d_map_put_slow").is_none())) {
        vec![
            vec![
                sym("routine"),
                "rt_w1d_map_put_unchecked",
                vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
            ],
            vec![
                sym("routine"),
                "rt_b_map_put",
                vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("m")]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                            vec![
                                sym("!="),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                    248
                                ],
                                168
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
                    ],
                    vec![sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
                ]
            ],
            vec![
                sym("routine"),
                "rt_fbip_map_put",
                vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("tailcall"), "rt_b_map_put", sym("m"), sym("k"), sym("v")]
            ]
        ]
    } else {
        None
    };
    let g0 = if (al_truthy(&(has_err)) && (!rt_set.get("rt_w1d_map_find_slow").is_none())) {
        vec![
            vec![
                sym("routine"),
                "rt_b_map_get_raw",
                vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("r"),
                            sym("val"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("r")], 7], vec![sym("ret"), vec![None]]],
                    vec![sym("tailcall"), "rt_w1d_map_find_slow", sym("r"), sym("k"), 1]
                ]
            ],
            vec![
                sym("routine"),
                "rt_b_map_has_raw",
                vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("r"),
                            sym("val"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("r")], 7], vec![sym("ret"), vec![None]]],
                    vec![sym("tailcall"), "rt_w1d_map_find_slow", sym("r"), sym("k"), 2]
                ]
            ],
            vec![
                sym("routine"),
                "rt_b_map_get",
                vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("m")]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 248],
                                168
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
                    ],
                    vec![sym("tailcall"), "rt_b_map_get_raw", sym("m"), sym("k")]
                ]
            ],
            vec![
                sym("routine"),
                "rt_b_map_has",
                vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("m")]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 248],
                                168
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
                    ],
                    vec![sym("tailcall"), "rt_b_map_has_raw", sym("m"), sym("k")]
                ]
            ]
        ]
    } else {
        None
    };
    xa_append_fast(p0, g0)
}

/// Build one typed-vector comparison arm for `rt_w1d_key_cmp_atom` (gated on `cap-k` in `caps`).
// local
fn xa_be_wasm_diet_cmp_vec_arm(caps: Val, cap_k: Val, rank: Val, step: Val) -> Val {
    if (!al_truthy(&(caps.get(cap_k)))) {
        vec![sym("set!"), sym("ra"), sym("ra")]
    } else {
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), rank],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("oa"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 5]]
                    ],
                    vec![
                        sym("ob"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 5]]
                    ],
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), sym("oa"), 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), sym("ob"), 8]]
                ],
                vec![sym("if"), vec![sym("<"), sym("la"), sym("lb")], vec![sym("ret"), -1]],
                vec![sym("if"), vec![sym(">"), sym("la"), sym("lb")], vec![sym("ret"), 1]],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("la")],
                        step,
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    }
}

/// Subtype-pruned `rt_w1d_key_cmp_atom` omitting unconstructible vector/slice/float/symbol arms and avoiding `rt_b_str`
/// on rank-10 atoms when `has-pid` is false (`#<fn>` < `#<future>` < `#<obj>` matches `rt_b_str` order exactly).
// local
fn xa_be_wasm_diet_key_cmp_atom_routine(caps: Val) -> Val {
    let noop = vec![sym("set!"), sym("ra"), sym("ra")];
    vec![
        sym("routine"),
        "rt_w1d_key_cmp_atom",
        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("ra"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), 0],
            vec![sym("tailcall"), "rt_w1d_cmp_num", sym("a"), sym("b")]
        ],
        if al_truthy(&(caps.get("has-f64"))) {
            vec![
                sym("if"),
                vec![sym("=="), sym("ra"), 1],
                vec![
                    sym("tailcall"),
                    "rt_w1d_cmp_f64",
                    vec![
                        sym("load"),
                        sym("f64"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 5]],
                        8
                    ],
                    vec![
                        sym("load"),
                        sym("f64"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 5]],
                        8
                    ]
                ]
            ]
        } else {
            noop
        },
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), 2],
            vec![sym("tailcall"), "rt_w1d_cmp_str", sym("a"), sym("b")]
        ],
        if al_truthy(&(caps.get("uses-syms"))) {
            vec![
                sym("if"),
                vec![sym("=="), sym("ra"), 3],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("sa"), sym("val"), vec![sym("call"), "rt_b_symbol_to_string", sym("a")]],
                        vec![sym("sb"), sym("val"), vec![sym("call"), "rt_b_symbol_to_string", sym("b")]]
                    ],
                    vec![sym("tailcall"), "rt_w1d_cmp_str", sym("sa"), sym("sb")]
                ]
            ]
        } else {
            noop
        },
        vec![sym("if"), vec![sym("=="), sym("ra"), 4], vec![sym("ret"), 0]],
        if al_truthy(&(caps.get("has-slice"))) {
            vec![
                sym("if"),
                vec![sym("=="), sym("ra"), 8],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("oa"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 5]]
                        ],
                        vec![
                            sym("ob"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 5]]
                        ],
                        vec![sym("sa"), sym("val"), vec![sym("load"), sym("val"), sym("oa"), 8]],
                        vec![sym("sb"), sym("val"), vec![sym("load"), sym("val"), sym("ob"), 8]]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_cmp_bytes",
                        vec![
                            sym("+"),
                            vec![sym("-"), vec![sym("val->i64"), sym("sa")], 2],
                            vec![sym("+"), 16, vec![sym("load"), sym("i64"), sym("oa"), 16]]
                        ],
                        vec![sym("load"), sym("i64"), sym("oa"), 24],
                        vec![
                            sym("+"),
                            vec![sym("-"), vec![sym("val->i64"), sym("sb")], 2],
                            vec![sym("+"), 16, vec![sym("load"), sym("i64"), sym("ob"), 16]]
                        ],
                        vec![sym("load"), sym("i64"), sym("ob"), 24]
                    ]
                ]
            ]
        } else {
            noop
        },
        xa_be_wasm_diet_cmp_vec_arm(caps, "has-i64v", 9, vec![
            sym("let"),
            vec![
                vec![sym("va"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("oa"), sym("i"), 8, 16]],
                vec![sym("vb"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("ob"), sym("i"), 8, 16]]
            ],
            vec![sym("if"), vec![sym("<"), sym("va"), sym("vb")], vec![sym("ret"), -1]],
            vec![sym("if"), vec![sym(">"), sym("va"), sym("vb")], vec![sym("ret"), 1]]
        ]),
        xa_be_wasm_diet_cmp_vec_arm(caps, "has-f64v", 11, vec![
            sym("let"),
            vec![
                vec![
                    sym("cf"),
                    sym("i64"),
                    vec![
                        sym("call"),
                        "rt_w1d_cmp_f64",
                        vec![sym("loadx"), sym("f64"), sym("oa"), sym("i"), 8, 16],
                        vec![sym("loadx"), sym("f64"), sym("ob"), sym("i"), 8, 16]
                    ]
                ]
            ],
            vec![sym("if"), vec![sym("!="), sym("cf"), 0], vec![sym("ret"), sym("cf")]]
        ]),
        xa_be_wasm_diet_cmp_vec_arm(caps, "has-f32v", 12, vec![
            sym("let"),
            vec![
                vec![
                    sym("cf"),
                    sym("i64"),
                    vec![
                        sym("call"),
                        "rt_w1d_cmp_f64",
                        vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("oa"), sym("i"), 4, 16]],
                        vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("ob"), sym("i"), 4, 16]]
                    ]
                ]
            ],
            vec![sym("if"), vec![sym("!="), sym("cf"), 0], vec![sym("ret"), sym("cf")]]
        ]),
        xa_be_wasm_diet_cmp_vec_arm(caps, "has-i32v", 13, vec![
            sym("let"),
            vec![
                vec![
                    sym("va"),
                    sym("i64"),
                    vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("oa"), sym("i"), 4, 16]]
                ],
                vec![
                    sym("vb"),
                    sym("i64"),
                    vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("ob"), sym("i"), 4, 16]]
                ]
            ],
            vec![sym("if"), vec![sym("<"), sym("va"), sym("vb")], vec![sym("ret"), -1]],
            vec![sym("if"), vec![sym(">"), sym("va"), sym("vb")], vec![sym("ret"), 1]]
        ]),
        xa_be_wasm_diet_cmp_vec_arm(caps, "has-u8v", 14, vec![
            sym("let"),
            vec![
                vec![
                    sym("va"),
                    sym("i64"),
                    vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), sym("oa"), sym("i"), 1, 16]]
                ],
                vec![
                    sym("vb"),
                    sym("i64"),
                    vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), sym("ob"), sym("i"), 1, 16]]
                ]
            ],
            vec![sym("if"), vec![sym("<"), sym("va"), sym("vb")], vec![sym("ret"), -1]],
            vec![sym("if"), vec![sym(">"), sym("va"), sym("vb")], vec![sym("ret"), 1]]
        ]),
        if al_truthy(&(caps.get("has-pid"))) {
            vec![
                sym("let*"),
                vec![
                    vec![sym("sa"), sym("val"), vec![sym("call"), "rt_b_str", sym("a")]],
                    vec![sym("sb"), sym("val"), vec![sym("call"), "rt_b_str", sym("b")]]
                ],
                vec![sym("tailcall"), "rt_w1d_cmp_str", sym("sa"), sym("sb")]
            ]
        } else {
            vec![
                sym("let*"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                    vec![sym("ta"), sym("i64"), vec![sym("and"), sym("wa"), 7]],
                    vec![sym("tb"), sym("i64"), vec![sym("and"), sym("wb"), 7]],
                    vec![
                        sym("ka"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ta"), 4],
                            0,
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("ta"), 5],
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("and"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 5]], 0],
                                            248
                                        ],
                                        176
                                    ]
                                ],
                                1,
                                2
                            ]
                        ]
                    ],
                    vec![
                        sym("kb"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tb"), 4],
                            0,
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("tb"), 5],
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("and"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 0],
                                            248
                                        ],
                                        176
                                    ]
                                ],
                                1,
                                2
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("ka"), sym("kb")],
                        -1,
                        vec![sym("if"), vec![sym(">"), sym("ka"), sym("kb")], 1, 0]
                    ]
                ]
            ]
        }
    ]
}

/// Compact Wasm32 f32 dot/sum kernels without software FMA, preserving exact 16-acc tiled reduction parity for m >= 8.
/// Exact IEEE-754 parity: f32->f64(a)*f32->f64(b) has at most 48 significand bits (exact in f64), so fadd(fmul) == fma.
// local
fn xa_be_wasm_diet_f32_dot_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_f32_red_chunk",
            vec![
                vec![sym("a"), sym("val")],
                vec![sym("b"), sym("val")],
                vec![sym("start"), sym("i64")],
                vec![sym("m"), sym("i64")],
                vec![sym("has_avx"), sym("i64")],
                vec![sym("dot"), sym("i64")]
            ],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("pa"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 5], 16],
                                vec![sym("shl"), sym("start"), 2]
                            ]
                        ]
                    ],
                    vec![
                        sym("pb"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 5], 16],
                                vec![sym("shl"), sym("start"), 2]
                            ]
                        ]
                    ],
                    vec![sym("k"), sym("i64"), 0],
                    vec![sym("acc"), sym("f64"), vec![sym("f"), 0.0]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("m"), 8],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ys"), sym("ptr"), vec![sym("alloca"), 128]],
                            vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("m"), -16]],
                            vec![sym("j"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), 16],
                            vec![sym("storex"), sym("i64"), sym("ys"), sym("j"), 8, 0, 0],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("lim16")],
                            vec![sym("set!"), sym("j"), 0],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("dot"), 0],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), 16],
                                    vec![
                                        sym("storex"),
                                        sym("f64"),
                                        sym("ys"),
                                        sym("j"),
                                        8,
                                        0,
                                        vec![
                                            sym("fadd"),
                                            vec![
                                                sym("fmul"),
                                                vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("pa"), sym("j"), 4, 0]],
                                                vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("pb"), sym("j"), 4, 0]]
                                            ],
                                            vec![sym("loadx"), sym("f64"), sym("ys"), sym("j"), 8, 0]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), 16],
                                    vec![
                                        sym("storex"),
                                        sym("f64"),
                                        sym("ys"),
                                        sym("j"),
                                        8,
                                        0,
                                        vec![
                                            sym("fadd"),
                                            vec![sym("loadx"), sym("f64"), sym("ys"), sym("j"), 8, 0],
                                            vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("pa"), sym("j"), 4, 0]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ]
                            ],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 64]],
                            vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 64]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("y0"),
                                    sym("f64"),
                                    vec![
                                        sym("fadd"),
                                        vec![
                                            sym("fadd"),
                                            vec![sym("load"), sym("f64"), sym("ys"), 0],
                                            vec![sym("load"), sym("f64"), sym("ys"), 32]
                                        ],
                                        vec![
                                            sym("fadd"),
                                            vec![sym("load"), sym("f64"), sym("ys"), 64],
                                            vec![sym("load"), sym("f64"), sym("ys"), 96]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("y1"),
                                    sym("f64"),
                                    vec![
                                        sym("fadd"),
                                        vec![
                                            sym("fadd"),
                                            vec![sym("load"), sym("f64"), sym("ys"), 8],
                                            vec![sym("load"), sym("f64"), sym("ys"), 40]
                                        ],
                                        vec![
                                            sym("fadd"),
                                            vec![sym("load"), sym("f64"), sym("ys"), 72],
                                            vec![sym("load"), sym("f64"), sym("ys"), 104]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("y2"),
                                    sym("f64"),
                                    vec![
                                        sym("fadd"),
                                        vec![
                                            sym("fadd"),
                                            vec![sym("load"), sym("f64"), sym("ys"), 16],
                                            vec![sym("load"), sym("f64"), sym("ys"), 48]
                                        ],
                                        vec![
                                            sym("fadd"),
                                            vec![sym("load"), sym("f64"), sym("ys"), 80],
                                            vec![sym("load"), sym("f64"), sym("ys"), 112]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("y3"),
                                    sym("f64"),
                                    vec![
                                        sym("fadd"),
                                        vec![
                                            sym("fadd"),
                                            vec![sym("load"), sym("f64"), sym("ys"), 24],
                                            vec![sym("load"), sym("f64"), sym("ys"), 56]
                                        ],
                                        vec![
                                            sym("fadd"),
                                            vec![sym("load"), sym("f64"), sym("ys"), 88],
                                            vec![sym("load"), sym("f64"), sym("ys"), 120]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("dot"), 0],
                                vec![
                                    sym("while"),
                                    vec![sym("<="), vec![sym("+"), sym("k"), 4], sym("m")],
                                    vec![
                                        sym("set!"),
                                        sym("y0"),
                                        vec![
                                            sym("fadd"),
                                            vec![
                                                sym("fmul"),
                                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]],
                                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 0]]
                                            ],
                                            sym("y0")
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("y1"),
                                        vec![
                                            sym("fadd"),
                                            vec![
                                                sym("fmul"),
                                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 4]],
                                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 4]]
                                            ],
                                            sym("y1")
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("y2"),
                                        vec![
                                            sym("fadd"),
                                            vec![
                                                sym("fmul"),
                                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 8]],
                                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 8]]
                                            ],
                                            sym("y2")
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("y3"),
                                        vec![
                                            sym("fadd"),
                                            vec![
                                                sym("fmul"),
                                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 12]],
                                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 12]]
                                            ],
                                            sym("y3")
                                        ]
                                    ],
                                    vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 16]],
                                    vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 16]],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 4]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<="), vec![sym("+"), sym("k"), 4], sym("m")],
                                    vec![
                                        sym("set!"),
                                        sym("y0"),
                                        vec![sym("fadd"), sym("y0"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]]]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("y1"),
                                        vec![sym("fadd"), sym("y1"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 4]]]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("y2"),
                                        vec![sym("fadd"), sym("y2"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 8]]]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("y3"),
                                        vec![sym("fadd"), sym("y3"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 12]]]
                                    ],
                                    vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 16]],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 4]]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("acc"),
                                vec![
                                    sym("fadd"),
                                    vec![sym("fadd"), vec![sym("fadd"), vec![sym("fadd"), sym("acc"), sym("y0")], sym("y1")], sym("y2")],
                                    sym("y3")
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("dot"), 0],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("m")],
                        vec![
                            sym("set!"),
                            sym("acc"),
                            vec![
                                sym("fadd"),
                                sym("acc"),
                                vec![
                                    sym("fmul"),
                                    vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]],
                                    vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 0]]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 4]],
                        vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 4]],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("m")],
                        vec![
                            sym("set!"),
                            sym("acc"),
                            vec![sym("fadd"), sym("acc"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]]]
                        ],
                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 4]],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_f32_dot32_sc",
            vec![vec![sym("qp"), sym("i64")], vec![sym("rp"), sym("i64")], vec![sym("dim"), sym("i64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("acc"), sym("ptr"), vec![sym("alloca"), 128]],
                    vec![sym("pq"), sym("ptr"), vec![sym("i64->ptr"), sym("qp")]],
                    vec![sym("pr"), sym("ptr"), vec![sym("i64->ptr"), sym("rp")]],
                    vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("dim"), -16]],
                    vec![sym("j"), sym("i64"), 0],
                    vec![sym("k"), sym("i64"), 0],
                    vec![sym("d"), sym("f64"), vec![sym("f"), 0.0]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), 16],
                    vec![sym("storex"), sym("f64"), sym("acc"), sym("j"), 8, 0, vec![sym("f"), 0.0]],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("k"), sym("lim16")],
                    vec![sym("set!"), sym("j"), 0],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), 16],
                        vec![
                            sym("storex"),
                            sym("f64"),
                            sym("acc"),
                            sym("j"),
                            8,
                            0,
                            vec![
                                sym("f32->f64"),
                                vec![
                                    sym("f64->f32"),
                                    vec![
                                        sym("fadd"),
                                        vec![
                                            sym("fmul"),
                                            vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("pq"), sym("j"), 4, 0]],
                                            vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("pr"), sym("j"), 4, 0]]
                                        ],
                                        vec![sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8, 0]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                    ],
                    vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 64]],
                    vec![sym("set!"), sym("pr"), vec![sym("ptr+"), sym("pr"), 64]],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("dim")],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("j"), 0],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), 8],
                            vec![
                                sym("storex"),
                                sym("f64"),
                                sym("acc"),
                                sym("j"),
                                8,
                                0,
                                vec![
                                    sym("f32->f64"),
                                    vec![
                                        sym("f64->f32"),
                                        vec![
                                            sym("fadd"),
                                            vec![
                                                sym("fmul"),
                                                vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("pq"), sym("j"), 4, 0]],
                                                vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("pr"), sym("j"), 4, 0]]
                                            ],
                                            vec![sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8, 0]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ],
                        vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 32]],
                        vec![sym("set!"), sym("pr"), vec![sym("ptr+"), sym("pr"), 32]],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                    ]
                ],
                vec![sym("set!"), sym("j"), 0],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), 8],
                    vec![
                        sym("storex"),
                        sym("f64"),
                        sym("acc"),
                        sym("j"),
                        8,
                        0,
                        vec![
                            sym("f32->f64"),
                            vec![
                                sym("f64->f32"),
                                vec![
                                    sym("fadd"),
                                    vec![sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8, 0],
                                    vec![sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8, 64]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![
                    sym("set!"),
                    sym("d"),
                    vec![
                        sym("fadd"),
                        vec![
                            sym("fadd"),
                            vec![
                                sym("fadd"),
                                vec![sym("load"), sym("f64"), sym("acc"), 0],
                                vec![sym("load"), sym("f64"), sym("acc"), 32]
                            ],
                            vec![
                                sym("fadd"),
                                vec![sym("load"), sym("f64"), sym("acc"), 16],
                                vec![sym("load"), sym("f64"), sym("acc"), 48]
                            ]
                        ],
                        vec![
                            sym("fadd"),
                            vec![
                                sym("fadd"),
                                vec![sym("load"), sym("f64"), sym("acc"), 8],
                                vec![sym("load"), sym("f64"), sym("acc"), 40]
                            ],
                            vec![
                                sym("fadd"),
                                vec![sym("load"), sym("f64"), sym("acc"), 24],
                                vec![sym("load"), sym("f64"), sym("acc"), 56]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("k"), sym("dim")],
                    vec![
                        sym("set!"),
                        sym("d"),
                        vec![
                            sym("fadd"),
                            sym("d"),
                            vec![
                                sym("fmul"),
                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pq"), 0]],
                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pr"), 0]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 4]],
                    vec![sym("set!"), sym("pr"), vec![sym("ptr+"), sym("pr"), 4]],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                ],
                vec![sym("ret"), sym("d")]
            ]
        ]
    ]
}

/// Compact multi-block Wasm32 SHA-256 compressor (4x-unrolled rotr32 fused schedule, single exit wbuf wipe).
// local
fn xa_be_wasm_diet_compact_sha256_routine() -> Val {
    let stvars = vec![sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f"), sym("g"), sym("h")];
    let r0_3 = xa_air_rt_w1d_sha_rounds_loop(0, 4, None, stvars, None);
    let r_sched4 = xa_air_rt_w1d_sha_rounds_loop(0, 4, true, stvars, None);
    let swap4 = vec![
        sym("let"),
        vec![
            vec![sym("ta"), sym("i64"), sym("a")],
            vec![sym("tb"), sym("i64"), sym("b")],
            vec![sym("tc"), sym("i64"), sym("c")],
            vec![sym("td"), sym("i64"), sym("d")]
        ],
        vec![sym("set!"), sym("a"), sym("e")],
        vec![sym("set!"), sym("b"), sym("f")],
        vec![sym("set!"), sym("c"), sym("g")],
        vec![sym("set!"), sym("d"), sym("h")],
        vec![sym("set!"), sym("e"), sym("ta")],
        vec![sym("set!"), sym("f"), sym("tb")],
        vec![sym("set!"), sym("g"), sym("tc")],
        vec![sym("set!"), sym("h"), sym("td")]
    ];
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sha256_blocks_scalar",
            vec![vec![sym("st"), sym("ptr")], vec![sym("blk"), sym("i64")], vec![sym("nblks"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("<="), sym("nblks"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![
                    vec![sym("wbuf"), sym("ptr"), vec![sym("alloca"), 256]],
                    vec![
                        sym("kbase"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sha_k64"]]]
                    ],
                    vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("blk")]],
                    vec![sym("nrem"), sym("i64"), sym("nblks")],
                    vec![
                        sym("h0"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 0]]
                    ],
                    vec![
                        sym("h1"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 4]]
                    ],
                    vec![
                        sym("h2"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 8]]
                    ],
                    vec![
                        sym("h3"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 12]]
                    ],
                    vec![
                        sym("h4"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 16]]
                    ],
                    vec![
                        sym("h5"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 20]]
                    ],
                    vec![
                        sym("h6"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 24]]
                    ],
                    vec![
                        sym("h7"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 28]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("nrem"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("kptr"), sym("ptr"), sym("kbase")],
                            vec![sym("wp"), sym("ptr"), sym("wbuf")],
                            vec![sym("a"), sym("i64"), sym("h0")],
                            vec![sym("b"), sym("i64"), sym("h1")],
                            vec![sym("c"), sym("i64"), sym("h2")],
                            vec![sym("d"), sym("i64"), sym("h3")],
                            vec![sym("e"), sym("i64"), sym("h4")],
                            vec![sym("f"), sym("i64"), sym("h5")],
                            vec![sym("g"), sym("i64"), sym("h6")],
                            vec![sym("h"), sym("i64"), sym("h7")],
                            vec![sym("rem"), sym("i64"), 4]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("while"),
                                vec![sym(">"), sym("rem"), 0],
                                vec![
                                    sym("progn"),
                                    cons(
                                        sym("let"),
                                        cons(
                                            vec![
                                                vec![sym("q01"), sym("i64"), vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("bp"), 0]]],
                                                vec![sym("q23"), sym("i64"), vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("bp"), 8]]]
                                            ],
                                            r0_3
                                        )
                                    ),
                                    swap4,
                                    vec![sym("set!"), sym("bp"), vec![sym("ptr+"), sym("bp"), 16]],
                                    vec![sym("set!"), sym("wp"), vec![sym("ptr+"), sym("wp"), 16]],
                                    vec![sym("set!"), sym("kptr"), vec![sym("ptr+"), sym("kptr"), 32]],
                                    vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 1]]
                                ]
                            ],
                            vec![sym("set!"), sym("rem"), 12],
                            vec![
                                sym("while"),
                                vec![sym(">"), sym("rem"), 0],
                                cons(
                                    sym("progn"),
                                    append(
                                        r_sched4,
                                        vec![
                                            swap4,
                                            vec![sym("set!"), sym("wp"), vec![sym("ptr+"), sym("wp"), 16]],
                                            vec![sym("set!"), sym("kptr"), vec![sym("ptr+"), sym("kptr"), 32]],
                                            vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 1]]
                                        ]
                                    )
                                )
                            ],
                            vec![sym("set!"), sym("h0"), vec![sym("+"), sym("h0"), sym("a")]],
                            vec![sym("set!"), sym("h1"), vec![sym("+"), sym("h1"), sym("b")]],
                            vec![sym("set!"), sym("h2"), vec![sym("+"), sym("h2"), sym("c")]],
                            vec![sym("set!"), sym("h3"), vec![sym("+"), sym("h3"), sym("d")]],
                            vec![sym("set!"), sym("h4"), vec![sym("+"), sym("h4"), sym("e")]],
                            vec![sym("set!"), sym("h5"), vec![sym("+"), sym("h5"), sym("f")]],
                            vec![sym("set!"), sym("h6"), vec![sym("+"), sym("h6"), sym("g")]],
                            vec![sym("set!"), sym("h7"), vec![sym("+"), sym("h7"), sym("h")]],
                            vec![sym("set!"), sym("nrem"), vec![sym("-"), sym("nrem"), 1]]
                        ]
                    ]
                ],
                vec![sym("store"), sym("i32"), sym("st"), 0, vec![sym("trunc"), sym("i32"), sym("h0")]],
                vec![sym("store"), sym("i32"), sym("st"), 4, vec![sym("trunc"), sym("i32"), sym("h1")]],
                vec![sym("store"), sym("i32"), sym("st"), 8, vec![sym("trunc"), sym("i32"), sym("h2")]],
                vec![sym("store"), sym("i32"), sym("st"), 12, vec![sym("trunc"), sym("i32"), sym("h3")]],
                vec![sym("store"), sym("i32"), sym("st"), 16, vec![sym("trunc"), sym("i32"), sym("h4")]],
                vec![sym("store"), sym("i32"), sym("st"), 20, vec![sym("trunc"), sym("i32"), sym("h5")]],
                vec![sym("store"), sym("i32"), sym("st"), 24, vec![sym("trunc"), sym("i32"), sym("h6")]],
                vec![sym("store"), sym("i32"), sym("st"), 28, vec![sym("trunc"), sym("i32"), sym("h7")]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("wbase"), sym("i64"), vec![sym("ptr->i64"), sym("wbuf")]],
                        vec![sym("wi"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("wi"), 256],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("wbase"), sym("wi")]],
                            0,
                            0
                        ],
                        vec![sym("set!"), sym("wi"), vec![sym("+"), sym("wi"), 8]]
                    ]
                ],
                vec![sym("fence")],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Compact Wasm32 `rt_w1d_heap_down_max` and `rt_b_bytes_concat` under `--wasm-compact`.
// local
fn xa_be_wasm_diet_compact_heap_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_wasm_pair_lt",
            vec![
                vec![sym("k1"), sym("f64")],
                vec![sym("p1"), sym("f64")],
                vec![sym("k2"), sym("f64")],
                vec![sym("p2"), sym("f64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("f<"), sym("k1"), sym("k2")], vec![sym("ret"), 1]],
            vec![sym("if"), vec![sym("f<"), sym("k2"), sym("k1")], vec![sym("ret"), 0]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("a"),
                        sym("i64"),
                        vec![
                            sym("select"),
                            vec![sym("f-ord"), sym("k1"), sym("k1")],
                            vec![sym("f64->bits"), sym("k1")],
                            9223372036854775807
                        ]
                    ],
                    vec![
                        sym("b"),
                        sym("i64"),
                        vec![
                            sym("select"),
                            vec![sym("f-ord"), sym("k2"), sym("k2")],
                            vec![sym("f64->bits"), sym("k2")],
                            9223372036854775807
                        ]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("a"),
                    vec![sym("xor"), sym("a"), vec![sym("shr"), vec![sym("sar"), sym("a"), 63], 1]]
                ],
                vec![
                    sym("set!"),
                    sym("b"),
                    vec![sym("xor"), sym("b"), vec![sym("shr"), vec![sym("sar"), sym("b"), 63], 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("a"), sym("b")],
                    vec![sym("ret"), vec![sym("select"), vec![sym("<"), sym("a"), sym("b")], 1, 0]]
                ],
                vec![
                    sym("set!"),
                    sym("a"),
                    vec![
                        sym("select"),
                        vec![sym("f-ord"), sym("p1"), sym("p1")],
                        vec![sym("f64->bits"), sym("p1")],
                        9223372036854775807
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("b"),
                    vec![
                        sym("select"),
                        vec![sym("f-ord"), sym("p2"), sym("p2")],
                        vec![sym("f64->bits"), sym("p2")],
                        9223372036854775807
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("a"),
                    vec![sym("xor"), sym("a"), vec![sym("shr"), vec![sym("sar"), sym("a"), 63], 1]]
                ],
                vec![
                    sym("set!"),
                    sym("b"),
                    vec![sym("xor"), sym("b"), vec![sym("shr"), vec![sym("sar"), sym("b"), 63], 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("a"), sym("b")],
                    vec![sym("ret"), vec![sym("select"), vec![sym("<"), sym("a"), sym("b")], 1, 0]]
                ],
                vec![sym("set!"), sym("a"), vec![sym("f64->bits"), sym("k1")]],
                vec![sym("set!"), sym("b"), vec![sym("f64->bits"), sym("k2")]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("a"), sym("b")],
                    vec![sym("ret"), vec![sym("select"), vec![sym("<"), sym("a"), sym("b")], 1, 0]]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("select"),
                        vec![sym("<"), vec![sym("f64->bits"), sym("p1")], vec![sym("f64->bits"), sym("p2")]],
                        1,
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_heap_down_max",
            vec![
                vec![sym("h"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("i"), sym("i64")],
                vec![sym("key"), sym("f64")],
                vec![sym("pay"), sym("f64")],
                vec![sym("e"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("pe"), sym("i64"), vec![sym("+"), sym("h"), vec![sym("shl"), sym("n"), 4]]],
                    vec![sym("dh"), sym("i64"), vec![sym("-"), 16, sym("h")]],
                    vec![sym("pj"), sym("i64"), vec![sym("+"), sym("h"), vec![sym("shl"), sym("i"), 4]]],
                    vec![sym("pl"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("pj"), sym("pj")], sym("dh")]],
                    vec![sym("x"), sym("f64"), sym("key")],
                    vec![sym("y"), sym("f64"), sym("pay")],
                    vec![sym("left"), sym("i64"), sym("e")]
                ],
                vec![
                    sym("while"),
                    vec![sym(">="), sym("left"), 0],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("pl"), sym("pe")],
                        vec![
                            sym("let"),
                            vec![vec![sym("pc"), sym("i64"), sym("pl")]],
                            vec![
                                sym("if"),
                                vec![sym("u<"), vec![sym("+"), sym("pl"), 16], sym("pe")],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("call"),
                                            "rt_wasm_pair_lt",
                                            vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pl")], 0],
                                            vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pl")], 8],
                                            vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pl")], 16],
                                            vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pl")], 24]
                                        ],
                                        0
                                    ],
                                    vec![sym("set!"), sym("pc"), vec![sym("+"), sym("pl"), 16]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("ck"), sym("f64"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pc")], 0]],
                                    vec![sym("cp"), sym("f64"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pc")], 8]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("call"), "rt_wasm_pair_lt", sym("x"), sym("y"), sym("ck"), sym("cp")], 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("f64"), vec![sym("i64->ptr"), sym("pj")], 0, sym("ck")],
                                        vec![sym("store"), sym("f64"), vec![sym("i64->ptr"), sym("pj")], 8, sym("cp")],
                                        vec![sym("set!"), sym("pj"), sym("pc")],
                                        vec![sym("set!"), sym("pl"), vec![sym("+"), vec![sym("+"), sym("pc"), sym("pc")], sym("dh")]]
                                    ],
                                    vec![sym("set!"), sym("pl"), sym("pe")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("f64"), vec![sym("i64->ptr"), sym("pj")], 0, sym("x")],
                    vec![sym("store"), sym("f64"), vec![sym("i64->ptr"), sym("pj")], 8, sym("y")],
                    vec![sym("set!"), sym("left"), vec![sym("-"), sym("left"), 1]],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("left"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("pe"), vec![sym("-"), sym("pe"), 16]],
                            vec![sym("set!"), sym("pj"), vec![sym("-"), 16, sym("dh")]],
                            vec![sym("set!"), sym("x"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pe")], 0]],
                            vec![sym("set!"), sym("y"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pe")], 8]],
                            vec![
                                sym("store"),
                                sym("f64"),
                                vec![sym("i64->ptr"), sym("pe")],
                                0,
                                vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pj")], 0]
                            ],
                            vec![
                                sym("store"),
                                sym("f64"),
                                vec![sym("i64->ptr"), sym("pe")],
                                8,
                                vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pj")], 8]
                            ],
                            vec![sym("set!"), sym("pl"), vec![sym("+"), sym("pj"), 16]]
                        ]
                    ]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_concat",
            vec![vec![sym("lst"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("lst")]],
                    vec![sym("tot"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("cur"), 7],
                    vec![
                        sym("ret"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_empty_str"]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("cur"), 7], 1],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_pair"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16],
                        7
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("hd"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("hd"), 7], 2],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), sym("hd")]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 7],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("cur"), 7], 1],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_pair"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("hd"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("hd"), 7], 2],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("set!"),
                            sym("tot"),
                            vec![
                                sym("+"),
                                sym("tot"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("hd"), 2]], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("tot"), 0],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_str_big_val"], vec![sym("ret"), vec![None]]]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("cur"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tot"), 0],
                    vec![
                        sym("ret"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_empty_str"]], 0]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("tot")]],
                        vec![
                            sym("dp"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                        ],
                        vec![sym("c2"), sym("i64"), vec![sym("val->i64"), sym("lst")]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("c2"), 7],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("hd"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("c2"), 1]], 8]
                                ],
                                vec![
                                    sym("sl"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("hd"), 2]], 8]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("sl"), 0],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("dp")],
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), sym("hd"), 2], 16]],
                                    sym("sl")
                                ]
                            ],
                            vec![sym("set!"), sym("dp"), vec![sym("+"), sym("dp"), sym("sl")]],
                            vec![
                                sym("set!"),
                                sym("c2"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("c2"), 1]], 16]
                            ]
                        ]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// Build one `rt_alloc_vecK_wasm` routine form for `k` slots (`params` = `(a b ...)`).
// local
fn xa_be_wasm_diet_mk_alloc_vec_rt(k: Val, params: Val) -> Val {
    let sz = al_wrap((16 + al_wrap((8 * k))));
    let hdr = (al_wrap((sz << 8)) | 104);
    let pds = xa_be_wasm_diet_val_params(params, None);
    let sts = xa_be_wasm_diet_vec_stores(params, 16, None);
    vec![
        sym("routine"),
        concat("rt_alloc_vec", concat(k.to_string(), "_wasm")),
        pds,
        sym("->"),
        vec![sym("val")],
        cons(
            sym("let*"),
            cons(
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sz]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                cons(
                    vec![sym("store"), sym("i64"), sym("pp"), 0, hdr],
                    cons(
                        vec![sym("store"), sym("i64"), sym("pp"), 8, k],
                        xa_append_fast(sts, vec![vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]])
                    )
                )
            )
        )
    ]
}

/// Wrap parameter symbol list `ps` into `((p val) ...)` declarations.
// local
fn xa_be_wasm_diet_val_params(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_diet_val_params(tail(ps), cons(vec![head(ps), sym("val")], acc))
    }
}

/// Emit `(store val pp off p)` forms for each symbol in `ps`.
// local
fn xa_be_wasm_diet_vec_stores(ps: Val, off: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_diet_vec_stores(tail(ps), al_wrap((off + 8)), cons(vec![sym("store"), sym("val"), sym("pp"), off, head(ps)], acc))
    }
}

/// Build deduplicated `rt_tvec_set_<tag>_wasm` + `rt_b_<tag>_vec_set` + `rt_fbip_<tag>_vec_set` routines.
// local
fn xa_be_wasm_diet_mk_tvec_set(tag: Val, sub: Val, err_fn: Val, conv_ty: Val, conv_fn: Val, st_ty: Val, stride: Val, st_expr: Val) -> Val {
    let wnm = concat("rt_tvec_set_", concat(tag, "_wasm"));
    vec![
        vec![
            sym("routine"),
            wnm,
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("idx"), sym("val")],
                vec![sym("val_v"), sym("val")],
                vec![sym("uniq"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ],
                            sub
                        ]
                    ],
                    vec![sym("tailcall"), err_fn, sym("w")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("i"), 0],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("n")]]
                    ],
                    vec![sym("if"), vec![sym("u>="), sym("i"), sym("n")], vec![sym("tailcall"), "rt_prim_oob_val"]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cv"), conv_ty, vec![sym("call"), conv_fn, sym("val_v")]],
                            vec![
                                sym("c"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("uniq"), 0],
                                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                        vec![
                                            sym("!="),
                                            vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                            0
                                        ]
                                    ],
                                    sym("v"),
                                    vec![sym("call"), "rt_tvec_copy_wasm", sym("v")]
                                ]
                            ]
                        ],
                        vec![
                            sym("storex"),
                            st_ty,
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("c")], 5]],
                            sym("i"),
                            stride,
                            16,
                            st_expr
                        ],
                        vec![sym("ret"), sym("c")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            concat("rt_b_", concat(tag, "_vec_set")),
            vec![vec![sym("v"), sym("val")], vec![sym("idx"), sym("val")], vec![sym("val_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), wnm, sym("v"), sym("idx"), sym("val_v"), 0]
        ],
        vec![
            sym("routine"),
            concat("rt_fbip_", concat(tag, "_vec_set")),
            vec![vec![sym("v"), sym("val")], vec![sym("idx"), sym("val")], vec![sym("val_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), wnm, sym("v"), sym("idx"), sym("val_v"), 1]
        ]
    ]
}

/// Compact Wasm32 fixed-size vec allocators and deduplicated `rt_b_*` / `rt_fbip_*` typed-vector setters under `--wasm-compact`.
// local
fn xa_be_wasm_diet_compact_vec_routines() -> Val {
    xa_append_fast(
        vec![
            xa_be_wasm_diet_mk_alloc_vec_rt(1, vec![sym("a")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(2, vec![sym("a"), sym("b")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(3, vec![sym("a"), sym("b"), sym("c")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(4, vec![sym("a"), sym("b"), sym("c"), sym("d")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(5, vec![sym("a"), sym("b"), sym("c"), sym("d"), sym("e")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(6, vec![sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(7, vec![sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f"), sym("g")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(8, vec![sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f"), sym("g"), sym("h")]),
            vec![
                sym("routine"),
                "rt_tvec_copy_wasm",
                vec![vec![sym("v"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("totb"),
                            sym("i64"),
                            vec![
                                sym("shr"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                    0
                                ],
                                8
                            ]
                        ],
                        vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), sym("p")],
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                        sym("totb")
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("p")],
                        0,
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0], -5]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                ]
            ]
        ],
        xa_append_fast(
            xa_be_wasm_diet_mk_tvec_set("f32", 88, "rt_w1d_err_not_f32v_val", sym("i32"), "rt_w1d_val_to_f32_bits", sym("i32"), 4, sym("cv")),
            xa_append_fast(
                xa_be_wasm_diet_mk_tvec_set("i32", 184, "rt_w1d_err_not_i32v_val", sym("i64"), "rt_w1d_val_to_i32", sym("i32"), 4, vec![sym("trunc"), sym("i32"), sym("cv")]),
                xa_be_wasm_diet_mk_tvec_set("u8", 248, "rt_w1d_err_not_u8v_val", sym("i64"), "rt_w1d_val_to_u8", sym("i8"), 1, vec![sym("trunc"), sym("i8"), sym("cv")])
            )
        )
    )
}

/// Compact deduplicated FBIP beam and vector-batch entrypoints (in-place when unique, copy otherwise without pulling `rt_b_*`).
// local
fn xa_be_wasm_diet_compact_fbip_beam_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_fbip_f64_beam_reset",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("beam_v"), sym("val")],
                vec![sym("k_v"), sym("val")],
                vec![sym("a_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("call"), "rt_w1d_beam_reset_chk", sym("s"), sym("beam_v"), sym("k_v"), sym("a_v")],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("c"),
                        sym("val"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                            sym("s"),
                            vec![sym("call"), "rt_w1d_f64v_copy", sym("s")]
                        ]
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_beam_reset_run",
                    vec![sym("val->i64"), sym("c")],
                    vec![sym("sar"), vec![sym("val->i64"), sym("beam_v")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("k_v")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("a_v")], 3]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_f64_beam_merge",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("ko_v"), sym("val")],
                vec![sym("ids"), sym("val")],
                vec![sym("io_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("beam_v"), sym("val")],
                vec![sym("skip"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
                        sym("call"),
                        "rt_w1d_beam_merge_chk",
                        sym("s"),
                        sym("ko_v"),
                        sym("ids"),
                        sym("io_v"),
                        sym("cnt_v"),
                        sym("beam_v"),
                        sym("skip")
                    ],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("c"),
                        sym("val"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                            sym("s"),
                            vec![sym("call"), "rt_w1d_f64v_copy", sym("s")]
                        ]
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_beam_merge_run",
                    vec![sym("val->i64"), sym("c")],
                    vec![sym("sar"), vec![sym("val->i64"), sym("ko_v")], 3],
                    vec![sym("val->i64"), sym("ids")],
                    vec![sym("sar"), vec![sym("val->i64"), sym("io_v")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("beam_v")], 3],
                    vec![sym("val->i64"), sym("skip")]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_f64_beam_sort",
            vec![vec![sym("s"), sym("val")], vec![sym("beam_v"), sym("val")], vec![sym("m_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("m_v")], 7], 0],
                    vec![sym("<"), vec![sym("val->i64"), sym("m_v")], 0]
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("c"),
                        sym("val"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                            sym("s"),
                            vec![sym("call"), "rt_w1d_f64v_copy", sym("s")]
                        ]
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_beam_sort_run",
                    vec![sym("val->i64"), sym("c")],
                    vec![sym("sar"), vec![sym("val->i64"), sym("beam_v")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("m_v")], 3]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_f32_beam_step",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("b_v"), sym("val")],
                vec![sym("q"), sym("val")],
                vec![sym("fl"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("v"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("skip"), sym("val")],
                vec![sym("sl_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("lim"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_w1d_beam_step_chk",
                            sym("s"),
                            sym("b_v"),
                            sym("q"),
                            sym("fl"),
                            sym("rs_v"),
                            sym("v"),
                            sym("off_v"),
                            sym("cnt_v"),
                            sym("skip"),
                            sym("sl_v")
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("<"), sym("lim"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("c"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                                sym("s"),
                                vec![sym("call"), "rt_w1d_f64v_copy", sym("s")]
                            ]
                        ]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_beam_step_run",
                        vec![sym("val->i64"), sym("c")],
                        vec![sym("sar"), vec![sym("val->i64"), sym("b_v")], 3],
                        vec![sym("val->i64"), sym("q")],
                        vec![sym("val->i64"), sym("fl")],
                        vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3],
                        vec![sym("val->i64"), sym("v")],
                        vec![sym("sar"), vec![sym("val->i64"), sym("off_v")], 3],
                        vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                        vec![sym("val->i64"), sym("skip")],
                        vec![sym("sar"), vec![sym("val->i64"), sym("sl_v")], 3]
                    ],
                    vec![sym("ret"), sym("c")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_f32_beam_search",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("b_v"), sym("val")],
                vec![sym("q"), sym("val")],
                vec![sym("fl"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("g"), sym("val")],
                vec![sym("gb_v"), sym("val")],
                vec![sym("gs_v"), sym("val")],
                vec![sym("skip"), sym("val")],
                vec![sym("sl_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("lim"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_w1d_beam_search_chk",
                            sym("s"),
                            sym("b_v"),
                            sym("q"),
                            sym("fl"),
                            sym("rs_v"),
                            sym("g"),
                            sym("gb_v"),
                            sym("gs_v"),
                            sym("skip"),
                            sym("sl_v")
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("<"), sym("lim"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("c"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                                sym("s"),
                                vec![sym("call"), "rt_w1d_f64v_copy", sym("s")]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                "rt_w1d_beam_search_run",
                                vec![sym("val->i64"), sym("c")],
                                vec![sym("sar"), vec![sym("val->i64"), sym("b_v")], 3],
                                vec![sym("val->i64"), sym("q")],
                                vec![sym("val->i64"), sym("fl")],
                                vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3],
                                vec![sym("val->i64"), sym("g")],
                                vec![sym("sar"), vec![sym("val->i64"), sym("gb_v")], 3],
                                vec![sym("sar"), vec![sym("val->i64"), sym("gs_v")], 3],
                                vec![sym("val->i64"), sym("skip")],
                                vec![sym("sar"), vec![sym("val->i64"), sym("sl_v")], 3],
                                sym("lim")
                            ],
                            0
                        ],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![sym("ret"), sym("c")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_f32_vec_dot_batch",
            vec![
                vec![sym("q"), sym("val")],
                vec![sym("fl"), sym("val")],
                vec![sym("dim_v"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("ids"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("out"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
                        sym("call"),
                        "rt_w1d_f32_dots_chk",
                        sym("q"),
                        sym("fl"),
                        sym("dim_v"),
                        sym("rs_v"),
                        sym("cnt_v"),
                        sym("out")
                    ],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
                        sym("call"),
                        "rt_w1d_f32_dot_ids_chk",
                        sym("fl"),
                        sym("dim_v"),
                        sym("rs_v"),
                        sym("ids"),
                        sym("off_v"),
                        sym("cnt_v")
                    ],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("c"),
                        sym("val"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0],
                            sym("out"),
                            vec![sym("call"), "rt_w1d_f64v_copy", sym("out")]
                        ]
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_f32_dots",
                    vec![sym("+"), vec![sym("val->i64"), sym("q")], 11],
                    vec![sym("+"), vec![sym("val->i64"), sym("fl")], 11],
                    vec![sym("sar"), vec![sym("val->i64"), sym("dim_v")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3],
                    vec![
                        sym("+"),
                        vec![sym("+"), vec![sym("val->i64"), sym("ids")], 11],
                        vec![sym("shl"), vec![sym("sar"), vec![sym("val->i64"), sym("off_v")], 3], 2]
                    ],
                    0,
                    vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                    vec![sym("+"), vec![sym("val->i64"), sym("c")], 11]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_ext_bytes_f32_dot_batch",
            vec![
                vec![sym("q"), sym("val")],
                vec![sym("eb"), sym("val")],
                vec![sym("bo_v"), sym("val")],
                vec![sym("dim_v"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("ids"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("out"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
                        sym("call"),
                        "rt_w1d_eb_f32_dots_chk",
                        sym("q"),
                        sym("eb"),
                        sym("bo_v"),
                        sym("dim_v"),
                        sym("rs_v"),
                        sym("ids"),
                        sym("off_v"),
                        sym("cnt_v"),
                        sym("out")
                    ],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("c"),
                        sym("val"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0],
                            sym("out"),
                            vec![sym("call"), "rt_w1d_f64v_copy", sym("out")]
                        ]
                    ]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("_blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                    vec![
                        sym("call-void"),
                        "rt_w1d_f32_dots",
                        vec![sym("+"), vec![sym("val->i64"), sym("q")], 11],
                        vec![sym("+"), sym("base"), vec![sym("sar"), vec![sym("val->i64"), sym("bo_v")], 3]],
                        vec![sym("sar"), vec![sym("val->i64"), sym("dim_v")], 3],
                        vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3],
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("val->i64"), sym("ids")], 11],
                            vec![sym("shl"), vec![sym("sar"), vec![sym("val->i64"), sym("off_v")], 3], 2]
                        ],
                        0,
                        vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                        vec![sym("+"), vec![sym("val->i64"), sym("c")], 11]
                    ]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_ext_bytes_f32_beam_search",
            vec![
                vec![sym("q"), sym("val")],
                vec![sym("eb"), sym("val")],
                vec![sym("meta"), sym("val")],
                vec![sym("s"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("call"), "rt_w1d_eb_beam_chk", sym("q"), sym("eb"), sym("meta"), sym("s")],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("c"),
                        sym("val"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                            sym("s"),
                            vec![sym("call"), "rt_w1d_f64v_copy", sym("s")]
                        ]
                    ]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("_blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                "rt_w1d_eb_beam_run",
                                vec![sym("val->i64"), sym("q")],
                                sym("base"),
                                vec![sym("val->i64"), sym("meta")],
                                vec![sym("val->i64"), sym("c")]
                            ],
                            0
                        ],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_f32_vec_rng_select",
            vec![
                vec![sym("g"), sym("val")],
                vec![sym("ob_v"), sym("val")],
                vec![sym("mt_v"), sym("val")],
                vec![sym("s"), sym("val")],
                vec![sym("b_v"), sym("val")],
                vec![sym("qadd"), sym("val")],
                vec![sym("fl"), sym("val")],
                vec![sym("dim_v"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("mc_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
                        sym("call"),
                        "rt_w1d_rng_chk",
                        sym("g"),
                        sym("ob_v"),
                        sym("mt_v"),
                        sym("s"),
                        sym("b_v"),
                        sym("qadd"),
                        sym("fl"),
                        sym("dim_v"),
                        sym("rs_v"),
                        sym("mc_v")
                    ],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("c"),
                        sym("val"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![
                                    sym("!="),
                                    vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), vec![sym("val->i64"), sym("g")], 5]],
                                    0
                                ]
                            ],
                            sym("g"),
                            vec![sym("call"), "rt_tvec_copy_wasm", sym("g")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("call"),
                            "rt_w1d_rng_run",
                            vec![sym("val->i64"), sym("c")],
                            vec![sym("sar"), vec![sym("val->i64"), sym("ob_v")], 3],
                            vec![sym("sar"), vec![sym("val->i64"), sym("mt_v")], 3],
                            vec![sym("val->i64"), sym("s")],
                            vec![sym("sar"), vec![sym("val->i64"), sym("b_v")], 3],
                            vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("qadd")]], 3],
                            vec![sym("val->i64"), sym("fl")],
                            vec![sym("sar"), vec![sym("val->i64"), sym("dim_v")], 3],
                            vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3],
                            vec![sym("sar"), vec![sym("val->i64"), sym("mc_v")], 3]
                        ],
                        0
                    ],
                    vec![sym("ret"), vec![None]]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ]
    ]
}

/// Compact deduplicated 2-gen Wasm32 GC scanners under `--wasm-compact`: replaces 6 unrolled SIMD copy ladders,
/// duplicate minor/major root/frame/remset walkers, and dead Linux JIT root chains while keeping exact 2-gen GC semantics.
// local
fn xa_be_wasm_diet_compact_gc_loops() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_gc_copy_2gen",
            vec![
                vec![sym("v"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("ne"), sym("i64")],
                vec![sym("os"), sym("i64")],
                vec![sym("oe"), sym("i64")],
                vec![sym("to_slot"), sym("i64")],
                vec![sym("is_maj"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("v"), 7]]],
                vec![sym("if"), vec![sym("u>="), vec![sym("-"), sym("tg"), 1], 6], vec![sym("ret"), sym("v")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("v"), sym("tg")]],
                        vec![
                            sym("nsz"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("ns"), 0], vec![sym("u>"), sym("ne"), sym("ns")]],
                                vec![sym("-"), sym("ne"), sym("ns")],
                                0
                            ]
                        ],
                        vec![
                            sym("osz"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("is_maj"), 0],
                                    vec![sym("!="), sym("os"), 0],
                                    vec![sym("u>"), sym("oe"), sym("os")]
                                ],
                                vec![sym("-"), sym("oe"), sym("os")],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("not"),
                            vec![
                                sym("or"),
                                vec![sym("u<"), vec![sym("-"), sym("obj"), sym("os")], sym("osz")],
                                vec![sym("u<"), vec![sym("-"), sym("obj"), sym("ns")], sym("nsz")]
                            ]
                        ],
                        vec![sym("ret"), sym("v")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0],
                            vec![sym("ret"), vec![sym("or"), vec![sym("-"), sym("hdr"), 1], sym("tg")]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                                vec![
                                    sym("dst"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("to_slot")],
                                0,
                                vec![sym("+"), sym("dst"), sym("totb")]
                            ],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), sym("dst")],
                                vec![sym("i64->ptr"), sym("obj")],
                                sym("totb")
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0, vec![sym("or"), sym("dst"), 1]],
                            vec![sym("ret"), vec![sym("or"), sym("dst"), sym("tg")]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_gc_scan_range_2gen",
            vec![
                vec![sym("s_i"), sym("i64")],
                vec![sym("e_i"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("ne"), sym("i64")],
                vec![sym("os"), sym("i64")],
                vec![sym("oe"), sym("i64")],
                vec![sym("to_slot"), sym("i64")],
                vec![sym("is_maj"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), sym("s_i")]],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("cur"), sym("e_i")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ov"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                            vec![sym("tg"), sym("i64"), vec![sym("and"), sym("ov"), 7]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), vec![sym("-"), sym("tg"), 1], 6],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("nv"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_w1s_gc_copy_2gen",
                                            sym("ov"),
                                            sym("ns"),
                                            sym("ne"),
                                            sym("os"),
                                            sym("oe"),
                                            sym("to_slot"),
                                            sym("is_maj")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("nv"), sym("ov")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("nv")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 8]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_gc_scan_fp",
            vec![
                vec![sym("fp_in"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("ne"), sym("i64")],
                vec![sym("os"), sym("i64")],
                vec![sym("oe"), sym("i64")],
                vec![sym("to_slot"), sym("i64")],
                vec![sym("is_maj"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("fp"), sym("i64"), sym("fp_in")]],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym("!="), sym("fp"), 0], vec![sym("=="), vec![sym("and"), sym("fp"), 7], 0]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("nsl"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("fp"), 8]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("nsl"), 0], vec![sym("<"), sym("nsl"), 65536]],
                            vec![
                                sym("call-void"),
                                "rt_w1s_gc_scan_range_2gen",
                                vec![sym("-"), sym("fp"), vec![sym("shl"), vec![sym("+"), sym("nsl"), 1], 3]],
                                vec![sym("-"), sym("fp"), 8],
                                sym("ns"),
                                sym("ne"),
                                sym("os"),
                                sym("oe"),
                                sym("to_slot"),
                                sym("is_maj")
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("fp"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_gc_scan_all_roots",
            vec![
                vec![sym("tc"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("ne"), sym("i64")],
                vec![sym("os"), sym("i64")],
                vec![sym("oe"), sym("i64")],
                vec![sym("to_slot"), sym("i64")],
                vec![sym("is_maj"), sym("i64")],
                vec![sym("scan_rem"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("call-void"),
                "rt_wasm_gc_scan_fp",
                vec![sym("fp-get")],
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("to_slot"),
                sym("is_maj")
            ],
            vec![
                sym("let"),
                vec![vec![sym("seg"), sym("i64"), vec![sym("tc-load"), sym("ffi-saved-fp")]]],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("seg"), 0],
                        vec![sym("=="), vec![sym("and"), sym("seg"), 7], 0]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_wasm_gc_scan_fp",
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("seg")], 8],
                        sym("ns"),
                        sym("ne"),
                        sym("os"),
                        sym("oe"),
                        sym("to_slot"),
                        sym("is_maj")
                    ],
                    vec![sym("set!"), sym("seg"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("seg")], 0]]
                ]
            ],
            vec![
                sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                vec![sym("+"), sym("tc"), 232],
                vec![sym("+"), sym("tc"), 264],
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("to_slot"),
                sym("is_maj")
            ],
            vec![
                sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                vec![sym("+"), sym("tc"), 65480],
                vec![sym("+"), sym("tc"), 65488],
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("to_slot"),
                sym("is_maj")
            ],
            vec![
                sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                vec![sym("+"), sym("tc"), 69744],
                vec![sym("+"), sym("tc"), 69800],
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("to_slot"),
                sym("is_maj")
            ],
            vec![
                sym("let"),
                vec![vec![sym("eargc"), sym("i64"), vec![sym("tc-load"), sym("extra-argc")]]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("eargc"), 0],
                    vec![
                        sym("call-void"),
                        "rt_w1s_gc_scan_range_2gen",
                        vec![sym("+"), sym("tc"), 512],
                        vec![sym("+"), sym("tc"), vec![sym("+"), 512, vec![sym("shl"), sym("eargc"), 3]]],
                        sym("ns"),
                        sym("ne"),
                        sym("os"),
                        sym("oe"),
                        sym("to_slot"),
                        sym("is_maj")
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("sr_s"), sym("i64"), vec![sym("sym-addr"), "rt_static_roots_start"]],
                    vec![sym("sr_e"), sym("i64"), vec![sym("sym-addr"), "rt_static_roots_end"]],
                    vec![sym("mg_s"), sym("i64"), vec![sym("sym-addr"), "xa_mut_globals_start"]],
                    vec![sym("mg_e"), sym("i64"), vec![sym("sym-addr"), "xa_mut_globals_end"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("sr_s"), sym("sr_e")],
                    vec![
                        sym("call-void"),
                        "rt_w1s_gc_scan_range_2gen",
                        sym("sr_s"),
                        sym("sr_e"),
                        sym("ns"),
                        sym("ne"),
                        sym("os"),
                        sym("oe"),
                        sym("to_slot"),
                        sym("is_maj")
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("mg_s"), sym("mg_e")],
                    vec![
                        sym("call-void"),
                        "rt_w1s_gc_scan_range_2gen",
                        sym("mg_s"),
                        sym("mg_e"),
                        sym("ns"),
                        sym("ne"),
                        sym("os"),
                        sym("oe"),
                        sym("to_slot"),
                        sym("is_maj")
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_const_frozen"]], 0],
                    0
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cg_s"), sym("i64"), vec![sym("sym-addr"), "xa_const_globals_start"]],
                        vec![sym("cg_e"), sym("i64"), vec![sym("sym-addr"), "xa_const_globals_end"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("cg_s"), sym("cg_e")],
                        vec![
                            sym("call-void"),
                            "rt_w1s_gc_scan_range_2gen",
                            sym("cg_s"),
                            sym("cg_e"),
                            sym("ns"),
                            sym("ne"),
                            sym("os"),
                            sym("oe"),
                            sym("to_slot"),
                            sym("is_maj")
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("scan_rem"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("rcnt"), sym("i64"), vec![sym("tc-load"), sym("remset-count")]],
                        vec![sym("rbuf"), sym("i64"), vec![sym("tc-load"), sym("remset-buf")]],
                        vec![sym("ri"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("rbuf"), 0], vec![sym(">"), sym("rcnt"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("ri"), sym("rcnt")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("sa"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("rbuf")], sym("ri"), 8, 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("sa"), 1], 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("wob"), sym("i64"), vec![sym("-"), sym("sa"), 1]]],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("=="), sym("is_maj"), 0],
                                                vec![
                                                    sym("=="),
                                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wob")], 0], 1],
                                                    0
                                                ]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("_nx"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_w1s_gc_scan_obj_2gen",
                                                            sym("wob"),
                                                            sym("ns"),
                                                            sym("ne"),
                                                            sym("os"),
                                                            sym("oe"),
                                                            sym("to_slot"),
                                                            sym("is_maj")
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("_nx"), 0]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1s_gc_scan_range_2gen",
                                        sym("sa"),
                                        vec![sym("+"), sym("sa"), 8],
                                        sym("ns"),
                                        sym("ne"),
                                        sym("os"),
                                        sym("oe"),
                                        sym("to_slot"),
                                        sym("is_maj")
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("ri"), vec![sym("+"), sym("ri"), 1]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("hmask"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73696]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("hmask"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("hi"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("hi"), 62],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("hmask"), sym("hi")], 1], 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("hs"),
                                            sym("i64"),
                                            vec![sym("+"), vec![sym("+"), sym("tc"), 72704], vec![sym("shl"), sym("hi"), 4]]
                                        ]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1s_gc_scan_range_2gen",
                                        sym("hs"),
                                        vec![sym("+"), sym("hs"), 8],
                                        sym("ns"),
                                        sym("ne"),
                                        sym("os"),
                                        sym("oe"),
                                        sym("to_slot"),
                                        sym("is_maj")
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("hi"), vec![sym("+"), sym("hi"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_gc_scan_all_roots_minor",
            vec![
                vec![sym("tc"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("nsz"), sym("i64")],
                vec![sym("to_slot"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w1s_gc_scan_all_roots",
                sym("tc"),
                sym("ns"),
                vec![sym("+"), sym("ns"), sym("nsz")],
                0,
                0,
                sym("to_slot"),
                0,
                1
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_gc_scan_minor_loop",
            vec![
                vec![sym("scan_s"), sym("i64")],
                vec![sym("to_p_in"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("nsz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w1s_gc_scan_major_loop",
                sym("scan_s"),
                sym("to_p_in"),
                sym("ns"),
                sym("nsz"),
                0,
                0
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_gc_scan_major_loop",
            vec![
                vec![sym("scan_s"), sym("i64")],
                vec![sym("to_p_in"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("nsz"), sym("i64")],
                vec![sym("os"), sym("i64")],
                vec![sym("osz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("scan"), sym("i64"), sym("scan_s")],
                    vec![sym("to_p"), sym("i64"), sym("to_p_in")],
                    vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 8]]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("scan"), sym("to_p")],
                    vec![sym("store"), sym("i64"), sym("tmp"), 0, sym("to_p")],
                    vec![
                        sym("set!"),
                        sym("scan"),
                        vec![
                            sym("call"),
                            "rt_w1s_gc_scan_obj_2gen",
                            sym("scan"),
                            sym("ns"),
                            vec![sym("+"), sym("ns"), sym("nsz")],
                            sym("os"),
                            vec![sym("+"), sym("os"), sym("osz")],
                            vec![sym("ptr->i64"), sym("tmp")],
                            1
                        ]
                    ],
                    vec![sym("set!"), sym("to_p"), vec![sym("load"), sym("i64"), sym("tmp"), 0]]
                ],
                vec![sym("ret"), sym("to_p")]
            ]
        ]
    ]
}

/// Build self-equality action for `wa == wb` (`rt_w1d_eq_self_fast` only when `has-flt`, else instant 1).
// local
fn xa_be_wasm_diet_eq_self(has_flt: Val, w: Val, t: Val) -> Val {
    if al_truthy(&(has_flt)) {
        vec![
            sym("progn"),
            vec![sym("if"), vec![sym("and"), vec![sym("!="), t, 1], vec![sym("!="), t, 5]], vec![sym("ret"), 1]],
            vec![sym("tailcall"), "rt_w1d_eq_self_fast", w]
        ]
    } else {
        vec![sym("ret"), 1]
    }
}

/// Build one nested element equality step for pair/vec elements in `rt_w1d_eq_rec`.
// local
fn xa_be_wasm_diet_eq_elem(has_flt: Val, ea: Val, eb: Val, eaw: Val, ebw: Val, et: Val) -> Val {
    vec![
        sym("if"),
        vec![sym("=="), eaw, ebw],
        if al_truthy(&(has_flt)) {
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), et, 1], vec![sym("=="), et, 5]],
                vec![
                    sym("let"),
                    vec![vec![sym("r"), sym("i64"), vec![sym("call"), "rt_w1d_eq_self_fast", eaw]]],
                    vec![sym("if"), vec![sym("!="), sym("r"), 1], vec![sym("ret"), sym("r")]]
                ]
            ]
        } else {
            vec![sym("set!"), sym("wa"), sym("wa")]
        },
        vec![
            sym("progn"),
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), et, vec![sym("and"), ebw, 7]],
                    vec![sym("=="), et, 0],
                    vec![sym("=="), et, 3],
                    vec![sym("=="), et, 4],
                    vec![sym("=="), et, 7]
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![vec![sym("r"), sym("i64"), vec![sym("call"), "rt_w1d_eq_rec", ea, eb, sym("nrem"), sym("slim")]]],
                vec![sym("if"), vec![sym("!="), sym("r"), 1], vec![sym("ret"), sym("r")]]
            ]
        ]
    ]
}

/// Build a raw-byte typed-vector equality arm `(sub, shift)` for `rt_w1d_eq_rec` when `cap-k` is set in `caps`.
// local
fn xa_be_wasm_diet_eq_bvec_arm(caps: Val, cap_k: Val, sub: Val, sh: Val) -> Val {
    if (!al_truthy(&(caps.get(cap_k)))) {
        vec![sym("set!"), sym("suba"), sym("suba")]
    } else {
        vec![
            sym("if"),
            vec![sym("=="), sym("suba"), sub],
            vec![
                sym("let"),
                vec![vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("la"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1d_eq_bytes",
                    vec![sym("+"), sym("pa_i"), 16],
                    vec![sym("+"), sym("pb_i"), 16],
                    (if (sh == 0) { sym("la") } else { vec![sym("shl"), sym("la"), sh] })
                ]
            ]
        ]
    }
}

/// Closed-world subtype-pruned Wasm32 `rt_w1d_eq_rec`, `rt_w1d_eq_rec_top`, `rt_w1d_equal_slow`, `rt_equal_bool`, and `rt_w1d_eq_bytes*`.
// local
fn xa_be_wasm_diet_eq_routines(caps: Val, has_flt: Val, compact_p: Val) -> Val {
    let noop = vec![sym("set!"), sym("suba"), sym("suba")];
    let dchk = vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("<"), sym("rem"), 2],
            vec![
                sym("and"),
                vec![sym("!="), sym("slim"), 0],
                vec![sym("u<="), vec![sym("fp-get")], sym("slim")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), sym("rem"), 1], 0],
            vec![sym("ret"), 2],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_depth"], vec![sym("ret"), 0]]
        ]
    ];
    let has_raws = ((!caps.get("has-f64s").is_none()) || (!caps.get("has-i64s").is_none()));
    let neq_sub = if al_truthy(&(has_raws)) {
        vec![
            sym("if"),
            vec![sym("!="), sym("suba"), sym("subb")],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("suba"), 152], vec![sym("=="), sym("subb"), 104]],
                    vec![sym("tailcall"), "rt_w1d_eq_cross_struct", sym("ca"), sym("cb"), 1, sym("nrem"), sym("slim")]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("suba"), 104], vec![sym("=="), sym("subb"), 152]],
                    vec![sym("tailcall"), "rt_w1d_eq_cross_struct", sym("cb"), sym("ca"), 1, sym("nrem"), sym("slim")]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("suba"), 120], vec![sym("=="), sym("subb"), 104]],
                    vec![sym("tailcall"), "rt_w1d_eq_cross_struct", sym("ca"), sym("cb"), 0, sym("nrem"), sym("slim")]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("suba"), 104], vec![sym("=="), sym("subb"), 120]],
                    vec![sym("tailcall"), "rt_w1d_eq_cross_struct", sym("cb"), sym("ca"), 0, sym("nrem"), sym("slim")]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    } else {
        vec![sym("if"), vec![sym("!="), sym("suba"), sym("subb")], vec![sym("ret"), 0]]
    };
    let eq_rec = vec![
        sym("routine"),
        "rt_w1d_eq_rec",
        vec![
            vec![sym("a"), sym("val")],
            vec![sym("b"), sym("val")],
            vec![sym("rem"), sym("i64")],
            vec![sym("slim"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("wa0"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                vec![sym("wb0"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                vec![sym("ta0"), sym("i64"), vec![sym("and"), sym("wa0"), 7]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("wa0"), sym("wb0")],
                xa_be_wasm_diet_eq_self(has_flt, sym("wa0"), sym("ta0"))
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), sym("ta0"), vec![sym("and"), sym("wb0"), 7]],
                    vec![sym("=="), sym("ta0"), 0]
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("ca"), sym("val"), sym("a")],
                    vec![sym("cb"), sym("val"), sym("b")],
                    vec![sym("wa"), sym("i64"), sym("wa0")],
                    vec![sym("wb"), sym("i64"), sym("wb0")],
                    vec![sym("ta"), sym("i64"), sym("ta0")],
                    vec![sym("nrem"), sym("i64"), vec![sym("-"), sym("rem"), 2]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ta"), 1],
                        vec![
                            sym("progn"),
                            dchk,
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("ha"),
                                        sym("val"),
                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 1]], 8]
                                    ],
                                    vec![
                                        sym("hb"),
                                        sym("val"),
                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 1]], 8]
                                    ],
                                    vec![sym("haw"), sym("i64"), vec![sym("val->i64"), sym("ha")]],
                                    vec![sym("hbw"), sym("i64"), vec![sym("val->i64"), sym("hb")]],
                                    vec![sym("ht"), sym("i64"), vec![sym("and"), sym("haw"), 7]]
                                ],
                                xa_be_wasm_diet_eq_elem(has_flt, sym("ha"), sym("hb"), sym("haw"), sym("hbw"), sym("ht"))
                            ],
                            vec![
                                sym("set!"),
                                sym("ca"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ca")], 1]],
                                    16
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("cb"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cb")], 1]],
                                    16
                                ]
                            ],
                            vec![sym("set!"), sym("wa"), vec![sym("val->i64"), sym("ca")]],
                            vec![sym("set!"), sym("wb"), vec![sym("val->i64"), sym("cb")]],
                            vec![sym("set!"), sym("ta"), vec![sym("and"), sym("wa"), 7]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("wa"), sym("wb")],
                                xa_be_wasm_diet_eq_self(has_flt, sym("wa"), sym("ta"))
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), sym("ta"), vec![sym("and"), sym("wb"), 7]],
                                    vec![sym("=="), sym("ta"), 0]
                                ],
                                vec![sym("ret"), 0]
                            ],
                            vec![sym("continue")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ta"), 5],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("pa_i"), sym("i64"), vec![sym("-"), sym("wa"), 5]],
                                vec![sym("pb_i"), sym("i64"), vec![sym("-"), sym("wb"), 5]],
                                vec![sym("hdra"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 0]],
                                vec![sym("hdrb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 0]],
                                vec![sym("suba"), sym("i64"), vec![sym("and"), sym("hdra"), 248]],
                                vec![sym("subb"), sym("i64"), vec![sym("and"), sym("hdrb"), 248]]
                            ],
                            neq_sub,
                            if al_truthy(&(caps.get("has-pid"))) {
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("suba"), 72],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("=="),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8],
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]
                                            ],
                                            1,
                                            0
                                        ]
                                    ]
                                ]
                            } else {
                                noop
                            },
                            if al_truthy(&(caps.get("has-f64"))) {
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("suba"), 216],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("f=="),
                                                vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pa_i")], 8],
                                                vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pb_i")], 8]
                                            ],
                                            1,
                                            0
                                        ]
                                    ]
                                ]
                            } else {
                                noop
                            },
                            if al_truthy(&(caps.get("has-slice"))) {
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("suba"), 200],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 24]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("la"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 24]],
                                            vec![sym("ret"), 0]
                                        ],
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1d_eq_bytes",
                                            vec![
                                                sym("+"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("-"),
                                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                                                        2
                                                    ],
                                                    16
                                                ],
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 16]
                                            ],
                                            vec![
                                                sym("+"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("-"),
                                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pb_i")], 8]],
                                                        2
                                                    ],
                                                    16
                                                ],
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 16]
                                            ],
                                            sym("la")
                                        ]
                                    ]
                                ]
                            } else {
                                noop
                            },
                            if al_truthy(&(caps.get("has-map"))) {
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("suba"), 168],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("cnt"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]],
                                            vec![sym("ret"), 0]
                                        ],
                                        vec![sym("if"), vec![sym("=="), sym("cnt"), 0], vec![sym("ret"), 1]],
                                        dchk,
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1d_hnode_eq",
                                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pa_i")], 16],
                                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pb_i")], 16],
                                            sym("nrem"),
                                            sym("slim")
                                        ]
                                    ]
                                ]
                            } else {
                                noop
                            },
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("suba"), 104],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("la"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("la"), 0], vec![sym("ret"), 1]],
                                    dchk,
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("k"), sym("i64"), 0]],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), sym("la")],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("ea"),
                                                        sym("val"),
                                                        vec![
                                                            sym("loadx"),
                                                            sym("val"),
                                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ca")], 5]],
                                                            sym("k"),
                                                            8,
                                                            16
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("eb"),
                                                        sym("val"),
                                                        vec![
                                                            sym("loadx"),
                                                            sym("val"),
                                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cb")], 5]],
                                                            sym("k"),
                                                            8,
                                                            16
                                                        ]
                                                    ],
                                                    vec![sym("eaw"), sym("i64"), vec![sym("val->i64"), sym("ea")]],
                                                    vec![sym("ebw"), sym("i64"), vec![sym("val->i64"), sym("eb")]],
                                                    vec![sym("et"), sym("i64"), vec![sym("and"), sym("eaw"), 7]]
                                                ],
                                                xa_be_wasm_diet_eq_elem(has_flt, sym("ea"), sym("eb"), sym("eaw"), sym("ebw"), sym("et"))
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ],
                                        vec![sym("ret"), 1]
                                    ]
                                ]
                            ],
                            xa_be_wasm_diet_eq_bvec_arm(caps, "has-i64v", 136, 3),
                            if al_truthy(&(caps.get("has-f64v"))) {
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("suba"), 56],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                                            vec![sym("k"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("la"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]],
                                            vec![sym("ret"), 0]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), sym("la")],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("not"),
                                                    vec![
                                                        sym("f=="),
                                                        vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("pa_i")], sym("k"), 8, 16],
                                                        vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("pb_i")], sym("k"), 8, 16]
                                                    ]
                                                ],
                                                vec![sym("ret"), 0]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ],
                                        vec![sym("ret"), 1]
                                    ]
                                ]
                            } else {
                                noop
                            },
                            if al_truthy(&(caps.get("has-f32v"))) {
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("suba"), 88],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                                            vec![sym("k"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("la"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]],
                                            vec![sym("ret"), 0]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), sym("la")],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("not"),
                                                    vec![
                                                        sym("f=="),
                                                        vec![
                                                            sym("f32->f64"),
                                                            vec![sym("loadx"), sym("f32"), vec![sym("i64->ptr"), sym("pa_i")], sym("k"), 4, 16]
                                                        ],
                                                        vec![
                                                            sym("f32->f64"),
                                                            vec![sym("loadx"), sym("f32"), vec![sym("i64->ptr"), sym("pb_i")], sym("k"), 4, 16]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("ret"), 0]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ],
                                        vec![sym("ret"), 1]
                                    ]
                                ]
                            } else {
                                noop
                            },
                            xa_be_wasm_diet_eq_bvec_arm(caps, "has-i32v", 184, 2),
                            xa_be_wasm_diet_eq_bvec_arm(caps, "has-u8v", 248, 0),
                            if al_truthy(&(has_raws)) {
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("suba"), 120], vec![sym("=="), sym("suba"), 152]],
                                    vec![
                                        sym("progn"),
                                        vec![sym("if"), vec![sym("!="), sym("hdra"), sym("hdrb")], vec![sym("ret"), 0]],
                                        dchk,
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("n"),
                                                    sym("i64"),
                                                    vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdra"), 8], 16], 3]
                                                ],
                                                vec![
                                                    sym("s0a"),
                                                    sym("val"),
                                                    vec![
                                                        sym("load"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ca")], 5]],
                                                        8
                                                    ]
                                                ],
                                                vec![
                                                    sym("s0b"),
                                                    sym("val"),
                                                    vec![
                                                        sym("load"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cb")], 5]],
                                                        8
                                                    ]
                                                ],
                                                vec![sym("k"), sym("i64"), 0]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("val->i64"), sym("s0a")], vec![sym("val->i64"), sym("s0b")]],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("r"),
                                                            sym("i64"),
                                                            vec![sym("call"), "rt_w1d_eq_rec", sym("s0a"), sym("s0b"), sym("nrem"), sym("slim")]
                                                        ]
                                                    ],
                                                    vec![sym("if"), vec![sym("!="), sym("r"), 1], vec![sym("ret"), sym("r")]]
                                                ]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("k"), sym("n")],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![sym("pa_c"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("ca")], 5]],
                                                        vec![sym("pb_c"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("cb")], 5]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("suba"), 120],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("not"),
                                                                vec![
                                                                    sym("f=="),
                                                                    vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("pa_c")], sym("k"), 8, 16],
                                                                    vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("pb_c")], sym("k"), 8, 16]
                                                                ]
                                                            ],
                                                            vec![sym("ret"), 0]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("!="),
                                                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pa_c")], sym("k"), 8, 16],
                                                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pb_c")], sym("k"), 8, 16]
                                                            ],
                                                            vec![sym("ret"), 0]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                            ],
                                            vec![sym("ret"), 1]
                                        ]
                                    ]
                                ]
                            } else {
                                noop
                            }
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ta"), 2],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("la"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 2]], 8]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    sym("la"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 2]], 8]
                                ],
                                vec![sym("ret"), 0]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_eq_bytes",
                                vec![sym("+"), vec![sym("-"), sym("wa"), 2], 16],
                                vec![sym("+"), vec![sym("-"), sym("wb"), 2], 16],
                                sym("la")
                            ]
                        ]
                    ],
                    if al_truthy(&(caps.get("has-big"))) {
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ta"), 6],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("pa_i"), sym("i64"), vec![sym("-"), sym("wa"), 6]],
                                    vec![sym("pb_i"), sym("i64"), vec![sym("-"), sym("wb"), 6]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("na"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 16]],
                                        vec![sym("k"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![
                                                sym("!="),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8],
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]
                                            ],
                                            vec![sym("!="), sym("na"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 16]]
                                        ],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("k"), sym("na")],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pa_i")], sym("k"), 4, 24]
                                                ],
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pb_i")], sym("k"), 4, 24]
                                                ]
                                            ],
                                            vec![sym("ret"), 0]
                                        ],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                    ],
                                    vec![sym("ret"), 1]
                                ]
                            ]
                        ]
                    } else {
                        vec![sym("set!"), sym("ta"), sym("ta")]
                    },
                    vec![sym("ret"), 0]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ];
    let eq_bool = vec![
        sym("routine"),
        "rt_equal_bool",
        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                vec![sym("ta"), sym("i64"), vec![sym("and"), sym("wa"), 7]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("wa"), sym("wb")],
                xa_be_wasm_diet_eq_self(has_flt, sym("wa"), sym("ta"))
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), sym("ta"), vec![sym("and"), sym("wb"), 7]],
                    vec![sym("=="), sym("ta"), 0],
                    vec![sym("=="), sym("ta"), 3],
                    vec![sym("=="), sym("ta"), 4],
                    vec![sym("=="), sym("ta"), 7]
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("ta"), 2],
                vec![
                    sym("let"),
                    vec![vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 6]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("la"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 6]],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_eq_bytes",
                        vec![sym("+"), sym("wa"), 14],
                        vec![sym("+"), sym("wb"), 14],
                        sym("la")
                    ]
                ]
            ],
            vec![sym("tailcall"), "rt_w1d_equal_slow", sym("a"), sym("b")]
        ]
    ];
    let eq_bytes = vec![
        sym("routine"),
        "rt_w1d_eq_bytes",
        vec![vec![sym("b1"), sym("i64")], vec![sym("b2"), sym("i64")], vec![sym("n"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("if"), vec![sym("=="), sym("b1"), sym("b2")], vec![sym("ret"), 1]],
        vec![
            sym("let"),
            vec![
                vec![sym("p1"), sym("ptr"), vec![sym("i64->ptr"), sym("b1")]],
                vec![sym("p2"), sym("ptr"), vec![sym("i64->ptr"), sym("b2")]],
                vec![sym("i"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("n")],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), sym("p1"), sym("i")],
                        vec![sym("load"), sym("i64"), sym("p2"), sym("i")]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("n")],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p1"), sym("i")]],
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p2"), sym("i")]]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ],
            vec![sym("ret"), 1]
        ]
    ];
    let base = vec![
        eq_rec,
        eq_bytes,
        vec![
            sym("routine"),
            "rt_w1d_eq_rec_top",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("rem"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w1d_eq_rec",
                sym("a"),
                sym("b"),
                sym("rem"),
                vec![sym("tc-load"), sym("stack-limit")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_equal_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w1d_eq_rec",
                sym("a"),
                sym("b"),
                1024,
                vec![sym("tc-load"), sym("stack-limit")]
            ]
        ]
    ];
    if al_truthy(&(compact_p)) {
        cons(
            eq_bool,
            cons(
                vec![
                    sym("routine"),
                    "rt_w1d_key_eq",
                    vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![sym("tailcall"), "rt_equal_bool", sym("a"), sym("b")]
                ],
                cons(
                    vec![
                        sym("routine"),
                        "rt_w1d_eq_bytes_raw",
                        vec![
                            vec![sym("a"), sym("i64")],
                            vec![sym("la"), sym("i64")],
                            vec![sym("b"), sym("i64")],
                            vec![sym("lb"), sym("i64")]
                        ],
                        sym("->"),
                        vec![sym("i64")],
                        vec![sym("attrs"), sym("noguard")],
                        vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), 0]],
                        vec![sym("tailcall"), "rt_w1d_eq_bytes", sym("a"), sym("b"), sym("la")]
                    ],
                    base
                )
            )
        )
    } else {
        base
    }
}

/// Compact Wasm32 2-gen `rt_gc_run` under `--wasm-compact`: drops dead Linux sandbox/ring/THP/sbin/AArch64 branches while
/// preserving exact 2-gen minor promotion, major compaction, staged nursery swap, weak-sym sweep, and tight MCU sizing.
// local
fn xa_be_wasm_diet_compact_gc_run() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_gc_run",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                    vec![sym("sz0"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]],
                    vec![
                        sym("nsz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sz0"), 0],
                            vec![sym("if"), vec![sym("u>"), sym("ne"), sym("ns")], vec![sym("-"), sym("ne"), sym("ns")], 65536],
                            sym("sz0")
                        ]
                    ],
                    vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                    vec![
                        sym("used_n"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("ns"), 0], vec![sym("u>="), sym("cur_hp"), sym("ns")]],
                            vec![sym("-"), sym("cur_hp"), sym("ns")],
                            0
                        ]
                    ],
                    vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                    vec![sym("oe"), sym("i64"), vec![sym("tc-load"), sym("old-end")]],
                    vec![sym("ob"), sym("i64"), vec![sym("tc-load"), sym("old-bump")]],
                    vec![sym("alt_s"), sym("i64"), vec![sym("tc-load"), sym("old-alt-start")]],
                    vec![sym("alt_e"), sym("i64"), vec![sym("tc-load"), sym("old-alt-end")]],
                    vec![sym("maj_req"), sym("i64"), vec![sym("tc-load"), sym("is-major")]]
                ],
                vec![sym("tc-store"), sym("is-major"), 0],
                vec![
                    sym("tc-store"),
                    sym("gc-bytes-alloc"),
                    vec![sym("+"), vec![sym("tc-load"), sym("gc-bytes-alloc")], sym("used_n")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("os"), 0],
                        vec![sym("!="), sym("ns"), 0],
                        vec![sym("=="), sym("maj_req"), 0]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("isz"), sym("i64"), vec![sym("if"), vec![sym("u<"), sym("nsz"), 65536], 65536, sym("nsz")]],
                            vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("isz"), 3, 34, -1, 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                            vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret")]]
                        ],
                        vec![sym("tc-store"), sym("old-start"), sym("m")],
                        vec![sym("tc-store"), sym("old-bump"), sym("m")],
                        vec![sym("tc-store"), sym("old-end"), vec![sym("+"), sym("m"), sym("isz")]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("semi-size")], 0],
                            vec![sym("tc-store"), sym("semi-size"), sym("isz")]
                        ],
                        vec![sym("set!"), sym("os"), sym("m")],
                        vec![sym("set!"), sym("ob"), sym("m")],
                        vec![sym("set!"), sym("oe"), vec![sym("+"), sym("m"), sym("isz")]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("os"), 0], vec![sym("=="), sym("ns"), 0]],
                    vec![
                        sym("let"),
                        vec![vec![sym("to_s"), sym("i64"), sym("alt_s")], vec![sym("to_e"), sym("i64"), sym("alt_e")]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("to_s"), 0],
                                vec![sym("u<"), vec![sym("-"), sym("to_e"), sym("to_s")], sym("nsz")]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("tc-store"), sym("old-alt-start"), 0],
                                vec![sym("tc-store"), sym("old-alt-end"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("to_s"), 0], vec![sym("u>"), sym("to_e"), sym("to_s")]],
                                    vec![sym("sys-void"), sym("munmap"), sym("to_s"), vec![sym("-"), sym("to_e"), sym("to_s")]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("nsz"), 3, 34, -1, 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret")]]
                                    ],
                                    vec![sym("set!"), sym("to_s"), sym("m")],
                                    vec![sym("set!"), sym("to_e"), vec![sym("+"), sym("m"), sym("nsz")]]
                                ]
                            ]
                        ],
                        vec![sym("tc-store"), sym("nursery-start"), sym("to_s")],
                        vec![sym("tc-store"), sym("nursery-end"), sym("to_e")],
                        vec![sym("tc-store"), sym("nursery-size"), vec![sym("-"), sym("to_e"), sym("to_s")]],
                        vec![sym("tc-store"), sym("old-alt-start"), 0],
                        vec![sym("tc-store"), sym("old-alt-end"), 0],
                        vec![sym("tc-store"), sym("old-bump"), 0],
                        vec![sym("tc-store"), sym("remset-count"), 0],
                        vec![
                            sym("tc-store"),
                            sym("gc-minor-cnt"),
                            vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], 1]
                        ],
                        vec![sym("tc-store"), sym("gc-bytes-live"), 0],
                        vec![sym("hp-set"), sym("to_s")],
                        vec![sym("hl-set"), sym("to_e")],
                        vec![sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("to_s")],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("maj_req"), 0],
                        vec![sym("!="), sym("ns"), 0],
                        vec![sym("!="), sym("os"), 0],
                        vec![sym("u<="), vec![sym("+"), sym("ob"), sym("used_n")], sym("oe")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("to_slot"), sym("i64"), vec![sym("+"), sym("tc"), 56]],
                            vec![sym("scan_s"), sym("i64"), sym("ob")],
                            vec![
                                sym("nsz_cur"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("u>"), sym("ne"), sym("ns")], vec![sym("-"), sym("ne"), sym("ns")], 0]
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1s_gc_scan_all_roots",
                            sym("tc"),
                            sym("ns"),
                            sym("ne"),
                            0,
                            0,
                            sym("to_slot"),
                            0,
                            1
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("new_ob"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1s_gc_scan_major_loop",
                                        sym("scan_s"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0],
                                        sym("ns"),
                                        sym("nsz_cur"),
                                        0,
                                        0
                                    ]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0, sym("new_ob")],
                            vec![sym("call-void"), "rt_w1s_gc_sweep_syms_2gen", sym("tc"), sym("ns"), sym("ne"), 0, 0, 0],
                            vec![sym("tc-store"), sym("remset-count"), 0],
                            vec![
                                sym("tc-store"),
                                sym("gc-minor-cnt"),
                                vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], 1]
                            ],
                            vec![sym("tc-store"), sym("gc-bytes-live"), vec![sym("-"), sym("new_ob"), sym("os")]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("alt_s"), 0],
                                    vec![sym("!="), sym("alt_s"), sym("os")],
                                    vec![sym("u>"), sym("alt_e"), sym("alt_s")]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), vec![sym("-"), sym("alt_e"), sym("alt_s")], sym("nsz")],
                                        vec![
                                            sym("progn"),
                                            vec![sym("sys-void"), sym("munmap"), sym("ns"), vec![sym("-"), sym("ne"), sym("ns")]],
                                            vec![sym("set!"), sym("ns"), sym("alt_s")],
                                            vec![sym("set!"), sym("ne"), sym("alt_e")],
                                            vec![sym("tc-store"), sym("nursery-start"), sym("alt_s")],
                                            vec![sym("tc-store"), sym("nursery-end"), sym("alt_e")],
                                            vec![sym("tc-store"), sym("nursery-size"), vec![sym("-"), sym("alt_e"), sym("alt_s")]]
                                        ],
                                        vec![sym("sys-void"), sym("munmap"), sym("alt_s"), vec![sym("-"), sym("alt_e"), sym("alt_s")]]
                                    ],
                                    vec![sym("tc-store"), sym("old-alt-start"), 0],
                                    vec![sym("tc-store"), sym("old-alt-end"), 0]
                                ]
                            ],
                            vec![sym("hp-set"), sym("ns")],
                            vec![sym("hl-set"), sym("ne")],
                            vec![sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")],
                            vec![sym("ret")]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("old_used"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u>="), sym("ob"), sym("os")], vec![sym("-"), sym("ob"), sym("os")], 0]
                        ],
                        vec![
                            sym("extra_need"),
                            sym("i64"),
                            vec![sym("if"), vec![sym(">"), sym("maj_req"), 1], sym("maj_req"), 0]
                        ],
                        vec![
                            sym("need"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("+"), sym("old_used"), sym("used_n")], sym("extra_need")],
                                4096
                            ]
                        ],
                        vec![sym("min_sz"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("need"), 4095], -4096]],
                        vec![sym("s0"), sym("i64"), vec![sym("+"), vec![sym("tc-load"), sym("semi-size")], sym("nsz")]],
                        vec![
                            sym("new_sz"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u<"), sym("s0"), 65536], 65536, sym("s0")]
                        ],
                        vec![sym("new_old"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![
                            sym("and"),
                            vec![sym("u<"), sym("new_sz"), sym("min_sz")],
                            vec![sym("u<"), sym("new_sz"), 1073741824]
                        ],
                        vec![sym("set!"), sym("new_sz"), vec![sym("shl"), sym("new_sz"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("new_sz"), sym("min_sz")],
                        vec![sym("set!"), sym("new_sz"), sym("min_sz")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym(">"), sym("extra_need"), 0],
                            vec![sym("u>"), sym("new_sz"), vec![sym("+"), sym("min_sz"), sym("nsz")]]
                        ],
                        vec![
                            sym("set!"),
                            sym("new_sz"),
                            vec![sym("and"), vec![sym("+"), vec![sym("+"), sym("min_sz"), sym("nsz")], 4095], -4096]
                        ]
                    ],
                    vec![sym("set!"), sym("new_old"), vec![sym("sys"), sym("mmap"), 0, sym("new_sz"), 3, 34, -1, 0]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("<="), sym("new_old"), 0], vec![sym("u>"), sym("new_old"), -4096]],
                            vec![sym("u<"), sym("min_sz"), sym("new_sz")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("new_sz"), sym("min_sz")],
                            vec![sym("set!"), sym("new_old"), vec![sym("sys"), sym("mmap"), 0, sym("new_sz"), 3, 34, -1, 0]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("new_old"), 0], vec![sym("u>"), sym("new_old"), -4096]],
                        vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret")]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 8]],
                            vec![sym("to_slot"), sym("i64"), vec![sym("ptr->i64"), sym("tmp")]],
                            vec![
                                sym("nsz_cur"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("ns"), 0], vec![sym("u>"), sym("ne"), sym("ns")]],
                                    vec![sym("-"), sym("ne"), sym("ns")],
                                    0
                                ]
                            ],
                            vec![
                                sym("osz_cur"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("oe"), sym("os")]],
                                    vec![sym("-"), sym("oe"), sym("os")],
                                    0
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("tmp"), 0, sym("new_old")],
                        vec![
                            sym("call-void"),
                            "rt_w1s_gc_scan_all_roots",
                            sym("tc"),
                            sym("ns"),
                            sym("ne"),
                            sym("os"),
                            sym("oe"),
                            sym("to_slot"),
                            1,
                            0
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("final_to"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1s_gc_scan_major_loop",
                                        sym("new_old"),
                                        vec![sym("load"), sym("i64"), sym("tmp"), 0],
                                        sym("ns"),
                                        sym("nsz_cur"),
                                        sym("os"),
                                        sym("osz_cur")
                                    ]
                                ],
                                vec![sym("live_o"), sym("i64"), vec![sym("-"), sym("final_to"), sym("new_old")]],
                                vec![sym("s_need"), sym("i64"), vec![sym("shl"), sym("live_o"), 1]],
                                vec![
                                    sym("s_cur"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("u<"), sym("nsz"), 65536], 65536, sym("nsz")]
                                ]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_w1s_gc_sweep_syms_2gen",
                                sym("tc"),
                                sym("ns"),
                                sym("ne"),
                                sym("os"),
                                sym("oe"),
                                1
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("oe"), sym("os")]],
                                vec![sym("sys-void"), sym("munmap"), sym("os"), vec![sym("-"), sym("oe"), sym("os")]]
                            ],
                            vec![sym("tc-store"), sym("old-start"), sym("new_old")],
                            vec![sym("tc-store"), sym("old-end"), vec![sym("+"), sym("new_old"), sym("new_sz")]],
                            vec![sym("tc-store"), sym("old-bump"), sym("final_to")],
                            vec![
                                sym("while"),
                                vec![
                                    sym("and"),
                                    vec![sym("u<="), sym("s_cur"), sym("s_need")],
                                    vec![sym("u<"), sym("s_cur"), 1073741824]
                                ],
                                vec![sym("set!"), sym("s_cur"), vec![sym("shl"), sym("s_cur"), 1]]
                            ],
                            vec![sym("tc-store"), sym("semi-size"), sym("s_cur")],
                            vec![sym("tc-store"), sym("gc-bytes-live"), sym("live_o")],
                            vec![sym("tc-store"), sym("remset-count"), 0],
                            vec![
                                sym("tc-store"),
                                sym("gc-major-cnt"),
                                vec![sym("+"), vec![sym("tc-load"), sym("gc-major-cnt")], 1]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("alt_s"), 0],
                                    vec![sym("!="), sym("alt_s"), sym("os")],
                                    vec![sym("u>"), sym("alt_e"), sym("alt_s")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("ns"), 0],
                                        vec![sym("u>"), vec![sym("-"), sym("alt_e"), sym("alt_s")], sym("nsz")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("sys-void"), sym("munmap"), sym("ns"), vec![sym("-"), sym("ne"), sym("ns")]],
                                        vec![sym("set!"), sym("ns"), sym("alt_s")],
                                        vec![sym("set!"), sym("ne"), sym("alt_e")],
                                        vec![sym("tc-store"), sym("nursery-start"), sym("alt_s")],
                                        vec![sym("tc-store"), sym("nursery-end"), sym("alt_e")],
                                        vec![sym("tc-store"), sym("nursery-size"), vec![sym("-"), sym("alt_e"), sym("alt_s")]]
                                    ],
                                    vec![sym("sys-void"), sym("munmap"), sym("alt_s"), vec![sym("-"), sym("alt_e"), sym("alt_s")]]
                                ]
                            ],
                            vec![sym("tc-store"), sym("old-alt-start"), 0],
                            vec![sym("tc-store"), sym("old-alt-end"), 0],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("ns"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("hp-set"), sym("ns")],
                                    vec![sym("hl-set"), sym("ne")],
                                    vec![sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")]
                                ]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_w1s_old_trim",
                                sym("new_old"),
                                sym("new_sz"),
                                sym("live_o"),
                                sym("extra_need"),
                                vec![sym("if"), vec![sym("!="), sym("ns"), 0], vec![sym("-"), sym("ne"), sym("ns")], 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Compact no-BigInt `rt_w1n_f64_unbox_slow` and `rt_w1d_val_to_f32_bits` when BigInts are provably unconstructible.
// local
fn xa_be_wasm_diet_nobig_flt_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1n_f64_unbox_slow",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_err_not_num"],
            vec![sym("ret"), vec![sym("bits->f64"), 0]]
        ],
        vec![
            sym("routine"),
            "rt_w1d_val_to_f32_bits",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("i32")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("v"), sym("i64"), vec![sym("sar"), sym("w"), 3]]],
                        vec![sym("if"), vec![sym("=="), sym("v"), 0], vec![sym("ret"), vec![sym("trunc"), sym("i32"), 0]]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("neg"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("v"), 0], 1, 0]],
                                vec![
                                    sym("mag"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("!="), sym("neg"), 0], vec![sym("-"), 0, sym("v")], sym("v")]
                                ],
                                vec![sym("lz"), sym("i64"), vec![sym("clz"), sym("mag")]],
                                vec![sym("norm64"), sym("i64"), vec![sym("shl"), sym("mag"), sym("lz")]],
                                vec![sym("exp"), sym("i64"), vec![sym("-"), 63, sym("lz")]],
                                vec![sym("mant"), sym("i64"), vec![sym("shr"), sym("norm64"), 40]],
                                vec![sym("rem40"), sym("i64"), vec![sym("and"), sym("norm64"), 1099511627775]],
                                vec![sym("rnd"), sym("i64"), vec![sym("shr"), sym("rem40"), 39]],
                                vec![sym("stk"), sym("i64"), vec![sym("and"), sym("rem40"), 549755813887]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("rnd"), 0],
                                    vec![
                                        sym("or"),
                                        vec![sym("!="), sym("stk"), 0],
                                        vec![sym("!="), vec![sym("and"), sym("mant"), 1], 0]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("mant"), vec![sym("+"), sym("mant"), 1]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("shr"), sym("mant"), 24], 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("mant"), vec![sym("shr"), sym("mant"), 1]],
                                            vec![sym("set!"), sym("exp"), vec![sym("+"), sym("exp"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("fbits"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            vec![sym("shl"), vec![sym("+"), sym("exp"), 127], 23],
                                            vec![sym("and"), sym("mant"), 8388607]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("neg"), 0],
                                            vec![sym("or"), sym("fbits"), 2147483648],
                                            sym("fbits")
                                        ]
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
                        vec![sym("=="), sym("tg"), 5],
                        vec![
                            sym("=="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ],
                            216
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![
                            sym("f32->bits"),
                            vec![
                                sym("f64->f32"),
                                vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_err_not_num"],
                vec![sym("ret"), vec![sym("trunc"), sym("i32"), 0]]
            ]
        ]
    ]
}

/// Zero-heap fixnum-only FFI scalar marshalers when `has-big` is nil and every `i64`/`u64`/`int` export param is guarded.
// local
fn xa_be_wasm_diet_ffi_fix_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_i64_to_val",
            vec![vec![sym("x"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("s"), sym("i64"), vec![sym("shl"), sym("x"), 3]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("sar"), sym("s"), 3], sym("x")],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_i64ovf"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), sym("s")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_u64_to_val",
            vec![vec![sym("x"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>"), sym("x"), 1152921504606846975],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_i64ovf"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("x"), 3]]]
        ],
        vec![
            sym("routine"),
            "rt_ffi_val_to_i64",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("w"), 7], 0],
                    vec![sym("ret"), vec![sym("sar"), sym("w"), 3]]
                ],
                vec![sym("call-void"), "rt_err_not_num"],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_val_to_u64",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("w"), 7], 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("n"), sym("i64"), vec![sym("sar"), sym("w"), 3]]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("n"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_int_ovf"]],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![sym("ret"), sym("n")]
                    ]
                ],
                vec![sym("call-void"), "rt_err_not_num"],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Assemble all compact Wasm32 runtime overrides for raw-level overlay (pruned by closed-world `caps`).
// local
fn xa_be_wasm_rt_diet_overrides_for(caps: Val, rt_set: Val, compact_p: Val, ffi_fix_p: Val, mcu_p: Val) -> Val {
    let uses_syms = (!caps.get("uses-syms").is_none());
    let uses_heap = (!caps.get("uses-heap").is_none());
    let has_big = (!caps.get("has-big").is_none());
    let has_flt = (
        (!caps.get("has-f64").is_none()) ||
        (
            (!caps.get("has-f64v").is_none()) ||
            ((!caps.get("has-f32v").is_none()) || (!caps.get("has-f64s").is_none()))
        )
    );
    let r0 = cons(
        vec![
            sym("routine"),
            "rt_restore_heap_regs",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret")]
        ],
        cons(
            xa_be_wasm_diet_init_tc_routine(uses_syms, uses_heap, mcu_p),
            xa_append_fast(
                xa_be_wasm_diet_gc_hooks(uses_syms, rt_set, compact_p),
                xa_append_fast(
                    xa_be_wasm_diet_eq_routines(caps, has_flt, compact_p),
                    xa_append_fast(
                        xa_be_wasm_diet_hamt_routines(rt_set),
                        xa_append_fast(xa_be_wasm_diet_f32_dot_routines(), xa_be_wasm_diet_sym_routines(true))
                    )
                )
            )
        )
    );
    let r0a = if (!caps.get("uses-arena").is_none()) {
        r0
    } else {
        xa_append_fast(
            vec![
                vec![
                    sym("routine"),
                    "rt_w1s_arena_grow",
                    vec![vec![sym("need"), sym("i64")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("routine"),
                    "rt_w1s_sync_arenas",
                    vec![vec![sym("tc"), sym("i64")], vec![sym("base_hp"), sym("i64")]],
                    sym("->"),
                    None,
                    vec![sym("attrs"), sym("noguard")],
                    vec![sym("ret")]
                ]
            ],
            r0
        )
    };
    let r0b = if al_truthy(&(compact_p)) {
        xa_append_fast(
            xa_be_wasm_diet_compact_gc_loops(),
            xa_append_fast(
                xa_be_wasm_diet_compact_gc_run(),
                xa_append_fast(
                    xa_be_wasm_diet_compact_sha256_routine(),
                    xa_append_fast(
                        xa_be_wasm_diet_compact_heap_routines(),
                        xa_append_fast(
                            xa_be_wasm_diet_compact_vec_routines(),
                            xa_append_fast(xa_be_wasm_diet_compact_fbip_beam_routines(), r0a)
                        )
                    )
                )
            )
        )
    } else {
        r0a
    };
    let r0c = if (!caps.get("has-map").is_none()) {
        r0b
    } else {
        xa_append_fast(
            vec![
                vec![
                    sym("routine"),
                    "rt_w1d_hnode_eq",
                    vec![
                        vec![sym("hn1"), sym("val")],
                        vec![sym("hn2"), sym("val")],
                        vec![sym("rem"), sym("i64")],
                        vec![sym("slim"), sym("i64")]
                    ],
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_hnode_eq_sb",
                    vec![
                        vec![sym("hn1"), sym("val")],
                        vec![sym("hn2"), sym("val")],
                        vec![sym("rem"), sym("i64")],
                        vec![sym("slim"), sym("i64")]
                    ],
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_hnode_no_nan",
                    vec![vec![sym("hn"), sym("val")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![sym("ret"), 1]
                ]
            ],
            r0b
        )
    };
    let r0d = if ((!caps.get("has-f64s").is_none()) || (!caps.get("has-i64s").is_none())) {
        r0c
    } else {
        xa_append_fast(
            vec![
                vec![
                    sym("routine"),
                    "rt_vec_ref_raw",
                    vec![vec![sym("col"), sym("val")], vec![sym("idx"), sym("val")], vec![sym("is_i64"), sym("i64")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![sym("call-void"), "rt_err_type"],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_eq_cross_struct",
                    vec![
                        vec![sym("rs"), sym("val")],
                        vec![sym("bv"), sym("val")],
                        vec![sym("is_i64"), sym("i64")],
                        vec![sym("nrem"), sym("i64")],
                        vec![sym("slim"), sym("i64")]
                    ],
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![sym("ret"), 0]
                ]
            ],
            r0c
        )
    };
    let r1a = if al_truthy(&(has_big)) {
        r0d
    } else {
        xa_append_fast(
            xa_be_wasm_diet_nobig_flt_routines(),
            if al_truthy(&(ffi_fix_p)) {
                xa_append_fast(xa_be_wasm_diet_ffi_fix_routines(), r0d)
            } else {
                r0d
            }
        )
    };
    let r1 = if al_truthy(&(has_flt)) {
        r1a
    } else {
        xa_append_fast(xa_be_wasm_diet_no_f64_arith(rt_set), r1a)
    };
    let r2 = cons(
        vec![
            sym("routine"),
            "rt_f64_parse_fast_raw",
            vec![vec![sym("s"), sym("val")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]
        ],
        r1
    );
    let r3 = xa_append_fast(
        xa_be_wasm_diet_fmt_num_routines(has_big, compact_p),
        xa_append_fast(
            xa_be_wasm_diet_strbuf_i64_routines(),
            xa_append_fast(
                xa_be_wasm_diet_crc32c_routines(),
                xa_append_fast(
                    xa_be_wasm_diet_error_routines(),
                    xa_append_fast(
                        xa_be_wasm_diet_sget_routines(),
                        xa_append_fast(xa_be_wasm_diet_has_nan_routines(has_flt), r2)
                    )
                )
            )
        )
    );
    cons(
        xa_be_wasm_diet_put_routine(caps, rt_set),
        cons(
            xa_be_wasm_diet_at_routine(caps, rt_set),
            cons(
                xa_be_wasm_diet_str_routine(caps, rt_set),
                cons(
                    xa_be_wasm_diet_fmt_inner_routine(caps, rt_set),
                    cons(xa_be_wasm_diet_err_i64_routine(caps), cons(xa_be_wasm_diet_key_cmp_atom_routine(caps), r3))
                )
            )
        )
    )
}

/// True when `nm` is a generic arithmetic/formatting dispatcher whose `rt_f64_box` edge only runs if an f64 already exists.
// local
fn xa_be_wasm_generic_f64_hub_p(nm: Val) -> Val {
    xa_be_wasm_str_case(
        nm,
        ("rt_add2"(
            "rt_sub2",
            "rt_mul2",
            "rt_div2",
            "rt_mod2",
            "rt_w1n_add_slow",
            "rt_w1n_sub_slow",
            "rt_w1n_mul_slow",
            "rt_b_f64_add",
            "rt_b_f64_sub",
            "rt_b_f64_mul",
            "rt_b_f64_div",
            "rt_w1n_f64_add_slow",
            "rt_w1n_f64_sub_slow",
            "rt_w1n_f64_mul_slow",
            "rt_w1n_f64_div_slow",
            "rt_w1d_raws_at",
            "rt_w1d_fmt_inner",
            "rt_f64_box",
            "rt_w1d_f64_box",
            "rt_ffi_box_f64",
            "rt_b_f64_vec_ref",
            "rt_b_f32_vec_ref",
            "rt_vec_ref_raw"
        ))(true),
        else_(None)
    )
}

/// True when any non-hub surviving raw routine in `ks` calls `rt_f64_box` or `rt_w1d_f64_box`.
// local
fn xa_be_wasm_raw_has_f64_prod_p(ks: Val, body_m: Val, td: Val, bclo_tbl: Val) -> Val {
    if ks.is_none() {
        None
    } else {
        let nm = head(ks);
        let bh = (if al_truthy(&(xa_be_wasm_generic_f64_hub_p(nm))) { None } else { xa_sb_get(nm, body_m) });
        let refs = (if bh.is_none() { None } else { xa_air_rt_raw_scan_body(tail(bh), td, bclo_tbl, None) });
        if (al_truthy(&(xa_air_v_in_list_p("rt_f64_box", refs))) ||
            al_truthy(&(xa_air_v_in_list_p("rt_w1d_f64_box", refs)))) {
            true
        } else {
            xa_be_wasm_raw_has_f64_prod_p(tail(ks), body_m, td, bclo_tbl)
        }
    }
}

/// Set capability key `k` in `m` when already set or any runtime producer in `prods` survived in `rt-set`.
// local
fn xa_be_wasm_cap_or_rt(m: Val, k: Val, prods: Val, rt_set: Val) -> Val {
    if ((!m.get(k).is_none()) || al_truthy(&(xa_be_wasm_blk_live_p(prods, rt_set)))) {
        map_put(m, k, true)
    } else {
        m
    }
}

/// Refine closed-world capability flags from raw shaken `visited` + `body-m` before lowering, ensuring
/// runtime-constructed BigInts, typed vectors, slices, pids, symbols, arenas, heap, and floats are never missed.
// local
fn xa_be_wasm_refine_caps_raw(caps0: Val, visited: Val, body_m: Val, td: Val, bclo_tbl: Val) -> Val {
    let c1 = xa_be_wasm_cap_or_rt(caps0, "has-big", vec![
        "rt_alloc_big",
        "rt_w1n_alloc_big_raw",
        "rt_i64_to_val",
        "rt_u64_to_val",
        "rt_w1d_i64_to_val",
        "rt_w1d_u64_to_val",
        "rt_w1d_alloc_big2",
        "rt_w1d_i128_to_val",
        "rt_big_norm",
        "rt_cstr_to_num"
    ], visited);
    let c2 = xa_be_wasm_cap_or_rt(c1, "has-u8v", vec![
        "rt_b_u8_vec_make",
        "rt_b_u8_vec_from_list",
        "rt_w1d_u8_vec_make_slow",
        "rt_b_f64_vec_mask_filter",
        "rt_b_i32_vec_mask_range",
        "rt_b_sys_fd_read_bytes",
        "rt_b_fd_pread_u8",
        "rt_ffi_read_bytes"
    ], visited);
    let c3 = xa_be_wasm_cap_or_rt(c2, "has-i32v", vec![
        "rt_b_i32_vec_make",
        "rt_b_i32_vec_from_list",
        "rt_w1d_i32_vec_make_slow",
        "rt_b_f64_vec_filter_sel",
        "rt_b_i32_vec_filter_range",
        "rt_b_i32_vec_filter_sel",
        "rt_b_i32_vec_pack_cond",
        "rt_b_i32_vec_add"
    ], visited);
    let c4 = xa_be_wasm_cap_or_rt(c3, "has-i64v", vec![
        "rt_b_i64_vec_make",
        "rt_b_i64_vec_from_list",
        "rt_w1d_i64_vec_make_slow",
        "rt_b_i32_vec_hist",
        "rt_b_i64_vec_radix_part8",
        "rt_ffi_read_i64_vec"
    ], visited);
    let c5 = xa_be_wasm_cap_or_rt(c4, "has-f32v", vec![
        "rt_b_f32_vec_make",
        "rt_b_f32_vec_from_list",
        "rt_w1d_f32_vec_make_slow",
        "rt_b_f32_vec_add",
        "rt_b_f32_vec_scale"
    ], visited);
    let c6 = xa_be_wasm_cap_or_rt(c5, "has-f64v", vec![
        "rt_b_f64_vec_make",
        "rt_b_f64_vec_from_list",
        "rt_w1d_f64_vec_make_slow",
        "rt_b_f32_vec_dot_batch",
        "rt_b_f32_vec_dot_rows",
        "rt_b_i64_vec_hash_sum",
        "rt_b_i64_vec_radix_part8",
        "rt_ffi_read_f64_vec",
        "rt_b_fd_mmap_read_f64_vec"
    ], visited);
    let c7 = xa_be_wasm_cap_or_rt(c6, "has-slice", vec!["rt_b_slice", "rt_w1d_slice_alloc_slow"], visited);
    let c7b = xa_be_wasm_cap_or_rt(c7, "has-pid", vec!["rt_b_spawn", "rt_b_self", "rt_b_make_pid"], visited);
    let c7c = xa_be_wasm_cap_or_rt(c7b, "has-ext-bytes", vec!["rt_ext_bytes_from_str", "rt_ext_bytes_slice", "rt_ffi_ext_bytes_wrap"], visited);
    let c7d = xa_be_wasm_cap_or_rt(c7c, "has-mut-bytes", vec![
        "rt_mut_bytes_wrap",
        "rt_mut_bytes_len",
        "rt_mut_bytes_u8_at",
        "rt_mut_bytes_u16_at",
        "rt_mut_bytes_u32_at",
        "rt_mut_bytes_u8_set",
        "rt_mut_bytes_u16_set",
        "rt_mut_bytes_u32_set",
        "rt_mut_bytes_copy_from",
        "rt_mut_bytes_resolve"
    ], visited);
    let c8 = xa_be_wasm_cap_or_rt(c7d, "uses-syms", vec![
        "rt_intern_buf",
        "rt_intern_buf_ptr",
        "rt_b_string_to_symbol",
        "rt_str_range_to_sym",
        "rt_init_syms_wasm"
    ], visited);
    let c9 = xa_be_wasm_cap_or_rt(c8, "uses-arena", vec!["rt_arena_enter", "rt_arena_exit", "rt_arena_exit_mv", "rt_w2p_wasm_arena_unwind"], visited);
    let c10 = xa_be_wasm_cap_or_rt(c9, "uses-heap", vec![
        "rt_alloc",
        "rt_alloc_slow",
        "rt_str_alloc",
        "rt_old_alloc",
        "rt_gc_run",
        "rt_b_cons",
        "rt_b_vec",
        "rt_b_map_from_pairs",
        "rt_intern_buf_ptr"
    ], visited);
    let c11 = (if al_truthy(&(c10.get("uses-syms"))) { map_put(c10, "uses-heap", true) } else { c10 });
    let has_f64 = if (!c11.get("has-f64").is_none()) {
        true
    } else {
        if (!c11.get("has-f64v").is_none()) {
            true
        } else {
            if (!c11.get("has-f32v").is_none()) {
                true
            } else {
                if ((!visited.get("rt_f64_box").is_none()) || (!visited.get("rt_w1d_f64_box").is_none())) {
                    xa_be_wasm_raw_has_f64_prod_p(map_keys(visited), body_m, td, bclo_tbl)
                } else {
                    None
                }
            }
        }
    };
    if al_truthy(&(has_f64)) {
        map_put(c11, "has-f64", true)
    } else {
        c11
    }
}

/// Overlay Alien-S routine forms `forms` onto `(list body-m alias-m sigs lbl-m form-m ovr-set)`.
// local
fn xa_be_wasm_overlay_forms(forms: Val, st: Val, mark_ovr: Val) -> Val {
    if forms.is_none() {
        st
    } else {
        let f = head(forms);
        if (pairp(f) && (xa_air_rt_kw_str(head(f)) == "routine")) {
            let hdr = xa_air_rt_parse_routine_hdr(f);
            let nm = nth(0, hdr);
            let ps = nth(1, hdr);
            let rs = nth(2, hdr);
            let ats = nth(3, hdr);
            let bd = nth(4, hdr);
            let ar = (if al_truthy(&(xa_air_rt_variadic_rt_p(nm))) { -1 } else { xa_list_len(ps) });
            xa_be_wasm_overlay_forms(tail(forms), vec![
                xa_sb_put(nm, bd, nth(0, st)),
                xa_air_rt_shake_reg_attr_aliases(ats, nm, xa_sb_put(nm, nm, nth(1, st))),
                xa_sb_put(nm, rs, nth(2, st)),
                xa_air_rt_reg_entry_aliases(ats, ar, xa_sb_put(nm, vec![nm, None, ar], nth(3, st))),
                map_put(nth(4, st), nm, f),
                (if al_truthy(&(mark_ovr)) { map_put(nth(5, st), nm, true) } else { nth(5, st) })
            ], mark_ovr)
        } else {
            xa_be_wasm_overlay_forms(tail(forms), st, mark_ovr)
        }
    }
}

/// Collect exact Wasm32 runtime roots from user AIR operands `ops` (`const-p` true only for `h.const`).
// local
fn xa_be_wasm_root_ops(ops: Val, dm: Val, const_p: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        let a1 = xa_air_v_op_arg1(op);
        let acc1 = (if (al_truthy(&(const_p)) &&
            al_eq(tg, sym("imm-sym")) &&
            (!(string_downcase(a1.to_string()) == "t"))) { cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", acc)) } else { (if (al_truthy(&(const_p)) &&
            al_eq(tg, sym("imm-i")) &&
            numberp(a1) &&
            (!f64p(a1)) &&
            (!al_truthy(&(xa_be_a64_fixnum_fits(a1))))) { cons("rt_init_bigs_wasm", cons("rt_cstr_to_num", acc)) } else { (if al_eq(tg, sym("imm-data")) { {
            let e = (if dm.is_none() { None } else { dm.get(a1) });
            let kd = (if e.is_none() { "" } else { nth(0, e) });
            if (kd == "symbol") {
                cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", acc))
            } else if (kd == "bigint") {
                cons("rt_init_bigs_wasm", cons("rt_cstr_to_num", acc))
            } else if ((kd == "pair") || (kd == "vec") || (kd == "map")) {
                cons(
                    "rt_b_cons",
                    cons(
                        "rt_b_vec",
                        cons(
                            "rt_w2p_alloc_vec_nil",
                            cons(
                                "rt_rem_slot",
                                cons("rt_b_map_from_pairs", cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", acc)))
                            )
                        )
                    )
                )
            } else {
                acc
            }
        } } else { acc }) }) });
        xa_be_wasm_root_ops(tail(ops), dm, const_p, acc1)
    }
}

/// Collect exact Wasm32 runtime roots from user AIR instructions `i..n-1` onto `acc`.
// local
fn xa_be_wasm_root_insts(insts: Val, i: Val, n: Val, dm: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let a0 = xa_be_wasm_root_ops(args, dm, (op == "h.const"), acc);
        let a1 = (if ((op == "call") || (op == "call.u") || (op == "call.rt")) { {
            let cn = xa_air_v_callee_name(args);
            if (stringp(cn) && al_truthy(&(string_eq_at(cn, 0, "rt_")))) {
                cons(cn, a0)
            } else {
                a0
            }
        } } else { (if (op == "l.sym.addr") { {
            let sn = xa_air_v_op_arg1(head(args)).to_string();
            if al_truthy(&(string_eq_at(sn, 0, "rt_"))) {
                cons(sn, a0)
            } else {
                a0
            }
        } } else { (if (op == "l.alloc") { cons("rt_cons_slow", cons("rt_alloc_slow", cons("rt_alloc", cons("rt_gc_run", a0)))) } else { (if (op == "l.alloc.fill") { cons(
            "rt_alloc_slow",
            cons("rt_alloc", cons("rt_gc_run", cons("rt_wasm_alloc_fill", cons("rt_rem_slot", a0))))
        ) } else { (if (op == "l.store.wb") { cons("rt_rem_slot", a0) } else { (if (op == "h.clo.new") { if (xa_list_len(args) > 1) {
            cons(
                "rt_alloc_clo",
                cons("rt_rem_slot", cons("rt_alloc_slow", cons("rt_gc_run", cons("rt_err_arity_clo", a0))))
            )
        } else {
            cons("rt_err_arity_clo", a0)
        } } else { (if ((op == "call.clo") || (op == "h.mv.call")) { cons("rt_err_notfn", cons("rt_err_arity_clo", a0)) } else { (if ((op == "l.sdiv") || (op == "l.udiv") || (op == "l.srem") || (op == "l.urem")) { cons("rt_div_zero", a0) } else { (if ((op == "h.arena.enter") || (op == "h.arena.exit")) { cons(
            "rt_arena_enter",
            cons(
                "rt_arena_exit",
                cons("rt_arena_exit_mv", cons("rt_arena_unwind_to_depth", cons("rt_w2p_wasm_arena_unwind", a0)))
            )
        ) } else { (if (op == "l.bswap") { cons("rt_wasm_bswap64", a0) } else { (if (op == "l.mulh") { cons("rt_wasm_mulh", a0) } else { (if (op == "l.umulh") { cons("rt_wasm_umulh", a0) } else { (if (op == "l.sys") { cons(concat("rt_wasm_sys_", xa_air_v_op_arg1(head(args)).to_string()), a0) } else { (if ((op == "l.fma") || (op == "v.fma")) { cons("rt_fma_soft_f64", cons("rt_fma_soft_f32", a0)) } else { (if ((op == "l.fmsub") || (op == "v.fmsub")) { cons("rt_fmsub_soft_f64", cons("rt_fmsub_soft_f32", a0)) } else { (if ((op == "l.f16.widen") || (op == "v.f16.widen")) { cons("rt_f16_to_f32", a0) } else { (if ((op == "l.f16.narrow") || (op == "v.f16.narrow")) { cons("rt_f32_to_f16", a0) } else { a0 }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) });
        xa_be_wasm_root_insts(insts, al_wrap((i + 1)), n, dm, a1)
    }
}

/// Collect exact Wasm32 runtime roots across blocks `bi..nb-1` of a user function (including `unreachable` -> `rt_err_type`).
// local
fn xa_be_wasm_root_blks(blks: Val, bi: Val, nb: Val, dm: Val, acc: Val) -> Val {
    if (bi >= nb) {
        acc
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let insts = xa_air_blk_insts(b);
        let a0 = xa_be_wasm_root_insts(insts, 0, xa_air_v_ninsts(insts), dm, acc);
        let tm = xa_air_blk_term(b);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let a1 = xa_be_wasm_root_ops(targs, dm, None, a0);
        let rg = if ((!tm.is_none()) && (!xa_be_wasm_retguard(xa_air_term_attrs(tm)).is_none())) {
            cons(
                "rt_wasm_retguard",
                cons("rt_wasm_retguard_state", cons("rt_err_i64_val", cons("rt_err_type", a1)))
            )
        } else {
            a1
        };
        let a2 = (if ((top == "tailcall") || (top == "tailcall.u") || (top == "tailcall.rt")) { {
            let cn = xa_air_v_callee_name(targs);
            if (stringp(cn) && al_truthy(&(string_eq_at(cn, 0, "rt_")))) {
                cons(cn, rg)
            } else {
                rg
            }
        } } else { (if (top == "tailcall.clo") { cons("rt_err_notfn", cons("rt_err_arity_clo", rg)) } else { (if (top == "trap") { {
            let k = xa_air_v_op_arg1(head(targs)).to_string();
            cons(
                (if (k == "user") { "rt_b_error" } else { (if (k == "user_str") { "rt_wasm_error_str" } else { xa_air_rt_trap_label(k) }) }),
                rg
            )
        } } else { (if (top == "unreachable") { cons("rt_err_type", rg) } else { rg }) }) }) });
        xa_be_wasm_root_blks(blks, al_wrap((bi + 1)), nb, dm, a2)
    }
}

/// Collect exact Wasm32 runtime roots across all user functions `fns`.
// local
fn xa_be_wasm_root_fns(fns: Val, dm: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let blks = xa_air_fn_blocks(head(fns));
        xa_be_wasm_root_fns(tail(fns), dm, xa_be_wasm_root_blks(blks, 0, xa_air_v_nblks(blks), dm, acc))
    }
}

/// True when `s` is a built-in Wasm32 backend intrinsic or unconditionally emitted Wasm static data cell (safe on the
/// zero-portable fast path without overlaying `xa-be-wasm-rt-diet-overrides-for`).
// local
fn xa_be_wasm_fast_builtin_p(s: Val) -> Val {
    (
        (s == "rt_wasm_memory_size") ||
        (
            (s == "rt_wasm_memory_grow") ||
            (
                (s == "rt_wasm_host_write") ||
                (
                    (s == "rt_wasm_host_read") ||
                    (
                        (s == "rt_wasm_host_exit") ||
                        (
                            (s == "rt_wasm_clock_ns") ||
                            (
                                (s == "rt_wasm_wall_ns") ||
                                (
                                    (s == "rt_wasm_stack_trap") ||
                                    (
                                        (s == "rt_wasm_oob_trap") ||
                                        (
                                            (s == "rt_wasm_sync_memlim") ||
                                            (
                                                (s == "rt_wasm_host_return") ||
                                                (
                                                    (s == "rt_wasm_reset_state") ||
                                                    (
                                                        (s == "rt_wasm_leaf_cold") ||
                                                        (
                                                            (s == "rt_wasm_msg_i64ovf") ||
                                                            (
                                                                (s == "rt_wasm_restore_state") ||
                                                                (
                                                                    (s == "rt_wasm_image_end") ||
                                                                    (
                                                                        (s == "rt_wasm_mmap_base") ||
                                                                        (
                                                                            (s == "rt_wasm_mm_brk") ||
                                                                            (
                                                                                (s == "rt_wasm_mm_free") ||
                                                                                (
                                                                                    (s == "rt_wasm_ffi_base") ||
                                                                                    (
                                                                                        (s == "rt_wasm_ffi_extent") ||
                                                                                        (
                                                                                            (s == "rt_wasm_ffi_free_head") ||
                                                                                            (
                                                                                                (s == "rt_wasm_ffi_limit") ||
                                                                                                (
                                                                                                    (s == "rt_wasm_msg_oob") ||
                                                                                                    (
                                                                                                        (s == "rt_wasm_msg_stk") ||
                                                                                                        (
                                                                                                            (s == "rt_wasm_sp_nl") ||
                                                                                                            (
                                                                                                                (s == "rt_wasm_tail_argv") ||
                                                                                                                (
                                                                                                                    (s == "rt_wasm_scratch_cells") ||
                                                                                                                    (
                                                                                                                        (s == "rt_wasm_static_str_t") ||
                                                                                                                        (
                                                                                                                            (s == "rt_wasm_static_sym_t") ||
                                                                                                                            (
                                                                                                                                (s == "rt_semi_size") ||
                                                                                                                                (
                                                                                                                                    (s == "rt_hash_seed") ||
                                                                                                                                    (
                                                                                                                                        (s == "rt_val_empty_str") ||
                                                                                                                                        ((s == "rt_str_empty") || ((s == "rt_val_t") || (s == "rt_main_stk_limit")))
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
    )
}

/// True when every symbol in `ks` is either in `own-alias` or a built-in Wasm32 intrinsic/static data cell.
// local
fn xa_be_wasm_all_fast_ok_p(ks: Val, own_alias: Val) -> Val {
    if ks.is_none() {
        true
    } else {
        let s = head(ks);
        if (al_truthy(&(xa_sb_has_p(s, own_alias))) || al_truthy(&(xa_be_wasm_fast_builtin_p(s)))) {
            xa_be_wasm_all_fast_ok_p(tail(ks), own_alias)
        } else {
            None
        }
    }
}

/// Filter routine forms in `forms` to those visited in `vis` and matching `want-ovr` membership in `ovr-set`.
// local
fn xa_be_wasm_pick_forms(forms: Val, vis: Val, ovr_set: Val, want_ovr: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f) && (xa_air_rt_kw_str(head(f)) == "routine")) {
            let nm = xa_air_rt_routine_name(f);
            let keep = ((!vis.get(nm).is_none()) && al_eq((!ovr_set.get(nm).is_none()), want_ovr));
            xa_be_wasm_pick_forms(tail(forms), vis, ovr_set, want_ovr, (if al_truthy(&(keep)) { cons(f, acc) } else { acc }))
        } else {
            xa_be_wasm_pick_forms(tail(forms), vis, ovr_set, want_ovr, acc)
        }
    }
}

/// Collect visited own/override forms from `form-m` in deterministic order `names` (deduplicated via `seen`).
// local
fn xa_be_wasm_pick_own(names: Val, vis: Val, form_m: Val, seen: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let nm = head(names);
        if (vis.get(nm).is_none() || (!seen.get(nm).is_none())) {
            xa_be_wasm_pick_own(tail(names), vis, form_m, seen, acc)
        } else {
            let f = form_m.get(nm);
            xa_be_wasm_pick_own(tail(names), vis, form_m, map_put(seen, nm, true), (if f.is_none() { acc } else { cons(f, acc) }))
        }
    }
}

/// True when maps `m1` and `m2` contain the exact same key set (used for monotonic fixpoint convergence).
// local
fn xa_be_wasm_map_eq_p(m1: Val, m2: Val) -> Val {
    (if (m1.len() == m2.len()) { xa_be_wasm_nf_all_in_p(map_keys(m1), m2) } else { None })
}

/// Compute exact raw-shaking roots for one fixpoint iteration given base `roots`, current `caps`, and previous `vis`.
// local
fn xa_be_wasm_rt_iter_roots(roots: Val, caps: Val, vis: Val) -> Val {
    let w0 = if al_truthy(&(caps.get("uses-heap"))) {
        xa_append_fast(vec!["rt_gc_run", "rt_alloc_slow", "rt_rem_slot", "rt_wasm_alloc_fill"], roots)
    } else {
        roots
    };
    let w1 = if al_truthy(&(caps.get("uses-arena"))) {
        xa_append_fast(vec!["rt_arena_unwind_to_depth", "rt_w2p_wasm_arena_unwind"], w0)
    } else {
        w0
    };
    let w2 = if al_truthy(&(caps.get("uses-syms"))) {
        cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", w1))
    } else {
        w1
    };
    let w3 = if al_truthy(&(caps.get("has-big"))) {
        cons("rt_init_bigs_wasm", cons("rt_cstr_to_num", w2))
    } else {
        w2
    };
    let w4 = if ((!vis.is_none()) && al_truthy(&(vis.get("rt_call_clo")))) {
        cons("rt_err_notfn", w3)
    } else {
        w3
    };
    if ((!vis.is_none()) && al_truthy(&(vis.get("rt_call_clo_vec")))) {
        cons("rt_err_notfn", cons("rt_err_not_vec", cons("rt_prim_oob", w4)))
    } else {
        w4
    }
}

/// True when S-expr `x` is a strippable ext-bytes (`sub`/`kind` 64, `code` 22) or mut-bytes (`sub`/`kind` 96, `code` 23)
/// atomic equality test under `(strip-eb strip-mb)`.
// local
fn xa_be_wasm_eb_atom_test_p(x: Val, strip_eb: Val, strip_mb: Val) -> Val {
    if pairp(x) {
        if al_eq(head(x), sym("==")) {
            if pairp(tail(x)) {
                if pairp(tail(tail(x))) {
                    if tail(tail(tail(x))).is_none() {
                        al_or(
                            if al_truthy(&(strip_eb)) {
                                (
                                    ((al_eq(nth(1, x), sym("sub")) || al_eq(nth(1, x), sym("kind"))) && (nth(2, x) == 64)) ||
                                    (al_eq(nth(1, x), sym("code")) && (nth(2, x) == 22))
                                )
                            } else {
                                None
                            },
                            || if al_truthy(&(strip_mb)) {
                                (
                                    ((al_eq(nth(1, x), sym("sub")) || al_eq(nth(1, x), sym("kind"))) && (nth(2, x) == 96)) ||
                                    (al_eq(nth(1, x), sym("code")) && (nth(2, x) == 23))
                                )
                            } else {
                                None
                            }
                        )
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when every element of `xs` satisfies `xa-be-wasm-eb-atom-test-p`.
// local
fn xa_be_wasm_eb_all_atoms_p(xs: Val, strip_eb: Val, strip_mb: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!(al_truthy(&(xa_be_wasm_eb_atom_test_p(head(xs), strip_eb, strip_mb))))) {
        None
    } else {
        xa_be_wasm_eb_all_atoms_p(tail(xs), strip_eb, strip_mb)
    }
}

/// True when S-expr `x` is a strippable test (single equality or `(or ...)` whose arms are all strippable).
// local
fn xa_be_wasm_eb_test_p(x: Val, strip_eb: Val, strip_mb: Val) -> Val {
    al_or(
        xa_be_wasm_eb_atom_test_p(x, strip_eb, strip_mb),
        || if pairp(x) {
            if al_eq(head(x), sym("or")) {
                (if pairp(tail(x)) { xa_be_wasm_eb_all_atoms_p(tail(x), strip_eb, strip_mb) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Strip unreachable ext-bytes/mut-bytes arms and revert ext-bytes GC bitmasks in one Alien-S expression.
/// Uses explicit continuation stack so Stage-0 compliance holds (zero non-tail direct self-recursion).
// local
fn xa_be_wasm_strip_eb_expr(expr: Val, strip_eb: Val, strip_mb: Val) -> Val {
    xa_be_wasm_strip_eb_step(expr, strip_eb, strip_mb, None)
}

/// Continuation trampoline for `xa-be-wasm-strip-eb-expr`.
// local
fn xa_be_wasm_strip_eb_step(x: Val, strip_eb: Val, strip_mb: Val, k: Val) -> Val {
    if (al_truthy(&(strip_eb)) && (x == 38306088)) {
        xa_be_wasm_strip_eb_cont(38305832, strip_eb, strip_mb, k)
    } else if (al_truthy(&(strip_eb)) && (x == 577282360)) {
        xa_be_wasm_strip_eb_cont(577282104, strip_eb, strip_mb, k)
    } else if (al_truthy(&(strip_eb)) && (x == 577282362)) {
        xa_be_wasm_strip_eb_cont(577282106, strip_eb, strip_mb, k)
    } else if (!pairp(x)) {
        xa_be_wasm_strip_eb_cont(x, strip_eb, strip_mb, k)
    } else if (al_eq(head(x), sym("if")) &&
        pairp(tail(x)) &&
        al_truthy(&(xa_be_wasm_eb_test_p(nth(1, x), strip_eb, strip_mb))) &&
        tail(tail(tail(x))).is_none()) {
        xa_be_wasm_strip_eb_cont(vec![sym("progn")], strip_eb, strip_mb, k)
    } else {
        xa_be_wasm_strip_eb_list(x, None, al_eq(head(x), sym("or")), strip_eb, strip_mb, k)
    }
}

/// Strip elements of list `xs`, dropping strippable tests from `(or ...)` forms and unwrapping 1-arm `(or a)`.
// local
fn xa_be_wasm_strip_eb_list(xs: Val, acc: Val, or_p: Val, strip_eb: Val, strip_mb: Val, k: Val) -> Val {
    if xs.is_none() {
        let res = reverse(acc);
        let v = if (al_truthy(&(or_p)) && pairp(res) && pairp(tail(res)) && tail(tail(res)).is_none()) {
            head(tail(res))
        } else {
            res
        };
        xa_be_wasm_strip_eb_cont(v, strip_eb, strip_mb, k)
    } else if (al_truthy(&(or_p)) && al_truthy(&(xa_be_wasm_eb_test_p(head(xs), strip_eb, strip_mb)))) {
        xa_be_wasm_strip_eb_list(tail(xs), acc, or_p, strip_eb, strip_mb, k)
    } else {
        xa_be_wasm_strip_eb_step(head(xs), strip_eb, strip_mb, cons(vec![acc, tail(xs), or_p], k))
    }
}

/// Apply one continuation frame of `xa-be-wasm-strip-eb-step`.
// local
fn xa_be_wasm_strip_eb_cont(v: Val, strip_eb: Val, strip_mb: Val, k: Val) -> Val {
    if k.is_none() {
        v
    } else {
        let fr = head(k);
        xa_be_wasm_strip_eb_list(nth(1, fr), cons(v, nth(0, fr)), nth(2, fr), strip_eb, strip_mb, tail(k))
    }
}

/// Shared routine names stripped of ext-bytes/mut-bytes arms when those types are absent.
// local
fn xa_be_wasm_eb_names() -> Val {
    vec![
        "rt_type_name",
        "rt_w1d_hash_d",
        "rt_wasm_retguard",
        "rt_gc_scan_obj",
        "rt_w1s_gc_scan_major_loop",
        "rt_w1s_gc_scan_minor_loop",
        "rt_w1s_arena_evac_val",
        "rt_w1s_evac_slots",
        "rt_w1s_remset_ptr_obj_p",
        "rt_w1s_gc_scan_obj_2gen",
        "rt_w1s_gc_scan_obj_minor"
    ]
}

/// Collect routine forms matching `xa-be-wasm-eb-names` into a name -> form map for zero-bloat Wasm32 pruning.
// local
fn xa_be_wasm_eb_collect_forms(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        xa_be_wasm_eb_collect_forms(tail(forms), if (pairp(f) &&
                (xa_air_rt_kw_str(head(f)) == "routine") &&
                pairp(tail(f)) &&
                stringp(nth(1, f)) &&
                al_truthy(&(xa_tgt_impl_has_p(xa_be_wasm_eb_names(), nth(1, f))))) {
            map_put(acc, nth(1, f), f)
        } else {
            acc
        })
    }
}

/// Produce stripped Wasm32 overrides for shared routines containing kind-64/96 / code-22/23 arms when absent.
// local
fn xa_be_wasm_eb_zero_bloat_overrides(caps: Val, eb_fmap: Val, st_base: Val) -> Val {
    let strip_eb = (!al_truthy(&(caps.get("has-ext-bytes"))));
    let strip_mb = (!al_truthy(&(caps.get("has-mut-bytes"))));
    if ((!al_truthy(&(strip_eb))) && (!al_truthy(&(strip_mb)))) {
        None
    } else {
        xa_be_wasm_eb_zb_loop(xa_be_wasm_eb_names(), eb_fmap, nth(4, st_base), strip_eb, strip_mb, None)
    }
}

/// Lookup and strip each named routine in `nms` from `ovrmap` (preferred) or `base-fmap`, prepending to `acc`.
// local
fn xa_be_wasm_eb_zb_loop(nms: Val, base_fmap: Val, ovrmap: Val, strip_eb: Val, strip_mb: Val, acc: Val) -> Val {
    if nms.is_none() {
        acc
    } else {
        let nm = head(nms);
        let f0 = ovrmap.get(nm);
        let f = (if f0.is_none() { base_fmap.get(nm) } else { f0 });
        xa_be_wasm_eb_zb_loop(tail(nms), base_fmap, ovrmap, strip_eb, strip_mb, (if f.is_none() { acc } else { cons(xa_be_wasm_strip_eb_expr(f, strip_eb, strip_mb), acc) }))
    }
}

/// Run monotonic capability-refinement and raw runtime shaking to a genuine fixpoint (fails closed if `rem` exhausts).
// local
fn xa_be_wasm_rt_fixpoint(rem: Val, caps: Val, vis: Val, st0: Val, rt_full_set: Val, own_base: Val, base_roots: Val, td: Val, bclo_tbl: Val, compact_p: Val, eb_fmap: Val, ffi_fix_p: Val, mcu_p: Val) -> Val {
    let ovrs0 = xa_append_fast(
        own_base,
        xa_append_fast(
            xa_be_wasm_rt_override_routines(),
            xa_append_fast(
                xa_be_wasm_bulk_rt_overrides(),
                xa_append_fast(
                    xa_be_wasm_r5_png_overrides(),
                    xa_be_wasm_rt_diet_overrides_for(caps, rt_full_set, compact_p, ffi_fix_p, mcu_p)
                )
            )
        )
    );
    let st_pre = xa_be_wasm_overlay_forms(ovrs0, st0, true);
    let zb = xa_be_wasm_eb_zero_bloat_overrides(caps, eb_fmap, st_pre);
    let st = (if zb.is_none() { st_pre } else { xa_be_wasm_overlay_forms(zb, st_pre, true) });
    let w = xa_be_wasm_rt_iter_roots(base_roots, caps, vis);
    let vis_next = xa_air_rt_raw_worklist_indexed(w, HashMap::new(), nth(1, st), nth(0, st), td, bclo_tbl, None);
    let caps_next = xa_be_wasm_refine_caps_raw(caps, vis_next, nth(0, st), td, bclo_tbl);
    if ((!vis.is_none()) &&
        al_truthy(&(xa_be_wasm_map_eq_p(caps, caps_next))) &&
        al_truthy(&(xa_be_wasm_map_eq_p(vis, vis_next)))) {
        vec![caps_next, vis_next, st]
    } else if (rem <= 1) {
        panic!("{}", "xa-be-wasm: runtime capability/shaking fixpoint did not converge");
    } else {
        xa_be_wasm_rt_fixpoint(al_wrap((rem - 1)), caps_next, vis_next, st0, rt_full_set, own_base, base_roots, td, bclo_tbl, compact_p, eb_fmap, ffi_fix_p, mcu_p)
    }
}

/// Collect exact `rt_ffi_*` param marshalers for export-c parameter list `ps`.
// local
fn xa_be_wasm_exp_proots(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xa_be_wasm_exp_proots(tail(ps), xa_be_wasm_str_case(
            tail(head(ps)).to_string(),
            ("i64"("int", "i32"))(cons("rt_ffi_i64_to_val", acc)),
            ("u64"("u32", "c-ptr"))(cons("rt_ffi_u64_to_val", acc)),
            "bool"(cons("rt_ffi_bool_to_val", acc)),
            "f64"("f32")(cons("rt_ffi_box_f64", acc)),
            "c-str"(cons("rt_ffi_cstr_to_val", acc)),
            "c-bytes"(cons("rt_ffi_cbytes_to_val", acc)),
            "c-mut-bytes"(cons("rt_ffi_cmutbytes_to_val", acc)),
            else_(acc)
        ))
    }
}

/// Collect exact `rt_ffi_*` param and return marshalers required across all export-c descriptors `exps`.
// local
fn xa_be_wasm_exp_roots(exps: Val, acc: Val) -> Val {
    if exps.is_none() {
        acc
    } else {
        let d = head(exps);
        let a0 = xa_be_wasm_exp_proots(xa_ffi_exp_params(d), acc);
        xa_be_wasm_exp_roots(tail(exps), xa_be_wasm_str_case(
            xa_ffi_exp_ret(d).to_string(),
            "i64"("int")(cons("rt_ffi_val_to_i64", a0)),
            "u64"(cons("rt_ffi_val_to_u64", a0)),
            "i32"(cons("rt_ffi_val_to_i32", a0)),
            "u32"("c-ptr")(cons("rt_ffi_val_to_u32", a0)),
            "bool"(cons("rt_ffi_val_to_bool", a0)),
            "f64"(cons("rt_ffi_val_to_f64", a0)),
            "f32"(cons("rt_ffi_val_to_f32", a0)),
            else_(a0)
        ))
    }
}

/// Scan instructions `i..n-1` of an entry guard block, recording `rt_wasm_chk_i64` vars until the first non-guard op.
// local
fn xa_be_wasm_fn_fix_insts(insts: Val, i: Val, n: Val, ok: Val) -> Val {
    if (i >= n) {
        cons(true, ok)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if ((op == "call.rt") &&
            (xa_air_v_callee_name(args) == "rt_wasm_chk_i64") &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) {
            xa_be_wasm_fn_fix_insts(insts, al_wrap((i + 1)), n, map_put(ok, xa_air_v_op_arg1(nth(1, args)), true))
        } else if ((op == "l.val.bits") ||
            (op == "l.and") ||
            (op == "l.eq") ||
            (op == "l.ne") ||
            (op == "h.const") ||
            (op == "h.refine")) {
            xa_be_wasm_fn_fix_insts(insts, al_wrap((i + 1)), n, ok)
        } else {
            cons(None, ok)
        }
    }
}

/// Walk entry fixnum-guard blocks of `fn` (supporting both outlined `rt_wasm_chk_i64` and raw `br` -> `trap i64` diamonds).
// local
fn xa_be_wasm_fn_fix_walk(blks: Val, bidx: Val, bi: Val, rem: Val, ok: Val) -> Val {
    if (bi.is_none() || (rem <= 0)) {
        ok
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let insts = xa_air_blk_insts(b);
        let ni = xa_air_v_ninsts(insts);
        let sr = xa_be_wasm_fn_fix_insts(insts, 0, ni, ok);
        let ok1 = tail(sr);
        let tm = xa_air_blk_term(b);
        if (head(sr).is_none() || tm.is_none()) {
            ok1
        } else {
            let top = xa_air_term_op(tm).to_string();
            let ta = xa_air_term_args(tm);
            if ((top == "jump") &&
                pairp(ta) &&
                al_eq(head(head(ta)), sym("blk-ref")) &&
                (nth(2, head(ta))).is_none()) {
                xa_be_wasm_fn_fix_walk(blks, bidx, bidx.get(nth(1, head(ta))), al_wrap((rem - 1)), ok1)
            } else if ((top == "br") &&
                (xa_list_len(ta) >= 3) &&
                al_eq(xa_air_v_op_tag(head(ta)), sym("var")) &&
                al_eq(head(nth(1, ta)), sym("blk-ref")) &&
                (nth(2, nth(1, ta))).is_none() &&
                al_eq(head(nth(2, ta)), sym("blk-ref")) &&
                (nth(2, nth(2, ta))).is_none()) {
                let gv = xa_be_wasm_blk_tag0_var(insts, 0, ni, xa_air_v_op_arg1(head(ta)), HashMap::new(), HashMap::new(), HashMap::new());
                if gv.is_none() {
                    ok1
                } else {
                    let ok_bn = nth(1, (if al_truthy(&(tail(gv))) { nth(1, ta) } else { nth(2, ta) }));
                    let tr_bi = bidx.get(nth(1, (if al_truthy(&(tail(gv))) { nth(2, ta) } else { nth(1, ta) })));
                    let tb = (if tr_bi.is_none() { None } else { xa_air_v_blk_at(blks, tr_bi) });
                    let ttm = (if tb.is_none() { None } else { xa_air_blk_term(tb) });
                    let tta = (if ttm.is_none() { None } else { xa_air_term_args(ttm) });
                    if ((!tb.is_none()) &&
                        (xa_air_v_ninsts(xa_air_blk_insts(tb)) == 0) &&
                        (!ttm.is_none()) &&
                        (xa_air_term_op(ttm).to_string() == "trap") &&
                        (xa_list_len(tta) == 2) &&
                        (xa_air_v_op_arg1(head(tta)).to_string() == "i64") &&
                        al_eq(xa_air_v_op_tag(nth(1, tta)), sym("var")) &&
                        (xa_air_v_op_arg1(nth(1, tta)) == head(gv))) {
                        xa_be_wasm_fn_fix_walk(blks, bidx, bidx.get(ok_bn), al_wrap((rem - 1)), map_put(ok1, head(gv), true))
                    } else {
                        ok1
                    }
                }
            } else {
                ok1
            }
        }
    }
}

/// Verify every export-c parameter in `eps` fits in fixnum/imm or is entry-guarded as `i64` in `ok`.
// local
fn xa_be_wasm_exp_pfix_p(eps: Val, fps: Val, ok: Val) -> Val {
    if eps.is_none() {
        true
    } else if fps.is_none() {
        None
    } else {
        let ty = tail(head(eps)).to_string();
        let pn = xa_air_v_param_name(head(fps));
        if ((ty == "i32") || (ty == "u32") || (ty == "c-ptr") || (ty == "bool")) {
            xa_be_wasm_exp_pfix_p(tail(eps), tail(fps), ok)
        } else if (((ty == "i64") || (ty == "int") || (ty == "u64")) && (!ok.get(pn).is_none())) {
            xa_be_wasm_exp_pfix_p(tail(eps), tail(fps), ok)
        } else {
            None
        }
    }
}

/// True when every export in `exps` has zero heap-allocating params and entry-guards all 64-bit integer params as `i64`.
// local
fn xa_be_wasm_exps_fix_p(exps: Val, fns: Val) -> Val {
    if exps.is_none() {
        true
    } else {
        let d = head(exps);
        let fn_ = xa_be_wasm_find_fn(xa_ffi_exp_alien_fn(d).to_string(), fns);
        if (fn_.is_none() || (xa_air_v_nblks(xa_air_fn_blocks(fn_)) <= 0)) {
            None
        } else {
            let blks = xa_air_fn_blocks(fn_);
            let ep = xa_air_blk_params(xa_air_v_blk_at(blks, 0));
            let fps = (if ep.is_none() { xa_air_fn_params(fn_) } else { ep });
            let ok = xa_be_wasm_fn_fix_walk(blks, xa_air_fn_blkidx(fn_), 0, 32, HashMap::new());
            if al_truthy(&(xa_be_wasm_exp_pfix_p(xa_ffi_exp_params(d), fps, ok))) {
                xa_be_wasm_exps_fix_p(tail(exps), fns)
            } else {
                None
            }
        }
    }
}

/// Find AIR-L function named `nm` in list `fns`, or nil.
pub fn xa_be_wasm_find_fn(nm: Val, fns: Val) -> Val {
    if fns.is_none() {
        None
    } else if (xa_air_fn_name(head(fns)).to_string() == nm) {
        head(fns)
    } else {
        xa_be_wasm_find_fn(nm, tail(fns))
    }
}

/// Build and tree-shake the Wasm runtime with optional MCU zero-pointer-FFI shaking (`allow-mcu`).
pub fn xa_be_wasm_build_rt_mode(td: Val, lmod: Val, cmod: Val, dm: Val, bclo_flbls: Val, bclo_refs0: Val, exps: Val, exts: Val, caps0: Val, lib_p: Val, allow_mcu: Val) -> Val {
    let bclo_tbl = xa_air_rt_bclo_table();
    let ufns = xa_air_mod_funcs(lmod);
    let ffi_fix_p = (if pairp(exps) { xa_be_wasm_exps_fix_p(exps, ufns) } else { None });
    let caps_in = if al_truthy(&(ffi_fix_p)) {
        xa_be_wasm_analyze_caps(lmod, dm, None, exts, bclo_flbls)
    } else {
        caps0
    };
    let mcu_p = if al_truthy(&(allow_mcu)) {
        xa_be_wasm_mcu_cand_p(td, lib_p, caps_in, exps, exts, bclo_flbls, ufns)
    } else {
        None
    };
    let seed_rt = if al_truthy(&(mcu_p)) {
        vec!["rt_init_main_tc"]
    } else {
        vec!["rt_init_main_tc", "rt_wasm_ffi_alloc", "rt_wasm_ffi_free"]
    };
    let r0 = xa_be_wasm_root_fns(ufns, dm, xa_append_fast(bclo_flbls, seed_rt));
    let r1 = (if pairp(bclo_flbls) { cons("rt_err_arity_clo", r0) } else { r0 });
    let r2 = (if pairp(exps) { xa_be_wasm_exp_roots(exps, r1) } else { r1 });
    let r3a = if (pairp(exts) || al_truthy(&(caps_in.get("uses-ffi-cleanup")))) {
        cons("rt_ffi_cleanup_unwind", r2)
    } else {
        r2
    };
    let r3 = if (al_truthy(&(xa_tgt_impl_has_p(r0, "rt_ffi_handle_take"))) ||
            al_truthy(&(xa_tgt_impl_has_p(r0, "rt_ffi_handle_new")))) {
        cons("rt_ffi_handle_poison_busy", r3a)
    } else {
        r3a
    };
    let r4 = if al_truthy(&(caps_in.get("uses-arena"))) {
        xa_append_fast(
            vec![
                "rt_arena_unwind_to_depth",
                "rt_w2p_wasm_arena_unwind",
                "rt_arena_enter",
                "rt_arena_exit",
                "rt_arena_exit_mv"
            ],
            r3
        )
    } else {
        r3
    };
    let r5 = if al_truthy(&(caps_in.get("uses-syms"))) {
        cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", r4))
    } else {
        r4
    };
    let r6 = if al_truthy(&(caps_in.get("has-big"))) {
        cons("rt_init_bigs_wasm", cons("rt_cstr_to_num", r5))
    } else {
        r5
    };
    let own_base = xa_append_fast(
        xa_be_wasm_rt_sys_routines(),
        xa_append_fast(xa_be_wasm_rt_helper_routines(), xa_be_wasm_rt_ffi_routines())
    );
    let fast_try = (
        caps_in.get("uses-heap").is_none() &&
        (
            caps_in.get("uses-syms").is_none() &&
            (
                caps_in.get("uses-arena").is_none() &&
                (
                    caps_in.get("uses-ffi-cleanup").is_none() &&
                    (exps.is_none() && (exts.is_none() && bclo_flbls.is_none()))
                )
            )
        )
    );
    let fast_forms = if al_truthy(&(fast_try)) {
        cons(
            xa_be_wasm_diet_init_tc_routine(None, None, None),
            cons(
                vec![
                    sym("routine"),
                    "rt_restore_heap_regs",
                    None,
                    sym("->"),
                    None,
                    vec![sym("attrs"), sym("noguard")],
                    vec![sym("ret")]
                ],
                cons(
                    vec![
                        sym("routine"),
                        "rt_sb_stack_err",
                        None,
                        sym("->"),
                        None,
                        vec![sym("attrs"), sym("noguard"), sym("noreturn")],
                        vec![sym("call-void"), "rt_wasm_stack_trap"],
                        vec![sym("ret")]
                    ],
                    own_base
                )
            )
        )
    } else {
        None
    };
    let fst = if al_truthy(&(fast_try)) {
        xa_be_wasm_overlay_forms(fast_forms, vec![
            HashMap::new(),
            HashMap::new(),
            xa_be_wasm_intrinsic_sigs(xa_air_rt_default_sigs()),
            HashMap::new(),
            HashMap::new(),
            HashMap::new()
        ], true)
    } else {
        None
    };
    let fvis = if al_truthy(&(fast_try)) {
        xa_air_rt_raw_worklist_indexed(r6, HashMap::new(), nth(1, fst), nth(0, fst), td, bclo_tbl, None)
    } else {
        None
    };
    if (al_truthy(&(fast_try)) && al_truthy(&(xa_be_wasm_all_fast_ok_p(map_keys(fvis), nth(1, fst))))) {
        let ofrms = xa_be_wasm_pick_own(map_keys(nth(5, fst)), fvis, nth(4, fst), HashMap::new(), None);
        let ofns = xa_air_rt_lower_routines(ofrms, td, nth(2, fst));
        vec![None, ofns, HashMap::new(), HashMap::new(), None, caps_in, bclo_refs0, None]
    } else {
        xa_be_wasm_build_rt_general(td, cmod, r6, own_base, bclo_refs0, bclo_tbl, caps_in, ffi_fix_p, mcu_p)
    }
}

/// General single-pass Wasm32 runtime builder when at least one portable runtime routine is reachable.
// local
fn xa_be_wasm_build_rt_general(td: Val, cmod: Val, roots: Val, own_base: Val, bclo_refs0: Val, bclo_tbl: Val, caps0: Val, ffi_fix_p: Val, mcu_p: Val) -> Val {
    let wo = nth(8, td);
    let compact_p = ((!wo.is_none()) && (!wo.get("compact").is_none()));
    let forms = xa_air_rt_full_merged_forms_for(td);
    let maps = xa_air_rt_raw_build_maps_and_lbls(
        forms,
        HashMap::new(),
        HashMap::new(),
        xa_be_wasm_intrinsic_sigs(xa_air_rt_default_sigs()),
        None,
        HashMap::new()
    );
    let st0 = vec![nth(0, maps), nth(1, maps), nth(2, maps), nth(4, maps), HashMap::new(), HashMap::new()];
    let rt_full_set = nth(0, maps);
    let sys_roots = vec![
        "rt_sb_stack_err",
        "rt_wasm_sys_mmap",
        "rt_wasm_sys_munmap",
        "rt_wasm_sys_write",
        "rt_wasm_sys_read",
        "rt_wasm_sys_exit_group",
        "rt_wasm_sys_exit",
        "rt_wasm_sys_clock_gettime",
        "rt_wasm_bswap64",
        "rt_wasm_umulh",
        "rt_wasm_mulh"
    ];
    let base_roots = xa_append_fast(sys_roots, roots);
    let eb_fmap = xa_be_wasm_eb_collect_forms(forms, HashMap::new());
    let fp = xa_be_wasm_rt_fixpoint(16, caps0, None, st0, rt_full_set, own_base, base_roots, td, bclo_tbl, compact_p, eb_fmap, ffi_fix_p, mcu_p);
    let caps = nth(0, fp);
    let vis = nth(1, fp);
    let st = nth(2, fp);
    let dr = xa_air_rt_split_mod_items(forms, None, None);
    let rt_mod_data = xa_air_rt_raw_live_data(head(dr), vis, None);
    let rfns_raw = xa_be_wasm_pick_forms(tail(dr), vis, nth(5, st), None, None);
    let own_raw = xa_be_wasm_pick_own(map_keys(nth(5, st)), vis, nth(4, st), HashMap::new(), None);
    let rfns = xa_air_rt_lower_routines(rfns_raw, td, nth(2, st));
    let own_fns = xa_air_rt_lower_routines(own_raw, td, nth(2, st));
    let rt_mod = xa_air_mk_mod("xa_rt_full", rt_mod_data, xa_append_fast(rfns, own_fns), vec!["privileged"]);
    let bclo_refs1 = xa_air_m4b_merge_bclos(bclo_refs0, xa_air_rt_collect_bclo_refs(rt_mod, cmod));
    let rt_dm = xa_air_build_data_map_loop(rt_mod_data, HashMap::new());
    let rt_lbl_map = xa_air_rt_add_tramp_lbls(nth(3, st));
    vec![rfns, own_fns, rt_dm, rt_lbl_map, rt_mod_data, caps, bclo_refs1, mcu_p]
}

/// Return the first missing runtime dependency name for stub `nm` in `mc`, or nil when all required helpers exist.
pub fn xa_be_wasm_stub_missing_dep(nm: Val, mc: Val) -> Val {
    xa_be_wasm_str_case(
        nm,
        "rt_gc_entry"((if (xa_be_wasm_fn_info("rt_gc_run", mc)).is_none() { "rt_gc_run" } else { None })),
        "rt_call_clo"((if (xa_be_wasm_fn_info("rt_err_notfn", mc)).is_none() { "rt_err_notfn" } else { None })),
        "rt_call_clo_vec"((if (xa_be_wasm_fn_info("rt_err_notfn", mc)).is_none() { "rt_err_notfn" } else { (if (xa_be_wasm_fn_info("rt_err_not_vec", mc)).is_none() { "rt_err_not_vec" } else { (if (xa_be_wasm_fn_info("rt_prim_oob", mc)).is_none() { "rt_prim_oob" } else { None }) }) })),
        "__wasm_alloc_hdr"((if (xa_be_wasm_fn_info("rt_alloc_slow", mc)).is_none() { "rt_alloc_slow" } else { None })),
        ("__wasm_sdiv"("__wasm_udiv", "__wasm_srem", "__wasm_urem"))((if (xa_be_wasm_fn_info("rt_div_zero", mc)).is_none() { "rt_div_zero" } else { None })),
        else_(None)
    )
}

/// Fail closed at build time if any reachable stub in `live-seen` is missing a required runtime dependency.
pub fn xa_be_wasm_verify_live_stubs(specs: Val, live_seen: Val, mc: Val) -> Val {
    if specs.is_none() {
        true
    } else {
        let nm = nth(0, head(specs));
        let idx = xa_be_wasm_fidx(nm, mc);
        let dep = (if live_seen.get(idx).is_none() { None } else { xa_be_wasm_stub_missing_dep(nm, mc) });
        if (!dep.is_none()) {
            panic!("{}", concat("xa-be-wasm: reachable stub ", nm, " missing required runtime helper ", dep));
        } else {
            xa_be_wasm_verify_live_stubs(tail(specs), live_seen, mc)
        }
    }
}

/// True when runtime builtin `nm` always returns a tagged string (tag 2).
// local
fn xa_be_wasm_str_rt_p(nm: Val) -> Val {
    xa_be_wasm_str_case(
        nm,
        ("rt_b_str"(
            "rt_str_append2",
            "rt_b_string_append",
            "rt_b_string_join",
            "rt_b_substring",
            "rt_b_string_downcase",
            "rt_b_symbol_to_string",
            "rt_b_number_to_string",
            "rt_b_format_sexp",
            "rt_b_f64_to_str",
            "rt_b_slice_to_string",
            "rt_b_strbuf_to_str",
            "rt_b_bytes_concat",
            "rt_b_read_file",
            "rt_b_mmap_file",
            "rt_wasm_print_str_fd"
        ))(true),
        else_(None)
    )
}

/// True when `fn` mentions any `rt_b_print`, `rt_b_print_err`, `rt_b_str`, or single-arg `trap user`.
// local
fn xa_be_wasm_fn_has_ps_p(blks: Val, bi: Val, nb: Val) -> Val {
    if (bi >= nb) {
        None
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let tm = xa_air_blk_term(b);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let tn = (if (top == "tailcall.rt") { xa_air_v_callee_name(targs) } else { None });
        let is_uerr = (
            (top == "trap") &&
            ((xa_list_len(targs) == 2) && (xa_air_v_op_arg1(head(targs)).to_string() == "user"))
        );
        if ((tn == "rt_b_print") ||
            (tn == "rt_b_print_err") ||
            (tn == "rt_b_str") ||
            al_truthy(&(is_uerr)) ||
            al_truthy(&(xa_be_wasm_insts_has_ps_p(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)))))) {
            true
        } else {
            xa_be_wasm_fn_has_ps_p(blks, al_wrap((bi + 1)), nb)
        }
    }
}

/// Helper for `xa-be-wasm-fn-has-ps-p` over block instructions `i..n-1`.
// local
fn xa_be_wasm_insts_has_ps_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let cn = if (xa_air_inst_op(ins).to_string() == "call.rt") {
            xa_air_v_callee_name(xa_air_inst_args(ins))
        } else {
            None
        };
        if ((cn == "rt_b_print") || (cn == "rt_b_print_err") || (cn == "rt_b_str")) {
            true
        } else {
            xa_be_wasm_insts_has_ps_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Collect direct string-typed and fixnum-typed SSA defs across instructions `i..n-1` into `(cons sm fm)`.
// local
fn xa_be_wasm_sf_insts(insts: Val, i: Val, n: Val, dm: Val, sm: Val, fm: Val) -> Val {
    if (i >= n) {
        cons(sm, fm)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if (ds.is_none() || pairp(tail(ds))) {
            xa_be_wasm_sf_insts(insts, al_wrap((i + 1)), n, dm, sm, fm)
        } else {
            let dn = xa_air_v_dst_name(head(ds));
            let op = xa_air_inst_op(ins).to_string();
            let args = xa_air_inst_args(ins);
            let fk = xa_air_h2l_extract_fact_kind(xa_air_inst_facts(ins));
            let is_s = if (fk == "string") {
                true
            } else {
                al_or(
                    if (op == "h.const") {
                        if pairp(args) {
                            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-str")) {
                                true
                            } else {
                                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")) {
                                    {
                                        let e = (if dm.is_none() { None } else { dm.get(xa_air_v_op_arg1(head(args))) });
                                        (pairp(e) && (nth(0, e) == "string"))
                                    }
                                } else {
                                    None
                                }
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    || if ((op == "l.tag") &&
                            pairp(tail(args)) &&
                            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                            (xa_air_v_op_arg1(nth(1, args)) == 2)) {
                        true
                    } else {
                        (if (op == "call.rt") { xa_be_wasm_str_rt_p(xa_air_v_callee_name(args)) } else { None })
                    }
                )
            };
            let is_f = if (fk == "fix") {
                true
            } else {
                if (op == "l.fix.word") {
                    true
                } else {
                    if (op == "h.const") {
                        if pairp(args) {
                            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) {
                                if numberp(xa_air_v_op_arg1(head(args))) {
                                    if (!f64p(xa_air_v_op_arg1(head(args)))) {
                                        xa_be_a64_fixnum_fits(xa_air_v_op_arg1(head(args)))
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            };
            xa_be_wasm_sf_insts(insts, al_wrap((i + 1)), n, dm, (if al_truthy(&(is_s)) { map_put(sm, dn, true) } else { sm }), (if al_truthy(&(is_f)) { map_put(fm, dn, true) } else { fm }))
        }
    }
}

/// Collect `(blk-ref name args)` nodes from an operand worklist `stk` onto `acc` (100% tail-recursive).
// local
fn xa_be_wasm_collect_brefs(stk: Val, acc: Val) -> Val {
    if (!pairp(stk)) {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (!pairp(x)) {
            xa_be_wasm_collect_brefs(rem, acc)
        } else if al_eq(head(x), sym("blk-ref")) {
            xa_be_wasm_collect_brefs(rem, cons(x, acc))
        } else if al_eq(head(x), sym("var")) {
            xa_be_wasm_collect_brefs(rem, acc)
        } else if symbolp(head(x)) {
            xa_be_wasm_collect_brefs(cons(tail(x), rem), acc)
        } else {
            xa_be_wasm_collect_brefs(cons(head(x), cons(tail(x), rem)), acc)
        }
    }
}

/// Collect `(blk-ref ...)` nodes from block instructions `i..n-1` (covers `h.catch.enter` handler edges).
// local
fn xa_be_wasm_inst_brefs(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        xa_be_wasm_inst_brefs(insts, al_wrap((i + 1)), n, xa_be_wasm_collect_brefs(xa_air_inst_args(ins), acc))
    }
}

/// Collect direct `(sm fm)` facts and per-block outgoing `(blk-ref ...)` edges (instructions + terminators).
// local
fn xa_be_wasm_sf_blks(blks: Val, bi: Val, nb: Val, dm: Val, sm: Val, fm: Val, bmap: Val, raw_edges: Val) -> Val {
    if (bi >= nb) {
        vec![sm, fm, bmap, raw_edges]
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let bn = xa_air_blk_name(b);
        let insts = xa_air_blk_insts(b);
        let ni = xa_air_v_ninsts(insts);
        let sf = xa_be_wasm_sf_insts(insts, 0, ni, dm, sm, fm);
        let tm = xa_air_blk_term(b);
        let eb0 = xa_be_wasm_inst_brefs(insts, 0, ni, None);
        let ebs = (if tm.is_none() { eb0 } else { xa_be_wasm_collect_brefs(xa_air_term_args(tm), eb0) });
        xa_be_wasm_sf_blks(blks, al_wrap((bi + 1)), nb, dm, head(sf), tail(sf), map_put(bmap, bn, b), map_put(raw_edges, bn, ebs))
    }
}

/// Compute the exact set of block names reachable from entry worklist `wl` over `raw-edges`.
// local
fn xa_be_wasm_cfg_reach(wl: Val, reach: Val, raw_edges: Val) -> Val {
    if wl.is_none() {
        reach
    } else if (!reach.get(head(wl)).is_none()) {
        xa_be_wasm_cfg_reach(tail(wl), reach, raw_edges)
    } else {
        let bn = head(wl);
        xa_be_wasm_cfg_reach(xa_air_ipa_fwd_names(raw_edges.get(bn), tail(wl)), map_put(reach, bn, true), raw_edges)
    }
}

/// Record reachable outgoing edges `brs` from `src-bn` into `(list in-cnt rpreds rincs)` (counting multiplicity).
// local
fn xa_be_wasm_add_reach_edges(brs: Val, src_bn: Val, in_cnt: Val, rpreds: Val, rincs: Val) -> Val {
    if brs.is_none() {
        vec![in_cnt, rpreds, rincs]
    } else {
        let br = head(brs);
        let tn = nth(1, br);
        let as_ = nth(2, br);
        let c = in_cnt.get(tn);
        xa_be_wasm_add_reach_edges(tail(brs), src_bn, map_put(in_cnt, tn, (if c.is_none() { 1 } else { al_wrap((c + 1)) })), map_put(rpreds, tn, cons(src_bn, rpreds.get(tn))), (if as_.is_none() { rincs } else { map_put(rincs, tn, cons(cons(src_bn, as_), rincs.get(tn))) }))
    }
}

/// Build `(list in-cnt rpreds rincs)` restricted to edges leaving reachable blocks in `reach`.
// local
fn xa_be_wasm_build_reach_cfg(blks: Val, bi: Val, nb: Val, reach: Val, raw_edges: Val, in_cnt: Val, rpreds: Val, rincs: Val) -> Val {
    if (bi >= nb) {
        vec![in_cnt, rpreds, rincs]
    } else {
        let bn = xa_air_blk_name(xa_air_v_blk_at(blks, bi));
        if reach.get(bn).is_none() {
            xa_be_wasm_build_reach_cfg(blks, al_wrap((bi + 1)), nb, reach, raw_edges, in_cnt, rpreds, rincs)
        } else {
            let st = xa_be_wasm_add_reach_edges(raw_edges.get(bn), bn, in_cnt, rpreds, rincs);
            xa_be_wasm_build_reach_cfg(blks, al_wrap((bi + 1)), nb, reach, raw_edges, nth(0, st), nth(1, st), nth(2, st))
        }
    }
}

/// Scan block instructions for `(l.eq (l.and (l.val.bits v) 7) 2)` tag-2 guard on `cond-nm`; return `v` or nil.
// local
fn xa_be_wasm_blk_tag2_var(insts: Val, i: Val, n: Val, cond_nm: Val, bm: Val, am: Val, em: Val) -> Val {
    if (i >= n) {
        em.get(cond_nm)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let bm1 = if (al_truthy(&(dn)) &&
                (op == "l.val.bits") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
            map_put(bm, dn, xa_air_v_op_arg1(head(args)))
        } else {
            bm
        };
        let am1 = if (al_truthy(&(dn)) &&
                (op == "l.and") &&
                pairp(tail(args)) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, args)) == 7) &&
                al_truthy(&(bm1.get(xa_air_v_op_arg1(head(args)))))) {
            map_put(am, dn, bm1.get(xa_air_v_op_arg1(head(args))))
        } else {
            am
        };
        let em1 = if (al_truthy(&(dn)) &&
                (op == "l.eq") &&
                pairp(tail(args)) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, args)) == 2) &&
                al_truthy(&(am1.get(xa_air_v_op_arg1(head(args)))))) {
            map_put(em, dn, am1.get(xa_air_v_op_arg1(head(args))))
        } else {
            em
        };
        xa_be_wasm_blk_tag2_var(insts, al_wrap((i + 1)), n, cond_nm, bm1, am1, em1)
    }
}

/// Attach tag-2 guard var `gv` strictly to single-predecessor true-branch targets (`in-cnt[tn] == 1`, `tn != entry`,
/// `tn != g`, `tn != fn-blk`), never to the guard block `g` itself or any block before it.
// local
fn xa_be_wasm_seed_guards(blks: Val, bi: Val, nb: Val, entry: Val, reach: Val, in_cnt: Val, sg: Val) -> Val {
    if (bi >= nb) {
        sg
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let bn = xa_air_blk_name(b);
        if reach.get(bn).is_none() {
            xa_be_wasm_seed_guards(blks, al_wrap((bi + 1)), nb, entry, reach, in_cnt, sg)
        } else {
            let tm = xa_air_blk_term(b);
            let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
            let sg1 = if ((top == "br") &&
                    (xa_list_len(targs) >= 3) &&
                    al_eq(xa_air_v_op_tag(head(targs)), sym("var")) &&
                    al_eq(head(nth(1, targs)), sym("blk-ref")) &&
                    al_eq(head(nth(2, targs)), sym("blk-ref"))) {
                {
                    let tn = nth(1, nth(1, targs));
                    let fn_ = nth(1, nth(2, targs));
                    let ic = {
                        let v = in_cnt.get(tn);
                        if v.is_none() {
                            0
                        } else {
                            v
                        }
                    };
                    if ((!(tn == entry)) && (!(tn == bn)) && (!(tn == fn_)) && (ic == 1)) {
                        let gv = xa_be_wasm_blk_tag2_var(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), xa_air_v_op_arg1(head(targs)), HashMap::new(), HashMap::new(), HashMap::new());
                        if gv.is_none() {
                            sg
                        } else {
                            map_put(sg, tn, gv)
                        }
                    } else {
                        sg
                    }
                }
            } else {
                sg
            };
            xa_be_wasm_seed_guards(blks, al_wrap((bi + 1)), nb, entry, reach, in_cnt, sg1)
        }
    }
}

/// Intersect key sets of map `m1` (keys `ks`) and map `m2` into `acc`.
pub fn xa_be_wasm_map_inter(ks: Val, m2: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xa_be_wasm_map_inter(tail(ks), m2, (if m2.get(k).is_none() { acc } else { map_put(acc, k, true) }))
    }
}

/// Intersect predecessor guard maps across `preds` in `eff` (missing entry = `'top`).
// local
fn xa_be_wasm_pred_inter(preds: Val, eff: Val, acc: Val) -> Val {
    if preds.is_none() {
        acc
    } else {
        let pv = eff.get(head(preds));
        if pv.is_none() {
            xa_be_wasm_pred_inter(tail(preds), eff, acc)
        } else if al_eq(acc, sym("top")) {
            xa_be_wasm_pred_inter(tail(preds), eff, pv)
        } else {
            xa_be_wasm_pred_inter(tail(preds), eff, xa_be_wasm_map_inter(map_keys(acc), pv, HashMap::new()))
        }
    }
}

/// One forward must-analysis pass computing per-block guard-proven string vars `eff` (intersection of preds union seed).
// local
fn xa_be_wasm_eff_pass(blks: Val, bi: Val, nb: Val, entry: Val, reach: Val, rpreds: Val, sg: Val, eff: Val, changed: Val) -> Val {
    if (bi >= nb) {
        cons(eff, changed)
    } else {
        let bn = xa_air_blk_name(xa_air_v_blk_at(blks, bi));
        if ((bn == entry) || reach.get(bn).is_none()) {
            xa_be_wasm_eff_pass(blks, al_wrap((bi + 1)), nb, entry, reach, rpreds, sg, eff, changed)
        } else {
            let inter = xa_be_wasm_pred_inter(rpreds.get(bn), eff, sym("top"));
            if al_eq(inter, sym("top")) {
                xa_be_wasm_eff_pass(blks, al_wrap((bi + 1)), nb, entry, reach, rpreds, sg, eff, changed)
            } else {
                let gv = sg.get(bn);
                let nxt = (if gv.is_none() { inter } else { map_put(inter, gv, true) });
                let old = eff.get(bn);
                let diff = (old.is_none() || (!(al_truthy(&(xa_be_wasm_map_eq_p(old, nxt))))));
                xa_be_wasm_eff_pass(blks, al_wrap((bi + 1)), nb, entry, reach, rpreds, sg, (if al_truthy(&(diff)) { map_put(eff, bn, nxt) } else { eff }), (if al_truthy(&(changed)) { changed } else { diff }))
            }
        }
    }
}

/// Iterate forward must-analysis to fixed point, returning `eff` mapping each reachable block to its guarded string vars.
// local
fn xa_be_wasm_eff_loop(blks: Val, nb: Val, entry: Val, reach: Val, rpreds: Val, sg: Val, eff: Val) -> Val {
    let pr = xa_be_wasm_eff_pass(blks, 0, nb, entry, reach, rpreds, sg, eff, None);
    if al_truthy(&(tail(pr))) {
        xa_be_wasm_eff_loop(blks, nb, entry, reach, rpreds, sg, head(pr))
    } else {
        head(pr)
    }
}

/// Compute flow-sensitive per-block guarded string-var maps `eff` (empty map when no tag-2 guards exist).
// local
fn xa_be_wasm_compute_eff(blks: Val, nb: Val, entry: Val, reach: Val, rpreds: Val, sg: Val) -> Val {
    if (sg.len() == 0) {
        HashMap::new()
    } else {
        xa_be_wasm_eff_loop(blks, nb, entry, reach, rpreds, sg, map_put(HashMap::new(), entry, HashMap::new()))
    }
}

/// Look up guard-proven string map for block `bn` (nil when absent or unreachable).
// local
fn xa_be_wasm_blk_gm(bn: Val, eff: Val) -> Val {
    let v = eff.get(bn);
    if mapp(v) {
        v
    } else {
        None
    }
}

/// True when SSA var `v` is proven a string either unconditionally (`sm`) or on entry to the current block (`gm`).
// local
fn xa_be_wasm_is_str_var_p(v: Val, sm: Val, gm: Val) -> Val {
    ((!sm.get(v).is_none()) || ((!gm.is_none()) && (!gm.get(v).is_none())))
}

/// True when every reachable incoming `(pred . args)` edge in `iedges` passes a string-proven var at index `k`.
// local
fn xa_be_wasm_all_inc_str_p(iedges: Val, k: Val, sm: Val, eff: Val) -> Val {
    if iedges.is_none() {
        true
    } else if al_truthy(&({
        let ie = head(iedges);
        let op = nth(k, tail(ie));
        if pairp(op) {
            if al_eq(xa_air_v_op_tag(op), sym("var")) {
                xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(op), sm, xa_be_wasm_blk_gm(head(ie), eff))
            } else {
                None
            }
        } else {
            None
        }
    })) {
        xa_be_wasm_all_inc_str_p(tail(iedges), k, sm, eff)
    } else {
        None
    }
}

/// Check block parameters `ps` from index `k` against reachable incoming `iedges` and add all-string params to `sm`.
// local
fn xa_be_wasm_bparam_loop(ps: Val, k: Val, iedges: Val, sm: Val, eff: Val) -> Val {
    if ps.is_none() {
        sm
    } else {
        let pn = xa_air_v_param_name(head(ps));
        xa_be_wasm_bparam_loop(tail(ps), al_wrap((k + 1)), iedges, if (sm.get(pn).is_none() && al_truthy(&(xa_be_wasm_all_inc_str_p(iedges, k, sm, eff)))) {
            map_put(sm, pn, true)
        } else {
            sm
        }, eff)
    }
}

/// One pass marking block parameters of reachable non-entry, non-handler blocks whose every incoming edge carries a proven string.
// local
fn xa_be_wasm_bparam_pass(blks: Val, bi: Val, nb: Val, reach: Val, in_cnt: Val, rincs: Val, eff: Val, sm: Val) -> Val {
    if (bi >= nb) {
        sm
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let bn = xa_air_blk_name(b);
        let ps = xa_air_blk_params(b);
        let ic = in_cnt.get(bn);
        let iedges = if ((bi == 0) ||
                ps.is_none() ||
                reach.get(bn).is_none() ||
                ic.is_none() ||
                al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "handler")))) {
            None
        } else {
            {
                let es = rincs.get(bn);
                if ((!es.is_none()) && (xa_list_len(es) == ic)) {
                    es
                } else {
                    None
                }
            }
        };
        xa_be_wasm_bparam_pass(blks, al_wrap((bi + 1)), nb, reach, in_cnt, rincs, eff, (if iedges.is_none() { sm } else { xa_be_wasm_bparam_loop(ps, 0, iedges, sm, eff) }))
    }
}

/// Propagate string-proven block parameters across reachable blocks to fixed point.
// local
fn xa_be_wasm_bparam_strs(blks: Val, nb: Val, reach: Val, in_cnt: Val, rincs: Val, eff: Val, sm: Val) -> Val {
    let sm1 = xa_be_wasm_bparam_pass(blks, 0, nb, reach, in_cnt, rincs, eff, sm);
    if (sm1.len() > sm.len()) {
        xa_be_wasm_bparam_strs(blks, nb, reach, in_cnt, rincs, eff, sm1)
    } else {
        sm1
    }
}

/// True when every operand in `ops` is a var proven string in `(sm, gm)`.
// local
fn xa_be_wasm_all_str_ops_p(ops: Val, sm: Val, gm: Val) -> Val {
    if ops.is_none() {
        true
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) &&
        al_truthy(&(xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(head(ops)), sm, gm)))) {
        xa_be_wasm_all_str_ops_p(tail(ops), sm, gm)
    } else {
        None
    }
}

/// Emit prefix `rt_wasm_print_str_sp` calls for `ops[0..len-2]` onto reversed `acc`, returning `(cons last-op acc)`.
// local
fn xa_be_wasm_emit_print_sp_pfx(fd: Val, ops: Val, src: Val, attrs: Val, acc: Val) -> Val {
    if tail(ops).is_none() {
        cons(head(ops), acc)
    } else {
        xa_be_wasm_emit_print_sp_pfx(fd, tail(ops), src, attrs, cons(
            xa_air_mk_inst(
                None,
                "call.rt",
                vec![vec![sym("imm-sym"), "rt_wasm_print_str_sp"], vec![sym("imm-i"), fd], head(ops)],
                None,
                src,
                attrs
            ),
            acc
        ))
    }
}

/// Detect a tag-0 fixnum guard `((l.and (l.val.bits x) 7) == 0)` or `(!= 0)` in block `insts` for `cond-nm`.
/// Returns `(cons var eq-p)` (`eq-p` true when `cond-nm` true implies fixnum, false when `cond-nm` false implies fixnum).
// local
fn xa_be_wasm_blk_tag0_var(insts: Val, i: Val, n: Val, cond_nm: Val, bm: Val, am: Val, em: Val) -> Val {
    if (i >= n) {
        em.get(cond_nm)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let bm1 = if (al_truthy(&(dn)) &&
                (op == "l.val.bits") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
            map_put(bm, dn, xa_air_v_op_arg1(head(args)))
        } else {
            bm
        };
        let am1 = if (al_truthy(&(dn)) &&
                (op == "l.and") &&
                pairp(tail(args)) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, args)) == 7) &&
                al_truthy(&(bm1.get(xa_air_v_op_arg1(head(args)))))) {
            map_put(am, dn, bm1.get(xa_air_v_op_arg1(head(args))))
        } else {
            am
        };
        let em1 = if (al_truthy(&(dn)) &&
                ((op == "l.eq") || (op == "l.ne")) &&
                pairp(tail(args)) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, args)) == 0) &&
                al_truthy(&(am1.get(xa_air_v_op_arg1(head(args)))))) {
            map_put(em, dn, cons(am1.get(xa_air_v_op_arg1(head(args))), (op == "l.eq")))
        } else {
            em
        };
        xa_be_wasm_blk_tag0_var(insts, al_wrap((i + 1)), n, cond_nm, bm1, am1, em1)
    }
}

/// Attach tag-0 fixnum guard vars strictly to single-predecessor guarded targets (`in-cnt[t] == 1`).
// local
fn xa_be_wasm_seed_fix_guards(blks: Val, bi: Val, nb: Val, entry: Val, reach: Val, in_cnt: Val, fg: Val) -> Val {
    if (bi >= nb) {
        fg
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let bn = xa_air_blk_name(b);
        if reach.get(bn).is_none() {
            xa_be_wasm_seed_fix_guards(blks, al_wrap((bi + 1)), nb, entry, reach, in_cnt, fg)
        } else {
            let tm = xa_air_blk_term(b);
            let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
            let fg1 = if ((top == "br") &&
                    (xa_list_len(targs) >= 3) &&
                    al_eq(xa_air_v_op_tag(head(targs)), sym("var")) &&
                    al_eq(head(nth(1, targs)), sym("blk-ref")) &&
                    al_eq(head(nth(2, targs)), sym("blk-ref"))) {
                {
                    let gv = xa_be_wasm_blk_tag0_var(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), xa_air_v_op_arg1(head(targs)), HashMap::new(), HashMap::new(), HashMap::new());
                    if gv.is_none() {
                        fg
                    } else {
                        let tgt = nth(1, (if al_truthy(&(tail(gv))) { nth(1, targs) } else { nth(2, targs) }));
                        let oth = nth(1, (if al_truthy(&(tail(gv))) { nth(2, targs) } else { nth(1, targs) }));
                        let ic = {
                            let v = in_cnt.get(tgt);
                            if v.is_none() {
                                0
                            } else {
                                v
                            }
                        };
                        if ((!(tgt == entry)) && (!(tgt == bn)) && (!(tgt == oth)) && (ic == 1)) {
                            map_put(fg, tgt, head(gv))
                        } else {
                            fg
                        }
                    }
                }
            } else {
                fg
            };
            xa_be_wasm_seed_fix_guards(blks, al_wrap((bi + 1)), nb, entry, reach, in_cnt, fg1)
        }
    }
}

/// Rewrite string-proven `rt_b_print`/`rt_b_print_err` and string/fixnum `rt_b_str` calls in block instructions `i..n-1`.
// local
fn xa_be_wasm_spec_insts(insts: Val, i: Val, n: Val, sm: Val, gm: Val, fm: Val, fgm: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let nm = (if (op == "call.rt") { xa_air_v_callee_name(args) } else { None });
        let cargs = (if nm.is_none() { None } else { tail(args) });
        let src = xa_air_inst_src(ins);
        let at = xa_air_inst_attrs(ins);
        if ((nm == "rt_b_str") &&
            (xa_list_len(cargs) == 1) &&
            al_truthy(&(xa_be_wasm_all_str_ops_p(cargs, sm, gm)))) {
            xa_be_wasm_spec_insts(insts, al_wrap((i + 1)), n, sm, gm, fm, fgm, cons(xa_air_mk_inst(xa_air_inst_dsts(ins), "h.refine", cargs, xa_air_inst_facts(ins), src, at), acc))
        } else if ((nm == "rt_b_str") &&
            (xa_list_len(cargs) == 1) &&
            al_eq(xa_air_v_op_tag(head(cargs)), sym("var")) &&
            (al_truthy(&(fm.get(xa_air_v_op_arg1(head(cargs))))) ||
                ((!fgm.is_none()) && al_truthy(&(fgm.get(xa_air_v_op_arg1(head(cargs)))))))) {
            xa_be_wasm_spec_insts(insts, al_wrap((i + 1)), n, sm, gm, fm, fgm, cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "call.rt",
                    cons(vec![sym("imm-sym"), "rt_b_number_to_string"], cargs),
                    xa_air_inst_facts(ins),
                    src,
                    at
                ),
                acc
            ))
        } else if (((nm == "rt_b_print") || (nm == "rt_b_print_err")) &&
            al_truthy(&(xa_be_wasm_all_str_ops_p(cargs, sm, gm)))) {
            let fd = (if (nm == "rt_b_print") { 1 } else { 2 });
            if cargs.is_none() {
                xa_be_wasm_spec_insts(insts, al_wrap((i + 1)), n, sm, gm, fm, fgm, cons(
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        "call.rt",
                        vec![vec![sym("imm-sym"), "rt_wasm_print_nl_fd"], vec![sym("imm-i"), fd]],
                        xa_air_inst_facts(ins),
                        src,
                        at
                    ),
                    acc
                ))
            } else {
                let pr = xa_be_wasm_emit_print_sp_pfx(fd, cargs, src, at, acc);
                xa_be_wasm_spec_insts(insts, al_wrap((i + 1)), n, sm, gm, fm, fgm, cons(
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        "call.rt",
                        vec![vec![sym("imm-sym"), "rt_wasm_print_str_fd"], vec![sym("imm-i"), fd], head(pr)],
                        xa_air_inst_facts(ins),
                        src,
                        at
                    ),
                    tail(pr)
                ))
            }
        } else {
            xa_be_wasm_spec_insts(insts, al_wrap((i + 1)), n, sm, gm, fm, fgm, cons(ins, acc))
        }
    }
}

/// Rewrite all blocks of one function for flow-sensitive string-print and string/fixnum-`str` specialization.
// local
fn xa_be_wasm_spec_blks(blks: Val, bi: Val, nb: Val, reach: Val, eff: Val, feff: Val, sm: Val, fm: Val, acc: Val) -> Val {
    if (bi >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let bn = xa_air_blk_name(b);
        let gm = (if reach.get(bn).is_none() { None } else { xa_be_wasm_blk_gm(bn, eff) });
        let fgm = (if reach.get(bn).is_none() { None } else { xa_be_wasm_blk_gm(bn, feff) });
        let insts = xa_air_blk_insts(b);
        let irev = xa_be_wasm_spec_insts(insts, 0, xa_air_v_ninsts(insts), sm, gm, fm, fgm, None);
        let tm = xa_air_blk_term(b);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let tnm = (if (top == "tailcall.rt") { xa_air_v_callee_name(targs) } else { None });
        let tcargs = (if tnm.is_none() { None } else { tail(targs) });
        let tat = (if tm.is_none() { None } else { xa_air_term_attrs(tm) });
        let tsrc = (if tm.is_none() { None } else { xa_air_term_src(tm) });
        let pair = (if ((top == "trap") &&
            (xa_list_len(targs) == 2) &&
            (xa_air_v_op_arg1(head(targs)).to_string() == "user") &&
            al_truthy(&(xa_be_wasm_all_str_ops_p(tail(targs), sm, gm)))) { cons(irev, xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "user_str"], nth(1, targs)], tsrc, tat)) } else { (if ((tnm == "rt_b_str") &&
            (xa_list_len(tcargs) == 1) &&
            al_eq(xa_air_v_op_tag(head(tcargs)), sym("var")) &&
            (al_truthy(&(fm.get(xa_air_v_op_arg1(head(tcargs))))) ||
                ((!fgm.is_none()) && al_truthy(&(fgm.get(xa_air_v_op_arg1(head(tcargs)))))))) { cons(
            irev,
            xa_air_mk_term(
                "tailcall.rt",
                cons(vec![sym("imm-sym"), "rt_b_number_to_string"], tcargs),
                tsrc,
                tat
            )
        ) } else { (if (((tnm == "rt_b_print") || (tnm == "rt_b_print_err")) &&
            al_truthy(&(xa_be_wasm_all_str_ops_p(tcargs, sm, gm)))) { {
            let fd = (if (tnm == "rt_b_print") { 1 } else { 2 });
            if tcargs.is_none() {
                cons(
                    irev,
                    xa_air_mk_term(
                        "tailcall.rt",
                        vec![vec![sym("imm-sym"), "rt_wasm_print_nl_fd"], vec![sym("imm-i"), fd]],
                        tsrc,
                        tat
                    )
                )
            } else {
                let pr = xa_be_wasm_emit_print_sp_pfx(fd, tcargs, tsrc, None, irev);
                cons(
                    tail(pr),
                    xa_air_mk_term(
                        "tailcall.rt",
                        vec![vec![sym("imm-sym"), "rt_wasm_print_str_fd"], vec![sym("imm-i"), fd], head(pr)],
                        tsrc,
                        tat
                    )
                )
            }
        } } else { cons(irev, tm) }) }) });
        xa_be_wasm_spec_blks(blks, al_wrap((bi + 1)), nb, reach, eff, feff, sm, fm, cons(
            xa_air_mk_blk(
                xa_air_blk_id(b),
                bn,
                xa_air_blk_params(b),
                xa_air_list_to_vec(reverse(head(pair))),
                tail(pair),
                xa_air_blk_attrs(b)
            ),
            acc
        ))
    }
}

/// Seed `sm` and `fm` from proven closed-world parameter facts (`(kind string)` and `"fix"`) on `ps`.
// local
fn xa_be_wasm_sf_seed_params(ps: Val, sm: Val, fm: Val) -> Val {
    if ps.is_none() {
        cons(sm, fm)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let fs = xa_air_v_param_facts(p);
        let kf = xa_air_v_get_fact(fs, "kind");
        let is_s = (pairp(kf) && (tail(kf).to_string() == "string"));
        let is_f = xa_air_v_has_fact_p(fs, "fix");
        xa_be_wasm_sf_seed_params(tail(ps), (if al_truthy(&(is_s)) { map_put(sm, pn, true) } else { sm }), (if al_truthy(&(is_f)) { map_put(fm, pn, true) } else { fm }))
    }
}

/// Apply flow-sensitive string-print and string/fixnum-`str` specialization across function list `fns`.
// local
fn xa_be_wasm_spec_print_fns(fns: Val, dm: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let nb = xa_air_v_nblks(blks);
        xa_be_wasm_spec_print_fns(tail(fns), dm, cons(
            if ((nb <= 0) || (!(al_truthy(&(xa_be_wasm_fn_has_ps_p(blks, 0, nb)))))) {
                fn_
            } else {
                {
                    let entry = xa_air_blk_name(xa_air_v_blk_at(blks, 0));
                    let p0 = xa_be_wasm_sf_seed_params(xa_air_fn_params(fn_), HashMap::new(), HashMap::new());
                    let p1 = xa_be_wasm_sf_seed_params(xa_air_blk_params(xa_air_v_blk_at(blks, 0)), head(p0), tail(p0));
                    let st = xa_be_wasm_sf_blks(blks, 0, nb, dm, head(p1), tail(p1), HashMap::new(), HashMap::new());
                    let reach = xa_be_wasm_cfg_reach(vec![entry], HashMap::new(), nth(3, st));
                    let rcfg = xa_be_wasm_build_reach_cfg(blks, 0, nb, reach, nth(3, st), HashMap::new(), HashMap::new(), HashMap::new());
                    let sg = xa_be_wasm_seed_guards(blks, 0, nb, entry, reach, nth(0, rcfg), HashMap::new());
                    let eff = xa_be_wasm_compute_eff(blks, nb, entry, reach, nth(1, rcfg), sg);
                    let fg = xa_be_wasm_seed_fix_guards(blks, 0, nb, entry, reach, nth(0, rcfg), HashMap::new());
                    let feff = xa_be_wasm_compute_eff(blks, nb, entry, reach, nth(1, rcfg), fg);
                    let sm = xa_be_wasm_bparam_strs(blks, nb, reach, nth(0, rcfg), nth(2, rcfg), eff, nth(0, st));
                    xa_air_mk_fn(
                        xa_air_fn_name(fn_),
                        xa_air_fn_params(fn_),
                        xa_air_fn_rets(fn_),
                        xa_air_fn_effects(fn_),
                        xa_air_fn_caps(fn_),
                        xa_be_wasm_spec_blks(blks, 0, nb, reach, eff, feff, sm, nth(1, st), None),
                        xa_air_fn_valtbl(fn_),
                        xa_air_fn_valord(fn_),
                        xa_air_fn_blkidx(fn_),
                        xa_air_fn_attrs(fn_)
                    )
                }
            },
            acc
        ))
    }
}

/// Specialize statically-proven all-string `rt_b_print`/`rt_b_print_err` and fixnum `rt_b_str` calls in user `lmod`.
pub fn xa_be_wasm_spec_print_mod(lmod: Val, dm: Val) -> Val {
    xa_air_mk_mod(
        xa_air_mod_name(lmod),
        xa_air_mod_data(lmod),
        xa_be_wasm_spec_print_fns(xa_air_mod_funcs(lmod), dm, None),
        xa_air_mod_attrs(lmod)
    )
}

/// True when `fn` mentions any `rt_b_f64` direct call or tail call.
// local
fn xa_be_wasm_fn_has_f64_p(blks: Val, bi: Val, nb: Val) -> Val {
    if (bi >= nb) {
        None
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let tm = xa_air_blk_term(b);
        let tn = if ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "tailcall.rt")) {
            xa_air_v_callee_name(xa_air_term_args(tm))
        } else {
            None
        };
        if ((tn == "rt_b_f64") ||
            al_truthy(&(xa_be_wasm_insts_has_f64_p(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)))))) {
            true
        } else {
            xa_be_wasm_fn_has_f64_p(blks, al_wrap((bi + 1)), nb)
        }
    }
}

/// Helper for `xa-be-wasm-fn-has-f64-p` over block instructions `i..n-1`.
// local
fn xa_be_wasm_insts_has_f64_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let cn = if (xa_air_inst_op(ins).to_string() == "call.rt") {
            xa_air_v_callee_name(xa_air_inst_args(ins))
        } else {
            None
        };
        if (cn == "rt_b_f64") {
            true
        } else {
            xa_be_wasm_insts_has_f64_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Scan block instructions for a tag-0 fixnum guard (`(l.eq (l.and (l.val.bits v) 7) 0)`), returning `v` or nil.
// local
fn xa_be_wasm_blk_num_guard(insts: Val, i: Val, n: Val, cond_nm: Val, bm: Val, am: Val, em: Val) -> Val {
    if (i >= n) {
        em.get(cond_nm)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let bm1 = if (al_truthy(&(dn)) &&
                (op == "l.val.bits") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
            map_put(bm, dn, xa_air_v_op_arg1(head(args)))
        } else {
            bm
        };
        let am1 = if (al_truthy(&(dn)) &&
                (op == "l.and") &&
                pairp(tail(args)) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, args)) == 7) &&
                al_truthy(&(bm1.get(xa_air_v_op_arg1(head(args)))))) {
            map_put(am, dn, bm1.get(xa_air_v_op_arg1(head(args))))
        } else {
            am
        };
        let em1 = if (al_truthy(&(dn)) &&
                (op == "l.eq") &&
                pairp(tail(args)) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, args)) == 0) &&
                al_truthy(&(am1.get(xa_air_v_op_arg1(head(args)))))) {
            map_put(em, dn, am1.get(xa_air_v_op_arg1(head(args))))
        } else {
            em
        };
        xa_be_wasm_blk_num_guard(insts, al_wrap((i + 1)), n, cond_nm, bm1, am1, em1)
    }
}

/// True when a runtime callee name is one of the trapping fixnum comparison helpers (`rt_b_fx_eq/lt/gt/le/ge`).
// local
fn xa_be_wasm_fx_cmp_rt_p(cn: Val) -> Val {
    (
        (cn == "rt_b_fx_eq") ||
        (
            (cn == "rt_b_fx_lt") ||
            ((cn == "rt_b_fx_gt") || ((cn == "rt_b_fx_le") || (cn == "rt_b_fx_ge")))
        )
    )
}

/// Scan block instructions for a `call.rt rt_b_fx_eq/lt/gt/le/ge` whose argument `v` is proven fixnum on normal return.
// local
fn xa_be_wasm_blk_fxcall_var(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let cn = (if (op == "call.rt") { xa_air_v_callee_name(args) } else { None });
        if ((!cn.is_none()) &&
            al_truthy(&(xa_be_wasm_fx_cmp_rt_p(cn))) &&
            (xa_list_len(args) >= 2) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) {
            xa_air_v_op_arg1(nth(1, args))
        } else {
            xa_be_wasm_blk_fxcall_var(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Seed single-predecessor successor `sn` with fixnum var `fxv` if not entry/self and not already guarded.
// local
fn xa_be_wasm_seed_succ_fx(fg: Val, sn: Val, entry: Val, bn: Val, in_cnt: Val, fxv: Val) -> Val {
    if (fxv.is_none() || (sn == entry) || (sn == bn) || (!fg.get(sn).is_none())) {
        fg
    } else {
        let ic = {
            let v = in_cnt.get(sn);
            if v.is_none() {
                0
            } else {
                v
            }
        };
        if (ic == 1) {
            map_put(fg, sn, fxv)
        } else {
            fg
        }
    }
}

/// Seed single-predecessor true-branch targets with tag-0 fixnum guards (`fg`), plus single-predecessor
/// successors of blocks calling trapping `rt_b_fx_*` comparisons (never the block entry itself).
// local
fn xa_be_wasm_seed_num_guards(blks: Val, bi: Val, nb: Val, entry: Val, reach: Val, in_cnt: Val, fg: Val) -> Val {
    if (bi >= nb) {
        fg
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let bn = xa_air_blk_name(b);
        if reach.get(bn).is_none() {
            xa_be_wasm_seed_num_guards(blks, al_wrap((bi + 1)), nb, entry, reach, in_cnt, fg)
        } else {
            let insts = xa_air_blk_insts(b);
            let ni = xa_air_v_ninsts(insts);
            let fxv = xa_be_wasm_blk_fxcall_var(insts, 0, ni);
            let tm = xa_air_blk_term(b);
            let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
            let fg_next = (if ((top == "br") &&
                (xa_list_len(targs) >= 3) &&
                al_eq(xa_air_v_op_tag(head(targs)), sym("var")) &&
                al_eq(head(nth(1, targs)), sym("blk-ref")) &&
                al_eq(head(nth(2, targs)), sym("blk-ref"))) { {
                let tn = nth(1, nth(1, targs));
                let fn_ = nth(1, nth(2, targs));
                let ic = {
                    let v = in_cnt.get(tn);
                    if v.is_none() {
                        0
                    } else {
                        v
                    }
                };
                let fg0 = if ((!(tn == entry)) && (!(tn == bn)) && (!(tn == fn_)) && (ic == 1)) {
                    {
                        let g = xa_be_wasm_blk_num_guard(insts, 0, ni, xa_air_v_op_arg1(head(targs)), HashMap::new(), HashMap::new(), HashMap::new());
                        if g.is_none() {
                            fg
                        } else {
                            map_put(fg, tn, g)
                        }
                    }
                } else {
                    fg
                };
                let fg1 = xa_be_wasm_seed_succ_fx(fg0, tn, entry, bn, in_cnt, fxv);
                xa_be_wasm_seed_succ_fx(fg1, fn_, entry, bn, in_cnt, fxv)
            } } else { (if ((top == "jump") && pairp(targs) && al_eq(head(head(targs)), sym("blk-ref"))) { xa_be_wasm_seed_succ_fx(fg, nth(1, head(targs)), entry, bn, in_cnt, fxv) } else { fg }) });
            xa_be_wasm_seed_num_guards(blks, al_wrap((bi + 1)), nb, entry, reach, in_cnt, fg_next)
        }
    }
}

/// Collect runtime-proven numeric SSA defs (`fix`/`bigint`/`f64` facts and `l.fix.word`) in block instructions into `nm`.
// local
fn xa_be_wasm_nm_insts(insts: Val, i: Val, n: Val, nm: Val) -> Val {
    if (i >= n) {
        nm
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if (ds.is_none() || pairp(tail(ds))) {
            xa_be_wasm_nm_insts(insts, al_wrap((i + 1)), n, nm)
        } else {
            let dn = xa_air_v_dst_name(head(ds));
            let op = xa_air_inst_op(ins).to_string();
            let fk = xa_air_h2l_extract_fact_kind(xa_air_inst_facts(ins));
            let is_n = ((fk == "fix") || ((fk == "bigint") || ((fk == "f64") || (op == "l.fix.word"))));
            xa_be_wasm_nm_insts(insts, al_wrap((i + 1)), n, (if al_truthy(&(is_n)) { map_put(nm, dn, true) } else { nm }))
        }
    }
}

/// Collect runtime-proven numeric SSA defs across all reachable blocks into `nm`.
// local
fn xa_be_wasm_nm_blks(blks: Val, bi: Val, nb: Val, reach: Val, nm: Val) -> Val {
    if (bi >= nb) {
        nm
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let bn = xa_air_blk_name(b);
        let nm1 = if reach.get(bn).is_none() {
            nm
        } else {
            xa_be_wasm_nm_insts(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), nm)
        };
        xa_be_wasm_nm_blks(blks, al_wrap((bi + 1)), nb, reach, nm1)
    }
}

/// Rewrite `call.rt rt_b_f64 v` -> `call.rt rt_wasm_f64_from_num v` in instructions `i..n-1` when `v` is proven numeric.
/// Adds trapping `rt_b_fx_*` fixnum facts to `fgm` strictly AFTER visiting the call so earlier `(f64 x)` never sees them.
/// Returns `(cons rev-insts fgm-out)`.
// local
fn xa_be_wasm_spec_f64_insts(insts: Val, i: Val, n: Val, nm: Val, fgm: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(acc, fgm)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let cn = (if (op == "call.rt") { xa_air_v_callee_name(args) } else { None });
        let cargs = (if cn.is_none() { None } else { tail(args) });
        let fgm1 = if ((!cn.is_none()) &&
                al_truthy(&(xa_be_wasm_fx_cmp_rt_p(cn))) &&
                pairp(cargs) &&
                al_eq(xa_air_v_op_tag(head(cargs)), sym("var"))) {
            map_put((if fgm.is_none() { HashMap::new() } else { fgm }), xa_air_v_op_arg1(head(cargs)), true)
        } else {
            fgm
        };
        if ((cn == "rt_b_f64") &&
            (xa_list_len(cargs) == 1) &&
            al_eq(xa_air_v_op_tag(head(cargs)), sym("var")) &&
            al_truthy(&(xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(head(cargs)), nm, fgm)))) {
            xa_be_wasm_spec_f64_insts(insts, al_wrap((i + 1)), n, nm, fgm1, cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "call.rt",
                    cons(vec![sym("imm-sym"), "rt_wasm_f64_from_num"], cargs),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ))
        } else {
            xa_be_wasm_spec_f64_insts(insts, al_wrap((i + 1)), n, nm, fgm1, cons(ins, acc))
        }
    }
}

/// Rewrite all blocks of one function for numeric `(f64 x)` specialization.
// local
fn xa_be_wasm_spec_f64_blks(blks: Val, bi: Val, nb: Val, reach: Val, fg_eff: Val, nm: Val, acc: Val) -> Val {
    if (bi >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let bn = xa_air_blk_name(b);
        let fgm = (if reach.get(bn).is_none() { None } else { xa_be_wasm_blk_gm(bn, fg_eff) });
        let insts = xa_air_blk_insts(b);
        let pr = xa_be_wasm_spec_f64_insts(insts, 0, xa_air_v_ninsts(insts), nm, fgm, None);
        let irev = head(pr);
        let fgm_out = tail(pr);
        let tm = xa_air_blk_term(b);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let tnm = (if (top == "tailcall.rt") { xa_air_v_callee_name(targs) } else { None });
        let tcargs = (if tnm.is_none() { None } else { tail(targs) });
        let tm1 = if ((tnm == "rt_b_f64") &&
                (xa_list_len(tcargs) == 1) &&
                al_eq(xa_air_v_op_tag(head(tcargs)), sym("var")) &&
                al_truthy(&(xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(head(tcargs)), nm, fgm_out)))) {
            xa_air_mk_term(
                "tailcall.rt",
                cons(vec![sym("imm-sym"), "rt_wasm_f64_from_num"], tcargs),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        } else {
            tm
        };
        xa_be_wasm_spec_f64_blks(blks, al_wrap((bi + 1)), nb, reach, fg_eff, nm, cons(
            xa_air_mk_blk(
                xa_air_blk_id(b),
                bn,
                xa_air_blk_params(b),
                xa_air_list_to_vec(reverse(irev)),
                tm1,
                xa_air_blk_attrs(b)
            ),
            acc
        ))
    }
}

/// Apply flow-sensitive runtime-proven numeric `(f64 x)` specialization across function list `fns`.
// local
fn xa_be_wasm_spec_f64_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let nb = xa_air_v_nblks(blks);
        xa_be_wasm_spec_f64_fns(tail(fns), cons(
            if ((nb <= 0) || (!(al_truthy(&(xa_be_wasm_fn_has_f64_p(blks, 0, nb)))))) {
                fn_
            } else {
                {
                    let entry = xa_air_blk_name(xa_air_v_blk_at(blks, 0));
                    let st = xa_be_wasm_sf_blks(blks, 0, nb, None, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
                    let reach = xa_be_wasm_cfg_reach(vec![entry], HashMap::new(), nth(3, st));
                    let rcfg = xa_be_wasm_build_reach_cfg(blks, 0, nb, reach, nth(3, st), HashMap::new(), HashMap::new(), HashMap::new());
                    let fg = xa_be_wasm_seed_num_guards(blks, 0, nb, entry, reach, nth(0, rcfg), HashMap::new());
                    let fg_eff = xa_be_wasm_compute_eff(blks, nb, entry, reach, nth(1, rcfg), fg);
                    let nm0 = xa_be_wasm_nm_blks(blks, 0, nb, reach, nth(1, st));
                    let nm = xa_be_wasm_bparam_strs(blks, nb, reach, nth(0, rcfg), nth(2, rcfg), fg_eff, nm0);
                    xa_air_mk_fn(
                        xa_air_fn_name(fn_),
                        xa_air_fn_params(fn_),
                        xa_air_fn_rets(fn_),
                        xa_air_fn_effects(fn_),
                        xa_air_fn_caps(fn_),
                        xa_be_wasm_spec_f64_blks(blks, 0, nb, reach, fg_eff, nm, None),
                        xa_air_fn_valtbl(fn_),
                        xa_air_fn_valord(fn_),
                        xa_air_fn_blkidx(fn_),
                        xa_air_fn_attrs(fn_)
                    )
                }
            },
            acc
        ))
    }
}

/// Apply flow-sensitive numeric `(f64 x)` specialization (and `--wasm-compact` diamond/guard/alloc outlining) across `lmod`.
pub fn xa_be_wasm_spec_f64_mod(lmod: Val, cmod: Val, td: Val) -> Val {
    let m1 = xa_air_mk_mod(
        xa_air_mod_name(lmod),
        xa_air_mod_data(lmod),
        xa_be_wasm_spec_f64_fns(xa_air_mod_funcs(lmod), None),
        xa_air_mod_attrs(lmod)
    );
    let wo = (if td.is_none() { None } else { nth(8, td) });
    let dbg_p = ((!wo.is_none()) && (!wo.get("dbg").is_none()));
    if ((!wo.is_none()) && (!wo.get("compact").is_none())) {
        let m2 = xa_air_mk_mod(
            xa_air_mod_name(m1),
            xa_air_mod_data(m1),
            xa_be_wasm_diet_diamonds_fns(xa_air_mod_funcs(m1), None),
            xa_air_mod_attrs(m1)
        );
        xa_be_wasm_diet_guards_mod(
            m2,
            xa_air_build_data_map_loop(xa_air_mod_data(m2), HashMap::new()),
            dbg_p
        )
    } else {
        m1
    }
}

