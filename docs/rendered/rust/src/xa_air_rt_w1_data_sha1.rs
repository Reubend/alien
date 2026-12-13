// [Alien pure view (rust) | 14 fns, 0 structs | 0 effectful]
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

/// Serialize a list of unsigned 32-bit integers into little-endian bytes for static .rodata.
// local
fn xa_air_rt_w1d_sha1_u32_bytes(ws: Val, acc: Val) -> Val {
    if ws.is_none() {
        reverse(acc)
    } else {
        let w = head(ws);
        xa_air_rt_w1d_sha1_u32_bytes(tail(ws), cons(((w >> 24) & 255), cons(((w >> 16) & 255), cons(((w >> 8) & 255), cons((w & 255), acc)))))
    }
}

/// Static FIPS 180-4 Section 5.3.1 SHA-1 initial hash values H0..H4 in native little-endian u32 order.
pub fn xa_air_rt_w1d_sha1_data() -> Val {
    vec![
        vec![
            sym("data"),
            "rt_d_sha1_iv",
            "raw",
            xa_air_rt_w1d_sha1_u32_bytes(vec![1732584193, 4023233417, 2562383102, 271733878, 3285377520], None)
        ]
    ]
}

/// Emit the core state-update pair for one SHA-1 round `rnd` using current schedule word `w`.
// local
fn xa_air_rt_w1d_sha1_step(rnd: Val, va: Val, vb: Val, vc: Val, vd: Val, ve: Val) -> Val {
    let fexpr = (if (rnd < 20) { vec![sym("xor"), vd, vec![sym("and"), vb, vec![sym("xor"), vc, vd]]] } else { (if (rnd < 40) { vec![sym("xor"), vb, vec![sym("xor"), vc, vd]] } else { (if (rnd < 60) { vec![sym("or"), vec![sym("and"), vb, vc], vec![sym("and"), vd, vec![sym("or"), vb, vc]]] } else { vec![sym("xor"), vb, vec![sym("xor"), vc, vd]] }) }) });
    let kconst = (if (rnd < 20) { 1518500249 } else { (if (rnd < 40) { 1859775393 } else { (if (rnd < 60) { -1894007588 } else { -899497514 }) }) });
    vec![
        vec![
            sym("set!"),
            ve,
            vec![
                sym("+"),
                vec![sym("+"), vec![sym("+"), ve, vec![sym("rotr32"), va, 27]], vec![sym("+"), fexpr, kconst]],
                sym("w")
            ]
        ],
        vec![sym("set!"), vb, vec![sym("rotr32"), vb, 2]]
    ]
}

/// Emit cyclic 16-word message-schedule expansion and state update for SHA-1 round `rnd` in 16..79.
// local
fn xa_air_rt_w1d_sha1_sched_step(rnd: Val, va: Val, vb: Val, vc: Val, vd: Val, ve: Val) -> Val {
    let s = (rnd & 15);
    let i2 = ((s + 2) & 15);
    let i8 = ((s + 8) & 15);
    let i13 = ((s + 13) & 15);
    let wload = vec![
        sym("set!"),
        sym("w"),
        vec![
            sym("rotr32"),
            vec![
                sym("xor"),
                vec![
                    sym("xor"),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("wp"), (i13 * 4)]],
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("wp"), (i8 * 4)]]
                ],
                vec![
                    sym("xor"),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("wp"), (i2 * 4)]],
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("wp"), (s * 4)]]
                ]
            ],
            31
        ]
    ];
    let step = xa_air_rt_w1d_sha1_step(rnd, va, vb, vc, vd, ve);
    if (rnd < 77) {
        cons(
            wload,
            cons(
                vec![sym("store"), sym("i32"), sym("wp"), (s * 4), vec![sym("trunc"), sym("i32"), sym("w")]],
                step
            )
        )
    } else {
        cons(wload, step)
    }
}

/// Flatten all 80 unrolled SHA-1 rounds while rotating the five working variable names each step.
// local
fn xa_air_rt_w1d_sha1_rounds(rnd: Val, stvars: Val, acc: Val) -> Val {
    if (rnd >= 80) {
        acc
    } else {
        let va = nth(0, stvars);
        let vb = nth(1, stvars);
        let vc = nth(2, stvars);
        let vd = nth(3, stvars);
        let ve = nth(4, stvars);
        let nst = vec![ve, va, vb, vc, vd];
        let stmts = (if (rnd < 16) { {
            let step = xa_air_rt_w1d_sha1_step(rnd, va, vb, vc, vd, ve);
            if ((rnd & 1) == 0) {
                cons(
                    vec![
                        sym("set!"),
                        sym("qw"),
                        vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("bp"), (rnd * 4)]]
                    ],
                    cons(
                        vec![sym("set!"), sym("w"), vec![sym("shr"), sym("qw"), 32]],
                        cons(
                            vec![sym("store"), sym("i32"), sym("wp"), (rnd * 4), vec![sym("trunc"), sym("i32"), sym("w")]],
                            step
                        )
                    )
                )
            } else {
                cons(
                    vec![sym("set!"), sym("w"), sym("qw")],
                    cons(
                        vec![sym("store"), sym("i32"), sym("wp"), (rnd * 4), vec![sym("trunc"), sym("i32"), sym("w")]],
                        step
                    )
                )
            }
        } } else { xa_air_rt_w1d_sha1_sched_step(rnd, va, vb, vc, vd, ve) });
        xa_air_rt_w1d_sha1_rounds((rnd + 1), nst, xa_append_fast(acc, stmts))
    }
}

/// Fully unrolled constant-time 80-round FIPS 180-4 SHA-1 multi-block compressor `rt_w1d_sha1_compress`.
// local
fn xa_air_rt_w1d_sha1_compress_routine() -> Val {
    let rounds = xa_air_rt_w1d_sha1_rounds(0, vec![sym("a"), sym("b"), sym("c"), sym("d"), sym("e")], None);
    vec![
        sym("routine"),
        "rt_w1d_sha1_compress",
        vec![
            vec![sym("st"), sym("ptr")],
            vec![sym("blk"), sym("i64")],
            vec![sym("nblks"), sym("i64")],
            vec![sym("wp"), sym("ptr")]
        ],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("blk")]],
                vec![sym("rem"), sym("i64"), sym("nblks")],
                vec![sym("qw"), sym("i64"), 0],
                vec![sym("w"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym(">"), sym("rem"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("a"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 0]]
                        ],
                        vec![
                            sym("b"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 4]]
                        ],
                        vec![
                            sym("c"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 8]]
                        ],
                        vec![
                            sym("d"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 12]]
                        ],
                        vec![
                            sym("e"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 16]]
                        ]
                    ],
                    cons(sym("progn"), rounds),
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("st"),
                        0,
                        vec![
                            sym("trunc"),
                            sym("i32"),
                            vec![sym("+"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 0]], sym("a")]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("st"),
                        4,
                        vec![
                            sym("trunc"),
                            sym("i32"),
                            vec![sym("+"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 4]], sym("b")]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("st"),
                        8,
                        vec![
                            sym("trunc"),
                            sym("i32"),
                            vec![sym("+"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 8]], sym("c")]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("st"),
                        12,
                        vec![
                            sym("trunc"),
                            sym("i32"),
                            vec![
                                sym("+"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 12]],
                                sym("d")
                            ]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("st"),
                        16,
                        vec![
                            sym("trunc"),
                            sym("i32"),
                            vec![
                                sym("+"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 16]],
                                sym("e")
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("bp"), vec![sym("ptr+"), sym("bp"), 64]],
                    vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 1]]
                ]
            ]
        ]
    ]
}

/// SHA-1 block-zero helper, HW leaf stub, raw driver and `bytes-sha1` builtin entrypoint.
// local
fn xa_air_rt_w1d_sha1_hash_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_sha1_blocks_shani",
            vec![vec![sym("st"), sym("ptr")], vec![sym("blk"), sym("i64")], vec![sym("nblks"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("hw-sha1")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sha1_zero64",
            vec![vec![sym("p"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("store"), sym("i64"), sym("p"), 0, 0],
            vec![sym("store"), sym("i64"), sym("p"), 8, 0],
            vec![sym("store"), sym("i64"), sym("p"), 16, 0],
            vec![sym("store"), sym("i64"), sym("p"), 24, 0],
            vec![sym("store"), sym("i64"), sym("p"), 32, 0],
            vec![sym("store"), sym("i64"), sym("p"), 40, 0],
            vec![sym("store"), sym("i64"), sym("p"), 48, 0],
            vec![sym("store"), sym("i64"), sym("p"), 56, 0]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sha1_raw",
            vec![vec![sym("mp"), sym("i64")], vec![sym("mlen"), sym("i64")], vec![sym("op"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("iv"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sha1_iv"]]]
                    ],
                    vec![
                        sym("shani"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ],
                    vec![sym("scr"), sym("ptr"), vec![sym("alloca"), 224]],
                    vec![sym("st"), sym("ptr"), sym("scr")],
                    vec![sym("wp"), sym("ptr"), vec![sym("ptr+"), sym("scr"), 24]],
                    vec![sym("blk"), sym("ptr"), vec![sym("ptr+"), sym("scr"), 88]],
                    vec![sym("nfull"), sym("i64"), vec![sym("shr"), sym("mlen"), 6]],
                    vec![sym("rem"), sym("i64"), vec![sym("and"), sym("mlen"), 63]]
                ],
                vec![sym("store"), sym("i64"), sym("st"), 0, vec![sym("load"), sym("i64"), sym("iv"), 0]],
                vec![sym("store"), sym("i64"), sym("st"), 8, vec![sym("load"), sym("i64"), sym("iv"), 8]],
                vec![sym("store"), sym("i32"), sym("st"), 16, vec![sym("load"), sym("i32"), sym("iv"), 16]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("nfull"), 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("shani"), 1],
                        vec![sym("call-void"), "rt_sha1_blocks_shani", sym("st"), sym("mp"), sym("nfull")],
                        vec![sym("call-void"), "rt_w1d_sha1_compress", sym("st"), sym("mp"), sym("nfull"), sym("wp")]
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_sha1_zero64", sym("blk")],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("rem"), 56],
                    vec![sym("call-void"), "rt_w1d_sha1_zero64", vec![sym("ptr+"), sym("blk"), 64]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("rem"), 0],
                    vec![
                        sym("memcpy"),
                        sym("blk"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("mp"), vec![sym("shl"), sym("nfull"), 6]]],
                        sym("rem")
                    ]
                ],
                vec![sym("store"), sym("i8"), sym("blk"), sym("rem"), vec![sym("trunc"), sym("i8"), 128]],
                vec![
                    sym("let"),
                    vec![vec![sym("nb"), sym("i64"), vec![sym("if"), vec![sym(">="), sym("rem"), 56], 2, 1]]],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("blk"),
                        vec![sym("-"), vec![sym("shl"), sym("nb"), 6], 8],
                        vec![sym("bswap64"), vec![sym("shl"), sym("mlen"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("shani"), 1],
                        vec![
                            sym("call-void"),
                            "rt_sha1_blocks_shani",
                            sym("st"),
                            vec![sym("ptr->i64"), sym("blk")],
                            sym("nb")
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sha1_compress",
                            sym("st"),
                            vec![sym("ptr->i64"), sym("blk")],
                            sym("nb"),
                            sym("wp")
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("o"), sym("ptr"), vec![sym("i64->ptr"), sym("op")]]],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("o"),
                        0,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 0]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("o"),
                        4,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 4]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("o"),
                        8,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 8]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("o"),
                        12,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 12]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("o"),
                        16,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 16]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("shani"), 1],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), sym("st"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("st"), 8, 0],
                        vec![sym("store"), sym("i64"), sym("st"), 16, 0],
                        vec![sym("call-void"), "rt_w1d_sha1_zero64", sym("blk")],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("rem"), 56],
                            vec![sym("call-void"), "rt_w1d_sha1_zero64", vec![sym("ptr+"), sym("blk"), 64]]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("scr"), 224]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_sha1",
            vec![vec![sym("data"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("data")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wd"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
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
                                sym("shr"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wd"), 2]], 8],
                                6
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 20]],
                        vec![sym("od"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("data")], 2]],
                        vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sha1_raw",
                        vec![sym("+"), sym("od"), 16],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("od")], 8],
                        vec![sym("+"), sym("oo"), 16]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// RFC 2104 HMAC-SHA1 raw driver and `bytes-hmac-sha1` builtin entrypoint.
// local
fn xa_air_rt_w1d_hmac_sha1_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hmac_sha1_raw",
            vec![
                vec![sym("kp"), sym("i64")],
                vec![sym("klen"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("mlen"), sym("i64")],
                vec![sym("op"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("iv"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sha1_iv"]]]
                    ],
                    vec![
                        sym("hcp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_hmac_consts"]]]
                    ],
                    vec![
                        sym("shani"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ],
                    vec![sym("ip_c"), sym("i64"), vec![sym("load"), sym("i64"), sym("hcp"), 0]],
                    vec![sym("op_c"), sym("i64"), vec![sym("load"), sym("i64"), sym("hcp"), 16]],
                    vec![sym("scr"), sym("ptr"), vec![sym("alloca"), 408]],
                    vec![sym("st"), sym("ptr"), sym("scr")],
                    vec![sym("wp"), sym("ptr"), vec![sym("ptr+"), sym("scr"), 24]],
                    vec![sym("ipad"), sym("ptr"), vec![sym("ptr+"), sym("scr"), 88]],
                    vec![sym("blk"), sym("ptr"), vec![sym("ptr+"), sym("scr"), 152]],
                    vec![sym("opad"), sym("ptr"), vec![sym("ptr+"), sym("scr"), 280]],
                    vec![sym("oblk"), sym("ptr"), vec![sym("ptr+"), sym("scr"), 344]],
                    vec![sym("nfull"), sym("i64"), vec![sym("shr"), sym("mlen"), 6]],
                    vec![sym("rem"), sym("i64"), vec![sym("and"), sym("mlen"), 63]],
                    vec![sym("j"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_w1d_sha1_zero64", sym("ipad")],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("klen"), 64],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sha1_raw",
                        sym("kp"),
                        sym("klen"),
                        vec![sym("ptr->i64"), sym("ipad")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("klen"), 0],
                        vec![sym("memcpy"), sym("ipad"), vec![sym("i64->ptr"), sym("kp")], sym("klen")]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), 64],
                    vec![
                        sym("let"),
                        vec![vec![sym("kw"), sym("i64"), vec![sym("load"), sym("i64"), sym("ipad"), sym("j")]]],
                        vec![sym("store"), sym("i64"), sym("opad"), sym("j"), vec![sym("xor"), sym("kw"), sym("op_c")]],
                        vec![sym("store"), sym("i64"), sym("ipad"), sym("j"), vec![sym("xor"), sym("kw"), sym("ip_c")]]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                ],
                vec![sym("store"), sym("i64"), sym("st"), 0, vec![sym("load"), sym("i64"), sym("iv"), 0]],
                vec![sym("store"), sym("i64"), sym("st"), 8, vec![sym("load"), sym("i64"), sym("iv"), 8]],
                vec![sym("store"), sym("i32"), sym("st"), 16, vec![sym("load"), sym("i32"), sym("iv"), 16]],
                vec![sym("call-void"), "rt_w1d_sha1_zero64", sym("blk")],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("rem"), 56],
                    vec![sym("call-void"), "rt_w1d_sha1_zero64", vec![sym("ptr+"), sym("blk"), 64]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("rem"), 0],
                    vec![
                        sym("memcpy"),
                        sym("blk"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("mp"), vec![sym("shl"), sym("nfull"), 6]]],
                        sym("rem")
                    ]
                ],
                vec![sym("store"), sym("i8"), sym("blk"), sym("rem"), vec![sym("trunc"), sym("i8"), 128]],
                vec![
                    sym("let"),
                    vec![vec![sym("nb"), sym("i64"), vec![sym("if"), vec![sym(">="), sym("rem"), 56], 2, 1]]],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("blk"),
                        vec![sym("-"), vec![sym("shl"), sym("nb"), 6], 8],
                        vec![sym("bswap64"), vec![sym("shl"), vec![sym("+"), sym("mlen"), 64], 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("shani"), 1],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("nfull"), 0],
                            vec![
                                sym("call-void"),
                                "rt_sha1_blocks_shani",
                                sym("st"),
                                vec![sym("ptr->i64"), sym("ipad")],
                                vec![sym("+"), sym("nb"), 1]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_sha1_blocks_shani", sym("st"), vec![sym("ptr->i64"), sym("ipad")], 1],
                                vec![sym("call-void"), "rt_sha1_blocks_shani", sym("st"), sym("mp"), sym("nfull")],
                                vec![
                                    sym("call-void"),
                                    "rt_sha1_blocks_shani",
                                    sym("st"),
                                    vec![sym("ptr->i64"), sym("blk")],
                                    sym("nb")
                                ]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-void"),
                                "rt_w1d_sha1_compress",
                                sym("st"),
                                vec![sym("ptr->i64"), sym("ipad")],
                                1,
                                sym("wp")
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("nfull"), 0],
                                vec![sym("call-void"), "rt_w1d_sha1_compress", sym("st"), sym("mp"), sym("nfull"), sym("wp")]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sha1_compress",
                                sym("st"),
                                vec![sym("ptr->i64"), sym("blk")],
                                sym("nb"),
                                sym("wp")
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_sha1_zero64", sym("oblk")],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("oblk"),
                    0,
                    vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 0]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("oblk"),
                    4,
                    vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 4]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("oblk"),
                    8,
                    vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 8]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("oblk"),
                    12,
                    vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 12]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("oblk"),
                    16,
                    vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 16]]
                ],
                vec![sym("store"), sym("i8"), sym("oblk"), 20, vec![sym("trunc"), sym("i8"), 128]],
                vec![sym("store"), sym("i64"), sym("oblk"), 56, vec![sym("bswap64"), 672]],
                vec![sym("store"), sym("i64"), sym("st"), 0, vec![sym("load"), sym("i64"), sym("iv"), 0]],
                vec![sym("store"), sym("i64"), sym("st"), 8, vec![sym("load"), sym("i64"), sym("iv"), 8]],
                vec![sym("store"), sym("i32"), sym("st"), 16, vec![sym("load"), sym("i32"), sym("iv"), 16]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("shani"), 1],
                    vec![sym("call-void"), "rt_sha1_blocks_shani", sym("st"), vec![sym("ptr->i64"), sym("opad")], 2],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sha1_compress",
                        sym("st"),
                        vec![sym("ptr->i64"), sym("opad")],
                        2,
                        sym("wp")
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("o"), sym("ptr"), vec![sym("i64->ptr"), sym("op")]]],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("o"),
                        0,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 0]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("o"),
                        4,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 4]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("o"),
                        8,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 8]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("o"),
                        12,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 12]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("o"),
                        16,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("st"), 16]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("shani"), 1],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), sym("st"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("st"), 8, 0],
                        vec![sym("store"), sym("i64"), sym("st"), 16, 0],
                        vec![sym("call-void"), "rt_w1d_sha1_zero64", sym("ipad")],
                        vec![sym("call-void"), "rt_w1d_sha1_zero64", sym("blk")],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("rem"), 56],
                            vec![sym("call-void"), "rt_w1d_sha1_zero64", vec![sym("ptr+"), sym("blk"), 64]]
                        ],
                        vec![sym("call-void"), "rt_w1d_sha1_zero64", sym("opad")],
                        vec![sym("call-void"), "rt_w1d_sha1_zero64", sym("oblk")]
                    ],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("scr"), 408]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_hmac_sha1",
            vec![vec![sym("key"), sym("val")], vec![sym("msg"), sym("val")]],
            sym("->"),
            vec![sym("val")],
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
                            vec![
                                sym("kcost"),
                                sym("i64"),
                                vec![sym("select"), vec![sym(">"), sym("klen0"), 64], sym("klen0"), 0]
                            ]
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
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 20]],
                        vec![sym("ok"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2]],
                        vec![sym("om"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("msg")], 2]],
                        vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_hmac_sha1_raw",
                        vec![sym("+"), sym("ok"), 16],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ok")], 8],
                        vec![sym("+"), sym("om"), 16],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("om")], 8],
                        vec![sym("+"), sym("oo"), 16]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// Generated routine `rt_w1d_aes_dec_planes(rkp, nr, pl)`: constant-time 4-block bitsliced AES decryption in place.
// local
fn xa_air_rt_w1d_aes_dec_planes_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1d_aes_dec_planes",
        vec![vec![sym("rkp"), sym("ptr")], vec![sym("nr"), sym("i64")], vec![sym("pl"), sym("ptr")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("top"), sym("i64"), vec![sym("shl"), sym("nr"), 6]],
                vec![
                    sym("p0"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 0],
                        vec![sym("load"), sym("i64"), sym("rkp"), sym("top")]
                    ]
                ],
                vec![
                    sym("p1"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 8],
                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("top"), 8]]
                    ]
                ],
                vec![
                    sym("p2"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 16],
                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("top"), 16]]
                    ]
                ],
                vec![
                    sym("p3"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 24],
                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("top"), 24]]
                    ]
                ],
                vec![
                    sym("p4"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 32],
                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("top"), 32]]
                    ]
                ],
                vec![
                    sym("p5"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 40],
                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("top"), 40]]
                    ]
                ],
                vec![
                    sym("p6"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 48],
                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("top"), 48]]
                    ]
                ],
                vec![
                    sym("p7"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 56],
                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("top"), 56]]
                    ]
                ],
                vec![sym("r"), sym("i64"), vec![sym("-"), sym("nr"), 1]]
            ],
            vec![
                sym("while"),
                vec![sym(">="), sym("r"), 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ro"), sym("i64"), vec![sym("shl"), sym("r"), 6]],
                        vec![sym("q0"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p0"))],
                        vec![sym("q1"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p1"))],
                        vec![sym("q2"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p2"))],
                        vec![sym("q3"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p3"))],
                        vec![sym("q4"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p4"))],
                        vec![sym("q5"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p5"))],
                        vec![sym("q6"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p6"))],
                        vec![sym("q7"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p7"))],
                        vec![
                            sym("a0"),
                            sym("i64"),
                            vec![sym("xor"), vec![sym("xor"), sym("q7"), sym("q5")], vec![sym("xor"), sym("q2"), -1]]
                        ],
                        vec![sym("a1"), sym("i64"), vec![sym("xor"), vec![sym("xor"), sym("q0"), sym("q6")], sym("q3")]],
                        vec![
                            sym("a2"),
                            sym("i64"),
                            vec![sym("xor"), vec![sym("xor"), sym("q1"), sym("q7")], vec![sym("xor"), sym("q4"), -1]]
                        ],
                        vec![sym("a3"), sym("i64"), vec![sym("xor"), vec![sym("xor"), sym("q2"), sym("q0")], sym("q5")]],
                        vec![sym("a4"), sym("i64"), vec![sym("xor"), vec![sym("xor"), sym("q3"), sym("q1")], sym("q6")]],
                        vec![sym("a5"), sym("i64"), vec![sym("xor"), vec![sym("xor"), sym("q4"), sym("q2")], sym("q7")]],
                        vec![sym("a6"), sym("i64"), vec![sym("xor"), vec![sym("xor"), sym("q5"), sym("q3")], sym("q0")]],
                        vec![sym("a7"), sym("i64"), vec![sym("xor"), vec![sym("xor"), sym("q6"), sym("q4")], sym("q1")]]
                    ],
                    xa_air_rt_w1d_aes_bp_sbox(
                        -1,
                        vec![sym("a0"), sym("a1"), sym("a2"), sym("a3"), sym("a4"), sym("a5"), sym("a6"), sym("a7")],
                        vec![sym("s0"), sym("s1"), sym("s2"), sym("s3"), sym("s4"), sym("s5"), sym("s6"), sym("s7")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("c0"),
                                    sym("i64"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), vec![sym("xor"), sym("s7"), sym("s5")], vec![sym("xor"), sym("s2"), -1]],
                                        vec![sym("load"), sym("i64"), sym("rkp"), sym("ro")]
                                    ]
                                ],
                                vec![
                                    sym("c1"),
                                    sym("i64"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), vec![sym("xor"), sym("s0"), sym("s6")], sym("s3")],
                                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 8]]
                                    ]
                                ],
                                vec![
                                    sym("c2"),
                                    sym("i64"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), vec![sym("xor"), sym("s1"), sym("s7")], vec![sym("xor"), sym("s4"), -1]],
                                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 16]]
                                    ]
                                ],
                                vec![
                                    sym("c3"),
                                    sym("i64"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), vec![sym("xor"), sym("s2"), sym("s0")], sym("s5")],
                                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 24]]
                                    ]
                                ],
                                vec![
                                    sym("c4"),
                                    sym("i64"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), vec![sym("xor"), sym("s3"), sym("s1")], sym("s6")],
                                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 32]]
                                    ]
                                ],
                                vec![
                                    sym("c5"),
                                    sym("i64"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), vec![sym("xor"), sym("s4"), sym("s2")], sym("s7")],
                                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 40]]
                                    ]
                                ],
                                vec![
                                    sym("c6"),
                                    sym("i64"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), vec![sym("xor"), sym("s5"), sym("s3")], sym("s0")],
                                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 48]]
                                    ]
                                ],
                                vec![
                                    sym("c7"),
                                    sym("i64"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), vec![sym("xor"), sym("s6"), sym("s4")], sym("s1")],
                                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 56]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("r"), 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("d0"), sym("i64"), vec![sym("xor"), sym("c0"), xa_air_rt_w1d_aes_rr2(sym("c0"))]],
                                        vec![sym("d1"), sym("i64"), vec![sym("xor"), sym("c1"), xa_air_rt_w1d_aes_rr2(sym("c1"))]],
                                        vec![sym("d2"), sym("i64"), vec![sym("xor"), sym("c2"), xa_air_rt_w1d_aes_rr2(sym("c2"))]],
                                        vec![sym("d3"), sym("i64"), vec![sym("xor"), sym("c3"), xa_air_rt_w1d_aes_rr2(sym("c3"))]],
                                        vec![sym("d4"), sym("i64"), vec![sym("xor"), sym("c4"), xa_air_rt_w1d_aes_rr2(sym("c4"))]],
                                        vec![sym("d5"), sym("i64"), vec![sym("xor"), sym("c5"), xa_air_rt_w1d_aes_rr2(sym("c5"))]],
                                        vec![sym("d6"), sym("i64"), vec![sym("xor"), sym("c6"), xa_air_rt_w1d_aes_rr2(sym("c6"))]],
                                        vec![sym("d7"), sym("i64"), vec![sym("xor"), sym("c7"), xa_air_rt_w1d_aes_rr2(sym("c7"))]],
                                        vec![sym("b0"), sym("i64"), vec![sym("xor"), sym("c0"), sym("d6")]],
                                        vec![sym("b1"), sym("i64"), vec![sym("xor"), sym("c1"), vec![sym("xor"), sym("d7"), sym("d6")]]],
                                        vec![sym("b2"), sym("i64"), vec![sym("xor"), sym("c2"), vec![sym("xor"), sym("d0"), sym("d7")]]],
                                        vec![sym("b3"), sym("i64"), vec![sym("xor"), sym("c3"), vec![sym("xor"), sym("d1"), sym("d6")]]],
                                        vec![
                                            sym("b4"),
                                            sym("i64"),
                                            vec![sym("xor"), sym("c4"), vec![sym("xor"), vec![sym("xor"), sym("d2"), sym("d7")], sym("d6")]]
                                        ],
                                        vec![sym("b5"), sym("i64"), vec![sym("xor"), sym("c5"), vec![sym("xor"), sym("d3"), sym("d7")]]],
                                        vec![sym("b6"), sym("i64"), vec![sym("xor"), sym("c6"), sym("d4")]],
                                        vec![sym("b7"), sym("i64"), vec![sym("xor"), sym("c7"), sym("d5")]],
                                        vec![sym("v0"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b0"))],
                                        vec![sym("v1"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b1"))],
                                        vec![sym("v2"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b2"))],
                                        vec![sym("v3"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b3"))],
                                        vec![sym("v4"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b4"))],
                                        vec![sym("v5"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b5"))],
                                        vec![sym("v6"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b6"))],
                                        vec![sym("v7"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b7"))],
                                        vec![sym("t0"), sym("i64"), vec![sym("xor"), sym("b0"), sym("v0")]],
                                        vec![sym("t1"), sym("i64"), vec![sym("xor"), sym("b1"), sym("v1")]],
                                        vec![sym("t2"), sym("i64"), vec![sym("xor"), sym("b2"), sym("v2")]],
                                        vec![sym("t3"), sym("i64"), vec![sym("xor"), sym("b3"), sym("v3")]],
                                        vec![sym("t4"), sym("i64"), vec![sym("xor"), sym("b4"), sym("v4")]],
                                        vec![sym("t5"), sym("i64"), vec![sym("xor"), sym("b5"), sym("v5")]],
                                        vec![sym("t6"), sym("i64"), vec![sym("xor"), sym("b6"), sym("v6")]],
                                        vec![sym("t7"), sym("i64"), vec![sym("xor"), sym("b7"), sym("v7")]]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("p0"),
                                        vec![sym("xor"), vec![sym("xor"), sym("t7"), sym("v0")], xa_air_rt_w1d_aes_rr2(sym("t0"))]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("p1"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("xor"), vec![sym("xor"), sym("t0"), sym("t7")], sym("v1")],
                                            xa_air_rt_w1d_aes_rr2(sym("t1"))
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("p2"),
                                        vec![sym("xor"), vec![sym("xor"), sym("t1"), sym("v2")], xa_air_rt_w1d_aes_rr2(sym("t2"))]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("p3"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("xor"), vec![sym("xor"), sym("t2"), sym("t7")], sym("v3")],
                                            xa_air_rt_w1d_aes_rr2(sym("t3"))
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("p4"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("xor"), vec![sym("xor"), sym("t3"), sym("t7")], sym("v4")],
                                            xa_air_rt_w1d_aes_rr2(sym("t4"))
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("p5"),
                                        vec![sym("xor"), vec![sym("xor"), sym("t4"), sym("v5")], xa_air_rt_w1d_aes_rr2(sym("t5"))]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("p6"),
                                        vec![sym("xor"), vec![sym("xor"), sym("t5"), sym("v6")], xa_air_rt_w1d_aes_rr2(sym("t6"))]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("p7"),
                                        vec![sym("xor"), vec![sym("xor"), sym("t6"), sym("v7")], xa_air_rt_w1d_aes_rr2(sym("t7"))]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("p0"), sym("c0")],
                                    vec![sym("set!"), sym("p1"), sym("c1")],
                                    vec![sym("set!"), sym("p2"), sym("c2")],
                                    vec![sym("set!"), sym("p3"), sym("c3")],
                                    vec![sym("set!"), sym("p4"), sym("c4")],
                                    vec![sym("set!"), sym("p5"), sym("c5")],
                                    vec![sym("set!"), sym("p6"), sym("c6")],
                                    vec![sym("set!"), sym("p7"), sym("c7")]
                                ]
                            ]
                        ]
                    ),
                    vec![sym("set!"), sym("r"), vec![sym("-"), sym("r"), 1]]
                ]
            ],
            vec![sym("store"), sym("i64"), sym("pl"), 0, sym("p0")],
            vec![sym("store"), sym("i64"), sym("pl"), 8, sym("p1")],
            vec![sym("store"), sym("i64"), sym("pl"), 16, sym("p2")],
            vec![sym("store"), sym("i64"), sym("pl"), 24, sym("p3")],
            vec![sym("store"), sym("i64"), sym("pl"), 32, sym("p4")],
            vec![sym("store"), sym("i64"), sym("pl"), 40, sym("p5")],
            vec![sym("store"), sym("i64"), sym("pl"), 48, sym("p6")],
            vec![sym("store"), sym("i64"), sym("pl"), 56, sym("p7")]
        ]
    ]
}

/// Portable constant-time bitsliced AES-128/256 inverse block cipher and ECB builtins.
// local
fn xa_air_rt_w1d_aes_blk_sw() -> Val {
    cons(
        xa_air_rt_w1d_aes_dec_planes_routine(),
        vec![
            vec![
                sym("routine"),
                "rt_w1d_aes_dec_sw",
                vec![
                    vec![sym("rk"), sym("ptr")],
                    vec![sym("nr"), sym("i64")],
                    vec![sym("inp"), sym("i64")],
                    vec![sym("outp"), sym("i64")]
                ],
                sym("->"),
                None,
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("rkp"), sym("ptr"), vec![sym("alloca"), 960]],
                        vec![sym("pl"), sym("ptr"), vec![sym("alloca"), 64]]
                    ],
                    vec![sym("call-void"), "rt_w1d_aes_pack_rk", sym("rk"), sym("nr"), sym("rkp")],
                    vec![sym("call-void"), "rt_w1d_aes_pack1", sym("inp"), sym("pl"), 0],
                    vec![sym("call-void"), "rt_w1d_aes_dec_planes", sym("rkp"), sym("nr"), sym("pl")],
                    vec![sym("call-void"), "rt_w1d_aes_unpack1", sym("pl"), 0, sym("outp")],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("pl"), 64],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rkp"), 960],
                    vec![sym("call-void"), "rt_w1d_aes_scrub_stack"]
                ]
            ],
            vec![
                sym("routine"),
                "rt_w1d_aes_ecb_op",
                vec![
                    vec![sym("key"), sym("val")],
                    vec![sym("blk"), sym("val")],
                    vec![sym("klen"), sym("i64")],
                    vec![sym("isdec"), sym("i64")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("key")]],
                        vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("blk")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wk"), 7], 2],
                            vec![sym("!="), vec![sym("and"), sym("wb"), 7], 2]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wk"), 2]], 8],
                            sym("klen")
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("isdec"), 0],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aes256_ecb_bad_key"]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("klen"), 32],
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aes256_dec_bad_key"]],
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aes128_dec_bad_key"]]
                                ]
                            ],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 2]], 8],
                            16
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("isdec"), 0],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aes256_ecb_bad_blk"]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("klen"), 32],
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aes256_dec_bad_blk"]],
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aes128_dec_bad_blk"]]
                                ]
                            ],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", 1]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 16]],
                            vec![
                                sym("kp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2], 16]
                            ],
                            vec![
                                sym("bp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("blk")], 2], 16]
                            ],
                            vec![
                                sym("op"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                            ],
                            vec![sym("nr"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("klen"), 32], 14, 10]],
                            vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 40]]],
                                vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("bp")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("op")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("nr")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 32, sym("isdec")],
                                vec![sym("call"), "rt_aead_aes_ecb_hw", vec![sym("ptr->i64"), sym("ctx")]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("rk"), sym("ptr"), vec![sym("alloca"), 240]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("nr"), 14],
                                    vec![sym("call-void"), "rt_w1d_aes256_expand_sw", sym("kp"), sym("rk")],
                                    vec![sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("isdec"), 0],
                                    vec![sym("call-void"), "rt_w1d_aes_dec_sw", sym("rk"), sym("nr"), sym("bp"), sym("op")],
                                    vec![sym("call-void"), "rt_w1d_aes_enc_sw", sym("rk"), sym("nr"), sym("bp"), sym("op")]
                                ],
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 240]
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_b_bytes_aes256_ecb_block",
                vec![vec![sym("key"), sym("val")], vec![sym("blk"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("tailcall"), "rt_w1d_aes_ecb_op", sym("key"), sym("blk"), 32, 0]
            ],
            vec![
                sym("routine"),
                "rt_b_bytes_aes128_ecb_decrypt_block",
                vec![vec![sym("key"), sym("val")], vec![sym("blk"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("tailcall"), "rt_w1d_aes_ecb_op", sym("key"), sym("blk"), 16, 1]
            ],
            vec![
                sym("routine"),
                "rt_b_bytes_aes256_ecb_decrypt_block",
                vec![vec![sym("key"), sym("val")], vec![sym("blk"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("tailcall"), "rt_w1d_aes_ecb_op", sym("key"), sym("blk"), 32, 1]
            ]
        ]
    )
}

/// AES-128 CBC-MAC and AES-128 CTR32BE runtime builtins (`bytes-aes128-cbc-mac`, `bytes-aes128-ctr32be`).
// local
fn xa_air_rt_w1d_aes_mode_builtins() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_bytes_aes128_cbc_mac",
            vec![vec![sym("key"), sym("val")], vec![sym("iv"), sym("val")], vec![sym("blks"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("key")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("iv")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("blks")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wk"), 7], 2],
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wi"), 7], 2],
                            vec![sym("!="), vec![sym("and"), sym("wb"), 7], 2]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wk"), 2]], 8],
                        16
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aes128_cbc_bad_key"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ilen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wi"), 2]], 8]
                        ],
                        vec![
                            sym("blen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("ilen"), 16],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aes128_cbc_bad_iv"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("blen"), 15], 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aes128_cbc_bad_blks"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("nblks"), sym("i64"), vec![sym("shr"), sym("blen"), 4]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, sym("nblks")]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 16]],
                                vec![
                                    sym("kp"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2], 16]
                                ],
                                vec![
                                    sym("ivp"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("iv")], 2], 16]
                                ],
                                vec![
                                    sym("bp"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("blks")], 2], 16]
                                ],
                                vec![
                                    sym("op"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                                ],
                                vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 40]]],
                                    vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                                    vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("ivp")],
                                    vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("bp")],
                                    vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("nblks")],
                                    vec![sym("store"), sym("i64"), sym("ctx"), 32, sym("op")],
                                    vec![sym("call"), "rt_aead_aes128_cbcmac_hw", vec![sym("ptr->i64"), sym("ctx")]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("optr"), sym("ptr"), vec![sym("i64->ptr"), sym("op")]]],
                                    vec![sym("memcpy"), sym("optr"), vec![sym("i64->ptr"), sym("ivp")], 16],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("nblks"), 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("rk"), sym("ptr"), vec![sym("alloca"), 176]],
                                                vec![sym("rkp"), sym("ptr"), vec![sym("alloca"), 704]],
                                                vec![sym("pl"), sym("ptr"), vec![sym("alloca"), 64]],
                                                vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 16]],
                                                vec![sym("pos"), sym("i64"), 0]
                                            ],
                                            vec![sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")],
                                            vec![sym("call-void"), "rt_w1d_aes_pack_rk", sym("rk"), 10, sym("rkp")],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("pos"), sym("blen")],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("cur"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), sym("pos")]]]],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        sym("tmp"),
                                                        0,
                                                        vec![
                                                            sym("xor"),
                                                            vec![sym("load"), sym("i64"), sym("optr"), 0],
                                                            vec![sym("load"), sym("i64"), sym("cur"), 0]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        sym("tmp"),
                                                        8,
                                                        vec![
                                                            sym("xor"),
                                                            vec![sym("load"), sym("i64"), sym("optr"), 8],
                                                            vec![sym("load"), sym("i64"), sym("cur"), 8]
                                                        ]
                                                    ],
                                                    vec![sym("call-void"), "rt_w1d_aes_pack1", vec![sym("ptr->i64"), sym("tmp")], sym("pl"), 0],
                                                    vec![sym("call-void"), "rt_w1d_aes_enc_planes", sym("rkp"), 10, sym("pl")],
                                                    vec![sym("call-void"), "rt_w1d_aes_unpack1", sym("pl"), 0, sym("op")]
                                                ],
                                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]]
                                            ],
                                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("tmp"), 16],
                                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("pl"), 64],
                                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rkp"), 704],
                                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 176],
                                            vec![sym("call-void"), "rt_w1d_aes_scrub_stack"]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_aes128_ctr32be",
            vec![vec![sym("key"), sym("val")], vec![sym("iv"), sym("val")], vec![sym("data"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("key")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("iv")]],
                    vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("data")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wk"), 7], 2],
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wi"), 7], 2],
                            vec![sym("!="), vec![sym("and"), sym("wd"), 7], 2]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wk"), 2]], 8],
                        16
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aes128_ctr_bad_key"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wi"), 2]], 8],
                        16
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aes128_ctr_bad_iv"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("dlen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wd"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("dlen"), 4]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("dlen"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_str_alloc", 0]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("dlen")]],
                            vec![
                                sym("kp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2], 16]
                            ],
                            vec![
                                sym("ivp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("iv")], 2], 16]
                            ],
                            vec![
                                sym("dp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("data")], 2], 16]
                            ],
                            vec![
                                sym("op"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                            ],
                            vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 40]]],
                                vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("ivp")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("dp")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("dlen")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 32, sym("op")],
                                vec![sym("call"), "rt_aead_aes128_ctr_hw", vec![sym("ptr->i64"), sym("ctx")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("rk"), sym("ptr"), vec![sym("alloca"), 176]],
                                    vec![sym("rkp"), sym("ptr"), vec![sym("alloca"), 704]],
                                    vec![sym("pl"), sym("ptr"), vec![sym("alloca"), 64]],
                                    vec![sym("ctr"), sym("ptr"), vec![sym("alloca"), 16]],
                                    vec![sym("ks"), sym("ptr"), vec![sym("alloca"), 64]],
                                    vec![sym("pos"), sym("i64"), 0]
                                ],
                                vec![sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")],
                                vec![sym("call-void"), "rt_w1d_aes_pack_rk", sym("rk"), 10, sym("rkp")],
                                vec![sym("memcpy"), sym("ctr"), vec![sym("i64->ptr"), sym("ivp")], 16],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("pos"), sym("dlen")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("rem"), sym("i64"), vec![sym("-"), sym("dlen"), sym("pos")]],
                                            vec![sym("nb0"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("rem"), 15], 4]],
                                            vec![sym("nb"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("nb0"), 4], 4, sym("nb0")]],
                                            vec![sym("l"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("l"), sym("nb")],
                                            vec![
                                                sym("call-void"),
                                                "rt_w1d_aes_pack1",
                                                vec![sym("ptr->i64"), sym("ctr")],
                                                sym("pl"),
                                                vec![sym("shl"), sym("l"), 4]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i32"),
                                                sym("ctr"),
                                                12,
                                                vec![
                                                    sym("bswap32"),
                                                    vec![
                                                        sym("trunc"),
                                                        sym("i32"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("zext"), sym("i64"), vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("ctr"), 12]]],
                                                            1
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("l"), vec![sym("+"), sym("l"), 1]]
                                        ],
                                        vec![sym("call-void"), "rt_w1d_aes_enc_planes", sym("rkp"), 10, sym("pl")],
                                        vec![sym("set!"), sym("l"), 0],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("l"), sym("nb")],
                                            vec![
                                                sym("call-void"),
                                                "rt_w1d_aes_unpack1",
                                                sym("pl"),
                                                vec![sym("shl"), sym("l"), 4],
                                                vec![sym("+"), vec![sym("ptr->i64"), sym("ks")], vec![sym("shl"), sym("l"), 4]]
                                            ],
                                            vec![sym("set!"), sym("l"), vec![sym("+"), sym("l"), 1]]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("chunk"), sym("i64"), vec![sym("if"), vec![sym(">="), sym("rem"), 64], 64, sym("rem")]],
                                                vec![sym("j"), sym("i64"), 0]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("<="), vec![sym("+"), sym("j"), 8], sym("chunk")],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("op"), vec![sym("+"), sym("pos"), sym("j")]]],
                                                    0,
                                                    vec![
                                                        sym("xor"),
                                                        vec![
                                                            sym("load"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("dp"), vec![sym("+"), sym("pos"), sym("j")]]],
                                                            0
                                                        ],
                                                        vec![sym("load"), sym("i64"), sym("ks"), sym("j")]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("j"), sym("chunk")],
                                                vec![
                                                    sym("store"),
                                                    sym("i8"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("op"), vec![sym("+"), sym("pos"), sym("j")]]],
                                                    0,
                                                    vec![
                                                        sym("trunc"),
                                                        sym("i8"),
                                                        vec![
                                                            sym("xor"),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![
                                                                    sym("load"),
                                                                    sym("i8"),
                                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("dp"), vec![sym("+"), sym("pos"), sym("j")]]],
                                                                    0
                                                                ]
                                                            ],
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ks"), sym("j")]]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                            ],
                                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), sym("chunk")]]
                                        ]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ctr"), 16],
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ks"), 64],
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("pl"), 64],
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rkp"), 704],
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 176],
                                vec![sym("call-void"), "rt_w1d_aes_scrub_stack"]
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Variable-base 4-bit odd-signed-window P-256 scalar multiplication helper for `i64-vec-ecc` op 16 (e=1).
// local
fn xa_air_rt_w1d_ecc_vmul_routine() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_p256_vmul",
            vec![vec![sym("sb"), sym("i64")], vec![sym("kp"), sym("i64")], vec![sym("hw"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("k"), sym("ptr"), vec![sym("i64->ptr"), sym("kp")]],
                    vec![sym("k0"), sym("i64"), vec![sym("load"), sym("i64"), sym("k"), 0]],
                    vec![sym("k1"), sym("i64"), vec![sym("load"), sym("i64"), sym("k"), 8]],
                    vec![sym("k2"), sym("i64"), vec![sym("load"), sym("i64"), sym("k"), 16]],
                    vec![sym("k3"), sym("i64"), vec![sym("load"), sym("i64"), sym("k"), 24]],
                    vec![sym("k4"), sym("i64"), vec![sym("load"), sym("i64"), sym("k"), 32]],
                    vec![sym("w0"), sym("i64"), vec![sym("or"), sym("k0"), vec![sym("shl"), sym("k1"), 52]]],
                    vec![
                        sym("w1"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("shr"), sym("k1"), 12], vec![sym("shl"), sym("k2"), 40]]
                    ],
                    vec![
                        sym("w2"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("shr"), sym("k2"), 24], vec![sym("shl"), sym("k3"), 28]]
                    ],
                    vec![
                        sym("w3"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("shr"), sym("k3"), 36], vec![sym("shl"), sym("k4"), 16]]
                    ],
                    vec![sym("qt"), sym("ptr"), vec![sym("alloca"), 512]],
                    vec![sym("qti"), sym("i64"), vec![sym("ptr->i64"), sym("qt")]],
                    vec![sym("u"), sym("ptr"), vec![sym("alloca"), 32]],
                    vec![sym("z0"), sym("ptr"), vec![sym("alloca"), 32]],
                    vec![sym("ny"), sym("ptr"), vec![sym("alloca"), 32]],
                    vec![sym("z0i"), sym("i64"), vec![sym("ptr->i64"), sym("z0")]],
                    vec![sym("nyi"), sym("i64"), vec![sym("ptr->i64"), sym("ny")]],
                    vec![sym("m"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("m"), 8],
                    vec![
                        sym("memcpy"),
                        vec![sym("ptr+"), sym("qt"), vec![sym("shl"), sym("m"), 6]],
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("sb"), 800], vec![sym("*"), sym("m"), 96]]],
                        64
                    ],
                    vec![sym("set!"), sym("m"), vec![sym("+"), sym("m"), 1]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("u"),
                    0,
                    vec![sym("or"), vec![sym("shr"), sym("w0"), 1], vec![sym("shl"), sym("w1"), 63]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("u"),
                    8,
                    vec![sym("or"), vec![sym("shr"), sym("w1"), 1], vec![sym("shl"), sym("w2"), 63]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("u"),
                    16,
                    vec![sym("or"), vec![sym("shr"), sym("w2"), 1], vec![sym("shl"), sym("w3"), 63]]
                ],
                vec![sym("store"), sym("i64"), sym("u"), 24, vec![sym("shr"), sym("w3"), 1]],
                vec![sym("memset"), sym("z0"), 0, 32],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("idx63"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("u"), 24], 60], 7]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("hw"), 0],
                        vec![sym("call-void"), "rt_ecc_lookup_hw", sym("sb"), sym("qti"), 2, 8, sym("idx63")],
                        vec![sym("call-void"), "rt_w1d_ecc_lookup", sym("sb"), sym("qti"), 8, 8, sym("idx63")]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 64]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 672]],
                        32
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("j"), sym("i64"), 62]],
                    vec![
                        sym("while"),
                        vec![sym(">="), sym("j"), 1],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("wj"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), sym("u"), vec![sym("shl"), vec![sym("shr"), sym("j"), 4], 3]]
                                ],
                                vec![
                                    sym("vj"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("shr"), sym("wj"), vec![sym("shl"), vec![sym("and"), sym("j"), 15], 2]],
                                        15
                                    ]
                                ],
                                vec![sym("neg"), sym("i64"), vec![sym("xor"), vec![sym("shr"), sym("vj"), 3], 1]],
                                vec![
                                    sym("idx"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("xor"), sym("vj"), vec![sym("-"), 0, sym("neg")]], 7]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("hw"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_p256_dbl_hw", sym("sb"), 4],
                                    vec![
                                        sym("call-void"),
                                        "rt_ecc_lookup_hw",
                                        vec![sym("+"), sym("sb"), 96],
                                        sym("qti"),
                                        2,
                                        8,
                                        sym("idx")
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_p256_madd_hw",
                                        sym("sb"),
                                        vec![sym("+"), sym("sb"), 96],
                                        sym("neg"),
                                        vec![sym("+"), sym("sb"), 320]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), 4],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_ecc_lookup",
                                        vec![sym("+"), sym("sb"), 96],
                                        sym("qti"),
                                        8,
                                        8,
                                        sym("idx")
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_ecc_p256_madd_sw",
                                        sym("sb"),
                                        vec![sym("+"), sym("sb"), 96],
                                        sym("neg"),
                                        vec![sym("+"), sym("sb"), 320]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), 1]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("v0"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("u"), 0], 15]],
                        vec![sym("neg0"), sym("i64"), vec![sym("xor"), vec![sym("shr"), sym("v0"), 3], 1]],
                        vec![
                            sym("idx0"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("xor"), sym("v0"), vec![sym("-"), 0, sym("neg0")]], 7]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("hw"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_p256_dbl_hw", sym("sb"), 4],
                            vec![
                                sym("call-void"),
                                "rt_ecc_lookup_hw",
                                vec![sym("+"), sym("sb"), 192],
                                sym("qti"),
                                2,
                                8,
                                sym("idx0")
                            ],
                            vec![sym("call-void"), "rt_p256_sub_hw", sym("nyi"), sym("z0i"), vec![sym("+"), sym("sb"), 224]]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), 4],
                            vec![
                                sym("call-void"),
                                "rt_w1d_ecc_lookup",
                                vec![sym("+"), sym("sb"), 192],
                                sym("qti"),
                                8,
                                8,
                                sym("idx0")
                            ],
                            vec![sym("call-void"), "rt_w1d_ecc_sub", sym("nyi"), sym("z0i"), vec![sym("+"), sym("sb"), 224], 1]
                        ]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_ecc_cmov",
                        vec![sym("+"), sym("sb"), 224],
                        sym("nyi"),
                        4,
                        vec![sym("-"), 0, sym("neg0")]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 256]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 672]],
                        32
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("qt"), 512],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("u"), 32],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ny"), 32]
            ]
        ]
    ]
}

/// Target stubs for the AES ECB/CBC-MAC/CTR leaves (`a64-p` selects `a64-aead-hw` replacement on Linux AArch64).
pub fn xa_air_rt_w1d_aes_blk_stubs(a64_p: Val) -> Val {
    if al_truthy(&(a64_p)) {
        vec![
            vec![
                sym("routine"),
                "rt_aead_aes_ecb_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_aes128_cbcmac_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_aes128_ctr_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ]
        ]
    } else {
        vec![
            vec![
                sym("routine"),
                "rt_aead_aes_ecb_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_aes128_cbcmac_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_aes128_ctr_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ]
        ]
    }
}

/// Complete SHA-1, HMAC-SHA1, and AES block-mode routine list merged into `xa-air-rt-w1d-routines`.
pub fn xa_air_rt_w1d_sha1_routines() -> Val {
    cons(
        xa_air_rt_w1d_sha1_compress_routine(),
        xa_append_fast(
            xa_air_rt_w1d_sha1_hash_routines(),
            xa_append_fast(
                xa_air_rt_w1d_hmac_sha1_routines(),
                xa_append_fast(
                    xa_air_rt_w1d_aes_blk_sw(),
                    xa_append_fast(xa_air_rt_w1d_aes_mode_builtins(), xa_air_rt_w1d_ecc_vmul_routine())
                )
            )
        )
    )
}

