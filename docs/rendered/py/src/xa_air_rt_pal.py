# [Alien pure view (python) | 41 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")

# Return the canonical PAL open-flag bit for the named flag (for cross-target translation).
def xa_pal_open_flag_bit(name):
    if al_equal(name, "rdonly"):
        return 0
    elif al_equal(name, "wronly"):
        return 1
    elif al_equal(name, "rdwr"):
        return 2
    elif al_equal(name, "creat"):
        return 4
    elif al_equal(name, "trunc"):
        return 8
    elif al_equal(name, "append"):
        return 16
    elif al_equal(name, "nonblock"):
        return 32
    elif al_equal(name, "cloexec"):
        return 64
    elif al_equal(name, "nofollow"):
        return 128
    elif al_equal(name, "directory"):
        return 256
    elif al_equal(name, "excl"):
        return 512
    else:
        return -1

# Build a list of n zero bytes tail-recursively for static zero-initialized AIR data buffers.
def xa_air_rt_pal_zeros(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_air_rt_pal_zeros((n - 1), cons(0, acc))

# Tail-recursively flatten a list of routine lists into one list in declaration order.
def xa_air_rt_pal_concat_rev(groups, acc):
    if (groups is None):
        return acc
    else:
        return xa_air_rt_pal_concat_rev(tail(groups), xa_rev_prepend(head(groups), acc))

# Flatten PAL routine groups preserving declaration order.
def xa_air_rt_pal_concat(groups):
    return reverse(xa_air_rt_pal_concat_rev(groups, None))

# Extract k little-endian bytes from an unsigned 64-bit integer for static table emission.
def xa_air_rt_pal_u64_bytes(v, k, acc):
    if (k <= 0):
        return reverse(acc)
    else:
        q = al_div(v, 256)
        return xa_air_rt_pal_u64_bytes(q, (k - 1), cons((v - (q * 256)), acc))

# Flatten a list of 64-bit unsigned words into contiguous little-endian raw bytes.
def xa_air_rt_pal_u64s_bytes(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        bs = xa_air_rt_pal_u64_bytes(head(xs), 8, None)
        return xa_air_rt_pal_u64s_bytes(tail(xs), xa_rev_prepend(bs, acc))

# Return static AIR data declarations for tracked perm slabs, --lib lifecycle and library-thread state, the Darwin
# futex table, and FFI errors. Static zero-libc ELF builds never reference (or emit) the non-string PAL globals.
def xa_air_rt_pal_data():
    return [
        [sym("data"), "rt_perm_chunk_head", "raw", 0],
        [sym("data"), "rt_lib_lifecycle_lock", "raw", 0],
        [sym("data"), "rt_lib_init_state", "raw", 0],
        [sym("data"), "rt_lib_err_active", "raw", 0],
        [sym("data"), "rt_lib_init_owner", "raw", 0],
        [sym("data"), "rt_lib_tc_count", "raw", 0],
        [sym("data"), "rt_mut_bytes_gen", "raw", 0],
        [sym("data"), "rt_lib_tc_key", "raw", 0],
        [sym("data"), "rt_lib_thr_live", "raw", 0],
        [sym("data"), "rt_lib_stopping", "raw", 0],
        [sym("data"), "rt_pool_stop", "raw", 0],
        [sym("data"), "rt_lib_orphan_msgs", "raw", 0],
        [sym("data"), "rt_has_fsgsbase", "raw", 0],
        [sym("data"), "rt_lib_pool_thr", "bytes", xa_air_rt_pal_zeros(128, None)],
        [sym("data"), "rt_lib_init_errbuf", "bytes", xa_air_rt_pal_zeros(256, None)],
        [sym("data"), "rt_pal_futex_table", "bytes", xa_air_rt_pal_zeros(8192, None)],
        [sym("data"), "rt_d_sym_t", "string", "t"],
        [sym("data"), "rt_d_pal_no_avx2", "string", "ALIEN_NO_AVX2"],
        [sym("data"), "rt_d_pal_no_fma3", "string", "ALIEN_FORCE_NO_FMA3"],
        [sym("data"), "rt_d_pal_no_sse42", "string", "ALIEN_NO_SSE42"],
        [sym("data"), "rt_d_pal_no_sse41", "string", "ALIEN_NO_SSE41"],
        [sym("data"), "rt_d_pal_no_avx512", "string", "ALIEN_NO_AVX512"],
        [sym("data"), "rt_d_pal_no_sha_ni", "string", "ALIEN_NO_SHA_NI"],
        [sym("data"), "rt_d_ffi_generic_err", "string", "Alien runtime error"],
        [sym("data"), "rt_d_ffi_null_ptr", "string", "FFI: null pointer\n"],
        [sym("data"), "rt_d_ffi_int_ovf", "string", "FFI: integer out of range\n"],
        [sym("data"), "rt_d_ffi_cstr_nul", "string", "FFI: string contains interior NUL byte\n"],
        [sym("data"), "rt_d_ffi_cstr_term", "string", "FFI: unterminated C string\n"],
        [sym("data"), "rt_d_ffi_oob", "string", "FFI: length or capacity out of bounds\n"],
        [sym("data"), "rt_d_ffi_not_u8v_or_str", "string", "FFI: expected u8-vec or str\n"],
        [sym("data"), "rt_d_ffi_ptr_ovf", "string", "FFI: pointer arithmetic overflow\n"],
        [sym("data"), "rt_d_ffi_state_thread", "string", "FFI: ffi-state-get/set requires main thread\n"],
        [
            sym("data"),
            "rt_d_ffi_handle_thread",
            "string",
            "FFI: ffi-handle-* is not supported on ACR green actors or par-pool workers\n"
        ],
        [sym("data"), "rt_d_mb_revoked", "string", "mut-bytes: slice revoked after export-c return\n"],
        [sym("data"), "rt_d_mb_wrong_thr", "string", "mut-bytes: wrong thread\n"],
        [sym("data"), "rt_d_mb_cap", "string", "c-mut-bytes: too many active borrowed slices (max 64)\n"],
        [sym("data"), "rt_d_ffi_bmi2_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
        [sym("data"), "rt_d_lib_pagesz", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
        [sym("data"), "rt_d_pal_main_stk_top", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
        [sym("data"), "rt_d_pal_auxv_cache", "raw", [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]],
        [
            sym("data"),
            "rt_d_pow10_16",
            "raw",
            xa_air_rt_pal_u64s_bytes([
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
        [sym("data"), "rt_d_lib_init_fail", "string", "alien_lib_init: initialization failed"],
        [
            sym("data"),
            "rt_d_lib_init_reent",
            "string",
            "alien_lib_init: re-entrant call during library initialization"
        ],
        [sym("data"), "rt_d_lib_attach_fail", "string", "alien_lib: thread TC attach failed"],
        [sym("data"), "rt_d_lib_stopping_msg", "string", "alien_lib: library is shutting down"],
        [sym("data"), "rt_d_lib_shutdown_msg", "string", "alien_lib: library has been shut down"]
    ]

# Fast explicit-stack walk collecting deduplicated `call-ext*` C symbol names via direct pointer `eq` and a `!map`
# seen set (zero `(str ...)`/`(sub ...)` allocations and zero O(N^2) list scans), preserving exact order.
# local
# !unique: seen: !map
def xa_air_rt_pal_ext_walk(cur, stk, seen: dict[Any, Any], acc):
    if (not pairp(cur)):
        if (stk is None):
            return acc
        else:
            return xa_air_rt_pal_ext_walk(head(stk), tail(stk), seen, acc)
    elif pairp(head(cur)):
        f = head(cur)
        h = head(f)
        ext_p = (
            pairp(tail(f)) and
            (
                al_eq(h, sym("call-ext-raw")) or
                (
                    al_eq(h, sym("call-ext-raw-void")) or
                    (
                        al_eq(h, sym("call-ext")) or
                        (
                            al_eq(h, sym("call-ext-void")) or
                            (al_eq(h, sym("call-ext-ty")) or al_eq(h, sym("call-ext-raw-ty")))
                        )
                    )
                )
            )
        )
        nm = (None if (not al_truthy(ext_p)) else (nth(1, f) if stringp(nth(1, f)) else (nth(2, f) if (pairp(tail(tail(f))) and stringp(nth(2, f))) else None)))
        nstk = (cons(tail(cur), stk) if pairp(tail(cur)) else stk)
        if (stringp(nm) and (not (nm in seen))):
            return xa_air_rt_pal_ext_walk(tail(f), nstk, map_put(seen, nm, True), cons(nm, acc))
        else:
            return xa_air_rt_pal_ext_walk((tail(f) if symbolp(h) else f), nstk, seen, acc)
    else:
        return xa_air_rt_pal_ext_walk(tail(cur), stk, seen, acc)

# Seed `!map` seen-set from any pre-existing entries in `acc` for `xa-air-rt-pal-ext-names-loop`.
# local
# !unique: m: !map, -> !map
def xa_air_rt_pal_seed_seen(xs, m: dict[Any, Any]) -> dict[Any, Any]:
    if (xs is None):
        return m
    else:
        return xa_air_rt_pal_seed_seen(tail(xs), map_put(m, head(xs), True))

# Collect every C symbol named by a call-ext form inside one PAL form tree (explicit worklist, zero recursion).
# Untyped forms carry the symbol at index 1, the `-ty` variants at index 2 after the return type.
def xa_air_rt_pal_ext_names_loop(stk, acc):
    return xa_air_rt_pal_ext_walk(stk, None, xa_air_rt_pal_seed_seen(acc, {}), acc)

# Return the deduplicated libc/libSystem symbols the runtime itself imports (every PAL call-ext target): the
# complete set of legitimate non-user external references of a relocatable object, also reserved from export-c.
# Pure foreign-memory FFI/scan routines contain no `call-ext` forms and are omitted here to avoid redundant expansion.
def xa_air_rt_pal_import_names():
    return xa_air_rt_pal_ext_names_loop(xa_air_rt_pal_concat([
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

# Probe FSGSBASE and translate PAL open flags to native flag bits.
# local
def xa_air_rt_pal_core_open_flags():
    return [
        [
            sym("routine"),
            "rt_pal_init_fsgsbase",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("x86-64-linux"),
                    [
                        sym("let*"),
                        [
                            [sym("hw2"), sym("i64"), [sym("call-ext-raw"), "getauxval", 0, 26]],
                            [
                                sym("p_no_avx"),
                                sym("i64"),
                                [
                                    sym("call-ext-raw"),
                                    "getenv",
                                    0,
                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_avx2"]], 14]
                                ]
                            ],
                            [
                                sym("p_no_fma"),
                                sym("i64"),
                                [
                                    sym("call-ext-raw"),
                                    "getenv",
                                    0,
                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_fma3"]], 14]
                                ]
                            ],
                            [
                                sym("p_no_sse"),
                                sym("i64"),
                                [
                                    sym("call-ext-raw"),
                                    "getenv",
                                    0,
                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sse42"]], 14]
                                ]
                            ],
                            [
                                sym("no_avx"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("p_no_avx"), 0],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_avx")], 0]],
                                            49
                                        ],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_avx")], 1]],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("no_fma"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("p_no_fma"), 0],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_fma")], 0]],
                                            49
                                        ],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_fma")], 1]],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("no_sse"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("p_no_sse"), 0],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sse")], 0]],
                                            49
                                        ],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sse")], 1]],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "rt_has_fsgsbase"]],
                            0,
                            [sym("if"), [sym("!="), [sym("and"), sym("hw2"), 2], 0], 1, 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("no_sse"), 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0, 2],
                            [
                                sym("if"),
                                [sym("!="), sym("no_avx"), 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0, 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("no_avx"), 0], [sym("=="), sym("no_fma"), 0]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_x64_detect_avx2_fma"],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("p_no_512"),
                                            sym("i64"),
                                            [
                                                sym("call-ext-raw"),
                                                "getenv",
                                                0,
                                                [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_avx512"]], 14]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("=="), sym("p_no_512"), 0],
                                            [
                                                sym("!="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_512")], 0]],
                                                49
                                            ],
                                            [
                                                sym("!="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_512")], 1]],
                                                0
                                            ]
                                        ],
                                        [sym("call-void"), "rt_x64_detect_avx512vl_dq"]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("p_no_s41"),
                                    sym("i64"),
                                    [
                                        sym("call-ext-raw"),
                                        "getenv",
                                        0,
                                        [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sse41"]], 14]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("p_no_s41"), 0],
                                    [
                                        sym("!="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_s41")], 0]],
                                        49
                                    ],
                                    [
                                        sym("!="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_s41")], 1]],
                                        0
                                    ]
                                ],
                                [sym("call-void"), "rt_x64_detect_sse41"]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0, 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("p_no_sha"),
                                    sym("i64"),
                                    [
                                        sym("call-ext-raw"),
                                        "getenv",
                                        0,
                                        [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sha_ni"]], 14]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("p_no_sha"), 0],
                                    [
                                        sym("!="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sha")], 0]],
                                        49
                                    ],
                                    [
                                        sym("!="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sha")], 1]],
                                        0
                                    ]
                                ],
                                [sym("call-void"), "rt_x64_detect_sha_ni"]
                            ]
                        ],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("x86-64-linux-android"),
                    [
                        sym("let*"),
                        [
                            [
                                sym("p_no_avx"),
                                sym("i64"),
                                [
                                    sym("call-ext-raw"),
                                    "getenv",
                                    0,
                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_avx2"]], 14]
                                ]
                            ],
                            [
                                sym("p_no_fma"),
                                sym("i64"),
                                [
                                    sym("call-ext-raw"),
                                    "getenv",
                                    0,
                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_fma3"]], 14]
                                ]
                            ],
                            [
                                sym("p_no_sse"),
                                sym("i64"),
                                [
                                    sym("call-ext-raw"),
                                    "getenv",
                                    0,
                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sse42"]], 14]
                                ]
                            ],
                            [
                                sym("no_avx"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("p_no_avx"), 0],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_avx")], 0]],
                                            49
                                        ],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_avx")], 1]],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("no_fma"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("p_no_fma"), 0],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_fma")], 0]],
                                            49
                                        ],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_fma")], 1]],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("no_sse"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("p_no_sse"), 0],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sse")], 0]],
                                            49
                                        ],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sse")], 1]],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("no_sse"), 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0, 2],
                            [
                                sym("if"),
                                [sym("!="), sym("no_avx"), 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0, 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("no_avx"), 0], [sym("=="), sym("no_fma"), 0]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_x64_detect_avx2_fma"],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("p_no_512"),
                                            sym("i64"),
                                            [
                                                sym("call-ext-raw"),
                                                "getenv",
                                                0,
                                                [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_avx512"]], 14]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("=="), sym("p_no_512"), 0],
                                            [
                                                sym("!="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_512")], 0]],
                                                49
                                            ],
                                            [
                                                sym("!="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_512")], 1]],
                                                0
                                            ]
                                        ],
                                        [sym("call-void"), "rt_x64_detect_avx512vl_dq"]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("p_no_s41"),
                                    sym("i64"),
                                    [
                                        sym("call-ext-raw"),
                                        "getenv",
                                        0,
                                        [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sse41"]], 14]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("p_no_s41"), 0],
                                    [
                                        sym("!="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_s41")], 0]],
                                        49
                                    ],
                                    [
                                        sym("!="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_s41")], 1]],
                                        0
                                    ]
                                ],
                                [sym("call-void"), "rt_x64_detect_sse41"]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0, 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("p_no_sha"),
                                    sym("i64"),
                                    [
                                        sym("call-ext-raw"),
                                        "getenv",
                                        0,
                                        [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sha_ni"]], 14]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("p_no_sha"), 0],
                                    [
                                        sym("!="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sha")], 0]],
                                        49
                                    ],
                                    [
                                        sym("!="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sha")], 1]],
                                        0
                                    ]
                                ],
                                [sym("call-void"), "rt_x64_detect_sha_ni"]
                            ]
                        ],
                        [sym("ret")]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_map_open_flags",
            [[sym("pal_flags"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("out"), sym("i64"), [sym("and"), sym("pal_flags"), 3]]],
                [
                    sym("impl"),
                    [
                        sym("apple"),
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 4], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 512]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 8], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 1024]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 16], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 8]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 32], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 4]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 64], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 16777216]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 128], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 256]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 256], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 1048576]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 512], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 2048]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 1024], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 131072]]
                        ]
                    ],
                    [
                        sym("aarch64"),
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 4], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 64]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 8], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 512]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 16], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 1024]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 32], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 2048]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 64], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 524288]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 128], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 32768]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 256], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 16384]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 512], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 128]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 1024], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 256]]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 4], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 64]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 8], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 512]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 16], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 1024]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 32], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 2048]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 64], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 524288]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 128], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 131072]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 256], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 65536]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 512], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 128]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("pal_flags"), 1024], 0],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), 256]]
                        ]
                    ]
                ],
                [sym("ret"), sym("out")]
            ]
        ]
    ]

# Normalize host errno values for guarded and raw callers.
# local
def xa_air_rt_pal_core_errno():
    return [
        [
            sym("routine"),
            "rt_pal_map_os_errno",
            [[sym("e"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [sym("if"), [sym("<="), sym("e"), 0], [sym("ret"), 22]],
                    [sym("if"), [sym("=="), sym("e"), 11], [sym("ret"), 35]],
                    [sym("if"), [sym("<"), sym("e"), 35], [sym("ret"), sym("e")]],
                    [sym("if"), [sym("=="), sym("e"), 35], [sym("ret"), 11]],
                    [sym("if"), [sym("=="), sym("e"), 36], [sym("ret"), 115]],
                    [sym("if"), [sym("=="), sym("e"), 37], [sym("ret"), 114]],
                    [sym("if"), [sym("=="), sym("e"), 38], [sym("ret"), 88]],
                    [sym("if"), [sym("=="), sym("e"), 39], [sym("ret"), 89]],
                    [sym("if"), [sym("=="), sym("e"), 40], [sym("ret"), 90]],
                    [sym("if"), [sym("=="), sym("e"), 41], [sym("ret"), 91]],
                    [sym("if"), [sym("=="), sym("e"), 42], [sym("ret"), 92]],
                    [sym("if"), [sym("=="), sym("e"), 43], [sym("ret"), 93]],
                    [sym("if"), [sym("=="), sym("e"), 44], [sym("ret"), 94]],
                    [sym("if"), [sym("=="), sym("e"), 45], [sym("ret"), 95]],
                    [sym("if"), [sym("=="), sym("e"), 47], [sym("ret"), 97]],
                    [sym("if"), [sym("=="), sym("e"), 48], [sym("ret"), 98]],
                    [sym("if"), [sym("=="), sym("e"), 49], [sym("ret"), 99]],
                    [sym("if"), [sym("=="), sym("e"), 50], [sym("ret"), 100]],
                    [sym("if"), [sym("=="), sym("e"), 51], [sym("ret"), 101]],
                    [sym("if"), [sym("=="), sym("e"), 52], [sym("ret"), 102]],
                    [sym("if"), [sym("=="), sym("e"), 53], [sym("ret"), 103]],
                    [sym("if"), [sym("=="), sym("e"), 54], [sym("ret"), 104]],
                    [sym("if"), [sym("=="), sym("e"), 55], [sym("ret"), 105]],
                    [sym("if"), [sym("=="), sym("e"), 56], [sym("ret"), 106]],
                    [sym("if"), [sym("=="), sym("e"), 57], [sym("ret"), 107]],
                    [sym("if"), [sym("=="), sym("e"), 58], [sym("ret"), 108]],
                    [sym("if"), [sym("=="), sym("e"), 59], [sym("ret"), 109]],
                    [sym("if"), [sym("=="), sym("e"), 60], [sym("ret"), 110]],
                    [sym("if"), [sym("=="), sym("e"), 61], [sym("ret"), 111]],
                    [sym("if"), [sym("=="), sym("e"), 62], [sym("ret"), 40]],
                    [sym("if"), [sym("=="), sym("e"), 63], [sym("ret"), 36]],
                    [sym("if"), [sym("=="), sym("e"), 64], [sym("ret"), 112]],
                    [sym("if"), [sym("=="), sym("e"), 65], [sym("ret"), 113]],
                    [sym("if"), [sym("=="), sym("e"), 66], [sym("ret"), 39]],
                    [sym("if"), [sym("=="), sym("e"), 69], [sym("ret"), 122]],
                    [sym("if"), [sym("=="), sym("e"), 70], [sym("ret"), 116]],
                    [sym("if"), [sym("=="), sym("e"), 77], [sym("ret"), 37]],
                    [sym("if"), [sym("=="), sym("e"), 78], [sym("ret"), 38]],
                    [sym("if"), [sym("=="), sym("e"), 84], [sym("ret"), 75]],
                    [sym("if"), [sym("=="), sym("e"), 89], [sym("ret"), 125]],
                    [sym("if"), [sym("=="), sym("e"), 90], [sym("ret"), 43]],
                    [sym("if"), [sym("=="), sym("e"), 91], [sym("ret"), 42]],
                    [sym("if"), [sym("=="), sym("e"), 92], [sym("ret"), 84]],
                    [sym("if"), [sym("=="), sym("e"), 94], [sym("ret"), 74]],
                    [sym("if"), [sym("=="), sym("e"), 96], [sym("ret"), 61]],
                    [sym("if"), [sym("=="), sym("e"), 100], [sym("ret"), 71]],
                    [sym("if"), [sym("=="), sym("e"), 101], [sym("ret"), 62]],
                    [sym("if"), [sym("=="), sym("e"), 102], [sym("ret"), 95]],
                    [sym("ret"), 5]
                ],
                [sym("portable"), [sym("ret"), [sym("if"), [sym("<="), sym("e"), 0], 22, sym("e")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_neg_errno",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("ep"), sym("i64"), [sym("call-ext-raw"), "__error", 0]]],
                        [sym("if"), [sym("=="), sym("ep"), 0], [sym("ret"), -22]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("e"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ep")], 0]]
                                ]
                            ],
                            [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
                        ]
                    ]
                ],
                [
                    sym("android"),
                    [
                        sym("let"),
                        [[sym("ep"), sym("i64"), [sym("call-ext-raw"), "__errno", 0]]],
                        [sym("if"), [sym("=="), sym("ep"), 0], [sym("ret"), -22]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("e"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ep")], 0]]
                                ]
                            ],
                            [sym("ret"), [sym("-"), 0, [sym("if"), [sym("<="), sym("e"), 0], 22, sym("e")]]]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), -22]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_neg_errno_raw",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("ep"), sym("i64"), [sym("call-ext-raw"), "__error", 0]]],
                        [sym("if"), [sym("=="), sym("ep"), 0], [sym("ret"), -22]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("e"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ep")], 0]]
                                ]
                            ],
                            [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
                        ]
                    ]
                ],
                [
                    sym("android"),
                    [
                        sym("let"),
                        [[sym("ep"), sym("i64"), [sym("call-ext-raw"), "__errno", 0]]],
                        [sym("if"), [sym("=="), sym("ep"), 0], [sym("ret"), -22]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("e"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ep")], 0]]
                                ]
                            ],
                            [sym("ret"), [sym("-"), 0, [sym("if"), [sym("<="), sym("e"), 0], 22, sym("e")]]]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), -22]]
            ]
        ]
    ]

# Provide PAL mappings, page advice, protection, and JIT memory primitives.
# local
def xa_air_rt_pal_core_memory():
    return [
        [
            sym("routine"),
            "rt_pal_mmap_anon",
            [[sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("call-ext-raw"), "mmap", 0, 0, sym("sz"), 3, 4098, -1, 0]]],
                        [sym("if"), [sym("=="), sym("m"), -1], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), sym("m")]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("sz"), 3, 34, -1, 0]]],
                        [sym("ret"), sym("m")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_mmap_anon_raw",
            [[sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("call-ext-raw"), "mmap", 0, 0, sym("sz"), 3, 4098, -1, 0]]],
                        [sym("if"), [sym("=="), sym("m"), -1], [sym("tailcall"), "rt_pal_neg_errno_raw"]],
                        [sym("ret"), sym("m")]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("sz"), 3, 34, -1, 0]]],
                        [sym("ret"), sym("m")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_munmap",
            [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "munmap", 0, sym("addr"), sym("sz")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("munmap"), sym("addr"), sym("sz")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_munmap_raw",
            [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "munmap", 0, sym("addr"), sym("sz")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno_raw"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("munmap"), sym("addr"), sym("sz")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_mprotect",
            [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")], [sym("prot"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("call-ext-raw"), "mprotect", 0, sym("addr"), sym("sz"), sym("prot")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("mprotect"), sym("addr"), sym("sz"), sym("prot")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_madvise",
            [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")], [sym("advice"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("apple"), [sym("ret"), 0]],
                [sym("windows"), [sym("ret"), 0]],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("madvise"), sym("addr"), sym("sz"), sym("advice")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_mlock",
            [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("apple"), [sym("ret"), -38]],
                [sym("windows"), [sym("ret"), -38]],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("mlock"), sym("addr"), sym("sz")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_mmap_file_ro",
            [[sym("fd"), sym("i64")], [sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("call-ext-raw"), "mmap", 0, 0, sym("sz"), 1, 2, sym("fd"), 0]]],
                        [sym("if"), [sym("=="), sym("m"), -1], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), sym("m")]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("mmap"), 0, sym("sz"), 1, 2, sym("fd"), 0]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_jit_wx",
            [[sym("write_p"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("darwin"),
                    [
                        sym("let"),
                        [[sym("prot_on"), sym("i64"), [sym("if"), [sym("!="), sym("write_p"), 0], 0, 1]]],
                        [sym("call-ext-raw-void"), "pthread_jit_write_protect_np", 0, sym("prot_on")]
                    ]
                ],
                [sym("ios"), [sym("ret")]],
                [sym("ios-sim"), [sym("ret")]],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_jit_alloc",
            [[sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("darwin"),
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("call-ext-raw"), "mmap", 0, 0, sym("sz"), 7, 6146, -1, 0]]],
                        [sym("if"), [sym("=="), sym("m"), -1], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), sym("m")]
                    ]
                ],
                [sym("ios"), [sym("ret"), -38]],
                [sym("ios-sim"), [sym("ret"), -38]],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("mmap"), 0, sym("sz"), 7, 34, -1, 0]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_jit_write_protect",
            [[sym("write_p"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("darwin"),
                    [
                        sym("let"),
                        [[sym("prot_on"), sym("i64"), [sym("if"), [sym("!="), sym("write_p"), 0], 0, 1]]],
                        [sym("call-ext-raw-void"), "pthread_jit_write_protect_np", 0, sym("prot_on")]
                    ]
                ],
                [sym("ios"), [sym("ret")]],
                [sym("ios-sim"), [sym("ret")]],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_jit_icache_invalidate",
            [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("darwin"), [sym("call-ext-raw-void"), "sys_icache_invalidate", 0, sym("addr"), sym("sz")]],
                [sym("ios"), [sym("ret")]],
                [sym("ios-sim"), [sym("ret")]],
                [sym("portable"), [sym("ret")]]
            ]
        ]
    ]

# Return PAL flag translation, 4-class error normalization, and memory management routines.
def xa_air_rt_pal_core_routines():
    __th_1 = xa_air_rt_pal_core_memory()
    __th_2 = xa_append_fast(xa_air_rt_pal_core_errno(), __th_1)
    return xa_append_fast(xa_air_rt_pal_core_open_flags(), __th_2)

# Provide basic thread creation, handle lookup, and joins.
# local
def xa_air_rt_pal_sync_net_threads():
    return [
        [
            sym("routine"),
            "rt_pal_thread_spawn",
            [[sym("fn_ptr"), sym("i64")], [sym("arg"), sym("i64")], [sym("out_tid"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("call-ext-raw"), "pthread_create", 0, sym("out_tid"), 0, sym("fn_ptr"), sym("arg")]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("rc"), 0],
                            [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc")]]]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [sym("call"), "rt_clone_thread", sym("fn_ptr"), sym("arg"), sym("out_tid"), 0]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), sym("rc")]],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_spawn_thread",
            [
                [sym("entry"), sym("i64")],
                [sym("arg"), sym("i64")],
                [sym("sbase"), sym("i64")],
                [sym("ssz"), sym("i64")],
                [sym("tc"), sym("i64")],
                [sym("counted"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("static"),
                    [
                        sym("tailcall"),
                        "rt_clone_thread",
                        sym("entry"),
                        sym("arg"),
                        [sym("+"), sym("sbase"), [sym("-"), sym("ssz"), 16]],
                        sym("tc")
                    ]
                ],
                [
                    sym("linux"),
                    [
                        sym("let*"),
                        [
                            [sym("desc"), sym("i64"), [sym("+"), sym("sbase"), [sym("-"), sym("ssz"), 64]]],
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("desc")]],
                            [sym("attr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]],
                            [sym("hout_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
                        ],
                        [sym("store"), sym("i64"), sym("dp"), 0, sym("entry")],
                        [sym("store"), sym("i64"), sym("dp"), 8, sym("arg")],
                        [sym("store"), sym("i64"), sym("dp"), 16, sym("tc")],
                        [sym("store"), sym("i64"), sym("dp"), 24, [sym("tc-load"), sym("ffi-host-gs")]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hout_i")], 0, 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("arc"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_attr_init", 0, sym("attr_i")]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("arc"), 0],
                                [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("arc")]]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("src"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [
                                                sym("call-ext-raw"),
                                                "pthread_attr_setstack",
                                                0,
                                                sym("attr_i"),
                                                [sym("+"), sym("sbase"), 4096],
                                                [sym("-"), sym("ssz"), 4160]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("src"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                                    [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("src")]]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("counted"), 0],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0, 1]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("crc"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [
                                                sym("call-ext-raw"),
                                                "pthread_create",
                                                0,
                                                sym("hout_i"),
                                                sym("attr_i"),
                                                [sym("sym-addr"), "rt_thr_pthread_start"],
                                                sym("desc")
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                            [
                                sym("if"),
                                [sym("!="), sym("crc"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("counted"), 0],
                                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0, -1]
                                    ],
                                    [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("crc")]]]
                                ]
                            ],
                            [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hout_i")], 0]]
                        ]
                    ]
                ],
                [
                    sym("android"),
                    [
                        sym("let*"),
                        [
                            [sym("hout_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                            [
                                sym("lib_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("counted"), 0],
                                        [
                                            sym("!="),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [sym("rc"), sym("i64"), 0]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hout_i")], 0, 0],
                        [
                            sym("set!"),
                            sym("rc"),
                            [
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
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), sym("rc")]],
                        [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hout_i")], 0]]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("tailcall"),
                        "rt_clone_thread",
                        sym("entry"),
                        sym("arg"),
                        [sym("+"), sym("sbase"), [sym("-"), sym("ssz"), 16]],
                        sym("tc")
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_thread_handle",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), [sym("sys"), sym("gettid")]]],
                [sym("linux"), [sym("ret"), [sym("call-ext-raw"), "pthread_self", 0]]],
                [
                    sym("apple"),
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                            0
                        ],
                        [sym("ret"), [sym("or"), [sym("call-ext-raw"), "pthread_self", 0], [sym("shl"), 1, 63]]]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("android"),
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                            0
                        ],
                        [sym("ret"), [sym("or"), [sym("call-ext-raw"), "pthread_self", 0], [sym("shl"), 1, 63]]]
                    ],
                    [sym("ret"), 0]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("gettid")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_thread_tryjoin",
            [[sym("h"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), 0]],
                [
                    sym("linux"),
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("sext"),
                                sym("i64"),
                                [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_tryjoin_np", 0, sym("h"), 0]]
                            ],
                            0
                        ],
                        [sym("ret"), 1]
                    ],
                    [sym("ret"), 0]
                ],
                [sym("portable"), [sym("ret"), 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_thread_join",
            [[sym("h"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("linux"),
                    [sym("if"), [sym("!="), sym("h"), 0], [sym("call-ext-raw-void"), "pthread_join", 0, sym("h"), 0]],
                    [sym("ret")]
                ],
                [
                    sym("android"),
                    [
                        sym("if"),
                        [sym("<"), sym("h"), 0],
                        [
                            sym("progn"),
                            [sym("call-ext-raw-void"), "pthread_join", 0, [sym("and"), sym("h"), 9223372036854775807], 0],
                            [sym("ret")]
                        ]
                    ],
                    [sym("if"), [sym("!="), sym("h"), 0], [sym("call-ext-raw-void"), "pthread_join", 0, sym("h"), 0]],
                    [sym("ret")]
                ],
                [
                    sym("apple"),
                    [
                        sym("if"),
                        [sym("<"), sym("h"), 0],
                        [sym("call-ext-raw-void"), "pthread_join", 0, [sym("and"), sym("h"), 9223372036854775807], 0]
                    ],
                    [sym("ret")]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ]
    ]

# Provide pthread trampoline setup, teardown, and the fail-closed fallback.
# local
def xa_air_rt_pal_sync_net_trampoline():
    return [
        [
            sym("routine"),
            "rt_pal_pthread_trampoline_prep",
            [[sym("pkt"), sym("i64")], [sym("out_buf"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("pkt")]],
                            [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("out_buf")]],
                            [sym("entry_fn"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 0]],
                            [sym("arg"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8]],
                            [sym("tc"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16]]
                        ],
                        [sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                        [sym("store"), sym("i64"), sym("op"), 0, sym("entry_fn")],
                        [sym("store"), sym("i64"), sym("op"), 8, sym("arg")],
                        [sym("store"), sym("i64"), sym("op"), 16, sym("tc")],
                        [sym("store"), sym("i64"), sym("op"), 24, 0],
                        [
                            sym("let"),
                            [[sym("slim"), sym("i64"), [sym("call"), "rt_pal_stack_limit_raw"]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504]], 0, sym("slim")]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072]], 0, 1],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                                1
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("key"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                    ]
                                ],
                                [sym("call-ext-raw-void"), "pthread_setspecific", 0, sym("key"), sym("tc")],
                                [sym("store"), sym("i64"), sym("op"), 24, 1]
                            ]
                        ],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("android"),
                    [
                        sym("let*"),
                        [
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("pkt")]],
                            [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("out_buf")]],
                            [sym("entry_fn"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 0]],
                            [sym("arg"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8]],
                            [sym("tc"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16]]
                        ],
                        [sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                        [sym("store"), sym("i64"), sym("op"), 0, sym("entry_fn")],
                        [sym("store"), sym("i64"), sym("op"), 8, sym("arg")],
                        [sym("store"), sym("i64"), sym("op"), 16, sym("tc")],
                        [sym("store"), sym("i64"), sym("op"), 24, 0],
                        [
                            sym("let"),
                            [[sym("slim"), sym("i64"), [sym("call"), "rt_pal_stack_limit_raw"]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504]], 0, sym("slim")]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072]], 0, 1],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                                1
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("key"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                    ]
                                ],
                                [sym("call-ext-raw-void"), "pthread_setspecific", 0, sym("key"), sym("tc")],
                                [sym("store"), sym("i64"), sym("op"), 24, 1]
                            ]
                        ],
                        [sym("ret")]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_pthread_trampoline_fini",
            [[sym("tls_bound"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("if"),
                        [sym("!="), sym("tls_bound"), 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("key"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                ]
                            ],
                            [sym("call-ext-raw-void"), "pthread_setspecific", 0, sym("key"), 0]
                        ]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("android"),
                    [
                        sym("if"),
                        [sym("!="), sym("tls_bound"), 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("key"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                ]
                            ],
                            [sym("call-ext-raw-void"), "pthread_setspecific", 0, sym("key"), 0]
                        ]
                    ],
                    [sym("ret")]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_pthread_trampoline",
            [[sym("pkt"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("apple"), [sym("call-ext-raw-void"), "abort", 0], [sym("ret"), 0]],
                [sym("android"), [sym("call-ext-raw-void"), "abort", 0], [sym("ret"), 0]],
                [sym("portable"), [sym("ret"), 0]]
            ]
        ]
    ]

# Start runtime threads with a thread context and optional join handle.
# local
def xa_air_rt_pal_sync_net_spawn_tc():
    return [
        [
            sym("routine"),
            "rt_pal_thread_spawn_tc_opts",
            [
                [sym("entry_fn"), sym("i64")],
                [sym("arg"), sym("i64")],
                [sym("tc"), sym("i64")],
                [sym("out_tid"), sym("i64")],
                [sym("joinable"), sym("i64")],
                [sym("counted"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("entry_fn"), [sym("sym-addr"), "rt_pal_pthread_trampoline_prep"]],
                            [sym("=="), sym("entry_fn"), [sym("sym-addr"), "rt_pal_pthread_trampoline_fini"]]
                        ],
                        [sym("ret"), -22]
                    ],
                    [
                        sym("let"),
                        [[sym("pkt"), sym("i64"), [sym("call-ext-raw"), "malloc", 0, 32]]],
                        [sym("if"), [sym("=="), sym("pkt"), 0], [sym("ret"), -12]],
                        [
                            sym("let"),
                            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("pkt")]]],
                            [sym("store"), sym("i64"), sym("pp"), 0, sym("entry_fn")],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("arg")],
                            [sym("store"), sym("i64"), sym("pp"), 16, sym("tc")],
                            [sym("store"), sym("i64"), sym("pp"), 24, 0]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("attr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64]]],
                                [
                                    sym("rc1"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_attr_init", 0, sym("attr_i")]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("rc1"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                                    [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc1")]]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("joinable"), 0],
                                [sym("call-ext-raw-void"), "pthread_attr_setdetachstate", 0, sym("attr_i"), 2]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("rc2"),
                                        sym("i64"),
                                        [
                                            sym("sext"),
                                            sym("i64"),
                                            [
                                                sym("trunc"),
                                                sym("i32"),
                                                [sym("call-ext-raw"), "pthread_attr_setstacksize", 0, sym("attr_i"), 8388608]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("rc2"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                                        [sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                                        [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc2")]]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("counted"), 0],
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0, 1]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("rc3"),
                                            sym("i64"),
                                            [
                                                sym("sext"),
                                                sym("i64"),
                                                [
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    [
                                                        sym("call-ext-raw"),
                                                        "pthread_create",
                                                        0,
                                                        sym("out_tid"),
                                                        sym("attr_i"),
                                                        [sym("sym-addr"), "rt_pal_pthread_trampoline"],
                                                        sym("pkt")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("rc3"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("!="), sym("counted"), 0],
                                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0, -1]
                                            ],
                                            [sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                                            [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc3")]]]
                                        ]
                                    ],
                                    [sym("ret"), 0]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("android"),
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("entry_fn"), [sym("sym-addr"), "rt_pal_pthread_trampoline_prep"]],
                            [sym("=="), sym("entry_fn"), [sym("sym-addr"), "rt_pal_pthread_trampoline_fini"]]
                        ],
                        [sym("ret"), -22]
                    ],
                    [
                        sym("let"),
                        [[sym("pkt"), sym("i64"), [sym("call-ext-raw"), "malloc", 0, 32]]],
                        [sym("if"), [sym("=="), sym("pkt"), 0], [sym("ret"), -12]],
                        [
                            sym("let"),
                            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("pkt")]]],
                            [sym("store"), sym("i64"), sym("pp"), 0, sym("entry_fn")],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("arg")],
                            [sym("store"), sym("i64"), sym("pp"), 16, sym("tc")],
                            [sym("store"), sym("i64"), sym("pp"), 24, 0]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("attr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64]]],
                                [
                                    sym("rc1"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_attr_init", 0, sym("attr_i")]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("rc1"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                                    [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc1")]]]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("joinable"), 0],
                                    [sym("!="), sym("entry_fn"), [sym("sym-addr"), "rt_pool_worker_entry"]]
                                ],
                                [sym("call-ext-raw-void"), "pthread_attr_setdetachstate", 0, sym("attr_i"), 1]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("rc2"),
                                        sym("i64"),
                                        [
                                            sym("sext"),
                                            sym("i64"),
                                            [
                                                sym("trunc"),
                                                sym("i32"),
                                                [sym("call-ext-raw"), "pthread_attr_setstacksize", 0, sym("attr_i"), 8388608]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("rc2"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                                        [sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                                        [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc2")]]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("counted"), 0],
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0, 1]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("rc3"),
                                            sym("i64"),
                                            [
                                                sym("sext"),
                                                sym("i64"),
                                                [
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    [
                                                        sym("call-ext-raw"),
                                                        "pthread_create",
                                                        0,
                                                        sym("out_tid"),
                                                        sym("attr_i"),
                                                        [sym("sym-addr"), "rt_pal_pthread_trampoline"],
                                                        sym("pkt")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("rc3"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("!="), sym("counted"), 0],
                                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0, -1]
                                            ],
                                            [sym("call-ext-raw-void"), "free", 0, sym("pkt")],
                                            [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc3")]]]
                                        ]
                                    ],
                                    [sym("ret"), 0]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), -38]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_thread_spawn_tc",
            [
                [sym("entry_fn"), sym("i64")],
                [sym("arg"), sym("i64")],
                [sym("tc"), sym("i64")],
                [sym("out_tid"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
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
        [
            sym("routine"),
            "rt_pal_thread_spawn_tc_lib",
            [
                [sym("entry_fn"), sym("i64")],
                [sym("arg"), sym("i64")],
                [sym("tc"), sym("i64")],
                [sym("out_tid"), sym("i64")],
                [sym("counted"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                            0
                        ],
                        [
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
                    [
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
                [sym("portable"), [sym("ret"), -38]]
            ]
        ]
    ]

# Cache OS page size and initial main-stack VMA end from auxv once per process (never reset on shutdown).
# local
def xa_air_rt_pal_sync_net_auxv():
    return [
        [
            sym("routine"),
            "rt_pal_auxv_query",
            [[sym("want_top"), sym("i64")], [sym("fp"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), 0]],
                [sym("apple"), [sym("ret"), 0]],
                [sym("windows"), [sym("ret"), 0]],
                [
                    sym("x86-64-linux"),
                    [sym("if"), [sym("=="), sym("want_top"), 0], [sym("ret"), 4096]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("tp"),
                                sym("ptr"),
                                [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_pal_main_stk_top"]]]
                            ],
                            [sym("ctop"), sym("i64"), [sym("load-acq"), sym("i64"), sym("tp"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("!="), sym("ctop"), 0], [sym("=="), sym("want_top"), 2]],
                            [sym("ret"), sym("ctop")]
                        ],
                        [
                            sym("let"),
                            [[sym("execfn"), sym("i64"), [sym("call-ext-raw"), "getauxval", 0, 31]]],
                            [
                                sym("if"),
                                [sym("=="), sym("execfn"), 0],
                                [sym("progn"), [sym("store-rel"), sym("i64"), sym("tp"), 0, 1], [sym("ret"), 1]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("u>"), sym("execfn"), sym("fp")],
                                    [sym("u<"), [sym("-"), sym("execfn"), sym("fp")], 67108864]
                                ],
                                [
                                    sym("let"),
                                    [[sym("p"), sym("i64"), sym("execfn")], [sym("n"), sym("i64"), 0]],
                                    [
                                        sym("while"),
                                        [
                                            sym("and"),
                                            [sym("<"), sym("n"), 4096],
                                            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0]], 0]
                                        ],
                                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("n"), 4096],
                                        [
                                            sym("let"),
                                            [[sym("end"), sym("i64"), [sym("+"), sym("p"), 1]]],
                                            [
                                                sym("if"),
                                                [sym("u<="), sym("end"), -4096],
                                                [
                                                    sym("let"),
                                                    [[sym("top"), sym("i64"), [sym("and"), [sym("+"), sym("end"), 4095], -4096]]],
                                                    [
                                                        sym("if"),
                                                        [sym("u>"), sym("top"), sym("fp")],
                                                        [sym("progn"), [sym("store-rel"), sym("i64"), sym("tp"), 0, sym("top")], [sym("ret"), sym("top")]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_pal_auxv_cache"]]]]],
                        [
                            sym("if"),
                            [sym("=="), sym("want_top"), 0],
                            [
                                sym("let"),
                                [[sym("cpg"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cp"), 0]]],
                                [sym("if"), [sym("!="), sym("cpg"), 0], [sym("ret"), sym("cpg")]]
                            ],
                            [
                                sym("let"),
                                [[sym("ctop"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cp"), 8]]],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("!="), sym("ctop"), 0], [sym("=="), sym("want_top"), 2]],
                                    [sym("ret"), sym("ctop")]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("pth"), sym("ptr"), [sym("alloca"), 16]],
                                [sym("buf"), sym("ptr"), [sym("alloca"), 512]],
                                [sym("afd"), sym("i64"), -4],
                                [sym("have"), sym("i64"), 0],
                                [sym("pg"), sym("i64"), 4096],
                                [sym("execfn"), sym("i64"), 0],
                                [sym("done"), sym("i64"), 0]
                            ],
                            [sym("store"), sym("i32"), sym("pth"), 0, [sym("trunc"), sym("i32"), 1869770799]],
                            [sym("store"), sym("i32"), sym("pth"), 4, [sym("trunc"), sym("i32"), 1702047587]],
                            [sym("store"), sym("i32"), sym("pth"), 8, [sym("trunc"), sym("i32"), 1630496364]],
                            [sym("store"), sym("i32"), sym("pth"), 12, [sym("trunc"), sym("i32"), 7764085]],
                            [
                                sym("while"),
                                [sym("=="), sym("afd"), -4],
                                [
                                    sym("set!"),
                                    sym("afd"),
                                    [sym("sys"), sym("openat"), -100, [sym("ptr->i64"), sym("pth")], 524288, 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("afd"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("afd"), -24],
                                            [sym("!="), sym("afd"), -23],
                                            [sym("!="), sym("afd"), -12]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("store-rel"), sym("i64"), sym("cp"), 0, 4096],
                                            [sym("if"), [sym("!="), sym("want_top"), 0], [sym("store-rel"), sym("i64"), sym("cp"), 8, 1]]
                                        ]
                                    ],
                                    [sym("ret"), [sym("if"), [sym("=="), sym("want_top"), 0], 4096, 0]]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym("=="), sym("done"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("nr"),
                                            sym("i64"),
                                            [
                                                sym("sys"),
                                                sym("read"),
                                                sym("afd"),
                                                [sym("+"), [sym("ptr->i64"), sym("buf")], sym("have")],
                                                [sym("-"), 512, sym("have")]
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("nr"), -4], [sym("continue")]],
                                    [sym("if"), [sym("<="), sym("nr"), 0], [sym("break")]],
                                    [sym("set!"), sym("have"), [sym("+"), sym("have"), sym("nr")]],
                                    [
                                        sym("let"),
                                        [[sym("off"), sym("i64"), 0]],
                                        [
                                            sym("while"),
                                            [sym("<="), [sym("+"), sym("off"), 16], sym("have")],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("buf")], sym("off")]]],
                                                    [sym("at"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0]],
                                                    [sym("av"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8]]
                                                ],
                                                [sym("if"), [sym("=="), sym("at"), 6], [sym("set!"), sym("pg"), sym("av")]],
                                                [sym("if"), [sym("=="), sym("at"), 31], [sym("set!"), sym("execfn"), sym("av")]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("at"), 0],
                                                    [sym("progn"), [sym("set!"), sym("done"), 1], [sym("break")]]
                                                ]
                                            ],
                                            [sym("set!"), sym("off"), [sym("+"), sym("off"), 16]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("done"), 0],
                                            [
                                                sym("let"),
                                                [[sym("rem"), sym("i64"), [sym("-"), sym("have"), sym("off")]]],
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym(">"), sym("rem"), 0], [sym(">"), sym("off"), 0]],
                                                    [
                                                        sym("memcpy"),
                                                        sym("buf"),
                                                        [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("buf")], sym("off")]],
                                                        sym("rem")
                                                    ]
                                                ],
                                                [sym("set!"), sym("have"), sym("rem")]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("sys-void"), sym("close"), sym("afd")],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<"), sym("pg"), 4096],
                                    [sym(">"), sym("pg"), 65536],
                                    [sym("!="), [sym("and"), sym("pg"), [sym("-"), sym("pg"), 1]], 0]
                                ],
                                [sym("set!"), sym("pg"), 4096]
                            ],
                            [sym("store-rel"), sym("i64"), sym("cp"), 0, sym("pg")],
                            [sym("if"), [sym("=="), sym("want_top"), 0], [sym("ret"), sym("pg")]],
                            [
                                sym("if"),
                                [sym("=="), sym("execfn"), 0],
                                [sym("progn"), [sym("store-rel"), sym("i64"), sym("cp"), 8, 1], [sym("ret"), 1]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("u>"), sym("execfn"), sym("fp")],
                                    [sym("u<"), [sym("-"), sym("execfn"), sym("fp")], 67108864]
                                ],
                                [
                                    sym("let"),
                                    [[sym("p"), sym("i64"), sym("execfn")], [sym("n"), sym("i64"), 0]],
                                    [
                                        sym("while"),
                                        [
                                            sym("and"),
                                            [sym("<"), sym("n"), 4096],
                                            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0]], 0]
                                        ],
                                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("n"), 4096],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("end"), sym("i64"), [sym("+"), sym("p"), 1]],
                                                [sym("pm"), sym("i64"), [sym("-"), sym("pg"), 1]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("u<="), sym("end"), [sym("-"), -1, sym("pm")]],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("top"),
                                                            sym("i64"),
                                                            [sym("and"), [sym("+"), sym("end"), sym("pm")], [sym("xor"), sym("pm"), -1]]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("u>"), sym("top"), sym("fp")],
                                                        [sym("progn"), [sym("store-rel"), sym("i64"), sym("cp"), 8, sym("top")], [sym("ret"), sym("top")]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Expose thread identity, stack bounds, and scheduler yield.
# local
def xa_air_rt_pal_sync_net_stack_and_yield():
    return [
        [
            sym("routine"),
            "rt_pal_tid",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("tid_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [
                                sym("_rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_threadid_np", 0, 0, sym("tid_i")]]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tid_i")], 0]]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("gettid")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_stack_limit",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("self"), sym("i64"), [sym("call-ext-raw"), "pthread_self", 0]],
                            [sym("top"), sym("i64"), [sym("call-ext-raw"), "pthread_get_stackaddr_np", 0, sym("self")]],
                            [sym("sz"), sym("i64"), [sym("call-ext-raw"), "pthread_get_stacksize_np", 0, sym("self")]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("u>"), sym("top"), sym("sz")], [sym("u>="), sym("sz"), 131072]],
                            [sym("ret"), [sym("+"), [sym("-"), sym("top"), sym("sz")], 65536]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("u>"), sym("top"), sym("sz")], [sym("u>="), sym("sz"), 32768]],
                            [sym("ret"), [sym("+"), [sym("-"), sym("top"), sym("sz")], [sym("shr"), sym("sz"), 1]]]
                        ],
                        [sym("ret"), [sym("-"), [sym("fp-get")], 524288]]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [
                                sym("lim"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_main_stk_limit"]], 0]
                            ]
                        ],
                        [sym("if"), [sym("!="), sym("lim"), 0], [sym("ret"), sym("lim")]],
                        [sym("ret"), [sym("-"), [sym("fp-get")], 6291456]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_stack_limit_raw",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("static"),
                    [
                        sym("let"),
                        [
                            [
                                sym("lim"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_main_stk_limit"]], 0]
                            ]
                        ],
                        [sym("if"), [sym("!="), sym("lim"), 0], [sym("ret"), sym("lim")]],
                        [sym("ret"), [sym("-"), [sym("fp-get")], 524288]]
                    ]
                ],
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("fp"), sym("i64"), [sym("fp-get")]],
                            [sym("self"), sym("i64"), [sym("call-ext-raw"), "pthread_self", 0]],
                            [sym("top"), sym("i64"), [sym("call-ext-raw"), "pthread_get_stackaddr_np", 0, sym("self")]],
                            [sym("sz"), sym("i64"), [sym("call-ext-raw"), "pthread_get_stacksize_np", 0, sym("self")]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("u>"), sym("top"), sym("sz")], [sym("!="), sym("sz"), 0]],
                            [
                                sym("let"),
                                [[sym("base"), sym("i64"), [sym("-"), sym("top"), sym("sz")]]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("u>"), sym("fp"), sym("base")], [sym("u<"), sym("fp"), sym("top")]],
                                    [
                                        sym("progn"),
                                        [sym("if"), [sym("u>="), sym("sz"), 131072], [sym("ret"), [sym("+"), sym("base"), 65536]]],
                                        [
                                            sym("if"),
                                            [sym("u>="), sym("sz"), 32768],
                                            [sym("ret"), [sym("+"), sym("base"), [sym("shr"), sym("sz"), 1]]]
                                        ]
                                    ]
                                ],
                                [sym("ret"), -1]
                            ]
                        ],
                        [sym("ret"), [sym("-"), sym("fp"), 524288]]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let*"),
                        [
                            [sym("fp"), sym("i64"), [sym("fp-get")]],
                            [sym("ptop"), sym("i64"), [sym("call"), "rt_pal_auxv_query", 2, 0]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("ptop"), 0],
                                [
                                    sym("and"),
                                    [sym("u>"), sym("ptop"), 1],
                                    [sym("u<"), sym("fp"), sym("ptop")],
                                    [sym("u<"), [sym("-"), sym("ptop"), sym("fp")], 67108864]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("sys"), sym("gettid")], [sym("sys"), sym("getpid")]],
                                [
                                    sym("let*"),
                                    [
                                        [sym("rlim"), sym("ptr"), [sym("alloca"), 16]],
                                        [sym("rrc"), sym("i64"), [sym("sys"), sym("prlimit64"), 0, 3, 0, [sym("ptr->i64"), sym("rlim")]]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("rrc"), 0],
                                        [
                                            sym("let"),
                                            [[sym("slim"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("rlim"), 0], -4096]]],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym("u>="), sym("slim"), 32768], [sym("u<="), sym("slim"), 67108864]],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("top"),
                                                            sym("i64"),
                                                            [
                                                                sym("if"),
                                                                [sym("u>"), sym("ptop"), 1],
                                                                sym("ptop"),
                                                                [sym("call"), "rt_pal_auxv_query", 1, sym("fp")]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("and"), [sym("u>"), sym("top"), 1], [sym("u>"), sym("top"), sym("slim")]],
                                                        [
                                                            sym("let"),
                                                            [[sym("bot"), sym("i64"), [sym("-"), sym("top"), sym("slim")]]],
                                                            [
                                                                sym("if"),
                                                                [sym("and"), [sym("u<"), sym("fp"), sym("top")], [sym("u>"), sym("fp"), sym("bot")]],
                                                                [
                                                                    sym("ret"),
                                                                    [
                                                                        sym("+"),
                                                                        sym("bot"),
                                                                        [sym("if"), [sym("u>="), sym("slim"), 131072], 65536, [sym("shr"), sym("slim"), 1]]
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
                        [
                            sym("let*"),
                            [
                                [sym("attr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64]]],
                                [sym("addr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                                [sym("sz_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                                [sym("self"), sym("i64"), [sym("call-ext-raw"), "pthread_self", 0]],
                                [
                                    sym("rc1"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [sym("call-ext-raw"), "pthread_getattr_np", 0, sym("self"), sym("attr_i")]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("rc1"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("rc2"),
                                            sym("i64"),
                                            [
                                                sym("sext"),
                                                sym("i64"),
                                                [
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    [sym("call-ext-raw"), "pthread_attr_getstack", 0, sym("attr_i"), sym("addr_i"), sym("sz_i")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("call-ext-raw-void"), "pthread_attr_destroy", 0, sym("attr_i")],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("rc2"), 0],
                                        [
                                            sym("let"),
                                            [
                                                [sym("base"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("addr_i")], 0]],
                                                [sym("sz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sz_i")], 0]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym("!="), sym("base"), 0], [sym("u<="), sym("base"), [sym("-"), -1, sym("sz")]]],
                                                [
                                                    sym("let*"),
                                                    [
                                                        [sym("end"), sym("i64"), [sym("+"), sym("base"), sym("sz")]],
                                                        [
                                                            sym("hi"),
                                                            sym("i64"),
                                                            [sym("if"), [sym("u<="), sym("end"), -4097], [sym("+"), sym("end"), 4096], -1]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("and"), [sym("u>"), sym("fp"), sym("base")], [sym("u<"), sym("fp"), sym("hi")]],
                                                        [
                                                            sym("progn"),
                                                            [sym("if"), [sym("u>="), sym("sz"), 131072], [sym("ret"), [sym("+"), sym("base"), 65536]]],
                                                            [
                                                                sym("if"),
                                                                [sym("u>="), sym("sz"), 32768],
                                                                [sym("ret"), [sym("+"), sym("base"), [sym("shr"), sym("sz"), 1]]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("ret"), -1]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("-"), sym("fp"), 524288]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sched_yield",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("apple"), [sym("call-ext-raw-void"), "sched_yield", 0]],
                [sym("portable"), [sym("sys-void"), sym("sched_yield")]]
            ]
        ]
    ]

# Provide futex setup, teardown, wait, and wake across native ABIs.
# local
def xa_air_rt_pal_sync_net_futex():
    return [
        [
            sym("routine"),
            "rt_pal_futex_table_init",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("base"), sym("i64"), [sym("sym-addr"), "rt_pal_futex_table"]], [sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), 64],
                            [
                                sym("let*"),
                                [
                                    [sym("b"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 7]]],
                                    [
                                        sym("rc1"),
                                        sym("i64"),
                                        [
                                            sym("sext"),
                                            sym("i64"),
                                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_mutex_init", 0, sym("b"), 0]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("rc1"), 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("let"),
                                            [[sym("j"), sym("i64"), [sym("-"), sym("i"), 1]]],
                                            [
                                                sym("while"),
                                                [sym(">="), sym("j"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("bj"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("j"), 7]]]],
                                                    [sym("call-ext-raw-void"), "pthread_cond_destroy", 0, [sym("+"), sym("bj"), 64]],
                                                    [sym("call-ext-raw-void"), "pthread_mutex_destroy", 0, sym("bj")],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("bj"), 112]], 0, 0]
                                                ],
                                                [sym("set!"), sym("j"), [sym("-"), sym("j"), 1]]
                                            ]
                                        ],
                                        [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc1")]]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("rc2"),
                                            sym("i64"),
                                            [
                                                sym("sext"),
                                                sym("i64"),
                                                [
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    [sym("call-ext-raw"), "pthread_cond_init", 0, [sym("+"), sym("b"), 64], 0]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("rc2"), 0],
                                        [
                                            sym("progn"),
                                            [sym("call-ext-raw-void"), "pthread_mutex_destroy", 0, sym("b")],
                                            [
                                                sym("let"),
                                                [[sym("j"), sym("i64"), [sym("-"), sym("i"), 1]]],
                                                [
                                                    sym("while"),
                                                    [sym(">="), sym("j"), 0],
                                                    [
                                                        sym("let"),
                                                        [[sym("bj"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("j"), 7]]]],
                                                        [sym("call-ext-raw-void"), "pthread_cond_destroy", 0, [sym("+"), sym("bj"), 64]],
                                                        [sym("call-ext-raw-void"), "pthread_mutex_destroy", 0, sym("bj")],
                                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("bj"), 112]], 0, 0]
                                                    ],
                                                    [sym("set!"), sym("j"), [sym("-"), sym("j"), 1]]
                                                ]
                                            ],
                                            [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc2")]]]
                                        ]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), 112]], 0, 1]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_futex_table_destroy",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("base"), sym("i64"), [sym("sym-addr"), "rt_pal_futex_table"]], [sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), 64],
                            [
                                sym("let"),
                                [[sym("b"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 7]]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), 112]], 0], 0],
                                    [
                                        sym("progn"),
                                        [sym("call-ext-raw-void"), "pthread_cond_destroy", 0, [sym("+"), sym("b"), 64]],
                                        [sym("call-ext-raw-void"), "pthread_mutex_destroy", 0, sym("b")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), 112]], 0, 0]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_futex_wait",
            [[sym("addr"), sym("i64")], [sym("expected"), sym("i64")], [sym("timeout_ns"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("idx"), sym("i64"), [sym("and"), [sym("shr"), sym("addr"), 3], 63]],
                            [
                                sym("b"),
                                sym("i64"),
                                [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], [sym("shl"), sym("idx"), 7]]
                            ],
                            [
                                sym("rc_lk"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_mutex_lock", 0, sym("b")]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("rc_lk"), 0],
                            [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc_lk")]]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("cur"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("addr")], 0]]
                                ],
                                [sym("exp32"), sym("i64"), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("expected")]]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("cur"), sym("exp32")],
                                [sym("progn"), [sym("call-ext-raw-void"), "pthread_mutex_unlock", 0, sym("b")], [sym("ret"), -11]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("timeout_ns"), -1],
                            [sym("progn"), [sym("call-ext-raw-void"), "pthread_mutex_unlock", 0, sym("b")], [sym("ret"), -22]]
                        ],
                        [
                            sym("let"),
                            [[sym("rc_w"), sym("i64"), 0]],
                            [
                                sym("if"),
                                [sym("=="), sym("timeout_ns"), -1],
                                [
                                    sym("set!"),
                                    sym("rc_w"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [sym("call-ext-raw"), "pthread_cond_wait", 0, [sym("+"), sym("b"), 64], sym("b")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                                        [sym("ts"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]
                                    ],
                                    [sym("store"), sym("i64"), sym("ts"), 0, [sym("sdiv"), sym("timeout_ns"), 1000000000]],
                                    [sym("store"), sym("i64"), sym("ts"), 8, [sym("srem"), sym("timeout_ns"), 1000000000]],
                                    [
                                        sym("set!"),
                                        sym("rc_w"),
                                        [
                                            sym("sext"),
                                            sym("i64"),
                                            [
                                                sym("trunc"),
                                                sym("i32"),
                                                [
                                                    sym("call-ext-raw"),
                                                    "pthread_cond_timedwait_relative_np",
                                                    0,
                                                    [sym("+"), sym("b"), 64],
                                                    sym("b"),
                                                    sym("ts_i")
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("call-ext-raw-void"), "pthread_mutex_unlock", 0, sym("b")],
                            [sym("if"), [sym("=="), sym("rc_w"), 0], [sym("ret"), 0]],
                            [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc_w")]]]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("if"), [sym("<"), sym("timeout_ns"), -1], [sym("ret"), -22]],
                    [
                        sym("if"),
                        [sym("=="), sym("timeout_ns"), -1],
                        [sym("ret"), [sym("sys"), sym("futex"), sym("addr"), 128, sym("expected"), 0, 0, 0]],
                        [
                            sym("let*"),
                            [[sym("ts"), sym("ptr"), [sym("alloca"), 16]]],
                            [sym("store"), sym("i64"), sym("ts"), 0, [sym("sdiv"), sym("timeout_ns"), 1000000000]],
                            [sym("store"), sym("i64"), sym("ts"), 8, [sym("srem"), sym("timeout_ns"), 1000000000]],
                            [
                                sym("ret"),
                                [sym("sys"), sym("futex"), sym("addr"), 128, sym("expected"), [sym("ptr->i64"), sym("ts")], 0, 0]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_futex_wake",
            [[sym("addr"), sym("i64")], [sym("count"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("idx"), sym("i64"), [sym("and"), [sym("shr"), sym("addr"), 3], 63]],
                            [
                                sym("b"),
                                sym("i64"),
                                [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], [sym("shl"), sym("idx"), 7]]
                            ],
                            [
                                sym("rc_lk"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_mutex_lock", 0, sym("b")]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("rc_lk"), 0],
                            [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc_lk")]]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc_w"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [sym("call-ext-raw"), "pthread_cond_broadcast", 0, [sym("+"), sym("b"), 64]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("call-ext-raw-void"), "pthread_mutex_unlock", 0, sym("b")],
                            [sym("if"), [sym("=="), sym("rc_w"), 0], [sym("ret"), 0]],
                            [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc_w")]]]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("futex"), sym("addr"), 129, sym("count"), 0, 0, 0]]]
            ]
        ]
    ]

# Translate socket address buffers between the PAL and Darwin layouts.
# local
def xa_air_rt_pal_sync_net_sockaddr():
    return [
        [
            sym("routine"),
            "rt_pal_sockaddr_to_darwin",
            [[sym("src"), sym("i64")], [sym("slen"), sym("i64")], [sym("dst"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("src"), 0], [sym("<"), sym("slen"), 2], [sym(">"), sym("slen"), 128]],
                [sym("ret"), sym("src")]
            ],
            [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("src")], sym("slen")],
            [
                sym("let"),
                [
                    [
                        sym("b0"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("dst")], 0]]
                    ],
                    [
                        sym("b1"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("dst")], 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("b1"), 0],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("b0"), 1], [sym("=="), sym("b0"), 2]],
                        [
                            sym("progn"),
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("dst")],
                                0,
                                [
                                    sym("trunc"),
                                    sym("i8"),
                                    [sym("if"), [sym("and"), [sym("=="), sym("b0"), 1], [sym(">"), sym("slen"), 106]], 106, sym("slen")]
                                ]
                            ],
                            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("dst")], 1, [sym("trunc"), sym("i8"), sym("b0")]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("b0"), 10],
                            [
                                sym("progn"),
                                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("dst")], 0, [sym("trunc"), sym("i8"), sym("slen")]],
                                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("dst")], 1, [sym("trunc"), sym("i8"), 30]]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("ret"), sym("dst")]
        ],
        [
            sym("routine"),
            "rt_pal_sun_path_too_long",
            [[sym("sa"), sym("i64")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("or"), [sym("=="), sym("sa"), 0], [sym("<"), sym("slen"), 3]], [sym("ret"), 0]],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("sa")], 0]],
                    1
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [[sym("n"), sym("i64"), 0], [sym("lim"), sym("i64"), [sym("-"), sym("slen"), 2]]],
                [
                    sym("while"),
                    [sym("<"), sym("n"), sym("lim")],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sa"), 2]], sym("n")]
                            ],
                            0
                        ],
                        [sym("break")]
                    ],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                ],
                [sym("ret"), [sym("if"), [sym(">"), sym("n"), 103], 1, 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sockaddr_len_darwin",
            [[sym("sa"), sym("i64")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("sa"), 0], [sym("<"), sym("slen"), 2]],
                [sym("ret"), sym("slen")]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa")], 1]], 1],
                    [sym(">"), sym("slen"), 106]
                ],
                [sym("ret"), 106]
            ],
            [sym("ret"), sym("slen")]
        ],
        [
            sym("routine"),
            "rt_pal_sockaddr_from_darwin",
            [[sym("addr"), sym("i64")], [sym("addrlen_ptr"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("=="), sym("addr"), 0], [sym("ret")]],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("addrlen_ptr"), 0],
                    [
                        sym("<"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("addrlen_ptr")], 0]],
                        2
                    ]
                ],
                [sym("ret")]
            ],
            [
                sym("let"),
                [
                    [
                        sym("fam"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("addr")], 1]]
                    ]
                ],
                [sym("if"), [sym("=="), sym("fam"), 30], [sym("set!"), sym("fam"), 10]],
                [
                    sym("store"),
                    sym("i16"),
                    [sym("i64->ptr"), sym("addr")],
                    0,
                    [sym("trunc"), sym("i16"), sym("fam")]
                ]
            ],
            [sym("ret")]
        ]
    ]

# Provide socket creation and connection setup on each native ABI.
# local
def xa_air_rt_pal_sync_net_connections():
    return [
        [
            sym("routine"),
            "rt_pal_socket",
            [[sym("domain"), sym("i64")], [sym("stype"), sym("i64")], [sym("proto"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("ddom"), sym("i64"), [sym("if"), [sym("=="), sym("domain"), 10], 30, sym("domain")]],
                            [sym("base_ty"), sym("i64"), [sym("and"), sym("stype"), 255]],
                            [sym("want_nb"), sym("b1"), [sym("!="), [sym("and"), sym("stype"), 2048], 0]],
                            [sym("want_ce"), sym("b1"), [sym("!="), [sym("and"), sym("stype"), 524288], 0]],
                            [
                                sym("fd"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("call-ext-raw"), "socket", 0, sym("ddom"), sym("base_ty"), sym("proto")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("fd"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [
                            sym("let"),
                            [[sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0, [sym("trunc"), sym("i32"), 1]],
                            [sym("call-ext-raw-void"), "setsockopt", 0, sym("fd"), 65535, 4130, sym("one_i"), 4]
                        ],
                        [sym("if"), sym("want_ce"), [sym("call-void"), "rt_pal_fcntl_cloexec", sym("fd")]],
                        [sym("if"), sym("want_nb"), [sym("call-void"), "rt_pal_fcntl_nonblock", sym("fd"), 1]],
                        [sym("ret"), sym("fd")]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("ret"), [sym("sys"), sym("socket"), sym("domain"), sym("stype"), sym("proto")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_bind",
            [[sym("fd"), sym("i64")], [sym("addr"), sym("i64")], [sym("addrlen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_pal_sun_path_too_long", sym("addr"), sym("addrlen")], 0],
                        [sym("ret"), -36]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]],
                            [
                                sym("p"),
                                sym("i64"),
                                [sym("call"), "rt_pal_sockaddr_to_darwin", sym("addr"), sym("addrlen"), sym("sa_i")]
                            ],
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [
                                            sym("call-ext-raw"),
                                            "bind",
                                            0,
                                            sym("fd"),
                                            sym("p"),
                                            [sym("call"), "rt_pal_sockaddr_len_darwin", sym("p"), sym("addrlen")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("bind"), sym("fd"), sym("addr"), sym("addrlen")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_listen",
            [[sym("fd"), sym("i64")], [sym("backlog"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "listen", 0, sym("fd"), sym("backlog")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("listen"), sym("fd"), sym("backlog")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_accept",
            [
                [sym("fd"), sym("i64")],
                [sym("addr"), sym("i64")],
                [sym("addrlen_ptr"), sym("i64")],
                [sym("flags"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("cfd"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("call-ext-raw"), "accept", 0, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("cfd"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("call-void"), "rt_pal_sockaddr_from_darwin", sym("addr"), sym("addrlen_ptr")],
                        [sym("call-void"), "rt_pal_fcntl_cloexec", sym("cfd")],
                        [
                            sym("call-void"),
                            "rt_pal_fcntl_nonblock",
                            sym("cfd"),
                            [sym("if"), [sym("!="), [sym("and"), sym("flags"), 2048], 0], 1, 0]
                        ],
                        [sym("ret"), sym("cfd")]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("ret"), [sym("sys"), sym("accept4"), sym("fd"), sym("addr"), sym("addrlen_ptr"), sym("flags")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_connect",
            [[sym("fd"), sym("i64")], [sym("addr"), sym("i64")], [sym("addrlen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_pal_sun_path_too_long", sym("addr"), sym("addrlen")], 0],
                        [sym("ret"), -36]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]],
                            [
                                sym("p"),
                                sym("i64"),
                                [sym("call"), "rt_pal_sockaddr_to_darwin", sym("addr"), sym("addrlen"), sym("sa_i")]
                            ],
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [
                                            sym("call-ext-raw"),
                                            "connect",
                                            0,
                                            sym("fd"),
                                            sym("p"),
                                            [sym("call"), "rt_pal_sockaddr_len_darwin", sym("p"), sym("addrlen")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("ret"), [sym("sys"), sym("connect"), sym("fd"), sym("addr"), sym("addrlen")]]
                ]
            ]
        ]
    ]

# Provide socket message I/O and map Darwin socket option numbers.
# local
def xa_air_rt_pal_sync_net_messages():
    return [
        [
            sym("routine"),
            "rt_pal_sendto",
            [
                [sym("fd"), sym("i64")],
                [sym("buf"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("flags"), sym("i64")],
                [sym("addr"), sym("i64")],
                [sym("addrlen"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_pal_sun_path_too_long", sym("addr"), sym("addrlen")], 0],
                        [sym("ret"), -36]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]],
                            [
                                sym("p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("addr"), 0],
                                    [sym("call"), "rt_pal_sockaddr_to_darwin", sym("addr"), sym("addrlen"), sym("sa_i")],
                                    0
                                ]
                            ],
                            [sym("dfl0"), sym("i64"), [sym("and"), sym("flags"), -16449]],
                            [
                                sym("dfl"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("flags"), 64], 0],
                                    [sym("or"), sym("dfl0"), 128],
                                    sym("dfl0")
                                ]
                            ],
                            [
                                sym("dlen"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("p"), 0],
                                    [sym("call"), "rt_pal_sockaddr_len_darwin", sym("p"), sym("addrlen")],
                                    0
                                ]
                            ],
                            [
                                sym("rc"),
                                sym("i64"),
                                [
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
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), sym("rc")]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("ret"),
                        [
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
        [
            sym("routine"),
            "rt_pal_sendmsg",
            [[sym("fd"), sym("i64")], [sym("mh"), sym("i64")], [sym("flags"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("dfl0"), sym("i64"), [sym("and"), sym("flags"), -16449]],
                            [
                                sym("dfl"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("flags"), 64], 0],
                                    [sym("or"), sym("dfl0"), 128],
                                    sym("dfl0")
                                ]
                            ],
                            [sym("rc"), sym("i64"), [sym("call-ext-raw"), "sendmsg", 0, sym("fd"), sym("mh"), sym("dfl")]]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), sym("rc")]
                    ]
                ],
                [sym("portable"), [sym("ret"), -38]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_recvfrom",
            [
                [sym("fd"), sym("i64")],
                [sym("buf"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("flags"), sym("i64")],
                [sym("addr"), sym("i64")],
                [sym("addrlen_ptr"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("dfl0"), sym("i64"), [sym("and"), sym("flags"), -65]],
                            [
                                sym("dfl"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("flags"), 64], 0],
                                    [sym("or"), sym("dfl0"), 128],
                                    sym("dfl0")
                                ]
                            ],
                            [
                                sym("rc"),
                                sym("i64"),
                                [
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
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("call-void"), "rt_pal_sockaddr_from_darwin", sym("addr"), sym("addrlen_ptr")],
                        [sym("ret"), sym("rc")]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("ret"),
                        [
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
        [
            sym("routine"),
            "rt_pal_darwin_so_opt",
            [[sym("optname"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("=="), sym("optname"), 1], [sym("ret"), 1]],
            [sym("if"), [sym("=="), sym("optname"), 2], [sym("ret"), 4]],
            [sym("if"), [sym("=="), sym("optname"), 3], [sym("ret"), 4104]],
            [sym("if"), [sym("=="), sym("optname"), 4], [sym("ret"), 4103]],
            [sym("if"), [sym("=="), sym("optname"), 5], [sym("ret"), 16]],
            [sym("if"), [sym("=="), sym("optname"), 6], [sym("ret"), 32]],
            [sym("if"), [sym("=="), sym("optname"), 7], [sym("ret"), 4097]],
            [sym("if"), [sym("=="), sym("optname"), 8], [sym("ret"), 4098]],
            [sym("if"), [sym("=="), sym("optname"), 9], [sym("ret"), 8]],
            [sym("if"), [sym("=="), sym("optname"), 10], [sym("ret"), 256]],
            [sym("if"), [sym("=="), sym("optname"), 13], [sym("ret"), 4224]],
            [sym("if"), [sym("=="), sym("optname"), 15], [sym("ret"), 512]],
            [sym("if"), [sym("=="), sym("optname"), 18], [sym("ret"), 4100]],
            [sym("if"), [sym("=="), sym("optname"), 19], [sym("ret"), 4099]],
            [sym("if"), [sym("=="), sym("optname"), 20], [sym("ret"), 4102]],
            [sym("if"), [sym("=="), sym("optname"), 21], [sym("ret"), 4101]],
            [sym("ret"), -1]
        ]
    ]

# Provide socket option access, name queries, shutdown, and polling.
# local
def xa_air_rt_pal_sync_net_options_and_poll():
    return [
        [
            sym("routine"),
            "rt_pal_setsockopt",
            [
                [sym("fd"), sym("i64")],
                [sym("level"), sym("i64")],
                [sym("optname"), sym("i64")],
                [sym("optval"), sym("i64")],
                [sym("optlen"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [sym("dlvl"), sym("i64"), [sym("if"), [sym("=="), sym("level"), 1], 65535, sym("level")]],
                            [
                                sym("dopt"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("level"), 1],
                                    [sym("call"), "rt_pal_darwin_so_opt", sym("optname")],
                                    sym("optname")
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("dopt"), 0], [sym("ret"), -92]],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("level"), 41], [sym("=="), sym("optname"), 26]],
                            [sym("set!"), sym("dopt"), 27]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [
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
                            [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("ret"),
                        [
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
        [
            sym("routine"),
            "rt_pal_getsockopt",
            [
                [sym("fd"), sym("i64")],
                [sym("level"), sym("i64")],
                [sym("optname"), sym("i64")],
                [sym("optval"), sym("i64")],
                [sym("optlen_ptr"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [sym("dlvl"), sym("i64"), [sym("if"), [sym("=="), sym("level"), 1], 65535, sym("level")]],
                            [
                                sym("dopt"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("level"), 1],
                                    [sym("call"), "rt_pal_darwin_so_opt", sym("optname")],
                                    sym("optname")
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("dopt"), 0], [sym("ret"), -92]],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("level"), 41], [sym("=="), sym("optname"), 26]],
                            [sym("set!"), sym("dopt"), 27]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [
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
                            [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("ret"),
                        [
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
        [
            sym("routine"),
            "rt_pal_getsockname",
            [[sym("fd"), sym("i64")], [sym("addr"), sym("i64")], [sym("addrlen_ptr"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), -38]],
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("call-ext-raw"), "getsockname", 0, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("call-void"), "rt_pal_sockaddr_from_darwin", sym("addr"), sym("addrlen_ptr")],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("call-ext-raw"), "getsockname", 0, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_getpeername",
            [[sym("fd"), sym("i64")], [sym("addr"), sym("i64")], [sym("addrlen_ptr"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), -38]],
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("call-ext-raw"), "getpeername", 0, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("call-void"), "rt_pal_sockaddr_from_darwin", sym("addr"), sym("addrlen_ptr")],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("call-ext-raw"), "getpeername", 0, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_shutdown",
            [[sym("fd"), sym("i64")], [sym("how"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "shutdown", 0, sym("fd"), sym("how")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("shutdown"), sym("fd"), sym("how")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_poll",
            [[sym("fds"), sym("i64")], [sym("nfds"), sym("i64")], [sym("timeout_ms"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("call-ext-raw"), "poll", 0, sym("fds"), sym("nfds"), sym("timeout_ms")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), sym("rc")]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("if"),
                        [sym("<"), sym("timeout_ms"), 0],
                        [sym("ret"), [sym("sys"), sym("ppoll"), sym("fds"), sym("nfds"), 0, 0, 8]],
                        [
                            sym("let"),
                            [[sym("ts"), sym("ptr"), [sym("alloca"), 16]]],
                            [sym("store"), sym("i64"), sym("ts"), 0, [sym("sdiv"), sym("timeout_ms"), 1000]],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ts"),
                                8,
                                [sym("*"), [sym("srem"), sym("timeout_ms"), 1000], 1000000]
                            ],
                            [
                                sym("ret"),
                                [sym("sys"), sym("ppoll"), sym("fds"), sym("nfds"), [sym("ptr->i64"), sym("ts")], 0, 8]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Return PAL threading, stack bounds, Darwin 64-bucket futex parking table, and socket routines.
def xa_air_rt_pal_sync_net_routines():
    __th_1 = xa_air_rt_pal_sync_net_options_and_poll()
    __th_2 = xa_append_fast(xa_air_rt_pal_sync_net_messages(), __th_1)
    __th_3 = xa_append_fast(xa_air_rt_pal_sync_net_connections(), __th_2)
    __th_4 = xa_append_fast(xa_air_rt_pal_sync_net_sockaddr(), __th_3)
    __th_5 = xa_append_fast(xa_air_rt_pal_sync_net_futex(), __th_4)
    __th_6 = xa_append_fast(xa_air_rt_pal_sync_net_stack_and_yield(), __th_5)
    __th_7 = xa_append_fast(xa_air_rt_pal_sync_net_auxv(), __th_6)
    __th_8 = xa_append_fast(xa_air_rt_pal_sync_net_spawn_tc(), __th_7)
    __th_9 = xa_append_fast(xa_air_rt_pal_sync_net_trampoline(), __th_8)
    return xa_append_fast(xa_air_rt_pal_sync_net_threads(), __th_9)

# Emit the cold stock Linux ELF64 vDSO resolver. Other targets never call these helpers.
# local
def xa_air_rt_pal_vdso_resolver():
    return [
        [
            sym("routine"),
            "rt_pal_vdso_ehdr",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("p"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("p"), 0], [sym("ret"), 0]],
                [
                    sym("while"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0], 0],
                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 8]]
                ],
                [sym("set!"), sym("p"), [sym("+"), sym("p"), 8]],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), 64],
                        [
                            sym("let"),
                            [[sym("tag"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]]],
                            [sym("if"), [sym("=="), sym("tag"), 0], [sym("ret"), 0]],
                            [
                                sym("if"),
                                [sym("=="), sym("tag"), 33],
                                [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8]]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 16]]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_vdso_copy",
            [[sym("dst"), sym("i64")], [sym("src"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("fds"), sym("ptr"), [sym("alloca"), 8]]],
                [
                    sym("if"),
                    [sym("!="), [sym("sys"), sym("pipe2"), [sym("ptr->i64"), sym("fds")], 524288], 0],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [sym("rd"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fds"), 0]]],
                        [sym("wr"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fds"), 4]]],
                        [sym("got"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("sys"), sym("write"), sym("wr"), sym("src"), sym("n")], sym("n")],
                        [sym("set!"), sym("got"), [sym("sys"), sym("read"), sym("rd"), sym("dst"), sym("n")]]
                    ],
                    [sym("sys-void"), sym("close"), sym("wr")],
                    [sym("sys-void"), sym("close"), sym("rd")],
                    [sym("ret"), [sym("if"), [sym("=="), sym("got"), sym("n")], 1, 0]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_vdso_symbol",
            [
                [sym("page"), sym("i64")],
                [sym("dyn"), sym("i64")],
                [sym("dynsz"), sym("i64")],
                [sym("loadva"), sym("i64")],
                [sym("filesz"), sym("i64")]
            ],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("hash"), sym("i64"), -1],
                    [sym("symtab"), sym("i64"), -1],
                    [sym("strtab"), sym("i64"), -1],
                    [sym("strsz"), sym("i64"), 0],
                    [sym("syment"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0],
                    [sym("limit"), sym("i64"), [sym("if"), [sym("<"), sym("filesz"), 4096], sym("filesz"), 4096]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("dynsz")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("ent"),
                                sym("ptr"),
                                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("page"), sym("dyn")], sym("i")]]
                            ],
                            [sym("tag"), sym("i64"), [sym("load"), sym("i64"), sym("ent"), 0]],
                            [sym("v"), sym("i64"), [sym("load"), sym("i64"), sym("ent"), 8]],
                            [
                                sym("off"),
                                sym("i64"),
                                [sym("if"), [sym("u>="), sym("v"), sym("loadva")], [sym("-"), sym("v"), sym("loadva")], -1]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("tag"), 0], [sym("break")]],
                        [sym("if"), [sym("=="), sym("tag"), 4], [sym("set!"), sym("hash"), sym("off")]],
                        [sym("if"), [sym("=="), sym("tag"), 5], [sym("set!"), sym("strtab"), sym("off")]],
                        [sym("if"), [sym("=="), sym("tag"), 6], [sym("set!"), sym("symtab"), sym("off")]],
                        [sym("if"), [sym("=="), sym("tag"), 10], [sym("set!"), sym("strsz"), sym("v")]],
                        [sym("if"), [sym("=="), sym("tag"), 11], [sym("set!"), sym("syment"), sym("v")]]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 16]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("i"), sym("dynsz")],
                        [sym("!="), sym("syment"), 24],
                        [sym("<"), sym("hash"), 0],
                        [sym(">"), sym("hash"), [sym("-"), sym("limit"), 8]],
                        [sym("<"), sym("symtab"), 0],
                        [sym(">"), sym("symtab"), sym("limit")],
                        [sym("<"), sym("strtab"), 0],
                        [sym(">"), sym("strtab"), sym("limit")],
                        [sym("<="), sym("strsz"), 0],
                        [sym(">"), sym("strsz"), [sym("-"), sym("limit"), sym("strtab")]]
                    ],
                    [sym("ret"), 0, 0]
                ],
                [
                    sym("let*"),
                    [
                        [sym("h"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("page"), sym("hash")]]],
                        [sym("buckets"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("h"), 0]]],
                        [sym("n"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("h"), 4]]],
                        [sym("arm"), sym("i64"), [sym("arch-id")]],
                        [
                            sym("name"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("arm"), 1],
                                [sym("val->i64"), [sym("data"), "rt_d_vdso_clock_a64"]],
                                [sym("val->i64"), [sym("data"), "rt_d_vdso_clock_x64"]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<="), sym("buckets"), 0],
                            [sym("<="), sym("n"), 1],
                            [
                                sym(">"),
                                [sym("*"), [sym("+"), sym("buckets"), sym("n")], 4],
                                [sym("-"), [sym("-"), sym("limit"), sym("hash")], 8]
                            ],
                            [sym(">"), [sym("*"), sym("n"), 24], [sym("-"), sym("limit"), sym("symtab")]]
                        ],
                        [sym("ret"), 0, 0]
                    ],
                    [sym("set!"), sym("i"), 1],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("n")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("s"),
                                    sym("ptr"),
                                    [sym("i64->ptr"), [sym("+"), [sym("+"), sym("page"), sym("symtab")], [sym("*"), sym("i"), 24]]]
                                ],
                                [sym("noff"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("s"), 0]]],
                                [sym("info"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("s"), 4]]],
                                [sym("shndx"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("s"), 6]]],
                                [sym("va"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 8]],
                                [sym("sz"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 16]],
                                [
                                    sym("off"),
                                    sym("i64"),
                                    [sym("if"), [sym("u>="), sym("va"), sym("loadva")], [sym("-"), sym("va"), sym("loadva")], -1]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("or"), [sym("=="), sym("info"), 18], [sym("=="), sym("info"), 34]],
                                    [sym(">"), sym("shndx"), 0],
                                    [sym("<"), sym("shndx"), 65280],
                                    [sym(">"), sym("off"), 0],
                                    [sym("<"), sym("off"), sym("filesz")],
                                    [sym(">"), sym("sz"), 0],
                                    [sym("<="), sym("sz"), [sym("-"), sym("filesz"), sym("off")]],
                                    [sym("or"), [sym("=="), sym("arm"), 0], [sym("=="), [sym("and"), sym("off"), 3], 0]],
                                    [sym("<"), sym("noff"), sym("strsz")]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("ns"), sym("i64"), [sym("+"), [sym("+"), sym("page"), sym("strtab")], sym("noff")]],
                                        [sym("j"), sym("i64"), 0]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("and"), [sym("<"), sym("j"), [sym("-"), sym("strsz"), sym("noff")]], [sym("<"), sym("j"), 24]],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("a"),
                                                    sym("i64"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ns")], sym("j")]]
                                                ],
                                                [
                                                    sym("b"),
                                                    sym("i64"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name")], sym("j")]]
                                                ]
                                            ],
                                            [sym("if"), [sym("!="), sym("a"), sym("b")], [sym("break")]],
                                            [sym("if"), [sym("=="), sym("a"), 0], [sym("ret"), sym("off"), sym("sz")]]
                                        ],
                                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("ret"), 0, 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_vdso_lookup",
            [[sym("base"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("<="), sym("base"), 0],
                    [sym(">"), sym("base"), 9223372036854710272],
                    [sym("!="), [sym("and"), sym("base"), 4095], 0]
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let*"),
                [
                    [sym("bp"), sym("ptr"), [sym("alloca"), 4096]],
                    [sym("page"), sym("i64"), [sym("ptr->i64"), sym("bp")]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_pal_vdso_copy", sym("page"), sym("base"), 4096], 0],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0]], 1179403647],
                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 4]], 258],
                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 6]], 1],
                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 16]], 3],
                        [
                            sym("!="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 18]],
                            [sym("if"), [sym("=="), [sym("arch-id")], 1], 183, 62]
                        ],
                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 20]], 1],
                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 52]], 64],
                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 54]], 56]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [sym("phoff"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 32]],
                        [sym("n"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 56]]],
                        [sym("loadva"), sym("i64"), 0],
                        [sym("filesz"), sym("i64"), 0],
                        [sym("dyn"), sym("i64"), -1],
                        [sym("dynva"), sym("i64"), 0],
                        [sym("dynsz"), sym("i64"), 0],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("phoff"), 64],
                            [sym("<="), sym("n"), 0],
                            [sym(">"), sym("phoff"), [sym("-"), 4096, [sym("*"), sym("n"), 56]]]
                        ],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("n")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("p"),
                                    sym("ptr"),
                                    [sym("i64->ptr"), [sym("+"), [sym("+"), sym("page"), sym("phoff")], [sym("*"), sym("i"), 56]]]
                                ],
                                [sym("tag"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 0]]],
                                [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 8]],
                                [sym("va"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 16]],
                                [sym("sz"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 32]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tag"), 1],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("!="), sym("filesz"), 0],
                                            [sym("!="), sym("off"), 0],
                                            [sym("<"), sym("va"), 0],
                                            [sym("<"), sym("sz"), [sym("+"), sym("phoff"), [sym("*"), sym("n"), 56]]],
                                            [sym(">"), sym("sz"), 65536],
                                            [sym("<"), [sym("load"), sym("i64"), sym("p"), 40], sym("sz")],
                                            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 4]], 5]
                                        ],
                                        [sym("ret"), 0]
                                    ],
                                    [sym("set!"), sym("loadva"), sym("va")],
                                    [sym("set!"), sym("filesz"), sym("sz")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tag"), 2],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("!="), sym("dyn"), -1],
                                            [sym("<"), sym("off"), 64],
                                            [sym("<="), sym("sz"), 0],
                                            [sym("!="), [sym("and"), sym("sz"), 15], 0]
                                        ],
                                        [sym("ret"), 0]
                                    ],
                                    [sym("set!"), sym("dyn"), sym("off")],
                                    [sym("set!"), sym("dynva"), sym("va")],
                                    [sym("set!"), sym("dynsz"), sym("sz")]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("let"),
                        [[sym("limit"), sym("i64"), [sym("if"), [sym("<"), sym("filesz"), 4096], sym("filesz"), 4096]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("dyn"), 0],
                                [sym(">"), sym("dyn"), sym("limit")],
                                [sym("u<"), sym("dynva"), sym("loadva")],
                                [sym("!="), [sym("-"), sym("dynva"), sym("loadva")], sym("dyn")],
                                [sym(">"), sym("dynsz"), [sym("-"), sym("limit"), sym("dyn")]]
                            ],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("off"), sym("i64")], [sym("size"), sym("i64")]],
                        [
                            sym("call"),
                            "rt_pal_vdso_symbol",
                            sym("page"),
                            sym("dyn"),
                            sym("dynsz"),
                            sym("loadva"),
                            sym("filesz")
                        ],
                        [sym("if"), [sym("=="), sym("off"), 0], [sym("ret"), 0]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("p"),
                                    sym("i64"),
                                    [sym("if"), [sym("<"), sym("off"), 4096], 4096, [sym("and"), sym("off"), -4096]]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("p"), [sym("+"), sym("off"), sym("size")]],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("call"), "rt_pal_vdso_copy", sym("page"), [sym("+"), sym("base"), sym("p")], 1], 0],
                                    [sym("ret"), 0]
                                ],
                                [sym("set!"), sym("p"), [sym("+"), sym("p"), 4096]]
                            ]
                        ],
                        [sym("ret"), [sym("+"), sym("base"), sym("off")]]
                    ]
                ]
            ]
        ]
    ]

# Emit stock clock dispatch and its compiler-visible builtin overrides. Keep all other targets on their old paths.
# local
def xa_air_rt_pal_vdso_clock():
    return [
        [
            sym("routine"),
            "rt_pal_vdso_probe",
            [[sym("entry"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2], [sym("ret"), 0]],
            [
                sym("let-mv"),
                [[sym("old"), sym("i64")], [sym("won"), sym("b1")]],
                [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("entry")], 0, 0, -1],
                [sym("if"), [sym("not"), sym("won")], [sym("ret"), sym("old")]],
                [
                    sym("let"),
                    [[sym("fn"), sym("i64"), [sym("call"), "rt_pal_vdso_lookup", [sym("call"), "rt_pal_vdso_ehdr"]]]],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("entry")],
                        0,
                        [sym("if"), [sym("=="), sym("fn"), 0], -2, sym("fn")]
                    ],
                    [sym("ret"), sym("fn")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_vdso_gettime",
            [[sym("clk"), sym("i64")], [sym("ts_i"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("static"), [sym("tailcall"), "rt_pal_vdso_gettime_raw", sym("clk"), sym("ts_i")]],
                [
                    sym("linux-glibc"),
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("sext"),
                                sym("i64"),
                                [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "clock_gettime", 0, sym("clk"), sym("ts_i")]]
                            ],
                            0
                        ],
                        [sym("ret"), 0]
                    ],
                    [sym("ret"), [sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]
                ],
                [sym("linux"), [sym("tailcall"), "rt_pal_vdso_gettime_raw", sym("clk"), sym("ts_i")]],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_vdso_gettime_raw",
            [[sym("clk"), sym("i64")], [sym("ts_i"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("linux"),
                    [
                        sym("let*"),
                        [
                            [sym("clo"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_vdso_clock_clo"]]],
                            [sym("entry"), sym("i64"), [sym("+"), sym("clo"), 8]],
                            [sym("fn"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("entry")], 0]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("fn"), 0],
                            [sym("set!"), sym("fn"), [sym("call"), "rt_pal_vdso_probe", sym("entry")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("fn"), 0],
                                [
                                    sym("=="),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [
                                                sym("val->i64"),
                                                [
                                                    sym("call-clo"),
                                                    [sym("i64->val"), [sym("or"), sym("clo"), 4]],
                                                    [sym("i64->val"), sym("clk")],
                                                    [sym("i64->val"), sym("ts_i")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    0
                                ]
                            ],
                            [sym("ret"), 0]
                        ],
                        [sym("ret"), [sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sys_time_ns",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 1],
            [
                sym("let"),
                [[sym("tot"), sym("i64"), 0]],
                [
                    sym("impl"),
                    [sym("apple"), [sym("set!"), sym("tot"), [sym("call"), "rt_pal_clock_ns"]]],
                    [
                        sym("linux"),
                        [
                            sym("let"),
                            [[sym("ts-i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("call"), "rt_pal_vdso_gettime", 1, sym("ts-i")], 0],
                                [sym("ret"), [sym("fix-word"), 0]]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("sec"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ts-i")], 0]],
                                    [sym("ns"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ts-i")], 8]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("u>"), sym("sec"), 9223372036],
                                        [sym("u>="), sym("ns"), 1000000000],
                                        [sym("and"), [sym("=="), sym("sec"), 9223372036], [sym(">"), sym("ns"), 854775807]]
                                    ],
                                    [sym("ret"), [sym("fix-word"), 0]]
                                ],
                                [sym("set!"), sym("tot"), [sym("+"), [sym("*"), sym("sec"), 1000000000], sym("ns")]]
                            ]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("let*"),
                            [
                                [sym("ts"), sym("ptr"), [sym("alloca"), 16]],
                                [sym("rc"), sym("i64"), [sym("sys"), sym("clock_gettime"), 1, [sym("ptr->i64"), sym("ts")]]]
                            ],
                            [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), [sym("fix-word"), 0]]],
                            [
                                sym("set!"),
                                sym("tot"),
                                [
                                    sym("+"),
                                    [sym("*"), [sym("load"), sym("i64"), sym("ts"), 0], 1000000000],
                                    [sym("load"), sym("i64"), sym("ts"), 8]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">="), sym("tot"), 0],
                        [sym("=="), [sym("sar"), [sym("shl"), sym("tot"), 3], 3], sym("tot")]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("tot"), 3]]]
                ],
                [sym("ret"), [sym("call-rt"), "rt_u64_to_val", sym("tot")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sys_wall_seconds",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 1],
            [
                sym("let"),
                [[sym("ts-i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts-i")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts-i")], 8, 0],
                [
                    sym("if"),
                    [sym("<"), [sym("call"), "rt_pal_vdso_gettime", 0, sym("ts-i")], 0],
                    [sym("ret"), [sym("fix-word"), -8]]
                ],
                [
                    sym("let"),
                    [[sym("sec"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ts-i")], 0]]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym(">="), sym("sec"), 0],
                            [sym("=="), [sym("sar"), [sym("shl"), sym("sec"), 3], 3], sym("sec")]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("sec"), 3]]]
                    ],
                    [sym("ret"), [sym("fix-word"), -8]]
                ]
            ]
        ]
    ]

# Bridge Linux memory, open, RNG, clock, and futex calls to native APIs.
# local
def xa_air_rt_pal_compat_memory_and_time():
    return [
        [
            sym("routine"),
            "rt_pal_sys_mmap",
            [
                [sym("addr"), sym("i64")],
                [sym("sz"), sym("i64")],
                [sym("prot"), sym("i64")],
                [sym("flags"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("off"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("dfl"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("flags"), 1], 0], 1, 2]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("flags"), 16], 0],
                            [sym("set!"), sym("dfl"), [sym("or"), sym("dfl"), 16]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("flags"), 32], 0],
                            [sym("set!"), sym("dfl"), [sym("or"), sym("dfl"), 4096]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("m"),
                                    sym("i64"),
                                    [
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
                            [sym("if"), [sym("=="), sym("m"), -1], [sym("tailcall"), "rt_pal_neg_errno"]],
                            [sym("ret"), sym("m")]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("ret"),
                        [sym("sys"), sym("mmap"), sym("addr"), sym("sz"), sym("prot"), sym("flags"), sym("fd"), sym("off")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_openat",
            [
                [sym("dirfd"), sym("i64")],
                [sym("path"), sym("i64")],
                [sym("lfl"), sym("i64")],
                [sym("mode"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("pfl"), sym("i64"), [sym("and"), sym("lfl"), 3]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("lfl"), 64], 0],
                            [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 4]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("lfl"), 128], 0],
                            [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 512]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("lfl"), 512], 0],
                            [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 8]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("lfl"), 1024], 0],
                            [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 16]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("lfl"), 2048], 0],
                            [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 32]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("lfl"), 524288], 0],
                            [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 64]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("lfl"), 32768], 0],
                            [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 128]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("lfl"), 16384], 0],
                            [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 256]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("lfl"), 256], 0],
                            [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 1024]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("dfd"), sym("i64"), [sym("if"), [sym("=="), sym("dirfd"), -100], -2, sym("dirfd")]],
                                [sym("os_fl"), sym("i64"), [sym("call"), "rt_pal_map_open_flags", sym("pfl")]],
                                [
                                    sym("fd"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [sym("call-ext-raw"), "openat", 3, sym("dfd"), sym("path"), sym("os_fl"), sym("mode")]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("<"), sym("fd"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                            [sym("ret"), sym("fd")]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("ret"), [sym("sys"), sym("openat"), sym("dirfd"), sym("path"), sym("lfl"), sym("mode")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_getrandom",
            [[sym("buf"), sym("i64")], [sym("n"), sym("i64")], [sym("flags"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_pal_getrandom", sym("buf"), sym("n")]
        ],
        [
            sym("routine"),
            "rt_pal_sys_clock_gettime",
            [[sym("clk"), sym("i64")], [sym("ts_i"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("dclk"), sym("i64"), [sym("if"), [sym("=="), sym("clk"), 1], 6, sym("clk")]],
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "clock_gettime", 0, sym("dclk"), sym("ts_i")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_nanosleep",
            [[sym("req"), sym("i64")], [sym("rem"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "nanosleep", 0, sym("req"), sym("rem")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("nanosleep"), sym("req"), sym("rem")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_futex",
            [
                [sym("addr"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("val"), sym("i64")],
                [sym("ts_i"), sym("i64")],
                [sym("u2"), sym("i64")],
                [sym("v3"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("cmd"), sym("i64"), [sym("and"), sym("op"), 127]]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("cmd"), 0], [sym("=="), sym("cmd"), 9]],
                    [
                        sym("if"),
                        [sym("=="), sym("ts_i"), 0],
                        [sym("tailcall"), "rt_pal_futex_wait", sym("addr"), sym("val"), -1],
                        [
                            sym("let*"),
                            [
                                [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]],
                                [sym("sec"), sym("i64"), [sym("load"), sym("i64"), sym("tp"), 0]],
                                [sym("nsec"), sym("i64"), [sym("load"), sym("i64"), sym("tp"), 8]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<"), sym("sec"), 0],
                                    [sym("<"), sym("nsec"), 0],
                                    [sym(">="), sym("nsec"), 1000000000]
                                ],
                                [sym("ret"), -22]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ns"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym(">"), sym("sec"), 9223372036],
                                                [sym("and"), [sym("=="), sym("sec"), 9223372036], [sym(">"), sym("nsec"), 854775807]]
                                            ],
                                            9223372036854775807,
                                            [sym("+"), [sym("*"), sym("sec"), 1000000000], sym("nsec")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("cmd"), 9],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("now_ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                                            [
                                                sym("crc"),
                                                sym("i64"),
                                                [
                                                    sym("call"),
                                                    "rt_pal_sys_clock_gettime",
                                                    [sym("if"), [sym("!="), [sym("and"), sym("op"), 256], 0], 0, 1],
                                                    sym("now_ts")
                                                ]
                                            ]
                                        ],
                                        [sym("if"), [sym("<"), sym("crc"), 0], [sym("ret"), sym("crc")]],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("now"),
                                                    sym("i64"),
                                                    [
                                                        sym("+"),
                                                        [sym("*"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("now_ts")], 0], 1000000000],
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("now_ts")], 8]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("set!"),
                                                sym("ns"),
                                                [sym("if"), [sym(">"), sym("ns"), sym("now")], [sym("-"), sym("ns"), sym("now")], 0]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("tailcall"), "rt_pal_futex_wait", sym("addr"), sym("val"), sym("ns")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("cmd"), 1], [sym("=="), sym("cmd"), 10]],
                    [sym("tailcall"), "rt_pal_futex_wake", sym("addr"), sym("val")]
                ],
                [sym("ret"), -38]
            ]
        ]
    ]

# Bridge legacy fd, polling, and path operations to native APIs.
# local
def xa_air_rt_pal_compat_fd_and_paths():
    return [
        [
            sym("routine"),
            "rt_pal_sys_fcntl",
            [[sym("fd"), sym("i64")], [sym("cmd"), sym("i64")], [sym("arg"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("dcmd"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("cmd"), 1030],
                                    67,
                                    [sym("if"), [sym("or"), [sym("=="), sym("cmd"), 0], [sym("=="), sym("cmd"), 1]], sym("cmd"), -1]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("dcmd"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("rc"),
                                        sym("i64"),
                                        [
                                            sym("sext"),
                                            sym("i64"),
                                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fcntl", 2, sym("fd"), sym("dcmd"), sym("arg")]]
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                                [sym("ret"), sym("rc")]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("cmd"), 2],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [sym("call-ext-raw"), "fcntl", 2, sym("fd"), 2, [sym("and"), sym("arg"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("cmd"), 3], [sym("=="), sym("cmd"), 4]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("fl"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fcntl", 2, sym("fd"), 3]]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("<"), sym("fl"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                            [
                                sym("if"),
                                [sym("=="), sym("cmd"), 3],
                                [
                                    sym("ret"),
                                    [
                                        sym("or"),
                                        [sym("and"), sym("fl"), 3],
                                        [
                                            sym("or"),
                                            [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4], 0], 2048, 0],
                                            [sym("if"), [sym("!="), [sym("and"), sym("fl"), 8], 0], 1024, 0]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("nfl"),
                                        sym("i64"),
                                        [
                                            sym("or"),
                                            [sym("and"), sym("fl"), -13],
                                            [
                                                sym("or"),
                                                [sym("if"), [sym("!="), [sym("and"), sym("arg"), 2048], 0], 4, 0],
                                                [sym("if"), [sym("!="), [sym("and"), sym("arg"), 1024], 0], 8, 0]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("rc"),
                                        sym("i64"),
                                        [
                                            sym("sext"),
                                            sym("i64"),
                                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fcntl", 2, sym("fd"), 4, sym("nfl")]]
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                                [sym("ret"), 0]
                            ]
                        ]
                    ],
                    [sym("ret"), -22]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("fcntl"), sym("fd"), sym("cmd"), sym("arg")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_accept4",
            [
                [sym("fd"), sym("i64")],
                [sym("addr"), sym("i64")],
                [sym("addrlen"), sym("i64")],
                [sym("flags"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_pal_accept", sym("fd"), sym("addr"), sym("addrlen"), sym("flags")]
        ],
        [
            sym("routine"),
            "rt_pal_sys_ppoll",
            [
                [sym("fds"), sym("i64")],
                [sym("nfds"), sym("i64")],
                [sym("ts_i"), sym("i64")],
                [sym("sm"), sym("i64")],
                [sym("ssz"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), sym("ts_i"), 0],
                [sym("tailcall"), "rt_pal_poll", sym("fds"), sym("nfds"), -1],
                [
                    sym("let*"),
                    [
                        [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]],
                        [
                            sym("ms"),
                            sym("i64"),
                            [
                                sym("+"),
                                [sym("*"), [sym("load"), sym("i64"), sym("tp"), 0], 1000],
                                [sym("sdiv"), [sym("load"), sym("i64"), sym("tp"), 8], 1000000]
                            ]
                        ]
                    ],
                    [sym("tailcall"), "rt_pal_poll", sym("fds"), sym("nfds"), sym("ms")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_pipe2",
            [[sym("fds"), sym("i64")], [sym("flags"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pipe", 0, sym("fds")]]]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rfd"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("fds")], 0]]
                                ],
                                [
                                    sym("wfd"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("fds")], 4]]
                                ],
                                [sym("err"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("flags"), 524288], 0],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("err"), [sym("call"), "rt_pal_fcntl_cloexec", sym("rfd")]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("err"), 0],
                                        [sym("set!"), sym("err"), [sym("call"), "rt_pal_fcntl_cloexec", sym("wfd")]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("=="), sym("err"), 0], [sym("!="), [sym("and"), sym("flags"), 2048], 0]],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("err"), [sym("call"), "rt_pal_fcntl_nonblock", sym("rfd"), 1]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("err"), 0],
                                        [sym("set!"), sym("err"), [sym("call"), "rt_pal_fcntl_nonblock", sym("wfd"), 1]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("err"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_pal_close", sym("rfd")],
                                    [sym("call-void"), "rt_pal_close", sym("wfd")],
                                    [sym("ret"), sym("err")]
                                ]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("pipe2"), sym("fds"), sym("flags")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_mkdirat",
            [[sym("dirfd"), sym("i64")], [sym("path"), sym("i64")], [sym("mode"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_pal_mkdir", sym("path"), sym("mode")]
        ],
        [
            sym("routine"),
            "rt_pal_sys_unlinkat",
            [[sym("dirfd"), sym("i64")], [sym("path"), sym("i64")], [sym("flags"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("dfd"), sym("i64"), [sym("if"), [sym("=="), sym("dirfd"), -100], -2, sym("dirfd")]],
                            [sym("dfl"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("flags"), 512], 0], 128, 0]],
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("call-ext-raw"), "unlinkat", 0, sym("dfd"), sym("path"), sym("dfl")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("ret"), [sym("sys"), sym("unlinkat"), sym("dirfd"), sym("path"), sym("flags")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_renameat",
            [
                [sym("d1"), sym("i64")],
                [sym("src"), sym("i64")],
                [sym("d2"), sym("i64")],
                [sym("dst"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_pal_rename", sym("src"), sym("dst")]
        ],
        [
            sym("routine"),
            "rt_pal_sys_readlinkat",
            [
                [sym("dirfd"), sym("i64")],
                [sym("path"), sym("i64")],
                [sym("buf"), sym("i64")],
                [sym("buflen"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_pal_readlink", sym("path"), sym("buf"), sym("buflen")]
        ],
        [
            sym("routine"),
            "rt_pal_sys_fchmod",
            [[sym("fd"), sym("i64")], [sym("mode"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fchmod", 0, sym("fd"), sym("mode")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("fchmod"), sym("fd"), sym("mode")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_fchmodat",
            [
                [sym("dirfd"), sym("i64")],
                [sym("path"), sym("i64")],
                [sym("mode"), sym("i64")],
                [sym("flags"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_pal_chmod", sym("path"), sym("mode")]
        ]
    ]

# Bridge wait, signal delivery, and descriptor calls; supply ENOSYS stubs.
# local
def xa_air_rt_pal_compat_process():
    return [
        [
            sym("routine"),
            "rt_pal_sys_wait4",
            [
                [sym("pid"), sym("i64")],
                [sym("st_ptr"), sym("i64")],
                [sym("opts"), sym("i64")],
                [sym("ru"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("call-ext-raw"), "waitpid", 0, sym("pid"), sym("st_ptr"), sym("opts")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [
                            sym("if"),
                            [sym("and"), [sym(">"), sym("rc"), 0], [sym("!="), sym("st_ptr"), 0]],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("ws"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("st_ptr")], 0]]
                                    ],
                                    [sym("lo"), sym("i64"), [sym("and"), sym("ws"), 127]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("lo"), 127],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("ls"),
                                                sym("i64"),
                                                [sym("call"), "rt_pal_unmap_sig", [sym("and"), [sym("shr"), sym("ws"), 8], 255]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">"), sym("ls"), 0],
                                            [
                                                sym("store"),
                                                sym("i32"),
                                                [sym("i64->ptr"), sym("st_ptr")],
                                                0,
                                                [sym("trunc"), sym("i32"), [sym("or"), [sym("and"), sym("ws"), -65281], [sym("shl"), sym("ls"), 8]]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("lo"), 0],
                                        [
                                            sym("let"),
                                            [[sym("ls"), sym("i64"), [sym("call"), "rt_pal_unmap_sig", sym("lo")]]],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("ls"), 0],
                                                [
                                                    sym("store"),
                                                    sym("i32"),
                                                    [sym("i64->ptr"), sym("st_ptr")],
                                                    0,
                                                    [sym("trunc"), sym("i32"), [sym("or"), [sym("and"), sym("ws"), -128], sym("ls")]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("rc")]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("ret"), [sym("sys"), sym("wait4"), sym("pid"), sym("st_ptr"), sym("opts"), sym("ru")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_waitid_exited_nowait",
            [[sym("pid"), sym("i64")], [sym("si"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "waitid", 0, 1, sym("pid"), sym("si"), 36]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), -38]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_waitid_exited_nowait_nohang",
            [[sym("pid"), sym("i64")], [sym("si"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "waitid", 0, 1, sym("pid"), sym("si"), 37]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), -38]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_kill",
            [[sym("pid"), sym("i64")], [sym("sig"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("dsig"),
                                sym("i64"),
                                [sym("if"), [sym("=="), sym("sig"), 0], 0, [sym("call"), "rt_pal_map_sig", sym("sig")]]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("dsig"), 0], [sym("ret"), -22]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "kill", 0, sym("pid"), sym("dsig")]]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("kill"), sym("pid"), sym("sig")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_dup3",
            [[sym("oldfd"), sym("i64")], [sym("newfd"), sym("i64")], [sym("flags"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "dup2", 0, sym("oldfd"), sym("newfd")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), sym("rc")]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("dup3"), sym("oldfd"), sym("newfd"), sym("flags")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_ioctl",
            [[sym("fd"), sym("i64")], [sym("req"), sym("i64")], [sym("arg"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "ioctl", 2, sym("fd"), sym("req"), sym("arg")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), sym("rc")]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("ioctl"), sym("fd"), sym("req"), sym("arg")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_enosys0",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_sys_enosys1",
            [[sym("a0"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_sys_enosys2",
            [[sym("a0"), sym("i64")], [sym("a1"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_sys_enosys3",
            [[sym("a0"), sym("i64")], [sym("a1"), sym("i64")], [sym("a2"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_sys_enosys4",
            [[sym("a0"), sym("i64")], [sym("a1"), sym("i64")], [sym("a2"), sym("i64")], [sym("a3"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_sys_enosys5",
            [
                [sym("a0"), sym("i64")],
                [sym("a1"), sym("i64")],
                [sym("a2"), sym("i64")],
                [sym("a3"), sym("i64")],
                [sym("a4"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_sys_enosys6",
            [
                [sym("a0"), sym("i64")],
                [sym("a1"), sym("i64")],
                [sym("a2"), sym("i64")],
                [sym("a3"), sym("i64")],
                [sym("a4"), sym("i64")],
                [sym("a5"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ]
    ]

# Translate resource IDs, signals, masks, and sigaction layouts.
# local
def xa_air_rt_pal_compat_signal_layout():
    return [
        [
            sym("routine"),
            "rt_pal_map_rlimit_res",
            [[sym("res"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("res"), 0], [sym("ret"), 0]],
            [sym("if"), [sym("=="), sym("res"), 1], [sym("ret"), 1]],
            [sym("if"), [sym("=="), sym("res"), 2], [sym("ret"), 2]],
            [sym("if"), [sym("=="), sym("res"), 3], [sym("ret"), 3]],
            [sym("if"), [sym("=="), sym("res"), 4], [sym("ret"), 4]],
            [sym("if"), [sym("=="), sym("res"), 5], [sym("ret"), 5]],
            [sym("if"), [sym("=="), sym("res"), 6], [sym("ret"), 7]],
            [sym("if"), [sym("=="), sym("res"), 7], [sym("ret"), 8]],
            [sym("if"), [sym("=="), sym("res"), 8], [sym("ret"), 6]],
            [sym("if"), [sym("=="), sym("res"), 9], [sym("ret"), 5]],
            [sym("ret"), -1]
        ],
        [
            sym("routine"),
            "rt_pal_map_sig",
            [[sym("sig"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("or"), [sym("<"), sym("sig"), 1], [sym(">"), sym("sig"), 31]], [sym("ret"), -1]],
            [sym("if"), [sym("=="), sym("sig"), 7], [sym("ret"), 10]],
            [sym("if"), [sym("=="), sym("sig"), 10], [sym("ret"), 30]],
            [sym("if"), [sym("=="), sym("sig"), 12], [sym("ret"), 31]],
            [sym("if"), [sym("=="), sym("sig"), 16], [sym("ret"), -1]],
            [sym("if"), [sym("=="), sym("sig"), 17], [sym("ret"), 20]],
            [sym("if"), [sym("=="), sym("sig"), 18], [sym("ret"), 19]],
            [sym("if"), [sym("=="), sym("sig"), 19], [sym("ret"), 17]],
            [sym("if"), [sym("=="), sym("sig"), 20], [sym("ret"), 18]],
            [sym("if"), [sym("=="), sym("sig"), 23], [sym("ret"), 16]],
            [sym("if"), [sym("=="), sym("sig"), 29], [sym("ret"), 23]],
            [sym("if"), [sym("=="), sym("sig"), 30], [sym("ret"), -1]],
            [sym("if"), [sym("=="), sym("sig"), 31], [sym("ret"), 12]],
            [sym("ret"), sym("sig")]
        ],
        [
            sym("routine"),
            "rt_pal_unmap_sig",
            [[sym("dsig"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("or"), [sym("<"), sym("dsig"), 1], [sym(">"), sym("dsig"), 31]], [sym("ret"), -1]],
            [sym("if"), [sym("=="), sym("dsig"), 7], [sym("ret"), -1]],
            [sym("if"), [sym("=="), sym("dsig"), 10], [sym("ret"), 7]],
            [sym("if"), [sym("=="), sym("dsig"), 12], [sym("ret"), 31]],
            [sym("if"), [sym("=="), sym("dsig"), 16], [sym("ret"), 23]],
            [sym("if"), [sym("=="), sym("dsig"), 17], [sym("ret"), 19]],
            [sym("if"), [sym("=="), sym("dsig"), 18], [sym("ret"), 20]],
            [sym("if"), [sym("=="), sym("dsig"), 19], [sym("ret"), 18]],
            [sym("if"), [sym("=="), sym("dsig"), 20], [sym("ret"), 17]],
            [sym("if"), [sym("=="), sym("dsig"), 23], [sym("ret"), 29]],
            [sym("if"), [sym("=="), sym("dsig"), 29], [sym("ret"), -1]],
            [sym("if"), [sym("=="), sym("dsig"), 30], [sym("ret"), 10]],
            [sym("if"), [sym("=="), sym("dsig"), 31], [sym("ret"), 12]],
            [sym("ret"), sym("dsig")]
        ],
        [
            sym("routine"),
            "rt_pal_xlate_sigmask",
            [[sym("m"), sym("i64")], [sym("dir"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("out"), sym("i64"), 0], [sym("n"), sym("i64"), 1]],
                [
                    sym("while"),
                    [sym("<="), sym("n"), 31],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("m"), [sym("shl"), 1, [sym("-"), sym("n"), 1]]], 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("t2"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("dir"), 0],
                                        [sym("call"), "rt_pal_map_sig", sym("n")],
                                        [sym("call"), "rt_pal_unmap_sig", sym("n")]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("t2"), 0],
                                [sym("set!"), sym("out"), [sym("or"), sym("out"), [sym("shl"), 1, [sym("-"), sym("t2"), 1]]]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                ],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_sigaction",
            [
                [sym("sig"), sym("i64")],
                [sym("act"), sym("i64")],
                [sym("oldact"), sym("i64")],
                [sym("sigsetsize"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("dsig"), sym("i64"), [sym("call"), "rt_pal_map_sig", sym("sig")]]],
                        [sym("if"), [sym("<"), sym("dsig"), 0], [sym("ret"), -22]],
                        [
                            sym("let"),
                            [
                                [sym("dact_i"), sym("i64"), 0],
                                [sym("dold_i"), sym("i64"), 0],
                                [sym("dact_buf"), sym("ptr"), [sym("alloca"), 16]],
                                [sym("dold_buf"), sym("ptr"), [sym("alloca"), 16]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("act"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]],
                                        [sym("h"), sym("i64"), [sym("load"), sym("i64"), sym("ap"), 0]],
                                        [sym("lf"), sym("i64"), [sym("load"), sym("i64"), sym("ap"), 8]],
                                        [sym("lm"), sym("i64"), [sym("load"), sym("i64"), sym("ap"), 24]],
                                        [sym("df"), sym("i64"), 0]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("lf"), 1], 0],
                                        [sym("set!"), sym("df"), [sym("or"), sym("df"), 8]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("lf"), 2], 0],
                                        [sym("set!"), sym("df"), [sym("or"), sym("df"), 32]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("lf"), 4], 0],
                                        [sym("set!"), sym("df"), [sym("or"), sym("df"), 64]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("lf"), 134217728], 0],
                                        [sym("set!"), sym("df"), [sym("or"), sym("df"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("lf"), 268435456], 0],
                                        [sym("set!"), sym("df"), [sym("or"), sym("df"), 2]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("lf"), 2147483648], 0],
                                        [sym("set!"), sym("df"), [sym("or"), sym("df"), 4]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("lf"), 1073741824], 0],
                                        [sym("set!"), sym("df"), [sym("or"), sym("df"), 16]]
                                    ],
                                    [sym("store"), sym("i64"), sym("dact_buf"), 0, sym("h")],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        sym("dact_buf"),
                                        8,
                                        [sym("trunc"), sym("i32"), [sym("call"), "rt_pal_xlate_sigmask", sym("lm"), 0]]
                                    ],
                                    [sym("store"), sym("i32"), sym("dact_buf"), 12, [sym("trunc"), sym("i32"), sym("df")]],
                                    [sym("set!"), sym("dact_i"), [sym("ptr->i64"), sym("dact_buf")]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("oldact"), 0],
                                [
                                    sym("progn"),
                                    [sym("memset"), sym("dold_buf"), [sym("trunc"), sym("i8"), 0], 16],
                                    [sym("set!"), sym("dold_i"), [sym("ptr->i64"), sym("dold_buf")]]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("rc"),
                                        sym("i64"),
                                        [
                                            sym("sext"),
                                            sym("i64"),
                                            [
                                                sym("trunc"),
                                                sym("i32"),
                                                [sym("call-ext-raw"), "sigaction", 0, sym("dsig"), sym("dact_i"), sym("dold_i")]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("oldact"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("oldact")]],
                                            [sym("df"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("dold_buf"), 12]]],
                                            [sym("lf"), sym("i64"), 0]
                                        ],
                                        [sym("memset"), sym("op"), [sym("trunc"), sym("i8"), 0], 32],
                                        [sym("store"), sym("i64"), sym("op"), 0, [sym("load"), sym("i64"), sym("dold_buf"), 0]],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("df"), 8], 0],
                                            [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 1]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("df"), 32], 0],
                                            [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 2]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("df"), 64], 0],
                                            [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 4]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("df"), 1], 0],
                                            [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 134217728]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("df"), 2], 0],
                                            [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 268435456]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("df"), 4], 0],
                                            [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 2147483648]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("df"), 16], 0],
                                            [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 1073741824]]
                                        ],
                                        [sym("store"), sym("i64"), sym("op"), 8, sym("lf")],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("op"),
                                            24,
                                            [
                                                sym("call"),
                                                "rt_pal_xlate_sigmask",
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("dold_buf"), 8]],
                                                1
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("ret"), 0]
                            ]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("ret"),
                        [sym("sys"), sym("rt_sigaction"), sym("sig"), sym("act"), sym("oldact"), sym("sigsetsize")]
                    ]
                ]
            ]
        ]
    ]

# Bridge resource limit queries and Linux stat layouts to native APIs.
# local
def xa_air_rt_pal_compat_limits_and_stat():
    return [
        [
            sym("routine"),
            "rt_pal_sys_getrlimit",
            [[sym("res"), sym("i64")], [sym("rlim"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("dres"), sym("i64"), [sym("call"), "rt_pal_map_rlimit_res", sym("res")]]],
                        [sym("if"), [sym("<"), sym("dres"), 0], [sym("ret"), -22]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "getrlimit", 0, sym("dres"), sym("rlim")]]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                            [
                                sym("let*"),
                                [
                                    [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("rlim")]],
                                    [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 0]],
                                    [sym("mx"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 8]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("cur"), 9223372036854775807],
                                    [sym("store"), sym("i64"), sym("rp"), 0, -1]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("mx"), 9223372036854775807],
                                    [sym("store"), sym("i64"), sym("rp"), 8, -1]
                                ]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("getrlimit"), sym("res"), sym("rlim")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_prlimit64",
            [
                [sym("pid"), sym("i64")],
                [sym("res"), sym("i64")],
                [sym("newlim"), sym("i64")],
                [sym("oldlim"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [sym("if"), [sym("!="), sym("pid"), 0], [sym("ret"), -38]],
                    [
                        sym("let"),
                        [[sym("dres"), sym("i64"), [sym("call"), "rt_pal_map_rlimit_res", sym("res")]]],
                        [sym("if"), [sym("<"), sym("dres"), 0], [sym("ret"), -22]],
                        [
                            sym("if"),
                            [sym("!="), sym("oldlim"), 0],
                            [
                                sym("let"),
                                [[sym("rc1"), sym("i64"), [sym("call"), "rt_pal_sys_getrlimit", sym("res"), sym("oldlim")]]],
                                [sym("if"), [sym("<"), sym("rc1"), 0], [sym("ret"), sym("rc1")]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("newlim"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("np"), sym("ptr"), [sym("i64->ptr"), sym("newlim")]],
                                    [sym("dnew"), sym("ptr"), [sym("alloca"), 16]],
                                    [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("np"), 0]],
                                    [sym("mx"), sym("i64"), [sym("load"), sym("i64"), sym("np"), 8]]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("dnew"),
                                    0,
                                    [sym("if"), [sym("=="), sym("cur"), -1], 9223372036854775807, sym("cur")]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("dnew"),
                                    8,
                                    [sym("if"), [sym("=="), sym("mx"), -1], 9223372036854775807, sym("mx")]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("rc2"),
                                            sym("i64"),
                                            [
                                                sym("sext"),
                                                sym("i64"),
                                                [
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    [sym("call-ext-raw"), "setrlimit", 0, sym("dres"), [sym("ptr->i64"), sym("dnew")]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym("<"), sym("rc2"), 0], [sym("tailcall"), "rt_pal_neg_errno"]]
                                ]
                            ]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("ret"), [sym("sys"), sym("prlimit64"), sym("pid"), sym("res"), sym("newlim"), sym("oldlim")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_fstatat",
            [
                [sym("dirfd"), sym("i64")],
                [sym("path"), sym("i64")],
                [sym("out_buf"), sym("i64")],
                [sym("flags"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("ddirfd"), sym("i64"), [sym("if"), [sym("=="), sym("dirfd"), -100], -2, sym("dirfd")]],
                            [sym("dflags"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("flags"), 256], 0], 32, 0]],
                            [sym("sb"), sym("ptr"), [sym("alloca"), 160]],
                            [sym("sb_i"), sym("i64"), [sym("ptr->i64"), sym("sb")]],
                            [
                                sym("use_fstat"),
                                sym("b1"),
                                [
                                    sym("and"),
                                    [sym("!="), [sym("and"), sym("flags"), 4096], 0],
                                    [
                                        sym("or"),
                                        [sym("=="), sym("path"), 0],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("path")], 0]],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    sym("use_fstat"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fstat", 0, sym("ddirfd"), sym("sb_i")]]
                                    ],
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [sym("call-ext-raw"), "fstatat", 0, sym("ddirfd"), sym("path"), sym("sb_i"), sym("dflags")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [
                            sym("let"),
                            [[sym("out"), sym("ptr"), [sym("i64->ptr"), sym("out_buf")]]],
                            [sym("memset"), sym("out"), [sym("trunc"), sym("i8"), 0], 128],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("out"),
                                0,
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("sb"), 0]]
                            ],
                            [sym("store"), sym("i64"), sym("out"), 8, [sym("load"), sym("i64"), sym("sb"), 8]],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                16,
                                [sym("zext"), sym("i32"), [sym("load"), sym("i16"), sym("sb"), 4]]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                20,
                                [sym("zext"), sym("i32"), [sym("load"), sym("i16"), sym("sb"), 6]]
                            ],
                            [sym("store"), sym("i32"), sym("out"), 24, [sym("load"), sym("i32"), sym("sb"), 16]],
                            [sym("store"), sym("i32"), sym("out"), 28, [sym("load"), sym("i32"), sym("sb"), 20]],
                            [sym("store"), sym("i64"), sym("out"), 48, [sym("load"), sym("i64"), sym("sb"), 96]],
                            [sym("store"), sym("i64"), sym("out"), 72, [sym("load"), sym("i64"), sym("sb"), 32]],
                            [sym("store"), sym("i64"), sym("out"), 80, [sym("load"), sym("i64"), sym("sb"), 40]],
                            [sym("store"), sym("i64"), sym("out"), 88, [sym("load"), sym("i64"), sym("sb"), 48]],
                            [sym("store"), sym("i64"), sym("out"), 96, [sym("load"), sym("i64"), sym("sb"), 56]],
                            [sym("store"), sym("i64"), sym("out"), 104, [sym("load"), sym("i64"), sym("sb"), 64]],
                            [sym("store"), sym("i64"), sym("out"), 112, [sym("load"), sym("i64"), sym("sb"), 72]],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("ret"),
                        [sym("sys"), sym("newfstatat"), sym("dirfd"), sym("path"), sym("out_buf"), sym("flags")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_statx",
            [
                [sym("dirfd"), sym("i64")],
                [sym("path"), sym("i64")],
                [sym("flags"), sym("i64")],
                [sym("mask"), sym("i64")],
                [sym("out_buf"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("ddirfd"), sym("i64"), [sym("if"), [sym("=="), sym("dirfd"), -100], -2, sym("dirfd")]],
                            [sym("dflags"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("flags"), 256], 0], 32, 0]],
                            [sym("sb"), sym("ptr"), [sym("alloca"), 160]],
                            [sym("sb_i"), sym("i64"), [sym("ptr->i64"), sym("sb")]],
                            [
                                sym("use_fstat"),
                                sym("b1"),
                                [
                                    sym("and"),
                                    [sym("!="), [sym("and"), sym("flags"), 4096], 0],
                                    [
                                        sym("or"),
                                        [sym("=="), sym("path"), 0],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("path")], 0]],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    sym("use_fstat"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fstat", 0, sym("ddirfd"), sym("sb_i")]]
                                    ],
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [sym("call-ext-raw"), "fstatat", 0, sym("ddirfd"), sym("path"), sym("sb_i"), sym("dflags")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [
                            sym("let*"),
                            [
                                [sym("out"), sym("ptr"), [sym("i64->ptr"), sym("out_buf")]],
                                [sym("sdev"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("sb"), 0]]]
                            ],
                            [sym("memset"), sym("out"), [sym("trunc"), sym("i8"), 0], 256],
                            [sym("store"), sym("i32"), sym("out"), 0, [sym("trunc"), sym("i32"), 2047]],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                16,
                                [sym("zext"), sym("i32"), [sym("load"), sym("i16"), sym("sb"), 6]]
                            ],
                            [sym("store"), sym("i32"), sym("out"), 20, [sym("load"), sym("i32"), sym("sb"), 16]],
                            [sym("store"), sym("i32"), sym("out"), 24, [sym("load"), sym("i32"), sym("sb"), 20]],
                            [sym("store"), sym("i16"), sym("out"), 28, [sym("load"), sym("i16"), sym("sb"), 4]],
                            [sym("store"), sym("i64"), sym("out"), 32, [sym("load"), sym("i64"), sym("sb"), 8]],
                            [sym("store"), sym("i64"), sym("out"), 40, [sym("load"), sym("i64"), sym("sb"), 96]],
                            [sym("store"), sym("i64"), sym("out"), 64, [sym("load"), sym("i64"), sym("sb"), 32]],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                72,
                                [sym("trunc"), sym("i32"), [sym("load"), sym("i64"), sym("sb"), 40]]
                            ],
                            [sym("store"), sym("i64"), sym("out"), 80, [sym("load"), sym("i64"), sym("sb"), 80]],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                88,
                                [sym("trunc"), sym("i32"), [sym("load"), sym("i64"), sym("sb"), 88]]
                            ],
                            [sym("store"), sym("i64"), sym("out"), 96, [sym("load"), sym("i64"), sym("sb"), 64]],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                104,
                                [sym("trunc"), sym("i32"), [sym("load"), sym("i64"), sym("sb"), 72]]
                            ],
                            [sym("store"), sym("i64"), sym("out"), 112, [sym("load"), sym("i64"), sym("sb"), 48]],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                120,
                                [sym("trunc"), sym("i32"), [sym("load"), sym("i64"), sym("sb"), 56]]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                136,
                                [sym("trunc"), sym("i32"), [sym("and"), [sym("shr"), sym("sdev"), 24], 255]]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                140,
                                [sym("trunc"), sym("i32"), [sym("and"), sym("sdev"), 16777215]]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("ret"),
                        [sym("sys"), sym("statx"), sym("dirfd"), sym("path"), sym("flags"), sym("mask"), sym("out_buf")]
                    ]
                ]
            ]
        ]
    ]

# Return Apple syscall compatibility bridges used when legacy Linux (sys ...) forms lower on Darwin/iOS.
def xa_air_rt_pal_compat_routines():
    __th_1 = xa_air_rt_pal_compat_limits_and_stat()
    __th_2 = xa_append_fast(xa_air_rt_pal_compat_signal_layout(), __th_1)
    __th_3 = xa_append_fast(xa_air_rt_pal_compat_process(), __th_2)
    __th_4 = xa_append_fast(xa_air_rt_pal_compat_fd_and_paths(), __th_3)
    return xa_append_fast(xa_air_rt_pal_compat_memory_and_time(), __th_4)

# Return the Apple AArch64 machine-level pthread start routine rt_pal_pthread_trampoline (C ABI, x0 = start
# packet) as AArch64 ASM IR: saves x19..x30, unpacks the packet through rt_pal_pthread_trampoline_prep, sets
# x28 = tc, x27 = [tc+16] (hp), x26 = [tc+24] (hl), x19..x22 = nil and a hard-terminated counted frame
# ([x29] = 0, [x29-8] = 0 slots), calls entry(arg), clears the --lib TLS binding, then publishes [tc+192] = 1
# (store-release, last: a reaper or shutdown that sees it may free the TC and delete rt_lib_tc_key) and returns NULL.
# Appended to Apple and Android objects only (never writes TPIDR_EL0, so Bionic's thread pointer stays intact).
def xa_air_rt_pal_a64_pthread_tramp_ir():
    return [
        [sym("lbl"), "rt_pal_pthread_trampoline"],
        [sym("stp-pre"), 29, 30, 31, -2],
        [sym("mov-rr"), 29, 31],
        [sym("stp-pre"), 19, 20, 31, -2],
        [sym("stp-pre"), 21, 22, 31, -2],
        [sym("stp-pre"), 23, 24, 31, -2],
        [sym("stp-pre"), 25, 26, 31, -2],
        [sym("stp-pre"), 27, 28, 31, -2],
        [sym("sub-i"), 31, 31, 48],
        [sym("add-i"), 1, 31, 0],
        [sym("bl"), "rt_pal_pthread_trampoline_prep"],
        [sym("ldr-x"), 9, 31, 0],
        [sym("ldr-x"), 0, 31, 8],
        [sym("ldr-x"), 28, 31, 16],
        [sym("str-x"), 28, 28, 0],
        [sym("ldr-x"), 27, 28, 16],
        [sym("ldr-x"), 26, 28, 24],
        [sym("movz"), 19, 7, 0],
        [sym("movz"), 20, 7, 0],
        [sym("movz"), 21, 7, 0],
        [sym("movz"), 22, 7, 0],
        [sym("add-i"), 29, 31, 40],
        [sym("str-x"), 31, 29, 0],
        [sym("stur-x"), 31, 29, -8],
        [sym("blr"), 9],
        [sym("ldr-x"), 0, 31, 24],
        [sym("bl"), "rt_pal_pthread_trampoline_fini"],
        [sym("ldr-x"), 16, 31, 16],
        [sym("add-i"), 16, 16, 192],
        [sym("movz"), 17, 1, 0],
        [sym("stlr-x"), 17, 16],
        [sym("add-i"), 31, 31, 48],
        [sym("ldp-post"), 27, 28, 31, 2],
        [sym("ldp-post"), 25, 26, 31, 2],
        [sym("ldp-post"), 23, 24, 31, 2],
        [sym("ldp-post"), 21, 22, 31, 2],
        [sym("ldp-post"), 19, 20, 31, 2],
        [sym("ldp-post"), 29, 30, 31, 2],
        [sym("movz"), 0, 0, 0],
        [sym("ret")]
    ]

# Return the x86-64 Android (tc-r15) machine-level pthread start routine rt_pal_pthread_trampoline (SysV C ABI, rdi =
# start packet) as x86-64 IR: saves rbx/rbp/r12..r15, unpacks the packet through rt_pal_pthread_trampoline_prep,
# sets r15 = tc ([tc] = tc), r12 = [tc+16] (hp), r13 = [tc+24] (hl), rbx/r14 = nil and a terminated counted frame
# ([rbp] = 0, [rbp-8] = 0 slots), calls entry(arg), clears the --lib TLS binding, then publishes [tc+192] = 1
# (a plain x86-64 store is a release store; last, since a reaper or shutdown that sees it may free the TC and delete
# rt_lib_tc_key), restores the callee-saved registers and returns NULL. Never touches %gs, FSGSBASE or arch_prctl (Bionic owns the thread's TLS).
def xa_air_rt_pal_x64_pthread_tramp_ir():
    return [
        [0, "rt_pal_pthread_trampoline"],
        [18, 3],
        [18, 5],
        [18, 12],
        [18, 13],
        [18, 14],
        [18, 15],
        [12, 4, 40],
        [1, 6, 4],
        [9, "rt_pal_pthread_trampoline_prep"],
        [2, 15, 4, 16],
        [3, 15, 0, 15],
        [2, 12, 15, 16],
        [2, 13, 15, 24],
        [4, 3, 7],
        [4, 14, 7],
        [2, 0, 4, 0],
        [2, 7, 4, 8],
        [20, 0],
        [1, 5, 4],
        [20, 0],
        [59, 0],
        [11, 4, 16],
        [2, 7, 4, 24],
        [9, "rt_pal_pthread_trampoline_fini"],
        [2, 10, 4, 16],
        [4, 11, 1],
        [3, 10, 192, 11],
        [11, 4, 40],
        [19, 15],
        [19, 14],
        [19, 13],
        [19, 12],
        [19, 5],
        [19, 3],
        [163, 0, 0],
        [21]
    ]

# Drop the fail-closed AIR rt_pal_pthread_trampoline from a lowered runtime function list, for object writers
# that append the machine-level trampoline (xa-air-rt-pal-a64-pthread-tramp-ir, xa-air-rt-pal-x64-pthread-tramp-ir)
# under the same label.
def xa_air_rt_pal_drop_fallback_tramp(fns, acc):
    if (fns is None):
        return reverse(acc)
    elif al_equal(xa_air_fn_name(head(fns)), "rt_pal_pthread_trampoline"):
        return xa_air_rt_pal_drop_fallback_tramp(tail(fns), acc)
    else:
        return xa_air_rt_pal_drop_fallback_tramp(tail(fns), cons(head(fns), acc))

# Zero-copy borrowed mutable output slice (`c-mut-bytes` -> `mut-bytes`, subtag 96) with LIFO TC revocation.
# Slot table at TC+74240..77311 (64 x 48B): {prev_cleanup @0, sz=1 @8, gen @16, base @24, len @32, idx @40};
# current stack depth at TC+74224. Automatically revoked on export-c return/trap via TC[70064] (ffi-cleanup-top).
# local
def xa_air_rt_pal_mut_bytes_core():
    return [
        [
            sym("routine"),
            "rt_ffi_cmutbytes_to_val",
            [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("n"), 0], [sym(">"), sym("n"), 1073741824]],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("if"),
                [sym(">"), sym("n"), 0],
                [
                    sym("progn"),
                    [
                        sym("if"),
                        [sym("=="), sym("p"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("d0"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 74224]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("u>="), sym("d0"), 64],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_mb_cap"]],
                        [sym("ret"), [None]]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("obj"), sym("i64"), [sym("call"), "rt_alloc", 32]],
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("depth"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 74224]], 0]
                    ],
                    [sym("gen"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("u>="), sym("depth"), 64],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_mb_cap"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("impl"),
                    [
                        sym("wasm32"),
                        [
                            sym("let*"),
                            [
                                [sym("gp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_mut_bytes_gen"]]],
                                [sym("g1"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), sym("gp"), 0], 1]]
                            ],
                            [sym("if"), [sym("=="), sym("g1"), 0], [sym("set!"), sym("g1"), 1]],
                            [sym("store"), sym("i64"), sym("gp"), 0, sym("g1")],
                            [sym("set!"), sym("gen"), sym("g1")]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("let"),
                            [
                                [
                                    sym("g1"),
                                    sym("i64"),
                                    [
                                        sym("+"),
                                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_mut_bytes_gen"]], 0, 1],
                                        1
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("g1"), 0],
                                [
                                    sym("set!"),
                                    sym("g1"),
                                    [
                                        sym("+"),
                                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_mut_bytes_gen"]], 0, 1],
                                        1
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("gen"), sym("g1")]
                        ],
                        [
                            sym("let"),
                            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]]]],
                            [
                                sym("while"),
                                [sym("=="), [sym("and"), [sym("load-acq"), sym("i64"), sym("sp"), 0], 2], 0],
                                [
                                    sym("let"),
                                    [[sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0]]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("st"), 8], 0],
                                        [
                                            sym("let-mv"),
                                            [[sym("_o"), sym("i64")], [sym("ok"), sym("b1")]],
                                            [sym("cas"), sym("i64"), sym("sp"), 0, sym("st"), [sym("or"), sym("st"), 2]],
                                            [sym("if"), sym("ok"), [sym("break")]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("slot"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 74240], [sym("*"), sym("depth"), 48]]],
                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("slot")]],
                        [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("obj")]]
                    ],
                    [sym("store"), sym("i64"), sym("sp"), 0, [sym("tc-load"), sym("ffi-cleanup-top")]],
                    [sym("store"), sym("i64"), sym("sp"), 8, 1],
                    [sym("store"), sym("i64"), sym("sp"), 16, sym("gen")],
                    [sym("store"), sym("i64"), sym("sp"), 24, sym("p")],
                    [sym("store"), sym("i64"), sym("sp"), 32, sym("n")],
                    [sym("store"), sym("i64"), sym("sp"), 40, sym("depth")],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 74224]],
                        0,
                        [sym("+"), sym("depth"), 1]
                    ],
                    [sym("tc-store"), sym("ffi-cleanup-top"), sym("slot")],
                    [sym("store"), sym("i64"), sym("op"), 0, 8288],
                    [sym("store"), sym("i64"), sym("op"), 8, sym("depth")],
                    [sym("store"), sym("i64"), sym("op"), 16, sym("gen")],
                    [sym("store"), sym("i64"), sym("op"), 24, sym("tc")],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_mut_bytes_resolve",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("progn"), [sym("call-void"), "rt_sb_cap_err"], [sym("ret"), 0, 0]]
            ],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 5],
                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), 0, 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]]],
                        [sym("sub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("op"), 0], 248]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("sub"), 96],
                        [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), 0, 0]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("sidx"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]],
                            [sym("gen"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16]],
                            [sym("otc"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 24]],
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("otc"), sym("tc")],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_mb_wrong_thr"]],
                                [sym("ret"), 0, 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("gen"), 0], [sym("u>="), sym("sidx"), 64]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_mb_revoked"]],
                                [sym("ret"), 0, 0]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("sp"),
                                    sym("ptr"),
                                    [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 74240], [sym("*"), sym("sidx"), 48]]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("load"), sym("i64"), sym("sp"), 16], sym("gen")],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_mb_revoked"]],
                                    [sym("ret"), 0, 0]
                                ]
                            ],
                            [sym("ret"), [sym("load"), sym("i64"), sym("sp"), 24], [sym("load"), sym("i64"), sym("sp"), 32]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_mut_bytes_p",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), sym("w"), 7], 5],
                        [
                            sym("=="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                            96
                        ]
                    ],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0]],
                    [sym("ret"), [None]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_mut_bytes_len",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                [sym("call"), "rt_mut_bytes_resolve", sym("v")],
                [sym("ret"), [sym("i64->val"), [sym("shl"), sym("blen"), 3]]]
            ]
        ],
        [
            sym("routine"),
            "rt_mut_bytes_u8_at",
            [[sym("v"), sym("val")], [sym("off_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ow"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [[sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("blen"), 1],
                                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 1]]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("ret"),
                            [
                                sym("i64->val"),
                                [
                                    sym("shl"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0]
                                    ],
                                    3
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_mut_bytes_u16_at",
            [[sym("v"), sym("val")], [sym("off_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ow"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [[sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("blen"), 2],
                                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 2]]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("ret"),
                            [
                                sym("i64->val"),
                                [
                                    sym("shl"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0]
                                    ],
                                    3
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_mut_bytes_u32_at",
            [[sym("v"), sym("val")], [sym("off_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ow"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [[sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("blen"), 4],
                                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 4]]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("ret"),
                            [
                                sym("i64->val"),
                                [
                                    sym("shl"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0]
                                    ],
                                    3
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_mut_bytes_i64_at",
            [[sym("v"), sym("val")], [sym("off_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ow"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [[sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("blen"), 8],
                                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 8]]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("tailcall"),
                            "rt_i64_to_val",
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Checked LE byte/u16/u32/i64 writers and bulk fill/copy on `mut-bytes` (zero heap allocation, nogc).
# local
def xa_air_rt_pal_mut_bytes_write():
    return [
        [
            sym("routine"),
            "rt_mut_bytes_set_u8",
            [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("bv_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
                    [sym("bw"), sym("i64"), [sym("val->i64"), sym("bv_v")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), sym("ow"), sym("bw")], 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [
                            [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]],
                            [sym("bv"), sym("i64"), [sym("sar"), sym("bw"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("blen"), 1],
                                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 1]],
                                [sym("u>"), sym("bv"), 255]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]],
                            0,
                            [sym("trunc"), sym("i8"), sym("bv")]
                        ],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_mut_bytes_set_u16",
            [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("wv_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
                    [sym("ww"), sym("i64"), [sym("val->i64"), sym("wv_v")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), sym("ow"), sym("ww")], 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [
                            [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]],
                            [sym("wv"), sym("i64"), [sym("sar"), sym("ww"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("blen"), 2],
                                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 2]],
                                [sym("u>"), sym("wv"), 65535]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("store"),
                            sym("i16"),
                            [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]],
                            0,
                            [sym("trunc"), sym("i16"), sym("wv")]
                        ],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_mut_bytes_set_u32",
            [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("wv_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
                    [sym("ww"), sym("i64"), [sym("val->i64"), sym("wv_v")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), sym("ow"), sym("ww")], 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [
                            [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]],
                            [sym("wv"), sym("i64"), [sym("sar"), sym("ww"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("blen"), 4],
                                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 4]],
                                [sym("u>"), sym("wv"), 4294967295]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("store"),
                            sym("i32"),
                            [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]],
                            0,
                            [sym("trunc"), sym("i32"), sym("wv")]
                        ],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_mut_bytes_set_i64",
            [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("wv_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ow"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [
                            [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]],
                            [sym("raw"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("wv_v")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("blen"), 8],
                                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 8]]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0, sym("raw")],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_mut_bytes_fill",
            [
                [sym("v"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("bv_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
                    [sym("cw"), sym("i64"), [sym("val->i64"), sym("cnt_v")]],
                    [sym("bw"), sym("i64"), [sym("val->i64"), sym("bv_v")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), sym("ow"), [sym("or"), sym("cw"), sym("bw")]], 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [
                            [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]],
                            [sym("cnt"), sym("i64"), [sym("sar"), sym("cw"), 3]],
                            [sym("bv"), sym("i64"), [sym("sar"), sym("bw"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("cnt"), 0],
                                [sym("u>"), sym("off"), sym("blen")],
                                [sym("u>"), sym("cnt"), [sym("-"), sym("blen"), sym("off")]],
                                [sym("u>"), sym("bv"), 255]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("cnt"), 0],
                            [
                                sym("memset"),
                                [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]],
                                [sym("trunc"), sym("i8"), sym("bv")],
                                sym("cnt")
                            ]
                        ],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_mut_bytes_src_resolve",
            [[sym("src"), sym("val")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("sw"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 2],
                    [
                        sym("ret"),
                        [sym("+"), [sym("-"), sym("sw"), 2], 16],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2]], 8]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("let"),
                        [
                            [
                                sym("sub"),
                                sym("i64"),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 5]], 0], 248]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 248],
                            [
                                sym("ret"),
                                [sym("+"), [sym("-"), sym("sw"), 5], 16],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 5]], 8]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("sub"), 96], [sym("tailcall"), "rt_mut_bytes_resolve", sym("src")]],
                        [sym("if"), [sym("=="), sym("sub"), 64], [sym("tailcall"), "rt_ext_bytes_resolve", sym("src")]]
                    ]
                ],
                [sym("call-void"), "rt_err_type"],
                [sym("ret"), 0, 0]
            ]
        ],
        [
            sym("routine"),
            "rt_mut_bytes_copy_from",
            [
                [sym("v"), sym("val")],
                [sym("doff_v"), sym("val")],
                [sym("src"), sym("val")],
                [sym("soff_v"), sym("val")],
                [sym("cnt_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("dw"), sym("i64"), [sym("val->i64"), sym("doff_v")]],
                    [sym("sw"), sym("i64"), [sym("val->i64"), sym("soff_v")]],
                    [sym("cw"), sym("i64"), [sym("val->i64"), sym("cnt_v")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), sym("dw"), [sym("or"), sym("sw"), sym("cw")]], 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("dbase"), sym("i64")], [sym("dlen"), sym("i64")]],
                    [sym("call"), "rt_mut_bytes_resolve", sym("v")],
                    [
                        sym("let-mv"),
                        [[sym("sbase"), sym("i64")], [sym("slen"), sym("i64")]],
                        [sym("call"), "rt_mut_bytes_src_resolve", sym("src")],
                        [
                            sym("let"),
                            [
                                [sym("doff"), sym("i64"), [sym("sar"), sym("dw"), 3]],
                                [sym("soff"), sym("i64"), [sym("sar"), sym("sw"), 3]],
                                [sym("cnt"), sym("i64"), [sym("sar"), sym("cw"), 3]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<"), sym("doff"), 0],
                                    [sym("<"), sym("soff"), 0],
                                    [sym("<"), sym("cnt"), 0],
                                    [sym("u>"), sym("doff"), sym("dlen")],
                                    [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]],
                                    [sym("u>"), sym("soff"), sym("slen")],
                                    [sym("u>"), sym("cnt"), [sym("-"), sym("slen"), sym("soff")]]
                                ],
                                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("cnt"), 0],
                                [
                                    sym("let"),
                                    [
                                        [sym("dp"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]],
                                        [sym("sp"), sym("i64"), [sym("+"), sym("sbase"), sym("soff")]]
                                    ],
                                    [sym("if"), [sym("=="), sym("dp"), sym("sp")], [sym("ret"), sym("v")]],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("u>"), sym("dp"), sym("sp")],
                                            [sym("u<"), [sym("-"), sym("dp"), sym("sp")], sym("cnt")]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("rem"), sym("i64"), sym("cnt")]],
                                            [
                                                sym("while"),
                                                [sym(">="), sym("rem"), 8],
                                                [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 8]],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("+"), sym("dp"), sym("rem")]],
                                                    0,
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sp"), sym("rem")]], 0]
                                                ]
                                            ],
                                            [
                                                sym("while"),
                                                [sym(">"), sym("rem"), 0],
                                                [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1]],
                                                [
                                                    sym("store"),
                                                    sym("i8"),
                                                    [sym("i64->ptr"), [sym("+"), sym("dp"), sym("rem")]],
                                                    0,
                                                    [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sp"), sym("rem")]], 0]
                                                ]
                                            ]
                                        ],
                                        [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("sp")], sym("cnt")]
                                    ]
                                ]
                            ],
                            [sym("ret"), sym("v")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Pure-OSS C-FFI attached-thread RSS/VMA page trimming (`MADV_DONTNEED` / `MADV_FREE`) routines.
# local
def xa_air_rt_pal_lib_trim_routines():
    return [
        [
            sym("routine"),
            "rt_pal_madvise_dontneed_inward",
            [[sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), 0]],
                [sym("win64"), [sym("ret"), 0]],
                [sym("wasm32"), [sym("ret"), 0]],
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("a"), sym("i64"), [sym("and"), [sym("+"), sym("lo"), 65535], -65536]],
                            [sym("b"), sym("i64"), [sym("and"), sym("hi"), -65536]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("u<"), sym("a"), sym("lo")], [sym("u<="), sym("b"), sym("a")]],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("-"), sym("b"), sym("a")]]],
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "madvise", 0, sym("a"), sym("n"), 5]],
                                    0
                                ],
                                [sym("ret"), sym("n")],
                                [sym("ret"), 0]
                            ]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let*"),
                        [
                            [sym("a"), sym("i64"), [sym("and"), [sym("+"), sym("lo"), 65535], -65536]],
                            [sym("b"), sym("i64"), [sym("and"), sym("hi"), -65536]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("u<"), sym("a"), sym("lo")], [sym("u<="), sym("b"), sym("a")]],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("-"), sym("b"), sym("a")]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("sys"), sym("madvise"), sym("a"), sym("n"), 4], 0],
                                [sym("ret"), sym("n")],
                                [sym("ret"), 0]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_trim_tc_unused",
            [[sym("tc"), sym("i64")], [sym("hp"), sym("i64")], [sym("keep_floor"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("=="), sym("tc"), 0], [sym("ret"), 0]],
            [
                sym("let"),
                [
                    [sym("tot"), sym("i64"), 0],
                    [sym("as0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 64]], 0]],
                    [sym("ae"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 72]], 0]],
                    [sym("os"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 40]], 0]],
                    [sym("oe"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 48]], 0]],
                    [sym("ob"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 56]], 0]],
                    [sym("ns"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 16]], 0]],
                    [sym("ne"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 24]], 0]]
                ],
                [
                    sym("let"),
                    [[sym("as"), sym("i64"), [sym("and"), sym("as0"), -2]]],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("as"), 0], [sym("u>"), sym("ae"), sym("as")]],
                        [
                            sym("set!"),
                            sym("tot"),
                            [sym("+"), sym("tot"), [sym("call"), "rt_pal_madvise_dontneed_inward", sym("as"), sym("ae")]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("os"), 0],
                        [sym("u>="), sym("ob"), sym("os")],
                        [sym("u<="), sym("ob"), sym("oe")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ofl"), sym("i64"), [sym("+"), sym("os"), sym("keep_floor")]],
                            [
                                sym("olo"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("and"), [sym("u>="), sym("ofl"), sym("os")], [sym("u>"), sym("ofl"), sym("ob")]],
                                    sym("ofl"),
                                    sym("ob")
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("u>"), sym("oe"), sym("olo")],
                            [
                                sym("set!"),
                                sym("tot"),
                                [sym("+"), sym("tot"), [sym("call"), "rt_pal_madvise_dontneed_inward", sym("olo"), sym("oe")]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("ns"), 0],
                        [sym("u>="), sym("hp"), sym("ns")],
                        [sym("u<="), sym("hp"), sym("ne")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("nfl"), sym("i64"), [sym("+"), sym("ns"), sym("keep_floor")]],
                            [
                                sym("nlo"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("and"), [sym("u>="), sym("nfl"), sym("ns")], [sym("u>"), sym("nfl"), sym("hp")]],
                                    sym("nfl"),
                                    sym("hp")
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("u>"), sym("ne"), sym("nlo")],
                            [
                                sym("set!"),
                                sym("tot"),
                                [sym("+"), sym("tot"), [sym("call"), "rt_pal_madvise_dontneed_inward", sym("nlo"), sym("ne")]]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), sym("tot")]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_exit_maybe_trim",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [sym("win64"), [sym("ret")]],
                [sym("wasm32"), [sym("ret")]],
                [
                    sym("portable"),
                    [
                        sym("let*"),
                        [
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                            [sym("hp"), sym("i64"), [sym("hp-get")]],
                            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                            [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                            [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
                            [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
                            [sym("as"), sym("i64"), [sym("and"), [sym("tc-load"), sym("old-alt-start")], -2]],
                            [sym("ae"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]],
                            [
                                sym("u_nur"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("ns"), 0],
                                        [sym("u>="), sym("hp"), sym("ns")],
                                        [sym("u<="), sym("hp"), sym("ne")]
                                    ],
                                    [sym("-"), sym("hp"), sym("ns")],
                                    0
                                ]
                            ],
                            [
                                sym("u_old"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("os"), 0],
                                        [sym("u>="), sym("ob"), sym("os")],
                                        [sym("u<="), sym("ob"), sym("oe")]
                                    ],
                                    [sym("-"), sym("ob"), sym("os")],
                                    0
                                ]
                            ],
                            [
                                sym("f_nur"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("ns"), 0],
                                        [sym("u>="), sym("hp"), sym("ns")],
                                        [sym("u<="), sym("hp"), sym("ne")]
                                    ],
                                    [sym("-"), sym("ne"), sym("hp")],
                                    0
                                ]
                            ],
                            [
                                sym("f_old"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("os"), 0],
                                        [sym("u>="), sym("ob"), sym("os")],
                                        [sym("u<="), sym("ob"), sym("oe")]
                                    ],
                                    [sym("-"), sym("oe"), sym("ob")],
                                    0
                                ]
                            ],
                            [
                                sym("f_alt"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("as"), 0], [sym("u>"), sym("ae"), sym("as")]],
                                    [sym("-"), sym("ae"), sym("as")],
                                    0
                                ]
                            ],
                            [sym("live0"), sym("i64"), [sym("tc-load"), sym("gc-bytes-live")]],
                            [
                                sym("thr0"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("u>"), sym("live0"), 4611686018427387903],
                                    4611686018427387903,
                                    [sym("shl"), sym("live0"), 1]
                                ]
                            ],
                            [sym("thr"), sym("i64"), [sym("if"), [sym("u>"), sym("thr0"), 8388608], sym("thr0"), 8388608]],
                            [
                                sym("delta_old"),
                                sym("i64"),
                                [sym("if"), [sym("u>"), sym("u_old"), sym("live0")], [sym("-"), sym("u_old"), sym("live0")], 0]
                            ],
                            [
                                sym("delta_tot"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("u>"), sym("u_nur"), [sym("-"), 9223372036854775807, sym("delta_old")]],
                                    9223372036854775807,
                                    [sym("+"), sym("u_nur"), sym("delta_old")]
                                ]
                            ],
                            [
                                sym("need_gc"),
                                sym("b1"),
                                [
                                    sym("and"),
                                    [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                    [sym("u>"), sym("delta_tot"), sym("thr")]
                                ]
                            ],
                            [
                                sym("ep"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                                    1
                                ]
                            ],
                            [
                                sym("need_trim"),
                                sym("b1"),
                                [
                                    sym("and"),
                                    [
                                        sym("!="),
                                        sym("ep"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70136]], 0]
                                    ],
                                    [
                                        sym("or"),
                                        [sym("u>"), sym("f_nur"), 8388608],
                                        [sym("u>"), sym("f_old"), 8388608],
                                        [sym("u>"), sym("f_alt"), 8388608]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("not"), sym("need_gc")], [sym("not"), sym("need_trim")]],
                            [sym("ret")]
                        ],
                        [
                            sym("if"),
                            sym("need_gc"),
                            [sym("progn"), [sym("tc-store"), sym("is-major"), 1], [sym("call-void"), "rt_gc_run"]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("_n"), sym("i64"), [sym("call"), "rt_lib_trim_tc_unused", sym("tc"), [sym("hp-get")], 2097152]],
                                [
                                    sym("ep2"),
                                    sym("i64"),
                                    [
                                        sym("+"),
                                        [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                                        1
                                    ]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70136]], 0, sym("ep2")],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_thread_trim",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), 0]],
                [sym("win64"), [sym("ret"), 0]],
                [sym("wasm32"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                            1
                        ],
                        [sym("ret"), -1]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("key"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                            ],
                            [sym("tc"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]]
                        ],
                        [sym("if"), [sym("=="), sym("tc"), 0], [sym("ret"), 0]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70040]], 0], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072]], 0], 0]
                            ],
                            [sym("ret"), -1]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("hp"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70016]], 0]
                                ]
                            ],
                            [sym("ret"), [sym("call"), "rt_lib_trim_tc_unused", sym("tc"), sym("hp"), 1048576]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Return the complete list of Alien-S v2 PAL, FFI, and --lib lifecycle runtime routines.
def xa_air_rt_pal_routines():
    return xa_air_rt_pal_concat([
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

