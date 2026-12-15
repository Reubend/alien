// [Alien pure view (rust) | 51 fns, 0 structs | 0 effectful]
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

/// Emits a string-or-slice decode form assigning byte pointer `bvar` and length `lvar` from word `wvar`/`tvar`.
// local
fn xa_air_rt_w1d_str_or_slice(wvar: Val, tvar: Val, bvar: Val, lvar: Val, spvar: Val, bsvar: Val, err: Val) -> Val {
    xa_air_rt_pal_ffi_sub(
        vec![
            sym("if"),
            vec![sym("=="), sym("__t__"), 2],
            vec![
                sym("progn"),
                vec![
                    sym("set!"),
                    sym("__l__"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("__w__"), 2]], 8]
                ],
                vec![sym("set!"), sym("__b__"), vec![sym("+"), vec![sym("-"), sym("__w__"), 2], 16]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), sym("__t__"), 5],
                    vec![
                        sym("=="),
                        vec![
                            sym("and"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("__w__"), 5]], 0],
                            248
                        ],
                        200
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("__sp__"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("__w__"), 5]]],
                        vec![sym("__bs__"), sym("val"), vec![sym("load"), sym("val"), sym("__sp__"), 8]]
                    ],
                    vec![sym("set!"), sym("__l__"), vec![sym("load"), sym("i64"), sym("__sp__"), 24]],
                    vec![
                        sym("set!"),
                        sym("__b__"),
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("__bs__")], 2], 16],
                            vec![sym("load"), sym("i64"), sym("__sp__"), 16]
                        ]
                    ]
                ],
                sym("__err__")
            ]
        ],
        vec![
            cons(sym("__w__"), wvar),
            cons(sym("__t__"), tvar),
            cons(sym("__b__"), bvar),
            cons(sym("__l__"), lvar),
            cons(sym("__sp__"), spvar),
            cons(sym("__bs__"), bsvar),
            cons(sym("__err__"), err)
        ]
    )
}

/// Part 1 of the Group C slice/string routine bundle (`rt_slice_chk` .. `rt_b_slice_ref`).
// local
fn xa_air_rt_w1d_slice_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_slice_chk",
            vec![vec![sym("s"), sym("val")], vec![sym("i"), sym("val")], vec![sym("j"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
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
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("si"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                        vec![sym("sj"), sym("i64"), vec![sym("sar"), sym("wj"), 3]],
                        vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                        vec![sym("ts"), sym("i64"), vec![sym("and"), sym("ws"), 7]],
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
                                sym("set!"),
                                sym("slen"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 5]], 24]
                            ],
                            vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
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
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_slice_alloc_slow",
            vec![vec![sym("bstr"), sym("val")], vec![sym("off"), sym("i64")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 32]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, 8392],
                vec![sym("store"), sym("val"), sym("pp"), 8, sym("bstr")],
                vec![sym("store"), sym("i64"), sym("pp"), 16, sym("off")],
                vec![sym("store"), sym("i64"), sym("pp"), 24, sym("slen")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_slice",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")], vec![sym("end"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("w1"), sym("i64"), vec![sym("val->i64"), sym("start")]],
                    vec![sym("w2"), sym("i64"), vec![sym("val->i64"), sym("end")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("w1"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("w2"), 7], 0]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                        vec![sym("ts"), sym("i64"), vec![sym("and"), sym("ws"), 7]],
                        vec![sym("bstr"), sym("val"), sym("s")],
                        vec![sym("off0"), sym("i64"), 0],
                        vec![sym("len0"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ts"), 2],
                        vec![
                            sym("set!"),
                            sym("len0"),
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
                                vec![sym("set!"), sym("off0"), vec![sym("load"), sym("i64"), sym("sp"), 16]],
                                vec![sym("set!"), sym("len0"), vec![sym("load"), sym("i64"), sym("sp"), 24]]
                            ],
                            vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("si"), sym("i64"), vec![sym("sar"), sym("w1"), 3]],
                            vec![sym("ei"), sym("i64"), vec![sym("sar"), sym("w2"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("si"), 0],
                                vec![sym(">"), sym("si"), sym("ei")],
                                vec![sym(">"), sym("ei"), sym("len0")]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                                vec![sym("lim"), sym("i64"), vec![sym("hl-get")]],
                                vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 32]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("u>="), sym("nxt"), sym("cur")], vec![sym("u<="), sym("nxt"), sym("lim")]],
                                vec![
                                    sym("progn"),
                                    vec![sym("hp-set"), sym("nxt")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                                        vec![sym("store"), sym("i64"), sym("pp"), 0, 8392],
                                        vec![sym("store"), sym("val"), sym("pp"), 8, sym("bstr")],
                                        vec![sym("store"), sym("i64"), sym("pp"), 16, vec![sym("+"), sym("off0"), sym("si")]],
                                        vec![sym("store"), sym("i64"), sym("pp"), 24, vec![sym("-"), sym("ei"), sym("si")]],
                                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_slice_alloc_slow",
                                sym("bstr"),
                                vec![sym("+"), sym("off0"), sym("si")],
                                vec![sym("-"), sym("ei"), sym("si")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_slicep",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("w"), 7], 5], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("hdr"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("hdr"), 248], 200],
                            vec![sym("true")],
                            vec![None]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_slice_len",
            vec![vec![sym("sl"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sl")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_err_not_slice_val"]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("sp"), 0], 248], 200],
                        vec![sym("tailcall"), "rt_w1d_err_not_slice_val"]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("fix-word"), vec![sym("shl"), vec![sym("load"), sym("i64"), sym("sp"), 24], 3]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_slice_ref",
            vec![vec![sym("sl"), sym("val")], vec![sym("idx"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sl")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_err_not_slice_val"]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("sp"), 0], 248], 200],
                        vec![sym("tailcall"), "rt_w1d_err_not_slice_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 24]],
                            vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("i"), sym("slen")],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("i"), 0],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("slen")]]
                                ],
                                vec![sym("if"), vec![sym("u>="), sym("i"), sym("slen")], vec![sym("tailcall"), "rt_prim_oob_val"]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("bstr"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 8]],
                                vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]],
                                vec![
                                    sym("b"),
                                    sym("i8"),
                                    vec![
                                        sym("load"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), vec![sym("val->i64"), sym("bstr")]],
                                        vec![sym("+"), vec![sym("+"), 14, sym("off")], sym("i")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("fix-word"), vec![sym("shl"), vec![sym("zext"), sym("i64"), sym("b")], 3]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 2 of the Group C slice/string routine bundle (`rt_b_slice_eq` .. `rt_b_slice_to_symbol`).
// local
fn xa_air_rt_w1d_slice_part_02() -> Val {
    xa_air_rt_pal_ffi_sub(
        vec![
            vec![
                sym("routine"),
                "rt_b_slice_eq",
                vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                        vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("tailcall"), "rt_w1d_slice_eq_full", sym("a"), sym("b")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("wa"), 7], 2],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("wb"), 7], 2],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_eq_bytes_val",
                                    vec![sym("+"), sym("wa"), 14],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 2]], 8],
                                    vec![sym("+"), sym("wb"), 14],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 2]], 8]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("and"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 0],
                                            248
                                        ],
                                        200
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_w1d_slice_eq_full", sym("a"), sym("b")]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("spb"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]]]],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_eq_bytes_val",
                                    vec![sym("+"), sym("wa"), 14],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 2]], 8],
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("spb"), 8]], 14],
                                        vec![sym("load"), sym("i64"), sym("spb"), 16]
                                    ],
                                    vec![sym("load"), sym("i64"), sym("spb"), 24]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wa"), 7], 5],
                            vec![
                                sym("!="),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 5]], 0],
                                    248
                                ],
                                200
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_slice_eq_full", sym("a"), sym("b")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("spa"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 5]]],
                            vec![
                                sym("pa"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("spa"), 8]], 14],
                                    vec![sym("load"), sym("i64"), sym("spa"), 16]
                                ]
                            ],
                            vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), sym("spa"), 24]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("wb"), 7], 2],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_eq_bytes_val",
                                sym("pa"),
                                sym("la"),
                                vec![sym("+"), sym("wb"), 14],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 2]], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("and"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 0],
                                        248
                                    ],
                                    200
                                ]
                            ],
                            vec![sym("tailcall"), "rt_w1d_slice_eq_full", sym("a"), sym("b")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("spb"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]]]],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_eq_bytes_val",
                                sym("pa"),
                                sym("la"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("spb"), 8]], 14],
                                    vec![sym("load"), sym("i64"), sym("spb"), 16]
                                ],
                                vec![sym("load"), sym("i64"), sym("spb"), 24]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_w1d_slice_eq_full",
                vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                        vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                        vec![sym("ta"), sym("i64"), vec![sym("and"), sym("wa"), 7]],
                        vec![sym("tb"), sym("i64"), vec![sym("and"), sym("wb"), 7]],
                        vec![sym("ba"), sym("i64"), 0],
                        vec![sym("la"), sym("i64"), 0],
                        vec![sym("bb"), sym("i64"), 0],
                        vec![sym("lb"), sym("i64"), 0]
                    ],
                    sym("__dec_a__"),
                    sym("__dec_b__"),
                    vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("la"), 6]]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("ba"), sym("bb")], vec![sym("ret"), vec![sym("true")]]],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("call"), "rt_w1d_eq_bytes_raw", sym("ba"), sym("la"), sym("bb"), sym("lb")],
                                0
                            ],
                            vec![sym("true")],
                            vec![None]
                        ]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_b_slice_to_string",
                vec![vec![sym("sl"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sl")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_slice"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ],
                            200
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_slice"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("slen"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 24]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<="), sym("slen"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("slen"), 1],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]],
                                    vec![sym("bstr"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 8]],
                                    vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]],
                                    vec![
                                        sym("b"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![
                                                sym("load"),
                                                sym("i8"),
                                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("bstr")], 2], 16]],
                                                sym("off")
                                            ]
                                        ]
                                    ],
                                    vec![sym("tbl"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_byte_strs"]]]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("tbl"), vec![sym("*"), sym("b"), 24]], 2]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc_any", sym("slen")]],
                                vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]],
                                vec![
                                    sym("sp"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("sl")], 5]]
                                ],
                                vec![sym("bstr"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 8]],
                                vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]],
                                vec![
                                    sym("src"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("bstr")], 2], 16],
                                        sym("off")
                                    ]
                                ]
                            ],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                                vec![sym("i64->ptr"), sym("src")],
                                sym("slen")
                            ],
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_w1d_slice_to_symbol_long",
                vec![vec![sym("sl"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("let"),
                    vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_b_slice_to_string", sym("sl")]]],
                    vec![sym("tailcall"), "rt_b_string_to_symbol", sym("s")]
                ]
            ],
            vec![
                sym("routine"),
                "rt_b_slice_to_symbol",
                vec![vec![sym("sl"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sl")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                        vec![sym("tailcall"), "rt_w1d_err_not_slice_val"]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("sp"), 0], 248], 200],
                            vec![sym("tailcall"), "rt_w1d_err_not_slice_val"]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 24]]],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("slen"), 512],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("bstr"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 8]],
                                        vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]],
                                        vec![
                                            sym("src"),
                                            sym("i64"),
                                            vec![
                                                sym("+"),
                                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("bstr")], 2], 16],
                                                sym("off")
                                            ]
                                        ]
                                    ],
                                    vec![sym("tailcall"), "rt_intern_buf_ptr", sym("src"), sym("slen")]
                                ],
                                vec![sym("tailcall"), "rt_w1d_slice_to_symbol_long", sym("sl")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            cons(
                sym("__dec_a__"),
                xa_air_rt_w1d_str_or_slice(sym("wa"), sym("ta"), sym("ba"), sym("la"), sym("sp"), sym("bs"), vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]])
            ),
            cons(
                sym("__dec_b__"),
                xa_air_rt_w1d_str_or_slice(sym("wb"), sym("tb"), sym("bb"), sym("lb"), sym("sp"), sym("bs"), vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]])
            )
        ]
    )
}

/// Short-span (< 16 B) overlapping word/byte equality checks for pointers `a`/`b` and length symbol `n`.
// local
fn xa_air_rt_w1d_short_eq(n: Val) -> Val {
    xa_air_rt_pal_ffi_sub(
        vec![
            vec![
                sym("if"),
                vec![sym(">="), sym("__n__"), 8],
                vec![
                    sym("ret"),
                    vec![
                        sym("select"),
                        vec![
                            sym("=="),
                            vec![
                                sym("or"),
                                vec![
                                    sym("xor"),
                                    vec![sym("load"), sym("i64"), sym("a"), 0],
                                    vec![sym("load"), sym("i64"), sym("b"), 0]
                                ],
                                vec![
                                    sym("xor"),
                                    vec![sym("load"), sym("i64"), sym("a"), vec![sym("-"), sym("__n__"), 8]],
                                    vec![sym("load"), sym("i64"), sym("b"), vec![sym("-"), sym("__n__"), 8]]
                                ]
                            ],
                            0
                        ],
                        vec![sym("true")],
                        vec![None]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("__n__"), 4],
                vec![
                    sym("ret"),
                    vec![
                        sym("select"),
                        vec![
                            sym("=="),
                            vec![
                                sym("or"),
                                vec![
                                    sym("xor"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("a"), 0]],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("b"), 0]]
                                ],
                                vec![
                                    sym("xor"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), sym("a"), vec![sym("-"), sym("__n__"), 4]]
                                    ],
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), sym("b"), vec![sym("-"), sym("__n__"), 4]]
                                    ]
                                ]
                            ],
                            0
                        ],
                        vec![sym("true")],
                        vec![None]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("__n__"), 2],
                vec![
                    sym("ret"),
                    vec![
                        sym("select"),
                        vec![
                            sym("=="),
                            vec![
                                sym("or"),
                                vec![
                                    sym("xor"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("a"), 0]],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("b"), 0]]
                                ],
                                vec![
                                    sym("xor"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i16"), sym("a"), vec![sym("-"), sym("__n__"), 2]]
                                    ],
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i16"), sym("b"), vec![sym("-"), sym("__n__"), 2]]
                                    ]
                                ]
                            ],
                            0
                        ],
                        vec![sym("true")],
                        vec![None]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("__n__"), 1],
                vec![
                    sym("ret"),
                    vec![
                        sym("select"),
                        vec![
                            sym("=="),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("a"), 0]],
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("b"), 0]]
                        ],
                        vec![sym("true")],
                        vec![None]
                    ]
                ]
            ],
            vec![sym("ret"), vec![sym("true")]]
        ],
        vec![cons(sym("__n__"), n)]
    )
}

/// x86-64 >= 16 B equality forms (16..32B SSE2, >= 64B AVX2 tailcall, prefix-first 32B SSE2 loop).
// local
fn xa_air_rt_w1d_eq_x64_16() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("<="), sym("n"), 32],
            vec![
                sym("ret"),
                vec![
                    sym("select"),
                    vec![
                        sym("=="),
                        vec![
                            sym("and"),
                            vec![
                                sym("vmask"),
                                vec![
                                    sym("veq"),
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), 0],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), 0]
                                ]
                            ],
                            vec![
                                sym("vmask"),
                                vec![
                                    sym("veq"),
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), vec![sym("-"), sym("n"), 16]],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), vec![sym("-"), sym("n"), 16]]
                                ]
                            ]
                        ],
                        65535
                    ],
                    vec![sym("true")],
                    vec![None]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym(">="), sym("n"), 64],
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                    0
                ]
            ],
            vec![sym("tailcall"), "rt_w1x_eq_bytes_avx_val", sym("a"), sym("b"), sym("n")]
        ],
        vec![
            sym("let"),
            vec![
                vec![sym("a0"), sym("ptr"), sym("a")],
                vec![sym("b0"), sym("ptr"), sym("b")],
                vec![sym("k"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("n"), 1], 5]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![
                            sym("vmask"),
                            vec![
                                sym("veq"),
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), vec![sym("-"), sym("n"), 32]],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), vec![sym("-"), sym("n"), 32]]
                            ]
                        ],
                        vec![
                            sym("vmask"),
                            vec![
                                sym("veq"),
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), vec![sym("-"), sym("n"), 16]],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), vec![sym("-"), sym("n"), 16]]
                            ]
                        ]
                    ],
                    65535
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("while"),
                vec![sym(">"), sym("k"), 0],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("vmask"),
                                vec![
                                    sym("veq"),
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), 0],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), 0]
                                ]
                            ],
                            vec![
                                sym("vmask"),
                                vec![
                                    sym("veq"),
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), 16]
                                ]
                            ]
                        ],
                        65535
                    ],
                    vec![sym("ret"), vec![None]]
                ],
                vec![sym("set!"), sym("a"), vec![sym("ptr+"), sym("a"), 32]],
                vec![sym("set!"), sym("b"), vec![sym("ptr+"), sym("b"), 32]],
                vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
            ],
            vec![sym("ret"), vec![sym("true")]]
        ]
    ]
}

/// AArch64 NEON 16..32B return form and 32B/iter loop form for `a`/`b` and length `n`.
// local
fn xa_air_rt_w1d_eq_a64_parts() -> Val {
    cons(
        vec![
            sym("ret"),
            vec![
                sym("select"),
                vec![
                    sym("=="),
                    vec![
                        sym("vred"),
                        sym("max"),
                        vec![
                            sym("vadd"),
                            vec![
                                sym("veq"),
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), 0],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), 0]
                            ],
                            vec![
                                sym("veq"),
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), vec![sym("-"), sym("n"), 16]],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), vec![sym("-"), sym("n"), 16]]
                            ]
                        ]
                    ],
                    -2
                ],
                vec![sym("true")],
                vec![None]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![sym("a0"), sym("ptr"), sym("a")],
                vec![sym("b0"), sym("ptr"), sym("b")],
                vec![sym("k"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("n"), 1], 5]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("vred"),
                        sym("max"),
                        vec![
                            sym("vadd"),
                            vec![
                                sym("veq"),
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), vec![sym("-"), sym("n"), 32]],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), vec![sym("-"), sym("n"), 32]]
                            ],
                            vec![
                                sym("veq"),
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), vec![sym("-"), sym("n"), 16]],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), vec![sym("-"), sym("n"), 16]]
                            ]
                        ]
                    ],
                    -2
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("while"),
                vec![sym(">"), sym("k"), 0],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("vred"),
                            sym("max"),
                            vec![
                                sym("vadd"),
                                vec![
                                    sym("veq"),
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), 0],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), 0]
                                ],
                                vec![
                                    sym("veq"),
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), 16]
                                ]
                            ]
                        ],
                        -2
                    ],
                    vec![sym("ret"), vec![None]]
                ],
                vec![sym("set!"), sym("a"), vec![sym("ptr+"), sym("a"), 32]],
                vec![sym("set!"), sym("b"), vec![sym("ptr+"), sym("b"), 32]],
                vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
            ],
            vec![sym("ret"), vec![sym("true")]]
        ]
    )
}

/// Part 3 of the Group C slice/string routine bundle (`rt_str_range_eq` .. `rt_str_range_to_sym`).
// local
fn xa_air_rt_w1d_slice_part_03() -> Val {
    xa_air_rt_pal_ffi_sub(
        vec![
            vec![
                sym("routine"),
                "rt_str_range_eq",
                vec![
                    vec![sym("s"), sym("val")],
                    vec![sym("i"), sym("val")],
                    vec![sym("j"), sym("val")],
                    vec![sym("other"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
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
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("si"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                            vec![sym("sj"), sym("i64"), vec![sym("sar"), sym("wj"), 3]],
                            vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                            vec![sym("ts"), sym("i64"), vec![sym("and"), sym("ws"), 7]],
                            vec![sym("ba"), sym("i64"), 0],
                            vec![sym("slen"), sym("i64"), 0]
                        ],
                        sym("__dec_s__"),
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("si"), 0],
                                vec![sym(">"), sym("si"), sym("sj")],
                                vec![sym(">"), sym("sj"), sym("slen")]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("other")]],
                                vec![sym("to"), sym("i64"), vec![sym("and"), sym("wo"), 7]],
                                vec![sym("bb"), sym("i64"), 0],
                                vec![sym("lb"), sym("i64"), 0]
                            ],
                            sym("__dec_o__"),
                            vec![
                                sym("let"),
                                vec![vec![sym("rlen"), sym("i64"), vec![sym("-"), sym("sj"), sym("si")]]],
                                vec![sym("if"), vec![sym("!="), sym("rlen"), sym("lb")], vec![sym("ret"), vec![None]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("rlen"), 6]]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("pa"), sym("i64"), vec![sym("+"), sym("ba"), sym("si")]]],
                                    vec![sym("if"), vec![sym("=="), sym("pa"), sym("bb")], vec![sym("ret"), vec![sym("true")]]],
                                    vec![sym("if"), vec![sym("<"), sym("rlen"), 16], sym("__short_eq__")],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![sym("call"), "rt_w1d_eq_bytes_raw", sym("pa"), sym("rlen"), sym("bb"), sym("lb")],
                                                0
                                            ],
                                            vec![sym("true")],
                                            vec![None]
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
                "rt_str_range_to_str",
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
                            vec![sym("slen"), sym("i64"), 0],
                            vec![sym("is_slice"), sym("i64"), 0]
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
                                    sym("progn"),
                                    vec![
                                        sym("set!"),
                                        sym("slen"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 5]], 24]
                                    ],
                                    vec![sym("set!"), sym("is_slice"), 1]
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
                            vec![sym("if"), vec![sym("=="), sym("rlen"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc_any", sym("rlen")]],
                                    vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]],
                                    vec![sym("src"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("is_slice"), 0],
                                    vec![
                                        sym("set!"),
                                        sym("src"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], vec![sym("+"), 16, sym("si")]]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("sp"),
                                                sym("ptr"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 5]]
                                            ],
                                            vec![sym("bstr"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 8]],
                                            vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("src"),
                                            vec![
                                                sym("+"),
                                                vec![
                                                    sym("+"),
                                                    vec![sym("-"), vec![sym("val->i64"), sym("bstr")], 2],
                                                    vec![sym("+"), 16, sym("off")]
                                                ],
                                                sym("si")
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                                    vec![sym("i64->ptr"), sym("src")],
                                    sym("rlen")
                                ],
                                vec![sym("ret"), sym("out")]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_w1d_str_range_to_sym_long",
                vec![vec![sym("s"), sym("val")], vec![sym("i"), sym("val")], vec![sym("j"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("let"),
                    vec![vec![sym("tmp"), sym("val"), vec![sym("call"), "rt_str_range_to_str", sym("s"), sym("i"), sym("j")]]],
                    vec![sym("tailcall"), "rt_b_string_to_symbol", sym("tmp")]
                ]
            ],
            vec![
                sym("routine"),
                "rt_str_range_to_sym",
                vec![vec![sym("s"), sym("val")], vec![sym("i"), sym("val")], vec![sym("j"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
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
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("si"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                            vec![sym("sj"), sym("i64"), vec![sym("sar"), sym("wj"), 3]],
                            vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                            vec![sym("ts"), sym("i64"), vec![sym("and"), sym("ws"), 7]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ts"), 2],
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
                                    vec![
                                        sym("or"),
                                        vec![sym("<"), sym("si"), 0],
                                        vec![sym(">"), sym("si"), sym("sj")],
                                        vec![sym(">"), sym("sj"), sym("slen")]
                                    ],
                                    vec![sym("tailcall"), "rt_prim_oob_val"]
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
                                            vec![sym("+"), vec![sym("+"), sym("ws"), 14], sym("si")],
                                            sym("rlen")
                                        ],
                                        vec![sym("tailcall"), "rt_w1d_str_range_to_sym_long", sym("s"), sym("i"), sym("j")]
                                    ]
                                ]
                            ]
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
                                sym("let*"),
                                vec![
                                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 5]]],
                                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 24]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("<"), sym("si"), 0],
                                        vec![sym(">"), sym("si"), sym("sj")],
                                        vec![sym(">"), sym("sj"), sym("slen")]
                                    ],
                                    vec![sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("rlen"), sym("i64"), vec![sym("-"), sym("sj"), sym("si")]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("rlen"), 512],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("bstr"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 8]],
                                                vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]]
                                            ],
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
                                        vec![sym("tailcall"), "rt_w1d_str_range_to_sym_long", sym("s"), sym("i"), sym("j")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                    ]
                ]
            ]
        ],
        vec![
            cons(
                sym("__dec_s__"),
                xa_air_rt_w1d_str_or_slice(sym("ws"), sym("ts"), sym("ba"), sym("slen"), sym("sp"), sym("bstr"), vec![sym("tailcall"), "rt_w1d_err_not_str_val"])
            ),
            cons(
                sym("__dec_o__"),
                xa_air_rt_w1d_str_or_slice(sym("wo"), sym("to"), sym("bb"), sym("lb"), sym("sp2"), sym("bstr2"), vec![sym("tailcall"), "rt_w1d_err_not_str_val"])
            ),
            cons(
                sym("__short_eq__"),
                cons(
                    sym("let"),
                    cons(
                        vec![
                            vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("pa")]],
                            vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("bb")]]
                        ],
                        xa_air_rt_w1d_short_eq(sym("rlen"))
                    )
                )
            )
        ]
    )
}

/// Part 4a of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
/// `rt_b_string_eq_at`, with straight-line 16..32B and prefix-first 32B SSE2/NEON matching.
// local
fn xa_air_rt_w1d_slice_part_04a() -> Val {
    let a64 = xa_air_rt_w1d_eq_a64_parts();
    xa_air_rt_pal_ffi_sub(
        vec![
            vec![
                sym("routine"),
                "rt_b_string_eq_at",
                vec![vec![sym("s"), sym("val")], vec![sym("idx"), sym("val")], vec![sym("sub"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                        vec![sym("wsub"), sym("i64"), vec![sym("val->i64"), sym("sub")]],
                        vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("or"),
                                        vec![sym("or"), vec![sym("xor"), sym("ws"), 2], vec![sym("xor"), sym("wsub"), 2]],
                                        sym("wi")
                                    ],
                                    7
                                ],
                                0
                            ],
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                        ],
                        vec![sym("tailcall"), "rt_w1d_string_eq_at_full", sym("s"), sym("idx"), sym("sub")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                            vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wsub")], 6]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("slen"), sym("n")],
                                vec![sym("u>"), sym("i"), vec![sym("-"), sym("slen"), sym("n")]]
                            ],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("a"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), vec![sym("+"), sym("i"), 14]]]
                                ],
                                vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wsub"), 14]]]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("n"), 16], sym("__short_eq__")],
                            vec![sym("impl"), sym("__x64__"), sym("__a64__")],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_eq_bytes_val",
                                vec![sym("+"), sym("ws"), vec![sym("+"), sym("i"), 14]],
                                sym("n"),
                                vec![sym("+"), sym("wsub"), 14],
                                sym("n")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            cons(sym("__short_eq__"), cons(sym("progn"), xa_air_rt_w1d_short_eq(sym("n")))),
            cons(sym("__x64__"), cons(sym("x86-64"), xa_air_rt_w1d_eq_x64_16())),
            cons(
                sym("__a64__"),
                vec![sym("aarch64"), vec![sym("if"), vec![sym("<="), sym("n"), 32], head(a64)], tail(a64)]
            )
        ]
    )
}

/// Part 4b of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
/// `rt_w1d_eq_bytes_val`, with straight-line 16..32B and prefix-first 32B SSE2/NEON matching.
// local
fn xa_air_rt_w1d_slice_part_04b() -> Val {
    let a64 = xa_air_rt_w1d_eq_a64_parts();
    let short = cons(
        sym("let"),
        cons(
            vec![
                vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("pa")]],
                vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("pb")]]
            ],
            xa_air_rt_w1d_short_eq(sym("n"))
        )
    );
    xa_air_rt_pal_ffi_sub(
        vec![
            vec![
                sym("routine"),
                "rt_w1d_eq_bytes_val",
                vec![
                    vec![sym("pa"), sym("i64")],
                    vec![sym("n"), sym("i64")],
                    vec![sym("pb"), sym("i64")],
                    vec![sym("lb"), sym("i64")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("impl"),
                    vec![
                        sym("x86-64"),
                        vec![sym("if"), vec![sym("!="), sym("n"), sym("lb")], vec![sym("ret"), vec![None]]],
                        vec![sym("if"), vec![sym("=="), sym("pa"), sym("pb")], vec![sym("ret"), vec![sym("true")]]],
                        vec![sym("if"), vec![sym(">="), sym("n"), 16], sym("__x64_let__")],
                        sym("__short_eq__")
                    ],
                    vec![
                        sym("aarch64"),
                        vec![sym("if"), vec![sym("!="), sym("n"), sym("lb")], vec![sym("ret"), vec![None]]],
                        vec![sym("if"), vec![sym("=="), sym("pa"), sym("pb")], vec![sym("ret"), vec![sym("true")]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("n"), 16],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("pa")]],
                                    vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("pb")]]
                                ],
                                vec![sym("if"), vec![sym(">="), sym("n"), 32], sym("__a64_32__")],
                                sym("__a64_16__")
                            ]
                        ],
                        sym("__short_eq__")
                    ],
                    vec![
                        sym("portable"),
                        vec![
                            sym("ret"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![sym("call"), "rt_w1d_eq_bytes_raw", sym("pa"), sym("n"), sym("pb"), sym("lb")],
                                    0
                                ],
                                vec![sym("true")],
                                vec![None]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            cons(sym("__short_eq__"), short),
            cons(
                sym("__x64_let__"),
                cons(
                    sym("let"),
                    cons(
                        vec![
                            vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("pa")]],
                            vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("pb")]]
                        ],
                        xa_air_rt_w1d_eq_x64_16()
                    )
                )
            ),
            cons(sym("__a64_32__"), tail(a64)),
            cons(sym("__a64_16__"), head(a64))
        ]
    )
}

/// Part 5 of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
/// `rt_w1d_string_eq_at_full` .. `rt_w1d_sfind_verify_resume` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_slice_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_string_eq_at_full",
            vec![vec![sym("s"), sym("val")], vec![sym("idx"), sym("val")], vec![sym("sub"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wsub"), sym("i64"), vec![sym("val->i64"), sym("sub")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                        vec![sym("!="), vec![sym("and"), sym("wsub"), 7], 2]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("ti"), sym("i64"), vec![sym("and"), sym("wi"), 7]]],
                    vec![sym("if"), vec![sym("=="), sym("ti"), 6], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("ti"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8]
                        ],
                        vec![
                            sym("sublen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wsub"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("i"), 0],
                            vec![sym(">"), vec![sym("+"), sym("i"), sym("sublen")], sym("slen")]
                        ],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("sublen"), 6]]]
                    ],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("call"),
                                    "rt_w1d_eq_bytes_raw",
                                    vec![sym("+"), vec![sym("+"), vec![sym("-"), sym("ws"), 2], 16], sym("i")],
                                    sym("sublen"),
                                    vec![sym("+"), vec![sym("-"), sym("wsub"), 2], 16],
                                    sym("sublen")
                                ],
                                0
                            ],
                            vec![sym("true")],
                            vec![None]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_string_find_sb",
            vec![vec![sym("hay"), sym("val")], vec![sym("needle"), sym("val")], vec![sym("start"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hay")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("needle")]],
                    vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wh")], 6]],
                    vec![sym("nlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wn")], 6]],
                    vec![sym("si"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("start")], 3]]
                ],
                vec![sym("if"), vec![sym("<"), sym("si"), 0], vec![sym("set!"), sym("si"), 0]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("nlen"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                        vec![
                            sym("ret"),
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("si"), sym("hlen")],
                                vec![sym("i64->val"), -8],
                                vec![sym("fix-word"), vec![sym("shl"), sym("si"), 3]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("lim"), sym("i64"), vec![sym("-"), sym("hlen"), sym("nlen")]]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("si"), sym("lim")],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                            vec![sym("ret"), vec![sym("i64->val"), -8]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c0"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("wn")], 14]]
                            ],
                            vec![sym("pos"), sym("i64"), sym("si")]
                        ],
                        vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                        vec![
                            sym("while"),
                            vec![sym("<="), sym("pos"), sym("lim")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("hp1"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("hay")], 14]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("hp1"), sym("pos")]],
                                        sym("c0")
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("pos"), 63], 0],
                                            vec![sym("call-void"), "rt_w1d_sb_charge", 1]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("k"), sym("i64"), 1], vec![sym("ok"), sym("i64"), 1]],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), sym("nlen")],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("and"), sym("k"), 63], 0],
                                                vec![sym("call-void"), "rt_w1d_sb_charge", 1]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("hp2"),
                                                        sym("ptr"),
                                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("hay")], 14]]
                                                    ],
                                                    vec![
                                                        sym("np2"),
                                                        sym("ptr"),
                                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("needle")], 14]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("!="),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), sym("hp2"), vec![sym("+"), sym("pos"), sym("k")]]
                                                        ],
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np2"), sym("k")]]
                                                    ],
                                                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("ok"), 0],
                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                        ],
                                        vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), -8]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sfind_tail",
            vec![
                vec![sym("hp"), sym("ptr")],
                vec![sym("np"), sym("ptr")],
                vec![sym("si"), sym("i64")],
                vec![sym("lim"), sym("i64")],
                vec![sym("nlen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("li"), sym("i64"), vec![sym("-"), sym("nlen"), 1]],
                    vec![
                        sym("c0"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), 0]]
                    ],
                    vec![
                        sym("clast"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), sym("li")]]
                    ],
                    vec![sym("pos"), sym("i64"), sym("si")]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), sym("pos"), sym("lim")],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![
                                sym("=="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("hp"), sym("pos")]],
                                sym("c0")
                            ],
                            vec![
                                sym("=="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), sym("hp"), vec![sym("+"), sym("pos"), sym("li")]]
                                ],
                                sym("clast")
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("li"), 1],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_sfind_verify_resume",
                                sym("hp"),
                                sym("np"),
                                sym("pos"),
                                sym("lim"),
                                vec![sym("+"), sym("li"), 1],
                                1,
                                1
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                ],
                vec![sym("ret"), vec![sym("i64->val"), -8]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sfind_verify_resume",
            vec![
                vec![sym("hp"), sym("ptr")],
                vec![sym("np"), sym("ptr")],
                vec![sym("pos"), sym("i64")],
                vec![sym("lim"), sym("i64")],
                vec![sym("nlen"), sym("i64")],
                vec![sym("m_in"), sym("i64")],
                vec![sym("step"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("last_idx"), sym("i64"), vec![sym("-"), sym("nlen"), 1]],
                    vec![sym("mm"), sym("i64"), sym("m_in")]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("mm"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cand"),
                                sym("ptr"),
                                vec![sym("ptr+"), sym("hp"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("mm")]]]
                            ],
                            vec![sym("j"), sym("i64"), 1]
                        ],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym("<="), vec![sym("+"), sym("j"), 8], sym("last_idx")],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), sym("cand"), sym("j")],
                                    vec![sym("load"), sym("i64"), sym("np"), sym("j")]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("<="), vec![sym("+"), sym("j"), 4], sym("last_idx")],
                                vec![
                                    sym("=="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("cand"), sym("j")]],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("np"), sym("j")]]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 4]]
                        ],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym("<"), sym("j"), sym("last_idx")],
                                vec![
                                    sym("=="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("cand"), sym("j")]],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), sym("j")]]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("j"), sym("last_idx")],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("fix-word"),
                                    vec![
                                        sym("shl"),
                                        vec![sym("-"), vec![sym("ptr->i64"), sym("cand")], vec![sym("ptr->i64"), sym("hp")]],
                                        3
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("mm"), vec![sym("and"), sym("mm"), vec![sym("-"), sym("mm"), 1]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("pos"), sym("step")]]],
                    vec![sym("if"), vec![sym(">"), sym("nxt"), sym("lim")], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                    vec![
                        sym("let"),
                        vec![vec![sym("span"), sym("i64"), vec![sym("-"), sym("lim"), sym("nxt")]]],
                        vec![
                            sym("impl"),
                            vec![
                                sym("x86-64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym(">="), sym("span"), 31],
                                        vec![
                                            sym("!="),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_sfind_avx2",
                                        sym("hp"),
                                        sym("np"),
                                        sym("nxt"),
                                        sym("lim"),
                                        sym("nlen")
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("span"), 15],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_sfind_sse2",
                                        sym("hp"),
                                        sym("np"),
                                        sym("nxt"),
                                        sym("lim"),
                                        sym("nlen")
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("span"), 7],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_sfind_tail8",
                                        sym("hp"),
                                        sym("np"),
                                        sym("nxt"),
                                        sym("lim"),
                                        sym("nlen")
                                    ]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_sfind_tail",
                                    sym("hp"),
                                    sym("np"),
                                    sym("nxt"),
                                    sym("lim"),
                                    sym("nlen")
                                ]
                            ],
                            vec![
                                sym("aarch64"),
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("span"), 15],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_sfind_neon",
                                        sym("hp"),
                                        sym("np"),
                                        sym("nxt"),
                                        sym("lim"),
                                        sym("nlen")
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("span"), 7],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_sfind_tail8",
                                        sym("hp"),
                                        sym("np"),
                                        sym("nxt"),
                                        sym("lim"),
                                        sym("nlen")
                                    ]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_sfind_tail",
                                    sym("hp"),
                                    sym("np"),
                                    sym("nxt"),
                                    sym("lim"),
                                    sym("nlen")
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_sfind_tail",
                                    sym("hp"),
                                    sym("np"),
                                    sym("nxt"),
                                    sym("lim"),
                                    sym("nlen")
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 6a of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
/// `rt_w1d_sfind_sse2` (moved `rt_w1d_sfind_tail8` to xa-air-rt-w1d-poly-part-20 to keep shard LOC < 3000).
// local
fn xa_air_rt_w1d_slice_part_06a() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sfind_sse2",
            vec![
                vec![sym("hp"), sym("ptr")],
                vec![sym("np"), sym("ptr")],
                vec![sym("si"), sym("i64")],
                vec![sym("lim"), sym("i64")],
                vec![sym("nlen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("if"),
                        vec![sym("<"), vec![sym("-"), sym("lim"), sym("si")], 15],
                        vec![
                            sym("if"),
                            vec![sym(">="), vec![sym("-"), sym("lim"), sym("si")], 7],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_sfind_tail8",
                                sym("hp"),
                                sym("np"),
                                sym("si"),
                                sym("lim"),
                                sym("nlen")
                            ],
                            vec![sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur0"), sym("ptr"), vec![sym("ptr+"), sym("hp"), sym("si")]],
                            vec![sym("cur1"), sym("ptr"), vec![sym("ptr+"), sym("cur0"), vec![sym("-"), sym("nlen"), 1]]],
                            vec![
                                sym("end16"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("ptr->i64"), sym("hp")], vec![sym("-"), sym("lim"), 15]]
                            ],
                            vec![
                                sym("vc0"),
                                vec![sym("vec"), sym("i8"), 16],
                                vec![
                                    sym("vbcast"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), 0]]
                                ]
                            ],
                            vec![
                                sym("vcl"),
                                vec![sym("vec"), sym("i8"), 16],
                                vec![
                                    sym("vbcast"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), sym("np"), vec![sym("-"), sym("nlen"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<="), vec![sym("+"), vec![sym("ptr->i64"), sym("cur0")], 16], sym("end16")],
                            vec![
                                sym("let"),
                                vec![vec![sym("end32"), sym("i64"), vec![sym("-"), sym("end16"), 16]]],
                                vec![
                                    sym("while"),
                                    vec![sym("u<="), vec![sym("ptr->i64"), sym("cur0")], sym("end32")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("m0"),
                                                sym("i64"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("vmask"),
                                                        vec![sym("veq"), vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cur0"), 0], sym("vc0")]
                                                    ],
                                                    vec![
                                                        sym("vmask"),
                                                        vec![sym("veq"), vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cur1"), 0], sym("vcl")]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("m1"),
                                                sym("i64"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("vmask"),
                                                        vec![sym("veq"), vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cur0"), 16], sym("vc0")]
                                                    ],
                                                    vec![
                                                        sym("vmask"),
                                                        vec![sym("veq"), vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cur1"), 16], sym("vcl")]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("m"), sym("i64"), vec![sym("or"), sym("m0"), vec![sym("shl"), sym("m1"), 16]]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("m"), 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("pos"),
                                                        sym("i64"),
                                                        vec![sym("-"), vec![sym("ptr->i64"), sym("cur0")], vec![sym("ptr->i64"), sym("hp")]]
                                                    ],
                                                    vec![
                                                        sym("nl"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("-"), vec![sym("ptr->i64"), sym("cur1")], vec![sym("ptr->i64"), sym("cur0")]],
                                                            1
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("nl"), 2],
                                                    vec![
                                                        sym("ret"),
                                                        vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m")]], 3]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("tailcall"),
                                                    "rt_w1d_sfind_verify_resume",
                                                    sym("hp"),
                                                    sym("np"),
                                                    sym("pos"),
                                                    vec![sym("+"), vec![sym("-"), sym("end32"), vec![sym("ptr->i64"), sym("hp")]], 31],
                                                    sym("nl"),
                                                    sym("m"),
                                                    32
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cur0"), vec![sym("ptr+"), sym("cur0"), 32]],
                                    vec![sym("set!"), sym("cur1"), vec![sym("ptr+"), sym("cur1"), 32]]
                                ],
                                vec![sym("set!"), sym("end16"), vec![sym("+"), sym("end32"), 16]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<="), vec![sym("ptr->i64"), sym("cur0")], sym("end16")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("m"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            vec![
                                                sym("vmask"),
                                                vec![sym("veq"), vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cur0"), 0], sym("vc0")]
                                            ],
                                            vec![
                                                sym("vmask"),
                                                vec![sym("veq"), vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cur1"), 0], sym("vcl")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("m"), 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("pos"),
                                                sym("i64"),
                                                vec![sym("-"), vec![sym("ptr->i64"), sym("cur0")], vec![sym("ptr->i64"), sym("hp")]]
                                            ],
                                            vec![
                                                sym("nl"),
                                                sym("i64"),
                                                vec![
                                                    sym("+"),
                                                    vec![sym("-"), vec![sym("ptr->i64"), sym("cur1")], vec![sym("ptr->i64"), sym("cur0")]],
                                                    1
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("nl"), 2],
                                            vec![
                                                sym("ret"),
                                                vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m")]], 3]]
                                            ]
                                        ],
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1d_sfind_verify_resume",
                                            sym("hp"),
                                            sym("np"),
                                            sym("pos"),
                                            vec![sym("+"), vec![sym("-"), sym("end16"), vec![sym("ptr->i64"), sym("hp")]], 15],
                                            sym("nl"),
                                            sym("m"),
                                            16
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur0"), vec![sym("ptr+"), sym("cur0"), 16]],
                                vec![sym("set!"), sym("cur1"), vec![sym("ptr+"), sym("cur1"), 16]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("pos"),
                                    sym("i64"),
                                    vec![sym("-"), vec![sym("ptr->i64"), sym("cur0")], vec![sym("ptr->i64"), sym("hp")]]
                                ],
                                vec![sym("last"), sym("i64"), vec![sym("-"), sym("end16"), vec![sym("ptr->i64"), sym("hp")]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("pos"), vec![sym("+"), sym("last"), 15]],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("nl"),
                                            sym("i64"),
                                            vec![
                                                sym("+"),
                                                vec![sym("-"), vec![sym("ptr->i64"), sym("cur1")], vec![sym("ptr->i64"), sym("cur0")]],
                                                1
                                            ]
                                        ],
                                        vec![
                                            sym("hm"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_simd_hmask"]]]
                                        ],
                                        vec![
                                            sym("m"),
                                            sym("i64"),
                                            vec![
                                                sym("and"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("vmask"),
                                                        vec![
                                                            sym("veq"),
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hp"), sym("last")],
                                                            sym("vc0")
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("vmask"),
                                                        vec![
                                                            sym("veq"),
                                                            vec![
                                                                sym("vload"),
                                                                vec![sym("vec"), sym("i8"), 16],
                                                                sym("hp"),
                                                                vec![sym("+"), sym("last"), vec![sym("-"), sym("nl"), 1]]
                                                            ],
                                                            sym("vcl")
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("load"),
                                                    sym("i64"),
                                                    sym("hm"),
                                                    vec![sym("shl"), vec![sym("-"), sym("pos"), sym("last")], 3]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("m"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("nl"), 2],
                                                vec![
                                                    sym("ret"),
                                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("last"), vec![sym("ctz"), sym("m")]], 3]]
                                                ]
                                            ],
                                            vec![
                                                sym("tailcall"),
                                                "rt_w1d_sfind_verify_resume",
                                                sym("hp"),
                                                sym("np"),
                                                sym("last"),
                                                vec![sym("+"), sym("last"), 15],
                                                sym("nl"),
                                                sym("m"),
                                                16
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), -8]]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                ]
            ]
        ]
    ]
}

/// Part 6b of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
/// `rt_w1d_sfind_avx2` .. `rt_w1d_sfind_swar` (3 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_slice_part_06b() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sfind_avx2",
            vec![
                vec![sym("hp"), sym("ptr")],
                vec![sym("np"), sym("ptr")],
                vec![sym("si"), sym("i64")],
                vec![sym("lim"), sym("i64")],
                vec![sym("nlen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur0"), sym("ptr"), vec![sym("ptr+"), sym("hp"), sym("si")]],
                            vec![sym("cur1"), sym("ptr"), vec![sym("ptr+"), sym("cur0"), vec![sym("-"), sym("nlen"), 1]]],
                            vec![
                                sym("end32"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("ptr->i64"), sym("hp")], vec![sym("-"), sym("lim"), 31]]
                            ],
                            vec![
                                sym("vc0"),
                                vec![sym("vec"), sym("i8"), 32],
                                vec![
                                    sym("vbcast"),
                                    vec![sym("vec"), sym("i8"), 32],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), 0]]
                                ]
                            ],
                            vec![
                                sym("vcl"),
                                vec![sym("vec"), sym("i8"), 32],
                                vec![
                                    sym("vbcast"),
                                    vec![sym("vec"), sym("i8"), 32],
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), sym("np"), vec![sym("-"), sym("nlen"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<="), vec![sym("ptr->i64"), sym("cur0")], sym("end32")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("m"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            vec![
                                                sym("vmask"),
                                                vec![sym("veq"), vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("cur0"), 0], sym("vc0")]
                                            ],
                                            vec![
                                                sym("vmask"),
                                                vec![sym("veq"), vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("cur1"), 0], sym("vcl")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("m"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("vzeroupper")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("pos"),
                                                    sym("i64"),
                                                    vec![sym("-"), vec![sym("ptr->i64"), sym("cur0")], vec![sym("ptr->i64"), sym("hp")]]
                                                ],
                                                vec![
                                                    sym("nl"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("-"), vec![sym("ptr->i64"), sym("cur1")], vec![sym("ptr->i64"), sym("cur0")]],
                                                        1
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("nl"), 2],
                                                vec![
                                                    sym("ret"),
                                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m")]], 3]]
                                                ]
                                            ],
                                            vec![
                                                sym("tailcall"),
                                                "rt_w1d_sfind_verify_resume",
                                                sym("hp"),
                                                sym("np"),
                                                sym("pos"),
                                                vec![sym("+"), vec![sym("-"), sym("end32"), vec![sym("ptr->i64"), sym("hp")]], 31],
                                                sym("nl"),
                                                sym("m"),
                                                32
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("cur0"), vec![sym("ptr+"), sym("cur0"), 32]],
                            vec![sym("set!"), sym("cur1"), vec![sym("ptr+"), sym("cur1"), 32]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("pos"),
                                    sym("i64"),
                                    vec![sym("-"), vec![sym("ptr->i64"), sym("cur0")], vec![sym("ptr->i64"), sym("hp")]]
                                ],
                                vec![sym("last"), sym("i64"), vec![sym("-"), sym("end32"), vec![sym("ptr->i64"), sym("hp")]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("pos"), vec![sym("+"), sym("last"), 31]],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("nl"),
                                            sym("i64"),
                                            vec![
                                                sym("+"),
                                                vec![sym("-"), vec![sym("ptr->i64"), sym("cur1")], vec![sym("ptr->i64"), sym("cur0")]],
                                                1
                                            ]
                                        ],
                                        vec![
                                            sym("hm"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_simd_hmask"]]]
                                        ],
                                        vec![
                                            sym("m"),
                                            sym("i64"),
                                            vec![
                                                sym("and"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("vmask"),
                                                        vec![
                                                            sym("veq"),
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("hp"), sym("last")],
                                                            sym("vc0")
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("vmask"),
                                                        vec![
                                                            sym("veq"),
                                                            vec![
                                                                sym("vload"),
                                                                vec![sym("vec"), sym("i8"), 32],
                                                                sym("hp"),
                                                                vec![sym("+"), sym("last"), vec![sym("-"), sym("nl"), 1]]
                                                            ],
                                                            sym("vcl")
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("load"),
                                                    sym("i64"),
                                                    sym("hm"),
                                                    vec![sym("shl"), vec![sym("-"), sym("pos"), sym("last")], 3]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("m"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("vzeroupper")],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("nl"), 2],
                                                vec![
                                                    sym("ret"),
                                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("last"), vec![sym("ctz"), sym("m")]], 3]]
                                                ]
                                            ],
                                            vec![
                                                sym("tailcall"),
                                                "rt_w1d_sfind_verify_resume",
                                                sym("hp"),
                                                sym("np"),
                                                sym("last"),
                                                vec![sym("+"), sym("last"), 31],
                                                sym("nl"),
                                                sym("m"),
                                                32
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("vzeroupper")],
                            vec![sym("ret"), vec![sym("i64->val"), -8]]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sfind_neon",
            vec![
                vec![sym("hp"), sym("ptr")],
                vec![sym("np"), sym("ptr")],
                vec![sym("si"), sym("i64")],
                vec![sym("lim"), sym("i64")],
                vec![sym("nlen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("aarch64"),
                    vec![
                        sym("if"),
                        vec![sym("<"), vec![sym("-"), sym("lim"), sym("si")], 15],
                        vec![sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur0"), sym("ptr"), vec![sym("ptr+"), sym("hp"), sym("si")]],
                            vec![sym("cur1"), sym("ptr"), vec![sym("ptr+"), sym("cur0"), vec![sym("-"), sym("nlen"), 1]]],
                            vec![
                                sym("end0"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("ptr->i64"), sym("hp")], vec![sym("-"), sym("lim"), 15]]
                            ],
                            vec![
                                sym("vc0"),
                                vec![sym("vec"), sym("i8"), 16],
                                vec![
                                    sym("vbcast"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), 0]]
                                ]
                            ],
                            vec![
                                sym("vcl"),
                                vec![sym("vec"), sym("i8"), 16],
                                vec![
                                    sym("vbcast"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), sym("np"), vec![sym("-"), sym("nlen"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<="), vec![sym("ptr->i64"), sym("cur0")], sym("end0")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("e0"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("veq"), vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cur0"), 0], sym("vc0")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("vred"), sym("min"), sym("e0")], 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("m"),
                                                sym("i64"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("vmask"), sym("e0")],
                                                    vec![
                                                        sym("vmask"),
                                                        vec![sym("veq"), vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cur1"), 0], sym("vcl")]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("m"), 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("pos"),
                                                        sym("i64"),
                                                        vec![sym("-"), vec![sym("ptr->i64"), sym("cur0")], vec![sym("ptr->i64"), sym("hp")]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("nlen"), 2],
                                                    vec![
                                                        sym("ret"),
                                                        vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m")]], 3]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("tailcall"),
                                                    "rt_w1d_sfind_verify_resume",
                                                    sym("hp"),
                                                    sym("np"),
                                                    sym("pos"),
                                                    sym("lim"),
                                                    sym("nlen"),
                                                    sym("m"),
                                                    16
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("cur0"), vec![sym("ptr+"), sym("cur0"), 16]],
                            vec![sym("set!"), sym("cur1"), vec![sym("ptr+"), sym("cur1"), 16]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("pos"),
                                    sym("i64"),
                                    vec![sym("-"), vec![sym("ptr->i64"), sym("cur0")], vec![sym("ptr->i64"), sym("hp")]]
                                ]
                            ],
                            vec![sym("if"), vec![sym(">"), sym("pos"), sym("lim")], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_sfind_tail",
                                sym("hp"),
                                sym("np"),
                                sym("pos"),
                                sym("lim"),
                                sym("nlen")
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sfind_swar",
            vec![
                vec![sym("hp"), sym("ptr")],
                vec![sym("np"), sym("ptr")],
                vec![sym("si"), sym("i64")],
                vec![sym("lim"), sym("i64")],
                vec![sym("nlen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("last_idx"), sym("i64"), vec![sym("-"), sym("nlen"), 1]],
                    vec![
                        sym("c0"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), 0]]
                    ],
                    vec![
                        sym("clast"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), sym("last_idx")]]
                    ],
                    vec![sym("ones"), sym("i64"), 72340172838076673],
                    vec![sym("highs"), sym("i64"), -9187201950435737472],
                    vec![sym("pat0"), sym("i64"), vec![sym("*"), sym("c0"), sym("ones")]],
                    vec![sym("patl"), sym("i64"), vec![sym("*"), sym("clast"), sym("ones")]],
                    vec![sym("swar_lim"), sym("i64"), vec![sym("-"), sym("lim"), 7]],
                    vec![sym("pos"), sym("i64"), sym("si")]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), sym("pos"), sym("swar_lim")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("x0"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("load"), sym("i64"), sym("hp"), sym("pos")], sym("pat0")]
                            ],
                            vec![
                                sym("hz0"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("and"), vec![sym("-"), sym("x0"), sym("ones")], vec![sym("xor"), sym("x0"), -1]],
                                    sym("highs")
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("hz0"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("x1"),
                                        sym("i64"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("load"), sym("i64"), sym("hp"), vec![sym("+"), sym("pos"), sym("last_idx")]],
                                            sym("patl")
                                        ]
                                    ],
                                    vec![
                                        sym("hz"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            sym("hz0"),
                                            vec![
                                                sym("and"),
                                                vec![sym("and"), vec![sym("-"), sym("x1"), sym("ones")], vec![sym("xor"), sym("x1"), -1]],
                                                sym("highs")
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("!="), sym("hz"), 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("off"), sym("i64"), vec![sym("shr"), vec![sym("ctz"), sym("hz")], 3]],
                                            vec![sym("cand"), sym("i64"), vec![sym("+"), sym("pos"), sym("off")]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![
                                                    sym("=="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("hp"), sym("cand")]],
                                                    sym("c0")
                                                ],
                                                vec![
                                                    sym("=="),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), sym("hp"), vec![sym("+"), sym("cand"), sym("last_idx")]]
                                                    ],
                                                    sym("clast")
                                                ]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("ok"), sym("i64"), 1], vec![sym("k"), sym("i64"), 1]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("nlen"), 2],
                                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("cand"), 3]]]
                                                ],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("last_idx")],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("!="),
                                                            vec![sym("load"), sym("i64"), sym("hp"), vec![sym("+"), sym("cand"), sym("k")]],
                                                            vec![sym("load"), sym("i64"), sym("np"), sym("k")]
                                                        ],
                                                        vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                                    ],
                                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("ok"), 0],
                                                    vec![
                                                        sym("while"),
                                                        vec![sym("<"), sym("k"), sym("last_idx")],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("!="),
                                                                vec![
                                                                    sym("zext"),
                                                                    sym("i64"),
                                                                    vec![sym("load"), sym("i8"), sym("hp"), vec![sym("+"), sym("cand"), sym("k")]]
                                                                ],
                                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), sym("k")]]
                                                            ],
                                                            vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                                        ],
                                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("ok"), 0],
                                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("cand"), 3]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("hz"), vec![sym("and"), sym("hz"), vec![sym("-"), sym("hz"), 1]]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 8]]
                ],
                vec![sym("if"), vec![sym(">"), sym("pos"), sym("lim")], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                vec![
                    sym("tailcall"),
                    "rt_w1d_sfind_tail",
                    sym("hp"),
                    sym("np"),
                    sym("pos"),
                    sym("lim"),
                    sym("nlen")
                ]
            ]
        ]
    ]
}

/// Part 7a of the Group C slice/string routine bundle: `rt_w1d_string_find_dispatch`.
// local
fn xa_air_rt_w1d_slice_part_07a() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_string_find_dispatch",
            vec![
                vec![sym("wh"), sym("i64")],
                vec![sym("wn"), sym("i64")],
                vec![sym("si"), sym("i64")],
                vec![sym("nlen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wh")], 6]],
                    vec![sym("lim"), sym("i64"), vec![sym("-"), sym("hlen"), sym("nlen")]]
                ],
                vec![sym("if"), vec![sym(">"), sym("si"), sym("lim")], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("hp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wh"), 14]]],
                        vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wn"), 14]]],
                        vec![sym("span"), sym("i64"), vec![sym("-"), sym("lim"), sym("si")]]
                    ],
                    vec![
                        sym("impl"),
                        vec![
                            sym("x86-64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">="), sym("span"), 31],
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                        0
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_w1d_sfind_avx2", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("span"), 15],
                                vec![sym("tailcall"), "rt_w1d_sfind_sse2", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("lim"), 15],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("last0"), sym("i64"), vec![sym("-"), sym("lim"), 15]],
                                        vec![
                                            sym("vc0"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![
                                                sym("vbcast"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), 0]]
                                            ]
                                        ],
                                        vec![
                                            sym("vcl"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![
                                                sym("vbcast"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), sym("np"), vec![sym("-"), sym("nlen"), 1]]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("m"),
                                            sym("i64"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("vmask"),
                                                        vec![
                                                            sym("veq"),
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hp"), sym("last0")],
                                                            sym("vc0")
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("vmask"),
                                                        vec![
                                                            sym("veq"),
                                                            vec![
                                                                sym("vload"),
                                                                vec![sym("vec"), sym("i8"), 16],
                                                                sym("hp"),
                                                                vec![sym("+"), sym("last0"), vec![sym("-"), sym("nlen"), 1]]
                                                            ],
                                                            sym("vcl")
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("-"), sym("si"), sym("last0")]
                                            ]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("m"), 0], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("nlen"), 2],
                                        vec![
                                            sym("ret"),
                                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("si"), vec![sym("ctz"), sym("m")]], 3]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("nlen"), 16],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("while"),
                                                vec![sym("!="), sym("m"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("cand"),
                                                            sym("ptr"),
                                                            vec![sym("ptr+"), sym("hp"), vec![sym("+"), sym("si"), vec![sym("ctz"), sym("m")]]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), sym("nlen"), 3],
                                                            vec![
                                                                sym("=="),
                                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("cand"), 1]],
                                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), 1]]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("<="), sym("nlen"), 7],
                                                                vec![
                                                                    sym("and"),
                                                                    vec![
                                                                        sym("=="),
                                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("cand"), 0]],
                                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("np"), 0]]
                                                                    ],
                                                                    vec![
                                                                        sym("=="),
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![sym("load"), sym("i32"), sym("cand"), vec![sym("-"), sym("nlen"), 4]]
                                                                        ],
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![sym("load"), sym("i32"), sym("np"), vec![sym("-"), sym("nlen"), 4]]
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("and"),
                                                                    vec![
                                                                        sym("=="),
                                                                        vec![sym("load"), sym("i64"), sym("cand"), 0],
                                                                        vec![sym("load"), sym("i64"), sym("np"), 0]
                                                                    ],
                                                                    vec![
                                                                        sym("=="),
                                                                        vec![sym("load"), sym("i64"), sym("cand"), vec![sym("-"), sym("nlen"), 8]],
                                                                        vec![sym("load"), sym("i64"), sym("np"), vec![sym("-"), sym("nlen"), 8]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("ret"),
                                                            vec![
                                                                sym("fix-word"),
                                                                vec![
                                                                    sym("shl"),
                                                                    vec![sym("-"), vec![sym("ptr->i64"), sym("cand")], vec![sym("ptr->i64"), sym("hp")]],
                                                                    3
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("m"), vec![sym("and"), sym("m"), vec![sym("-"), sym("m"), 1]]]
                                            ],
                                            vec![sym("ret"), vec![sym("i64->val"), -8]]
                                        ]
                                    ],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_sfind_verify_resume",
                                        sym("hp"),
                                        sym("np"),
                                        sym("si"),
                                        sym("lim"),
                                        sym("nlen"),
                                        sym("m"),
                                        16
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("span"), 7],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_sfind_tail8",
                                    sym("hp"),
                                    sym("np"),
                                    sym("si"),
                                    sym("lim"),
                                    sym("nlen")
                                ]
                            ],
                            vec![sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                        ],
                        vec![
                            sym("aarch64"),
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("span"), 15],
                                vec![sym("tailcall"), "rt_w1d_sfind_neon", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("span"), 7],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_sfind_tail8",
                                    sym("hp"),
                                    sym("np"),
                                    sym("si"),
                                    sym("lim"),
                                    sym("nlen")
                                ]
                            ],
                            vec![sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                        ],
                        vec![
                            sym("portable"),
                            vec![sym("tailcall"), "rt_w1d_sfind_swar", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 7b of the Group C slice/string routine bundle: `rt_b_string_find`.
// local
fn xa_air_rt_w1d_slice_part_07b() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_string_find",
            vec![vec![sym("hay"), sym("val")], vec![sym("needle"), sym("val")], vec![sym("start"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hay")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("needle")]],
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("start")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("or"), vec![sym("xor"), sym("wh"), 2], vec![sym("xor"), sym("wn"), 2]],
                                sym("ws")
                            ],
                            7
                        ],
                        0
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("wh"), 7], 2],
                                vec![sym("!="), vec![sym("and"), sym("wn"), 7], 2]
                            ],
                            vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_string_find_sb",
                        vec![sym("i64->val"), sym("wh")],
                        vec![sym("i64->val"), sym("wn")],
                        vec![sym("i64->val"), sym("ws")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("si"), sym("i64"), vec![sym("sar"), sym("ws"), 3]],
                        vec![sym("nlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wn")], 6]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("si"), 0], vec![sym("set!"), sym("si"), 0]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("nlen"), 1],
                        vec![
                            sym("let"),
                            vec![vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wh")], 6]]],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("si"), sym("hlen")],
                                vec![sym("ret"), vec![sym("i64->val"), -8]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wh"), 14]]],
                                    vec![
                                        sym("target"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("wn")], 14]]
                                    ]
                                ],
                                vec![
                                    sym("impl"),
                                    vec![
                                        sym("x86-64"),
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("hlen"), 16],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("vt"),
                                                        vec![sym("vec"), sym("i8"), 16],
                                                        vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], sym("target")]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym(">="), vec![sym("-"), sym("hlen"), sym("si")], 64],
                                                        vec![
                                                            sym("!="),
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                                            0
                                                        ]
                                                    ],
                                                    vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("si"), sym("hlen"), sym("target")]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("<="), vec![sym("+"), sym("si"), 16], sym("hlen")],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("m0"),
                                                                sym("i64"),
                                                                vec![
                                                                    sym("vmask"),
                                                                    vec![
                                                                        sym("veq"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("si")],
                                                                        sym("vt")
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("!="), sym("m0"), 0],
                                                            vec![
                                                                sym("ret"),
                                                                vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("si"), vec![sym("ctz"), sym("m0")]], 3]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![sym("p"), sym("i64"), vec![sym("+"), sym("si"), 16]],
                                                                vec![sym("cap"), sym("i64"), vec![sym("+"), sym("si"), 272]]
                                                            ],
                                                            vec![sym("if"), vec![sym(">"), sym("cap"), sym("hlen")], vec![sym("set!"), sym("cap"), sym("hlen")]],
                                                            vec![
                                                                sym("while"),
                                                                vec![sym("<="), vec![sym("+"), sym("p"), 32], sym("cap")],
                                                                vec![
                                                                    sym("let"),
                                                                    vec![
                                                                        vec![
                                                                            sym("v0"),
                                                                            vec![sym("vec"), sym("i8"), 16],
                                                                            vec![
                                                                                sym("veq"),
                                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("p")],
                                                                                sym("vt")
                                                                            ]
                                                                        ],
                                                                        vec![
                                                                            sym("v1"),
                                                                            vec![sym("vec"), sym("i8"), 16],
                                                                            vec![
                                                                                sym("veq"),
                                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("+"), sym("p"), 16]],
                                                                                sym("vt")
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("!="), vec![sym("vmask"), vec![sym("vor"), sym("v0"), sym("v1")]], 0],
                                                                        vec![
                                                                            sym("let"),
                                                                            vec![vec![sym("ma"), sym("i64"), vec![sym("vmask"), sym("v0")]]],
                                                                            vec![
                                                                                sym("if"),
                                                                                vec![sym("!="), sym("ma"), 0],
                                                                                vec![
                                                                                    sym("ret"),
                                                                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("p"), vec![sym("ctz"), sym("ma")]], 3]]
                                                                                ],
                                                                                vec![
                                                                                    sym("ret"),
                                                                                    vec![
                                                                                        sym("fix-word"),
                                                                                        vec![
                                                                                            sym("shl"),
                                                                                            vec![sym("+"), vec![sym("+"), sym("p"), 16], vec![sym("ctz"), vec![sym("vmask"), sym("v1")]]],
                                                                                            3
                                                                                        ]
                                                                                    ]
                                                                                ]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 32]]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("<="), vec![sym("+"), sym("p"), 16], sym("cap")],
                                                                vec![
                                                                    sym("let"),
                                                                    vec![
                                                                        vec![
                                                                            sym("m1"),
                                                                            sym("i64"),
                                                                            vec![
                                                                                sym("vmask"),
                                                                                vec![
                                                                                    sym("veq"),
                                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("p")],
                                                                                    sym("vt")
                                                                                ]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("!="), sym("m1"), 0],
                                                                        vec![
                                                                            sym("ret"),
                                                                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("p"), vec![sym("ctz"), sym("m1")]], 3]]
                                                                        ]
                                                                    ],
                                                                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 16]]
                                                                ]
                                                            ],
                                                            vec![sym("if"), vec![sym("=="), sym("p"), sym("hlen")], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("<"), vec![sym("-"), sym("hlen"), sym("p")], 16],
                                                                vec![
                                                                    sym("let*"),
                                                                    vec![
                                                                        vec![sym("last"), sym("i64"), vec![sym("-"), sym("hlen"), 16]],
                                                                        vec![
                                                                            sym("mt"),
                                                                            sym("i64"),
                                                                            vec![
                                                                                sym("shr"),
                                                                                vec![
                                                                                    sym("vmask"),
                                                                                    vec![
                                                                                        sym("veq"),
                                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("last")],
                                                                                        sym("vt")
                                                                                    ]
                                                                                ],
                                                                                vec![sym("-"), sym("p"), sym("last")]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("ret"),
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![sym("!="), sym("mt"), 0],
                                                                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("p"), vec![sym("ctz"), sym("mt")]], 3]],
                                                                            vec![sym("i64->val"), -8]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p"), sym("hlen"), sym("target")]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("let*"),
                                                    vec![
                                                        vec![sym("last"), sym("i64"), vec![sym("-"), sym("hlen"), 16]],
                                                        vec![
                                                            sym("mt"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("shr"),
                                                                vec![
                                                                    sym("vmask"),
                                                                    vec![
                                                                        sym("veq"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("last")],
                                                                        sym("vt")
                                                                    ]
                                                                ],
                                                                vec![sym("-"), sym("si"), sym("last")]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("ret"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("!="), sym("mt"), 0],
                                                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("si"), vec![sym("ctz"), sym("mt")]], 3]],
                                                            vec![sym("i64->val"), -8]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), vec![sym("-"), sym("hlen"), sym("si")], 8],
                                            vec![sym("tailcall"), "rt_w1x_find_byte_sse", sym("sp"), sym("si"), sym("hlen"), sym("target")]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("si"), sym("hlen")],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("=="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("si")]],
                                                    sym("target")
                                                ],
                                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("si"), 3]]]
                                            ],
                                            vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 1]]
                                        ],
                                        vec![sym("ret"), vec![sym("i64->val"), -8]]
                                    ],
                                    vec![
                                        sym("portable"),
                                        vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("si"), sym("hlen"), sym("target")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("nlen"), 0],
                        vec![
                            sym("ret"),
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("si"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wh")], 6]],
                                vec![sym("i64->val"), -8],
                                vec![sym("fix-word"), vec![sym("shl"), sym("si"), 3]]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_string_find_dispatch", sym("wh"), sym("wn"), sym("si"), sym("nlen")]
                ]
            ]
        ]
    ]
}

/// Returns Wave 1 Data zero-copy string slice routines (slice, ref, eq, conversions)
/// along with range-based string equality, search, and join utilities.
pub fn xa_air_rt_w1d_slice_routines() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            xa_air_rt_w1d_slice_part_01(),
            xa_air_rt_w1d_slice_part_02(),
            xa_air_rt_w1d_slice_part_03(),
            xa_air_rt_w1d_slice_part_04a(),
            xa_air_rt_w1d_slice_part_04b(),
            xa_air_rt_w1d_slice_part_05(),
            xa_air_rt_w1d_slice_part_06a(),
            xa_air_rt_w1d_slice_part_06b(),
            xa_air_rt_w1d_slice_part_07a(),
            xa_air_rt_w1d_slice_part_07b()
        ]
    )
}

/// Part 1 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
/// `rt_w1d_sha256_block` .. `rt_w1d_sha_final` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_crypto_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sha256_block",
            vec![vec![sym("st"), sym("ptr")], vec![sym("blk"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0],
                    0
                ],
                vec![sym("tailcall"), "rt_sha256_blocks_shani", sym("st"), sym("blk"), 1],
                vec![sym("tailcall"), "rt_w1d_sha256_blocks_scalar", sym("st"), sym("blk"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sha_init",
            vec![vec![sym("st"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("memcpy"),
                sym("st"),
                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sha_h0"]]],
                32
            ],
            vec![sym("store"), sym("i64"), sym("st"), 32, 0]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sha_update",
            vec![vec![sym("st"), sym("ptr")], vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tot0"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 32]],
                    vec![sym("fill"), sym("i64"), vec![sym("and"), sym("tot0"), 63]],
                    vec![sym("pos"), sym("i64"), 0],
                    vec![sym("sbuf"), sym("i64"), vec![sym("+"), vec![sym("ptr->i64"), sym("st")], 40]]
                ],
                vec![sym("store"), sym("i64"), sym("st"), 32, vec![sym("+"), sym("tot0"), sym("n")]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">"), sym("fill"), 0],
                        vec![sym(">="), vec![sym("+"), sym("fill"), sym("n")], 64]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("need"), sym("i64"), vec![sym("-"), 64, sym("fill")]]],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("sbuf"), sym("fill")]],
                            vec![sym("i64->ptr"), sym("buf")],
                            sym("need")
                        ],
                        vec![sym("call-void"), "rt_w1d_sha256_block", sym("st"), sym("sbuf")],
                        vec![sym("set!"), sym("pos"), sym("need")],
                        vec![sym("set!"), sym("fill"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), sym("pos")],
                    vec![
                        sym("let"),
                        vec![vec![sym("rem_b"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("n"), sym("pos")], 6]]],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("rem_b"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("end_p"), sym("i64"), vec![sym("+"), sym("pos"), vec![sym("shl"), sym("rem_b"), 6]]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0],
                                        0
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_sha256_blocks_shani",
                                        sym("st"),
                                        vec![sym("+"), sym("buf"), sym("pos")],
                                        sym("rem_b")
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_sha256_blocks_scalar",
                                        sym("st"),
                                        vec![sym("+"), sym("buf"), sym("pos")],
                                        sym("rem_b")
                                    ]
                                ],
                                vec![sym("set!"), sym("pos"), sym("end_p")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rem"), sym("i64"), vec![sym("-"), sym("n"), sym("pos")]]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("rem"), 0],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("sbuf"), sym("fill")]],
                            vec![sym("i64->ptr"), vec![sym("+"), sym("buf"), sym("pos")]],
                            sym("rem")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sha_final",
            vec![vec![sym("st"), sym("ptr")], vec![sym("out32"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tot"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 32]],
                    vec![sym("fill"), sym("i64"), vec![sym("and"), sym("tot"), 63]],
                    vec![sym("sbuf"), sym("i64"), vec![sym("+"), vec![sym("ptr->i64"), sym("st")], 40]],
                    vec![sym("sptr"), sym("ptr"), vec![sym("i64->ptr"), sym("sbuf")]]
                ],
                vec![sym("store"), sym("i8"), sym("sptr"), sym("fill"), vec![sym("trunc"), sym("i8"), 128]],
                vec![sym("set!"), sym("fill"), vec![sym("+"), sym("fill"), 1]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("fill"), 56],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("fill"), 64],
                            vec![
                                sym("memset"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("sbuf"), sym("fill")]],
                                vec![sym("trunc"), sym("i8"), 0],
                                vec![sym("-"), 64, sym("fill")]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1d_sha256_block", sym("st"), sym("sbuf")],
                        vec![sym("set!"), sym("fill"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("fill"), 56],
                    vec![
                        sym("memset"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("sbuf"), sym("fill")]],
                        vec![sym("trunc"), sym("i8"), 0],
                        vec![sym("-"), 56, sym("fill")]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("sptr"),
                    56,
                    vec![sym("bswap64"), vec![sym("shl"), sym("tot"), 3]]
                ],
                vec![sym("call-void"), "rt_w1d_sha256_block", sym("st"), sym("sbuf")],
                vec![
                    sym("let"),
                    vec![vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("out32")]]],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        0,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 0]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        4,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 4]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        8,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 8]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        12,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 12]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        16,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 16]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        20,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 20]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        24,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 24]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        28,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 28]]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 2 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
/// `rt_sha256_raw` .. `rt_b_sha256` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_crypto_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_sha256_raw",
            vec![
                vec![sym("msg_ptr"), sym("i64")],
                vec![sym("mlen"), sym("i64")],
                vec![sym("out32_ptr"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("scratch"), sym("ptr"), vec![sym("alloca"), 96]],
                    vec![sym("st"), sym("ptr"), sym("scratch")],
                    vec![sym("blk"), sym("ptr"), vec![sym("ptr+"), sym("scratch"), 32]],
                    vec![
                        sym("h0p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sha_h0"]]]
                    ],
                    vec![
                        sym("shani"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ],
                    vec![sym("pos"), sym("i64"), 0]
                ],
                vec![
                    sym("vstore"),
                    vec![sym("vec"), sym("i8"), 16],
                    sym("st"),
                    0,
                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("h0p"), 0]
                ],
                vec![
                    sym("vstore"),
                    vec![sym("vec"), sym("i8"), 16],
                    sym("st"),
                    16,
                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("h0p"), 16]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("mlen"), 64],
                    vec![
                        sym("let"),
                        vec![vec![sym("nblks"), sym("i64"), vec![sym("shr"), sym("mlen"), 6]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("shani"), 0],
                            vec![sym("call-void"), "rt_sha256_blocks_shani", sym("st"), sym("msg_ptr"), sym("nblks")],
                            vec![sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("st"), sym("msg_ptr"), sym("nblks")]
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("shl"), sym("nblks"), 6]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("rem"), sym("i64"), vec![sym("-"), sym("mlen"), sym("pos")]],
                        vec![sym("mptr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("msg_ptr"), sym("pos")]]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("rem")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("blk"),
                            sym("i"),
                            vec![sym("load"), sym("i64"), sym("mptr"), sym("i")]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("rem"), 56],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("blk"), 56, 0],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("rem")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("blk"),
                                    sym("i"),
                                    vec![sym("load"), sym("i8"), sym("mptr"), sym("i")]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![sym("store"), sym("i8"), sym("blk"), sym("rem"), vec![sym("trunc"), sym("i8"), 128]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("shani"), 0],
                                vec![sym("call-void"), "rt_sha256_blocks_shani", sym("st"), vec![sym("ptr->i64"), sym("blk")], 1],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_sha256_blocks_scalar",
                                    sym("st"),
                                    vec![sym("ptr->i64"), sym("blk")],
                                    1
                                ]
                            ],
                            vec![sym("store"), sym("i64"), sym("blk"), 0, 0],
                            vec![sym("store"), sym("i64"), sym("blk"), 8, 0],
                            vec![sym("store"), sym("i64"), sym("blk"), 16, 0],
                            vec![sym("store"), sym("i64"), sym("blk"), 24, 0],
                            vec![sym("store"), sym("i64"), sym("blk"), 32, 0],
                            vec![sym("store"), sym("i64"), sym("blk"), 40, 0],
                            vec![sym("store"), sym("i64"), sym("blk"), 48, 0]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("let"),
                                vec![vec![sym("z"), sym("i64"), sym("i")]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("z"), 56],
                                    vec![sym("store"), sym("i64"), sym("blk"), sym("z"), 0],
                                    vec![sym("set!"), sym("z"), vec![sym("+"), sym("z"), 8]]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("rem")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("blk"),
                                    sym("i"),
                                    vec![sym("load"), sym("i8"), sym("mptr"), sym("i")]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![sym("store"), sym("i8"), sym("blk"), sym("rem"), vec![sym("trunc"), sym("i8"), 128]]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("blk"),
                        56,
                        vec![sym("bswap64"), vec![sym("shl"), sym("mlen"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("shani"), 0],
                        vec![sym("call-void"), "rt_sha256_blocks_shani", sym("st"), vec![sym("ptr->i64"), sym("blk")], 1],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sha256_blocks_scalar",
                            sym("st"),
                            vec![sym("ptr->i64"), sym("blk")],
                            1
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("out32_ptr")]]],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        0,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 0]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        4,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 4]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        8,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 8]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        12,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 12]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        16,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 16]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        20,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 20]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        24,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 24]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        28,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 28]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("base"), sym("i64"), vec![sym("ptr->i64"), sym("scratch")]],
                        vec![sym("wi"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("wi"), 96],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("wi")]],
                            0,
                            0
                        ],
                        vec![sym("set!"), sym("wi"), vec![sym("+"), sym("wi"), 8]]
                    ]
                ],
                vec![sym("fence")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sha256",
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
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("slen0"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("slen0"), 6]]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("lim"), sym("i64"), vec![sym("hl-get")]],
                        vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), 56]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                            vec![sym("u>="), sym("nxt"), sym("hp0")],
                            vec![sym("u<="), sym("nxt"), sym("lim")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("hp-set"), sym("nxt")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("hp0")]],
                                    vec![sym("os"), sym("i64"), vec![sym("-"), sym("ws"), 2]],
                                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8]]
                                ],
                                vec![sym("store"), sym("i64"), sym("op"), 0, 14352],
                                vec![sym("store"), sym("i64"), sym("op"), 8, 32],
                                vec![sym("store"), sym("i64"), sym("op"), 48, 0],
                                vec![
                                    sym("call-void"),
                                    "rt_sha256_raw",
                                    vec![sym("+"), sym("os"), 16],
                                    sym("slen"),
                                    vec![sym("+"), sym("hp0"), 16]
                                ],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp0"), 2]]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 32]],
                            vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8]],
                            vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_sha256_raw",
                            vec![sym("+"), sym("os"), 16],
                            sym("slen"),
                            vec![sym("+"), sym("oo"), 16]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Piece 1 of the oversized `rt_hmac_sha256_raw` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-hmac-sha256-raw-form.
// local
fn xa_air_rt_w1d_hmac_sha256_raw_piece_1() -> Val {
    vec![
        sym("let*"),
        vec![
            vec![sym("scratch"), sym("ptr"), vec![sym("alloca"), 288]],
            vec![
                sym("shani"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("klen"), 32],
            vec![
                sym("let*"),
                vec![
                    vec![sym("kptr"), sym("ptr"), vec![sym("i64->ptr"), sym("kp")]],
                    vec![sym("k0"), sym("i64"), vec![sym("load"), sym("i64"), sym("kptr"), 0]],
                    vec![sym("k1"), sym("i64"), vec![sym("load"), sym("i64"), sym("kptr"), 8]],
                    vec![sym("k2"), sym("i64"), vec![sym("load"), sym("i64"), sym("kptr"), 16]],
                    vec![sym("k3"), sym("i64"), vec![sym("load"), sym("i64"), sym("kptr"), 24]],
                    vec![
                        sym("hcp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_hmac_consts"]]]
                    ],
                    vec![
                        sym("ip16"),
                        vec![sym("vec"), sym("i8"), 16],
                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hcp"), 0]
                    ],
                    vec![
                        sym("op16"),
                        vec![sym("vec"), sym("i8"), 16],
                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hcp"), 16]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("scratch"), 32, vec![sym("xor"), sym("k0"), 3906369333256140342]],
                vec![sym("store"), sym("i64"), sym("scratch"), 40, vec![sym("xor"), sym("k1"), 3906369333256140342]],
                vec![sym("store"), sym("i64"), sym("scratch"), 48, vec![sym("xor"), sym("k2"), 3906369333256140342]],
                vec![sym("store"), sym("i64"), sym("scratch"), 56, vec![sym("xor"), sym("k3"), 3906369333256140342]],
                vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 64, sym("ip16")],
                vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 80, sym("ip16")],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("scratch"),
                    160,
                    vec![sym("xor"), sym("k0"), 6655295901103053916]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("scratch"),
                    168,
                    vec![sym("xor"), sym("k1"), 6655295901103053916]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("scratch"),
                    176,
                    vec![sym("xor"), sym("k2"), 6655295901103053916]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("scratch"),
                    184,
                    vec![sym("xor"), sym("k3"), 6655295901103053916]
                ],
                vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 192, sym("op16")],
                vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 208, sym("op16")]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("klen"), 64],
                vec![
                    sym("progn"),
                    vec![
                        sym("call-void"),
                        "rt_sha256_raw",
                        sym("kp"),
                        sym("klen"),
                        vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("k0"), sym("i64"), vec![sym("load"), sym("i64"), sym("scratch"), 32]],
                            vec![sym("k1"), sym("i64"), vec![sym("load"), sym("i64"), sym("scratch"), 40]],
                            vec![sym("k2"), sym("i64"), vec![sym("load"), sym("i64"), sym("scratch"), 48]],
                            vec![sym("k3"), sym("i64"), vec![sym("load"), sym("i64"), sym("scratch"), 56]],
                            vec![
                                sym("hcp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_hmac_consts"]]]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("scratch"), 32, vec![sym("xor"), sym("k0"), 3906369333256140342]],
                        vec![sym("store"), sym("i64"), sym("scratch"), 40, vec![sym("xor"), sym("k1"), 3906369333256140342]],
                        vec![sym("store"), sym("i64"), sym("scratch"), 48, vec![sym("xor"), sym("k2"), 3906369333256140342]],
                        vec![sym("store"), sym("i64"), sym("scratch"), 56, vec![sym("xor"), sym("k3"), 3906369333256140342]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ip16"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hcp"), 0]
                                ],
                                vec![
                                    sym("op16"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hcp"), 16]
                                ]
                            ],
                            vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 64, sym("ip16")],
                            vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 80, sym("ip16")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("scratch"),
                                160,
                                vec![sym("xor"), sym("k0"), 6655295901103053916]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("scratch"),
                                168,
                                vec![sym("xor"), sym("k1"), 6655295901103053916]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("scratch"),
                                176,
                                vec![sym("xor"), sym("k2"), 6655295901103053916]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("scratch"),
                                184,
                                vec![sym("xor"), sym("k3"), 6655295901103053916]
                            ],
                            vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 192, sym("op16")],
                            vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 208, sym("op16")]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("kptr"), sym("ptr"), vec![sym("i64->ptr"), sym("kp")]],
                        vec![sym("ipad"), sym("ptr"), vec![sym("ptr+"), sym("scratch"), 32]],
                        vec![sym("opad"), sym("ptr"), vec![sym("ptr+"), sym("scratch"), 160]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("klen")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("ipad"),
                            sym("i"),
                            vec![sym("load"), sym("i64"), sym("kptr"), sym("i")]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("z"), sym("i64"), sym("i")]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("z"), 64],
                            vec![sym("store"), sym("i64"), sym("ipad"), sym("z"), 0],
                            vec![sym("set!"), sym("z"), vec![sym("+"), sym("z"), 8]]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("klen")],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("ipad"),
                            sym("i"),
                            vec![sym("load"), sym("i8"), sym("kptr"), sym("i")]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("j"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), 8],
                            vec![
                                sym("let"),
                                vec![vec![sym("kw"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("ipad"), sym("j"), 8, 0]]],
                                vec![
                                    sym("storex"),
                                    sym("i64"),
                                    sym("ipad"),
                                    sym("j"),
                                    8,
                                    0,
                                    vec![sym("xor"), sym("kw"), 3906369333256140342]
                                ],
                                vec![
                                    sym("storex"),
                                    sym("i64"),
                                    sym("opad"),
                                    sym("j"),
                                    8,
                                    0,
                                    vec![sym("xor"), sym("kw"), 6655295901103053916]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("h0p"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sha_h0"]]]
                ]
            ],
            vec![
                sym("vstore"),
                vec![sym("vec"), sym("i8"), 16],
                sym("scratch"),
                0,
                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("h0p"), 0]
            ],
            vec![
                sym("vstore"),
                vec![sym("vec"), sym("i8"), 16],
                sym("scratch"),
                16,
                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("h0p"), 16]
            ]
        ]
    ]
}

/// Piece 2 of the oversized `rt_hmac_sha256_raw` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-hmac-sha256-raw-form.
// local
fn xa_air_rt_w1d_hmac_sha256_raw_piece_2() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("<"), sym("mlen"), 56],
            vec![
                sym("let"),
                vec![
                    vec![sym("mptr"), sym("ptr"), vec![sym("i64->ptr"), sym("mp")]],
                    vec![sym("mblk"), sym("ptr"), vec![sym("ptr+"), sym("scratch"), 96]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("mlen")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("mblk"),
                        sym("i"),
                        vec![sym("load"), sym("i64"), sym("mptr"), sym("i")]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("z"), sym("i64"), sym("i")]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("z"), 56],
                        vec![sym("store"), sym("i64"), sym("mblk"), sym("z"), 0],
                        vec![sym("set!"), sym("z"), vec![sym("+"), sym("z"), 8]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("mlen")],
                    vec![
                        sym("store"),
                        sym("i8"),
                        sym("mblk"),
                        sym("i"),
                        vec![sym("load"), sym("i8"), sym("mptr"), sym("i")]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("store"), sym("i8"), sym("mblk"), sym("mlen"), vec![sym("trunc"), sym("i8"), 128]],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("scratch"),
                    152,
                    vec![sym("bswap64"), vec![sym("shl"), vec![sym("+"), 64, sym("mlen")], 3]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("shani"), 0],
                    vec![
                        sym("call-void"),
                        "rt_sha256_blocks_shani",
                        sym("scratch"),
                        vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                        2
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sha256_blocks_scalar",
                        sym("scratch"),
                        vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                        2
                    ]
                ]
            ],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("!="), sym("shani"), 0],
                    vec![
                        sym("call-void"),
                        "rt_sha256_blocks_shani",
                        sym("scratch"),
                        vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                        1
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sha256_blocks_scalar",
                        sym("scratch"),
                        vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                        1
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("pos"), sym("i64"), 0]],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("mlen"), 64],
                        vec![
                            sym("let"),
                            vec![vec![sym("nblks"), sym("i64"), vec![sym("shr"), sym("mlen"), 6]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("shani"), 0],
                                vec![sym("call-void"), "rt_sha256_blocks_shani", sym("scratch"), sym("mp"), sym("nblks")],
                                vec![sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("scratch"), sym("mp"), sym("nblks")]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("shl"), sym("nblks"), 6]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("rem"), sym("i64"), vec![sym("-"), sym("mlen"), sym("pos")]],
                            vec![sym("mptr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("mp"), sym("pos")]]],
                            vec![sym("mblk"), sym("ptr"), vec![sym("ptr+"), sym("scratch"), 96]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("rem")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("mblk"),
                                sym("i"),
                                vec![sym("load"), sym("i64"), sym("mptr"), sym("i")]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("rem"), 56],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), sym("mblk"), 56, 0],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("rem")],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        sym("mblk"),
                                        sym("i"),
                                        vec![sym("load"), sym("i8"), sym("mptr"), sym("i")]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![sym("store"), sym("i8"), sym("mblk"), sym("rem"), vec![sym("trunc"), sym("i8"), 128]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("shani"), 0],
                                    vec![
                                        sym("call-void"),
                                        "rt_sha256_blocks_shani",
                                        sym("scratch"),
                                        vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 96],
                                        1
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_sha256_blocks_scalar",
                                        sym("scratch"),
                                        vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 96],
                                        1
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("mblk"), 0, 0],
                                vec![sym("store"), sym("i64"), sym("mblk"), 8, 0],
                                vec![sym("store"), sym("i64"), sym("mblk"), 16, 0],
                                vec![sym("store"), sym("i64"), sym("mblk"), 24, 0],
                                vec![sym("store"), sym("i64"), sym("mblk"), 32, 0],
                                vec![sym("store"), sym("i64"), sym("mblk"), 40, 0],
                                vec![sym("store"), sym("i64"), sym("mblk"), 48, 0]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("let"),
                                    vec![vec![sym("z"), sym("i64"), sym("i")]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("z"), 56],
                                        vec![sym("store"), sym("i64"), sym("mblk"), sym("z"), 0],
                                        vec![sym("set!"), sym("z"), vec![sym("+"), sym("z"), 8]]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("rem")],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        sym("mblk"),
                                        sym("i"),
                                        vec![sym("load"), sym("i8"), sym("mptr"), sym("i")]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![sym("store"), sym("i8"), sym("mblk"), sym("rem"), vec![sym("trunc"), sym("i8"), 128]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("mblk"),
                            56,
                            vec![sym("bswap64"), vec![sym("shl"), vec![sym("+"), 64, sym("mlen")], 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("shani"), 0],
                            vec![
                                sym("call-void"),
                                "rt_sha256_blocks_shani",
                                sym("scratch"),
                                vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 96],
                                1
                            ],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sha256_blocks_scalar",
                                sym("scratch"),
                                vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 96],
                                1
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("store"),
            sym("i32"),
            sym("scratch"),
            224,
            vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 0]]
        ],
        vec![
            sym("store"),
            sym("i32"),
            sym("scratch"),
            228,
            vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 4]]
        ],
        vec![
            sym("store"),
            sym("i32"),
            sym("scratch"),
            232,
            vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 8]]
        ],
        vec![
            sym("store"),
            sym("i32"),
            sym("scratch"),
            236,
            vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 12]]
        ],
        vec![
            sym("store"),
            sym("i32"),
            sym("scratch"),
            240,
            vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 16]]
        ],
        vec![
            sym("store"),
            sym("i32"),
            sym("scratch"),
            244,
            vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 20]]
        ],
        vec![
            sym("store"),
            sym("i32"),
            sym("scratch"),
            248,
            vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 24]]
        ],
        vec![
            sym("store"),
            sym("i32"),
            sym("scratch"),
            252,
            vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 28]]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("hcp"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_hmac_consts"]]]
                ],
                vec![
                    sym("h0p"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sha_h0"]]]
                ]
            ],
            vec![
                sym("vstore"),
                vec![sym("vec"), sym("i8"), 16],
                sym("scratch"),
                256,
                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hcp"), 32]
            ],
            vec![
                sym("vstore"),
                vec![sym("vec"), sym("i8"), 16],
                sym("scratch"),
                272,
                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hcp"), 48]
            ],
            vec![
                sym("vstore"),
                vec![sym("vec"), sym("i8"), 16],
                sym("scratch"),
                0,
                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("h0p"), 0]
            ],
            vec![
                sym("vstore"),
                vec![sym("vec"), sym("i8"), 16],
                sym("scratch"),
                16,
                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("h0p"), 16]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("shani"), 0],
            vec![
                sym("call-void"),
                "rt_sha256_blocks_shani",
                sym("scratch"),
                vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 160],
                2
            ],
            vec![
                sym("call-void"),
                "rt_w1d_sha256_blocks_scalar",
                sym("scratch"),
                vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 160],
                2
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("outp")]]],
            vec![
                sym("store"),
                sym("i32"),
                sym("op"),
                0,
                vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 0]]
            ],
            vec![
                sym("store"),
                sym("i32"),
                sym("op"),
                4,
                vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 4]]
            ],
            vec![
                sym("store"),
                sym("i32"),
                sym("op"),
                8,
                vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 8]]
            ],
            vec![
                sym("store"),
                sym("i32"),
                sym("op"),
                12,
                vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 12]]
            ],
            vec![
                sym("store"),
                sym("i32"),
                sym("op"),
                16,
                vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 16]]
            ],
            vec![
                sym("store"),
                sym("i32"),
                sym("op"),
                20,
                vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 20]]
            ],
            vec![
                sym("store"),
                sym("i32"),
                sym("op"),
                24,
                vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 24]]
            ],
            vec![
                sym("store"),
                sym("i32"),
                sym("op"),
                28,
                vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 28]]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![sym("base"), sym("i64"), vec![sym("ptr->i64"), sym("scratch")]],
                vec![sym("wi"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("wi"), 288],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("wi")]],
                    0,
                    0
                ],
                vec![sym("set!"), sym("wi"), vec![sym("+"), sym("wi"), 8]]
            ]
        ],
        vec![sym("fence")]
    ]
}

/// Rebuilds the oversized `rt_hmac_sha256_raw` routine form from inline quoted heads and same-shard
/// pieces so no helper exceeds the function size cap; the result is `equal` to the original.
// local
fn xa_air_rt_w1d_hmac_sha256_raw_form() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            vec![
                sym("routine"),
                "rt_hmac_sha256_raw",
                vec![
                    vec![sym("kp"), sym("i64")],
                    vec![sym("klen"), sym("i64")],
                    vec![sym("mp"), sym("i64")],
                    vec![sym("mlen"), sym("i64")],
                    vec![sym("outp"), sym("i64")]
                ],
                sym("->"),
                None,
                vec![sym("attrs"), sym("noguard")]
            ],
            vec![xa_air_rt_w1d_concat(vec![xa_air_rt_w1d_hmac_sha256_raw_piece_1(), xa_air_rt_w1d_hmac_sha256_raw_piece_2()])]
        ]
    )
}

/// Part 3 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
/// `rt_b_hmac_sha256`, verbatim in template order.
// local
fn xa_air_rt_w1d_crypto_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_hmac_sha256",
            vec![vec![sym("key"), sym("val")], vec![sym("msg"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("key")]],
                    vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("msg")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wk"), 7], 2],
                        vec![sym("!="), vec![sym("and"), sym("wm"), 7], 2]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("klen0"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wk"), 2]], 8]
                            ],
                            vec![
                                sym("mlen0"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wm"), 2]], 8]
                            ],
                            vec![sym("kcost"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("klen0"), 64], sym("klen0"), 0]]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![sym("+"), 2, vec![sym("shr"), vec![sym("+"), sym("kcost"), sym("mlen0")], 6]]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("lim"), sym("i64"), vec![sym("hl-get")]],
                        vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), 56]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                            vec![sym("u>="), sym("nxt"), sym("hp0")],
                            vec![sym("u<="), sym("nxt"), sym("lim")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("hp-set"), sym("nxt")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("hp0")]],
                                    vec![sym("ok"), sym("i64"), vec![sym("-"), sym("wk"), 2]],
                                    vec![sym("klen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ok")], 8]],
                                    vec![sym("om"), sym("i64"), vec![sym("-"), sym("wm"), 2]],
                                    vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("om")], 8]]
                                ],
                                vec![sym("store"), sym("i64"), sym("op"), 0, 14352],
                                vec![sym("store"), sym("i64"), sym("op"), 8, 32],
                                vec![sym("store"), sym("i64"), sym("op"), 48, 0],
                                vec![
                                    sym("call-void"),
                                    "rt_hmac_sha256_raw",
                                    vec![sym("+"), sym("ok"), 16],
                                    sym("klen"),
                                    vec![sym("+"), sym("om"), 16],
                                    sym("mlen"),
                                    vec![sym("+"), sym("hp0"), 16]
                                ],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp0"), 2]]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 32]],
                            vec![sym("ok"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2]],
                            vec![sym("klen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ok")], 8]],
                            vec![sym("om"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("msg")], 2]],
                            vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("om")], 8]],
                            vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_hmac_sha256_raw",
                            vec![sym("+"), sym("ok"), 16],
                            sym("klen"),
                            vec![sym("+"), sym("om"), 16],
                            sym("mlen"),
                            vec![sym("+"), sym("oo"), 16]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Returns Wave 1 Data streaming SHA-256 (init, block compression, update, final) and HMAC-SHA256 routines.
pub fn xa_air_rt_w1d_crypto_routines() -> Val {
    cons(
        xa_air_rt_w1d_sha256_block_routine(),
        xa_air_rt_w1d_concat(
            vec![
                xa_air_rt_w1d_crypto_part_01(),
                xa_air_rt_w1d_crypto_part_02(),
                vec![xa_air_rt_w1d_hmac_sha256_raw_form()],
                xa_air_rt_w1d_crypto_part_03()
            ]
        )
    )
}

/// Boxed `vec-make`, `list-to-vec`, and family-polymorphic `vecx` routines: inline nursery bump fills and
/// checked GC-safe paths keeping old-to-young and cross-arena write barriers for boxed vectors.
pub fn xa_air_rt_w1d_vec_make_routines() -> Val {
    xa_append_fast(
        xa_air_rt_w1d_vecx_routines(),
        xa_append_fast(
            xa_air_rt_w1d_list_to_vec_routines(),
            vec![
                vec![
                    sym("routine"),
                    "rt_w1d_vec_make_slow",
                    vec![vec![sym("n"), sym("i64")], vec![sym("init"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), vec![sym("shr"), sym("n"), 6], 1]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), 3]]],
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                            vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("init")]],
                            vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                            vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]]],
                            vec![sym("k"), sym("i64"), sym("n")]
                        ],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 104]],
                        vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("res"),
                                    sym("val"),
                                    vec![
                                        sym("call"),
                                        "rt_w1x_fill64",
                                        sym("dp"),
                                        sym("n"),
                                        sym("wi"),
                                        vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">"), sym("n"), 0],
                                    vec![sym("u<"), vec![sym("-"), vec![sym("and"), sym("wi"), 7], 1], 6],
                                    vec![
                                        sym("or"),
                                        vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                        vec![sym("u>="), vec![sym("-"), sym("p"), sym("ns")], vec![sym("-"), sym("ne"), sym("ns")]]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_rem_slot", vec![sym("+"), sym("p"), 16], sym("wi")]
                            ],
                            vec![sym("ret"), sym("res")]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_b_vec_make",
                    vec![vec![sym("n_v"), sym("val")], vec![sym("init"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let"),
                        vec![vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("n_v")]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("wn"), 7], 0],
                            vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("sar"), sym("wn"), 3]]],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("n"), 33554432],
                                vec![sym("tailcall"), "rt_w1d_err_vsz_val", 33554432]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                    vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0]
                                ],
                                vec![sym("tailcall"), "rt_w1d_vec_make_slow", sym("n"), sym("init")]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), 3]]],
                                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]],
                                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u<"), sym("nxt"), sym("cur")],
                                        vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]],
                                        vec![
                                            sym("u>="),
                                            vec![sym("-"), sym("cur"), sym("ns")],
                                            vec![sym("-"), vec![sym("tc-load"), sym("nursery-end")], sym("ns")]
                                        ]
                                    ],
                                    vec![sym("tailcall"), "rt_w1d_vec_make_slow", sym("n"), sym("init")]
                                ],
                                vec![sym("hp-set"), sym("nxt")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]],
                                        vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]]],
                                        vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("init")]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 104]],
                                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("n"), 24],
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1x_fill64",
                                            sym("dp"),
                                            sym("n"),
                                            sym("wi"),
                                            vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("k"), sym("i64"), sym("n")]],
                                        vec![
                                            sym("while"),
                                            vec![sym(">="), sym("k"), 8],
                                            vec![sym("store"), sym("i64"), sym("dp"), 0, sym("wi")],
                                            vec![sym("store"), sym("i64"), sym("dp"), 8, sym("wi")],
                                            vec![sym("store"), sym("i64"), sym("dp"), 16, sym("wi")],
                                            vec![sym("store"), sym("i64"), sym("dp"), 24, sym("wi")],
                                            vec![sym("store"), sym("i64"), sym("dp"), 32, sym("wi")],
                                            vec![sym("store"), sym("i64"), sym("dp"), 40, sym("wi")],
                                            vec![sym("store"), sym("i64"), sym("dp"), 48, sym("wi")],
                                            vec![sym("store"), sym("i64"), sym("dp"), 56, sym("wi")],
                                            vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 64]],
                                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 8]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("k"), 4],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), sym("dp"), 0, sym("wi")],
                                                vec![sym("store"), sym("i64"), sym("dp"), 8, sym("wi")],
                                                vec![sym("store"), sym("i64"), sym("dp"), 16, sym("wi")],
                                                vec![sym("store"), sym("i64"), sym("dp"), 24, sym("wi")],
                                                vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 32]],
                                                vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 4]]
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym(">"), sym("k"), 0],
                                            vec![sym("store"), sym("i64"), sym("dp"), 0, sym("wi")],
                                            vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 8]],
                                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                                        ]
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        )
    )
}

/// Windows x64 one-row gather-dot loop of rt_w1d_f32_dots (src/xa_air_rt_w1_data_bytes.aln, kept here for that file's
/// size cap): Win64 allocates only xmm0..xmm5, so the x86-64 arm's eight 8-lane accumulators spill and a spilled
/// 256-bit value has no lowering. Each row keeps its own two accumulators (the same 16 canonical lanes, f64 reduction
/// xa-air-rt-w1d-f32-red-x64 and unfused tail), so every result is bit-identical to the x86-64 arm.
pub fn xa_air_rt_w1d_f32_dots_win() -> Val {
    vec![
        sym("windows"),
        vec![
            sym("let"),
            vec![
                vec![
                    sym("has"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                ],
                vec![sym("rb4"), sym("i64"), vec![sym("shl"), sym("rs"), 2]],
                vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("dim"), -16]],
                vec![sym("i"), sym("i64"), 0]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("has"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("cnt")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("r"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("idp"), 0],
                                        vec![sym("+"), sym("start"), sym("i")],
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("storex"),
                                sym("f64"),
                                vec![sym("i64->ptr"), sym("op")],
                                sym("i"),
                                8,
                                0,
                                vec![
                                    sym("call"),
                                    "rt_w1d_f32_dot32_sc",
                                    sym("qp"),
                                    vec![sym("+"), sym("fp"), vec![sym("*"), sym("r"), sym("rb4")]],
                                    sym("dim")
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("cnt")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("r0"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("idp"), 0],
                                vec![sym("+"), sym("start"), sym("i")],
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("pa"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("fp"), vec![sym("*"), sym("r0"), sym("rb4")]]]
                        ],
                        vec![sym("pq"), sym("ptr"), vec![sym("i64->ptr"), sym("qp")]],
                        vec![
                            sym("a0"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![
                            sym("a1"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![sym("k"), sym("i64"), 0],
                        vec![sym("da"), sym("f64"), vec![sym("f"), 0.0]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("lim16")],
                        vec![
                            sym("set!"),
                            sym("a0"),
                            vec![
                                sym("vfma"),
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pq"), 0],
                                sym("a0")
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("a1"),
                            vec![
                                sym("vfma"),
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pq"), 32],
                                sym("a1")
                            ]
                        ],
                        vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 64]],
                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 64]],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("dim")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("set!"),
                                sym("a0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pq"), 0],
                                    sym("a0")
                                ]
                            ],
                            vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 32]],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 32]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                        ]
                    ],
                    xa_air_rt_w1d_f32_red_x64(sym("a0"), sym("a1"), sym("da")),
                    vec![sym("vzeroupper")],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("dim")],
                        vec![
                            sym("set!"),
                            sym("da"),
                            vec![
                                sym("fadd"),
                                sym("da"),
                                vec![
                                    sym("fmul"),
                                    vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pq"), 0]],
                                    vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 4]],
                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 4]],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![sym("storex"), sym("f64"), vec![sym("i64->ptr"), sym("op")], sym("i"), 8, 0, sym("da")],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ],
            vec![sym("ret")]
        ]
    ]
}

/// Argument checks and the stepwise heap walk of f32-beam-search.
// local
fn xa_air_rt_w1d_beam_search_a() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_beam_search_chk",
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
            vec![sym("i64")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_beam_chk", sym("s"), sym("b_v")], 0],
                vec![sym("ret"), -1]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wq"), sym("i64"), vec![sym("val->i64"), sym("q")]],
                    vec![sym("wf"), sym("i64"), vec![sym("val->i64"), sym("fl")]],
                    vec![sym("wg"), sym("i64"), vec![sym("val->i64"), sym("g")]],
                    vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("skip")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wq"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wq")], -5], 248],
                            88
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f32v", sym("wq")], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wf"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wf")], -5], 248],
                            88
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f32v", sym("wf")], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wg"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wg")], -5], 248],
                            184
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_i32v", sym("wg")], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wk"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wk")], -5], 248],
                            248
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_u8v", sym("wk")], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("rs_v")],
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("gb_v")],
                                    vec![sym("or"), vec![sym("val->i64"), sym("gs_v")], vec![sym("val->i64"), sym("sl_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("b"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("b_v")], 3]],
                        vec![sym("rs"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3]],
                        vec![sym("gb"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("gb_v")], 3]],
                        vec![sym("gs"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("gs_v")], 3]],
                        vec![sym("sl"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("sl_v")], 3]],
                        vec![
                            sym("ns"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("s")]], 3]
                        ],
                        vec![sym("nf"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wf")], 3]],
                        vec![sym("ng"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wg")], 3]],
                        vec![sym("nk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wk")], 3]],
                        vec![
                            sym("sp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("s")], 11]]
                        ],
                        vec![
                            sym("bend"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), sym("b"), 4],
                                vec![
                                    sym("shl"),
                                    vec![
                                        sym("+"),
                                        vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 0]],
                                        vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 16]]
                                    ],
                                    1
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("b"), 1],
                            vec![sym("<"), sym("rs"), 1],
                            vec![sym(">"), sym("rs"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wq")], 3]],
                            vec![sym(">"), sym("rs"), sym("nf")],
                            vec![sym("<"), sym("gb"), 0],
                            vec![sym(">"), sym("gb"), sym("ng")],
                            vec![sym("<"), sym("gs"), 1],
                            vec![sym(">"), sym("gs"), sym("ng")],
                            vec![sym("<="), sym("sl"), sym("bend")],
                            vec![sym(">"), sym("sl"), sym("ns")]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), -1]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("nrow"), sym("i64"), vec![sym("udiv"), sym("nf"), sym("rs")]],
                            vec![sym("xs"), sym("i64"), vec![sym("shl"), vec![sym("-"), sym("ns"), sym("sl")], 1]],
                            vec![
                                sym("x1"),
                                sym("i64"),
                                vec![sym("select"), vec![sym("<"), sym("xs"), sym("nrow")], sym("xs"), sym("nrow")]
                            ]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("select"),
                                vec![sym("and"), vec![sym(">"), sym("nk"), 0], vec![sym("<"), sym("nk"), sym("x1")]],
                                sym("nk"),
                                sym("x1")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_beam_search_run",
            vec![
                vec![sym("ws"), sym("i64")],
                vec![sym("b"), sym("i64")],
                vec![sym("wq"), sym("i64")],
                vec![sym("wf"), sym("i64")],
                vec![sym("rs"), sym("i64")],
                vec![sym("wg"), sym("i64")],
                vec![sym("gb"), sym("i64")],
                vec![sym("gs"), sym("i64")],
                vec![sym("wk"), sym("i64")],
                vec![sym("sl"), sym("i64")],
                vec![sym("xmax"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sa"), sym("i64"), vec![sym("+"), sym("ws"), 11]],
                    vec![sym("ga"), sym("i64"), vec![sym("+"), sym("wg"), 11]],
                    vec![sym("ng"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wg")], 3]],
                    vec![
                        sym("umax"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("ng"), sym("gb")],
                            vec![sym("udiv"), vec![sym("-"), vec![sym("-"), sym("ng"), sym("gb")], 1], sym("gs")],
                            -1
                        ]
                    ],
                    vec![
                        sym("k"),
                        sym("i64"),
                        vec![
                            sym("f64->i64"),
                            vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("sa")], sym("b"), 8, 0]
                        ]
                    ],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                    vec![sym("go"), sym("i64"), 1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wk")], 3], 0],
                        vec![
                            sym("=="),
                            vec![
                                sym("f64->i64"),
                                vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("sa")], sym("b"), 8, 8]
                            ],
                            0
                        ],
                        vec![sym(">="), sym("k"), 1],
                        vec![
                            sym(">="),
                            vec![
                                sym("f64->i64"),
                                vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("sa")], sym("b"), 8, 16]
                            ],
                            sym("k")
                        ],
                        vec![sym("<"), sym("k"), 2147483648]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_beam_pool_run",
                        sym("ws"),
                        sym("b"),
                        sym("wq"),
                        sym("wf"),
                        sym("rs"),
                        sym("wg"),
                        sym("gb"),
                        sym("gs"),
                        sym("umax"),
                        sym("sl"),
                        sym("xmax")
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("go"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("uf"),
                                sym("f64"),
                                vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("sa")], vec![sym("-"), sym("b"), 1], 8, 0]
                            ],
                            vec![sym("u"), sym("i64"), vec![sym("f64->i64"), sym("uf")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("f<"), sym("uf"), vec![sym("f"), 0.0]],
                            vec![sym("set!"), sym("go"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("!="),
                                            vec![sym("f64->bits"), vec![sym("i64->f64"), sym("u")]],
                                            vec![sym("f64->bits"), sym("uf")]
                                        ],
                                        vec![sym(">"), sym("u"), sym("umax")]
                                    ],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("base"), sym("i64"), vec![sym("+"), sym("gb"), vec![sym("*"), sym("u"), sym("gs")]]],
                                        vec![
                                            sym("cnt"),
                                            sym("i64"),
                                            vec![
                                                sym("sext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("ga")], sym("base"), 4, 0]
                                            ]
                                        ],
                                        vec![sym("i"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("<"), sym("cnt"), 0],
                                            vec![sym(">"), sym("cnt"), 512],
                                            vec![sym(">"), vec![sym("+"), vec![sym("+"), sym("base"), 1], sym("cnt")], sym("ng")]
                                        ],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("i"), sym("cnt")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("x"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("sext"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("loadx"),
                                                            sym("i32"),
                                                            vec![sym("i64->ptr"), sym("ga")],
                                                            vec![sym("+"), vec![sym("+"), sym("base"), 1], sym("i")],
                                                            4,
                                                            0
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym("<"), sym("x"), 0], vec![sym(">="), sym("x"), sym("xmax")]],
                                                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sb"), 2],
                                        vec![
                                            sym("call-void"),
                                            "rt_w1d_sb_charge",
                                            vec![sym("+"), 1, vec![sym("*"), sym("cnt"), vec![sym("+"), sym("rs"), 1]]]
                                        ]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_beam_step_run",
                                        sym("ws"),
                                        sym("b"),
                                        sym("wq"),
                                        sym("wf"),
                                        sym("rs"),
                                        sym("wg"),
                                        vec![sym("+"), sym("base"), 1],
                                        sym("cnt"),
                                        sym("wk"),
                                        sym("sl")
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), 1]
            ]
        ]
    ]
}

/// The pool walk of f32-beam-search and its builtin forms.
// local
fn xa_air_rt_w1d_beam_search_b() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_pool_stamp",
            vec![
                vec![sym("vp"), sym("i64")],
                vec![sym("cnt"), sym("i64")],
                vec![sym("st"), sym("i64")],
                vec![sym("g32"), sym("i64")],
                vec![sym("idp"), sym("i64")],
                vec![sym("xmax"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("v"), sym("ptr"), vec![sym("i64->ptr"), sym("vp")]],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("st")]],
                    vec![sym("ip"), sym("ptr"), vec![sym("i64->ptr"), sym("idp")]],
                    vec![sym("w"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("cnt")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("x"),
                                sym("i64"),
                                vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("v"), sym("i"), 4, 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("x"), 0], vec![sym(">="), sym("x"), sym("xmax")]],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("nw"),
                                    sym("i64"),
                                    vec![
                                        sym("select"),
                                        vec![
                                            sym("!="),
                                            vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("sp"), sym("x"), 4, 0]],
                                            sym("g32")
                                        ],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("storex"),
                                sym("i32"),
                                sym("sp"),
                                sym("x"),
                                4,
                                0,
                                vec![sym("trunc"), sym("i32"), sym("g32")]
                            ],
                            vec![sym("storex"), sym("i32"), sym("ip"), sym("w"), 4, 0, vec![sym("trunc"), sym("i32"), sym("x")]],
                            vec![sym("set!"), sym("w"), vec![sym("+"), sym("w"), sym("nw")]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("w")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_pool_merge",
            vec![
                vec![sym("h"), sym("i64")],
                vec![sym("k"), sym("i64")],
                vec![sym("rn"), sym("i64")],
                vec![sym("cur"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("idp"), sym("i64")],
                vec![sym("w"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("hp"), sym("ptr"), vec![sym("i64->ptr"), sym("h")]],
                    vec![sym("n"), sym("i64"), sym("rn")],
                    vec![sym("c"), sym("i64"), sym("cur")],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("w")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("key"),
                                sym("f64"),
                                vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("bp")], sym("i"), 8, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("n"), sym("k")],
                                vec![
                                    sym("f<"),
                                    sym("key"),
                                    vec![sym("loadx"), sym("f64"), sym("hp"), vec![sym("-"), sym("n"), 1], 16, 0]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("j"),
                                        sym("i64"),
                                        vec![sym("select"), vec![sym("<"), sym("n"), sym("k")], sym("n"), vec![sym("-"), sym("n"), 1]]
                                    ],
                                    vec![
                                        sym("q"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("h"), vec![sym("shl"), sym("j"), 4]]]
                                    ],
                                    vec![sym("go"), sym("i64"), 1]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("and"), vec![sym("!="), sym("go"), 0], vec![sym(">"), sym("j"), 0]],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("pk"), sym("f64"), vec![sym("load"), sym("f64"), sym("q"), -16]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("f>"), sym("pk"), sym("key")],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("f64"), sym("q"), 0, sym("pk")],
                                                vec![sym("store"), sym("i64"), sym("q"), 8, vec![sym("load"), sym("i64"), sym("q"), -8]],
                                                vec![sym("set!"), sym("q"), vec![sym("ptr+"), sym("q"), -16]],
                                                vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), 1]]
                                            ],
                                            vec![sym("set!"), sym("go"), 0]
                                        ]
                                    ]
                                ],
                                vec![sym("store"), sym("f64"), sym("q"), 0, sym("key")],
                                vec![
                                    sym("store"),
                                    sym("f64"),
                                    sym("q"),
                                    8,
                                    vec![
                                        sym("i64->f64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("n"), sym("k")],
                                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                                ],
                                vec![sym("if"), vec![sym("<"), sym("j"), sym("c")], vec![sym("set!"), sym("c"), sym("j")]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), vec![sym("or"), vec![sym("shl"), sym("n"), 32], sym("c")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_beam_pool_run",
            vec![
                vec![sym("ws"), sym("i64")],
                vec![sym("b"), sym("i64")],
                vec![sym("wq"), sym("i64")],
                vec![sym("wf"), sym("i64")],
                vec![sym("rs"), sym("i64")],
                vec![sym("wg"), sym("i64")],
                vec![sym("gb"), sym("i64")],
                vec![sym("gs"), sym("i64")],
                vec![sym("umax"), sym("i64")],
                vec![sym("sl"), sym("i64")],
                vec![sym("xmax"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]],
                    vec![sym("ids"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 2048]]],
                    vec![sym("sa"), sym("i64"), vec![sym("+"), sym("ws"), 11]],
                    vec![sym("ga"), sym("i64"), vec![sym("+"), sym("wg"), 11]],
                    vec![sym("st"), sym("i64"), vec![sym("+"), sym("sa"), vec![sym("shl"), sym("sl"), 3]]],
                    vec![
                        sym("g32"),
                        sym("i64"),
                        vec![
                            sym("sext"),
                            sym("i64"),
                            vec![
                                sym("trunc"),
                                sym("i32"),
                                vec![
                                    sym("f64->i64"),
                                    vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("sa")], vec![sym("-"), sym("sl"), 1], 8, 0]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("k"),
                        sym("i64"),
                        vec![
                            sym("f64->i64"),
                            vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("sa")], sym("b"), 8, 0]
                        ]
                    ],
                    vec![
                        sym("ra"),
                        sym("i64"),
                        vec![sym("+"), sym("sa"), vec![sym("shl"), vec![sym("+"), sym("b"), 4], 3]]
                    ],
                    vec![sym("ng"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wg")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                    vec![sym("rn"), sym("i64"), 0],
                    vec![sym("cur"), sym("i64"), 0],
                    vec![sym("j"), sym("i64"), 0],
                    vec![
                        sym("uf"),
                        sym("f64"),
                        vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("sa")], vec![sym("-"), sym("b"), 1], 8, 0]
                    ],
                    vec![sym("go"), sym("i64"), 1]
                ],
                vec![sym("call-void"), "rt_w1d_beam_sort_run", sym("ws"), sym("b"), sym("k")],
                vec![
                    sym("set!"),
                    sym("rn"),
                    vec![
                        sym("f64->i64"),
                        vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("sa")], sym("b"), 8, 24]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("rn"), 0], vec![sym(">"), sym("rn"), sym("k")]],
                    vec![sym("set!"), sym("rn"), sym("k")]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), sym("rn")],
                    vec![
                        sym("storex"),
                        sym("f64"),
                        vec![sym("i64->ptr"), sym("ra")],
                        sym("j"),
                        16,
                        8,
                        vec![
                            sym("fsub"),
                            vec![sym("f"), -1.0],
                            vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("ra")], sym("j"), 16, 8]
                        ]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![sym("set!"), sym("cur"), sym("rn")],
                vec![sym("if"), vec![sym("f<"), sym("uf"), vec![sym("f"), 0.0]], vec![sym("set!"), sym("go"), 0]],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("go"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("u"), sym("i64"), vec![sym("f64->i64"), sym("uf")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("!="),
                                    vec![sym("f64->bits"), vec![sym("i64->f64"), sym("u")]],
                                    vec![sym("f64->bits"), sym("uf")]
                                ],
                                vec![sym(">"), sym("u"), sym("umax")]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("base"), sym("i64"), vec![sym("+"), sym("gb"), vec![sym("*"), sym("u"), sym("gs")]]],
                                vec![
                                    sym("cnt"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("ga")], sym("base"), 4, 0]
                                    ]
                                ],
                                vec![sym("w"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("cnt"), 0],
                                    vec![sym(">"), sym("cnt"), 512],
                                    vec![sym(">"), vec![sym("+"), vec![sym("+"), sym("base"), 1], sym("cnt")], sym("ng")]
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sb"), 2],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_sb_charge",
                                    vec![sym("+"), 1, vec![sym("*"), sym("cnt"), vec![sym("+"), sym("rs"), 1]]]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("w"),
                                vec![
                                    sym("call"),
                                    "rt_w1d_pool_stamp",
                                    vec![sym("+"), sym("ga"), vec![sym("shl"), vec![sym("+"), sym("base"), 1], 2]],
                                    sym("cnt"),
                                    sym("st"),
                                    sym("g32"),
                                    sym("ids"),
                                    sym("xmax")
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("w"), 0],
                                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("w"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("r"), sym("i64"), 0]],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_f32_dots",
                                        vec![sym("+"), sym("wq"), 11],
                                        vec![sym("+"), sym("wf"), 11],
                                        sym("rs"),
                                        sym("rs"),
                                        sym("ids"),
                                        0,
                                        sym("w"),
                                        sym("buf")
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("r"),
                                        vec![
                                            sym("call"),
                                            "rt_w1d_pool_merge",
                                            sym("ra"),
                                            sym("k"),
                                            sym("rn"),
                                            sym("cur"),
                                            sym("buf"),
                                            sym("ids"),
                                            sym("w")
                                        ]
                                    ],
                                    vec![sym("set!"), sym("rn"), vec![sym("shr"), sym("r"), 32]],
                                    vec![sym("set!"), sym("cur"), vec![sym("and"), sym("r"), 4294967295]]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![
                                    sym("and"),
                                    vec![sym("<"), sym("cur"), sym("rn")],
                                    vec![
                                        sym("f<"),
                                        vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("ra")], sym("cur"), 16, 8],
                                        vec![sym("f"), 0.0]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("cur"), sym("rn")],
                                vec![sym("set!"), sym("go"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("set!"),
                                        sym("uf"),
                                        vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("ra")], sym("cur"), 16, 8]
                                    ],
                                    vec![
                                        sym("storex"),
                                        sym("f64"),
                                        vec![sym("i64->ptr"), sym("ra")],
                                        sym("cur"),
                                        16,
                                        8,
                                        vec![sym("fsub"), vec![sym("f"), -1.0], sym("uf")]
                                    ],
                                    vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("j"), 0],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), sym("rn")],
                    vec![
                        sym("storex"),
                        sym("f64"),
                        vec![sym("i64->ptr"), sym("ra")],
                        sym("j"),
                        16,
                        8,
                        vec![
                            sym("fsub"),
                            vec![sym("f"), -1.0],
                            vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("ra")], sym("j"), 16, 8]
                        ]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![sym("call-void"), "rt_w1d_pairs_reverse", sym("ra"), sym("rn")],
                vec![
                    sym("storex"),
                    sym("f64"),
                    vec![sym("i64->ptr"), sym("sa")],
                    sym("b"),
                    8,
                    8,
                    vec![sym("f"), 0.0]
                ],
                vec![
                    sym("storex"),
                    sym("f64"),
                    vec![sym("i64->ptr"), sym("sa")],
                    sym("b"),
                    8,
                    24,
                    vec![sym("i64->f64"), sym("rn")]
                ],
                vec![
                    sym("storex"),
                    sym("f64"),
                    vec![sym("i64->ptr"), sym("sa")],
                    vec![sym("-"), sym("b"), 1],
                    8,
                    0,
                    vec![sym("f"), -1.0]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        sym("__beam_b__"),
        sym("__beam_fbip__")
    ]
}

/// Builds the copying and in-place FBIP entry routines for `f32-beam-search`.
// local
fn xa_air_rt_w1d_beam_entries() -> Val {
    let params = vec![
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
    ];
    let run_call = vec![
        sym("call"),
        "rt_w1d_beam_search_run",
        vec![sym("val->i64"), sym("__target__")],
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
    ];
    cons(
        xa_air_rt_pal_ffi_sub(
            vec![
                sym("routine"),
                "rt_b_f32_beam_search",
                sym("__params__"),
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
                        vec![vec![sym("c"), sym("val"), vec![sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                        vec![sym("if"), vec![sym("=="), sym("__run__"), 0], vec![sym("ret"), vec![None]]],
                        vec![sym("ret"), sym("c")]
                    ]
                ]
            ],
            vec![
                cons(sym("__params__"), params),
                cons(sym("__run__"), xa_air_rt_pal_ffi_sub(run_call, vec![cons(sym("__target__"), sym("c"))]))
            ]
        ),
        xa_air_rt_pal_ffi_sub(
            vec![
                sym("routine"),
                "rt_fbip_f32_beam_search",
                sym("__params__"),
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                    vec![
                        sym("tailcall"),
                        "rt_b_f32_beam_search",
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
                ],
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
                    vec![sym("if"), vec![sym("=="), sym("__run__"), 0], vec![sym("ret"), vec![None]]],
                    vec![sym("ret"), sym("s")]
                ]
            ],
            vec![
                cons(sym("__params__"), params),
                cons(sym("__run__"), xa_air_rt_pal_ffi_sub(run_call, vec![cons(sym("__target__"), sym("s"))]))
            ]
        )
    )
}

/// Returns the f32-beam-search routines (argument checks, heap and pool walks, builtin forms).
pub fn xa_air_rt_w1d_beam_search_routines() -> Val {
    let ents = xa_air_rt_w1d_beam_entries();
    xa_air_rt_w1d_concat(
        vec![
            xa_air_rt_w1d_beam_search_a(),
            xa_air_rt_pal_ffi_sub(
                xa_air_rt_w1d_beam_search_b(),
                vec![cons(sym("__beam_b__"), head(ents)), cons(sym("__beam_fbip__"), tail(ents))]
            )
        ]
    )
}

/// Argument checks and kernels of the code row scans.
// local
fn xa_air_rt_w1d_code_scan_a() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_code_rows_chk",
            vec![
                vec![sym("c"), sym("val")],
                vec![sym("w_v"), sym("val")],
                vec![sym("st_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("out"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("c")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("out")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wc"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wc")], -5], 248],
                            248
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_u8v", sym("wc")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wo"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wo")], -5], 248],
                            56
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f64v", sym("wo")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("w_v")],
                                vec![sym("or"), vec![sym("val->i64"), sym("st_v")], vec![sym("val->i64"), sym("cnt_v")]]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("w"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("w_v")], 3]],
                        vec![sym("st"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("st_v")], 3]],
                        vec![sym("cnt"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3]],
                        vec![sym("nc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wc")], 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("w"), 0],
                            vec![sym("<"), sym("st"), 0],
                            vec![sym("<"), sym("cnt"), 0],
                            vec![sym(">"), sym("cnt"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wo")], 3]],
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("w"), 0],
                                vec![
                                    sym("or"),
                                    vec![sym(">"), sym("st"), sym("nc")],
                                    vec![sym(">"), vec![sym("+"), sym("st"), sym("cnt")], vec![sym("udiv"), sym("nc"), sym("w")]]
                                ]
                            ]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![
                                sym("+"),
                                1,
                                vec![sym("+"), sym("cnt"), vec![sym("shr"), vec![sym("*"), sym("cnt"), sym("w")], 3]]
                            ]
                        ]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ham_chk",
            vec![
                vec![sym("q"), sym("val")],
                vec![sym("c"), sym("val")],
                vec![sym("nb_v"), sym("val")],
                vec![sym("st_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("out"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![vec![sym("wq"), sym("i64"), vec![sym("val->i64"), sym("q")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wq"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wq")], -5], 248],
                            248
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_u8v", sym("wq")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("call"),
                            "rt_w1d_code_rows_chk",
                            sym("c"),
                            sym("nb_v"),
                            sym("st_v"),
                            sym("cnt_v"),
                            sym("out")
                        ],
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym(">"),
                        vec![sym("sar"), vec![sym("val->i64"), sym("nb_v")], 3],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wq")], 3]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_adc_chk",
            vec![
                vec![sym("c"), sym("val")],
                vec![sym("m_v"), sym("val")],
                vec![sym("lut"), sym("val")],
                vec![sym("st_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("out"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![vec![sym("wl"), sym("i64"), vec![sym("val->i64"), sym("lut")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wl"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wl")], -5], 248],
                            56
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f64v", sym("wl")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("call"),
                            "rt_w1d_code_rows_chk",
                            sym("c"),
                            sym("m_v"),
                            sym("st_v"),
                            sym("cnt_v"),
                            sym("out")
                        ],
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym(">"),
                        vec![sym("sar"), vec![sym("val->i64"), sym("m_v")], 3],
                        vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wl")], 3], 8]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ham_run",
            vec![
                vec![sym("qp"), sym("i64")],
                vec![sym("cp"), sym("i64")],
                vec![sym("nb"), sym("i64")],
                vec![sym("st"), sym("i64")],
                vec![sym("cnt"), sym("i64")],
                vec![sym("op"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("o"), sym("ptr"), vec![sym("i64->ptr"), sym("op")]],
                    vec![sym("lim"), sym("i64"), vec![sym("and"), sym("nb"), -8]],
                    vec![sym("rp"), sym("i64"), vec![sym("+"), sym("cp"), vec![sym("*"), sym("st"), sym("nb")]]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("cnt")],
                    vec![
                        sym("let"),
                        vec![vec![sym("j"), sym("i64"), 0], vec![sym("d"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), sym("lim")],
                            vec![
                                sym("set!"),
                                sym("d"),
                                vec![
                                    sym("+"),
                                    sym("d"),
                                    vec![
                                        sym("popcnt"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("qp"), sym("j")]], 0],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("rp"), sym("j")]], 0]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), sym("nb")],
                            vec![
                                sym("set!"),
                                sym("d"),
                                vec![
                                    sym("+"),
                                    sym("d"),
                                    vec![
                                        sym("popcnt"),
                                        vec![
                                            sym("xor"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("qp"), sym("j")]], 0]
                                            ],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("rp"), sym("j")]], 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ],
                        vec![sym("storex"), sym("f64"), sym("o"), sym("i"), 8, 0, vec![sym("i64->f64"), sym("d")]]
                    ],
                    vec![sym("set!"), sym("rp"), vec![sym("+"), sym("rp"), sym("nb")]],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_adc_run",
            vec![
                vec![sym("cp"), sym("i64")],
                vec![sym("m"), sym("i64")],
                vec![sym("lp"), sym("i64")],
                vec![sym("st"), sym("i64")],
                vec![sym("cnt"), sym("i64")],
                vec![sym("op"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("o"), sym("ptr"), vec![sym("i64->ptr"), sym("op")]],
                    vec![sym("l"), sym("ptr"), vec![sym("i64->ptr"), sym("lp")]],
                    vec![sym("rp"), sym("i64"), vec![sym("+"), sym("cp"), vec![sym("*"), sym("st"), sym("m")]]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("cnt")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("r"), sym("ptr"), vec![sym("i64->ptr"), sym("rp")]],
                            vec![sym("j"), sym("i64"), 0],
                            vec![sym("s0"), sym("f64"), vec![sym("f"), 0.0]],
                            vec![sym("s1"), sym("f64"), vec![sym("f"), 0.0]],
                            vec![sym("s2"), sym("f64"), vec![sym("f"), 0.0]],
                            vec![sym("s3"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("j"), 4], sym("m")],
                            vec![
                                sym("set!"),
                                sym("s0"),
                                vec![
                                    sym("fadd"),
                                    sym("s0"),
                                    vec![
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        vec![
                                            sym("+"),
                                            vec![sym("shl"), sym("j"), 8],
                                            vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), sym("r"), sym("j"), 1, 0]]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("s1"),
                                vec![
                                    sym("fadd"),
                                    sym("s1"),
                                    vec![
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        vec![
                                            sym("+"),
                                            vec![sym("shl"), vec![sym("+"), sym("j"), 1], 8],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), sym("r"), vec![sym("+"), sym("j"), 1], 1, 0]
                                            ]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("s2"),
                                vec![
                                    sym("fadd"),
                                    sym("s2"),
                                    vec![
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        vec![
                                            sym("+"),
                                            vec![sym("shl"), vec![sym("+"), sym("j"), 2], 8],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), sym("r"), vec![sym("+"), sym("j"), 2], 1, 0]
                                            ]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("s3"),
                                vec![
                                    sym("fadd"),
                                    sym("s3"),
                                    vec![
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        vec![
                                            sym("+"),
                                            vec![sym("shl"), vec![sym("+"), sym("j"), 3], 8],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), sym("r"), vec![sym("+"), sym("j"), 3], 1, 0]
                                            ]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 4]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("j"), sym("m")],
                            vec![
                                sym("set!"),
                                sym("s0"),
                                vec![
                                    sym("fadd"),
                                    sym("s0"),
                                    vec![
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        vec![
                                            sym("+"),
                                            vec![sym("shl"), sym("j"), 8],
                                            vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), sym("r"), sym("j"), 1, 0]]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("+"), sym("j"), 1], sym("m")],
                            vec![
                                sym("set!"),
                                sym("s1"),
                                vec![
                                    sym("fadd"),
                                    sym("s1"),
                                    vec![
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        vec![
                                            sym("+"),
                                            vec![sym("shl"), vec![sym("+"), sym("j"), 1], 8],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), sym("r"), vec![sym("+"), sym("j"), 1], 1, 0]
                                            ]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("+"), sym("j"), 2], sym("m")],
                            vec![
                                sym("set!"),
                                sym("s2"),
                                vec![
                                    sym("fadd"),
                                    sym("s2"),
                                    vec![
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        vec![
                                            sym("+"),
                                            vec![sym("shl"), vec![sym("+"), sym("j"), 2], 8],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), sym("r"), vec![sym("+"), sym("j"), 2], 1, 0]
                                            ]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("storex"),
                            sym("f64"),
                            sym("o"),
                            sym("i"),
                            8,
                            0,
                            vec![sym("fadd"), vec![sym("fadd"), sym("s0"), sym("s1")], vec![sym("fadd"), sym("s2"), sym("s3")]]
                        ]
                    ],
                    vec![sym("set!"), sym("rp"), vec![sym("+"), sym("rp"), sym("m")]],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Public code row scan builtins: copying (rt_b_*) and in-place FBIP (rt_fbip_*, unique out) forms.
// local
fn xa_air_rt_w1d_code_scan_b() -> Val {
    xa_air_rt_w1d_concat(
        xa_air_rt_sub_rows(
            vec![
                vec![
                    sym("routine"),
                    sym("__bnm__"),
                    vec![
                        vec![sym("__a1__"), sym("val")],
                        vec![sym("__a2__"), sym("val")],
                        vec![sym("__a3__"), sym("val")],
                        vec![sym("st_v"), sym("val")],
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
                                sym("__chk__"),
                                sym("__a1__"),
                                sym("__a2__"),
                                sym("__a3__"),
                                sym("st_v"),
                                sym("cnt_v"),
                                sym("out")
                            ],
                            0
                        ],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("o"), sym("val"), vec![sym("call"), "rt_w1d_f64v_copy", sym("out")]]],
                        vec![
                            sym("call-void"),
                            sym("__run__"),
                            sym("__r1__"),
                            sym("__r2__"),
                            sym("__r3__"),
                            vec![sym("sar"), vec![sym("val->i64"), sym("st_v")], 3],
                            vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                            vec![sym("+"), vec![sym("val->i64"), sym("o")], 11]
                        ],
                        vec![sym("ret"), sym("o")]
                    ]
                ],
                vec![
                    sym("routine"),
                    sym("__fnm__"),
                    vec![
                        vec![sym("__a1__"), sym("val")],
                        vec![sym("__a2__"), sym("val")],
                        vec![sym("__a3__"), sym("val")],
                        vec![sym("st_v"), sym("val")],
                        vec![sym("cnt_v"), sym("val")],
                        vec![sym("out"), sym("val")]
                    ],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("if"),
                        sym("__guard__"),
                        vec![
                            sym("tailcall"),
                            sym("__bnm__"),
                            sym("__a1__"),
                            sym("__a2__"),
                            sym("__a3__"),
                            sym("st_v"),
                            sym("cnt_v"),
                            sym("out")
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                sym("__chk__"),
                                sym("__a1__"),
                                sym("__a2__"),
                                sym("__a3__"),
                                sym("st_v"),
                                sym("cnt_v"),
                                sym("out")
                            ],
                            0
                        ],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("call-void"),
                        sym("__run__"),
                        sym("__r1__"),
                        sym("__r2__"),
                        sym("__r3__"),
                        vec![sym("sar"), vec![sym("val->i64"), sym("st_v")], 3],
                        vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                        vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ],
            vec![
                sym("__bnm__"),
                sym("__fnm__"),
                sym("__a1__"),
                sym("__a2__"),
                sym("__a3__"),
                sym("__chk__"),
                sym("__run__"),
                sym("__r1__"),
                sym("__r2__"),
                sym("__r3__"),
                sym("__guard__")
            ],
            vec![
                vec![
                    sym("routine"),
                    "rt_b_u8_vec_hamming_rows",
                    "rt_fbip_u8_vec_hamming_rows",
                    sym("q"),
                    sym("c"),
                    sym("nb_v"),
                    "rt_w1d_ham_chk",
                    "rt_w1d_ham_run",
                    vec![sym("+"), vec![sym("val->i64"), sym("q")], 11],
                    vec![sym("+"), vec![sym("val->i64"), sym("c")], 11],
                    vec![sym("sar"), vec![sym("val->i64"), sym("nb_v")], 3],
                    vec![sym("=="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0]
                ],
                vec![
                    sym("routine"),
                    "rt_b_u8_vec_adc_rows",
                    "rt_fbip_u8_vec_adc_rows",
                    sym("c"),
                    sym("m_v"),
                    sym("lut"),
                    "rt_w1d_adc_chk",
                    "rt_w1d_adc_run",
                    vec![sym("+"), vec![sym("val->i64"), sym("c")], 11],
                    vec![sym("sar"), vec![sym("val->i64"), sym("m_v")], 3],
                    vec![sym("+"), vec![sym("val->i64"), sym("lut")], 11],
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("val->i64"), sym("out")], vec![sym("val->i64"), sym("lut")]],
                        vec![sym("=="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0]
                    ]
                ]
            ],
            None
        )
    )
}

/// Returns the compact-code row scan routines (u8-vec-hamming-rows, u8-vec-adc-rows).
pub fn xa_air_rt_w1d_code_scan_routines() -> Val {
    xa_air_rt_w1d_concat(vec![xa_air_rt_w1d_code_scan_a(), xa_air_rt_w1d_code_scan_b()])
}

/// Rectangle geometry, overlap-safe move and row-copy kernels shared by the 2D byte copies.
// local
fn xa_air_rt_w1d_u8_2d_a() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_span2d_ok",
            vec![
                vec![sym("len"), sym("i64")],
                vec![sym("off"), sym("i64")],
                vec![sym("st"), sym("i64")],
                vec![sym("w"), sym("i64")],
                vec![sym("rows"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("rem"), sym("i64"), vec![sym("-"), sym("len"), sym("off")]]],
                vec![sym("if"), vec![sym("u>"), sym("w"), sym("rem")], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("rows"), 1], vec![sym("=="), sym("st"), 0]],
                    vec![sym("ret"), 1]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("u<="),
                            vec![sym("-"), sym("rows"), 1],
                            vec![sym("udiv"), vec![sym("-"), sym("rem"), sym("w")], sym("st")]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_mul_sat62",
            vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("a"), 0], vec![sym("=="), sym("b"), 0]],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("if"),
                vec![sym("u>"), sym("a"), vec![sym("udiv"), 4611686018427387904, sym("b")]],
                vec![sym("ret"), 4611686018427387904]
            ],
            vec![sym("ret"), vec![sym("*"), sym("a"), sym("b")]]
        ],
        vec![
            sym("routine"),
            "rt_w1d_u8_move",
            vec![vec![sym("d"), sym("i64")], vec![sym("s"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("d"), sym("s")], vec![sym("=="), sym("n"), 0]],
                vec![sym("ret")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("u<="), vec![sym("+"), sym("s"), sym("n")], sym("d")],
                    vec![sym("u<="), vec![sym("+"), sym("d"), sym("n")], sym("s")]
                ],
                vec![
                    sym("progn"),
                    vec![sym("memcpy"), vec![sym("i64->ptr"), sym("d")], vec![sym("i64->ptr"), sym("s")], sym("n")],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("u<"), sym("d"), sym("s")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("gap"), sym("i64"), vec![sym("-"), sym("s"), sym("d")]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>="), sym("gap"), 64],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("i"), sym("n")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("k"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("u<"), sym("gap"), vec![sym("-"), sym("n"), sym("i")]],
                                            sym("gap"),
                                            vec![sym("-"), sym("n"), sym("i")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("i")]],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("s"), sym("i")]],
                                    sym("k")
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("k")]]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("while"),
                                vec![sym("u<="), vec![sym("+"), sym("i"), 8], sym("n")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("i")]],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("s"), sym("i")]], 0]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("u<"), sym("i"), sym("n")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("i")]],
                                    0,
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("s"), sym("i")]], 0]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("gap"), sym("i64"), vec![sym("-"), sym("d"), sym("s")]],
                        vec![sym("j"), sym("i64"), sym("n")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>="), sym("gap"), 64],
                        vec![
                            sym("while"),
                            vec![sym("u>"), sym("j"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("k"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym("u<"), sym("gap"), sym("j")], sym("gap"), sym("j")]
                                    ]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), sym("k")]],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("j")]],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("s"), sym("j")]],
                                    sym("k")
                                ]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("while"),
                                vec![sym("u>="), sym("j"), 8],
                                vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), 8]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("j")]],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("s"), sym("j")]], 0]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("u>"), sym("j"), 0],
                                vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), 1]],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("j")]],
                                    0,
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("s"), sym("j")]], 0]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_w1d_blit2d_rows",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("dst"), sym("i64")],
                vec![sym("sp"), sym("i64")],
                vec![sym("sst"), sym("i64")],
                vec![sym("w"), sym("i64")],
                vec![sym("rows"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("dst"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("s1"),
                            sym("i64"),
                            vec![sym("+"), sym("sp"), vec![sym("*"), vec![sym("-"), sym("rows"), 1], sym("sst")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u>="), sym("w"), 32],
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                0
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1f_u8_copy_avx", sym("dp"), sym("s1"), sym("w")]
                    ],
                    vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dp")], vec![sym("i64->ptr"), sym("s1")], sym("w")],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("k"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("u<"), sym("dst"), sym("w")], sym("dst"), sym("w")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u>="), sym("k"), 32],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                            0
                        ]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1f_blit2d_rows_avx",
                        sym("dp"),
                        sym("dst"),
                        sym("sp"),
                        sym("sst"),
                        sym("w"),
                        sym("rows")
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("r"), sym("i64"), sym("rows")],
                        vec![sym("d"), sym("i64"), sym("dp")],
                        vec![sym("s"), sym("i64"), sym("sp")]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("r"), 1],
                        vec![sym("memcpy"), vec![sym("i64->ptr"), sym("d")], vec![sym("i64->ptr"), sym("s")], sym("k")],
                        vec![sym("set!"), sym("d"), vec![sym("+"), sym("d"), sym("dst")]],
                        vec![sym("set!"), sym("s"), vec![sym("+"), sym("s"), sym("sst")]],
                        vec![sym("set!"), sym("r"), vec![sym("-"), sym("r"), 1]]
                    ],
                    vec![sym("memcpy"), vec![sym("i64->ptr"), sym("d")], vec![sym("i64->ptr"), sym("s")], sym("w")]
                ]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_w1d_blit2d_self",
            vec![
                vec![sym("d"), sym("val")],
                vec![sym("doff"), sym("i64")],
                vec![sym("soff"), sym("i64")],
                vec![sym("st"), sym("i64")],
                vec![sym("w"), sym("i64")],
                vec![sym("rows"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u<="), sym("st"), sym("w")],
                vec![
                    sym("call-void"),
                    "rt_w1d_u8_move",
                    vec![sym("+"), vec![sym("val->i64"), sym("d")], vec![sym("+"), 11, sym("doff")]],
                    vec![sym("+"), vec![sym("val->i64"), sym("d")], vec![sym("+"), 11, sym("soff")]],
                    vec![sym("+"), vec![sym("*"), vec![sym("-"), sym("rows"), 1], sym("st")], sym("w")]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("doff"), sym("soff")],
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("rows")],
                            vec![
                                sym("call-void"),
                                "rt_w1d_u8_move",
                                vec![
                                    sym("+"),
                                    vec![sym("val->i64"), sym("d")],
                                    vec![sym("+"), 11, vec![sym("+"), sym("doff"), vec![sym("*"), sym("i"), sym("st")]]]
                                ],
                                vec![
                                    sym("+"),
                                    vec![sym("val->i64"), sym("d")],
                                    vec![sym("+"), 11, vec![sym("+"), sym("soff"), vec![sym("*"), sym("i"), sym("st")]]]
                                ],
                                sym("w")
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), sym("rows")]],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("i"), 0],
                            vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]],
                            vec![
                                sym("call-void"),
                                "rt_w1d_u8_move",
                                vec![
                                    sym("+"),
                                    vec![sym("val->i64"), sym("d")],
                                    vec![sym("+"), 11, vec![sym("+"), sym("doff"), vec![sym("*"), sym("i"), sym("st")]]]
                                ],
                                vec![
                                    sym("+"),
                                    vec![sym("val->i64"), sym("d")],
                                    vec![sym("+"), 11, vec![sym("+"), sym("soff"), vec![sym("*"), sym("i"), sym("st")]]]
                                ],
                                sym("w")
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), sym("d")]
        ]
    ]
}

/// Checked entries of the 2D byte copies: copying (rt_b_*) and in-place FBIP (rt_fbip_*, affine destination) forms.
// local
fn xa_air_rt_w1d_u8_2d_b() -> Val {
    let cp_tmpl = vec![
        sym("let"),
        vec![vec![sym("total"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("__len__"), 23], -8]]],
        vec![
            sym("if"),
            vec![sym("=="), sym("sb"), 2],
            vec![
                sym("call-void"),
                "rt_w1d_sb_charge",
                vec![
                    sym("+"),
                    1,
                    vec![
                        sym("shr"),
                        vec![sym("+"), sym("total"), vec![sym("call"), "rt_w1d_mul_sat62", sym("r"), sym("__wid__")]],
                        6
                    ]
                ]
            ]
        ],
        vec![sym("set!"), sym("obj"), vec![sym("call"), "rt_alloc", sym("total")]],
        vec![
            sym("let"),
            vec![vec![sym("src"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("__vec__")], 5]]],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 8]],
                vec![sym("i64->ptr"), vec![sym("+"), sym("src"), 8]],
                vec![sym("-"), sym("total"), 8]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("obj")],
                0,
                vec![sym("or"), vec![sym("shl"), sym("total"), 8], 248]
            ]
        ]
    ];
    let copy_wrap = xa_air_rt_sub_rows(
        vec![
            sym("routine"),
            sym("__nm__"),
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("off"), sym("val")],
                vec![sym("st"), sym("val")],
                vec![sym("rows"), sym("val")],
                vec![sym("s"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w1d_u8_copy_str_2d",
                sym("v"),
                sym("off"),
                sym("st"),
                sym("rows"),
                sym("s"),
                sym("__af__")
            ]
        ],
        vec![sym("__nm__"), sym("__af__")],
        vec![
            vec![sym("routine"), "rt_b_u8_vec_copy_str_2d", 0],
            vec![sym("routine"), "rt_fbip_u8_vec_copy_str_2d", 1]
        ],
        None
    );
    let blit_wrap = xa_air_rt_sub_rows(
        vec![
            sym("routine"),
            sym("__nm__"),
            vec![
                vec![sym("d"), sym("val")],
                vec![sym("doff"), sym("val")],
                vec![sym("dst"), sym("val")],
                vec![sym("s"), sym("val")],
                vec![sym("soff"), sym("val")],
                vec![sym("sst"), sym("val")],
                vec![sym("w"), sym("val")],
                vec![sym("rows"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w1d_u8_blit_2d",
                sym("__af__"),
                sym("d"),
                sym("doff"),
                sym("dst"),
                sym("s"),
                sym("soff"),
                sym("sst"),
                sym("w"),
                sym("rows")
            ]
        ],
        vec![sym("__nm__"), sym("__af__")],
        vec![
            vec![sym("routine"), "rt_b_u8_vec_blit_2d", 0],
            vec![sym("routine"), "rt_fbip_u8_vec_blit_2d", 1]
        ],
        None
    );
    let core = xa_air_rt_pal_ffi_sub(
        vec![
            vec![
                sym("routine"),
                "rt_w1d_u8_copy_str_2d",
                vec![
                    vec![sym("v"), sym("val")],
                    vec![sym("off"), sym("val")],
                    vec![sym("st_v"), sym("val")],
                    vec![sym("rows_v"), sym("val")],
                    vec![sym("s"), sym("val")],
                    vec![sym("affine"), sym("i64")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("let"),
                    vec![vec![sym("vw"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("vw"), 7], 5],
                        vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("vw")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vw")], -5], 248],
                            248
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("vw")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("s")], 7], 2],
                        vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("off")],
                                    vec![sym("or"), vec![sym("val->i64"), sym("st_v")], vec![sym("val->i64"), sym("rows_v")]]
                                ],
                                7
                            ],
                            0
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("i"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("off")], 3]],
                            vec![sym("st"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("st_v")], 3]],
                            vec![sym("r"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rows_v")], 3]],
                            vec![sym("len"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vw")], 3]],
                            vec![
                                sym("n"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("s")]], 6]
                            ],
                            vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                            vec![sym("obj"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("st"), 0],
                                vec![sym("<"), sym("r"), 0],
                                vec![sym("u>"), sym("i"), sym("len")]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("r"), 0], vec![sym("=="), sym("n"), 0]],
                            vec![sym("ret"), sym("v")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("call"), "rt_w1d_span2d_ok", sym("len"), sym("i"), sym("st"), sym("n"), sym("r")],
                                0
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("affine"), 0],
                                vec![sym("!="), sym("sb"), 2],
                                vec![
                                    sym("=="),
                                    vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                    1
                                ]
                            ],
                            vec![sym("set!"), sym("obj"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                            sym("__cp_str__")
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("res"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("obj"), 5]]]],
                            vec![
                                sym("call-void"),
                                "rt_w1d_blit2d_rows",
                                vec![sym("+"), vec![sym("val->i64"), sym("res")], vec![sym("+"), 11, sym("i")]],
                                sym("st"),
                                vec![sym("+"), vec![sym("val->i64"), sym("s")], 14],
                                0,
                                sym("n"),
                                sym("r")
                            ],
                            vec![sym("ret"), sym("res")]
                        ]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_w1d_u8_blit_2d",
                vec![
                    vec![sym("affine"), sym("i64")],
                    vec![sym("d"), sym("val")],
                    vec![sym("doff_v"), sym("val")],
                    vec![sym("dst_v"), sym("val")],
                    vec![sym("s"), sym("val")],
                    vec![sym("soff_v"), sym("val")],
                    vec![sym("sst_v"), sym("val")],
                    vec![sym("w_v"), sym("val")],
                    vec![sym("rows_v"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("d")]],
                        vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("s")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                        vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                            248
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("sw"), 7], 5],
                        vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sw")], -5], 248],
                            248
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("or"), vec![sym("val->i64"), sym("doff_v")], vec![sym("val->i64"), sym("dst_v")]],
                                    vec![
                                        sym("or"),
                                        vec![sym("or"), vec![sym("val->i64"), sym("soff_v")], vec![sym("val->i64"), sym("sst_v")]],
                                        vec![sym("or"), vec![sym("val->i64"), sym("w_v")], vec![sym("val->i64"), sym("rows_v")]]
                                    ]
                                ],
                                7
                            ],
                            0
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                            vec![sym("dst"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("dst_v")], 3]],
                            vec![sym("soff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("soff_v")], 3]],
                            vec![sym("sst"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("sst_v")], 3]],
                            vec![sym("w"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("w_v")], 3]],
                            vec![sym("r"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rows_v")], 3]],
                            vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sw")], 3]],
                            vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                            vec![sym("same"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("dw"), sym("sw")], 1, 0]],
                            vec![sym("reuse"), sym("i64"), 0],
                            vec![sym("obj"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("dst"), 0],
                                vec![sym("<"), sym("sst"), 0],
                                vec![sym("<"), sym("w"), 0],
                                vec![sym("<"), sym("r"), 0],
                                vec![sym("u>"), sym("doff"), sym("dlen")],
                                vec![sym("u>"), sym("soff"), sym("slen")]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("r"), 0], vec![sym("=="), sym("w"), 0]],
                            vec![sym("ret"), sym("d")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("=="),
                                    vec![sym("call"), "rt_w1d_span2d_ok", sym("dlen"), sym("doff"), sym("dst"), sym("w"), sym("r")],
                                    0
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("call"), "rt_w1d_span2d_ok", sym("slen"), sym("soff"), sym("sst"), sym("w"), sym("r")],
                                    0
                                ]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("same"), 1],
                                vec![sym("=="), sym("doff"), sym("soff")],
                                vec![sym("=="), sym("dst"), sym("sst")]
                            ],
                            vec![sym("ret"), sym("d")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("affine"), 0],
                                vec![sym("!="), sym("sb"), 2],
                                vec![
                                    sym("=="),
                                    vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), vec![sym("val->i64"), sym("d")], 5]],
                                    1
                                ]
                            ],
                            vec![sym("set!"), sym("reuse"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("reuse"), 1], vec![sym("=="), sym("same"), 1]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("dst"), sym("sst")],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_blit2d_self",
                                    sym("d"),
                                    sym("doff"),
                                    sym("soff"),
                                    sym("dst"),
                                    sym("w"),
                                    sym("r")
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![
                                            sym("u<"),
                                            sym("soff"),
                                            vec![
                                                sym("+"),
                                                vec![sym("+"), sym("doff"), vec![sym("*"), vec![sym("-"), sym("r"), 1], sym("dst")]],
                                                sym("w")
                                            ]
                                        ],
                                        vec![
                                            sym("u<"),
                                            sym("doff"),
                                            vec![
                                                sym("+"),
                                                vec![sym("+"), sym("soff"), vec![sym("*"), vec![sym("-"), sym("r"), 1], sym("sst")]],
                                                sym("w")
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("reuse"), 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("reuse"), 1],
                            vec![sym("set!"), sym("obj"), vec![sym("-"), vec![sym("val->i64"), sym("d")], 5]],
                            sym("__cp_blit__")
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("res"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("obj"), 5]]]],
                            vec![
                                sym("call-void"),
                                "rt_w1d_blit2d_rows",
                                vec![sym("+"), vec![sym("val->i64"), sym("res")], vec![sym("+"), 11, sym("doff")]],
                                sym("dst"),
                                vec![sym("+"), vec![sym("val->i64"), sym("s")], vec![sym("+"), 11, sym("soff")]],
                                sym("sst"),
                                sym("w"),
                                sym("r")
                            ],
                            vec![sym("ret"), sym("res")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            cons(
                sym("__cp_str__"),
                xa_air_rt_pal_ffi_sub(
                    cp_tmpl,
                    vec![
                        cons(sym("__len__"), sym("len")),
                        cons(sym("__wid__"), sym("n")),
                        cons(sym("__vec__"), sym("v"))
                    ]
                )
            ),
            cons(
                sym("__cp_blit__"),
                xa_air_rt_pal_ffi_sub(
                    cp_tmpl,
                    vec![
                        cons(sym("__len__"), sym("dlen")),
                        cons(sym("__wid__"), sym("w")),
                        cons(sym("__vec__"), sym("d"))
                    ]
                )
            )
        ]
    );
    xa_air_rt_w1d_concat(vec![vec![head(core)], copy_wrap, tail(core), blit_wrap])
}

/// Returns the 2D byte copy routines (u8-vec-copy-str-2d, u8-vec-blit-2d).
pub fn xa_air_rt_w1d_u8_2d_routines() -> Val {
    xa_air_rt_w1d_concat(vec![xa_air_rt_w1d_u8_2d_a(), xa_air_rt_w1d_u8_2d_b()])
}

/// Diversity-pruning neighbor selection (the HNSW/NSG/Vamana heuristic) and its builtin forms.
pub fn xa_air_rt_w1d_rng() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_rng_chk",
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
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wg"), sym("i64"), vec![sym("val->i64"), sym("g")]],
                    vec![sym("wq"), sym("i64"), vec![sym("val->i64"), sym("qadd")]],
                    vec![sym("wf"), sym("i64"), vec![sym("val->i64"), sym("fl")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wg"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wg")], -5], 248],
                            184
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_i32v", sym("wg")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("call"), "rt_w1d_beam_chk", sym("s"), sym("b_v")], 0],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wq"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wq")], -5], 248],
                            216
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f64", sym("wq")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wf"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wf")], -5], 248],
                            88
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f32v", sym("wf")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("ob_v")],
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("mt_v")],
                                    vec![
                                        sym("or"),
                                        vec![sym("val->i64"), sym("dim_v")],
                                        vec![sym("or"), vec![sym("val->i64"), sym("rs_v")], vec![sym("val->i64"), sym("mc_v")]]
                                    ]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ob"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("ob_v")], 3]],
                        vec![sym("mt"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("mt_v")], 3]],
                        vec![sym("dim"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("dim_v")], 3]],
                        vec![sym("rs"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3]],
                        vec![sym("mc"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("mc_v")], 3]],
                        vec![sym("ng"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wg")], 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("ob"), 0],
                            vec![sym("<"), sym("mt"), 0],
                            vec![sym(">"), sym("mt"), 512],
                            vec![sym(">"), sym("ob"), sym("ng")],
                            vec![sym(">="), vec![sym("+"), sym("ob"), sym("mt")], sym("ng")],
                            vec![sym("<"), sym("dim"), 0],
                            vec![sym("<="), sym("rs"), sym("dim")],
                            vec![sym(">"), sym("rs"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wf")], 3]],
                            vec![sym("<"), sym("mc"), 0],
                            vec![sym(">"), sym("mc"), 2]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![
                                sym("+"),
                                1,
                                vec![
                                    sym("*"),
                                    vec![
                                        sym("f64->i64"),
                                        vec![
                                            sym("load"),
                                            sym("f64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("s")], 11]],
                                            vec![sym("shl"), vec![sym("sar"), vec![sym("val->i64"), sym("b_v")], 3], 3]
                                        ]
                                    ],
                                    vec![sym("*"), vec![sym("+"), sym("mt"), 1], vec![sym("+"), sym("dim"), 1]]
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
            "rt_w1d_rng_keep",
            vec![
                vec![sym("bp"), sym("i64")],
                vec![sym("np"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("cx"), sym("f64")],
                vec![sym("wgt"), sym("f64")],
                vec![sym("dq"), sym("f64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]],
                    vec![sym("nb"), sym("ptr"), vec![sym("i64->ptr"), sym("np")]],
                    vec![sym("j"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), sym("n")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("nv"), sym("f64"), vec![sym("load"), sym("f64"), sym("nb"), 0]],
                            vec![sym("dv"), sym("f64"), vec![sym("load"), sym("f64"), sym("b"), 0]],
                            vec![sym("t1"), sym("f64"), vec![sym("fadd"), sym("cx"), sym("nv")]],
                            vec![sym("t2"), sym("f64"), vec![sym("fmul"), sym("wgt"), sym("dv")]],
                            vec![sym("d"), sym("f64"), vec![sym("fsub"), sym("t1"), sym("t2")]]
                        ],
                        vec![sym("if"), vec![sym("f<"), sym("d"), sym("dq")], vec![sym("ret"), 0]]
                    ],
                    vec![sym("set!"), sym("b"), vec![sym("ptr+"), sym("b"), 8]],
                    vec![sym("set!"), sym("nb"), vec![sym("ptr+"), sym("nb"), 8]],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_rng_run",
            vec![
                vec![sym("wg"), sym("i64")],
                vec![sym("ob"), sym("i64")],
                vec![sym("mt"), sym("i64")],
                vec![sym("ws"), sym("i64")],
                vec![sym("b"), sym("i64")],
                vec![sym("qadd"), sym("f64")],
                vec![sym("wf"), sym("i64")],
                vec![sym("dim"), sym("i64")],
                vec![sym("rs"), sym("i64")],
                vec![sym("mc"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 11]]],
                    vec![
                        sym("k"),
                        sym("i64"),
                        vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 0]]
                    ],
                    vec![
                        sym("rp"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![sym("+"), vec![sym("+"), sym("ws"), 11], vec![sym("shl"), vec![sym("+"), sym("b"), 4], 3]]
                        ]
                    ],
                    vec![sym("gp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wg"), 11]]],
                    vec![sym("fp"), sym("i64"), vec![sym("+"), sym("wf"), 11]],
                    vec![sym("nf"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wf")], 3]],
                    vec![
                        sym("mx0"),
                        sym("i64"),
                        vec![sym("udiv"), vec![sym("-"), sym("nf"), vec![sym("+"), sym("dim"), 1]], sym("rs")]
                    ],
                    vec![
                        sym("maxx"),
                        sym("i64"),
                        vec![sym("if"), vec![sym(">"), sym("mx0"), 2147483647], 2147483647, sym("mx0")]
                    ],
                    vec![sym("rb4"), sym("i64"), vec![sym("shl"), sym("rs"), 2]],
                    vec![
                        sym("wgt"),
                        sym("f64"),
                        vec![sym("if"), vec![sym("=="), sym("mc"), 0], vec![sym("f"), 2.0], vec![sym("f"), 1.0]]
                    ],
                    vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 4096]],
                    vec![sym("nbuf"), sym("ptr"), vec![sym("alloca"), 4096]],
                    vec![sym("nsel"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym("<"), sym("i"), sym("k")], vec![sym("<"), sym("nsel"), sym("mt")]],
                    vec![
                        sym("let"),
                        vec![vec![sym("key"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("rp"), sym("i"), 16, 0]]],
                        vec![
                            sym("if"),
                            vec![sym("f<"), sym("key"), vec![sym("f"), 1.0e+299]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("xf"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("rp"), sym("i"), 16, 8]],
                                    vec![sym("x"), sym("i64"), vec![sym("f64->i64"), sym("xf")]],
                                    vec![sym("dq"), sym("f64"), vec![sym("fadd"), sym("key"), sym("qadd")]],
                                    vec![sym("keep"), sym("i64"), 1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("!="),
                                            vec![sym("f64->bits"), vec![sym("i64->f64"), sym("x")]],
                                            vec![sym("f64->bits"), sym("xf")]
                                        ],
                                        vec![sym("<"), sym("x"), 0],
                                        vec![sym(">"), sym("x"), sym("maxx")]
                                    ],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("nx"),
                                            sym("f64"),
                                            vec![
                                                sym("f32->f64"),
                                                vec![
                                                    sym("load"),
                                                    sym("f32"),
                                                    vec![
                                                        sym("i64->ptr"),
                                                        vec![
                                                            sym("+"),
                                                            sym("fp"),
                                                            vec![sym("+"), vec![sym("*"), sym("x"), sym("rb4")], vec![sym("shl"), sym("dim"), 2]]
                                                        ]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("nsel"), 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("cx"),
                                                    sym("f64"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("mc"), 0],
                                                        sym("nx"),
                                                        vec![sym("if"), vec![sym("=="), sym("mc"), 1], vec![sym("f"), 1.0], vec![sym("f"), 0.0]]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("call-void"),
                                                "rt_w1d_f32_dots",
                                                vec![sym("+"), sym("fp"), vec![sym("*"), sym("x"), sym("rb4")]],
                                                sym("fp"),
                                                sym("dim"),
                                                sym("rs"),
                                                vec![sym("+"), vec![sym("ptr->i64"), sym("gp")], vec![sym("shl"), vec![sym("+"), sym("ob"), 1], 2]],
                                                0,
                                                sym("nsel"),
                                                vec![sym("ptr->i64"), sym("buf")]
                                            ],
                                            vec![
                                                sym("set!"),
                                                sym("keep"),
                                                vec![
                                                    sym("call"),
                                                    "rt_w1d_rng_keep",
                                                    vec![sym("ptr->i64"), sym("buf")],
                                                    vec![sym("ptr->i64"), sym("nbuf")],
                                                    sym("nsel"),
                                                    sym("cx"),
                                                    sym("wgt"),
                                                    sym("dq")
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("keep"), 0],
                                        vec![sym("storex"), sym("f64"), sym("nbuf"), sym("nsel"), 8, 0, sym("nx")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("keep"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("storex"),
                                            sym("i32"),
                                            sym("gp"),
                                            vec![sym("+"), vec![sym("+"), sym("ob"), 1], sym("nsel")],
                                            4,
                                            0,
                                            vec![sym("trunc"), sym("i32"), sym("x")]
                                        ],
                                        vec![sym("set!"), sym("nsel"), vec![sym("+"), sym("nsel"), 1]]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![sym("set!"), sym("i"), sym("k")]
                        ]
                    ]
                ],
                vec![
                    sym("storex"),
                    sym("i32"),
                    sym("gp"),
                    sym("ob"),
                    4,
                    0,
                    vec![sym("trunc"), sym("i32"), sym("nsel")]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f32_vec_rng_select",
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
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("g")], 5]],
                                0
                            ],
                            8
                        ]
                    ],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                    vec![sym("c"), sym("i64"), vec![sym("or"), sym("p"), 5]]
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), sym("p")],
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("g")], 5]],
                    sym("totb")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("p")],
                    0,
                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0], -5]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("call"),
                            "rt_w1d_rng_run",
                            sym("c"),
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
                vec![sym("ret"), vec![sym("i64->val"), sym("c")]]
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
                sym("let"),
                vec![vec![sym("wg"), sym("i64"), vec![sym("val->i64"), sym("g")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("!="), vec![sym("and"), sym("wg"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wg")], -5], 248],
                            184
                        ],
                        vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("wg"), 5]], 0]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_b_f32_vec_rng_select",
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
                    ]
                ],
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
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("call"),
                            "rt_w1d_rng_run",
                            sym("wg"),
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
                vec![sym("ret"), sym("g")]
            ]
        ]
    ]
}

/// `rt_fbip_strbuf_to_str`, which AIR lowering selects for the `strbuf-to-str` of a uniquely owned builder that is dead
/// after the call (xa-air-sbf-fn turns every other site back into the copying `rt_b_strbuf_to_str`).
pub fn xa_air_rt_w1d_strbuf_freeze_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_fbip_strbuf_to_str_old",
            vec![vec![sym("sb"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sb")]],
                    vec![sym("mode"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("w")]],
                    vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), -5]],
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 3]],
                    vec![sym("wa"), sym("i64"), vec![sym("and"), sym("n"), -8]],
                    vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 5]],
                    vec![sym("end"), sym("i64"), vec![sym("+"), sym("obj"), vec![sym("shr"), sym("hdr"), 8]]],
                    vec![sym("send"), sym("i64"), vec![sym("+"), sym("obj"), vec![sym("+"), sym("wa"), 32]]],
                    vec![sym("ab"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("or"), vec![sym("=="), sym("mode"), 0], vec![sym("=="), sym("mode"), 3]],
                        vec![sym("u>="), sym("obj"), vec![sym("tc-load"), sym("old-start")]],
                        vec![sym("u<"), sym("obj"), vec![sym("tc-load"), sym("old-bump")]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("old_ok"), sym("i64"), 0]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("ab"), 0],
                                vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0]
                            ],
                            vec![sym("set!"), sym("old_ok"), 1],
                            vec![
                                sym("let"),
                                vec![vec![sym("ep"), sym("i64"), vec![sym("tc-load"), sym("arena-epoch")]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("ep"), 0],
                                        vec![
                                            sym("u>="),
                                            vec![sym("-"), sym("end"), sym("obj")],
                                            vec![sym("+"), vec![sym("load"), sym("i64"), sym("p"), 11], 33]
                                        ],
                                        vec![
                                            sym("=="),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("end"), 8]], 0],
                                            sym("ep")
                                        ]
                                    ],
                                    vec![sym("set!"), sym("old_ok"), 1]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("old_ok"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("tail"), sym("i64"), vec![sym("-"), sym("end"), sym("send")]],
                                    vec![
                                        sym("at_ob"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("=="), sym("end"), vec![sym("tc-load"), sym("old-bump")]],
                                                vec![
                                                    sym("or"),
                                                    vec![sym("!="), vec![sym("and"), vec![sym("tc-load"), sym("old-alt-start")], 1], 0],
                                                    vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 2]
                                                ]
                                            ],
                                            1,
                                            0
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("at_ob"), 0],
                                        vec![sym("u>"), sym("tail"), 4096],
                                        vec![sym("u<"), sym("n"), sym("tail")]
                                    ],
                                    vec![sym("tailcall"), "rt_b_strbuf_to_str", sym("sb")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("p"),
                                    vec![sym("+"), sym("wa"), 19],
                                    vec![
                                        sym("and"),
                                        vec![sym("load"), sym("i64"), sym("p"), vec![sym("+"), sym("wa"), 19]],
                                        vec![sym("-"), vec![sym("shl"), 1, vec![sym("shl"), vec![sym("and"), sym("n"), 7], 3]], 1]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("p"), 11, sym("n")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("p"),
                                    3,
                                    vec![sym("or"), vec![sym("shl"), vec![sym("+"), sym("wa"), 24], 8], 16]
                                ],
                                vec![sym("store"), sym("i64"), sym("p"), -5, 2064],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("at_ob"), 0],
                                    vec![sym("tc-store"), sym("old-bump"), sym("send")],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("tail"), 0],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("send")],
                                            0,
                                            vec![sym("or"), vec![sym("shl"), sym("tail"), 8], 16]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("w"), 5]]]
                            ]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_b_strbuf_to_str", sym("sb")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_strbuf_to_str",
            vec![vec![sym("sb"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sb")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                    ],
                    vec![sym("tailcall"), "rt_b_strbuf_to_str", vec![sym("i64->val"), sym("w")]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("hdr"), 248], 208],
                        vec![sym("tailcall"), "rt_b_strbuf_to_str", vec![sym("i64->val"), sym("w")]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 3]],
                            vec![sym("wa"), sym("i64"), vec![sym("and"), sym("n"), -8]],
                            vec![
                                sym("end"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), sym("w"), 5], vec![sym("shr"), sym("hdr"), 8]]
                            ],
                            vec![sym("send"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("w"), 27], sym("wa")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("n"), 0], vec![sym("u>"), sym("send"), sym("end")]],
                            vec![sym("tailcall"), "rt_b_strbuf_to_str", vec![sym("i64->val"), sym("w")]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                                vec![sym("ab"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                                vec![
                                    sym("lo"),
                                    sym("i64"),
                                    vec![sym("select"), vec![sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u<"), vec![sym("-"), sym("w"), 5], sym("lo")],
                                    vec![sym("u>="), vec![sym("-"), sym("w"), 5], vec![sym("tc-load"), sym("nursery-end")]]
                                ],
                                vec![sym("tailcall"), "rt_w1d_fbip_strbuf_to_str_old", vec![sym("i64->val"), sym("w")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("end"), vec![sym("hp-get")]],
                            vec![sym("hp-set"), sym("send")],
                            vec![
                                sym("let"),
                                vec![vec![sym("tail"), sym("i64"), vec![sym("-"), sym("end"), sym("send")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("u>"), sym("tail"), 4096], vec![sym("u<"), sym("n"), sym("tail")]],
                                    vec![sym("tailcall"), "rt_b_strbuf_to_str", vec![sym("i64->val"), sym("w")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("tail"), 0],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("send")],
                                        0,
                                        vec![sym("or"), vec![sym("shl"), sym("tail"), 8], 16]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("w")],
                            3,
                            vec![sym("or"), vec![sym("shl"), vec![sym("+"), sym("wa"), 24], 8], 16]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 11, sym("n")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5, 2064],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("rem"), sym("i64"), vec![sym("and"), sym("n"), 7]],
                                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("send")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("rem"), 0],
                                vec![sym("store"), sym("i64"), sym("sp"), -8, 0],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), sym("rem"), 4],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i32"),
                                            vec![sym("ptr+"), sym("sp"), vec![sym("-"), sym("rem"), 8]],
                                            0,
                                            vec![sym("trunc"), sym("i32"), 0]
                                        ],
                                        vec![sym("store"), sym("i32"), sym("sp"), -4, vec![sym("trunc"), sym("i32"), 0]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("rem"), 6],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("store"),
                                                sym("i16"),
                                                vec![sym("ptr+"), sym("sp"), vec![sym("-"), sym("rem"), 8]],
                                                0,
                                                vec![sym("trunc"), sym("i16"), 0]
                                            ],
                                            vec![sym("store"), sym("i16"), sym("sp"), -2, vec![sym("trunc"), sym("i16"), 0]]
                                        ],
                                        vec![sym("store"), sym("i8"), sym("sp"), -1, vec![sym("trunc"), sym("i8"), 0]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("w"), 5]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_alloc_slow",
            vec![vec![sym("cap"), sym("i64")], vec![sym("n"), sym("i64")], vec![sym("size"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_w1s_pfree_large_alloc", sym("size")]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("size"), 8], 208]],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                vec![sym("store"), sym("i64"), sym("pp"), 16, sym("cap")],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("memset"),
                        vec![sym("ptr+"), sym("pp"), 24],
                        vec![sym("trunc"), sym("i8"), 0],
                        vec![sym("-"), sym("size"), 24]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_alloc_arena",
            vec![vec![sym("cap"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("tailcall"),
                    "rt_w1d_strbuf_alloc_slow",
                    sym("cap"),
                    sym("n"),
                    vec![sym("and"), vec![sym("+"), sym("cap"), 32], -8]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("size"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("cap"), 40], -8]],
                    vec![sym("ep"), sym("i64"), vec![sym("tc-load"), sym("arena-epoch")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ep"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("gen"), sym("i64"), vec![sym("tc-load"), sym("arena-epoch-gen")]]],
                        vec![
                            sym("if"),
                            vec![sym("<="), vec![sym("sext"), sym("i64"), vec![sym("trunc"), sym("i32"), sym("gen")]], 0],
                            vec![sym("tailcall"), "rt_w1d_strbuf_alloc_arena_slow", sym("cap"), sym("n"), sym("size")]
                        ],
                        vec![sym("set!"), sym("ep"), vec![sym("+"), sym("gen"), 1]],
                        vec![sym("tc-store"), sym("arena-epoch-gen"), sym("ep")],
                        vec![sym("tc-store"), sym("arena-epoch"), sym("ep")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("size")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u>="), sym("nxt"), sym("cur")],
                            vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                            vec![sym("hp-set"), sym("nxt")],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("size"), 8], 208]],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                            vec![sym("store"), sym("i64"), sym("pp"), 16, sym("cap")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("nxt"), 8]], 0, sym("ep")],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_strbuf_alloc_arena_slow", sym("cap"), sym("n"), sym("size")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_alloc_arena_slow",
            vec![vec![sym("cap"), sym("i64")], vec![sym("n"), sym("i64")], vec![sym("size"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ep"), sym("i64"), vec![sym("tc-load"), sym("arena-epoch")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ep"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("gen"), sym("i64"), vec![sym("tc-load"), sym("arena-epoch-gen")]]],
                        vec![
                            sym("if"),
                            vec![sym("<="), vec![sym("sext"), sym("i64"), vec![sym("trunc"), sym("i32"), sym("gen")]], 0],
                            vec![
                                sym("set!"),
                                sym("gen"),
                                vec![
                                    sym("+"),
                                    vec![
                                        sym("xadd"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_arena_epoch_gen"]],
                                        0,
                                        4294967296
                                    ],
                                    4294967296
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("ep"), vec![sym("+"), sym("gen"), 1]],
                        vec![sym("tc-store"), sym("arena-epoch-gen"), sym("ep")],
                        vec![sym("tc-store"), sym("arena-epoch"), sym("ep")]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("size")]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("size"), 8], 208]],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                vec![sym("store"), sym("i64"), sym("pp"), 16, sym("cap")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("p"), vec![sym("-"), sym("size"), 8]]],
                    0,
                    vec![sym("tc-load"), sym("arena-epoch")]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ]
    ]
}

/// Single-pass proper-list to fresh boxed vector routines backing direct `(apply vec xs)` lowering: frameless nursery
/// bump fast path plus checked slow path for sandbox-2, arenas, and full-nursery/old-space allocations.
// local
fn xa_air_rt_w1d_list_to_vec_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_list_to_vec_slow_n",
            vec![vec![sym("xs"), sym("val")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), 3]]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                    vec![sym("vec"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]],
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 104]],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                        vec![sym("u<"), vec![sym("-"), sym("p"), sym("ns")], vec![sym("-"), sym("ne"), sym("ns")]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]]],
                            vec![sym("c"), sym("i64"), vec![sym("val->i64"), sym("xs")]],
                            vec![sym("k"), sym("i64"), sym("n")]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("k"), 0],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("dp"),
                                0,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 7]
                            ],
                            vec![sym("set!"), sym("c"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 15]],
                            vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 8]],
                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("cur"), sym("val"), sym("xs")], vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("n")],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), vec![sym("+"), sym("p"), 16], vec![sym("shl"), sym("i"), 3]],
                                vec![
                                    sym("val->i64"),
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
                                sym("cur"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                    16
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("vec")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_list_to_vec_slow",
            vec![vec![sym("xs"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("val"), sym("xs")],
                    vec![sym("n"), sym("i64"), 0],
                    vec![sym("sb2"), sym("b1"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                    vec![sym("if"), sym("sb2"), vec![sym("call-void"), "rt_w1d_sb_charge", 1]],
                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]],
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
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), sym("sb2"), vec![sym("=="), sym("n"), 0]],
                    vec![sym("call-void"), "rt_w1d_sb_charge", 1]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("val->i64"), sym("cur")], 7],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-void"),
                            "rt_err_expects",
                            vec![sym("data"), "rt_d_ef_aplist"],
                            vec![sym("val->i64"), sym("cur")]
                        ],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("n"), 33554432],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("tailcall"), "rt_w1d_list_to_vec_slow_n", sym("xs"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_list_to_vec",
            vec![vec![sym("xs"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0]
                ],
                vec![sym("tailcall"), "rt_w1d_list_to_vec_slow", sym("xs")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("c"), sym("i64"), vec![sym("val->i64"), sym("xs")]], vec![sym("n"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), sym("c"), 7], 1],
                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]],
                    vec![sym("set!"), sym("c"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 15]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("c"), 7],
                    vec![sym("tailcall"), "rt_w1d_err_expects_val", vec![sym("data"), "rt_d_ef_aplist"], sym("c")]
                ],
                vec![sym("if"), vec![sym("u>"), sym("n"), 33554432], vec![sym("tailcall"), "rt_prim_oob_val"]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), 3]]],
                        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]],
                        vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u<"), sym("nxt"), sym("cur")],
                            vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]],
                            vec![
                                sym("u>="),
                                vec![sym("-"), sym("cur"), sym("ns")],
                                vec![sym("-"), vec![sym("tc-load"), sym("nursery-end")], sym("ns")]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_list_to_vec_slow_n", sym("xs"), sym("n")]
                    ],
                    vec![sym("hp-set"), sym("nxt")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]],
                            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]]],
                            vec![sym("src"), sym("i64"), vec![sym("val->i64"), sym("xs")]],
                            vec![sym("k"), sym("i64"), vec![sym("shr"), sym("n"), 2]]
                        ],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 104]],
                        vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("k"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("s1"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("src")], 15]],
                                    vec![sym("s2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("s1")], 15]],
                                    vec![sym("s3"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("s2")], 15]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("dp"),
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("src")], 7]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("dp"),
                                    8,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("s1")], 7]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("dp"),
                                    16,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("s2")], 7]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("dp"),
                                    24,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("s3")], 7]
                                ],
                                vec![sym("set!"), sym("src"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("s3")], 15]],
                                vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 32]],
                                vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                            ]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("and"), sym("n"), 3]],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("k"), 0],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("dp"),
                                0,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("src")], 7]
                            ],
                            vec![sym("set!"), sym("src"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("src")], 15]],
                            vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 8]],
                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
                    ]
                ]
            ]
        ]
    ]
}

/// Emits the boxed write-barrier check and return tail shared by `vecx` append, push, and sub.
// local
fn xa_air_rt_w1d_vecx_wb_ret(cnd: Val) -> Val {
    xa_air_rt_pal_ffi_sub(
        vec![
            sym("let"),
            vec![vec![sym("res"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]],
            vec![
                sym("if"),
                sym("__cnd__"),
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                        vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                            vec![sym("u>="), vec![sym("-"), sym("p"), sym("ns")], vec![sym("-"), sym("ne"), sym("ns")]]
                        ],
                        vec![sym("call-void"), "rt_w1d_vecx_wb_slots", sym("res"), sym("n")]
                    ]
                ]
            ],
            vec![sym("ret"), sym("res")]
        ],
        vec![cons(sym("__cnd__"), cnd)]
    )
}

/// Emits the single-segment 3-way memcpy / `rt_w1d_vecx_fin` copy dispatch for `vec-push` and `vec-sub`.
// local
fn xa_air_rt_w1d_vecx_copy1(src: Val, nb: Val) -> Val {
    xa_air_rt_pal_ffi_sub(
        vec![
            sym("if"),
            vec![sym("u<"), vec![sym("-"), sym("__nb__"), 1], 255],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]],
                vec![sym("i64->ptr"), sym("__src__")],
                sym("__nb__")
            ],
            vec![
                sym("if"),
                vec![sym("u<"), vec![sym("-"), sym("__nb__"), 256], 192],
                vec![
                    sym("tailcall"),
                    "rt_w1d_vecx_fin",
                    vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]],
                    sym("__src__"),
                    sym("__nb__"),
                    0,
                    0
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("__nb__"), 0],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]],
                        vec![sym("i64->ptr"), sym("__src__")],
                        sym("__nb__")
                    ]
                ]
            ]
        ],
        vec![cons(sym("__src__"), src), cons(sym("__nb__"), nb)]
    )
}

/// Part 1 of the family-polymorphic vector bundle: family classification, boxed write-barrier sweep, and `vec-append`.
// local
fn xa_air_rt_w1d_vecx_part_01() -> Val {
    xa_air_rt_pal_ffi_sub(
        vec![
            vec![
                sym("routine"),
                "rt_w1d_vecx_fam",
                vec![vec![sym("v"), sym("val")]],
                sym("->"),
                vec![sym("i64"), sym("i64"), sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), 0, 0, 0]]
                    ],
                    vec![
                        sym("let"),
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
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("sub"), 104],
                                vec![sym("=="), sym("sub"), 136],
                                vec![sym("=="), sym("sub"), 56]
                            ],
                            vec![sym("ret"), sym("sub"), 3, 33554432]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("sub"), 88], vec![sym("=="), sym("sub"), 184]],
                            vec![sym("ret"), sym("sub"), 2, 134217724]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("sub"), 248], vec![sym("ret"), sym("sub"), 0, 268435456]],
                        vec![sym("call-void"), "rt_err_type"],
                        vec![sym("ret"), 0, 0, 0]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_w1d_vecx_wb_slots",
                vec![vec![sym("res"), sym("val")], vec![sym("n"), sym("i64")]],
                sym("->"),
                None,
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("p"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("res")], 5]],
                        vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]]
                    ],
                    vec![sym("if"), vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0], vec![sym("ret")]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![
                                sym("u<"),
                                vec![sym("-"), sym("p"), sym("ns")],
                                vec![sym("-"), vec![sym("tc-load"), sym("nursery-end")], sym("ns")]
                            ],
                            vec![sym("u>="), sym("p"), vec![sym("tc-load"), sym("arena-base")]],
                            vec![
                                sym("u<="),
                                vec![sym("+"), vec![sym("+"), sym("p"), 16], vec![sym("shl"), sym("n"), 3]],
                                vec![sym("hp-get")]
                            ]
                        ],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("slot"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("res")], 5], 16],
                                        vec![sym("shl"), sym("i"), 3]
                                    ]
                                ],
                                vec![sym("vw"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u<"), vec![sym("-"), vec![sym("and"), sym("vw"), 7], 1], 6],
                                vec![sym("call-void"), "rt_rem_slot", sym("slot"), sym("vw")]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_w1d_vecx_fin",
                vec![
                    vec![sym("res"), sym("val")],
                    vec![sym("s1"), sym("i64")],
                    vec![sym("n1"), sym("i64")],
                    vec![sym("s2"), sym("i64")],
                    vec![sym("n2"), sym("i64")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("dd"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("res")], 11]],
                        vec![sym("ss"), sym("i64"), sym("s1")],
                        vec![sym("nb"), sym("i64"), sym("n1")],
                        vec![sym("seg"), sym("i64"), 2]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("seg"), 0],
                        vec![
                            sym("if"),
                            vec![sym("u<"), vec![sym("-"), sym("nb"), 256], 192],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dd")]],
                                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("ss")]],
                                    vec![sym("k"), sym("i64"), vec![sym("shr"), sym("nb"), 5]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym(">"), sym("k"), 0],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dp"),
                                        0,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 0]
                                    ],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dp"),
                                        16,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 16]
                                    ],
                                    vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 32]],
                                    vec![sym("set!"), sym("sp"), vec![sym("ptr+"), sym("sp"), 32]],
                                    vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("nb"), 16], 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("vstore"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            sym("dp"),
                                            0,
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 0]
                                        ],
                                        vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 16]],
                                        vec![sym("set!"), sym("sp"), vec![sym("ptr+"), sym("sp"), 16]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("nb"), 8], 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), sym("dp"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                        vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 8]],
                                        vec![sym("set!"), sym("sp"), vec![sym("ptr+"), sym("sp"), 8]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("nb"), 4], 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i32"), sym("dp"), 0, vec![sym("load"), sym("i32"), sym("sp"), 0]],
                                        vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 4]],
                                        vec![sym("set!"), sym("sp"), vec![sym("ptr+"), sym("sp"), 4]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("nb"), 2], 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i16"), sym("dp"), 0, vec![sym("load"), sym("i16"), sym("sp"), 0]],
                                        vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 2]],
                                        vec![sym("set!"), sym("sp"), vec![sym("ptr+"), sym("sp"), 2]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("nb"), 1], 0],
                                    vec![sym("store"), sym("i8"), sym("dp"), 0, vec![sym("load"), sym("i8"), sym("sp"), 0]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("nb"), 0],
                                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dd")], vec![sym("i64->ptr"), sym("ss")], sym("nb")]
                            ]
                        ],
                        vec![sym("set!"), sym("dd"), vec![sym("+"), sym("dd"), sym("nb")]],
                        vec![sym("set!"), sym("ss"), sym("s2")],
                        vec![sym("set!"), sym("nb"), sym("n2")],
                        vec![sym("set!"), sym("seg"), vec![sym("-"), sym("seg"), 1]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("p"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("res")], 5]],
                        vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8]],
                        vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![
                                sym("=="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0], 248],
                                104
                            ],
                            vec![sym(">"), sym("n"), 0],
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                vec![
                                    sym("u>="),
                                    vec![sym("-"), sym("p"), sym("ns")],
                                    vec![sym("-"), vec![sym("tc-load"), sym("nursery-end")], sym("ns")]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1d_vecx_wb_slots", sym("res"), sym("n")]
                    ]
                ],
                vec![sym("ret"), sym("res")]
            ],
            vec![
                sym("routine"),
                "rt_b_vecx_append",
                vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("sub"), sym("i64")], vec![sym("sh"), sym("i64")], vec![sym("mx"), sym("i64")]],
                    vec![sym("call"), "rt_w1d_vecx_fam", sym("a")],
                    vec![
                        sym("let"),
                        vec![vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sub_b"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 0],
                                        248
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("sub_b"), sym("sub")],
                                vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("na"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 5]],
                                        8
                                    ]
                                ],
                                vec![
                                    sym("nb"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 8]
                                ],
                                vec![sym("n"), sym("i64"), vec![sym("+"), sym("na"), sym("nb")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("n"), sym("mx")],
                                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), vec![sym("shr"), sym("n"), 6], 1]]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("totb"),
                                        sym("i64"),
                                        vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), sym("sh")]], 7], -8]
                                    ],
                                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                                    vec![sym("oa"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 5]],
                                    vec![sym("ob"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 5]],
                                    vec![sym("ba"), sym("i64"), vec![sym("shl"), sym("na"), sym("sh")]],
                                    vec![sym("bb"), sym("i64"), vec![sym("shl"), sym("nb"), sym("sh")]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("pp"),
                                    0,
                                    vec![sym("or"), vec![sym("shl"), sym("totb"), 8], sym("sub")]
                                ],
                                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("sub"), 104], vec![sym(">"), sym("n"), 0]],
                                    vec![sym("store"), sym("i64"), sym("pp"), vec![sym("-"), sym("totb"), 8], 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u<"), vec![sym("-"), sym("ba"), 256], 192],
                                        vec![sym("u<"), vec![sym("-"), sym("bb"), 256], 192]
                                    ],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_vecx_fin",
                                        vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]],
                                        vec![sym("+"), sym("oa"), 16],
                                        sym("ba"),
                                        vec![sym("+"), sym("ob"), 16],
                                        sym("bb")
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("ba"), 0],
                                            vec![
                                                sym("memcpy"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]],
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("oa"), 16]],
                                                sym("ba")
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("bb"), 0],
                                            vec![
                                                sym("memcpy"),
                                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("p"), 16], sym("ba")]],
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("ob"), 16]],
                                                sym("bb")
                                            ]
                                        ]
                                    ]
                                ],
                                sym("__wb_ret__")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            cons(
                sym("__wb_ret__"),
                xa_air_rt_w1d_vecx_wb_ret(vec![sym("and"), vec![sym("=="), sym("sub"), 104], vec![sym(">"), sym("n"), 0]])
            )
        ]
    )
}

/// Part 2 of the family-polymorphic vector bundle: `vec-push` with exact family element conversion and barriers.
// local
fn xa_air_rt_w1d_vecx_part_02() -> Val {
    xa_air_rt_pal_ffi_sub(
        vec![
            vec![
                sym("routine"),
                "rt_b_vecx_push",
                vec![vec![sym("v"), sym("val")], vec![sym("x"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("sub"), sym("i64")], vec![sym("sh"), sym("i64")], vec![sym("mx"), sym("i64")]],
                    vec![sym("call"), "rt_w1d_vecx_fam", sym("v")],
                    vec![
                        sym("let"),
                        vec![vec![sym("lane"), sym("i64"), 0]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 136],
                            vec![sym("set!"), sym("lane"), vec![sym("call"), "rt_w1d_val_to_i64", sym("x")]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 56],
                                vec![
                                    sym("set!"),
                                    sym("lane"),
                                    vec![sym("f64->bits"), vec![sym("call"), "rt_w1d_val_to_f64", sym("x")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 88],
                                    vec![
                                        sym("set!"),
                                        sym("lane"),
                                        vec![sym("zext"), sym("i64"), vec![sym("call"), "rt_w1d_val_to_f32_bits", sym("x")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sub"), 184],
                                        vec![sym("set!"), sym("lane"), vec![sym("call"), "rt_w1d_val_to_i32", sym("x")]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("sub"), 248],
                                            vec![sym("set!"), sym("lane"), vec![sym("call"), "rt_w1d_val_to_u8", sym("x")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("nv"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                        8
                                    ]
                                ],
                                vec![sym("n"), sym("i64"), vec![sym("+"), sym("nv"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("n"), sym("mx")],
                                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), vec![sym("shr"), sym("n"), 6], 1]]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("totb"),
                                        sym("i64"),
                                        vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), sym("sh")]], 7], -8]
                                    ],
                                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                                    vec![sym("ov"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                    vec![sym("bv"), sym("i64"), vec![sym("shl"), sym("nv"), sym("sh")]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("pp"),
                                    0,
                                    vec![sym("or"), vec![sym("shl"), sym("totb"), 8], sym("sub")]
                                ],
                                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("sub"), 104],
                                    vec![sym("store"), sym("i64"), sym("pp"), vec![sym("-"), sym("totb"), 8], 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 104],
                                    vec![sym("storex"), sym("val"), sym("pp"), sym("nv"), 8, 16, sym("x")],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sh"), 3],
                                        vec![sym("storex"), sym("i64"), sym("pp"), sym("nv"), 8, 16, sym("lane")],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("sh"), 2],
                                            vec![
                                                sym("storex"),
                                                sym("i32"),
                                                sym("pp"),
                                                sym("nv"),
                                                4,
                                                16,
                                                vec![sym("trunc"), sym("i32"), sym("lane")]
                                            ],
                                            vec![
                                                sym("storex"),
                                                sym("i8"),
                                                sym("pp"),
                                                sym("nv"),
                                                1,
                                                16,
                                                vec![sym("trunc"), sym("i8"), sym("lane")]
                                            ]
                                        ]
                                    ]
                                ],
                                sym("__cp1__"),
                                sym("__wb_ret__")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            cons(sym("__cp1__"), xa_air_rt_w1d_vecx_copy1(vec![sym("+"), sym("ov"), 16], sym("bv"))),
            cons(sym("__wb_ret__"), xa_air_rt_w1d_vecx_wb_ret(vec![sym("=="), sym("sub"), 104]))
        ]
    )
}

/// Part 3 of the family-polymorphic vector bundle: `vec-sub` and thin tail-calling `vec-take`, `vec-drop`, `vec-tail`.
// local
fn xa_air_rt_w1d_vecx_part_03() -> Val {
    xa_append_fast(
        xa_air_rt_pal_ffi_sub(
            vec![
                vec![
                    sym("routine"),
                    "rt_b_vecx_sub",
                    vec![vec![sym("v"), sym("val")], vec![sym("lo_v"), sym("val")], vec![sym("hi_v"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("sub"), sym("i64")], vec![sym("sh"), sym("i64")], vec![sym("mx"), sym("i64")]],
                        vec![sym("call"), "rt_w1d_vecx_fam", sym("v")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("wlo"), sym("i64"), vec![sym("val->i64"), sym("lo_v")]],
                                vec![sym("whi"), sym("i64"), vec![sym("val->i64"), sym("hi_v")]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), vec![sym("and"), sym("wlo"), 7], 0],
                                    vec![sym("!="), vec![sym("and"), sym("whi"), 7], 0]
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("lo"), sym("i64"), vec![sym("sar"), sym("wlo"), 3]],
                                    vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("whi"), 3]],
                                    vec![
                                        sym("nv"),
                                        sym("i64"),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                            8
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("<"), sym("lo"), 0],
                                        vec![sym(">"), sym("lo"), sym("hi")],
                                        vec![sym(">"), sym("hi"), sym("nv")]
                                    ],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("n"), sym("i64"), vec![sym("-"), sym("hi"), sym("lo")]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), sym("n"), sym("mx")],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), vec![sym("shr"), sym("n"), 6], 1]]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("totb"),
                                                sym("i64"),
                                                vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), sym("sh")]], 7], -8]
                                            ],
                                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                                            vec![sym("ov"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                            vec![sym("nb"), sym("i64"), vec![sym("shl"), sym("n"), sym("sh")]]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("pp"),
                                            0,
                                            vec![sym("or"), vec![sym("shl"), sym("totb"), 8], sym("sub")]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym("!="), sym("sub"), 104], vec![sym(">"), sym("n"), 0]],
                                            vec![sym("store"), sym("i64"), sym("pp"), vec![sym("-"), sym("totb"), 8], 0]
                                        ],
                                        sym("__cp1__"),
                                        sym("__wb_ret__")
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_b_vecx_take",
                    vec![vec![sym("v"), sym("val")], vec![sym("k"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![sym("tailcall"), "rt_b_vecx_sub", sym("v"), vec![sym("fix-word"), 0], sym("k")]
                ]
            ],
            vec![
                cons(
                    sym("__cp1__"),
                    xa_air_rt_w1d_vecx_copy1(vec![sym("+"), vec![sym("+"), sym("ov"), 16], vec![sym("shl"), sym("lo"), sym("sh")]], sym("nb"))
                ),
                cons(
                    sym("__wb_ret__"),
                    xa_air_rt_w1d_vecx_wb_ret(vec![sym("and"), vec![sym("=="), sym("sub"), 104], vec![sym(">"), sym("n"), 0]])
                )
            ]
        ),
        xa_air_rt_sub_rows(
            vec![
                sym("routine"),
                sym("__nm__"),
                sym("__params__"),
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("wv"), 7], 5],
                        vec![sym("tailcall"), "rt_err_type_val"]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sub"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wv"), 5]], 0],
                                    248
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("sub"), 104],
                                vec![sym("=="), sym("sub"), 136],
                                vec![sym("=="), sym("sub"), 56],
                                vec![sym("=="), sym("sub"), 88],
                                vec![sym("=="), sym("sub"), 184],
                                vec![sym("=="), sym("sub"), 248]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_b_vecx_sub",
                                sym("v"),
                                sym("__lo__"),
                                vec![
                                    sym("fix-word"),
                                    vec![
                                        sym("shl"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wv"), 5]], 8],
                                        3
                                    ]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_err_type_val"]
                        ]
                    ]
                ]
            ],
            vec![sym("__nm__"), sym("__params__"), sym("__lo__")],
            vec![
                vec!["rt_b_vecx_drop", vec![vec![sym("v"), sym("val")], vec![sym("k"), sym("val")]], sym("k")],
                vec!["rt_b_vecx_tail", vec![vec![sym("v"), sym("val")]], vec![sym("fix-word"), 8]]
            ],
            None
        )
    )
}

/// Assembles the Wave-T21 Pillar C family-polymorphic vector routines merged via xa-air-rt-w1d-vec-make-routines.
// local
fn xa_air_rt_w1d_vecx_routines() -> Val {
    let __th_1 = xa_air_rt_w1d_vecx_part_03();
    let __th_2 = xa_append_fast(xa_air_rt_w1d_vecx_part_02(), __th_1);
    xa_append_fast(xa_air_rt_w1d_vecx_part_01(), __th_2)
}

/// Splat rows of the vector classifier (34, 1, 39, 2 and 62 at 32-byte strides): the SSE2 and NEON kernels read the
/// first 16 bytes of a row and the AVX2 kernel all 32.
pub fn xa_air_rt_w1d_html_data() -> Val {
    vec![vec![sym("data"), "rt_d_simd_html", "raw", xa_air_rt_w1d_splats32_rev(vec![62, 2, 39, 1, 34], None)]]
}

/// Emits the vector HTML special-byte classifier expression for vector variable `v`.
// local
fn xa_air_rt_w1d_html_cls(v: Val) -> Val {
    xa_air_rt_pal_ffi_sub(
        vec![
            sym("vor"),
            vec![sym("veq"), sym("__v__"), sym("k34")],
            vec![
                sym("vor"),
                vec![sym("veq"), vec![sym("vor"), sym("__v__"), sym("k1")], sym("k39")],
                vec![sym("veq"), vec![sym("vor"), sym("__v__"), sym("k2")], sym("k62")]
            ]
        ],
        vec![cons(sym("__v__"), v)]
    )
}

/// Emits the 6 `let*` bindings loading the HTML splat table rows at vector width `w` (16 or 32).
// local
fn xa_air_rt_w1d_html_splats(w: Val) -> Val {
    xa_air_rt_pal_ffi_sub(
        vec![
            vec![
                sym("tb"),
                sym("ptr"),
                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_simd_html"]]]
            ],
            vec![
                sym("k34"),
                vec![sym("vec"), sym("i8"), sym("__w__")],
                vec![sym("vload"), vec![sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 0]
            ],
            vec![
                sym("k1"),
                vec![sym("vec"), sym("i8"), sym("__w__")],
                vec![sym("vload"), vec![sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 32]
            ],
            vec![
                sym("k39"),
                vec![sym("vec"), sym("i8"), sym("__w__")],
                vec![sym("vload"), vec![sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 64]
            ],
            vec![
                sym("k2"),
                vec![sym("vec"), sym("i8"), sym("__w__")],
                vec![sym("vload"), vec![sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 96]
            ],
            vec![
                sym("k62"),
                vec![sym("vec"), sym("i8"), sym("__w__")],
                vec![sym("vload"), vec![sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 128]
            ]
        ],
        vec![cons(sym("__w__"), w)]
    )
}

/// Emits the 8-byte SWAR HTML special-byte test `let*` block for word expression `wexpr` and trailing forms `tail`.
// local
fn xa_air_rt_w1d_html_swar(wexpr: Val, tail_2: Val) -> Val {
    cons(
        sym("let*"),
        cons(
            xa_air_rt_pal_ffi_sub(
                vec![
                    vec![sym("w"), sym("i64"), sym("__wexpr__")],
                    vec![sym("x1"), sym("i64"), vec![sym("xor"), sym("w"), 2459565876494606882]],
                    vec![
                        sym("x2"),
                        sym("i64"),
                        vec![sym("xor"), vec![sym("or"), sym("w"), sym("ones")], 2821266740684990247]
                    ],
                    vec![
                        sym("x3"),
                        sym("i64"),
                        vec![sym("xor"), vec![sym("or"), sym("w"), 144680345676153346], 4485090715960753726]
                    ],
                    vec![
                        sym("hz"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("and"), vec![sym("-"), sym("x1"), sym("ones")], vec![sym("xor"), sym("x1"), -1]],
                                vec![
                                    sym("or"),
                                    vec![sym("and"), vec![sym("-"), sym("x2"), sym("ones")], vec![sym("xor"), sym("x2"), -1]],
                                    vec![sym("and"), vec![sym("-"), sym("x3"), sym("ones")], vec![sym("xor"), sym("x3"), -1]]
                                ]
                            ],
                            sym("highs")
                        ]
                    ]
                ],
                vec![cons(sym("__wexpr__"), wexpr)]
            ),
            cons(
                vec![
                    sym("if"),
                    vec![sym("!="), sym("hz"), 0],
                    vec![
                        sym("ret"),
                        vec![
                            sym("fix-word"),
                            vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("shr"), vec![sym("ctz"), sym("hz")], 3]], 3]
                        ]
                    ]
                ],
                tail_2
            )
        )
    )
}

/// Entry, full checks and the SWAR word scan of bytes-find-html-special.
// local
fn xa_air_rt_w1d_html_scan_a() -> Val {
    xa_air_rt_pal_ffi_sub(
        vec![
            vec![
                sym("routine"),
                "rt_b_bytes_find_html_special",
                vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                        vec![sym("wstart"), sym("i64"), vec![sym("val->i64"), sym("start")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("or"), vec![sym("+"), sym("ws"), 6], sym("wstart")], 7],
                                0
                            ],
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_html_special_full",
                            vec![sym("i64->val"), sym("ws")],
                            vec![sym("i64->val"), sym("wstart")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("pos"), sym("i64"), vec![sym("sar"), sym("wstart"), 3]],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("pos"), sym("slen")],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("pos"), 0],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_html_special_full",
                                    vec![sym("i64->val"), sym("ws")],
                                    vec![sym("i64->val"), sym("wstart")]
                                ],
                                vec![sym("ret"), vec![sym("i64->val"), -8]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 14]]]],
                            vec![
                                sym("if"),
                                vec![sym(">"), vec![sym("+"), sym("pos"), 16], sym("slen")],
                                vec![sym("tailcall"), "rt_w1d_html_special_words", sym("sp"), sym("pos"), sym("slen")]
                            ],
                            vec![
                                sym("impl"),
                                vec![
                                    sym("x86-64"),
                                    vec![
                                        sym("let*"),
                                        sym("__splats16_entry__"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("m"), 0],
                                            vec![
                                                sym("ret"),
                                                vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m")]], 3]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), vec![sym("+"), sym("p2"), 16], sym("slen")],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym(">="), sym("p2"), sym("slen")],
                                                    vec![sym("ret"), vec![sym("i64->val"), -8]]
                                                ],
                                                vec![
                                                    sym("let*"),
                                                    vec![
                                                        vec![sym("last"), sym("i64"), vec![sym("-"), sym("slen"), 16]],
                                                        vec![
                                                            sym("w"),
                                                            vec![sym("vec"), sym("i8"), 16],
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("last")]
                                                        ],
                                                        vec![sym("m2"), sym("i64"), vec![sym("vmask"), sym("__clsw__")]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), sym("m2"), 0],
                                                        vec![
                                                            sym("ret"),
                                                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("last"), vec![sym("ctz"), sym("m2")]], 3]]
                                                        ]
                                                    ],
                                                    vec![sym("ret"), vec![sym("i64->val"), -8]]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym(">="), vec![sym("-"), sym("slen"), sym("p2")], 64],
                                                vec![
                                                    sym("!="),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                                    0
                                                ]
                                            ],
                                            vec![sym("tailcall"), "rt_w1x_html_special_avx", sym("sp"), sym("p2"), sym("slen")]
                                        ],
                                        vec![sym("tailcall"), "rt_w1x_html_special_sse", sym("sp"), sym("p2"), sym("slen")]
                                    ]
                                ],
                                vec![
                                    sym("aarch64"),
                                    vec![sym("tailcall"), "rt_w1x_html_special_sse", sym("sp"), sym("pos"), sym("slen")]
                                ],
                                vec![
                                    sym("portable"),
                                    vec![sym("tailcall"), "rt_w1d_html_special_words", sym("sp"), sym("pos"), sym("slen")]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_w1d_html_special_full",
                vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                        vec![sym("wstart"), sym("i64"), vec![sym("val->i64"), sym("start")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("wstart"), 7], 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("pos"), sym("i64"), vec![sym("sar"), sym("wstart"), 3]],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("pos"), 0], vec![sym("set!"), sym("pos"), 0]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("pos"), sym("slen")],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                                vec![sym("ret"), vec![sym("i64->val"), -8]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("tailcall"),
                                "rt_b_bytes_find_html_special",
                                vec![sym("i64->val"), sym("ws")],
                                vec![sym("i64->val"), vec![sym("shl"), sym("pos"), 3]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 14]]],
                                vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                                vec![
                                    sym("f"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0]
                                ],
                                vec![sym("p0"), sym("i64"), sym("pos")],
                                vec![sym("lim"), sym("i64"), sym("slen")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("f"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                                    vec![sym("ret"), vec![sym("i64->val"), -8]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("<="), sym("f"), 1048576],
                                    vec![sym("<"), vec![sym("+"), sym("p0"), vec![sym("shl"), sym("f"), 6]], sym("slen")]
                                ],
                                vec![sym("set!"), sym("lim"), vec![sym("+"), sym("p0"), vec![sym("shl"), sym("f"), 6]]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("pos"), sym("lim")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("b"),
                                            sym("i64"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("u<"), sym("b"), 64],
                                            vec![sym("!="), vec![sym("and"), vec![sym("shr"), 5764608364847824896, sym("b")], 1], 0]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("call-void"),
                                                "rt_w1d_sb_charge",
                                                vec![sym("+"), 1, vec![sym("shr"), vec![sym("-"), sym("pos"), sym("p0")], 6]]
                                            ],
                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("lim"), sym("slen")],
                                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("f"), 1]],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_sb_charge",
                                    vec![sym("+"), 1, vec![sym("shr"), vec![sym("-"), sym("slen"), sym("p0")], 6]]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), -8]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_w1d_html_special_words",
                vec![vec![sym("sp"), sym("ptr")], vec![sym("pos"), sym("i64")], vec![sym("slen"), sym("i64")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ones"), sym("i64"), 72340172838076673],
                        vec![sym("highs"), sym("i64"), -9187201950435737472]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<="), vec![sym("+"), sym("pos"), 8], sym("slen")],
                        sym("__swar1__"),
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 8]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("pos"), sym("slen")],
                        vec![sym("ret"), vec![sym("i64->val"), -8]]
                    ],
                    vec![sym("if"), vec![sym(">="), sym("slen"), 8], sym("__swar2__")],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("pos"), sym("slen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("b"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("u<"), sym("b"), 64],
                                    vec![sym("!="), vec![sym("and"), vec![sym("shr"), 5764608364847824896, sym("b")], 1], 0]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                            ]
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), -8]]
                ]
            ]
        ],
        vec![
            cons(
                sym("__splats16_entry__"),
                xa_append_fast(
                    xa_air_rt_w1d_html_splats(16),
                    vec![
                        vec![
                            sym("v"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                        ],
                        vec![sym("m"), sym("i64"), vec![sym("vmask"), xa_air_rt_w1d_html_cls(sym("v"))]],
                        vec![sym("p2"), sym("i64"), vec![sym("+"), sym("pos"), 16]]
                    ]
                )
            ),
            cons(sym("__clsw__"), xa_air_rt_w1d_html_cls(sym("w"))),
            cons(
                sym("__swar1__"),
                xa_air_rt_w1d_html_swar(vec![sym("load"), sym("i64"), sym("sp"), sym("pos")], None)
            ),
            cons(
                sym("__swar2__"),
                xa_air_rt_w1d_html_swar(vec![
                    sym("shr"),
                    vec![sym("load"), sym("i64"), sym("sp"), vec![sym("-"), sym("slen"), 8]],
                    vec![sym("shl"), vec![sym("-"), vec![sym("+"), sym("pos"), 8], sym("slen")], 3]
                ], vec![vec![sym("ret"), vec![sym("i64->val"), -8]]])
            )
        ]
    )
}

/// Emits the x86-64 vector scan `let*` body for `rt_w1x_html_special_sse` (w=16) and `rt_w1x_html_special_avx` (w=32).
// local
fn xa_air_rt_w1d_html_x64_body(w: Val, w2: Val, vz: Val) -> Val {
    let hit_pos = if al_truthy(&(vz)) {
        vec![
            sym("progn"),
            vec![sym("vzeroupper")],
            vec![
                sym("ret"),
                vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m")]], 3]]
            ]
        ]
    } else {
        vec![
            sym("ret"),
            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m")]], 3]]
        ]
    };
    let hit_last = if al_truthy(&(vz)) {
        vec![
            sym("progn"),
            vec![sym("vzeroupper")],
            vec![
                sym("ret"),
                vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("last"), vec![sym("ctz"), sym("m")]], 3]]
            ]
        ]
    } else {
        vec![
            sym("ret"),
            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("last"), vec![sym("ctz"), sym("m")]], 3]]
        ]
    };
    cons(
        sym("let*"),
        cons(
            xa_air_rt_w1d_html_splats(w),
            xa_append_fast(
                xa_air_rt_pal_ffi_sub(
                    vec![
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("pos"), sym("__w2__")], sym("slen")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("v0"),
                                        vec![sym("vec"), sym("i8"), sym("__w__")],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), sym("__w__")], sym("sp"), sym("pos")]
                                    ],
                                    vec![
                                        sym("v1"),
                                        vec![sym("vec"), sym("i8"), sym("__w__")],
                                        vec![
                                            sym("vload"),
                                            vec![sym("vec"), sym("i8"), sym("__w__")],
                                            sym("sp"),
                                            vec![sym("+"), sym("pos"), sym("__w__")]
                                        ]
                                    ],
                                    vec![
                                        sym("m"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            vec![sym("vmask"), sym("__c0__")],
                                            vec![sym("shl"), vec![sym("vmask"), sym("__c1__")], sym("__w__")]
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("!="), sym("m"), 0], sym("__hpos__")]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), sym("__w2__")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), vec![sym("+"), sym("pos"), sym("__w__")], sym("slen")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("v"),
                                        vec![sym("vec"), sym("i8"), sym("__w__")],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), sym("__w__")], sym("sp"), sym("pos")]
                                    ],
                                    vec![sym("m"), sym("i64"), vec![sym("vmask"), sym("__cv__")]]
                                ],
                                vec![sym("if"), vec![sym("!="), sym("m"), 0], sym("__hpos__")],
                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), sym("__w__")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("pos"), sym("slen")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("last"), sym("i64"), vec![sym("-"), sym("slen"), sym("__w__")]],
                                    vec![
                                        sym("hm"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_simd_hmask"]]]
                                    ],
                                    vec![
                                        sym("v"),
                                        vec![sym("vec"), sym("i8"), sym("__w__")],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), sym("__w__")], sym("sp"), sym("last")]
                                    ],
                                    vec![
                                        sym("m"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            vec![sym("vmask"), sym("__cv__")],
                                            vec![
                                                sym("load"),
                                                sym("i64"),
                                                sym("hm"),
                                                vec![sym("shl"), vec![sym("-"), sym("pos"), sym("last")], 3]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("!="), sym("m"), 0], sym("__hlast__")]
                            ]
                        ]
                    ],
                    vec![
                        cons(sym("__w__"), w),
                        cons(sym("__w2__"), w2),
                        cons(sym("__c0__"), xa_air_rt_w1d_html_cls(sym("v0"))),
                        cons(sym("__c1__"), xa_air_rt_w1d_html_cls(sym("v1"))),
                        cons(sym("__cv__"), xa_air_rt_w1d_html_cls(sym("v"))),
                        cons(sym("__hpos__"), hit_pos),
                        cons(sym("__hlast__"), hit_last)
                    ]
                ),
                if al_truthy(&(vz)) {
                    vec![vec![sym("vzeroupper")], vec![sym("ret"), vec![sym("i64->val"), -8]]]
                } else {
                    vec![vec![sym("ret"), vec![sym("i64->val"), -8]]]
                }
            )
        )
    )
}

/// The 16-byte and AVX2 vector kernels of bytes-find-html-special.
// local
fn xa_air_rt_w1d_html_scan_b() -> Val {
    xa_air_rt_pal_ffi_sub(
        vec![
            vec![
                sym("routine"),
                "rt_w1x_html_special_sse",
                vec![vec![sym("sp"), sym("ptr")], vec![sym("pos"), sym("i64")], vec![sym("slen"), sym("i64")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("impl"),
                    vec![sym("x86-64"), sym("__sse_x64__")],
                    vec![
                        sym("aarch64"),
                        vec![
                            sym("let*"),
                            sym("__splats16__"),
                            vec![
                                sym("while"),
                                vec![sym("<="), vec![sym("+"), sym("pos"), 32], sym("slen")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("v0"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                        ],
                                        vec![
                                            sym("v1"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("+"), sym("pos"), 16]]
                                        ],
                                        vec![sym("e0"), vec![sym("vec"), sym("i8"), 16], sym("__c0__")],
                                        vec![sym("e1"), vec![sym("vec"), sym("i8"), 16], sym("__c1__")]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("vred"), sym("min"), vec![sym("vor"), sym("e0"), sym("e1")]], 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("m0"), sym("i64"), vec![sym("vmask"), sym("e0")]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("m0"), 0],
                                                vec![
                                                    sym("ret"),
                                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m0")]], 3]]
                                                ]
                                            ],
                                            vec![
                                                sym("ret"),
                                                vec![
                                                    sym("fix-word"),
                                                    vec![
                                                        sym("shl"),
                                                        vec![sym("+"), vec![sym("+"), sym("pos"), 16], vec![sym("ctz"), vec![sym("vmask"), sym("e1")]]],
                                                        3
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 32]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("slen")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("v"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                        ],
                                        vec![sym("e"), vec![sym("vec"), sym("i8"), 16], sym("__cv__")]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("vred"), sym("min"), sym("e")], 0],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("fix-word"),
                                                vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), vec![sym("vmask"), sym("e")]]], 3]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("pos"), sym("slen")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("last"), sym("i64"), vec![sym("-"), sym("slen"), 16]],
                                        vec![
                                            sym("hm"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_simd_hmask"]]]
                                        ],
                                        vec![
                                            sym("v"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("last")]
                                        ],
                                        vec![
                                            sym("m"),
                                            sym("i64"),
                                            vec![
                                                sym("and"),
                                                vec![sym("vmask"), sym("__cv__")],
                                                vec![
                                                    sym("load"),
                                                    sym("i64"),
                                                    sym("hm"),
                                                    vec![sym("shl"), vec![sym("-"), sym("pos"), sym("last")], 3]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("m"), 0],
                                        vec![
                                            sym("ret"),
                                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("last"), vec![sym("ctz"), sym("m")]], 3]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), -8]]
                        ]
                    ],
                    vec![
                        sym("portable"),
                        vec![sym("tailcall"), "rt_w1d_html_special_words", sym("sp"), sym("pos"), sym("slen")]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_w1x_html_special_avx",
                vec![vec![sym("sp"), sym("ptr")], vec![sym("pos"), sym("i64")], vec![sym("slen"), sym("i64")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("impl"),
                    vec![sym("x86-64"), sym("__avx_x64__")],
                    vec![
                        sym("windows"),
                        vec![sym("tailcall"), "rt_w1x_html_special_sse", sym("sp"), sym("pos"), sym("slen")]
                    ],
                    vec![
                        sym("portable"),
                        vec![sym("tailcall"), "rt_w1x_html_special_sse", sym("sp"), sym("pos"), sym("slen")]
                    ]
                ]
            ]
        ],
        vec![
            cons(sym("__sse_x64__"), xa_air_rt_w1d_html_x64_body(16, 32, None)),
            cons(sym("__avx_x64__"), xa_air_rt_w1d_html_x64_body(32, 64, 1)),
            cons(sym("__splats16__"), xa_air_rt_w1d_html_splats(16)),
            cons(sym("__c0__"), xa_air_rt_w1d_html_cls(sym("v0"))),
            cons(sym("__c1__"), xa_air_rt_w1d_html_cls(sym("v1"))),
            cons(sym("__cv__"), xa_air_rt_w1d_html_cls(sym("v")))
        ]
    )
}

/// Returns the bytes-find-html-special routines (entry, full checks, SWAR word scan, 16-byte and AVX2 kernels).
pub fn xa_air_rt_w1d_html_scan_routines() -> Val {
    xa_air_rt_w1d_concat(vec![xa_air_rt_w1d_html_scan_a(), xa_air_rt_w1d_html_scan_b()])
}

