# [Alien pure view (python) | 47 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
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

# Stage-0 tail-recursive list append preserving element order without stack growth.
def xa_air_rt_w2p_append(xs, ys):
    return xa_obj_wasm_bs(reverse(xs), ys)

# Tail-recursively folds a list of routine groups into a single reversed accumulator.
def xa_air_rt_w2p_concat_rev(groups, acc):
    if (groups is None):
        return acc
    else:
        return xa_air_rt_w2p_concat_rev(tail(groups), xa_obj_wasm_bs(head(groups), acc))

# Flattens Wave 2 Parallel routine-group lists in declaration order.
def xa_air_rt_w2p_concat(groups):
    return reverse(xa_air_rt_w2p_concat_rev(groups, None))

# Builds the 256-byte ASCII lowercase map rt_intern_buf_ptr folds 1..4-byte names through (A-Z -> a-z, every
# other byte unchanged, matching rt_w2p_copy_lower) in reverse countdown order.
def xa_air_rt_w2p_lc256_rev(i, acc):
    if (i < 0):
        return acc
    else:
        return xa_air_rt_w2p_lc256_rev((i - 1), cons((i if ((i < 65) or (i > 90)) else (i + 32)), acc))

# Appends 8 little-endian mask bytes for one entry of rt_d_w2p_mask8 (low k bytes 255, high 8-k bytes 0).
def xa_air_rt_w2p_mask8_entry_rev(k, b, acc):
    if (b < 0):
        return acc
    else:
        return xa_air_rt_w2p_mask8_entry_rev(k, (b - 1), cons((255 if (b < k) else 0), acc))

# Builds the 64-byte little-endian u64 mask table rt_d_w2p_mask8[0..7] = (1 << (8*k)) - 1 for branchless 1..7B loads.
def xa_air_rt_w2p_mask8_rev(k, acc):
    if (k < 0):
        return acc
    else:
        return xa_air_rt_w2p_mask8_rev((k - 1), xa_air_rt_w2p_mask8_entry_rev(k, 7, acc))

# Public export returning Wave 2 Parallel static (data ...) forms: actor/future/network errors,
# monitor/result symbols, ALNODE02 handshake tags, /proc or /sys paths, and the symbol-interning lowercase/mask maps.
def xa_air_rt_w2p_data():
    return cons(
        [sym("data"), "rt_d_w2p_lc256", "raw", xa_air_rt_w2p_lc256_rev(255, None)],
        cons(
            [sym("data"), "rt_d_w2p_mask8", "raw", xa_air_rt_w2p_mask8_rev(7, None)],
            [
                [sym("data"), "rt_d_w2p_msg_not_pid", "string", "Expected pid\n"],
                [
                    sym("data"),
                    "rt_d_w2p_msg_pid_rng",
                    "string",
                    "make-pid expects node and local ids in 0..4294967295\n"
                ],
                [sym("data"), "rt_d_w2p_msg_not_fut", "string", "Expected future\n"],
                [sym("data"), "rt_d_w2p_msg_msg_err", "string", "Message encoding/decoding error"],
                [sym("data"), "rt_d_w2p_msg_unser", "string", "Unserializable message value\n"],
                [sym("data"), "rt_d_w2p_msg_clone_err", "string", "Thread spawn/pool error"],
                [sym("data"), "rt_d_w2p_msg_jit_spawn", "string", "spawn is not allowed inside xa-jit-call"],
                [sym("data"), "rt_d_w2p_spawn_list", "string", "spawn: expected proper list, got "],
                [sym("data"), "rt_d_w2p_msg_net_err", "string", "Actor network error"],
                [sym("data"), "rt_d_w2p_msg_sb_fut", "string", "Cannot force pending future inside sandbox"],
                [
                    sym("data"),
                    "rt_d_w2p_msg_cookie",
                    "string",
                    "node-listen/node-connect require env ALIEN_NODE_COOKIE (shared secret, 16..256 bytes)\n"
                ],
                [
                    sym("data"),
                    "rt_d_w2p_msg_bind",
                    "string",
                    "ALIEN_NODE_BIND must be a dotted-quad IPv4 address (node-listen binds 127.0.0.1 by default)\n"
                ],
                [
                    sym("data"),
                    "rt_d_w2p_msg_nc_cap",
                    "string",
                    "node-connect: listener closed or refused the connection (listener at capacity, or not an Alien node); retry later\n"
                ],
                [
                    sym("data"),
                    "rt_d_w2p_msg_nc_to",
                    "string",
                    "node-connect: timed out waiting for the listener's handshake greeting (not an Alien node, or listener overloaded)\n"
                ],
                [
                    sym("data"),
                    "rt_d_w2p_msg_nc_sh",
                    "string",
                    "node-connect: truncated handshake greeting (listener closed the connection or timed out mid-greeting; not an Alien node?)\n"
                ],
                [
                    sym("data"),
                    "rt_d_w2p_msg_nc_rst",
                    "string",
                    "node-connect: network error while reading the listener's handshake greeting (connection reset)\n"
                ],
                [
                    sym("data"),
                    "rt_d_w2p_msg_auth",
                    "string",
                    "node-connect: peer failed ALIEN_NODE_COOKIE authentication (wrong cookie, not an Alien node, or handshake timeout)\n"
                ],
                [
                    sym("data"),
                    "rt_d_w2p_msg_id0",
                    "string",
                    "node-listen/node-connect: node ids 0 (the local alias of pids minted before node-listen) and 4294967295 (unroutable remote pids) are reserved; use 1..4294967294\n"
                ],
                [
                    sym("data"),
                    "rt_d_w2p_msg_xfer_big",
                    "string",
                    "Task value too large to transfer between threads (over 512 MiB)\n"
                ],
                [
                    sym("data"),
                    "rt_d_w2p_msg_xfer_cell",
                    "string",
                    "Task value holds a mutable cell and cannot be transferred between threads\n"
                ],
                [sym("data"), "rt_d_w2p_msg_xfer_bad", "string", "Task value has a corrupt object header\n"],
                [
                    sym("data"),
                    "rt_d_w2p_eb_escape",
                    "string",
                    "ext-bytes: cannot escape thread-local host-mapped view\n"
                ],
                [sym("data"), "rt_d_w2p_msg_intern_heap", "string", "rt_intern_buf: on-heap buffer > 512 bytes"],
                [sym("data"), "rt_d_w2p_sym_ok", "string", "ok"],
                [sym("data"), "rt_d_w2p_sym_err", "string", "err"],
                [sym("data"), "rt_d_w2p_sym_down", "string", "down"],
                [sym("data"), "rt_d_w2p_sym_normal", "string", "normal"],
                [sym("data"), "rt_d_w2p_sym_error", "string", "error"],
                [sym("data"), "rt_d_w2p_sym_noproc", "string", "noproc"],
                [sym("data"), "rt_d_w2p_nsec_magic", "raw", [65, 76, 78, 79, 68, 69, 48, 50]],
                [sym("data"), "rt_d_w2p_nsec_lbl_c", "raw", [65, 76, 78, 79, 68, 69, 45, 67]],
                [sym("data"), "rt_d_w2p_nsec_lbl_s", "raw", [65, 76, 78, 79, 68, 69, 45, 83]],
                [sym("data"), "rt_d_w2p_env_cookie", "raw", "ALIEN_NODE_COOKIE="],
                [sym("data"), "rt_d_w2p_env_bind", "raw", "ALIEN_NODE_BIND="],
                [sym("data"), "rt_d_w2p_env_max_workers", "raw", "ALIEN_POOL_MAX_WORKERS="],
                [sym("data"), "rt_d_w2p_thread_status", "raw", "/proc/thread-self/status"],
                [sym("data"), "rt_d_w2p_cpu_online", "raw", "/sys/devices/system/cpu/online"],
                [sym("data"), "rt_d_w2p_proc_task", "raw", "/proc/self/task/"],
                [sym("data"), "rt_d_w2p_localhost", "raw", "localhost"]
            ]
        )
    )

# Alien-S let* bindings for t = w & 0x7f.. and out = the i64 variable w with every ASCII A-Z byte lane folded to
# a-z: the lane test ((t + 0x3f..) ^ (t + 0x25..)) & ~(w | 0x7f..) is branch-free and exact for all 256 byte
# values (lanes >= 0x80 never fold), matching rt_w2p_copy_lower and rt_d_w2p_lc256.
def xa_air_rt_w2p_lc_binds(w, tv, out):
    return [
        [tv, sym("i64"), [sym("and"), w, 9187201950435737471]],
        [
            out,
            sym("i64"),
            [
                sym("or"),
                w,
                [
                    sym("shr"),
                    [
                        sym("and"),
                        [sym("xor"), [sym("+"), tv, 4557430888798830399], [sym("+"), tv, 2676586395008836901]],
                        [sym("xor"), [sym("or"), w, 9187201950435737471], -1]
                    ],
                    2
                ]
            ]
        ]
    ]

# Alien-S let* bindings of the 2..4-byte class word lw: without fold, raw little-endian bytes (using a masked i32
# load for k=3 when str-safe guarantees an Alien string with NUL terminator); with fold, SWAR-lowercased in place.
def xa_air_rt_w2p_cls_binds(fold, str_safe, k):
    raw_expr = ([sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 0]] if al_num_eq(k, 2) else ((
        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0]], 16777215]
        if al_truthy(str_safe)
        else [
            sym("or"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 0]],
            [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 2]], 16]
        ]
    ) if al_num_eq(k, 3) else [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0]]))
    if al_truthy(fold):
        return cons([sym("w"), sym("i64"), raw_expr], xa_air_rt_w2p_lc_binds(sym("w"), sym("t1"), sym("lw")))
    else:
        return [[sym("lw"), sym("i64"), raw_expr]]

# Alien-S statements probing the symbol table with hash h bound by the enclosing let*: load the bucket head (plain
# indexed load on x86-64, whose loads already have acquire order; load-acq elsewhere), filter each node by its
# inline 64-bit hash [cur+16] == h before chasing nvp = [cur+8] (eliminating name-string cache misses on collisions).
# When `peel` is non-nil (hot raw paths), peel the head node so first-hit lookups fall straight through.
def xa_air_rt_w2p_sym_probe_opt(peel, match_, miss):
    probe = [
        sym("if"),
        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16], sym("h")],
        [
            sym("let"),
            [
                [
                    sym("nvp"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                ]
            ],
            [sym("if"), match_, [sym("ret"), [sym("i64->val"), [sym("+"), sym("cur"), 3]]]]
        ]
    ]
    next = [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24]]
    return [
        [
            sym("impl"),
            [
                sym("x86-64"),
                [
                    sym("set!"),
                    sym("cur"),
                    [
                        sym("loadx"),
                        sym("i64"),
                        [
                            sym("i64->ptr"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0]
                        ],
                        [sym("and"), sym("h"), 16383],
                        8,
                        0
                    ]
                ]
            ],
            [
                sym("portable"),
                [
                    sym("set!"),
                    sym("cur"),
                    [
                        sym("load-acq"),
                        sym("i64"),
                        [
                            sym("i64->ptr"),
                            [
                                sym("+"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0],
                                [sym("shl"), [sym("and"), sym("h"), 16383], 3]
                            ]
                        ],
                        0
                    ]
                ]
            ]
        ],
        (
            [
                sym("if"),
                [sym("!="), sym("cur"), 0],
                [sym("progn"), probe, next, [sym("while"), [sym("!="), sym("cur"), 0], probe, next]]
            ]
            if al_truthy(peel)
            else [sym("while"), [sym("!="), sym("cur"), 0], probe, next]
        ),
        miss
    ]

# Default hot symbol-table probe with peeled head node.
def xa_air_rt_w2p_sym_probe(match_, miss):
    return xa_air_rt_w2p_sym_probe_opt(True, match_, miss)

# Alien-S let* bindings computing `out` = non-zero iff any byte lane of qword `w` is an ASCII uppercase letter A-Z.
def xa_air_rt_w2p_up_binds(w, tv, out):
    return [
        [tv, sym("i64"), [sym("and"), w, 9187201950435737471]],
        [
            out,
            sym("i64"),
            [
                sym("and"),
                [sym("xor"), [sym("+"), tv, 4557430888798830399], [sym("+"), tv, 2676586395008836901]],
                [sym("xor"), [sym("or"), w, 9187201950435737471], -1]
            ]
        ]
    ]

# Miss statement of a class lookup: case-folding lookups insert directly through rt_intern_buf_miss; raw lookups
# tailcall compact cold helpers (rt_w2p_short_miss / rt_w2p_long_miss) that check ASCII A-Z once instead of
# duplicating SWAR uppercase checks into every length arm, keeping hot lookup routines compact for I-cache and ELF diet.
def xa_air_rt_w2p_cls_miss(fold, nlen, twin, up_kind):
    ins = [
        sym("tailcall"),
        "rt_intern_buf_miss",
        [sym("ptr->i64"), sym("bp")],
        nlen,
        [sym("and"), sym("h"), 16383],
        sym("h")
    ]
    retry = [sym("tailcall"), twin, [sym("ptr->i64"), sym("bp")], sym("n")]
    if al_truthy(fold):
        return ins
    elif al_equal(up_kind, sym("byte")):
        return [sym("if"), [sym("u<"), [sym("-"), sym("lw"), 65], 26], retry, ins]
    elif al_equal(up_kind, sym("w1")):
        return [sym("tailcall"), "rt_w2p_short_miss", [sym("ptr->i64"), sym("bp")], nlen, sym("lw"), sym("h")]
    elif al_equal(up_kind, sym("w2")):
        return [
            sym("tailcall"),
            "rt_w2p_long_miss",
            [sym("ptr->i64"), sym("bp")],
            sym("n"),
            sym("lw"),
            sym("b"),
            sym("h")
        ]
    else:
        return retry

# One 1-imul keyed bijective lookup for 0..4B classes (where input fits in 32 bits and multiplier y is independent
# of input bytes, so m = (x_expr ^ seed) * (y_expr | 1), h = m ^ (m >> 32) achieves full SAC avalanche across all
# bucket/HAMT bits without 128-bit mul/umulh), then probes the bucket for `match` or runs `miss`.
def xa_air_rt_w2p_sym_lookup_short(peel, binds, x_expr, y_expr, match_, miss):
    return cons(
        sym("let*"),
        cons(
            xa_air_rt_w2p_append(binds, [
                [
                    sym("seed"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                ],
                [sym("hm"), sym("i64"), [sym("*"), [sym("xor"), x_expr, sym("seed")], [sym("or"), y_expr, 1]]],
                [sym("h"), sym("i64"), [sym("xor"), sym("hm"), [sym("shr"), sym("hm"), 32]]],
                [sym("cur"), sym("i64"), 0]
            ]),
            xa_air_rt_w2p_sym_probe_opt(peel, match_, miss)
        )
    )

# One 128-bit wymix lookup for 5..16B names (64-bit packed inputs needing full 128-bit product mixing):
# m = wymix(lw ^ seed, y), h = m ^ (m >> 32), then probes the bucket for `match` or runs `miss`.
def xa_air_rt_w2p_sym_lookup(peel, binds, y, match_, miss):
    return cons(
        sym("let*"),
        cons(
            xa_air_rt_w2p_append(binds, [
                [
                    sym("seed"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                ],
                [sym("x"), sym("i64"), [sym("xor"), sym("lw"), sym("seed")]],
                [sym("y"), sym("i64"), y],
                [
                    sym("hm"),
                    sym("i64"),
                    [sym("xor"), [sym("*"), sym("x"), sym("y")], [sym("umulh"), sym("x"), sym("y")]]
                ],
                [sym("h"), sym("i64"), [sym("xor"), sym("hm"), [sym("shr"), sym("hm"), 32]]],
                [sym("cur"), sym("i64"), 0]
            ]),
            xa_air_rt_w2p_sym_probe_opt(peel, match_, miss)
        )
    )

# Match test of the 1..4-byte classes: the stored name has length nlen and its word `sword` equals lw.
def xa_air_rt_w2p_sym_match(nlen, sword):
    return [
        sym("and"),
        [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6], nlen],
        [sym("=="), sword, sym("lw")]
    ]

# Alien-S dispatch over length classes 0..7 for bp and n < 8 (when long-opt is non-nil, n >= 8 branches to long-opt).
# 0..4B hashes lw with 1-imul keyed mix; 5..7B packs the overlapping u32 halves into 64-bit lw and hashes with
# 128-bit wymix(lw ^ seed, seed + K + n) for unbiased SAC across all bits; fold=t SWAR-lowercases first.
def xa_air_rt_w2p_intern_short_classes(fold, str_safe, long_opt):
    peel = (str_safe if (not al_truthy(fold)) else None)
    cls4_7 = [
        sym("if"),
        [sym("=="), sym("n"), 4],
        xa_air_rt_w2p_sym_lookup_short(peel, xa_air_rt_w2p_cls_binds(fold, str_safe, 4), sym("lw"), [sym("+"), sym("seed"), 2135587865], xa_air_rt_w2p_sym_match(4, [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("nvp"), 14]]), xa_air_rt_w2p_cls_miss(fold, 4, "rt_w2p_intern_fold", sym("w1"))),
        xa_air_rt_w2p_sym_lookup(peel, (
            cons(
                [
                    sym("w0"),
                    sym("i64"),
                    [
                        sym("or"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0]],
                        [
                            sym("shl"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("ptr+"), sym("bp"), sym("n")], -4]],
                            32
                        ]
                    ]
                ],
                xa_air_rt_w2p_lc_binds(sym("w0"), sym("t1"), sym("lw"))
            )
            if al_truthy(fold)
            else [
                [
                    sym("lw"),
                    sym("i64"),
                    [
                        sym("or"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0]],
                        [
                            sym("shl"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("ptr+"), sym("bp"), sym("n")], -4]],
                            32
                        ]
                    ]
                ]
            ]
        ), [sym("+"), [sym("+"), sym("seed"), sym("n")], 2135587861], [
            sym("and"),
            [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6], sym("n")],
            [
                sym("=="),
                [
                    sym("or"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("nvp"), 14]],
                    [
                        sym("shl"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("ptr+"), sym("nvp"), sym("n")], 10]],
                        32
                    ]
                ],
                sym("lw")
            ]
        ], xa_air_rt_w2p_cls_miss(fold, sym("n"), "rt_w2p_intern_fold", sym("w1")))
    ]
    return [
        sym("if"),
        [sym("u<"), sym("n"), 4],
        [
            sym("if"),
            [sym("=="), sym("n"), 3],
            xa_air_rt_w2p_sym_lookup_short(peel, xa_air_rt_w2p_cls_binds(fold, str_safe, 3), sym("lw"), [sym("+"), sym("seed"), 2135587864], xa_air_rt_w2p_sym_match(3, [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("nvp"), 14]]), xa_air_rt_w2p_cls_miss(fold, 3, "rt_w2p_intern_fold", sym("w1"))),
            [
                sym("if"),
                [sym("=="), sym("n"), 2],
                xa_air_rt_w2p_sym_lookup_short(peel, xa_air_rt_w2p_cls_binds(fold, str_safe, 2), sym("lw"), [sym("+"), sym("seed"), 2135587863], xa_air_rt_w2p_sym_match(2, [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("nvp"), 14]], 65535]), xa_air_rt_w2p_cls_miss(fold, 2, "rt_w2p_intern_fold", sym("w1"))),
                [
                    sym("if"),
                    [sym("=="), sym("n"), 0],
                    [sym("tailcall"), "rt_w2p_intern_empty", [sym("ptr->i64"), sym("bp")]],
                    [
                        sym("let"),
                        [
                            [
                                sym("lw"),
                                sym("i64"),
                                (
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("loadx"),
                                            sym("i8"),
                                            [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_w2p_lc256"]]],
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 0]],
                                            1,
                                            0
                                        ]
                                    ]
                                    if al_truthy(fold)
                                    else [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 0]]
                                )
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("lw"), 116],
                            [
                                sym("let"),
                                [[sym("tv"), sym("i64"), [sym("val->i64"), [sym("true")]]]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("tv"), 0], [sym("!="), sym("tv"), 7]],
                                    [sym("ret"), [sym("i64->val"), sym("tv")]]
                                ]
                            ]
                        ],
                        xa_air_rt_w2p_sym_lookup_short(peel, None, sym("lw"), [sym("+"), sym("seed"), 2135587862], xa_air_rt_w2p_sym_match(1, [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("nvp"), 14]]), xa_air_rt_w2p_cls_miss(fold, 1, "rt_w2p_intern_fold", sym("byte")))
                    ]
                ]
            ]
        ],
        (cls4_7 if (long_opt is None) else [sym("if"), [sym("u>="), sym("n"), 8], long_opt, cls4_7])
    ]

# rt_w2p_intern_ptr_core (fold nil), the lock-free bucket-table lookup behind arbitrary-buffer interning, and its
# case-folding twin rt_w2p_intern_fold (fold t): n >= 8 routes to rt_intern_buf_long / rt_w2p_intern_long_fold.
def xa_air_rt_w2p_intern_ptr_routine(fold):
    return [
        sym("routine"),
        ("rt_w2p_intern_fold" if al_truthy(fold) else "rt_w2p_intern_ptr_core"),
        [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]]],
            xa_air_rt_w2p_intern_short_classes(fold, None, [
                sym("tailcall"),
                ("rt_w2p_intern_long_fold" if al_truthy(fold) else "rt_intern_buf_long"),
                [sym("ptr->i64"), sym("bp")],
                sym("n")
            ])
        ]
    ]

# rt_w2p_intern_str_short: compact frameless 2-arg n < 8 bucket-table lookup for known Alien string buffers
# (miss path of rt_str_range_to_sym); omits n >= 8 and uses a masked 32-bit load for n == 3.
def xa_air_rt_w2p_intern_str_short_routine():
    return [
        sym("routine"),
        "rt_w2p_intern_str_short",
        [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]]],
            xa_air_rt_w2p_intern_short_classes(None, True, None)
        ]
    ]

# rt_str_range_to_sym, the fused (sym (slice s i j)) entry (overrides W1): frameless tag/bounds checks and
# zero-taken-jump fall-through direct-mapped 1..7B cache hit (TC+81920, 1024x16B); 8..512B tailcalls
# rt_intern_buf_long (probing C2 8..16B at TC+98304 and C3 17..32B at TC+106496).
def xa_air_rt_w2p_srsym_routine():
    return [
        sym("routine"),
        "rt_str_range_to_sym",
        [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("p"), sym("i64"), [sym("+"), [sym("val->i64"), sym("s")], 14]],
                [sym("wi"), sym("i64"), [sym("val->i64"), sym("i")]],
                [sym("wj"), sym("i64"), [sym("val->i64"), sym("j")]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("or"), sym("p"), [sym("or"), sym("wi"), sym("wj")]], 7], 0],
                [
                    sym("tailcall"),
                    "rt_w2p_srsym_slow",
                    [sym("i64->val"), [sym("-"), sym("p"), 14]],
                    [sym("i64->val"), sym("wi")],
                    [sym("i64->val"), sym("wj")]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], -8]],
                    [sym("si"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                    [sym("sj"), sym("i64"), [sym("sar"), sym("wj"), 3]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("u>"), sym("si"), sym("sj")], [sym("u>"), sym("sj"), sym("slen")]],
                    [
                        sym("tailcall"),
                        "rt_w2p_srsym_slow",
                        [sym("i64->val"), [sym("-"), sym("p"), 14]],
                        [sym("i64->val"), sym("wi")],
                        [sym("i64->val"), sym("wj")]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("n"), sym("i64"), [sym("-"), sym("sj"), sym("si")]],
                        [sym("buf"), sym("i64"), [sym("+"), sym("p"), sym("si")]]
                    ],
                    [
                        sym("if"),
                        [sym("u>="), [sym("-"), sym("n"), 1], 7],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("u<="), [sym("-"), sym("n"), 8], 504],
                                [sym("tailcall"), "rt_intern_buf_long", sym("buf"), sym("n")]
                            ],
                            [sym("if"), [sym("=="), sym("n"), 0], [sym("tailcall"), "rt_w2p_intern_empty", sym("buf")]],
                            [
                                sym("tailcall"),
                                "rt_w2p_srsym_slow",
                                [sym("i64->val"), [sym("-"), sym("p"), 14]],
                                [sym("i64->val"), sym("wi")],
                                [sym("i64->val"), sym("wj")]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), [sym("+"), sym("si"), 8], sym("slen")],
                        [sym("tailcall"), "rt_w2p_intern_str_short", sym("buf"), sym("n")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("raw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("buf")], 0]],
                            [
                                sym("mask"),
                                sym("i64"),
                                [
                                    sym("loadx"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_w2p_mask8"]]],
                                    sym("n"),
                                    8,
                                    0
                                ]
                            ],
                            [
                                sym("key"),
                                sym("i64"),
                                [sym("or"), [sym("and"), sym("raw"), sym("mask")], [sym("shl"), sym("n"), 56]]
                            ],
                            [
                                sym("off"),
                                sym("i64"),
                                [sym("and"), [sym("shr"), [sym("*"), sym("key"), -7046029254386353131], 50], 16368]
                            ],
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                            [
                                sym("ep"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                                    1
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73712]], 0],
                                sym("ep")
                            ],
                            [sym("tailcall"), "rt_w2p_sym_c1_miss", sym("buf"), sym("n"), sym("key"), sym("off")]
                        ],
                        [
                            sym("let"),
                            [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 81920], sym("off")]]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("load"), sym("i64"), sym("ent"), 0], sym("key")],
                                [sym("tailcall"), "rt_w2p_sym_c1_miss", sym("buf"), sym("n"), sym("key"), sym("off")]
                            ],
                            [sym("ret"), [sym("load"), sym("val"), sym("ent"), 8]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# rt_w2p_intern_long_core (fold nil) and its case-folding twin rt_w2p_intern_long_fold (fold t), frameless 2-arg
# 8..16-byte bucket-table lookups hashing lw = q[0], b = q[n-8] with [cur+16]==h filter and lowercase skip-fold.
def xa_air_rt_w2p_intern_long_routine(fold):
    return [
        sym("routine"),
        ("rt_w2p_intern_long_fold" if al_truthy(fold) else "rt_w2p_intern_long_core"),
        [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]]],
            [
                sym("if"),
                [sym("u>"), sym("n"), 16],
                [
                    sym("tailcall"),
                    ("rt_w2p_intern_xlong_fold" if al_truthy(fold) else "rt_w2p_intern_xlong"),
                    [sym("ptr->i64"), sym("bp")],
                    sym("n")
                ]
            ],
            xa_air_rt_w2p_sym_lookup(al_bool((not al_truthy(fold))), (
                cons(
                    [sym("wa"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0]],
                    xa_air_rt_w2p_append(xa_air_rt_w2p_lc_binds(sym("wa"), sym("ta"), sym("lw")), cons(
                        [sym("wb"), sym("i64"), [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8]],
                        xa_air_rt_w2p_lc_binds(sym("wb"), sym("tb"), sym("b"))
                    ))
                )
                if al_truthy(fold)
                else [
                    [sym("lw"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0]],
                    [sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8]]
                ]
            ), [sym("xor"), sym("b"), [sym("+"), [sym("+"), sym("seed"), sym("n")], 2135587861]], [
                sym("and"),
                [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6], sym("n")],
                [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 14], sym("lw")],
                [sym("=="), [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], 6], sym("b")]
            ], xa_air_rt_w2p_cls_miss(fold, sym("n"), "rt_w2p_intern_long_fold", sym("w2")))
        ]
    ]

# Final let* bindings of the n >= 17-byte hash, from the last two qwords la and lb and the absorbed acc.
def xa_air_rt_w2p_sym_hash_tail():
    return [
        [sym("xa"), sym("i64"), [sym("xor"), sym("la"), sym("seed")]],
        [sym("yb"), sym("i64"), [sym("xor"), sym("lb"), sym("acc")]],
        [
            sym("hm"),
            sym("i64"),
            [sym("xor"), [sym("*"), sym("xa"), sym("yb")], [sym("umulh"), sym("xa"), sym("yb")]]
        ],
        [sym("h"), sym("i64"), [sym("xor"), sym("hm"), [sym("shr"), sym("hm"), 32]]]
    ]

# Alien-S let* binding h, the keyed wymix hash of the n >= 17-byte name at buf, around `body`: acc = seed + K + n
# absorbs each prefix qword before the last 16 bytes via keyed 128-bit wymix(acc, q ^ seed), then finishes with
# 128-bit keyed wymix(q[n-16] ^ seed, q[n-8] ^ acc), h = m ^ (m >> 32).
def xa_air_rt_w2p_sym_hash_let(fold, body):
    return [
        sym("let*"),
        [
            [
                sym("seed"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
            ],
            [sym("acc"), sym("i64"), [sym("+"), [sym("+"), sym("seed"), sym("n")], 2135587861]],
            [sym("p"), sym("i64"), sym("buf")],
            [sym("e"), sym("i64"), [sym("+"), sym("buf"), [sym("-"), sym("n"), 16]]]
        ],
        [
            sym("while"),
            [sym("u<"), sym("p"), sym("e")],
            [
                sym("let*"),
                (
                    cons(
                        [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]],
                        xa_air_rt_w2p_append(xa_air_rt_w2p_lc_binds(sym("w"), sym("t1"), sym("lw")), [[sym("x"), sym("i64"), [sym("xor"), sym("lw"), sym("seed")]]])
                    )
                    if al_truthy(fold)
                    else [
                        [
                            sym("x"),
                            sym("i64"),
                            [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0], sym("seed")]
                        ]
                    ]
                ),
                [
                    sym("set!"),
                    sym("acc"),
                    [sym("xor"), [sym("*"), sym("acc"), sym("x")], [sym("umulh"), sym("acc"), sym("x")]]
                ],
                [sym("set!"), sym("p"), [sym("+"), sym("p"), 8]]
            ]
        ],
        cons(
            sym("let*"),
            cons(
                (
                    cons(
                        [sym("wa"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0]],
                        xa_air_rt_w2p_append(xa_air_rt_w2p_lc_binds(sym("wa"), sym("ta"), sym("la")), cons(
                            [sym("wb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 8]],
                            xa_air_rt_w2p_append(xa_air_rt_w2p_lc_binds(sym("wb"), sym("tb"), sym("lb")), xa_air_rt_w2p_sym_hash_tail())
                        ))
                    )
                    if al_truthy(fold)
                    else cons(
                        [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0]],
                        cons(
                            [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 8]],
                            xa_air_rt_w2p_sym_hash_tail()
                        )
                    )
                ),
                body
            )
        )
    ]

# rt_w2p_sym_hash, the case-folding n >= 17-byte name hash (rt_w2p_intern_xlong_fold and the cold string->symbol path).
def xa_air_rt_w2p_sym_hash_routine():
    return [
        sym("routine"),
        "rt_w2p_sym_hash",
        [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        xa_air_rt_w2p_sym_hash_let(True, [[sym("ret"), sym("h")]])
    ]

# rt_w2p_intern_xlong_core: compact frameless 2-arg bucket lookup for 17..32B names (miss path of C3 cache).
# Handles 17..24B (3 qwords, 0 loops) and 25..32B (4 qwords, 0 loops) with [cur+16]==h filtering and zero spills.
def xa_air_rt_w2p_intern_xlong_core_routine():
    return [
        sym("routine"),
        "rt_w2p_intern_xlong_core",
        [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("u<="), sym("n"), 24],
            [
                sym("let*"),
                [
                    [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]],
                    [
                        sym("seed"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                    ],
                    [sym("acc0"), sym("i64"), [sym("+"), [sym("+"), sym("seed"), sym("n")], 2135587861]],
                    [sym("x0"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("bp"), 0], sym("seed")]],
                    [
                        sym("acc1"),
                        sym("i64"),
                        [sym("xor"), [sym("*"), sym("acc0"), sym("x0")], [sym("umulh"), sym("acc0"), sym("x0")]]
                    ],
                    [sym("e"), sym("ptr"), [sym("ptr+"), sym("bp"), [sym("-"), sym("n"), 16]]],
                    [sym("xa"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("e"), 0], sym("seed")]],
                    [sym("yb"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("e"), 8], sym("acc1")]],
                    [
                        sym("hm"),
                        sym("i64"),
                        [sym("xor"), [sym("*"), sym("xa"), sym("yb")], [sym("umulh"), sym("xa"), sym("yb")]]
                    ],
                    [sym("h"), sym("i64"), [sym("xor"), sym("hm"), [sym("shr"), sym("hm"), 32]]],
                    [sym("cur"), sym("i64"), 0]
                ],
                cons(
                    sym("progn"),
                    xa_air_rt_w2p_sym_probe_opt(None, [
                        sym("and"),
                        [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6], sym("n")],
                        [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 14], [sym("load"), sym("i64"), sym("bp"), 0]],
                        [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], -2],
                            [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -16]
                        ],
                        [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], 6],
                            [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8]
                        ]
                    ], [sym("tailcall"), "rt_w2p_xlong_miss", [sym("ptr->i64"), sym("bp")], sym("n"), sym("h")])
                )
            ],
            [
                sym("let*"),
                [
                    [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]],
                    [
                        sym("seed"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                    ],
                    [sym("acc0"), sym("i64"), [sym("+"), [sym("+"), sym("seed"), sym("n")], 2135587861]],
                    [sym("x0"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("bp"), 0], sym("seed")]],
                    [
                        sym("acc1"),
                        sym("i64"),
                        [sym("xor"), [sym("*"), sym("acc0"), sym("x0")], [sym("umulh"), sym("acc0"), sym("x0")]]
                    ],
                    [sym("x1"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("bp"), 8], sym("seed")]],
                    [
                        sym("acc2"),
                        sym("i64"),
                        [sym("xor"), [sym("*"), sym("acc1"), sym("x1")], [sym("umulh"), sym("acc1"), sym("x1")]]
                    ],
                    [sym("e"), sym("ptr"), [sym("ptr+"), sym("bp"), [sym("-"), sym("n"), 16]]],
                    [sym("xa"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("e"), 0], sym("seed")]],
                    [sym("yb"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("e"), 8], sym("acc2")]],
                    [
                        sym("hm"),
                        sym("i64"),
                        [sym("xor"), [sym("*"), sym("xa"), sym("yb")], [sym("umulh"), sym("xa"), sym("yb")]]
                    ],
                    [sym("h"), sym("i64"), [sym("xor"), sym("hm"), [sym("shr"), sym("hm"), 32]]],
                    [sym("cur"), sym("i64"), 0]
                ],
                cons(
                    sym("progn"),
                    xa_air_rt_w2p_sym_probe_opt(None, [
                        sym("and"),
                        [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6], sym("n")],
                        [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 14], [sym("load"), sym("i64"), sym("bp"), 0]],
                        [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 22], [sym("load"), sym("i64"), sym("bp"), 8]],
                        [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], -2],
                            [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -16]
                        ],
                        [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], 6],
                            [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8]
                        ]
                    ], [sym("tailcall"), "rt_w2p_xlong_miss", [sym("ptr->i64"), sym("bp")], sym("n"), sym("h")])
                )
            ]
        ]
    ]

# Compact cold raw-miss helpers shared across 2..7B, 8..16B, and 17..32B symbol lookups: skip the redundant
# case-folding bucket walk whenever the input bytes contain zero ASCII A-Z characters.
def xa_air_rt_w2p_raw_miss_routines():
    return [
        [
            sym("routine"),
            "rt_w2p_short_miss",
            [[sym("buf"), sym("i64")], [sym("n"), sym("i64")], [sym("lw"), sym("i64")], [sym("h"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                xa_air_rt_w2p_up_binds(sym("lw"), sym("tu1"), sym("up1")),
                [
                    sym("if"),
                    [sym("=="), sym("up1"), 0],
                    [
                        sym("tailcall"),
                        "rt_intern_buf_miss",
                        sym("buf"),
                        sym("n"),
                        [sym("and"), sym("h"), 16383],
                        sym("h")
                    ],
                    [sym("tailcall"), "rt_w2p_intern_fold", sym("buf"), sym("n")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_long_miss",
            [
                [sym("buf"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("lw"), sym("i64")],
                [sym("b"), sym("i64")],
                [sym("h"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                xa_air_rt_w2p_append(xa_air_rt_w2p_up_binds(sym("lw"), sym("tu1"), sym("up1")), xa_air_rt_w2p_up_binds(sym("b"), sym("tu2"), sym("up2"))),
                [
                    sym("if"),
                    [sym("=="), [sym("or"), sym("up1"), sym("up2")], 0],
                    [
                        sym("tailcall"),
                        "rt_intern_buf_miss",
                        sym("buf"),
                        sym("n"),
                        [sym("and"), sym("h"), 16383],
                        sym("h")
                    ],
                    [sym("tailcall"), "rt_w2p_intern_long_fold", sym("buf"), sym("n")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xlong_miss",
            [[sym("buf"), sym("i64")], [sym("n"), sym("i64")], [sym("h"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("p"), sym("i64"), sym("buf")],
                    [sym("e"), sym("i64"), [sym("+"), sym("buf"), [sym("-"), sym("n"), 8]]]
                ],
                [
                    sym("while"),
                    [sym("u<"), sym("p"), sym("e")],
                    [
                        sym("let*"),
                        cons(
                            [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]],
                            xa_air_rt_w2p_up_binds(sym("w"), sym("tu"), sym("u"))
                        ),
                        [
                            sym("if"),
                            [sym("!="), sym("u"), 0],
                            [sym("tailcall"), "rt_w2p_intern_xlong_fold", sym("buf"), sym("n")]
                        ]
                    ],
                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 8]]
                ],
                [
                    sym("let*"),
                    cons(
                        [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0]],
                        xa_air_rt_w2p_up_binds(sym("w"), sym("tu"), sym("u"))
                    ),
                    [
                        sym("if"),
                        [sym("=="), sym("u"), 0],
                        [
                            sym("tailcall"),
                            "rt_intern_buf_miss",
                            sym("buf"),
                            sym("n"),
                            [sym("and"), sym("h"), 16383],
                            sym("h")
                        ],
                        [sym("tailcall"), "rt_w2p_intern_xlong_fold", sym("buf"), sym("n")]
                    ]
                ]
            ]
        ]
    ]

# rt_w2p_intern_xlong, the frameless n >= 17 lookup: 17..32B tailcalls loop-free hash-filtered rt_w2p_intern_xlong_core.
def xa_air_rt_w2p_intern_xlong_routine():
    return [
        sym("routine"),
        "rt_w2p_intern_xlong",
        [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("u<="), sym("n"), 32],
            [sym("tailcall"), "rt_w2p_intern_xlong_core", sym("buf"), sym("n")]
        ],
        [
            sym("if"),
            [sym("u>"), sym("n"), 1024],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_w2p_sb_sym_cap"]
            ]
        ],
        xa_air_rt_w2p_sym_hash_let(None, [
            [
                sym("let"),
                [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]], [sym("cur"), sym("i64"), 0]],
                [
                    sym("impl"),
                    [
                        sym("x86-64"),
                        [
                            sym("set!"),
                            sym("cur"),
                            [
                                sym("loadx"),
                                sym("i64"),
                                [
                                    sym("i64->ptr"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0]
                                ],
                                [sym("and"), sym("h"), 16383],
                                8,
                                0
                            ]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("set!"),
                            sym("cur"),
                            [
                                sym("load-acq"),
                                sym("i64"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("+"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0],
                                        [sym("shl"), [sym("and"), sym("h"), 16383], 3]
                                    ]
                                ],
                                0
                            ]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16], sym("h")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("nvp"),
                                    sym("ptr"),
                                    [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6], sym("n")],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], -2], sym("la")],
                                        [sym("=="), [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], 6], sym("lb")]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("j"), sym("i64"), 0], [sym("jn"), sym("i64"), [sym("shr"), [sym("-"), sym("n"), 9], 3]]],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("j"), sym("jn")],
                                            [
                                                sym("if"),
                                                [
                                                    sym("!="),
                                                    [sym("loadx"), sym("i64"), sym("bp"), sym("j"), 8, 0],
                                                    [sym("loadx"), sym("i64"), sym("nvp"), sym("j"), 8, 14]
                                                ],
                                                [sym("tailcall"), "rt_w2p_intern_xlong_fold", [sym("ptr->i64"), sym("bp")], sym("n")]
                                            ],
                                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                        ],
                                        [sym("ret"), [sym("i64->val"), [sym("+"), sym("cur"), 3]]]
                                    ],
                                    [sym("tailcall"), "rt_w2p_intern_xlong_fold", [sym("ptr->i64"), sym("bp")], sym("n")]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24]]
                ],
                [sym("tailcall"), "rt_w2p_intern_xlong_fold", [sym("ptr->i64"), sym("bp")], sym("n")]
            ]
        ])
    ]

# Case-folding n >= 17 lookup (rt_w2p_intern_xlong's retry): hashes via rt_w2p_sym_hash, then compares each
# qword SWAR-lowercased so mixed-case long symbols hit directly without deferring to rt_w2p_intern_ci.
def xa_air_rt_w2p_intern_xlong_fold_routine():
    return [
        sym("routine"),
        "rt_w2p_intern_xlong_fold",
        [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("h"), sym("i64"), [sym("call"), "rt_w2p_sym_hash", sym("buf"), sym("n")]],
                [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]],
                [sym("cur"), sym("i64"), 0]
            ],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("set!"),
                        sym("cur"),
                        [
                            sym("loadx"),
                            sym("i64"),
                            [
                                sym("i64->ptr"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0]
                            ],
                            [sym("and"), sym("h"), 16383],
                            8,
                            0
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("set!"),
                        sym("cur"),
                        [
                            sym("load-acq"),
                            sym("i64"),
                            [
                                sym("i64->ptr"),
                                [
                                    sym("+"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0],
                                    [sym("shl"), [sym("and"), sym("h"), 16383], 3]
                                ]
                            ],
                            0
                        ]
                    ]
                ]
            ],
            [
                sym("while"),
                [sym("!="), sym("cur"), 0],
                [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16], sym("h")],
                    [
                        sym("let"),
                        [
                            [
                                sym("nvp"),
                                sym("ptr"),
                                [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6], sym("n")],
                            [
                                sym("let"),
                                [[sym("j"), sym("i64"), 0], [sym("jn"), sym("i64"), [sym("shr"), [sym("-"), sym("n"), 1], 3]]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), sym("jn")],
                                    [
                                        sym("let*"),
                                        cons(
                                            [sym("w"), sym("i64"), [sym("loadx"), sym("i64"), sym("bp"), sym("j"), 8, 0]],
                                            xa_air_rt_w2p_lc_binds(sym("w"), sym("t1"), sym("lw"))
                                        ),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("lw"), [sym("loadx"), sym("i64"), sym("nvp"), sym("j"), 8, 14]],
                                            [sym("tailcall"), "rt_w2p_intern_ci", [sym("ptr->i64"), sym("bp")], sym("n"), sym("h")]
                                        ]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ],
                                [
                                    sym("let*"),
                                    cons(
                                        [sym("wt"), sym("i64"), [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8]],
                                        xa_air_rt_w2p_lc_binds(sym("wt"), sym("tt"), sym("lwt"))
                                    ),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("lwt"), [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], 6]],
                                        [sym("ret"), [sym("i64->val"), [sym("+"), sym("cur"), 3]]]
                                    ],
                                    [sym("tailcall"), "rt_w2p_intern_ci", [sym("ptr->i64"), sym("bp")], sym("n"), sym("h")]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24]]
            ],
            [
                sym("tailcall"),
                "rt_intern_buf_miss",
                [sym("ptr->i64"), sym("bp")],
                sym("n"),
                [sym("and"), sym("h"), 16383],
                sym("h")
            ]
        ]
    ]

# Part 1 of the symbol interning tail bundle assembled by xa-air-rt-w2p-sym-tail-routines: rt_w2p_sym_c1_miss .. rt_w2p_sym_c2_miss (3 routines).
# local
def xa_air_rt_w2p_sym_tail_part_01():
    return [
        [
            sym("routine"),
            "rt_w2p_sym_c1_miss",
            [
                [sym("buf"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("key"), sym("i64")],
                [sym("off"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("res"), sym("val"), [sym("call"), "rt_w2p_intern_str_short", sym("buf"), sym("n")]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("val->i64"), sym("res")], 7], 3],
                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("!="), [sym("tc-load"), sym("non-main")], 1],
                        [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0],
                            0
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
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
                                sym("cur_ep"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73712]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("cur_ep"), sym("ep")],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("cur_ep"), 0],
                                    [
                                        sym("memset"),
                                        [sym("i64->ptr"), [sym("+"), sym("tc"), 81920]],
                                        [sym("trunc"), sym("i8"), 0],
                                        16384
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73712]], 0, sym("ep")]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 81920], sym("off")]]]],
                            [sym("store"), sym("i64"), sym("ent"), 0, sym("key")],
                            [sym("store"), sym("val"), sym("ent"), 8, sym("res")]
                        ]
                    ]
                ],
                [sym("ret"), sym("res")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_sym_c1_ptr_miss",
            [
                [sym("buf"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("key"), sym("i64")],
                [sym("off"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("res"), sym("val"), [sym("call"), "rt_w2p_intern_ptr_core", sym("buf"), sym("n")]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("val->i64"), sym("res")], 7], 3],
                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("!="), [sym("tc-load"), sym("non-main")], 1],
                        [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0],
                            0
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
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
                                sym("cur_ep"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73712]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("cur_ep"), sym("ep")],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("cur_ep"), 0],
                                    [
                                        sym("memset"),
                                        [sym("i64->ptr"), [sym("+"), sym("tc"), 81920]],
                                        [sym("trunc"), sym("i8"), 0],
                                        16384
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73712]], 0, sym("ep")]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 81920], sym("off")]]]],
                            [sym("store"), sym("i64"), sym("ent"), 0, sym("key")],
                            [sym("store"), sym("val"), sym("ent"), 8, sym("res")]
                        ]
                    ]
                ],
                [sym("ret"), sym("res")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_sym_c2_miss",
            [
                [sym("buf"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("q0"), sym("i64")],
                [sym("q1"), sym("i64")],
                [sym("off"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("res"), sym("val"), [sym("call"), "rt_w2p_intern_long_core", sym("buf"), sym("n")]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("val->i64"), sym("res")], 7], 3],
                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("!="), [sym("tc-load"), sym("non-main")], 1],
                        [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0],
                            0
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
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
                                sym("cur_ep"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73720]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("cur_ep"), sym("ep")],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("cur_ep"), 0],
                                    [
                                        sym("memset"),
                                        [sym("i64->ptr"), [sym("+"), sym("tc"), 98304]],
                                        [sym("trunc"), sym("i8"), 0],
                                        16384
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73720]], 0, sym("ep")]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 98304], sym("off")]]]],
                            [sym("store"), sym("i64"), sym("ent"), 0, sym("q0")],
                            [sym("store"), sym("i64"), sym("ent"), 8, sym("q1")],
                            [sym("store"), sym("i64"), sym("ent"), 16, sym("n")],
                            [sym("store"), sym("val"), sym("ent"), 24, sym("res")]
                        ]
                    ]
                ],
                [sym("ret"), sym("res")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_sym_c3_miss",
            [
                [sym("buf"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("q0"), sym("i64")],
                [sym("q1"), sym("i64")],
                [sym("q2"), sym("i64")],
                [sym("q3"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("res"), sym("val"), [sym("call"), "rt_w2p_intern_xlong_core", sym("buf"), sym("n")]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("val->i64"), sym("res")], 7], 3],
                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("!="), [sym("tc-load"), sym("non-main")], 1],
                        [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0],
                            0
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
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
                                sym("cur_ep"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73720]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("cur_ep"), sym("ep")],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("cur_ep"), 0],
                                    [
                                        sym("memset"),
                                        [sym("i64->ptr"), [sym("+"), sym("tc"), 98304]],
                                        [sym("trunc"), sym("i8"), 0],
                                        16384
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73720]], 0, sym("ep")]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("h"),
                                    sym("i64"),
                                    [
                                        sym("*"),
                                        [
                                            sym("xor"),
                                            [sym("xor"), sym("q0"), [sym("shl"), sym("q1"), 5]],
                                            [sym("xor"), [sym("shl"), sym("q2"), 11], [sym("xor"), [sym("shl"), sym("q3"), 17], sym("n")]]
                                        ],
                                        -7046029254386353131
                                    ]
                                ],
                                [sym("off"), sym("i64"), [sym("and"), [sym("shr"), sym("h"), 51], 8128]],
                                [sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 106496], sym("off")]]]
                            ],
                            [sym("store"), sym("i64"), sym("ent"), 0, sym("q0")],
                            [sym("store"), sym("i64"), sym("ent"), 8, sym("q1")],
                            [sym("store"), sym("i64"), sym("ent"), 16, sym("q2")],
                            [sym("store"), sym("i64"), sym("ent"), 24, sym("q3")],
                            [sym("store"), sym("i64"), sym("ent"), 32, sym("n")],
                            [sym("store"), sym("val"), sym("ent"), 40, sym("res")]
                        ]
                    ]
                ],
                [sym("ret"), sym("res")]
            ]
        ]
    ]

# Part 1b of the symbol interning tail bundle: rt_intern_buf_long, rt_intern_buf_ptr, and rt_intern_buf (3 routines).
# local
def xa_air_rt_w2p_sym_tail_part_01b():
    return [
        [
            sym("routine"),
            "rt_intern_buf_long",
            [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u>"), sym("n"), 16],
                [
                    sym("progn"),
                    [
                        sym("if"),
                        [sym("u>"), sym("n"), 32],
                        [sym("tailcall"), "rt_w2p_intern_xlong", sym("buf"), sym("n")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]],
                            [sym("q0"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0]],
                            [sym("q1"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 8]],
                            [sym("q2"), sym("i64"), [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -16]],
                            [sym("q3"), sym("i64"), [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8]],
                            [
                                sym("off"),
                                sym("i64"),
                                [
                                    sym("and"),
                                    [
                                        sym("shr"),
                                        [
                                            sym("*"),
                                            [
                                                sym("xor"),
                                                [sym("xor"), sym("q0"), [sym("shl"), sym("q1"), 5]],
                                                [sym("xor"), [sym("shl"), sym("q2"), 11], [sym("xor"), [sym("shl"), sym("q3"), 17], sym("n")]]
                                            ],
                                            -7046029254386353131
                                        ],
                                        51
                                    ],
                                    8128
                                ]
                            ],
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                            [
                                sym("ep"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                                    1
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73720]], 0],
                                sym("ep")
                            ],
                            [
                                sym("tailcall"),
                                "rt_w2p_sym_c3_miss",
                                sym("buf"),
                                sym("n"),
                                sym("q0"),
                                sym("q1"),
                                sym("q2"),
                                sym("q3")
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 106496], sym("off")]]]],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), [sym("load"), sym("i64"), sym("ent"), 32], sym("n")],
                                    [sym("=="), [sym("load"), sym("i64"), sym("ent"), 0], sym("q0")],
                                    [sym("=="), [sym("load"), sym("i64"), sym("ent"), 8], sym("q1")],
                                    [sym("=="), [sym("load"), sym("i64"), sym("ent"), 16], sym("q2")],
                                    [sym("=="), [sym("load"), sym("i64"), sym("ent"), 24], sym("q3")]
                                ],
                                [sym("ret"), [sym("load"), sym("val"), sym("ent"), 40]]
                            ],
                            [
                                sym("tailcall"),
                                "rt_w2p_sym_c3_miss",
                                sym("buf"),
                                sym("n"),
                                sym("q0"),
                                sym("q1"),
                                sym("q2"),
                                sym("q3")
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]],
                    [sym("q0"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0]],
                    [sym("q1"), sym("i64"), [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8]],
                    [
                        sym("off"),
                        sym("i64"),
                        [
                            sym("and"),
                            [
                                sym("shr"),
                                [
                                    sym("*"),
                                    [sym("xor"), [sym("xor"), sym("q0"), [sym("shl"), sym("q1"), 5]], sym("n")],
                                    -7046029254386353131
                                ],
                                51
                            ],
                            8160
                        ]
                    ],
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("ep"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                            1
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73720]], 0],
                        sym("ep")
                    ],
                    [sym("tailcall"), "rt_w2p_sym_c2_miss", sym("buf"), sym("n"), sym("q0"), sym("q1"), sym("off")]
                ],
                [
                    sym("let"),
                    [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 98304], sym("off")]]]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("load"), sym("i64"), sym("ent"), 16], sym("n")],
                            [sym("=="), [sym("load"), sym("i64"), sym("ent"), 0], sym("q0")],
                            [sym("=="), [sym("load"), sym("i64"), sym("ent"), 8], sym("q1")]
                        ],
                        [sym("ret"), [sym("load"), sym("val"), sym("ent"), 24]]
                    ],
                    [sym("tailcall"), "rt_w2p_sym_c2_miss", sym("buf"), sym("n"), sym("q0"), sym("q1"), sym("off")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_intern_buf_ptr",
            [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u>="), sym("n"), 8],
                [sym("tailcall"), "rt_intern_buf_long", sym("buf"), sym("n")]
            ],
            [sym("if"), [sym("=="), sym("n"), 0], [sym("tailcall"), "rt_w2p_intern_empty", sym("buf")]],
            [
                sym("let"),
                [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]], [sym("raw"), sym("i64"), 0]],
                [
                    sym("if"),
                    [sym("u<"), sym("n"), 4],
                    [
                        sym("if"),
                        [sym("=="), sym("n"), 3],
                        [
                            sym("set!"),
                            sym("raw"),
                            [
                                sym("or"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 0]],
                                [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 2]], 16]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("n"), 2],
                            [sym("set!"), sym("raw"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 0]]],
                            [sym("set!"), sym("raw"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 0]]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("n"), 4],
                        [sym("set!"), sym("raw"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0]]],
                        [
                            sym("set!"),
                            sym("raw"),
                            [
                                sym("or"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0]],
                                [
                                    sym("shl"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("ptr+"), sym("bp"), sym("n")], -4]],
                                    [sym("shl"), [sym("-"), sym("n"), 4], 3]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("key"), sym("i64"), [sym("or"), sym("raw"), [sym("shl"), sym("n"), 56]]],
                        [
                            sym("off"),
                            sym("i64"),
                            [sym("and"), [sym("shr"), [sym("*"), sym("key"), -7046029254386353131], 50], 16368]
                        ],
                        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                        [
                            sym("ep"),
                            sym("i64"),
                            [
                                sym("+"),
                                [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                                1
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73712]], 0],
                            sym("ep")
                        ],
                        [
                            sym("let"),
                            [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 81920], sym("off")]]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), sym("ent"), 0], sym("key")],
                                [sym("ret"), [sym("load"), sym("val"), sym("ent"), 8]]
                            ]
                        ]
                    ],
                    [sym("tailcall"), "rt_w2p_sym_c1_ptr_miss", sym("buf"), sym("n"), sym("key"), sym("off")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_intern_buf",
            [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_intern_buf_ptr", sym("buf"), sym("n")]
        ]
    ]

# Part 2 of the symbol interning tail bundle assembled by xa-air-rt-w2p-sym-tail-routines: rt_b_string_to_symbol .. rt_w2p_srsym_slow (5 routines).
# local
def xa_air_rt_w2p_sym_tail_part_02():
    return [
        [
            sym("routine"),
            "rt_b_string_to_symbol",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7], 2], [sym("tailcall"), "rt_w2p_s2sym_bad"]],
                [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]],
                    [
                        sym("if"),
                        [sym("u<"), sym("slen"), 8],
                        [sym("tailcall"), "rt_intern_buf_ptr", [sym("+"), sym("ws"), 14], sym("slen")]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u<="), sym("slen"), 512],
                            [
                                sym("!="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0],
                                0
                            ],
                            [sym(">"), [sym("tc-load"), sym("arena-depth")], 0]
                        ],
                        [sym("tailcall"), "rt_intern_buf_long", [sym("+"), sym("ws"), 14], sym("slen")]
                    ],
                    [sym("tailcall"), "rt_w2p_s2sym_cold", sym("s"), sym("slen")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_s2sym_bad",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_err_not_str"],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w2p_sb_sym_cap",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_sandbox_mem_err"],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w2p_s2sym_cold",
            [[sym("s"), sym("val")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("u>"), sym("slen"), 1024],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("tailcall"), "rt_w2p_sb_sym_cap"]
                ]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("h"),
                        sym("i64"),
                        [sym("call"), "rt_w2p_sym_hash", [sym("+"), [sym("val->i64"), sym("s")], 14], sym("slen")]
                    ],
                    [sym("bkt"), sym("i64"), [sym("and"), sym("h"), 16383]],
                    [
                        sym("found"),
                        sym("val"),
                        [
                            sym("call"),
                            "rt_w2p_sym_find_bucket",
                            sym("bkt"),
                            [sym("+"), [sym("val->i64"), sym("s")], 14],
                            sym("slen"),
                            sym("h"),
                            1
                        ]
                    ]
                ],
                [sym("if"), [sym("!="), [sym("val->i64"), sym("found")], 7], [sym("ret"), sym("found")]],
                [
                    sym("let*"),
                    [
                        [sym("nm"), sym("val"), [sym("call"), "rt_b_string_downcase", sym("s")]],
                        [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 32]],
                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                        [
                            sym("slot_a"),
                            sym("i64"),
                            [
                                sym("+"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0],
                                [sym("shl"), sym("bkt"), 3]
                            ]
                        ],
                        [sym("head"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0]]
                    ],
                    [sym("store"), sym("i64"), sym("pp"), 0, 8216],
                    [sym("store"), sym("val"), sym("pp"), 8, sym("nm")],
                    [sym("store"), sym("i64"), sym("pp"), 16, sym("h")],
                    [sym("store"), sym("i64"), sym("pp"), 24, sym("head")],
                    [sym("call-void"), "rt_rem_slot", [sym("+"), sym("p"), 8], [sym("val->i64"), sym("nm")]],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0, sym("p")],
                    [sym("call-void"), "rt_w2p_sym_young", sym("bkt")],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_srsym_slow",
            [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("i")]],
                    [sym("wj"), sym("i64"), [sym("val->i64"), sym("j")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("!="), [sym("and"), sym("wj"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("si"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                        [sym("sj"), sym("i64"), [sym("sar"), sym("wj"), 3]],
                        [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                        [sym("ts"), sym("i64"), [sym("and"), sym("ws"), 7]],
                        [sym("slen"), sym("i64"), 0],
                        [sym("is_slice"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ts"), 2],
                        [
                            sym("set!"),
                            sym("slen"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("ts"), 5],
                                [
                                    sym("=="),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]], 0], 248],
                                    200
                                ]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("set!"),
                                    sym("slen"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]], 24]
                                ],
                                [sym("set!"), sym("is_slice"), 1]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("si"), 0],
                            [sym(">"), sym("si"), sym("sj")],
                            [sym(">"), sym("sj"), sym("slen")]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let"),
                        [[sym("rlen"), sym("i64"), [sym("-"), sym("sj"), sym("si")]]],
                        [
                            sym("if"),
                            [sym("<="), sym("rlen"), 512],
                            [
                                sym("let"),
                                [[sym("src"), sym("i64"), 0]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("is_slice"), 0],
                                    [
                                        sym("set!"),
                                        sym("src"),
                                        [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2], 16], sym("si")]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 5]]],
                                            [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8]],
                                            [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("src"),
                                            [
                                                sym("+"),
                                                [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2], [sym("+"), 16, sym("off")]],
                                                sym("si")
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("tailcall"), "rt_intern_buf_ptr", sym("src"), sym("rlen")]
                            ],
                            [
                                sym("let"),
                                [[sym("tmp"), sym("val"), [sym("call"), "rt_str_range_to_str", sym("s"), sym("i"), sym("j")]]],
                                [sym("tailcall"), "rt_b_string_to_symbol", sym("tmp")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Assembles the trailing symbol cache miss, intern-buf, and string->symbol routines.
def xa_air_rt_w2p_sym_tail_routines():
    return xa_air_rt_w2p_concat([
        xa_air_rt_w2p_sym_tail_part_01(),
        xa_air_rt_w2p_sym_tail_part_01b(),
        xa_air_rt_w2p_sym_tail_part_02()
    ])

# Returns the symbol interning fast paths: rt_intern_buf_ptr, rt_w2p_intern_str_short, rt_intern_buf_long,
# rt_w2p_intern_xlong with its 17..32B core and case-folding twins, rt_w2p_intern_empty, rt_intern_buf,
# string->symbol, and the fused (sym (slice ...)) entry rt_str_range_to_sym with its slow path.
def xa_air_rt_w2p_sym_routines():
    return cons(
        xa_air_rt_w2p_sym_hash_routine(),
        xa_air_rt_w2p_append([
            [
                sym("routine"),
                "rt_w2p_intern_ci",
                [[sym("buf"), sym("i64")], [sym("n"), sym("i64")], [sym("h"), sym("i64")]],
                sym("->"),
                [sym("val")],
                [
                    sym("let"),
                    [
                        [
                            sym("found"),
                            sym("val"),
                            [
                                sym("call"),
                                "rt_w2p_sym_find_bucket",
                                [sym("and"), sym("h"), 16383],
                                sym("buf"),
                                sym("n"),
                                sym("h"),
                                1
                            ]
                        ]
                    ],
                    [sym("if"), [sym("!="), [sym("val->i64"), sym("found")], 7], [sym("ret"), sym("found")]],
                    [
                        sym("tailcall"),
                        "rt_intern_buf_miss",
                        sym("buf"),
                        sym("n"),
                        [sym("and"), sym("h"), 16383],
                        sym("h")
                    ]
                ]
            ],
            xa_air_rt_w2p_intern_xlong_fold_routine()
        ], cons(
            [
                sym("routine"),
                "rt_w2p_intern_empty",
                [[sym("buf"), sym("i64")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]], [sym("lw"), sym("i64"), 0]],
                    xa_air_rt_w2p_sym_lookup_short(None, None, sym("lw"), [sym("+"), sym("seed"), 2135587861], [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6], 0], xa_air_rt_w2p_cls_miss(True, 0, None, None))
                ]
            ],
            xa_air_rt_w2p_append(xa_air_rt_w2p_raw_miss_routines(), cons(
                xa_air_rt_w2p_intern_xlong_core_routine(),
                cons(
                    xa_air_rt_w2p_intern_xlong_routine(),
                    cons(
                        xa_air_rt_w2p_intern_long_routine(True),
                        cons(
                            xa_air_rt_w2p_intern_long_routine(None),
                            cons(
                                xa_air_rt_w2p_intern_str_short_routine(),
                                cons(
                                    xa_air_rt_w2p_intern_ptr_routine(True),
                                    cons(
                                        xa_air_rt_w2p_intern_ptr_routine(None),
                                        cons(xa_air_rt_w2p_srsym_routine(), xa_air_rt_w2p_sym_tail_routines())
                                    )
                                )
                            )
                        )
                    )
                )
            ))
        ))
    )

# Part 1 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_mon_alloc .. rt_w2p_actor_send_if_alive (7 routines).
# local
def xa_air_rt_w2p_actor_part_01():
    return [
        [
            sym("routine"),
            "rt_w2p_mon_alloc",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "rt_mon_fl_lock"]],
                    [sym("fl"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_mon_freelist"]]]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("fl"), 0]]],
                    [
                        sym("if"),
                        [sym("!="), sym("n"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("fl"), 0, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("n")], 8]],
                            [sym("call-void"), "rt_spin_unlock", sym("lk")],
                            [sym("ret"), sym("n")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("ret"), [sym("call"), "rt_perm_alloc", 16]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_mon_free",
            [[sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("n"), 0], [sym("ret")]],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "rt_mon_fl_lock"]],
                    [sym("fl"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_mon_freelist"]]]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 8, [sym("load"), sym("i64"), sym("fl"), 0]],
                [sym("store"), sym("i64"), sym("fl"), 0, sym("n")],
                [sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_actor_ensure_self",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("cur_act"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 264]], 0]
                    ]
                ],
                [sym("if"), [sym("!="), sym("cur_act"), 0], [sym("ret"), sym("cur_act")]],
                [
                    sym("let"),
                    [
                        [sym("tk"), sym("i64"), [sym("tc-load"), sym("thread-kind")]],
                        [
                            sym("nid"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                        ],
                        [sym("lid"), sym("i64"), 0]
                    ],
                    [sym("set!"), sym("lid"), [sym("and"), sym("tk"), 4294967295]],
                    [
                        sym("if"),
                        [sym("=="), sym("lid"), 0],
                        [
                            sym("progn"),
                            [
                                sym("set!"),
                                sym("lid"),
                                [
                                    sym("if"),
                                    [sym("!="), [sym("tc-load"), sym("non-main")], 0],
                                    [sym("call"), "rt_w2p_alloc_local_id"],
                                    1
                                ]
                            ],
                            [sym("tc-store"), sym("thread-kind"), [sym("or"), [sym("shl"), sym("nid"), 32], sym("lid")]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("act"), sym("i64"), [sym("call"), "rt_perm_alloc", 120]]],
                        [
                            sym("if"),
                            [sym("=="), sym("act"), 0],
                            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0]]
                        ],
                        [sym("memset"), [sym("i64->ptr"), sym("act")], [sym("trunc"), sym("i8"), 0], 120],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 0, sym("lid")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 40, 1],
                        [
                            sym("let*"),
                            [
                                [sym("alk"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
                                [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 1023]],
                                [
                                    sym("slot"),
                                    sym("ptr"),
                                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_actor_buckets"], [sym("shl"), sym("bkt"), 3]]]
                                ]
                            ],
                            [sym("call-void"), "rt_spin_lock", sym("alk")],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("act")],
                                8,
                                [sym("load"), sym("i64"), sym("slot"), 0]
                            ],
                            [sym("store-rel"), sym("i64"), sym("slot"), 0, sym("act")],
                            [sym("call-void"), "rt_spin_unlock", sym("alk")]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 264]], 0, sym("act")],
                        [sym("ret"), sym("act")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_actor_lookup",
            [[sym("local_id"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("lid"), sym("i64"), [sym("and"), sym("local_id"), 4294967295]], [sym("cur"), sym("i64"), 0]],
                [
                    sym("impl"),
                    [
                        sym("x86-64"),
                        [
                            sym("set!"),
                            sym("cur"),
                            [
                                sym("loadx"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("sym-addr"), "rt_actor_buckets"]],
                                [sym("and"), sym("lid"), 1023],
                                8,
                                0
                            ]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("set!"),
                            sym("cur"),
                            [
                                sym("load-acq"),
                                sym("i64"),
                                [
                                    sym("i64->ptr"),
                                    [sym("+"), [sym("sym-addr"), "rt_actor_buckets"], [sym("shl"), [sym("and"), sym("lid"), 1023], 3]]
                                ],
                                0
                            ]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], sym("lid")],
                        [sym("ret"), sym("cur")]
                    ],
                    [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_actor_unlink",
            [[sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("lid"),
                        sym("i64"),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0], 4294967295]
                    ],
                    [sym("alk"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
                    [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 1023]],
                    [
                        sym("slot"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_actor_buckets"], [sym("shl"), sym("bkt"), 3]]]
                    ]
                ],
                [sym("call-void"), "rt_spin_lock", sym("alk")],
                [
                    sym("let"),
                    [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("slot"), 0]], [sym("prev"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("!="), sym("cur"), 0],
                        [
                            sym("let"),
                            [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]],
                            [
                                sym("if"),
                                [sym("=="), sym("cur"), sym("act")],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("prev"), 0],
                                        [sym("store-rel"), sym("i64"), sym("slot"), 0, sym("nxt")],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("prev")], 8, sym("nxt")]
                                    ],
                                    [sym("break")]
                                ]
                            ],
                            [sym("set!"), sym("prev"), sym("cur")],
                            [sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("alk")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_actor_push_msg",
            [[sym("act"), sym("i64")], [sym("msg"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]],
                    [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg")]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("hd"), sym("i64"), [sym("load-acq"), sym("i64"), sym("ap"), 16]]],
                        [
                            sym("if"),
                            [sym("=="), sym("hd"), 1],
                            [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("msg")], [sym("ret")]]
                        ],
                        [sym("store"), sym("i64"), sym("mp"), 0, sym("hd")],
                        [
                            sym("let-mv"),
                            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), sym("ap"), 16, sym("hd"), sym("msg")],
                            [sym("if"), sym("ok"), [sym("break")]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("xadd"), sym("i64"), sym("ap"), 32, 2], 1], 0],
                    [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 32], 129, 1, 0, 0, 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_actor_send_if_alive",
            [[sym("act"), sym("i64")], [sym("msg"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]],
                    [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg")]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("hd"), sym("i64"), [sym("load-acq"), sym("i64"), sym("ap"), 16]]],
                        [sym("if"), [sym("=="), sym("hd"), 1], [sym("ret"), 0]],
                        [sym("store"), sym("i64"), sym("mp"), 0, sym("hd")],
                        [
                            sym("let-mv"),
                            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), sym("ap"), 16, sym("hd"), sym("msg")],
                            [sym("if"), sym("ok"), [sym("break")]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("xadd"), sym("i64"), sym("ap"), 32, 2], 1], 0],
                    [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 32], 129, 1, 0, 0, 0]
                ],
                [sym("ret"), 1]
            ]
        ]
    ]

# Part 2 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_actor_drain_lifo .. rt_w2p_cap_copy_one (2 routines).
# local
def xa_air_rt_w2p_actor_part_02():
    return [
        [
            sym("routine"),
            "rt_w2p_actor_drain_lifo",
            [[sym("act"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]],
                    [sym("cur"), sym("i64"), [sym("xchg"), sym("i64"), sym("ap"), 16, 0]]
                ],
                [sym("if"), [sym("=="), sym("cur"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [[sym("rev"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("!="), sym("cur"), 0],
                        [
                            sym("let"),
                            [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("rev")],
                            [sym("set!"), sym("rev"), sym("cur")],
                            [sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ],
                    [sym("store"), sym("i64"), sym("ap"), 24, sym("rev")],
                    [sym("ret"), sym("rev")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_cap_copy_one",
            [
                [sym("vw"), sym("i64")],
                [sym("ns"), sym("i64")],
                [sym("hp"), sym("i64")],
                [sym("os"), sym("i64")],
                [sym("ob"), sym("i64")],
                [sym("n_used"), sym("i64")],
                [sym("memo_base"), sym("i64")],
                [sym("bump_slot"), sym("i64")],
                [sym("dst_tc"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tg"), sym("i64"), [sym("and"), sym("vw"), 7]]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("tg"), 0], [sym("=="), sym("vw"), 7]],
                    [sym("ret"), sym("vw")]
                ],
                [
                    sym("let"),
                    [[sym("obj"), sym("i64"), [sym("-"), sym("vw"), sym("tg")]], [sym("midx"), sym("i64"), -1]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("ns"), 0],
                            [sym("u>="), sym("obj"), sym("ns")],
                            [sym("u<"), sym("obj"), sym("hp")]
                        ],
                        [sym("set!"), sym("midx"), [sym("shr"), [sym("-"), sym("obj"), sym("ns")], 3]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("os"), 0],
                                [sym("u>="), sym("obj"), sym("os")],
                                [sym("u<"), sym("obj"), sym("ob")]
                            ],
                            [
                                sym("set!"),
                                sym("midx"),
                                [sym("+"), [sym("shr"), sym("n_used"), 3], [sym("shr"), [sym("-"), sym("obj"), sym("os")], 3]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("midx"), 0],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("tg"), 5],
                                    [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0], 248], 40]
                                ],
                                [sym("ret"), -1]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("tg"), 2], [sym("=="), sym("tg"), 5]],
                                [
                                    sym("let"),
                                    [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]]],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("!="), [sym("and"), sym("hdr"), 4], 0],
                                            [sym("=="), [sym("and"), sym("hdr"), 248], 144]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("call"), "rt_w2p_sbin_register_tc", sym("dst_tc"), [sym("-"), sym("obj"), 16]], 0],
                                            [sym("ret"), -3]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("tg"), 5],
                                    [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0], 248], 176]
                                ],
                                [
                                    sym("let"),
                                    [[sym("pend"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16]]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("pend"), 0], [sym("!="), sym("pend"), 1], [sym("!="), sym("pend"), 2]],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 64]], 0, 1]
                                    ]
                                ]
                            ],
                            [sym("ret"), sym("vw")]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("mp"),
                                sym("ptr"),
                                [sym("i64->ptr"), [sym("+"), sym("memo_base"), [sym("shl"), sym("midx"), 3]]]
                            ],
                            [sym("cached"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 0]]
                        ],
                        [sym("if"), [sym("!="), sym("cached"), 0], [sym("ret"), sym("cached")]],
                        [
                            sym("let*"),
                            [
                                [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]],
                                [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]],
                                [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]]
                            ],
                            [sym("if"), [sym("and"), [sym("=="), sym("tg"), 5], [sym("=="), sym("sub"), 40]], [sym("ret"), -1]],
                            [
                                sym("if"),
                                [sym("and"), [sym("=="), sym("tg"), 5], [sym("=="), sym("sub"), 176]],
                                [
                                    sym("let"),
                                    [[sym("pend"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16]]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("pend"), 0], [sym("!="), sym("pend"), 1], [sym("!="), sym("pend"), 2]],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 64]], 0, 1]
                                    ]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("bump_slot")]],
                                    [sym("dst"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0]],
                                    [sym("nv"), sym("i64"), [sym("or"), sym("dst"), sym("tg")]]
                                ],
                                [sym("store"), sym("i64"), sym("bp"), 0, [sym("+"), sym("dst"), sym("totb")]],
                                [sym("store"), sym("i64"), sym("mp"), 0, sym("nv")],
                                [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("obj")], sym("totb")],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("tg"), 5], [sym("=="), sym("sub"), 176]],
                                    [
                                        sym("let"),
                                        [[sym("pend2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("dst")], 16]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("pend2"), 0],
                                                [sym("!="), sym("pend2"), 1],
                                                [sym("!="), sym("pend2"), 2]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("call"), "rt_w1s_fut_weak_reg_tc", sym("dst_tc"), sym("dst"), sym("pend2"), 0], 0],
                                                [sym("ret"), -3],
                                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend2"), 56]], 0, 1]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("ret"), sym("nv")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 3 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_copy_capture .. rt_b_self (4 routines).
# local
def xa_air_rt_w2p_actor_part_03():
    return [
        [
            sym("routine"),
            "rt_w2p_copy_capture",
            [[sym("clo"), sym("val")], [sym("dst_tc"), sym("i64")]],
            sym("->"),
            [sym("val"), sym("i64"), sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("cw"), sym("i64"), [sym("val->i64"), sym("clo")]],
                    [sym("cobj"), sym("i64"), [sym("-"), sym("cw"), 4]],
                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                    [sym("hp"), sym("i64"), [sym("hp-get")]],
                    [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                    [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
                    [
                        sym("in_n"),
                        sym("b1"),
                        [
                            sym("and"),
                            [sym("!="), sym("ns"), 0],
                            [sym("u>="), sym("cobj"), sym("ns")],
                            [sym("u<"), sym("cobj"), sym("hp")]
                        ]
                    ],
                    [
                        sym("in_o"),
                        sym("b1"),
                        [
                            sym("and"),
                            [sym("!="), sym("os"), 0],
                            [sym("u>="), sym("cobj"), sym("os")],
                            [sym("u<"), sym("cobj"), sym("ob")]
                        ]
                    ]
                ],
                [sym("if"), [sym("not"), [sym("or"), sym("in_n"), sym("in_o")]], [sym("ret"), sym("clo"), 0, 0, 0]],
                [
                    sym("let*"),
                    [
                        [
                            sym("n_used"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("ns"), 0], [sym("u>"), sym("hp"), sym("ns")]],
                                [sym("and"), [sym("+"), [sym("-"), sym("hp"), sym("ns")], 7], -8],
                                0
                            ]
                        ],
                        [
                            sym("o_used"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("ob"), sym("os")]],
                                [sym("and"), [sym("+"), [sym("-"), sym("ob"), sym("os")], 7], -8],
                                0
                            ]
                        ],
                        [sym("pgz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]],
                        [
                            sym("cap_sz0"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), [sym("arch-id")], 1],
                                [sym("and"), [sym("+"), [sym("+"), sym("n_used"), sym("o_used")], 16383], -16384],
                                [sym("and"), [sym("+"), [sym("+"), sym("n_used"), sym("o_used")], 4095], -4096]
                            ]
                        ],
                        [
                            sym("cap_sz"),
                            sym("i64"),
                            [sym("if"), [sym("u<"), sym("cap_sz0"), sym("pgz")], sym("pgz"), sym("cap_sz0")]
                        ],
                        [sym("tot_map"), sym("i64"), [sym("shl"), sym("cap_sz"), 1]],
                        [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("tot_map"), 3, 34, -1, 0]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                        [sym("ret"), [None], -3, 0, 0]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("memo_base"), sym("i64"), [sym("+"), sym("m"), sym("cap_sz")]],
                            [sym("bump_slot"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0, sym("m")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ncw"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w2p_cap_copy_one",
                                        sym("cw"),
                                        sym("ns"),
                                        sym("hp"),
                                        sym("os"),
                                        sym("ob"),
                                        sym("n_used"),
                                        sym("memo_base"),
                                        sym("bump_slot"),
                                        sym("dst_tc")
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("ncw"), -1], [sym("=="), sym("ncw"), -3]],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("munmap"), sym("m"), sym("tot_map")],
                                    [sym("ret"), [None], sym("ncw"), 0, 0]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("scan"), sym("i64"), sym("m")]],
                                [
                                    sym("while"),
                                    [sym("u<"), sym("scan"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0]],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 0]],
                                            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]],
                                            [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]],
                                            [sym("sbeg"), sym("i64"), 0],
                                            [sym("send"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("sub"), 8],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 8]],
                                                [sym("set!"), sym("send"), [sym("+"), sym("scan"), 24]]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("or"),
                                                    [sym("=="), sym("sub"), 24],
                                                    [sym("=="), sym("sub"), 64],
                                                    [sym("=="), sym("sub"), 120],
                                                    [sym("=="), sym("sub"), 152],
                                                    [sym("=="), sym("sub"), 176],
                                                    [sym("=="), sym("sub"), 200]
                                                ],
                                                [
                                                    sym("progn"),
                                                    [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 8]],
                                                    [sym("set!"), sym("send"), [sym("+"), sym("scan"), 16]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("sub"), 168],
                                                    [
                                                        sym("progn"),
                                                        [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 16]],
                                                        [sym("set!"), sym("send"), [sym("+"), sym("scan"), 24]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("sub"), 32],
                                                        [
                                                            sym("progn"),
                                                            [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 32]],
                                                            [sym("set!"), sym("send"), [sym("+"), sym("scan"), sym("totb")]]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("or"), [sym("=="), sym("sub"), 104], [sym("=="), sym("sub"), 232]],
                                                            [
                                                                sym("progn"),
                                                                [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 16]],
                                                                [sym("set!"), sym("send"), [sym("+"), sym("scan"), sym("totb")]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("p"), sym("i64"), sym("sbeg")]],
                                            [
                                                sym("while"),
                                                [sym("u<"), sym("p"), sym("send")],
                                                [
                                                    sym("let*"),
                                                    [
                                                        [sym("ov"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]],
                                                        [
                                                            sym("nv"),
                                                            sym("i64"),
                                                            [
                                                                sym("call"),
                                                                "rt_w2p_cap_copy_one",
                                                                sym("ov"),
                                                                sym("ns"),
                                                                sym("hp"),
                                                                sym("os"),
                                                                sym("ob"),
                                                                sym("n_used"),
                                                                sym("memo_base"),
                                                                sym("bump_slot"),
                                                                sym("dst_tc")
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("or"), [sym("=="), sym("nv"), -1], [sym("=="), sym("nv"), -3]],
                                                        [
                                                            sym("progn"),
                                                            [sym("sys-void"), sym("munmap"), sym("m"), sym("tot_map")],
                                                            [sym("ret"), [None], sym("nv"), 0, 0]
                                                        ]
                                                    ],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, sym("nv")]
                                                ],
                                                [sym("set!"), sym("p"), [sym("+"), sym("p"), 8]]
                                            ]
                                        ],
                                        [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]]
                                    ]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("final_bump"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0]],
                                    [
                                        sym("keep_end"),
                                        sym("i64"),
                                        [
                                            sym("+"),
                                            sym("m"),
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("arch-id")], 1],
                                                [sym("and"), [sym("+"), [sym("-"), sym("final_bump"), sym("m")], 16383], -16384],
                                                [sym("and"), [sym("+"), [sym("-"), sym("final_bump"), sym("m")], 4095], -4096]
                                            ]
                                        ]
                                    ],
                                    [sym("unmap_beg"), sym("i64"), sym("keep_end")],
                                    [sym("unmap_sz"), sym("i64"), [sym("-"), [sym("+"), sym("m"), sym("tot_map")], sym("unmap_beg")]]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("unmap_sz"), 0],
                                    [sym("sys-void"), sym("munmap"), sym("unmap_beg"), sym("unmap_sz")]
                                ],
                                [sym("ret"), [sym("i64->val"), sym("ncw")], sym("m"), sym("final_bump"), sym("keep_end")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_make_pid",
            [[sym("node"), sym("val")], [sym("local"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 8],
            [
                sym("let"),
                [
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("node")]],
                    [sym("wl"), sym("i64"), [sym("val->i64"), sym("local")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wn"), 7], 0], [sym("!="), [sym("and"), sym("wl"), 7], 0]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_pid_rng"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("ni"), sym("i64"), [sym("sar"), sym("wn"), 3]],
                        [sym("li"), sym("i64"), [sym("sar"), sym("wl"), 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("ni"), 0],
                            [sym("u>"), sym("ni"), 4294967295],
                            [sym("<"), sym("li"), 0],
                            [sym("u>"), sym("li"), 4294967295]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_pid_rng"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("raw"),
                                sym("i64"),
                                [sym("or"), [sym("shl"), sym("ni"), 32], [sym("and"), sym("li"), 4294967295]]
                            ],
                            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, 4168],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8, sym("raw")],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_pidp",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 5], [sym("ret"), [None]]],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                        72
                    ],
                    [sym("ret"), [sym("true")]]
                ],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_self",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 32],
            [sym("call"), "rt_w2p_actor_ensure_self"],
            [
                sym("let*"),
                [
                    [
                        sym("nid"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                    ],
                    [sym("lid"), sym("i64"), [sym("and"), [sym("tc-load"), sym("thread-kind")], 4294967295]],
                    [sym("raw"), sym("i64"), [sym("or"), [sym("shl"), sym("nid"), 32], sym("lid")]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, 4168],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8, sym("raw")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ]
    ]

# Part 4 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_actor_exit_cleanup (1 routine).
# local
def xa_air_rt_w2p_actor_part_04():
    return [
        [
            sym("routine"),
            "rt_w2p_actor_exit_cleanup",
            [[sym("act"), sym("i64")], [sym("err_flag"), sym("i64")]],
            sym("->"),
            None,
            [sym("call-void"), "rt_w2p_actor_unlink", sym("act")],
            [
                sym("let"),
                [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 48]], [sym("mons"), sym("i64"), 0]],
                [sym("call-void"), "rt_spin_lock", sym("mlk")],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 40, 0],
                [sym("set!"), sym("mons"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 56]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 56, 0],
                [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                [
                    sym("let"),
                    [[sym("pend_amsg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 88]]],
                    [
                        sym("if"),
                        [sym("!="), sym("pend_amsg"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 88, 0],
                            [sym("call-void"), "rt_w2p_msg_free", sym("pend_amsg")]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("fcur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 24]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 24, 0],
                    [
                        sym("while"),
                        [sym("!="), sym("fcur"), 0],
                        [
                            sym("let"),
                            [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fcur")], 0]]],
                            [sym("call-void"), "rt_w2p_msg_free", sym("fcur")],
                            [sym("set!"), sym("fcur"), sym("nxt")]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("lcur"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 1]]],
                    [
                        sym("while"),
                        [sym("and"), [sym("!="), sym("lcur"), 0], [sym("!="), sym("lcur"), 1]],
                        [
                            sym("let"),
                            [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lcur")], 0]]],
                            [sym("call-void"), "rt_w2p_msg_free", sym("lcur")],
                            [sym("set!"), sym("lcur"), sym("nxt")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_w2p_sbin_release_all", 1],
                [
                    sym("let"),
                    [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                    [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0],
                    [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                    [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("mons"), 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("nid"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                            ],
                            [
                                sym("lid"),
                                sym("i64"),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0], 4294967295]
                            ],
                            [sym("raw_pid"), sym("i64"), [sym("or"), [sym("shl"), sym("nid"), 32], sym("lid")]],
                            [sym("mc"), sym("i64"), sym("mons")]
                        ],
                        [
                            sym("while"),
                            [sym("!="), sym("mc"), 0],
                            [
                                sym("let"),
                                [
                                    [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mc")], 0]],
                                    [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mc")], 8]]
                                ],
                                [sym("call-void"), "rt_w2p_mon_free", sym("mc")],
                                [
                                    sym("let"),
                                    [[sym("wact"), sym("i64"), [sym("call"), "rt_w2p_actor_lookup", sym("wid")]]],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("wact"), 0],
                                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("wact")], 40], 0]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("enc"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", 0]]],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("enc"), 0],
                                                [
                                                    sym("let"),
                                                    [
                                                        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("enc"), 24]]],
                                                        [sym("plen"), sym("i64"), 33]
                                                    ],
                                                    [sym("store"), sym("i8"), sym("p"), 0, [sym("trunc"), sym("i8"), 5]],
                                                    [sym("store"), sym("i8"), sym("p"), 1, [sym("trunc"), sym("i8"), 4]],
                                                    [sym("store"), sym("i32"), sym("p"), 2, [sym("trunc"), sym("i32"), 4]],
                                                    [sym("store"), sym("i8"), sym("p"), 6, [sym("trunc"), sym("i8"), 100]],
                                                    [sym("store"), sym("i8"), sym("p"), 7, [sym("trunc"), sym("i8"), 111]],
                                                    [sym("store"), sym("i8"), sym("p"), 8, [sym("trunc"), sym("i8"), 119]],
                                                    [sym("store"), sym("i8"), sym("p"), 9, [sym("trunc"), sym("i8"), 110]],
                                                    [sym("store"), sym("i8"), sym("p"), 10, [sym("trunc"), sym("i8"), 5]],
                                                    [sym("store"), sym("i8"), sym("p"), 11, [sym("trunc"), sym("i8"), 8]],
                                                    [sym("store"), sym("i64"), sym("p"), 12, sym("raw_pid")],
                                                    [sym("store"), sym("i8"), sym("p"), 20, [sym("trunc"), sym("i8"), 5]],
                                                    [sym("store"), sym("i8"), sym("p"), 21, [sym("trunc"), sym("i8"), 4]],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("err_flag"), 0],
                                                        [
                                                            sym("progn"),
                                                            [sym("store"), sym("i32"), sym("p"), 22, [sym("trunc"), sym("i32"), 6]],
                                                            [sym("store"), sym("i8"), sym("p"), 26, [sym("trunc"), sym("i8"), 110]],
                                                            [sym("store"), sym("i8"), sym("p"), 27, [sym("trunc"), sym("i8"), 111]],
                                                            [sym("store"), sym("i8"), sym("p"), 28, [sym("trunc"), sym("i8"), 114]],
                                                            [sym("store"), sym("i8"), sym("p"), 29, [sym("trunc"), sym("i8"), 109]],
                                                            [sym("store"), sym("i8"), sym("p"), 30, [sym("trunc"), sym("i8"), 97]],
                                                            [sym("store"), sym("i8"), sym("p"), 31, [sym("trunc"), sym("i8"), 108]],
                                                            [sym("store"), sym("i8"), sym("p"), 32, [sym("trunc"), sym("i8"), 0]],
                                                            [sym("set!"), sym("plen"), 33]
                                                        ],
                                                        [
                                                            sym("progn"),
                                                            [sym("store"), sym("i32"), sym("p"), 22, [sym("trunc"), sym("i32"), 5]],
                                                            [sym("store"), sym("i8"), sym("p"), 26, [sym("trunc"), sym("i8"), 101]],
                                                            [sym("store"), sym("i8"), sym("p"), 27, [sym("trunc"), sym("i8"), 114]],
                                                            [sym("store"), sym("i8"), sym("p"), 28, [sym("trunc"), sym("i8"), 114]],
                                                            [sym("store"), sym("i8"), sym("p"), 29, [sym("trunc"), sym("i8"), 111]],
                                                            [sym("store"), sym("i8"), sym("p"), 30, [sym("trunc"), sym("i8"), 114]],
                                                            [sym("store"), sym("i8"), sym("p"), 31, [sym("trunc"), sym("i8"), 0]],
                                                            [sym("set!"), sym("plen"), 32]
                                                        ]
                                                    ],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("enc")], 16, sym("plen")],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), [sym("call"), "rt_w2p_actor_send_if_alive", sym("wact"), sym("enc")], 0],
                                                        [sym("call-void"), "rt_w2p_msg_free", sym("enc")]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("mc"), sym("nxt")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 5 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_actor_child_entry (1 routine).
# local
def xa_air_rt_w2p_actor_part_05():
    return [
        [
            sym("routine"),
            "rt_w2p_actor_child_entry",
            [[sym("act"), sym("i64")]],
            sym("->"),
            None,
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 264]], 0, sym("act")],
                [
                    sym("impl"),
                    [sym("static"), [sym("progn")]],
                    [sym("linux"), [sym("call-void"), "rt_lib_thr_key_set", sym("tc")]]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("wclo"),
                            sym("val"),
                            [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_apply_list_entry"], 0, 0, [None]]
                        ],
                        [sym("res"), sym("val"), [sym("call-rt"), "rt_b_xa_try", sym("wclo")]]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 63392]],
                        0,
                        0
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 96, 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("tag"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res")], 5]], 16]
                            ],
                            [
                                sym("is_err"),
                                sym("i64"),
                                [sym("if"), [sym("!="), [sym("call"), "rt_w2p_is_ok_sym", sym("tag")], 0], 0, 1]
                            ],
                            [sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69632]], 0], 0],
                            [
                                sym("let"),
                                [
                                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                                    [sym("nsz"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
                                    [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                                    [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
                                    [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
                                    [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]],
                                    [sym("rb"), sym("i64"), [sym("tc-load"), sym("remset-buf")]],
                                    [sym("rc"), sym("i64"), [sym("tc-load"), sym("remset-cap")]]
                                ],
                                [sym("hp-set"), 0],
                                [sym("hl-set"), 0],
                                [sym("tc-store"), sym("nursery-start"), 0],
                                [sym("tc-store"), sym("nursery-end"), 0],
                                [sym("tc-store"), sym("nursery-size"), 0],
                                [sym("tc-store"), sym("old-start"), 0],
                                [sym("tc-store"), sym("old-end"), 0],
                                [sym("tc-store"), sym("old-bump"), 0],
                                [sym("tc-store"), sym("old-alt-start"), 0],
                                [sym("tc-store"), sym("old-alt-end"), 0],
                                [sym("tc-store"), sym("remset-buf"), 0],
                                [sym("tc-store"), sym("remset-count"), 0],
                                [sym("tc-store"), sym("remset-cap"), 0],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("ns"), 0], [sym(">"), sym("nsz"), 0]],
                                    [sym("sys-void"), sym("munmap"), sym("ns"), sym("nsz")]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("oe"), sym("os")]],
                                    [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("alt_s"), 0],
                                        [sym("!="), sym("alt_s"), sym("os")],
                                        [sym("!="), sym("alt_s"), sym("ns")],
                                        [sym("u>"), sym("alt_e"), sym("alt_s")]
                                    ],
                                    [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("rb"), 0], [sym(">"), sym("rc"), 0]],
                                    [sym("sys-void"), sym("munmap"), sym("rb"), [sym("shl"), sym("rc"), 3]]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_w2p_actor_exit_cleanup", sym("act"), sym("is_err")]
                    ]
                ]
            ],
            [
                sym("impl"),
                [sym("static"), [sym("progn")]],
                [
                    sym("linux"),
                    [sym("call-void"), "rt_ffi_cleanup_unwind", 0],
                    [sym("call-void"), "rt_lib_thr_key_clear", [sym("tc-load"), sym("base")]]
                ],
                [sym("apple"), [sym("call-void"), "rt_ffi_cleanup_unwind", 0]],
                [sym("android"), [sym("call-void"), "rt_ffi_cleanup_unwind", 0]]
            ],
            [
                sym("let"),
                [
                    [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 64]],
                    [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 72]],
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [sym("tid"), sym("i64"), [sym("call"), "rt_pal_thread_handle"]]
                ],
                [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]
            ]
        ]
    ]

# Apple impl arm of rt_b_spawn: pthread_create thread launch and actor registration.
# local
def xa_air_rt_w2p_spawn_apple_piece():
    return [
        [
            sym("apple"),
            [
                sym("let*"),
                [
                    [sym("semi"), sym("i64"), [sym("call"), "rt_w2p_semi_sz"]],
                    [sym("nsz"), sym("i64"), [sym("if"), [sym("u>"), sym("semi"), 2097152], 2097152, sym("semi")]],
                    [
                        sym("tc"),
                        sym("i64"),
                        [sym("call"), "rt_w2p_alloc_thread_tc", sym("lid"), 1, sym("nsz"), 0, 0, 0, 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tc"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let-mv"),
                    [
                        [sym("c_fn"), sym("val")],
                        [sym("cap_b"), sym("i64")],
                        [sym("cap_bump"), sym("i64")],
                        [sym("cap_e"), sym("i64")]
                    ],
                    [sym("call"), "rt_w2p_copy_capture", sym("fn"), sym("tc")],
                    [
                        sym("if"),
                        [sym("<"), sym("cap_b"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1],
                            [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0],
                            [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                            [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
                            [
                                sym("let"),
                                [
                                    [sym("ns0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16]],
                                    [sym("rb0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 120]],
                                    [sym("rc0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 136]]
                                ],
                                [sym("if"), [sym("!="), sym("ns0"), 0], [sym("sys-void"), sym("munmap"), sym("ns0"), sym("nsz")]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("rb0"), 0], [sym(">"), sym("rc0"), 0]],
                                    [sym("sys-void"), sym("munmap"), sym("rb0"), [sym("shl"), sym("rc0"), 3]]
                                ]
                            ],
                            [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                            [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                            [
                                sym("if"),
                                [sym("=="), sym("cap_b"), -3],
                                [sym("call-void"), "rt_gc_oom"],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_msg_err"]]
                            ],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("cap_b"), 0],
                        [
                            sym("let"),
                            [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]],
                            [sym("store"), sym("i64"), sym("tp"), 40, sym("cap_b")],
                            [sym("store"), sym("i64"), sym("tp"), 48, sym("cap_e")],
                            [sym("store"), sym("i64"), sym("tp"), 56, sym("cap_bump")],
                            [sym("store"), sym("i64"), sym("tp"), 64, 0],
                            [sym("store"), sym("i64"), sym("tp"), 72, 0]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]]],
                        [sym("memset"), sym("ap"), [sym("trunc"), sym("i8"), 0], 120],
                        [sym("store"), sym("i64"), sym("ap"), 0, sym("lid")],
                        [sym("store-rel"), sym("i64"), sym("ap"), 40, 1],
                        [sym("store"), sym("i64"), sym("ap"), 64, 0],
                        [sym("store"), sym("i64"), sym("ap"), 72, 0],
                        [sym("store"), sym("val"), sym("ap"), 80, sym("c_fn")],
                        [sym("store"), sym("i64"), sym("ap"), 88, sym("amsg")],
                        [sym("store"), sym("i64"), sym("ap"), 96, sym("cap_b")],
                        [sym("store"), sym("i64"), sym("ap"), 104, sym("cap_bump")],
                        [sym("store"), sym("i64"), sym("ap"), 112, sym("cap_e")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("alk"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
                            [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 1023]],
                            [
                                sym("slot"),
                                sym("ptr"),
                                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_actor_buckets"], [sym("shl"), sym("bkt"), 3]]]
                            ]
                        ],
                        [sym("call-void"), "rt_spin_lock", sym("alk")],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("act")],
                            8,
                            [sym("load"), sym("i64"), sym("slot"), 0]
                        ],
                        [sym("store-rel"), sym("i64"), sym("slot"), 0, sym("act")],
                        [sym("call-void"), "rt_spin_unlock", sym("alk")]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("tid"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_pal_thread_spawn_tc_lib",
                                    [sym("sym-addr"), "rt_w2p_actor_child_entry"],
                                    sym("act"),
                                    sym("tc"),
                                    [sym("ptr->i64"), [sym("alloca"), 8]],
                                    1
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("tid"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w2p_actor_unlink", sym("act")],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 40, 0],
                                [
                                    sym("let"),
                                    [[sym("lcur"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 1]]],
                                    [
                                        sym("while"),
                                        [sym("and"), [sym("!="), sym("lcur"), 0], [sym("!="), sym("lcur"), 1]],
                                        [
                                            sym("let"),
                                            [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lcur")], 0]]],
                                            [sym("call-void"), "rt_w2p_msg_free", sym("lcur")],
                                            [sym("set!"), sym("lcur"), sym("nxt")]
                                        ]
                                    ]
                                ],
                                [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1],
                                [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0],
                                [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                                [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
                                [
                                    sym("let"),
                                    [
                                        [sym("ns0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16]],
                                        [sym("rb0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 120]],
                                        [sym("rc0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 136]]
                                    ],
                                    [sym("if"), [sym("!="), sym("ns0"), 0], [sym("sys-void"), sym("munmap"), sym("ns0"), sym("nsz")]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("rb0"), 0], [sym(">"), sym("rc0"), 0]],
                                        [sym("sys-void"), sym("munmap"), sym("rb0"), [sym("shl"), sym("rc0"), 3]]
                                    ]
                                ],
                                [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                [
                                    sym("if"),
                                    [sym(">"), sym("cap_b"), 0],
                                    [sym("sys-void"), sym("munmap"), sym("cap_b"), [sym("-"), sym("cap_e"), sym("cap_b")]]
                                ],
                                [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("nid"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                                ],
                                [
                                    sym("raw"),
                                    sym("i64"),
                                    [sym("or"), [sym("shl"), sym("nid"), 32], [sym("and"), sym("lid"), 4294967295]]
                                ],
                                [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16]]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, 4168],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8, sym("raw")],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Portable impl arm of rt_b_spawn: Linux clone thread launch and actor registration.
# local
def xa_air_rt_w2p_spawn_portable_piece():
    return [
        [
            sym("portable"),
            [
                sym("let"),
                [[sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0, 2097152, 3, 34, -1, 0]]],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("stk"), 0], [sym("u>"), sym("stk"), -4096]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), [sym("sys"), sym("mprotect"), sym("stk"), 4096, 0], 0],
                    [
                        sym("progn"),
                        [sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                        [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("semi"), sym("i64"), [sym("call"), "rt_w2p_semi_sz"]],
                        [sym("nsz"), sym("i64"), [sym("if"), [sym("u>"), sym("semi"), 2097152], 2097152, sym("semi")]],
                        [
                            sym("tc"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_w2p_alloc_thread_tc",
                                sym("lid"),
                                1,
                                sym("nsz"),
                                [sym("+"), sym("stk"), 131072],
                                0,
                                0,
                                0
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("tc"), 0],
                        [
                            sym("progn"),
                            [sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                            [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let-mv"),
                        [
                            [sym("c_fn"), sym("val")],
                            [sym("cap_b"), sym("i64")],
                            [sym("cap_bump"), sym("i64")],
                            [sym("cap_e"), sym("i64")]
                        ],
                        [sym("call"), "rt_w2p_copy_capture", sym("fn"), sym("tc")],
                        [
                            sym("if"),
                            [sym("<"), sym("cap_b"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1],
                                [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0],
                                [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                                [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
                                [
                                    sym("let"),
                                    [
                                        [sym("ns0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16]],
                                        [sym("rb0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 120]],
                                        [sym("rc0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 136]]
                                    ],
                                    [sym("if"), [sym("!="), sym("ns0"), 0], [sym("sys-void"), sym("munmap"), sym("ns0"), sym("nsz")]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("rb0"), 0], [sym(">"), sym("rc0"), 0]],
                                        [sym("sys-void"), sym("munmap"), sym("rb0"), [sym("shl"), sym("rc0"), 3]]
                                    ]
                                ],
                                [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                [sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                                [
                                    sym("if"),
                                    [sym("=="), sym("cap_b"), -3],
                                    [sym("call-void"), "rt_gc_oom"],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_msg_err"]]
                                ],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("cap_b"), 0],
                            [
                                sym("let"),
                                [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]],
                                [sym("store"), sym("i64"), sym("tp"), 40, sym("cap_b")],
                                [sym("store"), sym("i64"), sym("tp"), 48, sym("cap_e")],
                                [sym("store"), sym("i64"), sym("tp"), 56, sym("cap_bump")],
                                [sym("store"), sym("i64"), sym("tp"), 64, 0],
                                [sym("store"), sym("i64"), sym("tp"), 72, 0]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]]],
                            [sym("memset"), sym("ap"), [sym("trunc"), sym("i8"), 0], 120],
                            [sym("store"), sym("i64"), sym("ap"), 0, sym("lid")],
                            [sym("store-rel"), sym("i64"), sym("ap"), 40, 1],
                            [sym("store"), sym("i64"), sym("ap"), 64, sym("stk")],
                            [sym("store"), sym("i64"), sym("ap"), 72, 2097152],
                            [sym("store"), sym("val"), sym("ap"), 80, sym("c_fn")],
                            [sym("store"), sym("i64"), sym("ap"), 88, sym("amsg")],
                            [sym("store"), sym("i64"), sym("ap"), 96, sym("cap_b")],
                            [sym("store"), sym("i64"), sym("ap"), 104, sym("cap_bump")],
                            [sym("store"), sym("i64"), sym("ap"), 112, sym("cap_e")]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("alk"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
                                [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 1023]],
                                [
                                    sym("slot"),
                                    sym("ptr"),
                                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_actor_buckets"], [sym("shl"), sym("bkt"), 3]]]
                                ]
                            ],
                            [sym("call-void"), "rt_spin_lock", sym("alk")],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("act")],
                                8,
                                [sym("load"), sym("i64"), sym("slot"), 0]
                            ],
                            [sym("store-rel"), sym("i64"), sym("slot"), 0, sym("act")],
                            [sym("call-void"), "rt_spin_unlock", sym("alk")]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("tid"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_pal_spawn_thread",
                                        [sym("sym-addr"), "rt_w2p_actor_child_entry"],
                                        sym("act"),
                                        sym("stk"),
                                        2097152,
                                        sym("tc"),
                                        1
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("u>"), sym("tid"), -4096],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w2p_actor_unlink", sym("act")],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 40, 0],
                                    [
                                        sym("let"),
                                        [[sym("lcur"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 1]]],
                                        [
                                            sym("while"),
                                            [sym("and"), [sym("!="), sym("lcur"), 0], [sym("!="), sym("lcur"), 1]],
                                            [
                                                sym("let"),
                                                [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lcur")], 0]]],
                                                [sym("call-void"), "rt_w2p_msg_free", sym("lcur")],
                                                [sym("set!"), sym("lcur"), sym("nxt")]
                                            ]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1],
                                    [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0],
                                    [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                                    [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
                                    [
                                        sym("let"),
                                        [
                                            [sym("ns0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16]],
                                            [sym("rb0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 120]],
                                            [sym("rc0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 136]]
                                        ],
                                        [sym("if"), [sym("!="), sym("ns0"), 0], [sym("sys-void"), sym("munmap"), sym("ns0"), sym("nsz")]],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("!="), sym("rb0"), 0], [sym(">"), sym("rc0"), 0]],
                                            [sym("sys-void"), sym("munmap"), sym("rb0"), [sym("shl"), sym("rc0"), 3]]
                                        ]
                                    ],
                                    [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                    [sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("cap_b"), 0],
                                        [sym("sys-void"), sym("munmap"), sym("cap_b"), [sym("-"), sym("cap_e"), sym("cap_b")]]
                                    ],
                                    [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("nid"),
                                        sym("i64"),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                                    ],
                                    [
                                        sym("raw"),
                                        sym("i64"),
                                        [sym("or"), [sym("shl"), sym("nid"), 32], [sym("and"), sym("lid"), 4294967295]]
                                    ],
                                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16]]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, 4168],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8, sym("raw")],
                                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Rebuilds rt_b_spawn from platform impl pieces so every helper stays under the size cap.
# local
def xa_air_rt_w2p_spawn_form():
    return xa_air_rt_w2p_concat([
        [
            sym("routine"),
            "rt_b_spawn",
            [[sym("fn"), sym("val")], [sym("args"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("if"),
                [sym("!="), [sym("call"), "rt_w2p_in_jit_call_p"], 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_jit_spawn"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("fn")], 7], 4],
                [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [None]]]
            ],
            [
                sym("let"),
                [[sym("cur"), sym("i64"), [sym("val->i64"), sym("args")]]],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), sym("cur"), 7], 1],
                    [
                        sym("set!"),
                        sym("cur"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1]], 16]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("cur"), 7],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_w2p_spawn_list"], sym("cur")],
                        [sym("ret"), [None]]
                    ]
                ]
            ],
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("fn")]],
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("args")]],
            [
                sym("impl"),
                [sym("static"), [sym("progn")]],
                [sym("linux"), [sym("call-void"), "rt_lib_stop_check"]],
                [sym("apple"), [sym("call-void"), "rt_lib_stop_check"]],
                [sym("android"), [sym("call-void"), "rt_lib_stop_check"]]
            ],
            [sym("call-void"), "rt_w2p_reap_dead_threads"],
            [sym("call-void"), "rt_w2p_enter_multicore"],
            [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_ok"]],
            [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_err"]],
            [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_down"]],
            [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_normal"]],
            [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_error"]],
            [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_noproc"]],
            [sym("call"), "rt_w2p_actor_ensure_self"]
        ],
        [
            xa_air_rt_w2p_concat([
                [sym("let"), [[sym("amsg"), sym("i64"), [sym("call"), "rt_wire_encode", sym("args"), 256]]]],
                [
                    xa_air_rt_w2p_concat([
                        [
                            sym("let"),
                            [
                                [sym("lid"), sym("i64"), [sym("call"), "rt_w2p_alloc_local_id"]],
                                [sym("act"), sym("i64"), [sym("call"), "rt_perm_alloc_try", 120]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("act"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                                    [sym("call-void"), "rt_gc_oom"],
                                    [sym("ret"), [None]]
                                ]
                            ]
                        ],
                        [xa_air_rt_w2p_concat([[sym("impl")], xa_air_rt_w2p_spawn_apple_piece(), xa_air_rt_w2p_spawn_portable_piece()])]
                    ])
                ]
            ])
        ]
    ])

# Part 6 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_sb_cap_err_val .. rt_b_send (4 routines).
# local
def xa_air_rt_w2p_actor_part_06():
    return [
        [
            sym("routine"),
            "rt_w2p_sb_cap_err_val",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_sb_cap_err"],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w2p_err_type_val",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_err_type"],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w2p_send_remote",
            [[sym("raw_pid"), sym("i64")], [sym("dst_node"), sym("i64")], [sym("msg"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("peer"), sym("i64"), [sym("call"), "rt_w2p_peer_lookup", sym("dst_node")]]],
                [
                    sym("if"),
                    [sym("=="), sym("peer"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("enc"), sym("i64"), [sym("call"), "rt_wire_encode", sym("msg"), 1]],
                        [
                            sym("plen"),
                            sym("i64"),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("enc")], 16], 4294967295]
                        ],
                        [sym("hdr"), sym("ptr"), [sym("alloca"), 16]],
                        [sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("now"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w2p_msg_free", sym("enc")],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("dl"), sym("i64"), [sym("+"), sym("now"), 999999999]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_w2p_tcp_lock_until", [sym("+"), sym("peer"), 16], sym("dl")], 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w2p_msg_free", sym("enc")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("fd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8]]],
                            [
                                sym("if"),
                                [sym("<"), sym("fd"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16]],
                                    [sym("call-void"), "rt_w2p_msg_free", sym("enc")],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [sym("store"), sym("i32"), sym("hdr"), 0, [sym("trunc"), sym("i32"), sym("plen")]],
                            [sym("store"), sym("i64"), sym("hdr"), 4, sym("raw_pid")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("ok1"),
                                        sym("i64"),
                                        [sym("call"), "rt_w2p_tcp_write_until", sym("fd"), [sym("ptr->i64"), sym("hdr")], 12, sym("dl")]
                                    ],
                                    [
                                        sym("ok2"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("ok1"), 0],
                                            [
                                                sym("call"),
                                                "rt_w2p_tcp_write_until",
                                                sym("fd"),
                                                [sym("+"), sym("enc"), 24],
                                                sym("plen"),
                                                sym("dl")
                                            ],
                                            -1
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("ok2"), 0],
                                    [
                                        sym("progn"),
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8, -1],
                                        [sym("sys-void"), sym("close"), sym("fd")],
                                        [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16]],
                                        [sym("call-void"), "rt_w2p_msg_free", sym("enc")],
                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16]],
                                [sym("call-void"), "rt_w2p_msg_free", sym("enc")],
                                [sym("ret"), sym("msg")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_send",
            [[sym("pid"), sym("val")], [sym("msg"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0]
                ],
                [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            [
                sym("let"),
                [[sym("wp"), sym("i64"), [sym("val->i64"), sym("pid")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wp"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5]], 0], 248],
                            72
                        ]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_not_pid"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("raw_pid"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5]], 8]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0],
                            0
                        ],
                        [sym("call-void"), "rt_w2p_enter_multicore"]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 264]], 0],
                            0
                        ],
                        [sym("call"), "rt_w2p_actor_ensure_self"]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32]],
                            [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295]],
                            [
                                sym("my_node"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("dst_node"), sym("my_node")], [sym("!="), sym("dst_node"), 0]],
                            [sym("tailcall"), "rt_w2p_send_remote", sym("raw_pid"), sym("dst_node"), sym("msg")]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("mw"), sym("i64"), [sym("val->i64"), sym("msg")]],
                                [sym("is_fx"), sym("b1"), [sym("=="), [sym("and"), sym("mw"), 7], 0]],
                                [sym("is_nil"), sym("b1"), [sym("=="), sym("mw"), 7]],
                                [sym("is_t"), sym("b1"), [sym("=="), sym("mw"), [sym("val->i64"), [sym("true")]]]],
                                [sym("enc"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("or"), sym("is_fx"), sym("is_nil"), sym("is_t")],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("enc"), [sym("call"), "rt_w2p_msg_alloc", 0]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("enc"), 0],
                                        [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("enc")],
                                        16,
                                        [sym("if"), sym("is_t"), [sym("or"), [sym("shl"), 1, 59], 1], [sym("shl"), 1, 59]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("enc")],
                                        24,
                                        [sym("if"), sym("is_t"), 0, sym("mw")]
                                    ]
                                ],
                                [sym("set!"), sym("enc"), [sym("call"), "rt_wire_encode", sym("msg"), 256]]
                            ],
                            [
                                sym("let"),
                                [[sym("act"), sym("i64"), [sym("call"), "rt_w2p_actor_lookup", sym("dst_local")]]],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("=="), sym("act"), 0],
                                        [sym("=="), [sym("call"), "rt_w2p_actor_send_if_alive", sym("act"), sym("enc")], 0]
                                    ],
                                    [sym("call-void"), "rt_w2p_msg_free", sym("enc")]
                                ]
                            ],
                            [sym("ret"), sym("msg")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 7 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_recv_mbox_impl .. rt_b_recv (2 routines).
# local
def xa_air_rt_w2p_actor_part_07():
    return [
        [
            sym("routine"),
            "rt_w2p_recv_mbox_impl",
            [[sym("dl_ns"), sym("i64")]],
            sym("->"),
            [sym("val"), sym("i64")],
            [
                sym("let"),
                [[sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69720]], 0], 0],
                    [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc0")]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("act"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 264]], 0]
                        ],
                        [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("act"), 0],
                        [sym("set!"), sym("act"), [sym("call"), "rt_w2p_actor_ensure_self"]]
                    ],
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let*"),
                            [
                                [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]],
                                [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ap"), 24]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("m"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("load-acq"), sym("i64"), sym("ap"), 16], 0],
                                        [
                                            sym("let"),
                                            [[sym("raw"), sym("i64"), [sym("xchg"), sym("i64"), sym("ap"), 16, 0]]],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("raw"), 0],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("raw")], 0], 0],
                                                    [sym("set!"), sym("m"), sym("raw")],
                                                    [
                                                        sym("let"),
                                                        [[sym("rev"), sym("i64"), 0], [sym("c"), sym("i64"), sym("raw")]],
                                                        [
                                                            sym("while"),
                                                            [sym("!="), sym("c"), 0],
                                                            [
                                                                sym("let"),
                                                                [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 0]]],
                                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c")], 0, sym("rev")],
                                                                [sym("set!"), sym("rev"), sym("c")],
                                                                [sym("set!"), sym("c"), sym("nx")]
                                                            ]
                                                        ],
                                                        [
                                                            sym("store"),
                                                            sym("i64"),
                                                            sym("ap"),
                                                            24,
                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rev")], 0]
                                                        ],
                                                        [sym("set!"), sym("m"), sym("rev")]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("m"), 0],
                                        [
                                            sym("progn"),
                                            [sym("if"), [sym("=="), sym("dl_ns"), 0], [sym("ret"), [None], 0]],
                                            [
                                                sym("let"),
                                                [[sym("s1"), sym("i64"), [sym("+"), [sym("xadd"), sym("i64"), sym("ap"), 32, 1], 1]]],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("load-acq"), sym("i64"), sym("ap"), 16], 0],
                                                    [sym("progn"), [sym("xadd"), sym("i64"), sym("ap"), 32, -1], [sym("continue")]]
                                                ],
                                                [
                                                    sym("impl"),
                                                    [sym("static"), [sym("progn")]],
                                                    [
                                                        sym("linux"),
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("!="),
                                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0],
                                                                0
                                                            ],
                                                            [
                                                                sym("progn"),
                                                                [sym("xadd"), sym("i64"), sym("ap"), 32, -1],
                                                                [sym("call-void"), "rt_lib_stop_check"],
                                                                [sym("ret"), [None], 0]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("apple"),
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("!="),
                                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0],
                                                                0
                                                            ],
                                                            [
                                                                sym("progn"),
                                                                [sym("xadd"), sym("i64"), sym("ap"), 32, -1],
                                                                [sym("call-void"), "rt_lib_stop_check"],
                                                                [sym("ret"), [None], 0]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("android"),
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("!="),
                                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0],
                                                                0
                                                            ],
                                                            [
                                                                sym("progn"),
                                                                [sym("xadd"), sym("i64"), sym("ap"), 32, -1],
                                                                [sym("call-void"), "rt_lib_stop_check"],
                                                                [sym("ret"), [None], 0]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym(">"), sym("dl_ns"), 0],
                                                    [
                                                        sym("let"),
                                                        [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                                                        [
                                                            sym("if"),
                                                            [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("dl_ns")]],
                                                            [sym("progn"), [sym("xadd"), sym("i64"), sym("ap"), 32, -1], [sym("ret"), [None], 0]]
                                                        ],
                                                        [
                                                            sym("let*"),
                                                            [
                                                                [sym("rem"), sym("i64"), [sym("-"), sym("dl_ns"), sym("now")]],
                                                                [sym("sec"), sym("i64"), [sym("udiv"), sym("rem"), 1000000000]],
                                                                [sym("nsec"), sym("i64"), [sym("-"), sym("rem"), [sym("*"), sym("sec"), 1000000000]]],
                                                                [sym("tsp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]
                                                            ],
                                                            [sym("store"), sym("i64"), sym("tsp"), 0, sym("sec")],
                                                            [sym("store"), sym("i64"), sym("tsp"), 8, sym("nsec")],
                                                            [
                                                                sym("sys-void"),
                                                                sym("futex"),
                                                                [sym("+"), sym("act"), 32],
                                                                128,
                                                                [sym("and"), sym("s1"), 4294967295],
                                                                sym("ts_i"),
                                                                0,
                                                                0
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("sys-void"),
                                                        sym("futex"),
                                                        [sym("+"), sym("act"), 32],
                                                        128,
                                                        [sym("and"), sym("s1"), 4294967295],
                                                        0,
                                                        0,
                                                        0
                                                    ]
                                                ],
                                                [sym("xadd"), sym("i64"), sym("ap"), 32, -1]
                                            ],
                                            [sym("continue")]
                                        ]
                                    ]
                                ],
                                [sym("store"), sym("i64"), sym("ap"), 24, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 0]]
                            ],
                            [
                                sym("let"),
                                [[sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 16]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("fl"), [sym("shl"), 1, 59]], 0],
                                    [
                                        sym("let"),
                                        [[sym("imm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 24]]],
                                        [sym("call-void"), "rt_w2p_msg_free", sym("m")],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("fl"), 1], 0],
                                            [sym("ret"), [sym("true")], 1],
                                            [sym("ret"), [sym("i64->val"), sym("imm")], 1]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("tcr"), sym("i64"), [sym("tc-load"), sym("base")]]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 0, [sym("or"), sym("m"), 1]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69656]], 0, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69664]], 0, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69672]], 0, sym("ts_i")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69680]], 0, 1],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69688]], 0, 0]
                            ],
                            [
                                sym("let-mv"),
                                [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]],
                                [sym("call"), "rt_wire_decode", sym("m")],
                                [sym("call"), "rt_w2p_pool_rec_clear"],
                                [sym("call-void"), "rt_w2p_msg_free", sym("m")],
                                [
                                    sym("let"),
                                    [[sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69720]], 0], 0],
                                        [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc1")]
                                    ]
                                ],
                                [sym("if"), [sym("!="), sym("ok"), 0], [sym("ret"), sym("mv"), 1]]
                            ]
                        ]
                    ],
                    [sym("ret"), [None], 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_recv",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0]
                ],
                [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            [
                sym("let"),
                [[sym("st"), sym("val"), [sym("tc-load"), sym("root-stash")]]],
                [
                    sym("if"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("st")], 7], 1],
                    [
                        sym("let"),
                        [
                            [
                                sym("hd"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1]], 8]
                            ],
                            [
                                sym("tl"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1]], 16]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("val->i64"), sym("hd")], 7], 1],
                            [sym("tailcall"), "rt_w2p_err_type_val"]
                        ],
                        [sym("tc-store"), sym("root-stash"), sym("tl")],
                        [
                            sym("ret"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hd")], 1]], 8]
                        ]
                    ]
                ]
            ],
            [
                sym("let-mv"),
                [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]],
                [sym("call"), "rt_w2p_recv_mbox_impl", -1],
                [sym("ret"), sym("mv")]
            ]
        ]
    ]

# Part 8 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_b_recv_timeout .. rt_b_monitor (6 routines).
# local
def xa_air_rt_w2p_actor_part_08():
    return [
        [
            sym("routine"),
            "rt_b_recv_timeout",
            [[sym("ms"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0]
                ],
                [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            [
                sym("let"),
                [[sym("wm"), sym("i64"), [sym("val->i64"), sym("ms")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wm"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("st"), sym("val"), [sym("tc-load"), sym("root-stash")]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), [sym("val->i64"), sym("st")], 7], 1],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("env"),
                                    sym("val"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1]], 8]
                                ],
                                [
                                    sym("tl"),
                                    sym("val"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1]], 16]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("val->i64"), sym("env")], 7], 1],
                                [sym("tailcall"), "rt_w2p_err_type_val"]
                            ],
                            [sym("tc-store"), sym("root-stash"), sym("tl")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("hd"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("env")], 1]], 8]
                                    ],
                                    [sym("ok_s"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_ok"]]]
                                ],
                                [sym("ret"), [sym("call"), "rt_b_cons", sym("ok_s"), sym("hd")]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [[sym("m"), sym("i64"), [sym("sar"), sym("wm"), 3]], [sym("dl"), sym("i64"), 0]],
                    [
                        sym("if"),
                        [sym(">"), sym("m"), 0],
                        [
                            sym("let"),
                            [
                                [sym("mc"), sym("i64"), [sym("if"), [sym(">"), sym("m"), 4611686018427], 4611686018427, sym("m")]],
                                [sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("now"), 0],
                                [sym("set!"), sym("dl"), [sym("+"), sym("now"), [sym("*"), sym("mc"), 1000000]]]
                            ]
                        ]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]],
                        [sym("call"), "rt_w2p_recv_mbox_impl", sym("dl")],
                        [sym("if"), [sym("=="), sym("ok"), 0], [sym("ret"), [None]]],
                        [
                            sym("let"),
                            [
                                [sym("mv_keep"), sym("val"), sym("mv")],
                                [sym("ok_s"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_ok"]]]
                            ],
                            [sym("ret"), [sym("call"), "rt_b_cons", sym("ok_s"), sym("mv_keep")]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_recv_stash_take",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0]
                ],
                [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            [
                sym("let"),
                [[sym("st"), sym("val"), [sym("tc-load"), sym("root-stash")]]],
                [sym("tc-store"), sym("root-stash"), [None]],
                [sym("ret"), [sym("if"), [sym("=="), [sym("val->i64"), sym("st")], 0], [None], sym("st")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_recv_stash_put",
            [[sym("lst"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0]
                ],
                [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            [
                sym("if"),
                [sym("!="), [sym("val->i64"), sym("lst")], 7],
                [
                    sym("progn"),
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("val->i64"), sym("lst")], 7], 1],
                        [sym("tailcall"), "rt_w2p_err_type_val"]
                    ],
                    [
                        sym("let"),
                        [[sym("ad"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
                        [
                            sym("if"),
                            [sym(">"), sym("ad"), 0],
                            [
                                sym("let"),
                                [
                                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                    [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("lst")], 1]],
                                    [
                                        sym("a0"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 63424]], 0]
                                    ],
                                    [sym("cur_hp"), sym("i64"), [sym("hp-get")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("u>="), sym("obj"), sym("a0")], [sym("u<"), sym("obj"), sym("cur_hp")]],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("top"),
                                                sym("ptr"),
                                                [
                                                    sym("i64->ptr"),
                                                    [sym("+"), [sym("+"), sym("tc"), 63424], [sym("shl"), [sym("-"), sym("ad"), 1], 5]]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("top"),
                                            16,
                                            [sym("or"), [sym("load"), sym("i64"), sym("top"), 16], 1]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("tc-store"), sym("root-stash"), sym("lst")],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_b_recv_deadline",
            [[sym("ms"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0]
                ],
                [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            [
                sym("let"),
                [[sym("wm"), sym("i64"), [sym("val->i64"), sym("ms")]]],
                [sym("if"), [sym("=="), sym("wm"), 7], [sym("ret"), [sym("i64->val"), -8]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wm"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("m"), sym("i64"), [sym("sar"), sym("wm"), 3]]],
                    [sym("if"), [sym("<="), sym("m"), 0], [sym("ret"), [sym("i64->val"), 0]]],
                    [
                        sym("let"),
                        [
                            [sym("mc"), sym("i64"), [sym("if"), [sym(">"), sym("m"), 1000000000], 1000000000, sym("m")]],
                            [sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]
                        ],
                        [sym("if"), [sym("<"), sym("now"), 0], [sym("ret"), [sym("i64->val"), 0]]],
                        [
                            sym("let*"),
                            [
                                [sym("dl"), sym("i64"), [sym("+"), sym("now"), [sym("*"), sym("mc"), 1000000]]],
                                [sym("mx"), sym("i64"), 1152921504606846975],
                                [sym("clamped"), sym("i64"), [sym("if"), [sym("u>"), sym("dl"), sym("mx")], sym("mx"), sym("dl")]]
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("clamped"), 3]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_recv_mbox_raw",
            [[sym("dl"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0]
                ],
                [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            [
                sym("let"),
                [[sym("wd"), sym("i64"), [sym("val->i64"), sym("dl")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wd"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]],
                    [sym("call"), "rt_w2p_recv_mbox_impl", [sym("sar"), sym("wd"), 3]],
                    [sym("if"), [sym("=="), sym("ok"), 0], [sym("ret"), [None]]],
                    [
                        sym("let"),
                        [
                            [sym("mv_keep"), sym("val"), sym("mv")],
                            [sym("ok_s"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_ok"]]]
                        ],
                        [sym("ret"), [sym("call"), "rt_b_cons", sym("ok_s"), sym("mv_keep")]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_monitor",
            [[sym("pid"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 32],
            [
                sym("let"),
                [[sym("wp"), sym("i64"), [sym("val->i64"), sym("pid")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wp"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5]], 0], 248],
                            72
                        ]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_not_pid"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call-void"), "rt_w2p_enter_multicore"],
                [
                    sym("let*"),
                    [
                        [sym("self_act"), sym("i64"), [sym("call"), "rt_w2p_actor_ensure_self"]],
                        [
                            sym("raw_pid"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pid")], 5]], 8]
                        ],
                        [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32]],
                        [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295]],
                        [
                            sym("my_node"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("dst_node"), sym("my_node")], [sym("=="), sym("dst_node"), 0]],
                        [
                            sym("let"),
                            [[sym("target"), sym("i64"), [sym("call"), "rt_w2p_actor_lookup", sym("dst_local")]]],
                            [
                                sym("if"),
                                [sym("!="), sym("target"), 0],
                                [
                                    sym("let"),
                                    [
                                        [sym("mn"), sym("i64"), [sym("call"), "rt_w2p_mon_alloc"]],
                                        [sym("mlk"), sym("i64"), [sym("+"), sym("target"), 48]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("mn"), 0],
                                        [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
                                    ],
                                    [sym("call-void"), "rt_spin_lock", sym("mlk")],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 40], 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("mn")],
                                                0,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 0]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("mn")],
                                                8,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("target")], 56]
                                            ],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("target")], 56, sym("mn")],
                                            [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                            [sym("ret"), [sym("true")]]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                    [sym("call-void"), "rt_w2p_mon_free", sym("mn")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("np"),
                                sym("val"),
                                [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_noproc"]]
                            ],
                            [sym("dn"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_down"]]],
                            [
                                sym("msg_val"),
                                sym("val"),
                                [
                                    sym("call"),
                                    "rt_b_cons",
                                    sym("dn"),
                                    [sym("call"), "rt_b_cons", sym("pid"), [sym("call"), "rt_b_cons", sym("np"), [None]]]
                                ]
                            ],
                            [sym("enc"), sym("i64"), [sym("call"), "rt_wire_encode", sym("msg_val"), 0]]
                        ],
                        [sym("call-void"), "rt_w2p_actor_push_msg", sym("self_act"), sym("enc")],
                        [sym("ret"), [sym("true")]]
                    ]
                ]
            ]
        ]
    ]

# Returns Wave 2 Parallel actor mailbox, spawn, send, recv, and monitor routines.
def xa_air_rt_w2p_actor_routines():
    return xa_air_rt_w2p_concat([
        xa_air_rt_w2p_actor_part_01(),
        xa_air_rt_w2p_actor_part_02(),
        xa_air_rt_w2p_actor_part_03(),
        xa_air_rt_w2p_actor_part_04(),
        xa_air_rt_w2p_actor_part_05(),
        [xa_air_rt_w2p_spawn_form()],
        xa_air_rt_w2p_actor_part_06(),
        xa_air_rt_w2p_actor_part_07(),
        xa_air_rt_w2p_actor_part_08()
    ])

# Returns the young-symbol sweep routines: interning a nursery symbol marks its bucket in a bitmap that follows the
# symbol table, so a single-core minor collection sweeps only the marked buckets instead of all 16384 chains.
def xa_air_rt_w2p_sym_sweep_routines():
    return [
        [
            sym("routine"),
            "rt_w2p_sym_young",
            [[sym("bkt"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("wa"),
                        sym("i64"),
                        [
                            sym("+"),
                            [
                                sym("+"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0],
                                131072
                            ],
                            [sym("shl"), [sym("shr"), sym("bkt"), 6], 3]
                        ]
                    ]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("wa")],
                    0,
                    [
                        sym("or"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 0],
                        [sym("shl"), 1, [sym("and"), sym("bkt"), 63]]
                    ]
                ],
                [sym("tc-store"), sym("weak-sym-dirty"), [sym("or"), [sym("tc-load"), sym("weak-sym-dirty")], 1]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_sym_young_clear",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("tc-store"), sym("weak-sym-dirty"), 0],
            [
                sym("let"),
                [
                    [
                        sym("bkts"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("bkts"), 0],
                    [
                        sym("memset"),
                        [sym("i64->ptr"), [sym("+"), sym("bkts"), 131072]],
                        [sym("trunc"), sym("i8"), 0],
                        2048
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_sym_sweep_chain",
            [
                [sym("bp"), sym("i64")],
                [sym("ns"), sym("i64")],
                [sym("nsz"), sym("i64")],
                [sym("os"), sym("i64")],
                [sym("osz"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("scur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0]],
                    [sym("pa"), sym("i64"), sym("bp")],
                    [sym("any_surv"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("scur"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("snxt"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("scur"), 24]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("u<"), [sym("-"), sym("scur"), sym("ns")], sym("nsz")],
                                [sym("u<"), [sym("-"), sym("scur"), sym("os")], sym("osz")]
                            ],
                            [
                                sym("let"),
                                [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scur")], 0]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("hdr"), 1], 0],
                                    [
                                        sym("let"),
                                        [[sym("moved"), sym("i64"), [sym("-"), sym("hdr"), 1]]],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa")], 0, sym("moved")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("moved"), 24]], 0, sym("snxt")],
                                        [sym("set!"), sym("pa"), [sym("+"), sym("moved"), 24]],
                                        [sym("set!"), sym("any_surv"), 1]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("wsp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_weak_swept"]]]],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa")], 0, sym("snxt")],
                                        [sym("store"), sym("i64"), sym("wsp"), 0, [sym("+"), [sym("load"), sym("i64"), sym("wsp"), 0], 1]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("pa"), [sym("+"), sym("scur"), 24]]
                        ],
                        [sym("set!"), sym("scur"), sym("snxt")]
                    ]
                ],
                [sym("ret"), sym("any_surv")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_sym_sweep_table",
            [
                [sym("ns"), sym("i64")],
                [sym("nsz"), sym("i64")],
                [sym("os"), sym("i64")],
                [sym("osz"), sym("i64")],
                [sym("is_maj"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("bkts"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0]
                    ],
                    [sym("bm"), sym("i64"), [sym("+"), sym("bkts"), 131072]],
                    [sym("keep"), sym("i64"), [sym("if"), [sym("=="), [sym("tc-load"), sym("old-start")], 0], 1, 0]],
                    [sym("any_surv"), sym("i64"), 0],
                    [sym("w"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("is_maj"), 0],
                    [
                        sym("progn"),
                        [sym("memset"), [sym("i64->ptr"), sym("bm")], [sym("trunc"), sym("i8"), 0], 2048],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("w"), 256],
                    [
                        sym("let*"),
                        [
                            [sym("wa"), sym("i64"), [sym("+"), sym("bm"), [sym("shl"), sym("w"), 3]]],
                            [sym("bits"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 0]],
                            [sym("left"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("bits"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("while"),
                                    [sym("!="), sym("bits"), 0],
                                    [
                                        sym("let"),
                                        [[sym("b"), sym("i64"), [sym("ctz"), sym("bits")]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [
                                                    sym("call"),
                                                    "rt_w2p_sym_sweep_chain",
                                                    [sym("+"), sym("bkts"), [sym("shl"), [sym("+"), [sym("shl"), sym("w"), 6], sym("b")], 3]],
                                                    sym("ns"),
                                                    sym("nsz"),
                                                    sym("os"),
                                                    sym("osz")
                                                ],
                                                0
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("any_surv"), 1],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("keep"), 0],
                                                    [sym("set!"), sym("left"), [sym("or"), sym("left"), [sym("shl"), 1, sym("b")]]]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("bits"), [sym("and"), sym("bits"), [sym("-"), sym("bits"), 1]]]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wa")], 0, sym("left")]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("w"), [sym("+"), sym("w"), 1]]
                ],
                [sym("ret"), sym("any_surv")]
            ]
        ]
    ]

# Public export concatenating all Wave 2 Parallel Alien-S v2 routines across the 4 shards
# in exact template order.
def xa_air_rt_w2p_routines():
    return xa_air_rt_w2p_concat([
        xa_air_rt_w2p_lock_codec_routines(),
        xa_air_rt_w2p_xfer_routines(),
        xa_air_rt_w2p_sym_routines(),
        xa_air_rt_w2p_pool_routines(),
        xa_air_rt_w2p_actor_routines(),
        xa_air_rt_w2p_tcp_routines(),
        xa_air_rt_w2p_pool_grow_routines(),
        xa_air_rt_w2p_sym_sweep_routines()
    ])

