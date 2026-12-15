// [Alien pure view (rust) | 60 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Map natural 8x8 index (0..63) to JPEG zigzag index (0..63) for the read-only FDCT table.
// local
fn xa_air_rt_w1r5_n2z_one(nat: Val) -> Val {
    let r = (nat >> 3);
    let c = (nat & 7);
    let s = al_wrap((r + c));
    if (s <= 7) {
        let tri = (al_wrap((s * al_wrap((s + 1)))) >> 1);
        if ((s & 1) == 0) {
            al_wrap((tri + c))
        } else {
            al_wrap((tri + r))
        }
    } else {
        let s2 = al_wrap((14 - s));
        let tri = al_wrap((64 - (al_wrap((al_wrap((s2 + 1)) * al_wrap((s2 + 2)))) >> 1)));
        if ((s & 1) == 0) {
            al_wrap((tri + al_wrap((c - al_wrap((s - 7))))))
        } else {
            al_wrap((tri + al_wrap((r - al_wrap((s - 7))))))
        }
    }
}

/// Append 64-byte nat->zz table onto reversed accumulator acc (occupies bytes 1024..1087 of rt_d_w1r5_qrecip).
// local
fn xa_air_rt_w1r5_n2z_loop(i: Val, acc: Val) -> Val {
    if (i >= 64) {
        reverse(acc)
    } else {
        xa_air_rt_w1r5_n2z_loop(al_wrap((i + 1)), cons(xa_air_rt_w1r5_n2z_one(i), acc))
    }
}

/// Build 256-entry LE u32 table of exact 24-bit reciprocals ((1 << 24) + q - 1) / q for q=1..255 (entry 0 = 0),
/// followed by 64-byte nat->zz lookup table at byte offset 1024.
// local
fn xa_air_rt_w1r5_qrecip_loop(q: Val, acc: Val) -> Val {
    if (q >= 256) {
        xa_air_rt_w1r5_n2z_loop(0, acc)
    } else {
        let r = (if (q == 0) { 0 } else { al_div(al_wrap((16777215 + q)), q) });
        xa_air_rt_w1r5_qrecip_loop(al_wrap((q + 1)), xa_macho_push_u32(r, acc))
    }
}

/// Returns the 1088-byte read-only FDCT table (1024B 24-bit reciprocals + 64B nat->zz at offset 1024).
pub fn xa_air_rt_w1r5_qrecip_bytes() -> Val {
    xa_air_rt_w1r5_qrecip_loop(0, None)
}

/// Clone an i64-vec (charging sandbox copy fuel when sb == 2) keeping dst GC-rooted across rt_alloc.
// local
fn xa_air_rt_w1r5_clone_i64v_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1f_clone_i64v",
        vec![vec![sym("dst"), sym("val")], vec![sym("dlen"), sym("i64")], vec![sym("sb"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("total"),
                    sym("i64"),
                    vec![sym("and"), vec![sym("+"), vec![sym("shl"), sym("dlen"), 3], 23], -8]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("sb"), 2],
                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("shr"), sym("total"), 6]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("obj"), sym("i64"), vec![sym("call"), "rt_alloc", sym("total")]],
                    vec![sym("dsrc"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("dst")], 5]]
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 8]],
                    vec![sym("i64->ptr"), vec![sym("+"), sym("dsrc"), 8]],
                    vec![sym("-"), sym("total"), 8]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("obj")],
                    0,
                    vec![sym("or"), vec![sym("shl"), sym("total"), 8], 136]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("obj"), 5]]]
            ]
        ]
    ]
}

/// Hardware leaf stubs for all 5 R5 codec builtins (return 0 when not overridden by target SIMD leaf).
// local
fn xa_air_rt_w1r5_hw_stubs() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_r5_png_unfilter_hw",
            vec![
                vec![sym("fbm"), sym("i64")],
                vec![sym("dp"), sym("i64")],
                vec![sym("rp"), sym("i64")],
                vec![sym("pp"), sym("i64")],
                vec![sym("rb"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_r5_media_ext_hw",
            vec![
                vec![sym("fbm"), sym("i64")],
                vec![sym("dp"), sym("i64")],
                vec![sym("rp"), sym("i64")],
                vec![sym("pp"), sym("i64")],
                vec![sym("rb"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_r5_inflate_hw",
            vec![
                vec![sym("fbm"), sym("i64")],
                vec![sym("dp"), sym("i64")],
                vec![sym("rp"), sym("i64")],
                vec![sym("pp"), sym("i64")],
                vec![sym("rb"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_r5_color_hw",
            vec![
                vec![sym("fbm"), sym("i64")],
                vec![sym("dp"), sym("i64")],
                vec![sym("rp"), sym("i64")],
                vec![sym("pp"), sym("i64")],
                vec![sym("rb"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_r5_jdec_hw",
            vec![
                vec![sym("fbm"), sym("i64")],
                vec![sym("dp"), sym("i64")],
                vec![sym("rp"), sym("i64")],
                vec![sym("pp"), sym("i64")],
                vec![sym("rb"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_r5_jenc_hw",
            vec![
                vec![sym("fbm"), sym("i64")],
                vec![sym("dp"), sym("i64")],
                vec![sym("rp"), sym("i64")],
                vec![sym("pp"), sym("i64")],
                vec![sym("rb"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_r5_vp8l_xform_hw",
            vec![
                vec![sym("opm"), sym("i64")],
                vec![sym("dp"), sym("i64")],
                vec![sym("pp"), sym("i64")],
                vec![sym("px"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_r5_idct8x8_hw",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("stride4"), sym("i64")],
                vec![sym("cp"), sym("i64")],
                vec![sym("mode"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_r5_fdct8x8_hw",
            vec![
                vec![sym("wsp"), sym("i64")],
                vec![sym("coff"), sym("i64")],
                vec![sym("sp"), sym("i64")],
                vec![sym("stride"), sym("i64")],
                vec![sym("qp"), sym("i64")],
                vec![sym("rtab"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_r5_vp8_lpf_hw",
            vec![
                vec![sym("mcm"), sym("i64")],
                vec![sym("dp"), sym("i64")],
                vec![sym("stride"), sym("i64")],
                vec![sym("blh"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            vec![sym("ret"), 0]
        ]
    ]
}

/// Portable exact scalar PNG row unfilter starting at byte index `start` (filter 0/1/5/6 never touch pp).
// local
fn xa_air_rt_w1r5_png_sw_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_png_unfilter_sw",
        vec![
            vec![sym("flt"), sym("i64")],
            vec![sym("bpp"), sym("i64")],
            vec![sym("dp"), sym("i64")],
            vec![sym("rp"), sym("i64")],
            vec![sym("pp"), sym("i64")],
            vec![sym("rb"), sym("i64")],
            vec![sym("start"), sym("i64")]
        ],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("i"), sym("i64"), sym("start")]],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("rb")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("x"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], sym("i")]
                            ]
                        ],
                        vec![sym("r"), sym("i64"), sym("x")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("flt"), 1], vec![sym("=="), sym("flt"), 6]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("i"), sym("bpp")],
                            vec![
                                sym("set!"),
                                sym("r"),
                                vec![
                                    sym("+"),
                                    sym("x"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("dp")], vec![sym("-"), sym("i"), sym("bpp")]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("flt"), 2],
                            vec![
                                sym("set!"),
                                sym("r"),
                                vec![
                                    sym("+"),
                                    sym("x"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], sym("i")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("flt"), 3],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("lf"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![sym(">="), sym("i"), sym("bpp")],
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("dp")], vec![sym("-"), sym("i"), sym("bpp")]]
                                                ],
                                                0
                                            ]
                                        ],
                                        vec![
                                            sym("up"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], sym("i")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("r"),
                                        vec![sym("+"), sym("x"), vec![sym("shr"), vec![sym("+"), sym("lf"), sym("up")], 1]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("flt"), 5],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("i"), sym("bpp")],
                                        vec![
                                            sym("set!"),
                                            sym("r"),
                                            vec![
                                                sym("+"),
                                                sym("x"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("dp")], vec![sym("-"), sym("i"), sym("bpp")]]
                                                    ],
                                                    1
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("flt"), 4],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("lf"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym(">="), sym("i"), sym("bpp")],
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("dp")], vec![sym("-"), sym("i"), sym("bpp")]]
                                                        ],
                                                        0
                                                    ]
                                                ],
                                                vec![
                                                    sym("up"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], sym("i")]
                                                    ]
                                                ],
                                                vec![
                                                    sym("ul"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym(">="), sym("i"), sym("bpp")],
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("-"), sym("i"), sym("bpp")]]
                                                        ],
                                                        0
                                                    ]
                                                ],
                                                vec![sym("p"), sym("i64"), vec![sym("-"), vec![sym("+"), sym("lf"), sym("up")], sym("ul")]],
                                                vec![sym("da"), sym("i64"), vec![sym("-"), sym("p"), sym("lf")]],
                                                vec![
                                                    sym("pa"),
                                                    sym("i64"),
                                                    vec![sym("if"), vec![sym("<"), sym("da"), 0], vec![sym("-"), 0, sym("da")], sym("da")]
                                                ],
                                                vec![sym("db"), sym("i64"), vec![sym("-"), sym("p"), sym("up")]],
                                                vec![
                                                    sym("pb"),
                                                    sym("i64"),
                                                    vec![sym("if"), vec![sym("<"), sym("db"), 0], vec![sym("-"), 0, sym("db")], sym("db")]
                                                ],
                                                vec![sym("dc"), sym("i64"), vec![sym("-"), sym("p"), sym("ul")]],
                                                vec![
                                                    sym("pc"),
                                                    sym("i64"),
                                                    vec![sym("if"), vec![sym("<"), sym("dc"), 0], vec![sym("-"), 0, sym("dc")], sym("dc")]
                                                ],
                                                vec![
                                                    sym("pr"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("and"), vec![sym("<="), sym("pa"), sym("pb")], vec![sym("<="), sym("pa"), sym("pc")]],
                                                        sym("lf"),
                                                        vec![sym("if"), vec![sym("<="), sym("pb"), sym("pc")], sym("up"), sym("ul")]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("r"), vec![sym("+"), sym("x"), sym("pr")]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("dp")],
                        sym("i"),
                        vec![sym("trunc"), sym("i8"), sym("r")]
                    ]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ]
        ]
    ]
}

/// Portable fallback for extended media ops flt 7..8 (pal8 RGB/RGBA LUT expand) and flt 12 (i32-vec -> u8-vec pack).
/// Returns 0 on success or -1 if flt 7 encountered a negative (out-of-range) LUT entry.
// local
fn xa_air_rt_w1r5_media_ext_sw_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_media_ext_sw",
        vec![
            vec![sym("flt"), sym("i64")],
            vec![sym("bpp"), sym("i64")],
            vec![sym("dp"), sym("i64")],
            vec![sym("rp"), sym("i64")],
            vec![sym("pp"), sym("i64")],
            vec![sym("rb"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("i"), sym("i64"), 0], vec![sym("bad"), sym("i64"), 0]],
            vec![
                sym("if"),
                vec![sym("=="), sym("flt"), 7],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("rb")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("idx"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], sym("i")]
                                ]
                            ],
                            vec![
                                sym("v"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("shl"), sym("idx"), 2]]
                                ]
                            ],
                            vec![sym("o"), sym("i64"), vec![sym("*"), sym("i"), 3]]
                        ],
                        vec![sym("set!"), sym("bad"), vec![sym("or"), sym("bad"), sym("v")]],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("dp")],
                            sym("o"),
                            vec![sym("trunc"), sym("i8"), sym("v")]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("dp")],
                            vec![sym("+"), sym("o"), 1],
                            vec![sym("trunc"), sym("i8"), vec![sym("shr"), sym("v"), 8]]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("dp")],
                            vec![sym("+"), sym("o"), 2],
                            vec![sym("trunc"), sym("i8"), vec![sym("shr"), sym("v"), 16]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("flt"), 8],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("rb")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("idx"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], sym("i")]
                                    ]
                                ],
                                vec![
                                    sym("v"),
                                    sym("i32"),
                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("shl"), sym("idx"), 2]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("dp")],
                                vec![sym("shl"), sym("i"), 2],
                                sym("v")
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("flt"), 12],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("bpp"), 0], vec![sym("=="), sym("bpp"), 3]],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("dp")],
                                    vec![sym("i64->ptr"), sym("rp")],
                                    vec![sym("shl"), sym("rb"), 2]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("bpp"), 3],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("j"), sym("i64"), 2047]],
                                        vec![
                                            sym("while"),
                                            vec![sym(">="), sym("j"), 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("e0"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], vec![sym("shl"), sym("j"), 2]]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym(">="), sym("e0"), 16777216], vec![sym("<"), sym("e0"), 33554432]],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("l0"), sym("i64"), vec![sym("and"), sym("e0"), 15]]],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("<="), sym("l0"), 10],
                                                            vec![
                                                                sym("let"),
                                                                vec![
                                                                    vec![
                                                                        sym("e1"),
                                                                        sym("i64"),
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![
                                                                                sym("load"),
                                                                                sym("i32"),
                                                                                vec![sym("i64->ptr"), sym("dp")],
                                                                                vec![sym("shl"), vec![sym("shr"), sym("j"), sym("l0")], 2]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("and"), vec![sym(">="), sym("e1"), 16777216], vec![sym("<"), sym("e1"), 33554432]],
                                                                    vec![
                                                                        sym("let"),
                                                                        vec![vec![sym("tot"), sym("i64"), vec![sym("+"), sym("l0"), vec![sym("and"), sym("e1"), 15]]]],
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![sym("<="), sym("tot"), 11],
                                                                            vec![
                                                                                sym("let"),
                                                                                vec![
                                                                                    vec![
                                                                                        sym("v"),
                                                                                        sym("i64"),
                                                                                        vec![
                                                                                            sym("or"),
                                                                                            33554432,
                                                                                            vec![
                                                                                                sym("or"),
                                                                                                vec![sym("shl"), vec![sym("and"), sym("e1"), 65280], 8],
                                                                                                vec![sym("or"), vec![sym("and"), sym("e0"), 65280], sym("tot")]
                                                                                            ]
                                                                                        ]
                                                                                    ]
                                                                                ],
                                                                                vec![
                                                                                    sym("store"),
                                                                                    sym("i32"),
                                                                                    vec![sym("i64->ptr"), sym("dp")],
                                                                                    vec![sym("shl"), sym("j"), 2],
                                                                                    vec![sym("trunc"), sym("i32"), sym("v")]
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
                                            vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("rb")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("w"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("rp")], vec![sym("shl"), sym("i"), 2]]
                                            ]
                                        ],
                                        vec![sym("b0"), sym("i64"), vec![sym("and"), sym("w"), 255]],
                                        vec![sym("g0"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 8], 255]],
                                        vec![sym("r0"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 16], 255]],
                                        vec![sym("a0"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 24], 255]],
                                        vec![
                                            sym("b1"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("bpp"), 2],
                                                vec![sym("and"), vec![sym("+"), sym("b0"), sym("g0")], 255],
                                                sym("b0")
                                            ]
                                        ],
                                        vec![
                                            sym("r1"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("bpp"), 2],
                                                vec![sym("and"), vec![sym("+"), sym("r0"), sym("g0")], 255],
                                                sym("r0")
                                            ]
                                        ],
                                        vec![
                                            sym("px"),
                                            sym("i64"),
                                            vec![
                                                sym("or"),
                                                sym("r1"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("shl"), sym("g0"), 8],
                                                    vec![sym("or"), vec![sym("shl"), sym("b1"), 16], vec![sym("shl"), sym("a0"), 24]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), sym("dp")],
                                        vec![sym("shl"), sym("i"), 2],
                                        vec![sym("trunc"), sym("i32"), sym("px")]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), vec![sym("if"), vec![sym("<"), sym("bad"), 0], -1, 0]]
        ]
    ]
}

/// Checked extended media-pack dispatcher (flt 7=pal8 RGB24, 8=pal8 RGBA32, 12=i32-vec->u8-vec copy/swizzle/green).
/// Multi-row ft==0 pal8 RGB24 expander (flt=7 bpp=11): expands nrows rows in ONE call (replaces 630 Alien calls!).
// local
fn xa_air_rt_w1r5_pal8_rows_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_pal8_rows",
        vec![
            vec![sym("dst"), sym("val")],
            vec![sym("doff"), sym("i64")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff"), sym("i64")],
            vec![sym("prev"), sym("val")],
            vec![sym("nrows"), sym("i64")],
            vec![sym("rb"), sym("i64")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("rw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_err_type_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]],
                    vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                    vec![sym("rstep"), sym("i64"), vec![sym("+"), sym("rb"), 1]],
                    vec![sym("dstep"), sym("i64"), vec![sym("*"), sym("rb"), 3]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("rb"), 1],
                        vec![sym("u>"), sym("rb"), 65536],
                        vec![sym("<"), sym("nrows"), 0],
                        vec![sym("u>"), sym("nrows"), 65536],
                        vec![sym("<"), sym("plen"), 1024],
                        vec![sym("u>"), sym("doff"), sym("dlen")],
                        vec![
                            sym("u>"),
                            vec![sym("*"), sym("nrows"), sym("dstep")],
                            vec![sym("-"), sym("dlen"), sym("doff")]
                        ],
                        vec![sym("u>"), sym("roff"), sym("rlen")],
                        vec![
                            sym("u>"),
                            vec![sym("*"), sym("nrows"), sym("rstep")],
                            vec![sym("-"), sym("rlen"), sym("roff")]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![sym("if"), vec![sym("=="), sym("nrows"), 0], vec![sym("ret"), sym("dst")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sb"), 2],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        vec![sym("+"), 1, vec![sym("shr"), vec![sym("*"), sym("nrows"), sym("rb")], 4]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("in_p"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("affine"), 0],
                                    vec![sym("!="), sym("sb"), 2],
                                    vec![sym("!="), sym("dw"), sym("rw")],
                                    vec![sym("!="), sym("dw"), sym("pw")],
                                    vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("out"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        vec![
                            sym("dp"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11], sym("doff")]
                        ],
                        vec![
                            sym("rp"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11], sym("roff")]
                        ],
                        vec![sym("pp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11]],
                        vec![sym("use_hw"), sym("i64"), 0],
                        vec![sym("r"), sym("i64"), 0],
                        vec![sym("ok"), sym("i64"), 1]
                    ],
                    vec![
                        sym("impl"),
                        vec![sym("wasm32"), vec![sym("progn")]],
                        vec![sym("windows"), vec![sym("progn")]],
                        vec![
                            sym("aarch64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                vec![sym("set!"), sym("use_hw"), 1]
                            ]
                        ],
                        vec![
                            sym("portable"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 12], 0],
                                vec![sym("set!"), sym("use_hw"), 1]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("use_hw"), 1], vec![sym("<="), sym("nrows"), 65535]],
                        vec![
                            sym("let"),
                            vec![vec![sym("hd"), sym("i64"), 0]],
                            vec![
                                sym("impl"),
                                vec![sym("wasm32"), vec![sym("progn")]],
                                vec![sym("windows"), vec![sym("progn")]],
                                vec![
                                    sym("aarch64"),
                                    vec![
                                        sym("set!"),
                                        sym("hd"),
                                        vec![
                                            sym("call"),
                                            "rt_r5_media_ext_hw",
                                            vec![sym("or"), 55, vec![sym("shl"), sym("nrows"), 12]],
                                            sym("dp"),
                                            sym("rp"),
                                            sym("pp"),
                                            sym("rb")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("set!"),
                                        sym("hd"),
                                        vec![
                                            sym("call"),
                                            "rt_r5_png_unfilter_hw",
                                            vec![sym("or"), 55, vec![sym("shl"), sym("nrows"), 12]],
                                            sym("dp"),
                                            sym("rp"),
                                            sym("pp"),
                                            sym("rb")
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("hd"), sym("rb")],
                                vec![sym("ret"), sym("out")],
                                vec![
                                    sym("ret"),
                                    vec![sym("call"), "rt_b_u8_vec_make", vec![sym("i64->val"), 0], vec![sym("i64->val"), 0]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("and"), vec![sym("<"), sym("r"), sym("nrows")], vec![sym("=="), sym("ok"), 1]],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], 0]],
                                0
                            ],
                            vec![sym("set!"), sym("ok"), 0],
                            vec![
                                sym("if"),
                                vec![
                                    sym("<"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_media_ext_sw",
                                        7,
                                        3,
                                        sym("dp"),
                                        vec![sym("+"), sym("rp"), 1],
                                        sym("pp"),
                                        sym("rb")
                                    ],
                                    0
                                ],
                                vec![sym("set!"), sym("ok"), 0]
                            ]
                        ],
                        vec![sym("set!"), sym("dp"), vec![sym("+"), sym("dp"), sym("dstep")]],
                        vec![sym("set!"), sym("rp"), vec![sym("+"), sym("rp"), sym("rstep")]],
                        vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ok"), 0],
                        vec![
                            sym("ret"),
                            vec![sym("call"), "rt_b_u8_vec_make", vec![sym("i64->val"), 0], vec![sym("i64->val"), 0]]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Direct checked entrypoint for flt=7 bpp=11 multi-row pal8 expansion (tree-shakes independent of media_row).
// local
fn xa_air_rt_w1r5_pal8_rows_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_pal8_rows_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![sym("or"), vec![sym("val->i64"), sym("flt_v")], vec![sym("val->i64"), sym("bpp_v")]],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![
                            sym("or"),
                            vec![sym("val->i64"), sym("doff_v")],
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("roff_v")],
                                vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("sar"), vec![sym("val->i64"), sym("flt_v")], 3], 7],
                    vec![sym("!="), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3], 11]
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("tailcall"),
                "rt_w1r5_pal8_rows",
                sym("dst"),
                vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3],
                sym("raw"),
                vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3],
                sym("prev"),
                vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3],
                vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3],
                sym("affine")
            ]
        ]
    ]
}

/// Direct checked alpha-splice entrypoint for flt=12 bpp=4 (tree-shakes free of rt_r5_media_ext_hw on WebP-only builds).
// local
fn xa_air_rt_w1r5_alpha_splice_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_alpha_splice_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![sym("or"), vec![sym("val->i64"), sym("flt_v")], vec![sym("val->i64"), sym("bpp_v")]],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![
                            sym("or"),
                            vec![sym("val->i64"), sym("doff_v")],
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("roff_v")],
                                vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("flt"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("flt_v")], 3]],
                    vec![sym("bpp"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3]],
                    vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                    vec![sym("roff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3]],
                    vec![sym("rb"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3]],
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("flt"), 12],
                        vec![sym("!="), sym("bpp"), 4],
                        vec![sym("u>"), sym("doff"), sym("dlen")],
                        vec![sym("<"), sym("rb"), 0]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("rw"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                            248
                        ]
                    ],
                    vec![sym("tailcall"), "rt_err_type_val"]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("roff"), sym("rlen")],
                            vec![sym("u>"), sym("rb"), vec![sym("-"), sym("rlen"), sym("roff")]],
                            vec![sym("u>"), sym("rb"), vec![sym("shr"), vec![sym("-"), sym("dlen"), sym("doff")], 2]]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("rb"), 0], vec![sym("ret"), sym("dst")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sb"), 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("rb"), 4]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("dbytes"), sym("i64"), vec![sym("shl"), sym("rb"), 2]],
                            vec![
                                sym("r_ov"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("dw"), sym("rw")],
                                        vec![
                                            sym("or"),
                                            vec![
                                                sym("and"),
                                                vec![sym("u<"), sym("roff"), sym("doff")],
                                                vec![sym("u<"), vec![sym("-"), sym("doff"), sym("roff")], sym("rb")]
                                            ],
                                            vec![
                                                sym("and"),
                                                vec![sym("u<="), sym("doff"), sym("roff")],
                                                vec![sym("u<"), vec![sym("-"), sym("roff"), sym("doff")], sym("dbytes")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("in_p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("affine"), 0],
                                        vec![sym("!="), sym("sb"), 2],
                                        vec![sym("=="), sym("r_ov"), 0],
                                        vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("out"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            vec![
                                sym("dp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11], sym("doff")]
                            ],
                            vec![
                                sym("rp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11], sym("roff")]
                            ],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("rb")],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("dp")],
                                vec![sym("+"), vec![sym("shl"), sym("i"), 2], 3],
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], sym("i")]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Contract for flt 7: LUT entries are 32-bit LE RGB24 with bit 31 = 1 (negative s32) as OOB sentinel; on any OOB
/// entry both HW and SW return an empty 0-byte u8-vec sentinel (pure callers check len==0 without requiring !try).
/// Single-row media-pack core (flt 7/8/12, excluding flt=7 bpp=11 pal8_rows so JPEG/WebP drop pal8_rows).
// local
fn xa_air_rt_w1r5_media_row_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_media_row_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("=="), vec![sym("val->i64"), sym("flt_v")], 96],
                vec![sym("=="), vec![sym("val->i64"), sym("bpp_v")], 32]
            ],
            vec![
                sym("tailcall"),
                "rt_w1r5_alpha_splice_ext",
                sym("flt_v"),
                sym("bpp_v"),
                sym("dst"),
                sym("doff_v"),
                sym("raw"),
                sym("roff_v"),
                sym("prev"),
                sym("poff_v"),
                sym("rb_v"),
                sym("affine")
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![sym("or"), vec![sym("val->i64"), sym("flt_v")], vec![sym("val->i64"), sym("bpp_v")]],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![
                            sym("or"),
                            vec![sym("val->i64"), sym("doff_v")],
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("roff_v")],
                                vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("flt"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("flt_v")], 3]],
                    vec![sym("bpp"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3]],
                    vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                    vec![sym("roff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3]],
                    vec![sym("poff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3]],
                    vec![sym("rb"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3]],
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                    vec![sym("rtg"), sym("i64"), vec![sym("and"), sym("rw"), 7]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("flt"), 7],
                            vec![sym("!="), sym("flt"), 8],
                            vec![sym("!="), sym("flt"), 12]
                        ],
                        vec![sym("u>"), sym("doff"), sym("dlen")],
                        vec![sym("<"), sym("rb"), 0]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("rlen"), sym("i64"), 0],
                        vec![sym("rbase"), sym("i64"), 11],
                        vec![sym("rsh"), sym("i64"), 0],
                        vec![sym("dbpp"), sym("i64"), 4],
                        vec![sym("use_p"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("flt"), 12],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), sym("rtg"), 5],
                                    vec![
                                        sym("and"),
                                        vec![
                                            sym("!="),
                                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                            184
                                        ],
                                        vec![
                                            sym("!="),
                                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                            248
                                        ]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_err_type_val"]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u>"), sym("bpp"), 3],
                                    vec![sym("and"), vec![sym("=="), sym("bpp"), 3], vec![sym("<"), sym("rb"), 2048]]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                    248
                                ],
                                vec![
                                    sym("set!"),
                                    sym("rlen"),
                                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3], 2]
                                ],
                                vec![sym("set!"), sym("rlen"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]]
                            ],
                            vec![sym("set!"), sym("rsh"), 2],
                            vec![sym("set!"), sym("dbpp"), 4]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("rtg"), 2],
                                    vec![
                                        sym("or"),
                                        vec![sym("!="), sym("rtg"), 5],
                                        vec![
                                            sym("!="),
                                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                            248
                                        ]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_err_type_val"]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("and"), vec![sym("=="), sym("flt"), 7], vec![sym("!="), sym("bpp"), 3]],
                                    vec![sym("and"), vec![sym("=="), sym("flt"), 8], vec![sym("!="), sym("bpp"), 4]]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![
                                sym("set!"),
                                sym("rlen"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("rtg"), 2],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 6],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]
                                ]
                            ],
                            vec![sym("set!"), sym("rbase"), vec![sym("if"), vec![sym("=="), sym("rtg"), 2], 14, 11]],
                            vec![sym("set!"), sym("dbpp"), sym("bpp")],
                            vec![sym("set!"), sym("use_p"), 1]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("roff"), sym("rlen")],
                            vec![sym("u>"), sym("rb"), vec![sym("-"), sym("rlen"), sym("roff")]],
                            vec![sym("u>"), sym("rb"), vec![sym("udiv"), vec![sym("-"), sym("dlen"), sym("doff")], sym("dbpp")]],
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("use_p"), 0],
                                vec![
                                    sym("or"),
                                    vec![sym("u>"), sym("poff"), sym("plen")],
                                    vec![sym("<"), vec![sym("-"), sym("plen"), sym("poff")], 1024]
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("rb"), 0], vec![sym("ret"), sym("dst")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sb"), 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("rb"), 4]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("dbytes"), sym("i64"), vec![sym("*"), sym("rb"), sym("dbpp")]],
                            vec![sym("rboff"), sym("i64"), vec![sym("shl"), sym("roff"), sym("rsh")]],
                            vec![sym("rbytes"), sym("i64"), vec![sym("shl"), sym("rb"), sym("rsh")]],
                            vec![
                                sym("p_ov"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("use_p"), 0],
                                        vec![sym("=="), sym("dw"), sym("pw")],
                                        vec![
                                            sym("or"),
                                            vec![
                                                sym("and"),
                                                vec![sym("u<"), sym("poff"), sym("doff")],
                                                vec![sym("u<"), vec![sym("-"), sym("doff"), sym("poff")], 1024]
                                            ],
                                            vec![
                                                sym("and"),
                                                vec![sym("u<="), sym("doff"), sym("poff")],
                                                vec![sym("u<"), vec![sym("-"), sym("poff"), sym("doff")], sym("dbytes")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("r_ov"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("rtg"), 5],
                                        vec![sym("=="), sym("dw"), sym("rw")],
                                        vec![
                                            sym("or"),
                                            vec![
                                                sym("and"),
                                                vec![sym("u<"), sym("rboff"), sym("doff")],
                                                vec![sym("u<"), vec![sym("-"), sym("doff"), sym("rboff")], sym("rbytes")]
                                            ],
                                            vec![
                                                sym("and"),
                                                vec![sym("u<="), sym("doff"), sym("rboff")],
                                                vec![sym("u<"), vec![sym("-"), sym("rboff"), sym("doff")], sym("dbytes")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("in_p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("affine"), 0],
                                        vec![sym("!="), sym("sb"), 2],
                                        vec![sym("=="), sym("p_ov"), 0],
                                        vec![sym("=="), sym("r_ov"), 0],
                                        vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("out"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            vec![
                                sym("dp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11], sym("doff")]
                            ],
                            vec![
                                sym("rp"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("val->i64"), sym("raw")], sym("rbase")],
                                    vec![sym("shl"), sym("roff"), sym("rsh")]
                                ]
                            ],
                            vec![
                                sym("pp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11], sym("poff")]
                            ],
                            vec![sym("done"), sym("i64"), 0]
                        ],
                        vec![
                            sym("impl"),
                            vec![sym("wasm32"), vec![sym("progn")]],
                            vec![sym("windows"), vec![sym("progn")]],
                            vec![
                                sym("aarch64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("fbm"), sym("i64"), vec![sym("or"), sym("flt"), vec![sym("shl"), sym("bpp"), 4]]],
                                            vec![
                                                sym("hd"),
                                                sym("i64"),
                                                vec![sym("call"), "rt_r5_media_ext_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp"), sym("rb")]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("hd"), 0],
                                            vec![sym("tailcall"), "rt_b_u8_vec_make", vec![sym("i64->val"), 0], vec![sym("i64->val"), 0]]
                                        ],
                                        vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("let"),
                                    vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("hm"),
                                                    sym("i64"),
                                                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0], 2, 1]
                                                ],
                                                vec![
                                                    sym("fbm"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("or"),
                                                        sym("flt"),
                                                        vec![sym("or"), vec![sym("shl"), sym("bpp"), 4], vec![sym("shl"), sym("hm"), 8]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("hd"),
                                                    sym("i64"),
                                                    vec![sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp"), sym("rb")]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("<"), sym("hd"), 0],
                                                vec![sym("tailcall"), "rt_b_u8_vec_make", vec![sym("i64->val"), 0], vec![sym("i64->val"), 0]]
                                            ],
                                            vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("done"), 0],
                            vec![
                                sym("if"),
                                vec![
                                    sym("<"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_media_ext_sw",
                                        sym("flt"),
                                        sym("bpp"),
                                        sym("dp"),
                                        sym("rp"),
                                        sym("pp"),
                                        sym("rb")
                                    ],
                                    0
                                ],
                                vec![sym("tailcall"), "rt_b_u8_vec_make", vec![sym("i64->val"), 0], vec![sym("i64->val"), 0]]
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// General media-ext dispatcher (routes flt=7 bpp=11 to pal8_rows_ext, else media_row_ext).
// local
fn xa_air_rt_w1r5_media_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_media_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("=="), vec![sym("val->i64"), sym("flt_v")], 56],
                vec![sym("=="), vec![sym("val->i64"), sym("bpp_v")], 88]
            ],
            vec![
                sym("tailcall"),
                "rt_w1r5_pal8_rows_ext",
                sym("flt_v"),
                sym("bpp_v"),
                sym("dst"),
                sym("doff_v"),
                sym("raw"),
                sym("roff_v"),
                sym("prev"),
                sym("poff_v"),
                sym("rb_v"),
                sym("affine")
            ]
        ],
        vec![
            sym("tailcall"),
            "rt_w1r5_media_row_ext",
            sym("flt_v"),
            sym("bpp_v"),
            sym("dst"),
            sym("doff_v"),
            sym("raw"),
            sym("roff_v"),
            sym("prev"),
            sym("poff_v"),
            sym("rb_v"),
            sym("affine")
        ]
    ]
}

/// Portable exact scalar YCbCr<->RGB/RGBA fallback for flt 9 (4:4:4 IJG/VP8), flt 10 (4:2:0 fancy h2v2 IJG),
/// and flt 11 (RGB24 pair -> Y0, Y1, h2v2 Cb, h2v2 Cr). Runs on [x0..x1) so AVX2 handles interior and SW handles edges.
// local
fn xa_air_rt_w1r5_color_sw_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_color_sw",
        vec![
            vec![sym("flt"), sym("i64")],
            vec![sym("bpp"), sym("i64")],
            vec![sym("dp"), sym("i64")],
            vec![sym("rp"), sym("i64")],
            vec![sym("pp"), sym("i64")],
            vec![sym("rb"), sym("i64")],
            vec![sym("x0"), sym("i64")],
            vec![sym("x1"), sym("i64")]
        ],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("x"), sym("i64"), sym("x0")]],
            vec![
                sym("if"),
                vec![sym("=="), sym("flt"), 9],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("x"), sym("x1")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("y"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], sym("x")]
                                ]
                            ],
                            vec![
                                sym("u"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], sym("x")]
                                ]
                            ],
                            vec![
                                sym("v"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("rb"), sym("x")]]
                                ]
                            ],
                            vec![sym("r"), sym("i64"), 0],
                            vec![sym("g"), sym("i64"), 0],
                            vec![sym("b"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("bpp"), 5],
                            vec![
                                sym("let"),
                                vec![vec![sym("ym"), sym("i64"), vec![sym("shr"), vec![sym("*"), 19077, sym("y")], 8]]],
                                vec![
                                    sym("set!"),
                                    sym("r"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("sar"),
                                            vec![
                                                sym("-"),
                                                vec![sym("+"), sym("ym"), vec![sym("shr"), vec![sym("*"), 26149, sym("v")], 8]],
                                                14234
                                            ],
                                            6
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("g"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("sar"),
                                            vec![
                                                sym("+"),
                                                vec![
                                                    sym("-"),
                                                    vec![sym("-"), sym("ym"), vec![sym("shr"), vec![sym("*"), 6419, sym("u")], 8]],
                                                    vec![sym("shr"), vec![sym("*"), 13320, sym("v")], 8]
                                                ],
                                                8708
                                            ],
                                            6
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("b"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("sar"),
                                            vec![
                                                sym("-"),
                                                vec![sym("+"), sym("ym"), vec![sym("shr"), vec![sym("*"), 33050, sym("u")], 8]],
                                                17685
                                            ],
                                            6
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("du"), sym("i64"), vec![sym("-"), sym("u"), 128]],
                                    vec![sym("dv"), sym("i64"), vec![sym("-"), sym("v"), 128]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("r"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("+"),
                                            sym("y"),
                                            vec![sym("sar"), vec![sym("+"), vec![sym("*"), 91881, sym("dv")], 32768], 16]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("g"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("+"),
                                            sym("y"),
                                            vec![
                                                sym("sar"),
                                                vec![
                                                    sym("+"),
                                                    vec![sym("+"), vec![sym("*"), -22554, sym("du")], vec![sym("*"), -46802, sym("dv")]],
                                                    32768
                                                ],
                                                16
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("b"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("+"),
                                            sym("y"),
                                            vec![sym("sar"), vec![sym("+"), vec![sym("*"), 116130, sym("du")], 32768], 16]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("bpp"), 3],
                            vec![
                                sym("let"),
                                vec![vec![sym("o"), sym("i64"), vec![sym("*"), sym("x"), 3]]],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("dp")],
                                    sym("o"),
                                    vec![sym("trunc"), sym("i8"), sym("r")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("dp")],
                                    vec![sym("+"), sym("o"), 1],
                                    vec![sym("trunc"), sym("i8"), sym("g")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("dp")],
                                    vec![sym("+"), sym("o"), 2],
                                    vec![sym("trunc"), sym("i8"), sym("b")]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("dp")],
                                vec![sym("shl"), sym("x"), 2],
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![
                                        sym("or"),
                                        sym("r"),
                                        vec![
                                            sym("or"),
                                            vec![sym("shl"), sym("g"), 8],
                                            vec![sym("or"), vec![sym("shl"), sym("b"), 16], -16777216]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("x"), vec![sym("+"), sym("x"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("flt"), 10],
                    vec![
                        sym("let"),
                        vec![vec![sym("cw"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("rb"), 1], 1]]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("x"), sym("x1")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("y"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], sym("x")]
                                        ]
                                    ],
                                    vec![sym("cx"), sym("i64"), vec![sym("shr"), sym("x"), 1]],
                                    vec![sym("odd"), sym("i64"), vec![sym("and"), sym("x"), 1]],
                                    vec![
                                        sym("nx"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("odd"), 0],
                                            vec![sym("if"), vec![sym(">"), sym("cx"), 0], vec![sym("-"), sym("cx"), 1], 0],
                                            vec![
                                                sym("if"),
                                                vec![sym("<"), vec![sym("+"), sym("cx"), 1], sym("cw")],
                                                vec![sym("+"), sym("cx"), 1],
                                                sym("cx")
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("cb0"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], sym("cx")]
                                        ]
                                    ],
                                    vec![
                                        sym("cb1"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("cw"), sym("cx")]]
                                        ]
                                    ],
                                    vec![
                                        sym("cbn0"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], sym("nx")]
                                        ]
                                    ],
                                    vec![
                                        sym("cbn1"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("cw"), sym("nx")]]
                                        ]
                                    ],
                                    vec![
                                        sym("bias"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("bpp"), 5],
                                            8,
                                            vec![sym("if"), vec![sym("=="), sym("odd"), 0], 8, 7]
                                        ]
                                    ],
                                    vec![
                                        sym("u"),
                                        sym("i64"),
                                        vec![
                                            sym("shr"),
                                            vec![
                                                sym("+"),
                                                vec![
                                                    sym("+"),
                                                    vec![sym("*"), 3, vec![sym("+"), vec![sym("*"), 3, sym("cb0")], sym("cb1")]],
                                                    vec![sym("+"), vec![sym("*"), 3, sym("cbn0")], sym("cbn1")]
                                                ],
                                                sym("bias")
                                            ],
                                            4
                                        ]
                                    ],
                                    vec![
                                        sym("cr0"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![
                                                sym("load"),
                                                sym("i8"),
                                                vec![sym("i64->ptr"), sym("pp")],
                                                vec![sym("+"), vec![sym("shl"), sym("cw"), 1], sym("cx")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("cr1"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![
                                                sym("load"),
                                                sym("i8"),
                                                vec![sym("i64->ptr"), sym("pp")],
                                                vec![sym("+"), vec![sym("*"), 3, sym("cw")], sym("cx")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("crn0"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![
                                                sym("load"),
                                                sym("i8"),
                                                vec![sym("i64->ptr"), sym("pp")],
                                                vec![sym("+"), vec![sym("shl"), sym("cw"), 1], sym("nx")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("crn1"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![
                                                sym("load"),
                                                sym("i8"),
                                                vec![sym("i64->ptr"), sym("pp")],
                                                vec![sym("+"), vec![sym("*"), 3, sym("cw")], sym("nx")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("v"),
                                        sym("i64"),
                                        vec![
                                            sym("shr"),
                                            vec![
                                                sym("+"),
                                                vec![
                                                    sym("+"),
                                                    vec![sym("*"), 3, vec![sym("+"), vec![sym("*"), 3, sym("cr0")], sym("cr1")]],
                                                    vec![sym("+"), vec![sym("*"), 3, sym("crn0")], sym("crn1")]
                                                ],
                                                sym("bias")
                                            ],
                                            4
                                        ]
                                    ],
                                    vec![sym("du"), sym("i64"), vec![sym("-"), sym("u"), 128]],
                                    vec![sym("dv"), sym("i64"), vec![sym("-"), sym("v"), 128]],
                                    vec![sym("r"), sym("i64"), 0],
                                    vec![sym("g"), sym("i64"), 0],
                                    vec![sym("b"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("bpp"), 5],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("y0"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("y"), 19077], 8]]],
                                        vec![
                                            sym("set!"),
                                            sym("r"),
                                            vec![
                                                sym("call"),
                                                "rt_w1r5_clamp255",
                                                vec![
                                                    sym("sar"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), sym("y0"), vec![sym("shr"), vec![sym("*"), sym("v"), 26149], 8]],
                                                        -14234
                                                    ],
                                                    6
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("g"),
                                            vec![
                                                sym("call"),
                                                "rt_w1r5_clamp255",
                                                vec![
                                                    sym("sar"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("-"),
                                                            vec![sym("-"), sym("y0"), vec![sym("shr"), vec![sym("*"), sym("u"), 6419], 8]],
                                                            vec![sym("shr"), vec![sym("*"), sym("v"), 13320], 8]
                                                        ],
                                                        8708
                                                    ],
                                                    6
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("b"),
                                            vec![
                                                sym("call"),
                                                "rt_w1r5_clamp255",
                                                vec![
                                                    sym("sar"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), sym("y0"), vec![sym("shr"), vec![sym("*"), sym("u"), 33050], 8]],
                                                        -17685
                                                    ],
                                                    6
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("r"),
                                            vec![
                                                sym("call"),
                                                "rt_w1r5_clamp255",
                                                vec![
                                                    sym("+"),
                                                    sym("y"),
                                                    vec![sym("sar"), vec![sym("+"), vec![sym("*"), 91881, sym("dv")], 32768], 16]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("g"),
                                            vec![
                                                sym("call"),
                                                "rt_w1r5_clamp255",
                                                vec![
                                                    sym("+"),
                                                    sym("y"),
                                                    vec![
                                                        sym("sar"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("*"), -22554, sym("du")], vec![sym("*"), -46802, sym("dv")]],
                                                            32768
                                                        ],
                                                        16
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("b"),
                                            vec![
                                                sym("call"),
                                                "rt_w1r5_clamp255",
                                                vec![
                                                    sym("+"),
                                                    sym("y"),
                                                    vec![sym("sar"), vec![sym("+"), vec![sym("*"), 116130, sym("du")], 32768], 16]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("bpp"), 3],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("o"), sym("i64"), vec![sym("*"), sym("x"), 3]]],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("dp")],
                                            sym("o"),
                                            vec![sym("trunc"), sym("i8"), sym("r")]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("dp")],
                                            vec![sym("+"), sym("o"), 1],
                                            vec![sym("trunc"), sym("i8"), sym("g")]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("dp")],
                                            vec![sym("+"), sym("o"), 2],
                                            vec![sym("trunc"), sym("i8"), sym("b")]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), sym("dp")],
                                        vec![sym("shl"), sym("x"), 2],
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![
                                                sym("or"),
                                                sym("r"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("shl"), sym("g"), 8],
                                                    vec![sym("or"), vec![sym("shl"), sym("b"), 16], -16777216]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("x"), vec![sym("+"), sym("x"), 1]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("flt"), 11],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("w2"), sym("i64"), vec![sym("shr"), sym("rb"), 1]],
                                vec![sym("cx"), sym("i64"), vec![sym("shr"), sym("x0"), 1]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("cx"), sym("w2")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("px"), sym("i64"), vec![sym("shl"), sym("cx"), 1]],
                                        vec![sym("p0"), sym("i64"), vec![sym("*"), sym("px"), 3]],
                                        vec![
                                            sym("r00"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], sym("p0")]
                                            ]
                                        ],
                                        vec![
                                            sym("g00"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], vec![sym("+"), sym("p0"), 1]]
                                            ]
                                        ],
                                        vec![
                                            sym("b00"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], vec![sym("+"), sym("p0"), 2]]
                                            ]
                                        ],
                                        vec![
                                            sym("r01"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], vec![sym("+"), sym("p0"), 3]]
                                            ]
                                        ],
                                        vec![
                                            sym("g01"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], vec![sym("+"), sym("p0"), 4]]
                                            ]
                                        ],
                                        vec![
                                            sym("b01"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], vec![sym("+"), sym("p0"), 5]]
                                            ]
                                        ],
                                        vec![
                                            sym("r10"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], sym("p0")]
                                            ]
                                        ],
                                        vec![
                                            sym("g10"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("p0"), 1]]
                                            ]
                                        ],
                                        vec![
                                            sym("b10"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("p0"), 2]]
                                            ]
                                        ],
                                        vec![
                                            sym("r11"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("p0"), 3]]
                                            ]
                                        ],
                                        vec![
                                            sym("g11"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("p0"), 4]]
                                            ]
                                        ],
                                        vec![
                                            sym("b11"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("p0"), 5]]
                                            ]
                                        ],
                                        vec![
                                            sym("cb00"),
                                            sym("i64"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("*"), -11059, sym("r00")], vec![sym("*"), -21709, sym("g00")]],
                                                        vec![sym("shl"), sym("b00"), 15]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        vec![
                                            sym("cb01"),
                                            sym("i64"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("*"), -11059, sym("r01")], vec![sym("*"), -21709, sym("g01")]],
                                                        vec![sym("shl"), sym("b01"), 15]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        vec![
                                            sym("cb10"),
                                            sym("i64"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("*"), -11059, sym("r10")], vec![sym("*"), -21709, sym("g10")]],
                                                        vec![sym("shl"), sym("b10"), 15]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        vec![
                                            sym("cb11"),
                                            sym("i64"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("*"), -11059, sym("r11")], vec![sym("*"), -21709, sym("g11")]],
                                                        vec![sym("shl"), sym("b11"), 15]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        vec![
                                            sym("cr00"),
                                            sym("i64"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("shl"), sym("r00"), 15], vec![sym("*"), -27439, sym("g00")]],
                                                        vec![sym("*"), -5329, sym("b00")]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        vec![
                                            sym("cr01"),
                                            sym("i64"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("shl"), sym("r01"), 15], vec![sym("*"), -27439, sym("g01")]],
                                                        vec![sym("*"), -5329, sym("b01")]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        vec![
                                            sym("cr10"),
                                            sym("i64"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("shl"), sym("r10"), 15], vec![sym("*"), -27439, sym("g10")]],
                                                        vec![sym("*"), -5329, sym("b10")]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        vec![
                                            sym("cr11"),
                                            sym("i64"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("shl"), sym("r11"), 15], vec![sym("*"), -27439, sym("g11")]],
                                                        vec![sym("*"), -5329, sym("b11")]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        vec![sym("bias"), sym("i64"), vec![sym("+"), 1, vec![sym("and"), sym("cx"), 1]]]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), sym("dp")],
                                        sym("px"),
                                        vec![
                                            sym("trunc"),
                                            sym("i8"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("*"), 19595, sym("r00")], vec![sym("*"), 38470, sym("g00")]],
                                                        vec![sym("*"), 7471, sym("b00")]
                                                    ],
                                                    32768
                                                ],
                                                16
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), sym("dp")],
                                        vec![sym("+"), sym("px"), 1],
                                        vec![
                                            sym("trunc"),
                                            sym("i8"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("*"), 19595, sym("r01")], vec![sym("*"), 38470, sym("g01")]],
                                                        vec![sym("*"), 7471, sym("b01")]
                                                    ],
                                                    32768
                                                ],
                                                16
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), sym("dp")],
                                        vec![sym("+"), sym("rb"), sym("px")],
                                        vec![
                                            sym("trunc"),
                                            sym("i8"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("*"), 19595, sym("r10")], vec![sym("*"), 38470, sym("g10")]],
                                                        vec![sym("*"), 7471, sym("b10")]
                                                    ],
                                                    32768
                                                ],
                                                16
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), sym("dp")],
                                        vec![sym("+"), vec![sym("+"), sym("rb"), sym("px")], 1],
                                        vec![
                                            sym("trunc"),
                                            sym("i8"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("*"), 19595, sym("r11")], vec![sym("*"), 38470, sym("g11")]],
                                                        vec![sym("*"), 7471, sym("b11")]
                                                    ],
                                                    32768
                                                ],
                                                16
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), sym("dp")],
                                        vec![sym("+"), vec![sym("shl"), sym("rb"), 1], sym("cx")],
                                        vec![
                                            sym("trunc"),
                                            sym("i8"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![sym("+"), vec![sym("+"), sym("cb00"), sym("cb01")], vec![sym("+"), sym("cb10"), sym("cb11")]],
                                                    sym("bias")
                                                ],
                                                2
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), sym("dp")],
                                        vec![sym("+"), vec![sym("+"), vec![sym("shl"), sym("rb"), 1], sym("w2")], sym("cx")],
                                        vec![
                                            sym("trunc"),
                                            sym("i8"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![sym("+"), vec![sym("+"), sym("cr00"), sym("cr01")], vec![sym("+"), sym("cr10"), sym("cr11")]],
                                                    sym("bias")
                                                ],
                                                2
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cx"), vec![sym("+"), sym("cx"), 1]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("rb"), 1], 1],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("lx"), sym("i64"), vec![sym("-"), sym("rb"), 1]],
                                        vec![sym("p0"), sym("i64"), vec![sym("*"), sym("lx"), 3]],
                                        vec![
                                            sym("r0"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], sym("p0")]
                                            ]
                                        ],
                                        vec![
                                            sym("g0"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], vec![sym("+"), sym("p0"), 1]]
                                            ]
                                        ],
                                        vec![
                                            sym("b0"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], vec![sym("+"), sym("p0"), 2]]
                                            ]
                                        ],
                                        vec![
                                            sym("r1"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], sym("p0")]
                                            ]
                                        ],
                                        vec![
                                            sym("g1"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("p0"), 1]]
                                            ]
                                        ],
                                        vec![
                                            sym("b1"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("p0"), 2]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), sym("dp")],
                                        sym("lx"),
                                        vec![
                                            sym("trunc"),
                                            sym("i8"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("*"), 19595, sym("r0")], vec![sym("*"), 38470, sym("g0")]],
                                                        vec![sym("*"), 7471, sym("b0")]
                                                    ],
                                                    32768
                                                ],
                                                16
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), sym("dp")],
                                        vec![sym("+"), sym("rb"), sym("lx")],
                                        vec![
                                            sym("trunc"),
                                            sym("i8"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("*"), 19595, sym("r1")], vec![sym("*"), 38470, sym("g1")]],
                                                        vec![sym("*"), 7471, sym("b1")]
                                                    ],
                                                    32768
                                                ],
                                                16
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
}

/// Portable 4:2:0 fancy RGB24 fallback for direct-strip pointers (cb0, cb1, cr0, cr1) over x in [x0 .. x1).
// local
fn xa_air_rt_w1r5_color420_dir_sw_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_color420_dir_sw",
        vec![
            vec![sym("dp"), sym("i64")],
            vec![sym("yp"), sym("i64")],
            vec![sym("cb0p"), sym("i64")],
            vec![sym("cb1p"), sym("i64")],
            vec![sym("cr0p"), sym("i64")],
            vec![sym("cr1p"), sym("i64")],
            vec![sym("rb"), sym("i64")],
            vec![sym("x0"), sym("i64")],
            vec![sym("x1"), sym("i64")]
        ],
        sym("->"),
        None,
        vec![
            sym("let"),
            vec![
                vec![sym("cw"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("rb"), 1], 1]],
                vec![sym("x"), sym("i64"), sym("x0")]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("x"), sym("x1")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("y"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("yp")], sym("x")]
                            ]
                        ],
                        vec![sym("cx"), sym("i64"), vec![sym("shr"), sym("x"), 1]],
                        vec![
                            sym("nx"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("x"), 1], 0],
                                vec![sym("if"), vec![sym(">"), sym("cx"), 0], vec![sym("-"), sym("cx"), 1], 0],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("+"), sym("cx"), 1], sym("cw")],
                                    vec![sym("+"), sym("cx"), 1],
                                    vec![sym("-"), sym("cw"), 1]
                                ]
                            ]
                        ],
                        vec![
                            sym("bias"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("x"), 1], 0], 8, 7]
                        ],
                        vec![
                            sym("cb_c"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("*"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cb0p")], sym("cx")]
                                    ],
                                    3
                                ],
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cb1p")], sym("cx")]
                                ]
                            ]
                        ],
                        vec![
                            sym("cb_n"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("*"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cb0p")], sym("nx")]
                                    ],
                                    3
                                ],
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cb1p")], sym("nx")]
                                ]
                            ]
                        ],
                        vec![
                            sym("cb"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![
                                    sym("shr"),
                                    vec![sym("+"), vec![sym("+"), vec![sym("*"), sym("cb_c"), 3], sym("cb_n")], sym("bias")],
                                    4
                                ],
                                128
                            ]
                        ],
                        vec![
                            sym("cr_c"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("*"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cr0p")], sym("cx")]
                                    ],
                                    3
                                ],
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cr1p")], sym("cx")]
                                ]
                            ]
                        ],
                        vec![
                            sym("cr_n"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("*"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cr0p")], sym("nx")]
                                    ],
                                    3
                                ],
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cr1p")], sym("nx")]
                                ]
                            ]
                        ],
                        vec![
                            sym("cr"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![
                                    sym("shr"),
                                    vec![sym("+"), vec![sym("+"), vec![sym("*"), sym("cr_c"), 3], sym("cr_n")], sym("bias")],
                                    4
                                ],
                                128
                            ]
                        ],
                        vec![
                            sym("r"),
                            sym("i64"),
                            vec![
                                sym("call"),
                                "rt_w1r5_clamp255",
                                vec![
                                    sym("+"),
                                    sym("y"),
                                    vec![sym("sar"), vec![sym("+"), vec![sym("*"), 91881, sym("cr")], 32768], 16]
                                ]
                            ]
                        ],
                        vec![
                            sym("g"),
                            sym("i64"),
                            vec![
                                sym("call"),
                                "rt_w1r5_clamp255",
                                vec![
                                    sym("+"),
                                    sym("y"),
                                    vec![
                                        sym("sar"),
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), vec![sym("*"), -22554, sym("cb")], vec![sym("*"), -46802, sym("cr")]],
                                            32768
                                        ],
                                        16
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("b"),
                            sym("i64"),
                            vec![
                                sym("call"),
                                "rt_w1r5_clamp255",
                                vec![
                                    sym("+"),
                                    sym("y"),
                                    vec![sym("sar"), vec![sym("+"), vec![sym("*"), 116130, sym("cb")], 32768], 16]
                                ]
                            ]
                        ],
                        vec![sym("do"), sym("i64"), vec![sym("*"), sym("x"), 3]]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("dp")],
                        sym("do"),
                        vec![sym("trunc"), sym("i8"), sym("r")]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("dp")],
                        vec![sym("+"), sym("do"), 1],
                        vec![sym("trunc"), sym("i8"), sym("g")]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("dp")],
                        vec![sym("+"), sym("do"), 2],
                        vec![sym("trunc"), sym("i8"), sym("b")]
                    ],
                    vec![sym("set!"), sym("x"), vec![sym("+"), sym("x"), 1]]
                ]
            ]
        ],
        vec![sym("ret")]
    ]
}

/// Portable SW helper for direct-strip VP8 fancy/nearest YUV420->RGBA8 (edge pixels x=0..1 and x=d2+2..rb-1, or full row on SW).
// local
fn xa_air_rt_w1r5_vp8_fancy_dir_sw_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8_fancy_dir_sw",
        vec![
            vec![sym("dp"), sym("i64")],
            vec![sym("yp"), sym("i64")],
            vec![sym("u0p"), sym("i64")],
            vec![sym("u1p"), sym("i64")],
            vec![sym("v0p"), sym("i64")],
            vec![sym("v1p"), sym("i64")],
            vec![sym("rb"), sym("i64")],
            vec![sym("x0"), sym("i64")],
            vec![sym("x1"), sym("i64")],
            vec![sym("nf"), sym("i64")]
        ],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("cw"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("rb"), 1], 1]],
                vec![sym("x"), sym("i64"), sym("x0")]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("x"), sym("x1")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("y"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("yp")], sym("x")]
                            ]
                        ],
                        vec![sym("cx"), sym("i64"), vec![sym("shr"), sym("x"), 1]],
                        vec![
                            sym("u0"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("u0p")], sym("cx")]
                            ]
                        ],
                        vec![
                            sym("v0"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("v0p")], sym("cx")]
                            ]
                        ],
                        vec![sym("u"), sym("i64"), sym("u0")],
                        vec![sym("v"), sym("i64"), sym("v0")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("nf"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("odd"), sym("i64"), vec![sym("and"), sym("x"), 1]],
                                vec![
                                    sym("nx"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("odd"), 0],
                                        vec![sym("if"), vec![sym(">"), sym("cx"), 0], vec![sym("-"), sym("cx"), 1], 0],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), vec![sym("+"), sym("cx"), 1], sym("cw")],
                                            vec![sym("+"), sym("cx"), 1],
                                            sym("cx")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("u1"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("u1p")], sym("cx")]
                                    ]
                                ],
                                vec![
                                    sym("un0"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("u0p")], sym("nx")]
                                    ]
                                ],
                                vec![
                                    sym("un1"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("u1p")], sym("nx")]
                                    ]
                                ],
                                vec![
                                    sym("v1"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("v1p")], sym("cx")]
                                    ]
                                ],
                                vec![
                                    sym("vn0"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("v0p")], sym("nx")]
                                    ]
                                ],
                                vec![
                                    sym("vn1"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("v1p")], sym("nx")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("u"),
                                vec![
                                    sym("shr"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("+"),
                                            vec![sym("*"), 3, vec![sym("+"), vec![sym("*"), 3, sym("u0")], sym("u1")]],
                                            vec![sym("+"), vec![sym("*"), 3, sym("un0")], sym("un1")]
                                        ],
                                        8
                                    ],
                                    4
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("v"),
                                vec![
                                    sym("shr"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("+"),
                                            vec![sym("*"), 3, vec![sym("+"), vec![sym("*"), 3, sym("v0")], sym("v1")]],
                                            vec![sym("+"), vec![sym("*"), 3, sym("vn0")], sym("vn1")]
                                        ],
                                        8
                                    ],
                                    4
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ym"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("y"), 19077], 8]],
                            vec![
                                sym("r"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1r5_clamp255",
                                    vec![
                                        sym("sar"),
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), sym("ym"), vec![sym("shr"), vec![sym("*"), sym("v"), 26149], 8]],
                                            -14234
                                        ],
                                        6
                                    ]
                                ]
                            ],
                            vec![
                                sym("g"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1r5_clamp255",
                                    vec![
                                        sym("sar"),
                                        vec![
                                            sym("+"),
                                            vec![
                                                sym("-"),
                                                vec![sym("-"), sym("ym"), vec![sym("shr"), vec![sym("*"), sym("u"), 6419], 8]],
                                                vec![sym("shr"), vec![sym("*"), sym("v"), 13320], 8]
                                            ],
                                            8708
                                        ],
                                        6
                                    ]
                                ]
                            ],
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1r5_clamp255",
                                    vec![
                                        sym("sar"),
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), sym("ym"), vec![sym("shr"), vec![sym("*"), sym("u"), 33050], 8]],
                                            -17685
                                        ],
                                        6
                                    ]
                                ]
                            ],
                            vec![sym("do"), sym("i64"), vec![sym("shl"), sym("x"), 2]]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("dp")],
                            sym("do"),
                            vec![sym("trunc"), sym("i8"), sym("r")]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("dp")],
                            vec![sym("+"), sym("do"), 1],
                            vec![sym("trunc"), sym("i8"), sym("g")]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("dp")],
                            vec![sym("+"), sym("do"), 2],
                            vec![sym("trunc"), sym("i8"), sym("b")]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("dp")],
                            vec![sym("+"), sym("do"), 3],
                            vec![sym("trunc"), sym("i8"), 255]
                        ]
                    ],
                    vec![sym("set!"), sym("x"), vec![sym("+"), sym("x"), 1]]
                ]
            ]
        ],
        vec![sym("ret")]
    ]
}

/// Direct 16-row VP8 fancy/nearest YUV420->RGBA8 strip helper (flt=10 bpp=15): 68 calls vs 5,400 calls/frame!
/// roff = (y_st << 24) | (no_fancy << 18) | (has_top << 17) | (has_next << 16) | (rend << 8) | slot_idx; prev = 20*uv_st; poff = uv_st.
// local
fn xa_air_rt_w1r5_vp8_fancy_strip_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8_fancy_strip",
        vec![
            vec![sym("dst"), sym("val")],
            vec![sym("doff"), sym("i64")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff"), sym("i64")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff"), sym("i64")],
            vec![sym("rb"), sym("i64")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]],
                vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]],
                vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                vec![sym("slot"), sym("i64"), vec![sym("and"), sym("roff"), 255]],
                vec![sym("rend"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("roff"), 8], 255]],
                vec![sym("hnext"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("roff"), 16], 1]],
                vec![sym("htop"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("roff"), 17], 1]],
                vec![sym("nf"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("roff"), 18], 1]],
                vec![sym("yst"), sym("i64"), vec![sym("shr"), sym("roff"), 24]],
                vec![sym("uvst"), sym("i64"), sym("poff")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("<"), sym("rb"), 1],
                    vec![sym(">"), sym("rb"), 16384],
                    vec![sym("<"), sym("yst"), sym("rb")],
                    vec![sym(">"), sym("yst"), 32768],
                    vec![sym("<"), sym("uvst"), vec![sym("shr"), vec![sym("+"), sym("rb"), 1], 1]],
                    vec![sym(">"), sym("uvst"), 16384],
                    vec![sym("<"), sym("slot"), 0],
                    vec![sym(">"), sym("slot"), 1],
                    vec![sym("<"), sym("rend"), 1],
                    vec![sym(">"), sym("rend"), 16],
                    vec![sym("u>"), sym("doff"), sym("dlen")],
                    vec![
                        sym("u>"),
                        vec![sym("*"), sym("rend"), vec![sym("shl"), sym("rb"), 2]],
                        vec![sym("-"), sym("dlen"), sym("doff")]
                    ],
                    vec![
                        sym("u>"),
                        vec![sym("*"), vec![sym("+"), vec![sym("shl"), sym("slot"), 4], sym("rend")], sym("yst")],
                        sym("rlen")
                    ],
                    vec![sym("u>"), vec![sym("*"), 20, sym("uvst")], sym("plen")]
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("sb"), 2],
                vec![
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    vec![sym("+"), 1, vec![sym("shr"), vec![sym("*"), sym("rend"), sym("rb")], 4]]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("in_p"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("affine"), 0],
                                vec![sym("!="), sym("sb"), 2],
                                vec![sym("!="), sym("dw"), sym("rw")],
                                vec![sym("!="), sym("dw"), sym("pw")],
                                vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                            ],
                            1,
                            0
                        ]
                    ],
                    vec![
                        sym("out"),
                        sym("val"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("in_p"), 0],
                            sym("dst"),
                            vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                        ]
                    ],
                    vec![
                        sym("dp_b"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11], sym("doff")]
                    ],
                    vec![
                        sym("yp_b"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11],
                            vec![sym("*"), vec![sym("shl"), sym("slot"), 4], sym("yst")]
                        ]
                    ],
                    vec![sym("uv_b"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11]],
                    vec![sym("v_off"), sym("i64"), vec![sym("*"), 10, sym("uvst")]],
                    vec![sym("use_avx"), sym("i64"), 0],
                    vec![sym("r"), sym("i64"), 0]
                ],
                vec![
                    sym("impl"),
                    vec![sym("wasm32"), vec![sym("progn")]],
                    vec![sym("windows"), vec![sym("progn")]],
                    vec![
                        sym("aarch64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                            vec![sym("set!"), sym("use_avx"), 1]
                        ]
                    ],
                    vec![
                        sym("portable"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                            vec![sym("set!"), sym("use_avx"), 1]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("r"), sym("rend")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("dp_r"),
                                sym("i64"),
                                vec![sym("+"), sym("dp_b"), vec![sym("*"), sym("r"), vec![sym("shl"), sym("rb"), 2]]]
                            ],
                            vec![sym("yp_r"), sym("i64"), vec![sym("+"), sym("yp_b"), vec![sym("*"), sym("r"), sym("yst")]]],
                            vec![sym("cy"), sym("i64"), vec![sym("shr"), sym("r"), 1]],
                            vec![
                                sym("u0p"),
                                sym("i64"),
                                vec![sym("+"), sym("uv_b"), vec![sym("*"), vec![sym("+"), 1, sym("cy")], sym("uvst")]]
                            ],
                            vec![
                                sym("dmode"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("nf"), 0],
                                    3,
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("r"), 1], 0],
                                        vec![sym("if"), vec![sym("or"), vec![sym(">"), sym("r"), 0], vec![sym("!="), sym("htop"), 0]], 2, 0],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("<"), vec![sym("+"), sym("r"), 1], sym("rend")],
                                                vec![sym("!="), sym("hnext"), 0]
                                            ],
                                            1,
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("u1p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("dmode"), 1],
                                    vec![sym("+"), sym("u0p"), sym("uvst")],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("dmode"), 2],
                                        vec![sym("-"), sym("u0p"), sym("uvst")],
                                        sym("u0p")
                                    ]
                                ]
                            ],
                            vec![sym("v0p"), sym("i64"), vec![sym("+"), sym("u0p"), sym("v_off")]],
                            vec![sym("v1p"), sym("i64"), vec![sym("+"), sym("u1p"), sym("v_off")]],
                            vec![sym("done"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("use_avx"), 1],
                            vec![
                                sym("impl"),
                                vec![sym("wasm32"), vec![sym("progn")]],
                                vec![sym("windows"), vec![sym("progn")]],
                                vec![
                                    sym("aarch64"),
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("fbm"),
                                                sym("i64"),
                                                vec![
                                                    sym("or"),
                                                    10,
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("shl"), 15, 4],
                                                        vec![
                                                            sym("or"),
                                                            512,
                                                            vec![sym("or"), vec![sym("shl"), sym("dmode"), 12], vec![sym("shl"), sym("uvst"), 16]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("hd"),
                                                sym("i64"),
                                                vec![sym("call"), "rt_r5_color_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("u0p"), sym("rb")]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("fbm"),
                                                sym("i64"),
                                                vec![
                                                    sym("or"),
                                                    10,
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("shl"), 15, 4],
                                                        vec![
                                                            sym("or"),
                                                            512,
                                                            vec![sym("or"), vec![sym("shl"), sym("dmode"), 12], vec![sym("shl"), sym("uvst"), 16]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("hd"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_r5_png_unfilter_hw",
                                                    sym("fbm"),
                                                    sym("dp_r"),
                                                    sym("yp_r"),
                                                    sym("u0p"),
                                                    sym("rb")
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("done"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("d2"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), vec![sym("+"), sym("done"), 2], sym("rb")],
                                            vec![sym("-"), sym("rb"), 2],
                                            sym("done")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1r5_vp8_fancy_dir_sw",
                                    sym("dp_r"),
                                    sym("yp_r"),
                                    sym("u0p"),
                                    sym("u1p"),
                                    sym("v0p"),
                                    sym("v1p"),
                                    sym("rb"),
                                    0,
                                    2,
                                    sym("nf")
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("+"), sym("d2"), 2], sym("rb")],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1r5_vp8_fancy_dir_sw",
                                        sym("dp_r"),
                                        sym("yp_r"),
                                        sym("u0p"),
                                        sym("u1p"),
                                        sym("v0p"),
                                        sym("v1p"),
                                        sym("rb"),
                                        vec![sym("+"), sym("d2"), 2],
                                        sym("rb"),
                                        sym("nf")
                                    ]
                                ]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_w1r5_vp8_fancy_dir_sw",
                                sym("dp_r"),
                                sym("yp_r"),
                                sym("u0p"),
                                sym("u1p"),
                                sym("v0p"),
                                sym("v1p"),
                                sym("rb"),
                                0,
                                sym("rb"),
                                sym("nf")
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ]
    ]
}

/// Direct 16-row 4:2:0 strip YCbCr->RGB24 helper (flt=10 bpp=11): ZERO pack-420-cpack copy!
// local
fn xa_air_rt_w1r5_color_strip420_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_color_strip420",
        vec![
            vec![sym("dst"), sym("val")],
            vec![sym("doff"), sym("i64")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff"), sym("i64")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff"), sym("i64")],
            vec![sym("rb"), sym("i64")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]],
                vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]],
                vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                vec![sym("r0"), sym("i64"), vec![sym("and"), sym("roff"), 255]],
                vec![sym("r1"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("roff"), 8], 255]],
                vec![sym("hprev"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("roff"), 16], 1]],
                vec![sym("pw_s"), sym("i64"), vec![sym("shr"), sym("roff"), 24]],
                vec![sym("cw_s"), sym("i64"), sym("poff")],
                vec![sym("nr"), sym("i64"), vec![sym("-"), sym("r1"), sym("r0")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("<"), sym("rb"), 1],
                    vec![sym(">"), sym("rb"), 65536],
                    vec![sym("<"), sym("pw_s"), sym("rb")],
                    vec![sym(">"), sym("pw_s"), 65536],
                    vec![sym("<"), sym("cw_s"), vec![sym("shr"), vec![sym("+"), sym("rb"), 1], 1]],
                    vec![sym(">"), sym("cw_s"), 32768],
                    vec![sym("<"), sym("r0"), 0],
                    vec![sym(">"), sym("r1"), 16],
                    vec![sym("<"), sym("nr"), 0],
                    vec![sym("u>"), sym("doff"), sym("dlen")],
                    vec![
                        sym("u>"),
                        vec![sym("*"), sym("nr"), vec![sym("*"), sym("rb"), 3]],
                        vec![sym("-"), sym("dlen"), sym("doff")]
                    ],
                    vec![
                        sym("u>"),
                        vec![sym("+"), vec![sym("shl"), sym("pw_s"), 4], vec![sym("shl"), sym("cw_s"), 4]],
                        sym("rlen")
                    ],
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("hprev"), 0],
                        vec![sym("u>"), vec![sym("+"), sym("pw_s"), vec![sym("shl"), sym("cw_s"), 1]], sym("plen")]
                    ]
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![sym("if"), vec![sym("=="), sym("nr"), 0], vec![sym("ret"), sym("dst")]],
            vec![
                sym("if"),
                vec![sym("=="), sym("sb"), 2],
                vec![
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    vec![sym("+"), 1, vec![sym("shr"), vec![sym("*"), sym("nr"), sym("rb")], 4]]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("in_p"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("affine"), 0],
                                vec![sym("!="), sym("sb"), 2],
                                vec![sym("!="), sym("dw"), sym("rw")],
                                vec![sym("!="), sym("dw"), sym("pw")],
                                vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                            ],
                            1,
                            0
                        ]
                    ],
                    vec![
                        sym("out"),
                        sym("val"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("in_p"), 0],
                            sym("dst"),
                            vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                        ]
                    ],
                    vec![
                        sym("dp_b"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11], sym("doff")]
                    ],
                    vec![sym("rp_b"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11]],
                    vec![sym("cb_b"), sym("i64"), vec![sym("+"), sym("rp_b"), vec![sym("shl"), sym("pw_s"), 4]]],
                    vec![sym("cr_b"), sym("i64"), vec![sym("+"), sym("cb_b"), vec![sym("shl"), sym("cw_s"), 3]]],
                    vec![sym("pp_b"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11]],
                    vec![sym("use_avx"), sym("i64"), 0],
                    vec![sym("r"), sym("i64"), sym("r0")]
                ],
                vec![
                    sym("impl"),
                    vec![sym("wasm32"), vec![sym("progn")]],
                    vec![sym("windows"), vec![sym("progn")]],
                    vec![
                        sym("aarch64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                            vec![sym("set!"), sym("use_avx"), 1]
                        ]
                    ],
                    vec![
                        sym("portable"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                            vec![sym("set!"), sym("use_avx"), 1]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("r"), sym("r1")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("dp_r"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    sym("dp_b"),
                                    vec![sym("*"), vec![sym("-"), sym("r"), sym("r0")], vec![sym("*"), sym("rb"), 3]]
                                ]
                            ],
                            vec![sym("yp_r"), sym("i64"), vec![sym("+"), sym("rp_b"), vec![sym("*"), sym("r"), sym("pw_s")]]],
                            vec![sym("cy"), sym("i64"), vec![sym("shr"), sym("r"), 1]],
                            vec![sym("cb0p"), sym("i64"), vec![sym("+"), sym("cb_b"), vec![sym("*"), sym("cy"), sym("cw_s")]]],
                            vec![sym("cr0p"), sym("i64"), vec![sym("+"), sym("cr_b"), vec![sym("*"), sym("cy"), sym("cw_s")]]],
                            vec![
                                sym("is_r0p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("=="), sym("r"), 0], vec![sym("!="), sym("hprev"), 0]],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("dmode"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("is_r0p"), 0],
                                    3,
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("r"), 1], 0],
                                        vec![sym("if"), vec![sym(">"), sym("r"), 0], 2, 0],
                                        vec![sym("if"), vec![sym("<"), vec![sym("+"), sym("r"), 1], sym("r1")], 1, 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("cb1p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("is_r0p"), 1],
                                    vec![sym("+"), sym("pp_b"), sym("pw_s")],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("dmode"), 1],
                                        vec![sym("+"), sym("cb0p"), sym("cw_s")],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("dmode"), 2],
                                            vec![sym("-"), sym("cb0p"), sym("cw_s")],
                                            sym("cb0p")
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("cr1p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("is_r0p"), 1],
                                    vec![sym("+"), vec![sym("+"), sym("pp_b"), sym("pw_s")], sym("cw_s")],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("dmode"), 1],
                                        vec![sym("+"), sym("cr0p"), sym("cw_s")],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("dmode"), 2],
                                            vec![sym("-"), sym("cr0p"), sym("cw_s")],
                                            sym("cr0p")
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("done"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("use_avx"), 1], vec![sym("<"), sym("dmode"), 3]],
                            vec![
                                sym("impl"),
                                vec![sym("wasm32"), vec![sym("progn")]],
                                vec![sym("windows"), vec![sym("progn")]],
                                vec![
                                    sym("aarch64"),
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("fbm"),
                                                sym("i64"),
                                                vec![
                                                    sym("or"),
                                                    10,
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("shl"), 11, 4],
                                                        vec![
                                                            sym("or"),
                                                            512,
                                                            vec![sym("or"), vec![sym("shl"), sym("dmode"), 12], vec![sym("shl"), sym("cw_s"), 16]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("hd"),
                                                sym("i64"),
                                                vec![sym("call"), "rt_r5_color_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("cb0p"), sym("rb")]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("fbm"),
                                                sym("i64"),
                                                vec![
                                                    sym("or"),
                                                    10,
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("shl"), 11, 4],
                                                        vec![
                                                            sym("or"),
                                                            512,
                                                            vec![sym("or"), vec![sym("shl"), sym("dmode"), 12], vec![sym("shl"), sym("cw_s"), 16]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("hd"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_r5_png_unfilter_hw",
                                                    sym("fbm"),
                                                    sym("dp_r"),
                                                    sym("yp_r"),
                                                    sym("cb0p"),
                                                    sym("rb")
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("done"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("d2"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), vec![sym("+"), sym("done"), 2], sym("rb")],
                                            vec![sym("-"), sym("rb"), 2],
                                            sym("done")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1r5_color420_dir_sw",
                                    sym("dp_r"),
                                    sym("yp_r"),
                                    sym("cb0p"),
                                    sym("cb1p"),
                                    sym("cr0p"),
                                    sym("cr1p"),
                                    sym("rb"),
                                    0,
                                    2
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("+"), sym("d2"), 2], sym("rb")],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1r5_color420_dir_sw",
                                        sym("dp_r"),
                                        sym("yp_r"),
                                        sym("cb0p"),
                                        sym("cb1p"),
                                        sym("cr0p"),
                                        sym("cr1p"),
                                        sym("rb"),
                                        vec![sym("+"), sym("d2"), 2],
                                        sym("rb")
                                    ]
                                ]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_w1r5_color420_dir_sw",
                                sym("dp_r"),
                                sym("yp_r"),
                                sym("cb0p"),
                                sym("cb1p"),
                                sym("cr0p"),
                                sym("cr1p"),
                                sym("rb"),
                                0,
                                sym("rb")
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ]
    ]
}

/// Direct 16-row RGB24->Y420 strip helper (flt=11 bpp=11): ZERO temp alloc, ZERO u8-vec-copy!
// local
fn xa_air_rt_w1r5_color_strip_rgb420_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_color_strip_rgb420",
        vec![
            vec![sym("dst"), sym("val")],
            vec![sym("pw_s"), sym("i64")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff"), sym("i64")],
            vec![sym("row_b"), sym("i64")],
            vec![sym("rb"), sym("i64")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]],
                vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("<"), sym("rb"), 8],
                    vec![sym(">"), sym("rb"), 65536],
                    vec![sym("!="), vec![sym("and"), sym("rb"), 7], 0],
                    vec![sym("!="), sym("pw_s"), sym("rb")],
                    vec![sym("<"), sym("row_b"), vec![sym("*"), sym("rb"), 3]],
                    vec![sym(">"), sym("row_b"), 262144],
                    vec![sym("u>"), vec![sym("*"), sym("pw_s"), 24], sym("dlen")],
                    vec![sym("u>"), sym("roff"), sym("rlen")],
                    vec![sym("u>"), vec![sym("*"), 16, sym("row_b")], vec![sym("-"), sym("rlen"), sym("roff")]]
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("sb"), 2],
                vec![
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    vec![sym("+"), 1, vec![sym("shr"), vec![sym("*"), 16, sym("rb")], 4]]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("in_p"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("affine"), 0],
                                vec![sym("!="), sym("sb"), 2],
                                vec![sym("!="), sym("dw"), sym("rw")],
                                vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                            ],
                            1,
                            0
                        ]
                    ],
                    vec![
                        sym("out"),
                        sym("val"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("in_p"), 0],
                            sym("dst"),
                            vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                        ]
                    ],
                    vec![sym("dp_b"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]],
                    vec![
                        sym("rp_b"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11], sym("roff")]
                    ],
                    vec![sym("cw_s"), sym("i64"), vec![sym("shr"), sym("pw_s"), 1]],
                    vec![sym("use_avx"), sym("i64"), 0],
                    vec![sym("cr"), sym("i64"), 0]
                ],
                vec![
                    sym("impl"),
                    vec![sym("wasm32"), vec![sym("progn")]],
                    vec![sym("windows"), vec![sym("progn")]],
                    vec![sym("aarch64"), vec![sym("progn")]],
                    vec![
                        sym("portable"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                            vec![sym("set!"), sym("use_avx"), 1]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("cr"), 8],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("y0p"),
                                sym("i64"),
                                vec![sym("+"), sym("dp_b"), vec![sym("*"), vec![sym("shl"), sym("cr"), 1], sym("pw_s")]]
                            ],
                            vec![
                                sym("s0p"),
                                sym("i64"),
                                vec![sym("+"), sym("rp_b"), vec![sym("*"), vec![sym("shl"), sym("cr"), 1], sym("row_b")]]
                            ],
                            vec![sym("s1p"), sym("i64"), vec![sym("+"), sym("s0p"), sym("row_b")]],
                            vec![sym("done"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("use_avx"), 1],
                            vec![
                                sym("impl"),
                                vec![sym("wasm32"), vec![sym("progn")]],
                                vec![sym("windows"), vec![sym("progn")]],
                                vec![sym("aarch64"), vec![sym("progn")]],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("fbm"),
                                                sym("i64"),
                                                vec![
                                                    sym("or"),
                                                    11,
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("shl"), 11, 4],
                                                        vec![
                                                            sym("or"),
                                                            512,
                                                            vec![sym("or"), vec![sym("shl"), sym("cr"), 12], vec![sym("shl"), sym("pw_s"), 16]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("hd"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_r5_png_unfilter_hw",
                                                    sym("fbm"),
                                                    sym("y0p"),
                                                    sym("s0p"),
                                                    sym("s1p"),
                                                    sym("rb")
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("done"), sym("rb")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("y1p"), sym("i64"), vec![sym("+"), sym("y0p"), sym("pw_s")]],
                                    vec![
                                        sym("cbp"),
                                        sym("i64"),
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), sym("dp_b"), vec![sym("shl"), sym("pw_s"), 4]],
                                            vec![sym("*"), sym("cr"), sym("cw_s")]
                                        ]
                                    ],
                                    vec![sym("crp"), sym("i64"), vec![sym("+"), sym("cbp"), vec![sym("shl"), sym("pw_s"), 2]]],
                                    vec![sym("x"), sym("i64"), sym("done")]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("x"), sym("rb")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("so0"), sym("i64"), vec![sym("*"), sym("x"), 3]],
                                            vec![sym("so1"), sym("i64"), vec![sym("+"), sym("so0"), 3]],
                                            vec![
                                                sym("r00"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s0p")], sym("so0")]
                                                ]
                                            ],
                                            vec![
                                                sym("g00"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s0p")], vec![sym("+"), sym("so0"), 1]]
                                                ]
                                            ],
                                            vec![
                                                sym("b00"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s0p")], vec![sym("+"), sym("so0"), 2]]
                                                ]
                                            ],
                                            vec![
                                                sym("r01"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s0p")], sym("so1")]
                                                ]
                                            ],
                                            vec![
                                                sym("g01"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s0p")], vec![sym("+"), sym("so1"), 1]]
                                                ]
                                            ],
                                            vec![
                                                sym("b01"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s0p")], vec![sym("+"), sym("so1"), 2]]
                                                ]
                                            ],
                                            vec![
                                                sym("r10"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s1p")], sym("so0")]
                                                ]
                                            ],
                                            vec![
                                                sym("g10"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s1p")], vec![sym("+"), sym("so0"), 1]]
                                                ]
                                            ],
                                            vec![
                                                sym("b10"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s1p")], vec![sym("+"), sym("so0"), 2]]
                                                ]
                                            ],
                                            vec![
                                                sym("r11"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s1p")], sym("so1")]
                                                ]
                                            ],
                                            vec![
                                                sym("g11"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s1p")], vec![sym("+"), sym("so1"), 1]]
                                                ]
                                            ],
                                            vec![
                                                sym("b11"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s1p")], vec![sym("+"), sym("so1"), 2]]
                                                ]
                                            ],
                                            vec![
                                                sym("cb00"),
                                                sym("i64"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("*"), -11059, sym("r00")], vec![sym("*"), -21709, sym("g00")]],
                                                            vec![sym("shl"), sym("b00"), 15]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            vec![
                                                sym("cb01"),
                                                sym("i64"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("*"), -11059, sym("r01")], vec![sym("*"), -21709, sym("g01")]],
                                                            vec![sym("shl"), sym("b01"), 15]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            vec![
                                                sym("cb10"),
                                                sym("i64"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("*"), -11059, sym("r10")], vec![sym("*"), -21709, sym("g10")]],
                                                            vec![sym("shl"), sym("b10"), 15]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            vec![
                                                sym("cb11"),
                                                sym("i64"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("*"), -11059, sym("r11")], vec![sym("*"), -21709, sym("g11")]],
                                                            vec![sym("shl"), sym("b11"), 15]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            vec![
                                                sym("cr00"),
                                                sym("i64"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("shl"), sym("r00"), 15], vec![sym("*"), -27439, sym("g00")]],
                                                            vec![sym("*"), -5329, sym("b00")]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            vec![
                                                sym("cr01"),
                                                sym("i64"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("shl"), sym("r01"), 15], vec![sym("*"), -27439, sym("g01")]],
                                                            vec![sym("*"), -5329, sym("b01")]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            vec![
                                                sym("cr10"),
                                                sym("i64"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("shl"), sym("r10"), 15], vec![sym("*"), -27439, sym("g10")]],
                                                            vec![sym("*"), -5329, sym("b10")]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            vec![
                                                sym("cr11"),
                                                sym("i64"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("shl"), sym("r11"), 15], vec![sym("*"), -27439, sym("g11")]],
                                                            vec![sym("*"), -5329, sym("b11")]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            vec![sym("cx"), sym("i64"), vec![sym("shr"), sym("x"), 1]],
                                            vec![sym("bias"), sym("i64"), vec![sym("+"), 1, vec![sym("and"), sym("cx"), 1]]]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("y0p")],
                                            sym("x"),
                                            vec![
                                                sym("trunc"),
                                                sym("i8"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("*"), 19595, sym("r00")], vec![sym("*"), 38470, sym("g00")]],
                                                            vec![sym("*"), 7471, sym("b00")]
                                                        ],
                                                        32768
                                                    ],
                                                    16
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("y0p")],
                                            vec![sym("+"), sym("x"), 1],
                                            vec![
                                                sym("trunc"),
                                                sym("i8"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("*"), 19595, sym("r01")], vec![sym("*"), 38470, sym("g01")]],
                                                            vec![sym("*"), 7471, sym("b01")]
                                                        ],
                                                        32768
                                                    ],
                                                    16
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("y1p")],
                                            sym("x"),
                                            vec![
                                                sym("trunc"),
                                                sym("i8"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("*"), 19595, sym("r10")], vec![sym("*"), 38470, sym("g10")]],
                                                            vec![sym("*"), 7471, sym("b10")]
                                                        ],
                                                        32768
                                                    ],
                                                    16
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("y1p")],
                                            vec![sym("+"), sym("x"), 1],
                                            vec![
                                                sym("trunc"),
                                                sym("i8"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("*"), 19595, sym("r11")], vec![sym("*"), 38470, sym("g11")]],
                                                            vec![sym("*"), 7471, sym("b11")]
                                                        ],
                                                        32768
                                                    ],
                                                    16
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("cbp")],
                                            sym("cx"),
                                            vec![
                                                sym("trunc"),
                                                sym("i8"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("+"), vec![sym("+"), sym("cb00"), sym("cb01")], sym("cb10")], sym("cb11")],
                                                        sym("bias")
                                                    ],
                                                    2
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("crp")],
                                            sym("cx"),
                                            vec![
                                                sym("trunc"),
                                                sym("i8"),
                                                vec![
                                                    sym("shr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("+"), vec![sym("+"), vec![sym("+"), sym("cr00"), sym("cr01")], sym("cr10")], sym("cr11")],
                                                        sym("bias")
                                                    ],
                                                    2
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("x"), vec![sym("+"), sym("x"), 2]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("cr"), vec![sym("+"), sym("cr"), 1]]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ]
    ]
}

/// Direct checked strip color entrypoints (each tree-shakes independently per codec).
// local
fn xa_air_rt_w1r5_color_strip_ext_routine(rname: Val, target: Val, want_flt: Val, want_bpp: Val, pass_prev_p: Val) -> Val {
    vec![sym("routine"), rname, vec![vec![sym("flt_v"), sym("val")], vec![sym("bpp_v"), sym("val")], vec![sym("dst"), sym("val")], vec![sym("doff_v"), sym("val")], vec![sym("raw"), sym("val")], vec![sym("roff_v"), sym("val")], vec![sym("prev"), sym("val")], vec![sym("poff_v"), sym("val")], vec![sym("rb_v"), sym("val")], vec![sym("affine"), sym("i64")]], sym("->"), vec![sym("val")], vec![sym("let"), vec![vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]], vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]], vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]], vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5], vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248], 248]], vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]], vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("and"), sym("rw"), 7], 5], vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248], 248]], vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("rw")]], vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5], vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248], 248]], vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]], vec![sym("if"), vec![sym("!="), vec![sym("and"), vec![sym("or"), vec![sym("val->i64"), sym("flt_v")], vec![sym("val->i64"), sym("bpp_v")]], 7], 0], vec![sym("tailcall"), "rt_w1d_err_not_num_val"]], vec![sym("if"), vec![sym("!="), vec![sym("and"), vec![sym("or"), vec![sym("val->i64"), sym("doff_v")], vec![sym("or"), vec![sym("val->i64"), sym("roff_v")], vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]]], 7], 0], vec![sym("tailcall"), "rt_prim_oob_val"]], vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("sar"), vec![sym("val->i64"), sym("flt_v")], 3], want_flt], vec![sym("!="), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3], want_bpp]], vec![sym("tailcall"), "rt_prim_oob_val"]], if al_truthy(&(pass_prev_p)) {
        vec![sym("tailcall"), target, sym("dst"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3], sym("raw"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3], sym("prev"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3], vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3], sym("affine")]
    } else {
        vec![sym("tailcall"), target, sym("dst"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3], sym("raw"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3], vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3], vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3], sym("affine")]
    }]]
}

/// Checked row-only extended color kernel (flt 9/10/11, bpp 3/4/5; zero references to strip420/vp8_fancy/rgb420).
// local
fn xa_air_rt_w1r5_color_row_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_color_row_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("rw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("rw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![sym("or"), vec![sym("val->i64"), sym("flt_v")], vec![sym("val->i64"), sym("bpp_v")]],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![
                            sym("or"),
                            vec![sym("val->i64"), sym("doff_v")],
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("roff_v")],
                                vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("flt"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("flt_v")], 3]],
                    vec![sym("bpp"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3]],
                    vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                    vec![sym("roff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3]],
                    vec![sym("poff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3]],
                    vec![sym("rb"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3]],
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]],
                    vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("rb"), 0],
                        vec![sym("u>"), sym("doff"), sym("dlen")],
                        vec![sym("u>"), sym("roff"), sym("rlen")],
                        vec![sym("u>"), sym("poff"), sym("plen")]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("dreq"), sym("i64"), 0],
                        vec![sym("rreq"), sym("i64"), 0],
                        vec![sym("preq"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("flt"), 9],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("bpp"), 3],
                                    vec![sym("!="), sym("bpp"), 4],
                                    vec![sym("!="), sym("bpp"), 5]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("db"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("bpp"), 3], 3, 4]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u>"), sym("rb"), vec![sym("udiv"), vec![sym("-"), sym("dlen"), sym("doff")], sym("db")]],
                                        vec![sym("u>"), sym("rb"), vec![sym("-"), sym("rlen"), sym("roff")]],
                                        vec![sym("u>"), sym("rb"), vec![sym("shr"), vec![sym("-"), sym("plen"), sym("poff")], 1]]
                                    ],
                                    vec![sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                vec![sym("set!"), sym("dreq"), vec![sym("*"), sym("rb"), sym("db")]],
                                vec![sym("set!"), sym("rreq"), sym("rb")],
                                vec![sym("set!"), sym("preq"), vec![sym("shl"), sym("rb"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("flt"), 10],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("bpp"), 3],
                                        vec![sym("!="), sym("bpp"), 4],
                                        vec![sym("!="), sym("bpp"), 5]
                                    ],
                                    vec![sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("cw"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("rb"), 1], 1]],
                                        vec![sym("db"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("bpp"), 3], 3, 4]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("u>"), sym("rb"), vec![sym("udiv"), vec![sym("-"), sym("dlen"), sym("doff")], sym("db")]],
                                            vec![sym("u>"), sym("rb"), vec![sym("-"), sym("rlen"), sym("roff")]],
                                            vec![sym("u>"), sym("cw"), vec![sym("shr"), vec![sym("-"), sym("plen"), sym("poff")], 2]]
                                        ],
                                        vec![sym("tailcall"), "rt_prim_oob_val"]
                                    ],
                                    vec![sym("set!"), sym("dreq"), vec![sym("*"), sym("rb"), sym("db")]],
                                    vec![sym("set!"), sym("rreq"), sym("rb")],
                                    vec![sym("set!"), sym("preq"), vec![sym("shl"), sym("cw"), 2]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("flt"), 11],
                                vec![
                                    sym("progn"),
                                    vec![sym("if"), vec![sym("!="), sym("bpp"), 3], vec![sym("tailcall"), "rt_prim_oob_val"]],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("w2"), sym("i64"), vec![sym("shr"), sym("rb"), 1]]],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("u>"), sym("rb"), vec![sym("udiv"), vec![sym("-"), sym("rlen"), sym("roff")], 3]],
                                                vec![sym("u>"), sym("rb"), vec![sym("udiv"), vec![sym("-"), sym("plen"), sym("poff")], 3]],
                                                vec![
                                                    sym("u>"),
                                                    vec![sym("+"), vec![sym("shl"), sym("rb"), 1], vec![sym("shl"), sym("w2"), 1]],
                                                    vec![sym("-"), sym("dlen"), sym("doff")]
                                                ]
                                            ],
                                            vec![sym("tailcall"), "rt_prim_oob_val"]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("dreq"),
                                            vec![sym("+"), vec![sym("shl"), sym("rb"), 1], vec![sym("shl"), sym("w2"), 1]]
                                        ],
                                        vec![sym("set!"), sym("rreq"), vec![sym("*"), sym("rb"), 3]],
                                        vec![sym("set!"), sym("preq"), vec![sym("*"), sym("rb"), 3]]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("rb"), 0], vec![sym("ret"), sym("dst")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sb"), 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("rb"), 4]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("r_ov"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("dw"), sym("rw")],
                                        vec![
                                            sym("or"),
                                            vec![
                                                sym("and"),
                                                vec![sym("u<"), sym("roff"), sym("doff")],
                                                vec![sym("u<"), vec![sym("-"), sym("doff"), sym("roff")], sym("rreq")]
                                            ],
                                            vec![
                                                sym("and"),
                                                vec![sym("u<="), sym("doff"), sym("roff")],
                                                vec![sym("u<"), vec![sym("-"), sym("roff"), sym("doff")], sym("dreq")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("p_ov"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("dw"), sym("pw")],
                                        vec![
                                            sym("or"),
                                            vec![
                                                sym("and"),
                                                vec![sym("u<"), sym("poff"), sym("doff")],
                                                vec![sym("u<"), vec![sym("-"), sym("doff"), sym("poff")], sym("preq")]
                                            ],
                                            vec![
                                                sym("and"),
                                                vec![sym("u<="), sym("doff"), sym("poff")],
                                                vec![sym("u<"), vec![sym("-"), sym("poff"), sym("doff")], sym("dreq")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("in_p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("affine"), 0],
                                        vec![sym("!="), sym("sb"), 2],
                                        vec![sym("=="), sym("r_ov"), 0],
                                        vec![sym("=="), sym("p_ov"), 0],
                                        vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("out"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            vec![
                                sym("dp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11], sym("doff")]
                            ],
                            vec![
                                sym("rp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11], sym("roff")]
                            ],
                            vec![
                                sym("pp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11], sym("poff")]
                            ],
                            vec![sym("done"), sym("i64"), 0]
                        ],
                        vec![
                            sym("impl"),
                            vec![sym("wasm32"), vec![sym("progn")]],
                            vec![sym("windows"), vec![sym("progn")]],
                            vec![sym("aarch64"), vec![sym("progn")]],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("let"),
                                    vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("fbm"),
                                                    sym("i64"),
                                                    vec![sym("or"), sym("flt"), vec![sym("or"), vec![sym("shl"), sym("bpp"), 4], 512]]
                                                ],
                                                vec![
                                                    sym("hd"),
                                                    sym("i64"),
                                                    vec![sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp"), sym("rb")]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("flt"), 10], vec![sym(">"), sym("done"), 0]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("d2"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), vec![sym("+"), sym("done"), 2], sym("rb")],
                                            vec![sym("-"), sym("rb"), 2],
                                            sym("done")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1r5_color_sw",
                                    sym("flt"),
                                    sym("bpp"),
                                    sym("dp"),
                                    sym("rp"),
                                    sym("pp"),
                                    sym("rb"),
                                    0,
                                    2
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("+"), sym("d2"), 2], sym("rb")],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1r5_color_sw",
                                        sym("flt"),
                                        sym("bpp"),
                                        sym("dp"),
                                        sym("rp"),
                                        sym("pp"),
                                        sym("rb"),
                                        vec![sym("+"), sym("d2"), 2],
                                        sym("rb")
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("done"), sym("rb")],
                                vec![
                                    sym("call-void"),
                                    "rt_w1r5_color_sw",
                                    sym("flt"),
                                    sym("bpp"),
                                    sym("dp"),
                                    sym("rp"),
                                    sym("pp"),
                                    sym("rb"),
                                    sym("done"),
                                    sym("rb")
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// General color dispatcher (routes strip modes to their specialized *_ext routines, else color_row_ext).
// local
fn xa_air_rt_w1r5_color_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_color_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("=="), vec![sym("val->i64"), sym("flt_v")], 80],
                vec![sym("=="), vec![sym("val->i64"), sym("bpp_v")], 88]
            ],
            vec![
                sym("tailcall"),
                "rt_w1r5_color_strip420_ext",
                sym("flt_v"),
                sym("bpp_v"),
                sym("dst"),
                sym("doff_v"),
                sym("raw"),
                sym("roff_v"),
                sym("prev"),
                sym("poff_v"),
                sym("rb_v"),
                sym("affine")
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("=="), vec![sym("val->i64"), sym("flt_v")], 80],
                vec![sym("=="), vec![sym("val->i64"), sym("bpp_v")], 120]
            ],
            vec![
                sym("tailcall"),
                "rt_w1r5_vp8_fancy_strip_ext",
                sym("flt_v"),
                sym("bpp_v"),
                sym("dst"),
                sym("doff_v"),
                sym("raw"),
                sym("roff_v"),
                sym("prev"),
                sym("poff_v"),
                sym("rb_v"),
                sym("affine")
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("=="), vec![sym("val->i64"), sym("flt_v")], 88],
                vec![sym("=="), vec![sym("val->i64"), sym("bpp_v")], 88]
            ],
            vec![
                sym("tailcall"),
                "rt_w1r5_color_strip_rgb420_ext",
                sym("flt_v"),
                sym("bpp_v"),
                sym("dst"),
                sym("doff_v"),
                sym("raw"),
                sym("roff_v"),
                sym("prev"),
                sym("poff_v"),
                sym("rb_v"),
                sym("affine")
            ]
        ],
        vec![
            sym("tailcall"),
            "rt_w1r5_color_row_ext",
            sym("flt_v"),
            sym("bpp_v"),
            sym("dst"),
            sym("doff_v"),
            sym("raw"),
            sym("roff_v"),
            sym("prev"),
            sym("poff_v"),
            sym("rb_v"),
            sym("affine")
        ]
    ]
}

/// Checked DEFLATE fast-inflate entrypoint (flt 13): validates bounds/aliasing, clamps lim_bits/olen_lim, and calls HW.
/// State layout at dst[out_cap..out_cap+40): five i64 words [bp, olen, lim_bits, olen_lim, ran_hw].
// local
fn xa_air_rt_w1r5_inflate_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_inflate_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("rtg"), sym("i64"), vec![sym("and"), sym("rw"), 7]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("rtg"), 2],
                        vec![
                            sym("or"),
                            vec![sym("!="), sym("rtg"), 5],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                248
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_err_type_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("val->i64"), sym("flt_v")], vec![sym("val->i64"), sym("bpp_v")]],
                            7
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("doff_v")],
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("roff_v")],
                                    vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("bpp"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3]],
                        vec![sym("ocap"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                        vec![sym("send"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3]],
                        vec![sym("poff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3]],
                        vec![sym("rb"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3]],
                        vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                        vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                        vec![
                            sym("rlen"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("rtg"), 2],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 6],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]
                            ]
                        ],
                        vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), sym("bpp"), 0],
                            vec![sym("!="), sym("rb"), 0],
                            vec![sym("u>"), sym("ocap"), sym("dlen")],
                            vec![sym("u<"), vec![sym("-"), sym("dlen"), sym("ocap")], 40],
                            vec![sym("u>"), sym("send"), sym("rlen")],
                            vec![sym("u>"), sym("poff"), sym("plen")],
                            vec![sym("u<"), vec![sym("-"), sym("plen"), sym("poff")], 16384]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sb"), 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("ocap"), 5]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("in_p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("affine"), 0],
                                        vec![sym("!="), sym("sb"), 2],
                                        vec![sym("!="), sym("dw"), sym("pw")],
                                        vec![sym("or"), vec![sym("!="), sym("rtg"), 5], vec![sym("!="), sym("dw"), sym("rw")]],
                                        vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("out"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            vec![sym("dp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]],
                            vec![
                                sym("rp"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("val->i64"), sym("raw")],
                                    vec![sym("if"), vec![sym("=="), sym("rtg"), 2], 14, 11]
                                ]
                            ],
                            vec![
                                sym("pp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11], sym("poff")]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("ocap"), 32], 0],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">="), sym("send"), 8], vec![sym(">="), sym("ocap"), 288]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("bp"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], sym("ocap")]
                                    ],
                                    vec![
                                        sym("olen"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("ocap"), 8]]
                                    ],
                                    vec![
                                        sym("lb0"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("ocap"), 16]]
                                    ],
                                    vec![
                                        sym("ol0"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("ocap"), 24]]
                                    ],
                                    vec![sym("mlb"), sym("i64"), vec![sym("shl"), vec![sym("-"), sym("send"), 8], 3]],
                                    vec![sym("mol"), sym("i64"), vec![sym("-"), sym("ocap"), 288]],
                                    vec![
                                        sym("lb"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym(">"), sym("lb0"), sym("mlb")], sym("mlb"), sym("lb0")]
                                    ],
                                    vec![
                                        sym("ol"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym(">"), sym("ol0"), sym("mol")], sym("mol"), sym("ol0")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym(">="), sym("bp"), 0],
                                        vec![sym(">="), sym("olen"), 0],
                                        vec![sym(">="), sym("lb"), 0],
                                        vec![sym(">="), sym("ol"), 0],
                                        vec![sym("<="), sym("bp"), sym("lb")],
                                        vec![sym("<="), sym("olen"), sym("ol")]
                                    ],
                                    vec![
                                        sym("impl"),
                                        vec![sym("wasm32"), vec![sym("progn")]],
                                        vec![sym("windows"), vec![sym("progn")]],
                                        vec![
                                            sym("aarch64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), sym("dp")],
                                                        vec![sym("+"), sym("ocap"), 16],
                                                        sym("lb")
                                                    ],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), sym("dp")],
                                                        vec![sym("+"), sym("ocap"), 24],
                                                        sym("ol")
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("hd"),
                                                                sym("i64"),
                                                                vec![sym("call"), "rt_r5_inflate_hw", 13, sym("dp"), sym("rp"), sym("pp"), sym("ocap")]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), sym("dp")],
                                                            vec![sym("+"), sym("ocap"), 32],
                                                            sym("hd")
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("portable"),
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), sym("dp")],
                                                            vec![sym("+"), sym("ocap"), 16],
                                                            sym("lb")
                                                        ],
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), sym("dp")],
                                                            vec![sym("+"), sym("ocap"), 24],
                                                            sym("ol")
                                                        ],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("hd"),
                                                                    sym("i64"),
                                                                    vec![sym("call"), "rt_r5_png_unfilter_hw", 13, sym("dp"), sym("rp"), sym("pp"), sym("ocap")]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("store"),
                                                                sym("i64"),
                                                                vec![sym("i64->ptr"), sym("dp")],
                                                                vec![sym("+"), sym("ocap"), 32],
                                                                sym("hd")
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
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Checked JPEG SWAR token bitstream emitter entrypoint (flt 14): emits toks[soff..soff+n) via 4 KiB htab into out.
/// Writes emitted token count to out[56..59] (0 when HW unavailable or buffer needs growth); preserves all invariants.
// local
fn xa_air_rt_w1r5_jpeg_emit_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_jpeg_emit_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("rtg"), sym("i64"), vec![sym("and"), sym("rw"), 7]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("rtg"), 5],
                        vec![
                            sym("and"),
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                184
                            ],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                248
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_err_type_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("val->i64"), sym("flt_v")], vec![sym("val->i64"), sym("bpp_v")]],
                            7
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("doff_v")],
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("roff_v")],
                                    vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("bpp"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3]],
                        vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                        vec![sym("roff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3]],
                        vec![sym("poff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3]],
                        vec![sym("cnt"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3]],
                        vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                        vec![
                            sym("rlen"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                    248
                                ],
                                vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3], 2],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]
                            ]
                        ],
                        vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                        vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), sym("bpp"), 0],
                            vec![sym("!="), sym("doff"), 0],
                            vec![sym("<"), sym("dlen"), 64],
                            vec![sym("<"), sym("cnt"), 0],
                            vec![sym("u>"), sym("roff"), sym("rlen")],
                            vec![sym("u>"), sym("cnt"), vec![sym("-"), sym("rlen"), sym("roff")]],
                            vec![sym("u>"), sym("poff"), sym("plen")],
                            vec![sym("u<"), vec![sym("-"), sym("plen"), sym("poff")], 4096]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sb"), 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("cnt"), 4]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("in_p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("affine"), 0],
                                        vec![sym("!="), sym("sb"), 2],
                                        vec![sym("!="), sym("dw"), sym("pw")],
                                        vec![sym("!="), sym("dw"), sym("rw")],
                                        vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("out"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            vec![sym("dp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]],
                            vec![
                                sym("rp"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11],
                                    vec![sym("shl"), sym("roff"), 2]
                                ]
                            ],
                            vec![
                                sym("pp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11], sym("poff")]
                            ],
                            vec![
                                sym("pos"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 0]]
                            ],
                            vec![
                                sym("cap"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 4]]
                            ],
                            vec![
                                sym("bc"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 20]]
                            ],
                            vec![
                                sym("err"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 24]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("dp")],
                            56,
                            vec![sym("trunc"), sym("i32"), 0]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("hok"), sym("i64"), 1], vec![sym("hi"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("hi"), 1024],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("u>"),
                                        vec![
                                            sym("shr"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("shl"), sym("hi"), 2]]
                                            ],
                                            16
                                        ],
                                        16
                                    ],
                                    vec![sym("set!"), sym("hok"), 0]
                                ],
                                vec![sym("set!"), sym("hi"), vec![sym("+"), sym("hi"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("hok"), 1],
                                    vec![sym(">"), sym("cnt"), 0],
                                    vec![sym("=="), sym("err"), 0],
                                    vec![sym("<="), sym("cap"), sym("dlen")],
                                    vec![sym(">="), sym("pos"), 64],
                                    vec![sym("<="), sym("pos"), sym("cap")],
                                    vec![sym(">="), vec![sym("-"), sym("cap"), sym("pos")], 16],
                                    vec![sym("<="), sym("bc"), 31]
                                ],
                                vec![
                                    sym("impl"),
                                    vec![sym("wasm32"), vec![sym("progn")]],
                                    vec![sym("windows"), vec![sym("progn")]],
                                    vec![sym("aarch64"), vec![sym("progn")]],
                                    vec![
                                        sym("portable"),
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                                vec![sym("call-void"), "rt_r5_png_unfilter_hw", 14, sym("dp"), sym("rp"), sym("pp"), sym("cnt")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Checked fused 1-pass MCU-row AVX2 FDCT + Quant + Direct Huffman encoder entrypoint (flt 15).
/// mode (bpp): 0=Gray8 (n 8x8 blocks), 1=Y420 (n MCUs = 6*n blocks). Validates all quant/zz tables once per row.
// local
fn xa_air_rt_w1r5_jpeg_enc_row_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_jpeg_enc_row_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw_v"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rtag"), sym("i64"), vec![sym("and"), sym("rw"), 7]],
                    vec![
                        sym("rstr"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("rtag"), 2],
                                vec![
                                    sym("=="),
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -2], 248],
                                    16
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
                        vec![sym("=="), sym("rstr"), 0],
                        vec![
                            sym("or"),
                            vec![sym("!="), sym("rtag"), 5],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                248
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("rw")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("pw_v"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw_v")], -5], 248],
                            248
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw_v")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("val->i64"), sym("flt_v")], vec![sym("val->i64"), sym("bpp_v")]],
                            7
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("doff_v")],
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("roff_v")],
                                    vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("mode"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3]],
                        vec![sym("stride"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                        vec![sym("roff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3]],
                        vec![sym("poff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3]],
                        vec![sym("nmcu"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3]],
                        vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                        vec![
                            sym("rlen"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("rstr"), 0],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 6],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]
                            ]
                        ],
                        vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw_v")], 3]],
                        vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("mode"), 0],
                                vec![sym("!="), sym("mode"), 1],
                                vec![sym("!="), sym("mode"), 4],
                                vec![sym("!="), sym("mode"), 5],
                                vec![sym("!="), sym("mode"), 11],
                                vec![sym("!="), sym("mode"), 15]
                            ],
                            vec![sym("<"), sym("dlen"), 64],
                            vec![sym("<"), sym("nmcu"), 0],
                            vec![sym("<"), sym("stride"), 8],
                            vec![sym(">"), sym("stride"), 1048576],
                            vec![sym("<"), sym("roff"), 0],
                            vec![sym("u>"), sym("roff"), sym("rlen")],
                            vec![sym("<"), sym("poff"), 0],
                            vec![sym(">"), sym("poff"), 4096],
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("poff"), 0],
                                vec![sym("!="), sym("mode"), 0],
                                vec![sym("!="), sym("mode"), 11]
                            ],
                            vec![sym("<"), sym("plen"), 6144]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("nrows"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("poff"), 0], sym("poff"), 1]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("mode"), 8], 0],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u>"), sym("nmcu"), vec![sym("udiv"), sym("stride"), 48]],
                                    vec![
                                        sym("<"),
                                        vec![sym("-"), sym("rlen"), sym("roff")],
                                        vec![sym("*"), sym("nrows"), vec![sym("shl"), sym("stride"), 4]]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("mode"), 1], 0],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u>"), sym("nmcu"), vec![sym("shr"), sym("stride"), 3]],
                                        vec![
                                            sym("<"),
                                            vec![sym("-"), sym("rlen"), sym("roff")],
                                            vec![sym("*"), sym("nrows"), vec![sym("shl"), sym("stride"), 3]]
                                        ]
                                    ],
                                    vec![sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("!="), vec![sym("and"), sym("stride"), 1], 0],
                                        vec![sym("u>"), sym("nmcu"), vec![sym("shr"), sym("stride"), 4]],
                                        vec![sym("<"), vec![sym("-"), sym("rlen"), sym("roff")], vec![sym("*"), sym("stride"), 24]]
                                    ],
                                    vec![sym("tailcall"), "rt_prim_oob_val"]
                                ]
                            ]
                        ],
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
                                        sym("*"),
                                        sym("nrows"),
                                        vec![
                                            sym("*"),
                                            sym("nmcu"),
                                            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("mode"), 1], 0], 12, 2]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("in_p"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("affine"), 0],
                                            vec![sym("!="), sym("sb"), 2],
                                            vec![sym("!="), sym("dw"), sym("rw")],
                                            vec![sym("!="), sym("dw"), sym("pw_v")],
                                            vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                vec![
                                    sym("out"),
                                    sym("val"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("in_p"), 0],
                                        sym("dst"),
                                        vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                    ]
                                ],
                                vec![sym("dp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]],
                                vec![
                                    sym("rp"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("+"),
                                            vec![sym("val->i64"), sym("raw")],
                                            vec![sym("if"), vec![sym("!="), sym("rstr"), 0], 14, 11]
                                        ],
                                        sym("roff")
                                    ]
                                ],
                                vec![sym("pp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11]],
                                vec![
                                    sym("pos"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 0]]
                                ],
                                vec![
                                    sym("cap"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 4]]
                                ],
                                vec![
                                    sym("bc"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 20]]
                                ],
                                vec![
                                    sym("err"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 24]]
                                ],
                                vec![
                                    sym("is_opt"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("mode"), 4], 0], 1, 0]
                                ],
                                vec![sym("min_pos"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("is_opt"), 0], 4160, 64]],
                                vec![sym("min_rsv"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("is_opt"), 0], 1600, 3072]],
                                vec![
                                    sym("row_step"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("mode"), 8], 0],
                                        vec![sym("shl"), sym("stride"), 4],
                                        vec![sym("shl"), sym("stride"), 3]
                                    ]
                                ],
                                vec![sym("ok"), sym("i64"), 1],
                                vec![sym("k"), sym("i64"), 0]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("dp")],
                                56,
                                vec![sym("trunc"), sym("i32"), 0]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("dp")],
                                60,
                                vec![sym("trunc"), sym("i32"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("k"), 64],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("zz"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), 1536, sym("k")]]
                                            ]
                                        ],
                                        vec![
                                            sym("nz"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), 1600, sym("k")]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym(">"), sym("zz"), 63], vec![sym(">"), sym("nz"), 63]],
                                        vec![sym("set!"), sym("ok"), 0]
                                    ]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("is_opt"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("plen"), 18432],
                                    vec![sym("set!"), sym("ok"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("k"), 0],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), 1024],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("u>"),
                                                    vec![
                                                        sym("shr"),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("load"),
                                                                sym("i32"),
                                                                vec![sym("i64->ptr"), sym("pp")],
                                                                vec![sym("+"), 2048, vec![sym("shl"), sym("k"), 2]]
                                                            ]
                                                        ],
                                                        16
                                                    ],
                                                    16
                                                ],
                                                vec![sym("set!"), sym("ok"), 0]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ],
                                        vec![sym("set!"), sym("k"), 0],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), 2048],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("u>"),
                                                    vec![
                                                        sym("shr"),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("load"),
                                                                sym("i32"),
                                                                vec![sym("i64->ptr"), sym("pp")],
                                                                vec![sym("+"), 6144, vec![sym("shl"), sym("k"), 2]]
                                                            ]
                                                        ],
                                                        16
                                                    ],
                                                    10
                                                ],
                                                vec![sym("set!"), sym("ok"), 0]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ],
                                        vec![sym("set!"), sym("k"), 0],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), 512],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("u>"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("load"),
                                                            sym("i32"),
                                                            vec![sym("i64->ptr"), sym("pp")],
                                                            vec![sym("+"), 14340, vec![sym("shl"), sym("k"), 3]]
                                                        ]
                                                    ],
                                                    26
                                                ],
                                                vec![sym("set!"), sym("ok"), 0]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ],
                                        vec![sym("set!"), sym("k"), 0],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), 32],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("u>"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("load"),
                                                            sym("i32"),
                                                            vec![sym("i64->ptr"), sym("pp")],
                                                            vec![sym("+"), 1796, vec![sym("shl"), sym("k"), 3]]
                                                        ]
                                                    ],
                                                    27
                                                ],
                                                vec![sym("set!"), sym("ok"), 0]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("ok"), 1],
                                    vec![sym(">"), sym("nmcu"), 0],
                                    vec![sym("=="), sym("err"), 0],
                                    vec![sym("<="), sym("cap"), sym("dlen")],
                                    vec![sym(">="), sym("pos"), sym("min_pos")],
                                    vec![sym("<="), sym("pos"), sym("cap")],
                                    vec![sym(">="), vec![sym("-"), sym("cap"), sym("pos")], sym("min_rsv")],
                                    vec![sym("<="), sym("bc"), 31]
                                ],
                                vec![
                                    sym("impl"),
                                    vec![sym("wasm32"), vec![sym("progn")]],
                                    vec![sym("windows"), vec![sym("progn")]],
                                    vec![
                                        sym("aarch64"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                                vec![
                                                    sym("or"),
                                                    vec![sym("=="), sym("mode"), 0],
                                                    vec![sym("=="), sym("mode"), 1],
                                                    vec![sym("=="), sym("mode"), 11]
                                                ]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("fbm"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("or"),
                                                            15,
                                                            vec![sym("or"), vec![sym("shl"), sym("mode"), 4], vec![sym("shl"), sym("stride"), 16]]
                                                        ]
                                                    ],
                                                    vec![sym("ry"), sym("i64"), 0]
                                                ],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("<"), sym("ry"), sym("nrows")],
                                                    vec![
                                                        sym("store"),
                                                        sym("i32"),
                                                        vec![sym("i64->ptr"), sym("dp")],
                                                        56,
                                                        vec![sym("trunc"), sym("i32"), 0]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("cp"),
                                                                sym("i64"),
                                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 0]]
                                                            ],
                                                            vec![
                                                                sym("ce"),
                                                                sym("i64"),
                                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 24]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("or"),
                                                                vec![sym("!="), sym("ce"), 0],
                                                                vec![sym("<"), vec![sym("-"), sym("cap"), sym("cp")], sym("min_rsv")]
                                                            ],
                                                            vec![sym("break")]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("call-void"),
                                                        "rt_r5_jenc_hw",
                                                        sym("fbm"),
                                                        sym("dp"),
                                                        vec![sym("+"), sym("rp"), vec![sym("*"), sym("ry"), sym("row_step")]],
                                                        sym("pp"),
                                                        sym("nmcu")
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("or"),
                                                            vec![
                                                                sym("!="),
                                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 24]],
                                                                0
                                                            ],
                                                            vec![
                                                                sym("<"),
                                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 56]],
                                                                sym("nmcu")
                                                            ]
                                                        ],
                                                        vec![sym("break")]
                                                    ],
                                                    vec![sym("set!"), sym("ry"), vec![sym("+"), sym("ry"), 1]]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), sym("dp")],
                                                    60,
                                                    vec![sym("trunc"), sym("i32"), sym("ry")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("portable"),
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("fbm"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("or"),
                                                                15,
                                                                vec![sym("or"), vec![sym("shl"), sym("mode"), 4], vec![sym("shl"), sym("stride"), 16]]
                                                            ]
                                                        ],
                                                        vec![sym("ry"), sym("i64"), 0]
                                                    ],
                                                    vec![
                                                        sym("while"),
                                                        vec![sym("<"), sym("ry"), sym("nrows")],
                                                        vec![
                                                            sym("store"),
                                                            sym("i32"),
                                                            vec![sym("i64->ptr"), sym("dp")],
                                                            56,
                                                            vec![sym("trunc"), sym("i32"), 0]
                                                        ],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("cp"),
                                                                    sym("i64"),
                                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 0]]
                                                                ],
                                                                vec![
                                                                    sym("ce"),
                                                                    sym("i64"),
                                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 24]]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![
                                                                    sym("or"),
                                                                    vec![sym("!="), sym("ce"), 0],
                                                                    vec![sym("<"), vec![sym("-"), sym("cap"), sym("cp")], sym("min_rsv")]
                                                                ],
                                                                vec![sym("break")]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("call-void"),
                                                            "rt_r5_png_unfilter_hw",
                                                            sym("fbm"),
                                                            sym("dp"),
                                                            vec![sym("+"), sym("rp"), vec![sym("*"), sym("ry"), sym("row_step")]],
                                                            sym("pp"),
                                                            sym("nmcu")
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("or"),
                                                                vec![
                                                                    sym("!="),
                                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 24]],
                                                                    0
                                                                ],
                                                                vec![
                                                                    sym("<"),
                                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], 56]],
                                                                    sym("nmcu")
                                                                ]
                                                            ],
                                                            vec![sym("break")]
                                                        ],
                                                        vec![sym("set!"), sym("ry"), vec![sym("+"), sym("ry"), 1]]
                                                    ],
                                                    vec![
                                                        sym("store"),
                                                        sym("i32"),
                                                        vec![sym("i64->ptr"), sym("dp")],
                                                        60,
                                                        vec![sym("trunc"), sym("i32"), sym("ry")]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Checked fused Baseline 4:2:0 JPEG Huffman + pure-VEX AVX2 IDCT MCU-row decoder (flt 16).
/// Writes Y(16*pw) | Cb(8*cw) | Cr(8*cw) directly into dst[doff..] and updates 64B state at dst[poff..poff+64).
/// Rolls back cleanly to exact MCU boundary on markers, EOF, invalid codes, or |c|>1023 so Alien fallback is bit-exact.
// local
fn xa_air_rt_w1r5_jpeg_dec_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_jpeg_dec_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw_v"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw_v"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw_v")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw_v")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("rtg"), sym("i64"), vec![sym("and"), sym("rw"), 7]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("rtg"), 2],
                        vec![
                            sym("or"),
                            vec![sym("!="), sym("rtg"), 5],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                248
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_err_type_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("val->i64"), sym("flt_v")], vec![sym("val->i64"), sym("bpp_v")]],
                            7
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("doff_v")],
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("roff_v")],
                                    vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("mode"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3]],
                        vec![sym("pw"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                        vec![sym("send"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3]],
                        vec![sym("st_off"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3]],
                        vec![sym("nmcu"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3]],
                        vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                        vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw_v")], 3]],
                        vec![
                            sym("rlen"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("rtg"), 2],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 6],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]
                            ]
                        ],
                        vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                    ],
                    vec![sym("if"), vec![sym("u>"), sym("mode"), 3], vec![sym("tailcall"), "rt_prim_oob_val"]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sh"), sym("i64"), vec![sym("-"), 4, sym("mode")]],
                            vec![sym("ms"), sym("i64"), vec![sym("shl"), 1, sym("sh")]],
                            vec![
                                sym("min_st"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("mode"), 0],
                                    vec![sym("*"), sym("pw"), 24],
                                    vec![sym("*"), sym("pw"), vec![sym("*"), 3, sym("ms")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("pw"), sym("ms")],
                                vec![sym(">"), sym("pw"), 1048576],
                                vec![sym("!="), vec![sym("and"), sym("pw"), vec![sym("-"), sym("ms"), 1]], 0],
                                vec![sym("<"), sym("nmcu"), 0],
                                vec![sym("u>"), sym("nmcu"), vec![sym("shr"), sym("pw"), sym("sh")]],
                                vec![sym("u>"), sym("send"), sym("rlen")],
                                vec![sym("u>"), sym("st_off"), sym("dlen")],
                                vec![sym("u<"), vec![sym("-"), sym("dlen"), sym("st_off")], 64],
                                vec![sym("<"), sym("st_off"), sym("min_st")],
                                vec![sym("<"), sym("plen"), 19456]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sb"), 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("*"), sym("nmcu"), 12]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("in_p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("affine"), 0],
                                        vec![sym("!="), sym("sb"), 2],
                                        vec![sym("!="), sym("dw"), sym("pw_v")],
                                        vec![sym("or"), vec![sym("!="), sym("rtg"), 5], vec![sym("!="), sym("dw"), sym("rw")]],
                                        vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("out"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            vec![sym("dp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]],
                            vec![
                                sym("rp"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("val->i64"), sym("raw")],
                                    vec![sym("if"), vec![sym("=="), sym("rtg"), 2], 14, 11]
                                ]
                            ],
                            vec![sym("pp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11]],
                            vec![
                                sym("pos"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], sym("st_off")]
                            ],
                            vec![
                                sym("bc"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 16]]
                            ],
                            vec![sym("ok"), sym("i64"), 1],
                            vec![sym("k"), sym("i64"), 0]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("dp")],
                            vec![sym("+"), sym("st_off"), 48],
                            0
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("dp")],
                            vec![sym("+"), sym("st_off"), 56],
                            0
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), 128],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("bo"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![
                                                    sym("load"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), sym("pp")],
                                                    vec![sym("+"), 16384, vec![sym("shl"), sym("k"), 2]]
                                                ]
                                            ],
                                            65535
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym(">"), sym("bo"), 126], vec![sym("!="), vec![sym("and"), sym("bo"), 1], 0]],
                                    vec![sym("set!"), sym("ok"), 0]
                                ]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("ok"), 1],
                                vec![sym(">"), sym("nmcu"), 0],
                                vec![sym(">="), sym("pos"), 0],
                                vec![sym("<="), sym("pos"), sym("send")],
                                vec![sym(">="), sym("bc"), 0],
                                vec![sym("<="), sym("bc"), 63]
                            ],
                            vec![
                                sym("impl"),
                                vec![sym("wasm32"), vec![sym("progn")]],
                                vec![sym("windows"), vec![sym("progn")]],
                                vec![
                                    sym("aarch64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("dp")],
                                                vec![sym("+"), sym("st_off"), 56],
                                                sym("send")
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("fbm"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("or"),
                                                            15,
                                                            vec![
                                                                sym("or"),
                                                                32,
                                                                vec![
                                                                    sym("or"),
                                                                    vec![sym("shl"), sym("mode"), 12],
                                                                    vec![sym("or"), vec![sym("shl"), sym("pw"), 16], vec![sym("shl"), sym("nmcu"), 40]]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("call-void"), "rt_r5_jdec_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp"), sym("st_off")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("dp")],
                                                    vec![sym("+"), sym("st_off"), 56],
                                                    sym("send")
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("fbm"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("or"),
                                                                15,
                                                                vec![
                                                                    sym("or"),
                                                                    32,
                                                                    vec![
                                                                        sym("or"),
                                                                        vec![sym("shl"), sym("mode"), 12],
                                                                        vec![sym("or"), vec![sym("shl"), sym("pw"), 16], vec![sym("shl"), sym("nmcu"), 40]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("call-void"),
                                                        "rt_r5_png_unfilter_hw",
                                                        sym("fbm"),
                                                        sym("dp"),
                                                        sym("rp"),
                                                        sym("pp"),
                                                        sym("st_off")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Checked R5 VP8L whole-image zero-copy pixel-stream decoder entrypoint (flt=17):
/// dst=pix_u8 (!u8-vec, pixels|cc|80B state at doff), raw=s (str), roff=send, prev=all_vtabs (u8-vec), poff=vtabs_off.
// local
fn xa_air_rt_w1r5_vp8l_dec_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8l_dec_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("rw"), 7], 2],
                vec![sym("tailcall"), "rt_err_type_val"]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![
                            sym("or"),
                            vec![sym("val->i64"), sym("bpp_v")],
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("doff_v")],
                                vec![sym("or"), vec![sym("val->i64"), sym("roff_v")], vec![sym("val->i64"), sym("poff_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("st_off"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                    vec![sym("send"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3]],
                    vec![sym("vtabs_off"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3]],
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 6]],
                    vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("dlen"), 80],
                        vec![sym("u>"), sym("st_off"), vec![sym("-"), sym("dlen"), 80]],
                        vec![sym("<"), sym("send"), 16],
                        vec![sym("u>"), sym("send"), sym("rlen")],
                        vec![sym("u>"), sym("send"), 134217728],
                        vec![sym("<"), sym("plen"), 128],
                        vec![sym("u>"), sym("vtabs_off"), sym("plen")]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![sym("if"), vec![sym("=="), sym("sb"), 2], vec![sym("call-void"), "rt_w1d_sb_charge", 32]],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("in_p"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("affine"), 0],
                                    vec![sym("!="), sym("sb"), 2],
                                    vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("out"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        vec![sym("dp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]],
                        vec![sym("rp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 14]],
                        vec![sym("pp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11]],
                        vec![
                            sym("p0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], sym("st_off")]
                        ],
                        vec![
                            sym("i0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 8]]
                        ],
                        vec![
                            sym("x0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 16]]
                        ],
                        vec![
                            sym("y0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 24]]
                        ],
                        vec![
                            sym("n0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 32]]
                        ],
                        vec![
                            sym("cb0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 40]]
                        ],
                        vec![
                            sym("w0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 48]]
                        ],
                        vec![
                            sym("sh0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 56]]
                        ],
                        vec![
                            sym("str0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 64]]
                        ],
                        vec![
                            sym("cnt"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], 120]]
                        ],
                        vec![
                            sym("moff"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], 124]]
                        ],
                        vec![
                            sym("cc_sz"),
                            sym("i64"),
                            vec![sym("if"), vec![sym(">"), sym("cb0"), 0], vec![sym("shl"), 1, sym("cb0")], 0]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("dp")],
                        vec![sym("+"), sym("st_off"), 72],
                        0
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("cnt"), 1],
                            vec![sym("u>"), sym("cnt"), 512],
                            vec![sym("u>"), sym("cb0"), 11],
                            vec![sym("u>"), sym("n0"), 16777216],
                            vec![sym("<"), sym("w0"), 1],
                            vec![sym("u>"), sym("w0"), 16384],
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("sh0"), 0],
                                vec![sym("or"), vec![sym("<"), sym("sh0"), 2], vec![sym("u>"), sym("sh0"), 9]]
                            ],
                            vec![sym("u>"), vec![sym("+"), sym("n0"), sym("cc_sz")], vec![sym("shr"), sym("st_off"), 2]],
                            vec![sym("u>"), sym("i0"), sym("n0")],
                            vec![sym("u>="), sym("x0"), sym("w0")],
                            vec![sym("<"), sym("y0"), 0],
                            vec![sym("u>"), sym("y0"), vec![sym("udiv"), sym("n0"), sym("w0")]],
                            vec![sym("!="), vec![sym("+"), vec![sym("*"), sym("y0"), sym("w0")], sym("x0")], sym("i0")],
                            vec![sym("<"), sym("p0"), 0],
                            vec![sym("u>"), sym("p0"), vec![sym("shl"), vec![sym("-"), sym("send"), 16], 3]],
                            vec![sym("!="), sym("moff"), vec![sym("+"), 128, vec![sym("shl"), sym("cnt"), 3]]],
                            vec![sym("u>"), sym("moff"), sym("vtabs_off")],
                            vec![sym("u>"), vec![sym("*"), sym("cnt"), 20480], vec![sym("-"), sym("plen"), sym("vtabs_off")]]
                        ],
                        vec![sym("ret"), sym("out")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("sh0"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("h0"), sym("i64"), vec![sym("udiv"), sym("n0"), sym("w0")]],
                                vec![
                                    sym("ew"),
                                    sym("i64"),
                                    vec![
                                        sym("shr"),
                                        vec![sym("+"), sym("w0"), vec![sym("-"), vec![sym("shl"), 1, sym("sh0")], 1]],
                                        sym("sh0")
                                    ]
                                ],
                                vec![
                                    sym("eh"),
                                    sym("i64"),
                                    vec![
                                        sym("shr"),
                                        vec![sym("+"), sym("h0"), vec![sym("-"), vec![sym("shl"), 1, sym("sh0")], 1]],
                                        sym("sh0")
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), sym("str0"), sym("ew")],
                                    vec![sym("!="), vec![sym("*"), sym("h0"), sym("w0")], sym("n0")],
                                    vec![
                                        sym("u>"),
                                        vec![sym("shl"), vec![sym("*"), sym("ew"), sym("eh")], 2],
                                        vec![sym("-"), sym("vtabs_off"), sym("moff")]
                                    ]
                                ],
                                vec![sym("ret"), sym("out")]
                            ]
                        ]
                    ],
                    vec![
                        sym("impl"),
                        vec![sym("wasm32"), vec![sym("progn")]],
                        vec![sym("windows"), vec![sym("progn")]],
                        vec![sym("aarch64"), vec![sym("progn")]],
                        vec![
                            sym("portable"),
                            vec![
                                sym("let"),
                                vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("sec_off"),
                                                sym("i64"),
                                                vec![sym("+"), sym("vtabs_off"), vec![sym("*"), sym("cnt"), 20480]]
                                            ],
                                            vec![sym("sec_len"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("plen"), sym("sec_off")], 2]]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("dp")],
                                            vec![sym("+"), sym("st_off"), 72],
                                            vec![sym("or"), sym("vtabs_off"), vec![sym("shl"), sym("sec_len"), 32]]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("fbm"),
                                                    sym("i64"),
                                                    vec![sym("or"), 15, vec![sym("or"), 48, vec![sym("shl"), sym("send"), 8]]]
                                                ]
                                            ],
                                            vec![
                                                sym("call-void"),
                                                "rt_r5_png_unfilter_hw",
                                                sym("fbm"),
                                                sym("dp"),
                                                sym("rp"),
                                                sym("pp"),
                                                sym("st_off")
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// Checked in-place VP8L inverse transform on !u8-vec (flt=18, bpp=op 0..14): reuses rt_r5_vp8l_xform_hw directly.
/// dst=!u8-vec (4B/px), doff=px_off, prev=u8-vec or i32-vec (4B/px), poff=px_off, rb=px_count.
// local
fn xa_air_rt_w1r5_vp8l_xform_u8_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8l_xform_u8_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("rtg"), sym("i64"), vec![sym("and"), sym("rw"), 7]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("rtg"), 5],
                        vec![
                            sym("and"),
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                184
                            ],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                248
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_err_type_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("bpp_v")],
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("doff_v")],
                                    vec![sym("or"), vec![sym("val->i64"), sym("roff_v")], vec![sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("op"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3]],
                        vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                        vec![sym("poff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3]],
                        vec![sym("px"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3]],
                        vec![
                            sym("dlen"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3], 2]
                        ],
                        vec![
                            sym("plen"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                    248
                                ],
                                vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3], 2],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]
                            ]
                        ],
                        vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("op"), 14],
                            vec![sym("u>"), sym("doff"), sym("dlen")],
                            vec![sym("u>"), sym("px"), vec![sym("-"), sym("dlen"), sym("doff")]],
                            vec![sym("u>"), sym("poff"), sym("plen")]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("px"), 0], vec![sym("ret"), sym("dst")]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rd_l"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("op"), 1],
                                        vec![sym("=="), sym("op"), 5],
                                        vec![sym("=="), sym("op"), 6],
                                        vec![sym("=="), sym("op"), 7],
                                        vec![sym("=="), sym("op"), 10],
                                        vec![sym("=="), sym("op"), 11],
                                        vec![sym("=="), sym("op"), 12],
                                        vec![sym("=="), sym("op"), 13]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![sym("pspan"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("rd_l"), 0], vec![sym("<"), sym("doff"), 1]],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("op"), 14],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>="), sym("poff"), sym("plen")],
                                    vec![sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                vec![sym("set!"), sym("pspan"), 1]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("op"), 4], vec![sym("=="), sym("op"), 6]],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), sym("px"), vec![sym("-"), sym("plen"), sym("poff")]],
                                        vec![sym("tailcall"), "rt_prim_oob_val"]
                                    ],
                                    vec![sym("set!"), sym("pspan"), sym("px")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("op"), 2],
                                        vec![sym("=="), sym("op"), 7],
                                        vec![sym("=="), sym("op"), 8],
                                        vec![sym("=="), sym("op"), 11],
                                        vec![sym("=="), sym("op"), 12],
                                        vec![sym("=="), sym("op"), 13]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("u>="), sym("poff"), sym("plen")],
                                                vec![sym("u>"), sym("px"), vec![sym("-"), vec![sym("-"), sym("plen"), sym("poff")], 1]]
                                            ],
                                            vec![sym("tailcall"), "rt_prim_oob_val"]
                                        ],
                                        vec![sym("set!"), sym("pspan"), vec![sym("+"), sym("px"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("op"), 3],
                                            vec![sym("=="), sym("op"), 5],
                                            vec![sym("=="), sym("op"), 9],
                                            vec![sym("=="), sym("op"), 10]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("<"), sym("plen"), 2],
                                                    vec![sym("u>"), sym("poff"), vec![sym("-"), sym("plen"), 2]],
                                                    vec![sym("u>"), sym("px"), vec![sym("-"), vec![sym("-"), sym("plen"), 2], sym("poff")]]
                                                ],
                                                vec![sym("tailcall"), "rt_prim_oob_val"]
                                            ],
                                            vec![sym("set!"), sym("pspan"), vec![sym("+"), sym("px"), 2]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sb"), 2],
                            vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("px"), 4]]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("p_ov"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym(">"), sym("pspan"), 0],
                                            vec![sym("=="), sym("dw"), sym("rw")],
                                            vec![
                                                sym("or"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("u<"), sym("poff"), sym("doff")],
                                                    vec![sym("u<"), vec![sym("-"), sym("doff"), sym("poff")], sym("pspan")]
                                                ],
                                                vec![
                                                    sym("and"),
                                                    vec![sym("u<="), sym("doff"), sym("poff")],
                                                    vec![sym("u<"), vec![sym("-"), sym("poff"), sym("doff")], sym("px")]
                                                ]
                                            ]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                vec![
                                    sym("in_p"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("affine"), 0],
                                            vec![sym("!="), sym("sb"), 2],
                                            vec![sym("=="), sym("p_ov"), 0],
                                            vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                vec![
                                    sym("out"),
                                    sym("val"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("in_p"), 0],
                                        sym("dst"),
                                        vec![
                                            sym("call"),
                                            "rt_w1f_clone_u8v",
                                            sym("dst"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3],
                                            sym("sb")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("dp"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("val->i64"), sym("out")], 11],
                                        vec![sym("shl"), sym("doff"), 2]
                                    ]
                                ],
                                vec![
                                    sym("pp"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11],
                                        vec![sym("shl"), sym("poff"), 2]
                                    ]
                                ],
                                vec![sym("done"), sym("i64"), 0]
                            ],
                            vec![
                                sym("impl"),
                                vec![sym("wasm32"), vec![sym("progn")]],
                                vec![sym("windows"), vec![sym("progn")]],
                                vec![
                                    sym("aarch64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("hd"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_r5_vp8l_xform_hw",
                                                        vec![sym("or"), sym("op"), 256],
                                                        sym("dp"),
                                                        sym("pp"),
                                                        sym("px")
                                                    ]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("hm"),
                                                        sym("i64"),
                                                        vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0], 2, 1]
                                                    ],
                                                    vec![
                                                        sym("hd"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_r5_vp8l_xform_hw",
                                                            vec![sym("or"), sym("op"), vec![sym("shl"), sym("hm"), 8]],
                                                            sym("dp"),
                                                            sym("pp"),
                                                            sym("px")
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("done"), sym("px")],
                                vec![
                                    sym("call-void"),
                                    "rt_w1r5_vp8l_xform_sw",
                                    sym("op"),
                                    vec![sym("+"), sym("dp"), vec![sym("shl"), sym("done"), 2]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("op"), 14],
                                        sym("pp"),
                                        vec![sym("+"), sym("pp"), vec![sym("shl"), sym("done"), 2]]
                                    ],
                                    vec![sym("-"), sym("px"), sym("done")]
                                ]
                            ],
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Progressive 4:2:0 interleaved DC First/Refine helper (flt 19 mode 3).
// local
fn xa_air_rt_w1r5_jpeg_prog_dc_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_jpeg_prog_dc",
        vec![
            vec![sym("dst"), sym("val")],
            vec![sym("doff"), sym("i64")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff"), sym("i64")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff"), sym("i64")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("rw"), 7], 2],
                vec![sym("tailcall"), "rt_err_type_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 6]],
                    vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("dlen"), 64],
                        vec![sym("u>"), sym("doff"), vec![sym("-"), sym("dlen"), 64]],
                        vec![sym("<"), sym("roff"), 0],
                        vec![sym("u>"), sym("roff"), sym("rlen")],
                        vec![sym("u>"), sym("roff"), 134217728],
                        vec![sym("!="), sym("poff"), 0],
                        vec![sym("<"), sym("plen"), 9216]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![sym("if"), vec![sym("=="), sym("sb"), 2], vec![sym("call-void"), "rt_w1d_sb_charge", 64]],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("in_p"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("affine"), 0],
                                    vec![sym("!="), sym("sb"), 2],
                                    vec![sym("!="), sym("dw"), sym("pw")],
                                    vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("out"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        vec![sym("dp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]],
                        vec![sym("rp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 14]],
                        vec![sym("pp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11]],
                        vec![
                            sym("pos0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], sym("doff")]
                        ],
                        vec![
                            sym("al0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("doff"), 16]]
                        ],
                        vec![
                            sym("gm"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("doff"), 24]]
                        ],
                        vec![sym("mc"), sym("i64"), vec![sym("and"), sym("gm"), 65535]],
                        vec![sym("mr"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("gm"), 16], 65535]],
                        vec![sym("bw0"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("gm"), 32], 65535]],
                        vec![sym("bw1"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("gm"), 48], 65535]],
                        vec![
                            sym("off1"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("doff"), 32]]
                        ],
                        vec![
                            sym("off2"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("doff"), 40]]
                        ],
                        vec![
                            sym("ny_b"),
                            sym("i64"),
                            vec![sym("shl"), vec![sym("*"), vec![sym("*"), sym("mr"), 2], sym("bw0")], 1]
                        ],
                        vec![sym("nc_b"), sym("i64"), vec![sym("shl"), vec![sym("*"), sym("mr"), sym("bw1")], 1]]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("doff"), 56], 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym(">="), sym("pos0"), 0],
                            vec![sym("<="), sym("pos0"), sym("roff")],
                            vec![sym(">="), sym("al0"), 0],
                            vec![sym("<="), sym("al0"), 13],
                            vec![sym(">="), sym("mc"), 1],
                            vec![sym(">="), sym("mr"), 1],
                            vec![sym(">="), sym("bw0"), vec![sym("shl"), sym("mc"), 1]],
                            vec![sym(">="), sym("bw1"), sym("mc")],
                            vec![sym("u<="), sym("ny_b"), sym("off1")],
                            vec![sym("u<="), sym("off1"), sym("off2")],
                            vec![sym("u<="), sym("nc_b"), vec![sym("-"), sym("off2"), sym("off1")]],
                            vec![sym("u<="), sym("off2"), sym("doff")],
                            vec![sym("u<="), sym("nc_b"), vec![sym("-"), sym("doff"), sym("off2")]]
                        ],
                        vec![
                            sym("impl"),
                            vec![sym("wasm32"), vec![sym("progn")]],
                            vec![sym("windows"), vec![sym("progn")]],
                            vec![sym("aarch64"), vec![sym("progn")]],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("let"),
                                    vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("dp")],
                                                vec![sym("+"), sym("doff"), 56],
                                                sym("roff")
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("fbm"), sym("i64"), vec![sym("or"), 15, vec![sym("shl"), 9, 4]]]],
                                                vec![
                                                    sym("call-void"),
                                                    "rt_r5_png_unfilter_hw",
                                                    sym("fbm"),
                                                    sym("dp"),
                                                    sym("rp"),
                                                    sym("pp"),
                                                    sym("doff")
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// Progressive DC scatter helper (flt 19 mode 4): scatters s16[rb] from raw[roff..] into dst[0,128,...].
// local
fn xa_air_rt_w1r5_jpeg_prog_dc_sc_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_jpeg_prog_dc_sc",
        vec![
            vec![sym("dst"), sym("val")],
            vec![sym("doff"), sym("i64")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff"), sym("i64")],
            vec![sym("poff"), sym("i64")],
            vec![sym("rb"), sym("i64")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("rw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_err_type_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("doff"), 0],
                        vec![sym("<"), sym("rb"), 0],
                        vec![sym("u>"), sym("rb"), 1048576],
                        vec![sym("u>"), sym("roff"), sym("rlen")],
                        vec![sym("u>"), vec![sym("shl"), sym("rb"), 1], vec![sym("-"), sym("rlen"), sym("roff")]],
                        vec![sym("u>"), vec![sym("shl"), sym("rb"), 7], sym("dlen")]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sb"), 2],
                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("rb"), 6]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("in_p"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("affine"), 0],
                                    vec![sym("!="), sym("sb"), 2],
                                    vec![sym("!="), sym("dw"), sym("rw")],
                                    vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("out"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        vec![sym("dp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]],
                        vec![
                            sym("rp"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11], sym("roff")]
                        ],
                        vec![sym("k"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("poff"), 0],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("rb")],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("dp")],
                                vec![sym("shl"), sym("k"), 7],
                                vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("rp")], vec![sym("shl"), sym("k"), 1]]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("rb")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("o"), sym("i64"), vec![sym("shl"), sym("k"), 7]],
                                    vec![
                                        sym("cur"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("dp")], sym("o")]
                                        ]
                                    ],
                                    vec![
                                        sym("add"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("rp")], vec![sym("shl"), sym("k"), 1]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("add"), 0],
                                    vec![
                                        sym("store"),
                                        sym("i16"),
                                        vec![sym("i64->ptr"), sym("dp")],
                                        sym("o"),
                                        vec![sym("trunc"), sym("i16"), vec![sym("or"), sym("cur"), sym("add")]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// Progressive s16 dequant range checker helper (flt 19 mode 5): verifies -1024 <= c*q <= 1023 on all non-DC-only blocks in AVX2!
// local
fn xa_air_rt_w1r5_jpeg_prog_safe_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_jpeg_prog_safe",
        vec![
            vec![sym("dst"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("nblks"), sym("i64")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("rw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_err_type_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]],
                    vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("dlen"), 8],
                        vec![sym("<"), sym("plen"), 128],
                        vec![sym("<"), sym("nblks"), 0],
                        vec![sym("u>"), sym("nblks"), 1048576],
                        vec![sym("u>"), vec![sym("shl"), sym("nblks"), 7], sym("rlen")]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sb"), 2],
                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("nblks"), 5]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("in_p"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("affine"), 0],
                                    vec![sym("!="), sym("sb"), 2],
                                    vec![sym("!="), sym("dw"), sym("rw")],
                                    vec![sym("!="), sym("dw"), sym("pw")],
                                    vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("out"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        vec![sym("dp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]],
                        vec![sym("rp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11]],
                        vec![sym("pp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11]]
                    ],
                    vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), sym("dp")], 0, vec![sym("trunc"), sym("i8"), 0]],
                    vec![
                        sym("impl"),
                        vec![sym("wasm32"), vec![sym("progn")]],
                        vec![sym("windows"), vec![sym("progn")]],
                        vec![sym("aarch64"), vec![sym("progn")]],
                        vec![
                            sym("portable"),
                            vec![
                                sym("let"),
                                vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0],
                                    vec![
                                        sym("call-void"),
                                        "rt_r5_png_unfilter_hw",
                                        vec![sym("or"), 15, vec![sym("shl"), 10, 4]],
                                        sym("dp"),
                                        sym("rp"),
                                        sym("pp"),
                                        sym("nblks")
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// Checked R5 Progressive JPEG AC First (mode 0), AC Refine (mode 1), Strip IDCT (mode 2), DC (mode 3/4), SafeChk (mode 5) (flt 19).
// local
fn xa_air_rt_w1r5_jpeg_prog_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_jpeg_prog_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![
                            sym("or"),
                            vec![sym("val->i64"), sym("bpp_v")],
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("doff_v")],
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("roff_v")],
                                    vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]
                                ]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("mode"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3]],
                    vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                    vec![sym("roff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3]],
                    vec![sym("poff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3]],
                    vec![sym("rb"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3]],
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![sym("if"), vec![sym("u>"), sym("mode"), 5], vec![sym("tailcall"), "rt_prim_oob_val"]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("mode"), 5],
                    vec![
                        sym("tailcall"),
                        "rt_w1r5_jpeg_prog_safe",
                        sym("dst"),
                        sym("raw"),
                        sym("prev"),
                        sym("rb"),
                        sym("affine")
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("mode"), 3],
                    vec![
                        sym("tailcall"),
                        "rt_w1r5_jpeg_prog_dc",
                        sym("dst"),
                        sym("doff"),
                        sym("raw"),
                        sym("roff"),
                        sym("prev"),
                        sym("poff"),
                        sym("affine")
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("mode"), 4],
                    vec![
                        sym("tailcall"),
                        "rt_w1r5_jpeg_prog_dc_sc",
                        sym("dst"),
                        sym("doff"),
                        sym("raw"),
                        sym("roff"),
                        sym("poff"),
                        sym("rb"),
                        sym("affine")
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("mode"), 2],
                    vec![
                        sym("let"),
                        vec![vec![sym("rtg"), sym("i64"), vec![sym("and"), sym("rw"), 7]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), sym("rtg"), 5],
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("!="),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                        248
                                    ],
                                    vec![
                                        sym("!="),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                        184
                                    ]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_err_type_val"]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("rbytes"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("=="),
                                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                            248
                                        ],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3],
                                        vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3], 2]
                                    ]
                                ],
                                vec![sym("bw"), sym("i64"), sym("doff")],
                                vec![sym("by0"), sym("i64"), sym("roff")],
                                vec![sym("nrows"), sym("i64"), sym("rb")],
                                vec![sym("dst_off"), sym("i64"), sym("poff")]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("bw"), 1],
                                    vec![sym("u>"), sym("bw"), 4096],
                                    vec![sym("<"), sym("nrows"), 1],
                                    vec![sym("u>"), sym("nrows"), 4096],
                                    vec![sym("<"), sym("by0"), 0],
                                    vec![sym("u>"), sym("by0"), 65536],
                                    vec![sym("<"), sym("plen"), 192],
                                    vec![sym("<"), sym("dst_off"), 0],
                                    vec![sym("u>"), sym("dst_off"), sym("dlen")],
                                    vec![
                                        sym("u>"),
                                        vec![sym("*"), vec![sym("*"), sym("bw"), sym("nrows")], 64],
                                        vec![sym("-"), sym("dlen"), sym("dst_off")]
                                    ],
                                    vec![
                                        sym("u>"),
                                        vec![sym("*"), vec![sym("*"), vec![sym("+"), sym("by0"), sym("nrows")], sym("bw")], 128],
                                        sym("rbytes")
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("k"), sym("i64"), 0], vec![sym("ok"), sym("i64"), 1]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), 64],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("u>"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![
                                                    sym("load"),
                                                    sym("i8"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("pw"), 11]],
                                                    vec![sym("+"), 128, sym("k")]
                                                ]
                                            ],
                                            63
                                        ],
                                        vec![sym("set!"), sym("ok"), 0]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("ok"), 0], vec![sym("tailcall"), "rt_prim_oob_val"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sb"), 2],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_sb_charge",
                                    vec![sym("+"), 1, vec![sym("*"), sym("bw"), sym("nrows")]]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("in_p"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("affine"), 0],
                                                vec![sym("!="), sym("sb"), 2],
                                                vec![sym("!="), sym("dw"), sym("rw")],
                                                vec![sym("!="), sym("dw"), sym("pw")],
                                                vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("out"),
                                        sym("val"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("in_p"), 0],
                                            sym("dst"),
                                            vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                        ]
                                    ],
                                    vec![
                                        sym("dp"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11], sym("dst_off")]
                                    ],
                                    vec![
                                        sym("rp"),
                                        sym("i64"),
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11],
                                            vec![sym("shl"), vec![sym("*"), sym("by0"), sym("bw")], 7]
                                        ]
                                    ],
                                    vec![sym("pp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11]]
                                ],
                                vec![
                                    sym("impl"),
                                    vec![sym("wasm32"), vec![sym("progn")]],
                                    vec![sym("windows"), vec![sym("progn")]],
                                    vec![sym("aarch64"), vec![sym("progn")]],
                                    vec![
                                        sym("portable"),
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("fbm"),
                                                            sym("i64"),
                                                            vec![sym("or"), 15, vec![sym("or"), 128, vec![sym("shl"), sym("bw"), 8]]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("call-void"),
                                                        "rt_r5_png_unfilter_hw",
                                                        sym("fbm"),
                                                        sym("dp"),
                                                        sym("rp"),
                                                        sym("pp"),
                                                        sym("nrows")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), sym("out")]
                            ]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("rw"), 7], 2],
                            vec![sym("tailcall"), "rt_err_type_val"]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 6]],
                                vec![sym("st_off"), sym("i64"), sym("doff")],
                                vec![sym("send"), sym("i64"), sym("roff")]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("dlen"), 64],
                                    vec![sym("u>"), sym("st_off"), vec![sym("-"), sym("dlen"), 64]],
                                    vec![sym("<"), sym("send"), 0],
                                    vec![sym("u>"), sym("send"), sym("rlen")],
                                    vec![sym("u>"), sym("send"), 134217728],
                                    vec![sym("!="), sym("poff"), 0],
                                    vec![sym("<"), sym("plen"), 4608]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("sb"), 2], vec![sym("call-void"), "rt_w1d_sb_charge", 32]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("in_p"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("affine"), 0],
                                                vec![sym("!="), sym("sb"), 2],
                                                vec![sym("!="), sym("dw"), sym("pw")],
                                                vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("out"),
                                        sym("val"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("in_p"), 0],
                                            sym("dst"),
                                            vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                        ]
                                    ],
                                    vec![sym("dp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]],
                                    vec![sym("rp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 14]],
                                    vec![sym("pp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11]],
                                    vec![
                                        sym("pos0"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], sym("st_off")]
                                    ],
                                    vec![
                                        sym("bc0"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 16]]
                                    ],
                                    vec![
                                        sym("blk0"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 24]]
                                    ],
                                    vec![
                                        sym("nblks"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 32]]
                                    ],
                                    vec![
                                        sym("eb0"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 40]]
                                    ],
                                    vec![
                                        sym("prm"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("st_off"), 48]]
                                    ],
                                    vec![sym("ss"), sym("i64"), vec![sym("and"), sym("prm"), 63]],
                                    vec![sym("se"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("prm"), 8], 63]],
                                    vec![sym("al"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("prm"), 16], 15]],
                                    vec![sym("bw"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("prm"), 24], 65535]],
                                    vec![sym("cbw"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("prm"), 40], 65535]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("dp")],
                                    vec![sym("+"), sym("st_off"), 56],
                                    0
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("<"), sym("pos0"), 0],
                                        vec![sym("u>"), sym("pos0"), sym("send")],
                                        vec![sym("u>"), sym("bc0"), 63],
                                        vec![sym("<"), sym("nblks"), 1],
                                        vec![sym("u>"), sym("nblks"), 16777216],
                                        vec![sym("<"), sym("blk0"), 0],
                                        vec![sym("u>"), sym("blk0"), sym("nblks")],
                                        vec![sym("<"), sym("eb0"), 0],
                                        vec![sym("<"), sym("ss"), 1],
                                        vec![sym(">"), sym("ss"), sym("se")],
                                        vec![sym(">"), sym("se"), 63],
                                        vec![sym(">"), sym("al"), 13],
                                        vec![sym("<"), sym("bw"), 1],
                                        vec![sym("<"), sym("cbw"), 1],
                                        vec![sym(">"), sym("cbw"), sym("bw")]
                                    ],
                                    vec![sym("ret"), sym("out")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("cbh"),
                                            sym("i64"),
                                            vec![sym("udiv"), vec![sym("+"), sym("nblks"), vec![sym("-"), sym("cbw"), 1]], sym("cbw")]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), vec![sym("*"), sym("cbh"), sym("bw")], vec![sym("shr"), sym("st_off"), 7]],
                                        vec![sym("ret"), sym("out")]
                                    ]
                                ],
                                vec![
                                    sym("impl"),
                                    vec![sym("wasm32"), vec![sym("progn")]],
                                    vec![sym("windows"), vec![sym("progn")]],
                                    vec![sym("aarch64"), vec![sym("progn")]],
                                    vec![
                                        sym("portable"),
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("fbm"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("or"),
                                                                15,
                                                                vec![
                                                                    sym("or"),
                                                                    vec![sym("shl"), vec![sym("+"), 6, sym("mode")], 4],
                                                                    vec![sym("shl"), sym("send"), 8]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("call-void"),
                                                        "rt_r5_png_unfilter_hw",
                                                        sym("fbm"),
                                                        sym("dp"),
                                                        sym("rp"),
                                                        sym("pp"),
                                                        sym("st_off")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), sym("out")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Whole-plane (rb==0) or single-row sliding-window (rb==1 no-top, rb==2 has-top at slot 1) normal VP8 loop filter (flt=20 mode=7).
// local
fn xa_air_rt_w1r5_vp8_lpf_plane_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8_lpf_plane",
        vec![
            vec![sym("dst"), sym("val")],
            vec![sym("is_y"), sym("i64")],
            vec![sym("raw"), sym("val")],
            vec![sym("mbw"), sym("i64")],
            vec![sym("mbh"), sym("i64")],
            vec![sym("rb"), sym("i64")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("rw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_err_type_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                    vec![sym("paired"), sym("i64"), vec![sym("if"), vec![sym(">="), sym("is_y"), 2], 1, 0]],
                    vec![sym("uv_in_yuv"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("is_y"), 3], 1, 0]],
                    vec![sym("sz"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("is_y"), 1], 16, 8]],
                    vec![sym("st"), sym("i64"), vec![sym("*"), sym("mbw"), sym("sz")]],
                    vec![sym("s4"), sym("i64"), vec![sym("shl"), sym("st"), 2]],
                    vec![sym("sl_mode"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("rb"), 0], 1, 0]],
                    vec![sym("rows"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("sl_mode"), 0], 1, sym("mbh")]],
                    vec![
                        sym("base_off"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("!="), sym("uv_in_yuv"), 0], vec![sym("*"), 96, sym("st")], 0]
                    ],
                    vec![
                        sym("need_rows"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("paired"), 0],
                            6,
                            vec![sym("if"), vec![sym("!="), sym("sl_mode"), 0], 2, sym("mbh")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u>"), sym("rb"), 2],
                        vec![sym("u>"), sym("is_y"), 3],
                        vec![sym("and"), vec![sym("!="), sym("paired"), 0], vec![sym("=="), sym("sl_mode"), 0]],
                        vec![sym("<"), sym("mbw"), 1],
                        vec![sym("u>"), sym("mbw"), 1024],
                        vec![sym("<"), sym("rows"), 1],
                        vec![sym("u>"), sym("rows"), 1024],
                        vec![sym("u>"), vec![sym("shl"), vec![sym("*"), sym("mbw"), sym("rows")], 2], sym("rlen")],
                        vec![
                            sym("u>"),
                            vec![
                                sym("+"),
                                sym("base_off"),
                                vec![sym("*"), vec![sym("*"), sym("need_rows"), sym("sz")], sym("st")]
                            ],
                            sym("dlen")
                        ]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sb"), 2],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        vec![sym("+"), 1, vec![sym("*"), sym("mbw"), sym("rows")]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("in_p"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("affine"), 0],
                                    vec![sym("!="), sym("sb"), 2],
                                    vec![sym("!="), sym("dw"), sym("rw")],
                                    vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("out"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        vec![
                            sym("dp_b"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11], sym("base_off")]
                        ],
                        vec![sym("mp_b"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11]],
                        vec![sym("use_hw"), sym("i64"), 0],
                        vec![sym("pl_i"), sym("i64"), 0],
                        vec![sym("n_pl"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("paired"), 0], 2, 1]]
                    ],
                    vec![
                        sym("impl"),
                        vec![
                            sym("wasm32"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 1], 0],
                                vec![sym("set!"), sym("use_hw"), 1]
                            ]
                        ],
                        vec![sym("windows"), vec![sym("progn")]],
                        vec![
                            sym("aarch64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                vec![sym("set!"), sym("use_hw"), 1]
                            ]
                        ],
                        vec![
                            sym("portable"),
                            vec![
                                sym("let"),
                                vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0],
                                    vec![sym("set!"), sym("use_hw"), 2],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("fl"), 8], 0],
                                        vec![sym("set!"), sym("use_hw"), 1]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("use_hw"), 0],
                        vec![
                            sym("impl"),
                            vec![sym("wasm32"), vec![sym("progn")]],
                            vec![sym("windows"), vec![sym("progn")]],
                            vec![
                                sym("aarch64"),
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("ft"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("rb"), 2], 1, 0]],
                                        vec![
                                            sym("base_p"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("sl_mode"), 0],
                                                vec![sym("+"), sym("dp_b"), vec![sym("*"), sym("sz"), sym("st")]],
                                                sym("dp_b")
                                            ]
                                        ],
                                        vec![
                                            sym("cmd"),
                                            sym("i64"),
                                            vec![
                                                sym("or"),
                                                720896,
                                                vec![
                                                    sym("or"),
                                                    vec![sym("shl"), vec![sym("if"), vec![sym("=="), sym("is_y"), 1], 1, 0], 20],
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("shl"), sym("mbw"), 21],
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("shl"), sym("rows"), 32],
                                                            vec![sym("or"), vec![sym("shl"), sym("ft"), 43], vec![sym("shl"), sym("paired"), 44]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_r5_vp8_lpf_hw", sym("cmd"), sym("base_p"), sym("st"), sym("mp_b")],
                                    vec![sym("ret"), sym("out")]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("ft"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("rb"), 2], 1, 0]],
                                        vec![
                                            sym("base_p"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("sl_mode"), 0],
                                                vec![sym("+"), sym("dp_b"), vec![sym("*"), sym("sz"), sym("st")]],
                                                sym("dp_b")
                                            ]
                                        ],
                                        vec![
                                            sym("cmd"),
                                            sym("i64"),
                                            vec![
                                                sym("or"),
                                                720896,
                                                vec![
                                                    sym("or"),
                                                    vec![sym("shl"), vec![sym("if"), vec![sym("=="), sym("is_y"), 1], 1, 0], 20],
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("shl"), sym("mbw"), 21],
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("shl"), sym("rows"), 32],
                                                            vec![sym("or"), vec![sym("shl"), sym("ft"), 43], vec![sym("shl"), sym("paired"), 44]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_r5_vp8_lpf_hw", sym("cmd"), sym("base_p"), sym("st"), sym("mp_b")],
                                    vec![sym("ret"), sym("out")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("pl_i"), sym("n_pl")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("mby"), sym("i64"), 0],
                                vec![
                                    sym("pl_off"),
                                    sym("i64"),
                                    vec![sym("*"), vec![sym("*"), vec![sym("*"), sym("pl_i"), 3], sym("sz")], sym("st")]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("mby"), sym("rows")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("mbx"), sym("i64"), 0],
                                        vec![
                                            sym("row_p"),
                                            sym("i64"),
                                            vec![
                                                sym("+"),
                                                vec![sym("+"), sym("dp_b"), sym("pl_off")],
                                                vec![
                                                    sym("*"),
                                                    vec![sym("*"), vec![sym("if"), vec![sym("!="), sym("sl_mode"), 0], 1, sym("mby")], sym("sz")],
                                                    sym("st")
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("do_top"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("sl_mode"), 0],
                                                vec![sym("if"), vec![sym("=="), sym("rb"), 2], 1, 0],
                                                vec![sym("if"), vec![sym(">"), sym("mby"), 0], 1, 0]
                                            ]
                                        ],
                                        vec![sym("hm"), sym("i64"), vec![sym("shl"), sym("use_hw"), 12]],
                                        vec![sym("sc"), sym("i64"), vec![sym("shl"), sym("sz"), 4]]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("mbx"), sym("mbw")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("mi"),
                                                    sym("i64"),
                                                    vec![sym("shl"), vec![sym("+"), vec![sym("*"), sym("mby"), sym("mbw")], sym("mbx")], 2]
                                                ],
                                                vec![
                                                    sym("lvl"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("mp_b")], sym("mi")]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("lvl"), 0],
                                                vec![
                                                    sym("let*"),
                                                    vec![
                                                        vec![
                                                            sym("il"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("mp_b")], vec![sym("+"), sym("mi"), 1]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("hev"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("mp_b")], vec![sym("+"), sym("mi"), 2]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("sk"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("mp_b")], vec![sym("+"), sym("mi"), 3]]
                                                            ]
                                                        ],
                                                        vec![sym("blim"), sym("i64"), vec![sym("+"), vec![sym("shl"), sym("lvl"), 1], sym("il")]],
                                                        vec![
                                                            sym("mb_blh"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("or"),
                                                                vec![sym("shl"), vec![sym("+"), sym("blim"), 4], 16],
                                                                vec![sym("or"), vec![sym("shl"), sym("il"), 8], sym("hev")]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("in_blh"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("or"),
                                                                vec![sym("shl"), sym("blim"), 16],
                                                                vec![sym("or"), vec![sym("shl"), sym("il"), 8], sym("hev")]
                                                            ]
                                                        ],
                                                        vec![sym("p"), sym("i64"), vec![sym("+"), sym("row_p"), vec![sym("*"), sym("mbx"), sym("sz")]]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), sym("use_hw"), 0],
                                                        vec![
                                                            sym("progn"),
                                                            vec![
                                                                sym("if"),
                                                                vec![sym(">"), sym("mbx"), 0],
                                                                vec![
                                                                    sym("call-void"),
                                                                    "rt_r5_vp8_lpf_hw",
                                                                    vec![sym("or"), sym("hm"), vec![sym("or"), 1, sym("sc")]],
                                                                    sym("p"),
                                                                    sym("st"),
                                                                    sym("mb_blh")
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), sym("sk"), 0],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![
                                                                        sym("call-void"),
                                                                        "rt_r5_vp8_lpf_hw",
                                                                        vec![sym("or"), sym("hm"), vec![sym("or"), 3, sym("sc")]],
                                                                        vec![sym("+"), sym("p"), 4],
                                                                        sym("st"),
                                                                        sym("in_blh")
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("=="), sym("sz"), 16],
                                                                        vec![
                                                                            sym("progn"),
                                                                            vec![
                                                                                sym("call-void"),
                                                                                "rt_r5_vp8_lpf_hw",
                                                                                vec![sym("or"), sym("hm"), vec![sym("or"), 3, sym("sc")]],
                                                                                vec![sym("+"), sym("p"), 8],
                                                                                sym("st"),
                                                                                sym("in_blh")
                                                                            ],
                                                                            vec![
                                                                                sym("call-void"),
                                                                                "rt_r5_vp8_lpf_hw",
                                                                                vec![sym("or"), sym("hm"), vec![sym("or"), 3, sym("sc")]],
                                                                                vec![sym("+"), sym("p"), 12],
                                                                                sym("st"),
                                                                                sym("in_blh")
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("!="), sym("do_top"), 0],
                                                                vec![
                                                                    sym("call-void"),
                                                                    "rt_r5_vp8_lpf_hw",
                                                                    vec![sym("or"), sym("hm"), vec![sym("or"), 0, sym("sc")]],
                                                                    sym("p"),
                                                                    sym("st"),
                                                                    sym("mb_blh")
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), sym("sk"), 0],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![
                                                                        sym("call-void"),
                                                                        "rt_r5_vp8_lpf_hw",
                                                                        vec![sym("or"), sym("hm"), vec![sym("or"), 2, sym("sc")]],
                                                                        vec![sym("+"), sym("p"), sym("s4")],
                                                                        sym("st"),
                                                                        sym("in_blh")
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("=="), sym("sz"), 16],
                                                                        vec![
                                                                            sym("progn"),
                                                                            vec![
                                                                                sym("call-void"),
                                                                                "rt_r5_vp8_lpf_hw",
                                                                                vec![sym("or"), sym("hm"), vec![sym("or"), 2, sym("sc")]],
                                                                                vec![sym("+"), sym("p"), vec![sym("shl"), sym("s4"), 1]],
                                                                                sym("st"),
                                                                                sym("in_blh")
                                                                            ],
                                                                            vec![
                                                                                sym("call-void"),
                                                                                "rt_r5_vp8_lpf_hw",
                                                                                vec![sym("or"), sym("hm"), vec![sym("or"), 2, sym("sc")]],
                                                                                vec![sym("+"), sym("p"), vec![sym("*"), 3, sym("s4")]],
                                                                                sym("st"),
                                                                                sym("in_blh")
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("progn"),
                                                            vec![
                                                                sym("if"),
                                                                vec![sym(">"), sym("mbx"), 0],
                                                                vec![sym("call-void"), "rt_w1r5_vp8_lpf_sw", 1, sym("p"), sym("st"), sym("sz"), sym("mb_blh")]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), sym("sk"), 0],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![
                                                                        sym("call-void"),
                                                                        "rt_w1r5_vp8_lpf_sw",
                                                                        3,
                                                                        vec![sym("+"), sym("p"), 4],
                                                                        sym("st"),
                                                                        sym("sz"),
                                                                        sym("in_blh")
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("=="), sym("sz"), 16],
                                                                        vec![
                                                                            sym("progn"),
                                                                            vec![
                                                                                sym("call-void"),
                                                                                "rt_w1r5_vp8_lpf_sw",
                                                                                3,
                                                                                vec![sym("+"), sym("p"), 8],
                                                                                sym("st"),
                                                                                16,
                                                                                sym("in_blh")
                                                                            ],
                                                                            vec![
                                                                                sym("call-void"),
                                                                                "rt_w1r5_vp8_lpf_sw",
                                                                                3,
                                                                                vec![sym("+"), sym("p"), 12],
                                                                                sym("st"),
                                                                                16,
                                                                                sym("in_blh")
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("!="), sym("do_top"), 0],
                                                                vec![sym("call-void"), "rt_w1r5_vp8_lpf_sw", 0, sym("p"), sym("st"), sym("sz"), sym("mb_blh")]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), sym("sk"), 0],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![
                                                                        sym("call-void"),
                                                                        "rt_w1r5_vp8_lpf_sw",
                                                                        2,
                                                                        vec![sym("+"), sym("p"), sym("s4")],
                                                                        sym("st"),
                                                                        sym("sz"),
                                                                        sym("in_blh")
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("=="), sym("sz"), 16],
                                                                        vec![
                                                                            sym("progn"),
                                                                            vec![
                                                                                sym("call-void"),
                                                                                "rt_w1r5_vp8_lpf_sw",
                                                                                2,
                                                                                vec![sym("+"), sym("p"), vec![sym("shl"), sym("s4"), 1]],
                                                                                sym("st"),
                                                                                16,
                                                                                sym("in_blh")
                                                                            ],
                                                                            vec![
                                                                                sym("call-void"),
                                                                                "rt_w1r5_vp8_lpf_sw",
                                                                                2,
                                                                                vec![sym("+"), sym("p"), vec![sym("*"), 3, sym("s4")]],
                                                                                sym("st"),
                                                                                16,
                                                                                sym("in_blh")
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
                                        vec![sym("set!"), sym("mbx"), vec![sym("+"), sym("mbx"), 1]]
                                    ]
                                ],
                                vec![sym("set!"), sym("mby"), vec![sym("+"), sym("mby"), 1]]
                            ]
                        ],
                        vec![sym("set!"), sym("pl_i"), vec![sym("+"), sym("pl_i"), 1]]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// Whole-row VP8 Partition 0 intra-mode bool-decoder helper (flt=20 mode=8): writes meta[mb_w*20] directly into v8tab[1456..]!
// local
fn xa_air_rt_w1r5_vp8_p0_row_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8_p0_row",
        vec![
            vec![sym("dst"), sym("val")],
            vec![sym("p0_off"), sym("i64")],
            vec![sym("raw"), sym("val")],
            vec![sym("send"), sym("i64")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("rw"), 7], 2],
                vec![sym("tailcall"), "rt_err_type_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 6]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("dlen"), 2440],
                        vec![sym("<"), sym("p0_off"), 1456],
                        vec![sym("u>"), sym("p0_off"), vec![sym("-"), sym("dlen"), 984]],
                        vec![sym("<"), sym("send"), 0],
                        vec![sym("u>"), sym("send"), sym("rlen")],
                        vec![sym("u>"), sym("send"), 134217728]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![sym("if"), vec![sym("=="), sym("sb"), 2], vec![sym("call-void"), "rt_w1d_sb_charge", 64]],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("in_p"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("affine"), 0],
                                    vec![sym("!="), sym("sb"), 2],
                                    vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("out"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        vec![sym("dp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]],
                        vec![sym("rp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 14]],
                        vec![
                            sym("pos0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], sym("p0_off")]
                        ],
                        vec![
                            sym("rng0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("p0_off"), 16]]
                        ],
                        vec![
                            sym("bits0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("p0_off"), 24]]
                        ],
                        vec![
                            sym("mbw"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("p0_off"), 40]]
                        ],
                        vec![sym("ok"), sym("i64"), 1],
                        vec![sym("k"), sym("i64"), 0]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("dp")],
                        vec![sym("+"), sym("p0_off"), 56],
                        0
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("pos0"), 0],
                            vec![sym("u>"), sym("pos0"), sym("send")],
                            vec![sym("<"), sym("rng0"), 128],
                            vec![sym("u>"), sym("rng0"), 256],
                            vec![sym("<"), sym("bits0"), -8],
                            vec![sym(">"), sym("bits0"), 52],
                            vec![sym("<"), sym("mbw"), 1],
                            vec![sym("u>"), sym("mbw"), 1024],
                            vec![sym("u>"), vec![sym("+"), 1456, vec![sym("*"), sym("mbw"), 20]], sym("p0_off")],
                            vec![
                                sym("u>"),
                                vec![sym("+"), vec![sym("+"), sym("p0_off"), 984], vec![sym("shl"), sym("mbw"), 2]],
                                sym("dlen")
                            ]
                        ],
                        vec![sym("set!"), sym("ok"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ok"), 1],
                        vec![
                            sym("progn"),
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("k"), 18],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("tv"),
                                            sym("i64"),
                                            vec![
                                                sym("sext"),
                                                sym("i64"),
                                                vec![
                                                    sym("load"),
                                                    sym("i8"),
                                                    vec![sym("i64->ptr"), sym("dp")],
                                                    vec![sym("+"), vec![sym("+"), sym("p0_off"), 964], sym("k")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<"), sym("tv"), -9], vec![sym(">"), sym("tv"), 8]],
                                        vec![sym("set!"), sym("ok"), 0]
                                    ]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                            ],
                            vec![sym("set!"), sym("k"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("nt"), sym("i64"), vec![sym("shl"), sym("mbw"), 2]]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("nt")],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("u>"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![
                                                    sym("load"),
                                                    sym("i8"),
                                                    vec![sym("i64->ptr"), sym("dp")],
                                                    vec![sym("+"), vec![sym("+"), sym("p0_off"), 984], sym("k")]
                                                ]
                                            ],
                                            9
                                        ],
                                        vec![sym("set!"), sym("ok"), 0]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ok"), 1],
                        vec![
                            sym("impl"),
                            vec![sym("wasm32"), vec![sym("progn")]],
                            vec![sym("windows"), vec![sym("progn")]],
                            vec![
                                sym("aarch64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("fbm"), sym("i64"), vec![sym("or"), 589824, vec![sym("shl"), sym("send"), 20]]]],
                                        vec![sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("p0_off")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("let"),
                                    vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("fbm"), sym("i64"), vec![sym("or"), 589824, vec![sym("shl"), sym("send"), 20]]]],
                                            vec![sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("p0_off")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// Checked R5 VP8 Lossy Macroblock Token Bool-Decoder (mode 0) + 4x4 IDCT Add (mode 1/2/3) + Row/Plane (mode 4..8) (flt 20).
// local
fn xa_air_rt_w1r5_vp8_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![
                            sym("or"),
                            vec![sym("val->i64"), sym("bpp_v")],
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("doff_v")],
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("roff_v")],
                                    vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]
                                ]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("mode"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3]],
                    vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                    vec![sym("roff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3]],
                    vec![sym("poff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3]],
                    vec![sym("rb"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3]],
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![sym("if"), vec![sym("u>"), sym("mode"), 8], vec![sym("tailcall"), "rt_prim_oob_val"]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("mode"), 8],
                    vec![
                        sym("tailcall"),
                        "rt_w1r5_vp8_p0_row",
                        sym("dst"),
                        sym("doff"),
                        sym("raw"),
                        sym("roff"),
                        sym("affine")
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("mode"), 7],
                    vec![
                        sym("tailcall"),
                        "rt_w1r5_vp8_lpf_plane",
                        sym("dst"),
                        sym("doff"),
                        sym("raw"),
                        sym("roff"),
                        sym("poff"),
                        sym("rb"),
                        sym("affine")
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("mode"), 5], vec![sym("=="), sym("mode"), 6]],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("rw"), 7], 5],
                                vec![
                                    sym("!="),
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                    248
                                ]
                            ],
                            vec![sym("tailcall"), "rt_err_type_val"]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]],
                                vec![sym("kind"), sym("i64"), vec![sym("and"), sym("poff"), 3]],
                                vec![sym("ht"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("poff"), 2], 1]],
                                vec![sym("mbw"), sym("i64"), vec![sym("shr"), sym("poff"), 4]],
                                vec![sym("dn"), sym("i64"), sym("rb")],
                                vec![sym("stride"), sym("i64"), sym("roff")],
                                vec![sym("pxh"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("kind"), 0], 16, 8]],
                                vec![
                                    sym("mbb"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("+"), 71, vec![sym("shl"), sym("mbw"), 1]], -8]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym(">"), sym("kind"), 2],
                                    vec![sym("<"), sym("mbw"), 1],
                                    vec![sym("u>"), sym("mbw"), 1024],
                                    vec![sym("<"), sym("dn"), 0],
                                    vec![sym("u>"), sym("dn"), sym("mbw")],
                                    vec![sym("<"), sym("stride"), vec![sym("*"), sym("mbw"), sym("pxh")]],
                                    vec![sym("u>"), sym("stride"), 32767],
                                    vec![sym("u>"), sym("doff"), sym("dlen")],
                                    vec![sym("and"), vec![sym("!="), sym("ht"), 0], vec![sym("u<"), sym("doff"), sym("stride")]],
                                    vec![
                                        sym("u>"),
                                        vec![
                                            sym("+"),
                                            vec![sym("*"), vec![sym("-"), sym("pxh"), 1], sym("stride")],
                                            vec![sym("*"), sym("mbw"), sym("pxh")]
                                        ],
                                        vec![sym("-"), sym("dlen"), sym("doff")]
                                    ],
                                    vec![sym("u>"), vec![sym("+"), 1456, vec![sym("*"), sym("mbw"), 20]], sym("plen")],
                                    vec![sym("u>"), vec![sym("+"), sym("mbb"), vec![sym("*"), sym("dn"), 896]], sym("rlen")]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("dn"), 0], vec![sym("ret"), sym("dst")]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sb"), 2],
                                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("*"), sym("dn"), 4]]]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("in_p"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("affine"), 0],
                                                vec![sym("!="), sym("sb"), 2],
                                                vec![sym("!="), sym("dw"), sym("rw")],
                                                vec![sym("!="), sym("dw"), sym("pw")],
                                                vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("out"),
                                        sym("val"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("in_p"), 0],
                                            sym("dst"),
                                            vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                        ]
                                    ],
                                    vec![
                                        sym("dp"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11], sym("doff")]
                                    ],
                                    vec![sym("rp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11]],
                                    vec![sym("pp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11]]
                                ],
                                vec![
                                    sym("impl"),
                                    vec![sym("wasm32"), vec![sym("progn")]],
                                    vec![sym("windows"), vec![sym("progn")]],
                                    vec![sym("aarch64"), vec![sym("progn")]],
                                    vec![
                                        sym("portable"),
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("arg"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("or"),
                                                                sym("kind"),
                                                                vec![
                                                                    sym("or"),
                                                                    vec![sym("shl"), sym("ht"), 2],
                                                                    vec![
                                                                        sym("or"),
                                                                        vec![sym("shl"), sym("mbw"), 4],
                                                                        vec![sym("or"), vec![sym("shl"), sym("dn"), 16], vec![sym("shl"), sym("stride"), 28]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("call-void"),
                                                        "rt_r5_vp8_lpf_hw",
                                                        vec![sym("or"), 458752, vec![sym("shl"), sym("arg"), 19]],
                                                        sym("dp"),
                                                        sym("rp"),
                                                        sym("pp")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), sym("out")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("mode"), 0], vec![sym("=="), sym("mode"), 4]],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("rw"), 7], 2],
                            vec![sym("tailcall"), "rt_err_type_val"]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 6]],
                                vec![sym("mbw0"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("mode"), 0], sym("rb"), 1]],
                                vec![
                                    sym("st_off"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("=="), sym("mode"), 0], vec![sym("*"), 1152, sym("mbw0")], 0]
                                ],
                                vec![
                                    sym("lf_off"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("mode"), 0],
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), sym("st_off"), 96],
                                            vec![sym("and"), vec![sym("+"), vec![sym("shl"), sym("mbw0"), 1], 7], -8]
                                        ],
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), sym("poff"), 0],
                                    vec![sym("<"), sym("roff"), 0],
                                    vec![sym("u>"), sym("roff"), sym("rlen")],
                                    vec![sym("u>"), sym("roff"), 134217728],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("mode"), 0],
                                        vec![
                                            sym("or"),
                                            vec![sym("u>"), sym("doff"), 1],
                                            vec![sym("<"), sym("mbw0"), 1],
                                            vec![sym("u>"), sym("mbw0"), 1024],
                                            vec![sym("u>"), vec![sym("+"), sym("lf_off"), vec![sym("shl"), sym("mbw0"), 2]], sym("dlen")],
                                            vec![sym("u>"), vec![sym("+"), 1456, vec![sym("*"), sym("mbw0"), 20]], sym("plen")]
                                        ],
                                        vec![
                                            sym("or"),
                                            vec![sym("!="), sym("doff"), 0],
                                            vec![sym("<"), sym("dlen"), 64],
                                            vec![sym("<"), sym("plen"), 1456]
                                        ]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("sb"), 2], vec![sym("call-void"), "rt_w1d_sb_charge", 128]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("in_p"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("affine"), 0],
                                                vec![sym("!="), sym("sb"), 2],
                                                vec![sym("!="), sym("dw"), sym("pw")],
                                                vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("out"),
                                        sym("val"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("in_p"), 0],
                                            sym("dst"),
                                            vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                        ]
                                    ],
                                    vec![sym("dp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]],
                                    vec![sym("sp"), sym("i64"), vec![sym("+"), sym("dp"), sym("st_off")]],
                                    vec![sym("rp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 14]],
                                    vec![sym("pp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11]],
                                    vec![sym("pos0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0]],
                                    vec![sym("rng0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 16]],
                                    vec![sym("bits0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24]]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 56, 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("ok"), sym("i64"), 1], vec![sym("k"), sym("i64"), 0]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("<"), sym("pos0"), 0],
                                            vec![sym("u>"), sym("pos0"), sym("roff")],
                                            vec![sym("<"), sym("rng0"), 128],
                                            vec![sym("u>"), sym("rng0"), 256],
                                            vec![sym("<"), sym("bits0"), -8],
                                            vec![sym(">"), sym("bits0"), 52]
                                        ],
                                        vec![sym("set!"), sym("ok"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("mode"), 4],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("mbw"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], 32]],
                                                vec![
                                                    sym("mbb"),
                                                    sym("i64"),
                                                    vec![sym("and"), vec![sym("+"), 71, vec![sym("shl"), sym("mbw"), 1]], -8]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("<"), sym("mbw"), 1],
                                                    vec![sym("u>"), sym("mbw"), 1024],
                                                    vec![sym("u>"), vec![sym("+"), 1456, vec![sym("*"), sym("mbw"), 20]], sym("plen")],
                                                    vec![sym("u>"), vec![sym("+"), sym("mbb"), vec![sym("*"), sym("mbw"), 896]], sym("dlen")]
                                                ],
                                                vec![sym("set!"), sym("ok"), 0]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("k"), 16],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![
                                                    sym("u>"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), 1312, sym("k")]]
                                                    ],
                                                    15
                                                ],
                                                vec![
                                                    sym("u>"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), 1328, sym("k")]]
                                                    ],
                                                    231
                                                ]
                                            ],
                                            vec![sym("set!"), sym("ok"), 0]
                                        ],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                    ],
                                    vec![sym("set!"), sym("k"), 0],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("k"), 25],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("nzb"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), 1344, sym("k")]]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("u>"), vec![sym("and"), sym("nzb"), 15], 8],
                                                    vec![sym("u>"), vec![sym("shr"), sym("nzb"), 4], 8]
                                                ],
                                                vec![sym("set!"), sym("ok"), 0]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("ok"), 1],
                                        vec![
                                            sym("impl"),
                                            vec![sym("wasm32"), vec![sym("progn")]],
                                            vec![sym("windows"), vec![sym("progn")]],
                                            vec![
                                                sym("aarch64"),
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("=="), sym("mode"), 0],
                                                        vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("fbm"),
                                                                sym("i64"),
                                                                vec![
                                                                    sym("or"),
                                                                    65536,
                                                                    vec![
                                                                        sym("or"),
                                                                        vec![sym("shl"), sym("doff"), 20],
                                                                        vec![sym("or"), vec![sym("shl"), sym("mbw0"), 21], vec![sym("shl"), sym("roff"), 32]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp")]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("portable"),
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("fbm"),
                                                                    sym("i64"),
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("=="), sym("mode"), 4],
                                                                        vec![sym("or"), 327680, vec![sym("shl"), sym("roff"), 19]],
                                                                        vec![
                                                                            sym("or"),
                                                                            65536,
                                                                            vec![
                                                                                sym("or"),
                                                                                vec![sym("shl"), sym("doff"), 20],
                                                                                vec![sym("or"), vec![sym("shl"), sym("mbw0"), 21], vec![sym("shl"), sym("roff"), 32]]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp")]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), sym("out")]
                            ]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("rw"), 7], 5],
                                vec![
                                    sym("!="),
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                    248
                                ]
                            ],
                            vec![sym("tailcall"), "rt_err_type_val"]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]],
                                vec![sym("stride"), sym("i64"), sym("roff")],
                                vec![
                                    sym("hpx"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("mode"), 1],
                                        16,
                                        vec![sym("if"), vec![sym("=="), sym("mode"), 2], 8, 4]
                                    ]
                                ],
                                vec![sym("wpx"), sym("i64"), sym("hpx")]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("rlen"), 896],
                                    vec![sym("u>"), sym("poff"), vec![sym("-"), sym("rlen"), 896]],
                                    vec![sym("<"), sym("stride"), sym("wpx")],
                                    vec![sym("u>"), sym("stride"), 65536],
                                    vec![sym("u>"), sym("doff"), sym("dlen")],
                                    vec![
                                        sym("u>"),
                                        vec![sym("+"), vec![sym("*"), vec![sym("-"), sym("hpx"), 1], sym("stride")], sym("wpx")],
                                        vec![sym("-"), sym("dlen"), sym("doff")]
                                    ],
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("mode"), 2],
                                        vec![sym("and"), vec![sym("!="), sym("rb"), 16], vec![sym("!="), sym("rb"), 20]]
                                    ],
                                    vec![sym("and"), vec![sym("=="), sym("mode"), 3], vec![sym("u>"), sym("rb"), 23]]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("sb"), 2], vec![sym("call-void"), "rt_w1d_sb_charge", 16]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("in_p"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("affine"), 0],
                                                vec![sym("!="), sym("sb"), 2],
                                                vec![sym("!="), sym("dw"), sym("rw")],
                                                vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("out"),
                                        sym("val"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("in_p"), 0],
                                            sym("dst"),
                                            vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                        ]
                                    ],
                                    vec![
                                        sym("dp"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11], sym("doff")]
                                    ],
                                    vec![
                                        sym("rp"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("raw")], 11], sym("poff")]
                                    ]
                                ],
                                vec![
                                    sym("impl"),
                                    vec![sym("wasm32"), vec![sym("progn")]],
                                    vec![sym("windows"), vec![sym("progn")]],
                                    vec![sym("aarch64"), vec![sym("progn")]],
                                    vec![
                                        sym("portable"),
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("fbm"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("or"),
                                                                196608,
                                                                vec![
                                                                    sym("or"),
                                                                    vec![sym("shl"), sym("mode"), 20],
                                                                    vec![sym("shl"), vec![sym("if"), vec![sym("=="), sym("mode"), 1], 0, sym("rb")], 23]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("stride")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), sym("out")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Checked PNG row unfilter core (flt 0..6 ONLY; zero references to JPEG/WebP/color/inflate extensions).
// local
fn xa_air_rt_w1r5_png_core_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_png_core",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("rtg"), sym("i64"), vec![sym("and"), sym("rw"), 7]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("rtg"), 2],
                        vec![
                            sym("or"),
                            vec![sym("!="), sym("rtg"), 5],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                248
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_err_type_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("val->i64"), sym("flt_v")], vec![sym("val->i64"), sym("bpp_v")]],
                            7
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("doff_v")],
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("roff_v")],
                                    vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("flt"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("flt_v")], 3]],
                        vec![sym("bpp"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3]],
                        vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                        vec![sym("roff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3]],
                        vec![sym("poff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3]],
                        vec![sym("rb"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3]],
                        vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                        vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                        vec![
                            sym("rlen"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("rtg"), 2],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 6],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]
                            ]
                        ],
                        vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                        vec![
                            sym("bpp_ok"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("bpp"), 1],
                                    vec![sym("=="), sym("bpp"), 2],
                                    vec![sym("=="), sym("bpp"), 3],
                                    vec![sym("=="), sym("bpp"), 4],
                                    vec![sym("=="), sym("bpp"), 6],
                                    vec![sym("=="), sym("bpp"), 8]
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("uprev"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">="), sym("flt"), 2], vec![sym("<="), sym("flt"), 4]],
                                1,
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("flt"), 6],
                            vec![sym("=="), sym("bpp_ok"), 0],
                            vec![sym("u>"), sym("doff"), sym("dlen")],
                            vec![sym("u>"), sym("rb"), vec![sym("-"), sym("dlen"), sym("doff")]],
                            vec![sym("u>"), sym("roff"), sym("rlen")],
                            vec![sym("u>"), sym("rb"), vec![sym("-"), sym("rlen"), sym("roff")]],
                            vec![sym("u>"), sym("poff"), sym("plen")],
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("uprev"), 0],
                                vec![sym("u>"), sym("rb"), vec![sym("-"), sym("plen"), sym("poff")]]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("rb"), 0], vec![sym("ret"), sym("dst")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sb"), 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("rb"), 5]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("p_ov"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("uprev"), 0],
                                        vec![sym("=="), sym("dw"), sym("pw")],
                                        vec![
                                            sym("or"),
                                            vec![
                                                sym("and"),
                                                vec![sym("u<"), sym("poff"), sym("doff")],
                                                vec![sym("u<"), vec![sym("-"), sym("doff"), sym("poff")], sym("rb")]
                                            ],
                                            vec![
                                                sym("and"),
                                                vec![sym("u<="), sym("doff"), sym("poff")],
                                                vec![sym("u<"), vec![sym("-"), sym("poff"), sym("doff")], sym("rb")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("r_bwd"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("rtg"), 5],
                                        vec![sym("=="), sym("dw"), sym("rw")],
                                        vec![sym("u<"), sym("roff"), sym("doff")],
                                        vec![sym("u<"), vec![sym("-"), sym("doff"), sym("roff")], sym("rb")]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("in_p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("affine"), 0],
                                        vec![sym("!="), sym("sb"), 2],
                                        vec![sym("=="), sym("p_ov"), 0],
                                        vec![sym("=="), sym("r_bwd"), 0],
                                        vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("out"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            vec![
                                sym("dp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11], sym("doff")]
                            ],
                            vec![
                                sym("rp"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![
                                        sym("+"),
                                        vec![sym("val->i64"), sym("raw")],
                                        vec![sym("if"), vec![sym("=="), sym("rtg"), 2], 14, 11]
                                    ],
                                    sym("roff")
                                ]
                            ],
                            vec![
                                sym("pp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11], sym("poff")]
                            ],
                            vec![sym("done"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("flt"), 0],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("dp"), sym("rp")],
                                vec![sym("set!"), sym("done"), sym("rb")],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("!="), vec![sym("val->i64"), sym("out")], vec![sym("val->i64"), sym("raw")]],
                                        vec![sym("u<="), vec![sym("+"), sym("doff"), sym("rb")], sym("roff")],
                                        vec![sym("u<="), vec![sym("+"), sym("roff"), sym("rb")], sym("doff")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dp")], vec![sym("i64->ptr"), sym("rp")], sym("rb")],
                                        vec![sym("set!"), sym("done"), sym("rb")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("disj"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("=="), sym("rtg"), 2],
                                                vec![sym("!="), vec![sym("val->i64"), sym("out")], vec![sym("val->i64"), sym("raw")]],
                                                vec![sym("u<="), vec![sym("+"), sym("doff"), sym("rb")], sym("roff")],
                                                vec![sym("u<="), vec![sym("+"), sym("roff"), sym("rb")], sym("doff")]
                                            ],
                                            4096,
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("fb"),
                                        sym("i64"),
                                        vec![sym("or"), sym("flt"), vec![sym("or"), vec![sym("shl"), sym("bpp"), 4], sym("disj")]]
                                    ]
                                ],
                                vec![
                                    sym("impl"),
                                    vec![
                                        sym("wasm32"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 1], 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("hd"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_r5_png_unfilter_hw",
                                                            vec![sym("or"), sym("fb"), 256],
                                                            sym("dp"),
                                                            sym("rp"),
                                                            sym("pp"),
                                                            sym("rb")
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("windows"), vec![sym("progn")]],
                                    vec![
                                        sym("aarch64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("hd"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_r5_png_unfilter_hw",
                                                            vec![sym("or"), sym("fb"), 256],
                                                            sym("dp"),
                                                            sym("rp"),
                                                            sym("pp"),
                                                            sym("rb")
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("portable"),
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                                vec![
                                                    sym("let*"),
                                                    vec![
                                                        vec![
                                                            sym("hm"),
                                                            sym("i64"),
                                                            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0], 2, 1]
                                                        ],
                                                        vec![
                                                            sym("hd"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("call"),
                                                                "rt_r5_png_unfilter_hw",
                                                                vec![sym("or"), sym("fb"), vec![sym("shl"), sym("hm"), 8]],
                                                                sym("dp"),
                                                                sym("rp"),
                                                                sym("pp"),
                                                                sym("rb")
                                                            ]
                                                        ]
                                                    ],
                                                    vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("done"), sym("rb")],
                            vec![
                                sym("call-void"),
                                "rt_w1r5_png_unfilter_sw",
                                sym("flt"),
                                sym("bpp"),
                                sym("dp"),
                                sym("rp"),
                                sym("pp"),
                                sym("rb"),
                                sym("done")
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// General fallback R5 dispatcher (used only when flt is unknown at compile time or via `apply`).
// local
fn xa_air_rt_w1r5_png_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_png_unfilter",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("flt_v")], 7], 0],
                vec![sym("u>"), vec![sym("sar"), vec![sym("val->i64"), sym("flt_v")], 3], 6]
            ],
            vec![
                sym("let"),
                vec![vec![sym("f0"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("flt_v")], 3]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("f0"), 13],
                    vec![
                        sym("tailcall"),
                        "rt_w1r5_inflate_ext",
                        sym("flt_v"),
                        sym("bpp_v"),
                        sym("dst"),
                        sym("doff_v"),
                        sym("raw"),
                        sym("roff_v"),
                        sym("prev"),
                        sym("poff_v"),
                        sym("rb_v"),
                        sym("affine")
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("f0"), 14],
                        vec![
                            sym("tailcall"),
                            "rt_w1r5_jpeg_emit_ext",
                            sym("flt_v"),
                            sym("bpp_v"),
                            sym("dst"),
                            sym("doff_v"),
                            sym("raw"),
                            sym("roff_v"),
                            sym("prev"),
                            sym("poff_v"),
                            sym("rb_v"),
                            sym("affine")
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("f0"), 15],
                            vec![
                                sym("tailcall"),
                                "rt_w1r5_jpeg_enc_row_ext",
                                sym("flt_v"),
                                sym("bpp_v"),
                                sym("dst"),
                                sym("doff_v"),
                                sym("raw"),
                                sym("roff_v"),
                                sym("prev"),
                                sym("poff_v"),
                                sym("rb_v"),
                                sym("affine")
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("f0"), 16],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1r5_jpeg_dec_ext",
                                    sym("flt_v"),
                                    sym("bpp_v"),
                                    sym("dst"),
                                    sym("doff_v"),
                                    sym("raw"),
                                    sym("roff_v"),
                                    sym("prev"),
                                    sym("poff_v"),
                                    sym("rb_v"),
                                    sym("affine")
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("f0"), 17],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1r5_vp8l_dec_ext",
                                        sym("flt_v"),
                                        sym("bpp_v"),
                                        sym("dst"),
                                        sym("doff_v"),
                                        sym("raw"),
                                        sym("roff_v"),
                                        sym("prev"),
                                        sym("poff_v"),
                                        sym("rb_v"),
                                        sym("affine")
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("f0"), 18],
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1r5_vp8l_xform_u8_ext",
                                            sym("flt_v"),
                                            sym("bpp_v"),
                                            sym("dst"),
                                            sym("doff_v"),
                                            sym("raw"),
                                            sym("roff_v"),
                                            sym("prev"),
                                            sym("poff_v"),
                                            sym("rb_v"),
                                            sym("affine")
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("f0"), 19],
                                            vec![
                                                sym("tailcall"),
                                                "rt_w1r5_jpeg_prog_ext",
                                                sym("flt_v"),
                                                sym("bpp_v"),
                                                sym("dst"),
                                                sym("doff_v"),
                                                sym("raw"),
                                                sym("roff_v"),
                                                sym("prev"),
                                                sym("poff_v"),
                                                sym("rb_v"),
                                                sym("affine")
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("f0"), 20],
                                                vec![
                                                    sym("tailcall"),
                                                    "rt_w1r5_vp8_ext",
                                                    sym("flt_v"),
                                                    sym("bpp_v"),
                                                    sym("dst"),
                                                    sym("doff_v"),
                                                    sym("raw"),
                                                    sym("roff_v"),
                                                    sym("prev"),
                                                    sym("poff_v"),
                                                    sym("rb_v"),
                                                    sym("affine")
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym(">="), sym("f0"), 9], vec![sym("<="), sym("f0"), 11]],
                                                    vec![
                                                        sym("tailcall"),
                                                        "rt_w1r5_color_ext",
                                                        sym("flt_v"),
                                                        sym("bpp_v"),
                                                        sym("dst"),
                                                        sym("doff_v"),
                                                        sym("raw"),
                                                        sym("roff_v"),
                                                        sym("prev"),
                                                        sym("poff_v"),
                                                        sym("rb_v"),
                                                        sym("affine")
                                                    ],
                                                    vec![
                                                        sym("tailcall"),
                                                        "rt_w1r5_media_ext",
                                                        sym("flt_v"),
                                                        sym("bpp_v"),
                                                        sym("dst"),
                                                        sym("doff_v"),
                                                        sym("raw"),
                                                        sym("roff_v"),
                                                        sym("prev"),
                                                        sym("poff_v"),
                                                        sym("rb_v"),
                                                        sym("affine")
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
            sym("tailcall"),
            "rt_w1r5_png_core",
            sym("flt_v"),
            sym("bpp_v"),
            sym("dst"),
            sym("doff_v"),
            sym("raw"),
            sym("roff_v"),
            sym("prev"),
            sym("poff_v"),
            sym("rb_v"),
            sym("affine")
        ]
    ]
}

/// Portable helper: byte-wise floor average of two packed u32 ARGB words.
// local
fn xa_air_rt_w1r5_vp8l_avg2_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8l_avg2",
        vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("ret"),
            vec![
                sym("+"),
                vec![sym("and"), sym("a"), sym("b")],
                vec![sym("and"), vec![sym("shr"), vec![sym("xor"), sym("a"), sym("b")], 1], 2139062143]
            ]
        ]
    ]
}

/// Portable helper: byte-wise modular add of two packed u32 ARGB words.
// local
fn xa_air_rt_w1r5_vp8l_add_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8l_add",
        vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("ret"),
            vec![
                sym("and"),
                vec![
                    sym("xor"),
                    vec![sym("+"), vec![sym("and"), sym("a"), 2139062143], vec![sym("and"), sym("b"), 2139062143]],
                    vec![sym("and"), vec![sym("xor"), sym("a"), sym("b")], 2155905152]
                ],
                4294967295
            ]
        ]
    ]
}

/// Portable helper: sum of absolute channel differences between two packed u32 ARGB words.
// local
fn xa_air_rt_w1r5_vp8l_sad_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8l_sad",
        vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("d0"),
                    sym("i64"),
                    vec![sym("-"), vec![sym("and"), sym("a"), 255], vec![sym("and"), sym("b"), 255]]
                ],
                vec![
                    sym("d1"),
                    sym("i64"),
                    vec![
                        sym("-"),
                        vec![sym("and"), vec![sym("shr"), sym("a"), 8], 255],
                        vec![sym("and"), vec![sym("shr"), sym("b"), 8], 255]
                    ]
                ],
                vec![
                    sym("d2"),
                    sym("i64"),
                    vec![
                        sym("-"),
                        vec![sym("and"), vec![sym("shr"), sym("a"), 16], 255],
                        vec![sym("and"), vec![sym("shr"), sym("b"), 16], 255]
                    ]
                ],
                vec![
                    sym("d3"),
                    sym("i64"),
                    vec![
                        sym("-"),
                        vec![sym("and"), vec![sym("shr"), sym("a"), 24], 255],
                        vec![sym("and"), vec![sym("shr"), sym("b"), 24], 255]
                    ]
                ],
                vec![
                    sym("s0"),
                    sym("i64"),
                    vec![sym("if"), vec![sym("<"), sym("d0"), 0], vec![sym("-"), 0, sym("d0")], sym("d0")]
                ],
                vec![
                    sym("s1"),
                    sym("i64"),
                    vec![sym("if"), vec![sym("<"), sym("d1"), 0], vec![sym("-"), 0, sym("d1")], sym("d1")]
                ],
                vec![
                    sym("s2"),
                    sym("i64"),
                    vec![sym("if"), vec![sym("<"), sym("d2"), 0], vec![sym("-"), 0, sym("d2")], sym("d2")]
                ],
                vec![
                    sym("s3"),
                    sym("i64"),
                    vec![sym("if"), vec![sym("<"), sym("d3"), 0], vec![sym("-"), 0, sym("d3")], sym("d3")]
                ]
            ],
            vec![
                sym("ret"),
                vec![sym("+"), vec![sym("+"), sym("s0"), sym("s1")], vec![sym("+"), sym("s2"), sym("s3")]]
            ]
        ]
    ]
}

/// Portable helper: ClampAddSubtractFull (mode 12) or ClampAddSubtractHalf (mode 13) per channel.
// local
fn xa_air_rt_w1r5_vp8l_clamp_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8l_clamp",
        vec![
            vec![sym("mode"), sym("i64")],
            vec![sym("l"), sym("i64")],
            vec![sym("tp"), sym("i64")],
            vec![sym("tl"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("out"), sym("i64"), 0], vec![sym("sh"), sym("i64"), 0]],
            vec![
                sym("while"),
                vec![sym("<"), sym("sh"), 32],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("lc"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("l"), sym("sh")], 255]],
                        vec![sym("tc"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("tp"), sym("sh")], 255]],
                        vec![sym("tlc"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("tl"), sym("sh")], 255]],
                        vec![sym("v"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("mode"), 12],
                        vec![sym("set!"), sym("v"), vec![sym("-"), vec![sym("+"), sym("lc"), sym("tc")], sym("tlc")]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("av"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("lc"), sym("tc")], 1]],
                                vec![sym("df"), sym("i64"), vec![sym("-"), sym("av"), sym("tlc")]],
                                vec![
                                    sym("tr"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("df"), 0],
                                        vec![sym("-"), 0, vec![sym("shr"), vec![sym("-"), 0, sym("df")], 1]],
                                        vec![sym("shr"), sym("df"), 1]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("v"), vec![sym("+"), sym("av"), sym("tr")]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("v"), 0], vec![sym("set!"), sym("v"), 0]],
                    vec![sym("if"), vec![sym(">"), sym("v"), 255], vec![sym("set!"), sym("v"), 255]],
                    vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), vec![sym("shl"), sym("v"), sym("sh")]]]
                ],
                vec![sym("set!"), sym("sh"), vec![sym("+"), sym("sh"), 8]]
            ],
            vec![sym("ret"), sym("out")]
        ]
    ]
}

/// Portable exact scalar VP8L inverse transform (op 0..14) on live LE 0xAARRGGBB i32-vec payload.
// local
fn xa_air_rt_w1r5_vp8l_sw_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8l_xform_sw",
        vec![
            vec![sym("op"), sym("i64")],
            vec![sym("dp"), sym("i64")],
            vec![sym("pp"), sym("i64")],
            vec![sym("px"), sym("i64")]
        ],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("i"), sym("i64"), 0]],
            vec![
                sym("if"),
                vec![sym("=="), sym("op"), 0],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("px")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("shl"), sym("i"), 2]],
                            vec![
                                sym("w"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], sym("off")]
                                ]
                            ],
                            vec![sym("g"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 8], 255]],
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("+"), vec![sym("and"), sym("w"), 255], sym("g")], 255]
                            ],
                            vec![
                                sym("r"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("+"), vec![sym("and"), vec![sym("shr"), sym("w"), 16], 255], sym("g")],
                                    255
                                ]
                            ],
                            vec![
                                sym("nw"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    vec![sym("and"), sym("w"), 4278255360],
                                    vec![sym("or"), sym("b"), vec![sym("shl"), sym("r"), 16]]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("dp")],
                            sym("off"),
                            vec![sym("trunc"), sym("i32"), sym("nw")]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 14],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("k"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], 0]]
                            ],
                            vec![
                                sym("g2r"),
                                sym("i64"),
                                vec![sym("sar"), vec![sym("shl"), vec![sym("and"), sym("k"), 255], 56], 56]
                            ],
                            vec![
                                sym("g2b"),
                                sym("i64"),
                                vec![sym("sar"), vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("k"), 8], 255], 56], 56]
                            ],
                            vec![
                                sym("r2b"),
                                sym("i64"),
                                vec![sym("sar"), vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("k"), 16], 255], 56], 56]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("px")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("off"), sym("i64"), vec![sym("shl"), sym("i"), 2]],
                                    vec![
                                        sym("w"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], sym("off")]
                                        ]
                                    ],
                                    vec![
                                        sym("gs"),
                                        sym("i64"),
                                        vec![sym("sar"), vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("w"), 8], 255], 56], 56]
                                    ],
                                    vec![
                                        sym("r"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            vec![
                                                sym("+"),
                                                vec![sym("and"), vec![sym("shr"), sym("w"), 16], 255],
                                                vec![sym("sar"), vec![sym("*"), sym("g2r"), sym("gs")], 5]
                                            ],
                                            255
                                        ]
                                    ],
                                    vec![sym("rs"), sym("i64"), vec![sym("sar"), vec![sym("shl"), sym("r"), 56], 56]],
                                    vec![
                                        sym("b"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            vec![
                                                sym("+"),
                                                vec![sym("and"), sym("w"), 255],
                                                vec![
                                                    sym("+"),
                                                    vec![sym("sar"), vec![sym("*"), sym("g2b"), sym("gs")], 5],
                                                    vec![sym("sar"), vec![sym("*"), sym("r2b"), sym("rs")], 5]
                                                ]
                                            ],
                                            255
                                        ]
                                    ],
                                    vec![
                                        sym("nw"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            vec![sym("and"), sym("w"), 4278255360],
                                            vec![sym("or"), sym("b"), vec![sym("shl"), sym("r"), 16]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), sym("dp")],
                                    sym("off"),
                                    vec![sym("trunc"), sym("i32"), sym("nw")]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("px")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("off"), sym("i64"), vec![sym("shl"), sym("i"), 2]],
                                vec![
                                    sym("res"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], sym("off")]
                                    ]
                                ],
                                vec![sym("p"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("op"), 1],
                                vec![
                                    sym("set!"),
                                    sym("p"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], vec![sym("-"), sym("off"), 4]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("op"), 2],
                                    vec![
                                        sym("set!"),
                                        sym("p"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("off"), 4]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("op"), 3],
                                        vec![
                                            sym("set!"),
                                            sym("p"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("off"), 8]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("op"), 4],
                                            vec![
                                                sym("set!"),
                                                sym("p"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], sym("off")]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("op"), 5],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("l"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], vec![sym("-"), sym("off"), 4]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("tp"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("off"), 4]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("tr"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("off"), 8]]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("set!"),
                                                        sym("p"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_w1r5_vp8l_avg2",
                                                            vec![sym("call"), "rt_w1r5_vp8l_avg2", sym("l"), sym("tr")],
                                                            sym("tp")
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("op"), 6],
                                                    vec![
                                                        sym("set!"),
                                                        sym("p"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_w1r5_vp8l_avg2",
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], vec![sym("-"), sym("off"), 4]]
                                                            ],
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], sym("off")]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("op"), 7],
                                                        vec![
                                                            sym("set!"),
                                                            sym("p"),
                                                            vec![
                                                                sym("call"),
                                                                "rt_w1r5_vp8l_avg2",
                                                                vec![
                                                                    sym("zext"),
                                                                    sym("i64"),
                                                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], vec![sym("-"), sym("off"), 4]]
                                                                ],
                                                                vec![
                                                                    sym("zext"),
                                                                    sym("i64"),
                                                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("off"), 4]]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), sym("op"), 8],
                                                            vec![
                                                                sym("set!"),
                                                                sym("p"),
                                                                vec![
                                                                    sym("call"),
                                                                    "rt_w1r5_vp8l_avg2",
                                                                    vec![
                                                                        sym("zext"),
                                                                        sym("i64"),
                                                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], sym("off")]
                                                                    ],
                                                                    vec![
                                                                        sym("zext"),
                                                                        sym("i64"),
                                                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("off"), 4]]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), sym("op"), 9],
                                                                vec![
                                                                    sym("set!"),
                                                                    sym("p"),
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_w1r5_vp8l_avg2",
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("off"), 4]]
                                                                        ],
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("off"), 8]]
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("=="), sym("op"), 10],
                                                                    vec![
                                                                        sym("let"),
                                                                        vec![
                                                                            vec![
                                                                                sym("a1"),
                                                                                sym("i64"),
                                                                                vec![
                                                                                    sym("call"),
                                                                                    "rt_w1r5_vp8l_avg2",
                                                                                    vec![
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], vec![sym("-"), sym("off"), 4]]
                                                                                    ],
                                                                                    vec![
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], sym("off")]
                                                                                    ]
                                                                                ]
                                                                            ],
                                                                            vec![
                                                                                sym("a2"),
                                                                                sym("i64"),
                                                                                vec![
                                                                                    sym("call"),
                                                                                    "rt_w1r5_vp8l_avg2",
                                                                                    vec![
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("off"), 4]]
                                                                                    ],
                                                                                    vec![
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("off"), 8]]
                                                                                    ]
                                                                                ]
                                                                            ]
                                                                        ],
                                                                        vec![sym("set!"), sym("p"), vec![sym("call"), "rt_w1r5_vp8l_avg2", sym("a1"), sym("a2")]]
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("=="), sym("op"), 11],
                                                                        vec![
                                                                            sym("let*"),
                                                                            vec![
                                                                                vec![
                                                                                    sym("l"),
                                                                                    sym("i64"),
                                                                                    vec![
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], vec![sym("-"), sym("off"), 4]]
                                                                                    ]
                                                                                ],
                                                                                vec![
                                                                                    sym("tl"),
                                                                                    sym("i64"),
                                                                                    vec![
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], sym("off")]
                                                                                    ]
                                                                                ],
                                                                                vec![
                                                                                    sym("tp"),
                                                                                    sym("i64"),
                                                                                    vec![
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("off"), 4]]
                                                                                    ]
                                                                                ],
                                                                                vec![sym("pl"), sym("i64"), vec![sym("call"), "rt_w1r5_vp8l_sad", sym("tp"), sym("tl")]],
                                                                                vec![sym("pt"), sym("i64"), vec![sym("call"), "rt_w1r5_vp8l_sad", sym("l"), sym("tl")]]
                                                                            ],
                                                                            vec![
                                                                                sym("set!"),
                                                                                sym("p"),
                                                                                vec![sym("if"), vec![sym("<"), sym("pl"), sym("pt")], sym("l"), sym("tp")]
                                                                            ]
                                                                        ],
                                                                        vec![
                                                                            sym("let"),
                                                                            vec![
                                                                                vec![
                                                                                    sym("l"),
                                                                                    sym("i64"),
                                                                                    vec![
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("dp")], vec![sym("-"), sym("off"), 4]]
                                                                                    ]
                                                                                ],
                                                                                vec![
                                                                                    sym("tl"),
                                                                                    sym("i64"),
                                                                                    vec![
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], sym("off")]
                                                                                    ]
                                                                                ],
                                                                                vec![
                                                                                    sym("tp"),
                                                                                    sym("i64"),
                                                                                    vec![
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pp")], vec![sym("+"), sym("off"), 4]]
                                                                                    ]
                                                                                ]
                                                                            ],
                                                                            vec![
                                                                                sym("set!"),
                                                                                sym("p"),
                                                                                vec![sym("call"), "rt_w1r5_vp8l_clamp", sym("op"), sym("l"), sym("tp"), sym("tl")]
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
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("dp")],
                                sym("off"),
                                vec![sym("trunc"), sym("i32"), vec![sym("call"), "rt_w1r5_vp8l_add", sym("res"), sym("p")]]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ]
            ]
        ]
    ]
}

/// Checked VP8L inverse transform entrypoint: validates tags, wrap-free bounds, aliasing, fuel, and dispatches HW.
// local
fn xa_air_rt_w1r5_vp8l_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8l_xform",
        vec![
            vec![sym("op_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("px_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        184
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248],
                        184
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("pw")]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("op_v")], 7], 0],
                vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![
                            sym("or"),
                            vec![sym("val->i64"), sym("doff_v")],
                            vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("px_v")]]
                        ],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("op"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("op_v")], 3]],
                    vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                    vec![sym("poff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3]],
                    vec![sym("px"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("px_v")], 3]],
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u>"), sym("op"), 14],
                        vec![sym("u>"), sym("doff"), sym("dlen")],
                        vec![sym("u>"), sym("px"), vec![sym("-"), sym("dlen"), sym("doff")]],
                        vec![sym("u>"), sym("poff"), sym("plen")]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![sym("if"), vec![sym("=="), sym("px"), 0], vec![sym("ret"), sym("dst")]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rd_l"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("op"), 1],
                                    vec![sym("=="), sym("op"), 5],
                                    vec![sym("=="), sym("op"), 6],
                                    vec![sym("=="), sym("op"), 7],
                                    vec![sym("=="), sym("op"), 10],
                                    vec![sym("=="), sym("op"), 11],
                                    vec![sym("=="), sym("op"), 12],
                                    vec![sym("=="), sym("op"), 13]
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![sym("pspan"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("rd_l"), 0], vec![sym("<"), sym("doff"), 1]],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("op"), 14],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("u>="), sym("poff"), sym("plen")],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![sym("set!"), sym("pspan"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("op"), 4], vec![sym("=="), sym("op"), 6]],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("px"), vec![sym("-"), sym("plen"), sym("poff")]],
                                    vec![sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                vec![sym("set!"), sym("pspan"), sym("px")]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("op"), 2],
                                    vec![sym("=="), sym("op"), 7],
                                    vec![sym("=="), sym("op"), 8],
                                    vec![sym("=="), sym("op"), 11],
                                    vec![sym("=="), sym("op"), 12],
                                    vec![sym("=="), sym("op"), 13]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("u>="), sym("poff"), sym("plen")],
                                            vec![sym("u>"), sym("px"), vec![sym("-"), vec![sym("-"), sym("plen"), sym("poff")], 1]]
                                        ],
                                        vec![sym("tailcall"), "rt_prim_oob_val"]
                                    ],
                                    vec![sym("set!"), sym("pspan"), vec![sym("+"), sym("px"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("op"), 3],
                                        vec![sym("=="), sym("op"), 5],
                                        vec![sym("=="), sym("op"), 9],
                                        vec![sym("=="), sym("op"), 10]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("<"), sym("plen"), 2],
                                                vec![sym("u>"), sym("poff"), vec![sym("-"), sym("plen"), 2]],
                                                vec![sym("u>"), sym("px"), vec![sym("-"), vec![sym("-"), sym("plen"), 2], sym("poff")]]
                                            ],
                                            vec![sym("tailcall"), "rt_prim_oob_val"]
                                        ],
                                        vec![sym("set!"), sym("pspan"), vec![sym("+"), sym("px"), 2]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sb"), 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("px"), 4]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("p_ov"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym(">"), sym("pspan"), 0],
                                        vec![sym("=="), sym("dw"), sym("pw")],
                                        vec![
                                            sym("or"),
                                            vec![
                                                sym("and"),
                                                vec![sym("u<"), sym("poff"), sym("doff")],
                                                vec![sym("u<"), vec![sym("-"), sym("doff"), sym("poff")], sym("pspan")]
                                            ],
                                            vec![
                                                sym("and"),
                                                vec![sym("u<="), sym("doff"), sym("poff")],
                                                vec![sym("u<"), vec![sym("-"), sym("poff"), sym("doff")], sym("px")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("in_p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("affine"), 0],
                                        vec![sym("!="), sym("sb"), 2],
                                        vec![sym("=="), sym("p_ov"), 0],
                                        vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("out"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    vec![sym("call"), "rt_w1f_clone_i32v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            vec![
                                sym("dp"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("val->i64"), sym("out")], 11],
                                    vec![sym("shl"), sym("doff"), 2]
                                ]
                            ],
                            vec![
                                sym("pp"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11],
                                    vec![sym("shl"), sym("poff"), 2]
                                ]
                            ],
                            vec![sym("done"), sym("i64"), 0]
                        ],
                        vec![
                            sym("impl"),
                            vec![
                                sym("wasm32"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 1], 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("hd"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_r5_vp8l_xform_hw",
                                                    vec![sym("or"), sym("op"), 256],
                                                    sym("dp"),
                                                    sym("pp"),
                                                    sym("px")
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ],
                            vec![sym("windows"), vec![sym("progn")]],
                            vec![
                                sym("aarch64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("hd"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_r5_vp8l_xform_hw",
                                                    vec![sym("or"), sym("op"), 256],
                                                    sym("dp"),
                                                    sym("pp"),
                                                    sym("px")
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("let"),
                                    vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("hm"),
                                                    sym("i64"),
                                                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0], 2, 1]
                                                ],
                                                vec![
                                                    sym("hd"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_r5_vp8l_xform_hw",
                                                        vec![sym("or"), sym("op"), vec![sym("shl"), sym("hm"), 8]],
                                                        sym("dp"),
                                                        sym("pp"),
                                                        sym("px")
                                                    ]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("done"), sym("px")],
                            vec![
                                sym("call-void"),
                                "rt_w1r5_vp8l_xform_sw",
                                sym("op"),
                                vec![sym("+"), sym("dp"), vec![sym("shl"), sym("done"), 2]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("op"), 14],
                                    sym("pp"),
                                    vec![sym("+"), sym("pp"), vec![sym("shl"), sym("done"), 2]]
                                ],
                                vec![sym("-"), sym("px"), sym("done")]
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Helper: clamp a signed i64 sample to [0, 255].
// local
fn xa_air_rt_w1r5_clamp255_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_clamp255",
        vec![vec![sym("v"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("if"), vec![sym("<"), sym("v"), 0], vec![sym("ret"), 0]],
        vec![sym("if"), vec![sym(">"), sym("v"), 255], vec![sym("ret"), 255]],
        vec![sym("ret"), sym("v")]
    ]
}

/// Exact 64-bit scalar Loeffler 8x8 IDCT (Pass 1 cols into stack scratch, Pass 2 rows into packed i32 dst).
// local
fn xa_air_rt_w1r5_idct_sw_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_idct8x8_sw",
        vec![vec![sym("dp"), sym("i64")], vec![sym("stride4"), sym("i64")], vec![sym("cp"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("ws"), sym("ptr"), vec![sym("alloca"), 512]],
                vec![sym("c"), sym("i64"), 0],
                vec![sym("r"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("c"), 8],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("b"), sym("i64"), vec![sym("shl"), sym("c"), 3]],
                        vec![
                            sym("d0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], sym("b")]
                        ],
                        vec![
                            sym("d1"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], vec![sym("+"), sym("b"), 64]]
                        ],
                        vec![
                            sym("d2"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], vec![sym("+"), sym("b"), 128]]
                        ],
                        vec![
                            sym("d3"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], vec![sym("+"), sym("b"), 192]]
                        ],
                        vec![
                            sym("d4"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], vec![sym("+"), sym("b"), 256]]
                        ],
                        vec![
                            sym("d5"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], vec![sym("+"), sym("b"), 320]]
                        ],
                        vec![
                            sym("d6"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], vec![sym("+"), sym("b"), 384]]
                        ],
                        vec![
                            sym("d7"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], vec![sym("+"), sym("b"), 448]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("or"),
                                vec![sym("or"), vec![sym("or"), sym("d1"), sym("d2")], vec![sym("or"), sym("d3"), sym("d4")]],
                                vec![sym("or"), vec![sym("or"), sym("d5"), sym("d6")], sym("d7")]
                            ],
                            0
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("dc"), sym("i64"), vec![sym("shl"), sym("d0"), 2]]],
                            vec![sym("store"), sym("i64"), sym("ws"), sym("b"), sym("dc")],
                            vec![sym("store"), sym("i64"), sym("ws"), vec![sym("+"), sym("b"), 64], sym("dc")],
                            vec![sym("store"), sym("i64"), sym("ws"), vec![sym("+"), sym("b"), 128], sym("dc")],
                            vec![sym("store"), sym("i64"), sym("ws"), vec![sym("+"), sym("b"), 192], sym("dc")],
                            vec![sym("store"), sym("i64"), sym("ws"), vec![sym("+"), sym("b"), 256], sym("dc")],
                            vec![sym("store"), sym("i64"), sym("ws"), vec![sym("+"), sym("b"), 320], sym("dc")],
                            vec![sym("store"), sym("i64"), sym("ws"), vec![sym("+"), sym("b"), 384], sym("dc")],
                            vec![sym("store"), sym("i64"), sym("ws"), vec![sym("+"), sym("b"), 448], sym("dc")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("z1"), sym("i64"), vec![sym("*"), vec![sym("+"), sym("d2"), sym("d6")], 4433]],
                                vec![sym("tmp2"), sym("i64"), vec![sym("+"), sym("z1"), vec![sym("*"), sym("d6"), -15137]]],
                                vec![sym("tmp3"), sym("i64"), vec![sym("+"), sym("z1"), vec![sym("*"), sym("d2"), 6270]]],
                                vec![sym("tmp0"), sym("i64"), vec![sym("shl"), vec![sym("+"), sym("d0"), sym("d4")], 13]],
                                vec![sym("tmp1"), sym("i64"), vec![sym("shl"), vec![sym("-"), sym("d0"), sym("d4")], 13]],
                                vec![sym("t10"), sym("i64"), vec![sym("+"), sym("tmp0"), sym("tmp3")]],
                                vec![sym("t13"), sym("i64"), vec![sym("-"), sym("tmp0"), sym("tmp3")]],
                                vec![sym("t11"), sym("i64"), vec![sym("+"), sym("tmp1"), sym("tmp2")]],
                                vec![sym("t12"), sym("i64"), vec![sym("-"), sym("tmp1"), sym("tmp2")]],
                                vec![sym("oz1"), sym("i64"), vec![sym("+"), sym("d7"), sym("d1")]],
                                vec![sym("oz2"), sym("i64"), vec![sym("+"), sym("d5"), sym("d3")]],
                                vec![sym("oz3"), sym("i64"), vec![sym("+"), sym("d7"), sym("d3")]],
                                vec![sym("oz4"), sym("i64"), vec![sym("+"), sym("d5"), sym("d1")]],
                                vec![sym("oz5"), sym("i64"), vec![sym("*"), vec![sym("+"), sym("oz3"), sym("oz4")], 9633]],
                                vec![sym("mz1"), sym("i64"), vec![sym("*"), sym("oz1"), -7373]],
                                vec![sym("mz2"), sym("i64"), vec![sym("*"), sym("oz2"), -20995]],
                                vec![sym("mz3"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("oz3"), -16069], sym("oz5")]],
                                vec![sym("mz4"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("oz4"), -3196], sym("oz5")]],
                                vec![
                                    sym("s0"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("*"), sym("d7"), 2446], vec![sym("+"), sym("mz1"), sym("mz3")]]
                                ],
                                vec![
                                    sym("s1"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("*"), sym("d5"), 16819], vec![sym("+"), sym("mz2"), sym("mz4")]]
                                ],
                                vec![
                                    sym("s2"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("*"), sym("d3"), 25172], vec![sym("+"), sym("mz2"), sym("mz3")]]
                                ],
                                vec![
                                    sym("s3"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("*"), sym("d1"), 12299], vec![sym("+"), sym("mz1"), sym("mz4")]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                sym("b"),
                                vec![sym("sar"), vec![sym("+"), vec![sym("+"), sym("t10"), sym("s3")], 1024], 11]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                vec![sym("+"), sym("b"), 64],
                                vec![sym("sar"), vec![sym("+"), vec![sym("+"), sym("t11"), sym("s2")], 1024], 11]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                vec![sym("+"), sym("b"), 128],
                                vec![sym("sar"), vec![sym("+"), vec![sym("+"), sym("t12"), sym("s1")], 1024], 11]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                vec![sym("+"), sym("b"), 192],
                                vec![sym("sar"), vec![sym("+"), vec![sym("+"), sym("t13"), sym("s0")], 1024], 11]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                vec![sym("+"), sym("b"), 256],
                                vec![sym("sar"), vec![sym("+"), vec![sym("-"), sym("t13"), sym("s0")], 1024], 11]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                vec![sym("+"), sym("b"), 320],
                                vec![sym("sar"), vec![sym("+"), vec![sym("-"), sym("t12"), sym("s1")], 1024], 11]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                vec![sym("+"), sym("b"), 384],
                                vec![sym("sar"), vec![sym("+"), vec![sym("-"), sym("t11"), sym("s2")], 1024], 11]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                vec![sym("+"), sym("b"), 448],
                                vec![sym("sar"), vec![sym("+"), vec![sym("-"), sym("t10"), sym("s3")], 1024], 11]
                            ]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("r"), 8],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("rb"), sym("i64"), vec![sym("shl"), sym("r"), 6]],
                        vec![sym("doff"), sym("i64"), vec![sym("shl"), vec![sym("*"), sym("r"), sym("stride4")], 2]],
                        vec![sym("w0"), sym("i64"), vec![sym("load"), sym("i64"), sym("ws"), sym("rb")]],
                        vec![sym("w1"), sym("i64"), vec![sym("load"), sym("i64"), sym("ws"), vec![sym("+"), sym("rb"), 8]]],
                        vec![sym("w2"), sym("i64"), vec![sym("load"), sym("i64"), sym("ws"), vec![sym("+"), sym("rb"), 16]]],
                        vec![sym("w3"), sym("i64"), vec![sym("load"), sym("i64"), sym("ws"), vec![sym("+"), sym("rb"), 24]]],
                        vec![sym("w4"), sym("i64"), vec![sym("load"), sym("i64"), sym("ws"), vec![sym("+"), sym("rb"), 32]]],
                        vec![sym("w5"), sym("i64"), vec![sym("load"), sym("i64"), sym("ws"), vec![sym("+"), sym("rb"), 40]]],
                        vec![sym("w6"), sym("i64"), vec![sym("load"), sym("i64"), sym("ws"), vec![sym("+"), sym("rb"), 48]]],
                        vec![sym("w7"), sym("i64"), vec![sym("load"), sym("i64"), sym("ws"), vec![sym("+"), sym("rb"), 56]]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("or"),
                                vec![sym("or"), vec![sym("or"), sym("w1"), sym("w2")], vec![sym("or"), sym("w3"), sym("w4")]],
                                vec![sym("or"), vec![sym("or"), sym("w5"), sym("w6")], sym("w7")]
                            ],
                            0
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("v"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![sym("+"), 128, vec![sym("sar"), vec![sym("+"), sym("w0"), 16], 5]]
                                    ]
                                ],
                                vec![
                                    sym("pw"),
                                    sym("i64"),
                                    vec![
                                        sym("or"),
                                        sym("v"),
                                        vec![
                                            sym("or"),
                                            vec![sym("shl"), sym("v"), 8],
                                            vec![sym("or"), vec![sym("shl"), sym("v"), 16], vec![sym("shl"), sym("v"), 24]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("dp")],
                                sym("doff"),
                                vec![sym("trunc"), sym("i32"), sym("pw")]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("dp")],
                                vec![sym("+"), sym("doff"), 4],
                                vec![sym("trunc"), sym("i32"), sym("pw")]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("z1"), sym("i64"), vec![sym("*"), vec![sym("+"), sym("w2"), sym("w6")], 4433]],
                                vec![sym("tmp2"), sym("i64"), vec![sym("+"), sym("z1"), vec![sym("*"), sym("w6"), -15137]]],
                                vec![sym("tmp3"), sym("i64"), vec![sym("+"), sym("z1"), vec![sym("*"), sym("w2"), 6270]]],
                                vec![sym("tmp0"), sym("i64"), vec![sym("shl"), vec![sym("+"), sym("w0"), sym("w4")], 13]],
                                vec![sym("tmp1"), sym("i64"), vec![sym("shl"), vec![sym("-"), sym("w0"), sym("w4")], 13]],
                                vec![sym("t10"), sym("i64"), vec![sym("+"), sym("tmp0"), sym("tmp3")]],
                                vec![sym("t13"), sym("i64"), vec![sym("-"), sym("tmp0"), sym("tmp3")]],
                                vec![sym("t11"), sym("i64"), vec![sym("+"), sym("tmp1"), sym("tmp2")]],
                                vec![sym("t12"), sym("i64"), vec![sym("-"), sym("tmp1"), sym("tmp2")]],
                                vec![sym("oz1"), sym("i64"), vec![sym("+"), sym("w7"), sym("w1")]],
                                vec![sym("oz2"), sym("i64"), vec![sym("+"), sym("w5"), sym("w3")]],
                                vec![sym("oz3"), sym("i64"), vec![sym("+"), sym("w7"), sym("w3")]],
                                vec![sym("oz4"), sym("i64"), vec![sym("+"), sym("w5"), sym("w1")]],
                                vec![sym("oz5"), sym("i64"), vec![sym("*"), vec![sym("+"), sym("oz3"), sym("oz4")], 9633]],
                                vec![sym("mz1"), sym("i64"), vec![sym("*"), sym("oz1"), -7373]],
                                vec![sym("mz2"), sym("i64"), vec![sym("*"), sym("oz2"), -20995]],
                                vec![sym("mz3"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("oz3"), -16069], sym("oz5")]],
                                vec![sym("mz4"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("oz4"), -3196], sym("oz5")]],
                                vec![
                                    sym("s0"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("*"), sym("w7"), 2446], vec![sym("+"), sym("mz1"), sym("mz3")]]
                                ],
                                vec![
                                    sym("s1"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("*"), sym("w5"), 16819], vec![sym("+"), sym("mz2"), sym("mz4")]]
                                ],
                                vec![
                                    sym("s2"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("*"), sym("w3"), 25172], vec![sym("+"), sym("mz2"), sym("mz3")]]
                                ],
                                vec![
                                    sym("s3"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("*"), sym("w1"), 12299], vec![sym("+"), sym("mz1"), sym("mz4")]]
                                ],
                                vec![
                                    sym("p0"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("+"),
                                            128,
                                            vec![sym("sar"), vec![sym("+"), vec![sym("+"), sym("t10"), sym("s3")], 131072], 18]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("p1"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("+"),
                                            128,
                                            vec![sym("sar"), vec![sym("+"), vec![sym("+"), sym("t11"), sym("s2")], 131072], 18]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("p2"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("+"),
                                            128,
                                            vec![sym("sar"), vec![sym("+"), vec![sym("+"), sym("t12"), sym("s1")], 131072], 18]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("p3"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("+"),
                                            128,
                                            vec![sym("sar"), vec![sym("+"), vec![sym("+"), sym("t13"), sym("s0")], 131072], 18]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("p4"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("+"),
                                            128,
                                            vec![sym("sar"), vec![sym("+"), vec![sym("-"), sym("t13"), sym("s0")], 131072], 18]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("p5"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("+"),
                                            128,
                                            vec![sym("sar"), vec![sym("+"), vec![sym("-"), sym("t12"), sym("s1")], 131072], 18]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("p6"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("+"),
                                            128,
                                            vec![sym("sar"), vec![sym("+"), vec![sym("-"), sym("t11"), sym("s2")], 131072], 18]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("p7"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        vec![
                                            sym("+"),
                                            128,
                                            vec![sym("sar"), vec![sym("+"), vec![sym("-"), sym("t10"), sym("s3")], 131072], 18]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("pw0"),
                                    sym("i64"),
                                    vec![
                                        sym("or"),
                                        sym("p0"),
                                        vec![
                                            sym("or"),
                                            vec![sym("shl"), sym("p1"), 8],
                                            vec![sym("or"), vec![sym("shl"), sym("p2"), 16], vec![sym("shl"), sym("p3"), 24]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("pw1"),
                                    sym("i64"),
                                    vec![
                                        sym("or"),
                                        sym("p4"),
                                        vec![
                                            sym("or"),
                                            vec![sym("shl"), sym("p5"), 8],
                                            vec![sym("or"), vec![sym("shl"), sym("p6"), 16], vec![sym("shl"), sym("p7"), 24]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("dp")],
                                sym("doff"),
                                vec![sym("trunc"), sym("i32"), sym("pw0")]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("dp")],
                                vec![sym("+"), sym("doff"), 4],
                                vec![sym("trunc"), sym("i32"), sym("pw1")]
                            ]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
            ]
        ]
    ]
}

/// Checked JPEG 8x8 IDCT entrypoint: validates tags (i64-vec=136), bounds, [-2147483647,2147483647] domain, fuel.
// local
fn xa_air_rt_w1r5_idct_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_idct8x8",
        vec![
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("stride4_v"), sym("val")],
            vec![sym("coeffs"), sym("val")],
            vec![sym("coff_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("cw"), sym("i64"), vec![sym("val->i64"), sym("coeffs")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        184
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("cw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], -5], 248],
                        136
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("cw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![
                            sym("or"),
                            vec![sym("val->i64"), sym("doff_v")],
                            vec![sym("or"), vec![sym("val->i64"), sym("stride4_v")], vec![sym("val->i64"), sym("coff_v")]]
                        ],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                    vec![sym("stride4"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("stride4_v")], 3]],
                    vec![sym("coff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("coff_v")], 3]],
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("clen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u>"), sym("doff"), sym("dlen")],
                        vec![sym("<"), vec![sym("-"), sym("dlen"), sym("doff")], 2],
                        vec![sym("<"), sym("stride4"), 2],
                        vec![
                            sym("u>"),
                            sym("stride4"),
                            vec![sym("udiv"), vec![sym("-"), vec![sym("-"), sym("dlen"), sym("doff")], 2], 7]
                        ],
                        vec![sym("u>"), sym("coff"), sym("clen")],
                        vec![sym("<"), vec![sym("-"), sym("clen"), sym("coff")], 64]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![sym("if"), vec![sym("=="), sym("sb"), 2], vec![sym("call-void"), "rt_w1d_sb_charge", 8]],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("in_p"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("affine"), 0],
                                    vec![sym("!="), sym("sb"), 2],
                                    vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("out"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                vec![sym("call"), "rt_w1f_clone_i32v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        vec![
                            sym("dp"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("val->i64"), sym("out")], 11],
                                vec![sym("shl"), sym("doff"), 2]
                            ]
                        ],
                        vec![
                            sym("cp"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("val->i64"), sym("coeffs")], 11],
                                vec![sym("shl"), sym("coff"), 3]
                            ]
                        ],
                        vec![sym("done"), sym("i64"), 0]
                    ],
                    vec![
                        sym("impl"),
                        vec![
                            sym("wasm32"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 1], 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("hd"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_r5_idct8x8_hw", sym("dp"), sym("stride4"), sym("cp"), 1]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                ]
                            ]
                        ],
                        vec![sym("windows"), vec![sym("progn")]],
                        vec![
                            sym("aarch64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("hd"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_r5_idct8x8_hw", sym("dp"), sym("stride4"), sym("cp"), 1]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("portable"),
                            vec![
                                sym("let"),
                                vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("hm"),
                                                sym("i64"),
                                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0], 2, 1]
                                            ],
                                            vec![
                                                sym("hd"),
                                                sym("i64"),
                                                vec![sym("call"), "rt_r5_idct8x8_hw", sym("dp"), sym("stride4"), sym("cp"), sym("hm")]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("done"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("k"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("k"), 64],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("cv"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], vec![sym("shl"), sym("k"), 3]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<"), sym("cv"), -2147483647], vec![sym(">"), sym("cv"), 2147483647]],
                                        vec![sym("tailcall"), "rt_prim_oob_val"]
                                    ]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                            ],
                            vec![sym("call-void"), "rt_w1r5_idct8x8_sw", sym("dp"), sym("stride4"), sym("cp")]
                        ]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// Helper: quantize one Pass-2 FDCT value v with raw quantizer q in 1..255 using exact 24-bit reciprocal table.
// local
fn xa_air_rt_w1r5_quant1_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_quant1",
        vec![vec![sym("v"), sym("i64")], vec![sym("q"), sym("i64")], vec![sym("rtab"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("h"), sym("i64"), vec![sym("shl"), sym("q"), 2]],
                vec![
                    sym("rec"),
                    sym("i64"),
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("rtab")], vec![sym("shl"), sym("q"), 2]]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("v"), 0],
                vec![
                    sym("ret"),
                    vec![
                        sym("shr"),
                        vec![sym("*"), vec![sym("shr"), vec![sym("+"), sym("v"), sym("h")], 3], sym("rec")],
                        24
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("-"),
                        0,
                        vec![
                            sym("shr"),
                            vec![
                                sym("*"),
                                vec![sym("shr"), vec![sym("+"), vec![sym("-"), 0, sym("v")], sym("h")], 3],
                                sym("rec")
                            ],
                            24
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Helper: map natural index (0..63) to JPEG zigzag index (0..63).
// local
fn xa_air_rt_w1r5_nat_to_zz_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_nat_to_zz",
        vec![vec![sym("nat"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("r"), sym("i64"), vec![sym("shr"), sym("nat"), 3]],
                vec![sym("c"), sym("i64"), vec![sym("and"), sym("nat"), 7]],
                vec![
                    sym("s"),
                    sym("i64"),
                    vec![sym("+"), vec![sym("shr"), sym("nat"), 3], vec![sym("and"), sym("nat"), 7]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("<="), sym("s"), 7],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tri"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("*"), sym("s"), vec![sym("+"), sym("s"), 1]], 1]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("s"), 1], 0],
                            vec![sym("+"), sym("tri"), sym("c")],
                            vec![sym("+"), sym("tri"), sym("r")]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("s2"), sym("i64"), vec![sym("-"), 14, sym("s")]],
                        vec![
                            sym("tri"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                64,
                                vec![sym("shr"), vec![sym("*"), vec![sym("+"), sym("s2"), 1], vec![sym("+"), sym("s2"), 2]], 1]
                            ]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("s"), 1], 0],
                            vec![sym("+"), sym("tri"), vec![sym("-"), sym("c"), vec![sym("-"), sym("s"), 7]]],
                            vec![sym("+"), sym("tri"), vec![sym("-"), sym("r"), vec![sym("-"), sym("s"), 7]]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Portable exact scalar JPEG 8x8 FDCT + quantization + zigzag store using private stack scratch.
// local
fn xa_air_rt_w1r5_fdct_sw_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_fdct8x8_sw",
        vec![
            vec![sym("wsp"), sym("i64")],
            vec![sym("coff"), sym("i64")],
            vec![sym("sp"), sym("i64")],
            vec![sym("stride"), sym("i64")],
            vec![sym("qp"), sym("i64")]
        ],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("scr"), sym("ptr"), vec![sym("alloca"), 512]],
                vec![sym("r"), sym("i64"), 0],
                vec![sym("c"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("r"), 8],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("rp"), sym("i64"), vec![sym("+"), sym("sp"), vec![sym("*"), sym("r"), sym("stride")]]],
                        vec![
                            sym("d0"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], 0]],
                                128
                            ]
                        ],
                        vec![
                            sym("d1"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], 1]],
                                128
                            ]
                        ],
                        vec![
                            sym("d2"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], 2]],
                                128
                            ]
                        ],
                        vec![
                            sym("d3"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], 3]],
                                128
                            ]
                        ],
                        vec![
                            sym("d4"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], 4]],
                                128
                            ]
                        ],
                        vec![
                            sym("d5"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], 5]],
                                128
                            ]
                        ],
                        vec![
                            sym("d6"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], 6]],
                                128
                            ]
                        ],
                        vec![
                            sym("d7"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("rp")], 7]],
                                128
                            ]
                        ],
                        vec![sym("t0"), sym("i64"), vec![sym("+"), sym("d0"), sym("d7")]],
                        vec![sym("t7"), sym("i64"), vec![sym("-"), sym("d0"), sym("d7")]],
                        vec![sym("t1"), sym("i64"), vec![sym("+"), sym("d1"), sym("d6")]],
                        vec![sym("t6"), sym("i64"), vec![sym("-"), sym("d1"), sym("d6")]],
                        vec![sym("t2"), sym("i64"), vec![sym("+"), sym("d2"), sym("d5")]],
                        vec![sym("t5"), sym("i64"), vec![sym("-"), sym("d2"), sym("d5")]],
                        vec![sym("t3"), sym("i64"), vec![sym("+"), sym("d3"), sym("d4")]],
                        vec![sym("t4"), sym("i64"), vec![sym("-"), sym("d3"), sym("d4")]],
                        vec![sym("t10"), sym("i64"), vec![sym("+"), sym("t0"), sym("t3")]],
                        vec![sym("t13"), sym("i64"), vec![sym("-"), sym("t0"), sym("t3")]],
                        vec![sym("t11"), sym("i64"), vec![sym("+"), sym("t1"), sym("t2")]],
                        vec![sym("t12"), sym("i64"), vec![sym("-"), sym("t1"), sym("t2")]],
                        vec![sym("ez1"), sym("i64"), vec![sym("*"), vec![sym("+"), sym("t12"), sym("t13")], 4433]],
                        vec![sym("oz1"), sym("i64"), vec![sym("+"), sym("t4"), sym("t7")]],
                        vec![sym("oz2"), sym("i64"), vec![sym("+"), sym("t5"), sym("t6")]],
                        vec![sym("oz3"), sym("i64"), vec![sym("+"), sym("t4"), sym("t6")]],
                        vec![sym("oz4"), sym("i64"), vec![sym("+"), sym("t5"), sym("t7")]],
                        vec![sym("oz5"), sym("i64"), vec![sym("*"), vec![sym("+"), sym("oz3"), sym("oz4")], 9633]],
                        vec![sym("mz1"), sym("i64"), vec![sym("*"), sym("oz1"), -7373]],
                        vec![sym("mz2"), sym("i64"), vec![sym("*"), sym("oz2"), -20995]],
                        vec![sym("mz3"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("oz3"), -16069], sym("oz5")]],
                        vec![sym("mz4"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("oz4"), -3196], sym("oz5")]],
                        vec![sym("rb"), sym("i64"), vec![sym("shl"), sym("r"), 6]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        sym("rb"),
                        vec![sym("shl"), vec![sym("+"), sym("t10"), sym("t11")], 2]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        vec![sym("+"), sym("rb"), 32],
                        vec![sym("shl"), vec![sym("-"), sym("t10"), sym("t11")], 2]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        vec![sym("+"), sym("rb"), 16],
                        vec![
                            sym("sar"),
                            vec![sym("+"), vec![sym("+"), sym("ez1"), vec![sym("*"), sym("t13"), 6270]], 1024],
                            11
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        vec![sym("+"), sym("rb"), 48],
                        vec![
                            sym("sar"),
                            vec![sym("+"), vec![sym("+"), sym("ez1"), vec![sym("*"), sym("t12"), -15137]], 1024],
                            11
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        vec![sym("+"), sym("rb"), 56],
                        vec![
                            sym("sar"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("*"), sym("t4"), 2446], vec![sym("+"), sym("mz1"), sym("mz3")]],
                                1024
                            ],
                            11
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        vec![sym("+"), sym("rb"), 40],
                        vec![
                            sym("sar"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("*"), sym("t5"), 16819], vec![sym("+"), sym("mz2"), sym("mz4")]],
                                1024
                            ],
                            11
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        vec![sym("+"), sym("rb"), 24],
                        vec![
                            sym("sar"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("*"), sym("t6"), 25172], vec![sym("+"), sym("mz2"), sym("mz3")]],
                                1024
                            ],
                            11
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        vec![sym("+"), sym("rb"), 8],
                        vec![
                            sym("sar"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("*"), sym("t7"), 12299], vec![sym("+"), sym("mz1"), sym("mz4")]],
                                1024
                            ],
                            11
                        ]
                    ]
                ],
                vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("lnz"), sym("i64"), 0],
                    vec![sym("outp"), sym("i64"), vec![sym("+"), sym("wsp"), vec![sym("shl"), sym("coff"), 3]]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("c"), 8],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cb"), sym("i64"), vec![sym("shl"), sym("c"), 3]],
                            vec![sym("d0"), sym("i64"), vec![sym("load"), sym("i64"), sym("scr"), sym("cb")]],
                            vec![
                                sym("d1"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 64]]
                            ],
                            vec![
                                sym("d2"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 128]]
                            ],
                            vec![
                                sym("d3"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 192]]
                            ],
                            vec![
                                sym("d4"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 256]]
                            ],
                            vec![
                                sym("d5"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 320]]
                            ],
                            vec![
                                sym("d6"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 384]]
                            ],
                            vec![
                                sym("d7"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 448]]
                            ],
                            vec![sym("t0"), sym("i64"), vec![sym("+"), sym("d0"), sym("d7")]],
                            vec![sym("t7"), sym("i64"), vec![sym("-"), sym("d0"), sym("d7")]],
                            vec![sym("t1"), sym("i64"), vec![sym("+"), sym("d1"), sym("d6")]],
                            vec![sym("t6"), sym("i64"), vec![sym("-"), sym("d1"), sym("d6")]],
                            vec![sym("t2"), sym("i64"), vec![sym("+"), sym("d2"), sym("d5")]],
                            vec![sym("t5"), sym("i64"), vec![sym("-"), sym("d2"), sym("d5")]],
                            vec![sym("t3"), sym("i64"), vec![sym("+"), sym("d3"), sym("d4")]],
                            vec![sym("t4"), sym("i64"), vec![sym("-"), sym("d3"), sym("d4")]],
                            vec![sym("t10"), sym("i64"), vec![sym("+"), sym("t0"), sym("t3")]],
                            vec![sym("t13"), sym("i64"), vec![sym("-"), sym("t0"), sym("t3")]],
                            vec![sym("t11"), sym("i64"), vec![sym("+"), sym("t1"), sym("t2")]],
                            vec![sym("t12"), sym("i64"), vec![sym("-"), sym("t1"), sym("t2")]],
                            vec![sym("ez1"), sym("i64"), vec![sym("*"), vec![sym("+"), sym("t12"), sym("t13")], 4433]],
                            vec![sym("oz1"), sym("i64"), vec![sym("+"), sym("t4"), sym("t7")]],
                            vec![sym("oz2"), sym("i64"), vec![sym("+"), sym("t5"), sym("t6")]],
                            vec![sym("oz3"), sym("i64"), vec![sym("+"), sym("t4"), sym("t6")]],
                            vec![sym("oz4"), sym("i64"), vec![sym("+"), sym("t5"), sym("t7")]],
                            vec![sym("oz5"), sym("i64"), vec![sym("*"), vec![sym("+"), sym("oz3"), sym("oz4")], 9633]],
                            vec![sym("mz1"), sym("i64"), vec![sym("*"), sym("oz1"), -7373]],
                            vec![sym("mz2"), sym("i64"), vec![sym("*"), sym("oz2"), -20995]],
                            vec![sym("mz3"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("oz3"), -16069], sym("oz5")]],
                            vec![sym("mz4"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("oz4"), -3196], sym("oz5")]],
                            vec![
                                sym("y0"),
                                sym("i64"),
                                vec![sym("sar"), vec![sym("+"), vec![sym("+"), sym("t10"), sym("t11")], 2], 2]
                            ],
                            vec![
                                sym("y4"),
                                sym("i64"),
                                vec![sym("sar"), vec![sym("+"), vec![sym("-"), sym("t10"), sym("t11")], 2], 2]
                            ],
                            vec![
                                sym("y2"),
                                sym("i64"),
                                vec![
                                    sym("sar"),
                                    vec![sym("+"), vec![sym("+"), sym("ez1"), vec![sym("*"), sym("t13"), 6270]], 16384],
                                    15
                                ]
                            ],
                            vec![
                                sym("y6"),
                                sym("i64"),
                                vec![
                                    sym("sar"),
                                    vec![sym("+"), vec![sym("+"), sym("ez1"), vec![sym("*"), sym("t12"), -15137]], 16384],
                                    15
                                ]
                            ],
                            vec![
                                sym("y7"),
                                sym("i64"),
                                vec![
                                    sym("sar"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("*"), sym("t4"), 2446], vec![sym("+"), sym("mz1"), sym("mz3")]],
                                        16384
                                    ],
                                    15
                                ]
                            ],
                            vec![
                                sym("y5"),
                                sym("i64"),
                                vec![
                                    sym("sar"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("*"), sym("t5"), 16819], vec![sym("+"), sym("mz2"), sym("mz4")]],
                                        16384
                                    ],
                                    15
                                ]
                            ],
                            vec![
                                sym("y3"),
                                sym("i64"),
                                vec![
                                    sym("sar"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("*"), sym("t6"), 25172], vec![sym("+"), sym("mz2"), sym("mz3")]],
                                        16384
                                    ],
                                    15
                                ]
                            ],
                            vec![
                                sym("y1"),
                                sym("i64"),
                                vec![
                                    sym("sar"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("*"), sym("t7"), 12299], vec![sym("+"), sym("mz1"), sym("mz4")]],
                                        16384
                                    ],
                                    15
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("scr"), sym("cb"), sym("y0")],
                        vec![sym("store"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 64], sym("y1")],
                        vec![sym("store"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 128], sym("y2")],
                        vec![sym("store"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 192], sym("y3")],
                        vec![sym("store"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 256], sym("y4")],
                        vec![sym("store"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 320], sym("y5")],
                        vec![sym("store"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 384], sym("y6")],
                        vec![sym("store"), sym("i64"), sym("scr"), vec![sym("+"), sym("cb"), 448], sym("y7")]
                    ],
                    vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("nat"), sym("i64"), 0],
                        vec![sym("rtab"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w1r5_qrecip"]]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("nat"), 64],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("v"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), sym("scr"), vec![sym("shl"), sym("nat"), 3]]
                                ],
                                vec![
                                    sym("q"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("qp")], vec![sym("shl"), sym("nat"), 3]]
                                ],
                                vec![sym("qv"), sym("i64"), vec![sym("call"), "rt_w1r5_quant1", sym("v"), sym("q"), sym("rtab")]],
                                vec![sym("zz"), sym("i64"), vec![sym("call"), "rt_w1r5_nat_to_zz", sym("nat")]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("outp")],
                                vec![sym("shl"), sym("zz"), 3],
                                sym("qv")
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("qv"), 0], vec![sym(">"), sym("zz"), sym("lnz")]],
                                vec![sym("set!"), sym("lnz"), sym("zz")]
                            ]
                        ],
                        vec![sym("set!"), sym("nat"), vec![sym("+"), sym("nat"), 1]]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wsp")], 0, sym("lnz")]
            ]
        ]
    ]
}

/// Portable scalar range validation for 64-entry JPEG quantization table (1 <= q[0..63] <= 255).
// local
fn xa_air_rt_w1r5_fdct_chkq_sw_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_fdct_chkq_sw",
        vec![vec![sym("qp0"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("k"), sym("i64"), 0], vec![sym("qacc"), sym("i64"), 0]],
            vec![
                sym("while"),
                vec![sym("<"), sym("k"), 512],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("q0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("qp0")], sym("k")]
                        ],
                        vec![
                            sym("q1"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("qp0")], vec![sym("+"), sym("k"), 8]]
                        ],
                        vec![
                            sym("q2"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("qp0")], vec![sym("+"), sym("k"), 16]]
                        ],
                        vec![
                            sym("q3"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("qp0")], vec![sym("+"), sym("k"), 24]]
                        ],
                        vec![
                            sym("m0"),
                            sym("i64"),
                            vec![sym("or"), vec![sym("-"), sym("q0"), 1], vec![sym("-"), 255, sym("q0")]]
                        ],
                        vec![
                            sym("m1"),
                            sym("i64"),
                            vec![sym("or"), vec![sym("-"), sym("q1"), 1], vec![sym("-"), 255, sym("q1")]]
                        ],
                        vec![
                            sym("m2"),
                            sym("i64"),
                            vec![sym("or"), vec![sym("-"), sym("q2"), 1], vec![sym("-"), 255, sym("q2")]]
                        ],
                        vec![
                            sym("m3"),
                            sym("i64"),
                            vec![sym("or"), vec![sym("-"), sym("q3"), 1], vec![sym("-"), 255, sym("q3")]]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("qacc"),
                        vec![
                            sym("or"),
                            sym("qacc"),
                            vec![sym("or"), vec![sym("or"), sym("m0"), sym("m1")], vec![sym("or"), sym("m2"), sym("m3")]]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 32]]
            ],
            vec![sym("ret"), vec![sym("if"), vec![sym("<"), sym("qacc"), 0], -1, 0]]
        ]
    ]
}

/// Checked JPEG 8x8 FDCT entrypoint: validates tags (i64-vec=136), bounds, q in 1..255, aliasing, fuel.
// local
fn xa_air_rt_w1r5_fdct_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_fdct8x8",
        vec![
            vec![sym("ws"), sym("val")],
            vec![sym("coff_v"), sym("val")],
            vec![sym("src"), sym("val")],
            vec![sym("soff_v"), sym("val")],
            vec![sym("stride_v"), sym("val")],
            vec![sym("quant"), sym("val")],
            vec![sym("qoff_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("ww"), sym("i64"), vec![sym("val->i64"), sym("ws")]],
                vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("src")]],
                vec![sym("qw"), sym("i64"), vec![sym("val->i64"), sym("quant")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("ww"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ww")], -5], 248],
                        136
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("ww")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("sw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("qw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("qw")], -5], 248],
                        136
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("qw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![
                            sym("or"),
                            vec![sym("val->i64"), sym("coff_v")],
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("soff_v")],
                                vec![sym("or"), vec![sym("val->i64"), sym("stride_v")], vec![sym("val->i64"), sym("qoff_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("coff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("coff_v")], 3]],
                    vec![sym("soff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("soff_v")], 3]],
                    vec![sym("stride"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("stride_v")], 3]],
                    vec![sym("qoff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("qoff_v")], 3]],
                    vec![sym("wlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ww")], 3]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sw")], 3]],
                    vec![sym("qlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("qw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("wlen"), 1],
                        vec![sym("<"), sym("coff"), 1],
                        vec![sym("u>"), sym("coff"), sym("wlen")],
                        vec![sym("<"), vec![sym("-"), sym("wlen"), sym("coff")], 64],
                        vec![sym("u>"), sym("soff"), sym("slen")],
                        vec![sym("<"), vec![sym("-"), sym("slen"), sym("soff")], 8],
                        vec![sym("<"), sym("stride"), 8],
                        vec![
                            sym("u>"),
                            sym("stride"),
                            vec![sym("udiv"), vec![sym("-"), vec![sym("-"), sym("slen"), sym("soff")], 8], 7]
                        ],
                        vec![sym("u>"), sym("qoff"), sym("qlen")],
                        vec![sym("<"), vec![sym("-"), sym("qlen"), sym("qoff")], 64]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![sym("if"), vec![sym("=="), sym("sb"), 2], vec![sym("call-void"), "rt_w1d_sb_charge", 8]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("fl0"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]],
                        vec![sym("avx_q"), sym("i64"), 0]
                    ],
                    vec![
                        sym("impl"),
                        vec![sym("wasm32"), vec![sym("progn")]],
                        vec![sym("windows"), vec![sym("progn")]],
                        vec![sym("aarch64"), vec![sym("progn")]],
                        vec![
                            sym("portable"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), vec![sym("and"), sym("fl0"), 4], 0],
                                    vec![sym(">="), sym("coff"), 0],
                                    vec![sym("<"), sym("coff"), 4294967296]
                                ],
                                vec![sym("set!"), sym("avx_q"), 1]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("avx_q"), 0],
                            vec![
                                sym("<"),
                                vec![
                                    sym("call"),
                                    "rt_w1r5_fdct_chkq_sw",
                                    vec![sym("+"), vec![sym("+"), sym("qw"), 11], vec![sym("shl"), sym("qoff"), 3]]
                                ],
                                0
                            ]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("q_ov"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("ww"), sym("qw")],
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("qoff"), 0],
                                            vec![
                                                sym("and"),
                                                vec![sym("u<"), sym("qoff"), sym("coff")],
                                                vec![sym("u<"), vec![sym("-"), sym("coff"), sym("qoff")], 64]
                                            ],
                                            vec![
                                                sym("and"),
                                                vec![sym("u<="), sym("coff"), sym("qoff")],
                                                vec![sym("u<"), vec![sym("-"), sym("qoff"), sym("coff")], 64]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("in_p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("affine"), 0],
                                        vec![sym("!="), sym("sb"), 2],
                                        vec![sym("=="), sym("q_ov"), 0],
                                        vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("ww"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("out"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("in_p"), 0],
                                    sym("ws"),
                                    vec![sym("call"), "rt_w1f_clone_i64v", sym("ws"), sym("wlen"), sym("sb")]
                                ]
                            ],
                            vec![sym("wsp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]],
                            vec![
                                sym("sp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("src")], 11], sym("soff")]
                            ],
                            vec![
                                sym("qp"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("val->i64"), sym("quant")], 11],
                                    vec![sym("shl"), sym("qoff"), 3]
                                ]
                            ],
                            vec![sym("rtab"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w1r5_qrecip"]]],
                            vec![sym("done"), sym("i64"), 0]
                        ],
                        vec![
                            sym("impl"),
                            vec![
                                sym("wasm32"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("fl0"), 1], 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("hd"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_r5_fdct8x8_hw",
                                                    sym("wsp"),
                                                    sym("coff"),
                                                    sym("sp"),
                                                    sym("stride"),
                                                    sym("qp"),
                                                    sym("rtab")
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ],
                            vec![sym("windows"), vec![sym("progn")]],
                            vec![
                                sym("aarch64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("fl0"), 4], 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("hd"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_r5_fdct8x8_hw",
                                                    sym("wsp"),
                                                    sym("coff"),
                                                    sym("sp"),
                                                    sym("stride"),
                                                    sym("qp"),
                                                    sym("rtab")
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), vec![sym("and"), sym("fl0"), 12], 0],
                                        vec![sym(">="), sym("coff"), 0],
                                        vec![sym("<"), sym("coff"), 4294967296]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("coff_m"),
                                                sym("i64"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("and"), sym("fl0"), 4], 0],
                                                    vec![sym("or"), sym("coff"), 4294967296],
                                                    sym("coff")
                                                ]
                                            ],
                                            vec![
                                                sym("hd"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_r5_fdct8x8_hw",
                                                    sym("wsp"),
                                                    sym("coff_m"),
                                                    sym("sp"),
                                                    sym("stride"),
                                                    sym("qp"),
                                                    sym("rtab")
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("<"), sym("hd"), 0], vec![sym("tailcall"), "rt_prim_oob_val"]],
                                        vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("done"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("avx_q"), 0],
                                        vec![sym("<"), vec![sym("call"), "rt_w1r5_fdct_chkq_sw", sym("qp")], 0]
                                    ],
                                    vec![sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1r5_fdct8x8_sw",
                                    sym("wsp"),
                                    sym("coff"),
                                    sym("sp"),
                                    sym("stride"),
                                    sym("qp")
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Helper: clamp signed i64 to [-128, 127].
// local
fn xa_air_rt_w1r5_clamp_s8_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_clamp_s8",
        vec![vec![sym("v"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("if"), vec![sym("<"), sym("v"), -128], vec![sym("ret"), -128]],
        vec![sym("if"), vec![sym(">"), sym("v"), 127], vec![sym("ret"), 127]],
        vec![sym("ret"), sym("v")]
    ]
}

/// Helper: absolute difference |a - b|.
// local
fn xa_air_rt_w1r5_adiff_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_adiff",
        vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("ret"),
            vec![
                sym("if"),
                vec![sym(">="), sym("a"), sym("b")],
                vec![sym("-"), sym("a"), sym("b")],
                vec![sym("-"), sym("b"), sym("a")]
            ]
        ]
    ]
}

/// Helper: filter one 8-tap VP8 normal edge line at base `p` with tap step `step` (writes ONLY modified taps).
// local
fn xa_air_rt_w1r5_vp8_lpf_line_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8_lpf_line",
        vec![
            vec![sym("is_mb"), sym("i64")],
            vec![sym("p"), sym("i64")],
            vec![sym("step"), sym("i64")],
            vec![sym("thresh2"), sym("i64")],
            vec![sym("lim"), sym("i64")],
            vec![sym("hev"), sym("i64")]
        ],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("s2"), sym("i64"), vec![sym("+"), sym("step"), sym("step")]],
                vec![sym("s3"), sym("i64"), vec![sym("+"), sym("s2"), sym("step")]],
                vec![sym("s4"), sym("i64"), vec![sym("+"), sym("s2"), sym("s2")]],
                vec![
                    sym("p0"),
                    sym("i64"),
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("-"), sym("p"), sym("step")]], 0]
                    ]
                ],
                vec![
                    sym("q0"),
                    sym("i64"),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], 0]]
                ],
                vec![
                    sym("p1"),
                    sym("i64"),
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("-"), sym("p"), sym("s2")]], 0]
                    ]
                ],
                vec![
                    sym("q1"),
                    sym("i64"),
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("step")]], 0]
                    ]
                ],
                vec![
                    sym("p2"),
                    sym("i64"),
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("-"), sym("p"), sym("s3")]], 0]
                    ]
                ],
                vec![
                    sym("q2"),
                    sym("i64"),
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("s2")]], 0]
                    ]
                ],
                vec![
                    sym("p3"),
                    sym("i64"),
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("-"), sym("p"), sym("s4")]], 0]
                    ]
                ],
                vec![
                    sym("q3"),
                    sym("i64"),
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("s3")]], 0]
                    ]
                ],
                vec![sym("dq0"), sym("i64"), vec![sym("-"), sym("q0"), sym("p0")]],
                vec![sym("dp1"), sym("i64"), vec![sym("-"), sym("p1"), sym("q1")]],
                vec![sym("adq0"), sym("i64"), vec![sym("call"), "rt_w1r5_adiff", sym("q0"), sym("p0")]],
                vec![sym("adp1"), sym("i64"), vec![sym("call"), "rt_w1r5_adiff", sym("p1"), sym("q1")]]
            ],
            vec![
                sym("if"),
                vec![sym(">"), vec![sym("+"), vec![sym("shl"), sym("adq0"), 2], sym("adp1")], sym("thresh2")],
                vec![sym("ret")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym(">"), vec![sym("call"), "rt_w1r5_adiff", sym("p1"), sym("p0")], sym("lim")],
                    vec![sym(">"), vec![sym("call"), "rt_w1r5_adiff", sym("q1"), sym("q0")], sym("lim")],
                    vec![sym(">"), vec![sym("call"), "rt_w1r5_adiff", sym("p2"), sym("p1")], sym("lim")],
                    vec![sym(">"), vec![sym("call"), "rt_w1r5_adiff", sym("q2"), sym("q1")], sym("lim")],
                    vec![sym(">"), vec![sym("call"), "rt_w1r5_adiff", sym("p3"), sym("p2")], sym("lim")],
                    vec![sym(">"), vec![sym("call"), "rt_w1r5_adiff", sym("q3"), sym("q2")], sym("lim")]
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("is_hev"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym(">"), vec![sym("call"), "rt_w1r5_adiff", sym("p1"), sym("p0")], sym("hev")],
                                vec![sym(">"), vec![sym("call"), "rt_w1r5_adiff", sym("q1"), sym("q0")], sym("hev")]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("is_hev"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("a"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1r5_clamp_s8",
                                    vec![sym("+"), vec![sym("*"), 3, sym("dq0")], vec![sym("call"), "rt_w1r5_clamp_s8", sym("dp1")]]
                                ]
                            ],
                            vec![
                                sym("a1"),
                                sym("i64"),
                                vec![sym("sar"), vec![sym("call"), "rt_w1r5_clamp_s8", vec![sym("+"), sym("a"), 4]], 3]
                            ],
                            vec![
                                sym("a2"),
                                sym("i64"),
                                vec![sym("sar"), vec![sym("call"), "rt_w1r5_clamp_s8", vec![sym("+"), sym("a"), 3]], 3]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), vec![sym("-"), sym("p"), sym("step")]],
                            0,
                            vec![
                                sym("trunc"),
                                sym("i8"),
                                vec![sym("call"), "rt_w1r5_clamp255", vec![sym("+"), sym("p0"), sym("a2")]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("p")],
                            0,
                            vec![
                                sym("trunc"),
                                sym("i8"),
                                vec![sym("call"), "rt_w1r5_clamp255", vec![sym("-"), sym("q0"), sym("a1")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("is_mb"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("a"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1r5_clamp_s8",
                                        vec![sym("+"), vec![sym("*"), 3, sym("dq0")], vec![sym("call"), "rt_w1r5_clamp_s8", sym("dp1")]]
                                    ]
                                ],
                                vec![sym("a1"), sym("i64"), vec![sym("sar"), vec![sym("+"), vec![sym("*"), 27, sym("a")], 63], 7]],
                                vec![sym("a2"), sym("i64"), vec![sym("sar"), vec![sym("+"), vec![sym("*"), 18, sym("a")], 63], 7]],
                                vec![sym("a3"), sym("i64"), vec![sym("sar"), vec![sym("+"), vec![sym("*"), 9, sym("a")], 63], 7]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("-"), sym("p"), sym("s3")]],
                                0,
                                vec![
                                    sym("trunc"),
                                    sym("i8"),
                                    vec![sym("call"), "rt_w1r5_clamp255", vec![sym("+"), sym("p2"), sym("a3")]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("-"), sym("p"), sym("s2")]],
                                0,
                                vec![
                                    sym("trunc"),
                                    sym("i8"),
                                    vec![sym("call"), "rt_w1r5_clamp255", vec![sym("+"), sym("p1"), sym("a2")]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("-"), sym("p"), sym("step")]],
                                0,
                                vec![
                                    sym("trunc"),
                                    sym("i8"),
                                    vec![sym("call"), "rt_w1r5_clamp255", vec![sym("+"), sym("p0"), sym("a1")]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("p")],
                                0,
                                vec![
                                    sym("trunc"),
                                    sym("i8"),
                                    vec![sym("call"), "rt_w1r5_clamp255", vec![sym("-"), sym("q0"), sym("a1")]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("step")]],
                                0,
                                vec![
                                    sym("trunc"),
                                    sym("i8"),
                                    vec![sym("call"), "rt_w1r5_clamp255", vec![sym("-"), sym("q1"), sym("a2")]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("s2")]],
                                0,
                                vec![
                                    sym("trunc"),
                                    sym("i8"),
                                    vec![sym("call"), "rt_w1r5_clamp255", vec![sym("-"), sym("q2"), sym("a3")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("fw"), sym("i64"), vec![sym("call"), "rt_w1r5_clamp_s8", vec![sym("*"), 3, sym("dq0")]]],
                                vec![
                                    sym("a1"),
                                    sym("i64"),
                                    vec![sym("sar"), vec![sym("call"), "rt_w1r5_clamp_s8", vec![sym("+"), sym("fw"), 4]], 3]
                                ],
                                vec![
                                    sym("a2"),
                                    sym("i64"),
                                    vec![sym("sar"), vec![sym("call"), "rt_w1r5_clamp_s8", vec![sym("+"), sym("fw"), 3]], 3]
                                ],
                                vec![sym("a3"), sym("i64"), vec![sym("sar"), vec![sym("+"), sym("a1"), 1], 1]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("-"), sym("p"), sym("s2")]],
                                0,
                                vec![
                                    sym("trunc"),
                                    sym("i8"),
                                    vec![sym("call"), "rt_w1r5_clamp255", vec![sym("+"), sym("p1"), sym("a3")]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("-"), sym("p"), sym("step")]],
                                0,
                                vec![
                                    sym("trunc"),
                                    sym("i8"),
                                    vec![sym("call"), "rt_w1r5_clamp255", vec![sym("+"), sym("p0"), sym("a2")]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("p")],
                                0,
                                vec![
                                    sym("trunc"),
                                    sym("i8"),
                                    vec![sym("call"), "rt_w1r5_clamp255", vec![sym("-"), sym("q0"), sym("a1")]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("step")]],
                                0,
                                vec![
                                    sym("trunc"),
                                    sym("i8"),
                                    vec![sym("call"), "rt_w1r5_clamp255", vec![sym("-"), sym("q1"), sym("a3")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Portable exact scalar VP8 normal loop filter across `count` (8 or 16) lines.
// local
fn xa_air_rt_w1r5_vp8_lpf_sw_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8_lpf_sw",
        vec![
            vec![sym("mode"), sym("i64")],
            vec![sym("dp"), sym("i64")],
            vec![sym("stride"), sym("i64")],
            vec![sym("cnt"), sym("i64")],
            vec![sym("blh"), sym("i64")]
        ],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("is_mb"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("mode"), 2], 1, 0]],
                vec![sym("is_v"), sym("i64"), vec![sym("and"), sym("mode"), 1]],
                vec![
                    sym("tap_step"),
                    sym("i64"),
                    vec![sym("if"), vec![sym("!="), sym("is_v"), 0], 1, sym("stride")]
                ],
                vec![
                    sym("line_step"),
                    sym("i64"),
                    vec![sym("if"), vec![sym("!="), sym("is_v"), 0], sym("stride"), 1]
                ],
                vec![sym("blim"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("blh"), 16], 255]],
                vec![sym("thresh2"), sym("i64"), vec![sym("+"), vec![sym("shl"), sym("blim"), 1], 1]],
                vec![sym("lim"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("blh"), 8], 255]],
                vec![sym("hev"), sym("i64"), vec![sym("and"), sym("blh"), 255]],
                vec![sym("i"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("cnt")],
                vec![
                    sym("call-void"),
                    "rt_w1r5_vp8_lpf_line",
                    sym("is_mb"),
                    vec![sym("+"), sym("dp"), vec![sym("*"), sym("i"), sym("line_step")]],
                    sym("tap_step"),
                    sym("thresh2"),
                    sym("lim"),
                    sym("hev")
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ]
        ]
    ]
}

/// Checked VP8 normal loop filter entrypoint: validates tags, H/V row-local column bounds, fuel, and dispatches HW.
// local
fn xa_air_rt_w1r5_vp8_lpf_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_vp8_lpf",
        vec![
            vec![sym("mode_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("stride_v"), sym("val")],
            vec![sym("cnt_v"), sym("val")],
            vec![sym("blh_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]]],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("mode_v")], 7], 0],
                vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![
                            sym("or"),
                            vec![sym("val->i64"), sym("doff_v")],
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("stride_v")],
                                vec![sym("or"), vec![sym("val->i64"), sym("cnt_v")], vec![sym("val->i64"), sym("blh_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("mode"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("mode_v")], 3]],
                    vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                    vec![sym("stride"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("stride_v")], 3]],
                    vec![sym("cnt"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3]],
                    vec![sym("blh"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("blh_v")], 3]],
                    vec![sym("blim"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("blh"), 16], 255]],
                    vec![sym("lim"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("blh"), 8], 255]],
                    vec![sym("hev"), sym("i64"), vec![sym("and"), sym("blh"), 255]],
                    vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u>"), sym("mode"), 3],
                        vec![sym("and"), vec![sym("!="), sym("cnt"), 8], vec![sym("!="), sym("cnt"), 16]],
                        vec![sym("u>"), sym("blim"), 193],
                        vec![sym("u>"), sym("lim"), 63],
                        vec![sym("u>"), sym("hev"), 2],
                        vec![
                            sym("!="),
                            sym("blh"),
                            vec![
                                sym("or"),
                                vec![sym("shl"), sym("blim"), 16],
                                vec![sym("or"), vec![sym("shl"), sym("lim"), 8], sym("hev")]
                            ]
                        ],
                        vec![sym("u>"), sym("doff"), sym("dlen")]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("mode"), 1], 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("stride"), sym("cnt")],
                            vec![sym("u>"), sym("stride"), vec![sym("shr"), sym("dlen"), 2]],
                            vec![sym("u<"), sym("doff"), vec![sym("shl"), sym("stride"), 2]],
                            vec![sym("<"), vec![sym("-"), sym("dlen"), sym("doff")], sym("cnt")],
                            vec![
                                sym("u>"),
                                vec![sym("*"), 3, sym("stride")],
                                vec![sym("-"), vec![sym("-"), sym("dlen"), sym("doff")], sym("cnt")]
                            ],
                            vec![
                                sym("u>"),
                                vec![sym("urem"), sym("doff"), sym("stride")],
                                vec![sym("-"), sym("stride"), sym("cnt")]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("dlen"), 8],
                                vec![sym("<"), sym("stride"), 8],
                                vec![
                                    sym("u>"),
                                    sym("stride"),
                                    vec![sym("udiv"), vec![sym("-"), sym("dlen"), 4], vec![sym("-"), sym("cnt"), 1]]
                                ],
                                vec![sym("<"), sym("doff"), 4],
                                vec![sym("<"), vec![sym("-"), sym("dlen"), sym("doff")], 4],
                                vec![
                                    sym("u>"),
                                    vec![sym("*"), vec![sym("-"), sym("cnt"), 1], sym("stride")],
                                    vec![sym("-"), vec![sym("-"), sym("dlen"), sym("doff")], 4]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("col"), sym("i64"), vec![sym("urem"), sym("doff"), sym("stride")]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("col"), 4],
                                    vec![sym("u>"), sym("col"), vec![sym("-"), sym("stride"), 4]]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("sb"), 2], vec![sym("call-void"), "rt_w1d_sb_charge", 4]],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("in_p"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("affine"), 0],
                                    vec![sym("!="), sym("sb"), 2],
                                    vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("out"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        vec![
                            sym("dp"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11], sym("doff")]
                        ],
                        vec![sym("done"), sym("i64"), 0],
                        vec![sym("mc"), sym("i64"), vec![sym("or"), sym("mode"), vec![sym("shl"), sym("cnt"), 4]]]
                    ],
                    vec![
                        sym("impl"),
                        vec![
                            sym("wasm32"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 1], 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("hd"),
                                            sym("i64"),
                                            vec![
                                                sym("call"),
                                                "rt_r5_vp8_lpf_hw",
                                                vec![sym("or"), sym("mc"), 4096],
                                                sym("dp"),
                                                sym("stride"),
                                                sym("blh")
                                            ]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                ]
                            ]
                        ],
                        vec![sym("windows"), vec![sym("progn")]],
                        vec![
                            sym("aarch64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("hd"),
                                            sym("i64"),
                                            vec![
                                                sym("call"),
                                                "rt_r5_vp8_lpf_hw",
                                                vec![sym("or"), sym("mc"), 4096],
                                                sym("dp"),
                                                sym("stride"),
                                                sym("blh")
                                            ]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("portable"),
                            vec![
                                sym("let"),
                                vec![vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1f_media_hw_flags"]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("fl"), 12], 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("hm"),
                                                sym("i64"),
                                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0], 2, 1]
                                            ],
                                            vec![
                                                sym("hd"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_r5_vp8_lpf_hw",
                                                    vec![sym("or"), sym("mc"), vec![sym("shl"), sym("hm"), 12]],
                                                    sym("dp"),
                                                    sym("stride"),
                                                    sym("blh")
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("done"), 0],
                        vec![
                            sym("call-void"),
                            "rt_w1r5_vp8_lpf_sw",
                            sym("mode"),
                            sym("dp"),
                            sym("stride"),
                            sym("cnt"),
                            sym("blh")
                        ]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// Build one shared/affine pair of 9-arg R5 codec entrypoints tailcalling `target` with affine 0 or 1.
// local
fn xa_air_rt_w1r5_mk_pair(sfx: Val, target: Val) -> Val {
    vec![
        vec![sym("routine"), concat("rt_b_r5_", sfx), vec![vec![sym("flt"), sym("val")], vec![sym("bpp"), sym("val")], vec![sym("dst"), sym("val")], vec![sym("doff"), sym("val")], vec![sym("raw"), sym("val")], vec![sym("roff"), sym("val")], vec![sym("prev"), sym("val")], vec![sym("poff"), sym("val")], vec![sym("rb"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("tailcall"), target, sym("flt"), sym("bpp"), sym("dst"), sym("doff"), sym("raw"), sym("roff"), sym("prev"), sym("poff"), sym("rb"), 0]],
        vec![sym("routine"), concat("rt_fbip_r5_", sfx), vec![vec![sym("flt"), sym("val")], vec![sym("bpp"), sym("val")], vec![sym("dst"), sym("val")], vec![sym("doff"), sym("val")], vec![sym("raw"), sym("val")], vec![sym("roff"), sym("val")], vec![sym("prev"), sym("val")], vec![sym("poff"), sym("val")], vec![sym("rb"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("tailcall"), target, sym("flt"), sym("bpp"), sym("dst"), sym("doff"), sym("raw"), sym("roff"), sym("prev"), sym("poff"), sym("rb"), 1]]
    ]
}

/// Build all per-codec specialized R5 entrypoints for automatic dead-code tree-shaking.
// local
fn xa_air_rt_w1r5_split_entries(specs: Val, acc: Val) -> Val {
    if specs.is_none() {
        acc
    } else {
        xa_air_rt_w1r5_split_entries(tail(specs), append(xa_air_rt_w1r5_mk_pair(head(head(specs)), tail(head(specs))), acc))
    }
}

/// Shared and affine FBIP entrypoints for all 5 R5 codec builtins plus per-codec tree-shaken entrypoints.
// local
fn xa_air_rt_w1r5_entries() -> Val {
    append(
        xa_air_rt_w1r5_split_entries(vec![
            cons("png_core", "rt_w1r5_png_core"),
            cons("pal8_rows", "rt_w1r5_pal8_rows_ext"),
            cons("alpha_splice", "rt_w1r5_alpha_splice_ext"),
            cons("media_row", "rt_w1r5_media_row_ext"),
            cons("media_ext", "rt_w1r5_media_ext"),
            cons("color_row", "rt_w1r5_color_row_ext"),
            cons("color_strip420", "rt_w1r5_color_strip420_ext"),
            cons("vp8_fancy_strip", "rt_w1r5_vp8_fancy_strip_ext"),
            cons("color_strip_rgb420", "rt_w1r5_color_strip_rgb420_ext"),
            cons("color_ext", "rt_w1r5_color_ext"),
            cons("inflate_ext", "rt_w1r5_inflate_ext"),
            cons("jpeg_emit_ext", "rt_w1r5_jpeg_emit_ext"),
            cons("jpeg_enc_row_ext", "rt_w1r5_jpeg_enc_row_ext"),
            cons("jpeg_dec_ext", "rt_w1r5_jpeg_dec_ext"),
            cons("vp8l_dec_ext", "rt_w1r5_vp8l_dec_ext"),
            cons("vp8l_xform_u8_ext", "rt_w1r5_vp8l_xform_u8_ext"),
            cons("jpeg_prog_ext", "rt_w1r5_jpeg_prog_ext"),
            cons("vp8_ext", "rt_w1r5_vp8_ext")
        ], None),
        vec![
            vec![
                sym("routine"),
                "rt_b_u8_vec_png_unfilter_row",
                vec![
                    vec![sym("flt"), sym("val")],
                    vec![sym("bpp"), sym("val")],
                    vec![sym("dst"), sym("val")],
                    vec![sym("doff"), sym("val")],
                    vec![sym("raw"), sym("val")],
                    vec![sym("roff"), sym("val")],
                    vec![sym("prev"), sym("val")],
                    vec![sym("poff"), sym("val")],
                    vec![sym("rb"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("tailcall"),
                    "rt_w1r5_png_unfilter",
                    sym("flt"),
                    sym("bpp"),
                    sym("dst"),
                    sym("doff"),
                    sym("raw"),
                    sym("roff"),
                    sym("prev"),
                    sym("poff"),
                    sym("rb"),
                    0
                ]
            ],
            vec![
                sym("routine"),
                "rt_fbip_u8_vec_png_unfilter_row",
                vec![
                    vec![sym("flt"), sym("val")],
                    vec![sym("bpp"), sym("val")],
                    vec![sym("dst"), sym("val")],
                    vec![sym("doff"), sym("val")],
                    vec![sym("raw"), sym("val")],
                    vec![sym("roff"), sym("val")],
                    vec![sym("prev"), sym("val")],
                    vec![sym("poff"), sym("val")],
                    vec![sym("rb"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("tailcall"),
                    "rt_w1r5_png_unfilter",
                    sym("flt"),
                    sym("bpp"),
                    sym("dst"),
                    sym("doff"),
                    sym("raw"),
                    sym("roff"),
                    sym("prev"),
                    sym("poff"),
                    sym("rb"),
                    1
                ]
            ],
            vec![
                sym("routine"),
                "rt_b_i32_vec_vp8l_xform",
                vec![
                    vec![sym("op"), sym("val")],
                    vec![sym("dst"), sym("val")],
                    vec![sym("doff"), sym("val")],
                    vec![sym("prev"), sym("val")],
                    vec![sym("poff"), sym("val")],
                    vec![sym("px"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("tailcall"),
                    "rt_w1r5_vp8l_xform",
                    sym("op"),
                    sym("dst"),
                    sym("doff"),
                    sym("prev"),
                    sym("poff"),
                    sym("px"),
                    0
                ]
            ],
            vec![
                sym("routine"),
                "rt_fbip_i32_vec_vp8l_xform",
                vec![
                    vec![sym("op"), sym("val")],
                    vec![sym("dst"), sym("val")],
                    vec![sym("doff"), sym("val")],
                    vec![sym("prev"), sym("val")],
                    vec![sym("poff"), sym("val")],
                    vec![sym("px"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("tailcall"),
                    "rt_w1r5_vp8l_xform",
                    sym("op"),
                    sym("dst"),
                    sym("doff"),
                    sym("prev"),
                    sym("poff"),
                    sym("px"),
                    1
                ]
            ],
            vec![
                sym("routine"),
                "rt_b_i32_vec_jpeg_idct8x8",
                vec![
                    vec![sym("dst"), sym("val")],
                    vec![sym("doff"), sym("val")],
                    vec![sym("stride4"), sym("val")],
                    vec![sym("coeffs"), sym("val")],
                    vec![sym("coff"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("tailcall"),
                    "rt_w1r5_idct8x8",
                    sym("dst"),
                    sym("doff"),
                    sym("stride4"),
                    sym("coeffs"),
                    sym("coff"),
                    0
                ]
            ],
            vec![
                sym("routine"),
                "rt_fbip_i32_vec_jpeg_idct8x8",
                vec![
                    vec![sym("dst"), sym("val")],
                    vec![sym("doff"), sym("val")],
                    vec![sym("stride4"), sym("val")],
                    vec![sym("coeffs"), sym("val")],
                    vec![sym("coff"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("tailcall"),
                    "rt_w1r5_idct8x8",
                    sym("dst"),
                    sym("doff"),
                    sym("stride4"),
                    sym("coeffs"),
                    sym("coff"),
                    1
                ]
            ],
            vec![
                sym("routine"),
                "rt_b_i64_vec_jpeg_fdct8x8",
                vec![
                    vec![sym("ws"), sym("val")],
                    vec![sym("coff"), sym("val")],
                    vec![sym("src"), sym("val")],
                    vec![sym("soff"), sym("val")],
                    vec![sym("stride"), sym("val")],
                    vec![sym("quant"), sym("val")],
                    vec![sym("qoff"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("tailcall"),
                    "rt_w1r5_fdct8x8",
                    sym("ws"),
                    sym("coff"),
                    sym("src"),
                    sym("soff"),
                    sym("stride"),
                    sym("quant"),
                    sym("qoff"),
                    0
                ]
            ],
            vec![
                sym("routine"),
                "rt_fbip_i64_vec_jpeg_fdct8x8",
                vec![
                    vec![sym("ws"), sym("val")],
                    vec![sym("coff"), sym("val")],
                    vec![sym("src"), sym("val")],
                    vec![sym("soff"), sym("val")],
                    vec![sym("stride"), sym("val")],
                    vec![sym("quant"), sym("val")],
                    vec![sym("qoff"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("tailcall"),
                    "rt_w1r5_fdct8x8",
                    sym("ws"),
                    sym("coff"),
                    sym("src"),
                    sym("soff"),
                    sym("stride"),
                    sym("quant"),
                    sym("qoff"),
                    1
                ]
            ],
            vec![
                sym("routine"),
                "rt_b_u8_vec_vp8_lpf",
                vec![
                    vec![sym("mode"), sym("val")],
                    vec![sym("dst"), sym("val")],
                    vec![sym("doff"), sym("val")],
                    vec![sym("stride"), sym("val")],
                    vec![sym("cnt"), sym("val")],
                    vec![sym("blh"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("tailcall"),
                    "rt_w1r5_vp8_lpf",
                    sym("mode"),
                    sym("dst"),
                    sym("doff"),
                    sym("stride"),
                    sym("cnt"),
                    sym("blh"),
                    0
                ]
            ],
            vec![
                sym("routine"),
                "rt_fbip_u8_vec_vp8_lpf",
                vec![
                    vec![sym("mode"), sym("val")],
                    vec![sym("dst"), sym("val")],
                    vec![sym("doff"), sym("val")],
                    vec![sym("stride"), sym("val")],
                    vec![sym("cnt"), sym("val")],
                    vec![sym("blh"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("tailcall"),
                    "rt_w1r5_vp8_lpf",
                    sym("mode"),
                    sym("dst"),
                    sym("doff"),
                    sym("stride"),
                    sym("cnt"),
                    sym("blh"),
                    1
                ]
            ]
        ]
    )
}

/// Assemble all Wave 13 R5 runtime routines into one flat list appended to xa-air-rt-w1f-routines.
pub fn xa_air_rt_w1r5_routines() -> Val {
    append(
        vec![xa_air_rt_w1r5_clone_i64v_routine()],
        append(
            xa_air_rt_w1r5_hw_stubs(),
            append(
                vec![
                    xa_air_rt_w1r5_png_sw_routine(),
                    xa_air_rt_w1r5_media_ext_sw_routine(),
                    xa_air_rt_w1r5_pal8_rows_routine(),
                    xa_air_rt_w1r5_pal8_rows_ext_routine(),
                    xa_air_rt_w1r5_alpha_splice_ext_routine(),
                    xa_air_rt_w1r5_media_row_ext_routine(),
                    xa_air_rt_w1r5_media_ext_routine(),
                    xa_air_rt_w1r5_color_sw_routine(),
                    xa_air_rt_w1r5_color420_dir_sw_routine(),
                    xa_air_rt_w1r5_color_strip420_routine(),
                    xa_air_rt_w1r5_vp8_fancy_dir_sw_routine(),
                    xa_air_rt_w1r5_vp8_fancy_strip_routine(),
                    xa_air_rt_w1r5_color_strip_rgb420_routine(),
                    xa_air_rt_w1r5_color_strip_ext_routine("rt_w1r5_color_strip420_ext", "rt_w1r5_color_strip420", 10, 11, true),
                    xa_air_rt_w1r5_color_strip_ext_routine("rt_w1r5_vp8_fancy_strip_ext", "rt_w1r5_vp8_fancy_strip", 10, 15, true),
                    xa_air_rt_w1r5_color_strip_ext_routine("rt_w1r5_color_strip_rgb420_ext", "rt_w1r5_color_strip_rgb420", 11, 11, None),
                    xa_air_rt_w1r5_color_row_ext_routine(),
                    xa_air_rt_w1r5_color_ext_routine(),
                    xa_air_rt_w1r5_inflate_ext_routine(),
                    xa_air_rt_w1r5_jpeg_emit_ext_routine(),
                    xa_air_rt_w1r5_jpeg_enc_row_ext_routine(),
                    xa_air_rt_w1r5_jpeg_dec_ext_routine(),
                    xa_air_rt_w1r5_vp8l_dec_ext_routine(),
                    xa_air_rt_w1r5_vp8l_xform_u8_routine(),
                    xa_air_rt_w1r5_jpeg_prog_dc_routine(),
                    xa_air_rt_w1r5_jpeg_prog_dc_sc_routine(),
                    xa_air_rt_w1r5_jpeg_prog_safe_routine(),
                    xa_air_rt_w1r5_jpeg_prog_ext_routine(),
                    xa_air_rt_w1r5_vp8_lpf_plane_routine(),
                    xa_air_rt_w1r5_vp8_p0_row_routine(),
                    xa_air_rt_w1r5_vp8_ext_routine(),
                    xa_air_rt_w1r5_png_core_routine(),
                    xa_air_rt_w1r5_png_routine(),
                    xa_air_rt_w1r5_vp8l_avg2_routine(),
                    xa_air_rt_w1r5_vp8l_add_routine(),
                    xa_air_rt_w1r5_vp8l_sad_routine(),
                    xa_air_rt_w1r5_vp8l_clamp_routine(),
                    xa_air_rt_w1r5_vp8l_sw_routine(),
                    xa_air_rt_w1r5_vp8l_routine(),
                    xa_air_rt_w1r5_clamp255_routine(),
                    xa_air_rt_w1r5_idct_sw_routine(),
                    xa_air_rt_w1r5_idct_routine(),
                    xa_air_rt_w1r5_quant1_routine(),
                    xa_air_rt_w1r5_nat_to_zz_routine(),
                    xa_air_rt_w1r5_fdct_sw_routine(),
                    xa_air_rt_w1r5_fdct_chkq_sw_routine(),
                    xa_air_rt_w1r5_fdct_routine(),
                    xa_air_rt_w1r5_clamp_s8_routine(),
                    xa_air_rt_w1r5_adiff_routine(),
                    xa_air_rt_w1r5_vp8_lpf_line_routine(),
                    xa_air_rt_w1r5_vp8_lpf_sw_routine(),
                    xa_air_rt_w1r5_vp8_lpf_routine()
                ],
                xa_air_rt_w1r5_entries()
            )
        )
    )
}

