// [Alien pure view (rust) | 56 fns, 0 structs | 0 effectful]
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

/// Single-slot nursery copy helper for `rt_w1s_gc_scan_minor_loop` (zero spills).
// local
fn xa_air_rt_w1s_gc_minor_slot_local(ov_expr: Val, dst_base: Val, dst_off: Val) -> Val {
    vec![
        sym("let"),
        vec![vec![sym("ov"), sym("i64"), ov_expr]],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("u<"), vec![sym("-"), sym("ov"), sym("ns")], sym("tagged_span")],
                vec![sym("u<"), vec![sym("-"), vec![sym("and"), sym("ov"), 7], 1], 6]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("ov"), 7]],
                    vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("and"), sym("ov"), -8]]],
                    vec![sym("chdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 0]]
                ],
                xa_air_rt_w1s_gc_copy_slot(sym("op"), sym("chdr"), sym("tg"), dst_base, dst_off, None)
            ]
        ]
    ]
}

/// Pair (hdr == 6152) branch of `rt_w1s_gc_scan_minor_loop`: zero-spill 2x-MLP across car/cdr (3 copy-slot bodies).
// local
fn xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_pair_scan() -> Val {
    vec![
        sym("let"),
        vec![
            vec![sym("ps"), sym("i64"), sym("scan")],
            vec![sym("ov0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 8]],
            vec![sym("ov1"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 16]]
        ],
        vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), 24]],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("u<"), vec![sym("-"), sym("ov0"), sym("ns")], sym("tagged_span")],
                vec![sym("u<"), vec![sym("-"), vec![sym("and"), sym("ov0"), 7], 1], 6]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tg0"), sym("i64"), vec![sym("and"), sym("ov0"), 7]],
                    vec![sym("op0"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("and"), sym("ov0"), -8]]],
                    vec![sym("chdr0"), sym("i64"), vec![sym("load"), sym("i64"), sym("op0"), 0]],
                    vec![sym("chdr1"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u<"), vec![sym("-"), sym("ov1"), sym("ns")], sym("tagged_span")],
                        vec![sym("u<"), vec![sym("-"), vec![sym("and"), sym("ov1"), 7], 1], 6]
                    ],
                    vec![
                        sym("set!"),
                        sym("chdr1"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("and"), sym("ov1"), -8]], 0]
                    ]
                ],
                xa_air_rt_w1s_gc_copy_slot(sym("op0"), sym("chdr0"), sym("tg0"), sym("ps"), 8, None),
                vec![
                    sym("if"),
                    vec![sym("!="), sym("chdr1"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("tg1"), sym("i64"), vec![sym("and"), sym("ov1"), 7]],
                            vec![sym("op1"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("and"), sym("ov1"), -8]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("ptr->i64"), sym("op1")], vec![sym("ptr->i64"), sym("op0")]],
                            vec![sym("set!"), sym("chdr1"), vec![sym("load"), sym("i64"), sym("op1"), 0]]
                        ],
                        xa_air_rt_w1s_gc_copy_slot(sym("op1"), sym("chdr1"), sym("tg1"), sym("ps"), 16, None)
                    ]
                ]
            ],
            xa_air_rt_w1s_gc_minor_slot_local(sym("ov1"), sym("ps"), 16)
        ]
    ]
}

/// Generic (hdr != 6152) branch of `rt_w1s_gc_scan_minor_loop`: zero-spill 1-slot loop with fast paths for strings (16),
/// HAMT nodes (232), maps (168, root at +16), vectors (104), and closures (32).
// local
fn xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_generic_scan() -> Val {
    vec![
        sym("let"),
        vec![
            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
            vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
            vec![sym("sb"), sym("i64"), 0],
            vec![sym("se"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 16],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), sym("totb")]],
                vec![sym("continue")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 232],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("sb"), vec![sym("+"), sym("scan"), 16]],
                vec![sym("set!"), sym("se"), vec![sym("+"), sym("scan"), sym("totb")]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("sub"), 168],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("sb"), vec![sym("+"), sym("scan"), 16]],
                    vec![sym("set!"), sym("se"), vec![sym("+"), sym("scan"), 24]]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("shr"), 577282360, vec![sym("shr"), sym("sub"), 3]], 1],
                            0
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), sym("totb")]],
                            vec![sym("continue")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 104],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 8]]],
                            vec![sym("set!"), sym("sb"), vec![sym("+"), sym("scan"), 16]],
                            vec![
                                sym("set!"),
                                sym("se"),
                                vec![sym("+"), vec![sym("+"), sym("scan"), 16], vec![sym("shl"), sym("n"), 3]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 32],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("sb"), vec![sym("+"), sym("scan"), 32]],
                                vec![sym("set!"), sym("se"), vec![sym("+"), sym("scan"), sym("totb")]]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("sb"), vec![sym("+"), sym("scan"), 8]],
                                vec![sym("set!"), sym("se"), vec![sym("+"), sym("scan"), 16]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), sym("totb")]],
        vec![
            sym("while"),
            vec![sym("u<"), sym("sb"), sym("se")],
            xa_air_rt_w1s_gc_minor_slot_local(vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0], sym("sb"), 0),
            vec![sym("set!"), sym("sb"), vec![sym("+"), sym("sb"), 8]]
        ]
    ]
}

/// Builds compact single-body minor-GC remset scanner `rt_w1s_gc_scan_remset_minor`, pausing on bit-0 entries.
// local
fn xa_air_rt_w1s_gc_scan_remset_minor_form() -> Val {
    vec![
        sym("routine"),
        "rt_w1s_gc_scan_remset_minor",
        vec![
            vec![sym("rbuf"), sym("i64")],
            vec![sym("ri_in"), sym("i64")],
            vec![sym("rcnt"), sym("i64")],
            vec![sym("ns"), sym("i64")],
            vec![sym("nsz"), sym("i64")],
            vec![sym("to_slot"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("ri"), sym("i64"), sym("ri_in")],
                vec![sym("tagged_span"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("nsz"), 7], -8]],
                vec![
                    sym("to_p"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0]]
                ]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("ri"), sym("rcnt")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("slot_addr"),
                            sym("i64"),
                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("rbuf")], sym("ri"), 8, 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("slot_addr"), 1], 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("to_slot")],
                                0,
                                vec![sym("ptr->i64"), sym("to_p")]
                            ],
                            vec![sym("ret"), sym("ri")]
                        ]
                    ],
                    xa_air_rt_w1s_gc_minor_slot_local(vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot_addr")], 0], sym("slot_addr"), 0),
                    vec![sym("set!"), sym("ri"), vec![sym("+"), sym("ri"), 1]]
                ]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("to_slot")],
                0,
                vec![sym("ptr->i64"), sym("to_p")]
            ],
            vec![sym("ret"), sym("ri")]
        ]
    ]
}

/// Rebuilds the call-free leaf `rt_w1s_gc_scan_minor_loop` routine from zero-spill pair and generic branches.
// local
fn xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_form() -> Val {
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
            sym("let"),
            vec![
                vec![sym("scan"), sym("i64"), sym("scan_s")],
                vec![sym("to_p"), sym("ptr"), vec![sym("i64->ptr"), sym("to_p_in")]],
                vec![sym("tagged_span"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("nsz"), 7], -8]]
            ],
            vec![
                sym("while"),
                vec![sym("u<"), sym("scan"), vec![sym("ptr->i64"), sym("to_p")]],
                vec![
                    sym("let"),
                    vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 0]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("hdr"), 6152],
                        xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_generic_scan(),
                        xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_pair_scan()
                    ]
                ]
            ],
            vec![sym("ret"), vec![sym("ptr->i64"), sym("to_p")]]
        ]
    ]
}

/// Piece 1 of the oversized `rt_gc_run` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-gc-run-form.
// local
fn xa_air_rt_w1s_rt_gc_run_piece_1() -> Val {
    vec![vec![sym("attrs"), sym("noguard")]]
}

/// Piece 2 of the oversized `rt_gc_run` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-gc-run-form-for; constructs the top-level `(let* ...)` with same-shard sub-helpers for the Path A/B/C bodies so each `def-` stays <= 140 LOC.
// local
fn xa_air_rt_w1s_rt_gc_run_piece_2(acr_pool_p: Val) -> Val {
    vec![
        cons(
            sym("let*"),
            cons(
                append(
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
                    if al_truthy(&(acr_pool_p)) {
                        vec![
                            vec![
                                sym("want_sz"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                                        0
                                    ],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 123000]], 0],
                                    0
                                ]
                            ]
                        ]
                    } else {
                        None
                    }
                ),
                append(
                    xa_air_rt_w1s_rt_gc_run_preamble_stmts(acr_pool_p),
                    vec![
                        xa_air_rt_w1s_rt_gc_run_path_a_form(),
                        xa_air_rt_w1s_rt_gc_run_path_b_form(acr_pool_p),
                        xa_air_rt_w1s_rt_gc_run_path_c_form(acr_pool_p)
                    ]
                )
            )
        )
    ]
}

/// Initial old-gen lazy creation statement for `rt_gc_run`; when acr-pool-p is truthy, draws from rt_acr_old_alloc and clears TC+184.
// local
fn xa_air_rt_w1s_rt_gc_run_init_old_stmt(acr_pool_p: Val) -> Val {
    if al_truthy(&(acr_pool_p)) {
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
                    vec![
                        sym("init0"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("u>="), sym("nsz"), 1048576]
                            ],
                            vec![sym("shl"), sym("nsz"), 1],
                            vec![sym("if"), vec![sym("u<"), sym("nsz"), 65536], 65536, sym("nsz")]
                        ]
                    ],
                    vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]],
                    vec![
                        sym("init_osz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u>"), sym("init0"), sym("mcap")]],
                            sym("mcap"),
                            sym("init0")
                        ]
                    ],
                    vec![sym("m"), sym("i64"), vec![sym("call"), "rt_acr_old_alloc", sym("init_osz")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                    vec![
                        sym("progn"),
                        vec![sym("tc-store"), sym("is-major"), 0],
                        vec![sym("call-void"), "rt_gc_oom"],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("tc-store"), sym("old-start"), sym("m")],
                vec![sym("tc-store"), sym("old-bump"), sym("m")],
                vec![sym("tc-store"), sym("old-end"), vec![sym("+"), sym("m"), sym("init_osz")]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 184]], 0, 0],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("semi-size")], 0],
                    vec![sym("tc-store"), sym("semi-size"), sym("init_osz")]
                ],
                vec![sym("set!"), sym("os"), sym("m")],
                vec![sym("set!"), sym("ob"), sym("m")],
                vec![sym("set!"), sym("oe"), vec![sym("+"), sym("m"), sym("init_osz")]]
            ]
        ]
    } else {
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
                    vec![
                        sym("init0"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("u>="), sym("nsz"), 1048576]
                            ],
                            vec![sym("shl"), sym("nsz"), 1],
                            vec![sym("if"), vec![sym("u<"), sym("nsz"), 65536], 65536, sym("nsz")]
                        ]
                    ],
                    vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]],
                    vec![
                        sym("init_osz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u>"), sym("init0"), sym("mcap")]],
                            sym("mcap"),
                            sym("init0")
                        ]
                    ],
                    vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("init_osz"), 3, 34, -1, 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                    vec![
                        sym("progn"),
                        vec![sym("tc-store"), sym("is-major"), 0],
                        vec![sym("call-void"), "rt_gc_oom"],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("tc-store"), sym("old-start"), sym("m")],
                vec![sym("tc-store"), sym("old-bump"), sym("m")],
                vec![sym("tc-store"), sym("old-end"), vec![sym("+"), sym("m"), sym("init_osz")]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("semi-size")], 0],
                    vec![sym("tc-store"), sym("semi-size"), sym("init_osz")]
                ],
                vec![sym("set!"), sym("os"), sym("m")],
                vec![sym("set!"), sym("ob"), sym("m")],
                vec![sym("set!"), sym("oe"), vec![sym("+"), sym("m"), sym("init_osz")]]
            ]
        ]
    }
}

/// Pooled transient arena-nursery borrow expression for `rt_acr_gc_run`: when `rt_acr_nursery_grow` cannot grow
/// inside `with-arena` because `acr_nur_budget` is full, borrow a warm power-of-2 slab (64 KiB..256 KiB) from
/// `rt_acr_old_alloc`, track it in `acr_nur_grown`, and mark `TC+122992` bit 62 so `rt_arena_exit` returns it.
// local
fn xa_air_rt_w1s_acr_borrow_arena_form(req_expr: Val) -> Val {
    vec![sym("if"), vec![sym("and"), vec![sym(">"), vec![sym("tc-load"), sym("arena-depth")], 0], vec![sym("!="), req_expr, 0], vec![sym("u<="), req_expr, 131072], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122904]], 0], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_enabled"]], 0], 0], vec![sym("or"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 0], vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 3]]], vec![sym("let*"), vec![vec![sym("pol"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_max"]], 0]], vec![sym("cap"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("pol"), 0], vec![sym("-"), 0, sym("pol")], sym("pol")]], vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0]], vec![sym("stk"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("act"), 0], 0, vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 40]]], vec![sym("target"), sym("i64"), vec![sym("if"), vec![sym("u<="), req_expr, 49152], 65536, vec![sym("if"), vec![sym("u<="), req_expr, 98304], 131072, 262144]]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("stk"), 0], vec![sym("u>"), sym("target"), sym("nsz")], vec![sym("u<="), sym("target"), sym("cap")]], vec![sym("let"), vec![vec![sym("mem"), sym("i64"), vec![sym("call"), "rt_acr_old_alloc", sym("target")]]], vec![sym("if"), vec![sym("and"), vec![sym(">"), sym("mem"), 0], vec![sym("u<="), sym("mem"), -4096]], vec![sym("let*"), vec![vec![sym("cns"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("stk"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 48]], 3456]], vec![sym("held"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("ns"), sym("cns")], 0, sym("nsz")]]], vec![sym("if"), vec![sym("!="), sym("held"), 0], vec![sym("if"), vec![sym("and"), vec![sym("u>="), sym("nsz"), 65536], vec![sym("u<="), sym("nsz"), 2097152], vec![sym("=="), vec![sym("and"), sym("nsz"), vec![sym("-"), sym("nsz"), 1]], 0]], vec![sym("call-void"), "rt_acr_old_free", sym("ns"), sym("nsz"), sym("nsz")], vec![sym("sys-void"), sym("munmap"), sym("ns"), sym("nsz")]]], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_grown"]], 0, vec![sym("-"), sym("target"), sym("held")]], vec![sym("tc-store"), sym("nursery-start"), sym("mem")], vec![sym("tc-store"), sym("nursery-end"), vec![sym("+"), sym("mem"), sym("target")]], vec![sym("tc-store"), sym("nursery-size"), sym("target")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0, vec![sym("or"), sym("cap"), 4611686018427387904]], vec![sym("set!"), sym("ns"), sym("mem")], vec![sym("set!"), sym("ne"), vec![sym("+"), sym("mem"), sym("target")]]]]]]]]
}

/// Pooled transient arena-nursery return expression for `rt_acr_gc_run`: restores the in-slot slab nursery `cns`,
/// decrements `acr_nur_grown`, resets `TC+122992`, and returns the emptied slab to `rt_acr_old_free`.
// local
fn xa_air_rt_w1s_acr_return_arena_form() -> Val {
    vec![
        sym("if"),
        vec![
            sym("and"),
            vec![sym("=="), sym("want_sz"), -1],
            vec![sym("!="), sym("ns"), 0],
            vec![sym("=="), sym("alt_s"), 0],
            vec![
                sym("=="),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122904]], 0],
                0
            ],
            vec![
                sym("!="),
                vec![
                    sym("load-acq"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_enabled"]],
                    0
                ],
                0
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("act"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0]
                ],
                vec![
                    sym("stk"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("act"), 0],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 40]
                    ]
                ],
                vec![
                    sym("base_nsz"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_bytes"]],
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("!="), sym("stk"), 0], vec![sym("u>"), sym("nsz"), sym("base_nsz")]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cns"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), sym("stk"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 48]],
                                3456
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("ns"), sym("cns")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("old_ns"), sym("i64"), sym("ns")],
                                vec![sym("old_nsz"), sym("i64"), sym("nsz")],
                                vec![
                                    sym("pol"),
                                    sym("i64"),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_max"]],
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("xadd"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_grown"]],
                                0,
                                vec![sym("-"), 0, sym("old_nsz")]
                            ],
                            vec![sym("tc-store"), sym("nursery-start"), sym("cns")],
                            vec![sym("tc-store"), sym("nursery-end"), vec![sym("+"), sym("cns"), sym("base_nsz")]],
                            vec![sym("tc-store"), sym("nursery-size"), sym("base_nsz")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]],
                                0,
                                vec![sym("if"), vec![sym("<"), sym("pol"), 0], vec![sym("-"), 0, sym("pol")], sym("pol")]
                            ],
                            vec![sym("set!"), sym("ns"), sym("cns")],
                            vec![sym("set!"), sym("ne"), vec![sym("+"), sym("cns"), sym("base_nsz")]],
                            vec![sym("set!"), sym("nsz"), sym("base_nsz")],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("u>="), sym("old_nsz"), 65536],
                                    vec![sym("u<="), sym("old_nsz"), 2097152],
                                    vec![sym("=="), vec![sym("and"), sym("old_nsz"), vec![sym("-"), sym("old_nsz"), 1]], 0]
                                ],
                                vec![sym("call-void"), "rt_acr_old_free", sym("old_ns"), sym("old_nsz"), sym("old_nsz")],
                                vec![sym("sys-void"), sym("munmap"), sym("old_ns"), sym("old_nsz")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Preamble statements of `rt_gc_run` body: consume the pending major-GC request, clear any ACR medium-alloc hint
/// (growing an empty nursery in O(1) without allocating old-gen, or borrowing/returning a pooled transient arena
/// nursery under budget pressure), drop a stale ring spare, re-check escalation triggers, bump gc-bytes-alloc, and
/// lazily initialize the 2-gen old-gen on the first GC.
// local
fn xa_air_rt_w1s_rt_gc_run_preamble_stmts(acr_pool_p: Val) -> Val {
    append(
        if al_truthy(&(acr_pool_p)) {
            vec![vec![sym("if"), vec![sym("!="), sym("want_sz"), 0], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 123000]], 0, 0], vec![sym("if"), vec![sym("=="), sym("want_sz"), -1], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0, vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0], 1048575]], vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("maj_req"), 0], vec![sym("=="), sym("used_n"), 0], vec![sym("=="), vec![sym("tc-load"), sym("remset-count")], 0]], vec![sym("progn"), xa_air_rt_w1s_acr_return_arena_form(), vec![sym("hp-set"), sym("ns")], vec![sym("hl-set"), sym("ne")], vec![sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")], vec![sym("ret")]]]]], vec![sym("if"), vec![sym("and"), vec![sym(">"), sym("want_sz"), 0], vec![sym("!="), sym("ns"), 0], vec![sym("=="), sym("maj_req"), 0], vec![sym("=="), sym("used_n"), 0], vec![sym("=="), vec![sym("tc-load"), sym("remset-count")], 0], vec![sym("=="), sym("alt_s"), 0], vec![sym("u>="), sym("nsz"), 16384], vec![sym("u>="), sym("want_sz"), vec![sym("shr"), sym("nsz"), 1]], vec![sym("u<="), sym("want_sz"), 131072]], vec![sym("let*"), vec![vec![sym("gw"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym(">"), vec![sym("tc-load"), sym("arena-depth")], 0], vec![sym("u>="), sym("want_sz"), 16384]], vec![sym("if"), vec![sym("u<="), sym("want_sz"), 49152], 24576, vec![sym("if"), vec![sym("u<="), sym("want_sz"), 98304], 49152, sym("want_sz")]], sym("want_sz")]], vec![sym("tgt"), sym("i64"), vec![sym("if"), vec![sym("u<="), sym("want_sz"), 49152], 65536, vec![sym("if"), vec![sym("u<="), sym("want_sz"), 98304], 131072, 262144]]], vec![sym("storm"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym(">"), vec![sym("tc-load"), sym("arena-depth")], 0], vec![sym(">"), vec![sym("*"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]], 0], sym("tgt")], vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_budget"]], 0]]], 1, 0]], vec![sym("next"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("storm"), 0], 0, vec![sym("call"), "rt_acr_nursery_grow", sym("ns"), sym("nsz"), sym("gw"), 0]]]], vec![sym("if"), vec![sym("!="), sym("next"), 0], vec![sym("let"), vec![vec![sym("nne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]]], vec![sym("tc-store"), sym("gc-minor-cnt"), vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], 1]], vec![sym("hp-set"), sym("next")], vec![sym("hl-set"), sym("nne")], vec![sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("next")], vec![sym("ret")]], vec![sym("progn"), xa_air_rt_w1s_acr_borrow_arena_form(sym("want_sz")), vec![sym("if"), vec![sym("!="), sym("ns"), vec![sym("tc-load"), sym("nursery-start")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0, sym("nsz")], vec![sym("if"), vec![sym("u>"), vec![sym("tc-load"), sym("nursery-size")], sym("nsz")], vec![sym("progn"), vec![sym("tc-store"), sym("gc-minor-cnt"), vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], 1]], vec![sym("hp-set"), sym("ns")], vec![sym("hl-set"), sym("ne")], vec![sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0, sym("nsz")]]], vec![sym("ret")]]]]]]]]
        } else {
            None
        },
        vec![
            vec![sym("tc-store"), sym("is-major"), 0],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), vec![sym("and"), sym("alt_s"), 1], 0],
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("os"), 0],
                        vec![sym("=="), vec![sym("call"), "rt_w1s_ring_ok", sym("ns")], 0]
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_w1s_ring_leave", sym("os"), sym("oe")],
                    vec![sym("set!"), sym("alt_s"), 0],
                    vec![sym("set!"), sym("alt_e"), 0]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("maj_req"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]], 0],
                            0
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("sb_bytes"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69704]], 0]
                                ],
                                vec![
                                    sym("sb_cnt"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69712]], 0]
                                ],
                                vec![
                                    sym("old_live"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("ob"), sym("os")]],
                                        vec![sym("-"), sym("ob"), sym("os")],
                                        0
                                    ]
                                ],
                                vec![sym("half_old"), sym("i64"), vec![sym("shr"), sym("old_live"), 1]],
                                vec![
                                    sym("t0"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("u>"), sym("nsz"), 16777216], sym("nsz"), 16777216]
                                ],
                                vec![
                                    sym("sb_thresh"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("u>"), sym("half_old"), sym("t0")], sym("half_old"), sym("t0")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u>="), sym("sb_bytes"), sym("sb_thresh")],
                                    vec![sym("u>="), sym("sb_cnt"), 128]
                                ],
                                vec![sym("set!"), sym("maj_req"), 1]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ftab"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("maj_req"), 0], vec![sym("!="), sym("ftab"), 0]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("flen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ftab")], 8]],
                                    vec![sym("fhd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ftab")], 24]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("and"),
                                            vec![sym(">="), sym("flen"), 64],
                                            vec![sym(">="), sym("flen"), vec![sym("shl"), vec![sym("shr"), sym("fhd"), 32], 1]]
                                        ],
                                        vec![sym(">="), vec![sym("and"), sym("fhd"), 4294967295], 64]
                                    ],
                                    vec![sym("set!"), sym("maj_req"), 1]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("tc-store"),
                sym("gc-bytes-alloc"),
                vec![sym("+"), vec![sym("tc-load"), sym("gc-bytes-alloc")], sym("used_n")]
            ]
        ],
        vec![xa_air_rt_w1s_rt_gc_run_init_old_stmt(acr_pool_p)]
    )
}

/// Path A of `rt_gc_run`: empty-nursery fallback when both `os == 0` and `ns == 0`; maps a fresh nursery (recycling an eligible `alt` region) and publishes it as the new to-space.
// local
fn xa_air_rt_w1s_rt_gc_run_path_a_form() -> Val {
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
                            vec![
                                sym("progn"),
                                vec![sym("tc-store"), sym("is-major"), 0],
                                vec![sym("call-void"), "rt_gc_oom"],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![sym("set!"), sym("to_s"), sym("m")],
                        vec![sym("set!"), sym("to_e"), vec![sym("+"), sym("m"), sym("nsz")]]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("to_slot"), sym("i64"), vec![sym("+"), sym("tc"), 56]]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0, sym("to_s")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("new_hp"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0]
                        ]
                    ],
                    vec![sym("tc-store"), sym("nursery-start"), sym("to_s")],
                    vec![sym("tc-store"), sym("nursery-end"), sym("to_e")],
                    vec![sym("tc-store"), sym("nursery-size"), vec![sym("-"), sym("to_e"), sym("to_s")]],
                    vec![sym("tc-store"), sym("old-alt-start"), sym("ns")],
                    vec![sym("tc-store"), sym("old-alt-end"), sym("ne")],
                    vec![sym("tc-store"), sym("old-bump"), 0],
                    vec![sym("tc-store"), sym("remset-count"), 0],
                    vec![
                        sym("tc-store"),
                        sym("gc-minor-cnt"),
                        vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], 1]
                    ],
                    vec![sym("tc-store"), sym("gc-bytes-live"), vec![sym("-"), sym("new_hp"), sym("to_s")]],
                    vec![sym("hp-set"), sym("new_hp")],
                    vec![sym("hl-set"), sym("to_e")],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]],
                                0,
                                sym("to_e")
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]],
                                0,
                                sym("new_hp")
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 416]],
                                0,
                                sym("new_hp")
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("new_hp")],
                    vec![sym("ret")]
                ]
            ]
        ]
    ]
}

/// Path B of `rt_gc_run`: 2-Gen minor GC (when no major request and nursery survivors fit in old-gen); promotes nursery live set into old-gen then publishes the new bump.
// local
fn xa_air_rt_w1s_rt_gc_run_path_b_form(acr_pool_p: Val) -> Val {
    vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("maj_req"), 0], vec![sym("!="), sym("ns"), 0], vec![sym("!="), sym("os"), 0]], vec![sym("let*"), vec![vec![sym("b_oe"), sym("i64"), if al_truthy(&(acr_pool_p)) {
        vec![sym("call"), "rt_acr_old_soft_end", sym("tc"), sym("os"), sym("oe"), sym("nsz")]
    } else {
        sym("oe")
    }], vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]], vec![sym("lim_oe"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u>"), vec![sym("-"), sym("b_oe"), sym("os")], sym("mcap")]], vec![sym("+"), sym("os"), sym("mcap")], sym("b_oe")]]], vec![sym("if"), vec![sym("u<="), vec![sym("+"), sym("ob"), sym("used_n")], sym("lim_oe")], vec![sym("let"), vec![vec![sym("to_slot"), sym("i64"), vec![sym("+"), sym("tc"), 56]], vec![sym("scan_s"), sym("i64"), sym("ob")], vec![sym("nsz_cur"), sym("i64"), vec![sym("if"), vec![sym("u>"), sym("ne"), sym("ns")], vec![sym("-"), sym("ne"), sym("ns")], 0]]], vec![sym("if"), vec![sym("=="), sym("ob"), sym("os")], vec![sym("call-void"), "rt_w1s_thp_hint_heap", sym("os"), vec![sym("-"), sym("oe"), sym("os")]]], vec![sym("call-void"), "rt_w1s_gc_scan_all_roots_minor", sym("tc"), sym("ns"), sym("nsz_cur"), sym("to_slot")], vec![sym("let"), vec![vec![sym("new_ob"), sym("i64"), vec![sym("call"), "rt_w1s_gc_scan_minor_loop", sym("scan_s"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0], sym("ns"), sym("nsz_cur")]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0, sym("new_ob")], vec![sym("call-void"), "rt_w1s_gc_sweep_syms_2gen", sym("tc"), sym("ns"), sym("ne"), 0, 0, 0], vec![sym("call-void"), "rt_w1s_fut_weak_sweep", sym("tc"), sym("ns"), sym("ne"), sym("os"), sym("oe"), 0], vec![sym("tc-store"), sym("remset-count"), 0], vec![sym("tc-store"), sym("gc-minor-cnt"), vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], 1]], vec![sym("tc-store"), sym("gc-bytes-live"), vec![sym("-"), sym("new_ob"), sym("os")]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("alt_s"), 0], vec![sym("=="), vec![sym("and"), sym("alt_s"), 1], 0], vec![sym("!="), sym("alt_s"), sym("os")], vec![sym("u>"), sym("alt_e"), sym("alt_s")]], vec![sym("progn"), vec![sym("if"), vec![sym("u>"), vec![sym("-"), sym("alt_e"), sym("alt_s")], sym("nsz")], vec![sym("progn"), vec![sym("call-void"), "rt_w1s_nursery_unmap", sym("ns"), sym("ne")], vec![sym("set!"), sym("ns"), sym("alt_s")], vec![sym("set!"), sym("ne"), sym("alt_e")], vec![sym("tc-store"), sym("nursery-start"), sym("alt_s")], vec![sym("tc-store"), sym("nursery-end"), sym("alt_e")], vec![sym("tc-store"), sym("nursery-size"), vec![sym("-"), sym("alt_e"), sym("alt_s")]]], vec![sym("sys-void"), sym("munmap"), sym("alt_s"), vec![sym("-"), sym("alt_e"), sym("alt_s")]]], vec![sym("tc-store"), sym("old-alt-start"), 0], vec![sym("tc-store"), sym("old-alt-end"), 0]]], unquote_splicing(if al_truthy(&(acr_pool_p)) {
        vec![xa_air_rt_w1s_acr_grow_young(vec![sym("-"), sym("new_ob"), sym("scan_s")])]
    } else {
        None
    }), vec![sym("set!"), sym("ne"), vec![sym("call"), "rt_w1s_nursery_next_end", sym("ns"), sym("ne"), vec![sym("-"), sym("new_ob"), sym("scan_s")]]], vec![sym("tc-store"), sym("nursery-end"), sym("ne")], vec![sym("hp-set"), sym("ns")], vec![sym("hl-set"), sym("ne")], vec![sym("if"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]], 0, sym("ne")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0, sym("ns")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 416]], 0, sym("ns")]]], vec![sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")], vec![sym("ret")]]]]]]
}

/// Move an emptied ACR nursery only after all roots and weak objects have been processed; surv-expr names the bytes
/// the collection promoted (a minor one's, 0 after a major one), rt_acr_nursery_grow's evidence of surviving data.
// local
fn xa_air_rt_w1s_acr_grow_young(surv_expr: Val) -> Val {
    vec![sym("if"), vec![sym("=="), sym("want_sz"), -1], xa_air_rt_w1s_acr_return_arena_form(), vec![sym("let*"), vec![vec![sym("req_w"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("want_sz"), 0], sym("want_sz"), sym("maj_req")]], vec![sym("want"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym("u>="), sym("req_w"), vec![sym("shr"), sym("nsz"), 1]], vec![sym("u<="), sym("req_w"), 131072]], sym("req_w"), 0]], vec![sym("gw"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym(">"), vec![sym("tc-load"), sym("arena-depth")], 0], vec![sym("u>="), sym("want"), 16384]], vec![sym("if"), vec![sym("u<="), sym("want"), 49152], 24576, vec![sym("if"), vec![sym("u<="), sym("want"), 98304], 49152, sym("want")]], sym("want")]], vec![sym("tgt"), sym("i64"), vec![sym("if"), vec![sym("u<="), sym("want"), 49152], 65536, vec![sym("if"), vec![sym("u<="), sym("want"), 98304], 131072, 262144]]], vec![sym("storm"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym(">"), vec![sym("tc-load"), sym("arena-depth")], 0], vec![sym("!="), sym("want"), 0], vec![sym(">"), vec![sym("*"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]], 0], sym("tgt")], vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_budget"]], 0]]], 1, 0]]], vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("alt_s"), 0], vec![sym("u>="), sym("nsz"), 16384], vec![sym("or"), vec![sym("u>="), sym("used_n"), vec![sym("shr"), sym("nsz"), 1]], vec![sym("!="), sym("want"), 0]]], vec![sym("let"), vec![vec![sym("next"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("storm"), 0], 0, vec![sym("call"), "rt_acr_nursery_grow", sym("ns"), sym("nsz"), sym("gw"), surv_expr]]]], vec![sym("if"), vec![sym("!="), sym("next"), 0], vec![sym("progn"), vec![sym("set!"), sym("ns"), sym("next")], vec![sym("set!"), sym("ne"), vec![sym("tc-load"), sym("nursery-end")]]], vec![sym("if"), vec![sym(">"), sym("want_sz"), 0], vec![sym("progn"), xa_air_rt_w1s_acr_borrow_arena_form(sym("want_sz")), vec![sym("if"), vec![sym("=="), vec![sym("tc-load"), sym("nursery-size")], sym("nsz")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0, sym("nsz")]]]]]]]]]
}

/// Path C to-space allocation statement: stock calls sys mmap verbatim; ACR rounds <= 2 MiB to a power-of-2 bucket (also clamping any non-power-of-2 doubling overshoot when need <= 2 MiB) and draws from rt_acr_old_alloc.
// local
fn xa_air_rt_w1s_rt_gc_run_path_c_alloc(acr_pool_p: Val) -> Val {
    if al_truthy(&(acr_pool_p)) {
        vec![
            sym("if"),
            vec![sym("=="), sym("new_old"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("u<="), sym("need"), 2097152], vec![sym("u>"), sym("new_sz"), 2097152]],
                    vec![sym("set!"), sym("new_sz"), 2097152]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<="), sym("new_sz"), 65536],
                    vec![sym("set!"), sym("new_sz"), 65536],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("new_sz"), 131072],
                        vec![sym("set!"), sym("new_sz"), 131072],
                        vec![
                            sym("if"),
                            vec![sym("u<="), sym("new_sz"), 262144],
                            vec![sym("set!"), sym("new_sz"), 262144],
                            vec![
                                sym("if"),
                                vec![sym("u<="), sym("new_sz"), 524288],
                                vec![sym("set!"), sym("new_sz"), 524288],
                                vec![
                                    sym("if"),
                                    vec![sym("u<="), sym("new_sz"), 1048576],
                                    vec![sym("set!"), sym("new_sz"), 1048576],
                                    vec![sym("if"), vec![sym("u<="), sym("new_sz"), 2097152], vec![sym("set!"), sym("new_sz"), 2097152]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("new_old"), vec![sym("call"), "rt_acr_old_alloc", sym("new_sz")]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("new_old"), 0], vec![sym("u>"), sym("new_old"), -4096]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("min_sz"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("arch-id")], 1],
                                    vec![sym("and"), vec![sym("+"), sym("need0"), 16383], -16384],
                                    vec![sym("and"), vec![sym("+"), sym("need0"), 4095], -4096]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("min_sz"), sym("new_sz")],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("new_sz"), sym("min_sz")],
                                vec![sym("set!"), sym("new_old"), vec![sym("sys"), sym("mmap"), 0, sym("new_sz"), 3, 34, -1, 0]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("new_old"), 0], vec![sym("u>"), sym("new_old"), -4096]],
                    vec![
                        sym("progn"),
                        vec![sym("tc-store"), sym("is-major"), 0],
                        vec![sym("call-void"), "rt_gc_oom"],
                        vec![sym("ret")]
                    ]
                ]
            ]
        ]
    } else {
        vec![
            sym("if"),
            vec![sym("=="), sym("new_old"), 0],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("new_old"), vec![sym("sys"), sym("mmap"), 0, sym("new_sz"), 3, 34, -1, 0]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("new_old"), 0], vec![sym("u>"), sym("new_old"), -4096]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("min_sz"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("arch-id")], 1],
                                    vec![sym("and"), vec![sym("+"), sym("need0"), 16383], -16384],
                                    vec![sym("and"), vec![sym("+"), sym("need0"), 4095], -4096]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("min_sz"), sym("new_sz")],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("new_sz"), sym("min_sz")],
                                vec![sym("set!"), sym("new_old"), vec![sym("sys"), sym("mmap"), 0, sym("new_sz"), 3, 34, -1, 0]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("new_old"), 0], vec![sym("u>"), sym("new_old"), -4096]],
                    vec![
                        sym("progn"),
                        vec![sym("tc-store"), sym("is-major"), 0],
                        vec![sym("call-void"), "rt_gc_oom"],
                        vec![sym("ret")]
                    ]
                ]
            ]
        ]
    }
}

/// Path C of `rt_gc_run`: 2-gen major GC head (sizing, ring-region bookkeeping, to-space allocation); delegates the actual root-scan/copy/finalize sequence to `xa-air-rt-w1s-rt-gc-run-path-c-inner`.
// local
fn xa_air_rt_w1s_rt_gc_run_path_c_form(acr_pool_p: Val) -> Val {
    cons(
        sym("let*"),
        cons(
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
                    sym("need0"),
                    sym("i64"),
                    vec![
                        sym("+"),
                        vec![sym("+"), vec![sym("+"), sym("old_used"), sym("used_n")], sym("extra_need")],
                        4096
                    ]
                ],
                vec![sym("room"), sym("i64"), vec![sym("call"), "rt_w1s_req_room", sym("extra_need")]],
                vec![
                    sym("need"),
                    sym("i64"),
                    vec![sym("if"), vec![sym("u>"), sym("room"), sym("need0")], sym("room"), sym("need0")]
                ],
                vec![sym("semi0"), sym("i64"), vec![sym("tc-load"), sym("semi-size")]],
                vec![
                    sym("new_sz0"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("u<"), vec![sym("+"), sym("semi0"), sym("nsz")], 65536],
                        65536,
                        vec![sym("+"), sym("semi0"), sym("nsz")]
                    ]
                ],
                vec![
                    sym("new_sz"),
                    sym("i64"),
                    vec![sym("if"), vec![sym("u>"), sym("new_sz0"), 4294967296], 4294967296, sym("new_sz0")]
                ],
                vec![sym("ring_keep"), sym("i64"), vec![sym("and"), sym("alt_s"), 1]],
                vec![sym("ring_use"), sym("i64"), 0],
                vec![sym("ring_sz"), sym("i64"), 0],
                vec![sym("new_old"), sym("i64"), 0]
            ],
            append(
                if al_truthy(&(acr_pool_p)) {
                    vec![
                        vec![
                            sym("if"),
                            vec![sym("u<="), sym("new_sz"), 65536],
                            vec![sym("set!"), sym("new_sz"), 65536],
                            vec![
                                sym("if"),
                                vec![sym("u<="), sym("new_sz"), 131072],
                                vec![sym("set!"), sym("new_sz"), 131072],
                                vec![
                                    sym("if"),
                                    vec![sym("u<="), sym("new_sz"), 262144],
                                    vec![sym("set!"), sym("new_sz"), 262144],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<="), sym("new_sz"), 524288],
                                        vec![sym("set!"), sym("new_sz"), 524288],
                                        vec![
                                            sym("if"),
                                            vec![sym("u<="), sym("new_sz"), 1048576],
                                            vec![sym("set!"), sym("new_sz"), 1048576],
                                            vec![sym("if"), vec![sym("u<="), sym("new_sz"), 2097152], vec![sym("set!"), sym("new_sz"), 2097152]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                } else {
                    None
                },
                vec![
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("new_sz"), sym("need")],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("new_sz"), 4294967296],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("need"), 8589934592],
                                vec![
                                    sym("progn"),
                                    vec![sym("tc-store"), sym("is-major"), 0],
                                    vec![sym("call-void"), "rt_gc_oom"],
                                    vec![sym("ret")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("ns_need"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("arch-id")], 1],
                                                vec![sym("and"), vec![sym("+"), sym("need"), 16383], -16384],
                                                vec![sym("and"), vec![sym("+"), sym("need"), 4095], -4096]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("new_sz"),
                                        vec![sym("if"), vec![sym("u>"), sym("ns_need"), 8589934592], 8589934592, sym("ns_need")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("dbl"), sym("i64"), vec![sym("shl"), sym("new_sz"), 1]]],
                                vec![
                                    sym("set!"),
                                    sym("new_sz"),
                                    vec![sym("if"), vec![sym("u>"), sym("dbl"), 4294967296], 4294967296, sym("dbl")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("ring_keep"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("cur_rsz"), sym("i64"), vec![sym("-"), sym("alt_e"), vec![sym("and"), sym("alt_s"), -2]]]],
                            vec![
                                sym("if"),
                                vec![sym("u<="), sym("new_sz"), sym("cur_rsz")],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("new_old"), vec![sym("and"), sym("alt_s"), -2]],
                                    vec![sym("set!"), sym("ring_use"), 1],
                                    vec![sym("set!"), sym("ring_sz"), sym("cur_rsz")]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w1s_ring_leave", sym("os"), sym("oe")],
                                    vec![sym("set!"), sym("ring_keep"), 0],
                                    vec![sym("set!"), sym("alt_s"), 0],
                                    vec![sym("set!"), sym("alt_e"), 0]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("new_old"), 0],
                            vec![sym("=="), sym("alt_s"), 0],
                            vec![sym("!="), vec![sym("call"), "rt_w1s_ring_ok", sym("ns")], 0]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("rcap"), sym("i64"), vec![sym("call"), "rt_w1s_ring_cap"]]],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">"), sym("rcap"), 0], vec![sym("u<="), sym("new_sz"), sym("rcap")]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("rm"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("rcap"), 3, 16418, -1, 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym(">"), sym("rm"), 0], vec![sym("u<="), sym("rm"), -4096]],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("new_old"), sym("rm")],
                                            vec![sym("set!"), sym("ring_use"), 1],
                                            vec![sym("set!"), sym("ring_sz"), sym("rcap")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    xa_air_rt_w1s_rt_gc_run_path_c_alloc(acr_pool_p),
                    vec![sym("call-void"), "rt_w1s_thp_hint_heap", sym("new_old"), sym("new_sz")],
                    vec![sym("progn"), xa_air_rt_w1s_rt_gc_run_path_c_inner(acr_pool_p)]
                ]
            )
        )
    )
}

/// Path C old-space release statement: stock unmaps os directly; ACR checks the VMA-split flag at TC+184 and recycles unsplit slabs via rt_acr_old_free.
// local
fn xa_air_rt_w1s_rt_gc_run_path_c_free_os(acr_pool_p: Val) -> Val {
    if al_truthy(&(acr_pool_p)) {
        vec![
            sym("if"),
            vec![sym("=="), sym("ring_keep"), 0],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("os_split"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 184]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("os_split"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 184]], 0, 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("oe"), sym("os")]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("os_split"), 0],
                        vec![sym("sys-void"), sym("munmap"), sym("os"), vec![sym("-"), sym("oe"), sym("os")]],
                        vec![
                            sym("call-void"),
                            "rt_acr_old_free",
                            sym("os"),
                            vec![sym("-"), sym("oe"), sym("os")],
                            vec![
                                sym("if"),
                                vec![sym("u>="), sym("ob"), sym("os")],
                                vec![sym("-"), sym("ob"), sym("os")],
                                vec![sym("-"), sym("oe"), sym("os")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    } else {
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("!="), sym("os"), 0],
                vec![sym("u>"), sym("oe"), sym("os")],
                vec![sym("=="), sym("ring_keep"), 0]
            ],
            vec![sym("sys-void"), sym("munmap"), sym("os"), vec![sym("-"), sym("oe"), sym("os")]]
        ]
    }
}

/// Path C plain to-space trim statement: stock trims all plain old-gens; ACR leaves pooled <= 2 MiB power-of-2 slabs untrimmed so they recycle intact (rt_acr_old_soft_end then bounds what minor collections promote into one).
// local
fn xa_air_rt_w1s_rt_gc_run_path_c_trim(acr_pool_p: Val) -> Val {
    if al_truthy(&(acr_pool_p)) {
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("u>"), sym("new_sz"), 2097152],
                vec![sym("u<"), sym("new_sz"), 65536],
                vec![sym("!="), vec![sym("and"), sym("new_sz"), vec![sym("-"), sym("new_sz"), 1]], 0]
            ],
            vec![
                sym("call-void"),
                "rt_w1s_old_trim",
                sym("new_old"),
                sym("new_sz"),
                vec![sym("-"), sym("final_to"), sym("new_old")],
                sym("extra_need"),
                sym("ysz")
            ]
        ]
    } else {
        vec![
            sym("call-void"),
            "rt_w1s_old_trim",
            sym("new_old"),
            sym("new_sz"),
            vec![sym("-"), sym("final_to"), sym("new_old")],
            sym("extra_need"),
            sym("ysz")
        ]
    }
}

/// Path C inner body of `rt_gc_run`: scans roots, drives the major copy loop, sweeps syms/weaks/sbin, retunes old-gen, and either plain-trims or ring-rolls the to-space.
// local
fn xa_air_rt_w1s_rt_gc_run_path_c_inner(acr_pool_p: Val) -> Val {
    vec![sym("let*"), vec![vec![sym("tmp_slot"), sym("ptr"), vec![sym("alloca"), 8]], vec![sym("to_slot"), sym("i64"), vec![sym("ptr->i64"), sym("tmp_slot")]], vec![sym("nsz_cur"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("ns"), 0], vec![sym("u>"), sym("ne"), sym("ns")]], vec![sym("-"), sym("ne"), sym("ns")], 0]], vec![sym("osz_cur"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("oe"), sym("os")]], vec![sym("-"), sym("oe"), sym("os")], 0]]], vec![sym("store"), sym("i64"), sym("tmp_slot"), 0, sym("new_old")], vec![sym("call-void"), "rt_w1s_gc_scan_all_roots", sym("tc"), sym("ns"), sym("ne"), sym("os"), sym("oe"), sym("to_slot"), 1, 0], vec![sym("let*"), vec![vec![sym("to_p0"), sym("i64"), if al_truthy(&(acr_pool_p)) {
        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0]
    } else {
        vec![sym("load"), sym("i64"), sym("tmp_slot"), 0]
    }], vec![sym("final_to"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]], 0], 0], vec![sym("call"), "rt_w1s_gc_scan_major_loop", sym("new_old"), sym("to_p0"), sym("ns"), sym("nsz_cur"), sym("os"), sym("osz_cur")], vec![sym("call"), "rt_w1s_gc_scan_major_loop_sbin", sym("new_old"), sym("to_p0"), sym("ns"), sym("nsz_cur"), sym("os"), sym("osz_cur")]]]], vec![sym("call-void"), "rt_w1s_gc_sweep_syms_2gen", sym("tc"), sym("ns"), sym("ne"), sym("os"), sym("oe"), 1], vec![sym("call-void"), "rt_w1s_fut_weak_sweep", sym("tc"), sym("ns"), sym("ne"), sym("os"), sym("oe"), 1], vec![sym("call-void"), "rt_w1s_sbin_sweep", sym("tc")], xa_air_rt_w1s_rt_gc_run_path_c_free_os(acr_pool_p), vec![sym("tc-store"), sym("old-start"), sym("new_old")], vec![sym("tc-store"), sym("old-end"), vec![sym("+"), sym("new_old"), sym("new_sz")]], vec![sym("tc-store"), sym("old-bump"), sym("final_to")], vec![sym("let*"), vec![vec![sym("live_o"), sym("i64"), vec![sym("-"), sym("final_to"), sym("new_old")]], vec![sym("s_need"), sym("i64"), vec![sym("shl"), sym("live_o"), 1]], vec![sym("s_cur0"), sym("i64"), vec![sym("if"), vec![sym("u<"), sym("nsz"), 65536], 65536, sym("nsz")]], vec![sym("s_cur"), sym("i64"), vec![sym("if"), vec![sym("u>"), sym("s_cur0"), 2147483648], 2147483648, sym("s_cur0")]]], vec![sym("while"), vec![sym("and"), vec![sym("u<="), sym("s_cur"), sym("s_need")], vec![sym("u<"), sym("s_cur"), 2147483648]], vec![sym("let"), vec![vec![sym("sd"), sym("i64"), vec![sym("shl"), sym("s_cur"), 1]]], vec![sym("set!"), sym("s_cur"), vec![sym("if"), vec![sym("u>"), sym("sd"), 2147483648], 2147483648, sym("sd")]]]], vec![sym("tc-store"), sym("semi-size"), sym("s_cur")], vec![sym("tc-store"), sym("gc-bytes-live"), sym("live_o")]], vec![sym("tc-store"), sym("remset-count"), 0], vec![sym("tc-store"), sym("gc-major-cnt"), vec![sym("+"), vec![sym("tc-load"), sym("gc-major-cnt")], 1]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("alt_s"), 0], vec![sym("=="), sym("ring_keep"), 0], vec![sym("!="), sym("alt_s"), sym("os")], vec![sym("u>"), sym("alt_e"), sym("alt_s")]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("ns"), 0], vec![sym("u>"), vec![sym("-"), sym("alt_e"), sym("alt_s")], sym("nsz")]], vec![sym("progn"), vec![sym("call-void"), "rt_w1s_nursery_unmap", sym("ns"), sym("ne")], vec![sym("set!"), sym("ns"), sym("alt_s")], vec![sym("set!"), sym("ne"), sym("alt_e")], vec![sym("tc-store"), sym("nursery-start"), sym("alt_s")], vec![sym("tc-store"), sym("nursery-end"), sym("alt_e")], vec![sym("tc-store"), sym("nursery-size"), vec![sym("-"), sym("alt_e"), sym("alt_s")]]], vec![sym("sys-void"), sym("munmap"), sym("alt_s"), vec![sym("-"), sym("alt_e"), sym("alt_s")]]]], vec![sym("tc-store"), sym("old-alt-start"), 0], vec![sym("tc-store"), sym("old-alt-end"), 0], unquote_splicing(if al_truthy(&(acr_pool_p)) {
        vec![
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                    0
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("pol"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_max"]],
                                0
                            ]
                        ],
                        vec![
                            sym("bfl"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0],
                                4611686018427387904
                            ]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]],
                        0,
                        vec![
                            sym("or"),
                            vec![sym("if"), vec![sym("<"), sym("pol"), 0], vec![sym("-"), 0, sym("pol")], sym("pol")],
                            sym("bfl")
                        ]
                    ]
                ]
            ],
            xa_air_rt_w1s_acr_grow_young(0)
        ]
    } else {
        None
    }), vec![sym("if"), vec![sym("!="), sym("ns"), 0], vec![sym("progn"), vec![sym("set!"), sym("ne"), vec![sym("call"), "rt_w1s_nursery_soft_end", sym("ns"), sym("ne")]], vec![sym("tc-store"), sym("nursery-end"), sym("ne")], vec![sym("hp-set"), sym("ns")], vec![sym("hl-set"), sym("ne")], vec![sym("if"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]], 0, sym("ne")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0, sym("ns")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 416]], 0, sym("ns")]]], vec![sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")]]], vec![sym("let"), vec![vec![sym("ysz"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("ns"), 0], vec![sym("-"), sym("ne"), sym("ns")], 0]]], vec![sym("if"), vec![sym("=="), sym("ring_use"), 0], xa_air_rt_w1s_rt_gc_run_path_c_trim(acr_pool_p), vec![sym("progn"), vec![sym("tc-store"), sym("old-end"), vec![sym("+"), sym("new_old"), vec![sym("call"), "rt_w1s_old_keep", sym("new_sz"), vec![sym("-"), sym("final_to"), sym("new_old")], sym("extra_need"), sym("ysz")]]], vec![sym("if"), vec![sym("!="), sym("ring_keep"), 0], vec![sym("progn"), vec![sym("tc-store"), sym("old-alt-start"), vec![sym("or"), sym("os"), 1]], vec![sym("tc-store"), sym("old-alt-end"), vec![sym("+"), sym("os"), sym("ring_sz")]]], vec![sym("let"), vec![vec![sym("rm2"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("ring_sz"), 3, 16418, -1, 0]]], vec![sym("if"), vec![sym("and"), vec![sym(">"), sym("rm2"), 0], vec![sym("u<="), sym("rm2"), -4096]], vec![sym("progn"), vec![sym("tc-store"), sym("old-alt-start"), vec![sym("or"), sym("rm2"), 1]], vec![sym("tc-store"), sym("old-alt-end"), vec![sym("+"), sym("rm2"), sym("ring_sz")]]], vec![sym("let*"), vec![vec![sym("oe0"), sym("i64"), vec![sym("tc-load"), sym("old-end")]], vec![sym("te"), sym("i64"), vec![sym("+"), sym("new_old"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], vec![sym("and"), vec![sym("+"), vec![sym("-"), sym("oe0"), sym("new_old")], 16383], -16384], vec![sym("and"), vec![sym("+"), vec![sym("-"), sym("oe0"), sym("new_old")], 4095], -4096]]]]], vec![sym("if"), vec![sym("u<"), sym("te"), vec![sym("+"), sym("new_old"), sym("ring_sz")]], vec![sym("sys-void"), sym("munmap"), sym("te"), vec![sym("-"), vec![sym("+"), sym("new_old"), sym("ring_sz")], sym("te")]]]]]]]]], vec![sym("let"), vec![vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]]], vec![sym("if"), vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u>"), vec![sym("+"), vec![sym("-"), sym("final_to"), sym("new_old")], sym("extra_need")], sym("mcap")]], vec![sym("call-void"), "rt_gc_oom"]]]]]]
}

/// Build either stock `rt_gc_run` (acr-pool-p = nil, exact original form) or ACR's pooled `rt_acr_gc_run` (acr-pool-p = t).
pub fn xa_air_rt_w1s_rt_gc_run_form_for(acr_pool_p: Val) -> Val {
    append(
        vec![
            sym("routine"),
            (if al_truthy(&(acr_pool_p)) { "rt_acr_gc_run" } else { "rt_gc_run" }),
            None,
            sym("->"),
            None
        ],
        xa_air_rt_w1s_rt_gc_run_piece_1(),
        xa_air_rt_w1s_rt_gc_run_piece_2(acr_pool_p)
    )
}

/// Rebuilds the oversized stock `rt_gc_run` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original.
// local
fn xa_air_rt_w1s_rt_gc_run_form() -> Val {
    xa_air_rt_w1s_rt_gc_run_form_for(None)
}

/// Piece 1 of the oversized `rt_w1s_parse_lisp_core` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-w1s-parse-lisp-core-form.
// local
fn xa_air_rt_w1s_rt_w1s_parse_lisp_core_piece_1() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("src")], 7], 2],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
        ]
    ]
}

/// Piece 2 of the oversized `rt_w1s_parse_lisp_core` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-w1s-parse-lisp-core-form; constructs the top-level `(let ...)` with same-shard sub-helpers for the dispatch/while/close/atom branches so each `def-` stays <= 140 LOC.
// local
fn xa_air_rt_w1s_rt_w1s_parse_lisp_core_piece_2() -> Val {
    vec![
        vec![
            sym("let"),
            vec![
                vec![
                    sym("slen"),
                    sym("i64"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("src")], 2]],
                        8
                    ]
                ],
                vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                vec![sym("is_sb"), sym("b1"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]]
            ],
            vec![
                sym("if"),
                sym("is_sb"),
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("slim"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 504]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("slim"), 0],
                            vec![sym("u<="), vec![sym("fp-get")], sym("slim")]
                        ],
                        vec![sym("call-void"), "rt_sb_stack_err"]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("f"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0],
                                    vec![sym("+"), sym("slen"), 1]
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0, sym("f")],
                        vec![sym("if"), vec![sym("<"), sym("f"), 0], vec![sym("call-void"), "rt_sandbox_fuel_err"]]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![
                        sym("=="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69752]], 0],
                        0
                    ],
                    vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0]
                ],
                vec![sym("call-void"), "rt_w1s_pl_cache_syms", sym("tc")]
            ],
            xa_air_rt_w1s_rt_w1s_parse_lisp_core_main_form()
        ]
    ]
}

/// Inner `(let* ...)` body of `rt_w1s_parse_lisp_core`: binds every scanner state variable, skips a shebang on line 0, drives the main scanner `while`, and tail-returns the reversed accumulator.
// local
fn xa_air_rt_w1s_rt_w1s_parse_lisp_core_main_form() -> Val {
    vec![
        sym("let*"),
        vec![
            vec![
                sym("has_cache"),
                sym("b1"),
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69752]], 0],
                    0
                ]
            ],
            vec![
                sym("sym_q"),
                sym("val"),
                vec![
                    sym("if"),
                    sym("has_cache"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69752]], 0],
                    vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_quote"]]
                ]
            ],
            vec![
                sym("sym_qq"),
                sym("val"),
                vec![
                    sym("if"),
                    sym("has_cache"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69760]], 0],
                    vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_qq"]]
                ]
            ],
            vec![
                sym("sym_unq"),
                sym("val"),
                vec![
                    sym("if"),
                    sym("has_cache"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69768]], 0],
                    vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_unq"]]
                ]
            ],
            vec![
                sym("sym_unqs"),
                sym("val"),
                vec![
                    sym("if"),
                    sym("has_cache"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69776]], 0],
                    vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_unqs"]]
                ]
            ],
            vec![
                sym("sym_dot"),
                sym("val"),
                vec![
                    sym("if"),
                    sym("has_cache"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69784]], 0],
                    vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_dot"]]
                ]
            ],
            vec![
                sym("sym_veclit"),
                sym("val"),
                vec![
                    sym("if"),
                    sym("has_cache"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69792]], 0],
                    vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_veclit"]]
                ]
            ],
            vec![sym("delim_p"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w1s_pl_delim"]]],
            vec![sym("kbuf_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]],
            vec![sym("kstk_ovf"), sym("val"), vec![None]],
            vec![sym("depth"), sym("i64"), 0],
            vec![sym("cur_k"), sym("i64"), 0],
            vec![sym("stk"), sym("val"), vec![None]],
            vec![sym("cur_items"), sym("val"), vec![None]],
            vec![sym("qstk"), sym("val"), vec![None]],
            vec![sym("cur_q"), sym("val"), vec![None]],
            vec![sym("idx"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![sym(">="), sym("slen"), 2],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("sb_p"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("src")], 2], 16]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("=="),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sb_p")], 0]],
                            35
                        ],
                        vec![
                            sym("=="),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sb_p")], 1]],
                            33
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("idx"), 2],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("idx"), sym("slen")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ch"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sb_p")], sym("idx")]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]],
                                vec![sym("if"), vec![sym("=="), sym("ch"), 10], vec![sym("break")]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("while"),
            vec![sym("<"), sym("idx"), sym("slen")],
            vec![sym("if"), sym("is_sb"), vec![sym("call-void"), "rt_w1s_sb_tick"]],
            xa_air_rt_w1s_rt_w1s_parse_lisp_core_scan_body()
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), sym("depth"), 0],
                vec![sym("!="), vec![sym("val->i64"), sym("cur_q")], 7]
            ],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_w1s_pl_err", vec![sym("data"), "rt_d_w1s_pl_uncl"]],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![sym("tailcall"), "rt_fbip_reverse", sym("cur_items")]
    ]
}

/// One scan iteration of `rt_w1s_parse_lisp_core`: skips whitespace, dispatches line comment, prefix quote, open list/vec, then delegates the close-paren / string / atom parse/attach-item work to further same-shard sub-helpers.
// local
fn xa_air_rt_w1s_rt_w1s_parse_lisp_core_scan_body() -> Val {
    vec![
        sym("let"),
        vec![
            vec![
                sym("base_p"),
                sym("i64"),
                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("src")], 2], 16]
            ]
        ],
        vec![
            sym("while"),
            vec![sym("<"), sym("idx"), sym("slen")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("wc"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("base_p")], sym("idx")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("delim_p")], sym("wc")]
                        ],
                        2
                    ],
                    vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]],
                    vec![sym("break")]
                ]
            ]
        ],
        vec![sym("if"), vec![sym(">="), sym("idx"), sym("slen")], vec![sym("break")]],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("c"),
                    sym("i64"),
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("base_p")], sym("idx")]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("c"), 59],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("nl"),
                            sym("i64"),
                            vec![
                                sym("sar"),
                                vec![
                                    sym("val->i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_find_byte_short",
                                        vec![sym("i64->ptr"), sym("base_p")],
                                        vec![sym("+"), sym("idx"), 1],
                                        sym("slen"),
                                        10
                                    ]
                                ],
                                3
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("idx"),
                        vec![sym("if"), vec![sym("<"), sym("nl"), 0], sym("slen"), vec![sym("+"), sym("nl"), 1]]
                    ],
                    vec![sym("continue")]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("c"), 39],
                    vec![sym("=="), sym("c"), 96],
                    vec![sym("=="), sym("c"), 44]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("qsym"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("c"), 39],
                                sym("sym_q"),
                                vec![sym("if"), vec![sym("=="), sym("c"), 96], sym("sym_qq"), sym("sym_unq")]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("c"), 44],
                            vec![sym("<"), sym("idx"), sym("slen")],
                            vec![
                                sym("=="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("base_p")], sym("idx")]
                                ],
                                64
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("qsym"), sym("sym_unqs")],
                            vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]]
                        ]
                    ],
                    vec![sym("set!"), sym("cur_q"), vec![sym("call"), "rt_b_cons", sym("qsym"), sym("cur_q")]],
                    vec![sym("continue")]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("is_vec_open"),
                        sym("b1"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("c"), 35],
                            vec![sym("<"), vec![sym("+"), sym("idx"), 1], sym("slen")],
                            vec![
                                sym("=="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("base_p")], vec![sym("+"), sym("idx"), 1]]
                                ],
                                40
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("c"), 40], sym("is_vec_open")],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), vec![sym("if"), sym("is_vec_open"), 2, 1]]],
                        vec![sym("set!"), sym("stk"), vec![sym("call"), "rt_b_cons", sym("cur_items"), sym("stk")]],
                        vec![sym("set!"), sym("cur_items"), vec![None]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("depth"), 512],
                            vec![
                                sym("storex"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("kbuf_i")],
                                sym("depth"),
                                8,
                                0,
                                sym("cur_k")
                            ],
                            vec![
                                sym("set!"),
                                sym("kstk_ovf"),
                                vec![
                                    sym("call"),
                                    "rt_b_cons",
                                    vec![sym("fix-word"), vec![sym("shl"), sym("cur_k"), 3]],
                                    sym("kstk_ovf")
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("depth"), vec![sym("+"), sym("depth"), 1]],
                        vec![sym("set!"), sym("cur_k"), vec![sym("if"), sym("is_vec_open"), 2, 1]],
                        vec![sym("set!"), sym("qstk"), vec![sym("call"), "rt_b_cons", sym("cur_q"), sym("qstk")]],
                        vec![sym("set!"), sym("cur_q"), vec![None]],
                        vec![sym("continue")]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("item"), sym("val"), vec![None]],
                    vec![sym("is_dot"), sym("i64"), 0],
                    vec![sym("have_item"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("c"), 41],
                    xa_air_rt_w1s_rt_w1s_parse_lisp_core_close_paren_body()
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("have_item"), 0],
                        vec![sym("or"), vec![sym("=="), sym("c"), 34], vec![sym("=="), sym("c"), 124]]
                    ],
                    xa_air_rt_w1s_rt_w1s_parse_lisp_core_string_body()
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("have_item"), 0],
                    xa_air_rt_w1s_rt_w1s_parse_lisp_core_atom_body()
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("val->i64"), sym("cur_q")], 7],
                    vec![
                        sym("let"),
                        vec![vec![sym("qc"), sym("val"), sym("cur_q")]],
                        vec![sym("set!"), sym("is_dot"), 0],
                        vec![
                            sym("while"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("qc")], 7], 1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("qhead"), sym("val"), vec![sym("call"), "rt_b_car", sym("qc")]],
                                    vec![sym("wrap"), sym("val"), vec![sym("call"), "rt_b_cons", sym("item"), vec![None]]]
                                ],
                                vec![sym("set!"), sym("item"), vec![sym("call"), "rt_b_cons", sym("qhead"), sym("wrap")]],
                                vec![sym("set!"), sym("qc"), vec![sym("call"), "rt_b_cdr", sym("qc")]]
                            ]
                        ],
                        vec![sym("set!"), sym("cur_q"), vec![None]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("b8"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("cur_k"), 4], 0], 8, 0]
                        ],
                        vec![
                            sym("b4"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("is_dot"), 0],
                                    vec![sym("!="), vec![sym("and"), sym("cur_k"), 64], 0]
                                ],
                                4,
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("cur_k"),
                        vec![sym("or"), vec![sym("and"), sym("cur_k"), 67], sym("b8"), sym("b4"), 64]
                    ]
                ],
                vec![sym("set!"), sym("cur_items"), vec![sym("call"), "rt_b_cons", sym("item"), sym("cur_items")]]
            ]
        ]
    ]
}

/// Close-paren (`)`) handler body of the parse-lisp scanner: pops one list frame, validates dangling quote state, reverses the accumulated items, and materialises vectors / dotted / proper lists before marking have_item.
// local
fn xa_air_rt_w1s_rt_w1s_parse_lisp_core_close_paren_body() -> Val {
    vec![
        sym("progn"),
        vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]],
        vec![
            sym("if"),
            vec![sym("=="), sym("depth"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("call-void"),
                    "rt_w1s_pl_err_suffix",
                    sym("src"),
                    sym("idx"),
                    sym("slen"),
                    vec![sym("data"), "rt_d_w1s_pl_unexp"]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("val->i64"), sym("cur_q")], 7],
            vec![
                sym("progn"),
                vec![
                    sym("call-void"),
                    "rt_w1s_pl_err_suffix",
                    sym("src"),
                    sym("idx"),
                    sym("slen"),
                    vec![sym("data"), "rt_d_w1s_pl_dang"]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("fl"), sym("i64"), sym("cur_k")],
                vec![sym("fkind"), sym("i64"), vec![sym("and"), sym("fl"), 3]],
                vec![sym("dot_penult"), sym("b1"), vec![sym("!="), vec![sym("and"), sym("fl"), 8], 0]],
                vec![sym("ritems"), sym("val"), sym("cur_items")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("stk_p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("stk")], 1]]
                    ]
                ],
                vec![sym("set!"), sym("cur_items"), vec![sym("load"), sym("val"), sym("stk_p"), 8]],
                vec![sym("set!"), sym("stk"), vec![sym("load"), sym("val"), sym("stk_p"), 16]]
            ],
            vec![sym("set!"), sym("depth"), vec![sym("-"), sym("depth"), 1]],
            vec![
                sym("if"),
                vec![sym("<"), sym("depth"), 512],
                vec![
                    sym("set!"),
                    sym("cur_k"),
                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kbuf_i")], sym("depth"), 8, 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("kp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("kstk_ovf")], 1]]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("cur_k"),
                        vec![sym("sar"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("kp"), 8]], 3]
                    ],
                    vec![sym("set!"), sym("kstk_ovf"), vec![sym("load"), sym("val"), sym("kp"), 16]]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("qstk_p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("qstk")], 1]]
                    ]
                ],
                vec![sym("set!"), sym("cur_q"), vec![sym("load"), sym("val"), sym("qstk_p"), 8]],
                vec![sym("set!"), sym("qstk"), vec![sym("load"), sym("val"), sym("qstk_p"), 16]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("fkind"), 2],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        sym("dot_penult"),
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-void"),
                                "rt_w1s_pl_err_suffix",
                                sym("src"),
                                sym("idx"),
                                sym("slen"),
                                vec![sym("data"), "rt_d_w1s_pl_vdot"]
                            ],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("as_val"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("rev"), sym("val"), vec![sym("call"), "rt_fbip_reverse", sym("ritems")]]],
                            vec![sym("set!"), sym("item"), vec![sym("call"), "rt_b_cons", sym("sym_veclit"), sym("rev")]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("vcnt"), sym("i64"), 0], vec![sym("vc"), sym("val"), sym("ritems")]],
                            vec![
                                sym("while"),
                                vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("vc")], 7], 1],
                                vec![sym("set!"), sym("vcnt"), vec![sym("+"), sym("vcnt"), 1]],
                                vec![
                                    sym("set!"),
                                    sym("vc"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("vc")], 1]],
                                        16
                                    ]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("*"), sym("vcnt"), 8]]],
                                    vec![sym("vp"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                    vec![sym("vi"), sym("i64"), vec![sym("-"), sym("vcnt"), 1]],
                                    vec![sym("vr"), sym("val"), sym("ritems")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("vp")],
                                    0,
                                    vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 104]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("vp")], 8, sym("vcnt")],
                                vec![
                                    sym("while"),
                                    vec![sym(">="), sym("vi"), 0],
                                    vec![
                                        sym("storex"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("vp"), 16]],
                                        sym("vi"),
                                        8,
                                        0,
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("vr")], 1]],
                                            8
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("vr"),
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("vr")], 1]],
                                            16
                                        ]
                                    ],
                                    vec![sym("set!"), sym("vi"), vec![sym("-"), sym("vi"), 1]]
                                ],
                                vec![sym("set!"), sym("item"), vec![sym("i64->val"), vec![sym("or"), sym("vp"), 5]]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        sym("dot_penult"),
                        vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("ritems")], 7], 1],
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("val->i64"), vec![sym("call"), "rt_b_cdr", sym("ritems")]], 7],
                            1
                        ],
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("val->i64"), vec![sym("call"), "rt_b_cddr", sym("ritems")]], 7],
                            1
                        ],
                        vec![
                            sym("=="),
                            vec![sym("val->i64"), vec![sym("call"), "rt_b_cadr", sym("ritems")]],
                            vec![sym("val->i64"), sym("sym_dot")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("acc"), sym("val"), vec![sym("call"), "rt_b_car", sym("ritems")]],
                            vec![sym("rc"), sym("val"), vec![sym("call"), "rt_b_cddr", sym("ritems")]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("rc")], 7], 1],
                            vec![
                                sym("set!"),
                                sym("acc"),
                                vec![sym("call"), "rt_b_cons", vec![sym("call"), "rt_b_car", sym("rc")], sym("acc")]
                            ],
                            vec![sym("set!"), sym("rc"), vec![sym("call"), "rt_b_cdr", sym("rc")]]
                        ],
                        vec![sym("set!"), sym("item"), sym("acc")]
                    ],
                    vec![sym("set!"), sym("item"), vec![sym("call"), "rt_fbip_reverse", sym("ritems")]]
                ]
            ],
            vec![sym("set!"), sym("have_item"), 1]
        ]
    ]
}

/// String / `|symbol|` handler body of the parse-lisp scanner: scans the terminator (escape aware), interns the token (zero-alloc short-bar fast path) or decodes a copy / unescape, and marks have_item.
// local
fn xa_air_rt_w1s_rt_w1s_parse_lisp_core_string_body() -> Val {
    vec![
        sym("let"),
        vec![
            vec![sym("term"), sym("i64"), sym("c")],
            vec![sym("has_esc"), sym("i64"), 0],
            vec![sym("beg"), sym("i64"), vec![sym("+"), sym("idx"), 1]],
            vec![sym("j"), sym("i64"), vec![sym("+"), sym("idx"), 1]]
        ],
        vec![
            sym("while"),
            vec![sym("<"), sym("j"), sym("slen")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ch"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("base_p")], sym("j")]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("ch"), sym("term")], vec![sym("break")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ch"), 92],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("has_esc"), 1],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 2]]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym(">="), sym("j"), sym("slen")],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("term"), 34],
                    vec![sym("call-void"), "rt_w1s_pl_err", vec![sym("data"), "rt_d_w1s_pl_ustr"]],
                    vec![sym("call-void"), "rt_w1s_pl_err", vec![sym("data"), "rt_d_w1s_pl_ubar"]]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![sym("set!"), sym("idx"), vec![sym("+"), sym("j"), 1]],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("=="), sym("term"), 124],
                vec![sym("=="), sym("has_esc"), 0],
                vec![sym("<="), vec![sym("-"), sym("j"), sym("beg")], 512]
            ],
            vec![
                sym("set!"),
                sym("item"),
                vec![
                    sym("call"),
                    "rt_intern_buf_ptr",
                    vec![sym("+"), sym("base_p"), sym("beg")],
                    vec![sym("-"), sym("j"), sym("beg")]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("sv"),
                        sym("val"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("has_esc"), 0],
                            vec![
                                sym("call"),
                                "rt_b_substring",
                                sym("src"),
                                vec![sym("fix-word"), vec![sym("shl"), sym("beg"), 3]],
                                vec![sym("fix-word"), vec![sym("shl"), sym("j"), 3]]
                            ],
                            vec![sym("call"), "rt_w1s_pl_unesc", sym("src"), sym("beg"), sym("j")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("term"), 34],
                    vec![sym("set!"), sym("item"), sym("sv")],
                    vec![sym("set!"), sym("item"), vec![sym("call"), "rt_b_string_to_symbol", sym("sv")]]
                ]
            ]
        ],
        vec![sym("set!"), sym("have_item"), 1]
    ]
}

/// Atom handler body of the parse-lisp scanner: scans the token to the next delimiter and classifies it as `t` / `nil` / `.` / integer / BigInt / f64 / symbol before marking have_item.
// local
fn xa_air_rt_w1s_rt_w1s_parse_lisp_core_atom_body() -> Val {
    vec![
        sym("let"),
        vec![
            vec![sym("beg"), sym("i64"), sym("idx")],
            vec![sym("j"), sym("i64"), vec![sym("+"), sym("idx"), 1]]
        ],
        vec![
            sym("while"),
            vec![sym("<"), sym("j"), sym("slen")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ch"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("base_p")], sym("j")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("delim_p")], sym("ch")]
                        ],
                        0
                    ],
                    vec![sym("break")]
                ],
                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
            ]
        ],
        vec![sym("set!"), sym("idx"), sym("j")],
        vec![
            sym("let*"),
            vec![
                vec![sym("alen"), sym("i64"), vec![sym("-"), sym("j"), sym("beg")]],
                vec![sym("ap"), sym("i64"), vec![sym("+"), sym("base_p"), sym("beg")]],
                vec![sym("c0"), sym("i64"), sym("c")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), sym("alen"), 1],
                    vec![sym("=="), vec![sym("or"), sym("c0"), 32], 116]
                ],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("item"), vec![sym("true")]],
                    vec![sym("set!"), sym("have_item"), 1]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), sym("have_item"), 0],
                    vec![sym("=="), sym("alen"), 3],
                    vec![sym("=="), vec![sym("or"), sym("c0"), 32], 110],
                    vec![
                        sym("=="),
                        vec![
                            sym("or"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ap")], 1]],
                            32
                        ],
                        105
                    ],
                    vec![
                        sym("=="),
                        vec![
                            sym("or"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ap")], 2]],
                            32
                        ],
                        108
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("item"), vec![None]],
                    vec![sym("set!"), sym("have_item"), 1]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), sym("have_item"), 0],
                    vec![sym("=="), sym("alen"), 1],
                    vec![sym("=="), sym("c0"), 46]
                ],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("item"), sym("sym_dot")],
                    vec![sym("set!"), sym("is_dot"), 1],
                    vec![sym("set!"), sym("have_item"), 1]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("have_item"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ni"), sym("i64"), 0],
                        vec![sym("neg"), sym("i64"), 0],
                        vec![sym("is_int"), sym("i64"), 1]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("c0"), 45],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("alen"), 1],
                            vec![sym("set!"), sym("is_int"), 0],
                            vec![sym("progn"), vec![sym("set!"), sym("neg"), 1], vec![sym("set!"), sym("ni"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("is_int"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("acc"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("ni"), sym("alen")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("d"),
                                            sym("i64"),
                                            vec![
                                                sym("-"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ap")], sym("ni")]
                                                ],
                                                48
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<"), sym("d"), 0], vec![sym(">"), sym("d"), 9]],
                                        vec![sym("progn"), vec![sym("set!"), sym("is_int"), 0], vec![sym("break")]]
                                    ],
                                    vec![sym("set!"), sym("acc"), vec![sym("+"), vec![sym("*"), sym("acc"), 10], sym("d")]],
                                    vec![sym("set!"), sym("ni"), vec![sym("+"), sym("ni"), 1]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("is_int"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), sym("alen"), 18],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("neg"), 0],
                                            vec![sym("set!"), sym("acc"), vec![sym("-"), 0, sym("acc")]]
                                        ],
                                        vec![sym("set!"), sym("item"), vec![sym("fix-word"), vec![sym("shl"), sym("acc"), 3]]],
                                        vec![sym("set!"), sym("have_item"), 1]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("sub"),
                                                sym("val"),
                                                vec![
                                                    sym("call"),
                                                    "rt_b_substring",
                                                    sym("src"),
                                                    vec![sym("fix-word"), vec![sym("shl"), sym("beg"), 3]],
                                                    vec![sym("fix-word"), vec![sym("shl"), sym("j"), 3]]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("item"), vec![sym("call"), "rt_b_string_to_number", sym("sub")]],
                                        vec![sym("set!"), sym("have_item"), 1]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("have_item"), 0],
                            vec![
                                sym("or"),
                                vec![sym("u<="), vec![sym("-"), sym("c0"), 48], 9],
                                vec![sym("=="), sym("c0"), 45],
                                vec![sym("=="), sym("c0"), 43],
                                vec![sym("=="), sym("c0"), 46]
                            ],
                            vec![sym("!="), vec![sym("call"), "rt_w1s_pl_is_fl", sym("ap"), sym("alen")], 0]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sub"),
                                    sym("val"),
                                    vec![
                                        sym("call"),
                                        "rt_b_substring",
                                        sym("src"),
                                        vec![sym("fix-word"), vec![sym("shl"), sym("beg"), 3]],
                                        vec![sym("fix-word"), vec![sym("shl"), sym("j"), 3]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("item"), vec![sym("call-rt"), "rt_b_f64", sym("sub")]],
                            vec![sym("set!"), sym("have_item"), 1]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("have_item"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("alen"), 512],
                                vec![sym("set!"), sym("item"), vec![sym("call"), "rt_intern_buf_ptr", sym("ap"), sym("alen")]],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("sub"),
                                            sym("val"),
                                            vec![
                                                sym("call"),
                                                "rt_b_substring",
                                                sym("src"),
                                                vec![sym("fix-word"), vec![sym("shl"), sym("beg"), 3]],
                                                vec![sym("fix-word"), vec![sym("shl"), sym("j"), 3]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("item"), vec![sym("call"), "rt_b_string_to_symbol", sym("sub")]]
                                ]
                            ],
                            vec![sym("set!"), sym("have_item"), 1]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Rebuilds the oversized `rt_w1s_parse_lisp_core` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original.
// local
fn xa_air_rt_w1s_rt_w1s_parse_lisp_core_form() -> Val {
    append(
        vec![
            sym("routine"),
            "rt_w1s_parse_lisp_core",
            vec![vec![sym("src"), sym("val")], vec![sym("as_val"), sym("i64")]],
            sym("->"),
            vec![sym("val")]
        ],
        xa_air_rt_w1s_rt_w1s_parse_lisp_core_piece_1(),
        xa_air_rt_w1s_rt_w1s_parse_lisp_core_piece_2()
    )
}

/// Part 1 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: call-free sbin major scanner + static-quoted driver and rt_w1s_gc_scan_obj_2gen.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_01() -> Val {
    cons(
        xa_air_rt_w1s_gc_wrap_major_fast(
            "rt_w1s_gc_scan_major_sbin_fast",
            xa_air_rt_w1s_gc_major_sbin_generic(),
            xa_air_rt_w1s_gc_major_sbin_pair()
        ),
        vec![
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
                    sym("let"),
                    vec![
                        vec![sym("scan"), sym("i64"), sym("scan_s")],
                        vec![sym("to_p"), sym("i64"), sym("to_p_in")],
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![sym("scan_i"), sym("i64"), 0],
                        vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 8]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("tab"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tab"), 0],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1s_gc_scan_major_loop",
                                    sym("scan"),
                                    sym("to_p"),
                                    sym("ns"),
                                    sym("nsz"),
                                    sym("os"),
                                    sym("osz")
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("len"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8]],
                                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), 16]]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![
                                        sym("and"),
                                        vec![sym("<"), sym("scan_i"), sym("len")],
                                        vec![
                                            sym("!="),
                                            vec![sym("and"), vec![sym("loadx"), sym("i64"), sym("ep"), sym("scan_i"), 8, 0], 1],
                                            0
                                        ]
                                    ],
                                    vec![sym("set!"), sym("scan_i"), vec![sym("+"), sym("scan_i"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("scan_i"), sym("len")],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1s_gc_scan_major_loop",
                                        sym("scan"),
                                        sym("to_p"),
                                        sym("ns"),
                                        sym("nsz"),
                                        sym("os"),
                                        sym("osz")
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("tp"), sym("i64")], vec![sym("pause"), sym("i64")]],
                            vec![
                                sym("call"),
                                "rt_w1s_gc_scan_major_sbin_fast",
                                sym("scan"),
                                sym("to_p"),
                                sym("ns"),
                                sym("nsz"),
                                sym("os"),
                                sym("osz")
                            ],
                            vec![sym("if"), vec![sym("=="), sym("pause"), 0], vec![sym("ret"), sym("tp")]],
                            vec![sym("store"), sym("i64"), sym("tmp"), 0, sym("tp")],
                            vec![
                                sym("set!"),
                                sym("scan"),
                                vec![
                                    sym("call"),
                                    "rt_w1s_gc_scan_obj_2gen",
                                    sym("pause"),
                                    sym("ns"),
                                    vec![sym("+"), sym("ns"), sym("nsz")],
                                    sym("os"),
                                    vec![sym("+"), sym("os"), sym("osz")],
                                    vec![sym("ptr->i64"), sym("tmp")],
                                    1
                                ]
                            ],
                            vec![sym("set!"), sym("to_p"), vec![sym("load"), sym("i64"), sym("tmp"), 0]]
                        ]
                    ],
                    vec![sym("ret"), sym("to_p")]
                ]
            ],
            vec![
                sym("routine"),
                "rt_w1s_gc_scan_obj_2gen",
                vec![
                    vec![sym("p"), sym("i64")],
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
                    sym("let*"),
                    vec![
                        vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]],
                        vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                        vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 8],
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-void"),
                                "rt_w1s_gc_scan_range_2gen",
                                vec![sym("+"), sym("p"), 8],
                                vec![sym("+"), sym("p"), 24],
                                sym("ns"),
                                sym("ne"),
                                sym("os"),
                                sym("oe"),
                                sym("to_slot"),
                                sym("is_maj")
                            ],
                            vec![sym("ret"), vec![sym("+"), sym("p"), 24]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("sub"), 24],
                                vec![sym("=="), sym("sub"), 40],
                                vec![sym("=="), sym("sub"), 64],
                                vec![sym("=="), sym("sub"), 120],
                                vec![sym("=="), sym("sub"), 152],
                                vec![sym("=="), sym("sub"), 176],
                                vec![sym("=="), sym("sub"), 200]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_w1s_gc_scan_range_2gen",
                                vec![sym("+"), sym("p"), 8],
                                vec![sym("+"), sym("p"), 16],
                                sym("ns"),
                                sym("ne"),
                                sym("os"),
                                sym("oe"),
                                sym("to_slot"),
                                sym("is_maj")
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 32],
                                vec![
                                    sym("call-void"),
                                    "rt_w1s_gc_scan_range_2gen",
                                    vec![sym("+"), sym("p"), 32],
                                    vec![sym("+"), sym("p"), sym("totb")],
                                    sym("ns"),
                                    sym("ne"),
                                    sym("os"),
                                    sym("oe"),
                                    sym("to_slot"),
                                    sym("is_maj")
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 104],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("n"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 8]], 0]
                                            ]
                                        ],
                                        vec![
                                            sym("call-void"),
                                            "rt_w1s_gc_scan_range_2gen",
                                            vec![sym("+"), sym("p"), 16],
                                            vec![sym("+"), sym("p"), vec![sym("+"), 16, vec![sym("*"), sym("n"), 8]]],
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
                                        vec![sym("=="), sym("sub"), 168],
                                        vec![
                                            sym("call-void"),
                                            "rt_w1s_gc_scan_range_2gen",
                                            vec![sym("+"), sym("p"), 16],
                                            vec![sym("+"), sym("p"), 24],
                                            sym("ns"),
                                            sym("ne"),
                                            sym("os"),
                                            sym("oe"),
                                            sym("to_slot"),
                                            sym("is_maj")
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("sub"), 232],
                                            vec![
                                                sym("call-void"),
                                                "rt_w1s_gc_scan_range_2gen",
                                                vec![sym("+"), sym("p"), 16],
                                                vec![sym("+"), sym("p"), sym("totb")],
                                                sym("ns"),
                                                sym("ne"),
                                                sym("os"),
                                                sym("oe"),
                                                sym("to_slot"),
                                                sym("is_maj")
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("+"), sym("p"), sym("totb")]]
                ]
            ]
        ]
    )
}

/// Part 2a of the xa-air-rt-w1s-gc-arena-routines-b bundle: static-quoted rt_w1s_gc_copy_nursery and rt_w1s_gc_scan_range_minor (>= 128 cells).
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_02a() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_gc_copy_nursery",
            vec![vec![sym("obj"), sym("i64")], vec![sym("tg"), sym("i64")], vec![sym("to_slot"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("obj")]],
                    vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0],
                    vec![sym("ret"), vec![sym("or"), vec![sym("-"), sym("hdr"), 1], sym("tg")]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                        vec![
                            sym("dst"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0]
                        ],
                        vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("to_slot")],
                        0,
                        vec![sym("+"), sym("dst"), sym("totb")]
                    ],
                    vec![sym("store"), sym("i64"), sym("dp"), 0, sym("hdr")],
                    vec![
                        sym("if"),
                        vec![sym("u>="), sym("totb"), 56],
                        vec![
                            sym("let"),
                            vec![vec![sym("off"), sym("i64"), vec![sym("-"), sym("totb"), 32]]],
                            vec![
                                sym("while"),
                                vec![sym(">"), sym("off"), 8],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dp"),
                                    sym("off"),
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), sym("off")]
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dp"),
                                    vec![sym("+"), sym("off"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), vec![sym("+"), sym("off"), 16]]
                                ],
                                vec![sym("set!"), sym("off"), vec![sym("-"), sym("off"), 32]]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("dp"),
                                8,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("dp"),
                                24,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 24]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("totb"), 24],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("dp"),
                                8,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("totb"), 32],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), sym("dp"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dp"),
                                        16,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 16]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("totb"), 40],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("vstore"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            sym("dp"),
                                            8,
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                        ],
                                        vec![
                                            sym("vstore"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            sym("dp"),
                                            24,
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 24]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("totb"), 48],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("vstore"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                8,
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                            ],
                                            vec![
                                                sym("vstore"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                24,
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 24]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("dp"), 40, vec![sym("load"), sym("i64"), sym("op"), 40]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("totb"), 16],
                                            vec![sym("store"), sym("i64"), sym("dp"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("op"), 0, vec![sym("or"), sym("dst"), 1]],
                    vec![sym("ret"), vec![sym("or"), sym("dst"), sym("tg")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_gc_scan_range_minor",
            vec![
                vec![sym("s_i"), sym("i64")],
                vec![sym("e_i"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("nsz"), sym("i64")],
                vec![sym("to_slot"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("i64"), sym("s_i")],
                    vec![sym("tagged_span"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("nsz"), 7], -8]],
                    vec![
                        sym("to_p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("cur"), sym("e_i")],
                    vec![
                        sym("let"),
                        vec![vec![sym("ov"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                        vec![
                            sym("if"),
                            vec![sym("u<"), vec![sym("-"), sym("ov"), sym("ns")], sym("tagged_span")],
                            vec![
                                sym("let"),
                                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("ov"), 7]]],
                                vec![
                                    sym("if"),
                                    vec![sym("u<"), vec![sym("-"), sym("tg"), 1], 6],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("and"), sym("ov"), -8]]],
                                            vec![sym("chdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 0]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("chdr"), 6152],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), sym("chdr"), 1], 0],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("cur")],
                                                    0,
                                                    vec![sym("or"), vec![sym("-"), sym("chdr"), 1], sym("tg")]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), sym("to_p"), 0, sym("chdr")],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("ctot"), sym("i64"), vec![sym("shr"), sym("chdr"), 8]]],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("u>="), sym("ctot"), 56],
                                                            vec![
                                                                sym("let"),
                                                                vec![vec![sym("off"), sym("i64"), vec![sym("-"), sym("ctot"), 32]]],
                                                                vec![
                                                                    sym("while"),
                                                                    vec![sym(">"), sym("off"), 8],
                                                                    vec![
                                                                        sym("vstore"),
                                                                        vec![sym("vec"), sym("i8"), 16],
                                                                        sym("to_p"),
                                                                        sym("off"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), sym("off")]
                                                                    ],
                                                                    vec![
                                                                        sym("vstore"),
                                                                        vec![sym("vec"), sym("i8"), 16],
                                                                        sym("to_p"),
                                                                        vec![sym("+"), sym("off"), 16],
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), vec![sym("+"), sym("off"), 16]]
                                                                    ],
                                                                    vec![sym("set!"), sym("off"), vec![sym("-"), sym("off"), 32]]
                                                                ],
                                                                vec![
                                                                    sym("vstore"),
                                                                    vec![sym("vec"), sym("i8"), 16],
                                                                    sym("to_p"),
                                                                    8,
                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                                ],
                                                                vec![
                                                                    sym("vstore"),
                                                                    vec![sym("vec"), sym("i8"), 16],
                                                                    sym("to_p"),
                                                                    24,
                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 24]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), sym("ctot"), 24],
                                                                vec![
                                                                    sym("vstore"),
                                                                    vec![sym("vec"), sym("i8"), 16],
                                                                    sym("to_p"),
                                                                    8,
                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("=="), sym("ctot"), 32],
                                                                    vec![
                                                                        sym("progn"),
                                                                        vec![sym("store"), sym("i64"), sym("to_p"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]],
                                                                        vec![
                                                                            sym("vstore"),
                                                                            vec![sym("vec"), sym("i8"), 16],
                                                                            sym("to_p"),
                                                                            16,
                                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 16]
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("=="), sym("ctot"), 40],
                                                                        vec![
                                                                            sym("progn"),
                                                                            vec![
                                                                                sym("vstore"),
                                                                                vec![sym("vec"), sym("i8"), 16],
                                                                                sym("to_p"),
                                                                                8,
                                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                                            ],
                                                                            vec![
                                                                                sym("vstore"),
                                                                                vec![sym("vec"), sym("i8"), 16],
                                                                                sym("to_p"),
                                                                                24,
                                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 24]
                                                                            ]
                                                                        ],
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![sym("=="), sym("ctot"), 48],
                                                                            vec![
                                                                                sym("progn"),
                                                                                vec![
                                                                                    sym("vstore"),
                                                                                    vec![sym("vec"), sym("i8"), 16],
                                                                                    sym("to_p"),
                                                                                    8,
                                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                                                ],
                                                                                vec![
                                                                                    sym("vstore"),
                                                                                    vec![sym("vec"), sym("i8"), 16],
                                                                                    sym("to_p"),
                                                                                    24,
                                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 24]
                                                                                ],
                                                                                vec![sym("store"), sym("i64"), sym("to_p"), 40, vec![sym("load"), sym("i64"), sym("op"), 40]]
                                                                            ],
                                                                            vec![
                                                                                sym("if"),
                                                                                vec![sym("=="), sym("ctot"), 16],
                                                                                vec![sym("store"), sym("i64"), sym("to_p"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![sym("store"), sym("i64"), sym("op"), 0, vec![sym("or"), vec![sym("ptr->i64"), sym("to_p")], 1]],
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), sym("cur")],
                                                            0,
                                                            vec![sym("or"), vec![sym("ptr->i64"), sym("to_p")], sym("tg")]
                                                        ],
                                                        vec![sym("set!"), sym("to_p"), vec![sym("ptr+"), sym("to_p"), sym("ctot")]]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("np"), sym("i64"), vec![sym("ptr->i64"), sym("to_p")]]],
                                                vec![sym("store"), sym("i64"), sym("to_p"), 0, 6152],
                                                vec![
                                                    sym("vstore"),
                                                    vec![sym("vec"), sym("i8"), 16],
                                                    sym("to_p"),
                                                    8,
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                ],
                                                vec![sym("store"), sym("i64"), sym("op"), 0, vec![sym("or"), sym("np"), 1]],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("cur")],
                                                    0,
                                                    vec![sym("or"), sym("np"), sym("tg")]
                                                ],
                                                vec![sym("set!"), sym("to_p"), vec![sym("ptr+"), sym("to_p"), 24]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 8]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("to_slot")],
                    0,
                    vec![sym("ptr->i64"), sym("to_p")]
                ]
            ]
        ]
    ]
}

/// Part 2b of the xa-air-rt-w1s-gc-arena-routines-b bundle: static-quoted leaf frame-chain and remset minor scanners (>= 128 cells).
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_02b() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_gc_scan_frames_minor",
            vec![
                vec![sym("start_fp"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("nsz"), sym("i64")],
                vec![sym("to_slot"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur_fp"), sym("i64"), sym("start_fp")],
                    vec![sym("tagged_span"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("nsz"), 7], -8]],
                    vec![
                        sym("to_p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("cur_fp"), 0],
                        vec![sym("=="), vec![sym("and"), sym("cur_fp"), 7], 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("nslots"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur_fp"), 8]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("nslots"), 0], vec![sym("<"), sym("nslots"), 65536]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("cur"),
                                        sym("i64"),
                                        vec![sym("-"), sym("cur_fp"), vec![sym("shl"), vec![sym("+"), sym("nslots"), 1], 3]]
                                    ],
                                    vec![sym("e_i"), sym("i64"), vec![sym("-"), sym("cur_fp"), 8]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("u<"), sym("cur"), sym("e_i")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("ov"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("u<"), vec![sym("-"), sym("ov"), sym("ns")], sym("tagged_span")],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("ov"), 7]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("u<"), vec![sym("-"), sym("tg"), 1], 6],
                                                    vec![
                                                        sym("let*"),
                                                        vec![
                                                            vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("and"), sym("ov"), -8]]],
                                                            vec![sym("chdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 0]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("!="), sym("chdr"), 6152],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("!="), vec![sym("and"), sym("chdr"), 1], 0],
                                                                vec![
                                                                    sym("store"),
                                                                    sym("i64"),
                                                                    vec![sym("i64->ptr"), sym("cur")],
                                                                    0,
                                                                    vec![sym("or"), vec![sym("-"), sym("chdr"), 1], sym("tg")]
                                                                ],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![sym("store"), sym("i64"), sym("to_p"), 0, sym("chdr")],
                                                                    vec![
                                                                        sym("let"),
                                                                        vec![vec![sym("ctot"), sym("i64"), vec![sym("shr"), sym("chdr"), 8]]],
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![sym("u>="), sym("ctot"), 56],
                                                                            vec![
                                                                                sym("let"),
                                                                                vec![vec![sym("off"), sym("i64"), vec![sym("-"), sym("ctot"), 32]]],
                                                                                vec![
                                                                                    sym("while"),
                                                                                    vec![sym(">"), sym("off"), 8],
                                                                                    vec![
                                                                                        sym("vstore"),
                                                                                        vec![sym("vec"), sym("i8"), 16],
                                                                                        sym("to_p"),
                                                                                        sym("off"),
                                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), sym("off")]
                                                                                    ],
                                                                                    vec![
                                                                                        sym("vstore"),
                                                                                        vec![sym("vec"), sym("i8"), 16],
                                                                                        sym("to_p"),
                                                                                        vec![sym("+"), sym("off"), 16],
                                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), vec![sym("+"), sym("off"), 16]]
                                                                                    ],
                                                                                    vec![sym("set!"), sym("off"), vec![sym("-"), sym("off"), 32]]
                                                                                ],
                                                                                vec![
                                                                                    sym("vstore"),
                                                                                    vec![sym("vec"), sym("i8"), 16],
                                                                                    sym("to_p"),
                                                                                    8,
                                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                                                ],
                                                                                vec![
                                                                                    sym("vstore"),
                                                                                    vec![sym("vec"), sym("i8"), 16],
                                                                                    sym("to_p"),
                                                                                    24,
                                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 24]
                                                                                ]
                                                                            ],
                                                                            vec![
                                                                                sym("if"),
                                                                                vec![sym("=="), sym("ctot"), 24],
                                                                                vec![
                                                                                    sym("vstore"),
                                                                                    vec![sym("vec"), sym("i8"), 16],
                                                                                    sym("to_p"),
                                                                                    8,
                                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                                                ],
                                                                                vec![
                                                                                    sym("if"),
                                                                                    vec![sym("=="), sym("ctot"), 32],
                                                                                    vec![
                                                                                        sym("progn"),
                                                                                        vec![sym("store"), sym("i64"), sym("to_p"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]],
                                                                                        vec![
                                                                                            sym("vstore"),
                                                                                            vec![sym("vec"), sym("i8"), 16],
                                                                                            sym("to_p"),
                                                                                            16,
                                                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 16]
                                                                                        ]
                                                                                    ],
                                                                                    vec![
                                                                                        sym("if"),
                                                                                        vec![sym("=="), sym("ctot"), 40],
                                                                                        vec![
                                                                                            sym("progn"),
                                                                                            vec![
                                                                                                sym("vstore"),
                                                                                                vec![sym("vec"), sym("i8"), 16],
                                                                                                sym("to_p"),
                                                                                                8,
                                                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                                                            ],
                                                                                            vec![
                                                                                                sym("vstore"),
                                                                                                vec![sym("vec"), sym("i8"), 16],
                                                                                                sym("to_p"),
                                                                                                24,
                                                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 24]
                                                                                            ]
                                                                                        ],
                                                                                        vec![
                                                                                            sym("if"),
                                                                                            vec![sym("=="), sym("ctot"), 48],
                                                                                            vec![
                                                                                                sym("progn"),
                                                                                                vec![
                                                                                                    sym("vstore"),
                                                                                                    vec![sym("vec"), sym("i8"), 16],
                                                                                                    sym("to_p"),
                                                                                                    8,
                                                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                                                                ],
                                                                                                vec![
                                                                                                    sym("vstore"),
                                                                                                    vec![sym("vec"), sym("i8"), 16],
                                                                                                    sym("to_p"),
                                                                                                    24,
                                                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 24]
                                                                                                ],
                                                                                                vec![sym("store"), sym("i64"), sym("to_p"), 40, vec![sym("load"), sym("i64"), sym("op"), 40]]
                                                                                            ],
                                                                                            vec![
                                                                                                sym("if"),
                                                                                                vec![sym("=="), sym("ctot"), 16],
                                                                                                vec![sym("store"), sym("i64"), sym("to_p"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]]
                                                                                            ]
                                                                                        ]
                                                                                    ]
                                                                                ]
                                                                            ]
                                                                        ],
                                                                        vec![sym("store"), sym("i64"), sym("op"), 0, vec![sym("or"), vec![sym("ptr->i64"), sym("to_p")], 1]],
                                                                        vec![
                                                                            sym("store"),
                                                                            sym("i64"),
                                                                            vec![sym("i64->ptr"), sym("cur")],
                                                                            0,
                                                                            vec![sym("or"), vec![sym("ptr->i64"), sym("to_p")], sym("tg")]
                                                                        ],
                                                                        vec![sym("set!"), sym("to_p"), vec![sym("ptr+"), sym("to_p"), sym("ctot")]]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("let"),
                                                                vec![vec![sym("np"), sym("i64"), vec![sym("ptr->i64"), sym("to_p")]]],
                                                                vec![sym("store"), sym("i64"), sym("to_p"), 0, 6152],
                                                                vec![
                                                                    sym("vstore"),
                                                                    vec![sym("vec"), sym("i8"), 16],
                                                                    sym("to_p"),
                                                                    8,
                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                                ],
                                                                vec![sym("store"), sym("i64"), sym("op"), 0, vec![sym("or"), sym("np"), 1]],
                                                                vec![
                                                                    sym("store"),
                                                                    sym("i64"),
                                                                    vec![sym("i64->ptr"), sym("cur")],
                                                                    0,
                                                                    vec![sym("or"), sym("np"), sym("tg")]
                                                                ],
                                                                vec![sym("set!"), sym("to_p"), vec![sym("ptr+"), sym("to_p"), 24]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 8]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("cur_fp"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_fp")], 0]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("to_slot")],
                    0,
                    vec![sym("ptr->i64"), sym("to_p")]
                ]
            ]
        ]
    ]
}

/// Part 2 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 4 leaf minor-GC root/remset/copy scanners.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_02() -> Val {
    append(
        xa_air_rt_w1s_gc_arena_routines_b_part_02a(),
        append(
            xa_air_rt_w1s_gc_arena_routines_b_part_02b(),
            vec![xa_air_rt_w1s_gc_scan_remset_minor_form()]
        )
    )
}

/// Part 3 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: oversized `rt_w1s_gc_scan_minor_loop` factored via xa-air-rt-w1s-rt-w1s-gc-scan-minor-loop-form.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_03() -> Val {
    vec![xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_form()]
}

/// Part 4 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_gc_scan_obj_minor",
            vec![
                vec![sym("p"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("nsz"), sym("i64")],
                vec![sym("to_slot"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                    vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 0]],
                    vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                    vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sub"), 8],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ov0"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 8]],
                            vec![sym("tg0"), sym("i64"), vec![sym("and"), sym("ov0"), 7]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("tg0"), 0], vec![sym("!="), sym("ov0"), 7]],
                            vec![
                                sym("let"),
                                vec![vec![sym("obj0"), sym("i64"), vec![sym("-"), sym("ov0"), sym("tg0")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("u<"), vec![sym("-"), sym("obj0"), sym("ns")], sym("nsz")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("pp"),
                                        8,
                                        vec![sym("call"), "rt_w1s_gc_copy_nursery", sym("obj0"), sym("tg0"), sym("to_slot")]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("ov1"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 16]],
                                vec![sym("tg1"), sym("i64"), vec![sym("and"), sym("ov1"), 7]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("tg1"), 0], vec![sym("!="), sym("ov1"), 7]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("obj1"), sym("i64"), vec![sym("-"), sym("ov1"), sym("tg1")]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), vec![sym("-"), sym("obj1"), sym("ns")], sym("nsz")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("pp"),
                                            16,
                                            vec![sym("call"), "rt_w1s_gc_copy_nursery", sym("obj1"), sym("tg1"), sym("to_slot")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("+"), sym("p"), 24]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("sub"), 24],
                            vec![sym("=="), sym("sub"), 40],
                            vec![sym("=="), sym("sub"), 64],
                            vec![sym("=="), sym("sub"), 120],
                            vec![sym("=="), sym("sub"), 152],
                            vec![sym("=="), sym("sub"), 176],
                            vec![sym("=="), sym("sub"), 200]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("ov"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 8]],
                                vec![sym("tg"), sym("i64"), vec![sym("and"), sym("ov"), 7]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("tg"), 0], vec![sym("!="), sym("ov"), 7]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("obj"), sym("i64"), vec![sym("-"), sym("ov"), sym("tg")]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), vec![sym("-"), sym("obj"), sym("ns")], sym("nsz")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("pp"),
                                            8,
                                            vec![sym("call"), "rt_w1s_gc_copy_nursery", sym("obj"), sym("tg"), sym("to_slot")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 32],
                            vec![
                                sym("call-void"),
                                "rt_w1s_gc_scan_range_minor",
                                vec![sym("+"), sym("p"), 32],
                                vec![sym("+"), sym("p"), sym("totb")],
                                sym("ns"),
                                sym("nsz"),
                                sym("to_slot")
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 104],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 8]]],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1s_gc_scan_range_minor",
                                        vec![sym("+"), sym("p"), 16],
                                        vec![sym("+"), sym("p"), vec![sym("+"), 16, vec![sym("*"), sym("n"), 8]]],
                                        sym("ns"),
                                        sym("nsz"),
                                        sym("to_slot")
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 168],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("ov"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 16]],
                                            vec![sym("tg"), sym("i64"), vec![sym("and"), sym("ov"), 7]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym("!="), sym("tg"), 0], vec![sym("!="), sym("ov"), 7]],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("obj"), sym("i64"), vec![sym("-"), sym("ov"), sym("tg")]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("u<"), vec![sym("-"), sym("obj"), sym("ns")], sym("nsz")],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        sym("pp"),
                                                        16,
                                                        vec![sym("call"), "rt_w1s_gc_copy_nursery", sym("obj"), sym("tg"), sym("to_slot")]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sub"), 232],
                                        vec![
                                            sym("call-void"),
                                            "rt_w1s_gc_scan_range_minor",
                                            vec![sym("+"), sym("p"), 16],
                                            vec![sym("+"), sym("p"), sym("totb")],
                                            sym("ns"),
                                            sym("nsz"),
                                            sym("to_slot")
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("+"), sym("p"), sym("totb")]]
            ]
        ]
    ]
}

/// Part 5 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_05() -> Val {
    vec![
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
                sym("call-void"),
                "rt_w1s_gc_scan_frames_minor",
                vec![sym("fp-get")],
                sym("ns"),
                sym("nsz"),
                sym("to_slot")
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
                        "rt_w1s_gc_scan_frames_minor",
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("seg")], 8],
                        sym("ns"),
                        sym("nsz"),
                        sym("to_slot")
                    ],
                    vec![sym("set!"), sym("seg"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("seg")], 0]]
                ]
            ],
            vec![
                sym("call-void"),
                "rt_w1s_gc_scan_range_minor",
                vec![sym("+"), sym("tc"), 232],
                vec![sym("+"), sym("tc"), 264],
                sym("ns"),
                sym("nsz"),
                sym("to_slot")
            ],
            vec![
                sym("call-void"),
                "rt_w1s_gc_scan_range_minor",
                vec![sym("+"), sym("tc"), 65480],
                vec![sym("+"), sym("tc"), 65488],
                sym("ns"),
                sym("nsz"),
                sym("to_slot")
            ],
            vec![
                sym("call-void"),
                "rt_w1s_gc_scan_range_minor",
                vec![sym("+"), sym("tc"), 69744],
                vec![sym("+"), sym("tc"), 69800],
                sym("ns"),
                sym("nsz"),
                sym("to_slot")
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("jrs"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]], 0]
                    ],
                    vec![
                        sym("jre"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]], 0]
                    ],
                    vec![
                        sym("jrs2"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]], 0]
                    ],
                    vec![
                        sym("jre2"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("jrs"), 0], vec![sym("u<"), sym("jrs"), sym("jre")]],
                    vec![
                        sym("call-void"),
                        "rt_w1s_gc_scan_range_minor",
                        sym("jrs"),
                        sym("jre"),
                        sym("ns"),
                        sym("nsz"),
                        sym("to_slot")
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("jrs2"), 0], vec![sym("u<"), sym("jrs2"), sym("jre2")]],
                    vec![
                        sym("call-void"),
                        "rt_w1s_gc_scan_range_minor",
                        sym("jrs2"),
                        sym("jre2"),
                        sym("ns"),
                        sym("nsz"),
                        sym("to_slot")
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("jnode"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("jnode"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("cs"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("jnode"), 33554408]], 0]
                                ],
                                vec![
                                    sym("ce"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("jnode"), 33554416]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("u<"), sym("cs"), sym("ce")],
                                    vec![sym("!="), sym("cs"), sym("jrs")],
                                    vec![sym("!="), sym("cs"), sym("jrs2")]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1s_gc_scan_range_minor",
                                    sym("cs"),
                                    sym("ce"),
                                    sym("ns"),
                                    sym("nsz"),
                                    sym("to_slot")
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("jnode"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("jnode"), 33554424]], 0]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("eargc"), sym("i64"), vec![sym("tc-load"), sym("extra-argc")]]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("eargc"), 0],
                    vec![
                        sym("call-void"),
                        "rt_w1s_gc_scan_range_minor",
                        vec![sym("+"), sym("tc"), 512],
                        vec![sym("+"), sym("tc"), vec![sym("+"), 512, vec![sym("*"), sym("eargc"), 8]]],
                        sym("ns"),
                        sym("nsz"),
                        sym("to_slot")
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 0],
                vec![
                    sym("progn"),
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
                                "rt_w1s_gc_scan_range_minor",
                                sym("sr_s"),
                                sym("sr_e"),
                                sym("ns"),
                                sym("nsz"),
                                sym("to_slot")
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("mg_s"), sym("mg_e")],
                            vec![
                                sym("call-void"),
                                "rt_w1s_gc_scan_range_minor",
                                sym("mg_s"),
                                sym("mg_e"),
                                sym("ns"),
                                sym("nsz"),
                                sym("to_slot")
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
                                    "rt_w1s_gc_scan_range_minor",
                                    sym("cg_s"),
                                    sym("cg_e"),
                                    sym("ns"),
                                    sym("nsz"),
                                    sym("to_slot")
                                ]
                            ]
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
                                            sym("hslot"),
                                            sym("i64"),
                                            vec![sym("+"), vec![sym("+"), sym("tc"), 72704], vec![sym("shl"), sym("hi"), 4]]
                                        ]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1s_gc_scan_range_minor",
                                        sym("hslot"),
                                        vec![sym("+"), sym("hslot"), 8],
                                        sym("ns"),
                                        sym("nsz"),
                                        sym("to_slot")
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("hi"), vec![sym("+"), sym("hi"), 1]]
                        ]
                    ]
                ]
            ],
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
                            sym("set!"),
                            sym("ri"),
                            vec![
                                sym("call"),
                                "rt_w1s_gc_scan_remset_minor",
                                sym("rbuf"),
                                sym("ri"),
                                sym("rcnt"),
                                sym("ns"),
                                sym("nsz"),
                                sym("to_slot")
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("ri"), sym("rcnt")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("wob"),
                                        sym("i64"),
                                        vec![
                                            sym("-"),
                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("rbuf")], sym("ri"), 8, 0],
                                            1
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wob")], 0], 1],
                                        0
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("_wnx"),
                                                sym("i64"),
                                                vec![sym("call"), "rt_w1s_gc_scan_obj_minor", sym("wob"), sym("ns"), sym("nsz"), sym("to_slot")]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("_wnx"), 0]
                                    ]
                                ],
                                vec![sym("set!"), sym("ri"), vec![sym("+"), sym("ri"), 1]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 6 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_06() -> Val {
    vec![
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
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("weak-sym-head")], 0],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                0
                            ],
                            0
                        ],
                        vec![
                            sym("=="),
                            vec![
                                sym("and"),
                                vec![sym("tc-load"), sym("weak-sym-dirty")],
                                vec![sym("select"), vec![sym("!="), sym("is_maj"), 0], 3, 1]
                            ],
                            0
                        ]
                    ],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("tailcall"),
                "rt_w1s_gc_sweep_syms_slow",
                sym("tc"),
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("is_maj")
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_gc_sweep_syms_slow",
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
                vec![
                    vec![sym("prev_addr"), sym("i64"), vec![sym("+"), sym("tc"), 104]],
                    vec![sym("cur"), sym("i64"), vec![sym("tc-load"), sym("weak-sym-head")]],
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
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("nxt"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 24]], 0]
                            ]
                        ],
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
                                        vec![vec![sym("moved"), sym("i64"), vec![sym("-"), sym("hdr"), 1]]],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev_addr")], 0, sym("moved")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("moved"), 24]],
                                            0,
                                            sym("nxt")
                                        ],
                                        vec![sym("set!"), sym("prev_addr"), vec![sym("+"), sym("moved"), 24]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev_addr")], 0, sym("nxt")],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("wsp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_weak_swept"]]]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("wsp"),
                                                0,
                                                vec![sym("+"), vec![sym("load"), sym("i64"), sym("wsp"), 0], 1]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("prev_addr"), vec![sym("+"), sym("cur"), 24]]
                        ],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                            0
                        ],
                        0
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("dirty"), sym("i64"), vec![sym("tc-load"), sym("weak-sym-dirty")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("dirty"), 1], 0],
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("is_maj"), 0],
                                    vec![sym("!="), vec![sym("and"), sym("dirty"), 2], 0]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("bkts"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                                    ],
                                    vec![
                                        sym("bend"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym("!="), sym("is_maj"), 0], vec![sym("+"), sym("bkts"), 131072], sym("bkts")]
                                    ],
                                    vec![sym("bp"), sym("i64"), sym("bkts")],
                                    vec![
                                        sym("any_surv"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_w2p_sym_sweep_table",
                                            sym("ns"),
                                            sym("nsz"),
                                            sym("os"),
                                            sym("osz"),
                                            sym("is_maj")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("u<"), sym("bp"), sym("bend")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("scur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp")], 0]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("scur"), 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("pa"), sym("i64"), sym("bp")]],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("!="), sym("scur"), 0],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("snxt"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("scur"), 24]], 0]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("or"),
                                                                vec![sym("u<"), vec![sym("-"), sym("scur"), sym("ns")], sym("nsz")],
                                                                vec![sym("u<"), vec![sym("-"), sym("scur"), sym("os")], sym("osz")]
                                                            ],
                                                            vec![
                                                                sym("let"),
                                                                vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scur")], 0]]],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0],
                                                                    vec![
                                                                        sym("let"),
                                                                        vec![vec![sym("moved"), sym("i64"), vec![sym("-"), sym("hdr"), 1]]],
                                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pa")], 0, sym("moved")],
                                                                        vec![
                                                                            sym("store"),
                                                                            sym("i64"),
                                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("moved"), 24]],
                                                                            0,
                                                                            sym("snxt")
                                                                        ],
                                                                        vec![sym("set!"), sym("pa"), vec![sym("+"), sym("moved"), 24]],
                                                                        vec![sym("set!"), sym("any_surv"), 1]
                                                                    ],
                                                                    vec![
                                                                        sym("progn"),
                                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pa")], 0, sym("snxt")],
                                                                        vec![
                                                                            sym("let"),
                                                                            vec![vec![sym("wsp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_weak_swept"]]]],
                                                                            vec![
                                                                                sym("store"),
                                                                                sym("i64"),
                                                                                sym("wsp"),
                                                                                0,
                                                                                vec![sym("+"), vec![sym("load"), sym("i64"), sym("wsp"), 0], 1]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![sym("set!"), sym("pa"), vec![sym("+"), sym("scur"), 24]]
                                                        ],
                                                        vec![sym("set!"), sym("scur"), sym("snxt")]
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
            ]
        ],
        vec![
            sym("routine"),
            "rt_gc_scan_obj",
            vec![
                vec![sym("p"), sym("i64")],
                vec![sym("from_s"), sym("i64")],
                vec![sym("from_e"), sym("i64")],
                vec![sym("to_ptr_slot"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w1s_gc_scan_obj_2gen",
                sym("p"),
                sym("from_s"),
                sym("from_e"),
                0,
                0,
                sym("to_ptr_slot"),
                0
            ]
        ]
    ]
}

/// Part 7 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_07() -> Val {
    vec![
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
                sym("let"),
                vec![vec![sym("cur_fp"), sym("i64"), vec![sym("fp-get")]]],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("cur_fp"), 0],
                        vec![sym("=="), vec![sym("and"), sym("cur_fp"), 7], 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("nslots"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur_fp"), 8]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("nslots"), 0], vec![sym("<"), sym("nslots"), 65536]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("s_beg"),
                                        sym("i64"),
                                        vec![sym("-"), sym("cur_fp"), vec![sym("*"), vec![sym("+"), sym("nslots"), 1], 8]]
                                    ],
                                    vec![sym("s_end"), sym("i64"), vec![sym("-"), sym("cur_fp"), 8]]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1s_gc_scan_range_2gen",
                                    sym("s_beg"),
                                    sym("s_end"),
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
                        sym("set!"),
                        sym("cur_fp"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_fp")], 0]
                    ]
                ]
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
                        sym("let"),
                        vec![vec![sym("sfp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("seg")], 8]]],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("sfp"), 0],
                                vec![sym("=="), vec![sym("and"), sym("sfp"), 7], 0]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("nslots"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("sfp"), 8]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">"), sym("nslots"), 0], vec![sym("<"), sym("nslots"), 65536]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("s_beg"),
                                                sym("i64"),
                                                vec![sym("-"), sym("sfp"), vec![sym("*"), vec![sym("+"), sym("nslots"), 1], 8]]
                                            ],
                                            vec![sym("s_end"), sym("i64"), vec![sym("-"), sym("sfp"), 8]]
                                        ],
                                        vec![
                                            sym("call-void"),
                                            "rt_w1s_gc_scan_range_2gen",
                                            sym("s_beg"),
                                            sym("s_end"),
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
                            vec![sym("set!"), sym("sfp"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sfp")], 0]]
                        ]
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
                vec![
                    vec![
                        sym("jrs"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]], 0]
                    ],
                    vec![
                        sym("jre"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]], 0]
                    ],
                    vec![
                        sym("jrs2"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]], 0]
                    ],
                    vec![
                        sym("jre2"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("jrs"), 0], vec![sym("u<"), sym("jrs"), sym("jre")]],
                    vec![
                        sym("call-void"),
                        "rt_w1s_gc_scan_range_2gen",
                        sym("jrs"),
                        sym("jre"),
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
                    vec![sym("and"), vec![sym("!="), sym("jrs2"), 0], vec![sym("u<"), sym("jrs2"), sym("jre2")]],
                    vec![
                        sym("call-void"),
                        "rt_w1s_gc_scan_range_2gen",
                        sym("jrs2"),
                        sym("jre2"),
                        sym("ns"),
                        sym("ne"),
                        sym("os"),
                        sym("oe"),
                        sym("to_slot"),
                        sym("is_maj")
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("jnode"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("jnode"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("cs"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("jnode"), 33554408]], 0]
                                ],
                                vec![
                                    sym("ce"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("jnode"), 33554416]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("u<"), sym("cs"), sym("ce")],
                                    vec![sym("!="), sym("cs"), sym("jrs")],
                                    vec![sym("!="), sym("cs"), sym("jrs2")]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1s_gc_scan_range_2gen",
                                    sym("cs"),
                                    sym("ce"),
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
                            sym("set!"),
                            sym("jnode"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("jnode"), 33554424]], 0]
                        ]
                    ]
                ]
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
                        vec![sym("+"), sym("tc"), vec![sym("+"), 512, vec![sym("*"), sym("eargc"), 8]]],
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
                vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 0],
                vec![
                    sym("progn"),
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
                                        sym("slot_addr"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("rbuf")], sym("ri"), 8, 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("slot_addr"), 1], 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("wob"), sym("i64"), vec![sym("-"), sym("slot_addr"), 1]]],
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
                                                        sym("_wnx"),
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
                                                vec![sym("set!"), sym("_wnx"), 0]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("ov"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot_addr")], 0]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym("!="), vec![sym("and"), sym("ov"), 7], 0], vec![sym("!="), sym("ov"), 7]],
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
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot_addr")], 0, sym("nv")]
                                                ]
                                            ]
                                        ]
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
                                            sym("hslot"),
                                            sym("i64"),
                                            vec![sym("+"), vec![sym("+"), sym("tc"), 72704], vec![sym("shl"), sym("hi"), 4]]
                                        ]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1s_gc_scan_range_2gen",
                                        sym("hslot"),
                                        vec![sym("+"), sym("hslot"), 8],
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
        ]
    ]
}

/// Part 8 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: oversized `rt_gc_run` factored via xa-air-rt-w1s-rt-gc-run-form.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_08() -> Val {
    vec![xa_air_rt_w1s_rt_gc_run_form()]
}

/// Part 9 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 6 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_09() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_req_room",
            vec![vec![sym("req"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("req"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![vec![sym("r4"), sym("i64"), vec![sym("shl"), sym("req"), 2]]],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 320]],
                            0
                        ],
                        2
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cap"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    sym("req"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 336]],
                                        0
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("if"), vec![sym("u<"), sym("cap"), sym("r4")], sym("cap"), sym("r4")]]
                    ]
                ],
                vec![sym("ret"), sym("r4")]
            ]
        ],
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
                    vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]],
                    vec![
                        sym("req_eff"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("mcap"), 0],
                                vec![sym("u>"), vec![sym("+"), sym("live_o"), sym("req")], sym("mcap")]
                            ],
                            0,
                            sym("req")
                        ]
                    ],
                    vec![sym("nsz"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]],
                    vec![
                        sym("yz"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("u>"), sym("young"), sym("nsz")], sym("young"), sym("nsz")]
                    ],
                    vec![
                        sym("live_k"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            sym("live_o"),
                            vec![sym("shl"), sym("live_o"), 1]
                        ]
                    ],
                    vec![
                        sym("k0"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("+"), sym("live_k"), vec![sym("call"), "rt_w1s_req_room", sym("req_eff")]],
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
                    vec![
                        sym("keep0"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("arch-id")], 1],
                            vec![sym("and"), vec![sym("+"), sym("k1"), 16383], -16384],
                            vec![sym("and"), vec![sym("+"), sym("k1"), 4095], -4096]
                        ]
                    ],
                    vec![sym("min_raw"), sym("i64"), vec![sym("+"), sym("live_o"), sym("req_eff")]],
                    vec![
                        sym("min_k"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("arch-id")], 1],
                            vec![sym("and"), vec![sym("+"), sym("min_raw"), 16383], -16384],
                            vec![sym("and"), vec![sym("+"), sym("min_raw"), 4095], -4096]
                        ]
                    ],
                    vec![
                        sym("cap_raw"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("u>"), 4294967296, vec![sym("+"), sym("yz"), 16384]],
                            vec![sym("-"), 4294967296, vec![sym("+"), sym("yz"), 16384]],
                            4294967296
                        ]
                    ],
                    vec![
                        sym("cap0"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("arch-id")], 1],
                            vec![sym("and"), sym("cap_raw"), -16384],
                            vec![sym("and"), sym("cap_raw"), -4096]
                        ]
                    ],
                    vec![
                        sym("cap1"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u<"), sym("mcap"), sym("cap0")]],
                            sym("mcap"),
                            sym("cap0")
                        ]
                    ],
                    vec![
                        sym("cap"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("u>"), sym("min_k"), sym("cap1")], sym("min_k"), sym("cap1")]
                    ],
                    vec![
                        sym("keep1"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("u<"), sym("keep0"), sym("cap")], sym("keep0"), sym("cap")]
                    ],
                    vec![
                        sym("keep"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("u<"), sym("keep1"), sym("min_k")], sym("min_k"), sym("keep1")]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("u<"), sym("keep"), sym("new_sz")], sym("keep"), sym("new_sz")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_old_trim",
            vec![
                vec![sym("new_old"), sym("i64")],
                vec![sym("new_sz"), sym("i64")],
                vec![sym("live_o"), sym("i64")],
                vec![sym("req"), sym("i64")],
                vec![sym("young"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("keep"),
                        sym("i64"),
                        vec![sym("call"), "rt_w1s_old_keep", sym("new_sz"), sym("live_o"), sym("req"), sym("young")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("keep"), sym("new_sz")],
                    vec![
                        sym("progn"),
                        vec![
                            sym("sys-void"),
                            sym("munmap"),
                            vec![sym("+"), sym("new_old"), sym("keep")],
                            vec![sym("-"), sym("new_sz"), sym("keep")]
                        ],
                        vec![sym("tc-store"), sym("old-end"), vec![sym("+"), sym("new_old"), sym("keep")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_ring_ok",
            vec![vec![sym("ns"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("ns"), 0],
                    vec![sym("!="), vec![sym("tc-load"), sym("non-main")], 0]
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("rb"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_base"]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("rb"), 0], vec![sym("=="), sym("rb"), sym("ns")]],
                        1,
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_pfree_large_alloc",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("nsz"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("sz"), 65536],
                        vec![sym("u<"), sym("nsz"), 4194304],
                        vec![sym("u>"), sym("sz"), vec![sym("shl"), sym("nsz"), 1]],
                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 0],
                        vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                        vec![sym("!="), vec![sym("tc-load"), sym("gc-major-cnt")], 0],
                        vec![sym("!="), vec![sym("tc-load"), sym("old-alt-start")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_w1s_ring_ok", vec![sym("tc-load"), sym("nursery-start")]], 0]
                    ],
                    vec![sym("tailcall"), "rt_alloc", sym("sz")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("old-start")], 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("isz"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("u<="), sym("nsz"), 12582912],
                                    vec![sym("+"), vec![sym("shl"), sym("nsz"), 2], sym("nsz")],
                                    67108864
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("call"), "rt_w1s_old_try_init", sym("isz")], 0],
                            vec![sym("tailcall"), "rt_alloc", sym("sz")]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ob"), sym("i64"), vec![sym("tc-load"), sym("old-bump")]],
                        vec![sym("next"), sym("i64"), vec![sym("+"), sym("ob"), sym("sz")]],
                        vec![
                            sym("budget"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u<="), sym("nsz"), 12582912], vec![sym("shl"), sym("nsz"), 2], 50331648]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), vec![sym("-"), sym("next"), vec![sym("tc-load"), sym("old-start")]], sym("budget")],
                            vec![sym("u>"), sym("next"), vec![sym("tc-load"), sym("old-end")]]
                        ],
                        vec![sym("tailcall"), "rt_alloc", sym("sz")]
                    ],
                    vec![sym("tc-store"), sym("old-bump"), sym("next")],
                    vec![
                        sym("tc-store"),
                        sym("gc-bytes-alloc"),
                        vec![sym("+"), vec![sym("tc-load"), sym("gc-bytes-alloc")], sym("sz")]
                    ],
                    vec![sym("ret"), sym("ob")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_ring_leave",
            vec![vec![sym("os"), sym("i64")], vec![sym("oe"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rs"), sym("i64"), vec![sym("tc-load"), sym("old-alt-start")]],
                    vec![sym("sb"), sym("i64"), vec![sym("and"), sym("rs"), -2]],
                    vec![sym("rr"), sym("i64"), vec![sym("-"), vec![sym("tc-load"), sym("old-alt-end")], sym("sb")]]
                ],
                vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("rs"), 1], 0], vec![sym("ret")]],
                vec![sym("tc-store"), sym("old-alt-start"), 0],
                vec![sym("tc-store"), sym("old-alt-end"), 0],
                vec![sym("sys-void"), sym("munmap"), sym("sb"), sym("rr")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("os"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("te"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    sym("os"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("arch-id")], 1],
                                        vec![sym("and"), vec![sym("+"), vec![sym("-"), sym("oe"), sym("os")], 16383], -16384],
                                        vec![sym("and"), vec![sym("+"), vec![sym("-"), sym("oe"), sym("os")], 4095], -4096]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("te"), vec![sym("+"), sym("os"), sym("rr")]],
                            vec![
                                sym("sys-void"),
                                sym("munmap"),
                                sym("te"),
                                vec![sym("-"), vec![sym("+"), sym("os"), sym("rr")], sym("te")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_gc_grow_for",
            vec![vec![sym("nbytes"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur_s"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("cur_e"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                    vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                    vec![
                        sym("live"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("cur_s"), 0], vec![sym("u>="), sym("cur_hp"), sym("cur_s")]],
                            vec![sym("-"), sym("cur_hp"), sym("cur_s")],
                            0
                        ]
                    ],
                    vec![sym("need"), sym("i64"), vec![sym("+"), sym("live"), sym("nbytes")]],
                    vec![
                        sym("cur_sz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("cur_s"), 0], vec![sym("u>"), sym("cur_e"), sym("cur_s")]],
                            vec![sym("-"), sym("cur_e"), sym("cur_s")],
                            65536
                        ]
                    ],
                    vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]],
                    vec![
                        sym("new_sz"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("u<"), sym("cur_sz"), 65536], 65536, sym("cur_sz")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u>"), sym("need"), sym("mcap")]],
                    vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret")]]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("new_sz"), sym("need")],
                    vec![
                        sym("if"),
                        vec![sym("u>="), sym("new_sz"), 2147483648],
                        vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret")]]
                    ],
                    vec![sym("set!"), sym("new_sz"), vec![sym("shl"), sym("new_sz"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u>"), sym("new_sz"), sym("mcap")]],
                    vec![sym("set!"), sym("new_sz"), sym("mcap")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("tc-load"), sym("old-alt-start")], 1], 0],
                    vec![
                        sym("call-void"),
                        "rt_w1s_ring_leave",
                        vec![sym("tc-load"), sym("old-start")],
                        vec![sym("tc-load"), sym("old-end")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("alt_s"), sym("i64"), vec![sym("tc-load"), sym("old-alt-start")]],
                        vec![sym("alt_e"), sym("i64"), vec![sym("tc-load"), sym("old-alt-end")]],
                        vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("alt_s"), 0],
                            vec![sym("u>"), sym("alt_e"), sym("alt_s")],
                            vec![sym("!="), sym("alt_s"), sym("os")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("sys-void"), sym("munmap"), sym("alt_s"), vec![sym("-"), sym("alt_e"), sym("alt_s")]],
                            vec![sym("tc-store"), sym("old-alt-start"), 0],
                            vec![sym("tc-store"), sym("old-alt-end"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("new_sz"), 3, 34, -1, 0]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                        vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("cur_s"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("tc-store"), sym("nursery-start"), sym("m")],
                            vec![sym("tc-store"), sym("nursery-end"), vec![sym("+"), sym("m"), sym("new_sz")]],
                            vec![sym("tc-store"), sym("nursery-size"), sym("new_sz")],
                            vec![sym("hp-set"), sym("m")],
                            vec![sym("hl-set"), vec![sym("+"), sym("m"), sym("new_sz")]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]],
                                        0,
                                        vec![sym("+"), sym("m"), sym("new_sz")]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0, sym("m")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 416]], 0, sym("m")]
                                ]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("tc-store"), sym("old-alt-start"), sym("m")],
                            vec![sym("tc-store"), sym("old-alt-end"), vec![sym("+"), sym("m"), sym("new_sz")]],
                            vec![sym("call-void"), "rt_gc_entry"]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 10 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 3 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_10() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_perm_alloc",
            vec![vec![sym("nbytes"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>"), sym("nbytes"), 536870912],
                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("sz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("nbytes"), 0],
                            8,
                            vec![sym("and"), vec![sym("+"), sym("nbytes"), 7], -8]
                        ]
                    ],
                    vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_lock"]]],
                    vec![
                        sym("lkp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 432]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                        vec![sym("cas"), sym("i64"), sym("lp"), 0, 0, 1],
                        vec![sym("if"), sym("ok"), vec![sym("break")]]
                    ],
                    vec![sym("spin-hint")]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("lkp"),
                    0,
                    vec![sym("or"), vec![sym("load"), sym("i64"), sym("lkp"), 0], 1]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("pp_addr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_ptr"]]],
                        vec![sym("pe_addr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_end"]]],
                        vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp_addr"), 0]],
                        vec![sym("pend"), sym("i64"), vec![sym("load"), sym("i64"), sym("pe_addr"), 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), vec![sym("+"), sym("p"), sym("sz")], sym("pend")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("need"), sym("i64"), vec![sym("+"), sym("sz"), 16]],
                                vec![
                                    sym("chunk"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), sym("need"), 8388608],
                                        8388608,
                                        vec![sym("and"), vec![sym("+"), sym("need"), 4095], -4096]
                                    ]
                                ],
                                vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("chunk"), 3, 34, -1, 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("lkp"),
                                        0,
                                        vec![sym("and"), vec![sym("load"), sym("i64"), sym("lkp"), 0], -2]
                                    ],
                                    vec![sym("store-rel"), sym("i64"), sym("lp"), 0, 0],
                                    vec![sym("call-void"), "rt_gc_oom"],
                                    vec![sym("ret"), 0]
                                ]
                            ],
                            vec![
                                sym("impl"),
                                vec![
                                    sym("static"),
                                    vec![sym("set!"), sym("p"), sym("m")],
                                    vec![sym("set!"), sym("pend"), vec![sym("+"), sym("m"), sym("chunk")]],
                                    vec![sym("store"), sym("i64"), sym("pe_addr"), 0, sym("pend")]
                                ],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("hp_addr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_chunk_head"]]]],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("m")],
                                            0,
                                            vec![sym("load"), sym("i64"), sym("hp_addr"), 0]
                                        ],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8, sym("chunk")],
                                        vec![sym("store"), sym("i64"), sym("hp_addr"), 0, sym("m")]
                                    ],
                                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("m"), 16]],
                                    vec![sym("set!"), sym("pend"), vec![sym("+"), sym("m"), sym("chunk")]],
                                    vec![sym("store"), sym("i64"), sym("pe_addr"), 0, sym("pend")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("pp_addr"), 0, vec![sym("+"), sym("p"), sym("sz")]],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("lkp"),
                        0,
                        vec![sym("and"), vec![sym("load"), sym("i64"), sym("lkp"), 0], -2]
                    ],
                    vec![sym("store-rel"), sym("i64"), sym("lp"), 0, 0],
                    vec![sym("ret"), sym("p")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_perm_alloc_grow_try_nolock",
            vec![vec![sym("nbytes"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("u>"), sym("nbytes"), 536870912], vec![sym("ret"), 0, 1]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("sz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("nbytes"), 0],
                            8,
                            vec![sym("and"), vec![sym("+"), sym("nbytes"), 7], -8]
                        ]
                    ],
                    vec![sym("need"), sym("i64"), vec![sym("+"), sym("sz"), 16]],
                    vec![
                        sym("chunk"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("need"), 8388608],
                            8388608,
                            vec![sym("and"), vec![sym("+"), sym("need"), 4095], -4096]
                        ]
                    ],
                    vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("chunk"), 3, 34, -1, 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                    vec![sym("ret"), 0, 2]
                ],
                vec![
                    sym("impl"),
                    vec![
                        sym("static"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_end"]],
                            0,
                            vec![sym("+"), sym("m"), sym("chunk")]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_ptr"]],
                            0,
                            vec![sym("+"), sym("m"), sym("sz")]
                        ],
                        vec![sym("ret"), sym("m"), 0]
                    ],
                    vec![
                        sym("portable"),
                        vec![
                            sym("let"),
                            vec![vec![sym("hp_addr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_chunk_head"]]]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("m")],
                                0,
                                vec![sym("load"), sym("i64"), sym("hp_addr"), 0]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8, sym("chunk")],
                            vec![sym("store"), sym("i64"), sym("hp_addr"), 0, sym("m")]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_end"]],
                            0,
                            vec![sym("+"), sym("m"), sym("chunk")]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_ptr"]],
                            0,
                            vec![sym("+"), vec![sym("+"), sym("m"), 16], sym("sz")]
                        ],
                        vec![sym("ret"), vec![sym("+"), sym("m"), 16], 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_perm_alloc_grow_nolock",
            vec![vec![sym("nbytes"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("p"), sym("i64")], vec![sym("err"), sym("i64")]],
                vec![sym("call"), "rt_w1s_perm_alloc_grow_try_nolock", sym("nbytes")],
                vec![sym("if"), vec![sym("=="), sym("err"), 0], vec![sym("ret"), sym("p")]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("lkp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 432]]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("lkp"),
                        0,
                        vec![sym("and"), vec![sym("load"), sym("i64"), sym("lkp"), 0], -2]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_lock"]],
                        0,
                        0
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("err"), 1],
                        vec![sym("call-void"), "rt_prim_oob"],
                        vec![sym("call-void"), "rt_gc_oom"]
                    ],
                    vec![sym("ret"), 0]
                ]
            ]
        ]
    ]
}

/// Part 11 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_11() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_freeze_xf_leaf",
            vec![vec![sym("v"), sym("i64")], vec![sym("obj"), sym("i64")], vec![sym("hdr"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sz"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                    vec![sym("saved"), sym("i64"), vec![sym("+"), sym("obj"), sym("sz")]],
                    vec![
                        sym("existing"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("saved")], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("existing"), 0], vec![sym("ret"), sym("existing"), 0]],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("dst"), sym("i64")], vec![sym("err"), sym("i64")]],
                    vec![sym("call"), "rt_w1s_perm_alloc_grow_try_nolock", sym("sz")],
                    vec![sym("if"), vec![sym("!="), sym("err"), 0], vec![sym("ret"), sym("v"), sym("err")]],
                    vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dst")], vec![sym("i64->ptr"), sym("obj")], sym("sz")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("dst")],
                        0,
                        vec![sym("and"), sym("hdr"), -5]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("out"), sym("i64"), vec![sym("or"), sym("dst"), vec![sym("and"), sym("v"), 7]]]],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("saved")], 0, sym("out")],
                        vec![sym("ret"), sym("out"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_freeze_copy_nolock",
            vec![
                vec![sym("v"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("nsz"), sym("i64")],
                vec![sym("os"), sym("i64")],
                vec![sym("osz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("v"), 7]]],
                vec![sym("if"), vec![sym("u>="), vec![sym("-"), sym("tg"), 1], 6], vec![sym("ret"), sym("v"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("obj"), sym("i64"), vec![sym("-"), sym("v"), sym("tg")]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("not"),
                            vec![
                                sym("or"),
                                vec![sym("u<"), vec![sym("-"), sym("obj"), sym("ns")], sym("nsz")],
                                vec![sym("u<"), vec![sym("-"), sym("obj"), sym("os")], sym("osz")]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("tg"), 2], vec![sym("=="), sym("tg"), 5]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("hdr"), 4], 0],
                                        vec![sym("tailcall"), "rt_w1s_freeze_xf_leaf", sym("v"), sym("obj"), sym("hdr")]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("hdr"), 248], 144],
                                        vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("obj"), 16]], 8, 1]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("v"), 0]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0],
                            vec![sym("ret"), vec![sym("or"), vec![sym("-"), sym("hdr"), 1], sym("tg")], 0]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                                vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                                vec![
                                    sym("sz"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("totb"), 0],
                                        8,
                                        vec![sym("and"), vec![sym("+"), sym("totb"), 7], -8]
                                    ]
                                ],
                                vec![sym("pp_i"), sym("i64"), vec![sym("sym-addr"), "rt_perm_ptr"]],
                                vec![sym("pe_i"), sym("i64"), vec![sym("sym-addr"), "rt_perm_end"]],
                                vec![sym("p0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pp_i")], 0]],
                                vec![sym("pend"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pe_i")], 0]],
                                vec![sym("dst"), sym("i64"), 0]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("sub"), 96], vec![sym("ret"), sym("v"), 1]],
                            vec![
                                sym("if"),
                                vec![sym("u<="), sym("sz"), vec![sym("-"), sym("pend"), sym("p0")]],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("pp_i")],
                                        0,
                                        vec![sym("+"), sym("p0"), sym("sz")]
                                    ],
                                    vec![sym("set!"), sym("dst"), sym("p0")]
                                ],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("gdst"), sym("i64")], vec![sym("gerr"), sym("i64")]],
                                    vec![sym("call"), "rt_w1s_perm_alloc_grow_try_nolock", sym("sz")],
                                    vec![sym("if"), vec![sym("!="), sym("gerr"), 0], vec![sym("ret"), sym("v"), sym("gerr")]],
                                    vec![sym("set!"), sym("dst"), sym("gdst")]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]],
                                    vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("obj")]]
                                ],
                                vec![sym("store"), sym("i64"), sym("dp"), 0, sym("hdr")],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("totb"), 24],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dp"),
                                        8,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("totb"), 16],
                                        vec![sym("store"), sym("i64"), sym("dp"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("totb"), 32],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), sym("dp"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]],
                                                vec![
                                                    sym("vstore"),
                                                    vec![sym("vec"), sym("i8"), 16],
                                                    sym("dp"),
                                                    16,
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 16]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("totb"), 40],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("vstore"),
                                                        vec![sym("vec"), sym("i8"), 16],
                                                        sym("dp"),
                                                        8,
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                    ],
                                                    vec![
                                                        sym("vstore"),
                                                        vec![sym("vec"), sym("i8"), 16],
                                                        sym("dp"),
                                                        24,
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 24]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("totb"), 48],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("vstore"),
                                                            vec![sym("vec"), sym("i8"), 16],
                                                            sym("dp"),
                                                            8,
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                        ],
                                                        vec![
                                                            sym("vstore"),
                                                            vec![sym("vec"), sym("i8"), 16],
                                                            sym("dp"),
                                                            24,
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 24]
                                                        ],
                                                        vec![sym("store"), sym("i64"), sym("dp"), 40, vec![sym("load"), sym("i64"), sym("op"), 40]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("u>="), sym("totb"), 56],
                                                        vec![
                                                            sym("let"),
                                                            vec![vec![sym("off"), sym("i64"), vec![sym("-"), sym("totb"), 16]]],
                                                            vec![
                                                                sym("while"),
                                                                vec![sym(">="), sym("off"), 8],
                                                                vec![
                                                                    sym("vstore"),
                                                                    vec![sym("vec"), sym("i8"), 16],
                                                                    sym("dp"),
                                                                    sym("off"),
                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), sym("off")]
                                                                ],
                                                                vec![sym("set!"), sym("off"), vec![sym("-"), sym("off"), 16]]
                                                            ],
                                                            vec![
                                                                sym("vstore"),
                                                                vec![sym("vec"), sym("i8"), 16],
                                                                sym("dp"),
                                                                8,
                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("op"), 0, vec![sym("or"), sym("dst"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![sym("and"), vec![sym("shr"), 577282362, vec![sym("shr"), sym("sub"), 3]], 1],
                                    0
                                ],
                                vec![sym("ret"), vec![sym("or"), sym("dst"), sym("tg")], sym("dst")]
                            ],
                            vec![sym("ret"), vec![sym("or"), sym("dst"), sym("tg")], 0]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_freeze_wl_grow",
            vec![
                vec![sym("wl_ptr"), sym("i64")],
                vec![sym("wl_cap"), sym("i64")],
                vec![sym("wl_len"), sym("i64")],
                vec![sym("wl_is_mmap"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("u>="), sym("wl_cap"), 67108864], vec![sym("ret"), 0, 0]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ncap"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), sym("wl_is_mmap"), 0], 1024, vec![sym("shl"), sym("wl_cap"), 1]]
                    ],
                    vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("ncap"), 3]],
                    vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("nbytes"), 3, 34, -1, 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                    vec![sym("ret"), 0, 0]
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), sym("m")],
                    vec![sym("i64->ptr"), sym("wl_ptr")],
                    vec![sym("shl"), sym("wl_len"), 3]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("wl_is_mmap"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("wl_ptr"), vec![sym("shl"), sym("wl_cap"), 3]]
                ],
                vec![sym("ret"), sym("m"), sym("ncap")]
            ]
        ]
    ]
}

/// Part 12 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_12() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_freeze_val_nolock",
            vec![
                vec![sym("v"), sym("i64")],
                vec![sym("depth"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("nsz"), sym("i64")],
                vec![sym("os"), sym("i64")],
                vec![sym("osz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("root_v"), sym("i64")], vec![sym("root_st"), sym("i64")]],
                vec![
                    sym("call"),
                    "rt_w1s_freeze_copy_nolock",
                    sym("v"),
                    sym("ns"),
                    sym("nsz"),
                    sym("os"),
                    sym("osz")
                ],
                vec![sym("if"), vec![sym("=="), sym("root_st"), 0], vec![sym("ret"), sym("root_v")]],
                vec![
                    sym("if"),
                    vec![sym("u<="), sym("root_st"), 2],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("lkp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 432]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("lkp"),
                            0,
                            vec![sym("and"), vec![sym("load"), sym("i64"), sym("lkp"), 0], -2]
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_lock"]],
                            0,
                            0
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("root_st"), 1],
                            vec![sym("call-void"), "rt_prim_oob"],
                            vec![sym("call-void"), "rt_gc_oom"]
                        ],
                        vec![sym("ret"), sym("v")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("wl_ptr"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 1024]]],
                        vec![sym("wl_cap"), sym("i64"), 128],
                        vec![sym("wl_len"), sym("i64"), 0],
                        vec![sym("wl_mmap"), sym("i64"), 0],
                        vec![sym("cur"), sym("i64"), sym("root_st")],
                        vec![sym("err"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                                vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                                vec![sym("sb"), sym("i64"), 0],
                                vec![sym("se"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 8],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("sb"), vec![sym("+"), sym("cur"), 8]],
                                    vec![sym("set!"), sym("se"), vec![sym("+"), sym("cur"), 24]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 232],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("sb"), vec![sym("+"), sym("cur"), 16]],
                                        vec![sym("set!"), sym("se"), vec![sym("+"), sym("cur"), sym("totb")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sub"), 104],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]],
                                            vec![sym("set!"), sym("sb"), vec![sym("+"), sym("cur"), 16]],
                                            vec![
                                                sym("set!"),
                                                sym("se"),
                                                vec![sym("+"), vec![sym("+"), sym("cur"), 16], vec![sym("shl"), sym("n"), 3]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("sub"), 32],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("sb"), vec![sym("+"), sym("cur"), 32]],
                                                vec![sym("set!"), sym("se"), vec![sym("+"), sym("cur"), sym("totb")]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("sub"), 168],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("set!"), sym("sb"), vec![sym("+"), sym("cur"), 16]],
                                                    vec![sym("set!"), sym("se"), vec![sym("+"), sym("cur"), 24]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("and"), vec![sym("shr"), 38306088, vec![sym("shr"), sym("sub"), 3]], 1], 0],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("set!"), sym("sb"), vec![sym("+"), sym("cur"), 8]],
                                                        vec![sym("set!"), sym("se"), vec![sym("+"), sym("cur"), 16]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("next_cur"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("u<"), sym("sb"), sym("se")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("ev"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0]],
                                            vec![sym("etg"), sym("i64"), vec![sym("and"), sym("ev"), 7]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("u<"), vec![sym("-"), sym("etg"), 1], 6],
                                            vec![
                                                sym("let-mv"),
                                                vec![vec![sym("fev"), sym("i64")], vec![sym("est"), sym("i64")]],
                                                vec![
                                                    sym("call"),
                                                    "rt_w1s_freeze_copy_nolock",
                                                    sym("ev"),
                                                    sym("ns"),
                                                    sym("nsz"),
                                                    sym("os"),
                                                    sym("osz")
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym("!="), sym("est"), 0], vec![sym("u<="), sym("est"), 2]],
                                                    vec![sym("progn"), vec![sym("set!"), sym("err"), sym("est")], vec![sym("break")]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("fev"), sym("ev")],
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, sym("fev")]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("est"), 0],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("next_cur"), 0],
                                                        vec![sym("set!"), sym("next_cur"), sym("est")],
                                                        vec![
                                                            sym("progn"),
                                                            vec![
                                                                sym("if"),
                                                                vec![sym(">="), sym("wl_len"), sym("wl_cap")],
                                                                vec![
                                                                    sym("let-mv"),
                                                                    vec![vec![sym("np"), sym("i64")], vec![sym("nc"), sym("i64")]],
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_w1s_freeze_wl_grow",
                                                                        sym("wl_ptr"),
                                                                        sym("wl_cap"),
                                                                        sym("wl_len"),
                                                                        sym("wl_mmap")
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("=="), sym("np"), 0],
                                                                        vec![sym("progn"), vec![sym("set!"), sym("err"), 2], vec![sym("break")]]
                                                                    ],
                                                                    vec![sym("set!"), sym("wl_ptr"), sym("np")],
                                                                    vec![sym("set!"), sym("wl_cap"), sym("nc")],
                                                                    vec![sym("set!"), sym("wl_mmap"), 1]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("storex"),
                                                                sym("i64"),
                                                                vec![sym("i64->ptr"), sym("wl_ptr")],
                                                                sym("wl_len"),
                                                                8,
                                                                0,
                                                                sym("est")
                                                            ],
                                                            vec![sym("set!"), sym("wl_len"), vec![sym("+"), sym("wl_len"), 1]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("sb"), vec![sym("+"), sym("sb"), 8]]
                                ],
                                vec![sym("if"), vec![sym("!="), sym("err"), 0], vec![sym("break")]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("next_cur"), 0],
                                    vec![sym("set!"), sym("cur"), sym("next_cur")],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("wl_len"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("wl_len"), vec![sym("-"), sym("wl_len"), 1]],
                                            vec![
                                                sym("set!"),
                                                sym("cur"),
                                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("wl_ptr")], sym("wl_len"), 8, 0]
                                            ]
                                        ],
                                        vec![sym("break")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("wl_mmap"), 0],
                        vec![sym("sys-void"), sym("munmap"), sym("wl_ptr"), vec![sym("shl"), sym("wl_cap"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("err"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("lkp"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 432]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("lkp"),
                                0,
                                vec![sym("and"), vec![sym("load"), sym("i64"), sym("lkp"), 0], -2]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_lock"]],
                                0,
                                0
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("err"), 1],
                                vec![sym("call-void"), "rt_prim_oob"],
                                vec![sym("call-void"), "rt_gc_oom"]
                            ]
                        ]
                    ],
                    vec![sym("ret"), sym("root_v")]
                ]
            ]
        ]
    ]
}

/// Part 13 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 3 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_13() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_freeze_val",
            vec![vec![sym("v"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("v"), 7]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("tg"), 0], vec![sym("=="), sym("v"), 7]],
                    vec![sym("ret"), sym("v")]
                ],
                vec![
                    sym("impl"),
                    vec![sym("wasm32"), vec![sym("progn")]],
                    vec![sym("portable"), vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", sym("v")]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("v"), sym("tg")]],
                        vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                        vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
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
                        vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                        vec![sym("oe"), sym("i64"), vec![sym("tc-load"), sym("old-end")]],
                        vec![
                            sym("osz"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("oe"), sym("os")]],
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
                                vec![sym("u<"), vec![sym("-"), sym("obj"), sym("ns")], sym("nsz")],
                                vec![sym("u<"), vec![sym("-"), sym("obj"), sym("os")], sym("osz")]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("not"),
                                    vec![
                                        sym("and"),
                                        vec![sym("or"), vec![sym("=="), sym("tg"), 2], vec![sym("=="), sym("tg"), 5]],
                                        vec![sym("!="), vec![sym("and"), sym("hdr"), 4], 0]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), sym("tg"), 2],
                                            vec![sym("=="), vec![sym("and"), sym("hdr"), 248], 144]
                                        ],
                                        vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("obj"), 16]], 8, 1]
                                    ],
                                    vec![sym("ret"), sym("v")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0],
                            vec![sym("ret"), vec![sym("or"), vec![sym("-"), sym("hdr"), 1], sym("tg")]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("lp_i"), sym("i64"), vec![sym("sym-addr"), "rt_perm_lock"]],
                            vec![sym("lkp_i"), sym("i64"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 432]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("lp_i")], 0, 0, 1],
                                vec![sym("if"), sym("ok"), vec![sym("break")]]
                            ],
                            vec![sym("spin-hint")]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("lkp_i")],
                            0,
                            vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("lkp_i")], 0], 1]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("res"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1s_freeze_val_nolock",
                                        sym("v"),
                                        0,
                                        sym("ns"),
                                        sym("nsz"),
                                        sym("os"),
                                        sym("osz")
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("lkp_i")],
                                0,
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("lkp_i")], 0], -2]
                            ],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lp_i")], 0, 0],
                            vec![sym("ret"), sym("res")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_fwd_range",
            vec![vec![sym("s"), sym("i64")], vec![sym("e"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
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
                    vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                    vec![sym("oe"), sym("i64"), vec![sym("tc-load"), sym("old-end")]],
                    vec![
                        sym("osz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("oe"), sym("os")]],
                            vec![sym("-"), sym("oe"), sym("os")],
                            0
                        ]
                    ],
                    vec![sym("cur"), sym("i64"), sym("s")]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("cur"), sym("e")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("v"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                            vec![sym("tg"), sym("i64"), vec![sym("and"), sym("v"), 7]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("tg"), 0], vec![sym("!="), sym("v"), 7]],
                            vec![
                                sym("let"),
                                vec![vec![sym("obj"), sym("i64"), vec![sym("-"), sym("v"), sym("tg")]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u<"), vec![sym("-"), sym("obj"), sym("ns")], sym("nsz")],
                                        vec![sym("u<"), vec![sym("-"), sym("obj"), sym("os")], sym("osz")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("cur")],
                                                0,
                                                vec![sym("or"), vec![sym("-"), sym("hdr"), 1], sym("tg")]
                                            ]
                                        ]
                                    ]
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
            "rt_w1s_fwd_all_roots",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("cur_fp"), sym("i64"), vec![sym("fp-get")]]
                ],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("cur_fp"), 0],
                        vec![sym("=="), vec![sym("and"), sym("cur_fp"), 7], 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("nslots"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur_fp"), 8]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("nslots"), 0], vec![sym("<"), sym("nslots"), 65536]],
                            vec![
                                sym("call-void"),
                                "rt_w1s_fwd_range",
                                vec![sym("-"), sym("cur_fp"), vec![sym("*"), vec![sym("+"), sym("nslots"), 1], 8]],
                                vec![sym("-"), sym("cur_fp"), 8]
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("cur_fp"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_fp")], 0]
                    ]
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
                            sym("let"),
                            vec![vec![sym("sfp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("seg")], 8]]],
                            vec![
                                sym("while"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("sfp"), 0],
                                    vec![sym("=="), vec![sym("and"), sym("sfp"), 7], 0]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("nslots"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("sfp"), 8]], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym(">"), sym("nslots"), 0], vec![sym("<"), sym("nslots"), 65536]],
                                        vec![
                                            sym("call-void"),
                                            "rt_w1s_fwd_range",
                                            vec![sym("-"), sym("sfp"), vec![sym("*"), vec![sym("+"), sym("nslots"), 1], 8]],
                                            vec![sym("-"), sym("sfp"), 8]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("sfp"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sfp")], 0]]
                            ]
                        ],
                        vec![sym("set!"), sym("seg"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("seg")], 0]]
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1s_fwd_range",
                    vec![sym("+"), sym("tc"), 232],
                    vec![sym("+"), sym("tc"), 264]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1s_fwd_range",
                    vec![sym("+"), sym("tc"), 65480],
                    vec![sym("+"), sym("tc"), 65488]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1s_fwd_range",
                    vec![sym("+"), sym("tc"), 69744],
                    vec![sym("+"), sym("tc"), 69800]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("jrs"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]], 0]
                        ],
                        vec![
                            sym("jre"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]], 0]
                        ],
                        vec![
                            sym("jrs2"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]], 0]
                        ],
                        vec![
                            sym("jre2"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("jrs"), 0], vec![sym("u<"), sym("jrs"), sym("jre")]],
                        vec![sym("call-void"), "rt_w1s_fwd_range", sym("jrs"), sym("jre")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("jrs2"), 0], vec![sym("u<"), sym("jrs2"), sym("jre2")]],
                        vec![sym("call-void"), "rt_w1s_fwd_range", sym("jrs2"), sym("jre2")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("jnode"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("jnode"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("cs"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("jnode"), 33554408]], 0]
                                    ],
                                    vec![
                                        sym("ce"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("jnode"), 33554416]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u<"), sym("cs"), sym("ce")],
                                        vec![sym("!="), sym("cs"), sym("jrs")],
                                        vec![sym("!="), sym("cs"), sym("jrs2")]
                                    ],
                                    vec![sym("call-void"), "rt_w1s_fwd_range", sym("cs"), sym("ce")]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("jnode"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("jnode"), 33554424]], 0]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("eargc"), sym("i64"), vec![sym("tc-load"), sym("extra-argc")]]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("eargc"), 0],
                        vec![
                            sym("call-void"),
                            "rt_w1s_fwd_range",
                            vec![sym("+"), sym("tc"), 512],
                            vec![sym("+"), sym("tc"), vec![sym("+"), 512, vec![sym("*"), sym("eargc"), 8]]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 0],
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
                            vec![sym("call-void"), "rt_w1s_fwd_range", sym("sr_s"), sym("sr_e")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("mg_s"), sym("mg_e")],
                            vec![sym("call-void"), "rt_w1s_fwd_range", sym("mg_s"), sym("mg_e")]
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
                                                sym("hslot"),
                                                sym("i64"),
                                                vec![sym("+"), vec![sym("+"), sym("tc"), 72704], vec![sym("shl"), sym("hi"), 4]]
                                            ]
                                        ],
                                        vec![sym("call-void"), "rt_w1s_fwd_range", sym("hslot"), vec![sym("+"), sym("hslot"), 8]]
                                    ]
                                ],
                                vec![sym("set!"), sym("hi"), vec![sym("+"), sym("hi"), 1]]
                            ]
                        ]
                    ]
                ],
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
                                        sym("slot_addr"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("rbuf")], sym("ri"), 8, 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("slot_addr"), 1], 0],
                                    vec![sym("call-void"), "rt_w1s_fwd_obj", vec![sym("-"), sym("slot_addr"), 1]],
                                    vec![sym("call-void"), "rt_w1s_fwd_range", sym("slot_addr"), vec![sym("+"), sym("slot_addr"), 8]]
                                ]
                            ],
                            vec![sym("set!"), sym("ri"), vec![sym("+"), sym("ri"), 1]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 14 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_14() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_fwd_obj",
            vec![vec![sym("p"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]],
                    vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                    vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]]
                ],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0], vec![sym("ret")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sub"), 8],
                    vec![
                        sym("call-void"),
                        "rt_w1s_fwd_range",
                        vec![sym("+"), sym("p"), 8],
                        vec![sym("+"), sym("p"), 24]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("shr"), 38306088, vec![sym("shr"), sym("sub"), 3]], 1], 0],
                        vec![
                            sym("call-void"),
                            "rt_w1s_fwd_range",
                            vec![sym("+"), sym("p"), 8],
                            vec![sym("+"), sym("p"), 16]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 32],
                            vec![
                                sym("call-void"),
                                "rt_w1s_fwd_range",
                                vec![sym("+"), sym("p"), 32],
                                vec![sym("+"), sym("p"), sym("totb")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 104],
                                vec![
                                    sym("call-void"),
                                    "rt_w1s_fwd_range",
                                    vec![sym("+"), sym("p"), 16],
                                    vec![
                                        sym("+"),
                                        sym("p"),
                                        vec![
                                            sym("+"),
                                            16,
                                            vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8], 3]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 168],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1s_fwd_range",
                                        vec![sym("+"), sym("p"), 16],
                                        vec![sym("+"), sym("p"), 24]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sub"), 232],
                                        vec![
                                            sym("call-void"),
                                            "rt_w1s_fwd_range",
                                            vec![sym("+"), sym("p"), 16],
                                            vec![sym("+"), sym("p"), sym("totb")]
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
            sym("routine"),
            "rt_w1s_promote_init_prefix",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("nsz"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]],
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
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![
                        sym("nb"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            sym("ns"),
                            vec![
                                sym("if"),
                                vec![sym("u<"), sym("cur"), sym("ns")],
                                0,
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("arch-id")], 1],
                                    vec![sym("and"), vec![sym("+"), vec![sym("-"), sym("cur"), sym("ns")], 16383], -16384],
                                    vec![sym("and"), vec![sym("+"), vec![sym("-"), sym("cur"), sym("ns")], 4095], -4096]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("rb"), 0],
                        vec![sym("!="), sym("ns"), sym("rb")],
                        vec![sym("<"), sym("nsz"), 65536],
                        vec![sym("!="), vec![sym("tc-load"), sym("nursery-end")], vec![sym("+"), sym("ns"), sym("nsz")]],
                        vec![sym("!="), vec![sym("hl-get")], vec![sym("+"), sym("ns"), sym("nsz")]],
                        vec![sym("u<"), sym("cur"), sym("ns")],
                        vec![sym("u>"), vec![sym("+"), sym("nb"), sym("nsz")], sym("re")],
                        vec![sym("u<"), vec![sym("+"), sym("nb"), sym("nsz")], sym("nb")]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("tc-load"), sym("old-start")], 0],
                        vec![sym("!="), vec![sym("tc-load"), sym("remset-count")], 0],
                        vec![sym("!="), vec![sym("tc-load"), sym("gc-minor-cnt")], 0],
                        vec![sym("!="), vec![sym("tc-load"), sym("gc-major-cnt")], 0],
                        vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("!="), vec![sym("tc-load"), sym("non-main")], 0],
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                0
                            ],
                            0
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("tc-store"),
                    sym("gc-bytes-alloc"),
                    vec![sym("+"), vec![sym("tc-load"), sym("gc-bytes-alloc")], vec![sym("-"), sym("cur"), sym("ns")]]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_base"]],
                    0,
                    sym("nb")
                ],
                vec![sym("tc-store"), sym("nursery-start"), sym("nb")],
                vec![
                    sym("tc-store"),
                    sym("nursery-end"),
                    vec![sym("call"), "rt_w2s_nursery_soft_init", sym("ns"), sym("nb"), sym("nsz")]
                ],
                vec![sym("hp-set"), sym("nb")],
                vec![sym("hl-set"), vec![sym("tc-load"), sym("nursery-end")]],
                vec![sym("call-void"), "rt_w2p_sym_young_clear"],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_freeze_soft_init",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_const_frozen"]], 0],
                    0
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("call"), "rt_w1s_promote_init_prefix"], 0],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_const_frozen"]],
                    0,
                    1
                ]
            ],
            vec![sym("ret")]
        ]
    ]
}

/// Part 15 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_15() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_freeze_const_globals",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_const_frozen"]], 0],
                    0
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("call"), "rt_w1s_promote_init_prefix"], 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_const_frozen"]],
                        0,
                        1
                    ],
                    vec![sym("call-void"), "rt_w1s_prefault_nursery"],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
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
                    vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                    vec![sym("oe"), sym("i64"), vec![sym("tc-load"), sym("old-end")]],
                    vec![
                        sym("osz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("oe"), sym("os")]],
                            vec![sym("-"), sym("oe"), sym("os")],
                            0
                        ]
                    ],
                    vec![sym("cur"), sym("i64"), vec![sym("sym-addr"), "xa_const_globals_start"]],
                    vec![sym("end"), sym("i64"), vec![sym("sym-addr"), "xa_const_globals_end"]],
                    vec![sym("sr_cur"), sym("i64"), vec![sym("sym-addr"), "rt_static_roots_start"]],
                    vec![sym("sr_end"), sym("i64"), vec![sym("sym-addr"), "rt_static_roots_end"]],
                    vec![sym("tv_addr"), sym("i64"), vec![sym("sym-addr"), "rt_val_t"]],
                    vec![sym("tv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tv_addr")], 0]],
                    vec![
                        sym("has_tv"),
                        sym("b1"),
                        vec![sym("and"), vec![sym("!="), sym("tv"), 0], vec![sym("!="), sym("tv"), 7]]
                    ],
                    vec![
                        sym("bkts0"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("cur"), sym("end")],
                        vec![sym("u<"), sym("sr_cur"), sym("sr_end")],
                        sym("has_tv"),
                        vec![sym("!="), sym("bkts0"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("lp_i"), sym("i64"), vec![sym("sym-addr"), "rt_perm_lock"]],
                            vec![sym("lkp_i"), sym("i64"), vec![sym("+"), sym("tc"), 432]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("lp_i")], 0, 0, 1],
                                vec![sym("if"), sym("ok"), vec![sym("break")]]
                            ],
                            vec![sym("spin-hint")]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("lkp_i")],
                            0,
                            vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("lkp_i")], 0], 1]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("cur"), sym("end")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("v"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("v"), 7]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("tg"), 0], vec![sym("!="), sym("v"), 7]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("fv"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_w1s_freeze_val_nolock",
                                                    sym("v"),
                                                    0,
                                                    sym("ns"),
                                                    sym("nsz"),
                                                    sym("os"),
                                                    sym("osz")
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("fv"), sym("v")],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("fv")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 8]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("sr_cur"), sym("sr_end")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("sv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sr_cur")], 0]],
                                    vec![sym("stg"), sym("i64"), vec![sym("and"), sym("sv"), 7]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("stg"), 0], vec![sym("!="), sym("sv"), 7]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("fsv"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_w1s_freeze_val_nolock",
                                                    sym("sv"),
                                                    0,
                                                    sym("ns"),
                                                    sym("nsz"),
                                                    sym("os"),
                                                    sym("osz")
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("fsv"), sym("sv")],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sr_cur")], 0, sym("fsv")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("sr_cur"), vec![sym("+"), sym("sr_cur"), 8]]
                        ],
                        vec![
                            sym("if"),
                            sym("has_tv"),
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ftv"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_w1s_freeze_val_nolock",
                                            sym("tv"),
                                            0,
                                            sym("ns"),
                                            sym("nsz"),
                                            sym("os"),
                                            sym("osz")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("ftv"), sym("tv")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tv_addr")], 0, sym("ftv")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("bkts0"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("bend0"), sym("i64"), vec![sym("+"), sym("bkts0"), 131072]],
                                    vec![sym("bp0"), sym("i64"), sym("bkts0")]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("u<"), sym("bp0"), sym("bend0")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("sc0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp0")], 0]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("sc0"), 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("pa0"), sym("i64"), sym("bp0")]],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("!="), sym("sc0"), 0],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("snxt0"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("sc0"), 24]], 0]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("or"),
                                                                vec![sym("u<"), vec![sym("-"), sym("sc0"), sym("ns")], sym("nsz")],
                                                                vec![sym("u<"), vec![sym("-"), sym("sc0"), sym("os")], sym("osz")]
                                                            ],
                                                            vec![
                                                                sym("let*"),
                                                                vec![
                                                                    vec![
                                                                        sym("fv0"),
                                                                        sym("i64"),
                                                                        vec![
                                                                            sym("call"),
                                                                            "rt_w1s_freeze_val_nolock",
                                                                            vec![sym("or"), sym("sc0"), 5],
                                                                            0,
                                                                            sym("ns"),
                                                                            sym("nsz"),
                                                                            sym("os"),
                                                                            sym("osz")
                                                                        ]
                                                                    ],
                                                                    vec![sym("mv0"), sym("i64"), vec![sym("and"), sym("fv0"), -8]]
                                                                ],
                                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pa0")], 0, sym("mv0")],
                                                                vec![
                                                                    sym("store"),
                                                                    sym("i64"),
                                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("mv0"), 24]],
                                                                    0,
                                                                    sym("snxt0")
                                                                ],
                                                                vec![sym("set!"), sym("pa0"), vec![sym("+"), sym("mv0"), 24]]
                                                            ],
                                                            vec![sym("set!"), sym("pa0"), vec![sym("+"), sym("sc0"), 24]]
                                                        ],
                                                        vec![sym("set!"), sym("sc0"), sym("snxt0")]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("bp0"), vec![sym("+"), sym("bp0"), 8]]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("lkp_i")],
                            0,
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("lkp_i")], 0], -2]
                        ],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lp_i")], 0, 0]
                    ]
                ],
                vec![sym("call-void"), "rt_w1s_fwd_all_roots"],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("has_heap_sym"), sym("i64"), 0],
                        vec![sym("prev_addr"), sym("i64"), vec![sym("+"), sym("tc"), 104]],
                        vec![sym("sym_cur"), sym("i64"), vec![sym("tc-load"), sym("weak-sym-head")]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("sym_cur"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("nxt"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("sym_cur"), 24]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u<"), vec![sym("-"), sym("sym_cur"), sym("ns")], sym("nsz")],
                                    vec![sym("u<"), vec![sym("-"), sym("sym_cur"), sym("os")], sym("osz")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("hdr"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sym_cur")], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("moved"), sym("i64"), vec![sym("-"), sym("hdr"), 1]]],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev_addr")], 0, sym("moved")],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("moved"), 24]],
                                                0,
                                                sym("nxt")
                                            ],
                                            vec![sym("set!"), sym("prev_addr"), vec![sym("+"), sym("moved"), 24]]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("has_heap_sym"), 1],
                                            vec![sym("set!"), sym("prev_addr"), vec![sym("+"), sym("sym_cur"), 24]]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("prev_addr"), vec![sym("+"), sym("sym_cur"), 24]]
                            ],
                            vec![sym("set!"), sym("sym_cur"), sym("nxt")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                0
                            ],
                            0
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("bkts"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                                ],
                                vec![sym("bend"), sym("i64"), vec![sym("+"), sym("bkts"), 131072]],
                                vec![sym("bp"), sym("i64"), sym("bkts")]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("u<"), sym("bp"), sym("bend")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("sc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp")], 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("sc"), 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("pa"), sym("i64"), sym("bp")]],
                                            vec![
                                                sym("while"),
                                                vec![sym("!="), sym("sc"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("snxt"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("sc"), 24]], 0]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("u<"), vec![sym("-"), sym("sc"), sym("ns")], sym("nsz")],
                                                            vec![sym("u<"), vec![sym("-"), sym("sc"), sym("os")], sym("osz")]
                                                        ],
                                                        vec![
                                                            sym("let"),
                                                            vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 0]]],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0],
                                                                vec![
                                                                    sym("let"),
                                                                    vec![vec![sym("moved"), sym("i64"), vec![sym("-"), sym("hdr"), 1]]],
                                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pa")], 0, sym("moved")],
                                                                    vec![
                                                                        sym("store"),
                                                                        sym("i64"),
                                                                        vec![sym("i64->ptr"), vec![sym("+"), sym("moved"), 24]],
                                                                        0,
                                                                        sym("snxt")
                                                                    ],
                                                                    vec![sym("set!"), sym("pa"), vec![sym("+"), sym("moved"), 24]]
                                                                ],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![sym("set!"), sym("has_heap_sym"), 1],
                                                                    vec![sym("set!"), sym("pa"), vec![sym("+"), sym("sc"), 24]]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![sym("set!"), sym("pa"), vec![sym("+"), sym("sc"), 24]]
                                                    ],
                                                    vec![sym("set!"), sym("sc"), sym("snxt")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("bp"), vec![sym("+"), sym("bp"), 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("has_heap_sym"), 0],
                                vec![sym("call-void"), "rt_w2p_sym_young_clear"]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_const_frozen"]],
                    0,
                    1
                ]
            ]
        ]
    ]
}

/// Part 16 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 6 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_16() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_sigaction_ign_pipe",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("sa"), sym("ptr"), vec![sym("alloca"), 32]]],
                vec![sym("memset"), sym("sa"), 0, 32],
                vec![sym("store"), sym("i64"), sym("sa"), 0, 1],
                vec![sym("sys-void"), sym("rt_sigaction"), 13, vec![sym("ptr->i64"), sym("sa")], 0, 8]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_sig_dfl_child",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("apple"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("sa"), sym("ptr"), vec![sym("alloca"), 32]]],
                        vec![sym("memset"), sym("sa"), 0, 32],
                        vec![sym("sys-void"), sym("rt_sigaction"), 13, vec![sym("ptr->i64"), sym("sa")], 0, 8],
                        vec![sym("sys-void"), sym("rt_sigaction"), 25, vec![sym("ptr->i64"), sym("sa")], 0, 8]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_init_main_stk",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("lim"), sym("i64"), vec![sym("call"), "rt_pal_stack_limit"]]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_main_stk_limit"]],
                            0,
                            sym("lim")
                        ],
                        vec![sym("tc-store"), sym("stack-limit"), sym("lim")],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("rlim"), sym("ptr"), vec![sym("alloca"), 16]],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![sym("sys"), sym("getrlimit"), 3, vec![sym("ptr->i64"), sym("rlim")]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("rc"), 0], vec![sym("ret")]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("slim0"), sym("i64"), vec![sym("load"), sym("i64"), sym("rlim"), 0]],
                                vec![
                                    sym("slim"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("u>"), sym("slim0"), 1073741824], 1073741824, sym("slim0")]
                                ],
                                vec![
                                    sym("envp"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_envp"]], 0]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("envp")], 0], 0],
                                vec![sym("set!"), sym("envp"), vec![sym("+"), sym("envp"), 8]]
                            ],
                            vec![sym("set!"), sym("envp"), vec![sym("+"), sym("envp"), 8]],
                            vec![
                                sym("let"),
                                vec![vec![sym("execfn"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("=="), 1, 1],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("atype"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("envp")], 0]],
                                            vec![sym("aval"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("envp")], 8]]
                                        ],
                                        vec![sym("set!"), sym("envp"), vec![sym("+"), sym("envp"), 16]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("atype"), 31],
                                            vec![sym("progn"), vec![sym("set!"), sym("execfn"), sym("aval")], vec![sym("break")]]
                                        ],
                                        vec![sym("if"), vec![sym("=="), sym("atype"), 0], vec![sym("break")]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("top"), sym("i64"), 0]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("execfn"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("p"), sym("i64"), sym("execfn")]],
                                                vec![
                                                    sym("while"),
                                                    vec![
                                                        sym("!="),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], 0]],
                                                        0
                                                    ],
                                                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                                                ],
                                                vec![sym("set!"), sym("top"), vec![sym("+"), sym("p"), 1]]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("top"),
                                            vec![
                                                sym("+"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argv"]], 0],
                                                vec![sym("+"), vec![sym("shr"), sym("slim"), 2], 16384]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("top"), vec![sym("and"), vec![sym("+"), sym("top"), 4103], -4096]],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("bot"), sym("i64"), vec![sym("-"), sym("top"), sym("slim")]],
                                            vec![
                                                sym("rsv"),
                                                sym("i64"),
                                                vec![sym("if"), vec![sym("u<"), sym("slim"), 1048576], vec![sym("shr"), sym("slim"), 2], 262144]
                                            ],
                                            vec![sym("lim"), sym("i64"), vec![sym("+"), sym("bot"), sym("rsv")]],
                                            vec![
                                                sym("argv0"),
                                                sym("i64"),
                                                vec![
                                                    sym("-"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argv"]], 0],
                                                    8
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("u<"), sym("lim"), sym("argv0")],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_main_stk_limit"]],
                                                    0,
                                                    sym("lim")
                                                ],
                                                vec![sym("tc-store"), sym("stack-limit"), sym("lim")]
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
            sym("routine"),
            "rt_b_cli_args",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 1],
            vec![
                sym("ret"),
                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_user_cli_list"]], 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_argv",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 1],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("argc"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argc"]], 0]
                    ],
                    vec![
                        sym("argv_base"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argv"]], 0]
                    ],
                    vec![sym("i"), sym("i64"), vec![sym("-"), sym("argc"), 1]],
                    vec![sym("acc"), sym("val"), vec![None]]
                ],
                vec![
                    sym("while"),
                    vec![sym(">="), sym("i"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("cstr"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("argv_base")], sym("i"), 8, 0]
                            ],
                            vec![sym("s"), sym("val"), vec![sym("call"), "rt_w1s_str_from_cstr", sym("cstr")]]
                        ],
                        vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("s"), sym("acc")]],
                        vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_time_ns",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 1],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("tot"), sym("i64"), vec![sym("call"), "rt_pal_clock_ns"]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">="), sym("tot"), 0],
                                vec![sym("=="), vec![sym("sar"), vec![sym("shl"), sym("tot"), 3], 3], sym("tot")]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("tot"), 3]]]
                        ],
                        vec![sym("ret"), vec![sym("call-rt"), "rt_u64_to_val", sym("tot")]]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![sym("sys"), sym("clock_gettime"), 1, vec![sym("ptr->i64"), sym("ts")]]
                            ],
                            vec![sym("sec"), sym("i64"), vec![sym("load"), sym("i64"), sym("ts"), 0]],
                            vec![sym("nsec"), sym("i64"), vec![sym("load"), sym("i64"), sym("ts"), 8]],
                            vec![sym("tot"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("sec"), 1000000000], sym("nsec")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">="), sym("tot"), 0],
                                vec![sym("=="), vec![sym("sar"), vec![sym("shl"), sym("tot"), 3], 3], sym("tot")]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("tot"), 3]]]
                        ],
                        vec![sym("ret"), vec![sym("call-rt"), "rt_u64_to_val", sym("tot")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_wall_seconds",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 1],
            vec![
                sym("let"),
                vec![vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]]],
                vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                vec![sym("store"), sym("i64"), sym("ts"), 8, 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![sym("sys"), sym("clock_gettime"), 0, vec![sym("ptr->i64"), sym("ts")]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), vec![sym("fix-word"), -8]]],
                    vec![
                        sym("let"),
                        vec![vec![sym("sec"), sym("i64"), vec![sym("load"), sym("i64"), sym("ts"), 0]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">="), sym("sec"), 0],
                                vec![sym("=="), vec![sym("sar"), vec![sym("shl"), sym("sec"), 3], 3], sym("sec")]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("sec"), 3]]]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), -8]]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 17 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: bounded old-gen VA ring cap helpers.
// local
fn xa_air_rt_w1s_gc_arena_routines_b_part_17() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_env_old_va_cap",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("envp"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_envp"]], 0]
                    ],
                    vec![sym("idx"), sym("i64"), 0]
                ],
                vec![sym("if"), vec![sym("=="), sym("envp"), 0], vec![sym("ret"), -1]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ent"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("envp")], sym("idx"), 8, 0]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("ent"), 0], vec![sym("ret"), -1]],
                        vec![
                            sym("let"),
                            vec![vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("ent")]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 0]], 65],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 1]], 76],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 2]], 73],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 3]], 69],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 4]], 78],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 5]], 95],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 6]], 79],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 7]], 76],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 8]], 68],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 9]], 95],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 10]], 86],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 11]], 65],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 12]], 95],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 13]], 67],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 14]], 65],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 15]], 80],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 16]], 61]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("k"), sym("i64"), 17],
                                        vec![sym("v"), sym("i64"), 0],
                                        vec![sym("ndig"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("=="), 1, 1],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("ch"),
                                                    sym("i64"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), sym("k")]]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("=="), sym("ch"), 0], vec![sym("break")]],
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym("<"), sym("ch"), 48], vec![sym(">"), sym("ch"), 57]],
                                                vec![sym("progn"), vec![sym("set!"), sym("ndig"), 0], vec![sym("break")]]
                                            ],
                                            vec![sym("set!"), sym("ndig"), vec![sym("+"), sym("ndig"), 1]],
                                            vec![
                                                sym("if"),
                                                vec![sym("u<"), sym("v"), 1073741824],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("nv"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("+"),
                                                                vec![sym("+"), vec![sym("shl"), sym("v"), 3], vec![sym("shl"), sym("v"), 1]],
                                                                vec![sym("-"), sym("ch"), 48]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("set!"),
                                                        sym("v"),
                                                        vec![sym("if"), vec![sym("u>"), sym("nv"), 1073741824], 1073741824, sym("nv")]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("ndig"), 0],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("v"), 0],
                                            vec![sym("ret"), 0],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("v0"), sym("i64"), vec![sym("if"), vec![sym("u<"), sym("v"), 65536], 65536, sym("v")]],
                                                    vec![
                                                        sym("v1"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), vec![sym("arch-id")], 1],
                                                            vec![sym("and"), vec![sym("+"), sym("v0"), 16383], -16384],
                                                            vec![sym("and"), vec![sym("+"), sym("v0"), 4095], -4096]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("ret"), vec![sym("if"), vec![sym("u>"), sym("v1"), 1073741824], 1073741824, sym("v1")]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]]
                    ]
                ],
                vec![sym("ret"), -1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_ring_cap",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym(">"), vec![sym("call"), "rt_w1s_max_heap_cap"], 0], vec![sym("ret"), 0]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rl"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![
                        sym("as_inf"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("sys"), sym("prlimit64"), 0, 9, 0, vec![sym("ptr->i64"), sym("rl")]], 0],
                            vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), sym("rl"), 0], -1], 1, 0],
                            0
                        ]
                    ],
                    vec![
                        sym("da_inf"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("as_inf"), 0],
                                vec![sym("=="), vec![sym("sys"), sym("prlimit64"), 0, 2, 0, vec![sym("ptr->i64"), sym("rl")]], 0]
                            ],
                            vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), sym("rl"), 0], -1], 1, 0],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("da_inf"), 0], vec![sym("ret"), 0]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("ev"), sym("i64"), vec![sym("call"), "rt_w1s_env_old_va_cap"]]],
                vec![sym("if"), vec![sym(">="), sym("ev"), 0], vec![sym("ret"), sym("ev")]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("semi"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_semi_size"]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("semi"), 0], vec![sym("u>="), sym("semi"), 33554432]],
                    vec![sym("ret"), 1073741824]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("scaled"), sym("i64"), vec![sym("shl"), sym("semi"), 4]],
                        vec![
                            sym("c0"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u<"), sym("scaled"), 4194304], 4194304, sym("scaled")]
                        ],
                        vec![
                            sym("c1"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("arch-id")], 1],
                                vec![sym("and"), vec![sym("+"), sym("c0"), 16383], -16384],
                                vec![sym("and"), vec![sym("+"), sym("c0"), 4095], -4096]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("if"), vec![sym("u>"), sym("c1"), 1073741824], 1073741824, sym("c1")]]
                ]
            ]
        ]
    ]
}

/// Assembles the gc-arena-routines-b Alien-S v2 routine bundle by appending its 17 decomposed parts.
pub fn xa_air_rt_w1s_gc_arena_routines_b() -> Val {
    append(
        xa_air_rt_w1s_gc_arena_routines_b_part_01(),
        xa_air_rt_w1s_gc_arena_routines_b_part_02(),
        xa_air_rt_w1s_gc_arena_routines_b_part_03(),
        xa_air_rt_w1s_gc_arena_routines_b_part_04(),
        xa_air_rt_w1s_gc_arena_routines_b_part_05(),
        xa_air_rt_w1s_gc_arena_routines_b_part_06(),
        xa_air_rt_w1s_gc_arena_routines_b_part_07(),
        xa_air_rt_w1s_gc_arena_routines_b_part_08(),
        xa_air_rt_w1s_gc_arena_routines_b_part_09(),
        xa_air_rt_w1s_gc_arena_routines_b_part_10(),
        xa_air_rt_w1s_gc_arena_routines_b_part_11(),
        xa_air_rt_w1s_gc_arena_routines_b_part_12(),
        xa_air_rt_w1s_gc_arena_routines_b_part_13(),
        xa_air_rt_w1s_gc_arena_routines_b_part_14(),
        xa_air_rt_w1s_gc_arena_routines_b_part_15(),
        xa_air_rt_w1s_gc_arena_routines_b_part_16(),
        xa_air_rt_w1s_gc_arena_routines_b_part_17()
    )
}

/// Part 1 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 5 routines.
// local
fn xa_air_rt_w1s_lisp_io_routines_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_str_join_rev",
            vec![vec![sym("rchunks"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("rchunks")], 7],
                vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("tot"), sym("i64"), 0],
                    vec![sym("cnt"), sym("i64"), 0],
                    vec![sym("cur"), sym("val"), sym("rchunks")]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("s"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                    8
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("tot"),
                            vec![
                                sym("+"),
                                sym("tot"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                                    8
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                16
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("cnt"), 1],
                    vec![
                        sym("ret"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("rchunks")], 1]],
                            8
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("<="), sym("tot"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("tot")]],
                        vec![sym("wp"), sym("i64"), sym("tot")],
                        vec![sym("c2"), sym("val"), sym("rchunks")]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("c2")], 7], 1],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("s"),
                                    sym("val"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("c2")], 1]],
                                        8
                                    ]
                                ],
                                vec![sym("so"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                                vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 8]]
                            ],
                            vec![sym("set!"), sym("wp"), vec![sym("-"), sym("wp"), sym("slen")]],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("slen"), 0],
                                vec![
                                    sym("memcpy"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16, sym("wp")]
                                    ],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("so"), 16]],
                                    sym("slen")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("c2"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("c2")], 1]],
                                    16
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_pl_unesc",
            vec![vec![sym("src"), sym("val")], vec![sym("beg"), sym("i64")], vec![sym("end_i"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("raw_len"), sym("i64"), vec![sym("-"), sym("end_i"), sym("beg")]],
                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("raw_len")]],
                    vec![
                        sym("si"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("src")], 2], 16]
                    ],
                    vec![
                        sym("di"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                    ],
                    vec![sym("i"), sym("i64"), sym("beg")],
                    vec![sym("wp"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("end_i")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("si")], sym("i")]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("c"), 92], vec![sym("<"), sym("i"), sym("end_i")]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ec"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("si")], sym("i")]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("ec"), 110],
                                    vec![sym("set!"), sym("c"), 10],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("ec"), 116],
                                        vec![sym("set!"), sym("c"), 9],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("ec"), 114],
                                            vec![sym("set!"), sym("c"), 13],
                                            vec![sym("set!"), sym("c"), sym("ec")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("di")],
                            sym("wp"),
                            vec![sym("trunc"), sym("i8"), sym("c")]
                        ],
                        vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 1]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("oo")], 8, sym("wp")],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                        sym("wp"),
                        vec![sym("trunc"), sym("i8"), 0]
                    ]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_pl_is_fl",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<="), sym("n"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![
                    vec![sym("i"), sym("i64"), 0],
                    vec![
                        sym("c0"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], 0]]
                    ],
                    vec![sym("has_dot_exp"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("c0"), 45], vec![sym("=="), sym("c0"), 43]],
                    vec![sym("set!"), sym("i"), 1]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("d0"), sym("i64"), sym("i")]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("d"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("i")]
                                        ],
                                        48
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("d"), 0], vec![sym(">"), sym("d"), 9]],
                                vec![sym("break")]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("i"), sym("d0")], vec![sym("ret"), 0]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("<"), sym("i"), sym("n")],
                            vec![
                                sym("=="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("i")]
                                ],
                                46
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                            vec![
                                sym("let"),
                                vec![vec![sym("d1"), sym("i64"), sym("i")]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("n")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("d"),
                                                sym("i64"),
                                                vec![
                                                    sym("-"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("i")]
                                                    ],
                                                    48
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("<"), sym("d"), 0], vec![sym(">"), sym("d"), 9]],
                                            vec![sym("break")]
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("i"), sym("d1")], vec![sym("ret"), 0]],
                                vec![sym("set!"), sym("has_dot_exp"), 1]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("<"), sym("i"), sym("n")],
                            vec![
                                sym("=="),
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("i")]
                                    ],
                                    32
                                ],
                                101
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                            vec![sym("if"), vec![sym(">="), sym("i"), sym("n")], vec![sym("ret"), 0]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ec"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("i")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("ec"), 45], vec![sym("=="), sym("ec"), 43]],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("d2"), sym("i64"), sym("i")]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("n")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("d"),
                                                sym("i64"),
                                                vec![
                                                    sym("-"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("i")]
                                                    ],
                                                    48
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("<"), sym("d"), 0], vec![sym(">"), sym("d"), 9]],
                                            vec![sym("break")]
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("i"), sym("d2")], vec![sym("ret"), 0]],
                                vec![sym("set!"), sym("has_dot_exp"), 1]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("i"), sym("n")], vec![sym("!="), sym("has_dot_exp"), 0]],
                        vec![sym("ret"), 1],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_pl_cache_syms",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("s0"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_quote"]]
                    ],
                    vec![
                        sym("s1"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_qq"]]
                    ],
                    vec![
                        sym("s2"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_unq"]]
                    ],
                    vec![
                        sym("s3"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_unqs"]]
                    ],
                    vec![
                        sym("s4"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_dot"]]
                    ],
                    vec![
                        sym("s5"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_veclit"]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69752]],
                    0,
                    sym("s0")
                ],
                vec![
                    sym("store"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69760]],
                    0,
                    sym("s1")
                ],
                vec![
                    sym("store"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69768]],
                    0,
                    sym("s2")
                ],
                vec![
                    sym("store"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69776]],
                    0,
                    sym("s3")
                ],
                vec![
                    sym("store"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69784]],
                    0,
                    sym("s4")
                ],
                vec![
                    sym("store"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69792]],
                    0,
                    sym("s5")
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_pl_err",
            vec![vec![sym("msg"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("let"),
                vec![vec![sym("av"), sym("ptr"), vec![sym("alloca"), 8]]],
                vec![sym("store"), sym("val"), sym("av"), 0, sym("msg")],
                vec![sym("call-void"), "rt_b_error", 1, sym("av")],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Part 2 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_lisp_io_routines_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_pl_err_suffix",
            vec![
                vec![sym("src"), sym("val")],
                vec![sym("idx_in"), sym("i64")],
                vec![sym("slen"), sym("i64")],
                vec![sym("msg"), sym("val")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("let"),
                vec![
                    vec![sym("idx"), sym("i64"), sym("idx_in")],
                    vec![sym("delim_p"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w1s_pl_delim"]]],
                    vec![sym("is_sb"), sym("b1"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("idx"), sym("slen")],
                    vec![sym("if"), sym("is_sb"), vec![sym("call-void"), "rt_w1s_sb_tick"]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("base_p"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("src")], 2], 16]
                            ],
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("base_p")], sym("idx")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("c"), 59],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("nl"),
                                        sym("i64"),
                                        vec![
                                            sym("sar"),
                                            vec![
                                                sym("val->i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_w1d_find_byte_short",
                                                    vec![sym("i64->ptr"), sym("base_p")],
                                                    vec![sym("+"), sym("idx"), 1],
                                                    sym("slen"),
                                                    10
                                                ]
                                            ],
                                            3
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("idx"),
                                    vec![sym("if"), vec![sym("<"), sym("nl"), 0], sym("slen"), vec![sym("+"), sym("nl"), 1]]
                                ],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("c"), 34], vec![sym("=="), sym("c"), 124]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("term"), sym("i64"), sym("c")],
                                    vec![sym("j"), sym("i64"), vec![sym("+"), sym("idx"), 1]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), sym("slen")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("ch"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("base_p")], sym("j")]
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("=="), sym("ch"), sym("term")], vec![sym("break")]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("ch"), 92],
                                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 2]],
                                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("j"), sym("slen")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("term"), 34],
                                            vec![sym("call-void"), "rt_w1s_pl_err", vec![sym("data"), "rt_d_w1s_pl_ustr"]],
                                            vec![sym("call-void"), "rt_w1s_pl_err", vec![sym("data"), "rt_d_w1s_pl_ubar"]]
                                        ],
                                        vec![sym("ret")]
                                    ]
                                ],
                                vec![sym("set!"), sym("idx"), vec![sym("+"), sym("j"), 1]],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("c"), 44],
                                vec![sym("<"), vec![sym("+"), sym("idx"), 1], sym("slen")],
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("base_p")], vec![sym("+"), sym("idx"), 1]]
                                    ],
                                    64
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 2]],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("delim_p")], sym("c")]
                                ],
                                0
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("idx"), sym("slen")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ch"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("base_p")], sym("idx")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("delim_p")], sym("ch")]
                                        ],
                                        0
                                    ],
                                    vec![sym("break")]
                                ],
                                vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_w1s_pl_err", sym("msg")],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Part 3 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: oversized `rt_w1s_parse_lisp_core` factored via xa-air-rt-w1s-rt-w1s-parse-lisp-core-form.
// local
fn xa_air_rt_w1s_lisp_io_routines_part_03() -> Val {
    vec![xa_air_rt_w1s_rt_w1s_parse_lisp_core_form()]
}

/// Part 4 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 8 routines.
// local
fn xa_air_rt_w1s_lisp_io_routines_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_parse_lisp",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), vec![sym("entry"), "rt_parse_lisp_val"]],
            vec![sym("tailcall"), "rt_w1s_parse_lisp_core", sym("s"), 1]
        ],
        vec![
            sym("routine"),
            "rt_parse_lisp",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("tailcall"), "rt_w1s_parse_lisp_core", sym("s"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1s_spaces",
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("if"), vec![sym("<="), sym("n"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
            vec![
                sym("let"),
                vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("n")]]],
                vec![
                    sym("memset"),
                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]],
                    32,
                    sym("n")
                ],
                vec![sym("ret"), sym("s")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_list_len",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("v")]], vec![sym("n"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1],
                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]],
                    vec![
                        sym("set!"),
                        sym("cur"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_proper_list_p",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1],
                    vec![
                        sym("set!"),
                        sym("cur"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("cur"), 7], 1, 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_args_list",
            vec![vec![sym("forms"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("forms")], 7],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("args"), sym("val"), vec![sym("call"), "rt_b_car", sym("forms")]],
                    vec![sym("rest"), sym("val"), vec![sym("call"), "rt_b_cdr", sym("forms")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("val->i64"), sym("rest")], 7],
                        vec![sym("=="), vec![sym("call"), "rt_w1s_proper_list_p", sym("args")], 0]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_cli_args"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("ret"), sym("args")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_fmt_prog_push_rev",
            vec![
                vec![sym("items"), sym("val")],
                vec![sym("ind"), sym("i64")],
                vec![sym("sep"), sym("val")],
                vec![sym("stk"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("r"), sym("val"), vec![sym("call"), "rt_b_reverse", sym("items")]],
                    vec![sym("acc"), sym("val"), sym("stk")]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("r")], 7], 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("itm"), sym("val"), vec![sym("call"), "rt_b_car", sym("r")]],
                            vec![
                                sym("job_val"),
                                sym("val"),
                                vec![sym("call"), "rt_b_cons", sym("itm"), vec![sym("fix-word"), vec![sym("shl"), sym("ind"), 3]]]
                            ],
                            vec![
                                sym("job"),
                                sym("val"),
                                vec![sym("call"), "rt_b_cons", vec![sym("i64->val"), 8], sym("job_val")]
                            ],
                            vec![
                                sym("sep_val"),
                                sym("val"),
                                vec![sym("call"), "rt_b_cons", sym("sep"), vec![sym("i64->val"), 0]]
                            ],
                            vec![
                                sym("sep_job"),
                                sym("val"),
                                vec![sym("call"), "rt_b_cons", vec![sym("i64->val"), 0], sym("sep_val")]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("acc"),
                            vec![
                                sym("call"),
                                "rt_b_cons",
                                sym("sep_job"),
                                vec![sym("call"), "rt_b_cons", sym("job"), sym("acc")]
                            ]
                        ],
                        vec![sym("set!"), sym("r"), vec![sym("call"), "rt_b_cdr", sym("r")]]
                    ]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_fmt_flat_list",
            vec![vec![sym("xs"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("acc"), sym("val"), vec![None]], vec![sym("cur"), sym("val"), sym("xs")]],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("el"), sym("val"), vec![sym("call"), "rt_b_car", sym("cur")]],
                            vec![sym("s"), sym("val"), vec![sym("call-rt"), "rt_b_format_sexp", sym("el")]],
                            vec![sym("nxt"), sym("val"), vec![sym("call"), "rt_b_cdr", sym("cur")]]
                        ],
                        vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("s"), sym("acc")]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("nxt")], 7], 1],
                            vec![
                                sym("set!"),
                                sym("acc"),
                                vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_sp"], sym("acc")]
                            ]
                        ],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1s_str_join_rev", sym("acc")]
            ]
        ]
    ]
}

/// Part 5 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_lisp_io_routines_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_fmt_one_form",
            vec![vec![sym("form"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("k_defun"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_defun_k"]]
                    ],
                    vec![
                        sym("k_let"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_let_k"]]
                    ],
                    vec![
                        sym("k_if"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_if_k"]]
                    ],
                    vec![
                        sym("k_list"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_list_k"]]
                    ],
                    vec![
                        sym("k_catch"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_catch_k"]]
                    ],
                    vec![
                        sym("k_while"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_while_k"]]
                    ],
                    vec![
                        sym("k_progn"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_progn_k"]]
                    ],
                    vec![
                        sym("k_and"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_and_k"]]
                    ],
                    vec![
                        sym("k_or"),
                        sym("val"),
                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "rt_d_w1s_or_k"]]
                    ],
                    vec![
                        sym("init_pair"),
                        sym("val"),
                        vec![sym("call"), "rt_b_cons", sym("form"), vec![sym("i64->val"), 0]]
                    ],
                    vec![
                        sym("init_job"),
                        sym("val"),
                        vec![sym("call"), "rt_b_cons", vec![sym("i64->val"), 8], sym("init_pair")]
                    ],
                    vec![sym("stk"), sym("val"), vec![sym("call"), "rt_b_cons", sym("init_job"), vec![None]]],
                    vec![sym("out"), sym("val"), vec![None]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("stk")], 7], 1],
                    vec![sym("call-void"), "rt_w1s_sb_tick"],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("top"), sym("val"), vec![sym("call"), "rt_b_car", sym("stk")]],
                            vec![sym("rem"), sym("val"), vec![sym("call"), "rt_b_cdr", sym("stk")]],
                            vec![
                                sym("tag"),
                                sym("i64"),
                                vec![sym("sar"), vec![sym("val->i64"), vec![sym("call"), "rt_b_car", sym("top")]], 3]
                            ],
                            vec![sym("payload"), sym("val"), vec![sym("call"), "rt_b_cdr", sym("top")]],
                            vec![sym("v"), sym("val"), vec![sym("call"), "rt_b_car", sym("payload")]],
                            vec![
                                sym("ind"),
                                sym("i64"),
                                vec![sym("sar"), vec![sym("val->i64"), vec![sym("call"), "rt_b_cdr", sym("payload")]], 3]
                            ]
                        ],
                        vec![sym("set!"), sym("stk"), sym("rem")],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tag"), 0],
                            vec![sym("set!"), sym("out"), vec![sym("call"), "rt_b_cons", sym("v"), sym("out")]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("v")], 7], 1],
                                    vec![sym("=="), vec![sym("call"), "rt_w1s_proper_list_p", sym("v")], 0]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("out"),
                                    vec![sym("call"), "rt_b_cons", vec![sym("call-rt"), "rt_b_format_sexp", sym("v")], sym("out")]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("hd"), sym("val"), vec![sym("call"), "rt_b_car", sym("v")]],
                                        vec![sym("n"), sym("i64"), vec![sym("call"), "rt_w1s_list_len", sym("v")]],
                                        vec![sym("handled"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), vec![sym("val->i64"), sym("hd")], vec![sym("val->i64"), sym("k_defun")]],
                                            vec![sym(">="), sym("n"), 4]
                                        ],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("nm"),
                                                    sym("val"),
                                                    vec![sym("call-rt"), "rt_b_format_sexp", vec![sym("call"), "rt_b_cadr", sym("v")]]
                                                ],
                                                vec![sym("ps"), sym("val"), vec![sym("call"), "rt_b_cadr", vec![sym("call"), "rt_b_cdr", sym("v")]]],
                                                vec![
                                                    sym("body"),
                                                    sym("val"),
                                                    vec![sym("call"), "rt_b_cddr", vec![sym("call"), "rt_b_cdr", sym("v")]]
                                                ],
                                                vec![
                                                    sym("pstr"),
                                                    sym("val"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), vec![sym("val->i64"), sym("ps")], 7],
                                                        vec![sym("data"), "rt_d_w1s_fp_empty_p"],
                                                        vec![sym("call-rt"), "rt_b_format_sexp", sym("ps")]
                                                    ]
                                                ],
                                                vec![
                                                    sym("hdr"),
                                                    sym("val"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_str_append2",
                                                        vec![
                                                            sym("call"),
                                                            "rt_str_append2",
                                                            vec![sym("data"), "rt_d_lparen"],
                                                            vec![sym("data"), "rt_d_w1s_fp_defun_p"]
                                                        ],
                                                        vec![
                                                            sym("call"),
                                                            "rt_str_append2",
                                                            sym("nm"),
                                                            vec![sym("call"), "rt_str_append2", vec![sym("data"), "rt_d_sp"], sym("pstr")]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("bflat"), sym("val"), vec![sym("call"), "rt_w1s_fmt_flat_list", sym("body")]],
                                                vec![
                                                    sym("flat"),
                                                    sym("val"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_str_append2",
                                                        sym("hdr"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_str_append2",
                                                            vec![sym("data"), "rt_d_sp"],
                                                            vec![sym("call"), "rt_str_append2", sym("bflat"), vec![sym("data"), "rt_d_rparen"]]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("flen"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("load"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("flat")], 2]],
                                                        8
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("<="), vec![sym("+"), sym("flen"), sym("ind")], 88],
                                                vec![sym("set!"), sym("out"), vec![sym("call"), "rt_b_cons", sym("flat"), sym("out")]],
                                                vec![
                                                    sym("let*"),
                                                    vec![
                                                        vec![sym("nind"), sym("i64"), vec![sym("+"), sym("ind"), 2]],
                                                        vec![
                                                            sym("pad"),
                                                            sym("val"),
                                                            vec![
                                                                sym("call"),
                                                                "rt_str_append2",
                                                                vec![sym("data"), "rt_d_nl"],
                                                                vec![sym("call"), "rt_w1s_spaces", sym("nind")]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("rp_job"),
                                                            sym("val"),
                                                            vec![
                                                                sym("call"),
                                                                "rt_b_cons",
                                                                vec![sym("i64->val"), 0],
                                                                vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_rparen"], vec![sym("i64->val"), 0]]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("set!"),
                                                        sym("stk"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_w1s_fmt_prog_push_rev",
                                                            sym("body"),
                                                            sym("nind"),
                                                            sym("pad"),
                                                            vec![sym("call"), "rt_b_cons", sym("rp_job"), sym("stk")]
                                                        ]
                                                    ],
                                                    vec![sym("set!"), sym("out"), vec![sym("call"), "rt_b_cons", sym("hdr"), sym("out")]]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("handled"), 1]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("handled"), 0],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("flat"), sym("val"), vec![sym("call-rt"), "rt_b_format_sexp", sym("v")]],
                                                vec![
                                                    sym("flen"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("load"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("flat")], 2]],
                                                        8
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("<="), vec![sym("+"), sym("flen"), sym("ind")], 88],
                                                vec![sym("set!"), sym("out"), vec![sym("call"), "rt_b_cons", sym("flat"), sym("out")]],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("rp_job"),
                                                            sym("val"),
                                                            vec![
                                                                sym("call"),
                                                                "rt_b_cons",
                                                                vec![sym("i64->val"), 0],
                                                                vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_rparen"], vec![sym("i64->val"), 0]]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("=="), vec![sym("val->i64"), sym("hd")], vec![sym("val->i64"), sym("k_let")]],
                                                            vec![sym(">="), sym("n"), 3],
                                                            vec![
                                                                sym("=="),
                                                                vec![sym("and"), vec![sym("val->i64"), vec![sym("call"), "rt_b_cadr", sym("v")]], 7],
                                                                1
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("let*"),
                                                            vec![
                                                                vec![sym("bnds"), sym("val"), vec![sym("call"), "rt_b_cadr", sym("v")]],
                                                                vec![sym("body"), sym("val"), vec![sym("call"), "rt_b_cddr", sym("v")]],
                                                                vec![sym("bindind"), sym("i64"), vec![sym("+"), sym("ind"), 6]],
                                                                vec![sym("bodyind"), sym("i64"), vec![sym("+"), sym("ind"), 2]],
                                                                vec![
                                                                    sym("bpad"),
                                                                    sym("val"),
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_str_append2",
                                                                        vec![sym("data"), "rt_d_nl"],
                                                                        vec![sym("call"), "rt_w1s_spaces", sym("bindind")]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("pad"),
                                                                    sym("val"),
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_str_append2",
                                                                        vec![sym("data"), "rt_d_nl"],
                                                                        vec![sym("call"), "rt_w1s_spaces", sym("bodyind")]
                                                                    ]
                                                                ],
                                                                vec![sym("s1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("rp_job"), sym("stk")]],
                                                                vec![
                                                                    sym("s2"),
                                                                    sym("val"),
                                                                    vec![sym("call"), "rt_w1s_fmt_prog_push_rev", sym("body"), sym("bodyind"), sym("pad"), sym("s1")]
                                                                ],
                                                                vec![sym("s3"), sym("val"), vec![sym("call"), "rt_b_cons", sym("rp_job"), sym("s2")]],
                                                                vec![
                                                                    sym("s4"),
                                                                    sym("val"),
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_w1s_fmt_prog_push_rev",
                                                                        vec![sym("call"), "rt_b_cdr", sym("bnds")],
                                                                        sym("bindind"),
                                                                        sym("bpad"),
                                                                        sym("s3")
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("b0"),
                                                                    sym("val"),
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_b_cons",
                                                                        vec![sym("call"), "rt_b_car", sym("bnds")],
                                                                        vec![sym("fix-word"), vec![sym("shl"), sym("bindind"), 3]]
                                                                    ]
                                                                ],
                                                                vec![sym("b0_job"), sym("val"), vec![sym("call"), "rt_b_cons", vec![sym("i64->val"), 8], sym("b0")]]
                                                            ],
                                                            vec![sym("set!"), sym("stk"), vec![sym("call"), "rt_b_cons", sym("b0_job"), sym("s4")]],
                                                            vec![
                                                                sym("set!"),
                                                                sym("out"),
                                                                vec![
                                                                    sym("call"),
                                                                    "rt_b_cons",
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_str_append2",
                                                                        vec![sym("data"), "rt_d_lparen"],
                                                                        vec![sym("data"), "rt_d_w1s_fp_let_p"]
                                                                    ],
                                                                    sym("out")
                                                                ]
                                                            ],
                                                            vec![sym("set!"), sym("handled"), 1]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("=="), sym("handled"), 0],
                                                            vec![sym("=="), vec![sym("val->i64"), sym("hd")], vec![sym("val->i64"), sym("k_if")]],
                                                            vec![sym("or"), vec![sym("=="), sym("n"), 3], vec![sym("=="), sym("n"), 4]]
                                                        ],
                                                        vec![
                                                            sym("let*"),
                                                            vec![
                                                                vec![sym("tst"), sym("val"), vec![sym("call"), "rt_b_cadr", sym("v")]],
                                                                vec![
                                                                    sym("thn"),
                                                                    sym("val"),
                                                                    vec![sym("call"), "rt_b_cadr", vec![sym("call"), "rt_b_cdr", sym("v")]]
                                                                ],
                                                                vec![sym("r3"), sym("val"), vec![sym("call"), "rt_b_cddr", vec![sym("call"), "rt_b_cdr", sym("v")]]],
                                                                vec![
                                                                    sym("pad"),
                                                                    sym("val"),
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_str_append2",
                                                                        vec![sym("data"), "rt_d_nl"],
                                                                        vec![sym("call"), "rt_w1s_spaces", vec![sym("+"), sym("ind"), 2]]
                                                                    ]
                                                                ],
                                                                vec![sym("s1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("rp_job"), sym("stk")]],
                                                                vec![sym("s2"), sym("val"), sym("s1")]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("r3")], 7], 1],
                                                                vec![
                                                                    sym("let*"),
                                                                    vec![
                                                                        vec![
                                                                            sym("alt_job"),
                                                                            sym("val"),
                                                                            vec![
                                                                                sym("call"),
                                                                                "rt_b_cons",
                                                                                vec![sym("i64->val"), 8],
                                                                                vec![
                                                                                    sym("call"),
                                                                                    "rt_b_cons",
                                                                                    vec![sym("call"), "rt_b_car", sym("r3")],
                                                                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("ind"), 2], 3]]
                                                                                ]
                                                                            ]
                                                                        ],
                                                                        vec![
                                                                            sym("pad_job"),
                                                                            sym("val"),
                                                                            vec![
                                                                                sym("call"),
                                                                                "rt_b_cons",
                                                                                vec![sym("i64->val"), 0],
                                                                                vec![sym("call"), "rt_b_cons", sym("pad"), vec![sym("i64->val"), 0]]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("set!"),
                                                                        sym("s2"),
                                                                        vec![
                                                                            sym("call"),
                                                                            "rt_b_cons",
                                                                            sym("pad_job"),
                                                                            vec![sym("call"), "rt_b_cons", sym("alt_job"), sym("s1")]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("let*"),
                                                                vec![
                                                                    vec![
                                                                        sym("thn_job"),
                                                                        sym("val"),
                                                                        vec![
                                                                            sym("call"),
                                                                            "rt_b_cons",
                                                                            vec![sym("i64->val"), 8],
                                                                            vec![
                                                                                sym("call"),
                                                                                "rt_b_cons",
                                                                                sym("thn"),
                                                                                vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("ind"), 2], 3]]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("pad_job"),
                                                                        sym("val"),
                                                                        vec![
                                                                            sym("call"),
                                                                            "rt_b_cons",
                                                                            vec![sym("i64->val"), 0],
                                                                            vec![sym("call"), "rt_b_cons", sym("pad"), vec![sym("i64->val"), 0]]
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("tst_job"),
                                                                        sym("val"),
                                                                        vec![
                                                                            sym("call"),
                                                                            "rt_b_cons",
                                                                            vec![sym("i64->val"), 8],
                                                                            vec![
                                                                                sym("call"),
                                                                                "rt_b_cons",
                                                                                sym("tst"),
                                                                                vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("ind"), 4], 3]]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("set!"),
                                                                    sym("stk"),
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_b_cons",
                                                                        sym("tst_job"),
                                                                        vec![
                                                                            sym("call"),
                                                                            "rt_b_cons",
                                                                            sym("pad_job"),
                                                                            vec![sym("call"), "rt_b_cons", sym("thn_job"), sym("s2")]
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("set!"),
                                                                    sym("out"),
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_b_cons",
                                                                        vec![
                                                                            sym("call"),
                                                                            "rt_str_append2",
                                                                            vec![sym("data"), "rt_d_lparen"],
                                                                            vec![sym("data"), "rt_d_w1s_fp_if_p"]
                                                                        ],
                                                                        sym("out")
                                                                    ]
                                                                ],
                                                                vec![sym("set!"), sym("handled"), 1]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("=="), sym("handled"), 0],
                                                            vec![sym("=="), vec![sym("val->i64"), sym("hd")], vec![sym("val->i64"), sym("k_while")]],
                                                            vec![sym(">="), sym("n"), 3]
                                                        ],
                                                        vec![
                                                            sym("let*"),
                                                            vec![
                                                                vec![sym("wcond"), sym("val"), vec![sym("call"), "rt_b_cadr", sym("v")]],
                                                                vec![sym("body"), sym("val"), vec![sym("call"), "rt_b_cddr", sym("v")]],
                                                                vec![sym("nind"), sym("i64"), vec![sym("+"), sym("ind"), 2]],
                                                                vec![
                                                                    sym("pad"),
                                                                    sym("val"),
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_str_append2",
                                                                        vec![sym("data"), "rt_d_nl"],
                                                                        vec![sym("call"), "rt_w1s_spaces", sym("nind")]
                                                                    ]
                                                                ],
                                                                vec![sym("s1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("rp_job"), sym("stk")]],
                                                                vec![
                                                                    sym("s2"),
                                                                    sym("val"),
                                                                    vec![sym("call"), "rt_w1s_fmt_prog_push_rev", sym("body"), sym("nind"), sym("pad"), sym("s1")]
                                                                ],
                                                                vec![
                                                                    sym("cjob"),
                                                                    sym("val"),
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_b_cons",
                                                                        vec![sym("i64->val"), 8],
                                                                        vec![
                                                                            sym("call"),
                                                                            "rt_b_cons",
                                                                            sym("wcond"),
                                                                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("ind"), 7], 3]]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![sym("set!"), sym("stk"), vec![sym("call"), "rt_b_cons", sym("cjob"), sym("s2")]],
                                                            vec![
                                                                sym("set!"),
                                                                sym("out"),
                                                                vec![
                                                                    sym("call"),
                                                                    "rt_b_cons",
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_str_append2",
                                                                        vec![sym("data"), "rt_d_lparen"],
                                                                        vec![sym("data"), "rt_d_w1s_fp_while_p"]
                                                                    ],
                                                                    sym("out")
                                                                ]
                                                            ],
                                                            vec![sym("set!"), sym("handled"), 1]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("handled"), 0],
                                                        vec![
                                                            sym("let"),
                                                            vec![vec![sym("is_blk"), sym("i64"), 0]],
                                                            vec![
                                                                sym("if"),
                                                                vec![
                                                                    sym("or"),
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![sym("=="), vec![sym("val->i64"), sym("hd")], vec![sym("val->i64"), sym("k_list")]],
                                                                        vec![sym(">="), sym("n"), 4]
                                                                    ],
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![sym("=="), vec![sym("val->i64"), sym("hd")], vec![sym("val->i64"), sym("k_catch")]],
                                                                        vec![sym(">="), sym("n"), 2]
                                                                    ],
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![sym("=="), vec![sym("val->i64"), sym("hd")], vec![sym("val->i64"), sym("k_progn")]],
                                                                        vec![sym(">="), sym("n"), 2]
                                                                    ],
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![sym("=="), vec![sym("val->i64"), sym("hd")], vec![sym("val->i64"), sym("k_and")]],
                                                                        vec![sym(">="), sym("n"), 3]
                                                                    ],
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![sym("=="), vec![sym("val->i64"), sym("hd")], vec![sym("val->i64"), sym("k_or")]],
                                                                        vec![sym(">="), sym("n"), 3]
                                                                    ]
                                                                ],
                                                                vec![sym("set!"), sym("is_blk"), 1]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("!="), sym("is_blk"), 0],
                                                                vec![
                                                                    sym("let*"),
                                                                    vec![
                                                                        vec![sym("nind"), sym("i64"), vec![sym("+"), sym("ind"), 2]],
                                                                        vec![
                                                                            sym("pad"),
                                                                            sym("val"),
                                                                            vec![
                                                                                sym("call"),
                                                                                "rt_str_append2",
                                                                                vec![sym("data"), "rt_d_nl"],
                                                                                vec![sym("call"), "rt_w1s_spaces", sym("nind")]
                                                                            ]
                                                                        ],
                                                                        vec![sym("s1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("rp_job"), sym("stk")]],
                                                                        vec![sym("bname"), sym("val"), vec![sym("call"), "rt_b_symbol_to_string", sym("hd")]]
                                                                    ],
                                                                    vec![
                                                                        sym("set!"),
                                                                        sym("stk"),
                                                                        vec![
                                                                            sym("call"),
                                                                            "rt_w1s_fmt_prog_push_rev",
                                                                            vec![sym("call"), "rt_b_cdr", sym("v")],
                                                                            sym("nind"),
                                                                            sym("pad"),
                                                                            sym("s1")
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("set!"),
                                                                        sym("out"),
                                                                        vec![
                                                                            sym("call"),
                                                                            "rt_b_cons",
                                                                            vec![sym("call"), "rt_str_append2", vec![sym("data"), "rt_d_lparen"], sym("bname")],
                                                                            sym("out")
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![sym("set!"), sym("out"), vec![sym("call"), "rt_b_cons", sym("flat"), sym("out")]]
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
                vec![sym("tailcall"), "rt_w1s_str_join_rev", sym("out")]
            ]
        ]
    ]
}

/// Part 6 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_lisp_io_routines_part_06() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_format_program",
            vec![vec![sym("forms"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("let"),
                    vec![vec![sym("slim"), sym("i64"), vec![sym("tc-load"), sym("stack-limit")]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("slim"), 0],
                            vec![sym("u<="), vec![sym("fp-get")], sym("slim")]
                        ],
                        vec![sym("call-void"), "rt_sb_stack_err"]
                    ]
                ]
            ],
            vec![sym("call-void"), "rt_w1s_sb_tick"],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("forms")], 7],
                vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("val"), sym("forms")], vec![sym("acc"), sym("val"), vec![None]]],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                    vec![sym("call-void"), "rt_w1s_sb_tick"],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("f"), sym("val"), vec![sym("call"), "rt_b_car", sym("cur")]],
                            vec![sym("nxt"), sym("val"), vec![sym("call"), "rt_b_cdr", sym("cur")]],
                            vec![sym("fstr"), sym("val"), vec![sym("call"), "rt_w1s_fmt_one_form", sym("f")]]
                        ],
                        vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("fstr"), sym("acc")]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("nxt")], 7], 1],
                            vec![
                                sym("set!"),
                                sym("acc"),
                                vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_w1s_fp_nl2"], sym("acc")]
                            ]
                        ],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("val->i64"), sym("cur")], 7],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_pair"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("set!"),
                    sym("acc"),
                    vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_w1s_fp_nl"], sym("acc")]
                ],
                vec![sym("tailcall"), "rt_w1s_str_join_rev", sym("acc")]
            ]
        ]
    ]
}

/// Assembles the lisp-io-routines Alien-S v2 routine bundle by appending its 6 decomposed parts.
pub fn xa_air_rt_w1s_lisp_io_routines() -> Val {
    append(
        xa_air_rt_w1s_lisp_io_routines_part_01(),
        xa_air_rt_w1s_lisp_io_routines_part_02(),
        xa_air_rt_w1s_lisp_io_routines_part_03(),
        xa_air_rt_w1s_lisp_io_routines_part_04(),
        xa_air_rt_w1s_lisp_io_routines_part_05(),
        xa_air_rt_w1s_lisp_io_routines_part_06()
    )
}

