// [Alien pure view (rust) | 17 fns, 0 structs | 4 effectful]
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

/// Lazy thread-safe no-TC hardware capability probes for AEAD (`rt_w1d_aead_hw_flags`) and SHA-256/SHA-1
/// (`rt_w1d_sha256_hw_flag`), supporting static ELFs (zero libc), Linux/Android `--lib` (getauxval + getenv),
/// and Apple arm64 (mandatory ARMv8.0-Crypto baseline + getenv).
// local
fn xa_air_rt_w1d_zc_hw_probes() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_aead_hw_flags",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_aead_hw_flags"]]]
                    ],
                    vec![sym("f"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("p"), 0]]
                ],
                vec![sym("if"), vec![sym("!="), sym("f"), 0], vec![sym("ret"), sym("f")]],
                vec![
                    sym("let"),
                    vec![vec![sym("v"), sym("i64"), 1]],
                    vec![
                        sym("impl"),
                        vec![sym("wasm32"), vec![sym("set!"), sym("v"), 1]],
                        vec![sym("windows"), vec![sym("set!"), sym("v"), 1]],
                        vec![sym("x86-64-none"), vec![sym("set!"), sym("v"), vec![sym("call"), "rt_aead_hw_probe", 0]]],
                        vec![sym("freestanding"), vec![sym("set!"), sym("v"), 1]],
                        vec![sym("static"), vec![sym("set!"), sym("v"), vec![sym("call"), "rt_aead_hw_probe", 0]]],
                        vec![
                            sym("apple"),
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("p_no"),
                                        sym("i64"),
                                        vec![
                                            sym("call-ext-raw"),
                                            "getenv",
                                            0,
                                            vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_aead_no_hw"]], 14]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("p_no"), 0],
                                        vec![
                                            sym("=="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no")], 0]],
                                            49
                                        ],
                                        vec![
                                            sym("=="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no")], 1]],
                                            0
                                        ]
                                    ],
                                    vec![sym("set!"), sym("v"), 1],
                                    vec![sym("set!"), sym("v"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 67, 1]]
                                ]
                            ]
                        ],
                        vec![
                            sym("aarch64"),
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("envp"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_envp"]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("envp"), 0],
                                    vec![sym("set!"), sym("v"), vec![sym("call"), "rt_aead_hw_probe", 0]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("p_no"),
                                                sym("i64"),
                                                vec![
                                                    sym("call-ext-raw"),
                                                    "getenv",
                                                    0,
                                                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_aead_no_hw"]], 14]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("p_no"), 0],
                                                vec![
                                                    sym("=="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no")], 0]],
                                                    49
                                                ],
                                                vec![
                                                    sym("=="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no")], 1]],
                                                    0
                                                ]
                                            ],
                                            vec![sym("set!"), sym("v"), 1],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("hw"), sym("i64"), vec![sym("call-ext-raw"), "getauxval", 0, 16]]],
                                                vec![
                                                    sym("set!"),
                                                    sym("v"),
                                                    vec![sym("call"), "rt_aead_hw_probe", vec![sym("or"), vec![sym("shl"), sym("hw"), 1], 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("x86-64"),
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("envp"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_envp"]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("envp"), 0],
                                    vec![sym("set!"), sym("v"), vec![sym("call"), "rt_aead_hw_probe", 0]],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("p_no"),
                                                sym("i64"),
                                                vec![
                                                    sym("call-ext-raw"),
                                                    "getenv",
                                                    0,
                                                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_aead_no_hw"]], 14]
                                                ]
                                            ],
                                            vec![
                                                sym("c0"),
                                                sym("i64"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("p_no"), 0],
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no")], 0]],
                                                    0
                                                ]
                                            ],
                                            vec![
                                                sym("c1"),
                                                sym("i64"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym(">="), sym("c0"), 49], vec![sym("<="), sym("c0"), 52]],
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no")], 1]],
                                                    1
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym("=="), sym("c0"), 49], vec![sym("=="), sym("c1"), 0]],
                                            vec![sym("set!"), sym("v"), 1],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("hw"), sym("i64"), vec![sym("call"), "rt_aead_hw_probe", 0]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym("=="), sym("c0"), 50], vec![sym("=="), sym("c1"), 0]],
                                                    vec![sym("set!"), sym("v"), vec![sym("and"), sym("hw"), -217]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("and"), vec![sym("=="), sym("c0"), 51], vec![sym("=="), sym("c1"), 0]],
                                                        vec![sym("set!"), sym("v"), vec![sym("and"), sym("hw"), -193]],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("and"), vec![sym("=="), sym("c0"), 52], vec![sym("=="), sym("c1"), 0]],
                                                            vec![sym("set!"), sym("v"), vec![sym("and"), sym("hw"), -129]],
                                                            vec![sym("set!"), sym("v"), sym("hw")]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("portable"), vec![sym("set!"), sym("v"), vec![sym("call"), "rt_aead_hw_probe", 0]]]
                    ],
                    vec![sym("store-rel"), sym("i64"), sym("p"), 0, sym("v")],
                    vec![sym("ret"), sym("v")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sha256_hw_flag",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("static"),
                    vec![
                        sym("ret"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ]
                ],
                vec![sym("wasm32"), vec![sym("ret"), 0]],
                vec![sym("windows"), vec![sym("ret"), 0]],
                vec![sym("freestanding"), vec![sym("ret"), 0]],
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("pp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sha_hw_probed"]]]
                            ],
                            vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), sym("pp"), 0], 0],
                            vec![sym("ret"), vec![sym("load-acq"), sym("i64"), sym("sp"), 0]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("p_ns"),
                                    sym("i64"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "getenv",
                                        0,
                                        vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_sha_ni"]], 14]
                                    ]
                                ],
                                vec![
                                    sym("p_s2"),
                                    sym("i64"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "getenv",
                                        0,
                                        vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_a64_sha2"]], 14]
                                    ]
                                ],
                                vec![
                                    sym("off1"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("p_ns"), 0],
                                            vec![
                                                sym("=="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_ns")], 0]],
                                                49
                                            ],
                                            vec![
                                                sym("=="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_ns")], 1]],
                                                0
                                            ]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                vec![
                                    sym("off2"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("p_s2"), 0],
                                            vec![
                                                sym("=="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_s2")], 0]],
                                                48
                                            ],
                                            vec![
                                                sym("=="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_s2")], 1]],
                                                0
                                            ]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                vec![
                                    sym("v"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("!="), sym("off1"), 0], vec![sym("!="), sym("off2"), 0]],
                                        0,
                                        1
                                    ]
                                ]
                            ],
                            vec![sym("store-rel"), sym("i64"), sym("sp"), 0, sym("v")],
                            vec![sym("store-rel"), sym("i64"), sym("pp"), 0, 1],
                            vec![sym("ret"), sym("v")]
                        ]
                    ]
                ],
                vec![
                    sym("aarch64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("pp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sha_hw_probed"]]]
                            ],
                            vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), sym("pp"), 0], 0],
                            vec![sym("ret"), vec![sym("load-acq"), sym("i64"), sym("sp"), 0]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("envp"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_envp"]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("envp"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("sp"), 0]]],
                                    vec![sym("store-rel"), sym("i64"), sym("pp"), 0, 1],
                                    vec![sym("ret"), sym("cur")]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("p_ns"),
                                        sym("i64"),
                                        vec![
                                            sym("call-ext-raw"),
                                            "getenv",
                                            0,
                                            vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_sha_ni"]], 14]
                                        ]
                                    ],
                                    vec![
                                        sym("p_s2"),
                                        sym("i64"),
                                        vec![
                                            sym("call-ext-raw"),
                                            "getenv",
                                            0,
                                            vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_a64_sha2"]], 14]
                                        ]
                                    ],
                                    vec![
                                        sym("off1"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("p_ns"), 0],
                                                vec![
                                                    sym("=="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_ns")], 0]],
                                                    49
                                                ],
                                                vec![
                                                    sym("=="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_ns")], 1]],
                                                    0
                                                ]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("off2"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("p_s2"), 0],
                                                vec![
                                                    sym("=="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_s2")], 0]],
                                                    48
                                                ],
                                                vec![
                                                    sym("=="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_s2")], 1]],
                                                    0
                                                ]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    vec![sym("v"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("=="), sym("off1"), 0], vec![sym("=="), sym("off2"), 0]],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("hw"), sym("i64"), vec![sym("call-ext-raw"), "getauxval", 0, 16]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("hw"), 64], 0],
                                            vec![
                                                sym("set!"),
                                                sym("v"),
                                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("hw"), 32], 0], 1, 2]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("store-rel"), sym("i64"), sym("sp"), 0, sym("v")],
                                vec![sym("store-rel"), sym("i64"), sym("pp"), 0, 1],
                                vec![sym("ret"), sym("v")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("ret"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ]
                ]
            ]
        ]
    ]
}

/// Apple arm64 AEAD HW leaf stubs: mandatory ARMv8.0-Crypto AES/PMULL/NEON leaves use `a64-aead-hw` replacement,
/// while optional ARMv8.2 SHA-512/SHA3 and x64-only leaves remain portable stubs for full minos compatibility.
pub fn xa_air_rt_w1d_aead_apple_stubs() -> Val {
    xa_append_fast(
        xa_append_fast(xa_air_rt_w1d_simd_x64_stubs(), xa_air_rt_w1d_aes_blk_stubs(true)),
        vec![
            vec![
                sym("routine"),
                "rt_sha512_hw_probe",
                vec![vec![sym("dummy"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("routine"),
                "rt_sha512_blocks_hw",
                vec![
                    vec![sym("st"), sym("i64")],
                    vec![sym("blk"), sym("i64")],
                    vec![sym("n"), sym("i64")],
                    vec![sym("kp"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_hw_probe",
                vec![vec![sym("dummy"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 67]
            ],
            vec![
                sym("routine"),
                "rt_aead_aes128_ecb_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_aes128_gcm_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_aes256_gcm_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_chacha20_avx2",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_pqc_hw_probe",
                vec![vec![sym("dummy"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("routine"),
                "rt_keccak4x_hw",
                vec![vec![sym("stp"), sym("i64")], vec![sym("rcp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_keccak1x_hw",
                vec![vec![sym("stp"), sym("i64")], vec![sym("rcp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_ntt_avx2",
                vec![
                    vec![sym("vp"), sym("i64")],
                    vec![sym("mode"), sym("i64")],
                    vec![sym("zt"), sym("i64")],
                    vec![sym("aux"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_pqmul_avx2",
                vec![
                    vec![sym("dp"), sym("i64")],
                    vec![sym("ap"), sym("i64")],
                    vec![sym("bp"), sym("i64")],
                    vec![sym("ctl"), sym("i64")],
                    vec![sym("asb"), sym("i64")],
                    vec![sym("zt"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_ecc_hw_probe",
                vec![vec![sym("dummy"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_mul_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_sq_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("n"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_mont_mul_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_mont_sq_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("n"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_add_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_sub_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_add_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_sub_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_dbl_hw",
                vec![vec![sym("pp"), sym("i64")], vec![sym("cnt"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_madd_hw",
                vec![
                    vec![sym("pp"), sym("i64")],
                    vec![sym("qp"), sym("i64")],
                    vec![sym("neg"), sym("i64")],
                    vec![sym("rp"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_ed_dbl_hw",
                vec![vec![sym("pp"), sym("i64")], vec![sym("cnt"), sym("i64")], vec![sym("wt"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_ed_add_hw",
                vec![
                    vec![sym("pp"), sym("i64")],
                    vec![sym("qp"), sym("i64")],
                    vec![sym("neg"), sym("i64")],
                    vec![sym("fl"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_ecc_lookup_hw",
                vec![
                    vec![sym("dp"), sym("i64")],
                    vec![sym("tp"), sym("i64")],
                    vec![sym("c"), sym("i64")],
                    vec![sym("e"), sym("i64")],
                    vec![sym("k"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ]
        ]
    )
}

/// Validation, overlap, and DSE-immune zeroing helpers for borrowed-buffer zero-copy crypto kernels.
// local
fn xa_air_rt_w1d_zc_helpers() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_zc_span_bad",
            vec![
                vec![sym("p"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("max_n"), sym("i64")],
                vec![sym("req_nonnull"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym(">"), sym("n"), sym("max_n")]],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), sym("p"), 0],
                    vec![sym("or"), vec![sym("!="), sym("req_nonnull"), 0], vec![sym(">"), sym("n"), 0]]
                ],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym(">"), sym("n"), 0],
                    vec![sym("u<"), vec![sym("+"), sym("p"), sym("n")], sym("p")]
                ],
                vec![sym("ret"), 1]
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_zc_overlaps",
            vec![
                vec![sym("a"), sym("i64")],
                vec![sym("alen"), sym("i64")],
                vec![sym("b"), sym("i64")],
                vec![sym("blen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym(">"), sym("alen"), 0],
                    vec![sym(">"), sym("blen"), 0],
                    vec![sym("u<"), sym("a"), vec![sym("+"), sym("b"), sym("blen")]],
                    vec![sym("u<"), sym("b"), vec![sym("+"), sym("a"), sym("alen")]]
                ],
                vec![sym("ret"), 1]
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_zc_zero_bytes",
            vec![vec![sym("p"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<="), sym("n"), 0], vec![sym("=="), sym("p"), 0]],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![sym("!="), vec![sym("and"), vec![sym("+"), sym("p"), sym("i")], 7], 0]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i8"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("i")]],
                        0,
                        vec![sym("trunc"), sym("i8"), 0]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("n")],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("i")]], 0, 0],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("store-rel"),
                        sym("i8"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("i")]],
                        0,
                        vec![sym("trunc"), sym("i8"), 0]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ],
            vec![sym("fence")]
        ],
        vec![
            sym("routine"),
            "rt_zc_aead_check_seal",
            vec![vec![sym("args"), sym("ptr")], vec![sym("req_klen"), sym("i64")], vec![sym("ctx"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("=="), vec![sym("ptr->i64"), sym("args")], 0], vec![sym("ret"), -1]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("kp"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 0]],
                    vec![sym("klen"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 8]],
                    vec![sym("np"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 16]],
                    vec![sym("nlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 24]],
                    vec![sym("ap"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 32]],
                    vec![sym("alen"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 40]],
                    vec![sym("sp"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 48]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 56]],
                    vec![sym("dp"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 64]],
                    vec![sym("dcap"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 72]],
                    vec![sym("tp"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 80]],
                    vec![sym("tlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 88]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("klen"), sym("req_klen")],
                        vec![sym("!="), sym("nlen"), 12],
                        vec![sym("!="), sym("tlen"), 16]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("kp"), sym("klen"), 32, 1], 0],
                        vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("np"), sym("nlen"), 12, 1], 0],
                        vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("ap"), sym("alen"), 1073741824, 0], 0],
                        vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("sp"), sym("slen"), 1073741824, 0], 0],
                        vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("dp"), sym("dcap"), 1073741824, 0], 0],
                        vec![sym("<"), sym("dcap"), sym("slen")],
                        vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("tp"), sym("tlen"), 16, 1], 0]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("dp"), sym("sp")],
                        vec![
                            sym("!="),
                            vec![sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("sp"), sym("slen")],
                            0
                        ]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("kp"), sym("klen")],
                            0
                        ],
                        vec![sym("!="), vec![sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("np"), 12], 0],
                        vec![
                            sym("!="),
                            vec![sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("ap"), sym("alen")],
                            0
                        ],
                        vec![sym("!="), vec![sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("tp"), 16], 0],
                        vec![sym("!="), vec![sym("call"), "rt_zc_overlaps", sym("tp"), 16, sym("sp"), sym("slen")], 0],
                        vec![sym("!="), vec![sym("call"), "rt_zc_overlaps", sym("tp"), 16, sym("kp"), sym("klen")], 0],
                        vec![sym("!="), vec![sym("call"), "rt_zc_overlaps", sym("tp"), 16, sym("np"), 12], 0],
                        vec![sym("!="), vec![sym("call"), "rt_zc_overlaps", sym("tp"), 16, sym("ap"), sym("alen")], 0]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("np")],
                vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("ap")],
                vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                vec![sym("store"), sym("i64"), sym("ctx"), 32, sym("sp")],
                vec![sym("store"), sym("i64"), sym("ctx"), 40, sym("slen")],
                vec![sym("store"), sym("i64"), sym("ctx"), 48, sym("dp")],
                vec![sym("store"), sym("i64"), sym("ctx"), 56, sym("tp")],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_zc_aead_check_open",
            vec![vec![sym("args"), sym("ptr")], vec![sym("req_klen"), sym("i64")], vec![sym("ctx"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("=="), vec![sym("ptr->i64"), sym("args")], 0], vec![sym("ret"), -1]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("kp"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 0]],
                    vec![sym("klen"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 8]],
                    vec![sym("np"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 16]],
                    vec![sym("nlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 24]],
                    vec![sym("ap"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 32]],
                    vec![sym("alen"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 40]],
                    vec![sym("sp"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 48]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 56]],
                    vec![sym("tp"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 64]],
                    vec![sym("tlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 72]],
                    vec![sym("dp"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 80]],
                    vec![sym("dcap"), sym("i64"), vec![sym("load"), sym("i64"), sym("args"), 88]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("klen"), sym("req_klen")],
                        vec![sym("!="), sym("nlen"), 12],
                        vec![sym("!="), sym("tlen"), 16]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("kp"), sym("klen"), 32, 1], 0],
                        vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("np"), sym("nlen"), 12, 1], 0],
                        vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("ap"), sym("alen"), 1073741824, 0], 0],
                        vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("sp"), sym("slen"), 1073741824, 0], 0],
                        vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("tp"), sym("tlen"), 16, 1], 0],
                        vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("dp"), sym("dcap"), 1073741824, 0], 0],
                        vec![sym("<"), sym("dcap"), sym("slen")]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("dp"), sym("sp")],
                        vec![
                            sym("!="),
                            vec![sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("sp"), sym("slen")],
                            0
                        ]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("kp"), sym("klen")],
                            0
                        ],
                        vec![sym("!="), vec![sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("np"), 12], 0],
                        vec![
                            sym("!="),
                            vec![sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("ap"), sym("alen")],
                            0
                        ],
                        vec![sym("!="), vec![sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("tp"), 16], 0]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("np")],
                vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("ap")],
                vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                vec![sym("store"), sym("i64"), sym("ctx"), 32, sym("sp")],
                vec![sym("store"), sym("i64"), sym("ctx"), 40, sym("slen")],
                vec![sym("store"), sym("i64"), sym("ctx"), 48, sym("dp")],
                vec![sym("store"), sym("i64"), sym("ctx"), 56, sym("tp")],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Borrowed-buffer zero-copy AES-128/256-GCM seal and open kernels (zero GC/TC/alloc).
// local
fn xa_air_rt_w1d_zc_gcm_kernels() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_zc_aes_gcm_seal_k",
            vec![vec![sym("args"), sym("ptr")], vec![sym("klen"), sym("i64")], vec![sym("nr"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 112]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("call"), "rt_zc_aead_check_seal", sym("args"), sym("klen"), sym("ctx")], 0],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 40]]],
                    vec![sym("store"), sym("i64"), sym("ctx"), 64, 0],
                    vec![sym("store"), sym("i64"), sym("ctx"), 80, 12],
                    vec![sym("store"), sym("i64"), sym("ctx"), 88, 0],
                    vec![sym("store"), sym("i64"), sym("ctx"), 96, 0],
                    vec![sym("store"), sym("i64"), sym("ctx"), 104, 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("ok"), sym("i64"), vec![sym("call"), "rt_w1d_aes_gcm_dispatch", sym("ctx"), sym("nr")]]],
                        vec![sym("ret"), vec![sym("select"), vec![sym("=="), sym("ok"), 1], sym("slen"), -1]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_zc_aes_gcm_open_k",
            vec![vec![sym("args"), sym("ptr")], vec![sym("klen"), sym("i64")], vec![sym("nr"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 112]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("call"), "rt_zc_aead_check_open", sym("args"), sym("klen"), sym("ctx")], 0],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 40]],
                        vec![sym("dp"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 48]],
                        vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]]
                    ],
                    vec![sym("store"), sym("i64"), sym("ctx"), 64, 1],
                    vec![sym("store"), sym("i64"), sym("ctx"), 72, sym("fl")],
                    vec![sym("store"), sym("i64"), sym("ctx"), 80, 12],
                    vec![sym("store"), sym("i64"), sym("ctx"), 88, 0],
                    vec![sym("store"), sym("i64"), sym("ctx"), 96, 0],
                    vec![sym("store"), sym("i64"), sym("ctx"), 104, 0],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ok"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("nr"), 14],
                                        vec![sym("call"), "rt_aead_aes256_gcm_hw", vec![sym("ptr->i64"), sym("ctx")]],
                                        vec![sym("call"), "rt_aead_aes128_gcm_hw", vec![sym("ptr->i64"), sym("ctx")]]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("ok"), 1], vec![sym("ret"), sym("slen")]],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("slen"), 0],
                                vec![sym("call-void"), "rt_zc_zero_bytes", sym("dp"), sym("slen")]
                            ],
                            vec![sym("ret"), -2]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("ok"), sym("i64"), vec![sym("call"), "rt_w1d_aes_gcm_sw", sym("ctx"), sym("nr")]]],
                            vec![sym("ret"), vec![sym("select"), vec![sym("=="), sym("ok"), 1], sym("slen"), -2]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_zc_aes128_gcm_seal_ctx",
            vec![vec![sym("args"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("tailcall"), "rt_zc_aes_gcm_seal_k", sym("args"), 16, 10]
        ],
        vec![
            sym("routine"),
            "rt_zc_aes128_gcm_open_ctx",
            vec![vec![sym("args"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("tailcall"), "rt_zc_aes_gcm_open_k", sym("args"), 16, 10]
        ],
        vec![
            sym("routine"),
            "rt_zc_aes256_gcm_seal_ctx",
            vec![vec![sym("args"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("tailcall"), "rt_zc_aes_gcm_seal_k", sym("args"), 32, 14]
        ],
        vec![
            sym("routine"),
            "rt_zc_aes256_gcm_open_ctx",
            vec![vec![sym("args"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("tailcall"), "rt_zc_aes_gcm_open_k", sym("args"), 32, 14]
        ]
    ]
}

/// Borrowed-buffer zero-copy ChaCha20-Poly1305 seal and open kernels (zero GC/TC/alloc).
// local
fn xa_air_rt_w1d_zc_chacha_kernels() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_zc_cc_aead_hw",
            vec![vec![sym("ctx"), sym("ptr")], vec![sym("isdec"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("store"), sym("i64"), sym("ctx"), 64, sym("isdec")],
            vec![sym("store"), sym("i64"), sym("ctx"), 72, 0],
            vec![
                sym("let"),
                vec![
                    vec![sym("fl"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 80]],
                    vec![sym("ilen"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 40]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), vec![sym("and"), sym("fl"), 16], 0],
                        vec![sym(">"), sym("ilen"), 512]
                    ],
                    vec![sym("ret"), vec![sym("call"), "rt_aead_chacha20_avx512", vec![sym("ptr->i64"), sym("ctx")]]],
                    vec![sym("ret"), vec![sym("call"), "rt_aead_chacha20_avx2", vec![sym("ptr->i64"), sym("ctx")]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_zc_chacha20_poly1305_seal_ctx",
            vec![vec![sym("args"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 88]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("call"), "rt_zc_aead_check_seal", sym("args"), 32, sym("ctx")], 0],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 40]],
                        vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("fl"), 68], 0],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("ctx"), 80, sym("fl")],
                            vec![
                                sym("let"),
                                vec![vec![sym("ok"), sym("i64"), vec![sym("call"), "rt_zc_cc_aead_hw", sym("ctx"), 0]]],
                                vec![sym("ret"), vec![sym("select"), vec![sym("=="), sym("ok"), 1], sym("slen"), -1]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("otk"), sym("ptr"), vec![sym("alloca"), 64]],
                            vec![sym("kp"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 0]],
                            vec![sym("np"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 8]],
                            vec![sym("dp"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 48]]
                        ],
                        vec![sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("slen"), 0],
                            vec![
                                sym("call-void"),
                                "rt_w1d_chacha20_xor_sw",
                                sym("kp"),
                                sym("np"),
                                1,
                                vec![sym("load"), sym("i64"), sym("ctx"), 32],
                                sym("slen"),
                                sym("dp")
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_poly1305_aead",
                            sym("otk"),
                            vec![sym("load"), sym("i64"), sym("ctx"), 16],
                            vec![sym("load"), sym("i64"), sym("ctx"), 24],
                            sym("dp"),
                            sym("slen"),
                            vec![sym("load"), sym("i64"), sym("ctx"), 56]
                        ],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64],
                        vec![sym("ret"), sym("slen")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_zc_chacha20_poly1305_open_ctx",
            vec![vec![sym("args"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 88]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("call"), "rt_zc_aead_check_open", sym("args"), 32, sym("ctx")], 0],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 40]],
                        vec![sym("dp"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 48]],
                        vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("fl"), 68], 0],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("ctx"), 80, sym("fl")],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_zc_cc_aead_hw", sym("ctx"), 1], 1],
                                vec![sym("ret"), sym("slen")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("slen"), 0],
                                vec![sym("call-void"), "rt_zc_zero_bytes", sym("dp"), sym("slen")]
                            ],
                            vec![sym("ret"), -2]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("otk"), sym("ptr"), vec![sym("alloca"), 64]],
                            vec![sym("ctag"), sym("ptr"), vec![sym("alloca"), 16]],
                            vec![sym("kp"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 0]],
                            vec![sym("np"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 8]],
                            vec![sym("sp"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 32]]
                        ],
                        vec![sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")],
                        vec![
                            sym("call-void"),
                            "rt_w1d_poly1305_aead",
                            sym("otk"),
                            vec![sym("load"), sym("i64"), sym("ctx"), 16],
                            vec![sym("load"), sym("i64"), sym("ctx"), 24],
                            sym("sp"),
                            sym("slen"),
                            vec![sym("ptr->i64"), sym("ctag")]
                        ],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("ok"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_aead_tag_eq",
                                        vec![sym("ptr->i64"), sym("ctag")],
                                        vec![sym("load"), sym("i64"), sym("ctx"), 56]
                                    ]
                                ],
                                vec![sym("mask"), sym("i64"), vec![sym("-"), 0, sym("ok")]]
                            ],
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ctag"), 16],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("slen"), 0],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_chacha20_xor_open_sw",
                                    sym("kp"),
                                    sym("np"),
                                    sym("sp"),
                                    sym("slen"),
                                    sym("dp"),
                                    sym("mask")
                                ]
                            ],
                            vec![sym("ret"), vec![sym("select"), vec![sym("=="), sym("ok"), 1], sym("slen"), -2]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Borrowed-buffer zero-copy SHA-256 and HMAC-SHA256 kernels (register-arg no-TC entries, zero GC/alloc).
// local
fn xa_air_rt_w1d_zc_hash_kernels() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_zc_sha256_raw",
            vec![
                vec![sym("mp"), sym("i64")],
                vec![sym("mlen"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("ocap"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("mp"), sym("mlen"), 1073741824, 0], 0],
                    vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("op"), sym("ocap"), 1073741824, 1], 0],
                    vec![sym("<"), sym("ocap"), 32]
                ],
                vec![sym("ret"), -1]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("op"), sym("mp")],
                    vec![sym("!="), vec![sym("call"), "rt_zc_overlaps", sym("op"), 32, sym("mp"), sym("mlen")], 0]
                ],
                vec![sym("ret"), -1]
            ],
            vec![sym("call-void"), "rt_sha256_raw", sym("mp"), sym("mlen"), sym("op")],
            vec![sym("ret"), 32]
        ],
        vec![
            sym("routine"),
            "rt_zc_hmac_sha256_raw",
            vec![
                vec![sym("kp"), sym("i64")],
                vec![sym("klen"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("mlen"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("ocap"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("kp"), sym("klen"), 1073741824, 0], 0],
                    vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("mp"), sym("mlen"), 1073741824, 0], 0],
                    vec![sym("!="), vec![sym("call"), "rt_zc_span_bad", sym("op"), sym("ocap"), 1073741824, 1], 0],
                    vec![sym("<"), sym("ocap"), 32]
                ],
                vec![sym("ret"), -1]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("op"), sym("mp")],
                        vec![sym("!="), vec![sym("call"), "rt_zc_overlaps", sym("op"), 32, sym("mp"), sym("mlen")], 0]
                    ],
                    vec![sym("!="), vec![sym("call"), "rt_zc_overlaps", sym("op"), 32, sym("kp"), sym("klen")], 0]
                ],
                vec![sym("ret"), -1]
            ],
            vec![
                sym("call-void"),
                "rt_hmac_sha256_raw",
                sym("kp"),
                sym("klen"),
                sym("mp"),
                sym("mlen"),
                sym("op")
            ],
            vec![sym("ret"), 32]
        ]
    ]
}

/// Boxed !ffi fallback helpers and hash wrappers (`rt_ffi_zc_sha256`, `rt_ffi_zc_hmac_sha256`), with Tier-1 sandbox -3
/// denial and live Wasm32 linear-memory bounds validation.
// local
fn xa_air_rt_w1d_zc_ffi_hash_wrappers() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_zc_wasm_span_ok",
            vec![vec![sym("p"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("wasm32"),
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym(">"), sym("n"), 1073741824]],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("top"), sym("i64"), vec![sym("shl"), vec![sym("call"), "rt_wasm_memory_size"], 16]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("n"), 0],
                            vec![sym("ret"), vec![sym("if"), vec![sym("u<="), sym("p"), sym("top")], 1, 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("p"), 0],
                                vec![sym("u>"), sym("p"), sym("top")],
                                vec![sym("u>"), sym("n"), vec![sym("-"), sym("top"), sym("p")]]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![sym("ret"), 1]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), 1]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_zc_pack2",
            vec![
                vec![sym("args"), sym("ptr")],
                vec![sym("off"), sym("i64")],
                vec![sym("pv"), sym("val")],
                vec![sym("nv"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![sym("store"), sym("i64"), sym("args"), sym("off"), sym("p")],
                vec![sym("store"), sym("i64"), sym("args"), vec![sym("+"), sym("off"), 8], sym("n")],
                vec![sym("tailcall"), "rt_ffi_zc_wasm_span_ok", sym("p"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_zc_sha256",
            vec![
                vec![sym("mp"), sym("val")],
                vec![sym("ml"), sym("val")],
                vec![sym("op"), sym("val")],
                vec![sym("oc"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("m"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("mp")]],
                    vec![sym("mn"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("ml")]],
                    vec![sym("o"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("op")]],
                    vec![sym("on"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("oc")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_wasm_span_ok", sym("m"), sym("mn")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_wasm_span_ok", sym("o"), sym("on")], 0]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![sym("call"), "rt_zc_sha256_raw", sym("m"), sym("mn"), sym("o"), sym("on")]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_zc_hmac_sha256",
            vec![
                vec![sym("kp"), sym("val")],
                vec![sym("kl"), sym("val")],
                vec![sym("mp"), sym("val")],
                vec![sym("ml"), sym("val")],
                vec![sym("op"), sym("val")],
                vec![sym("oc"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("k"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("kp")]],
                    vec![sym("kn"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("kl")]],
                    vec![sym("m"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("mp")]],
                    vec![sym("mn"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("ml")]],
                    vec![sym("o"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("op")]],
                    vec![sym("on"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("oc")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_wasm_span_ok", sym("k"), sym("kn")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_wasm_span_ok", sym("m"), sym("mn")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_wasm_span_ok", sym("o"), sym("on")], 0]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("call"),
                                "rt_zc_hmac_sha256_raw",
                                sym("k"),
                                sym("kn"),
                                sym("m"),
                                sym("mn"),
                                sym("o"),
                                sym("on")
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ]
    ]
}

/// Boxed !ffi fallback wrappers for the 6 zero-copy 12-arg AEAD builtins (per-algorithm direct dispatch for shaking).
// local
fn xa_air_rt_w1d_zc_ffi_aead_wrappers() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_zc_aes128_gcm_seal",
            vec![
                vec![sym("kp"), sym("val")],
                vec![sym("kl"), sym("val")],
                vec![sym("np"), sym("val")],
                vec![sym("nl"), sym("val")],
                vec![sym("ap"), sym("val")],
                vec![sym("al"), sym("val")],
                vec![sym("sp"), sym("val")],
                vec![sym("sl"), sym("val")],
                vec![sym("dp"), sym("val")],
                vec![sym("dc"), sym("val")],
                vec![sym("tp"), sym("val")],
                vec![sym("tl"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("args"), sym("ptr"), vec![sym("alloca"), 96]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 0, sym("kp"), sym("kl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 16, sym("np"), sym("nl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 32, sym("ap"), sym("al")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 48, sym("sp"), sym("sl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 64, sym("dp"), sym("dc")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 80, sym("tp"), sym("tl")], 0]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_zc_aes128_gcm_seal_ctx", sym("args")]]],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_zc_aes128_gcm_open",
            vec![
                vec![sym("kp"), sym("val")],
                vec![sym("kl"), sym("val")],
                vec![sym("np"), sym("val")],
                vec![sym("nl"), sym("val")],
                vec![sym("ap"), sym("val")],
                vec![sym("al"), sym("val")],
                vec![sym("sp"), sym("val")],
                vec![sym("sl"), sym("val")],
                vec![sym("tp"), sym("val")],
                vec![sym("tl"), sym("val")],
                vec![sym("dp"), sym("val")],
                vec![sym("dc"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("args"), sym("ptr"), vec![sym("alloca"), 96]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 0, sym("kp"), sym("kl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 16, sym("np"), sym("nl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 32, sym("ap"), sym("al")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 48, sym("sp"), sym("sl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 64, sym("tp"), sym("tl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 80, sym("dp"), sym("dc")], 0]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_zc_aes128_gcm_open_ctx", sym("args")]]],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_zc_aes256_gcm_seal",
            vec![
                vec![sym("kp"), sym("val")],
                vec![sym("kl"), sym("val")],
                vec![sym("np"), sym("val")],
                vec![sym("nl"), sym("val")],
                vec![sym("ap"), sym("val")],
                vec![sym("al"), sym("val")],
                vec![sym("sp"), sym("val")],
                vec![sym("sl"), sym("val")],
                vec![sym("dp"), sym("val")],
                vec![sym("dc"), sym("val")],
                vec![sym("tp"), sym("val")],
                vec![sym("tl"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("args"), sym("ptr"), vec![sym("alloca"), 96]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 0, sym("kp"), sym("kl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 16, sym("np"), sym("nl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 32, sym("ap"), sym("al")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 48, sym("sp"), sym("sl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 64, sym("dp"), sym("dc")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 80, sym("tp"), sym("tl")], 0]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_zc_aes256_gcm_seal_ctx", sym("args")]]],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_zc_aes256_gcm_open",
            vec![
                vec![sym("kp"), sym("val")],
                vec![sym("kl"), sym("val")],
                vec![sym("np"), sym("val")],
                vec![sym("nl"), sym("val")],
                vec![sym("ap"), sym("val")],
                vec![sym("al"), sym("val")],
                vec![sym("sp"), sym("val")],
                vec![sym("sl"), sym("val")],
                vec![sym("tp"), sym("val")],
                vec![sym("tl"), sym("val")],
                vec![sym("dp"), sym("val")],
                vec![sym("dc"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("args"), sym("ptr"), vec![sym("alloca"), 96]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 0, sym("kp"), sym("kl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 16, sym("np"), sym("nl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 32, sym("ap"), sym("al")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 48, sym("sp"), sym("sl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 64, sym("tp"), sym("tl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 80, sym("dp"), sym("dc")], 0]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_zc_aes256_gcm_open_ctx", sym("args")]]],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_zc_chacha20_poly1305_seal",
            vec![
                vec![sym("kp"), sym("val")],
                vec![sym("kl"), sym("val")],
                vec![sym("np"), sym("val")],
                vec![sym("nl"), sym("val")],
                vec![sym("ap"), sym("val")],
                vec![sym("al"), sym("val")],
                vec![sym("sp"), sym("val")],
                vec![sym("sl"), sym("val")],
                vec![sym("dp"), sym("val")],
                vec![sym("dc"), sym("val")],
                vec![sym("tp"), sym("val")],
                vec![sym("tl"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("args"), sym("ptr"), vec![sym("alloca"), 96]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 0, sym("kp"), sym("kl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 16, sym("np"), sym("nl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 32, sym("ap"), sym("al")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 48, sym("sp"), sym("sl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 64, sym("dp"), sym("dc")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 80, sym("tp"), sym("tl")], 0]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_zc_chacha20_poly1305_seal_ctx", sym("args")]]],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_zc_chacha20_poly1305_open",
            vec![
                vec![sym("kp"), sym("val")],
                vec![sym("kl"), sym("val")],
                vec![sym("np"), sym("val")],
                vec![sym("nl"), sym("val")],
                vec![sym("ap"), sym("val")],
                vec![sym("al"), sym("val")],
                vec![sym("sp"), sym("val")],
                vec![sym("sl"), sym("val")],
                vec![sym("tp"), sym("val")],
                vec![sym("tl"), sym("val")],
                vec![sym("dp"), sym("val")],
                vec![sym("dc"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("args"), sym("ptr"), vec![sym("alloca"), 96]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 0, sym("kp"), sym("kl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 16, sym("np"), sym("nl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 32, sym("ap"), sym("al")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 48, sym("sp"), sym("sl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 64, sym("tp"), sym("tl")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_ffi_zc_pack2", sym("args"), 80, sym("dp"), sym("dc")], 0]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_zc_chacha20_poly1305_open_ctx", sym("args")]]],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ]
    ]
}

/// Exported Wave 1 Data zero-copy borrowed-buffer crypto and lazy HW probe routines.
pub fn xa_air_rt_w1d_zc_crypto_routines() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            xa_air_rt_w1d_zc_hw_probes(),
            xa_air_rt_w1d_zc_helpers(),
            xa_air_rt_w1d_zc_gcm_kernels(),
            xa_air_rt_w1d_zc_chacha_kernels(),
            xa_air_rt_w1d_zc_hash_kernels(),
            xa_air_rt_w1d_zc_ffi_hash_wrappers(),
            xa_air_rt_w1d_zc_ffi_aead_wrappers()
        ]
    )
}

/// Runtime symbols rooted and exported by the zero-copy crypto verification `.o` emitter.
// local
fn xa_air_rt_w1d_zc_test_roots() -> Val {
    vec![
        "rt_zc_aes128_gcm_seal_ctx",
        "rt_zc_aes128_gcm_open_ctx",
        "rt_zc_aes256_gcm_seal_ctx",
        "rt_zc_aes256_gcm_open_ctx",
        "rt_zc_chacha20_poly1305_seal_ctx",
        "rt_zc_chacha20_poly1305_open_ctx",
        "rt_zc_sha256_raw",
        "rt_zc_hmac_sha256_raw",
        "rt_zc_zero_bytes",
        "rt_w1d_aead_hw_flags",
        "rt_w1d_sha256_hw_flag",
        "rt_w1d_aead_tag_eq"
    ]
}

/// Emit a standalone verified x86-64 ELF64 `.o` containing only the `rt_zc_*` no-TC call tree and HW leaves.
// local
// !caps: (!io !fs-rw)
fn xa_air_rt_w1d_zc_emit_x64(td: Val, lmod: Val, rt_lmap: Val, cmod1: Val, o2_p: Val, out_path: Val) -> Val {
    let cr = xa_be_x64_compile_mod_full_opts(lmod, rt_lmap, cmod1, (!al_truthy(&(o2_p))), true, true, true);
    let _chk = if al_truthy(&(xa_air_err_p(cr))) {
        panic!("{}", concat("zc-emit-x64: ", tail(cr).to_string()))
    } else {
        true
    };
    let irs = head(tail(cr));
    let cmod2 = head(tail(tail(cr)));
    let hw_ir = xa_append_fast(
        xa_rt_aead_x64_ir(),
        xa_append_fast(
            reverse(xa_air_m4b_tramp_shani_only_ir(None)),
            reverse(xa_rt_x64_detect_sse41_onto(None))
        )
    );
    let code = xa_norm_insts(xa_append_fast(hw_ir, xa_obj_flatten_irs_rev(irs, None)));
    let rtd = reverse(
        xa_asm(
            xa_rt_data_q(
                "rt_has_sse41",
                0,
                xa_rt_data_q("rt_has_sha_ni", 0, xa_rt_data_q("rt_cli_envp", 0, None))
            ),
            align16(),
            label("m4b_shani_shuf"),
            xa_rt_act_emit_u32s_onto(vec![66051, 67438087, 134810123, 202182159]),
            align16(),
            label("m4b_shani_k32"),
            xa_rt_act_emit_u32s_onto(xa_rt_act_sha_k_list()),
            align8()
        )
    );
    let dat = xa_norm_insts(xa_append_fast(rtd, xa_build_user_data(cmod2)));
    let gdefs = cons("rt_x64_detect_sha_ni", cons("rt_has_sha_ni", xa_air_rt_w1d_zc_test_roots()));
    let defs = xa_obj_x64_collect_defs(dat, xa_obj_x64_collect_defs(code, HashMap::new()));
    let exts = xa_obj_x64_collect_exts(code, defs, HashMap::new(), None);
    let bundle = xa_emit_x64_obj_bundle(code, dat, 0, gdefs, exts, vec![cons(sym("target"), td)]);
    xa_obj_write_file(out_path, xa_obj_elf_emit(bundle))
}

/// Emit a standalone verified AArch64 ELF64 or Apple Mach-O `.o` containing only the `rt_zc_*` no-TC call tree.
// local
// !caps: (!io !fs-rw)
fn xa_air_rt_w1d_zc_emit_a64(td: Val, lmod: Val, rt_lmap: Val, cmod1: Val, o2_p: Val, out_path: Val) -> Val {
    let cr = xa_be_a64_compile_mod_full_opts(lmod, rt_lmap, cmod1, (!al_truthy(&(o2_p))), true, true, true);
    let _chk = if al_truthy(&(xa_air_err_p(cr))) {
        panic!("{}", concat("zc-emit-a64: ", tail(cr).to_string()))
    } else {
        true
    };
    let irs = head(tail(cr));
    let cmod2 = head(tail(tail(cr)));
    let code = xa_append_fast(xa_be_a64_tramp_sb_raw_ir(None, true, None, None), xa_obj_flatten_irs_rev(irs, None));
    let udata = xa_be_a64_x86data_to_a64_loop(xa_build_user_data(cmod2), None);
    let refs = xa_obj_a64_collect_ref_lbls(udata, xa_obj_a64_collect_ref_lbls(code, HashMap::new()));
    let rtd = xa_obj_a64_shake_rt_data_loop(
        xa_be_a64_rt_data_globals_base_tgt(td, None),
        refs,
        None,
        None,
        None,
        None
    );
    let dat = xa_append_fast(rtd, udata);
    let gdefs = cons("rt_has_sha_ni", xa_air_rt_w1d_zc_test_roots());
    let bundle = xa_be_a64_emit_obj_bundle(code, dat, 0, gdefs, None, td, vec![cons(sym("lib-p"), true)]);
    xa_obj_write_file(
        out_path,
        if al_truthy(&(xa_tgt_apple_p(td))) {
            xa_obj_macho_emit(bundle)
        } else {
            xa_obj_elf_emit(bundle)
        }
    )
}

/// Shake `forms` to ONLY the transitive call tree of `roots` (zero GC/PAL/error roots), returning `(lmod . lmap)`.
// local
fn xa_air_rt_w1d_zc_shake_mod(td: Val, roots: Val) -> Val {
    let forms = xa_air_rt_full_merged_forms_for(td);
    let maps = xa_air_rt_raw_build_maps_and_lbls(
        forms,
        HashMap::new(),
        HashMap::new(),
        xa_air_rt_default_sigs(),
        None,
        HashMap::new()
    );
    let body_m = nth(0, maps);
    let alias_m = nth(1, maps);
    let sigs = nth(2, maps);
    let lmap = xa_air_rt_add_tramp_lbls(nth(4, maps));
    let visited = xa_air_rt_raw_worklist_indexed(
        roots,
        HashMap::new(),
        alias_m,
        body_m,
        td,
        xa_air_rt_bclo_table(),
        None
    );
    let kept = xa_air_rt_raw_filter_forms(forms, visited, None);
    let dr = xa_air_rt_split_mod_items(kept, None, None);
    let data = xa_air_rt_raw_live_data(head(dr), visited, None);
    let fns = xa_air_l_fix_effects_opts(xa_air_rt_lower_routines(tail(dr), td, sigs), true);
    cons(xa_air_mk_mod("xa_rt_zc_test", data, fns, vec!["privileged"]), lmap)
}

/// Compiler CLI entry (`--call xa-air-rt-w1d-zc-emit-test-obj-cli -- <target> <-O1|-O2> <out.o>`) for Wave 1 runtime tests.
// !caps: (!io !fs-rw)
pub fn xa_air_rt_w1d_zc_emit_test_obj_cli() -> Val {
    let args = xa_obj_cli_after_dd(sys_argv());
    let tname = head(args);
    let o2_p = (head(tail(args)) == "-O2");
    let out_path = nth(2, args);
    let td = xa_tgt_lookup(tname);
    let _tchk = (if td.is_none() { panic!("{}", concat("zc-emit: unknown target ", tname)) } else { true });
    let shk = xa_air_rt_w1d_zc_shake_mod(td, xa_air_rt_w1d_zc_test_roots());
    let lmod0 = head(shk);
    let lmodr = (if al_truthy(&(o2_p)) { xa_air_opt_l_mod(lmod0) } else { xa_air_ok(lmod0) });
    let lmod = if al_truthy(&(xa_air_err_p(lmodr))) {
        panic!("{}", concat("zc-emit opt: ", tail(lmodr).to_string()))
    } else {
        tail(lmodr)
    };
    let cmod0 = if al_truthy(&(o2_p)) {
        xa_cmod_set_o2(xa_cmod_new(), vec![true, None, None, None])
    } else {
        xa_cmod_new()
    };
    let cmod1 = xa_air_preintern_data_loop(xa_air_mod_data(lmod), cmod0);
    if al_truthy(&(xa_tgt_x64_p(td))) {
        xa_air_rt_w1d_zc_emit_x64(td, lmod, tail(shk), cmod1, o2_p, out_path);
    } else {
        xa_air_rt_w1d_zc_emit_a64(td, lmod, tail(shk), cmod1, o2_p, out_path);
    }
    0
}

/// True when AIR-L routine `afn` is a hand-emitted HW leaf stub (replaced by native asm at link time) to keep external
/// in CT dumps so `alien-ir-verify --ct-check --ct-rt` applies the audited HW leaf summaries instead of dummy `(ret 0)`.
// local
fn xa_air_rt_w1d_zc_hw_stub_p(afn: Val) -> Val {
    let nm = xa_air_fn_name(afn).to_string();
    al_or(
        xa_air_v_has_attr_p(xa_air_fn_attrs(afn), "a64-aead-hw"),
        || (
            (nm == "rt_aead_hw_probe") ||
            (
                (nm == "rt_aead_aes128_gcm_hw") ||
                (
                    (nm == "rt_aead_aes256_gcm_hw") ||
                    (
                        (nm == "rt_aead_chacha20_avx2") ||
                        ((nm == "rt_aead_chacha20_avx512") || (nm == "rt_sha256_blocks_shani"))
                    )
                )
            )
        )
    )
}

/// Filter out HW leaf stub functions from `fns` in order so CT dumps keep HW leaves external.
// local
fn xa_air_rt_w1d_zc_filter_stubs(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_air_rt_w1d_zc_hw_stub_p(head(fns)))) {
        xa_air_rt_w1d_zc_filter_stubs(tail(fns), acc)
    } else {
        xa_air_rt_w1d_zc_filter_stubs(tail(fns), cons(head(fns), acc))
    }
}

/// Compiler CLI entry (`--call xa-air-rt-w1d-zc-dump-mir-cli -- <target> <-O1|-O2> <out.airdump>`) dumping the exact
/// shaken `rt_zc_*` AIR-L and post-RA x86-64/AArch64 MIR for `alien-ir-verify --ct-check --ct-rt`.
// !caps: (!io !fs-rw !try)
pub fn xa_air_rt_w1d_zc_dump_mir_cli() -> Val {
    let args = xa_obj_cli_after_dd(sys_argv());
    let tname = head(args);
    let o2_p = (head(tail(args)) == "-O2");
    let out_path = nth(2, args);
    let td = xa_tgt_lookup(tname);
    let _tchk = (if td.is_none() { panic!("{}", concat("zc-dump: unknown target ", tname)) } else { true });
    let shk = xa_air_rt_w1d_zc_shake_mod(td, xa_air_rt_w1d_zc_test_roots());
    let lmod0 = head(shk);
    let lmod1 = xa_air_mk_mod(
        xa_air_mod_name(lmod0),
        xa_air_mod_data(lmod0),
        xa_air_rt_w1d_zc_filter_stubs(xa_air_mod_funcs(lmod0), None),
        xa_air_mod_attrs(lmod0)
    );
    let lmodr = (if al_truthy(&(o2_p)) { xa_air_opt_l_mod(lmod1) } else { xa_air_ok(lmod1) });
    let lmod = if al_truthy(&(xa_air_err_p(lmodr))) {
        panic!("{}", concat("zc-dump opt: ", tail(lmodr).to_string()))
    } else {
        tail(lmodr)
    };
    let vres = xa_air_verify_mod_opts(lmod, true);
    let _vchk = if (nth(0, vres)).is_none() {
        panic!("{}", concat("zc-dump verify: ", (nth(1, vres)).to_string()))
    } else {
        true
    };
    let cmod0 = if al_truthy(&(o2_p)) {
        xa_cmod_set_o2(xa_cmod_new(), vec![true, None, None, None])
    } else {
        xa_cmod_new()
    };
    let cmod1 = xa_air_preintern_data_loop(xa_air_mod_data(lmod), cmod0);
    let dm = xa_be_x64_build_data_map_loop(xa_air_mod_data(lmod), HashMap::new());
    let lfuncs = xa_air_mod_funcs(lmod);
    let lmap = tail(shk);
    let sl = xa_air_print_mod(lmod);
    let x64_p = xa_tgt_x64_p(td);
    let root = (if al_truthy(&(x64_p)) { xa_be_x64_mir_dump_root() } else { xa_be_a64_mir_dump_root() });
    let mstr = (if al_truthy(&(x64_p)) { (if al_truthy(&(o2_p)) { "\"rt-zc-o2\"" } else { "\"rt-zc-o1\"" }) } else { (if al_truthy(&(o2_p)) { "\"rt-zc-a64-o2\"" } else { "\"rt-zc-a64-o1\"" }) });
    let smir = if al_truthy(&(x64_p)) {
        xa_dump_air_mir_fns_loop(lfuncs, lmap, dm, cmod1, None, None, cons("(\n", None))
    } else {
        xa_dump_air_a64_fns_loop(
            lfuncs,
            lmap,
            dm,
            cmod1,
            xa_air_ra_target_a64(),
            HashMap::new(),
            None,
            cons("(\n", None)
        )
    };
    xa_dump_air_a64_write(
        out_path,
        vec![xa_cat5("(", root, " ", mstr, "\nnil\n"), sl, "\n", smir, ")\n"]
    );
    0
}

