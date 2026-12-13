// [Alien pure view (rust) | 30 fns, 0 structs | 0 effectful]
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

/// Shared inline Cheney copy-or-forward AST form for a moving heap pointer `op` (header `chdr`, tag `tg`) stored
/// into `[dst-base + dst-off]`. When `maj-p` is non-nil, >= 256 KiB LOS-eligible leaves pause inside the `>= 40` arm.
pub fn xa_air_rt_w1s_gc_copy_slot(op: Val, chdr: Val, tg: Val, dst_base: Val, dst_off: Val, maj_p: Val) -> Val {
    vec![
        sym("if"),
        vec![sym("!="), chdr, 6152],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), chdr, 1], 0],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), dst_base],
                dst_off,
                vec![sym("or"), vec![sym("-"), chdr, 1], tg]
            ],
            vec![
                sym("let"),
                vec![vec![sym("ctot"), sym("i64"), vec![sym("shr"), chdr, 8]]],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("ctot"), 40],
                    cons(
                        sym("progn"),
                        append(
                            if al_truthy(&(maj_p)) {
                                vec![
                                    vec![
                                        sym("if"),
                                        vec![sym("u>="), sym("ctot"), 262144],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![sym("and"), vec![sym("shr"), 2156005508, vec![sym("shr"), vec![sym("and"), chdr, 248], 3]], 1],
                                                0
                                            ],
                                            vec![sym("ret"), vec![sym("ptr->i64"), sym("to_p")], sym("scan")]
                                        ]
                                    ]
                                ]
                            } else {
                                None
                            },
                            vec![
                                vec![sym("store"), sym("i64"), sym("to_p"), 0, chdr],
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
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], op, sym("off")]
                                        ],
                                        vec![
                                            sym("vstore"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            sym("to_p"),
                                            vec![sym("+"), sym("off"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], op, vec![sym("+"), sym("off"), 16]]
                                        ],
                                        vec![sym("set!"), sym("off"), vec![sym("-"), sym("off"), 32]]
                                    ],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("to_p"),
                                        8,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], op, 8]
                                    ],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("to_p"),
                                        24,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], op, 24]
                                    ]
                                ]
                            ]
                        )
                    ),
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), sym("to_p"), 0, chdr],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ctot"), 24],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("to_p"),
                                8,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], op, 8]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ctot"), 32],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), sym("to_p"), 8, vec![sym("load"), sym("i64"), op, 8]],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("to_p"),
                                        16,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], op, 16]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("ctot"), 16],
                                    vec![sym("store"), sym("i64"), sym("to_p"), 8, vec![sym("load"), sym("i64"), op, 8]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("store"), sym("i64"), op, 0, vec![sym("or"), vec![sym("ptr->i64"), sym("to_p")], 1]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), dst_base],
                    dst_off,
                    vec![sym("or"), vec![sym("ptr->i64"), sym("to_p")], tg]
                ],
                vec![sym("set!"), sym("to_p"), vec![sym("ptr+"), sym("to_p"), sym("ctot")]]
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
                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], op, 8]
            ],
            vec![sym("store"), sym("i64"), op, 0, vec![sym("or"), sym("np"), 1]],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), dst_base],
                dst_off,
                vec![sym("or"), sym("np"), tg]
            ],
            vec![sym("set!"), sym("to_p"), vec![sym("ptr+"), sym("to_p"), 24]]
        ]
    ]
}

/// Single-slot moving-pointer copy helper for zero-spill major Cheney scans (no sbin).
// local
fn xa_air_rt_w1s_gc_major_fast_slot(ov_expr: Val, dst_base: Val, dst_off: Val) -> Val {
    vec![
        sym("let"),
        vec![vec![sym("ov"), sym("i64"), ov_expr]],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("u<"), vec![sym("-"), sym("ov"), sym("os")], sym("tosz")],
                vec![sym("u<"), vec![sym("-"), sym("ov"), sym("ns")], sym("tnsz")]
            ],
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
                        xa_air_rt_w1s_gc_copy_slot(sym("op"), sym("chdr"), sym("tg"), dst_base, dst_off, true)
                    ]
                ]
            ]
        ]
    ]
}

/// Pair (hdr == 6152) branch of `rt_w1s_gc_scan_major_fast`: zero-spill 2x-MLP across car/cdr (3 copy-slot bodies),
/// reloading cdr from L1 after copying car, checking car/cdr aliasing, and keeping `scan` unchanged for LOS pause.
// local
fn xa_air_rt_w1s_gc_major_fast_pair() -> Val {
    vec![
        sym("progn"),
        vec![
            sym("let"),
            vec![vec![sym("ov0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 8]]],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), vec![sym("-"), sym("ov0"), sym("os")], sym("tosz")],
                        vec![sym("u<"), vec![sym("-"), sym("ov0"), sym("ns")], sym("tnsz")]
                    ],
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
                        sym("let"),
                        vec![vec![sym("ov1p"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 16]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u<"), vec![sym("-"), sym("ov1p"), sym("os")], sym("tosz")],
                                vec![sym("u<"), vec![sym("-"), sym("ov1p"), sym("ns")], sym("tnsz")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u<"), vec![sym("-"), vec![sym("and"), sym("ov1p"), 7], 1], 6],
                                vec![
                                    sym("set!"),
                                    sym("chdr1"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("and"), sym("ov1p"), -8]], 0]
                                ]
                            ]
                        ]
                    ],
                    xa_air_rt_w1s_gc_copy_slot(sym("op0"), sym("chdr0"), sym("tg0"), sym("scan"), 8, true),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("chdr1"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("ov1"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 16]],
                                vec![sym("tg1"), sym("i64"), vec![sym("and"), sym("ov1"), 7]],
                                vec![sym("op1"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("and"), sym("ov1"), -8]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("ptr->i64"), sym("op1")], vec![sym("ptr->i64"), sym("op0")]],
                                vec![sym("set!"), sym("chdr1"), vec![sym("load"), sym("i64"), sym("op1"), 0]]
                            ],
                            xa_air_rt_w1s_gc_copy_slot(sym("op1"), sym("chdr1"), sym("tg1"), sym("scan"), 16, true)
                        ]
                    ]
                ],
                xa_air_rt_w1s_gc_major_fast_slot(vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 16], sym("scan"), 16)
            ]
        ],
        vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), 24]]
    ]
}

/// Generic (hdr != 6152) branch of `rt_w1s_gc_scan_major_fast`: zero-spill 1-slot loop with fast paths for strings (16),
/// HAMT nodes (232), maps (168, root at +16), vectors (104), and closures (32).
// local
fn xa_air_rt_w1s_gc_major_fast_generic() -> Val {
    vec![
        sym("let"),
        vec![
            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
            vec![sym("sb"), sym("i64"), 0],
            vec![sym("se"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 16],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), vec![sym("shr"), sym("hdr"), 8]]],
                vec![sym("continue")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 232],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("sb"), vec![sym("+"), sym("scan"), 16]],
                vec![sym("set!"), sym("se"), vec![sym("+"), sym("scan"), vec![sym("shr"), sym("hdr"), 8]]]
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
                            vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), vec![sym("shr"), sym("hdr"), 8]]],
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
                                vec![sym("set!"), sym("se"), vec![sym("+"), sym("scan"), vec![sym("shr"), sym("hdr"), 8]]]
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
        vec![
            sym("while"),
            vec![sym("u<"), sym("sb"), sym("se")],
            xa_air_rt_w1s_gc_major_fast_slot(vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0], sym("sb"), 0),
            vec![sym("set!"), sym("sb"), vec![sym("+"), sym("sb"), 8]]
        ],
        vec![
            sym("set!"),
            sym("scan"),
            vec![
                sym("+"),
                sym("scan"),
                vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 0], 8]
            ]
        ]
    ]
}

/// Slot scanner for the sbin major Cheney scanner (zero stack spills): pauses on >= 256 KiB or sbin/LOS hits.
// local
fn xa_air_rt_w1s_gc_major_sbin_slot(ov_expr: Val, dst_base: Val, dst_off: Val) -> Val {
    vec![
        sym("let"),
        vec![vec![sym("ov"), sym("i64"), ov_expr]],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("u<"), vec![sym("-"), sym("ov"), sym("os")], sym("tosz")],
                vec![sym("u<"), vec![sym("-"), sym("ov"), sym("ns")], sym("tnsz")]
            ],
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
                        xa_air_rt_w1s_gc_copy_slot(sym("op"), sym("chdr"), sym("tg"), dst_base, dst_off, true)
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("ov"), 7]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("tg"), 2], vec![sym("=="), sym("tg"), 5]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ohdr"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("and"), sym("ov"), -8]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("ohdr"), 4], 0],
                                vec![sym("=="), vec![sym("and"), sym("ohdr"), 248], 144]
                            ],
                            vec![sym("ret"), vec![sym("ptr->i64"), sym("to_p")], sym("scan")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Pair (hdr == 6152) branch of the call-free sbin major Cheney scanner (TC+69648 has unmarked entries).
pub fn xa_air_rt_w1s_gc_major_sbin_pair() -> Val {
    vec![
        sym("progn"),
        xa_air_rt_w1s_gc_major_sbin_slot(vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 8], sym("scan"), 8),
        xa_air_rt_w1s_gc_major_sbin_slot(vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 16], sym("scan"), 16),
        vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), 24]]
    ]
}

/// Generic (hdr != 6152) branch of the call-free sbin major Cheney scanner (TC+69648 has unmarked entries).
pub fn xa_air_rt_w1s_gc_major_sbin_generic() -> Val {
    vec![
        sym("let"),
        vec![
            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
            vec![sym("sb"), sym("i64"), 0],
            vec![sym("se"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 16],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), vec![sym("shr"), sym("hdr"), 8]]],
                vec![sym("continue")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 232],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("sb"), vec![sym("+"), sym("scan"), 16]],
                vec![sym("set!"), sym("se"), vec![sym("+"), sym("scan"), vec![sym("shr"), sym("hdr"), 8]]]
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
                        vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), vec![sym("shr"), sym("hdr"), 8]]],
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
                        vec![sym("=="), sym("sub"), 168],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("sb"), vec![sym("+"), sym("scan"), 16]],
                            vec![sym("set!"), sym("se"), vec![sym("+"), sym("scan"), 24]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 32],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("sb"), vec![sym("+"), sym("scan"), 32]],
                                vec![sym("set!"), sym("se"), vec![sym("+"), sym("scan"), vec![sym("shr"), sym("hdr"), 8]]]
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
        vec![
            sym("while"),
            vec![sym("u<"), sym("sb"), sym("se")],
            xa_air_rt_w1s_gc_major_sbin_slot(vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0], sym("sb"), 0),
            vec![sym("set!"), sym("sb"), vec![sym("+"), sym("sb"), 8]]
        ],
        vec![
            sym("set!"),
            sym("scan"),
            vec![
                sym("+"),
                sym("scan"),
                vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 0], 8]
            ]
        ]
    ]
}

/// Wraps static pair/generic branches into a call-free leaf major Cheney scanner returning (to_p, pause_obj).
/// Pause-protocol invariant: to-space never overlaps [os, os+osz) or [ns, ns+nsz), and rt_w1s_los_reg(is_maj=1)
/// registers newly promoted LOS objects already marked, so rescanning a paused object is 100% idempotent.
pub fn xa_air_rt_w1s_gc_wrap_major_fast(name: Val, gen_br: Val, pair_br: Val) -> Val {
    vec![
        sym("routine"),
        name,
        vec![
            vec![sym("scan_s"), sym("i64")],
            vec![sym("to_p_in"), sym("i64")],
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
            vec![
                vec![sym("scan"), sym("i64"), sym("scan_s")],
                vec![sym("to_p"), sym("ptr"), vec![sym("i64->ptr"), sym("to_p_in")]],
                vec![sym("tnsz"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("nsz"), 7], -8]],
                vec![sym("tosz"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("osz"), 7], -8]]
            ],
            vec![
                sym("while"),
                vec![sym("u<"), sym("scan"), vec![sym("ptr->i64"), sym("to_p")]],
                vec![
                    sym("let"),
                    vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 0]]],
                    vec![sym("if"), vec![sym("!="), sym("hdr"), 6152], gen_br, pair_br]
                ]
            ],
            vec![sym("ret"), vec![sym("ptr->i64"), sym("to_p")], 0]
        ]
    ]
}

/// Builds `rt_w1s_gc_scan_major_fast` (zero-spill 2x-MLP pair + generic scanner) and its `rt_w1s_gc_scan_major_loop` driver.
// local
fn xa_air_rt_w1s_rt_w1s_gc_scan_major_loop_forms() -> Val {
    vec![
        xa_air_rt_w1s_gc_wrap_major_fast("rt_w1s_gc_scan_major_fast", xa_air_rt_w1s_gc_major_fast_generic(), xa_air_rt_w1s_gc_major_fast_pair()),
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
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("tp"), sym("i64")], vec![sym("pause"), sym("i64")]],
                        vec![
                            sym("call"),
                            "rt_w1s_gc_scan_major_fast",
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
        ]
    ]
}

/// Part 1 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 7 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_err_arena_depth",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_arena_depth"]]
        ],
        vec![
            sym("routine"),
            "rt_w1s_fatal_sb_mem",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 424]],
                0,
                1
            ],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_sb_mem"]]
        ],
        vec![
            sym("routine"),
            "rt_w1s_rem_try_grow",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cnt"), sym("i64"), vec![sym("tc-load"), sym("remset-count")]],
                    vec![sym("cap"), sym("i64"), vec![sym("tc-load"), sym("remset-cap")]],
                    vec![sym("buf"), sym("i64"), vec![sym("tc-load"), sym("remset-buf")]],
                    vec![
                        sym("ncap"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<="), sym("cap"), 0], 512, vec![sym("shl"), sym("cap"), 1]]
                    ],
                    vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("ncap"), 3]],
                    vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("nbytes"), 3, 34, -1, 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("buf"), 0], vec![sym(">"), sym("cnt"), 0]],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), sym("m")],
                        vec![sym("i64->ptr"), sym("buf")],
                        vec![sym("shl"), sym("cnt"), 3]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("buf"), 0], vec![sym(">"), sym("cap"), 0]],
                    vec![sym("sys-void"), sym("munmap"), sym("buf"), vec![sym("shl"), sym("cap"), 3]]
                ],
                vec![sym("tc-store"), sym("remset-buf"), sym("m")],
                vec![sym("tc-store"), sym("remset-cap"), sym("ncap")],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_rem_grow_and_push",
            vec![vec![sym("slot_addr"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1s_rem_try_grow"], 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret")]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("cnt"), sym("i64"), vec![sym("tc-load"), sym("remset-count")]]],
                vec![
                    sym("storex"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("tc-load"), sym("remset-buf")]],
                    sym("cnt"),
                    8,
                    0,
                    sym("slot_addr")
                ],
                vec![sym("tc-store"), sym("remset-count"), vec![sym("+"), sym("cnt"), 1]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_rem_slot",
            vec![vec![sym("slot_addr"), sym("i64")], vec![sym("vw"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot_addr")], 0, sym("vw")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("vw"), 7]]],
                vec![sym("if"), vec![sym("u>="), vec![sym("-"), sym("tg"), 1], 6], vec![sym("ret")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                        vec![sym("nsz"), sym("i64"), vec![sym("-"), vec![sym("tc-load"), sym("nursery-end")], sym("ns")]],
                        vec![sym("adepth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("adepth"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("u<"), vec![sym("-"), sym("slot_addr"), sym("ns")], sym("nsz")],
                                vec![sym("ret")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>="), vec![sym("-"), vec![sym("-"), sym("vw"), sym("tg")], sym("ns")], sym("nsz")],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("obj"), sym("i64"), vec![sym("-"), sym("vw"), sym("tg")]]],
                            vec![
                                sym("if"),
                                vec![sym("u>="), vec![sym("-"), sym("obj"), sym("ns")], sym("nsz")],
                                vec![sym("ret")]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                                    vec![
                                        sym("a0_hp"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 63424]], 0]
                                    ],
                                    vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u>="), sym("obj"), sym("a0_hp")],
                                        vec![sym("u<"), sym("obj"), sym("cur_hp")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("abase"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]]],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("u<"), sym("slot_addr"), sym("abase")],
                                                vec![sym("u>="), sym("slot_addr"), sym("cur_hp")]
                                            ],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("top_ent"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), sym("tc"), 63424],
                                                            vec![sym("shl"), vec![sym("-"), sym("adepth"), 1], 5]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("fl"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("top_ent")], 16]
                                                    ]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("top_ent")],
                                                    16,
                                                    vec![sym("or"), sym("fl"), 1]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u<"), vec![sym("-"), sym("slot_addr"), sym("ns")], sym("nsz")],
                                vec![sym("ret")]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cnt"), sym("i64"), vec![sym("tc-load"), sym("remset-count")]],
                            vec![sym("cap"), sym("i64"), vec![sym("tc-load"), sym("remset-cap")]],
                            vec![sym("buf"), sym("i64"), vec![sym("tc-load"), sym("remset-buf")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("buf"), 0],
                                vec![sym(">"), sym("cnt"), 0],
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("loadx"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("buf")],
                                        vec![sym("-"), sym("cnt"), 1],
                                        8,
                                        0
                                    ],
                                    sym("slot_addr")
                                ]
                            ],
                            vec![sym("ret")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("buf"), 0], vec![sym(">="), sym("cnt"), sym("cap")]],
                            vec![sym("tailcall"), "rt_w1s_rem_grow_and_push", sym("slot_addr")]
                        ],
                        vec![
                            sym("storex"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("buf")],
                            sym("cnt"),
                            8,
                            0,
                            sym("slot_addr")
                        ],
                        vec![sym("tc-store"), sym("remset-count"), vec![sym("+"), sym("cnt"), 1]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_arena_enter",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("depth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("depth"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("depth"), 64],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_arena_depth"], vec![sym("ret")]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                                vec![
                                    sym("ent"),
                                    sym("ptr"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), vec![sym("+"), sym("tc"), 63424], vec![sym("shl"), sym("depth"), 5]]
                                    ]
                                ],
                                vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                                vec![
                                    sym("caller_fp"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("fp-get")]], 0]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), sym("ent"), 0, sym("cur_hp")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ent"),
                                8,
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("and"),
                                        vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], vec![sym("tc-load"), sym("gc-major-cnt")]],
                                        4294967295
                                    ],
                                    vec![sym("shl"), vec![sym("tc-load"), sym("remset-count")], 32]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ent"),
                                16,
                                vec![sym("shl"), vec![sym("tc-load"), sym("catch-top")], 1]
                            ],
                            vec![sym("store"), sym("i64"), sym("ent"), 24, sym("caller_fp")],
                            vec![sym("tc-store"), sym("arena-base"), sym("cur_hp")],
                            vec![sym("tc-store"), sym("arena-depth"), vec![sym("+"), sym("depth"), 1]],
                            vec![
                                sym("storex"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 72192]],
                                sym("depth"),
                                8,
                                0,
                                vec![sym("tc-load"), sym("arena-epoch")]
                            ],
                            vec![sym("tc-store"), sym("arena-epoch"), 0],
                            vec![sym("ret")]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![sym("ent"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 63424]]],
                        vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                        vec![
                            sym("caller_fp"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("fp-get")]], 0]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("ent"), 0, sym("cur_hp")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("ent"),
                        8,
                        vec![
                            sym("or"),
                            vec![
                                sym("and"),
                                vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], vec![sym("tc-load"), sym("gc-major-cnt")]],
                                4294967295
                            ],
                            vec![sym("shl"), vec![sym("tc-load"), sym("remset-count")], 32]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("ent"),
                        16,
                        vec![sym("shl"), vec![sym("tc-load"), sym("catch-top")], 1]
                    ],
                    vec![sym("store"), sym("i64"), sym("ent"), 24, sym("caller_fp")],
                    vec![sym("tc-store"), sym("arena-base"), sym("cur_hp")],
                    vec![sym("tc-store"), sym("arena-depth"), vec![sym("+"), sym("depth"), 1]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("tc-load"), sym("arena-epoch")], 0],
                        vec![sym("tc-store"), sym("arena-epoch"), sym("depth")]
                    ],
                    vec![sym("ret")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_arena_unwind_to",
            vec![vec![sym("fp"), sym("i64")], vec![sym("cb"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("orig_depth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]],
                    vec![sym("depth"), sym("i64"), sym("orig_depth")],
                    vec![sym("arr"), sym("i64"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 63424]],
                    vec![sym("new_abase"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("depth"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ent"),
                                sym("i64"),
                                vec![sym("+"), sym("arr"), vec![sym("shl"), vec![sym("-"), sym("depth"), 1], 5]]
                            ],
                            vec![sym("efp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 24]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("efp"), sym("fp")],
                            vec![sym("set!"), sym("depth"), vec![sym("-"), sym("depth"), 1]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("efp"), sym("fp")],
                                    vec![sym("!="), sym("cb"), 0],
                                    vec![
                                        sym("u>="),
                                        vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 16], 1],
                                        sym("cb")
                                    ]
                                ],
                                vec![sym("set!"), sym("depth"), vec![sym("-"), sym("depth"), 1]],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("ent")],
                                        16,
                                        vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 16], 1]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("new_abase"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 0]
                                    ],
                                    vec![sym("break")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("tc-store"), sym("arena-depth"), sym("depth")],
                vec![sym("tc-store"), sym("arena-base"), sym("new_abase")],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("<"), sym("depth"), sym("orig_depth")], vec![sym(">"), sym("depth"), 0]],
                    vec![
                        sym("tc-store"),
                        sym("arena-epoch"),
                        vec![
                            sym("loadx"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("arr"), 8768]],
                            sym("depth"),
                            8,
                            0
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 2 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 7 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_arena_unwind_to_depth",
            vec![vec![sym("target_depth"), sym("i64")], vec![sym("mark_dirty"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("depth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]]],
                vec![sym("if"), vec![sym("u<="), sym("depth"), sym("target_depth")], vec![sym("ret")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![sym("arr"), sym("i64"), vec![sym("+"), sym("tc"), 63424]],
                        vec![sym("dirty"), sym("i64"), sym("mark_dirty")],
                        vec![sym("k"), sym("i64"), sym("target_depth")]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("depth")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("fl"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("arr"), vec![sym("shl"), sym("k"), 5]]],
                                        16
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("fl"), 3], 0],
                                vec![sym("set!"), sym("dirty"), 1]
                            ]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![sym("tc-store"), sym("arena-depth"), sym("target_depth")],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("target_depth"), 0],
                        vec![sym("progn"), vec![sym("tc-store"), sym("arena-base"), 0], vec![sym("ret")]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ent"),
                                sym("i64"),
                                vec![sym("+"), sym("arr"), vec![sym("shl"), vec![sym("-"), sym("target_depth"), 1], 5]]
                            ]
                        ],
                        vec![
                            sym("tc-store"),
                            sym("arena-base"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 0]
                        ],
                        vec![
                            sym("tc-store"),
                            sym("arena-epoch"),
                            vec![
                                sym("loadx"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 72192]],
                                sym("target_depth"),
                                8,
                                0
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("dirty"), 0],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("ent")],
                                16,
                                vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 16], 1]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_sync_arenas",
            vec![vec![sym("tc"), sym("i64")], vec![sym("base_hp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("depth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]]],
                vec![sym("if"), vec![sym("=="), sym("depth"), 0], vec![sym("ret")]],
                vec![sym("tc-store"), sym("arena-base"), sym("base_hp")],
                vec![
                    sym("let"),
                    vec![vec![sym("ent"), sym("i64"), vec![sym("+"), sym("tc"), 63424]], vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("depth")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 0, sym("base_hp")],
                        vec![sym("set!"), sym("ent"), vec![sym("+"), sym("ent"), 32]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_rlim_inf",
            vec![vec![sym("res"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("rl"), sym("ptr"), vec![sym("alloca"), 16]]],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("sys"), sym("prlimit64"), 0, sym("res"), 0, vec![sym("ptr->i64"), sym("rl")]],
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), sym("rl"), 0], -1], 1, 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_thp_hint",
            vec![vec![sym("base"), sym("i64")], vec![sym("sz"), sym("i64")], vec![sym("skip"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("linux-kernel"),
                    vec![
                        sym("let"),
                        vec![vec![sym("tcb"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u>"), sym("sz"), sym("skip")],
                                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcb"), 122888]], 0],
                                    0
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcb"), 123000]], 0],
                                    0
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_opt_sbworker"]], 0],
                                    0
                                ]
                            ],
                            vec![
                                sym("sys-void"),
                                sym("madvise"),
                                vec![sym("+"), sym("base"), sym("skip")],
                                vec![sym("-"), sym("sz"), sym("skip")],
                                14
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_thp_hint_heap",
            vec![vec![sym("base"), sym("i64")], vec![sym("sz"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w1s_thp_hint",
                sym("base"),
                sym("sz"),
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u>="), sym("sz"), 16777216],
                        vec![sym("!="), vec![sym("tc-load"), sym("non-main")], 0]
                    ],
                    0,
                    2097152
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_map_nursery",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym(">"), sym("sz"), 0],
                    vec![sym("u<="), sym("sz"), 1073741824],
                    vec![
                        sym("=="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_opt_sbworker"]], 0],
                        0
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), vec![sym("call"), "rt_w1s_rlim_inf", 9], 0],
                        vec![sym("!="), vec![sym("call"), "rt_w1s_rlim_inf", 2], 0]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("rsz"), sym("i64"), vec![sym("shl"), sym("sz"), 2]],
                            vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("rsz"), 3, 16418, -1, 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("m"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1s_thp_hint", sym("m"), sym("rsz"), 2097152],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_base"]],
                                    0,
                                    sym("m")
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_end"]],
                                    0,
                                    vec![sym("+"), sym("m"), sym("rsz")]
                                ],
                                vec![sym("ret"), sym("m")]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), vec![sym("sys"), sym("mmap"), 0, sym("sz"), 3, 34, -1, 0]]
        ],
        vec![
            sym("routine"),
            "rt_w1s_init_heap",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("sbuf"), sym("ptr"), vec![sym("alloca"), 8]]],
                vec![sym("store"), sym("i64"), sym("sbuf"), 0, -7046029254386353131],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("got"),
                            sym("i64"),
                            vec![sym("sys"), sym("getrandom"), vec![sym("ptr->i64"), sym("sbuf")], 8, 0]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]],
                        0,
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("got"), 8],
                            vec![sym("load"), sym("i64"), sym("sbuf"), 0],
                            -7046029254386353131
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tab"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 135168, 3, 34, -1, 0]]],
                vec![sym("if"), vec![sym("<="), sym("tab"), 0], vec![sym("ret"), sym("tab")]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]],
                    0,
                    sym("tab")
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("nb"), sym("i64"), vec![sym("call"), "rt_w1s_map_nursery", sym("sz")]]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("nb"), 0],
                        vec![sym("call-void"), "rt_w1s_prefault_init", sym("nb"), sym("sz")]
                    ],
                    vec![sym("ret"), sym("nb")]
                ]
            ]
        ]
    ]
}

/// Part 3 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 6 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_arena_grow",
            vec![vec![sym("need"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                    vec![sym("step"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]],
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
                        sym("re0"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_end"]], 0]
                    ],
                    vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]],
                    vec![
                        sym("re"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("mcap"), 0],
                                vec![sym("u>"), vec![sym("-"), sym("re0"), sym("ns")], sym("mcap")]
                            ],
                            vec![sym("+"), sym("ns"), sym("mcap")],
                            sym("re0")
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("rb"), 0],
                        vec![sym("!="), sym("ns"), sym("rb")],
                        vec![sym("!="), vec![sym("hl-get")], sym("ne")],
                        vec![sym("<="), sym("step"), 0],
                        vec![sym("u<="), sym("need"), sym("ne")],
                        vec![sym("u>"), sym("need"), sym("re")]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("nne"), sym("i64"), vec![sym("+"), sym("ne"), sym("step")]]],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("nne"), sym("need")],
                        vec![sym("set!"), sym("nne"), vec![sym("+"), sym("nne"), sym("step")]]
                    ],
                    vec![sym("if"), vec![sym("u>"), sym("nne"), sym("re")], vec![sym("set!"), sym("nne"), sym("re")]],
                    vec![sym("tc-store"), sym("nursery-end"), sym("nne")],
                    vec![sym("hl-set"), sym("nne")],
                    vec![
                        sym("let"),
                        vec![vec![sym("tcb"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u>="), vec![sym("-"), sym("nne"), sym("ne")], 4194304],
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 0],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_opt_sbworker"]], 0],
                                    0
                                ],
                                vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 0],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcb"), 122888]], 0],
                                    0
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcb"), 123000]], 0],
                                    0
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("call"), "rt_w1s_env_flag1", vec![sym("data"), "rt_d_w1s_env_noprefault"], 18],
                                    0
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("hwm"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcb"), 73760]], 0]
                                    ],
                                    vec![sym("pf_lo0"), sym("i64"), vec![sym("+"), sym("need"), 262144]],
                                    vec![
                                        sym("pf_lo"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym("u>"), sym("hwm"), sym("pf_lo0")], sym("hwm"), sym("pf_lo0")]
                                    ],
                                    vec![
                                        sym("pf_hi"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("u<"), vec![sym("+"), sym("pf_lo"), 67108864], sym("nne")],
                                            vec![sym("+"), sym("pf_lo"), 67108864],
                                            sym("nne")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u>"), sym("pf_lo0"), sym("need")],
                                        vec![sym("u<"), sym("pf_lo"), sym("pf_hi")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("tcb"), 73760]],
                                            0,
                                            sym("pf_hi")
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("_pid"),
                                                    sym("i64"),
                                                    vec![sym("call"), "rt_w1s_helper_spawn", 1, sym("pf_lo"), sym("pf_hi")]
                                                ]
                                            ],
                                            vec![sym("ret"), 1]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_soft_end",
            vec![vec![sym("ns"), sym("i64")], vec![sym("ne"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]],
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
                    vec![sym("nsz"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]],
                    vec![
                        sym("eff"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u<"), sym("mcap"), sym("nsz")]],
                            sym("mcap"),
                            sym("nsz")
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("ret"), sym("ne")]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("rb"), 0], vec![sym("!="), sym("ns"), sym("rb")]],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("mcap"), 0],
                                vec![sym("u>"), vec![sym("-"), sym("ne"), sym("ns")], sym("mcap")]
                            ],
                            vec![sym("+"), sym("ns"), sym("mcap")],
                            sym("ne")
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("se"), sym("i64"), vec![sym("+"), sym("ns"), sym("eff")]]],
                    vec![sym("ret"), vec![sym("if"), vec![sym("u<"), sym("se"), sym("ne")], sym("se"), sym("ne")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_shrink",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0], vec![sym("ret")]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                    vec![sym("se"), sym("i64"), vec![sym("call"), "rt_w1s_nursery_soft_end", sym("ns"), sym("ne")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u<"), sym("se"), sym("ne")],
                        vec![sym("u<="), vec![sym("hp-get")], sym("se")],
                        vec![sym("=="), vec![sym("hl-get")], sym("ne")]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("tc-store"), sym("nursery-end"), sym("se")],
                        vec![sym("hl-set"), sym("se")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_unmap",
            vec![vec![sym("ns"), sym("i64")], vec![sym("ne"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rbp_a"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_base"]]],
                    vec![sym("rep_a"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_end"]]],
                    vec![sym("rb"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("rbp_a"), 0]],
                    vec![sym("re"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("rep_a"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("rb"), 0],
                        vec![sym("=="), sym("ns"), sym("rb")],
                        vec![sym("u>"), sym("re"), sym("rb")]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("store-rel"), sym("i64"), sym("rbp_a"), 0, 0],
                        vec![sym("store-rel"), sym("i64"), sym("rep_a"), 0, 0],
                        vec![sym("sys-void"), sym("munmap"), sym("rb"), vec![sym("-"), sym("re"), sym("rb")]]
                    ],
                    vec![sym("sys-void"), sym("munmap"), sym("ns"), vec![sym("-"), sym("ne"), sym("ns")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_arena_do_reset",
            vec![vec![sym("tc"), sym("i64")], vec![sym("saved_hp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0],
                    0
                ],
                vec![
                    sym("call-void"),
                    "rt_w1s_fut_weak_sweep",
                    sym("tc"),
                    sym("saved_hp"),
                    vec![sym("hp-get")],
                    0,
                    0,
                    0
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("mode"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("mode"), 2],
                    vec![
                        sym("progn"),
                        vec![sym("hp-set"), sym("saved_hp")],
                        vec![sym("call-void"), "rt_w1s_nursery_shrink"],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                        vec![
                            sym("sbhp"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("cur_hp"), sym("sbhp")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("recl"), sym("i64"), vec![sym("-"), sym("cur_hp"), sym("sbhp")]],
                                vec![
                                    sym("mlft"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("recl"), sym("mlft")],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0, 0],
                                    vec![sym("call-void"), "rt_w1s_fatal_sb_mem"],
                                    vec![sym("ret")]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]],
                                0,
                                vec![sym("-"), sym("mlft"), sym("recl")]
                            ]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]],
                        0,
                        sym("saved_hp")
                    ],
                    vec![sym("hp-set"), sym("saved_hp")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("sb_hl"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]], 0]
                            ],
                            vec![
                                sym("mlft2"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                            ],
                            vec![
                                sym("avail"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>="), sym("sb_hl"), sym("saved_hp")],
                                    vec![sym("-"), sym("sb_hl"), sym("saved_hp")],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("mlft2"), sym("avail")],
                            vec![sym("hl-set"), vec![sym("+"), sym("saved_hp"), sym("mlft2")]],
                            vec![sym("hl-set"), sym("sb_hl")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_old_try_init",
            vec![vec![sym("isz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]]],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u>"), sym("isz"), sym("mcap")]],
                    vec![sym("ret"), 0]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("isz"), 3, 34, -1, 0]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                    vec![sym("ret"), 0]
                ],
                vec![sym("call-void"), "rt_w1s_thp_hint", sym("m"), sym("isz"), 2097152],
                vec![sym("tc-store"), sym("old-start"), sym("m")],
                vec![sym("tc-store"), sym("old-bump"), sym("m")],
                vec![sym("tc-store"), sym("old-end"), vec![sym("+"), sym("m"), sym("isz")]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 184]],
                    0,
                    0
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("semi-size")], 0],
                    vec![sym("tc-store"), sym("semi-size"), sym("isz")]
                ],
                vec![sym("ret"), 1]
            ]
        ]
    ]
}

/// Part 4 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_old_alloc",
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
                    vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]],
                    vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u>"), sym("sz"), sym("mcap")]],
                    vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("os"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("alt_s"), sym("i64"), vec![sym("tc-load"), sym("old-alt-start")]],
                            vec![sym("alt_e"), sym("i64"), vec![sym("tc-load"), sym("old-alt-end")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("alt_s"), 1], 0],
                            vec![sym("call-void"), "rt_w1s_ring_leave", 0, 0],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("alt_s"), 0], vec![sym("u>"), sym("alt_e"), sym("alt_s")]],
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
                            vec![
                                vec![
                                    sym("isz"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_w1s_old_init_sz", sym("sz"), vec![sym("tc-load"), sym("nursery-size")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_w1s_old_try_init", sym("isz")], 0],
                                vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), 0]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ob"), sym("i64"), vec![sym("tc-load"), sym("old-bump")]],
                        vec![sym("oe"), sym("i64"), vec![sym("tc-load"), sym("old-end")]],
                        vec![
                            sym("soft_oe"),
                            sym("i64"),
                            vec![
                                sym("call"),
                                "rt_w1s_old_soft_oe",
                                vec![sym("tc-load"), sym("base")],
                                vec![sym("tc-load"), sym("old-start")],
                                sym("oe"),
                                sym("ob"),
                                sym("sz")
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), vec![sym("+"), sym("ob"), sym("sz")], sym("soft_oe")],
                        vec![
                            sym("let"),
                            vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                                    2
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                                        vec![
                                            sym("sbhp"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), sym("cur_hp"), sym("sbhp")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("used"), sym("i64"), vec![sym("-"), sym("cur_hp"), sym("sbhp")]],
                                                vec![
                                                    sym("mlft"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("u>"), sym("used"), sym("mlft")],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0, 0],
                                                    vec![sym("call-void"), "rt_w1s_fatal_sb_mem"],
                                                    vec![sym("ret"), 0]
                                                ]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]],
                                                0,
                                                vec![sym("-"), sym("mlft"), sym("used")]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]],
                                                0,
                                                sym("cur_hp")
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("orig_hl"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]], 0]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("!="), sym("orig_hl"), 0], vec![sym("hl-set"), sym("orig_hl")]]
                                    ]
                                ]
                            ],
                            vec![sym("tc-store"), sym("is-major"), sym("sz")],
                            vec![sym("call-void"), "rt_gc_entry"],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                                    2
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("nhp"), sym("i64"), vec![sym("hp-get")]],
                                        vec![sym("nhl"), sym("i64"), vec![sym("hl-get")]],
                                        vec![
                                            sym("mlft2"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                        ],
                                        vec![
                                            sym("avail2"),
                                            sym("i64"),
                                            vec![sym("if"), vec![sym("u>="), sym("nhl"), sym("nhp")], vec![sym("-"), sym("nhl"), sym("nhp")], 0]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]], 0, sym("nhl")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0, sym("nhp")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 416]], 0, sym("nhp")],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), sym("mlft2"), sym("avail2")],
                                        vec![sym("hl-set"), vec![sym("+"), sym("nhp"), sym("mlft2")]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("ob"), vec![sym("tc-load"), sym("old-bump")]],
                            vec![sym("set!"), sym("oe"), vec![sym("tc-load"), sym("old-end")]],
                            vec![
                                sym("if"),
                                vec![sym("u>"), vec![sym("+"), sym("ob"), sym("sz")], sym("oe")],
                                vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), 0]]
                            ]
                        ]
                    ],
                    vec![sym("tc-store"), sym("old-bump"), vec![sym("+"), sym("ob"), sym("sz")]],
                    vec![
                        sym("tc-store"),
                        sym("gc-bytes-alloc"),
                        vec![sym("+"), vec![sym("tc-load"), sym("gc-bytes-alloc")], sym("sz")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("tc-load"), sym("old-alt-start")], 1], 0],
                        vec![sym("memset"), vec![sym("i64->ptr"), sym("ob")], vec![sym("trunc"), sym("i8"), 0], sym("sz")]
                    ],
                    vec![sym("ret"), sym("ob")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_arena_evac_copy",
            vec![vec![sym("v"), sym("i64")], vec![sym("a_s"), sym("i64")], vec![sym("a_e"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("v"), 7]]],
                vec![sym("if"), vec![sym("u>="), vec![sym("-"), sym("tg"), 1], 6], vec![sym("ret"), sym("v")]],
                vec![
                    sym("let"),
                    vec![vec![sym("obj"), sym("i64"), vec![sym("-"), sym("v"), sym("tg")]]],
                    vec![
                        sym("if"),
                        vec![sym("u>="), vec![sym("-"), sym("obj"), sym("a_s")], vec![sym("-"), sym("a_e"), sym("a_s")]],
                        vec![sym("ret"), sym("v")]
                    ],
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
                                vec![sym("dst"), sym("i64"), vec![sym("tc-load"), sym("old-bump")]],
                                vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]]
                            ],
                            vec![sym("tc-store"), sym("old-bump"), vec![sym("+"), sym("dst"), sym("totb")]],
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
                                    vec![sym("u>="), sym("totb"), 56],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("end"), sym("i64"), vec![sym("-"), sym("totb"), 32]], vec![sym("off"), sym("i64"), 8]],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("off"), sym("end")],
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
                                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 32]]
                                        ],
                                        vec![
                                            sym("vstore"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            sym("dp"),
                                            sym("end"),
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), sym("end")]
                                        ],
                                        vec![
                                            sym("vstore"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            sym("dp"),
                                            vec![sym("+"), sym("end"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), vec![sym("+"), sym("end"), 16]]
                                        ]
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
                ]
            ]
        ]
    ]
}

/// Part 5 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_arena_evac_val",
            vec![vec![sym("v_i"), sym("i64")], vec![sym("a_s"), sym("i64")], vec![sym("a_e"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("ob0"), sym("i64"), vec![sym("tc-load"), sym("old-bump")]],
                    vec![
                        sym("root_i"),
                        sym("i64"),
                        vec![sym("call"), "rt_w1s_arena_evac_copy", sym("v_i"), sym("a_s"), sym("a_e")]
                    ],
                    vec![sym("asz"), sym("i64"), vec![sym("-"), sym("a_e"), sym("a_s")]],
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
                    vec![sym("scan"), sym("i64"), sym("ob0")],
                    vec![sym("to_p"), sym("i64"), vec![sym("tc-load"), sym("old-bump")]]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("scan"), sym("to_p")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 0]],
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
                                vec![sym("set!"), sym("sb"), vec![sym("+"), sym("scan"), 8]],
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
                                    vec![sym("=="), sym("sub"), 232],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("sb"), vec![sym("+"), sym("scan"), 16]],
                                        vec![sym("set!"), sym("se"), vec![sym("+"), sym("scan"), sym("totb")]]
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
                                            vec![sym("=="), sym("sub"), 168],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("sb"), vec![sym("+"), sym("scan"), 16]],
                                                vec![sym("set!"), sym("se"), vec![sym("+"), sym("scan"), 24]]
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
                            ]
                        ],
                        vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), sym("totb")]],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("sb"), sym("se")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("ov"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0]],
                                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("ov"), 7]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u<"), vec![sym("-"), sym("tg"), 1], 6],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("obj"), sym("i64"), vec![sym("-"), sym("ov"), sym("tg")]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("u<"), vec![sym("-"), sym("obj"), sym("a_s")], sym("asz")],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("obj")]],
                                                    vec![sym("chdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 0]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("and"), sym("chdr"), 1], 0],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), sym("sb")],
                                                        0,
                                                        vec![sym("or"), vec![sym("-"), sym("chdr"), 1], sym("tg")]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("to_p")]],
                                                            vec![sym("ctot"), sym("i64"), vec![sym("shr"), sym("chdr"), 8]]
                                                        ],
                                                        vec![sym("store"), sym("i64"), sym("dp"), 0, sym("chdr")],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), sym("ctot"), 24],
                                                            vec![
                                                                sym("vstore"),
                                                                vec![sym("vec"), sym("i8"), 16],
                                                                sym("dp"),
                                                                8,
                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), 8]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("u>="), sym("ctot"), 56],
                                                                vec![
                                                                    sym("let"),
                                                                    vec![vec![sym("end"), sym("i64"), vec![sym("-"), sym("ctot"), 32]], vec![sym("off"), sym("i64"), 8]],
                                                                    vec![
                                                                        sym("while"),
                                                                        vec![sym("<"), sym("off"), sym("end")],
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
                                                                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 32]]
                                                                    ],
                                                                    vec![
                                                                        sym("vstore"),
                                                                        vec![sym("vec"), sym("i8"), 16],
                                                                        sym("dp"),
                                                                        sym("end"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), sym("end")]
                                                                    ],
                                                                    vec![
                                                                        sym("vstore"),
                                                                        vec![sym("vec"), sym("i8"), 16],
                                                                        sym("dp"),
                                                                        vec![sym("+"), sym("end"), 16],
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("op"), vec![sym("+"), sym("end"), 16]]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("=="), sym("ctot"), 32],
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
                                                                        vec![sym("=="), sym("ctot"), 40],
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
                                                                            vec![sym("=="), sym("ctot"), 48],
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
                                                                                vec![sym("=="), sym("ctot"), 16],
                                                                                vec![sym("store"), sym("i64"), sym("dp"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![sym("store"), sym("i64"), sym("op"), 0, vec![sym("or"), sym("to_p"), 1]],
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), sym("sb")],
                                                            0,
                                                            vec![sym("or"), sym("to_p"), sym("tg")]
                                                        ],
                                                        vec![sym("set!"), sym("to_p"), vec![sym("+"), sym("to_p"), sym("ctot")]]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("u<"), vec![sym("-"), sym("obj"), sym("ns")], sym("nsz")],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("=="), vec![sym("tc-load"), sym("remset-buf")], 0],
                                                            vec![sym(">="), vec![sym("tc-load"), sym("remset-count")], vec![sym("tc-load"), sym("remset-cap")]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), vec![sym("call"), "rt_w1s_rem_try_grow"], 0],
                                                            vec![
                                                                sym("progn"),
                                                                vec![
                                                                    sym("call-void"),
                                                                    "rt_w1s_arena_evac_abort",
                                                                    sym("v_i"),
                                                                    sym("ob0"),
                                                                    sym("to_p"),
                                                                    sym("a_s"),
                                                                    sym("asz")
                                                                ],
                                                                vec![sym("ret"), sym("root_i")]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![sym("call-void"), "rt_rem_slot", sym("sb"), sym("ov")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("sb"), vec![sym("+"), sym("sb"), 8]]
                        ]
                    ]
                ],
                vec![sym("tc-store"), sym("old-bump"), sym("to_p")],
                vec![
                    sym("let"),
                    vec![vec![sym("evac_bytes"), sym("i64"), vec![sym("-"), sym("to_p"), sym("ob0")]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                                vec![
                                    sym("sbhp"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                ],
                                vec![
                                    sym("used"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), sym("cur_hp"), sym("sbhp")],
                                        vec![sym("-"), sym("cur_hp"), sym("sbhp")],
                                        0
                                    ]
                                ],
                                vec![
                                    sym("charge"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("u>"), sym("evac_bytes"), sym("used")], sym("evac_bytes"), sym("used")]
                                ],
                                vec![
                                    sym("mlft"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("charge"), sym("mlft")],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0, 0],
                                    vec![sym("call-void"), "rt_w1s_fatal_sb_mem"],
                                    vec![sym("ret"), sym("root_i")]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]],
                                0,
                                vec![sym("-"), sym("mlft"), sym("charge")]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]],
                                0,
                                sym("cur_hp")
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_w1s_arena_do_reset", sym("tc"), sym("a_s")],
                vec![sym("ret"), sym("root_i")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_evac_slots",
            vec![vec![sym("p"), sym("i64")], vec![sym("hdr"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sub"), 8],
                    vec![sym("ret"), vec![sym("+"), sym("p"), 8], vec![sym("+"), sym("p"), 24]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("sub"), 232], vec![sym("=="), sym("sub"), 32]],
                    vec![
                        sym("ret"),
                        vec![sym("+"), sym("p"), vec![sym("if"), vec![sym("=="), sym("sub"), 32], 32, 16]],
                        vec![sym("+"), sym("p"), vec![sym("shr"), sym("hdr"), 8]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sub"), 104],
                    vec![
                        sym("ret"),
                        vec![sym("+"), sym("p"), 16],
                        vec![
                            sym("+"),
                            vec![sym("+"), sym("p"), 16],
                            vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8], 3]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sub"), 168],
                    vec![sym("ret"), vec![sym("+"), sym("p"), 16], vec![sym("+"), sym("p"), 24]]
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
                    vec![sym("ret"), vec![sym("+"), sym("p"), 8], vec![sym("+"), sym("p"), 16]]
                ],
                vec![sym("ret"), sym("p"), sym("p")]
            ]
        ]
    ]
}

/// Part 6 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 5 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_part_06() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_evac_unfwd",
            vec![vec![sym("w"), sym("i64")], vec![sym("a_s"), sym("i64")], vec![sym("asz"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]],
                vec![sym("if"), vec![sym("u>="), vec![sym("-"), sym("tg"), 1], 6], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), sym("tg")]]],
                    vec![
                        sym("if"),
                        vec![sym("u>="), vec![sym("-"), sym("obj"), sym("a_s")], sym("asz")],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]],
                        vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("h"), 1], 0], vec![sym("ret")]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("obj")],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("h"), 1]], 0]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("h"), 1]], 0, sym("obj")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_arena_evac_abort",
            vec![
                vec![sym("v_i"), sym("i64")],
                vec![sym("ob0"), sym("i64")],
                vec![sym("to_p"), sym("i64")],
                vec![sym("a_s"), sym("i64")],
                vec![sym("asz"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_w1s_evac_unfwd", sym("v_i"), sym("a_s"), sym("asz")],
            vec![
                sym("let"),
                vec![vec![sym("scan"), sym("i64"), sym("ob0")]],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("scan"), sym("to_p")],
                    vec![
                        sym("let"),
                        vec![vec![sym("o"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 0]]],
                        vec![
                            sym("if"),
                            vec![sym("u>="), vec![sym("-"), sym("o"), sym("a_s")], sym("asz")],
                            vec![sym("break")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("o")], 0]]],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("sb"), sym("i64")], vec![sym("se"), sym("i64")]],
                                vec![sym("call"), "rt_w1s_evac_slots", sym("o"), sym("hdr")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("sp"), sym("i64"), sym("sb")]],
                                    vec![
                                        sym("while"),
                                        vec![sym("u<"), sym("sp"), sym("se")],
                                        vec![
                                            sym("call-void"),
                                            "rt_w1s_evac_unfwd",
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0],
                                            sym("a_s"),
                                            sym("asz")
                                        ],
                                        vec![sym("set!"), sym("sp"), vec![sym("+"), sym("sp"), 8]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), vec![sym("shr"), sym("hdr"), 8]]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("cnt"), sym("i64"), vec![sym("tc-load"), sym("remset-count")]],
                    vec![sym("rbuf"), sym("i64"), vec![sym("tc-load"), sym("remset-buf")]]
                ],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym(">"), sym("cnt"), 0],
                        vec![
                            sym("u<"),
                            vec![
                                sym("-"),
                                vec![
                                    sym("loadx"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("rbuf")],
                                    vec![sym("-"), sym("cnt"), 1],
                                    8,
                                    0
                                ],
                                sym("ob0")
                            ],
                            vec![sym("-"), sym("to_p"), sym("ob0")]
                        ]
                    ],
                    vec![sym("set!"), sym("cnt"), vec![sym("-"), sym("cnt"), 1]]
                ],
                vec![sym("tc-store"), sym("remset-count"), sym("cnt")]
            ],
            vec![
                sym("if"),
                vec![sym("u>"), sym("to_p"), sym("ob0")],
                vec![
                    sym("memset"),
                    vec![sym("i64->ptr"), sym("ob0")],
                    vec![sym("trunc"), sym("i8"), 0],
                    vec![sym("-"), sym("to_p"), sym("ob0")]
                ]
            ],
            vec![sym("tc-store"), sym("old-bump"), sym("ob0")],
            vec![sym("tailcall"), "rt_gc_oom"]
        ],
        vec![
            sym("routine"),
            "rt_w1s_remset_ptr_obj_p",
            vec![vec![sym("from"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("rcnt"), sym("i64"), vec![sym("tc-load"), sym("remset-count")]],
                    vec![sym("rbuf"), sym("i64"), vec![sym("tc-load"), sym("remset-buf")]],
                    vec![sym("ri"), sym("i64"), sym("from")],
                    vec![sym("wi"), sym("i64"), sym("from")],
                    vec![sym("found"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("rbuf"), 0], vec![sym(">="), sym("from"), sym("rcnt")]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("ri"), sym("rcnt")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("e"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("rbuf")], sym("ri"), 8, 0]
                            ],
                            vec![sym("keep"), sym("i64"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("e"), 1], 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("hdr"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("e"), 1]], 0]
                                    ],
                                    vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("hdr"), 1], 0],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("sub"), 8],
                                            vec![sym("=="), sym("sub"), 24],
                                            vec![sym("=="), sym("sub"), 32],
                                            vec![sym("=="), sym("sub"), 40],
                                            vec![sym("=="), sym("sub"), 64],
                                            vec![sym("=="), sym("sub"), 104],
                                            vec![sym("=="), sym("sub"), 120],
                                            vec![sym("=="), sym("sub"), 152],
                                            vec![sym("=="), sym("sub"), 168],
                                            vec![sym("=="), sym("sub"), 176],
                                            vec![sym("=="), sym("sub"), 200],
                                            vec![sym("=="), sym("sub"), 232]
                                        ],
                                        vec![sym("set!"), sym("found"), 1],
                                        vec![sym("set!"), sym("keep"), 0]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("keep"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("rbuf")], sym("wi"), 8, 0, sym("e")],
                                vec![sym("set!"), sym("wi"), vec![sym("+"), sym("wi"), 1]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("ri"), vec![sym("+"), sym("ri"), 1]]
                ],
                vec![sym("tc-store"), sym("remset-count"), sym("wi")],
                vec![sym("ret"), sym("found")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_arena_exit_mv",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("depth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]]],
                vec![sym("if"), vec![sym("=="), sym("depth"), 0], vec![sym("ret")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![sym("new_depth"), sym("i64"), vec![sym("-"), sym("depth"), 1]],
                        vec![sym("arr"), sym("i64"), vec![sym("+"), sym("tc"), 63424]],
                        vec![
                            sym("new_abase"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("new_depth"), 0],
                                0,
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), sym("arr"), vec![sym("shl"), vec![sym("-"), sym("new_depth"), 1], 5]]
                                    ],
                                    0
                                ]
                            ]
                        ]
                    ],
                    vec![sym("tc-store"), sym("arena-depth"), sym("new_depth")],
                    vec![sym("tc-store"), sym("arena-base"), sym("new_abase")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("new_depth"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("outer"),
                                    sym("i64"),
                                    vec![sym("+"), sym("arr"), vec![sym("shl"), vec![sym("-"), sym("new_depth"), 1], 5]]
                                ]
                            ],
                            vec![
                                sym("tc-store"),
                                sym("arena-epoch"),
                                vec![
                                    sym("loadx"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 72192]],
                                    sym("new_depth"),
                                    8,
                                    0
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("outer")],
                                16,
                                vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("outer")], 16], 1]
                            ],
                            vec![sym("ret")]
                        ],
                        vec![sym("tailcall"), "rt_w1s_nursery_shrink"]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_arena_reset_ret",
            vec![vec![sym("v"), sym("val")], vec![sym("tc"), sym("i64")], vec![sym("saved_hp"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_arena_do_reset", sym("tc"), sym("saved_hp")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                        0
                    ],
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0],
                            4611686018427387904
                        ],
                        0
                    ]
                ],
                vec![sym("tailcall"), "rt_w1s_arena_shrink_ret", sym("v")]
            ],
            vec![sym("ret"), sym("v")]
        ]
    ]
}

/// Part 7 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 4 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_part_07() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_arena_exit_evac",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("saved_hp"), sym("i64")],
                vec![sym("cur_hp"), sym("i64")],
                vec![sym("new_depth"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("arr"), sym("i64"), vec![sym("+"), sym("tc"), 63424]],
                    vec![sym("max_need"), sym("i64"), vec![sym("-"), sym("cur_hp"), sym("saved_hp")]],
                    vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]],
                    vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("os"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("alt_s"), sym("i64"), vec![sym("tc-load"), sym("old-alt-start")]],
                            vec![sym("alt_e"), sym("i64"), vec![sym("tc-load"), sym("old-alt-end")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("alt_s"), 1], 0],
                            vec![sym("call-void"), "rt_w1s_ring_leave", 0, 0],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("alt_s"), 0], vec![sym("u>"), sym("alt_e"), sym("alt_s")]],
                                vec![
                                    sym("progn"),
                                    vec![sym("sys-void"), sym("munmap"), sym("alt_s"), vec![sym("-"), sym("alt_e"), sym("alt_s")]],
                                    vec![sym("tc-store"), sym("old-alt-start"), 0],
                                    vec![sym("tc-store"), sym("old-alt-end"), 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("init_need"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u>"), sym("max_need"), sym("mcap")]],
                                        sym("mcap"),
                                        sym("max_need")
                                    ]
                                ],
                                vec![
                                    sym("isz"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_w1s_old_init_sz", sym("init_need"), vec![sym("tc-load"), sym("nursery-size")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_w1s_old_try_init", sym("isz")], 0],
                                vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), sym("v")]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("os2"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                        vec![sym("oe2"), sym("i64"), vec![sym("tc-load"), sym("old-end")]],
                        vec![
                            sym("lim_oe"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">"), sym("mcap"), 0],
                                    vec![sym("u>"), vec![sym("-"), sym("oe2"), sym("os2")], sym("mcap")]
                                ],
                                vec![sym("+"), sym("os2"), sym("mcap")],
                                sym("oe2")
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("u>"),
                            vec![sym("+"), vec![sym("tc-load"), sym("old-bump")], sym("max_need")],
                            sym("lim_oe")
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("kept"), sym("val"), sym("v")]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("sbhp"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), sym("cur_hp"), sym("sbhp")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("recl"), sym("i64"), vec![sym("-"), sym("cur_hp"), sym("sbhp")]],
                                                vec![
                                                    sym("mlft"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("u>"), sym("recl"), sym("mlft")],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0, 0],
                                                    vec![sym("call-void"), "rt_w1s_fatal_sb_mem"],
                                                    vec![sym("ret"), sym("kept")]
                                                ]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]],
                                                0,
                                                vec![sym("-"), sym("mlft"), sym("recl")]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]],
                                                0,
                                                sym("cur_hp")
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("orig_hl"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]], 0]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("!="), sym("orig_hl"), 0], vec![sym("hl-set"), sym("orig_hl")]]
                                    ]
                                ]
                            ],
                            vec![sym("tc-store"), sym("is-major"), 1],
                            vec![sym("call-void"), "rt_gc_entry"],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("nhp"), sym("i64"), vec![sym("hp-get")]],
                                        vec![sym("nhl"), sym("i64"), vec![sym("hl-get")]],
                                        vec![
                                            sym("mlft2"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                        ],
                                        vec![
                                            sym("avail2"),
                                            sym("i64"),
                                            vec![sym("if"), vec![sym("u>="), sym("nhl"), sym("nhp")], vec![sym("-"), sym("nhl"), sym("nhp")], 0]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]], 0, sym("nhl")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0, sym("nhp")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 416]], 0, sym("nhp")],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), sym("mlft2"), sym("avail2")],
                                        vec![sym("hl-set"), vec![sym("+"), sym("nhp"), sym("mlft2")]]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("kept")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("evac_v"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1s_arena_evac_val",
                                    vec![sym("val->i64"), sym("v")],
                                    sym("saved_hp"),
                                    sym("cur_hp")
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("new_depth"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("outer"),
                                        sym("i64"),
                                        vec![sym("+"), sym("arr"), vec![sym("shl"), vec![sym("-"), sym("new_depth"), 1], 5]]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("outer")],
                                    16,
                                    vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("outer")], 16], 1]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                                        0
                                    ],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("and"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0],
                                            4611686018427387904
                                        ],
                                        0
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_w1s_arena_shrink_ret", vec![sym("i64->val"), sym("evac_v")]]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), sym("evac_v")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_arena_exit_remchk",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("depth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]],
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("new_depth"), sym("i64"), vec![sym("-"), sym("depth"), 1]],
                    vec![sym("arr"), sym("i64"), vec![sym("+"), sym("tc"), 63424]],
                    vec![sym("ent"), sym("i64"), vec![sym("+"), sym("arr"), vec![sym("shl"), sym("new_depth"), 5]]],
                    vec![
                        sym("saved_hp"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 0]
                    ],
                    vec![
                        sym("saved_ep"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 8]
                    ],
                    vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("call"), "rt_w1s_remset_ptr_obj_p", vec![sym("shr"), sym("saved_ep"), 32]],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_arena_exit_mv"], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("new_abase"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("new_depth"), 0],
                                0,
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), sym("arr"), vec![sym("shl"), vec![sym("-"), sym("new_depth"), 1], 5]]
                                    ],
                                    0
                                ]
                            ]
                        ]
                    ],
                    vec![sym("tc-store"), sym("arena-depth"), sym("new_depth")],
                    vec![sym("tc-store"), sym("arena-base"), sym("new_abase")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("new_depth"), 0],
                        vec![
                            sym("tc-store"),
                            sym("arena-epoch"),
                            vec![
                                sym("loadx"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 72192]],
                                sym("new_depth"),
                                8,
                                0
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("vw"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                        vec![sym("tg"), sym("i64"), vec![sym("and"), sym("vw"), 7]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u<"), vec![sym("-"), sym("tg"), 1], 6],
                            vec![
                                sym("u<"),
                                vec![sym("-"), vec![sym("-"), sym("vw"), sym("tg")], sym("saved_hp")],
                                vec![sym("-"), sym("cur_hp"), sym("saved_hp")]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1s_arena_exit_evac",
                            sym("v"),
                            sym("saved_hp"),
                            sym("cur_hp"),
                            sym("new_depth")
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_w1s_arena_do_reset", sym("tc"), sym("saved_hp")],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("new_depth"), 0],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                            0
                        ],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0],
                                4611686018427387904
                            ],
                            0
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1s_arena_shrink_ret", sym("v")]
                ],
                vec![sym("ret"), sym("v")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_arena_exit_dirty",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("depth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]],
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("new_depth"), sym("i64"), vec![sym("-"), sym("depth"), 1]],
                    vec![
                        sym("ent"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("+"), sym("tc"), 63424], vec![sym("shl"), sym("new_depth"), 5]]
                    ]
                ],
                vec![sym("tc-store"), sym("arena-depth"), sym("new_depth")],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("new_depth"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("outer"), sym("i64"), vec![sym("-"), sym("ent"), 32]]],
                        vec![
                            sym("tc-store"),
                            sym("arena-base"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("outer")], 0]
                        ],
                        vec![
                            sym("tc-store"),
                            sym("arena-epoch"),
                            vec![
                                sym("loadx"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 72192]],
                                sym("new_depth"),
                                8,
                                0
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("outer")],
                            16,
                            vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("outer")], 16], 1]
                        ],
                        vec![sym("ret"), sym("v")]
                    ]
                ],
                vec![sym("tc-store"), sym("arena-base"), 0],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("and"),
                            vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("u<"),
                                vec![
                                    sym("+"),
                                    vec![sym("tc-load"), sym("nursery-start")],
                                    vec![sym("tc-load"), sym("nursery-size")]
                                ],
                                vec![sym("tc-load"), sym("nursery-end")]
                            ]
                        ],
                        vec![
                            sym("and"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                                0
                            ],
                            vec![
                                sym("!="),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0],
                                    4611686018427387904
                                ],
                                0
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1s_arena_shrink_ret", sym("v")]
                ],
                vec![sym("ret"), sym("v")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_arena_shrink_ret",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_nursery_shrink"],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                            0
                        ],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0],
                                4611686018427387904
                            ],
                            0
                        ],
                        vec![
                            sym("=="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122904]], 0],
                            0
                        ],
                        vec![
                            sym("or"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 0],
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 3]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 123000]], 0, -1],
                        vec![sym("call-void"), "rt_gc_entry"],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 123000]], 0, 0]
                    ]
                ]
            ],
            vec![sym("ret"), sym("v")]
        ]
    ]
}

/// Part 8 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 4 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_part_08() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_arena_exit",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("depth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("depth"), 1],
                    vec![sym("tailcall"), "rt_w1s_arena_exit_nest", sym("v")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![sym("ent"), sym("i64"), vec![sym("+"), sym("tc"), 63424]],
                        vec![sym("flags"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("flags"), 1], 0],
                        vec![sym("tailcall"), "rt_w1s_arena_exit_dirty", sym("v")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 8], 4294967295],
                            vec![
                                sym("and"),
                                vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], vec![sym("tc-load"), sym("gc-major-cnt")]],
                                4294967295
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1s_arena_exit_dirty", sym("v")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("saved_hp"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 0]
                            ],
                            vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<="), sym("cur_hp"), sym("saved_hp")],
                            vec![sym("tailcall"), "rt_w1s_arena_exit_dirty", sym("v")]
                        ],
                        vec![sym("tc-store"), sym("mv-roots"), 0, vec![None]],
                        vec![sym("tc-store"), sym("mv-roots"), 1, vec![None]],
                        vec![sym("tc-store"), sym("mv-roots"), 2, vec![None]],
                        vec![sym("tc-store"), sym("mv-roots"), 3, vec![None]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("flags"), 2], 0],
                            vec![sym("tailcall"), "rt_w1s_arena_exit_remchk", sym("v")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("z"), sym("i64"), vec![sym("-"), sym("depth"), 1]]],
                            vec![sym("tc-store"), sym("arena-depth"), sym("z")],
                            vec![sym("tc-store"), sym("arena-base"), sym("z")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("vw"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                                vec![sym("tg"), sym("i64"), vec![sym("and"), sym("vw"), 7]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("u<"), vec![sym("-"), sym("tg"), 1], 6],
                                    vec![
                                        sym("u<"),
                                        vec![sym("-"), vec![sym("-"), sym("vw"), sym("tg")], sym("saved_hp")],
                                        vec![sym("-"), sym("cur_hp"), sym("saved_hp")]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_w1s_arena_exit_evac", sym("v"), sym("saved_hp"), sym("cur_hp"), 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0],
                                    0
                                ],
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                            ],
                            vec![sym("tailcall"), "rt_w1s_arena_reset_ret", sym("v"), sym("tc"), sym("saved_hp")]
                        ],
                        vec![sym("hp-set"), sym("saved_hp")],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("u<"),
                                    vec![
                                        sym("+"),
                                        vec![sym("tc-load"), sym("nursery-start")],
                                        vec![sym("tc-load"), sym("nursery-size")]
                                    ],
                                    vec![sym("tc-load"), sym("nursery-end")]
                                ],
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                                        0
                                    ],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("and"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0],
                                            4611686018427387904
                                        ],
                                        0
                                    ]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_w1s_arena_shrink_ret", sym("v")]
                        ],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_arena_exit_nest",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("depth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]]],
                vec![sym("if"), vec![sym("=="), sym("depth"), 0], vec![sym("ret"), sym("v")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![sym("new_depth"), sym("i64"), vec![sym("-"), sym("depth"), 1]],
                        vec![
                            sym("ent"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("+"), sym("tc"), 63424], vec![sym("shl"), sym("new_depth"), 5]]
                        ],
                        vec![sym("flags"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("flags"), 1], 0],
                        vec![sym("tailcall"), "rt_w1s_arena_exit_dirty", sym("v")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 8], 4294967295],
                            vec![
                                sym("and"),
                                vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], vec![sym("tc-load"), sym("gc-major-cnt")]],
                                4294967295
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1s_arena_exit_dirty", sym("v")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("saved_hp"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 0]
                            ],
                            vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<="), sym("cur_hp"), sym("saved_hp")],
                            vec![sym("tailcall"), "rt_w1s_arena_exit_dirty", sym("v")]
                        ],
                        vec![sym("tc-store"), sym("mv-roots"), 0, vec![None]],
                        vec![sym("tc-store"), sym("mv-roots"), 1, vec![None]],
                        vec![sym("tc-store"), sym("mv-roots"), 2, vec![None]],
                        vec![sym("tc-store"), sym("mv-roots"), 3, vec![None]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("flags"), 2], 0],
                            vec![sym("tailcall"), "rt_w1s_arena_exit_remchk", sym("v")]
                        ],
                        vec![sym("tc-store"), sym("arena-depth"), sym("new_depth")],
                        vec![
                            sym("tc-store"),
                            sym("arena-base"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ent"), 32]], 0]
                        ],
                        vec![
                            sym("tc-store"),
                            sym("arena-epoch"),
                            vec![
                                sym("loadx"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 72192]],
                                sym("new_depth"),
                                8,
                                0
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("vw"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                                vec![sym("tg"), sym("i64"), vec![sym("and"), sym("vw"), 7]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("u<"), vec![sym("-"), sym("tg"), 1], 6],
                                    vec![
                                        sym("u<"),
                                        vec![sym("-"), vec![sym("-"), sym("vw"), sym("tg")], sym("saved_hp")],
                                        vec![sym("-"), sym("cur_hp"), sym("saved_hp")]
                                    ]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1s_arena_exit_evac",
                                    sym("v"),
                                    sym("saved_hp"),
                                    sym("cur_hp"),
                                    sym("new_depth")
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0],
                                    0
                                ],
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                            ],
                            vec![sym("tailcall"), "rt_w1s_arena_reset_ret", sym("v"), sym("tc"), sym("saved_hp")]
                        ],
                        vec![sym("hp-set"), sym("saved_hp")],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ]
    ]
}

/// Per-TC hold table: [capacity, length], dense [mapping | mark] words, then 2*capacity buckets.
/// Buckets are dense indices plus one, never addresses or owning references. Capacity is a power of two.
// local
fn xa_air_rt_w1s_sbin_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_sbin_bytes",
            vec![vec![sym("cap"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("pgmask"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16383, 4095]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("and"),
                        vec![sym("+"), vec![sym("+"), 16, vec![sym("*"), sym("cap"), 24]], sym("pgmask")],
                        vec![sym("xor"), sym("pgmask"), -1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_sbin_slot",
            vec![vec![sym("tab"), sym("i64")], vec![sym("m"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0]],
                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), 16]]],
                    vec![
                        sym("buckets"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("+"), sym("tab"), 16], vec![sym("shl"), sym("cap"), 3]]
                    ],
                    vec![sym("mask"), sym("i64"), vec![sym("-"), vec![sym("shl"), sym("cap"), 1], 1]],
                    vec![
                        sym("i"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("shr"), vec![sym("*"), vec![sym("shr"), sym("m"), 12], -7046029254386353131], 32],
                            sym("mask")
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("slot"), sym("i64"), vec![sym("+"), sym("buckets"), vec![sym("shl"), sym("i"), 3]]],
                            vec![sym("entry"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("entry"), 0],
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("and"),
                                        vec![sym("loadx"), sym("i64"), sym("ep"), vec![sym("-"), sym("entry"), 1], 8, 0],
                                        -2
                                    ],
                                    sym("m")
                                ]
                            ],
                            vec![sym("ret"), sym("slot")]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("and"), vec![sym("+"), sym("i"), 1], sym("mask")]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_sbin_reindex",
            vec![vec![sym("tab"), sym("i64")], vec![sym("len"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0]],
                    vec![sym("ep"), sym("i64"), vec![sym("+"), sym("tab"), 16]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("memset"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("ep"), vec![sym("shl"), sym("cap"), 3]]],
                    vec![sym("trunc"), sym("i8"), 0],
                    vec![sym("shl"), sym("cap"), 4]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("len")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("m"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], sym("i"), 8, 0],
                                    -2
                                ]
                            ],
                            vec![sym("slot"), sym("i64"), vec![sym("call"), "rt_w1s_sbin_slot", sym("tab"), sym("m")]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_sbin_mark_in",
            vec![vec![sym("tab"), sym("i64")], vec![sym("m"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("slot"), sym("i64"), vec![sym("call"), "rt_w1s_sbin_slot", sym("tab"), sym("m")]],
                    vec![sym("entry"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("entry"), 0],
                    vec![
                        sym("storex"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), 16]],
                        vec![sym("-"), sym("entry"), 1],
                        8,
                        0,
                        vec![sym("or"), sym("m"), 1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_sbin_mark",
            vec![vec![sym("m"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tab"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 69648]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tab"), 0],
                    vec![sym("call-void"), "rt_w1s_sbin_mark_in", sym("tab"), sym("m")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_sbin_sweep",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tab"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tab"), 0], vec![sym("ret")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("len"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8]],
                        vec![sym("ep"), sym("i64"), vec![sym("+"), sym("tab"), 16]],
                        vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                        vec![
                            sym("can_pool"),
                            sym("b1"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("call"), "rt_w1s_max_heap_cap"], 0],
                                vec![sym("!="), sym("sb"), 1],
                                vec![sym("!="), sym("sb"), 2],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                                    0
                                ],
                                vec![sym("u>="), vec![sym("tc-load"), sym("nursery-size")], 1048576]
                            ]
                        ],
                        vec![sym("i"), sym("i64"), 0],
                        vec![sym("w"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("len")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("marked"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], sym("i"), 8, 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("marked"), 1], 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("storex"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("ep")],
                                        sym("w"),
                                        8,
                                        0,
                                        vec![sym("and"), sym("marked"), -2]
                                    ],
                                    vec![sym("set!"), sym("w"), vec![sym("+"), sym("w"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    sym("can_pool"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("marked")], 8, -1], 1],
                                        vec![
                                            sym("call-void"),
                                            "rt_w1s_slab_pool_put",
                                            sym("marked"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("marked")], 0]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_w1s_los_drop", sym("marked")]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("w"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("tbytes"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1s_sbin_bytes",
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0]
                                    ]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]], 0, 0],
                            vec![
                                sym("impl"),
                                vec![sym("apple"), vec![sym("call-void"), "rt_pal_munmap_raw", sym("tab"), sym("tbytes")]],
                                vec![sym("portable"), vec![sym("sys-void"), sym("munmap"), sym("tab"), sym("tbytes")]]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8, sym("w")],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("w"), sym("len")],
                                vec![sym("call-void"), "rt_w1s_sbin_reindex", sym("tab"), sym("w")]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69704]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69712]], 0, 0]
        ]
    ]
}

/// Bounded process-wide large-slab reuse pool (Part 1: TTAS lock, exact-size LIFO pop, and full drain).
/// Layout of rt_slab_pool (536 B): [0]=lock, [8]=cnt (0..32), [16]=total_bytes (<= 33816576), [24+16*i]={addr, bytes}.
// local
fn xa_air_rt_w1s_slab_pool_part_1() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_slab_pool_lock",
            vec![vec![sym("p"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("linux-kernel"),
                    vec![
                        sym("while"),
                        vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("p"), 0, 1], 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("s"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), sym("p"), 0], 0],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("s"), 64],
                                    vec![sym("progn"), vec![sym("spin-hint")], vec![sym("set!"), sym("s"), vec![sym("+"), sym("s"), 1]]],
                                    vec![sym("progn"), vec![sym("sys-void"), sym("sched_yield")], vec![sym("set!"), sym("s"), 0]]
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
            "rt_w1s_slab_pool_get",
            vec![vec![sym("bytes"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("linux-kernel"),
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("u<"), sym("bytes"), 262144], vec![sym("u>"), sym("bytes"), 16793600]],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_slab_pool"]]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("p"), 8], 0],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("p"), 0, 1], 0],
                            vec![sym("call-void"), "rt_w1s_slab_pool_lock", sym("p")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 8]],
                                vec![sym("i"), sym("i64"), vec![sym("-"), sym("cnt"), 1]],
                                vec![sym("found"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym(">="), sym("i"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("off"), sym("i64"), vec![sym("+"), 24, vec![sym("shl"), sym("i"), 4]]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("=="),
                                            vec![sym("load"), sym("i64"), sym("p"), vec![sym("+"), sym("off"), 8]],
                                            sym("bytes")
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("last"), sym("i64"), vec![sym("-"), sym("cnt"), 1]]],
                                            vec![sym("set!"), sym("found"), vec![sym("load"), sym("i64"), sym("p"), sym("off")]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("i"), sym("last")],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("loff"), sym("i64"), vec![sym("+"), 24, vec![sym("shl"), sym("last"), 4]]]],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        sym("p"),
                                                        sym("off"),
                                                        vec![sym("load"), sym("i64"), sym("p"), sym("loff")]
                                                    ],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        sym("p"),
                                                        vec![sym("+"), sym("off"), 8],
                                                        vec![sym("load"), sym("i64"), sym("p"), vec![sym("+"), sym("loff"), 8]]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("loff2"), sym("i64"), vec![sym("+"), 24, vec![sym("shl"), sym("last"), 4]]]],
                                                vec![sym("store"), sym("i64"), sym("p"), sym("loff2"), 0],
                                                vec![sym("store"), sym("i64"), sym("p"), vec![sym("+"), sym("loff2"), 8], 0]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("p"), 8, sym("last")],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("p"),
                                                16,
                                                vec![sym("-"), vec![sym("load"), sym("i64"), sym("p"), 16], sym("bytes")]
                                            ],
                                            vec![sym("break")]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]]
                            ],
                            vec![sym("store-rel"), sym("i64"), sym("p"), 0, 0],
                            vec![sym("ret"), sym("found")]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_slab_pool_drain",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("linux-kernel"),
                    vec![
                        sym("let"),
                        vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_slab_pool"]]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("p"), 8], 0],
                            vec![sym("ret")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("ev"), sym("ptr"), vec![sym("alloca"), 512]], vec![sym("ev_n"), sym("i64"), 0]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("p"), 0, 1], 0],
                                vec![sym("call-void"), "rt_w1s_slab_pool_lock", sym("p")]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 8]],
                                    vec![sym("i"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("cnt")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("off"), sym("i64"), vec![sym("+"), 24, vec![sym("shl"), sym("i"), 4]]],
                                            vec![sym("eoff"), sym("i64"), vec![sym("shl"), sym("i"), 4]]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("ev"),
                                            sym("eoff"),
                                            vec![sym("load"), sym("i64"), sym("p"), sym("off")]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("ev"),
                                            vec![sym("+"), sym("eoff"), 8],
                                            vec![sym("load"), sym("i64"), sym("p"), vec![sym("+"), sym("off"), 8]]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("p"), sym("off"), 0],
                                        vec![sym("store"), sym("i64"), sym("p"), vec![sym("+"), sym("off"), 8], 0]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![sym("set!"), sym("ev_n"), sym("cnt")],
                                vec![sym("store"), sym("i64"), sym("p"), 8, 0],
                                vec![sym("store"), sym("i64"), sym("p"), 16, 0]
                            ],
                            vec![sym("store-rel"), sym("i64"), sym("p"), 0, 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("j"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), sym("ev_n")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("eoff"), sym("i64"), vec![sym("shl"), sym("j"), 4]]],
                                        vec![
                                            sym("sys-void"),
                                            sym("munmap"),
                                            vec![sym("load"), sym("i64"), sym("ev"), sym("eoff")],
                                            vec![sym("load"), sym("i64"), sym("ev"), vec![sym("+"), sym("eoff"), 8]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ]
    ]
}

/// Bounded process-wide large-slab reuse pool (Part 2: metadata-scrubbing push with FIFO eviction outside the lock).
// local
fn xa_air_rt_w1s_slab_pool_part_2() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_slab_pool_put",
            vec![vec![sym("m"), sym("i64")], vec![sym("bytes"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("linux-kernel"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("m")]],
                            vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 16]],
                            vec![
                                sym("semi"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_semi_size"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u>="), sym("bytes"), 262144],
                                vec![sym("u<="), sym("bytes"), 16793600],
                                vec![sym("or"), vec![sym("<="), sym("semi"), 0], vec![sym("u>="), sym("semi"), 1048576]],
                                vec![sym("!="), vec![sym("and"), sym("hdr"), 4], 0]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("let"),
                                    vec![vec![sym("old_totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("u>="), sym("old_totb"), 16],
                                            vec![sym("u<="), sym("old_totb"), vec![sym("-"), sym("bytes"), 24]]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("mp"), vec![sym("+"), sym("old_totb"), 16], 0]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("mp"), 0, 0],
                                vec![sym("store"), sym("i64"), sym("mp"), 8, 0],
                                vec![sym("store"), sym("i64"), sym("mp"), 16, 0],
                                vec![sym("store"), sym("i64"), sym("mp"), 24, 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_slab_pool"]]],
                                        vec![sym("ev"), sym("ptr"), vec![sym("alloca"), 512]],
                                        vec![sym("ev_n"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("p"), 0, 1], 0],
                                        vec![sym("call-void"), "rt_w1s_slab_pool_lock", sym("p")]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("old_cnt"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 8]],
                                            vec![sym("cnt"), sym("i64"), sym("old_cnt")],
                                            vec![sym("tot"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 16]],
                                            vec![sym("drop"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![
                                                sym("and"),
                                                vec![sym("<"), sym("drop"), sym("cnt")],
                                                vec![
                                                    sym("or"),
                                                    vec![sym(">="), vec![sym("-"), sym("cnt"), sym("drop")], 32],
                                                    vec![sym("u>"), vec![sym("+"), sym("tot"), sym("bytes")], 33816576]
                                                ]
                                            ],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("doff"), sym("i64"), vec![sym("+"), 24, vec![sym("shl"), sym("drop"), 4]]],
                                                    vec![sym("ea"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), sym("doff")]],
                                                    vec![sym("eb"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), vec![sym("+"), sym("doff"), 8]]],
                                                    vec![sym("eoff"), sym("i64"), vec![sym("shl"), sym("ev_n"), 4]]
                                                ],
                                                vec![sym("store"), sym("i64"), sym("ev"), sym("eoff"), sym("ea")],
                                                vec![sym("store"), sym("i64"), sym("ev"), vec![sym("+"), sym("eoff"), 8], sym("eb")],
                                                vec![sym("set!"), sym("tot"), vec![sym("-"), sym("tot"), sym("eb")]],
                                                vec![sym("set!"), sym("ev_n"), vec![sym("+"), sym("ev_n"), 1]],
                                                vec![sym("set!"), sym("drop"), vec![sym("+"), sym("drop"), 1]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("drop"), 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("rem"), sym("i64"), vec![sym("-"), sym("cnt"), sym("drop")]],
                                                    vec![sym("k"), sym("i64"), 0]
                                                ],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("<"), sym("k"), sym("rem")],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("src"),
                                                                sym("i64"),
                                                                vec![sym("+"), 24, vec![sym("shl"), vec![sym("+"), sym("k"), sym("drop")], 4]]
                                                            ],
                                                            vec![sym("dst"), sym("i64"), vec![sym("+"), 24, vec![sym("shl"), sym("k"), 4]]]
                                                        ],
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            sym("p"),
                                                            sym("dst"),
                                                            vec![sym("load"), sym("i64"), sym("p"), sym("src")]
                                                        ],
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            sym("p"),
                                                            vec![sym("+"), sym("dst"), 8],
                                                            vec![sym("load"), sym("i64"), sym("p"), vec![sym("+"), sym("src"), 8]]
                                                        ]
                                                    ],
                                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                ],
                                                vec![sym("set!"), sym("cnt"), sym("rem")]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("woff"), sym("i64"), vec![sym("+"), 24, vec![sym("shl"), sym("cnt"), 4]]]],
                                            vec![sym("store"), sym("i64"), sym("p"), sym("woff"), sym("m")],
                                            vec![sym("store"), sym("i64"), sym("p"), vec![sym("+"), sym("woff"), 8], sym("bytes")]
                                        ],
                                        vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("drop"), 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("z"), sym("i64"), sym("cnt")]],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("<"), sym("z"), sym("old_cnt")],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("zoff"), sym("i64"), vec![sym("+"), 24, vec![sym("shl"), sym("z"), 4]]]],
                                                        vec![sym("store"), sym("i64"), sym("p"), sym("zoff"), 0],
                                                        vec![sym("store"), sym("i64"), sym("p"), vec![sym("+"), sym("zoff"), 8], 0]
                                                    ],
                                                    vec![sym("set!"), sym("z"), vec![sym("+"), sym("z"), 1]]
                                                ]
                                            ]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("p"), 8, sym("cnt")],
                                        vec![sym("store"), sym("i64"), sym("p"), 16, vec![sym("+"), sym("tot"), sym("bytes")]]
                                    ],
                                    vec![sym("store-rel"), sym("i64"), sym("p"), 0, 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("j"), sym("i64"), 0]],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("j"), sym("ev_n")],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("eoff"), sym("i64"), vec![sym("shl"), sym("j"), 4]]],
                                                vec![
                                                    sym("sys-void"),
                                                    sym("munmap"),
                                                    vec![sym("load"), sym("i64"), sym("ev"), sym("eoff")],
                                                    vec![sym("load"), sym("i64"), sym("ev"), vec![sym("+"), sym("eoff"), 8]]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                        ]
                                    ],
                                    vec![sym("ret")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")]
                ],
                vec![sym("apple"), vec![sym("call-void"), "rt_pal_munmap_raw", sym("m"), sym("bytes")]],
                vec![sym("portable"), vec![sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_slab_leaf_bytes",
            vec![vec![sym("need"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("u<="), sym("need"), 1064960], vec![sym("ret"), 1064960]],
            vec![sym("if"), vec![sym("u<="), sym("need"), 2113536], vec![sym("ret"), 2113536]],
            vec![sym("if"), vec![sym("u<="), sym("need"), 4210688], vec![sym("ret"), 4210688]],
            vec![sym("if"), vec![sym("u<="), sym("need"), 8404992], vec![sym("ret"), 8404992]],
            vec![sym("if"), vec![sym("u<="), sym("need"), 16793600], vec![sym("ret"), 16793600]],
            vec![sym("tailcall"), "rt_w1s_los_map_bytes", sym("need")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_worker_slab_alloc",
            vec![vec![sym("totb"), sym("i64")], vec![sym("sub"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("linux-kernel"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                            vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("tc-load"), sym("non-main")], 2],
                                vec![sym("u<"), sym("totb"), 1048576],
                                vec![sym("u>"), sym("totb"), 16777232],
                                vec![sym("!="), vec![sym("tc-load"), sym("arena-base")], 0],
                                vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                vec![sym("=="), sym("sb"), 1],
                                vec![sym("=="), sym("sb"), 2],
                                vec![sym(">"), vec![sym("call"), "rt_w1s_max_heap_cap"], 0],
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                                    0
                                ],
                                vec![sym("u<"), vec![sym("tc-load"), sym("nursery-size")], 1048576],
                                vec![
                                    sym("u>="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69704]], 0],
                                    16777216
                                ]
                            ],
                            vec![sym("ret"), 0, 0]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("bytes"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_w1s_slab_leaf_bytes", vec![sym("+"), sym("totb"), 24]]
                                ],
                                vec![sym("cached"), sym("i64"), vec![sym("call"), "rt_w1s_slab_pool_get", sym("bytes")]],
                                vec![sym("fresh"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("cached"), 0], 0, 1]],
                                vec![
                                    sym("m"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("cached"), 0],
                                        sym("cached"),
                                        vec![sym("sys"), sym("mmap"), 0, sym("bytes"), 3, 34, -1, 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w1s_slab_pool_drain"],
                                    vec![sym("set!"), sym("m"), vec![sym("sys"), sym("mmap"), 0, sym("bytes"), 3, 34, -1, 0]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                vec![sym("ret"), 0, 0]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("m")]]],
                                vec![sym("store"), sym("i64"), sym("mp"), 0, sym("bytes")],
                                vec![sym("store"), sym("i64"), sym("mp"), 8, 1],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("mp"),
                                    16,
                                    vec![sym("or"), vec![sym("shl"), sym("totb"), 8], vec![sym("or"), sym("sub"), 4]]
                                ],
                                vec![sym("store"), sym("i64"), sym("mp"), 24, sym("n")],
                                vec![sym("store"), sym("i64"), sym("mp"), vec![sym("+"), sym("totb"), 16], 0],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("call"), "rt_w1s_los_reg", sym("tc"), sym("m"), sym("totb"), 0], 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")],
                                        vec![sym("ret"), 0, 0]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("+"), sym("m"), 16], sym("fresh")]
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), 0, 0]]
            ]
        ]
    ]
}

/// Non-moving Large-Object Space (LOS) promotion helpers for pointer-free leaves (>= 256 KiB): slabs use the exact
/// xf-leaf layout ([bytes, refcnt, hdr|4, payload..., freeze_memo=0]) tracked in TC+69648 so major GC marks in O(1)
/// without copying, minor GC skips them, actor spawn/send shares them zero-copy, and actor/lib teardown frees them.
// local
fn xa_air_rt_w1s_los_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_los_map_bytes",
            vec![vec![sym("need"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("mask"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16383, 4095]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![sym("and"), vec![sym("+"), sym("need"), sym("mask")], vec![sym("xor"), sym("mask"), -1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_los_reg",
            vec![
                vec![sym("tc"), sym("i64")],
                vec![sym("m"), sym("i64")],
                vec![sym("totb"), sym("i64")],
                vec![sym("is_maj"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("tab"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]], 0]
                    ],
                    vec![
                        sym("cap"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tab"), 0],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0]
                        ]
                    ],
                    vec![
                        sym("len"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tab"), 0],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("tab"), 0], vec![sym(">="), sym("len"), sym("cap")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ncap"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("=="), sym("cap"), 0], 128, vec![sym("shl"), sym("cap"), 1]]
                            ],
                            vec![sym("tsz"), sym("i64"), vec![sym("call"), "rt_w1s_sbin_bytes", sym("ncap")]],
                            vec![sym("ntab"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("tsz"), 3, 34, -1, 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("ntab"), 0], vec![sym("u>"), sym("ntab"), -4096]],
                            vec![sym("ret"), 0]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ntab")], 0, sym("ncap")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ntab")], 8, sym("len")],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("tab"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("ntab"), 16]],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), 16]],
                                    vec![sym("shl"), sym("len"), 3]
                                ],
                                vec![sym("call-void"), "rt_w1s_sbin_reindex", sym("ntab"), sym("len")],
                                vec![
                                    sym("impl"),
                                    vec![
                                        sym("apple"),
                                        vec![
                                            sym("call-void"),
                                            "rt_pal_munmap_raw",
                                            sym("tab"),
                                            vec![sym("call"), "rt_w1s_sbin_bytes", sym("cap")]
                                        ]
                                    ],
                                    vec![
                                        sym("portable"),
                                        vec![sym("sys-void"), sym("munmap"), sym("tab"), vec![sym("call"), "rt_w1s_sbin_bytes", sym("cap")]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]],
                            0,
                            sym("ntab")
                        ],
                        vec![sym("set!"), sym("tab"), sym("ntab")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("slot"), sym("i64"), vec![sym("call"), "rt_w1s_sbin_slot", sym("tab"), sym("m")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0], 0],
                        vec![sym("ret"), 1]
                    ],
                    vec![
                        sym("storex"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), 16]],
                        sym("len"),
                        8,
                        0,
                        vec![sym("if"), vec![sym("!="), sym("is_maj"), 0], vec![sym("or"), sym("m"), 1], sym("m")]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, vec![sym("+"), sym("len"), 1]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8, vec![sym("+"), sym("len"), 1]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("is_maj"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69704]],
                                0,
                                vec![
                                    sym("+"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69704]], 0],
                                    sym("totb")
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69712]],
                                0,
                                vec![
                                    sym("+"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69712]], 0],
                                    1
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_los_try_promote",
            vec![
                vec![sym("op_i"), sym("i64")],
                vec![sym("chdr"), sym("i64")],
                vec![sym("tg"), sym("i64")],
                vec![sym("is_maj"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("wasm32"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("is_maj"), 0],
                            vec![sym(">"), vec![sym("call"), "rt_w1s_max_heap_cap"], 0]
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("chdr"), 248]],
                            vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("chdr"), 8]],
                            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                            vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("chdr"), 7], 0],
                                vec![sym("u<"), sym("totb"), 262144],
                                vec![sym("u>"), sym("totb"), 536870912],
                                vec![sym("=="), sym("sb"), 1],
                                vec![sym("=="), sym("sb"), 2],
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122904]], 0],
                                    0
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                                    0
                                ],
                                vec![sym("or"), vec![sym("=="), sym("sub"), 56], vec![sym("=="), sym("sub"), 136]]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("not"),
                                vec![
                                    sym("or"),
                                    vec![sym("and"), vec![sym("=="), sym("tg"), 2], vec![sym("=="), sym("sub"), 16]],
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("tg"), 5],
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("sub"), 56],
                                            vec![sym("=="), sym("sub"), 88],
                                            vec![sym("=="), sym("sub"), 136],
                                            vec![sym("=="), sym("sub"), 184],
                                            vec![sym("=="), sym("sub"), 248]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("bytes"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_w1s_los_map_bytes", vec![sym("+"), sym("totb"), 24]]
                                ],
                                vec![sym("cached"), sym("i64"), vec![sym("call"), "rt_w1s_slab_pool_get", sym("bytes")]],
                                vec![
                                    sym("m"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("cached"), 0],
                                        sym("cached"),
                                        vec![sym("sys"), sym("mmap"), 0, sym("bytes"), 3, 34, -1, 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w1s_slab_pool_drain"],
                                    vec![sym("set!"), sym("m"), vec![sym("sys"), sym("mmap"), 0, sym("bytes"), 3, 34, -1, 0]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                vec![sym("ret"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_w1s_los_reg", sym("tc"), sym("m"), sym("totb"), 1], 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("impl"),
                                        vec![sym("apple"), vec![sym("call-void"), "rt_pal_munmap_raw", sym("m"), sym("bytes")]],
                                        vec![sym("portable"), vec![sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")]]
                                    ],
                                    vec![sym("ret"), 0]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("m")]],
                                    vec![sym("nobj"), sym("i64"), vec![sym("+"), sym("m"), 16]]
                                ],
                                vec![sym("store"), sym("i64"), sym("mp"), 0, sym("bytes")],
                                vec![sym("store"), sym("i64"), sym("mp"), 8, 1],
                                vec![sym("store"), sym("i64"), sym("mp"), 16, vec![sym("or"), sym("chdr"), 4]],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 24]],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("op_i"), 8]],
                                    vec![sym("-"), sym("totb"), 8]
                                ],
                                vec![sym("store"), sym("i64"), sym("mp"), vec![sym("+"), sym("totb"), 16], 0],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("op_i")],
                                    0,
                                    vec![sym("or"), sym("nobj"), 1]
                                ],
                                vec![sym("ret"), vec![sym("or"), sym("nobj"), sym("tg")]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_los_drop",
            vec![vec![sym("m"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8, -1], 1],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("bytes"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 0]]],
                vec![
                    sym("impl"),
                    vec![sym("apple"), vec![sym("call-void"), "rt_pal_munmap_raw", sym("m"), sym("bytes")]],
                    vec![sym("portable"), vec![sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_los_release_all_tc",
            vec![vec![sym("tc"), sym("i64")], vec![sym("unmap_tab"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69704]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69712]], 0, 0],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tab"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tab"), 0], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("len"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8]],
                        vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0]],
                        vec![sym("ep"), sym("i64"), vec![sym("+"), sym("tab"), 16]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("len")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("m"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], sym("i"), 8, 0],
                                        -2
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_w1s_los_drop", sym("m")]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8, 0],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("unmap_tab"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("bytes"), sym("i64"), vec![sym("call"), "rt_w1s_sbin_bytes", sym("cap")]]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]], 0, 0],
                            vec![
                                sym("impl"),
                                vec![sym("apple"), vec![sym("call-void"), "rt_pal_munmap_raw", sym("tab"), sym("bytes")]],
                                vec![sym("portable"), vec![sym("sys-void"), sym("munmap"), sym("tab"), sym("bytes")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("len"), 0],
                            vec![sym("call-void"), "rt_w1s_sbin_reindex", sym("tab"), 0]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// ACR-aware initial old-gen sizing and soft-end cap for rt_old_alloc so pooled 64 KiB..2 MiB ACR actor slabs stay in
/// their bucket instead of mapping 1 MiB up front or filling past 2 MiB and thrashing raw unpooled mmap/munmap pairs.
// local
fn xa_air_rt_w1s_old_sizing_routines() -> Val {
    vec![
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
                    vec![
                        sym("pgmask"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16383, 4095]
                    ],
                    vec![
                        sym("need_sz"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("+"), sym("sz"), sym("pgmask")], vec![sym("xor"), sym("pgmask"), -1]]
                    ],
                    vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]],
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                        0
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("base0"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("u>"), sym("nsz"), 1048576], sym("nsz"), 1048576]
                            ],
                            vec![
                                sym("base_sz"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u>"), sym("base0"), sym("mcap")]],
                                    sym("mcap"),
                                    sym("base0")
                                ]
                            ]
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("if"), vec![sym("u<"), sym("base_sz"), sym("need_sz")], sym("need_sz"), sym("base_sz")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("ret"), vec![sym("if"), vec![sym("u<"), sym("need_sz"), 65536], 65536, sym("need_sz")]]
                ],
                vec![sym("if"), vec![sym("u>"), sym("need_sz"), 2097152], vec![sym("ret"), sym("need_sz")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("want0"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("+"), vec![sym("shl"), sym("sz"), 2], sym("nsz")], 4096]
                        ],
                        vec![
                            sym("want"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u>"), sym("want0"), sym("mcap")]],
                                vec![sym("if"), vec![sym("u>"), sym("need_sz"), sym("mcap")], sym("need_sz"), sym("mcap")],
                                sym("want0")
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("u<="), sym("want"), 65536], vec![sym("ret"), 65536]],
                    vec![sym("if"), vec![sym("u<="), sym("want"), 131072], vec![sym("ret"), 131072]],
                    vec![sym("if"), vec![sym("u<="), sym("want"), 262144], vec![sym("ret"), 262144]],
                    vec![sym("if"), vec![sym("u<="), sym("want"), 524288], vec![sym("ret"), 524288]],
                    vec![sym("if"), vec![sym("u<="), sym("want"), 1048576], vec![sym("ret"), 1048576]],
                    vec![sym("ret"), 2097152]
                ]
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
            vec![
                sym("let"),
                vec![vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">"), sym("mcap"), 0],
                        vec![sym("u>"), vec![sym("-"), sym("oe"), sym("os")], sym("mcap")]
                    ],
                    vec![sym("set!"), sym("oe"), vec![sym("+"), sym("os"), sym("mcap")]]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![
                        sym("=="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                        0
                    ],
                    vec![sym("=="), sym("ob"), sym("os")],
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122904]], 0],
                        0
                    ]
                ],
                vec![sym("ret"), sym("oe")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("osz"), sym("i64"), vec![sym("-"), sym("oe"), sym("os")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("osz"), 65536],
                        vec![sym("u>"), sym("osz"), 2097152],
                        vec![sym("!="), vec![sym("and"), sym("osz"), vec![sym("-"), sym("osz"), 1]], 0]
                    ],
                    vec![sym("ret"), sym("oe")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("nsz"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]],
                        vec![sym("semi"), sym("i64"), vec![sym("tc-load"), sym("semi-size")]],
                        vec![
                            sym("base"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u<"), sym("semi"), 65536], 65536, sym("semi")]
                        ],
                        vec![sym("r4"), sym("i64"), vec![sym("shl"), sym("sz"), 2]],
                        vec![
                            sym("span"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u<"), sym("base"), sym("r4")], sym("r4"), sym("base")]
                        ],
                        vec![
                            sym("lim1"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("+"), sym("os"), vec![sym("+"), sym("span"), sym("nsz")]], 4096]
                        ],
                        vec![sym("margin"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("nsz"), sym("sz")], 8192]],
                        vec![
                            sym("lim2"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("osz"), sym("margin")],
                                vec![sym("+"), sym("os"), vec![sym("-"), sym("osz"), sym("margin")]],
                                sym("oe")
                            ]
                        ],
                        vec![
                            sym("lim"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u<"), sym("lim1"), sym("lim2")], sym("lim1"), sym("lim2")]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("if"), vec![sym("u<"), sym("lim"), sym("oe")], sym("lim"), sym("oe")]]
                ]
            ]
        ]
    ]
}

/// Drop future blocks during collection without requiring a current TC.
// local
fn xa_air_rt_w1s_gc_future_release() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_fut_release_blk",
            vec![vec![sym("blk"), sym("i64")], vec![sym("tab"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("<="), sym("blk"), 2], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("old"),
                        sym("i64"),
                        vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("blk"), 56]], 0, -1]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("old"), 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("enc"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("blk"), 40]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("and"), sym("enc"), 7], 0],
                                vec![sym("!="), sym("enc"), 7],
                                vec![sym("!="), vec![sym("and"), sym("enc"), -8], 0]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("em"), sym("i64"), vec![sym("and"), sym("enc"), -8]],
                                    vec![sym("fl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("em")], 16]],
                                    vec![sym("eab"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("em")], 8]],
                                    vec![
                                        sym("need_w2p"),
                                        sym("b1"),
                                        vec![
                                            sym("or"),
                                            vec![
                                                sym("and"),
                                                vec![sym("=="), vec![sym("and"), vec![sym("shr"), sym("fl"), 62], 1], 0],
                                                vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("fl"), 60], 1], 0]
                                            ],
                                            vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("fl"), 61], 1], 0],
                                            vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("fl"), 58], 1], 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), sym("need_w2p"), vec![sym("!="), sym("tab"), 0]],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("blk")],
                                            0,
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 16]
                                        ],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 16, sym("blk")],
                                        vec![sym("ret")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("eab"), 0],
                                    vec![
                                        sym("impl"),
                                        vec![sym("apple"), vec![sym("call-void"), "rt_pal_munmap_raw", sym("em"), sym("eab")]],
                                        vec![sym("portable"), vec![sym("sys-void"), sym("munmap"), sym("em"), sym("eab")]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("bsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]]],
                            vec![
                                sym("impl"),
                                vec![sym("apple"), vec![sym("call-void"), "rt_pal_munmap_raw", sym("blk"), sym("bsz")]],
                                vec![sym("portable"), vec![sym("sys-void"), sym("munmap"), sym("blk"), sym("bsz")]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 9 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 5 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_part_09() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_fut_weak_reg_tc",
            vec![
                vec![sym("tc"), sym("i64")],
                vec![sym("fut_obj"), sym("i64")],
                vec![sym("blk"), sym("i64")],
                vec![sym("free_fn"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tab"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tab"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("len"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8]],
                            vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("len"), sym("cap")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("old_bytes"),
                                        sym("i64"),
                                        vec![sym("and"), vec![sym("+"), vec![sym("+"), 32, vec![sym("*"), sym("cap"), 24]], 4095], -4096]
                                    ],
                                    vec![sym("new_bytes"), sym("i64"), vec![sym("shl"), sym("old_bytes"), 1]],
                                    vec![sym("new_cap"), sym("i64"), vec![sym("udiv"), vec![sym("-"), sym("new_bytes"), 32], 24]],
                                    vec![sym("ntab"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("new_bytes"), 3, 34, -1, 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<="), sym("ntab"), 0], vec![sym("u>"), sym("ntab"), -4096]],
                                    vec![sym("ret"), 0]
                                ],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("ntab")],
                                    vec![sym("i64->ptr"), sym("tab")],
                                    vec![sym("+"), 32, vec![sym("*"), sym("len"), 24]]
                                ],
                                vec![sym("sys-void"), sym("munmap"), sym("tab"), sym("old_bytes")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ntab")], 0, sym("new_cap")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]],
                                    0,
                                    sym("ntab")
                                ],
                                vec![sym("set!"), sym("tab"), sym("ntab")]
                            ]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("tab"), vec![sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("tab"), 0], vec![sym("u>"), sym("tab"), -4096]],
                            vec![sym("ret"), 0]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0, 169],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 16, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 24, 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]],
                            0,
                            sym("tab")
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("len2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8]],
                        vec![
                            sym("ep"),
                            sym("ptr"),
                            vec![
                                sym("i64->ptr"),
                                vec![sym("+"), vec![sym("+"), sym("tab"), 32], vec![sym("*"), sym("len2"), 24]]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("ep"), 0, sym("fut_obj")],
                    vec![sym("store"), sym("i64"), sym("ep"), 8, sym("blk")],
                    vec![sym("store"), sym("i64"), sym("ep"), 16, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8, vec![sym("+"), sym("len2"), 1]],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_fut_weak_reg",
            vec![
                vec![sym("fut_obj"), sym("i64")],
                vec![sym("blk"), sym("i64")],
                vec![sym("free_fn"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w1s_fut_weak_reg_tc",
                vec![sym("tc-load"), sym("base")],
                sym("fut_obj"),
                sym("blk"),
                sym("free_fn")
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_fut_weak_unreg",
            vec![vec![sym("blk"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("tab"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tab"), 0], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("len"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8]],
                        vec![sym("ep"), sym("i64"), vec![sym("+"), sym("tab"), 32]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("len")],
                        vec![
                            sym("let"),
                            vec![vec![sym("off"), sym("i64"), vec![sym("*"), sym("i"), 24]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], vec![sym("+"), sym("off"), 8]],
                                    sym("blk")
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("last"), sym("i64"), vec![sym("-"), sym("len"), 1]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("i"), sym("last")],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("loff"), sym("i64"), vec![sym("*"), sym("last"), 24]]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("ep")],
                                                sym("off"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], sym("loff")]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("ep")],
                                                vec![sym("+"), sym("off"), 8],
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], vec![sym("+"), sym("loff"), 8]]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("ep")],
                                                vec![sym("+"), sym("off"), 16],
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], vec![sym("+"), sym("loff"), 16]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8, sym("last")],
                                    vec![sym("ret")]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ]
            ]
        ],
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
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tab"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tab"), 0], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("len"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8]],
                        vec![sym("ep"), sym("i64"), vec![sym("+"), sym("tab"), 32]],
                        vec![sym("nsz"), sym("i64"), vec![sym("-"), sym("ne"), sym("ns")]],
                        vec![sym("osz"), sym("i64"), vec![sym("-"), sym("oe"), sym("os")]],
                        vec![sym("i"), sym("i64"), 0],
                        vec![sym("w"), sym("i64"), 0],
                        vec![sym("has_old"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("len")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("off"), sym("i64"), vec![sym("*"), sym("i"), 24]],
                                vec![
                                    sym("fobj"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], sym("off")]
                                ],
                                vec![
                                    sym("blk"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], vec![sym("+"), sym("off"), 8]]
                                ],
                                vec![
                                    sym("in_n"),
                                    sym("b1"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("ns"), 0],
                                        vec![sym("u<"), vec![sym("-"), sym("fobj"), sym("ns")], sym("nsz")]
                                    ]
                                ],
                                vec![
                                    sym("in_o"),
                                    sym("b1"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("is_maj"), 0],
                                        vec![sym("!="), sym("os"), 0],
                                        vec![sym("u<"), vec![sym("-"), sym("fobj"), sym("os")], sym("osz")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), sym("in_n"), sym("in_o")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fobj")], 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("moved"), sym("i64"), vec![sym("-"), sym("hdr"), 1]],
                                                vec![sym("woff"), sym("i64"), vec![sym("*"), sym("w"), 24]]
                                            ],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], sym("woff"), sym("moved")],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("ep")],
                                                vec![sym("+"), sym("woff"), 8],
                                                sym("blk")
                                            ],
                                            vec![sym("set!"), sym("w"), vec![sym("+"), sym("w"), 1]]
                                        ],
                                        vec![sym("call-void"), "rt_w1s_fut_release_blk", sym("blk"), sym("tab")]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("woff"), sym("i64"), vec![sym("*"), sym("w"), 24]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("w"), sym("i")],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], sym("woff"), sym("fobj")],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("ep")],
                                                vec![sym("+"), sym("woff"), 8],
                                                sym("blk")
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("w"), vec![sym("+"), sym("w"), 1]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("os"), 0],
                                            vec![sym("u<"), vec![sym("-"), sym("fobj"), sym("os")], sym("osz")]
                                        ],
                                        vec![sym("set!"), sym("has_old"), 1]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8, sym("w")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("is_maj"), 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("tab")],
                            24,
                            vec![sym("shl"), sym("w"), 32]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("!="), sym("has_old"), 0]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("tab")],
                                24,
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 24], 1]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_fut_drain_final",
            vec![vec![sym("tab"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("tab")]],
                    vec![sym("bsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]],
                    vec![sym("blk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 16]]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("blk"), 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("tp"),
                        16,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("m"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 40], -8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("m"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("m")]],
                                    vec![sym("bytes"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 8]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), sym("mp"), 16], 288230376151711744],
                                        0
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("rp"),
                                                sym("i64"),
                                                vec![sym("+"), sym("m"), vec![sym("+"), 48, vec![sym("load"), sym("i64"), sym("mp"), 32]]]
                                            ],
                                            vec![sym("nr"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 40]],
                                            vec![sym("i"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("i"), sym("nr")],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("r"),
                                                        sym("i64"),
                                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("rp")], sym("i"), 8, 0]
                                                    ],
                                                    vec![sym("k"), sym("i64"), vec![sym("and"), sym("r"), 7]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("or"), vec![sym("=="), sym("k"), 1], vec![sym("=="), sym("k"), 3]],
                                                    vec![sym("call-void"), "rt_w2p_sbin_drop", vec![sym("-"), sym("r"), sym("k")]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("k"), 2],
                                                        vec![sym("call-void"), "rt_w1s_fut_release_blk", vec![sym("-"), sym("r"), 2], sym("tab")]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("impl"),
                                    vec![sym("apple"), vec![sym("call-void"), "rt_pal_munmap_raw", sym("m"), sym("bytes")]],
                                    vec![sym("portable"), vec![sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("impl"),
                        vec![sym("apple"), vec![sym("call-void"), "rt_pal_munmap_raw", sym("blk"), sym("bsz")]],
                        vec![sym("portable"), vec![sym("sys-void"), sym("munmap"), sym("blk"), sym("bsz")]]
                    ],
                    vec![sym("set!"), sym("blk"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 16]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_fut_weak_release_all",
            vec![vec![sym("tc"), sym("i64")], vec![sym("unmap_tab"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tab"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tab"), 0], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("len"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8]],
                        vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0]],
                        vec![sym("ep"), sym("i64"), vec![sym("+"), sym("tab"), 32]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("len")],
                        vec![
                            sym("call-void"),
                            "rt_w1s_fut_release_blk",
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("ep")],
                                vec![sym("+"), vec![sym("*"), sym("i"), 24], 8]
                            ],
                            sym("tab")
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 24, 0],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("unmap_tab"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("bytes"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("+"), vec![sym("+"), 32, vec![sym("*"), sym("cap"), 24]], 4095], -4096]
                                ]
                            ],
                            vec![sym("call-void"), "rt_w1s_fut_drain_final", sym("tab")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0, 0],
                            vec![
                                sym("impl"),
                                vec![sym("apple"), vec![sym("call-void"), "rt_pal_munmap_raw", sym("tab"), sym("bytes")]],
                                vec![sym("portable"), vec![sym("sys-void"), sym("munmap"), sym("tab"), sym("bytes")]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 10 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines.
// local
fn xa_air_rt_w1s_gc_arena_routines_part_10() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_fut_weak_unmap_tab",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tab"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tab"), 0], vec![sym("ret")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0]],
                        vec![
                            sym("bytes"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("+"), vec![sym("+"), 32, vec![sym("*"), sym("cap"), 24]], 4095], -4096]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0, 0],
                    vec![sym("sys-void"), sym("munmap"), sym("tab"), sym("bytes")]
                ]
            ]
        ],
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
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("or"), vec![sym("=="), sym("tg"), 2], vec![sym("=="), sym("tg"), 5]],
                                    vec![sym("or"), vec![sym("!="), sym("is_maj"), 0], vec![sym("=="), sym("os"), 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 69648]],
                                            0
                                        ],
                                        0
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("!="), vec![sym("and"), sym("hdr"), 4], 0],
                                                vec![sym("=="), vec![sym("and"), sym("hdr"), 248], 144]
                                            ],
                                            vec![sym("call-void"), "rt_w1s_sbin_mark", vec![sym("-"), sym("obj"), 16]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("v")]
                        ]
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
                            vec![vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]]],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("is_maj"), 0], vec![sym("u>="), sym("totb"), 262144]],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("lv"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_w1s_los_try_promote", sym("obj"), sym("hdr"), sym("tg"), 1]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("!="), sym("lv"), 0], vec![sym("ret"), sym("lv")]]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("dst"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0]
                                    ],
                                    vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("obj")]],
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
                                    vec![sym("=="), sym("totb"), 24],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), sym("dp"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]],
                                        vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("op"), 16]]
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
                                                vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("op"), 16]],
                                                vec![sym("store"), sym("i64"), sym("dp"), 24, vec![sym("load"), sym("i64"), sym("op"), 24]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("totb"), 40],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), sym("dp"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]],
                                                    vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("op"), 16]],
                                                    vec![sym("store"), sym("i64"), sym("dp"), 24, vec![sym("load"), sym("i64"), sym("op"), 24]],
                                                    vec![sym("store"), sym("i64"), sym("dp"), 32, vec![sym("load"), sym("i64"), sym("op"), 32]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("totb"), 48],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("store"), sym("i64"), sym("dp"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]],
                                                        vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("op"), 16]],
                                                        vec![sym("store"), sym("i64"), sym("dp"), 24, vec![sym("load"), sym("i64"), sym("op"), 24]],
                                                        vec![sym("store"), sym("i64"), sym("dp"), 32, vec![sym("load"), sym("i64"), sym("op"), 32]],
                                                        vec![sym("store"), sym("i64"), sym("dp"), 40, vec![sym("load"), sym("i64"), sym("op"), 40]]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![sym("sp"), sym("i64"), vec![sym("+"), sym("obj"), 8]],
                                                            vec![sym("wp"), sym("i64"), vec![sym("+"), sym("dst"), 8]],
                                                            vec![sym("end_p"), sym("i64"), vec![sym("+"), sym("dst"), sym("totb")]]
                                                        ],
                                                        vec![
                                                            sym("while"),
                                                            vec![sym("u<="), vec![sym("+"), sym("wp"), 16], sym("end_p")],
                                                            vec![
                                                                sym("store"),
                                                                sym("i64"),
                                                                vec![sym("i64->ptr"), sym("wp")],
                                                                0,
                                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0]
                                                            ],
                                                            vec![
                                                                sym("store"),
                                                                sym("i64"),
                                                                vec![sym("i64->ptr"), sym("wp")],
                                                                8,
                                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8]
                                                            ],
                                                            vec![sym("set!"), sym("sp"), vec![sym("+"), sym("sp"), 16]],
                                                            vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 16]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("u<"), sym("wp"), sym("end_p")],
                                                            vec![
                                                                sym("store"),
                                                                sym("i64"),
                                                                vec![sym("i64->ptr"), sym("wp")],
                                                                0,
                                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0]
                                                            ]
                                                        ]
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
                    ]
                ]
            ]
        ]
    ]
}

/// Part 11 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: static-quoted rt_w1s_gc_scan_range_2gen (>= 128 cells).
// local
fn xa_air_rt_w1s_gc_arena_routines_part_11() -> Val {
    vec![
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
                vec![
                    vec![sym("cur"), sym("i64"), sym("s_i")],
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
                    vec![
                        sym("sbin_tab"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("!="), sym("is_maj"), 0], vec![sym("=="), sym("os"), 0]],
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 69648]],
                                0
                            ],
                            0
                        ]
                    ],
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
                                vec![vec![sym("obj"), sym("i64"), vec![sym("-"), sym("ov"), sym("tg")]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u<"), vec![sym("-"), sym("obj"), sym("os")], sym("osz")],
                                        vec![sym("u<"), vec![sym("-"), sym("obj"), sym("ns")], sym("nsz")]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("obj")]],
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
                                                    sym("let"),
                                                    vec![
                                                        vec![sym("ctot"), sym("i64"), vec![sym("shr"), sym("chdr"), 8]],
                                                        vec![sym("lv"), sym("i64"), 0]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("and"), vec![sym("!="), sym("is_maj"), 0], vec![sym("u>="), sym("ctot"), 262144]],
                                                        vec![
                                                            sym("set!"),
                                                            sym("lv"),
                                                            vec![sym("call"), "rt_w1s_los_try_promote", sym("obj"), sym("chdr"), sym("tg"), 1]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), sym("lv"), 0],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("lv")],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("or"), vec![sym("!="), sym("is_maj"), 0], vec![sym("=="), sym("os"), 0]],
                                                                vec![
                                                                    sym("set!"),
                                                                    sym("sbin_tab"),
                                                                    vec![
                                                                        sym("load"),
                                                                        sym("i64"),
                                                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 69648]],
                                                                        0
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("store"), sym("i64"), sym("to_p"), 0, sym("chdr")],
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
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("sbin_tab"), 0],
                                            vec![sym("or"), vec![sym("=="), sym("tg"), 2], vec![sym("=="), sym("tg"), 5]]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("!="), vec![sym("and"), sym("hdr"), 4], 0],
                                                    vec![sym("=="), vec![sym("and"), sym("hdr"), 248], 144]
                                                ],
                                                vec![sym("call-void"), "rt_w1s_sbin_mark_in", sym("sbin_tab"), vec![sym("-"), sym("obj"), 16]]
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

/// Part 12 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: `rt_w1s_gc_scan_major_fast` and its `rt_w1s_gc_scan_major_loop` driver.
// local
fn xa_air_rt_w1s_gc_arena_routines_part_12() -> Val {
    xa_air_rt_w1s_rt_w1s_gc_scan_major_loop_forms()
}

/// Assembles the gc-arena-routines Alien-S v2 routine bundle by appending its 12 decomposed parts.
pub fn xa_air_rt_w1s_gc_arena_routines() -> Val {
    append(
        xa_air_rt_w1s_gc_arena_routines_part_01(),
        xa_air_rt_w1s_gc_arena_routines_part_02(),
        xa_air_rt_w1s_gc_arena_routines_part_03(),
        xa_air_rt_w1s_gc_arena_routines_part_04(),
        xa_air_rt_w1s_gc_arena_routines_part_05(),
        xa_air_rt_w1s_gc_arena_routines_part_06(),
        xa_air_rt_w1s_gc_arena_routines_part_07(),
        xa_air_rt_w1s_gc_arena_routines_part_08(),
        xa_air_rt_w1s_sbin_routines(),
        xa_air_rt_w1s_slab_pool_part_1(),
        xa_air_rt_w1s_slab_pool_part_2(),
        xa_air_rt_w1s_los_routines(),
        xa_air_rt_w1s_old_sizing_routines(),
        append(xa_air_rt_w1s_gc_future_release(), xa_air_rt_w1s_max_heap_routines()),
        xa_air_rt_w1s_gc_arena_routines_part_09(),
        xa_air_rt_w1s_gc_arena_routines_part_10(),
        xa_air_rt_w1s_gc_arena_routines_part_11(),
        xa_air_rt_w1s_gc_arena_routines_part_12(),
        xa_air_rt_w1s_gc_arena_routines_b()
    )
}

/// Returns the adaptive main-nursery routines: once the init prefix retires (rt_w1s_promote_init_prefix) the main
/// thread allocates in a soft prefix [ns, ns + soft) of its nursery that minor collections grow toward nursery-size
/// when they find enough survivors or stack roots, so a program that allocates little keeps a small resident set.
pub fn xa_air_rt_w1s_nursery_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_nursery_soft0",
            vec![vec![sym("nsz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]]],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u<"), sym("mcap"), sym("nsz")]],
                    vec![sym("ret"), sym("mcap")]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("u<"), sym("nsz"), 1048576],
                    vec![sym("!="), vec![sym("call"), "rt_w1s_compile_run_p"], 0]
                ],
                vec![sym("ret"), sym("nsz")]
            ],
            vec![sym("ret"), 1048576]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_next_end",
            vec![vec![sym("ns"), sym("i64")], vec![sym("ne"), sym("i64")], vec![sym("surv"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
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
                    ],
                    vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]],
                    vec![sym("nsz0"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]],
                    vec![
                        sym("nsz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u<"), sym("mcap"), sym("nsz0")]],
                            sym("mcap"),
                            sym("nsz0")
                        ]
                    ],
                    vec![sym("cur"), sym("i64"), vec![sym("-"), sym("ne"), sym("ns")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("rb"), 0],
                        vec![sym("!="), sym("ns"), sym("rb")],
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("u>="), sym("cur"), sym("nsz")]
                    ],
                    vec![sym("tailcall"), "rt_w1s_nursery_soft_end", sym("ns"), sym("ne")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("top"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argv"]], 0]
                        ],
                        vec![sym("fp"), sym("i64"), vec![sym("fp-get")]],
                        vec![
                            sym("s0"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u<"), sym("nsz"), 1048576], sym("nsz"), 1048576]
                        ],
                        vec![
                            sym("work"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                sym("surv"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("top"), sym("fp")],
                                    vec![sym("shr"), vec![sym("-"), sym("top"), sym("fp")], 3],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("nxt"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("u>="), vec![sym("*"), sym("work"), 6], sym("cur")],
                                sym("nsz"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u>="), vec![sym("shl"), sym("work"), 4], sym("cur")],
                                        vec![sym("u>="), vec![sym("tc-load"), sym("gc-bytes-live")], sym("cur")]
                                    ],
                                    vec![sym("shl"), sym("cur"), 1],
                                    sym("cur")
                                ]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("u>"), sym("nxt"), sym("nsz")], vec![sym("set!"), sym("nxt"), sym("nsz")]],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("u<"), sym("cur"), sym("s0")], vec![sym("u<"), sym("nxt"), sym("nsz")]],
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-void"),
                                "rt_w2s_thp_advise",
                                vec![sym("+"), sym("ns"), sym("cur")],
                                vec![sym("and"), vec![sym("+"), vec![sym("+"), sym("ns"), sym("s0")], 2097151], -2097152],
                                15
                            ],
                            vec![sym("ret"), vec![sym("+"), sym("ns"), sym("s0")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("nxt"), sym("cur")],
                        vec![
                            sym("call-void"),
                            "rt_w1s_nursery_grow_pf",
                            vec![sym("+"), sym("ns"), sym("cur")],
                            vec![sym("+"), sym("ns"), sym("nxt")]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("+"), sym("ns"), sym("nxt")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_lift",
            vec![vec![sym("need"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                    vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]],
                    vec![sym("nsz0"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]],
                    vec![
                        sym("nsz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u<"), sym("mcap"), sym("nsz0")]],
                            sym("mcap"),
                            sym("nsz0")
                        ]
                    ],
                    vec![sym("full"), sym("i64"), vec![sym("+"), sym("ns"), sym("nsz")]],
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
                    vec![sym("tgt"), sym("i64"), vec![sym("-"), sym("ne"), sym("ns")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("rb"), 0],
                        vec![sym("!="), sym("ns"), sym("rb")],
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("!="), vec![sym("hl-get")], sym("ne")],
                        vec![sym("u>="), sym("ne"), sym("full")],
                        vec![sym("u<="), sym("need"), sym("ne")],
                        vec![sym("u>"), sym("need"), sym("full")],
                        vec![sym("=="), sym("tgt"), 0]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), vec![sym("+"), sym("ns"), sym("tgt")], sym("need")],
                    vec![sym("set!"), sym("tgt"), vec![sym("shl"), sym("tgt"), 1]]
                ],
                vec![sym("if"), vec![sym("u>"), sym("tgt"), sym("nsz")], vec![sym("set!"), sym("tgt"), sym("nsz")]],
                vec![sym("tc-store"), sym("nursery-end"), vec![sym("+"), sym("ns"), sym("tgt")]],
                vec![sym("hl-set"), vec![sym("+"), sym("ns"), sym("tgt")]],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_unsoft",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                    vec![sym("full"), sym("i64"), vec![sym("+"), sym("ns"), vec![sym("tc-load"), sym("nursery-size")]]],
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
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("rb"), 0],
                        vec![sym("=="), sym("ns"), sym("rb")],
                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("=="), vec![sym("hl-get")], sym("ne")],
                        vec![sym("u<"), sym("ne"), sym("full")]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("tc-store"), sym("nursery-end"), sym("full")],
                        vec![sym("hl-set"), sym("full")]
                    ]
                ],
                vec![sym("ret"), vec![sym("hl-get")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_nursery_grow_pf",
            vec![vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tcb"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("hi"), vec![sym("+"), sym("lo"), 4194304]],
                        vec![
                            sym("=="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcb"), 176]], 0],
                            0
                        ],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_opt_sbworker"]], 0],
                            0
                        ],
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("!="), vec![sym("tc-load"), sym("non-main")], 0],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcb"), 123000]], 0],
                            0
                        ]
                    ],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("call"), "rt_w1s_env_flag1", vec![sym("data"), "rt_d_w1s_env_noprefault"], 18],
                    0
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("end"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("u<"), vec![sym("+"), sym("lo"), 67108864], sym("hi")],
                            vec![sym("+"), sym("lo"), 67108864],
                            sym("hi")
                        ]
                    ],
                    vec![sym("_pid"), sym("i64"), vec![sym("call"), "rt_w1s_helper_spawn", 1, sym("lo"), sym("end")]]
                ],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Opt-in hard old-gen heap cap helpers (compile-time `--gc-max-heap` baked constant + `ALIEN_MAX_HEAP=<bytes>` env).
// local
fn xa_air_rt_w1s_max_heap_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_baked_max_heap",
            vec![vec![sym("probe"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("m"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), sym("probe"), 1], 744023336510881794, 744023336510881793]
                    ],
                    vec![sym("raw"), sym("i64"), vec![sym("and"), sym("m"), 4294967295]]
                ],
                vec![sym("if"), vec![sym("u>"), sym("raw"), 1048576], vec![sym("ret"), 0]],
                vec![sym("ret"), vec![sym("shl"), sym("raw"), 12]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_env_max_heap",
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
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 6]], 77],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 7]], 65],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 8]], 88],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 9]], 95],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 10]], 72],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 11]], 69],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 12]], 65],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 13]], 80],
                                    vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), 14]], 61]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("k"), sym("i64"), 15],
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
                                                vec![sym("u<"), sym("v"), 4294967296],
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
                                                        vec![sym("if"), vec![sym("u>"), sym("nv"), 4294967296], 4294967296, sym("nv")]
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
                                                vec![sym("ret"), vec![sym("if"), vec![sym("u>"), sym("v1"), 4294967296], 4294967296, sym("v1")]]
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
            "rt_w1s_max_heap_cap",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cached"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70128]], 0]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("cached"), 0], vec![sym("ret"), 0]],
                    vec![sym("if"), vec![sym(">"), sym("cached"), 0], vec![sym("ret"), sym("cached")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ev"), sym("i64"), vec![sym("call"), "rt_w1s_env_max_heap"]],
                            vec![
                                sym("cap"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("ev"), 0],
                                    sym("ev"),
                                    vec![sym("call"), "rt_w1s_baked_max_heap", sym("tc")]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70128]],
                            0,
                            vec![sym("if"), vec![sym(">"), sym("cap"), 0], sym("cap"), -1]
                        ],
                        vec![sym("ret"), sym("cap")]
                    ]
                ]
            ]
        ]
    ]
}

