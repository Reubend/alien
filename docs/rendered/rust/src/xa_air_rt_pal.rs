// [Alien pure view (rust) | 41 fns, 0 structs | 0 effectful]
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

/// Return the canonical PAL open-flag bit for the named flag (for cross-target translation).
pub fn xa_pal_open_flag_bit(name: Val) -> Val {
    if (name == "rdonly") {
        0
    } else if (name == "wronly") {
        1
    } else if (name == "rdwr") {
        2
    } else if (name == "creat") {
        4
    } else if (name == "trunc") {
        8
    } else if (name == "append") {
        16
    } else if (name == "nonblock") {
        32
    } else if (name == "cloexec") {
        64
    } else if (name == "nofollow") {
        128
    } else if (name == "directory") {
        256
    } else if (name == "excl") {
        512
    } else {
        -1
    }
}

/// Build a list of n zero bytes tail-recursively for static zero-initialized AIR data buffers.
pub fn xa_air_rt_pal_zeros(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_air_rt_pal_zeros((n - 1), cons(0, acc))
    }
}

/// Tail-recursively flatten a list of routine lists into one list in declaration order.
pub fn xa_air_rt_pal_concat_rev(groups: Val, acc: Val) -> Val {
    if groups.is_none() {
        acc
    } else {
        xa_air_rt_pal_concat_rev(tail(groups), xa_rev_prepend(head(groups), acc))
    }
}

/// Flatten PAL routine groups preserving declaration order.
pub fn xa_air_rt_pal_concat(groups: Val) -> Val {
    reverse(xa_air_rt_pal_concat_rev(groups, None))
}

/// Extract k little-endian bytes from an unsigned 64-bit integer for static table emission.
pub fn xa_air_rt_pal_u64_bytes(v: Val, k: Val, acc: Val) -> Val {
    if (k <= 0) {
        reverse(acc)
    } else {
        let q = al_div(v, 256);
        xa_air_rt_pal_u64_bytes(q, (k - 1), cons((v - (q * 256)), acc))
    }
}

/// Flatten a list of 64-bit unsigned words into contiguous little-endian raw bytes.
pub fn xa_air_rt_pal_u64s_bytes(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let bs = xa_air_rt_pal_u64_bytes(head(xs), 8, None);
        xa_air_rt_pal_u64s_bytes(tail(xs), xa_rev_prepend(bs, acc))
    }
}

/// Return static AIR data declarations for tracked perm slabs, --lib lifecycle and library-thread state, the Darwin
/// futex table, and FFI errors. Static zero-libc ELF builds never reference (or emit) the non-string PAL globals.
pub fn xa_air_rt_pal_data() -> Val {
    vec![
        vec![sym("data"), "rt_perm_chunk_head", "raw", 0],
        vec![sym("data"), "rt_lib_lifecycle_lock", "raw", 0],
        vec![sym("data"), "rt_lib_init_state", "raw", 0],
        vec![sym("data"), "rt_lib_err_active", "raw", 0],
        vec![sym("data"), "rt_lib_init_owner", "raw", 0],
        vec![sym("data"), "rt_lib_tc_count", "raw", 0],
        vec![sym("data"), "rt_mut_bytes_gen", "raw", 0],
        vec![sym("data"), "rt_lib_tc_key", "raw", 0],
        vec![sym("data"), "rt_lib_thr_live", "raw", 0],
        vec![sym("data"), "rt_lib_stopping", "raw", 0],
        vec![sym("data"), "rt_pool_stop", "raw", 0],
        vec![sym("data"), "rt_lib_orphan_msgs", "raw", 0],
        vec![sym("data"), "rt_has_fsgsbase", "raw", 0],
        vec![sym("data"), "rt_lib_pool_thr", "bytes", xa_air_rt_pal_zeros(128, None)],
        vec![sym("data"), "rt_lib_init_errbuf", "bytes", xa_air_rt_pal_zeros(256, None)],
        vec![sym("data"), "rt_pal_futex_table", "bytes", xa_air_rt_pal_zeros(8192, None)],
        vec![sym("data"), "rt_d_sym_t", "string", "t"],
        vec![sym("data"), "rt_d_pal_no_avx2", "string", "ALIEN_NO_AVX2"],
        vec![sym("data"), "rt_d_pal_no_fma3", "string", "ALIEN_FORCE_NO_FMA3"],
        vec![sym("data"), "rt_d_pal_no_sse42", "string", "ALIEN_NO_SSE42"],
        vec![sym("data"), "rt_d_pal_no_sse41", "string", "ALIEN_NO_SSE41"],
        vec![sym("data"), "rt_d_pal_no_avx512", "string", "ALIEN_NO_AVX512"],
        vec![sym("data"), "rt_d_pal_no_sha_ni", "string", "ALIEN_NO_SHA_NI"],
        vec![sym("data"), "rt_d_ffi_generic_err", "string", "Alien runtime error"],
        vec![sym("data"), "rt_d_ffi_null_ptr", "string", "FFI: null pointer\n"],
        vec![sym("data"), "rt_d_ffi_int_ovf", "string", "FFI: integer out of range\n"],
        vec![sym("data"), "rt_d_ffi_cstr_nul", "string", "FFI: string contains interior NUL byte\n"],
        vec![sym("data"), "rt_d_ffi_cstr_term", "string", "FFI: unterminated C string\n"],
        vec![sym("data"), "rt_d_ffi_oob", "string", "FFI: length or capacity out of bounds\n"],
        vec![sym("data"), "rt_d_ffi_not_u8v_or_str", "string", "FFI: expected u8-vec or str\n"],
        vec![sym("data"), "rt_d_ffi_ptr_ovf", "string", "FFI: pointer arithmetic overflow\n"],
        vec![
            sym("data"),
            "rt_d_ffi_state_thread",
            "string",
            "FFI: ffi-state-get/set requires main thread\n"
        ],
        vec![
            sym("data"),
            "rt_d_ffi_handle_thread",
            "string",
            "FFI: ffi-handle-* is not supported on ACR green actors or par-pool workers\n"
        ],
        vec![sym("data"), "rt_d_mb_revoked", "string", "mut-bytes: slice revoked after export-c return\n"],
        vec![sym("data"), "rt_d_mb_wrong_thr", "string", "mut-bytes: wrong thread\n"],
        vec![
            sym("data"),
            "rt_d_mb_cap",
            "string",
            "c-mut-bytes: too many active borrowed slices (max 64)\n"
        ],
        vec![sym("data"), "rt_d_ffi_bmi2_flags", "raw", vec![0, 0, 0, 0, 0, 0, 0, 0]],
        vec![sym("data"), "rt_d_lib_pagesz", "raw", vec![0, 0, 0, 0, 0, 0, 0, 0]],
        vec![sym("data"), "rt_d_pal_main_stk_top", "raw", vec![0, 0, 0, 0, 0, 0, 0, 0]],
        vec![
            sym("data"),
            "rt_d_pal_auxv_cache",
            "raw",
            vec![0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
        ],
        vec![
            sym("data"),
            "rt_d_pow10_16",
            "raw",
            xa_air_rt_pal_u64s_bytes(vec![
                4607182418800017408,
                4621819117588971520,
                4636737291354636288,
                4652007308841189376,
                4666723172467343360,
                4681608360884174848,
                4696837146684686336,
                4711630319722168320,
                4726483295884279808,
                4741671816366391296,
                4756540486875873280,
                4771362005757984768,
                4786511204640096256,
                4801453603149578240,
                4816244402031689728,
                4831355200913801216
            ], None)
        ],
        vec![sym("data"), "rt_d_lib_init_fail", "string", "alien_lib_init: initialization failed"],
        vec![
            sym("data"),
            "rt_d_lib_init_reent",
            "string",
            "alien_lib_init: re-entrant call during library initialization"
        ],
        vec![sym("data"), "rt_d_lib_attach_fail", "string", "alien_lib: thread TC attach failed"],
        vec![sym("data"), "rt_d_lib_stopping_msg", "string", "alien_lib: library is shutting down"],
        vec![sym("data"), "rt_d_lib_shutdown_msg", "string", "alien_lib: library has been shut down"]
    ]
}

/// Fast explicit-stack walk collecting deduplicated `call-ext*` C symbol names via direct pointer `eq` and a `!map`
/// seen set (zero `(str ...)`/`(sub ...)` allocations and zero O(N^2) list scans), preserving exact order.
// local
// !unique: seen: !map
fn xa_air_rt_pal_ext_walk(cur: Val, stk: Val, seen: HashMap<Val, Val>, acc: Val) -> Val {
    if (!pairp(cur)) {
        if stk.is_none() {
            acc
        } else {
            xa_air_rt_pal_ext_walk(head(stk), tail(stk), seen, acc)
        }
    } else if pairp(head(cur)) {
        let f = head(cur);
        let h = head(f);
        let ext_p = (
            pairp(tail(f)) &&
            (
                al_eq(h, sym("call-ext-raw")) ||
                (
                    al_eq(h, sym("call-ext-raw-void")) ||
                    (
                        al_eq(h, sym("call-ext")) ||
                        (
                            al_eq(h, sym("call-ext-void")) ||
                            (al_eq(h, sym("call-ext-ty")) || al_eq(h, sym("call-ext-raw-ty")))
                        )
                    )
                )
            )
        );
        let nm = (if (!al_truthy(&(ext_p))) { None } else { (if stringp(nth(1, f)) { nth(1, f) } else { (if (pairp(tail(tail(f))) && stringp(nth(2, f))) { nth(2, f) } else { None }) }) });
        let nstk = (if pairp(tail(cur)) { cons(tail(cur), stk) } else { stk });
        if (stringp(nm) && (!seen.contains_key(nm))) {
            xa_air_rt_pal_ext_walk(tail(f), nstk, map_put(seen, nm, true), cons(nm, acc))
        } else {
            xa_air_rt_pal_ext_walk((if symbolp(h) { tail(f) } else { f }), nstk, seen, acc)
        }
    } else {
        xa_air_rt_pal_ext_walk(tail(cur), stk, seen, acc)
    }
}

/// Seed `!map` seen-set from any pre-existing entries in `acc` for `xa-air-rt-pal-ext-names-loop`.
// local
// !unique: m: !map, -> !map
fn xa_air_rt_pal_seed_seen(xs: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if xs.is_none() {
        m
    } else {
        xa_air_rt_pal_seed_seen(tail(xs), map_put(m, head(xs), true))
    }
}

/// Collect every C symbol named by a call-ext form inside one PAL form tree (explicit worklist, zero recursion).
/// Untyped forms carry the symbol at index 1, the `-ty` variants at index 2 after the return type.
pub fn xa_air_rt_pal_ext_names_loop(stk: Val, acc: Val) -> Val {
    xa_air_rt_pal_ext_walk(stk, None, xa_air_rt_pal_seed_seen(acc, HashMap::new()), acc)
}

/// Return the deduplicated libc/libSystem symbols the runtime itself imports (every PAL call-ext target): the
/// complete set of legitimate non-user external references of a relocatable object, also reserved from export-c.
/// Pure foreign-memory FFI/scan routines contain no `call-ext` forms and are omitted here to avoid redundant expansion.
pub fn xa_air_rt_pal_import_names() -> Val {
    xa_air_rt_pal_ext_names_loop(xa_air_rt_pal_concat(vec![
        xa_air_rt_pal_vdso_resolver(),
        xa_air_rt_pal_vdso_clock(),
        xa_air_rt_pal_core_routines(),
        xa_air_rt_pal_fs_routines(),
        xa_air_rt_pal_sync_net_routines(),
        xa_air_rt_pal_compat_routines(),
        xa_air_rt_pal_mut_bytes_core(),
        xa_air_rt_pal_mut_bytes_write(),
        xa_air_rt_pal_lib_trim_routines(),
        xa_air_rt_pal_lib_routines()
    ]), None)
}

/// Probe FSGSBASE and translate PAL open flags to native flag bits.
// local
fn xa_air_rt_pal_core_open_flags() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_init_fsgsbase",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("x86-64-linux"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("hw2"), sym("i64"), vec![sym("call-ext-raw"), "getauxval", 0, 26]],
                            vec![
                                sym("p_no_avx"),
                                sym("i64"),
                                vec![
                                    sym("call-ext-raw"),
                                    "getenv",
                                    0,
                                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_avx2"]], 14]
                                ]
                            ],
                            vec![
                                sym("p_no_fma"),
                                sym("i64"),
                                vec![
                                    sym("call-ext-raw"),
                                    "getenv",
                                    0,
                                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_fma3"]], 14]
                                ]
                            ],
                            vec![
                                sym("p_no_sse"),
                                sym("i64"),
                                vec![
                                    sym("call-ext-raw"),
                                    "getenv",
                                    0,
                                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_sse42"]], 14]
                                ]
                            ],
                            vec![
                                sym("no_avx"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("p_no_avx"), 0],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_avx")], 0]
                                            ],
                                            49
                                        ],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_avx")], 1]
                                            ],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("no_fma"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("p_no_fma"), 0],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_fma")], 0]
                                            ],
                                            49
                                        ],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_fma")], 1]
                                            ],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("no_sse"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("p_no_sse"), 0],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_sse")], 0]
                                            ],
                                            49
                                        ],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_sse")], 1]
                                            ],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_fsgsbase"]],
                            0,
                            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("hw2"), 2], 0], 1, 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("no_sse"), 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sse42"]], 0, 2],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("no_avx"), 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sse42"]], 0, 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("no_avx"), 0], vec![sym("=="), sym("no_fma"), 0]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_x64_detect_avx2_fma"],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("p_no_512"),
                                            sym("i64"),
                                            vec![
                                                sym("call-ext-raw"),
                                                "getenv",
                                                0,
                                                vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_avx512"]], 14]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("p_no_512"), 0],
                                            vec![
                                                sym("!="),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_512")], 0]
                                                ],
                                                49
                                            ],
                                            vec![
                                                sym("!="),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_512")], 1]
                                                ],
                                                0
                                            ]
                                        ],
                                        vec![sym("call-void"), "rt_x64_detect_avx512vl_dq"]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("p_no_s41"),
                                    sym("i64"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "getenv",
                                        0,
                                        vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_sse41"]], 14]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("p_no_s41"), 0],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_s41")], 0]
                                        ],
                                        49
                                    ],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_s41")], 1]
                                        ],
                                        0
                                    ]
                                ],
                                vec![sym("call-void"), "rt_x64_detect_sse41"]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0, 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("p_no_sha"),
                                    sym("i64"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "getenv",
                                        0,
                                        vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_sha_ni"]], 14]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("p_no_sha"), 0],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_sha")], 0]
                                        ],
                                        49
                                    ],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_sha")], 1]
                                        ],
                                        0
                                    ]
                                ],
                                vec![sym("call-void"), "rt_x64_detect_sha_ni"]
                            ]
                        ],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("x86-64-linux-android"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("p_no_avx"),
                                sym("i64"),
                                vec![
                                    sym("call-ext-raw"),
                                    "getenv",
                                    0,
                                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_avx2"]], 14]
                                ]
                            ],
                            vec![
                                sym("p_no_fma"),
                                sym("i64"),
                                vec![
                                    sym("call-ext-raw"),
                                    "getenv",
                                    0,
                                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_fma3"]], 14]
                                ]
                            ],
                            vec![
                                sym("p_no_sse"),
                                sym("i64"),
                                vec![
                                    sym("call-ext-raw"),
                                    "getenv",
                                    0,
                                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_sse42"]], 14]
                                ]
                            ],
                            vec![
                                sym("no_avx"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("p_no_avx"), 0],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_avx")], 0]
                                            ],
                                            49
                                        ],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_avx")], 1]
                                            ],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("no_fma"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("p_no_fma"), 0],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_fma")], 0]
                                            ],
                                            49
                                        ],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_fma")], 1]
                                            ],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("no_sse"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("p_no_sse"), 0],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_sse")], 0]
                                            ],
                                            49
                                        ],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_sse")], 1]
                                            ],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("no_sse"), 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sse42"]], 0, 2],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("no_avx"), 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sse42"]], 0, 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("no_avx"), 0], vec![sym("=="), sym("no_fma"), 0]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_x64_detect_avx2_fma"],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("p_no_512"),
                                            sym("i64"),
                                            vec![
                                                sym("call-ext-raw"),
                                                "getenv",
                                                0,
                                                vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_avx512"]], 14]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("p_no_512"), 0],
                                            vec![
                                                sym("!="),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_512")], 0]
                                                ],
                                                49
                                            ],
                                            vec![
                                                sym("!="),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_512")], 1]
                                                ],
                                                0
                                            ]
                                        ],
                                        vec![sym("call-void"), "rt_x64_detect_avx512vl_dq"]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("p_no_s41"),
                                    sym("i64"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "getenv",
                                        0,
                                        vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_sse41"]], 14]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("p_no_s41"), 0],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_s41")], 0]
                                        ],
                                        49
                                    ],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_s41")], 1]
                                        ],
                                        0
                                    ]
                                ],
                                vec![sym("call-void"), "rt_x64_detect_sse41"]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0, 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("p_no_sha"),
                                    sym("i64"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "getenv",
                                        0,
                                        vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_sha_ni"]], 14]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("p_no_sha"), 0],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_sha")], 0]
                                        ],
                                        49
                                    ],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p_no_sha")], 1]
                                        ],
                                        0
                                    ]
                                ],
                                vec![sym("call-void"), "rt_x64_detect_sha_ni"]
                            ]
                        ],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_map_open_flags",
            vec![vec![sym("pal_flags"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("out"), sym("i64"), vec![sym("and"), sym("pal_flags"), 3]]],
                vec![
                    sym("impl"),
                    vec![
                        sym("apple"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 4], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 512]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 8], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 1024]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 16], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 32], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 4]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 64], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 16777216]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 128], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 256]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 256], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 1048576]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 512], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 2048]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 1024], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 131072]]
                        ]
                    ],
                    vec![
                        sym("aarch64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 4], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 64]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 8], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 512]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 16], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 1024]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 32], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 2048]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 64], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 524288]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 128], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 32768]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 256], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 16384]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 512], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 128]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 1024], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 256]]
                        ]
                    ],
                    vec![
                        sym("portable"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 4], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 64]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 8], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 512]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 16], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 1024]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 32], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 2048]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 64], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 524288]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 128], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 131072]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 256], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 65536]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 512], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 128]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pal_flags"), 1024], 0],
                            vec![sym("set!"), sym("out"), vec![sym("or"), sym("out"), 256]]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ]
    ]
}

/// Normalize host errno values for guarded and raw callers.
// local
fn xa_air_rt_pal_core_errno() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_map_os_errno",
            vec![vec![sym("e"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![sym("if"), vec![sym("<="), sym("e"), 0], vec![sym("ret"), 22]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 11], vec![sym("ret"), 35]],
                    vec![sym("if"), vec![sym("<"), sym("e"), 35], vec![sym("ret"), sym("e")]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 35], vec![sym("ret"), 11]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 36], vec![sym("ret"), 115]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 37], vec![sym("ret"), 114]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 38], vec![sym("ret"), 88]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 39], vec![sym("ret"), 89]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 40], vec![sym("ret"), 90]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 41], vec![sym("ret"), 91]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 42], vec![sym("ret"), 92]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 43], vec![sym("ret"), 93]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 44], vec![sym("ret"), 94]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 45], vec![sym("ret"), 95]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 47], vec![sym("ret"), 97]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 48], vec![sym("ret"), 98]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 49], vec![sym("ret"), 99]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 50], vec![sym("ret"), 100]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 51], vec![sym("ret"), 101]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 52], vec![sym("ret"), 102]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 53], vec![sym("ret"), 103]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 54], vec![sym("ret"), 104]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 55], vec![sym("ret"), 105]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 56], vec![sym("ret"), 106]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 57], vec![sym("ret"), 107]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 58], vec![sym("ret"), 108]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 59], vec![sym("ret"), 109]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 60], vec![sym("ret"), 110]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 61], vec![sym("ret"), 111]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 62], vec![sym("ret"), 40]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 63], vec![sym("ret"), 36]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 64], vec![sym("ret"), 112]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 65], vec![sym("ret"), 113]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 66], vec![sym("ret"), 39]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 69], vec![sym("ret"), 122]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 70], vec![sym("ret"), 116]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 77], vec![sym("ret"), 37]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 78], vec![sym("ret"), 38]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 84], vec![sym("ret"), 75]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 89], vec![sym("ret"), 125]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 90], vec![sym("ret"), 43]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 91], vec![sym("ret"), 42]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 92], vec![sym("ret"), 84]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 94], vec![sym("ret"), 74]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 96], vec![sym("ret"), 61]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 100], vec![sym("ret"), 71]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 101], vec![sym("ret"), 62]],
                    vec![sym("if"), vec![sym("=="), sym("e"), 102], vec![sym("ret"), 95]],
                    vec![sym("ret"), 5]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("if"), vec![sym("<="), sym("e"), 0], 22, sym("e")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_neg_errno",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("ep"), sym("i64"), vec![sym("call-ext-raw"), "__error", 0]]],
                        vec![sym("if"), vec![sym("=="), sym("ep"), 0], vec![sym("ret"), -22]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("e"),
                                    sym("i64"),
                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("ep")], 0]]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("e")]]]
                        ]
                    ]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("let"),
                        vec![vec![sym("ep"), sym("i64"), vec![sym("call-ext-raw"), "__errno", 0]]],
                        vec![sym("if"), vec![sym("=="), sym("ep"), 0], vec![sym("ret"), -22]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("e"),
                                    sym("i64"),
                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("ep")], 0]]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("if"), vec![sym("<="), sym("e"), 0], 22, sym("e")]]]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), -22]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_neg_errno_raw",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("ep"), sym("i64"), vec![sym("call-ext-raw"), "__error", 0]]],
                        vec![sym("if"), vec![sym("=="), sym("ep"), 0], vec![sym("ret"), -22]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("e"),
                                    sym("i64"),
                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("ep")], 0]]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("e")]]]
                        ]
                    ]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("let"),
                        vec![vec![sym("ep"), sym("i64"), vec![sym("call-ext-raw"), "__errno", 0]]],
                        vec![sym("if"), vec![sym("=="), sym("ep"), 0], vec![sym("ret"), -22]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("e"),
                                    sym("i64"),
                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("ep")], 0]]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("if"), vec![sym("<="), sym("e"), 0], 22, sym("e")]]]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), -22]]
            ]
        ]
    ]
}

/// Provide PAL mappings, page advice, protection, and JIT memory primitives.
// local
fn xa_air_rt_pal_core_memory() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_mmap_anon",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("call-ext-raw"), "mmap", 0, 0, sym("sz"), 3, 4098, -1, 0]]],
                        vec![sym("if"), vec![sym("=="), sym("m"), -1], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), sym("m")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("sz"), 3, 34, -1, 0]]],
                        vec![sym("ret"), sym("m")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_mmap_anon_raw",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("call-ext-raw"), "mmap", 0, 0, sym("sz"), 3, 4098, -1, 0]]],
                        vec![sym("if"), vec![sym("=="), sym("m"), -1], vec![sym("tailcall"), "rt_pal_neg_errno_raw"]],
                        vec![sym("ret"), sym("m")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("sz"), 3, 34, -1, 0]]],
                        vec![sym("ret"), sym("m")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_munmap",
            vec![vec![sym("addr"), sym("i64")], vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "munmap", 0, sym("addr"), sym("sz")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("munmap"), sym("addr"), sym("sz")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_munmap_raw",
            vec![vec![sym("addr"), sym("i64")], vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "munmap", 0, sym("addr"), sym("sz")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno_raw"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("munmap"), sym("addr"), sym("sz")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_mprotect",
            vec![vec![sym("addr"), sym("i64")], vec![sym("sz"), sym("i64")], vec![sym("prot"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "mprotect", 0, sym("addr"), sym("sz"), sym("prot")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("mprotect"), sym("addr"), sym("sz"), sym("prot")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_madvise",
            vec![vec![sym("addr"), sym("i64")], vec![sym("sz"), sym("i64")], vec![sym("advice"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("apple"), vec![sym("ret"), 0]],
                vec![sym("windows"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("madvise"), sym("addr"), sym("sz"), sym("advice")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_mlock",
            vec![vec![sym("addr"), sym("i64")], vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("apple"), vec![sym("ret"), -38]],
                vec![sym("windows"), vec![sym("ret"), -38]],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("mlock"), sym("addr"), sym("sz")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_mmap_file_ro",
            vec![vec![sym("fd"), sym("i64")], vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("call-ext-raw"), "mmap", 0, 0, sym("sz"), 1, 2, sym("fd"), 0]]],
                        vec![sym("if"), vec![sym("=="), sym("m"), -1], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), sym("m")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("mmap"), 0, sym("sz"), 1, 2, sym("fd"), 0]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_jit_wx",
            vec![vec![sym("write_p"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("darwin"),
                    vec![
                        sym("let"),
                        vec![vec![sym("prot_on"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("write_p"), 0], 0, 1]]],
                        vec![sym("call-ext-raw-void"), "pthread_jit_write_protect_np", 0, sym("prot_on")]
                    ]
                ],
                vec![sym("ios"), vec![sym("ret")]],
                vec![sym("ios-sim"), vec![sym("ret")]],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_jit_alloc",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("darwin"),
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("call-ext-raw"), "mmap", 0, 0, sym("sz"), 7, 6146, -1, 0]]],
                        vec![sym("if"), vec![sym("=="), sym("m"), -1], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), sym("m")]
                    ]
                ],
                vec![sym("ios"), vec![sym("ret"), -38]],
                vec![sym("ios-sim"), vec![sym("ret"), -38]],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("mmap"), 0, sym("sz"), 7, 34, -1, 0]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_jit_write_protect",
            vec![vec![sym("write_p"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("darwin"),
                    vec![
                        sym("let"),
                        vec![vec![sym("prot_on"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("write_p"), 0], 0, 1]]],
                        vec![sym("call-ext-raw-void"), "pthread_jit_write_protect_np", 0, sym("prot_on")]
                    ]
                ],
                vec![sym("ios"), vec![sym("ret")]],
                vec![sym("ios-sim"), vec![sym("ret")]],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_jit_icache_invalidate",
            vec![vec![sym("addr"), sym("i64")], vec![sym("sz"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("darwin"),
                    vec![sym("call-ext-raw-void"), "sys_icache_invalidate", 0, sym("addr"), sym("sz")]
                ],
                vec![sym("ios"), vec![sym("ret")]],
                vec![sym("ios-sim"), vec![sym("ret")]],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ]
    ]
}

/// Return PAL flag translation, 4-class error normalization, and memory management routines.
pub fn xa_air_rt_pal_core_routines() -> Val {
    let __th_1 = xa_air_rt_pal_core_memory();
    let __th_2 = xa_append_fast(xa_air_rt_pal_core_errno(), __th_1);
    xa_append_fast(xa_air_rt_pal_core_open_flags(), __th_2)
}

/// Provide basic thread creation, handle lookup, and joins.
// local
fn xa_air_rt_pal_sync_net_threads() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_thread_spawn",
            vec![
                vec![sym("fn_ptr"), sym("i64")],
                vec![sym("arg"), sym("i64")],
                vec![sym("out_tid"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "pthread_create", 0, sym("out_tid"), 0, sym("fn_ptr"), sym("arg")]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rc"), 0],
                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc")]]]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![sym("call"), "rt_clone_thread", sym("fn_ptr"), sym("arg"), sym("out_tid"), 0]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), sym("rc")]],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_spawn_thread",
            vec![
                vec![sym("entry"), sym("i64")],
                vec![sym("arg"), sym("i64")],
                vec![sym("sbase"), sym("i64")],
                vec![sym("ssz"), sym("i64")],
                vec![sym("tc"), sym("i64")],
                vec![sym("counted"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("static"),
                    vec![
                        sym("tailcall"),
                        "rt_clone_thread",
                        sym("entry"),
                        sym("arg"),
                        vec![sym("+"), sym("sbase"), vec![sym("-"), sym("ssz"), 16]],
                        sym("tc")
                    ]
                ],
                vec![
                    sym("linux"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("desc"), sym("i64"), vec![sym("+"), sym("sbase"), vec![sym("-"), sym("ssz"), 64]]],
                            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("desc")]],
                            vec![sym("attr_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 128]]],
                            vec![sym("hout_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                        ],
                        vec![sym("store"), sym("i64"), sym("dp"), 0, sym("entry")],
                        vec![sym("store"), sym("i64"), sym("dp"), 8, sym("arg")],
                        vec![sym("store"), sym("i64"), sym("dp"), 16, sym("tc")],
                        vec![sym("store"), sym("i64"), sym("dp"), 24, vec![sym("tc-load"), sym("ffi-host-gs")]],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("hout_i")], 0, 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("arc"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "pthread_attr_init", 0, sym("attr_i")]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("arc"), 0],
                                vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("arc")]]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("src"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![
                                                sym("call-ext-raw"),
                                                "pthread_attr_setstack",
                                                0,
                                                sym("attr_i"),
                                                vec![sym("+"), sym("sbase"), 4096],
                                                vec![sym("-"), sym("ssz"), 4160]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("src"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                                    vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("src")]]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("counted"), 0],
                            vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_thr_live"]], 0, 1]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("crc"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![
                                                sym("call-ext-raw"),
                                                "pthread_create",
                                                0,
                                                sym("hout_i"),
                                                sym("attr_i"),
                                                vec![sym("sym-addr"), "rt_thr_pthread_start"],
                                                sym("desc")
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("crc"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("counted"), 0],
                                        vec![
                                            sym("xadd"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_thr_live"]],
                                            0,
                                            -1
                                        ]
                                    ],
                                    vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("crc")]]]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hout_i")], 0]]
                        ]
                    ]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("hout_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                            vec![
                                sym("lib_p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("counted"), 0],
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("load-acq"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                                0
                                            ],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![sym("rc"), sym("i64"), 0]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("hout_i")], 0, 0],
                        vec![
                            sym("set!"),
                            sym("rc"),
                            vec![
                                sym("call"),
                                "rt_pal_thread_spawn_tc_opts",
                                sym("entry"),
                                sym("arg"),
                                sym("tc"),
                                sym("hout_i"),
                                sym("lib_p"),
                                sym("lib_p")
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), sym("rc")]],
                        vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hout_i")], 0]]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("tailcall"),
                        "rt_clone_thread",
                        sym("entry"),
                        sym("arg"),
                        vec![sym("+"), sym("sbase"), vec![sym("-"), sym("ssz"), 16]],
                        sym("tc")
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_thread_handle",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), vec![sym("sys"), sym("gettid")]]],
                vec![sym("linux"), vec![sym("ret"), vec![sym("call-ext-raw"), "pthread_self", 0]]],
                vec![
                    sym("apple"),
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                0
                            ],
                            0
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("or"), vec![sym("call-ext-raw"), "pthread_self", 0], vec![sym("shl"), 1, 63]]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                0
                            ],
                            0
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("or"), vec![sym("call-ext-raw"), "pthread_self", 0], vec![sym("shl"), 1, 63]]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("gettid")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_thread_tryjoin",
            vec![vec![sym("h"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), 0]],
                vec![
                    sym("linux"),
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "pthread_tryjoin_np", 0, sym("h"), 0]]
                            ],
                            0
                        ],
                        vec![sym("ret"), 1]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("portable"), vec![sym("ret"), 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_thread_join",
            vec![vec![sym("h"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("linux"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("h"), 0],
                        vec![sym("call-ext-raw-void"), "pthread_join", 0, sym("h"), 0]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("h"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-ext-raw-void"),
                                "pthread_join",
                                0,
                                vec![sym("and"), sym("h"), 9223372036854775807],
                                0
                            ],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("h"), 0],
                        vec![sym("call-ext-raw-void"), "pthread_join", 0, sym("h"), 0]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("apple"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("h"), 0],
                        vec![
                            sym("call-ext-raw-void"),
                            "pthread_join",
                            0,
                            vec![sym("and"), sym("h"), 9223372036854775807],
                            0
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ]
    ]
}

/// Provide pthread trampoline setup, teardown, and the fail-closed fallback.
// local
fn xa_air_rt_pal_sync_net_trampoline() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_pthread_trampoline_prep",
            vec![vec![sym("pkt"), sym("i64")], vec![sym("out_buf"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("pkt")]],
                            vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("out_buf")]],
                            vec![sym("entry_fn"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 0]],
                            vec![sym("arg"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 8]],
                            vec![sym("tc"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 16]]
                        ],
                        vec![sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                        vec![sym("store"), sym("i64"), sym("op"), 0, sym("entry_fn")],
                        vec![sym("store"), sym("i64"), sym("op"), 8, sym("arg")],
                        vec![sym("store"), sym("i64"), sym("op"), 16, sym("tc")],
                        vec![sym("store"), sym("i64"), sym("op"), 24, 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("slim"), sym("i64"), vec![sym("call"), "rt_pal_stack_limit_raw"]]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 504]],
                                0,
                                sym("slim")
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70072]], 0, 1],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                    0
                                ],
                                1
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("key"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                    ]
                                ],
                                vec![sym("call-ext-raw-void"), "pthread_setspecific", 0, sym("key"), sym("tc")],
                                vec![sym("store"), sym("i64"), sym("op"), 24, 1]
                            ]
                        ],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("pkt")]],
                            vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("out_buf")]],
                            vec![sym("entry_fn"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 0]],
                            vec![sym("arg"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 8]],
                            vec![sym("tc"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 16]]
                        ],
                        vec![sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                        vec![sym("store"), sym("i64"), sym("op"), 0, sym("entry_fn")],
                        vec![sym("store"), sym("i64"), sym("op"), 8, sym("arg")],
                        vec![sym("store"), sym("i64"), sym("op"), 16, sym("tc")],
                        vec![sym("store"), sym("i64"), sym("op"), 24, 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("slim"), sym("i64"), vec![sym("call"), "rt_pal_stack_limit_raw"]]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 504]],
                                0,
                                sym("slim")
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70072]], 0, 1],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                    0
                                ],
                                1
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("key"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                    ]
                                ],
                                vec![sym("call-ext-raw-void"), "pthread_setspecific", 0, sym("key"), sym("tc")],
                                vec![sym("store"), sym("i64"), sym("op"), 24, 1]
                            ]
                        ],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_pthread_trampoline_fini",
            vec![vec![sym("tls_bound"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("tls_bound"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("key"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                ]
                            ],
                            vec![sym("call-ext-raw-void"), "pthread_setspecific", 0, sym("key"), 0]
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("tls_bound"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("key"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                ]
                            ],
                            vec![sym("call-ext-raw-void"), "pthread_setspecific", 0, sym("key"), 0]
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_pthread_trampoline",
            vec![vec![sym("pkt"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("apple"), vec![sym("call-ext-raw-void"), "abort", 0], vec![sym("ret"), 0]],
                vec![sym("android"), vec![sym("call-ext-raw-void"), "abort", 0], vec![sym("ret"), 0]],
                vec![sym("portable"), vec![sym("ret"), 0]]
            ]
        ]
    ]
}

/// Start runtime threads with a thread context and optional join handle.
// local
fn xa_air_rt_pal_sync_net_spawn_tc() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_thread_spawn_tc_opts",
            vec![
                vec![sym("entry_fn"), sym("i64")],
                vec![sym("arg"), sym("i64")],
                vec![sym("tc"), sym("i64")],
                vec![sym("out_tid"), sym("i64")],
                vec![sym("joinable"), sym("i64")],
                vec![sym("counted"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("entry_fn"), vec![sym("sym-addr"), "rt_pal_pthread_trampoline_prep"]],
                            vec![sym("=="), sym("entry_fn"), vec![sym("sym-addr"), "rt_pal_pthread_trampoline_fini"]]
                        ],
                        vec![sym("ret"), -22]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("pkt"), sym("i64"), vec![sym("call-ext-raw"), "malloc", 0, 32]]],
                        vec![sym("if"), vec![sym("=="), sym("pkt"), 0], vec![sym("ret"), -12]],
                        vec![
                            sym("let"),
                            vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("pkt")]]],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, sym("entry_fn")],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("arg")],
                            vec![sym("store"), sym("i64"), sym("pp"), 16, sym("tc")],
                            vec![sym("store"), sym("i64"), sym("pp"), 24, 0]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("attr_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 64]]],
                                vec![
                                    sym("rc1"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "pthread_attr_init", 0, sym("attr_i")]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("rc1"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                                    vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc1")]]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("joinable"), 0],
                                vec![sym("call-ext-raw-void"), "pthread_attr_setdetachstate", 0, sym("attr_i"), 2]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rc2"),
                                        sym("i64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![
                                                sym("trunc"),
                                                sym("i32"),
                                                vec![sym("call-ext-raw"), "pthread_attr_setstacksize", 0, sym("attr_i"), 8388608]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("rc2"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                                        vec![sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                                        vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc2")]]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("counted"), 0],
                                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_thr_live"]], 0, 1]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("rc3"),
                                            sym("i64"),
                                            vec![
                                                sym("sext"),
                                                sym("i64"),
                                                vec![
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    vec![
                                                        sym("call-ext-raw"),
                                                        "pthread_create",
                                                        0,
                                                        sym("out_tid"),
                                                        sym("attr_i"),
                                                        vec![sym("sym-addr"), "rt_pal_pthread_trampoline"],
                                                        sym("pkt")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("rc3"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("counted"), 0],
                                                vec![
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_thr_live"]],
                                                    0,
                                                    -1
                                                ]
                                            ],
                                            vec![sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc3")]]]
                                        ]
                                    ],
                                    vec![sym("ret"), 0]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("entry_fn"), vec![sym("sym-addr"), "rt_pal_pthread_trampoline_prep"]],
                            vec![sym("=="), sym("entry_fn"), vec![sym("sym-addr"), "rt_pal_pthread_trampoline_fini"]]
                        ],
                        vec![sym("ret"), -22]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("pkt"), sym("i64"), vec![sym("call-ext-raw"), "malloc", 0, 32]]],
                        vec![sym("if"), vec![sym("=="), sym("pkt"), 0], vec![sym("ret"), -12]],
                        vec![
                            sym("let"),
                            vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("pkt")]]],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, sym("entry_fn")],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("arg")],
                            vec![sym("store"), sym("i64"), sym("pp"), 16, sym("tc")],
                            vec![sym("store"), sym("i64"), sym("pp"), 24, 0]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("attr_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 64]]],
                                vec![
                                    sym("rc1"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "pthread_attr_init", 0, sym("attr_i")]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("rc1"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                                    vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc1")]]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("joinable"), 0],
                                    vec![sym("!="), sym("entry_fn"), vec![sym("sym-addr"), "rt_pool_worker_entry"]]
                                ],
                                vec![sym("call-ext-raw-void"), "pthread_attr_setdetachstate", 0, sym("attr_i"), 1]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rc2"),
                                        sym("i64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![
                                                sym("trunc"),
                                                sym("i32"),
                                                vec![sym("call-ext-raw"), "pthread_attr_setstacksize", 0, sym("attr_i"), 8388608]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("rc2"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                                        vec![sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                                        vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc2")]]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("counted"), 0],
                                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_thr_live"]], 0, 1]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("rc3"),
                                            sym("i64"),
                                            vec![
                                                sym("sext"),
                                                sym("i64"),
                                                vec![
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    vec![
                                                        sym("call-ext-raw"),
                                                        "pthread_create",
                                                        0,
                                                        sym("out_tid"),
                                                        sym("attr_i"),
                                                        vec![sym("sym-addr"), "rt_pal_pthread_trampoline"],
                                                        sym("pkt")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("rc3"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("counted"), 0],
                                                vec![
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_thr_live"]],
                                                    0,
                                                    -1
                                                ]
                                            ],
                                            vec![sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc3")]]]
                                        ]
                                    ],
                                    vec![sym("ret"), 0]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), -38]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_thread_spawn_tc",
            vec![
                vec![sym("entry_fn"), sym("i64")],
                vec![sym("arg"), sym("i64")],
                vec![sym("tc"), sym("i64")],
                vec![sym("out_tid"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_pal_thread_spawn_tc_opts",
                sym("entry_fn"),
                sym("arg"),
                sym("tc"),
                sym("out_tid"),
                0,
                0
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_thread_spawn_tc_lib",
            vec![
                vec![sym("entry_fn"), sym("i64")],
                vec![sym("arg"), sym("i64")],
                vec![sym("tc"), sym("i64")],
                vec![sym("out_tid"), sym("i64")],
                vec![sym("counted"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                0
                            ],
                            0
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_pal_thread_spawn_tc_opts",
                            sym("entry_fn"),
                            sym("arg"),
                            sym("tc"),
                            sym("out_tid"),
                            1,
                            sym("counted")
                        ]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_pal_thread_spawn_tc_opts",
                        sym("entry_fn"),
                        sym("arg"),
                        sym("tc"),
                        sym("out_tid"),
                        0,
                        0
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), -38]]
            ]
        ]
    ]
}

/// Cache OS page size and initial main-stack VMA end from auxv once per process (never reset on shutdown).
// local
fn xa_air_rt_pal_sync_net_auxv() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_auxv_query",
            vec![vec![sym("want_top"), sym("i64")], vec![sym("fp"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), 0]],
                vec![sym("apple"), vec![sym("ret"), 0]],
                vec![sym("windows"), vec![sym("ret"), 0]],
                vec![
                    sym("x86-64-linux"),
                    vec![sym("if"), vec![sym("=="), sym("want_top"), 0], vec![sym("ret"), 4096]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("tp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_main_stk_top"]]]
                            ],
                            vec![sym("ctop"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("tp"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("!="), sym("ctop"), 0], vec![sym("=="), sym("want_top"), 2]],
                            vec![sym("ret"), sym("ctop")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("execfn"), sym("i64"), vec![sym("call-ext-raw"), "getauxval", 0, 31]]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("execfn"), 0],
                                vec![sym("progn"), vec![sym("store-rel"), sym("i64"), sym("tp"), 0, 1], vec![sym("ret"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("u>"), sym("execfn"), sym("fp")],
                                    vec![sym("u<"), vec![sym("-"), sym("execfn"), sym("fp")], 67108864]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("p"), sym("i64"), sym("execfn")], vec![sym("n"), sym("i64"), 0]],
                                    vec![
                                        sym("while"),
                                        vec![
                                            sym("and"),
                                            vec![sym("<"), sym("n"), 4096],
                                            vec![
                                                sym("!="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], 0]],
                                                0
                                            ]
                                        ],
                                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("n"), 4096],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("end"), sym("i64"), vec![sym("+"), sym("p"), 1]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("u<="), sym("end"), -4096],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("top"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("end"), 4095], -4096]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("u>"), sym("top"), sym("fp")],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("store-rel"), sym("i64"), sym("tp"), 0, sym("top")],
                                                            vec![sym("ret"), sym("top")]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_auxv_cache"]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("want_top"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("cpg"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("cp"), 0]]],
                                vec![sym("if"), vec![sym("!="), sym("cpg"), 0], vec![sym("ret"), sym("cpg")]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("ctop"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("cp"), 8]]],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("!="), sym("ctop"), 0], vec![sym("=="), sym("want_top"), 2]],
                                    vec![sym("ret"), sym("ctop")]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("pth"), sym("ptr"), vec![sym("alloca"), 16]],
                                vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 512]],
                                vec![sym("afd"), sym("i64"), -4],
                                vec![sym("have"), sym("i64"), 0],
                                vec![sym("pg"), sym("i64"), 4096],
                                vec![sym("execfn"), sym("i64"), 0],
                                vec![sym("done"), sym("i64"), 0]
                            ],
                            vec![sym("store"), sym("i32"), sym("pth"), 0, vec![sym("trunc"), sym("i32"), 1869770799]],
                            vec![sym("store"), sym("i32"), sym("pth"), 4, vec![sym("trunc"), sym("i32"), 1702047587]],
                            vec![sym("store"), sym("i32"), sym("pth"), 8, vec![sym("trunc"), sym("i32"), 1630496364]],
                            vec![sym("store"), sym("i32"), sym("pth"), 12, vec![sym("trunc"), sym("i32"), 7764085]],
                            vec![
                                sym("while"),
                                vec![sym("=="), sym("afd"), -4],
                                vec![
                                    sym("set!"),
                                    sym("afd"),
                                    vec![sym("sys"), sym("openat"), -100, vec![sym("ptr->i64"), sym("pth")], 524288, 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("afd"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("afd"), -24],
                                            vec![sym("!="), sym("afd"), -23],
                                            vec![sym("!="), sym("afd"), -12]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store-rel"), sym("i64"), sym("cp"), 0, 4096],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("want_top"), 0],
                                                vec![sym("store-rel"), sym("i64"), sym("cp"), 8, 1]
                                            ]
                                        ]
                                    ],
                                    vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("want_top"), 0], 4096, 0]]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("=="), sym("done"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("nr"),
                                            sym("i64"),
                                            vec![
                                                sym("sys"),
                                                sym("read"),
                                                sym("afd"),
                                                vec![sym("+"), vec![sym("ptr->i64"), sym("buf")], sym("have")],
                                                vec![sym("-"), 512, sym("have")]
                                            ]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("nr"), -4], vec![sym("continue")]],
                                    vec![sym("if"), vec![sym("<="), sym("nr"), 0], vec![sym("break")]],
                                    vec![sym("set!"), sym("have"), vec![sym("+"), sym("have"), sym("nr")]],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("off"), sym("i64"), 0]],
                                        vec![
                                            sym("while"),
                                            vec![sym("<="), vec![sym("+"), sym("off"), 16], sym("have")],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("ep"),
                                                        sym("ptr"),
                                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("ptr->i64"), sym("buf")], sym("off")]]
                                                    ],
                                                    vec![sym("at"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                                                    vec![sym("av"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]]
                                                ],
                                                vec![sym("if"), vec![sym("=="), sym("at"), 6], vec![sym("set!"), sym("pg"), sym("av")]],
                                                vec![sym("if"), vec![sym("=="), sym("at"), 31], vec![sym("set!"), sym("execfn"), sym("av")]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("at"), 0],
                                                    vec![sym("progn"), vec![sym("set!"), sym("done"), 1], vec![sym("break")]]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 16]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("done"), 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("rem"), sym("i64"), vec![sym("-"), sym("have"), sym("off")]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym(">"), sym("rem"), 0], vec![sym(">"), sym("off"), 0]],
                                                    vec![
                                                        sym("memcpy"),
                                                        sym("buf"),
                                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("ptr->i64"), sym("buf")], sym("off")]],
                                                        sym("rem")
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("have"), sym("rem")]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("sys-void"), sym("close"), sym("afd")],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("pg"), 4096],
                                    vec![sym(">"), sym("pg"), 65536],
                                    vec![sym("!="), vec![sym("and"), sym("pg"), vec![sym("-"), sym("pg"), 1]], 0]
                                ],
                                vec![sym("set!"), sym("pg"), 4096]
                            ],
                            vec![sym("store-rel"), sym("i64"), sym("cp"), 0, sym("pg")],
                            vec![sym("if"), vec![sym("=="), sym("want_top"), 0], vec![sym("ret"), sym("pg")]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("execfn"), 0],
                                vec![sym("progn"), vec![sym("store-rel"), sym("i64"), sym("cp"), 8, 1], vec![sym("ret"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("u>"), sym("execfn"), sym("fp")],
                                    vec![sym("u<"), vec![sym("-"), sym("execfn"), sym("fp")], 67108864]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("p"), sym("i64"), sym("execfn")], vec![sym("n"), sym("i64"), 0]],
                                    vec![
                                        sym("while"),
                                        vec![
                                            sym("and"),
                                            vec![sym("<"), sym("n"), 4096],
                                            vec![
                                                sym("!="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], 0]],
                                                0
                                            ]
                                        ],
                                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("n"), 4096],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("end"), sym("i64"), vec![sym("+"), sym("p"), 1]],
                                                vec![sym("pm"), sym("i64"), vec![sym("-"), sym("pg"), 1]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("u<="), sym("end"), vec![sym("-"), -1, sym("pm")]],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("top"),
                                                            sym("i64"),
                                                            vec![sym("and"), vec![sym("+"), sym("end"), sym("pm")], vec![sym("xor"), sym("pm"), -1]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("u>"), sym("top"), sym("fp")],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("store-rel"), sym("i64"), sym("cp"), 8, sym("top")],
                                                            vec![sym("ret"), sym("top")]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Expose thread identity, stack bounds, and scheduler yield.
// local
fn xa_air_rt_pal_sync_net_stack_and_yield() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_tid",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tid_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                            vec![
                                sym("_rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "pthread_threadid_np", 0, 0, sym("tid_i")]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tid_i")], 0]]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("gettid")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_stack_limit",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("self"), sym("i64"), vec![sym("call-ext-raw"), "pthread_self", 0]],
                            vec![sym("top"), sym("i64"), vec![sym("call-ext-raw"), "pthread_get_stackaddr_np", 0, sym("self")]],
                            vec![sym("sz"), sym("i64"), vec![sym("call-ext-raw"), "pthread_get_stacksize_np", 0, sym("self")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("u>"), sym("top"), sym("sz")], vec![sym("u>="), sym("sz"), 131072]],
                            vec![sym("ret"), vec![sym("+"), vec![sym("-"), sym("top"), sym("sz")], 65536]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("u>"), sym("top"), sym("sz")], vec![sym("u>="), sym("sz"), 32768]],
                            vec![
                                sym("ret"),
                                vec![sym("+"), vec![sym("-"), sym("top"), sym("sz")], vec![sym("shr"), sym("sz"), 1]]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("-"), vec![sym("fp-get")], 524288]]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("lim"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_main_stk_limit"]], 0]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("lim"), 0], vec![sym("ret"), sym("lim")]],
                        vec![sym("ret"), vec![sym("-"), vec![sym("fp-get")], 6291456]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_stack_limit_raw",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("static"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("lim"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_main_stk_limit"]], 0]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("lim"), 0], vec![sym("ret"), sym("lim")]],
                        vec![sym("ret"), vec![sym("-"), vec![sym("fp-get")], 524288]]
                    ]
                ],
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("fp"), sym("i64"), vec![sym("fp-get")]],
                            vec![sym("self"), sym("i64"), vec![sym("call-ext-raw"), "pthread_self", 0]],
                            vec![sym("top"), sym("i64"), vec![sym("call-ext-raw"), "pthread_get_stackaddr_np", 0, sym("self")]],
                            vec![sym("sz"), sym("i64"), vec![sym("call-ext-raw"), "pthread_get_stacksize_np", 0, sym("self")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("u>"), sym("top"), sym("sz")], vec![sym("!="), sym("sz"), 0]],
                            vec![
                                sym("let"),
                                vec![vec![sym("base"), sym("i64"), vec![sym("-"), sym("top"), sym("sz")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("u>"), sym("fp"), sym("base")], vec![sym("u<"), sym("fp"), sym("top")]],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("u>="), sym("sz"), 131072],
                                            vec![sym("ret"), vec![sym("+"), sym("base"), 65536]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("u>="), sym("sz"), 32768],
                                            vec![sym("ret"), vec![sym("+"), sym("base"), vec![sym("shr"), sym("sz"), 1]]]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), -1]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("-"), sym("fp"), 524288]]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("fp"), sym("i64"), vec![sym("fp-get")]],
                            vec![sym("ptop"), sym("i64"), vec![sym("call"), "rt_pal_auxv_query", 2, 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("ptop"), 0],
                                vec![
                                    sym("and"),
                                    vec![sym("u>"), sym("ptop"), 1],
                                    vec![sym("u<"), sym("fp"), sym("ptop")],
                                    vec![sym("u<"), vec![sym("-"), sym("ptop"), sym("fp")], 67108864]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("sys"), sym("gettid")], vec![sym("sys"), sym("getpid")]],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("rlim"), sym("ptr"), vec![sym("alloca"), 16]],
                                        vec![
                                            sym("rrc"),
                                            sym("i64"),
                                            vec![sym("sys"), sym("prlimit64"), 0, 3, 0, vec![sym("ptr->i64"), sym("rlim")]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("rrc"), 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("slim"),
                                                    sym("i64"),
                                                    vec![sym("and"), vec![sym("load"), sym("i64"), sym("rlim"), 0], -4096]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("and"), vec![sym("u>="), sym("slim"), 32768], vec![sym("u<="), sym("slim"), 67108864]],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("top"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("u>"), sym("ptop"), 1],
                                                                sym("ptop"),
                                                                vec![sym("call"), "rt_pal_auxv_query", 1, sym("fp")]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("and"), vec![sym("u>"), sym("top"), 1], vec![sym("u>"), sym("top"), sym("slim")]],
                                                        vec![
                                                            sym("let"),
                                                            vec![vec![sym("bot"), sym("i64"), vec![sym("-"), sym("top"), sym("slim")]]],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("and"), vec![sym("u<"), sym("fp"), sym("top")], vec![sym("u>"), sym("fp"), sym("bot")]],
                                                                vec![
                                                                    sym("ret"),
                                                                    vec![
                                                                        sym("+"),
                                                                        sym("bot"),
                                                                        vec![sym("if"), vec![sym("u>="), sym("slim"), 131072], 65536, vec![sym("shr"), sym("slim"), 1]]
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
                            sym("let*"),
                            vec![
                                vec![sym("attr_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 64]]],
                                vec![sym("addr_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                                vec![sym("sz_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                                vec![sym("self"), sym("i64"), vec![sym("call-ext-raw"), "pthread_self", 0]],
                                vec![
                                    sym("rc1"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![sym("call-ext-raw"), "pthread_getattr_np", 0, sym("self"), sym("attr_i")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("rc1"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("rc2"),
                                            sym("i64"),
                                            vec![
                                                sym("sext"),
                                                sym("i64"),
                                                vec![
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    vec![sym("call-ext-raw"), "pthread_attr_getstack", 0, sym("attr_i"), sym("addr_i"), sym("sz_i")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("rc2"), 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("base"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("addr_i")], 0]
                                                ],
                                                vec![sym("sz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sz_i")], 0]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("!="), sym("base"), 0],
                                                    vec![sym("u<="), sym("base"), vec![sym("-"), -1, sym("sz")]]
                                                ],
                                                vec![
                                                    sym("let*"),
                                                    vec![
                                                        vec![sym("end"), sym("i64"), vec![sym("+"), sym("base"), sym("sz")]],
                                                        vec![
                                                            sym("hi"),
                                                            sym("i64"),
                                                            vec![sym("if"), vec![sym("u<="), sym("end"), -4097], vec![sym("+"), sym("end"), 4096], -1]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("and"), vec![sym("u>"), sym("fp"), sym("base")], vec![sym("u<"), sym("fp"), sym("hi")]],
                                                        vec![
                                                            sym("progn"),
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("u>="), sym("sz"), 131072],
                                                                vec![sym("ret"), vec![sym("+"), sym("base"), 65536]]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("u>="), sym("sz"), 32768],
                                                                vec![sym("ret"), vec![sym("+"), sym("base"), vec![sym("shr"), sym("sz"), 1]]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("ret"), -1]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("-"), sym("fp"), 524288]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sched_yield",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("apple"), vec![sym("call-ext-raw-void"), "sched_yield", 0]],
                vec![sym("portable"), vec![sym("sys-void"), sym("sched_yield")]]
            ]
        ]
    ]
}

/// Provide futex setup, teardown, wait, and wake across native ABIs.
// local
fn xa_air_rt_pal_sync_net_futex() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_futex_table_init",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("base"), sym("i64"), vec![sym("sym-addr"), "rt_pal_futex_table"]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 64],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("b"), sym("i64"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("i"), 7]]],
                                    vec![
                                        sym("rc1"),
                                        sym("i64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "pthread_mutex_init", 0, sym("b"), 0]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("rc1"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("j"), sym("i64"), vec![sym("-"), sym("i"), 1]]],
                                            vec![
                                                sym("while"),
                                                vec![sym(">="), sym("j"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("bj"), sym("i64"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("j"), 7]]]],
                                                    vec![sym("call-ext-raw-void"), "pthread_cond_destroy", 0, vec![sym("+"), sym("bj"), 64]],
                                                    vec![sym("call-ext-raw-void"), "pthread_mutex_destroy", 0, sym("bj")],
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("bj"), 112]], 0, 0]
                                                ],
                                                vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), 1]]
                                            ]
                                        ],
                                        vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc1")]]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("rc2"),
                                            sym("i64"),
                                            vec![
                                                sym("sext"),
                                                sym("i64"),
                                                vec![
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    vec![sym("call-ext-raw"), "pthread_cond_init", 0, vec![sym("+"), sym("b"), 64], 0]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("rc2"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-ext-raw-void"), "pthread_mutex_destroy", 0, sym("b")],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("j"), sym("i64"), vec![sym("-"), sym("i"), 1]]],
                                                vec![
                                                    sym("while"),
                                                    vec![sym(">="), sym("j"), 0],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("bj"), sym("i64"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("j"), 7]]]],
                                                        vec![sym("call-ext-raw-void"), "pthread_cond_destroy", 0, vec![sym("+"), sym("bj"), 64]],
                                                        vec![sym("call-ext-raw-void"), "pthread_mutex_destroy", 0, sym("bj")],
                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("bj"), 112]], 0, 0]
                                                    ],
                                                    vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), 1]]
                                                ]
                                            ],
                                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc2")]]]
                                        ]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("b"), 112]], 0, 1]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_futex_table_destroy",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("base"), sym("i64"), vec![sym("sym-addr"), "rt_pal_futex_table"]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 64],
                            vec![
                                sym("let"),
                                vec![vec![sym("b"), sym("i64"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("i"), 7]]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("b"), 112]], 0],
                                        0
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-ext-raw-void"), "pthread_cond_destroy", 0, vec![sym("+"), sym("b"), 64]],
                                        vec![sym("call-ext-raw-void"), "pthread_mutex_destroy", 0, sym("b")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("b"), 112]], 0, 0]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_futex_wait",
            vec![
                vec![sym("addr"), sym("i64")],
                vec![sym("expected"), sym("i64")],
                vec![sym("timeout_ns"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("idx"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("addr"), 3], 63]],
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("sym-addr"), "rt_pal_futex_table"], vec![sym("shl"), sym("idx"), 7]]
                            ],
                            vec![
                                sym("rc_lk"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "pthread_mutex_lock", 0, sym("b")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rc_lk"), 0],
                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc_lk")]]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("cur"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("addr")], 0]
                                    ]
                                ],
                                vec![
                                    sym("exp32"),
                                    sym("i64"),
                                    vec![sym("sext"), sym("i64"), vec![sym("trunc"), sym("i32"), sym("expected")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("cur"), sym("exp32")],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-ext-raw-void"), "pthread_mutex_unlock", 0, sym("b")],
                                    vec![sym("ret"), -11]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("timeout_ns"), -1],
                            vec![
                                sym("progn"),
                                vec![sym("call-ext-raw-void"), "pthread_mutex_unlock", 0, sym("b")],
                                vec![sym("ret"), -22]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("rc_w"), sym("i64"), 0]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("timeout_ns"), -1],
                                vec![
                                    sym("set!"),
                                    sym("rc_w"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![sym("call-ext-raw"), "pthread_cond_wait", 0, vec![sym("+"), sym("b"), 64], sym("b")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("ts_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                                        vec![sym("ts"), sym("ptr"), vec![sym("i64->ptr"), sym("ts_i")]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("ts"), 0, vec![sym("sdiv"), sym("timeout_ns"), 1000000000]],
                                    vec![sym("store"), sym("i64"), sym("ts"), 8, vec![sym("srem"), sym("timeout_ns"), 1000000000]],
                                    vec![
                                        sym("set!"),
                                        sym("rc_w"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![
                                                sym("trunc"),
                                                sym("i32"),
                                                vec![
                                                    sym("call-ext-raw"),
                                                    "pthread_cond_timedwait_relative_np",
                                                    0,
                                                    vec![sym("+"), sym("b"), 64],
                                                    sym("b"),
                                                    sym("ts_i")
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("call-ext-raw-void"), "pthread_mutex_unlock", 0, sym("b")],
                            vec![sym("if"), vec![sym("=="), sym("rc_w"), 0], vec![sym("ret"), 0]],
                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc_w")]]]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("if"), vec![sym("<"), sym("timeout_ns"), -1], vec![sym("ret"), -22]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("timeout_ns"), -1],
                        vec![sym("ret"), vec![sym("sys"), sym("futex"), sym("addr"), 128, sym("expected"), 0, 0, 0]],
                        vec![
                            sym("let*"),
                            vec![vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]]],
                            vec![sym("store"), sym("i64"), sym("ts"), 0, vec![sym("sdiv"), sym("timeout_ns"), 1000000000]],
                            vec![sym("store"), sym("i64"), sym("ts"), 8, vec![sym("srem"), sym("timeout_ns"), 1000000000]],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("sys"),
                                    sym("futex"),
                                    sym("addr"),
                                    128,
                                    sym("expected"),
                                    vec![sym("ptr->i64"), sym("ts")],
                                    0,
                                    0
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_futex_wake",
            vec![vec![sym("addr"), sym("i64")], vec![sym("count"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("idx"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("addr"), 3], 63]],
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("sym-addr"), "rt_pal_futex_table"], vec![sym("shl"), sym("idx"), 7]]
                            ],
                            vec![
                                sym("rc_lk"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "pthread_mutex_lock", 0, sym("b")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rc_lk"), 0],
                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc_lk")]]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc_w"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![sym("call-ext-raw"), "pthread_cond_broadcast", 0, vec![sym("+"), sym("b"), 64]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("call-ext-raw-void"), "pthread_mutex_unlock", 0, sym("b")],
                            vec![sym("if"), vec![sym("=="), sym("rc_w"), 0], vec![sym("ret"), 0]],
                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc_w")]]]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("futex"), sym("addr"), 129, sym("count"), 0, 0, 0]]
                ]
            ]
        ]
    ]
}

/// Translate socket address buffers between the PAL and Darwin layouts.
// local
fn xa_air_rt_pal_sync_net_sockaddr() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_sockaddr_to_darwin",
            vec![vec![sym("src"), sym("i64")], vec![sym("slen"), sym("i64")], vec![sym("dst"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("src"), 0],
                    vec![sym("<"), sym("slen"), 2],
                    vec![sym(">"), sym("slen"), 128]
                ],
                vec![sym("ret"), sym("src")]
            ],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), sym("dst")],
                vec![sym("i64->ptr"), sym("src")],
                sym("slen")
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("b0"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("dst")], 0]]
                    ],
                    vec![
                        sym("b1"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("dst")], 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("b1"), 0],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("b0"), 1], vec![sym("=="), sym("b0"), 2]],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("dst")],
                                0,
                                vec![
                                    sym("trunc"),
                                    sym("i8"),
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("=="), sym("b0"), 1], vec![sym(">"), sym("slen"), 106]],
                                        106,
                                        sym("slen")
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("dst")],
                                1,
                                vec![sym("trunc"), sym("i8"), sym("b0")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("b0"), 10],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("dst")],
                                    0,
                                    vec![sym("trunc"), sym("i8"), sym("slen")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("dst")],
                                    1,
                                    vec![sym("trunc"), sym("i8"), 30]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), sym("dst")]
        ],
        vec![
            sym("routine"),
            "rt_pal_sun_path_too_long",
            vec![vec![sym("sa"), sym("i64")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("sa"), 0], vec![sym("<"), sym("slen"), 3]],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("sa")], 0]],
                    1
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), 0], vec![sym("lim"), sym("i64"), vec![sym("-"), sym("slen"), 2]]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("n"), sym("lim")],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("sa"), 2]], sym("n")]
                            ],
                            0
                        ],
                        vec![sym("break")]
                    ],
                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                ],
                vec![sym("ret"), vec![sym("if"), vec![sym(">"), sym("n"), 103], 1, 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sockaddr_len_darwin",
            vec![vec![sym("sa"), sym("i64")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("sa"), 0], vec![sym("<"), sym("slen"), 2]],
                vec![sym("ret"), sym("slen")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![
                        sym("=="),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa")], 1]],
                        1
                    ],
                    vec![sym(">"), sym("slen"), 106]
                ],
                vec![sym("ret"), 106]
            ],
            vec![sym("ret"), sym("slen")]
        ],
        vec![
            sym("routine"),
            "rt_pal_sockaddr_from_darwin",
            vec![vec![sym("addr"), sym("i64")], vec![sym("addrlen_ptr"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("=="), sym("addr"), 0], vec![sym("ret")]],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("addrlen_ptr"), 0],
                    vec![
                        sym("<"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("addrlen_ptr")], 0]
                        ],
                        2
                    ]
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("fam"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("addr")], 1]]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("fam"), 30], vec![sym("set!"), sym("fam"), 10]],
                vec![
                    sym("store"),
                    sym("i16"),
                    vec![sym("i64->ptr"), sym("addr")],
                    0,
                    vec![sym("trunc"), sym("i16"), sym("fam")]
                ]
            ],
            vec![sym("ret")]
        ]
    ]
}

/// Provide socket creation and connection setup on each native ABI.
// local
fn xa_air_rt_pal_sync_net_connections() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_socket",
            vec![
                vec![sym("domain"), sym("i64")],
                vec![sym("stype"), sym("i64")],
                vec![sym("proto"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ddom"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("=="), sym("domain"), 10], 30, sym("domain")]
                            ],
                            vec![sym("base_ty"), sym("i64"), vec![sym("and"), sym("stype"), 255]],
                            vec![sym("want_nb"), sym("b1"), vec![sym("!="), vec![sym("and"), sym("stype"), 2048], 0]],
                            vec![sym("want_ce"), sym("b1"), vec![sym("!="), vec![sym("and"), sym("stype"), 524288], 0]],
                            vec![
                                sym("fd"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "socket", 0, sym("ddom"), sym("base_ty"), sym("proto")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![
                            sym("let"),
                            vec![vec![sym("one_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("one_i")],
                                0,
                                vec![sym("trunc"), sym("i32"), 1]
                            ],
                            vec![sym("call-ext-raw-void"), "setsockopt", 0, sym("fd"), 65535, 4130, sym("one_i"), 4]
                        ],
                        vec![sym("if"), sym("want_ce"), vec![sym("call-void"), "rt_pal_fcntl_cloexec", sym("fd")]],
                        vec![sym("if"), sym("want_nb"), vec![sym("call-void"), "rt_pal_fcntl_nonblock", sym("fd"), 1]],
                        vec![sym("ret"), sym("fd")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("socket"), sym("domain"), sym("stype"), sym("proto")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_bind",
            vec![vec![sym("fd"), sym("i64")], vec![sym("addr"), sym("i64")], vec![sym("addrlen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("call"), "rt_pal_sun_path_too_long", sym("addr"), sym("addrlen")], 0],
                        vec![sym("ret"), -36]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 128]]],
                            vec![
                                sym("p"),
                                sym("i64"),
                                vec![sym("call"), "rt_pal_sockaddr_to_darwin", sym("addr"), sym("addrlen"), sym("sa_i")]
                            ],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![
                                            sym("call-ext-raw"),
                                            "bind",
                                            0,
                                            sym("fd"),
                                            sym("p"),
                                            vec![sym("call"), "rt_pal_sockaddr_len_darwin", sym("p"), sym("addrlen")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("bind"), sym("fd"), sym("addr"), sym("addrlen")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_listen",
            vec![vec![sym("fd"), sym("i64")], vec![sym("backlog"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "listen", 0, sym("fd"), sym("backlog")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("listen"), sym("fd"), sym("backlog")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_accept",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("addr"), sym("i64")],
                vec![sym("addrlen_ptr"), sym("i64")],
                vec![sym("flags"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cfd"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "accept", 0, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("cfd"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("call-void"), "rt_pal_sockaddr_from_darwin", sym("addr"), sym("addrlen_ptr")],
                        vec![sym("call-void"), "rt_pal_fcntl_cloexec", sym("cfd")],
                        vec![
                            sym("call-void"),
                            "rt_pal_fcntl_nonblock",
                            sym("cfd"),
                            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("flags"), 2048], 0], 1, 0]
                        ],
                        vec![sym("ret"), sym("cfd")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("ret"),
                        vec![sym("sys"), sym("accept4"), sym("fd"), sym("addr"), sym("addrlen_ptr"), sym("flags")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_connect",
            vec![vec![sym("fd"), sym("i64")], vec![sym("addr"), sym("i64")], vec![sym("addrlen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("call"), "rt_pal_sun_path_too_long", sym("addr"), sym("addrlen")], 0],
                        vec![sym("ret"), -36]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 128]]],
                            vec![
                                sym("p"),
                                sym("i64"),
                                vec![sym("call"), "rt_pal_sockaddr_to_darwin", sym("addr"), sym("addrlen"), sym("sa_i")]
                            ],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![
                                            sym("call-ext-raw"),
                                            "connect",
                                            0,
                                            sym("fd"),
                                            sym("p"),
                                            vec![sym("call"), "rt_pal_sockaddr_len_darwin", sym("p"), sym("addrlen")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("connect"), sym("fd"), sym("addr"), sym("addrlen")]]
                ]
            ]
        ]
    ]
}

/// Provide socket message I/O and map Darwin socket option numbers.
// local
fn xa_air_rt_pal_sync_net_messages() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_sendto",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("buf"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("flags"), sym("i64")],
                vec![sym("addr"), sym("i64")],
                vec![sym("addrlen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("call"), "rt_pal_sun_path_too_long", sym("addr"), sym("addrlen")], 0],
                        vec![sym("ret"), -36]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 128]]],
                            vec![
                                sym("p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("addr"), 0],
                                    vec![sym("call"), "rt_pal_sockaddr_to_darwin", sym("addr"), sym("addrlen"), sym("sa_i")],
                                    0
                                ]
                            ],
                            vec![sym("dfl0"), sym("i64"), vec![sym("and"), sym("flags"), -16449]],
                            vec![
                                sym("dfl"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("flags"), 64], 0],
                                    vec![sym("or"), sym("dfl0"), 128],
                                    sym("dfl0")
                                ]
                            ],
                            vec![
                                sym("dlen"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("p"), 0],
                                    vec![sym("call"), "rt_pal_sockaddr_len_darwin", sym("p"), sym("addrlen")],
                                    0
                                ]
                            ],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("call-ext-raw"),
                                    "sendto",
                                    0,
                                    sym("fd"),
                                    sym("buf"),
                                    sym("n"),
                                    sym("dfl"),
                                    sym("p"),
                                    sym("dlen")
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), sym("rc")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("ret"),
                        vec![
                            sym("sys"),
                            sym("sendto"),
                            sym("fd"),
                            sym("buf"),
                            sym("n"),
                            sym("flags"),
                            sym("addr"),
                            sym("addrlen")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sendmsg",
            vec![vec![sym("fd"), sym("i64")], vec![sym("mh"), sym("i64")], vec![sym("flags"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("dfl0"), sym("i64"), vec![sym("and"), sym("flags"), -16449]],
                            vec![
                                sym("dfl"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("flags"), 64], 0],
                                    vec![sym("or"), sym("dfl0"), 128],
                                    sym("dfl0")
                                ]
                            ],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![sym("call-ext-raw"), "sendmsg", 0, sym("fd"), sym("mh"), sym("dfl")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), sym("rc")]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), -38]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_recvfrom",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("buf"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("flags"), sym("i64")],
                vec![sym("addr"), sym("i64")],
                vec![sym("addrlen_ptr"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("dfl0"), sym("i64"), vec![sym("and"), sym("flags"), -65]],
                            vec![
                                sym("dfl"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("flags"), 64], 0],
                                    vec![sym("or"), sym("dfl0"), 128],
                                    sym("dfl0")
                                ]
                            ],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("call-ext-raw"),
                                    "recvfrom",
                                    0,
                                    sym("fd"),
                                    sym("buf"),
                                    sym("n"),
                                    sym("dfl"),
                                    sym("addr"),
                                    sym("addrlen_ptr")
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("call-void"), "rt_pal_sockaddr_from_darwin", sym("addr"), sym("addrlen_ptr")],
                        vec![sym("ret"), sym("rc")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("ret"),
                        vec![
                            sym("sys"),
                            sym("recvfrom"),
                            sym("fd"),
                            sym("buf"),
                            sym("n"),
                            sym("flags"),
                            sym("addr"),
                            sym("addrlen_ptr")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_darwin_so_opt",
            vec![vec![sym("optname"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("=="), sym("optname"), 1], vec![sym("ret"), 1]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 2], vec![sym("ret"), 4]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 3], vec![sym("ret"), 4104]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 4], vec![sym("ret"), 4103]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 5], vec![sym("ret"), 16]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 6], vec![sym("ret"), 32]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 7], vec![sym("ret"), 4097]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 8], vec![sym("ret"), 4098]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 9], vec![sym("ret"), 8]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 10], vec![sym("ret"), 256]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 13], vec![sym("ret"), 4224]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 15], vec![sym("ret"), 512]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 18], vec![sym("ret"), 4100]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 19], vec![sym("ret"), 4099]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 20], vec![sym("ret"), 4102]],
            vec![sym("if"), vec![sym("=="), sym("optname"), 21], vec![sym("ret"), 4101]],
            vec![sym("ret"), -1]
        ]
    ]
}

/// Provide socket option access, name queries, shutdown, and polling.
// local
fn xa_air_rt_pal_sync_net_options_and_poll() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_setsockopt",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("level"), sym("i64")],
                vec![sym("optname"), sym("i64")],
                vec![sym("optval"), sym("i64")],
                vec![sym("optlen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("dlvl"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("=="), sym("level"), 1], 65535, sym("level")]
                            ],
                            vec![
                                sym("dopt"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("level"), 1],
                                    vec![sym("call"), "rt_pal_darwin_so_opt", sym("optname")],
                                    sym("optname")
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("dopt"), 0], vec![sym("ret"), -92]],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("level"), 41], vec![sym("=="), sym("optname"), 26]],
                            vec![sym("set!"), sym("dopt"), 27]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![
                                                sym("call-ext-raw"),
                                                "setsockopt",
                                                0,
                                                sym("fd"),
                                                sym("dlvl"),
                                                sym("dopt"),
                                                sym("optval"),
                                                sym("optlen")
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("ret"),
                        vec![
                            sym("sys"),
                            sym("setsockopt"),
                            sym("fd"),
                            sym("level"),
                            sym("optname"),
                            sym("optval"),
                            sym("optlen")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_getsockopt",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("level"), sym("i64")],
                vec![sym("optname"), sym("i64")],
                vec![sym("optval"), sym("i64")],
                vec![sym("optlen_ptr"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("dlvl"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("=="), sym("level"), 1], 65535, sym("level")]
                            ],
                            vec![
                                sym("dopt"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("level"), 1],
                                    vec![sym("call"), "rt_pal_darwin_so_opt", sym("optname")],
                                    sym("optname")
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("dopt"), 0], vec![sym("ret"), -92]],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("level"), 41], vec![sym("=="), sym("optname"), 26]],
                            vec![sym("set!"), sym("dopt"), 27]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![
                                                sym("call-ext-raw"),
                                                "getsockopt",
                                                0,
                                                sym("fd"),
                                                sym("dlvl"),
                                                sym("dopt"),
                                                sym("optval"),
                                                sym("optlen_ptr")
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("ret"),
                        vec![
                            sym("sys"),
                            sym("getsockopt"),
                            sym("fd"),
                            sym("level"),
                            sym("optname"),
                            sym("optval"),
                            sym("optlen_ptr")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_getsockname",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("addr"), sym("i64")],
                vec![sym("addrlen_ptr"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), -38]],
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "getsockname", 0, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("call-void"), "rt_pal_sockaddr_from_darwin", sym("addr"), sym("addrlen_ptr")],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "getsockname", 0, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_getpeername",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("addr"), sym("i64")],
                vec![sym("addrlen_ptr"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), -38]],
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "getpeername", 0, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("call-void"), "rt_pal_sockaddr_from_darwin", sym("addr"), sym("addrlen_ptr")],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "getpeername", 0, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_shutdown",
            vec![vec![sym("fd"), sym("i64")], vec![sym("how"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "shutdown", 0, sym("fd"), sym("how")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("shutdown"), sym("fd"), sym("how")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_poll",
            vec![
                vec![sym("fds"), sym("i64")],
                vec![sym("nfds"), sym("i64")],
                vec![sym("timeout_ms"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "poll", 0, sym("fds"), sym("nfds"), sym("timeout_ms")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), sym("rc")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("timeout_ms"), 0],
                        vec![sym("ret"), vec![sym("sys"), sym("ppoll"), sym("fds"), sym("nfds"), 0, 0, 8]],
                        vec![
                            sym("let"),
                            vec![vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]]],
                            vec![sym("store"), sym("i64"), sym("ts"), 0, vec![sym("sdiv"), sym("timeout_ms"), 1000]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ts"),
                                8,
                                vec![sym("*"), vec![sym("srem"), sym("timeout_ms"), 1000], 1000000]
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("sys"), sym("ppoll"), sym("fds"), sym("nfds"), vec![sym("ptr->i64"), sym("ts")], 0, 8]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Return PAL threading, stack bounds, Darwin 64-bucket futex parking table, and socket routines.
pub fn xa_air_rt_pal_sync_net_routines() -> Val {
    let __th_1 = xa_air_rt_pal_sync_net_options_and_poll();
    let __th_2 = xa_append_fast(xa_air_rt_pal_sync_net_messages(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_pal_sync_net_connections(), __th_2);
    let __th_4 = xa_append_fast(xa_air_rt_pal_sync_net_sockaddr(), __th_3);
    let __th_5 = xa_append_fast(xa_air_rt_pal_sync_net_futex(), __th_4);
    let __th_6 = xa_append_fast(xa_air_rt_pal_sync_net_stack_and_yield(), __th_5);
    let __th_7 = xa_append_fast(xa_air_rt_pal_sync_net_auxv(), __th_6);
    let __th_8 = xa_append_fast(xa_air_rt_pal_sync_net_spawn_tc(), __th_7);
    let __th_9 = xa_append_fast(xa_air_rt_pal_sync_net_trampoline(), __th_8);
    xa_append_fast(xa_air_rt_pal_sync_net_threads(), __th_9)
}

/// Emit the cold stock Linux ELF64 vDSO resolver. Other targets never call these helpers.
// local
fn xa_air_rt_pal_vdso_resolver() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_vdso_ehdr",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("p"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_envp"]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("p"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0], 0],
                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 8]]
                ],
                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 8]],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), 64],
                        vec![
                            sym("let"),
                            vec![vec![sym("tag"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]]],
                            vec![sym("if"), vec![sym("=="), sym("tag"), 0], vec![sym("ret"), 0]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tag"), 33],
                                vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8]]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 16]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_vdso_copy",
            vec![vec![sym("dst"), sym("i64")], vec![sym("src"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("fds"), sym("ptr"), vec![sym("alloca"), 8]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("sys"), sym("pipe2"), vec![sym("ptr->i64"), sym("fds")], 524288], 0],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rd"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("fds"), 0]]
                        ],
                        vec![
                            sym("wr"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("fds"), 4]]
                        ],
                        vec![sym("got"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("sys"), sym("write"), sym("wr"), sym("src"), sym("n")], sym("n")],
                        vec![sym("set!"), sym("got"), vec![sym("sys"), sym("read"), sym("rd"), sym("dst"), sym("n")]]
                    ],
                    vec![sym("sys-void"), sym("close"), sym("wr")],
                    vec![sym("sys-void"), sym("close"), sym("rd")],
                    vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("got"), sym("n")], 1, 0]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_vdso_symbol",
            vec![
                vec![sym("page"), sym("i64")],
                vec![sym("dyn"), sym("i64")],
                vec![sym("dynsz"), sym("i64")],
                vec![sym("loadva"), sym("i64")],
                vec![sym("filesz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("hash"), sym("i64"), -1],
                    vec![sym("symtab"), sym("i64"), -1],
                    vec![sym("strtab"), sym("i64"), -1],
                    vec![sym("strsz"), sym("i64"), 0],
                    vec![sym("syment"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0],
                    vec![
                        sym("limit"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<"), sym("filesz"), 4096], sym("filesz"), 4096]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("dynsz")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ent"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("page"), sym("dyn")], sym("i")]]
                            ],
                            vec![sym("tag"), sym("i64"), vec![sym("load"), sym("i64"), sym("ent"), 0]],
                            vec![sym("v"), sym("i64"), vec![sym("load"), sym("i64"), sym("ent"), 8]],
                            vec![
                                sym("off"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>="), sym("v"), sym("loadva")],
                                    vec![sym("-"), sym("v"), sym("loadva")],
                                    -1
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("tag"), 0], vec![sym("break")]],
                        vec![sym("if"), vec![sym("=="), sym("tag"), 4], vec![sym("set!"), sym("hash"), sym("off")]],
                        vec![sym("if"), vec![sym("=="), sym("tag"), 5], vec![sym("set!"), sym("strtab"), sym("off")]],
                        vec![sym("if"), vec![sym("=="), sym("tag"), 6], vec![sym("set!"), sym("symtab"), sym("off")]],
                        vec![sym("if"), vec![sym("=="), sym("tag"), 10], vec![sym("set!"), sym("strsz"), sym("v")]],
                        vec![sym("if"), vec![sym("=="), sym("tag"), 11], vec![sym("set!"), sym("syment"), sym("v")]]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 16]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("i"), sym("dynsz")],
                        vec![sym("!="), sym("syment"), 24],
                        vec![sym("<"), sym("hash"), 0],
                        vec![sym(">"), sym("hash"), vec![sym("-"), sym("limit"), 8]],
                        vec![sym("<"), sym("symtab"), 0],
                        vec![sym(">"), sym("symtab"), sym("limit")],
                        vec![sym("<"), sym("strtab"), 0],
                        vec![sym(">"), sym("strtab"), sym("limit")],
                        vec![sym("<="), sym("strsz"), 0],
                        vec![sym(">"), sym("strsz"), vec![sym("-"), sym("limit"), sym("strtab")]]
                    ],
                    vec![sym("ret"), 0, 0]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("h"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("page"), sym("hash")]]],
                        vec![
                            sym("buckets"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("h"), 0]]
                        ],
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("h"), 4]]
                        ],
                        vec![sym("arm"), sym("i64"), vec![sym("arch-id")]],
                        vec![
                            sym("name"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("arm"), 1],
                                vec![sym("val->i64"), vec![sym("data"), "rt_d_vdso_clock_a64"]],
                                vec![sym("val->i64"), vec![sym("data"), "rt_d_vdso_clock_x64"]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<="), sym("buckets"), 0],
                            vec![sym("<="), sym("n"), 1],
                            vec![
                                sym(">"),
                                vec![sym("*"), vec![sym("+"), sym("buckets"), sym("n")], 4],
                                vec![sym("-"), vec![sym("-"), sym("limit"), sym("hash")], 8]
                            ],
                            vec![sym(">"), vec![sym("*"), sym("n"), 24], vec![sym("-"), sym("limit"), sym("symtab")]]
                        ],
                        vec![sym("ret"), 0, 0]
                    ],
                    vec![sym("set!"), sym("i"), 1],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("s"),
                                    sym("ptr"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), vec![sym("+"), sym("page"), sym("symtab")], vec![sym("*"), sym("i"), 24]]
                                    ]
                                ],
                                vec![
                                    sym("noff"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("s"), 0]]
                                ],
                                vec![
                                    sym("info"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("s"), 4]]
                                ],
                                vec![
                                    sym("shndx"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("s"), 6]]
                                ],
                                vec![sym("va"), sym("i64"), vec![sym("load"), sym("i64"), sym("s"), 8]],
                                vec![sym("sz"), sym("i64"), vec![sym("load"), sym("i64"), sym("s"), 16]],
                                vec![
                                    sym("off"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u>="), sym("va"), sym("loadva")],
                                        vec![sym("-"), sym("va"), sym("loadva")],
                                        -1
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("or"), vec![sym("=="), sym("info"), 18], vec![sym("=="), sym("info"), 34]],
                                    vec![sym(">"), sym("shndx"), 0],
                                    vec![sym("<"), sym("shndx"), 65280],
                                    vec![sym(">"), sym("off"), 0],
                                    vec![sym("<"), sym("off"), sym("filesz")],
                                    vec![sym(">"), sym("sz"), 0],
                                    vec![sym("<="), sym("sz"), vec![sym("-"), sym("filesz"), sym("off")]],
                                    vec![sym("or"), vec![sym("=="), sym("arm"), 0], vec![sym("=="), vec![sym("and"), sym("off"), 3], 0]],
                                    vec![sym("<"), sym("noff"), sym("strsz")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("ns"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("page"), sym("strtab")], sym("noff")]],
                                        vec![sym("j"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![
                                            sym("and"),
                                            vec![sym("<"), sym("j"), vec![sym("-"), sym("strsz"), sym("noff")]],
                                            vec![sym("<"), sym("j"), 24]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("a"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ns")], sym("j")]
                                                    ]
                                                ],
                                                vec![
                                                    sym("b"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("name")], sym("j")]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("!="), sym("a"), sym("b")], vec![sym("break")]],
                                            vec![sym("if"), vec![sym("=="), sym("a"), 0], vec![sym("ret"), sym("off"), sym("sz")]]
                                        ],
                                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("ret"), 0, 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_vdso_lookup",
            vec![vec![sym("base"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("<="), sym("base"), 0],
                    vec![sym(">"), sym("base"), 9223372036854710272],
                    vec![sym("!="), vec![sym("and"), sym("base"), 4095], 0]
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("bp"), sym("ptr"), vec![sym("alloca"), 4096]],
                    vec![sym("page"), sym("i64"), vec![sym("ptr->i64"), sym("bp")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("call"), "rt_pal_vdso_copy", sym("page"), sym("base"), 4096], 0],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("bp"), 0]],
                            1179403647
                        ],
                        vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("bp"), 4]], 258],
                        vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("bp"), 6]], 1],
                        vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("bp"), 16]], 3],
                        vec![
                            sym("!="),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("bp"), 18]],
                            vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 183, 62]
                        ],
                        vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("bp"), 20]], 1],
                        vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("bp"), 52]], 64],
                        vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("bp"), 54]], 56]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("phoff"), sym("i64"), vec![sym("load"), sym("i64"), sym("bp"), 32]],
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("bp"), 56]]
                        ],
                        vec![sym("loadva"), sym("i64"), 0],
                        vec![sym("filesz"), sym("i64"), 0],
                        vec![sym("dyn"), sym("i64"), -1],
                        vec![sym("dynva"), sym("i64"), 0],
                        vec![sym("dynsz"), sym("i64"), 0],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("phoff"), 64],
                            vec![sym("<="), sym("n"), 0],
                            vec![sym(">"), sym("phoff"), vec![sym("-"), 4096, vec![sym("*"), sym("n"), 56]]]
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("p"),
                                    sym("ptr"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), vec![sym("+"), sym("page"), sym("phoff")], vec![sym("*"), sym("i"), 56]]
                                    ]
                                ],
                                vec![
                                    sym("tag"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 0]]
                                ],
                                vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 8]],
                                vec![sym("va"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 16]],
                                vec![sym("sz"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 32]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tag"), 1],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("!="), sym("filesz"), 0],
                                            vec![sym("!="), sym("off"), 0],
                                            vec![sym("<"), sym("va"), 0],
                                            vec![sym("<"), sym("sz"), vec![sym("+"), sym("phoff"), vec![sym("*"), sym("n"), 56]]],
                                            vec![sym(">"), sym("sz"), 65536],
                                            vec![sym("<"), vec![sym("load"), sym("i64"), sym("p"), 40], sym("sz")],
                                            vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 4]], 5]
                                        ],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![sym("set!"), sym("loadva"), sym("va")],
                                    vec![sym("set!"), sym("filesz"), sym("sz")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tag"), 2],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("!="), sym("dyn"), -1],
                                            vec![sym("<"), sym("off"), 64],
                                            vec![sym("<="), sym("sz"), 0],
                                            vec![sym("!="), vec![sym("and"), sym("sz"), 15], 0]
                                        ],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![sym("set!"), sym("dyn"), sym("off")],
                                    vec![sym("set!"), sym("dynva"), sym("va")],
                                    vec![sym("set!"), sym("dynsz"), sym("sz")]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("limit"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("<"), sym("filesz"), 4096], sym("filesz"), 4096]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("dyn"), 0],
                                vec![sym(">"), sym("dyn"), sym("limit")],
                                vec![sym("u<"), sym("dynva"), sym("loadva")],
                                vec![sym("!="), vec![sym("-"), sym("dynva"), sym("loadva")], sym("dyn")],
                                vec![sym(">"), sym("dynsz"), vec![sym("-"), sym("limit"), sym("dyn")]]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("off"), sym("i64")], vec![sym("size"), sym("i64")]],
                        vec![
                            sym("call"),
                            "rt_pal_vdso_symbol",
                            sym("page"),
                            sym("dyn"),
                            sym("dynsz"),
                            sym("loadva"),
                            sym("filesz")
                        ],
                        vec![sym("if"), vec![sym("=="), sym("off"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("p"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("<"), sym("off"), 4096], 4096, vec![sym("and"), sym("off"), -4096]]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("p"), vec![sym("+"), sym("off"), sym("size")]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("call"), "rt_pal_vdso_copy", sym("page"), vec![sym("+"), sym("base"), sym("p")], 1],
                                        0
                                    ],
                                    vec![sym("ret"), 0]
                                ],
                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 4096]]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("+"), sym("base"), sym("off")]]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit stock clock dispatch and its compiler-visible builtin overrides. Keep all other targets on their old paths.
// local
fn xa_air_rt_pal_vdso_clock() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_vdso_probe",
            vec![vec![sym("entry"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2], vec![sym("ret"), 0]],
            vec![
                sym("let-mv"),
                vec![vec![sym("old"), sym("i64")], vec![sym("won"), sym("b1")]],
                vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("entry")], 0, 0, -1],
                vec![sym("if"), vec![sym("not"), sym("won")], vec![sym("ret"), sym("old")]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("fn"),
                            sym("i64"),
                            vec![sym("call"), "rt_pal_vdso_lookup", vec![sym("call"), "rt_pal_vdso_ehdr"]]
                        ]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("entry")],
                        0,
                        vec![sym("if"), vec![sym("=="), sym("fn"), 0], -2, sym("fn")]
                    ],
                    vec![sym("ret"), sym("fn")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_vdso_gettime",
            vec![vec![sym("clk"), sym("i64")], vec![sym("ts_i"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("tailcall"), "rt_pal_vdso_gettime_raw", sym("clk"), sym("ts_i")]],
                vec![
                    sym("linux-glibc"),
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![sym("call-ext-raw"), "clock_gettime", 0, sym("clk"), sym("ts_i")]
                                ]
                            ],
                            0
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![sym("ret"), vec![sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]
                ],
                vec![sym("linux"), vec![sym("tailcall"), "rt_pal_vdso_gettime_raw", sym("clk"), sym("ts_i")]],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_vdso_gettime_raw",
            vec![vec![sym("clk"), sym("i64")], vec![sym("ts_i"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("linux"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("clo"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_vdso_clock_clo"]]],
                            vec![sym("entry"), sym("i64"), vec![sym("+"), sym("clo"), 8]],
                            vec![
                                sym("fn"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("entry")], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("fn"), 0],
                            vec![sym("set!"), sym("fn"), vec![sym("call"), "rt_pal_vdso_probe", sym("entry")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("fn"), 0],
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![
                                                sym("val->i64"),
                                                vec![
                                                    sym("call-clo"),
                                                    vec![sym("i64->val"), vec![sym("or"), sym("clo"), 4]],
                                                    vec![sym("i64->val"), sym("clk")],
                                                    vec![sym("i64->val"), sym("ts_i")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    0
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![sym("ret"), vec![sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]
                ]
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
                sym("let"),
                vec![vec![sym("tot"), sym("i64"), 0]],
                vec![
                    sym("impl"),
                    vec![sym("apple"), vec![sym("set!"), sym("tot"), vec![sym("call"), "rt_pal_clock_ns"]]],
                    vec![
                        sym("linux"),
                        vec![
                            sym("let"),
                            vec![vec![sym("ts-i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("call"), "rt_pal_vdso_gettime", 1, sym("ts-i")], 0],
                                vec![sym("ret"), vec![sym("fix-word"), 0]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("sec"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ts-i")], 0]],
                                    vec![sym("ns"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ts-i")], 8]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u>"), sym("sec"), 9223372036],
                                        vec![sym("u>="), sym("ns"), 1000000000],
                                        vec![sym("and"), vec![sym("=="), sym("sec"), 9223372036], vec![sym(">"), sym("ns"), 854775807]]
                                    ],
                                    vec![sym("ret"), vec![sym("fix-word"), 0]]
                                ],
                                vec![sym("set!"), sym("tot"), vec![sym("+"), vec![sym("*"), sym("sec"), 1000000000], sym("ns")]]
                            ]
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
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), vec![sym("fix-word"), 0]]],
                            vec![
                                sym("set!"),
                                sym("tot"),
                                vec![
                                    sym("+"),
                                    vec![sym("*"), vec![sym("load"), sym("i64"), sym("ts"), 0], 1000000000],
                                    vec![sym("load"), sym("i64"), sym("ts"), 8]
                                ]
                            ]
                        ]
                    ]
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
                vec![vec![sym("ts-i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts-i")], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts-i")], 8, 0],
                vec![
                    sym("if"),
                    vec![sym("<"), vec![sym("call"), "rt_pal_vdso_gettime", 0, sym("ts-i")], 0],
                    vec![sym("ret"), vec![sym("fix-word"), -8]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("sec"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ts-i")], 0]]],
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
}

/// Bridge Linux memory, open, RNG, clock, and futex calls to native APIs.
// local
fn xa_air_rt_pal_compat_memory_and_time() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_sys_mmap",
            vec![
                vec![sym("addr"), sym("i64")],
                vec![sym("sz"), sym("i64")],
                vec![sym("prot"), sym("i64")],
                vec![sym("flags"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("off"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("dfl"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("flags"), 1], 0], 1, 2]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("flags"), 16], 0],
                            vec![sym("set!"), sym("dfl"), vec![sym("or"), sym("dfl"), 16]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("flags"), 32], 0],
                            vec![sym("set!"), sym("dfl"), vec![sym("or"), sym("dfl"), 4096]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("m"),
                                    sym("i64"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "mmap",
                                        0,
                                        sym("addr"),
                                        sym("sz"),
                                        sym("prot"),
                                        sym("dfl"),
                                        sym("fd"),
                                        sym("off")
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("m"), -1], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                            vec![sym("ret"), sym("m")]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("ret"),
                        vec![
                            sym("sys"),
                            sym("mmap"),
                            sym("addr"),
                            sym("sz"),
                            sym("prot"),
                            sym("flags"),
                            sym("fd"),
                            sym("off")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_openat",
            vec![
                vec![sym("dirfd"), sym("i64")],
                vec![sym("path"), sym("i64")],
                vec![sym("lfl"), sym("i64")],
                vec![sym("mode"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("pfl"), sym("i64"), vec![sym("and"), sym("lfl"), 3]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("lfl"), 64], 0],
                            vec![sym("set!"), sym("pfl"), vec![sym("or"), sym("pfl"), 4]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("lfl"), 128], 0],
                            vec![sym("set!"), sym("pfl"), vec![sym("or"), sym("pfl"), 512]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("lfl"), 512], 0],
                            vec![sym("set!"), sym("pfl"), vec![sym("or"), sym("pfl"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("lfl"), 1024], 0],
                            vec![sym("set!"), sym("pfl"), vec![sym("or"), sym("pfl"), 16]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("lfl"), 2048], 0],
                            vec![sym("set!"), sym("pfl"), vec![sym("or"), sym("pfl"), 32]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("lfl"), 524288], 0],
                            vec![sym("set!"), sym("pfl"), vec![sym("or"), sym("pfl"), 64]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("lfl"), 32768], 0],
                            vec![sym("set!"), sym("pfl"), vec![sym("or"), sym("pfl"), 128]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("lfl"), 16384], 0],
                            vec![sym("set!"), sym("pfl"), vec![sym("or"), sym("pfl"), 256]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("lfl"), 256], 0],
                            vec![sym("set!"), sym("pfl"), vec![sym("or"), sym("pfl"), 1024]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("dfd"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("dirfd"), -100], -2, sym("dirfd")]],
                                vec![sym("os_fl"), sym("i64"), vec![sym("call"), "rt_pal_map_open_flags", sym("pfl")]],
                                vec![
                                    sym("fd"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![sym("call-ext-raw"), "openat", 3, sym("dfd"), sym("path"), sym("os_fl"), sym("mode")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                            vec![sym("ret"), sym("fd")]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("ret"),
                        vec![sym("sys"), sym("openat"), sym("dirfd"), sym("path"), sym("lfl"), sym("mode")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_getrandom",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")], vec![sym("flags"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_pal_getrandom", sym("buf"), sym("n")]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_clock_gettime",
            vec![vec![sym("clk"), sym("i64")], vec![sym("ts_i"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("dclk"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("clk"), 1], 6, sym("clk")]],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "clock_gettime", 0, sym("dclk"), sym("ts_i")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_nanosleep",
            vec![vec![sym("req"), sym("i64")], vec![sym("rem"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "nanosleep", 0, sym("req"), sym("rem")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("nanosleep"), sym("req"), sym("rem")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_futex",
            vec![
                vec![sym("addr"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("val"), sym("i64")],
                vec![sym("ts_i"), sym("i64")],
                vec![sym("u2"), sym("i64")],
                vec![sym("v3"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cmd"), sym("i64"), vec![sym("and"), sym("op"), 127]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("cmd"), 0], vec![sym("=="), sym("cmd"), 9]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ts_i"), 0],
                        vec![sym("tailcall"), "rt_pal_futex_wait", sym("addr"), sym("val"), -1],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("ts_i")]],
                                vec![sym("sec"), sym("i64"), vec![sym("load"), sym("i64"), sym("tp"), 0]],
                                vec![sym("nsec"), sym("i64"), vec![sym("load"), sym("i64"), sym("tp"), 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("sec"), 0],
                                    vec![sym("<"), sym("nsec"), 0],
                                    vec![sym(">="), sym("nsec"), 1000000000]
                                ],
                                vec![sym("ret"), -22]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ns"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym(">"), sym("sec"), 9223372036],
                                                vec![sym("and"), vec![sym("=="), sym("sec"), 9223372036], vec![sym(">"), sym("nsec"), 854775807]]
                                            ],
                                            9223372036854775807,
                                            vec![sym("+"), vec![sym("*"), sym("sec"), 1000000000], sym("nsec")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("cmd"), 9],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("now_ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                                            vec![
                                                sym("crc"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_pal_sys_clock_gettime",
                                                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("op"), 256], 0], 0, 1],
                                                    sym("now_ts")
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("<"), sym("crc"), 0], vec![sym("ret"), sym("crc")]],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("now"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("*"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("now_ts")], 0], 1000000000],
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("now_ts")], 8]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("set!"),
                                                sym("ns"),
                                                vec![sym("if"), vec![sym(">"), sym("ns"), sym("now")], vec![sym("-"), sym("ns"), sym("now")], 0]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_pal_futex_wait", sym("addr"), sym("val"), sym("ns")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("cmd"), 1], vec![sym("=="), sym("cmd"), 10]],
                    vec![sym("tailcall"), "rt_pal_futex_wake", sym("addr"), sym("val")]
                ],
                vec![sym("ret"), -38]
            ]
        ]
    ]
}

/// Bridge legacy fd, polling, and path operations to native APIs.
// local
fn xa_air_rt_pal_compat_fd_and_paths() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_sys_fcntl",
            vec![vec![sym("fd"), sym("i64")], vec![sym("cmd"), sym("i64")], vec![sym("arg"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("dcmd"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("cmd"), 1030],
                                    67,
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("=="), sym("cmd"), 0], vec![sym("=="), sym("cmd"), 1]],
                                        sym("cmd"),
                                        -1
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("dcmd"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![
                                                sym("trunc"),
                                                sym("i32"),
                                                vec![sym("call-ext-raw"), "fcntl", 2, sym("fd"), sym("dcmd"), sym("arg")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                                vec![sym("ret"), sym("rc")]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("cmd"), 2],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![sym("call-ext-raw"), "fcntl", 2, sym("fd"), 2, vec![sym("and"), sym("arg"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("cmd"), 3], vec![sym("=="), sym("cmd"), 4]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("fl"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "fcntl", 2, sym("fd"), 3]]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("fl"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("cmd"), 3],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("or"),
                                        vec![sym("and"), sym("fl"), 3],
                                        vec![
                                            sym("or"),
                                            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0], 2048, 0],
                                            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("fl"), 8], 0], 1024, 0]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("nfl"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            vec![sym("and"), sym("fl"), -13],
                                            vec![
                                                sym("or"),
                                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("arg"), 2048], 0], 4, 0],
                                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("arg"), 1024], 0], 8, 0]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "fcntl", 2, sym("fd"), 4, sym("nfl")]]
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ],
                    vec![sym("ret"), -22]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("fcntl"), sym("fd"), sym("cmd"), sym("arg")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_accept4",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("addr"), sym("i64")],
                vec![sym("addrlen"), sym("i64")],
                vec![sym("flags"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_pal_accept", sym("fd"), sym("addr"), sym("addrlen"), sym("flags")]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_ppoll",
            vec![
                vec![sym("fds"), sym("i64")],
                vec![sym("nfds"), sym("i64")],
                vec![sym("ts_i"), sym("i64")],
                vec![sym("sm"), sym("i64")],
                vec![sym("ssz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("ts_i"), 0],
                vec![sym("tailcall"), "rt_pal_poll", sym("fds"), sym("nfds"), -1],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("ts_i")]],
                        vec![
                            sym("ms"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("*"), vec![sym("load"), sym("i64"), sym("tp"), 0], 1000],
                                vec![sym("sdiv"), vec![sym("load"), sym("i64"), sym("tp"), 8], 1000000]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_pal_poll", sym("fds"), sym("nfds"), sym("ms")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_pipe2",
            vec![vec![sym("fds"), sym("i64")], vec![sym("flags"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "pipe", 0, sym("fds")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rfd"),
                                    sym("i64"),
                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("fds")], 0]]
                                ],
                                vec![
                                    sym("wfd"),
                                    sym("i64"),
                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("fds")], 4]]
                                ],
                                vec![sym("err"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("flags"), 524288], 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("err"), vec![sym("call"), "rt_pal_fcntl_cloexec", sym("rfd")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("err"), 0],
                                        vec![sym("set!"), sym("err"), vec![sym("call"), "rt_pal_fcntl_cloexec", sym("wfd")]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("err"), 0],
                                    vec![sym("!="), vec![sym("and"), sym("flags"), 2048], 0]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("err"), vec![sym("call"), "rt_pal_fcntl_nonblock", sym("rfd"), 1]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("err"), 0],
                                        vec![sym("set!"), sym("err"), vec![sym("call"), "rt_pal_fcntl_nonblock", sym("wfd"), 1]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("err"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_pal_close", sym("rfd")],
                                    vec![sym("call-void"), "rt_pal_close", sym("wfd")],
                                    vec![sym("ret"), sym("err")]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("pipe2"), sym("fds"), sym("flags")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_mkdirat",
            vec![vec![sym("dirfd"), sym("i64")], vec![sym("path"), sym("i64")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_pal_mkdir", sym("path"), sym("mode")]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_unlinkat",
            vec![vec![sym("dirfd"), sym("i64")], vec![sym("path"), sym("i64")], vec![sym("flags"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("dfd"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("dirfd"), -100], -2, sym("dirfd")]],
                            vec![
                                sym("dfl"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("flags"), 512], 0], 128, 0]
                            ],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "unlinkat", 0, sym("dfd"), sym("path"), sym("dfl")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("unlinkat"), sym("dirfd"), sym("path"), sym("flags")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_renameat",
            vec![
                vec![sym("d1"), sym("i64")],
                vec![sym("src"), sym("i64")],
                vec![sym("d2"), sym("i64")],
                vec![sym("dst"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_pal_rename", sym("src"), sym("dst")]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_readlinkat",
            vec![
                vec![sym("dirfd"), sym("i64")],
                vec![sym("path"), sym("i64")],
                vec![sym("buf"), sym("i64")],
                vec![sym("buflen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_pal_readlink", sym("path"), sym("buf"), sym("buflen")]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_fchmod",
            vec![vec![sym("fd"), sym("i64")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "fchmod", 0, sym("fd"), sym("mode")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("fchmod"), sym("fd"), sym("mode")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_fchmodat",
            vec![
                vec![sym("dirfd"), sym("i64")],
                vec![sym("path"), sym("i64")],
                vec![sym("mode"), sym("i64")],
                vec![sym("flags"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_pal_chmod", sym("path"), sym("mode")]
        ]
    ]
}

/// Bridge wait, signal delivery, and descriptor calls; supply ENOSYS stubs.
// local
fn xa_air_rt_pal_compat_process() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_sys_wait4",
            vec![
                vec![sym("pid"), sym("i64")],
                vec![sym("st_ptr"), sym("i64")],
                vec![sym("opts"), sym("i64")],
                vec![sym("ru"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "waitpid", 0, sym("pid"), sym("st_ptr"), sym("opts")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("rc"), 0], vec![sym("!="), sym("st_ptr"), 0]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("ws"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("st_ptr")], 0]
                                        ]
                                    ],
                                    vec![sym("lo"), sym("i64"), vec![sym("and"), sym("ws"), 127]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("lo"), 127],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("ls"),
                                                sym("i64"),
                                                vec![sym("call"), "rt_pal_unmap_sig", vec![sym("and"), vec![sym("shr"), sym("ws"), 8], 255]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("ls"), 0],
                                            vec![
                                                sym("store"),
                                                sym("i32"),
                                                vec![sym("i64->ptr"), sym("st_ptr")],
                                                0,
                                                vec![
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    vec![sym("or"), vec![sym("and"), sym("ws"), -65281], vec![sym("shl"), sym("ls"), 8]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("lo"), 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("ls"), sym("i64"), vec![sym("call"), "rt_pal_unmap_sig", sym("lo")]]],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("ls"), 0],
                                                vec![
                                                    sym("store"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), sym("st_ptr")],
                                                    0,
                                                    vec![sym("trunc"), sym("i32"), vec![sym("or"), vec![sym("and"), sym("ws"), -128], sym("ls")]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("rc")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("wait4"), sym("pid"), sym("st_ptr"), sym("opts"), sym("ru")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_waitid_exited_nowait",
            vec![vec![sym("pid"), sym("i64")], vec![sym("si"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "waitid", 0, 1, sym("pid"), sym("si"), 36]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), -38]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_waitid_exited_nowait_nohang",
            vec![vec![sym("pid"), sym("i64")], vec![sym("si"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "waitid", 0, 1, sym("pid"), sym("si"), 37]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), -38]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_kill",
            vec![vec![sym("pid"), sym("i64")], vec![sym("sig"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("dsig"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("=="), sym("sig"), 0], 0, vec![sym("call"), "rt_pal_map_sig", sym("sig")]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("dsig"), 0], vec![sym("ret"), -22]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "kill", 0, sym("pid"), sym("dsig")]]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("kill"), sym("pid"), sym("sig")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_dup3",
            vec![vec![sym("oldfd"), sym("i64")], vec![sym("newfd"), sym("i64")], vec![sym("flags"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "dup2", 0, sym("oldfd"), sym("newfd")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), sym("rc")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("dup3"), sym("oldfd"), sym("newfd"), sym("flags")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_ioctl",
            vec![vec![sym("fd"), sym("i64")], vec![sym("req"), sym("i64")], vec![sym("arg"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "ioctl", 2, sym("fd"), sym("req"), sym("arg")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), sym("rc")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("ioctl"), sym("fd"), sym("req"), sym("arg")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_enosys0",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_enosys1",
            vec![vec![sym("a0"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_enosys2",
            vec![vec![sym("a0"), sym("i64")], vec![sym("a1"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_enosys3",
            vec![vec![sym("a0"), sym("i64")], vec![sym("a1"), sym("i64")], vec![sym("a2"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_enosys4",
            vec![
                vec![sym("a0"), sym("i64")],
                vec![sym("a1"), sym("i64")],
                vec![sym("a2"), sym("i64")],
                vec![sym("a3"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_enosys5",
            vec![
                vec![sym("a0"), sym("i64")],
                vec![sym("a1"), sym("i64")],
                vec![sym("a2"), sym("i64")],
                vec![sym("a3"), sym("i64")],
                vec![sym("a4"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_enosys6",
            vec![
                vec![sym("a0"), sym("i64")],
                vec![sym("a1"), sym("i64")],
                vec![sym("a2"), sym("i64")],
                vec![sym("a3"), sym("i64")],
                vec![sym("a4"), sym("i64")],
                vec![sym("a5"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ]
    ]
}

/// Translate resource IDs, signals, masks, and sigaction layouts.
// local
fn xa_air_rt_pal_compat_signal_layout() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_map_rlimit_res",
            vec![vec![sym("res"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("res"), 0], vec![sym("ret"), 0]],
            vec![sym("if"), vec![sym("=="), sym("res"), 1], vec![sym("ret"), 1]],
            vec![sym("if"), vec![sym("=="), sym("res"), 2], vec![sym("ret"), 2]],
            vec![sym("if"), vec![sym("=="), sym("res"), 3], vec![sym("ret"), 3]],
            vec![sym("if"), vec![sym("=="), sym("res"), 4], vec![sym("ret"), 4]],
            vec![sym("if"), vec![sym("=="), sym("res"), 5], vec![sym("ret"), 5]],
            vec![sym("if"), vec![sym("=="), sym("res"), 6], vec![sym("ret"), 7]],
            vec![sym("if"), vec![sym("=="), sym("res"), 7], vec![sym("ret"), 8]],
            vec![sym("if"), vec![sym("=="), sym("res"), 8], vec![sym("ret"), 6]],
            vec![sym("if"), vec![sym("=="), sym("res"), 9], vec![sym("ret"), 5]],
            vec![sym("ret"), -1]
        ],
        vec![
            sym("routine"),
            "rt_pal_map_sig",
            vec![vec![sym("sig"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("sig"), 1], vec![sym(">"), sym("sig"), 31]],
                vec![sym("ret"), -1]
            ],
            vec![sym("if"), vec![sym("=="), sym("sig"), 7], vec![sym("ret"), 10]],
            vec![sym("if"), vec![sym("=="), sym("sig"), 10], vec![sym("ret"), 30]],
            vec![sym("if"), vec![sym("=="), sym("sig"), 12], vec![sym("ret"), 31]],
            vec![sym("if"), vec![sym("=="), sym("sig"), 16], vec![sym("ret"), -1]],
            vec![sym("if"), vec![sym("=="), sym("sig"), 17], vec![sym("ret"), 20]],
            vec![sym("if"), vec![sym("=="), sym("sig"), 18], vec![sym("ret"), 19]],
            vec![sym("if"), vec![sym("=="), sym("sig"), 19], vec![sym("ret"), 17]],
            vec![sym("if"), vec![sym("=="), sym("sig"), 20], vec![sym("ret"), 18]],
            vec![sym("if"), vec![sym("=="), sym("sig"), 23], vec![sym("ret"), 16]],
            vec![sym("if"), vec![sym("=="), sym("sig"), 29], vec![sym("ret"), 23]],
            vec![sym("if"), vec![sym("=="), sym("sig"), 30], vec![sym("ret"), -1]],
            vec![sym("if"), vec![sym("=="), sym("sig"), 31], vec![sym("ret"), 12]],
            vec![sym("ret"), sym("sig")]
        ],
        vec![
            sym("routine"),
            "rt_pal_unmap_sig",
            vec![vec![sym("dsig"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("dsig"), 1], vec![sym(">"), sym("dsig"), 31]],
                vec![sym("ret"), -1]
            ],
            vec![sym("if"), vec![sym("=="), sym("dsig"), 7], vec![sym("ret"), -1]],
            vec![sym("if"), vec![sym("=="), sym("dsig"), 10], vec![sym("ret"), 7]],
            vec![sym("if"), vec![sym("=="), sym("dsig"), 12], vec![sym("ret"), 31]],
            vec![sym("if"), vec![sym("=="), sym("dsig"), 16], vec![sym("ret"), 23]],
            vec![sym("if"), vec![sym("=="), sym("dsig"), 17], vec![sym("ret"), 19]],
            vec![sym("if"), vec![sym("=="), sym("dsig"), 18], vec![sym("ret"), 20]],
            vec![sym("if"), vec![sym("=="), sym("dsig"), 19], vec![sym("ret"), 18]],
            vec![sym("if"), vec![sym("=="), sym("dsig"), 20], vec![sym("ret"), 17]],
            vec![sym("if"), vec![sym("=="), sym("dsig"), 23], vec![sym("ret"), 29]],
            vec![sym("if"), vec![sym("=="), sym("dsig"), 29], vec![sym("ret"), -1]],
            vec![sym("if"), vec![sym("=="), sym("dsig"), 30], vec![sym("ret"), 10]],
            vec![sym("if"), vec![sym("=="), sym("dsig"), 31], vec![sym("ret"), 12]],
            vec![sym("ret"), sym("dsig")]
        ],
        vec![
            sym("routine"),
            "rt_pal_xlate_sigmask",
            vec![vec![sym("m"), sym("i64")], vec![sym("dir"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("out"), sym("i64"), 0], vec![sym("n"), sym("i64"), 1]],
                vec![
                    sym("while"),
                    vec![sym("<="), sym("n"), 31],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("m"), vec![sym("shl"), 1, vec![sym("-"), sym("n"), 1]]], 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("t2"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("dir"), 0],
                                        vec![sym("call"), "rt_pal_map_sig", sym("n")],
                                        vec![sym("call"), "rt_pal_unmap_sig", sym("n")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("t2"), 0],
                                vec![
                                    sym("set!"),
                                    sym("out"),
                                    vec![sym("or"), sym("out"), vec![sym("shl"), 1, vec![sym("-"), sym("t2"), 1]]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_sigaction",
            vec![
                vec![sym("sig"), sym("i64")],
                vec![sym("act"), sym("i64")],
                vec![sym("oldact"), sym("i64")],
                vec![sym("sigsetsize"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("dsig"), sym("i64"), vec![sym("call"), "rt_pal_map_sig", sym("sig")]]],
                        vec![sym("if"), vec![sym("<"), sym("dsig"), 0], vec![sym("ret"), -22]],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("dact_i"), sym("i64"), 0],
                                vec![sym("dold_i"), sym("i64"), 0],
                                vec![sym("dact_buf"), sym("ptr"), vec![sym("alloca"), 16]],
                                vec![sym("dold_buf"), sym("ptr"), vec![sym("alloca"), 16]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("act"), 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("ap"), sym("ptr"), vec![sym("i64->ptr"), sym("act")]],
                                        vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), sym("ap"), 0]],
                                        vec![sym("lf"), sym("i64"), vec![sym("load"), sym("i64"), sym("ap"), 8]],
                                        vec![sym("lm"), sym("i64"), vec![sym("load"), sym("i64"), sym("ap"), 24]],
                                        vec![sym("df"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("lf"), 1], 0],
                                        vec![sym("set!"), sym("df"), vec![sym("or"), sym("df"), 8]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("lf"), 2], 0],
                                        vec![sym("set!"), sym("df"), vec![sym("or"), sym("df"), 32]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("lf"), 4], 0],
                                        vec![sym("set!"), sym("df"), vec![sym("or"), sym("df"), 64]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("lf"), 134217728], 0],
                                        vec![sym("set!"), sym("df"), vec![sym("or"), sym("df"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("lf"), 268435456], 0],
                                        vec![sym("set!"), sym("df"), vec![sym("or"), sym("df"), 2]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("lf"), 2147483648], 0],
                                        vec![sym("set!"), sym("df"), vec![sym("or"), sym("df"), 4]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("lf"), 1073741824], 0],
                                        vec![sym("set!"), sym("df"), vec![sym("or"), sym("df"), 16]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("dact_buf"), 0, sym("h")],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        sym("dact_buf"),
                                        8,
                                        vec![sym("trunc"), sym("i32"), vec![sym("call"), "rt_pal_xlate_sigmask", sym("lm"), 0]]
                                    ],
                                    vec![sym("store"), sym("i32"), sym("dact_buf"), 12, vec![sym("trunc"), sym("i32"), sym("df")]],
                                    vec![sym("set!"), sym("dact_i"), vec![sym("ptr->i64"), sym("dact_buf")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("oldact"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("memset"), sym("dold_buf"), vec![sym("trunc"), sym("i8"), 0], 16],
                                    vec![sym("set!"), sym("dold_i"), vec![sym("ptr->i64"), sym("dold_buf")]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![
                                                sym("trunc"),
                                                sym("i32"),
                                                vec![sym("call-ext-raw"), "sigaction", 0, sym("dsig"), sym("dact_i"), sym("dold_i")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("oldact"), 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("oldact")]],
                                            vec![
                                                sym("df"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("dold_buf"), 12]]
                                            ],
                                            vec![sym("lf"), sym("i64"), 0]
                                        ],
                                        vec![sym("memset"), sym("op"), vec![sym("trunc"), sym("i8"), 0], 32],
                                        vec![sym("store"), sym("i64"), sym("op"), 0, vec![sym("load"), sym("i64"), sym("dold_buf"), 0]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("df"), 8], 0],
                                            vec![sym("set!"), sym("lf"), vec![sym("or"), sym("lf"), 1]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("df"), 32], 0],
                                            vec![sym("set!"), sym("lf"), vec![sym("or"), sym("lf"), 2]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("df"), 64], 0],
                                            vec![sym("set!"), sym("lf"), vec![sym("or"), sym("lf"), 4]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("df"), 1], 0],
                                            vec![sym("set!"), sym("lf"), vec![sym("or"), sym("lf"), 134217728]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("df"), 2], 0],
                                            vec![sym("set!"), sym("lf"), vec![sym("or"), sym("lf"), 268435456]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("df"), 4], 0],
                                            vec![sym("set!"), sym("lf"), vec![sym("or"), sym("lf"), 2147483648]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("df"), 16], 0],
                                            vec![sym("set!"), sym("lf"), vec![sym("or"), sym("lf"), 1073741824]]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("op"), 8, sym("lf")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("op"),
                                            24,
                                            vec![
                                                sym("call"),
                                                "rt_pal_xlate_sigmask",
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("dold_buf"), 8]],
                                                1
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("ret"),
                        vec![sym("sys"), sym("rt_sigaction"), sym("sig"), sym("act"), sym("oldact"), sym("sigsetsize")]
                    ]
                ]
            ]
        ]
    ]
}

/// Bridge resource limit queries and Linux stat layouts to native APIs.
// local
fn xa_air_rt_pal_compat_limits_and_stat() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_sys_getrlimit",
            vec![vec![sym("res"), sym("i64")], vec![sym("rlim"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("dres"), sym("i64"), vec![sym("call"), "rt_pal_map_rlimit_res", sym("res")]]],
                        vec![sym("if"), vec![sym("<"), sym("dres"), 0], vec![sym("ret"), -22]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "getrlimit", 0, sym("dres"), sym("rlim")]]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("rp"), sym("ptr"), vec![sym("i64->ptr"), sym("rlim")]],
                                    vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 0]],
                                    vec![sym("mx"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 8]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("cur"), 9223372036854775807],
                                    vec![sym("store"), sym("i64"), sym("rp"), 0, -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("mx"), 9223372036854775807],
                                    vec![sym("store"), sym("i64"), sym("rp"), 8, -1]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("getrlimit"), sym("res"), sym("rlim")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_prlimit64",
            vec![
                vec![sym("pid"), sym("i64")],
                vec![sym("res"), sym("i64")],
                vec![sym("newlim"), sym("i64")],
                vec![sym("oldlim"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![sym("if"), vec![sym("!="), sym("pid"), 0], vec![sym("ret"), -38]],
                    vec![
                        sym("let"),
                        vec![vec![sym("dres"), sym("i64"), vec![sym("call"), "rt_pal_map_rlimit_res", sym("res")]]],
                        vec![sym("if"), vec![sym("<"), sym("dres"), 0], vec![sym("ret"), -22]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("oldlim"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("rc1"), sym("i64"), vec![sym("call"), "rt_pal_sys_getrlimit", sym("res"), sym("oldlim")]]],
                                vec![sym("if"), vec![sym("<"), sym("rc1"), 0], vec![sym("ret"), sym("rc1")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("newlim"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), sym("newlim")]],
                                    vec![sym("dnew"), sym("ptr"), vec![sym("alloca"), 16]],
                                    vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), sym("np"), 0]],
                                    vec![sym("mx"), sym("i64"), vec![sym("load"), sym("i64"), sym("np"), 8]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("dnew"),
                                    0,
                                    vec![sym("if"), vec![sym("=="), sym("cur"), -1], 9223372036854775807, sym("cur")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("dnew"),
                                    8,
                                    vec![sym("if"), vec![sym("=="), sym("mx"), -1], 9223372036854775807, sym("mx")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("rc2"),
                                            sym("i64"),
                                            vec![
                                                sym("sext"),
                                                sym("i64"),
                                                vec![
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    vec![sym("call-ext-raw"), "setrlimit", 0, sym("dres"), vec![sym("ptr->i64"), sym("dnew")]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("<"), sym("rc2"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("ret"),
                        vec![sym("sys"), sym("prlimit64"), sym("pid"), sym("res"), sym("newlim"), sym("oldlim")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_fstatat",
            vec![
                vec![sym("dirfd"), sym("i64")],
                vec![sym("path"), sym("i64")],
                vec![sym("out_buf"), sym("i64")],
                vec![sym("flags"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ddirfd"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("=="), sym("dirfd"), -100], -2, sym("dirfd")]
                            ],
                            vec![
                                sym("dflags"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("flags"), 256], 0], 32, 0]
                            ],
                            vec![sym("sb"), sym("ptr"), vec![sym("alloca"), 160]],
                            vec![sym("sb_i"), sym("i64"), vec![sym("ptr->i64"), sym("sb")]],
                            vec![
                                sym("use_fstat"),
                                sym("b1"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), vec![sym("and"), sym("flags"), 4096], 0],
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("path"), 0],
                                        vec![
                                            sym("=="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("path")], 0]],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    sym("use_fstat"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "fstat", 0, sym("ddirfd"), sym("sb_i")]]
                                    ],
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![sym("call-ext-raw"), "fstatat", 0, sym("ddirfd"), sym("path"), sym("sb_i"), sym("dflags")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![
                            sym("let"),
                            vec![vec![sym("out"), sym("ptr"), vec![sym("i64->ptr"), sym("out_buf")]]],
                            vec![sym("memset"), sym("out"), vec![sym("trunc"), sym("i8"), 0], 128],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("out"),
                                0,
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("sb"), 0]]
                            ],
                            vec![sym("store"), sym("i64"), sym("out"), 8, vec![sym("load"), sym("i64"), sym("sb"), 8]],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                16,
                                vec![sym("zext"), sym("i32"), vec![sym("load"), sym("i16"), sym("sb"), 4]]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                20,
                                vec![sym("zext"), sym("i32"), vec![sym("load"), sym("i16"), sym("sb"), 6]]
                            ],
                            vec![sym("store"), sym("i32"), sym("out"), 24, vec![sym("load"), sym("i32"), sym("sb"), 16]],
                            vec![sym("store"), sym("i32"), sym("out"), 28, vec![sym("load"), sym("i32"), sym("sb"), 20]],
                            vec![sym("store"), sym("i64"), sym("out"), 48, vec![sym("load"), sym("i64"), sym("sb"), 96]],
                            vec![sym("store"), sym("i64"), sym("out"), 72, vec![sym("load"), sym("i64"), sym("sb"), 32]],
                            vec![sym("store"), sym("i64"), sym("out"), 80, vec![sym("load"), sym("i64"), sym("sb"), 40]],
                            vec![sym("store"), sym("i64"), sym("out"), 88, vec![sym("load"), sym("i64"), sym("sb"), 48]],
                            vec![sym("store"), sym("i64"), sym("out"), 96, vec![sym("load"), sym("i64"), sym("sb"), 56]],
                            vec![sym("store"), sym("i64"), sym("out"), 104, vec![sym("load"), sym("i64"), sym("sb"), 64]],
                            vec![sym("store"), sym("i64"), sym("out"), 112, vec![sym("load"), sym("i64"), sym("sb"), 72]],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("ret"),
                        vec![sym("sys"), sym("newfstatat"), sym("dirfd"), sym("path"), sym("out_buf"), sym("flags")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_statx",
            vec![
                vec![sym("dirfd"), sym("i64")],
                vec![sym("path"), sym("i64")],
                vec![sym("flags"), sym("i64")],
                vec![sym("mask"), sym("i64")],
                vec![sym("out_buf"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ddirfd"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("=="), sym("dirfd"), -100], -2, sym("dirfd")]
                            ],
                            vec![
                                sym("dflags"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("flags"), 256], 0], 32, 0]
                            ],
                            vec![sym("sb"), sym("ptr"), vec![sym("alloca"), 160]],
                            vec![sym("sb_i"), sym("i64"), vec![sym("ptr->i64"), sym("sb")]],
                            vec![
                                sym("use_fstat"),
                                sym("b1"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), vec![sym("and"), sym("flags"), 4096], 0],
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("path"), 0],
                                        vec![
                                            sym("=="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("path")], 0]],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    sym("use_fstat"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "fstat", 0, sym("ddirfd"), sym("sb_i")]]
                                    ],
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![sym("call-ext-raw"), "fstatat", 0, sym("ddirfd"), sym("path"), sym("sb_i"), sym("dflags")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("out"), sym("ptr"), vec![sym("i64->ptr"), sym("out_buf")]],
                                vec![
                                    sym("sdev"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("sb"), 0]]
                                ]
                            ],
                            vec![sym("memset"), sym("out"), vec![sym("trunc"), sym("i8"), 0], 256],
                            vec![sym("store"), sym("i32"), sym("out"), 0, vec![sym("trunc"), sym("i32"), 2047]],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                16,
                                vec![sym("zext"), sym("i32"), vec![sym("load"), sym("i16"), sym("sb"), 6]]
                            ],
                            vec![sym("store"), sym("i32"), sym("out"), 20, vec![sym("load"), sym("i32"), sym("sb"), 16]],
                            vec![sym("store"), sym("i32"), sym("out"), 24, vec![sym("load"), sym("i32"), sym("sb"), 20]],
                            vec![sym("store"), sym("i16"), sym("out"), 28, vec![sym("load"), sym("i16"), sym("sb"), 4]],
                            vec![sym("store"), sym("i64"), sym("out"), 32, vec![sym("load"), sym("i64"), sym("sb"), 8]],
                            vec![sym("store"), sym("i64"), sym("out"), 40, vec![sym("load"), sym("i64"), sym("sb"), 96]],
                            vec![sym("store"), sym("i64"), sym("out"), 64, vec![sym("load"), sym("i64"), sym("sb"), 32]],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                72,
                                vec![sym("trunc"), sym("i32"), vec![sym("load"), sym("i64"), sym("sb"), 40]]
                            ],
                            vec![sym("store"), sym("i64"), sym("out"), 80, vec![sym("load"), sym("i64"), sym("sb"), 80]],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                88,
                                vec![sym("trunc"), sym("i32"), vec![sym("load"), sym("i64"), sym("sb"), 88]]
                            ],
                            vec![sym("store"), sym("i64"), sym("out"), 96, vec![sym("load"), sym("i64"), sym("sb"), 64]],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                104,
                                vec![sym("trunc"), sym("i32"), vec![sym("load"), sym("i64"), sym("sb"), 72]]
                            ],
                            vec![sym("store"), sym("i64"), sym("out"), 112, vec![sym("load"), sym("i64"), sym("sb"), 48]],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                120,
                                vec![sym("trunc"), sym("i32"), vec![sym("load"), sym("i64"), sym("sb"), 56]]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                136,
                                vec![sym("trunc"), sym("i32"), vec![sym("and"), vec![sym("shr"), sym("sdev"), 24], 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                140,
                                vec![sym("trunc"), sym("i32"), vec![sym("and"), sym("sdev"), 16777215]]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("ret"),
                        vec![sym("sys"), sym("statx"), sym("dirfd"), sym("path"), sym("flags"), sym("mask"), sym("out_buf")]
                    ]
                ]
            ]
        ]
    ]
}

/// Return Apple syscall compatibility bridges used when legacy Linux (sys ...) forms lower on Darwin/iOS.
pub fn xa_air_rt_pal_compat_routines() -> Val {
    let __th_1 = xa_air_rt_pal_compat_limits_and_stat();
    let __th_2 = xa_append_fast(xa_air_rt_pal_compat_signal_layout(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_pal_compat_process(), __th_2);
    let __th_4 = xa_append_fast(xa_air_rt_pal_compat_fd_and_paths(), __th_3);
    xa_append_fast(xa_air_rt_pal_compat_memory_and_time(), __th_4)
}

/// Return the Apple AArch64 machine-level pthread start routine rt_pal_pthread_trampoline (C ABI, x0 = start
/// packet) as AArch64 ASM IR: saves x19..x30, unpacks the packet through rt_pal_pthread_trampoline_prep, sets
/// x28 = tc, x27 = [tc+16] (hp), x26 = [tc+24] (hl), x19..x22 = nil and a hard-terminated counted frame
/// ([x29] = 0, [x29-8] = 0 slots), calls entry(arg), clears the --lib TLS binding, then publishes [tc+192] = 1
/// (store-release, last: a reaper or shutdown that sees it may free the TC and delete rt_lib_tc_key) and returns NULL.
/// Appended to Apple and Android objects only (never writes TPIDR_EL0, so Bionic's thread pointer stays intact).
pub fn xa_air_rt_pal_a64_pthread_tramp_ir() -> Val {
    vec![
        vec![sym("lbl"), "rt_pal_pthread_trampoline"],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("stp-pre"), 19, 20, 31, -2],
        vec![sym("stp-pre"), 21, 22, 31, -2],
        vec![sym("stp-pre"), 23, 24, 31, -2],
        vec![sym("stp-pre"), 25, 26, 31, -2],
        vec![sym("stp-pre"), 27, 28, 31, -2],
        vec![sym("sub-i"), 31, 31, 48],
        vec![sym("add-i"), 1, 31, 0],
        vec![sym("bl"), "rt_pal_pthread_trampoline_prep"],
        vec![sym("ldr-x"), 9, 31, 0],
        vec![sym("ldr-x"), 0, 31, 8],
        vec![sym("ldr-x"), 28, 31, 16],
        vec![sym("str-x"), 28, 28, 0],
        vec![sym("ldr-x"), 27, 28, 16],
        vec![sym("ldr-x"), 26, 28, 24],
        vec![sym("movz"), 19, 7, 0],
        vec![sym("movz"), 20, 7, 0],
        vec![sym("movz"), 21, 7, 0],
        vec![sym("movz"), 22, 7, 0],
        vec![sym("add-i"), 29, 31, 40],
        vec![sym("str-x"), 31, 29, 0],
        vec![sym("stur-x"), 31, 29, -8],
        vec![sym("blr"), 9],
        vec![sym("ldr-x"), 0, 31, 24],
        vec![sym("bl"), "rt_pal_pthread_trampoline_fini"],
        vec![sym("ldr-x"), 16, 31, 16],
        vec![sym("add-i"), 16, 16, 192],
        vec![sym("movz"), 17, 1, 0],
        vec![sym("stlr-x"), 17, 16],
        vec![sym("add-i"), 31, 31, 48],
        vec![sym("ldp-post"), 27, 28, 31, 2],
        vec![sym("ldp-post"), 25, 26, 31, 2],
        vec![sym("ldp-post"), 23, 24, 31, 2],
        vec![sym("ldp-post"), 21, 22, 31, 2],
        vec![sym("ldp-post"), 19, 20, 31, 2],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("movz"), 0, 0, 0],
        vec![sym("ret")]
    ]
}

/// Return the x86-64 Android (tc-r15) machine-level pthread start routine rt_pal_pthread_trampoline (SysV C ABI, rdi =
/// start packet) as x86-64 IR: saves rbx/rbp/r12..r15, unpacks the packet through rt_pal_pthread_trampoline_prep,
/// sets r15 = tc ([tc] = tc), r12 = [tc+16] (hp), r13 = [tc+24] (hl), rbx/r14 = nil and a terminated counted frame
/// ([rbp] = 0, [rbp-8] = 0 slots), calls entry(arg), clears the --lib TLS binding, then publishes [tc+192] = 1
/// (a plain x86-64 store is a release store; last, since a reaper or shutdown that sees it may free the TC and delete
/// rt_lib_tc_key), restores the callee-saved registers and returns NULL. Never touches %gs, FSGSBASE or arch_prctl (Bionic owns the thread's TLS).
pub fn xa_air_rt_pal_x64_pthread_tramp_ir() -> Val {
    vec![
        vec![0, "rt_pal_pthread_trampoline"],
        vec![18, 3],
        vec![18, 5],
        vec![18, 12],
        vec![18, 13],
        vec![18, 14],
        vec![18, 15],
        vec![12, 4, 40],
        vec![1, 6, 4],
        vec![9, "rt_pal_pthread_trampoline_prep"],
        vec![2, 15, 4, 16],
        vec![3, 15, 0, 15],
        vec![2, 12, 15, 16],
        vec![2, 13, 15, 24],
        vec![4, 3, 7],
        vec![4, 14, 7],
        vec![2, 0, 4, 0],
        vec![2, 7, 4, 8],
        vec![20, 0],
        vec![1, 5, 4],
        vec![20, 0],
        vec![59, 0],
        vec![11, 4, 16],
        vec![2, 7, 4, 24],
        vec![9, "rt_pal_pthread_trampoline_fini"],
        vec![2, 10, 4, 16],
        vec![4, 11, 1],
        vec![3, 10, 192, 11],
        vec![11, 4, 40],
        vec![19, 15],
        vec![19, 14],
        vec![19, 13],
        vec![19, 12],
        vec![19, 5],
        vec![19, 3],
        vec![163, 0, 0],
        vec![21]
    ]
}

/// Drop the fail-closed AIR rt_pal_pthread_trampoline from a lowered runtime function list, for object writers
/// that append the machine-level trampoline (xa-air-rt-pal-a64-pthread-tramp-ir, xa-air-rt-pal-x64-pthread-tramp-ir)
/// under the same label.
pub fn xa_air_rt_pal_drop_fallback_tramp(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else if (xa_air_fn_name(head(fns)) == "rt_pal_pthread_trampoline") {
        xa_air_rt_pal_drop_fallback_tramp(tail(fns), acc)
    } else {
        xa_air_rt_pal_drop_fallback_tramp(tail(fns), cons(head(fns), acc))
    }
}

/// Zero-copy borrowed mutable output slice (`c-mut-bytes` -> `mut-bytes`, subtag 96) with LIFO TC revocation.
/// Slot table at TC+74240..77311 (64 x 48B): {prev_cleanup @0, sz=1 @8, gen @16, base @24, len @32, idx @40};
/// current stack depth at TC+74224. Automatically revoked on export-c return/trap via TC[70064] (ffi-cleanup-top).
// local
fn xa_air_rt_pal_mut_bytes_core() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_cmutbytes_to_val",
            vec![vec![sym("p"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym(">"), sym("n"), 1073741824]],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("n"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("p"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc0"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("d0"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc0"), 74224]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("d0"), 64],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_mb_cap"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("obj"), sym("i64"), vec![sym("call"), "rt_alloc", 32]],
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("depth"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 74224]], 0]
                    ],
                    vec![sym("gen"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("depth"), 64],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_mb_cap"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("impl"),
                    vec![
                        sym("wasm32"),
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("gp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_mut_bytes_gen"]]],
                                vec![sym("g1"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), sym("gp"), 0], 1]]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("g1"), 0], vec![sym("set!"), sym("g1"), 1]],
                            vec![sym("store"), sym("i64"), sym("gp"), 0, sym("g1")],
                            vec![sym("set!"), sym("gen"), sym("g1")]
                        ]
                    ],
                    vec![
                        sym("portable"),
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("g1"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("xadd"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_mut_bytes_gen"]],
                                            0,
                                            1
                                        ],
                                        1
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("g1"), 0],
                                vec![
                                    sym("set!"),
                                    sym("g1"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("xadd"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_mut_bytes_gen"]],
                                            0,
                                            1
                                        ],
                                        1
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("gen"), sym("g1")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_state"]]]],
                            vec![
                                sym("while"),
                                vec![sym("=="), vec![sym("and"), vec![sym("load-acq"), sym("i64"), sym("sp"), 0], 2], 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("st"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("sp"), 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("st"), 8], 0],
                                        vec![
                                            sym("let-mv"),
                                            vec![vec![sym("_o"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                            vec![sym("cas"), sym("i64"), sym("sp"), 0, sym("st"), vec![sym("or"), sym("st"), 2]],
                                            vec![sym("if"), sym("ok"), vec![sym("break")]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("slot"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("+"), sym("tc"), 74240], vec![sym("*"), sym("depth"), 48]]
                        ],
                        vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("slot")]],
                        vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("obj")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("sp"), 0, vec![sym("tc-load"), sym("ffi-cleanup-top")]],
                    vec![sym("store"), sym("i64"), sym("sp"), 8, 1],
                    vec![sym("store"), sym("i64"), sym("sp"), 16, sym("gen")],
                    vec![sym("store"), sym("i64"), sym("sp"), 24, sym("p")],
                    vec![sym("store"), sym("i64"), sym("sp"), 32, sym("n")],
                    vec![sym("store"), sym("i64"), sym("sp"), 40, sym("depth")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 74224]],
                        0,
                        vec![sym("+"), sym("depth"), 1]
                    ],
                    vec![sym("tc-store"), sym("ffi-cleanup-top"), sym("slot")],
                    vec![sym("store"), sym("i64"), sym("op"), 0, 8288],
                    vec![sym("store"), sym("i64"), sym("op"), 8, sym("depth")],
                    vec![sym("store"), sym("i64"), sym("op"), 16, sym("gen")],
                    vec![sym("store"), sym("i64"), sym("op"), 24, sym("tc")],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("obj"), 5]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mut_bytes_resolve",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("progn"), vec![sym("call-void"), "rt_sb_cap_err"], vec![sym("ret"), 0, 0]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), 0, 0]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]],
                        vec![sym("sub"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("op"), 0], 248]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("sub"), 96],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), 0, 0]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("sidx"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                            vec![sym("gen"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 16]],
                            vec![sym("otc"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 24]],
                            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("otc"), sym("tc")],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_mb_wrong_thr"]],
                                vec![sym("ret"), 0, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("gen"), 0], vec![sym("u>="), sym("sidx"), 64]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_mb_revoked"]],
                                vec![sym("ret"), 0, 0]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sp"),
                                    sym("ptr"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), vec![sym("+"), sym("tc"), 74240], vec![sym("*"), sym("sidx"), 48]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("load"), sym("i64"), sym("sp"), 16], sym("gen")],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_mb_revoked"]],
                                    vec![sym("ret"), 0, 0]
                                ]
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("load"), sym("i64"), sym("sp"), 24],
                                vec![sym("load"), sym("i64"), sym("sp"), 32]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mut_bytes_p",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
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
                            96
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]], 0]
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mut_bytes_len",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                vec![sym("call"), "rt_mut_bytes_resolve", sym("v")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("blen"), 3]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mut_bytes_u8_at",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("blen"), 1],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), 1]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("i64->val"),
                                vec![
                                    sym("shl"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]], 0]
                                    ],
                                    3
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mut_bytes_u16_at",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("blen"), 2],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), 2]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("i64->val"),
                                vec![
                                    sym("shl"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]], 0]
                                    ],
                                    3
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mut_bytes_u32_at",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("blen"), 4],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), 4]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("i64->val"),
                                vec![
                                    sym("shl"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]], 0]
                                    ],
                                    3
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mut_bytes_i64_at",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("blen"), 8],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), 8]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_i64_to_val",
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]], 0]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Checked LE byte/u16/u32/i64 writers and bulk fill/copy on `mut-bytes` (zero heap allocation, nogc).
// local
fn xa_air_rt_pal_mut_bytes_write() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_mut_bytes_set_u8",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")], vec![sym("bv_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]],
                    vec![sym("bw"), sym("i64"), vec![sym("val->i64"), sym("bv_v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("ow"), sym("bw")], 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]],
                            vec![sym("bv"), sym("i64"), vec![sym("sar"), sym("bw"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("blen"), 1],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), 1]],
                                vec![sym("u>"), sym("bv"), 255]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]],
                            0,
                            vec![sym("trunc"), sym("i8"), sym("bv")]
                        ],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mut_bytes_set_u16",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")], vec![sym("wv_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]],
                    vec![sym("ww"), sym("i64"), vec![sym("val->i64"), sym("wv_v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("ow"), sym("ww")], 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]],
                            vec![sym("wv"), sym("i64"), vec![sym("sar"), sym("ww"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("blen"), 2],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), 2]],
                                vec![sym("u>"), sym("wv"), 65535]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("store"),
                            sym("i16"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]],
                            0,
                            vec![sym("trunc"), sym("i16"), sym("wv")]
                        ],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mut_bytes_set_u32",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")], vec![sym("wv_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]],
                    vec![sym("ww"), sym("i64"), vec![sym("val->i64"), sym("wv_v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("ow"), sym("ww")], 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]],
                            vec![sym("wv"), sym("i64"), vec![sym("sar"), sym("ww"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("blen"), 4],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), 4]],
                                vec![sym("u>"), sym("wv"), 4294967295]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]],
                            0,
                            vec![sym("trunc"), sym("i32"), sym("wv")]
                        ],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mut_bytes_set_i64",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")], vec![sym("wv_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]],
                            vec![sym("raw"), sym("i64"), vec![sym("call"), "rt_val_to_raw_i64", sym("wv_v")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("blen"), 8],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), 8]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]],
                            0,
                            sym("raw")
                        ],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mut_bytes_fill",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("bv_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]],
                    vec![sym("cw"), sym("i64"), vec![sym("val->i64"), sym("cnt_v")]],
                    vec![sym("bw"), sym("i64"), vec![sym("val->i64"), sym("bv_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("or"), sym("ow"), vec![sym("or"), sym("cw"), sym("bw")]], 7],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]],
                            vec![sym("cnt"), sym("i64"), vec![sym("sar"), sym("cw"), 3]],
                            vec![sym("bv"), sym("i64"), vec![sym("sar"), sym("bw"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("cnt"), 0],
                                vec![sym("u>"), sym("off"), sym("blen")],
                                vec![sym("u>"), sym("cnt"), vec![sym("-"), sym("blen"), sym("off")]],
                                vec![sym("u>"), sym("bv"), 255]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("cnt"), 0],
                            vec![
                                sym("memset"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]],
                                vec![sym("trunc"), sym("i8"), sym("bv")],
                                sym("cnt")
                            ]
                        ],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mut_bytes_src_resolve",
            vec![vec![sym("src"), sym("val")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("src")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("sw"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 2],
                    vec![
                        sym("ret"),
                        vec![sym("+"), vec![sym("-"), sym("sw"), 2], 16],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("sw"), 2]], 8]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sub"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("sw"), 5]], 0],
                                    248
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 248],
                            vec![
                                sym("ret"),
                                vec![sym("+"), vec![sym("-"), sym("sw"), 5], 16],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("sw"), 5]], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 96],
                            vec![sym("tailcall"), "rt_mut_bytes_resolve", sym("src")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 64],
                            vec![sym("tailcall"), "rt_ext_bytes_resolve", sym("src")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_err_type"],
                vec![sym("ret"), 0, 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mut_bytes_copy_from",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("doff_v"), sym("val")],
                vec![sym("src"), sym("val")],
                vec![sym("soff_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("doff_v")]],
                    vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("soff_v")]],
                    vec![sym("cw"), sym("i64"), vec![sym("val->i64"), sym("cnt_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("or"), sym("dw"), vec![sym("or"), sym("sw"), sym("cw")]], 7],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("dbase"), sym("i64")], vec![sym("dlen"), sym("i64")]],
                    vec![sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("sbase"), sym("i64")], vec![sym("slen"), sym("i64")]],
                        vec![sym("call"), "rt_mut_bytes_src_resolve", sym("src")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("doff"), sym("i64"), vec![sym("sar"), sym("dw"), 3]],
                                vec![sym("soff"), sym("i64"), vec![sym("sar"), sym("sw"), 3]],
                                vec![sym("cnt"), sym("i64"), vec![sym("sar"), sym("cw"), 3]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("doff"), 0],
                                    vec![sym("<"), sym("soff"), 0],
                                    vec![sym("<"), sym("cnt"), 0],
                                    vec![sym("u>"), sym("doff"), sym("dlen")],
                                    vec![sym("u>"), sym("cnt"), vec![sym("-"), sym("dlen"), sym("doff")]],
                                    vec![sym("u>"), sym("soff"), sym("slen")],
                                    vec![sym("u>"), sym("cnt"), vec![sym("-"), sym("slen"), sym("soff")]]
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("cnt"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("dp"), sym("i64"), vec![sym("+"), sym("dbase"), sym("doff")]],
                                        vec![sym("sp"), sym("i64"), vec![sym("+"), sym("sbase"), sym("soff")]]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("dp"), sym("sp")], vec![sym("ret"), sym("v")]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("u>"), sym("dp"), sym("sp")],
                                            vec![sym("u<"), vec![sym("-"), sym("dp"), sym("sp")], sym("cnt")]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("rem"), sym("i64"), sym("cnt")]],
                                            vec![
                                                sym("while"),
                                                vec![sym(">="), sym("rem"), 8],
                                                vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 8]],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("dp"), sym("rem")]],
                                                    0,
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("sp"), sym("rem")]], 0]
                                                ]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym(">"), sym("rem"), 0],
                                                vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 1]],
                                                vec![
                                                    sym("store"),
                                                    sym("i8"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("dp"), sym("rem")]],
                                                    0,
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("sp"), sym("rem")]], 0]
                                                ]
                                            ]
                                        ],
                                        vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dp")], vec![sym("i64->ptr"), sym("sp")], sym("cnt")]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("v")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Pure-OSS C-FFI attached-thread RSS/VMA page trimming (`MADV_DONTNEED` / `MADV_FREE`) routines.
// local
fn xa_air_rt_pal_lib_trim_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_madvise_dontneed_inward",
            vec![vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), 0]],
                vec![sym("win64"), vec![sym("ret"), 0]],
                vec![sym("wasm32"), vec![sym("ret"), 0]],
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("a"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("lo"), 65535], -65536]],
                            vec![sym("b"), sym("i64"), vec![sym("and"), sym("hi"), -65536]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("u<"), sym("a"), sym("lo")], vec![sym("u<="), sym("b"), sym("a")]],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("-"), sym("b"), sym("a")]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "madvise", 0, sym("a"), sym("n"), 5]],
                                    0
                                ],
                                vec![sym("ret"), sym("n")],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("a"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("lo"), 65535], -65536]],
                            vec![sym("b"), sym("i64"), vec![sym("and"), sym("hi"), -65536]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("u<"), sym("a"), sym("lo")], vec![sym("u<="), sym("b"), sym("a")]],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("-"), sym("b"), sym("a")]]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("sys"), sym("madvise"), sym("a"), sym("n"), 4], 0],
                                vec![sym("ret"), sym("n")],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_trim_tc_unused",
            vec![vec![sym("tc"), sym("i64")], vec![sym("hp"), sym("i64")], vec![sym("keep_floor"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![
                    vec![sym("tot"), sym("i64"), 0],
                    vec![
                        sym("as0"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 64]], 0]
                    ],
                    vec![
                        sym("ae"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 72]], 0]
                    ],
                    vec![
                        sym("os"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 40]], 0]
                    ],
                    vec![
                        sym("oe"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 48]], 0]
                    ],
                    vec![
                        sym("ob"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 56]], 0]
                    ],
                    vec![
                        sym("ns"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 16]], 0]
                    ],
                    vec![
                        sym("ne"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 24]], 0]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("as"), sym("i64"), vec![sym("and"), sym("as0"), -2]]],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("as"), 0], vec![sym("u>"), sym("ae"), sym("as")]],
                        vec![
                            sym("set!"),
                            sym("tot"),
                            vec![
                                sym("+"),
                                sym("tot"),
                                vec![sym("call"), "rt_pal_madvise_dontneed_inward", sym("as"), sym("ae")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("os"), 0],
                        vec![sym("u>="), sym("ob"), sym("os")],
                        vec![sym("u<="), sym("ob"), sym("oe")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ofl"), sym("i64"), vec![sym("+"), sym("os"), sym("keep_floor")]],
                            vec![
                                sym("olo"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("u>="), sym("ofl"), sym("os")], vec![sym("u>"), sym("ofl"), sym("ob")]],
                                    sym("ofl"),
                                    sym("ob")
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("oe"), sym("olo")],
                            vec![
                                sym("set!"),
                                sym("tot"),
                                vec![
                                    sym("+"),
                                    sym("tot"),
                                    vec![sym("call"), "rt_pal_madvise_dontneed_inward", sym("olo"), sym("oe")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("ns"), 0],
                        vec![sym("u>="), sym("hp"), sym("ns")],
                        vec![sym("u<="), sym("hp"), sym("ne")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("nfl"), sym("i64"), vec![sym("+"), sym("ns"), sym("keep_floor")]],
                            vec![
                                sym("nlo"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("u>="), sym("nfl"), sym("ns")], vec![sym("u>"), sym("nfl"), sym("hp")]],
                                    sym("nfl"),
                                    sym("hp")
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("ne"), sym("nlo")],
                            vec![
                                sym("set!"),
                                sym("tot"),
                                vec![
                                    sym("+"),
                                    sym("tot"),
                                    vec![sym("call"), "rt_pal_madvise_dontneed_inward", sym("nlo"), sym("ne")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("tot")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_exit_maybe_trim",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![sym("win64"), vec![sym("ret")]],
                vec![sym("wasm32"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                            vec![sym("hp"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                            vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                            vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                            vec![sym("oe"), sym("i64"), vec![sym("tc-load"), sym("old-end")]],
                            vec![sym("ob"), sym("i64"), vec![sym("tc-load"), sym("old-bump")]],
                            vec![sym("as"), sym("i64"), vec![sym("and"), vec![sym("tc-load"), sym("old-alt-start")], -2]],
                            vec![sym("ae"), sym("i64"), vec![sym("tc-load"), sym("old-alt-end")]],
                            vec![
                                sym("u_nur"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("ns"), 0],
                                        vec![sym("u>="), sym("hp"), sym("ns")],
                                        vec![sym("u<="), sym("hp"), sym("ne")]
                                    ],
                                    vec![sym("-"), sym("hp"), sym("ns")],
                                    0
                                ]
                            ],
                            vec![
                                sym("u_old"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("os"), 0],
                                        vec![sym("u>="), sym("ob"), sym("os")],
                                        vec![sym("u<="), sym("ob"), sym("oe")]
                                    ],
                                    vec![sym("-"), sym("ob"), sym("os")],
                                    0
                                ]
                            ],
                            vec![
                                sym("f_nur"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("ns"), 0],
                                        vec![sym("u>="), sym("hp"), sym("ns")],
                                        vec![sym("u<="), sym("hp"), sym("ne")]
                                    ],
                                    vec![sym("-"), sym("ne"), sym("hp")],
                                    0
                                ]
                            ],
                            vec![
                                sym("f_old"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("os"), 0],
                                        vec![sym("u>="), sym("ob"), sym("os")],
                                        vec![sym("u<="), sym("ob"), sym("oe")]
                                    ],
                                    vec![sym("-"), sym("oe"), sym("ob")],
                                    0
                                ]
                            ],
                            vec![
                                sym("f_alt"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("as"), 0], vec![sym("u>"), sym("ae"), sym("as")]],
                                    vec![sym("-"), sym("ae"), sym("as")],
                                    0
                                ]
                            ],
                            vec![sym("live0"), sym("i64"), vec![sym("tc-load"), sym("gc-bytes-live")]],
                            vec![
                                sym("thr0"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("live0"), 4611686018427387903],
                                    4611686018427387903,
                                    vec![sym("shl"), sym("live0"), 1]
                                ]
                            ],
                            vec![
                                sym("thr"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("u>"), sym("thr0"), 8388608], sym("thr0"), 8388608]
                            ],
                            vec![
                                sym("delta_old"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("u_old"), sym("live0")],
                                    vec![sym("-"), sym("u_old"), sym("live0")],
                                    0
                                ]
                            ],
                            vec![
                                sym("delta_tot"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("u_nur"), vec![sym("-"), 9223372036854775807, sym("delta_old")]],
                                    9223372036854775807,
                                    vec![sym("+"), sym("u_nur"), sym("delta_old")]
                                ]
                            ],
                            vec![
                                sym("need_gc"),
                                sym("b1"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                    vec![sym("u>"), sym("delta_tot"), sym("thr")]
                                ]
                            ],
                            vec![
                                sym("ep"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], vec![sym("tc-load"), sym("gc-major-cnt")]],
                                    1
                                ]
                            ],
                            vec![
                                sym("need_trim"),
                                sym("b1"),
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("!="),
                                        sym("ep"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70136]], 0]
                                    ],
                                    vec![
                                        sym("or"),
                                        vec![sym("u>"), sym("f_nur"), 8388608],
                                        vec![sym("u>"), sym("f_old"), 8388608],
                                        vec![sym("u>"), sym("f_alt"), 8388608]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("not"), sym("need_gc")], vec![sym("not"), sym("need_trim")]],
                            vec![sym("ret")]
                        ],
                        vec![
                            sym("if"),
                            sym("need_gc"),
                            vec![sym("progn"), vec![sym("tc-store"), sym("is-major"), 1], vec![sym("call-void"), "rt_gc_run"]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("_n"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_lib_trim_tc_unused", sym("tc"), vec![sym("hp-get")], 2097152]
                                ],
                                vec![
                                    sym("ep2"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], vec![sym("tc-load"), sym("gc-major-cnt")]],
                                        1
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70136]],
                                0,
                                sym("ep2")
                            ],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_thread_trim",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), 0]],
                vec![sym("win64"), vec![sym("ret"), 0]],
                vec![sym("wasm32"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                0
                            ],
                            1
                        ],
                        vec![sym("ret"), -1]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("key"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                            ],
                            vec![sym("tc"), sym("i64"), vec![sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70040]], 0],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70072]], 0],
                                    0
                                ]
                            ],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("hp"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70016]], 0]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("call"), "rt_lib_trim_tc_unused", sym("tc"), sym("hp"), 1048576]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Return the complete list of Alien-S v2 PAL, FFI, and --lib lifecycle runtime routines.
pub fn xa_air_rt_pal_routines() -> Val {
    xa_air_rt_pal_concat(vec![
        xa_air_rt_pal_vdso_resolver(),
        xa_air_rt_pal_vdso_clock(),
        xa_air_rt_pal_core_routines(),
        xa_air_rt_pal_fs_routines(),
        xa_air_rt_pal_sync_net_routines(),
        xa_air_rt_pal_compat_routines(),
        xa_air_rt_pal_ffi_routines(),
        xa_air_rt_pal_ffi_scan_routines(),
        xa_air_rt_pal_mut_bytes_core(),
        xa_air_rt_pal_mut_bytes_write(),
        xa_air_rt_pal_lib_trim_routines(),
        xa_air_rt_pal_lib_routines()
    ])
}

