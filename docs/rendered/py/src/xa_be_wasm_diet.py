# [Alien pure view (python) | 122 fns, 0 structs | 0 effectful]
from __future__ import annotations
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
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Compact Wasm32 no-op Linux/multicore GC hook overrides, tight MCU old-gen sizing, and 2-gen weak-symbol sweeper.
# Preserves the portable 2-generation GC so peak linear memory, large-live-heap churn, and `alien_wasm_gc_stress` match.
# local
def xa_be_wasm_diet_gc_hooks(uses_syms, rt_set, compact_p):
    h0 = [
        (
            [
                sym("routine"),
                "rt_w1s_gc_sweep_syms_2gen",
                [
                    [sym("tc"), sym("i64")],
                    [sym("ns"), sym("i64")],
                    [sym("ne"), sym("i64")],
                    [sym("os"), sym("i64")],
                    [sym("oe"), sym("i64")],
                    [sym("is_maj"), sym("i64")]
                ],
                sym("->"),
                None,
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [[sym("dirty"), sym("i64"), [sym("tc-load"), sym("weak-sym-dirty")]]],
                    [
                        sym("if"),
                        [sym("=="), sym("is_maj"), 0],
                        [sym("if"), [sym("=="), [sym("and"), sym("dirty"), 1], 0], [sym("ret")]],
                        [sym("if"), [sym("=="), [sym("and"), sym("dirty"), 3], 0], [sym("ret")]]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("bkts"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("bkts"), 0], [sym("ret")]],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("nsz"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("ns"), 0], [sym("u>"), sym("ne"), sym("ns")]],
                                        [sym("-"), sym("ne"), sym("ns")],
                                        0
                                    ]
                                ],
                                [
                                    sym("osz"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("is_maj"), 0],
                                            [sym("!="), sym("os"), 0],
                                            [sym("u>"), sym("oe"), sym("os")]
                                        ],
                                        [sym("-"), sym("oe"), sym("os")],
                                        0
                                    ]
                                ],
                                [sym("bp"), sym("i64"), sym("bkts")],
                                [sym("bend"), sym("i64"), [sym("+"), sym("bkts"), 131072]],
                                [sym("any_surv"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("u<"), sym("bp"), sym("bend")],
                                [
                                    sym("let"),
                                    [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0]]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("cur"), 0],
                                        [
                                            sym("let"),
                                            [[sym("pa"), sym("i64"), sym("bp")]],
                                            [
                                                sym("while"),
                                                [sym("!="), sym("cur"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24]]],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("or"),
                                                            [sym("u<"), [sym("-"), sym("cur"), sym("ns")], sym("nsz")],
                                                            [sym("u<"), [sym("-"), sym("cur"), sym("os")], sym("osz")]
                                                        ],
                                                        [
                                                            sym("let"),
                                                            [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                                                            [
                                                                sym("if"),
                                                                [sym("!="), [sym("and"), sym("hdr"), 1], 0],
                                                                [
                                                                    sym("let"),
                                                                    [[sym("mv"), sym("i64"), [sym("-"), sym("hdr"), 1]]],
                                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa")], 0, sym("mv")],
                                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mv")], 24, sym("nxt")],
                                                                    [sym("set!"), sym("pa"), [sym("+"), sym("mv"), 24]],
                                                                    [sym("set!"), sym("any_surv"), 1]
                                                                ],
                                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa")], 0, sym("nxt")]
                                                            ]
                                                        ],
                                                        [sym("set!"), sym("pa"), [sym("+"), sym("cur"), 24]]
                                                    ],
                                                    [sym("set!"), sym("cur"), sym("nxt")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("bp"), [sym("+"), sym("bp"), 8]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("is_maj"), 0],
                                [sym("tc-store"), sym("weak-sym-dirty"), [sym("if"), [sym("!="), sym("any_surv"), 0], 2, 0]],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("tc-load"), sym("old-start")], 0],
                                    [sym("tc-store"), sym("weak-sym-dirty"), [sym("if"), [sym("!="), sym("any_surv"), 0], 1, 0]],
                                    [
                                        sym("tc-store"),
                                        sym("weak-sym-dirty"),
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("!="), sym("any_surv"), 0], [sym("!="), [sym("and"), sym("dirty"), 2], 0]],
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
            if al_truthy(uses_syms)
            else [
                sym("routine"),
                "rt_w1s_gc_sweep_syms_2gen",
                [
                    [sym("tc"), sym("i64")],
                    [sym("ns"), sym("i64")],
                    [sym("ne"), sym("i64")],
                    [sym("os"), sym("i64")],
                    [sym("oe"), sym("i64")],
                    [sym("is_maj"), sym("i64")]
                ],
                sym("->"),
                None,
                [sym("attrs"), sym("noguard")],
                [sym("ret")]
            ]
        ),
        [
            sym("routine"),
            "rt_w1s_fut_weak_sweep",
            [
                [sym("tc"), sym("i64")],
                [sym("ns"), sym("i64")],
                [sym("ne"), sym("i64")],
                [sym("os"), sym("i64")],
                [sym("oe"), sym("i64")],
                [sym("is_maj"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_w1s_sbin_sweep",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_w1s_slab_pool_op",
            [[sym("op"), sym("i64")], [sym("a"), sym("i64")], [sym("b"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_w1s_slab_drop_tc",
            [[sym("tc"), sym("i64")], [sym("m"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_w1s_worker_slab_alloc",
            [[sym("totb"), sym("i64")], [sym("sub"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_w1s_sbin_mark",
            [[sym("m"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_w1s_sbin_mark_in",
            [[sym("tab"), sym("i64")], [sym("m"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_w1s_ring_ok",
            [[sym("ns"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_w1s_pfree_large_alloc",
            [[sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_alloc", sym("sz")]
        ],
        [
            sym("routine"),
            "rt_w1s_ring_leave",
            [[sym("os"), sym("i64")], [sym("oe"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_w1s_ring_cap",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_w1s_thp_hint",
            [[sym("base"), sym("i64")], [sym("sz"), sym("i64")], [sym("skip"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_w1s_thp_hint_heap",
            [[sym("base"), sym("i64")], [sym("sz"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_w1s_env_old_va_cap",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -1]
        ],
        [
            sym("routine"),
            "rt_w1s_max_heap_cap_tc",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_w1s_max_heap_cap",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_w1s_nursery_soft0",
            [[sym("nsz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), sym("nsz")]
        ],
        [
            sym("routine"),
            "rt_w1s_nursery_soft_end",
            [[sym("ns"), sym("i64")], [sym("ne"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), sym("ne")]
        ],
        [
            sym("routine"),
            "rt_w1s_nursery_next_end",
            [[sym("ns"), sym("i64")], [sym("ne"), sym("i64")], [sym("surv"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), sym("ne")]
        ],
        [
            sym("routine"),
            "rt_w1s_nursery_lift",
            [[sym("need"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_w1s_nursery_unsoft",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), [sym("hl-get")]]
        ],
        [
            sym("routine"),
            "rt_w1s_nursery_grow_pf",
            [[sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_w1s_nursery_unmap",
            [[sym("ns"), sym("i64")], [sym("ne"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("and"), [sym("!="), sym("ns"), 0], [sym("u>"), sym("ne"), sym("ns")]],
                [sym("sys-void"), sym("munmap"), sym("ns"), [sym("-"), sym("ne"), sym("ns")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_old_soft_oe",
            [
                [sym("tc"), sym("i64")],
                [sym("os"), sym("i64")],
                [sym("oe"), sym("i64")],
                [sym("ob"), sym("i64")],
                [sym("sz"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), sym("oe")]
        ],
        (
            [
                sym("routine"),
                "rt_w1s_old_init_sz",
                [[sym("sz"), sym("i64")], [sym("nsz"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let*"),
                    [
                        [sym("need_sz"), sym("i64"), [sym("and"), [sym("+"), sym("sz"), 4095], -4096]],
                        [sym("b0"), sym("i64"), [sym("shl"), sym("nsz"), 1]],
                        [sym("base_sz"), sym("i64"), [sym("if"), [sym("u>"), sym("b0"), 131072], sym("b0"), 131072]]
                    ],
                    [
                        sym("ret"),
                        [sym("if"), [sym("u<"), sym("base_sz"), sym("need_sz")], sym("need_sz"), sym("base_sz")]
                    ]
                ]
            ]
            if al_truthy(compact_p)
            else [
                sym("routine"),
                "rt_w1s_old_init_sz",
                [[sym("sz"), sym("i64")], [sym("nsz"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let*"),
                    [
                        [sym("need_sz"), sym("i64"), [sym("and"), [sym("+"), sym("sz"), 4095], -4096]],
                        [sym("base_sz"), sym("i64"), [sym("if"), [sym("u>"), sym("nsz"), 1048576], sym("nsz"), 1048576]]
                    ],
                    [
                        sym("ret"),
                        [sym("if"), [sym("u<"), sym("base_sz"), sym("need_sz")], sym("need_sz"), sym("base_sz")]
                    ]
                ]
            ]
        ),
        (
            [
                sym("routine"),
                "rt_w1s_req_room",
                [[sym("req"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), sym("req")]
            ]
            if al_truthy(compact_p)
            else [
                sym("routine"),
                "rt_w1s_req_room",
                [[sym("req"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), [sym("shl"), sym("req"), 2]]
            ]
        ),
        [
            sym("routine"),
            "rt_w1s_old_keep",
            [
                [sym("new_sz"), sym("i64")],
                [sym("live_o"), sym("i64")],
                [sym("req"), sym("i64")],
                [sym("young"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("nsz"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
                    [
                        sym("yz"),
                        sym("i64"),
                        [sym("if"), [sym("u>"), sym("young"), sym("nsz")], sym("young"), sym("nsz")]
                    ],
                    [
                        sym("k0"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("+"), [sym("shl"), sym("live_o"), 1], [sym("call"), "rt_w1s_req_room", sym("req")]],
                            4096
                        ]
                    ],
                    [sym("semi"), sym("i64"), [sym("tc-load"), sym("semi-size")]],
                    [
                        sym("k1"),
                        sym("i64"),
                        [sym("+"), [sym("if"), [sym("u>"), sym("semi"), sym("k0")], sym("semi"), sym("k0")], sym("yz")]
                    ],
                    [sym("keep0"), sym("i64"), [sym("and"), [sym("+"), sym("k1"), 4095], -4096]],
                    [
                        sym("min_k"),
                        sym("i64"),
                        [sym("and"), [sym("+"), [sym("+"), sym("live_o"), sym("req")], 4095], -4096]
                    ],
                    [
                        sym("keep"),
                        sym("i64"),
                        [sym("if"), [sym("u<"), sym("keep0"), sym("min_k")], sym("min_k"), sym("keep0")]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym("u<"), sym("keep"), sym("new_sz")], sym("keep"), sym("new_sz")]]
            ]
        ]
    ]
    if (not (rt_set.get("rt_w1s_gc_scan_major_loop") is None)):
        return cons(
            [
                sym("routine"),
                "rt_w1s_gc_scan_major_loop_sbin",
                [
                    [sym("scan_s"), sym("i64")],
                    [sym("to_p_in"), sym("i64")],
                    [sym("ns"), sym("i64")],
                    [sym("nsz"), sym("i64")],
                    [sym("os"), sym("i64")],
                    [sym("osz"), sym("i64")]
                ],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [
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
    else:
        return h0

# Compact single-threaded Wasm32 symbol interner core routines (hash, hit probe, arena-safe old-gen alloc, `rt_intern_buf*`).
# local
def xa_be_wasm_diet_sym_core():
    return [
        [
            sym("routine"),
            "rt_wasm_sym_hash",
            [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("h"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                    ],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("c0"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("i")]]
                            ],
                            [
                                sym("c"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("and"), [sym(">="), sym("c0"), 65], [sym("<="), sym("c0"), 90]],
                                    [sym("+"), sym("c0"), 32],
                                    sym("c0")
                                ]
                            ]
                        ],
                        [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("c")], 1099511628211]],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("ret"), [sym("xor"), sym("h"), [sym("shr"), sym("h"), 33]]]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_intern_hit",
            [[sym("buf"), sym("i64")], [sym("n"), sym("i64")], [sym("h"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("bkts"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0]
                    ],
                    [
                        sym("cur"),
                        sym("i64"),
                        [
                            sym("load"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("bkts"), [sym("shl"), [sym("and"), sym("h"), 16383], 3]]],
                            0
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
                            sym("let*"),
                            [
                                [sym("nm"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8], 2]],
                                [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("nm")], 8]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("nlen"), sym("n")],
                                [
                                    sym("let"),
                                    [[sym("k"), sym("i64"), 0], [sym("eqp"), sym("i64"), 1]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("k"), sym("n")],
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("c0"),
                                                    sym("i64"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("k")]]
                                                ],
                                                [
                                                    sym("c"),
                                                    sym("i64"),
                                                    [
                                                        sym("if"),
                                                        [sym("and"), [sym(">="), sym("c0"), 65], [sym("<="), sym("c0"), 90]],
                                                        [sym("+"), sym("c0"), 32],
                                                        sym("c0")
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("!="),
                                                    sym("c"),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("nm"), 16]], sym("k")]
                                                    ]
                                                ],
                                                [sym("progn"), [sym("set!"), sym("eqp"), 0], [sym("break")]]
                                            ]
                                        ],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                    ],
                                    [sym("if"), [sym("!="), sym("eqp"), 0], [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 3]]]]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24]]
                ],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("routine"),
            "rt_intern_str_wasm",
            [[sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                [sym("tailcall"), "rt_str_alloc", sym("n")]
            ],
            [
                sym("let*"),
                [
                    [sym("sz"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), sym("n"), 16], 7], -8]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_old_alloc", sym("sz")]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("sz"), 8], 16]],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 2]]]
            ]
        ],
        [
            sym("routine"),
            "rt_intern_link_wasm",
            [[sym("nm"), sym("val")], [sym("h"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("in_ar"), sym("i64"), [sym("if"), [sym("!="), [sym("tc-load"), sym("arena-depth")], 0], 1, 0]],
                    [
                        sym("p"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("in_ar"), 0],
                            [sym("call"), "rt_old_alloc", 32],
                            [sym("call"), "rt_alloc", 32]
                        ]
                    ],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                    [
                        sym("slot_a"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0],
                            [sym("shl"), [sym("and"), sym("h"), 16383], 3]
                        ]
                    ],
                    [sym("head"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, 8216],
                [sym("store"), sym("val"), sym("pp"), 8, sym("nm")],
                [sym("store"), sym("i64"), sym("pp"), 16, sym("h")],
                [sym("store"), sym("i64"), sym("pp"), 24, sym("head")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0, sym("p")],
                [
                    sym("tc-store"),
                    sym("weak-sym-dirty"),
                    [
                        sym("or"),
                        [sym("tc-load"), sym("weak-sym-dirty")],
                        [sym("if"), [sym("!="), sym("in_ar"), 0], 2, 1]
                    ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 3]]]
            ]
        ],
        [
            sym("routine"),
            "rt_intern_buf_ptr",
            [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("h"), sym("i64"), [sym("call"), "rt_wasm_sym_hash", sym("buf"), sym("n")]],
                    [sym("hit"), sym("val"), [sym("call"), "rt_wasm_intern_hit", sym("buf"), sym("n"), sym("h")]]
                ],
                [sym("if"), [sym("!="), [sym("val->i64"), sym("hit")], 7], [sym("ret"), sym("hit")]],
                [
                    sym("if"),
                    [sym("=="), sym("n"), 0],
                    [
                        sym("tailcall"),
                        "rt_intern_link_wasm",
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]], 0],
                        sym("h")
                    ]
                ],
                [
                    sym("if"),
                    [sym("<="), sym("n"), 512],
                    [
                        sym("let"),
                        [[sym("tmp"), sym("ptr"), [sym("alloca"), 512]], [sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("n")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("c0"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("i")]]
                                    ],
                                    [
                                        sym("c"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("and"), [sym(">="), sym("c0"), 65], [sym("<="), sym("c0"), 90]],
                                            [sym("+"), sym("c0"), 32],
                                            sym("c0")
                                        ]
                                    ]
                                ],
                                [sym("store"), sym("i8"), sym("tmp"), sym("i"), [sym("trunc"), sym("i8"), sym("c")]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("nm"), sym("val"), [sym("call"), "rt_intern_str_wasm", sym("n")]]],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("nm")], 2], 16]],
                                sym("tmp"),
                                sym("n")
                            ],
                            [sym("tailcall"), "rt_intern_link_wasm", sym("nm"), sym("h")]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("nm"), sym("val"), [sym("call"), "rt_intern_str_wasm", sym("n")]], [sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("n")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("c0"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("i")]]
                                ],
                                [
                                    sym("c"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("and"), [sym(">="), sym("c0"), 65], [sym("<="), sym("c0"), 90]],
                                        [sym("+"), sym("c0"), 32],
                                        sym("c0")
                                    ]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("nm")], 2], 16]],
                                sym("i"),
                                [sym("trunc"), sym("i8"), sym("c")]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [sym("tailcall"), "rt_intern_link_wasm", sym("nm"), sym("h")]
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

# Compact single-threaded Wasm32 symbol string/range entrypoints and startup blob initializers.
# local
def xa_be_wasm_diet_sym_routines(has_cstr_num):
    tail_2 = [
        [
            sym("routine"),
            "rt_b_string_to_symbol",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ws"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8]]],
                    [
                        sym("if"),
                        [sym("<="), sym("slen"), 512],
                        [sym("tailcall"), "rt_intern_buf_ptr", [sym("+"), [sym("-"), sym("ws"), 2], 16], sym("slen")]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("h"),
                                sym("i64"),
                                [sym("call"), "rt_wasm_sym_hash", [sym("+"), [sym("-"), sym("ws"), 2], 16], sym("slen")]
                            ],
                            [
                                sym("hit"),
                                sym("val"),
                                [sym("call"), "rt_wasm_intern_hit", [sym("+"), [sym("-"), sym("ws"), 2], 16], sym("slen"), sym("h")]
                            ]
                        ],
                        [sym("if"), [sym("!="), [sym("val->i64"), sym("hit")], 7], [sym("ret"), sym("hit")]],
                        [
                            sym("let"),
                            [
                                [sym("nm"), sym("val"), [sym("call"), "rt_intern_str_wasm", sym("slen")]],
                                [sym("i"), sym("i64"), 0]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("src"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2], 16]],
                                    [sym("dst"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("nm")], 2], 16]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("slen")],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("c0"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("src")], sym("i")]]
                                            ],
                                            [
                                                sym("c"),
                                                sym("i64"),
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym(">="), sym("c0"), 65], [sym("<="), sym("c0"), 90]],
                                                    [sym("+"), sym("c0"), 32],
                                                    sym("c0")
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("dst")],
                                            sym("i"),
                                            [sym("trunc"), sym("i8"), sym("c")]
                                        ],
                                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                    ]
                                ]
                            ],
                            [sym("tailcall"), "rt_intern_link_wasm", sym("nm"), sym("h")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_str_range_to_sym",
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
                        [sym("bstr"), sym("val"), sym("s")],
                        [sym("off"), sym("i64"), 0],
                        [sym("slen"), sym("i64"), 0]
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
                                sym("let"),
                                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]]]],
                                [sym("set!"), sym("bstr"), [sym("load"), sym("val"), sym("sp"), 8]],
                                [sym("set!"), sym("off"), [sym("load"), sym("i64"), sym("sp"), 16]],
                                [sym("set!"), sym("slen"), [sym("load"), sym("i64"), sym("sp"), 24]]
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
                                sym("tailcall"),
                                "rt_intern_buf_ptr",
                                [
                                    sym("+"),
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2], [sym("+"), 16, sym("off")]],
                                    sym("si")
                                ],
                                sym("rlen")
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("tmp"), sym("val"), [sym("call"), "rt_str_alloc", sym("rlen")]]],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("tmp")], 2], 16]],
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("+"),
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2], [sym("+"), 16, sym("off")]],
                                        sym("si")
                                    ]
                                ],
                                sym("rlen")
                            ],
                            [sym("tailcall"), "rt_b_string_to_symbol", sym("tmp")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_init_syms_wasm",
            [[sym("slots"), sym("i64")], [sym("cnt"), sym("i64")], [sym("blob"), sym("i64")]],
            sym("->"),
            None,
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0], [sym("p"), sym("i64"), sym("blob")]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("n"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 0]]
                            ],
                            [sym("sv"), sym("val"), [sym("call"), "rt_intern_buf_ptr", [sym("+"), sym("p"), 4], sym("n")]]
                        ],
                        [
                            sym("store"),
                            sym("val"),
                            [sym("i64->ptr"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3]]],
                            0,
                            sym("sv")
                        ],
                        [sym("set!"), sym("p"), [sym("+"), [sym("+"), sym("p"), 4], sym("n")]],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ]
            ]
        ]
    ]
    return xa_append_fast(
        xa_be_wasm_diet_sym_core(),
        (
            cons(
                [
                    sym("routine"),
                    "rt_init_bigs_wasm",
                    [[sym("slots"), sym("i64")], [sym("cnt"), sym("i64")], [sym("blob"), sym("i64")]],
                    sym("->"),
                    None,
                    [
                        sym("let"),
                        [[sym("i"), sym("i64"), 0], [sym("p"), sym("i64"), sym("blob")]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("cnt")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("n"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 0]]
                                    ],
                                    [sym("bv"), sym("val"), [sym("call"), "rt_cstr_to_num", [sym("+"), sym("p"), 4], sym("n")]]
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3]]],
                                    0,
                                    sym("bv")
                                ],
                                [sym("set!"), sym("p"), [sym("+"), [sym("+"), sym("p"), 4], sym("n")]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ]
                ],
                tail_2
            )
            if al_truthy(has_cstr_num)
            else tail_2
        )
    )

# Compact Wasm32 `rt_init_main_tc` routine: skips `rt_sym_buckets`/`rt_intern_buf` when `uses-syms` is nil,
# skips unused nursery mmap when `uses-heap` is nil, and skips high-TC (>4 KiB) FFI slots in 1-page MCU mode.
# local
def xa_be_wasm_diet_init_tc_routine(uses_syms, uses_heap, mcu_p):
    return xa_append_fast(
        [
            sym("routine"),
            "rt_init_main_tc",
            [[sym("argc"), sym("i64")], [sym("argv"), sym("i64")], [sym("nursery_bytes"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            (
                [
                    sym("let"),
                    [[sym("nur"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", sym("nursery_bytes")]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("nur"), 0], [sym("u>"), sym("nur"), -4096]],
                        [sym("call-void"), "rt_pal_exit", 1]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "rt_semi_size"]],
                        0,
                        sym("nursery_bytes")
                    ],
                    [
                        sym("let"),
                        [[sym("end"), sym("i64"), [sym("+"), sym("nur"), sym("nursery_bytes")]]],
                        [sym("tc-store"), sym("nursery-start"), sym("nur")],
                        [sym("tc-store"), sym("nursery-end"), sym("end")],
                        [sym("tc-store"), sym("nursery-size"), sym("nursery_bytes")],
                        [sym("tc-store"), sym("semi-size"), sym("nursery_bytes")],
                        [sym("tc-store"), sym("ffi-saved-hp"), sym("nur")],
                        [sym("tc-store"), sym("ffi-saved-hl"), sym("end")],
                        [sym("hp-set"), sym("nur")],
                        [sym("hl-set"), sym("end")]
                    ]
                ]
                if al_truthy(uses_heap)
                else [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("sym-addr"), "rt_semi_size"]],
                    0,
                    sym("nursery_bytes")
                ]
            ),
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]],
                0,
                -7046029254386353131
            ],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]],
                0,
                [sym("+"), [sym("sym-addr"), "rt_str_empty"], 2]
            ],
            (
                [
                    sym("progn"),
                    [
                        sym("let"),
                        [[sym("tab"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 135168]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("tab"), 0], [sym("u>"), sym("tab"), -4096]],
                            [sym("call-void"), "rt_pal_exit", 1]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0, sym("tab")]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("tv"),
                                sym("val"),
                                [sym("call"), "rt_intern_buf_ptr", [sym("+"), [sym("sym-addr"), "rt_wasm_static_str_t"], 16], 1]
                            ]
                        ],
                        [sym("store"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0, sym("tv")]
                    ]
                ]
                if al_truthy(uses_syms)
                else [
                    sym("progn"),
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "rt_wasm_static_sym_t"]],
                        8,
                        [sym("+"), [sym("sym-addr"), "rt_wasm_static_str_t"], 2]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]],
                        0,
                        [sym("+"), [sym("sym-addr"), "rt_wasm_static_sym_t"], 3]
                    ]
                ]
            )
        ],
        (
            None
            if al_truthy(mcu_p)
            else [
                [sym("tc-store"), sym("ffi-saved-hp"), [sym("hp-get")]],
                [sym("tc-store"), sym("ffi-saved-hl"), [sym("hl-get")]],
                [sym("tc-store"), sym("ffi-tramp-prev"), 1]
            ]
        )
    )

# Compact `rt_b_number_to_string` (dropping the 2.4 KiB `rt_d_w1n_i100_strs` table and pruning `rt_w1n_fmt_big` when
# `has-big` is false), plus a compact loop `rt_w1n_fmt_u64` under `--wasm-compact` (dropping ~4.4 KiB of unrolled helpers).
# local
def xa_be_wasm_diet_fmt_num_routines(has_big, compact_p):
    n2s = [
        sym("routine"),
        "rt_b_number_to_string",
        [[sym("n"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("w"), sym("i64"), [sym("val->i64"), sym("n")]]],
            [
                sym("if"),
                [sym("=="), [sym("and"), sym("w"), 7], 0],
                [
                    sym("let"),
                    [
                        [sym("mask"), sym("i64"), [sym("sar"), sym("w"), 63]],
                        [sym("x"), sym("i64"), [sym("sar"), sym("w"), 3]]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1n_fmt_u64",
                        [sym("-"), [sym("xor"), sym("x"), sym("mask")], sym("mask")],
                        [sym("and"), sym("mask"), 1]
                    ]
                ]
            ],
            (
                [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("w"), 7], 6],
                    [sym("tailcall"), "rt_w1n_fmt_big", sym("n")]
                ]
                if al_truthy(has_big)
                else [sym("set!"), sym("w"), sym("w")]
            ),
            [sym("call-void"), "rt_err_not_num"],
            [sym("ret"), [None]]
        ]
    ]
    if (not al_truthy(compact_p)):
        return [n2s]
    else:
        return [
            n2s,
            [
                sym("routine"),
                "rt_w1n_fmt_u64",
                [[sym("u"), sym("i64")], [sym("neg"), sym("i64")]],
                sym("->"),
                [sym("val")],
                [
                    sym("let"),
                    [
                        [sym("tmp"), sym("i64"), sym("u")],
                        [sym("nd"), sym("i64"), [sym("if"), [sym("!="), sym("neg"), 0], 2, 1]]
                    ],
                    [
                        sym("while"),
                        [sym("u>="), sym("tmp"), 10],
                        [sym("set!"), sym("nd"), [sym("+"), sym("nd"), 1]],
                        [sym("set!"), sym("tmp"), [sym("udiv"), sym("tmp"), 10]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("nd")]],
                            [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]],
                            [sym("rem"), sym("i64"), sym("u")],
                            [sym("idx"), sym("i64"), [sym("-"), sym("nd"), 1]]
                        ],
                        [
                            sym("while"),
                            [sym("u>="), sym("rem"), 10],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                                sym("idx"),
                                [sym("trunc"), sym("i8"), [sym("+"), [sym("urem"), sym("rem"), 10], 48]]
                            ],
                            [sym("set!"), sym("rem"), [sym("udiv"), sym("rem"), 10]],
                            [sym("set!"), sym("idx"), [sym("-"), sym("idx"), 1]]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                            sym("idx"),
                            [sym("trunc"), sym("i8"), [sym("+"), sym("rem"), 48]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("neg"), 0],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                                0,
                                [sym("trunc"), sym("i8"), 45]
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]

# Compact Wasm32 `rt_crc32c_sw` building its 4x256 slice-by-4 Castagnoli table lazily in BSS (0 B in `.data`, full speed).
# local
def xa_be_wasm_diet_crc32c_routines():
    return [
        [
            sym("routine"),
            "rt_crc32c_sw",
            [[sym("seed"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tab"), sym("i64"), [sym("sym-addr"), "rt_wasm_crc32c_tab"]]],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_wasm_crc32c_init"]], 0],
                        0
                    ],
                    [
                        sym("let"),
                        [[sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), 256],
                            [
                                sym("let"),
                                [[sym("c"), sym("i64"), sym("i")], [sym("k"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), 8],
                                    [
                                        sym("set!"),
                                        sym("c"),
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("c"), 1], 0],
                                            [sym("xor"), [sym("shr"), sym("c"), 1], 2197175160],
                                            [sym("shr"), sym("c"), 1]
                                        ]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ],
                                [
                                    sym("store"),
                                    sym("i32"),
                                    [sym("i64->ptr"), sym("tab")],
                                    [sym("shl"), sym("i"), 2],
                                    [sym("trunc"), sym("i32"), sym("c")]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("set!"), sym("i"), 0],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), 256],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("c0"),
                                        sym("i64"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("tab")], [sym("shl"), sym("i"), 2]]
                                        ]
                                    ],
                                    [
                                        sym("c1"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [sym("shr"), sym("c0"), 8],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [
                                                    sym("load"),
                                                    sym("i32"),
                                                    [sym("i64->ptr"), sym("tab")],
                                                    [sym("shl"), [sym("and"), sym("c0"), 255], 2]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("c2"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [sym("shr"), sym("c1"), 8],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [
                                                    sym("load"),
                                                    sym("i32"),
                                                    [sym("i64->ptr"), sym("tab")],
                                                    [sym("shl"), [sym("and"), sym("c1"), 255], 2]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("c3"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [sym("shr"), sym("c2"), 8],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [
                                                    sym("load"),
                                                    sym("i32"),
                                                    [sym("i64->ptr"), sym("tab")],
                                                    [sym("shl"), [sym("and"), sym("c2"), 255], 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("i32"),
                                    [sym("i64->ptr"), [sym("+"), sym("tab"), 1024]],
                                    [sym("shl"), sym("i"), 2],
                                    [sym("trunc"), sym("i32"), sym("c1")]
                                ],
                                [
                                    sym("store"),
                                    sym("i32"),
                                    [sym("i64->ptr"), [sym("+"), sym("tab"), 2048]],
                                    [sym("shl"), sym("i"), 2],
                                    [sym("trunc"), sym("i32"), sym("c2")]
                                ],
                                [
                                    sym("store"),
                                    sym("i32"),
                                    [sym("i64->ptr"), [sym("+"), sym("tab"), 3072]],
                                    [sym("shl"), sym("i"), 2],
                                    [sym("trunc"), sym("i32"), sym("c3")]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_wasm_crc32c_init"]], 0, 1]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("crc"), sym("i64"), [sym("xor"), [sym("and"), sym("seed"), 4294967295], 4294967295]],
                        [sym("pos"), sym("i64"), 0],
                        [sym("lim4"), sym("i64"), [sym("-"), sym("len"), 3]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("pos"), sym("lim4")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("w"),
                                    sym("i64"),
                                    [
                                        sym("xor"),
                                        sym("crc"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("base")], sym("pos")]]
                                    ]
                                ],
                                [
                                    sym("t3"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [sym("i64->ptr"), [sym("+"), sym("tab"), 3072]],
                                            [sym("shl"), [sym("and"), sym("w"), 255], 2]
                                        ]
                                    ]
                                ],
                                [
                                    sym("t2"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [sym("i64->ptr"), [sym("+"), sym("tab"), 2048]],
                                            [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 8], 255], 2]
                                        ]
                                    ]
                                ],
                                [
                                    sym("t1"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [sym("i64->ptr"), [sym("+"), sym("tab"), 1024]],
                                            [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 16], 255], 2]
                                        ]
                                    ]
                                ],
                                [
                                    sym("t0"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [sym("i64->ptr"), sym("tab")],
                                            [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 24], 255], 2]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("crc"),
                                [sym("xor"), [sym("xor"), sym("t3"), sym("t2")], [sym("xor"), sym("t1"), sym("t0")]]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 4]]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("pos"), sym("len")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("b"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base")], sym("pos")]]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("crc"),
                                [
                                    sym("xor"),
                                    [sym("shr"), sym("crc"), 8],
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [sym("i64->ptr"), sym("tab")],
                                            [sym("shl"), [sym("and"), [sym("xor"), sym("crc"), sym("b")], 255], 2]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                        ]
                    ],
                    [sym("ret"), [sym("xor"), [sym("and"), sym("crc"), 4294967295], 4294967295]]
                ]
            ]
        ]
    ]

# Compact Wasm32 `rt_b_error` formatting multi-argument user errors without native actor/JIT sandbox hooks,
# plus `rt_wasm_error_str` and compact outlined guard helpers.
# local
def xa_be_wasm_diet_error_routines():
    return [
        [
            sym("routine"),
            "rt_wasm_error_str",
            [[sym("msg"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_restore_heap_regs"],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_err_pfx"]],
            [sym("call-void"), "rt_write_cstr", 2, sym("msg")],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_nl"]],
            [sym("sys-void"), sym("exit_group"), 1],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_wasm_chk_tag2",
            [[sym("v"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("v")], 7], 2],
                [sym("call-void"), "rt_err_type"]
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_wasm_chk_pair",
            [[sym("v"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("v")], 7], 1],
                [sym("call-void"), "rt_err_pair"]
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_wasm_chk_sub",
            [[sym("v"), sym("val")], [sym("sub"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("w"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                            sym("sub")
                        ]
                    ],
                    [sym("call-void"), "rt_err_type"]
                ]
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_wasm_vref0",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]]]],
                [
                    sym("if"),
                    [sym("=="), [sym("and"), [sym("load"), sym("i64"), sym("p"), 0], 248], 104],
                    [sym("ret"), [sym("load"), sym("val"), sym("p"), 16]],
                    [sym("ret"), [sym("load"), sym("val"), sym("p"), 8]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_vref1",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_b_vec_ref", sym("v"), [sym("i64->val"), 8]]
        ],
        [
            sym("routine"),
            "rt_wasm_match_adt2",
            [
                [sym("v"), sym("val")],
                [sym("vlen"), sym("val")],
                [sym("t0"), sym("i64")],
                [sym("t1"), sym("i64")],
                [sym("ma"), sym("val")],
                [sym("mf"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("lf"), sym("i64"), [sym("val->i64"), sym("vlen")]]],
                [sym("if"), [sym("<"), sym("lf"), 8], [sym("call-void"), "rt_wasm_error_str", sym("mf")]],
                [
                    sym("let"),
                    [[sym("tg"), sym("i64"), [sym("val->i64"), [sym("call"), "rt_wasm_vref0", sym("v")]]]],
                    [
                        sym("if"),
                        [sym("=="), sym("tg"), sym("t0")],
                        [
                            sym("progn"),
                            [sym("if"), [sym("!="), sym("lf"), 16], [sym("call-void"), "rt_wasm_error_str", sym("ma")]],
                            [sym("ret"), 1]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("tg"), sym("t1")],
                        [
                            sym("progn"),
                            [sym("if"), [sym("!="), sym("lf"), 16], [sym("call-void"), "rt_wasm_error_str", sym("ma")]],
                            [sym("ret"), 0]
                        ]
                    ],
                    [sym("call-void"), "rt_wasm_error_str", sym("mf")],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_chk_i64",
            [[sym("v"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("v")], 7], 0],
                [sym("call-void"), "rt_err_i64_val", sym("v")]
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_wasm_chk_int",
            [[sym("v"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("v")], 7], 0],
                [sym("call-void"), "rt_err_not_num"]
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_wasm_chk_tag_msg",
            [[sym("v"), sym("val")], [sym("tg"), sym("i64")], [sym("msg"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("v")], 7], sym("tg")],
                [sym("call-void"), "rt_wasm_error_str", sym("msg")]
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_wasm_chk_struct",
            [[sym("v"), sym("val")], [sym("len_fx"), sym("i64")], [sym("sym"), sym("val")]],
            sym("->"),
            None,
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
                            104
                        ],
                        [
                            sym("=="),
                            [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8], 3],
                            sym("len_fx")
                        ],
                        [
                            sym("=="),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 16]],
                            [sym("val->i64"), sym("sym")]
                        ]
                    ],
                    [sym("ret")]
                ],
                [sym("call-void"), "rt_wasm_error_str", [sym("data"), "rt_d_msg_type"]],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_chk_adt",
            [[sym("v"), sym("val")], [sym("lo_w"), sym("i64")], [sym("hi_w"), sym("i64")]],
            sym("->"),
            [sym("i64")],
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
                            104
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("lfx"),
                                sym("i64"),
                                [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8], 3]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("lfx"), 8],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("t0"),
                                        sym("i64"),
                                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 16]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), [sym("and"), sym("t0"), 7], 0],
                                        [sym(">="), sym("t0"), sym("lo_w")],
                                        [sym("<"), sym("t0"), sym("hi_w")]
                                    ],
                                    [sym("ret"), sym("lfx")]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_wasm_error_str", [sym("data"), "rt_d_msg_type"]],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_f64_from_num",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 0],
                    [sym("tailcall"), "rt_f64_box", [sym("i64->f64"), [sym("sar"), sym("w"), 3]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                                216
                            ],
                            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                        ],
                        [sym("ret"), sym("x")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 6],
                    [
                        sym("let"),
                        [[sym("f"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("x")]]],
                        [sym("tailcall"), "rt_f64_box", sym("f")]
                    ]
                ],
                [sym("call-void"), "rt_err_not_num"],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_error",
            [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("let"),
                [[sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]], [sym("i"), sym("i64"), 0]],
                [sym("call-void"), "rt_restore_heap_regs"],
                [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_err_pfx"]],
                [
                    sym("if"),
                    [sym("<="), sym("argc"), 0],
                    [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_msg_error"]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("argc")],
                    [
                        sym("if"),
                        [sym(">"), sym("i"), 0],
                        [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_sp"]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("a"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("i"), 8, 0]],
                            [
                                sym("s"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), [sym("val->i64"), sym("a")], 7], 2],
                                    sym("a"),
                                    [sym("call"), "rt_b_format_sexp", sym("a")]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_write_cstr", 2, sym("s")]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_nl"]],
                [sym("sys-void"), sym("exit_group"), 1],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_err_vsz",
            [[sym("mx"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_restore_heap_regs"],
            [
                sym("if"),
                [
                    sym("not"),
                    [
                        sym("or"),
                        [sym("=="), sym("mx"), 33554432],
                        [sym("=="), sym("mx"), 134217724],
                        [sym("=="), sym("mx"), 268435456]
                    ]
                ],
                [sym("tailcall"), "rt_prim_oob"]
            ],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_err_pfx"]],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_ef_vsz1"]],
            [
                sym("let"),
                [
                    [sym("buf"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("idx"), sym("i64"), 16],
                    [sym("u"), sym("i64"), sym("mx")]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("u"), 0],
                    [sym("set!"), sym("idx"), [sym("-"), sym("idx"), 1]],
                    [
                        sym("store"),
                        sym("i8"),
                        sym("buf"),
                        sym("idx"),
                        [sym("trunc"), sym("i8"), [sym("+"), [sym("urem"), sym("u"), 10], 48]]
                    ],
                    [sym("set!"), sym("u"), [sym("udiv"), sym("u"), 10]]
                ],
                [
                    sym("call-void"),
                    "rt_write_all",
                    2,
                    [sym("+"), [sym("ptr->i64"), sym("buf")], sym("idx")],
                    [sym("-"), 16, sym("idx")]
                ]
            ],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_ef_vsz2"]],
            [sym("sys-void"), sym("exit_group"), 1],
            [sym("ret")]
        ]
    ]

# Build one subtype branch for `rt_err_i64_msg` when `caps` has `k`, else a no-op.
# local
def xa_be_wasm_i64_sub_arms(spec, caps, acc):
    if (spec is None):
        return reverse(cons([sym("ret"), [sym("data"), "rt_d_msg_i64ty_obj"]], acc))
    else:
        e = head(spec)
        return xa_be_wasm_i64_sub_arms(tail(spec), caps, (
            cons([sym("if"), [sym("=="), sym("sub"), nth(1, e)], [sym("ret"), [sym("data"), nth(2, e)]]], acc)
            if al_truthy(caps.get(nth(0, e)))
            else acc
        ))

# Subtype-pruned `rt_err_i64_msg` omitting unconstructible subtype error strings from closed-world `.data`.
# local
def xa_be_wasm_diet_err_i64_routine(caps):
    st_arm = (
        [
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("sub"), 120], [sym("=="), sym("sub"), 152]],
                [sym("ret"), [sym("data"), "rt_d_msg_i64ty_struct"]]
            ]
        ]
        if (al_truthy(caps.get("has-f64s")) or al_truthy(caps.get("has-i64s")))
        else None
    )
    subs = xa_be_wasm_i64_sub_arms([
        ["has-vec", 104, "rt_d_msg_i64ty_vec"],
        ["has-f32v", 88, "rt_d_msg_i64ty_f32v"],
        ["has-i64v", 136, "rt_d_msg_i64ty_i64v"],
        ["has-map", 168, "rt_d_msg_i64ty_map"],
        ["has-i32v", 184, "rt_d_msg_i64ty_i32v"],
        ["has-slice", 200, "rt_d_msg_i64ty_slice"],
        ["has-f64", 216, "rt_d_msg_i64ty_f64"],
        ["has-u8v", 248, "rt_d_msg_i64ty_u8v"],
        ["has-f64v", 56, "rt_d_msg_i64ty_f64v"],
        ["has-pid", 72, "rt_d_msg_i64ty_pid"]
    ], caps, st_arm)
    return [
        sym("routine"),
        "rt_err_i64_msg",
        [[sym("w"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]],
            (
                [sym("if"), [sym("=="), sym("tg"), 6], [sym("ret"), [sym("data"), "rt_d_msg_i64ovf"]]]
                if al_truthy(caps.get("has-big"))
                else [sym("set!"), sym("tg"), sym("tg")]
            ),
            [sym("if"), [sym("=="), sym("tg"), 0], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_int"]]],
            [sym("if"), [sym("=="), sym("tg"), 1], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_pair"]]],
            [sym("if"), [sym("=="), sym("tg"), 2], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_str"]]],
            (
                [sym("if"), [sym("=="), sym("tg"), 3], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_sym"]]]
                if al_truthy(caps.get("uses-syms"))
                else [sym("set!"), sym("tg"), sym("tg")]
            ),
            [sym("if"), [sym("=="), sym("tg"), 4], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_fn"]]],
            [
                sym("if"),
                [sym("=="), sym("tg"), 5],
                [
                    sym("if"),
                    [sym("u<"), sym("w"), 4096],
                    [sym("ret"), [sym("data"), "rt_d_msg_i64ty_obj"]],
                    cons(
                        sym("let"),
                        cons(
                            [
                                [
                                    sym("sub"),
                                    sym("i64"),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248]
                                ]
                            ],
                            subs
                        )
                    )
                ]
            ],
            [sym("ret"), [sym("data"), "rt_d_msg_i64ty_nil"]]
        ]
    ]

# Compact Wasm32 `rt_w1d_has_nan` (returns 0 when no float subtypes exist; DAG/cycle-safe compact scan otherwise).
# local
def xa_be_wasm_diet_has_nan_routines(has_flt):
    if (not al_truthy(has_flt)):
        return [
            [
                sym("routine"),
                "rt_w1d_has_nan",
                [[sym("root_w"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_w1d_eq_self_fast",
                [[sym("w"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 1]
            ]
        ]
    else:
        return [
            [
                sym("routine"),
                "rt_wasm_nan_vis",
                [[sym("w"), sym("i64")], [sym("st"), sym("ptr")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let*"),
                    [
                        [sym("vp"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0]],
                        [sym("vc"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8]],
                        [sym("vl"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 16]]
                    ],
                    [
                        sym("if"),
                        [sym(">="), [sym("+"), sym("vl"), sym("vl")], sym("vc")],
                        [
                            sym("let*"),
                            [
                                [sym("nc"), sym("i64"), [sym("if"), [sym("=="), sym("vc"), 64], 512, [sym("shl"), sym("vc"), 1]]],
                                [sym("nv"), sym("i64"), [sym("sys"), sym("mmap"), 0, [sym("shl"), sym("nc"), 3], 3, 34, -1, 0]]
                            ],
                            [sym("if"), [sym("or"), [sym("<="), sym("nv"), 0], [sym("u>"), sym("nv"), -4096]], [sym("ret"), -1]],
                            [
                                sym("let"),
                                [[sym("j"), sym("i64"), 0], [sym("nm"), sym("i64"), [sym("-"), sym("nc"), 1]]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), sym("vc")],
                                    [
                                        sym("let"),
                                        [[sym("k"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("vp")], sym("j"), 8, 0]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("k"), 0],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("sl"),
                                                        sym("i64"),
                                                        [sym("and"), [sym("*"), [sym("shr"), sym("k"), 3], -7046029254386353131], sym("nm")]
                                                    ]
                                                ],
                                                [
                                                    sym("while"),
                                                    [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("nv")], sym("sl"), 8, 0], 0],
                                                    [sym("set!"), sym("sl"), [sym("and"), [sym("+"), sym("sl"), 1], sym("nm")]]
                                                ],
                                                [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("nv")], sym("sl"), 8, 0, sym("k")]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("vc"), 64],
                                [sym("sys-void"), sym("munmap"), sym("vp"), [sym("shl"), sym("vc"), 3]]
                            ],
                            [sym("set!"), sym("vp"), sym("nv")],
                            [sym("set!"), sym("vc"), sym("nc")],
                            [sym("store"), sym("i64"), sym("st"), 0, sym("vp")],
                            [sym("store"), sym("i64"), sym("st"), 8, sym("vc")]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("msk"), sym("i64"), [sym("-"), sym("vc"), 1]],
                            [
                                sym("sl"),
                                sym("i64"),
                                [sym("and"), [sym("*"), [sym("shr"), sym("w"), 3], -7046029254386353131], sym("msk")]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let"),
                                [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("vp")], sym("sl"), 8, 0]]],
                                [sym("if"), [sym("=="), sym("e"), sym("w")], [sym("ret"), 1]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("e"), 0],
                                    [
                                        sym("progn"),
                                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("vp")], sym("sl"), 8, 0, sym("w")],
                                        [sym("store"), sym("i64"), sym("st"), 16, [sym("+"), sym("vl"), 1]],
                                        [sym("ret"), 0]
                                    ]
                                ],
                                [sym("set!"), sym("sl"), [sym("and"), [sym("+"), sym("sl"), 1], sym("msk")]]
                            ]
                        ],
                        [sym("ret"), 0]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_wasm_nan_push",
                [[sym("w"), sym("i64")], [sym("st"), sym("ptr")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]],
                    [sym("if"), [sym("and"), [sym("!="), sym("tg"), 1], [sym("!="), sym("tg"), 5]], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [
                            [sym("sp"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24]],
                            [sym("sc"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32]],
                            [sym("sl"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 40]]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("sl"), sym("sc")],
                            [
                                sym("let*"),
                                [
                                    [sym("nc"), sym("i64"), [sym("if"), [sym("=="), sym("sc"), 64], 512, [sym("shl"), sym("sc"), 1]]],
                                    [sym("ns"), sym("i64"), [sym("sys"), sym("mmap"), 0, [sym("shl"), sym("nc"), 3], 3, 34, -1, 0]]
                                ],
                                [sym("if"), [sym("or"), [sym("<="), sym("ns"), 0], [sym("u>"), sym("ns"), -4096]], [sym("ret"), 1]],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("ns")],
                                    [sym("i64->ptr"), sym("sp")],
                                    [sym("shl"), sym("sl"), 3]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("sc"), 64],
                                    [sym("sys-void"), sym("munmap"), sym("sp"), [sym("shl"), sym("sc"), 3]]
                                ],
                                [sym("set!"), sym("sp"), sym("ns")],
                                [sym("set!"), sym("sc"), sym("nc")],
                                [sym("store"), sym("i64"), sym("st"), 24, sym("sp")],
                                [sym("store"), sym("i64"), sym("st"), 32, sym("sc")]
                            ]
                        ],
                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("sp")], sym("sl"), 8, 0, sym("w")],
                        [sym("store"), sym("i64"), sym("st"), 40, [sym("+"), sym("sl"), 1]],
                        [sym("ret"), 0]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_w1d_has_nan",
                [[sym("root_w"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [[sym("tg0"), sym("i64"), [sym("and"), sym("root_w"), 7]]],
                    [sym("if"), [sym("and"), [sym("!="), sym("tg0"), 1], [sym("!="), sym("tg0"), 5]], [sym("ret"), 0]],
                    [
                        sym("let*"),
                        [
                            [sym("vbuf"), sym("ptr"), [sym("alloca"), 512]],
                            [sym("sbuf"), sym("ptr"), [sym("alloca"), 512]],
                            [sym("st"), sym("ptr"), [sym("alloca"), 48]],
                            [sym("res"), sym("i64"), 0]
                        ],
                        [sym("memset"), sym("vbuf"), [sym("trunc"), sym("i8"), 0], 512],
                        [sym("store"), sym("i64"), sym("st"), 0, [sym("ptr->i64"), sym("vbuf")]],
                        [sym("store"), sym("i64"), sym("st"), 8, 64],
                        [sym("store"), sym("i64"), sym("st"), 16, 0],
                        [sym("store"), sym("i64"), sym("st"), 24, [sym("ptr->i64"), sym("sbuf")]],
                        [sym("store"), sym("i64"), sym("st"), 32, 64],
                        [sym("store"), sym("i64"), sym("st"), 40, 1],
                        [sym("store"), sym("i64"), sym("sbuf"), 0, sym("root_w")],
                        [
                            sym("while"),
                            [sym(">"), [sym("load"), sym("i64"), sym("st"), 40], 0],
                            [
                                sym("let*"),
                                [
                                    [sym("sl"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("st"), 40], 1]],
                                    [
                                        sym("cur"),
                                        sym("i64"),
                                        [
                                            sym("loadx"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("load"), sym("i64"), sym("st"), 24]],
                                            sym("sl"),
                                            8,
                                            0
                                        ]
                                    ],
                                    [sym("tg"), sym("i64"), [sym("and"), sym("cur"), 7]]
                                ],
                                [sym("store"), sym("i64"), sym("st"), 40, sym("sl")],
                                [
                                    sym("if"),
                                    [sym("=="), sym("tg"), 1],
                                    [
                                        sym("let"),
                                        [[sym("vr"), sym("i64"), [sym("call"), "rt_wasm_nan_vis", sym("cur"), sym("st")]]],
                                        [sym("if"), [sym("<"), sym("vr"), 0], [sym("progn"), [sym("set!"), sym("res"), 4], [sym("break")]]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("vr"), 0],
                                            [
                                                sym("let"),
                                                [[sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1]]]],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [
                                                            sym("!="),
                                                            [sym("call"), "rt_wasm_nan_push", [sym("load"), sym("i64"), sym("pp"), 16], sym("st")],
                                                            0
                                                        ],
                                                        [
                                                            sym("!="),
                                                            [sym("call"), "rt_wasm_nan_push", [sym("load"), sym("i64"), sym("pp"), 8], sym("st")],
                                                            0
                                                        ]
                                                    ],
                                                    [sym("progn"), [sym("set!"), sym("res"), 4], [sym("break")]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("tg"), 5],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("cur"), 5]]],
                                                [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0]],
                                                [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("sub"), 216],
                                                [
                                                    sym("let"),
                                                    [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("op"), 8]]],
                                                    [
                                                        sym("if"),
                                                        [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                                                        [sym("progn"), [sym("set!"), sym("res"), 1], [sym("break")]]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("or"), [sym("=="), sym("sub"), 56], [sym("=="), sym("sub"), 88], [sym("=="), sym("sub"), 120]],
                                                    [
                                                        sym("let"),
                                                        [[sym("vr"), sym("i64"), [sym("call"), "rt_wasm_nan_vis", sym("cur"), sym("st")]]],
                                                        [sym("if"), [sym("<"), sym("vr"), 0], [sym("progn"), [sym("set!"), sym("res"), 4], [sym("break")]]],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("vr"), 0],
                                                            [
                                                                sym("let"),
                                                                [
                                                                    [
                                                                        sym("n"),
                                                                        sym("i64"),
                                                                        [
                                                                            sym("if"),
                                                                            [sym("=="), sym("sub"), 120],
                                                                            [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 16], 3],
                                                                            [sym("load"), sym("i64"), sym("op"), 8]
                                                                        ]
                                                                    ],
                                                                    [sym("k"), sym("i64"), 0]
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [
                                                                        sym("and"),
                                                                        [sym("=="), sym("sub"), 120],
                                                                        [
                                                                            sym("!="),
                                                                            [sym("call"), "rt_wasm_nan_push", [sym("load"), sym("i64"), sym("op"), 8], sym("st")],
                                                                            0
                                                                        ]
                                                                    ],
                                                                    [sym("progn"), [sym("set!"), sym("res"), 4], [sym("break")]]
                                                                ],
                                                                [
                                                                    sym("while"),
                                                                    [sym("<"), sym("k"), sym("n")],
                                                                    [
                                                                        sym("let"),
                                                                        [
                                                                            [
                                                                                sym("fv"),
                                                                                sym("f64"),
                                                                                [
                                                                                    sym("if"),
                                                                                    [sym("=="), sym("sub"), 88],
                                                                                    [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("op"), sym("k"), 4, 16]],
                                                                                    [sym("loadx"), sym("f64"), sym("op"), sym("k"), 8, 16]
                                                                                ]
                                                                            ]
                                                                        ],
                                                                        [
                                                                            sym("if"),
                                                                            [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                                                                            [sym("progn"), [sym("set!"), sym("res"), 1], [sym("break")]]
                                                                        ]
                                                                    ],
                                                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                                                ],
                                                                [sym("if"), [sym("!="), sym("res"), 0], [sym("break")]]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("sub"), 168],
                                                        [
                                                            sym("let"),
                                                            [[sym("rh"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16]]],
                                                            [
                                                                sym("if"),
                                                                [sym("and"), [sym(">"), [sym("load"), sym("i64"), sym("op"), 8], 0], [sym("!="), sym("rh"), 7]],
                                                                [
                                                                    sym("if"),
                                                                    [sym("!="), [sym("call"), "rt_wasm_nan_push", sym("rh"), sym("st")], 0],
                                                                    [sym("progn"), [sym("set!"), sym("res"), 4], [sym("break")]]
                                                                ]
                                                            ]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("or"), [sym("=="), sym("sub"), 104], [sym("=="), sym("sub"), 232]],
                                                            [
                                                                sym("let"),
                                                                [[sym("vr"), sym("i64"), [sym("call"), "rt_wasm_nan_vis", sym("cur"), sym("st")]]],
                                                                [sym("if"), [sym("<"), sym("vr"), 0], [sym("progn"), [sym("set!"), sym("res"), 4], [sym("break")]]],
                                                                [
                                                                    sym("if"),
                                                                    [sym("=="), sym("vr"), 0],
                                                                    [
                                                                        sym("let"),
                                                                        [
                                                                            [
                                                                                sym("n"),
                                                                                sym("i64"),
                                                                                [
                                                                                    sym("if"),
                                                                                    [sym("=="), sym("sub"), 104],
                                                                                    [sym("load"), sym("i64"), sym("op"), 8],
                                                                                    [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 16], 3]
                                                                                ]
                                                                            ],
                                                                            [sym("k"), sym("i64"), 0]
                                                                        ],
                                                                        [
                                                                            sym("while"),
                                                                            [sym("<"), sym("k"), sym("n")],
                                                                            [
                                                                                sym("if"),
                                                                                [
                                                                                    sym("!="),
                                                                                    [sym("call"), "rt_wasm_nan_push", [sym("loadx"), sym("i64"), sym("op"), sym("k"), 8, 16], sym("st")],
                                                                                    0
                                                                                ],
                                                                                [sym("progn"), [sym("set!"), sym("res"), 4], [sym("break")]]
                                                                            ],
                                                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                                                        ],
                                                                        [sym("if"), [sym("!="), sym("res"), 0], [sym("break")]]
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
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), sym("st"), 8], 64],
                            [
                                sym("sys-void"),
                                sym("munmap"),
                                [sym("load"), sym("i64"), sym("st"), 0],
                                [sym("shl"), [sym("load"), sym("i64"), sym("st"), 8], 3]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), sym("st"), 32], 64],
                            [
                                sym("sys-void"),
                                sym("munmap"),
                                [sym("load"), sym("i64"), sym("st"), 24],
                                [sym("shl"), [sym("load"), sym("i64"), sym("st"), 32], 3]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("res"), 4],
                            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0]]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_w1d_eq_self_fast",
                [[sym("w"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]],
                    [sym("if"), [sym("and"), [sym("!="), sym("tg"), 1], [sym("!="), sym("tg"), 5]], [sym("ret"), 1]],
                    [sym("ret"), [sym("if"), [sym("=="), [sym("call"), "rt_w1d_has_nan", sym("w")], 0], 1, 0]]
                ]
            ]
        ]

# Prepend `form` to `acc` when `cond-p` holds and runtime routine `rnm` exists in `rt-set`.
# local
def xa_be_wasm_diet_arm(cond_p, rt_set, rnm, form, acc):
    if (al_truthy(cond_p) and (not (rt_set.get(rnm) is None))):
        return cons(form, acc)
    else:
        return acc

# Build a subtype-guarded `rt_w1d_fmt_tag_len` arm when `cap-k` is set in `caps`, else a no-op.
# local
def xa_be_wasm_diet_fmt_tag_arm(caps, cap_k, sub_id, pfx_lbl, off):
    if al_truthy(caps.get(cap_k)):
        return [
            sym("if"),
            [sym("=="), sym("sub"), sub_id],
            [
                sym("tailcall"),
                "rt_w1d_fmt_tag_len",
                [sym("data"), pfx_lbl],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], off]
            ]
        ]
    else:
        return [sym("set!"), sym("sub"), sym("sub")]

# Subtype-pruned `rt_b_put` omitting unreachable typed-vector / map arms proven unconstructible in `caps`.
# local
def xa_be_wasm_diet_put_routine(caps, rt_set):
    a0 = xa_be_wasm_diet_arm(caps.get("has-u8v"), rt_set, "rt_b_u8_vec_set", [
        sym("if"),
        [sym("=="), sym("sub"), 248],
        [sym("tailcall"), "rt_b_u8_vec_set", sym("col"), sym("k"), sym("v")]
    ], None)
    a1 = xa_be_wasm_diet_arm(caps.get("has-i32v"), rt_set, "rt_b_i32_vec_set", [
        sym("if"),
        [sym("=="), sym("sub"), 184],
        [sym("tailcall"), "rt_b_i32_vec_set", sym("col"), sym("k"), sym("v")]
    ], a0)
    a2 = xa_be_wasm_diet_arm(caps.get("has-f32v"), rt_set, "rt_b_f32_vec_set", [
        sym("if"),
        [sym("=="), sym("sub"), 88],
        [sym("tailcall"), "rt_b_f32_vec_set", sym("col"), sym("k"), sym("v")]
    ], a1)
    a3 = xa_be_wasm_diet_arm(caps.get("has-f64v"), rt_set, "rt_b_f64_vec_set", [
        sym("if"),
        [sym("=="), sym("sub"), 56],
        [sym("tailcall"), "rt_b_f64_vec_set", sym("col"), sym("k"), sym("v")]
    ], a2)
    a4 = xa_be_wasm_diet_arm(caps.get("has-i64v"), rt_set, "rt_b_i64_vec_set", [
        sym("if"),
        [sym("=="), sym("sub"), 136],
        [sym("tailcall"), "rt_b_i64_vec_set", sym("col"), sym("k"), sym("v")]
    ], a3)
    a5 = xa_be_wasm_diet_arm(al_or(caps.get("has-vec"), lambda: al_or(caps.get("has-f64s"), lambda: caps.get("has-i64s"))), rt_set, "rt_b_vec_set", [
        sym("if"),
        [
            sym("or"),
            [sym("=="), sym("sub"), 104],
            [sym("=="), sym("sub"), 120],
            [sym("=="), sym("sub"), 152]
        ],
        [sym("tailcall"), "rt_b_vec_set", sym("col"), sym("k"), sym("v")]
    ], a4)
    a6 = xa_be_wasm_diet_arm(caps.get("has-map"), rt_set, "rt_w1d_map_put_unchecked", [
        sym("if"),
        [sym("=="), sym("sub"), 168],
        [sym("tailcall"), "rt_w1d_map_put_unchecked", sym("col"), sym("k"), sym("v")]
    ], a5)
    return [
        sym("routine"),
        "rt_b_put",
        [[sym("col"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("w"), sym("i64"), [sym("val->i64"), sym("col")]],
                [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
            ],
            (
                [sym("set!"), sym("tg"), sym("tg")]
                if (a6 is None)
                else [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    cons(
                        sym("let"),
                        cons(
                            [
                                [
                                    sym("sub"),
                                    sym("i64"),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248]
                                ]
                            ],
                            a6
                        )
                    )
                ]
            ),
            [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_put"], sym("w")]
        ]
    ]

# Subtype-pruned `rt_b_at` omitting unreachable typed-vector / slice / raw-struct arms proven unconstructible in `caps`.
# local
def xa_be_wasm_diet_at_routine(caps, rt_set):
    a0 = xa_be_wasm_diet_arm(caps.get("has-u8v"), rt_set, "rt_b_u8_vec_ref", [
        sym("if"),
        [sym("=="), sym("sub"), 248],
        [sym("tailcall"), "rt_b_u8_vec_ref", sym("col"), sym("idx")]
    ], None)
    a1 = xa_be_wasm_diet_arm(caps.get("has-i32v"), rt_set, "rt_b_i32_vec_ref", [
        sym("if"),
        [sym("=="), sym("sub"), 184],
        [sym("tailcall"), "rt_b_i32_vec_ref", sym("col"), sym("idx")]
    ], a0)
    a2 = xa_be_wasm_diet_arm(caps.get("has-f32v"), rt_set, "rt_b_f32_vec_ref", [
        sym("if"),
        [sym("=="), sym("sub"), 88],
        [sym("tailcall"), "rt_b_f32_vec_ref", sym("col"), sym("idx")]
    ], a1)
    a3 = xa_be_wasm_diet_arm(caps.get("has-f64v"), rt_set, "rt_b_f64_vec_ref", [
        sym("if"),
        [sym("=="), sym("sub"), 56],
        [sym("tailcall"), "rt_b_f64_vec_ref", sym("col"), sym("idx")]
    ], a2)
    a4 = xa_be_wasm_diet_arm(caps.get("has-i64v"), rt_set, "rt_b_i64_vec_ref", [
        sym("if"),
        [sym("=="), sym("sub"), 136],
        [sym("tailcall"), "rt_b_i64_vec_ref", sym("col"), sym("idx")]
    ], a3)
    a5 = xa_be_wasm_diet_arm(caps.get("has-slice"), rt_set, "rt_b_slice_ref", [
        sym("if"),
        [sym("=="), sym("sub"), 200],
        [sym("tailcall"), "rt_b_slice_ref", sym("col"), sym("idx")]
    ], a4)
    a6 = xa_be_wasm_diet_arm(caps.get("has-i64s"), rt_set, "rt_w1d_raws_at", [
        sym("if"),
        [sym("=="), sym("sub"), 152],
        [sym("tailcall"), "rt_w1d_raws_at", sym("col"), sym("idx"), 1]
    ], a5)
    a7 = xa_be_wasm_diet_arm(caps.get("has-f64s"), rt_set, "rt_w1d_raws_at", [
        sym("if"),
        [sym("=="), sym("sub"), 120],
        [sym("tailcall"), "rt_w1d_raws_at", sym("col"), sym("idx"), 0]
    ], a6)
    a8 = xa_be_wasm_diet_arm(caps.get("has-vec"), rt_set, "rt_b_vec_ref", [sym("if"), [sym("=="), sym("sub"), 104], [sym("tailcall"), "rt_b_vec_ref", sym("col"), sym("idx")]], a7)
    return [
        sym("routine"),
        "rt_b_at",
        [[sym("col"), sym("val")], [sym("idx"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("w"), sym("i64"), [sym("val->i64"), sym("col")]],
                [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
            ],
            [
                sym("if"),
                [sym("=="), sym("tg"), 2],
                [sym("tailcall"), "rt_b_char_code_at", sym("col"), sym("idx")]
            ],
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("tg"), 1], [sym("=="), sym("w"), 7]],
                [sym("tailcall"), "rt_b_nth", sym("idx"), sym("col")]
            ],
            (
                [sym("set!"), sym("tg"), sym("tg")]
                if (a8 is None)
                else [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    cons(
                        sym("let"),
                        cons(
                            [
                                [
                                    sym("sub"),
                                    sym("i64"),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248]
                                ]
                            ],
                            a8
                        )
                    )
                ]
            ),
            [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_at"], sym("w")]
        ]
    ]

# Subtype-pruned `rt_b_str` omitting `rt_b_f64_to_str` and `rt_b_slice_to_string` when unconstructible.
# local
def xa_be_wasm_diet_str_routine(caps, rt_set):
    a0 = xa_be_wasm_diet_arm(caps.get("has-f64"), rt_set, "rt_b_f64_to_str", [sym("if"), [sym("=="), sym("sub"), 216], [sym("tailcall"), "rt_b_f64_to_str", sym("x")]], None)
    a1 = xa_be_wasm_diet_arm(caps.get("has-slice"), rt_set, "rt_b_slice_to_string", [sym("if"), [sym("=="), sym("sub"), 200], [sym("tailcall"), "rt_b_slice_to_string", sym("x")]], a0)
    return [
        sym("routine"),
        "rt_b_str",
        [[sym("x"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
            ],
            [sym("if"), [sym("=="), sym("tg"), 2], [sym("ret"), sym("x")]],
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("tg"), 0], [sym("=="), sym("tg"), 6]],
                [sym("tailcall"), "rt_b_number_to_string", sym("x")]
            ],
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("tg"), 3], [sym("=="), sym("w"), 7]],
                [sym("tailcall"), "rt_b_symbol_to_string", sym("x")]
            ],
            (
                [sym("set!"), sym("tg"), sym("tg")]
                if (a1 is None)
                else [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    cons(
                        sym("let"),
                        cons(
                            [
                                [
                                    sym("sub"),
                                    sym("i64"),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248]
                                ]
                            ],
                            a1
                        )
                    )
                ]
            ),
            [sym("tailcall"), "rt_b_format_sexp", sym("x")]
        ]
    ]

# Subtype-pruned `rt_w1d_fmt_inner` omitting unreachable float, symbol, slice, typed-vec, map, pid, and vec arms.
# local
def xa_be_wasm_diet_fmt_inner_routine(caps, rt_set):
    noop = [sym("set!"), sym("sub"), sym("sub")]
    f64_arm = (
        [
            sym("if"),
            [sym("=="), sym("sub"), 216],
            [sym("ret"), [sym("call-rt"), "rt_b_f64_to_str", sym("x")]]
        ]
        if (al_truthy(caps.get("has-f64")) and (not (rt_set.get("rt_b_f64_to_str") is None)))
        else noop
    )
    sym_arm = (
        [sym("if"), [sym("=="), sym("tg"), 3], [sym("tailcall"), "rt_w1d_fmt_sym", sym("x")]]
        if al_truthy(caps.get("uses-syms"))
        else [sym("set!"), sym("tg"), sym("tg")]
    )
    slc_arm = (
        [sym("if"), [sym("=="), sym("sub"), 200], [sym("tailcall"), "rt_w1d_quote_bytes", sym("x"), 1]]
        if al_truthy(caps.get("has-slice"))
        else noop
    )
    map_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-map", 168, "rt_d_fmt_map_pfx", 8)
    i64v_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-i64v", 136, "rt_d_fmt_i64v_pfx", 8)
    f64v_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-f64v", 56, "rt_d_fmt_f64v_pfx", 8)
    f32v_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-f32v", 88, "rt_d_fmt_f32v_pfx", 8)
    i32v_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-i32v", 184, "rt_d_fmt_i32v_pfx", 8)
    u8v_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-u8v", 248, "rt_d_fmt_u8v_pfx", 8)
    pid_arm = (
        [
            sym("if"),
            [sym("=="), sym("sub"), 72],
            [
                sym("let*"),
                [
                    [sym("pv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8]],
                    [sym("ns"), sym("val"), [sym("call"), "rt_w1d_u64_to_str", [sym("shr"), sym("pv"), 32]]],
                    [sym("ls"), sym("val"), [sym("call"), "rt_w1d_u64_to_str", [sym("and"), sym("pv"), 4294967295]]],
                    [
                        sym("s1"),
                        sym("val"),
                        [sym("call"), "rt_str_append2", [sym("data"), "rt_d_fmt_pid_pfx"], sym("ns")]
                    ],
                    [sym("s2"), sym("val"), [sym("call"), "rt_str_append2", sym("s1"), [sym("data"), "rt_d_fmt_dotch"]]],
                    [sym("s3"), sym("val"), [sym("call"), "rt_str_append2", sym("s2"), sym("ls")]]
                ],
                [sym("tailcall"), "rt_str_append2", sym("s3"), [sym("data"), "rt_d_fmt_gt"]]
            ]
        ]
        if al_truthy(caps.get("has-pid"))
        else noop
    )
    eb_arm = xa_be_wasm_diet_fmt_tag_arm(caps, "has-ext-bytes", 64, "rt_d_fmt_eb_pfx", 24)
    mb_arm = (
        [sym("if"), [sym("=="), sym("sub"), 96], [sym("ret"), [sym("data"), "rt_d_fmt_mb"]]]
        if al_truthy(caps.get("has-mut-bytes"))
        else noop
    )
    vec_arm = (
        [
            sym("if"),
            [sym("=="), sym("sub"), 104],
            [
                sym("let"),
                [
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8]],
                    [sym("rchunks"), sym("val"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_vec_open"], [None]]],
                    [sym("tot"), sym("i64"), 2],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("if"),
                        [sym(">"), sym("i"), 0],
                        [
                            sym("progn"),
                            [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_sp"], sym("rchunks")]],
                            [sym("set!"), sym("tot"), [sym("+"), sym("tot"), 1]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("el"),
                                sym("val"),
                                [
                                    sym("loadx"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("x")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            [sym("es"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("el")]]
                        ],
                        [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", sym("es"), sym("rchunks")]],
                        [
                            sym("set!"),
                            sym("tot"),
                            [
                                sym("+"),
                                sym("tot"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("es")], 2]], 8]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [
                    sym("set!"),
                    sym("rchunks"),
                    [sym("call"), "rt_b_cons", [sym("data"), "rt_d_rparen"], sym("rchunks")]
                ],
                [sym("tailcall"), "rt_w1d_join_rev_chunks", sym("rchunks"), [sym("+"), sym("tot"), 1]]
            ]
        ]
        if al_truthy(caps.get("has-vec"))
        else noop
    )
    raws_arm = (
        [
            sym("if"),
            [sym("or"), [sym("=="), sym("sub"), 120], [sym("=="), sym("sub"), 152]],
            [
                sym("let"),
                [
                    [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 8], 3]],
                    [sym("rchunks"), sym("val"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_vec_open"], [None]]],
                    [sym("tot"), sym("i64"), 2],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("if"),
                        [sym(">"), sym("i"), 0],
                        [
                            sym("progn"),
                            [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_sp"], sym("rchunks")]],
                            [sym("set!"), sym("tot"), [sym("+"), sym("tot"), 1]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("oc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("x")], 5]],
                            [
                                sym("el"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("i"), 0],
                                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("oc")], 8],
                                    (
                                        [
                                            sym("if"),
                                            [sym("=="), sym("sub"), 120],
                                            [
                                                sym("call"),
                                                "rt_f64_box",
                                                [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                                            ],
                                            [
                                                sym("call"),
                                                "rt_w1d_i64_to_val",
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                                            ]
                                        ]
                                        if (al_truthy(caps.get("has-f64s")) and (not (rt_set.get("rt_f64_box") is None)))
                                        else [
                                            sym("call"),
                                            "rt_w1d_i64_to_val",
                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                                        ]
                                    )
                                ]
                            ],
                            [sym("es"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("el")]]
                        ],
                        [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", sym("es"), sym("rchunks")]],
                        [
                            sym("set!"),
                            sym("tot"),
                            [
                                sym("+"),
                                sym("tot"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("es")], 2]], 8]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [
                    sym("set!"),
                    sym("rchunks"),
                    [sym("call"), "rt_b_cons", [sym("data"), "rt_d_rparen"], sym("rchunks")]
                ],
                [sym("tailcall"), "rt_w1d_join_rev_chunks", sym("rchunks"), [sym("+"), sym("tot"), 1]]
            ]
        ]
        if ((al_truthy(caps.get("has-f64s")) or al_truthy(caps.get("has-i64s"))) and
            (not (rt_set.get("rt_w1d_i64_to_val") is None)))
        else noop
    )
    return [
        sym("routine"),
        "rt_w1d_fmt_inner",
        [[sym("x"), sym("val")]],
        sym("->"),
        [sym("val")],
        [
            sym("let*"),
            [
                [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
            ],
            [sym("if"), [sym("=="), sym("w"), 7], [sym("ret"), [sym("data"), "rt_d_nil"]]],
            [
                sym("if"),
                [sym("=="), sym("w"), [sym("val->i64"), [sym("true")]]],
                [sym("ret"), [sym("data"), "rt_d_t"]]
            ],
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("tg"), 0], [sym("=="), sym("tg"), 6]],
                [sym("tailcall"), "rt_b_number_to_string", sym("x")]
            ],
            [sym("if"), [sym("=="), sym("tg"), 2], [sym("tailcall"), "rt_w1d_quote_bytes", sym("x"), 0]],
            sym_arm,
            [sym("if"), [sym("=="), sym("tg"), 4], [sym("ret"), [sym("data"), "rt_d_clo_str"]]],
            [sym("if"), [sym("=="), sym("tg"), 1], [sym("tailcall"), "rt_w1d_fmt_list", sym("x")]],
            [
                sym("if"),
                [sym("=="), sym("tg"), 5],
                [
                    sym("let*"),
                    [
                        [sym("op_i"), sym("i64"), [sym("-"), sym("w"), 5]],
                        [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 0]],
                        [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]]
                    ],
                    f64_arm,
                    slc_arm,
                    map_arm,
                    i64v_arm,
                    f64v_arm,
                    f32v_arm,
                    i32v_arm,
                    u8v_arm,
                    [sym("if"), [sym("=="), sym("sub"), 176], [sym("ret"), [sym("data"), "rt_d_fmt_fut"]]],
                    eb_arm,
                    mb_arm,
                    pid_arm,
                    vec_arm,
                    raws_arm
                ]
            ],
            [sym("ret"), [sym("data"), "rt_d_obj_str"]]
        ]
    ]

# Build one zero-float stub routine `(a val) (b val) -> val` raising `rt_err_not_num`.
# local
def xa_be_wasm_diet_no_f64_one(nm):
    return [
        sym("routine"),
        nm,
        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [sym("call-void"), "rt_err_not_num"],
        [sym("ret"), [None]]
    ]

# Zero-float stubs for `rt_b_f64_{add,sub,mul,div}` when `has-f64` is provably false.
# local
def xa_be_wasm_diet_no_f64_arith(rt_set):
    r0 = (
        [xa_be_wasm_diet_no_f64_one("rt_b_f64_div")]
        if (not (rt_set.get("rt_b_f64_div") is None))
        else None
    )
    r1 = (
        cons(xa_be_wasm_diet_no_f64_one("rt_b_f64_mul"), r0)
        if (not (rt_set.get("rt_b_f64_mul") is None))
        else r0
    )
    r2 = (
        cons(xa_be_wasm_diet_no_f64_one("rt_b_f64_sub"), r1)
        if (not (rt_set.get("rt_b_f64_sub") is None))
        else r1
    )
    if (not (rt_set.get("rt_b_f64_add") is None)):
        return cons(xa_be_wasm_diet_no_f64_one("rt_b_f64_add"), r2)
    else:
        return r2

# Compact HAMT map entrypoints delegating to the generic `rt_w1d_map_put_slow` / `rt_w1d_map_find_slow` routines,
# dropping ~16 KiB of duplicated 2-level unrolled native-x64 HAMT specializations while keeping exact semantics.
# local
def xa_be_wasm_diet_hamt_routines(rt_set):
    has_err = al_bool((not (rt_set.get("rt_w1d_err_not_map_val") is None)))
    p0 = (
        [
            [
                sym("routine"),
                "rt_w1d_map_put_unchecked",
                [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
            ],
            [
                sym("routine"),
                "rt_b_map_put",
                [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("val->i64"), sym("m")]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("w"), 7], 5],
                            [
                                sym("!="),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                                168
                            ]
                        ],
                        [sym("tailcall"), "rt_w1d_err_not_map_val"]
                    ],
                    [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
                ]
            ],
            [
                sym("routine"),
                "rt_fbip_map_put",
                [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [sym("tailcall"), "rt_b_map_put", sym("m"), sym("k"), sym("v")]
            ]
        ]
        if (al_truthy(has_err) and (not (rt_set.get("rt_w1d_map_put_slow") is None)))
        else None
    )
    g0 = (
        [
            [
                sym("routine"),
                "rt_b_map_get_raw",
                [[sym("m"), sym("val")], [sym("k"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [
                        [
                            sym("r"),
                            sym("val"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11]
                        ]
                    ],
                    [sym("if"), [sym("=="), [sym("val->i64"), sym("r")], 7], [sym("ret"), [None]]],
                    [sym("tailcall"), "rt_w1d_map_find_slow", sym("r"), sym("k"), 1]
                ]
            ],
            [
                sym("routine"),
                "rt_b_map_has_raw",
                [[sym("m"), sym("val")], [sym("k"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [
                        [
                            sym("r"),
                            sym("val"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11]
                        ]
                    ],
                    [sym("if"), [sym("=="), [sym("val->i64"), sym("r")], 7], [sym("ret"), [None]]],
                    [sym("tailcall"), "rt_w1d_map_find_slow", sym("r"), sym("k"), 2]
                ]
            ],
            [
                sym("routine"),
                "rt_b_map_get",
                [[sym("m"), sym("val")], [sym("k"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("val->i64"), sym("m")]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("w"), 7], 5],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 248], 168]
                        ],
                        [sym("tailcall"), "rt_w1d_err_not_map_val"]
                    ],
                    [sym("tailcall"), "rt_b_map_get_raw", sym("m"), sym("k")]
                ]
            ],
            [
                sym("routine"),
                "rt_b_map_has",
                [[sym("m"), sym("val")], [sym("k"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("val->i64"), sym("m")]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("w"), 7], 5],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 248], 168]
                        ],
                        [sym("tailcall"), "rt_w1d_err_not_map_val"]
                    ],
                    [sym("tailcall"), "rt_b_map_has_raw", sym("m"), sym("k")]
                ]
            ]
        ]
        if (al_truthy(has_err) and (not (rt_set.get("rt_w1d_map_find_slow") is None)))
        else None
    )
    return xa_append_fast(p0, g0)

# Build one typed-vector comparison arm for `rt_w1d_key_cmp_atom` (gated on `cap-k` in `caps`).
# local
def xa_be_wasm_diet_cmp_vec_arm(caps, cap_k, rank, step):
    if (not al_truthy(caps.get(cap_k))):
        return [sym("set!"), sym("ra"), sym("ra")]
    else:
        return [
            sym("if"),
            [sym("=="), sym("ra"), rank],
            [
                sym("let*"),
                [
                    [sym("oa"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5]]],
                    [sym("ob"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b")], 5]]],
                    [sym("la"), sym("i64"), [sym("load"), sym("i64"), sym("oa"), 8]],
                    [sym("lb"), sym("i64"), [sym("load"), sym("i64"), sym("ob"), 8]]
                ],
                [sym("if"), [sym("<"), sym("la"), sym("lb")], [sym("ret"), -1]],
                [sym("if"), [sym(">"), sym("la"), sym("lb")], [sym("ret"), 1]],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("la")],
                        step,
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ]

# Subtype-pruned `rt_w1d_key_cmp_atom` omitting unconstructible vector/slice/float/symbol arms and avoiding `rt_b_str`
# on rank-10 atoms when `has-pid` is false (`#<fn>` < `#<future>` < `#<obj>` matches `rt_b_str` order exactly).
# local
def xa_be_wasm_diet_key_cmp_atom_routine(caps):
    noop = [sym("set!"), sym("ra"), sym("ra")]
    return [
        sym("routine"),
        "rt_w1d_key_cmp_atom",
        [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("ra"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("if"), [sym("=="), sym("ra"), 0], [sym("tailcall"), "rt_w1d_cmp_num", sym("a"), sym("b")]],
        (
            [
                sym("if"),
                [sym("=="), sym("ra"), 1],
                [
                    sym("tailcall"),
                    "rt_w1d_cmp_f64",
                    [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5]], 8],
                    [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b")], 5]], 8]
                ]
            ]
            if al_truthy(caps.get("has-f64"))
            else noop
        ),
        [sym("if"), [sym("=="), sym("ra"), 2], [sym("tailcall"), "rt_w1d_cmp_str", sym("a"), sym("b")]],
        (
            [
                sym("if"),
                [sym("=="), sym("ra"), 3],
                [
                    sym("let"),
                    [
                        [sym("sa"), sym("val"), [sym("call"), "rt_b_symbol_to_string", sym("a")]],
                        [sym("sb"), sym("val"), [sym("call"), "rt_b_symbol_to_string", sym("b")]]
                    ],
                    [sym("tailcall"), "rt_w1d_cmp_str", sym("sa"), sym("sb")]
                ]
            ]
            if al_truthy(caps.get("uses-syms"))
            else noop
        ),
        [sym("if"), [sym("=="), sym("ra"), 4], [sym("ret"), 0]],
        (
            [
                sym("if"),
                [sym("=="), sym("ra"), 8],
                [
                    sym("let*"),
                    [
                        [sym("oa"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5]]],
                        [sym("ob"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b")], 5]]],
                        [sym("sa"), sym("val"), [sym("load"), sym("val"), sym("oa"), 8]],
                        [sym("sb"), sym("val"), [sym("load"), sym("val"), sym("ob"), 8]]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1d_cmp_bytes",
                        [
                            sym("+"),
                            [sym("-"), [sym("val->i64"), sym("sa")], 2],
                            [sym("+"), 16, [sym("load"), sym("i64"), sym("oa"), 16]]
                        ],
                        [sym("load"), sym("i64"), sym("oa"), 24],
                        [
                            sym("+"),
                            [sym("-"), [sym("val->i64"), sym("sb")], 2],
                            [sym("+"), 16, [sym("load"), sym("i64"), sym("ob"), 16]]
                        ],
                        [sym("load"), sym("i64"), sym("ob"), 24]
                    ]
                ]
            ]
            if al_truthy(caps.get("has-slice"))
            else noop
        ),
        xa_be_wasm_diet_cmp_vec_arm(caps, "has-i64v", 9, [
            sym("let"),
            [
                [sym("va"), sym("i64"), [sym("loadx"), sym("i64"), sym("oa"), sym("i"), 8, 16]],
                [sym("vb"), sym("i64"), [sym("loadx"), sym("i64"), sym("ob"), sym("i"), 8, 16]]
            ],
            [sym("if"), [sym("<"), sym("va"), sym("vb")], [sym("ret"), -1]],
            [sym("if"), [sym(">"), sym("va"), sym("vb")], [sym("ret"), 1]]
        ]),
        xa_be_wasm_diet_cmp_vec_arm(caps, "has-f64v", 11, [
            sym("let"),
            [
                [
                    sym("cf"),
                    sym("i64"),
                    [
                        sym("call"),
                        "rt_w1d_cmp_f64",
                        [sym("loadx"), sym("f64"), sym("oa"), sym("i"), 8, 16],
                        [sym("loadx"), sym("f64"), sym("ob"), sym("i"), 8, 16]
                    ]
                ]
            ],
            [sym("if"), [sym("!="), sym("cf"), 0], [sym("ret"), sym("cf")]]
        ]),
        xa_be_wasm_diet_cmp_vec_arm(caps, "has-f32v", 12, [
            sym("let"),
            [
                [
                    sym("cf"),
                    sym("i64"),
                    [
                        sym("call"),
                        "rt_w1d_cmp_f64",
                        [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("oa"), sym("i"), 4, 16]],
                        [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("ob"), sym("i"), 4, 16]]
                    ]
                ]
            ],
            [sym("if"), [sym("!="), sym("cf"), 0], [sym("ret"), sym("cf")]]
        ]),
        xa_be_wasm_diet_cmp_vec_arm(caps, "has-i32v", 13, [
            sym("let"),
            [
                [
                    sym("va"),
                    sym("i64"),
                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("oa"), sym("i"), 4, 16]]
                ],
                [
                    sym("vb"),
                    sym("i64"),
                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ob"), sym("i"), 4, 16]]
                ]
            ],
            [sym("if"), [sym("<"), sym("va"), sym("vb")], [sym("ret"), -1]],
            [sym("if"), [sym(">"), sym("va"), sym("vb")], [sym("ret"), 1]]
        ]),
        xa_be_wasm_diet_cmp_vec_arm(caps, "has-u8v", 14, [
            sym("let"),
            [
                [
                    sym("va"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("oa"), sym("i"), 1, 16]]
                ],
                [
                    sym("vb"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("ob"), sym("i"), 1, 16]]
                ]
            ],
            [sym("if"), [sym("<"), sym("va"), sym("vb")], [sym("ret"), -1]],
            [sym("if"), [sym(">"), sym("va"), sym("vb")], [sym("ret"), 1]]
        ]),
        (
            [
                sym("let*"),
                [
                    [sym("sa"), sym("val"), [sym("call"), "rt_b_str", sym("a")]],
                    [sym("sb"), sym("val"), [sym("call"), "rt_b_str", sym("b")]]
                ],
                [sym("tailcall"), "rt_w1d_cmp_str", sym("sa"), sym("sb")]
            ]
            if al_truthy(caps.get("has-pid"))
            else [
                sym("let*"),
                [
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
                    [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7]],
                    [sym("tb"), sym("i64"), [sym("and"), sym("wb"), 7]],
                    [
                        sym("ka"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("ta"), 4],
                            0,
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("ta"), 5],
                                    [
                                        sym("=="),
                                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5]], 0], 248],
                                        176
                                    ]
                                ],
                                1,
                                2
                            ]
                        ]
                    ],
                    [
                        sym("kb"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("tb"), 4],
                            0,
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("tb"), 5],
                                    [
                                        sym("=="),
                                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5]], 0], 248],
                                        176
                                    ]
                                ],
                                1,
                                2
                            ]
                        ]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("<"), sym("ka"), sym("kb")],
                        -1,
                        [sym("if"), [sym(">"), sym("ka"), sym("kb")], 1, 0]
                    ]
                ]
            ]
        )
    ]

# Compact Wasm32 f32 dot/sum kernels without software FMA, preserving exact 16-acc tiled reduction parity for m >= 8.
# Exact IEEE-754 parity: f32->f64(a)*f32->f64(b) has at most 48 significand bits (exact in f64), so fadd(fmul) == fma.
# local
def xa_be_wasm_diet_f32_dot_routines():
    return [
        [
            sym("routine"),
            "rt_w1d_f32_red_chunk",
            [
                [sym("a"), sym("val")],
                [sym("b"), sym("val")],
                [sym("start"), sym("i64")],
                [sym("m"), sym("i64")],
                [sym("has_avx"), sym("i64")],
                [sym("dot"), sym("i64")]
            ],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("pa"),
                        sym("ptr"),
                        [
                            sym("i64->ptr"),
                            [
                                sym("+"),
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("a")], 5], 16],
                                [sym("shl"), sym("start"), 2]
                            ]
                        ]
                    ],
                    [
                        sym("pb"),
                        sym("ptr"),
                        [
                            sym("i64->ptr"),
                            [
                                sym("+"),
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("b")], 5], 16],
                                [sym("shl"), sym("start"), 2]
                            ]
                        ]
                    ],
                    [sym("k"), sym("i64"), 0],
                    [sym("acc"), sym("f64"), [sym("f"), 0.0]]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("m"), 8],
                    [
                        sym("let"),
                        [
                            [sym("ys"), sym("ptr"), [sym("alloca"), 128]],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16]],
                            [sym("j"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), 16],
                            [sym("storex"), sym("i64"), sym("ys"), sym("j"), 8, 0, 0],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [sym("set!"), sym("j"), 0],
                            [
                                sym("if"),
                                [sym("!="), sym("dot"), 0],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), 16],
                                    [
                                        sym("storex"),
                                        sym("f64"),
                                        sym("ys"),
                                        sym("j"),
                                        8,
                                        0,
                                        [
                                            sym("fadd"),
                                            [
                                                sym("fmul"),
                                                [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pa"), sym("j"), 4, 0]],
                                                [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pb"), sym("j"), 4, 0]]
                                            ],
                                            [sym("loadx"), sym("f64"), sym("ys"), sym("j"), 8, 0]
                                        ]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), 16],
                                    [
                                        sym("storex"),
                                        sym("f64"),
                                        sym("ys"),
                                        sym("j"),
                                        8,
                                        0,
                                        [
                                            sym("fadd"),
                                            [sym("loadx"), sym("f64"), sym("ys"), sym("j"), 8, 0],
                                            [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pa"), sym("j"), 4, 0]]
                                        ]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ]
                            ],
                            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64]],
                            [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("y0"),
                                    sym("f64"),
                                    [
                                        sym("fadd"),
                                        [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 0], [sym("load"), sym("f64"), sym("ys"), 32]],
                                        [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 64], [sym("load"), sym("f64"), sym("ys"), 96]]
                                    ]
                                ],
                                [
                                    sym("y1"),
                                    sym("f64"),
                                    [
                                        sym("fadd"),
                                        [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 8], [sym("load"), sym("f64"), sym("ys"), 40]],
                                        [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 72], [sym("load"), sym("f64"), sym("ys"), 104]]
                                    ]
                                ],
                                [
                                    sym("y2"),
                                    sym("f64"),
                                    [
                                        sym("fadd"),
                                        [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 16], [sym("load"), sym("f64"), sym("ys"), 48]],
                                        [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 80], [sym("load"), sym("f64"), sym("ys"), 112]]
                                    ]
                                ],
                                [
                                    sym("y3"),
                                    sym("f64"),
                                    [
                                        sym("fadd"),
                                        [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 24], [sym("load"), sym("f64"), sym("ys"), 56]],
                                        [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 88], [sym("load"), sym("f64"), sym("ys"), 120]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("dot"), 0],
                                [
                                    sym("while"),
                                    [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                                    [
                                        sym("set!"),
                                        sym("y0"),
                                        [
                                            sym("fadd"),
                                            [
                                                sym("fmul"),
                                                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0]],
                                                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0]]
                                            ],
                                            sym("y0")
                                        ]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("y1"),
                                        [
                                            sym("fadd"),
                                            [
                                                sym("fmul"),
                                                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 4]],
                                                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 4]]
                                            ],
                                            sym("y1")
                                        ]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("y2"),
                                        [
                                            sym("fadd"),
                                            [
                                                sym("fmul"),
                                                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 8]],
                                                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 8]]
                                            ],
                                            sym("y2")
                                        ]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("y3"),
                                        [
                                            sym("fadd"),
                                            [
                                                sym("fmul"),
                                                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 12]],
                                                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 12]]
                                            ],
                                            sym("y3")
                                        ]
                                    ],
                                    [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 16]],
                                    [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 16]],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                                    [
                                        sym("set!"),
                                        sym("y0"),
                                        [sym("fadd"), sym("y0"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0]]]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("y1"),
                                        [sym("fadd"), sym("y1"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 4]]]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("y2"),
                                        [sym("fadd"), sym("y2"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 8]]]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("y3"),
                                        [sym("fadd"), sym("y3"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 12]]]
                                    ],
                                    [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 16]],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("acc"),
                                [
                                    sym("fadd"),
                                    [sym("fadd"), [sym("fadd"), [sym("fadd"), sym("acc"), sym("y0")], sym("y1")], sym("y2")],
                                    sym("y3")
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("dot"), 0],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("m")],
                        [
                            sym("set!"),
                            sym("acc"),
                            [
                                sym("fadd"),
                                sym("acc"),
                                [
                                    sym("fmul"),
                                    [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0]],
                                    [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4]],
                        [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4]],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("m")],
                        [
                            sym("set!"),
                            sym("acc"),
                            [sym("fadd"), sym("acc"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0]]]
                        ],
                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4]],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ]
                ],
                [sym("ret"), sym("acc")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_f32_dot32_sc",
            [[sym("qp"), sym("i64")], [sym("rp"), sym("i64")], [sym("dim"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("acc"), sym("ptr"), [sym("alloca"), 128]],
                    [sym("pq"), sym("ptr"), [sym("i64->ptr"), sym("qp")]],
                    [sym("pr"), sym("ptr"), [sym("i64->ptr"), sym("rp")]],
                    [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16]],
                    [sym("j"), sym("i64"), 0],
                    [sym("k"), sym("i64"), 0],
                    [sym("d"), sym("f64"), [sym("f"), 0.0]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("j"), 16],
                    [sym("storex"), sym("f64"), sym("acc"), sym("j"), 8, 0, [sym("f"), 0.0]],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("k"), sym("lim16")],
                    [sym("set!"), sym("j"), 0],
                    [
                        sym("while"),
                        [sym("<"), sym("j"), 16],
                        [
                            sym("storex"),
                            sym("f64"),
                            sym("acc"),
                            sym("j"),
                            8,
                            0,
                            [
                                sym("f32->f64"),
                                [
                                    sym("f64->f32"),
                                    [
                                        sym("fadd"),
                                        [
                                            sym("fmul"),
                                            [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pq"), sym("j"), 4, 0]],
                                            [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pr"), sym("j"), 4, 0]]
                                        ],
                                        [sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8, 0]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                    ],
                    [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 64]],
                    [sym("set!"), sym("pr"), [sym("ptr+"), sym("pr"), 64]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                ],
                [
                    sym("if"),
                    [sym("<="), [sym("+"), sym("k"), 8], sym("dim")],
                    [
                        sym("progn"),
                        [sym("set!"), sym("j"), 0],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), 8],
                            [
                                sym("storex"),
                                sym("f64"),
                                sym("acc"),
                                sym("j"),
                                8,
                                0,
                                [
                                    sym("f32->f64"),
                                    [
                                        sym("f64->f32"),
                                        [
                                            sym("fadd"),
                                            [
                                                sym("fmul"),
                                                [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pq"), sym("j"), 4, 0]],
                                                [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pr"), sym("j"), 4, 0]]
                                            ],
                                            [sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8, 0]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ],
                        [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 32]],
                        [sym("set!"), sym("pr"), [sym("ptr+"), sym("pr"), 32]],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                    ]
                ],
                [sym("set!"), sym("j"), 0],
                [
                    sym("while"),
                    [sym("<"), sym("j"), 8],
                    [
                        sym("storex"),
                        sym("f64"),
                        sym("acc"),
                        sym("j"),
                        8,
                        0,
                        [
                            sym("f32->f64"),
                            [
                                sym("f64->f32"),
                                [
                                    sym("fadd"),
                                    [sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8, 0],
                                    [sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8, 64]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ],
                [
                    sym("set!"),
                    sym("d"),
                    [
                        sym("fadd"),
                        [
                            sym("fadd"),
                            [sym("fadd"), [sym("load"), sym("f64"), sym("acc"), 0], [sym("load"), sym("f64"), sym("acc"), 32]],
                            [sym("fadd"), [sym("load"), sym("f64"), sym("acc"), 16], [sym("load"), sym("f64"), sym("acc"), 48]]
                        ],
                        [
                            sym("fadd"),
                            [sym("fadd"), [sym("load"), sym("f64"), sym("acc"), 8], [sym("load"), sym("f64"), sym("acc"), 40]],
                            [sym("fadd"), [sym("load"), sym("f64"), sym("acc"), 24], [sym("load"), sym("f64"), sym("acc"), 56]]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("k"), sym("dim")],
                    [
                        sym("set!"),
                        sym("d"),
                        [
                            sym("fadd"),
                            sym("d"),
                            [
                                sym("fmul"),
                                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pq"), 0]],
                                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pr"), 0]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 4]],
                    [sym("set!"), sym("pr"), [sym("ptr+"), sym("pr"), 4]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                ],
                [sym("ret"), sym("d")]
            ]
        ]
    ]

# Compact multi-block Wasm32 SHA-256 compressor (4x-unrolled rotr32 fused schedule, single exit wbuf wipe).
# local
def xa_be_wasm_diet_compact_sha256_routine():
    stvars = [sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f"), sym("g"), sym("h")]
    r0_3 = xa_air_rt_w1d_sha_rounds_loop(0, 4, None, stvars, None)
    r_sched4 = xa_air_rt_w1d_sha_rounds_loop(0, 4, True, stvars, None)
    swap4 = [
        sym("let"),
        [
            [sym("ta"), sym("i64"), sym("a")],
            [sym("tb"), sym("i64"), sym("b")],
            [sym("tc"), sym("i64"), sym("c")],
            [sym("td"), sym("i64"), sym("d")]
        ],
        [sym("set!"), sym("a"), sym("e")],
        [sym("set!"), sym("b"), sym("f")],
        [sym("set!"), sym("c"), sym("g")],
        [sym("set!"), sym("d"), sym("h")],
        [sym("set!"), sym("e"), sym("ta")],
        [sym("set!"), sym("f"), sym("tb")],
        [sym("set!"), sym("g"), sym("tc")],
        [sym("set!"), sym("h"), sym("td")]
    ]
    return [
        [
            sym("routine"),
            "rt_w1d_sha256_blocks_scalar",
            [[sym("st"), sym("ptr")], [sym("blk"), sym("i64")], [sym("nblks"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("<="), sym("nblks"), 0], [sym("ret")]],
            [
                sym("let"),
                [
                    [sym("wbuf"), sym("ptr"), [sym("alloca"), 256]],
                    [sym("kbase"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_k64"]]]],
                    [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("blk")]],
                    [sym("nrem"), sym("i64"), sym("nblks")],
                    [sym("h0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 0]]],
                    [sym("h1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 4]]],
                    [sym("h2"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 8]]],
                    [sym("h3"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 12]]],
                    [sym("h4"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 16]]],
                    [sym("h5"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 20]]],
                    [sym("h6"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 24]]],
                    [sym("h7"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 28]]]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("nrem"), 0],
                    [
                        sym("let"),
                        [
                            [sym("kptr"), sym("ptr"), sym("kbase")],
                            [sym("wp"), sym("ptr"), sym("wbuf")],
                            [sym("a"), sym("i64"), sym("h0")],
                            [sym("b"), sym("i64"), sym("h1")],
                            [sym("c"), sym("i64"), sym("h2")],
                            [sym("d"), sym("i64"), sym("h3")],
                            [sym("e"), sym("i64"), sym("h4")],
                            [sym("f"), sym("i64"), sym("h5")],
                            [sym("g"), sym("i64"), sym("h6")],
                            [sym("h"), sym("i64"), sym("h7")],
                            [sym("rem"), sym("i64"), 4]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("while"),
                                [sym(">"), sym("rem"), 0],
                                [
                                    sym("progn"),
                                    cons(
                                        sym("let"),
                                        cons(
                                            [
                                                [sym("q01"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("bp"), 0]]],
                                                [sym("q23"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("bp"), 8]]]
                                            ],
                                            r0_3
                                        )
                                    ),
                                    swap4,
                                    [sym("set!"), sym("bp"), [sym("ptr+"), sym("bp"), 16]],
                                    [sym("set!"), sym("wp"), [sym("ptr+"), sym("wp"), 16]],
                                    [sym("set!"), sym("kptr"), [sym("ptr+"), sym("kptr"), 32]],
                                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1]]
                                ]
                            ],
                            [sym("set!"), sym("rem"), 12],
                            [
                                sym("while"),
                                [sym(">"), sym("rem"), 0],
                                cons(
                                    sym("progn"),
                                    append(
                                        r_sched4,
                                        [
                                            swap4,
                                            [sym("set!"), sym("wp"), [sym("ptr+"), sym("wp"), 16]],
                                            [sym("set!"), sym("kptr"), [sym("ptr+"), sym("kptr"), 32]],
                                            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1]]
                                        ]
                                    )
                                )
                            ],
                            [sym("set!"), sym("h0"), [sym("+"), sym("h0"), sym("a")]],
                            [sym("set!"), sym("h1"), [sym("+"), sym("h1"), sym("b")]],
                            [sym("set!"), sym("h2"), [sym("+"), sym("h2"), sym("c")]],
                            [sym("set!"), sym("h3"), [sym("+"), sym("h3"), sym("d")]],
                            [sym("set!"), sym("h4"), [sym("+"), sym("h4"), sym("e")]],
                            [sym("set!"), sym("h5"), [sym("+"), sym("h5"), sym("f")]],
                            [sym("set!"), sym("h6"), [sym("+"), sym("h6"), sym("g")]],
                            [sym("set!"), sym("h7"), [sym("+"), sym("h7"), sym("h")]],
                            [sym("set!"), sym("nrem"), [sym("-"), sym("nrem"), 1]]
                        ]
                    ]
                ],
                [sym("store"), sym("i32"), sym("st"), 0, [sym("trunc"), sym("i32"), sym("h0")]],
                [sym("store"), sym("i32"), sym("st"), 4, [sym("trunc"), sym("i32"), sym("h1")]],
                [sym("store"), sym("i32"), sym("st"), 8, [sym("trunc"), sym("i32"), sym("h2")]],
                [sym("store"), sym("i32"), sym("st"), 12, [sym("trunc"), sym("i32"), sym("h3")]],
                [sym("store"), sym("i32"), sym("st"), 16, [sym("trunc"), sym("i32"), sym("h4")]],
                [sym("store"), sym("i32"), sym("st"), 20, [sym("trunc"), sym("i32"), sym("h5")]],
                [sym("store"), sym("i32"), sym("st"), 24, [sym("trunc"), sym("i32"), sym("h6")]],
                [sym("store"), sym("i32"), sym("st"), 28, [sym("trunc"), sym("i32"), sym("h7")]],
                [
                    sym("let"),
                    [[sym("wbase"), sym("i64"), [sym("ptr->i64"), sym("wbuf")]], [sym("wi"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("wi"), 256],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wbase"), sym("wi")]], 0, 0],
                        [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 8]]
                    ]
                ],
                [sym("fence")],
                [sym("ret")]
            ]
        ]
    ]

# Compact Wasm32 `rt_w1d_heap_down_max` and `rt_b_bytes_concat` under `--wasm-compact`.
# local
def xa_be_wasm_diet_compact_heap_routines():
    return [
        [
            sym("routine"),
            "rt_wasm_pair_lt",
            [[sym("k1"), sym("f64")], [sym("p1"), sym("f64")], [sym("k2"), sym("f64")], [sym("p2"), sym("f64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("f<"), sym("k1"), sym("k2")], [sym("ret"), 1]],
            [sym("if"), [sym("f<"), sym("k2"), sym("k1")], [sym("ret"), 0]],
            [
                sym("let*"),
                [
                    [
                        sym("a"),
                        sym("i64"),
                        [
                            sym("select"),
                            [sym("f-ord"), sym("k1"), sym("k1")],
                            [sym("f64->bits"), sym("k1")],
                            9223372036854775807
                        ]
                    ],
                    [
                        sym("b"),
                        sym("i64"),
                        [
                            sym("select"),
                            [sym("f-ord"), sym("k2"), sym("k2")],
                            [sym("f64->bits"), sym("k2")],
                            9223372036854775807
                        ]
                    ]
                ],
                [sym("set!"), sym("a"), [sym("xor"), sym("a"), [sym("shr"), [sym("sar"), sym("a"), 63], 1]]],
                [sym("set!"), sym("b"), [sym("xor"), sym("b"), [sym("shr"), [sym("sar"), sym("b"), 63], 1]]],
                [
                    sym("if"),
                    [sym("!="), sym("a"), sym("b")],
                    [sym("ret"), [sym("select"), [sym("<"), sym("a"), sym("b")], 1, 0]]
                ],
                [
                    sym("set!"),
                    sym("a"),
                    [
                        sym("select"),
                        [sym("f-ord"), sym("p1"), sym("p1")],
                        [sym("f64->bits"), sym("p1")],
                        9223372036854775807
                    ]
                ],
                [
                    sym("set!"),
                    sym("b"),
                    [
                        sym("select"),
                        [sym("f-ord"), sym("p2"), sym("p2")],
                        [sym("f64->bits"), sym("p2")],
                        9223372036854775807
                    ]
                ],
                [sym("set!"), sym("a"), [sym("xor"), sym("a"), [sym("shr"), [sym("sar"), sym("a"), 63], 1]]],
                [sym("set!"), sym("b"), [sym("xor"), sym("b"), [sym("shr"), [sym("sar"), sym("b"), 63], 1]]],
                [
                    sym("if"),
                    [sym("!="), sym("a"), sym("b")],
                    [sym("ret"), [sym("select"), [sym("<"), sym("a"), sym("b")], 1, 0]]
                ],
                [sym("set!"), sym("a"), [sym("f64->bits"), sym("k1")]],
                [sym("set!"), sym("b"), [sym("f64->bits"), sym("k2")]],
                [
                    sym("if"),
                    [sym("!="), sym("a"), sym("b")],
                    [sym("ret"), [sym("select"), [sym("<"), sym("a"), sym("b")], 1, 0]]
                ],
                [
                    sym("ret"),
                    [sym("select"), [sym("<"), [sym("f64->bits"), sym("p1")], [sym("f64->bits"), sym("p2")]], 1, 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_heap_down_max",
            [
                [sym("h"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("i"), sym("i64")],
                [sym("key"), sym("f64")],
                [sym("pay"), sym("f64")],
                [sym("e"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("pe"), sym("i64"), [sym("+"), sym("h"), [sym("shl"), sym("n"), 4]]],
                    [sym("dh"), sym("i64"), [sym("-"), 16, sym("h")]],
                    [sym("pj"), sym("i64"), [sym("+"), sym("h"), [sym("shl"), sym("i"), 4]]],
                    [sym("pl"), sym("i64"), [sym("+"), [sym("+"), sym("pj"), sym("pj")], sym("dh")]],
                    [sym("x"), sym("f64"), sym("key")],
                    [sym("y"), sym("f64"), sym("pay")],
                    [sym("left"), sym("i64"), sym("e")]
                ],
                [
                    sym("while"),
                    [sym(">="), sym("left"), 0],
                    [
                        sym("while"),
                        [sym("u<"), sym("pl"), sym("pe")],
                        [
                            sym("let"),
                            [[sym("pc"), sym("i64"), sym("pl")]],
                            [
                                sym("if"),
                                [sym("u<"), [sym("+"), sym("pl"), 16], sym("pe")],
                                [
                                    sym("if"),
                                    [
                                        sym("!="),
                                        [
                                            sym("call"),
                                            "rt_wasm_pair_lt",
                                            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 0],
                                            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 8],
                                            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 16],
                                            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 24]
                                        ],
                                        0
                                    ],
                                    [sym("set!"), sym("pc"), [sym("+"), sym("pl"), 16]]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("ck"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pc")], 0]],
                                    [sym("cp"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pc")], 8]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("call"), "rt_wasm_pair_lt", sym("x"), sym("y"), sym("ck"), sym("cp")], 0],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 0, sym("ck")],
                                        [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 8, sym("cp")],
                                        [sym("set!"), sym("pj"), sym("pc")],
                                        [sym("set!"), sym("pl"), [sym("+"), [sym("+"), sym("pc"), sym("pc")], sym("dh")]]
                                    ],
                                    [sym("set!"), sym("pl"), sym("pe")]
                                ]
                            ]
                        ]
                    ],
                    [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 0, sym("x")],
                    [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 8, sym("y")],
                    [sym("set!"), sym("left"), [sym("-"), sym("left"), 1]],
                    [
                        sym("if"),
                        [sym(">="), sym("left"), 0],
                        [
                            sym("progn"),
                            [sym("set!"), sym("pe"), [sym("-"), sym("pe"), 16]],
                            [sym("set!"), sym("pj"), [sym("-"), 16, sym("dh")]],
                            [sym("set!"), sym("x"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pe")], 0]],
                            [sym("set!"), sym("y"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pe")], 8]],
                            [
                                sym("store"),
                                sym("f64"),
                                [sym("i64->ptr"), sym("pe")],
                                0,
                                [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], 0]
                            ],
                            [
                                sym("store"),
                                sym("f64"),
                                [sym("i64->ptr"), sym("pe")],
                                8,
                                [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], 8]
                            ],
                            [sym("set!"), sym("pl"), [sym("+"), sym("pj"), 16]]
                        ]
                    ]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_concat",
            [[sym("lst"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("cur"), sym("i64"), [sym("val->i64"), sym("lst")]], [sym("tot"), sym("i64"), 0]],
                [
                    sym("if"),
                    [sym("=="), sym("cur"), 7],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]], 0]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("cur"), 7], 1],
                    [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1]], 16], 7],
                    [
                        sym("let"),
                        [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1]], 8]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("hd"), 7], 2],
                            [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                        ],
                        [sym("ret"), [sym("i64->val"), sym("hd")]]
                    ]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 7],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("cur"), 7], 1],
                        [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let"),
                        [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1]], 8]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("hd"), 7], 2],
                            [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("set!"),
                            sym("tot"),
                            [sym("+"), sym("tot"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("hd"), 2]], 8]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("tot"), 0],
                            [sym("progn"), [sym("call-void"), "rt_err_str_big_val"], [sym("ret"), [None]]]
                        ]
                    ],
                    [
                        sym("set!"),
                        sym("cur"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1]], 16]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tot"), 0],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]], 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot")]],
                        [sym("dp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                        [sym("c2"), sym("i64"), [sym("val->i64"), sym("lst")]]
                    ],
                    [
                        sym("while"),
                        [sym("!="), sym("c2"), 7],
                        [
                            sym("let*"),
                            [
                                [sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("c2"), 1]], 8]],
                                [sym("sl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("hd"), 2]], 8]]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("sl"), 0],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("dp")],
                                    [sym("i64->ptr"), [sym("+"), [sym("-"), sym("hd"), 2], 16]],
                                    sym("sl")
                                ]
                            ],
                            [sym("set!"), sym("dp"), [sym("+"), sym("dp"), sym("sl")]],
                            [sym("set!"), sym("c2"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("c2"), 1]], 16]]
                        ]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Build one `rt_alloc_vecK_wasm` routine form for `k` slots (`params` = `(a b ...)`).
# local
def xa_be_wasm_diet_mk_alloc_vec_rt(k, params):
    sz = al_wrap((16 + al_wrap((8 * k))))
    hdr = (al_wrap((sz << 8)) | 104)
    pds = xa_be_wasm_diet_val_params(params, None)
    sts = xa_be_wasm_diet_vec_stores(params, 16, None)
    return [
        sym("routine"),
        ("rt_alloc_vec" + (str(k) + "_wasm")),
        pds,
        sym("->"),
        [sym("val")],
        cons(
            sym("let*"),
            cons(
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sz]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                ],
                cons(
                    [sym("store"), sym("i64"), sym("pp"), 0, hdr],
                    cons(
                        [sym("store"), sym("i64"), sym("pp"), 8, k],
                        xa_append_fast(sts, [[sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]])
                    )
                )
            )
        )
    ]

# Wrap parameter symbol list `ps` into `((p val) ...)` declarations.
# local
def xa_be_wasm_diet_val_params(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_be_wasm_diet_val_params(tail(ps), cons([head(ps), sym("val")], acc))

# Emit `(store val pp off p)` forms for each symbol in `ps`.
# local
def xa_be_wasm_diet_vec_stores(ps, off, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_be_wasm_diet_vec_stores(tail(ps), al_wrap((off + 8)), cons([sym("store"), sym("val"), sym("pp"), off, head(ps)], acc))

# Build deduplicated `rt_tvec_set_<tag>_wasm` + `rt_b_<tag>_vec_set` + `rt_fbip_<tag>_vec_set` routines.
# local
def xa_be_wasm_diet_mk_tvec_set(tag, sub, err_fn, conv_ty, conv_fn, st_ty, stride, st_expr):
    wnm = ("rt_tvec_set_" + (tag + "_wasm"))
    return [
        [
            sym("routine"),
            wnm,
            [
                [sym("v"), sym("val")],
                [sym("idx"), sym("val")],
                [sym("val_v"), sym("val")],
                [sym("uniq"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("w"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                            sub
                        ]
                    ],
                    [sym("tailcall"), err_fn, sym("w")]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                [
                    sym("let"),
                    [
                        [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]]
                    ],
                    [sym("if"), [sym("<"), sym("i"), 0], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                    [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]],
                    [
                        sym("let*"),
                        [
                            [sym("cv"), conv_ty, [sym("call"), conv_fn, sym("val_v")]],
                            [
                                sym("c"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("uniq"), 0],
                                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                                        [sym("!="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("v")], 5]], 0]
                                    ],
                                    sym("v"),
                                    [sym("call"), "rt_tvec_copy_wasm", sym("v")]
                                ]
                            ]
                        ],
                        [
                            sym("storex"),
                            st_ty,
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c")], 5]],
                            sym("i"),
                            stride,
                            16,
                            st_expr
                        ],
                        [sym("ret"), sym("c")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            ("rt_b_" + (tag + "_vec_set")),
            [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), wnm, sym("v"), sym("idx"), sym("val_v"), 0]
        ],
        [
            sym("routine"),
            ("rt_fbip_" + (tag + "_vec_set")),
            [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), wnm, sym("v"), sym("idx"), sym("val_v"), 1]
        ]
    ]

# Compact Wasm32 fixed-size vec allocators and deduplicated `rt_b_*` / `rt_fbip_*` typed-vector setters under `--wasm-compact`.
# local
def xa_be_wasm_diet_compact_vec_routines():
    return xa_append_fast(
        [
            xa_be_wasm_diet_mk_alloc_vec_rt(1, [sym("a")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(2, [sym("a"), sym("b")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(3, [sym("a"), sym("b"), sym("c")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(4, [sym("a"), sym("b"), sym("c"), sym("d")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(5, [sym("a"), sym("b"), sym("c"), sym("d"), sym("e")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(6, [sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(7, [sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f"), sym("g")]),
            xa_be_wasm_diet_mk_alloc_vec_rt(8, [sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f"), sym("g"), sym("h")]),
            [
                sym("routine"),
                "rt_tvec_copy_wasm",
                [[sym("v"), sym("val")]],
                sym("->"),
                [sym("val")],
                [
                    sym("let*"),
                    [
                        [
                            sym("totb"),
                            sym("i64"),
                            [
                                sym("shr"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]], 0],
                                8
                            ]
                        ],
                        [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), sym("p")],
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                        sym("totb")
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("p")],
                        0,
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0], -5]
                    ],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                ]
            ]
        ],
        xa_append_fast(
            xa_be_wasm_diet_mk_tvec_set("f32", 88, "rt_w1d_err_not_f32v_val", sym("i32"), "rt_w1d_val_to_f32_bits", sym("i32"), 4, sym("cv")),
            xa_append_fast(
                xa_be_wasm_diet_mk_tvec_set("i32", 184, "rt_w1d_err_not_i32v_val", sym("i64"), "rt_w1d_val_to_i32", sym("i32"), 4, [sym("trunc"), sym("i32"), sym("cv")]),
                xa_be_wasm_diet_mk_tvec_set("u8", 248, "rt_w1d_err_not_u8v_val", sym("i64"), "rt_w1d_val_to_u8", sym("i8"), 1, [sym("trunc"), sym("i8"), sym("cv")])
            )
        )
    )

# Compact deduplicated FBIP beam and vector-batch entrypoints (in-place when unique, copy otherwise without pulling `rt_b_*`).
# local
def xa_be_wasm_diet_compact_fbip_beam_routines():
    return [
        [
            sym("routine"),
            "rt_fbip_f64_beam_reset",
            [
                [sym("s"), sym("val")],
                [sym("beam_v"), sym("val")],
                [sym("k_v"), sym("val")],
                [sym("a_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("=="),
                    [sym("call"), "rt_w1d_beam_reset_chk", sym("s"), sym("beam_v"), sym("k_v"), sym("a_v")],
                    0
                ],
                [sym("ret"), [None]]
            ],
            [
                sym("let"),
                [
                    [
                        sym("c"),
                        sym("val"),
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                            sym("s"),
                            [sym("call"), "rt_w1d_f64v_copy", sym("s")]
                        ]
                    ]
                ],
                [
                    sym("call-void"),
                    "rt_w1d_beam_reset_run",
                    [sym("val->i64"), sym("c")],
                    [sym("sar"), [sym("val->i64"), sym("beam_v")], 3],
                    [sym("sar"), [sym("val->i64"), sym("k_v")], 3],
                    [sym("sar"), [sym("val->i64"), sym("a_v")], 3]
                ],
                [sym("ret"), sym("c")]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_f64_beam_merge",
            [
                [sym("s"), sym("val")],
                [sym("ko_v"), sym("val")],
                [sym("ids"), sym("val")],
                [sym("io_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("beam_v"), sym("val")],
                [sym("skip"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("=="),
                    [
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
                [sym("ret"), [None]]
            ],
            [
                sym("let"),
                [
                    [
                        sym("c"),
                        sym("val"),
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                            sym("s"),
                            [sym("call"), "rt_w1d_f64v_copy", sym("s")]
                        ]
                    ]
                ],
                [
                    sym("call-void"),
                    "rt_w1d_beam_merge_run",
                    [sym("val->i64"), sym("c")],
                    [sym("sar"), [sym("val->i64"), sym("ko_v")], 3],
                    [sym("val->i64"), sym("ids")],
                    [sym("sar"), [sym("val->i64"), sym("io_v")], 3],
                    [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3],
                    [sym("sar"), [sym("val->i64"), sym("beam_v")], 3],
                    [sym("val->i64"), sym("skip")]
                ],
                [sym("ret"), sym("c")]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_f64_beam_sort",
            [[sym("s"), sym("val")], [sym("beam_v"), sym("val")], [sym("m_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("m_v")], 7], 0],
                    [sym("<"), [sym("val->i64"), sym("m_v")], 0]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let"),
                [
                    [
                        sym("c"),
                        sym("val"),
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                            sym("s"),
                            [sym("call"), "rt_w1d_f64v_copy", sym("s")]
                        ]
                    ]
                ],
                [
                    sym("call-void"),
                    "rt_w1d_beam_sort_run",
                    [sym("val->i64"), sym("c")],
                    [sym("sar"), [sym("val->i64"), sym("beam_v")], 3],
                    [sym("sar"), [sym("val->i64"), sym("m_v")], 3]
                ],
                [sym("ret"), sym("c")]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_f32_beam_step",
            [
                [sym("s"), sym("val")],
                [sym("b_v"), sym("val")],
                [sym("q"), sym("val")],
                [sym("fl"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("v"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("skip"), sym("val")],
                [sym("sl_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [
                        sym("lim"),
                        sym("i64"),
                        [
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
                [sym("if"), [sym("<"), sym("lim"), 0], [sym("ret"), [None]]],
                [
                    sym("let"),
                    [
                        [
                            sym("c"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                                sym("s"),
                                [sym("call"), "rt_w1d_f64v_copy", sym("s")]
                            ]
                        ]
                    ],
                    [
                        sym("call-void"),
                        "rt_w1d_beam_step_run",
                        [sym("val->i64"), sym("c")],
                        [sym("sar"), [sym("val->i64"), sym("b_v")], 3],
                        [sym("val->i64"), sym("q")],
                        [sym("val->i64"), sym("fl")],
                        [sym("sar"), [sym("val->i64"), sym("rs_v")], 3],
                        [sym("val->i64"), sym("v")],
                        [sym("sar"), [sym("val->i64"), sym("off_v")], 3],
                        [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3],
                        [sym("val->i64"), sym("skip")],
                        [sym("sar"), [sym("val->i64"), sym("sl_v")], 3]
                    ],
                    [sym("ret"), sym("c")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_f32_beam_search",
            [
                [sym("s"), sym("val")],
                [sym("b_v"), sym("val")],
                [sym("q"), sym("val")],
                [sym("fl"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("g"), sym("val")],
                [sym("gb_v"), sym("val")],
                [sym("gs_v"), sym("val")],
                [sym("skip"), sym("val")],
                [sym("sl_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [
                        sym("lim"),
                        sym("i64"),
                        [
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
                [sym("if"), [sym("<"), sym("lim"), 0], [sym("ret"), [None]]],
                [
                    sym("let"),
                    [
                        [
                            sym("c"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                                sym("s"),
                                [sym("call"), "rt_w1d_f64v_copy", sym("s")]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                "rt_w1d_beam_search_run",
                                [sym("val->i64"), sym("c")],
                                [sym("sar"), [sym("val->i64"), sym("b_v")], 3],
                                [sym("val->i64"), sym("q")],
                                [sym("val->i64"), sym("fl")],
                                [sym("sar"), [sym("val->i64"), sym("rs_v")], 3],
                                [sym("val->i64"), sym("g")],
                                [sym("sar"), [sym("val->i64"), sym("gb_v")], 3],
                                [sym("sar"), [sym("val->i64"), sym("gs_v")], 3],
                                [sym("val->i64"), sym("skip")],
                                [sym("sar"), [sym("val->i64"), sym("sl_v")], 3],
                                sym("lim")
                            ],
                            0
                        ],
                        [sym("ret"), [None]]
                    ],
                    [sym("ret"), sym("c")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_f32_vec_dot_batch",
            [
                [sym("q"), sym("val")],
                [sym("fl"), sym("val")],
                [sym("dim_v"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("ids"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("out"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("=="),
                    [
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
                [sym("ret"), [None]]
            ],
            [
                sym("if"),
                [
                    sym("=="),
                    [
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
                [sym("ret"), [None]]
            ],
            [
                sym("let"),
                [
                    [
                        sym("c"),
                        sym("val"),
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0],
                            sym("out"),
                            [sym("call"), "rt_w1d_f64v_copy", sym("out")]
                        ]
                    ]
                ],
                [
                    sym("call-void"),
                    "rt_w1d_f32_dots",
                    [sym("+"), [sym("val->i64"), sym("q")], 11],
                    [sym("+"), [sym("val->i64"), sym("fl")], 11],
                    [sym("sar"), [sym("val->i64"), sym("dim_v")], 3],
                    [sym("sar"), [sym("val->i64"), sym("rs_v")], 3],
                    [
                        sym("+"),
                        [sym("+"), [sym("val->i64"), sym("ids")], 11],
                        [sym("shl"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3], 2]
                    ],
                    0,
                    [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3],
                    [sym("+"), [sym("val->i64"), sym("c")], 11]
                ],
                [sym("ret"), sym("c")]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_ext_bytes_f32_dot_batch",
            [
                [sym("q"), sym("val")],
                [sym("eb"), sym("val")],
                [sym("bo_v"), sym("val")],
                [sym("dim_v"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("ids"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("out"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("=="),
                    [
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
                [sym("ret"), [None]]
            ],
            [
                sym("let"),
                [
                    [
                        sym("c"),
                        sym("val"),
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0],
                            sym("out"),
                            [sym("call"), "rt_w1d_f64v_copy", sym("out")]
                        ]
                    ]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("_blen"), sym("i64")]],
                    [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                    [
                        sym("call-void"),
                        "rt_w1d_f32_dots",
                        [sym("+"), [sym("val->i64"), sym("q")], 11],
                        [sym("+"), sym("base"), [sym("sar"), [sym("val->i64"), sym("bo_v")], 3]],
                        [sym("sar"), [sym("val->i64"), sym("dim_v")], 3],
                        [sym("sar"), [sym("val->i64"), sym("rs_v")], 3],
                        [
                            sym("+"),
                            [sym("+"), [sym("val->i64"), sym("ids")], 11],
                            [sym("shl"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3], 2]
                        ],
                        0,
                        [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3],
                        [sym("+"), [sym("val->i64"), sym("c")], 11]
                    ]
                ],
                [sym("ret"), sym("c")]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_ext_bytes_f32_beam_search",
            [[sym("q"), sym("val")], [sym("eb"), sym("val")], [sym("meta"), sym("val")], [sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_eb_beam_chk", sym("q"), sym("eb"), sym("meta"), sym("s")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("let"),
                [
                    [
                        sym("c"),
                        sym("val"),
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                            sym("s"),
                            [sym("call"), "rt_w1d_f64v_copy", sym("s")]
                        ]
                    ]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("_blen"), sym("i64")]],
                    [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                "rt_w1d_eb_beam_run",
                                [sym("val->i64"), sym("q")],
                                sym("base"),
                                [sym("val->i64"), sym("meta")],
                                [sym("val->i64"), sym("c")]
                            ],
                            0
                        ],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("ret"), sym("c")]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_f32_vec_rng_select",
            [
                [sym("g"), sym("val")],
                [sym("ob_v"), sym("val")],
                [sym("mt_v"), sym("val")],
                [sym("s"), sym("val")],
                [sym("b_v"), sym("val")],
                [sym("qadd"), sym("val")],
                [sym("fl"), sym("val")],
                [sym("dim_v"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("mc_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("=="),
                    [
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
                [sym("ret"), [None]]
            ],
            [
                sym("let"),
                [
                    [
                        sym("c"),
                        sym("val"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                                [sym("!="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("g")], 5]], 0]
                            ],
                            sym("g"),
                            [sym("call"), "rt_tvec_copy_wasm", sym("g")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("call"),
                            "rt_w1d_rng_run",
                            [sym("val->i64"), sym("c")],
                            [sym("sar"), [sym("val->i64"), sym("ob_v")], 3],
                            [sym("sar"), [sym("val->i64"), sym("mt_v")], 3],
                            [sym("val->i64"), sym("s")],
                            [sym("sar"), [sym("val->i64"), sym("b_v")], 3],
                            [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("val->i64"), sym("qadd")]], 3],
                            [sym("val->i64"), sym("fl")],
                            [sym("sar"), [sym("val->i64"), sym("dim_v")], 3],
                            [sym("sar"), [sym("val->i64"), sym("rs_v")], 3],
                            [sym("sar"), [sym("val->i64"), sym("mc_v")], 3]
                        ],
                        0
                    ],
                    [sym("ret"), [None]]
                ],
                [sym("ret"), sym("c")]
            ]
        ]
    ]

# Compact deduplicated 2-gen Wasm32 GC scanners under `--wasm-compact`: replaces 6 unrolled SIMD copy ladders,
# duplicate minor/major root/frame/remset walkers, and dead Linux JIT root chains while keeping exact 2-gen GC semantics.
# local
def xa_be_wasm_diet_compact_gc_loops():
    return [
        [
            sym("routine"),
            "rt_w1s_gc_copy_2gen",
            [
                [sym("v"), sym("i64")],
                [sym("ns"), sym("i64")],
                [sym("ne"), sym("i64")],
                [sym("os"), sym("i64")],
                [sym("oe"), sym("i64")],
                [sym("to_slot"), sym("i64")],
                [sym("is_maj"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tg"), sym("i64"), [sym("and"), sym("v"), 7]]],
                [sym("if"), [sym("u>="), [sym("-"), sym("tg"), 1], 6], [sym("ret"), sym("v")]],
                [
                    sym("let*"),
                    [
                        [sym("obj"), sym("i64"), [sym("-"), sym("v"), sym("tg")]],
                        [
                            sym("nsz"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("ns"), 0], [sym("u>"), sym("ne"), sym("ns")]],
                                [sym("-"), sym("ne"), sym("ns")],
                                0
                            ]
                        ],
                        [
                            sym("osz"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("is_maj"), 0],
                                    [sym("!="), sym("os"), 0],
                                    [sym("u>"), sym("oe"), sym("os")]
                                ],
                                [sym("-"), sym("oe"), sym("os")],
                                0
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("not"),
                            [
                                sym("or"),
                                [sym("u<"), [sym("-"), sym("obj"), sym("os")], sym("osz")],
                                [sym("u<"), [sym("-"), sym("obj"), sym("ns")], sym("nsz")]
                            ]
                        ],
                        [sym("ret"), sym("v")]
                    ],
                    [
                        sym("let"),
                        [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("hdr"), 1], 0],
                            [sym("ret"), [sym("or"), [sym("-"), sym("hdr"), 1], sym("tg")]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]],
                                [sym("dst"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0]]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("to_slot")],
                                0,
                                [sym("+"), sym("dst"), sym("totb")]
                            ],
                            [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("obj")], sym("totb")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0, [sym("or"), sym("dst"), 1]],
                            [sym("ret"), [sym("or"), sym("dst"), sym("tg")]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_gc_scan_range_2gen",
            [
                [sym("s_i"), sym("i64")],
                [sym("e_i"), sym("i64")],
                [sym("ns"), sym("i64")],
                [sym("ne"), sym("i64")],
                [sym("os"), sym("i64")],
                [sym("oe"), sym("i64")],
                [sym("to_slot"), sym("i64")],
                [sym("is_maj"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("cur"), sym("i64"), sym("s_i")]],
                [
                    sym("while"),
                    [sym("u<"), sym("cur"), sym("e_i")],
                    [
                        sym("let*"),
                        [
                            [sym("ov"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                            [sym("tg"), sym("i64"), [sym("and"), sym("ov"), 7]]
                        ],
                        [
                            sym("if"),
                            [sym("u<"), [sym("-"), sym("tg"), 1], 6],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("nv"),
                                        sym("i64"),
                                        [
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
                                [
                                    sym("if"),
                                    [sym("!="), sym("nv"), sym("ov")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("nv")]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 8]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_gc_scan_fp",
            [
                [sym("fp_in"), sym("i64")],
                [sym("ns"), sym("i64")],
                [sym("ne"), sym("i64")],
                [sym("os"), sym("i64")],
                [sym("oe"), sym("i64")],
                [sym("to_slot"), sym("i64")],
                [sym("is_maj"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("fp"), sym("i64"), sym("fp_in")]],
                [
                    sym("while"),
                    [sym("and"), [sym("!="), sym("fp"), 0], [sym("=="), [sym("and"), sym("fp"), 7], 0]],
                    [
                        sym("let"),
                        [[sym("nsl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("fp"), 8]], 0]]],
                        [
                            sym("if"),
                            [sym("and"), [sym(">"), sym("nsl"), 0], [sym("<"), sym("nsl"), 65536]],
                            [
                                sym("call-void"),
                                "rt_w1s_gc_scan_range_2gen",
                                [sym("-"), sym("fp"), [sym("shl"), [sym("+"), sym("nsl"), 1], 3]],
                                [sym("-"), sym("fp"), 8],
                                sym("ns"),
                                sym("ne"),
                                sym("os"),
                                sym("oe"),
                                sym("to_slot"),
                                sym("is_maj")
                            ]
                        ]
                    ],
                    [sym("set!"), sym("fp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_gc_scan_all_roots",
            [
                [sym("tc"), sym("i64")],
                [sym("ns"), sym("i64")],
                [sym("ne"), sym("i64")],
                [sym("os"), sym("i64")],
                [sym("oe"), sym("i64")],
                [sym("to_slot"), sym("i64")],
                [sym("is_maj"), sym("i64")],
                [sym("scan_rem"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("call-void"),
                "rt_wasm_gc_scan_fp",
                [sym("fp-get")],
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("to_slot"),
                sym("is_maj")
            ],
            [
                sym("let"),
                [[sym("seg"), sym("i64"), [sym("tc-load"), sym("ffi-saved-fp")]]],
                [
                    sym("while"),
                    [sym("and"), [sym("!="), sym("seg"), 0], [sym("=="), [sym("and"), sym("seg"), 7], 0]],
                    [
                        sym("call-void"),
                        "rt_wasm_gc_scan_fp",
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("seg")], 8],
                        sym("ns"),
                        sym("ne"),
                        sym("os"),
                        sym("oe"),
                        sym("to_slot"),
                        sym("is_maj")
                    ],
                    [sym("set!"), sym("seg"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("seg")], 0]]
                ]
            ],
            [
                sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                [sym("+"), sym("tc"), 232],
                [sym("+"), sym("tc"), 264],
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("to_slot"),
                sym("is_maj")
            ],
            [
                sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                [sym("+"), sym("tc"), 65480],
                [sym("+"), sym("tc"), 65488],
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("to_slot"),
                sym("is_maj")
            ],
            [
                sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                [sym("+"), sym("tc"), 69744],
                [sym("+"), sym("tc"), 69800],
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("to_slot"),
                sym("is_maj")
            ],
            [
                sym("let"),
                [[sym("eargc"), sym("i64"), [sym("tc-load"), sym("extra-argc")]]],
                [
                    sym("if"),
                    [sym(">"), sym("eargc"), 0],
                    [
                        sym("call-void"),
                        "rt_w1s_gc_scan_range_2gen",
                        [sym("+"), sym("tc"), 512],
                        [sym("+"), sym("tc"), [sym("+"), 512, [sym("shl"), sym("eargc"), 3]]],
                        sym("ns"),
                        sym("ne"),
                        sym("os"),
                        sym("oe"),
                        sym("to_slot"),
                        sym("is_maj")
                    ]
                ]
            ],
            [
                sym("let"),
                [
                    [sym("sr_s"), sym("i64"), [sym("sym-addr"), "rt_static_roots_start"]],
                    [sym("sr_e"), sym("i64"), [sym("sym-addr"), "rt_static_roots_end"]],
                    [sym("mg_s"), sym("i64"), [sym("sym-addr"), "xa_mut_globals_start"]],
                    [sym("mg_e"), sym("i64"), [sym("sym-addr"), "xa_mut_globals_end"]]
                ],
                [
                    sym("if"),
                    [sym("u<"), sym("sr_s"), sym("sr_e")],
                    [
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
                [
                    sym("if"),
                    [sym("u<"), sym("mg_s"), sym("mg_e")],
                    [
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
            [
                sym("if"),
                [
                    sym("=="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0],
                    0
                ],
                [
                    sym("let"),
                    [
                        [sym("cg_s"), sym("i64"), [sym("sym-addr"), "xa_const_globals_start"]],
                        [sym("cg_e"), sym("i64"), [sym("sym-addr"), "xa_const_globals_end"]]
                    ],
                    [
                        sym("if"),
                        [sym("u<"), sym("cg_s"), sym("cg_e")],
                        [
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
            [
                sym("if"),
                [sym("!="), sym("scan_rem"), 0],
                [
                    sym("let"),
                    [
                        [sym("rcnt"), sym("i64"), [sym("tc-load"), sym("remset-count")]],
                        [sym("rbuf"), sym("i64"), [sym("tc-load"), sym("remset-buf")]],
                        [sym("ri"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("rbuf"), 0], [sym(">"), sym("rcnt"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("ri"), sym("rcnt")],
                            [
                                sym("let"),
                                [[sym("sa"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("rbuf")], sym("ri"), 8, 0]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("sa"), 1], 0],
                                    [
                                        sym("let"),
                                        [[sym("wob"), sym("i64"), [sym("-"), sym("sa"), 1]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("=="), sym("is_maj"), 0],
                                                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wob")], 0], 1], 0]
                                            ],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("_nx"),
                                                        sym("i64"),
                                                        [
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
                                                [sym("set!"), sym("_nx"), 0]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_w1s_gc_scan_range_2gen",
                                        sym("sa"),
                                        [sym("+"), sym("sa"), 8],
                                        sym("ns"),
                                        sym("ne"),
                                        sym("os"),
                                        sym("oe"),
                                        sym("to_slot"),
                                        sym("is_maj")
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 1]]
                        ]
                    ]
                ]
            ],
            [
                sym("let"),
                [
                    [
                        sym("hmask"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("hmask"), 0],
                    [
                        sym("let"),
                        [[sym("hi"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("hi"), 62],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("shr"), sym("hmask"), sym("hi")], 1], 0],
                                [
                                    sym("let"),
                                    [[sym("hs"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704], [sym("shl"), sym("hi"), 4]]]],
                                    [
                                        sym("call-void"),
                                        "rt_w1s_gc_scan_range_2gen",
                                        sym("hs"),
                                        [sym("+"), sym("hs"), 8],
                                        sym("ns"),
                                        sym("ne"),
                                        sym("os"),
                                        sym("oe"),
                                        sym("to_slot"),
                                        sym("is_maj")
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("hi"), [sym("+"), sym("hi"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_gc_scan_all_roots_minor",
            [
                [sym("tc"), sym("i64")],
                [sym("ns"), sym("i64")],
                [sym("nsz"), sym("i64")],
                [sym("to_slot"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1s_gc_scan_all_roots",
                sym("tc"),
                sym("ns"),
                [sym("+"), sym("ns"), sym("nsz")],
                0,
                0,
                sym("to_slot"),
                0,
                1
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_gc_scan_minor_loop",
            [
                [sym("scan_s"), sym("i64")],
                [sym("to_p_in"), sym("i64")],
                [sym("ns"), sym("i64")],
                [sym("nsz"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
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
        [
            sym("routine"),
            "rt_w1s_gc_scan_major_loop",
            [
                [sym("scan_s"), sym("i64")],
                [sym("to_p_in"), sym("i64")],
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
                    [sym("scan"), sym("i64"), sym("scan_s")],
                    [sym("to_p"), sym("i64"), sym("to_p_in")],
                    [sym("tmp"), sym("ptr"), [sym("alloca"), 8]]
                ],
                [
                    sym("while"),
                    [sym("u<"), sym("scan"), sym("to_p")],
                    [sym("store"), sym("i64"), sym("tmp"), 0, sym("to_p")],
                    [
                        sym("set!"),
                        sym("scan"),
                        [
                            sym("call"),
                            "rt_w1s_gc_scan_obj_2gen",
                            sym("scan"),
                            sym("ns"),
                            [sym("+"), sym("ns"), sym("nsz")],
                            sym("os"),
                            [sym("+"), sym("os"), sym("osz")],
                            [sym("ptr->i64"), sym("tmp")],
                            1
                        ]
                    ],
                    [sym("set!"), sym("to_p"), [sym("load"), sym("i64"), sym("tmp"), 0]]
                ],
                [sym("ret"), sym("to_p")]
            ]
        ]
    ]

# Build self-equality action for `wa == wb` (`rt_w1d_eq_self_fast` only when `has-flt`, else instant 1).
# local
def xa_be_wasm_diet_eq_self(has_flt, w, t):
    if al_truthy(has_flt):
        return [
            sym("progn"),
            [sym("if"), [sym("and"), [sym("!="), t, 1], [sym("!="), t, 5]], [sym("ret"), 1]],
            [sym("tailcall"), "rt_w1d_eq_self_fast", w]
        ]
    else:
        return [sym("ret"), 1]

# Build one nested element equality step for pair/vec elements in `rt_w1d_eq_rec`.
# local
def xa_be_wasm_diet_eq_elem(has_flt, ea, eb, eaw, ebw, et):
    return [
        sym("if"),
        [sym("=="), eaw, ebw],
        (
            [
                sym("if"),
                [sym("or"), [sym("=="), et, 1], [sym("=="), et, 5]],
                [
                    sym("let"),
                    [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_eq_self_fast", eaw]]],
                    [sym("if"), [sym("!="), sym("r"), 1], [sym("ret"), sym("r")]]
                ]
            ]
            if al_truthy(has_flt)
            else [sym("set!"), sym("wa"), sym("wa")]
        ),
        [
            sym("progn"),
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), et, [sym("and"), ebw, 7]],
                    [sym("=="), et, 0],
                    [sym("=="), et, 3],
                    [sym("=="), et, 4],
                    [sym("=="), et, 7]
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_eq_rec", ea, eb, sym("nrem"), sym("slim")]]],
                [sym("if"), [sym("!="), sym("r"), 1], [sym("ret"), sym("r")]]
            ]
        ]
    ]

# Build a raw-byte typed-vector equality arm `(sub, shift)` for `rt_w1d_eq_rec` when `cap-k` is set in `caps`.
# local
def xa_be_wasm_diet_eq_bvec_arm(caps, cap_k, sub, sh):
    if (not al_truthy(caps.get(cap_k))):
        return [sym("set!"), sym("suba"), sym("suba")]
    else:
        return [
            sym("if"),
            [sym("=="), sym("suba"), sub],
            [
                sym("let"),
                [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8]]],
                [
                    sym("if"),
                    [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]],
                    [sym("ret"), 0]
                ],
                [
                    sym("tailcall"),
                    "rt_w1d_eq_bytes",
                    [sym("+"), sym("pa_i"), 16],
                    [sym("+"), sym("pb_i"), 16],
                    (sym("la") if al_num_eq(sh, 0) else [sym("shl"), sym("la"), sh])
                ]
            ]
        ]

# Closed-world subtype-pruned Wasm32 `rt_w1d_eq_rec`, `rt_w1d_eq_rec_top`, `rt_w1d_equal_slow`, `rt_equal_bool`, and `rt_w1d_eq_bytes*`.
# local
def xa_be_wasm_diet_eq_routines(caps, has_flt, compact_p):
    noop = [sym("set!"), sym("suba"), sym("suba")]
    dchk = [
        sym("if"),
        [
            sym("or"),
            [sym("<"), sym("rem"), 2],
            [sym("and"), [sym("!="), sym("slim"), 0], [sym("u<="), [sym("fp-get")], sym("slim")]]
        ],
        [
            sym("if"),
            [sym("!="), [sym("and"), sym("rem"), 1], 0],
            [sym("ret"), 2],
            [sym("progn"), [sym("call-void"), "rt_err_depth"], [sym("ret"), 0]]
        ]
    ]
    has_raws = (al_bool((not (caps.get("has-f64s") is None))) or al_bool((not (caps.get("has-i64s") is None))))
    neq_sub = (
        [
            sym("if"),
            [sym("!="), sym("suba"), sym("subb")],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("suba"), 152], [sym("=="), sym("subb"), 104]],
                    [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("ca"), sym("cb"), 1, sym("nrem"), sym("slim")]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("suba"), 104], [sym("=="), sym("subb"), 152]],
                    [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("cb"), sym("ca"), 1, sym("nrem"), sym("slim")]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("suba"), 120], [sym("=="), sym("subb"), 104]],
                    [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("ca"), sym("cb"), 0, sym("nrem"), sym("slim")]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("suba"), 104], [sym("=="), sym("subb"), 120]],
                    [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("cb"), sym("ca"), 0, sym("nrem"), sym("slim")]
                ],
                [sym("ret"), 0]
            ]
        ]
        if al_truthy(has_raws)
        else [sym("if"), [sym("!="), sym("suba"), sym("subb")], [sym("ret"), 0]]
    )
    eq_rec = [
        sym("routine"),
        "rt_w1d_eq_rec",
        [
            [sym("a"), sym("val")],
            [sym("b"), sym("val")],
            [sym("rem"), sym("i64")],
            [sym("slim"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("wa0"), sym("i64"), [sym("val->i64"), sym("a")]],
                [sym("wb0"), sym("i64"), [sym("val->i64"), sym("b")]],
                [sym("ta0"), sym("i64"), [sym("and"), sym("wa0"), 7]]
            ],
            [
                sym("if"),
                [sym("=="), sym("wa0"), sym("wb0")],
                xa_be_wasm_diet_eq_self(has_flt, sym("wa0"), sym("ta0"))
            ],
            [
                sym("if"),
                [sym("or"), [sym("!="), sym("ta0"), [sym("and"), sym("wb0"), 7]], [sym("=="), sym("ta0"), 0]],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [
                    [sym("ca"), sym("val"), sym("a")],
                    [sym("cb"), sym("val"), sym("b")],
                    [sym("wa"), sym("i64"), sym("wa0")],
                    [sym("wb"), sym("i64"), sym("wb0")],
                    [sym("ta"), sym("i64"), sym("ta0")],
                    [sym("nrem"), sym("i64"), [sym("-"), sym("rem"), 2]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("if"),
                        [sym("=="), sym("ta"), 1],
                        [
                            sym("progn"),
                            dchk,
                            [
                                sym("let*"),
                                [
                                    [sym("ha"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("wa"), 1]], 8]],
                                    [sym("hb"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("wb"), 1]], 8]],
                                    [sym("haw"), sym("i64"), [sym("val->i64"), sym("ha")]],
                                    [sym("hbw"), sym("i64"), [sym("val->i64"), sym("hb")]],
                                    [sym("ht"), sym("i64"), [sym("and"), sym("haw"), 7]]
                                ],
                                xa_be_wasm_diet_eq_elem(has_flt, sym("ha"), sym("hb"), sym("haw"), sym("hbw"), sym("ht"))
                            ],
                            [
                                sym("set!"),
                                sym("ca"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 1]], 16]
                            ],
                            [
                                sym("set!"),
                                sym("cb"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 1]], 16]
                            ],
                            [sym("set!"), sym("wa"), [sym("val->i64"), sym("ca")]],
                            [sym("set!"), sym("wb"), [sym("val->i64"), sym("cb")]],
                            [sym("set!"), sym("ta"), [sym("and"), sym("wa"), 7]],
                            [
                                sym("if"),
                                [sym("=="), sym("wa"), sym("wb")],
                                xa_be_wasm_diet_eq_self(has_flt, sym("wa"), sym("ta"))
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("!="), sym("ta"), [sym("and"), sym("wb"), 7]], [sym("=="), sym("ta"), 0]],
                                [sym("ret"), 0]
                            ],
                            [sym("continue")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ta"), 5],
                        [
                            sym("let*"),
                            [
                                [sym("pa_i"), sym("i64"), [sym("-"), sym("wa"), 5]],
                                [sym("pb_i"), sym("i64"), [sym("-"), sym("wb"), 5]],
                                [sym("hdra"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 0]],
                                [sym("hdrb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 0]],
                                [sym("suba"), sym("i64"), [sym("and"), sym("hdra"), 248]],
                                [sym("subb"), sym("i64"), [sym("and"), sym("hdrb"), 248]]
                            ],
                            neq_sub,
                            (
                                [
                                    sym("if"),
                                    [sym("=="), sym("suba"), 72],
                                    [
                                        sym("ret"),
                                        [
                                            sym("if"),
                                            [
                                                sym("=="),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8],
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]
                                            ],
                                            1,
                                            0
                                        ]
                                    ]
                                ]
                                if al_truthy(caps.get("has-pid"))
                                else noop
                            ),
                            (
                                [
                                    sym("if"),
                                    [sym("=="), sym("suba"), 216],
                                    [
                                        sym("ret"),
                                        [
                                            sym("if"),
                                            [
                                                sym("f=="),
                                                [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pa_i")], 8],
                                                [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pb_i")], 8]
                                            ],
                                            1,
                                            0
                                        ]
                                    ]
                                ]
                                if al_truthy(caps.get("has-f64"))
                                else noop
                            ),
                            (
                                [
                                    sym("if"),
                                    [sym("=="), sym("suba"), 200],
                                    [
                                        sym("let"),
                                        [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 24]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 24]],
                                            [sym("ret"), 0]
                                        ],
                                        [
                                            sym("tailcall"),
                                            "rt_w1d_eq_bytes",
                                            [
                                                sym("+"),
                                                [
                                                    sym("+"),
                                                    [sym("-"), [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pa_i")], 8]], 2],
                                                    16
                                                ],
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 16]
                                            ],
                                            [
                                                sym("+"),
                                                [
                                                    sym("+"),
                                                    [sym("-"), [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pb_i")], 8]], 2],
                                                    16
                                                ],
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 16]
                                            ],
                                            sym("la")
                                        ]
                                    ]
                                ]
                                if al_truthy(caps.get("has-slice"))
                                else noop
                            ),
                            (
                                [
                                    sym("if"),
                                    [sym("=="), sym("suba"), 168],
                                    [
                                        sym("let"),
                                        [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("cnt"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]],
                                            [sym("ret"), 0]
                                        ],
                                        [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), 1]],
                                        dchk,
                                        [
                                            sym("tailcall"),
                                            "rt_w1d_hnode_eq",
                                            [sym("load"), sym("val"), [sym("i64->ptr"), sym("pa_i")], 16],
                                            [sym("load"), sym("val"), [sym("i64->ptr"), sym("pb_i")], 16],
                                            sym("nrem"),
                                            sym("slim")
                                        ]
                                    ]
                                ]
                                if al_truthy(caps.get("has-map"))
                                else noop
                            ),
                            [
                                sym("if"),
                                [sym("=="), sym("suba"), 104],
                                [
                                    sym("let"),
                                    [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8]]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]],
                                        [sym("ret"), 0]
                                    ],
                                    [sym("if"), [sym("=="), sym("la"), 0], [sym("ret"), 1]],
                                    dchk,
                                    [
                                        sym("let"),
                                        [[sym("k"), sym("i64"), 0]],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), sym("la")],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("ea"),
                                                        sym("val"),
                                                        [
                                                            sym("loadx"),
                                                            sym("val"),
                                                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 5]],
                                                            sym("k"),
                                                            8,
                                                            16
                                                        ]
                                                    ],
                                                    [
                                                        sym("eb"),
                                                        sym("val"),
                                                        [
                                                            sym("loadx"),
                                                            sym("val"),
                                                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 5]],
                                                            sym("k"),
                                                            8,
                                                            16
                                                        ]
                                                    ],
                                                    [sym("eaw"), sym("i64"), [sym("val->i64"), sym("ea")]],
                                                    [sym("ebw"), sym("i64"), [sym("val->i64"), sym("eb")]],
                                                    [sym("et"), sym("i64"), [sym("and"), sym("eaw"), 7]]
                                                ],
                                                xa_be_wasm_diet_eq_elem(has_flt, sym("ea"), sym("eb"), sym("eaw"), sym("ebw"), sym("et"))
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ],
                                        [sym("ret"), 1]
                                    ]
                                ]
                            ],
                            xa_be_wasm_diet_eq_bvec_arm(caps, "has-i64v", 136, 3),
                            (
                                [
                                    sym("if"),
                                    [sym("=="), sym("suba"), 56],
                                    [
                                        sym("let"),
                                        [
                                            [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8]],
                                            [sym("k"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]],
                                            [sym("ret"), 0]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), sym("la")],
                                            [
                                                sym("if"),
                                                [
                                                    sym("not"),
                                                    [
                                                        sym("f=="),
                                                        [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 8, 16],
                                                        [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 8, 16]
                                                    ]
                                                ],
                                                [sym("ret"), 0]
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ],
                                        [sym("ret"), 1]
                                    ]
                                ]
                                if al_truthy(caps.get("has-f64v"))
                                else noop
                            ),
                            (
                                [
                                    sym("if"),
                                    [sym("=="), sym("suba"), 88],
                                    [
                                        sym("let"),
                                        [
                                            [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8]],
                                            [sym("k"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]],
                                            [sym("ret"), 0]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), sym("la")],
                                            [
                                                sym("if"),
                                                [
                                                    sym("not"),
                                                    [
                                                        sym("f=="),
                                                        [sym("f32->f64"), [sym("loadx"), sym("f32"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 4, 16]],
                                                        [sym("f32->f64"), [sym("loadx"), sym("f32"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 4, 16]]
                                                    ]
                                                ],
                                                [sym("ret"), 0]
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ],
                                        [sym("ret"), 1]
                                    ]
                                ]
                                if al_truthy(caps.get("has-f32v"))
                                else noop
                            ),
                            xa_be_wasm_diet_eq_bvec_arm(caps, "has-i32v", 184, 2),
                            xa_be_wasm_diet_eq_bvec_arm(caps, "has-u8v", 248, 0),
                            (
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("suba"), 120], [sym("=="), sym("suba"), 152]],
                                    [
                                        sym("progn"),
                                        [sym("if"), [sym("!="), sym("hdra"), sym("hdrb")], [sym("ret"), 0]],
                                        dchk,
                                        [
                                            sym("let"),
                                            [
                                                [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdra"), 8], 16], 3]],
                                                [
                                                    sym("s0a"),
                                                    sym("val"),
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 5]], 8]
                                                ],
                                                [
                                                    sym("s0b"),
                                                    sym("val"),
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 5]], 8]
                                                ],
                                                [sym("k"), sym("i64"), 0]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("val->i64"), sym("s0a")], [sym("val->i64"), sym("s0b")]],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("r"),
                                                            sym("i64"),
                                                            [sym("call"), "rt_w1d_eq_rec", sym("s0a"), sym("s0b"), sym("nrem"), sym("slim")]
                                                        ]
                                                    ],
                                                    [sym("if"), [sym("!="), sym("r"), 1], [sym("ret"), sym("r")]]
                                                ]
                                            ],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("k"), sym("n")],
                                                [
                                                    sym("let"),
                                                    [
                                                        [sym("pa_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("ca")], 5]],
                                                        [sym("pb_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cb")], 5]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("suba"), 120],
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("not"),
                                                                [
                                                                    sym("f=="),
                                                                    [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pa_c")], sym("k"), 8, 16],
                                                                    [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pb_c")], sym("k"), 8, 16]
                                                                ]
                                                            ],
                                                            [sym("ret"), 0]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("!="),
                                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pa_c")], sym("k"), 8, 16],
                                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pb_c")], sym("k"), 8, 16]
                                                            ],
                                                            [sym("ret"), 0]
                                                        ]
                                                    ]
                                                ],
                                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                            ],
                                            [sym("ret"), 1]
                                        ]
                                    ]
                                ]
                                if al_truthy(has_raws)
                                else noop
                            )
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ta"), 2],
                        [
                            sym("let"),
                            [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2]], 8]]],
                            [
                                sym("if"),
                                [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2]], 8]],
                                [sym("ret"), 0]
                            ],
                            [
                                sym("tailcall"),
                                "rt_w1d_eq_bytes",
                                [sym("+"), [sym("-"), sym("wa"), 2], 16],
                                [sym("+"), [sym("-"), sym("wb"), 2], 16],
                                sym("la")
                            ]
                        ]
                    ],
                    (
                        [
                            sym("if"),
                            [sym("=="), sym("ta"), 6],
                            [
                                sym("let"),
                                [
                                    [sym("pa_i"), sym("i64"), [sym("-"), sym("wa"), 6]],
                                    [sym("pb_i"), sym("i64"), [sym("-"), sym("wb"), 6]]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 16]],
                                        [sym("k"), sym("i64"), 0]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [
                                                sym("!="),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8],
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]
                                            ],
                                            [sym("!="), sym("na"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 16]]
                                        ],
                                        [sym("ret"), 0]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("k"), sym("na")],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 4, 24]
                                                ],
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 4, 24]
                                                ]
                                            ],
                                            [sym("ret"), 0]
                                        ],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                    ],
                                    [sym("ret"), 1]
                                ]
                            ]
                        ]
                        if al_truthy(caps.get("has-big"))
                        else [sym("set!"), sym("ta"), sym("ta")]
                    ),
                    [sym("ret"), 0]
                ],
                [sym("ret"), 0]
            ]
        ]
    ]
    eq_bool = [
        sym("routine"),
        "rt_equal_bool",
        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
                [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7]]
            ],
            [
                sym("if"),
                [sym("=="), sym("wa"), sym("wb")],
                xa_be_wasm_diet_eq_self(has_flt, sym("wa"), sym("ta"))
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), sym("ta"), [sym("and"), sym("wb"), 7]],
                    [sym("=="), sym("ta"), 0],
                    [sym("=="), sym("ta"), 3],
                    [sym("=="), sym("ta"), 4],
                    [sym("=="), sym("ta"), 7]
                ],
                [sym("ret"), 0]
            ],
            [
                sym("if"),
                [sym("=="), sym("ta"), 2],
                [
                    sym("let"),
                    [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 6]]],
                    [
                        sym("if"),
                        [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 6]],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1d_eq_bytes",
                        [sym("+"), sym("wa"), 14],
                        [sym("+"), sym("wb"), 14],
                        sym("la")
                    ]
                ]
            ],
            [sym("tailcall"), "rt_w1d_equal_slow", sym("a"), sym("b")]
        ]
    ]
    eq_bytes = [
        sym("routine"),
        "rt_w1d_eq_bytes",
        [[sym("b1"), sym("i64")], [sym("b2"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("if"), [sym("=="), sym("b1"), sym("b2")], [sym("ret"), 1]],
        [
            sym("let"),
            [
                [sym("p1"), sym("ptr"), [sym("i64->ptr"), sym("b1")]],
                [sym("p2"), sym("ptr"), [sym("i64->ptr"), sym("b2")]],
                [sym("i"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("<="), [sym("+"), sym("i"), 8], sym("n")],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load"), sym("i64"), sym("p1"), sym("i")],
                        [sym("load"), sym("i64"), sym("p2"), sym("i")]
                    ],
                    [sym("ret"), 0]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
            ],
            [
                sym("while"),
                [sym("<"), sym("i"), sym("n")],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p1"), sym("i")]],
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p2"), sym("i")]]
                    ],
                    [sym("ret"), 0]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
            ],
            [sym("ret"), 1]
        ]
    ]
    base = [
        eq_rec,
        eq_bytes,
        [
            sym("routine"),
            "rt_w1d_eq_rec_top",
            [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("rem"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_eq_rec",
                sym("a"),
                sym("b"),
                sym("rem"),
                [sym("tc-load"), sym("stack-limit")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_equal_slow",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), 1024, [sym("tc-load"), sym("stack-limit")]]
        ]
    ]
    if al_truthy(compact_p):
        return cons(
            eq_bool,
            cons(
                [
                    sym("routine"),
                    "rt_w1d_key_eq",
                    [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                    sym("->"),
                    [sym("i64")],
                    [sym("attrs"), sym("noguard")],
                    [sym("tailcall"), "rt_equal_bool", sym("a"), sym("b")]
                ],
                cons(
                    [
                        sym("routine"),
                        "rt_w1d_eq_bytes_raw",
                        [[sym("a"), sym("i64")], [sym("la"), sym("i64")], [sym("b"), sym("i64")], [sym("lb"), sym("i64")]],
                        sym("->"),
                        [sym("i64")],
                        [sym("attrs"), sym("noguard")],
                        [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0]],
                        [sym("tailcall"), "rt_w1d_eq_bytes", sym("a"), sym("b"), sym("la")]
                    ],
                    base
                )
            )
        )
    else:
        return base

# Compact Wasm32 2-gen `rt_gc_run` under `--wasm-compact`: drops dead Linux sandbox/ring/THP/sbin/AArch64 branches while
# preserving exact 2-gen minor promotion, major compaction, staged nursery swap, weak-sym sweep, and tight MCU sizing.
# local
def xa_be_wasm_diet_compact_gc_run():
    return [
        [
            sym("routine"),
            "rt_gc_run",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                    [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                    [sym("sz0"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
                    [
                        sym("nsz"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("sz0"), 0],
                            [sym("if"), [sym("u>"), sym("ne"), sym("ns")], [sym("-"), sym("ne"), sym("ns")], 65536],
                            sym("sz0")
                        ]
                    ],
                    [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
                    [
                        sym("used_n"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("ns"), 0], [sym("u>="), sym("cur_hp"), sym("ns")]],
                            [sym("-"), sym("cur_hp"), sym("ns")],
                            0
                        ]
                    ],
                    [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                    [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
                    [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
                    [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
                    [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]],
                    [sym("maj_req"), sym("i64"), [sym("tc-load"), sym("is-major")]]
                ],
                [sym("tc-store"), sym("is-major"), 0],
                [
                    sym("tc-store"),
                    sym("gc-bytes-alloc"),
                    [sym("+"), [sym("tc-load"), sym("gc-bytes-alloc")], sym("used_n")]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("os"), 0], [sym("!="), sym("ns"), 0], [sym("=="), sym("maj_req"), 0]],
                    [
                        sym("let*"),
                        [
                            [sym("isz"), sym("i64"), [sym("if"), [sym("u<"), sym("nsz"), 65536], 65536, sym("nsz")]],
                            [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("isz"), 3, 34, -1, 0]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
                        ],
                        [sym("tc-store"), sym("old-start"), sym("m")],
                        [sym("tc-store"), sym("old-bump"), sym("m")],
                        [sym("tc-store"), sym("old-end"), [sym("+"), sym("m"), sym("isz")]],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("semi-size")], 0],
                            [sym("tc-store"), sym("semi-size"), sym("isz")]
                        ],
                        [sym("set!"), sym("os"), sym("m")],
                        [sym("set!"), sym("ob"), sym("m")],
                        [sym("set!"), sym("oe"), [sym("+"), sym("m"), sym("isz")]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("os"), 0], [sym("=="), sym("ns"), 0]],
                    [
                        sym("let"),
                        [[sym("to_s"), sym("i64"), sym("alt_s")], [sym("to_e"), sym("i64"), sym("alt_e")]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("to_s"), 0],
                                [sym("u<"), [sym("-"), sym("to_e"), sym("to_s")], sym("nsz")]
                            ],
                            [
                                sym("progn"),
                                [sym("tc-store"), sym("old-alt-start"), 0],
                                [sym("tc-store"), sym("old-alt-end"), 0],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("to_s"), 0], [sym("u>"), sym("to_e"), sym("to_s")]],
                                    [sym("sys-void"), sym("munmap"), sym("to_s"), [sym("-"), sym("to_e"), sym("to_s")]]
                                ],
                                [
                                    sym("let"),
                                    [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("nsz"), 3, 34, -1, 0]]],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                                        [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
                                    ],
                                    [sym("set!"), sym("to_s"), sym("m")],
                                    [sym("set!"), sym("to_e"), [sym("+"), sym("m"), sym("nsz")]]
                                ]
                            ]
                        ],
                        [sym("tc-store"), sym("nursery-start"), sym("to_s")],
                        [sym("tc-store"), sym("nursery-end"), sym("to_e")],
                        [sym("tc-store"), sym("nursery-size"), [sym("-"), sym("to_e"), sym("to_s")]],
                        [sym("tc-store"), sym("old-alt-start"), 0],
                        [sym("tc-store"), sym("old-alt-end"), 0],
                        [sym("tc-store"), sym("old-bump"), 0],
                        [sym("tc-store"), sym("remset-count"), 0],
                        [sym("tc-store"), sym("gc-minor-cnt"), [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], 1]],
                        [sym("tc-store"), sym("gc-bytes-live"), 0],
                        [sym("hp-set"), sym("to_s")],
                        [sym("hl-set"), sym("to_e")],
                        [sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("to_s")],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("maj_req"), 0],
                        [sym("!="), sym("ns"), 0],
                        [sym("!="), sym("os"), 0],
                        [sym("u<="), [sym("+"), sym("ob"), sym("used_n")], sym("oe")]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("to_slot"), sym("i64"), [sym("+"), sym("tc"), 56]],
                            [sym("scan_s"), sym("i64"), sym("ob")],
                            [
                                sym("nsz_cur"),
                                sym("i64"),
                                [sym("if"), [sym("u>"), sym("ne"), sym("ns")], [sym("-"), sym("ne"), sym("ns")], 0]
                            ]
                        ],
                        [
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
                        [
                            sym("let"),
                            [
                                [
                                    sym("new_ob"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1s_gc_scan_major_loop",
                                        sym("scan_s"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0],
                                        sym("ns"),
                                        sym("nsz_cur"),
                                        0,
                                        0
                                    ]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0, sym("new_ob")],
                            [sym("call-void"), "rt_w1s_gc_sweep_syms_2gen", sym("tc"), sym("ns"), sym("ne"), 0, 0, 0],
                            [sym("tc-store"), sym("remset-count"), 0],
                            [sym("tc-store"), sym("gc-minor-cnt"), [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], 1]],
                            [sym("tc-store"), sym("gc-bytes-live"), [sym("-"), sym("new_ob"), sym("os")]],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("alt_s"), 0],
                                    [sym("!="), sym("alt_s"), sym("os")],
                                    [sym("u>"), sym("alt_e"), sym("alt_s")]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("u>"), [sym("-"), sym("alt_e"), sym("alt_s")], sym("nsz")],
                                        [
                                            sym("progn"),
                                            [sym("sys-void"), sym("munmap"), sym("ns"), [sym("-"), sym("ne"), sym("ns")]],
                                            [sym("set!"), sym("ns"), sym("alt_s")],
                                            [sym("set!"), sym("ne"), sym("alt_e")],
                                            [sym("tc-store"), sym("nursery-start"), sym("alt_s")],
                                            [sym("tc-store"), sym("nursery-end"), sym("alt_e")],
                                            [sym("tc-store"), sym("nursery-size"), [sym("-"), sym("alt_e"), sym("alt_s")]]
                                        ],
                                        [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]
                                    ],
                                    [sym("tc-store"), sym("old-alt-start"), 0],
                                    [sym("tc-store"), sym("old-alt-end"), 0]
                                ]
                            ],
                            [sym("hp-set"), sym("ns")],
                            [sym("hl-set"), sym("ne")],
                            [sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")],
                            [sym("ret")]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("old_used"),
                            sym("i64"),
                            [sym("if"), [sym("u>="), sym("ob"), sym("os")], [sym("-"), sym("ob"), sym("os")], 0]
                        ],
                        [sym("extra_need"), sym("i64"), [sym("if"), [sym(">"), sym("maj_req"), 1], sym("maj_req"), 0]],
                        [
                            sym("need"),
                            sym("i64"),
                            [sym("+"), [sym("+"), [sym("+"), sym("old_used"), sym("used_n")], sym("extra_need")], 4096]
                        ],
                        [sym("min_sz"), sym("i64"), [sym("and"), [sym("+"), sym("need"), 4095], -4096]],
                        [sym("s0"), sym("i64"), [sym("+"), [sym("tc-load"), sym("semi-size")], sym("nsz")]],
                        [sym("new_sz"), sym("i64"), [sym("if"), [sym("u<"), sym("s0"), 65536], 65536, sym("s0")]],
                        [sym("new_old"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("and"), [sym("u<"), sym("new_sz"), sym("min_sz")], [sym("u<"), sym("new_sz"), 1073741824]],
                        [sym("set!"), sym("new_sz"), [sym("shl"), sym("new_sz"), 1]]
                    ],
                    [sym("if"), [sym("u<"), sym("new_sz"), sym("min_sz")], [sym("set!"), sym("new_sz"), sym("min_sz")]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym(">"), sym("extra_need"), 0],
                            [sym("u>"), sym("new_sz"), [sym("+"), sym("min_sz"), sym("nsz")]]
                        ],
                        [
                            sym("set!"),
                            sym("new_sz"),
                            [sym("and"), [sym("+"), [sym("+"), sym("min_sz"), sym("nsz")], 4095], -4096]
                        ]
                    ],
                    [sym("set!"), sym("new_old"), [sym("sys"), sym("mmap"), 0, sym("new_sz"), 3, 34, -1, 0]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("or"), [sym("<="), sym("new_old"), 0], [sym("u>"), sym("new_old"), -4096]],
                            [sym("u<"), sym("min_sz"), sym("new_sz")]
                        ],
                        [
                            sym("progn"),
                            [sym("set!"), sym("new_sz"), sym("min_sz")],
                            [sym("set!"), sym("new_old"), [sym("sys"), sym("mmap"), 0, sym("new_sz"), 3, 34, -1, 0]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("new_old"), 0], [sym("u>"), sym("new_old"), -4096]],
                        [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("tmp"), sym("ptr"), [sym("alloca"), 8]],
                            [sym("to_slot"), sym("i64"), [sym("ptr->i64"), sym("tmp")]],
                            [
                                sym("nsz_cur"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("ns"), 0], [sym("u>"), sym("ne"), sym("ns")]],
                                    [sym("-"), sym("ne"), sym("ns")],
                                    0
                                ]
                            ],
                            [
                                sym("osz_cur"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("oe"), sym("os")]],
                                    [sym("-"), sym("oe"), sym("os")],
                                    0
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), sym("tmp"), 0, sym("new_old")],
                        [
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
                        [
                            sym("let*"),
                            [
                                [
                                    sym("final_to"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1s_gc_scan_major_loop",
                                        sym("new_old"),
                                        [sym("load"), sym("i64"), sym("tmp"), 0],
                                        sym("ns"),
                                        sym("nsz_cur"),
                                        sym("os"),
                                        sym("osz_cur")
                                    ]
                                ],
                                [sym("live_o"), sym("i64"), [sym("-"), sym("final_to"), sym("new_old")]],
                                [sym("s_need"), sym("i64"), [sym("shl"), sym("live_o"), 1]],
                                [sym("s_cur"), sym("i64"), [sym("if"), [sym("u<"), sym("nsz"), 65536], 65536, sym("nsz")]]
                            ],
                            [
                                sym("call-void"),
                                "rt_w1s_gc_sweep_syms_2gen",
                                sym("tc"),
                                sym("ns"),
                                sym("ne"),
                                sym("os"),
                                sym("oe"),
                                1
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("oe"), sym("os")]],
                                [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]]
                            ],
                            [sym("tc-store"), sym("old-start"), sym("new_old")],
                            [sym("tc-store"), sym("old-end"), [sym("+"), sym("new_old"), sym("new_sz")]],
                            [sym("tc-store"), sym("old-bump"), sym("final_to")],
                            [
                                sym("while"),
                                [sym("and"), [sym("u<="), sym("s_cur"), sym("s_need")], [sym("u<"), sym("s_cur"), 1073741824]],
                                [sym("set!"), sym("s_cur"), [sym("shl"), sym("s_cur"), 1]]
                            ],
                            [sym("tc-store"), sym("semi-size"), sym("s_cur")],
                            [sym("tc-store"), sym("gc-bytes-live"), sym("live_o")],
                            [sym("tc-store"), sym("remset-count"), 0],
                            [sym("tc-store"), sym("gc-major-cnt"), [sym("+"), [sym("tc-load"), sym("gc-major-cnt")], 1]],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("alt_s"), 0],
                                    [sym("!="), sym("alt_s"), sym("os")],
                                    [sym("u>"), sym("alt_e"), sym("alt_s")]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("ns"), 0],
                                        [sym("u>"), [sym("-"), sym("alt_e"), sym("alt_s")], sym("nsz")]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("sys-void"), sym("munmap"), sym("ns"), [sym("-"), sym("ne"), sym("ns")]],
                                        [sym("set!"), sym("ns"), sym("alt_s")],
                                        [sym("set!"), sym("ne"), sym("alt_e")],
                                        [sym("tc-store"), sym("nursery-start"), sym("alt_s")],
                                        [sym("tc-store"), sym("nursery-end"), sym("alt_e")],
                                        [sym("tc-store"), sym("nursery-size"), [sym("-"), sym("alt_e"), sym("alt_s")]]
                                    ],
                                    [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]
                                ]
                            ],
                            [sym("tc-store"), sym("old-alt-start"), 0],
                            [sym("tc-store"), sym("old-alt-end"), 0],
                            [
                                sym("if"),
                                [sym("!="), sym("ns"), 0],
                                [
                                    sym("progn"),
                                    [sym("hp-set"), sym("ns")],
                                    [sym("hl-set"), sym("ne")],
                                    [sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")]
                                ]
                            ],
                            [
                                sym("call-void"),
                                "rt_w1s_old_trim",
                                sym("new_old"),
                                sym("new_sz"),
                                sym("live_o"),
                                sym("extra_need"),
                                [sym("if"), [sym("!="), sym("ns"), 0], [sym("-"), sym("ne"), sym("ns")], 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Compact no-BigInt `rt_w1n_f64_unbox_slow` and `rt_w1d_val_to_f32_bits` when BigInts are provably unconstructible.
# local
def xa_be_wasm_diet_nobig_flt_routines():
    return [
        [
            sym("routine"),
            "rt_w1n_f64_unbox_slow",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_err_not_num"],
            [sym("ret"), [sym("bits->f64"), 0]]
        ],
        [
            sym("routine"),
            "rt_w1d_val_to_f32_bits",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("i32")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 0],
                    [
                        sym("let"),
                        [[sym("v"), sym("i64"), [sym("sar"), sym("w"), 3]]],
                        [sym("if"), [sym("=="), sym("v"), 0], [sym("ret"), [sym("trunc"), sym("i32"), 0]]],
                        [
                            sym("let*"),
                            [
                                [sym("neg"), sym("i64"), [sym("if"), [sym("<"), sym("v"), 0], 1, 0]],
                                [sym("mag"), sym("i64"), [sym("if"), [sym("!="), sym("neg"), 0], [sym("-"), 0, sym("v")], sym("v")]],
                                [sym("lz"), sym("i64"), [sym("clz"), sym("mag")]],
                                [sym("norm64"), sym("i64"), [sym("shl"), sym("mag"), sym("lz")]],
                                [sym("exp"), sym("i64"), [sym("-"), 63, sym("lz")]],
                                [sym("mant"), sym("i64"), [sym("shr"), sym("norm64"), 40]],
                                [sym("rem40"), sym("i64"), [sym("and"), sym("norm64"), 1099511627775]],
                                [sym("rnd"), sym("i64"), [sym("shr"), sym("rem40"), 39]],
                                [sym("stk"), sym("i64"), [sym("and"), sym("rem40"), 549755813887]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("rnd"), 0],
                                    [sym("or"), [sym("!="), sym("stk"), 0], [sym("!="), [sym("and"), sym("mant"), 1], 0]]
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("mant"), [sym("+"), sym("mant"), 1]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("shr"), sym("mant"), 24], 0],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("mant"), [sym("shr"), sym("mant"), 1]],
                                            [sym("set!"), sym("exp"), [sym("+"), sym("exp"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("fbits"),
                                        sym("i64"),
                                        [sym("or"), [sym("shl"), [sym("+"), sym("exp"), 127], 23], [sym("and"), sym("mant"), 8388607]]
                                    ]
                                ],
                                [
                                    sym("ret"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("if"), [sym("!="), sym("neg"), 0], [sym("or"), sym("fbits"), 2147483648], sym("fbits")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("tg"), 5],
                        [
                            sym("=="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                            216
                        ]
                    ],
                    [
                        sym("ret"),
                        [
                            sym("f32->bits"),
                            [sym("f64->f32"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_err_not_num"],
                [sym("ret"), [sym("trunc"), sym("i32"), 0]]
            ]
        ]
    ]

# Zero-heap fixnum-only FFI scalar marshalers when `has-big` is nil and every `i64`/`u64`/`int` export param is guarded.
# local
def xa_be_wasm_diet_ffi_fix_routines():
    return [
        [
            sym("routine"),
            "rt_ffi_i64_to_val",
            [[sym("x"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("s"), sym("i64"), [sym("shl"), sym("x"), 3]]],
                [
                    sym("if"),
                    [sym("!="), [sym("sar"), sym("s"), 3], sym("x")],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_msg_i64ovf"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("ret"), [sym("i64->val"), sym("s")]]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_u64_to_val",
            [[sym("x"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u>"), sym("x"), 1152921504606846975],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_msg_i64ovf"]],
                    [sym("ret"), [None]]
                ]
            ],
            [sym("ret"), [sym("i64->val"), [sym("shl"), sym("x"), 3]]]
        ],
        [
            sym("routine"),
            "rt_ffi_val_to_i64",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
                [sym("if"), [sym("=="), [sym("and"), sym("w"), 7], 0], [sym("ret"), [sym("sar"), sym("w"), 3]]],
                [sym("call-void"), "rt_err_not_num"],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_val_to_u64",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
                [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("w"), 7], 0],
                    [
                        sym("let"),
                        [[sym("n"), sym("i64"), [sym("sar"), sym("w"), 3]]],
                        [
                            sym("if"),
                            [sym("<"), sym("n"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_int_ovf"]],
                                [sym("ret"), 0]
                            ]
                        ],
                        [sym("ret"), sym("n")]
                    ]
                ],
                [sym("call-void"), "rt_err_not_num"],
                [sym("ret"), 0]
            ]
        ]
    ]

# Assemble all compact Wasm32 runtime overrides for raw-level overlay (pruned by closed-world `caps`).
# local
def xa_be_wasm_rt_diet_overrides_for(caps, rt_set, compact_p, ffi_fix_p, mcu_p):
    uses_syms = al_bool((not (caps.get("uses-syms") is None)))
    uses_heap = al_bool((not (caps.get("uses-heap") is None)))
    has_big = al_bool((not (caps.get("has-big") is None)))
    has_flt = (
        al_bool((not (caps.get("has-f64") is None))) or
        (
            al_bool((not (caps.get("has-f64v") is None))) or
            (al_bool((not (caps.get("has-f32v") is None))) or al_bool((not (caps.get("has-f64s") is None))))
        )
    )
    r0 = cons(
        [
            sym("routine"),
            "rt_restore_heap_regs",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("ret")]
        ],
        cons(
            xa_be_wasm_diet_init_tc_routine(uses_syms, uses_heap, mcu_p),
            xa_append_fast(
                xa_be_wasm_diet_gc_hooks(uses_syms, rt_set, compact_p),
                xa_append_fast(
                    xa_be_wasm_diet_eq_routines(caps, has_flt, compact_p),
                    xa_append_fast(
                        xa_be_wasm_diet_hamt_routines(rt_set),
                        xa_append_fast(xa_be_wasm_diet_f32_dot_routines(), xa_be_wasm_diet_sym_routines(True))
                    )
                )
            )
        )
    )
    r0a = (
        r0
        if (not (caps.get("uses-arena") is None))
        else xa_append_fast(
            [
                [
                    sym("routine"),
                    "rt_w1s_arena_grow",
                    [[sym("need"), sym("i64")]],
                    sym("->"),
                    [sym("i64")],
                    [sym("attrs"), sym("noguard")],
                    [sym("ret"), 0]
                ],
                [
                    sym("routine"),
                    "rt_w1s_sync_arenas",
                    [[sym("tc"), sym("i64")], [sym("base_hp"), sym("i64")]],
                    sym("->"),
                    None,
                    [sym("attrs"), sym("noguard")],
                    [sym("ret")]
                ]
            ],
            r0
        )
    )
    r0b = (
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
        if al_truthy(compact_p)
        else r0a
    )
    r0c = (
        r0b
        if (not (caps.get("has-map") is None))
        else xa_append_fast(
            [
                [
                    sym("routine"),
                    "rt_w1d_hnode_eq",
                    [
                        [sym("hn1"), sym("val")],
                        [sym("hn2"), sym("val")],
                        [sym("rem"), sym("i64")],
                        [sym("slim"), sym("i64")]
                    ],
                    sym("->"),
                    [sym("i64")],
                    [sym("attrs"), sym("noguard")],
                    [sym("ret"), 0]
                ],
                [
                    sym("routine"),
                    "rt_w1d_hnode_eq_sb",
                    [
                        [sym("hn1"), sym("val")],
                        [sym("hn2"), sym("val")],
                        [sym("rem"), sym("i64")],
                        [sym("slim"), sym("i64")]
                    ],
                    sym("->"),
                    [sym("i64")],
                    [sym("attrs"), sym("noguard")],
                    [sym("ret"), 0]
                ],
                [
                    sym("routine"),
                    "rt_w1d_hnode_no_nan",
                    [[sym("hn"), sym("val")]],
                    sym("->"),
                    [sym("i64")],
                    [sym("attrs"), sym("noguard")],
                    [sym("ret"), 1]
                ]
            ],
            r0b
        )
    )
    r0d = (
        r0c
        if ((not (caps.get("has-f64s") is None)) or (not (caps.get("has-i64s") is None)))
        else xa_append_fast(
            [
                [
                    sym("routine"),
                    "rt_vec_ref_raw",
                    [[sym("col"), sym("val")], [sym("idx"), sym("val")], [sym("is_i64"), sym("i64")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [sym("call-void"), "rt_err_type"],
                    [sym("ret"), [None]]
                ],
                [
                    sym("routine"),
                    "rt_w1d_eq_cross_struct",
                    [
                        [sym("rs"), sym("val")],
                        [sym("bv"), sym("val")],
                        [sym("is_i64"), sym("i64")],
                        [sym("nrem"), sym("i64")],
                        [sym("slim"), sym("i64")]
                    ],
                    sym("->"),
                    [sym("i64")],
                    [sym("attrs"), sym("noguard")],
                    [sym("ret"), 0]
                ]
            ],
            r0c
        )
    )
    r1a = (
        r0d
        if al_truthy(has_big)
        else xa_append_fast(
            xa_be_wasm_diet_nobig_flt_routines(),
            (xa_append_fast(xa_be_wasm_diet_ffi_fix_routines(), r0d) if al_truthy(ffi_fix_p) else r0d)
        )
    )
    r1 = (r1a if al_truthy(has_flt) else xa_append_fast(xa_be_wasm_diet_no_f64_arith(rt_set), r1a))
    r2 = cons(
        [
            sym("routine"),
            "rt_f64_parse_fast_raw",
            [[sym("s"), sym("val")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]
        ],
        r1
    )
    r3 = xa_append_fast(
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
    )
    return cons(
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

# True when `nm` is a generic arithmetic/formatting dispatcher whose `rt_f64_box` edge only runs if an f64 already exists.
# local
def xa_be_wasm_generic_f64_hub_p(nm):
    return xa_be_wasm_str_case(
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
        ))(True),
        else_(None)
    )

# True when any non-hub surviving raw routine in `ks` calls `rt_f64_box` or `rt_w1d_f64_box`.
# local
def xa_be_wasm_raw_has_f64_prod_p(ks, body_m, td, bclo_tbl):
    if (ks is None):
        return None
    else:
        nm = head(ks)
        bh = (None if al_truthy(xa_be_wasm_generic_f64_hub_p(nm)) else xa_sb_get(nm, body_m))
        refs = (None if (bh is None) else xa_air_rt_raw_scan_body(tail(bh), td, bclo_tbl, None))
        if (al_truthy(xa_air_v_in_list_p("rt_f64_box", refs)) or
            al_truthy(xa_air_v_in_list_p("rt_w1d_f64_box", refs))):
            return True
        else:
            return xa_be_wasm_raw_has_f64_prod_p(tail(ks), body_m, td, bclo_tbl)

# Set capability key `k` in `m` when already set or any runtime producer in `prods` survived in `rt-set`.
# local
def xa_be_wasm_cap_or_rt(m, k, prods, rt_set):
    if ((not (m.get(k) is None)) or al_truthy(xa_be_wasm_blk_live_p(prods, rt_set))):
        return map_put(m, k, True)
    else:
        return m

# Refine closed-world capability flags from raw shaken `visited` + `body-m` before lowering, ensuring
# runtime-constructed BigInts, typed vectors, slices, pids, symbols, arenas, heap, and floats are never missed.
# local
def xa_be_wasm_refine_caps_raw(caps0, visited, body_m, td, bclo_tbl):
    c1 = xa_be_wasm_cap_or_rt(caps0, "has-big", [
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
    ], visited)
    c2 = xa_be_wasm_cap_or_rt(c1, "has-u8v", [
        "rt_b_u8_vec_make",
        "rt_b_u8_vec_from_list",
        "rt_w1d_u8_vec_make_slow",
        "rt_b_f64_vec_mask_filter",
        "rt_b_i32_vec_mask_range",
        "rt_b_sys_fd_read_bytes",
        "rt_b_fd_pread_u8",
        "rt_ffi_read_bytes"
    ], visited)
    c3 = xa_be_wasm_cap_or_rt(c2, "has-i32v", [
        "rt_b_i32_vec_make",
        "rt_b_i32_vec_from_list",
        "rt_w1d_i32_vec_make_slow",
        "rt_b_f64_vec_filter_sel",
        "rt_b_i32_vec_filter_range",
        "rt_b_i32_vec_filter_sel",
        "rt_b_i32_vec_pack_cond",
        "rt_b_i32_vec_add"
    ], visited)
    c4 = xa_be_wasm_cap_or_rt(c3, "has-i64v", [
        "rt_b_i64_vec_make",
        "rt_b_i64_vec_from_list",
        "rt_w1d_i64_vec_make_slow",
        "rt_b_i32_vec_hist",
        "rt_b_i64_vec_radix_part8",
        "rt_ffi_read_i64_vec"
    ], visited)
    c5 = xa_be_wasm_cap_or_rt(c4, "has-f32v", [
        "rt_b_f32_vec_make",
        "rt_b_f32_vec_from_list",
        "rt_w1d_f32_vec_make_slow",
        "rt_b_f32_vec_add",
        "rt_b_f32_vec_scale"
    ], visited)
    c6 = xa_be_wasm_cap_or_rt(c5, "has-f64v", [
        "rt_b_f64_vec_make",
        "rt_b_f64_vec_from_list",
        "rt_w1d_f64_vec_make_slow",
        "rt_b_f32_vec_dot_batch",
        "rt_b_f32_vec_dot_rows",
        "rt_b_i64_vec_hash_sum",
        "rt_b_i64_vec_radix_part8",
        "rt_ffi_read_f64_vec",
        "rt_b_fd_mmap_read_f64_vec"
    ], visited)
    c7 = xa_be_wasm_cap_or_rt(c6, "has-slice", ["rt_b_slice", "rt_w1d_slice_alloc_slow"], visited)
    c7b = xa_be_wasm_cap_or_rt(c7, "has-pid", ["rt_b_spawn", "rt_b_self", "rt_b_make_pid"], visited)
    c7c = xa_be_wasm_cap_or_rt(c7b, "has-ext-bytes", ["rt_ext_bytes_from_str", "rt_ext_bytes_slice", "rt_ffi_ext_bytes_wrap"], visited)
    c7d = xa_be_wasm_cap_or_rt(c7c, "has-mut-bytes", [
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
    ], visited)
    c8 = xa_be_wasm_cap_or_rt(c7d, "uses-syms", [
        "rt_intern_buf",
        "rt_intern_buf_ptr",
        "rt_b_string_to_symbol",
        "rt_str_range_to_sym",
        "rt_init_syms_wasm"
    ], visited)
    c9 = xa_be_wasm_cap_or_rt(c8, "uses-arena", ["rt_arena_enter", "rt_arena_exit", "rt_arena_exit_mv", "rt_w2p_wasm_arena_unwind"], visited)
    c10 = xa_be_wasm_cap_or_rt(c9, "uses-heap", [
        "rt_alloc",
        "rt_alloc_slow",
        "rt_str_alloc",
        "rt_old_alloc",
        "rt_gc_run",
        "rt_b_cons",
        "rt_b_vec",
        "rt_b_map_from_pairs",
        "rt_intern_buf_ptr"
    ], visited)
    c11 = (map_put(c10, "uses-heap", True) if al_truthy(c10.get("uses-syms")) else c10)
    has_f64 = (
        True
        if (not (c11.get("has-f64") is None))
        else (
            True
            if (not (c11.get("has-f64v") is None))
            else (
                True
                if (not (c11.get("has-f32v") is None))
                else (
                    xa_be_wasm_raw_has_f64_prod_p(map_keys(visited), body_m, td, bclo_tbl)
                    if ((not (visited.get("rt_f64_box") is None)) or (not (visited.get("rt_w1d_f64_box") is None)))
                    else None
                )
            )
        )
    )
    if al_truthy(has_f64):
        return map_put(c11, "has-f64", True)
    else:
        return c11

# Overlay Alien-S routine forms `forms` onto `(list body-m alias-m sigs lbl-m form-m ovr-set)`.
# local
def xa_be_wasm_overlay_forms(forms, st, mark_ovr):
    if (forms is None):
        return st
    else:
        f = head(forms)
        if (pairp(f) and al_equal(xa_air_rt_kw_str(head(f)), "routine")):
            hdr = xa_air_rt_parse_routine_hdr(f)
            nm = nth(0, hdr)
            ps = nth(1, hdr)
            rs = nth(2, hdr)
            ats = nth(3, hdr)
            bd = nth(4, hdr)
            ar = (-1 if al_truthy(xa_air_rt_variadic_rt_p(nm)) else xa_list_len(ps))
            return xa_be_wasm_overlay_forms(tail(forms), [
                xa_sb_put(nm, bd, nth(0, st)),
                xa_air_rt_shake_reg_attr_aliases(ats, nm, xa_sb_put(nm, nm, nth(1, st))),
                xa_sb_put(nm, rs, nth(2, st)),
                xa_air_rt_reg_entry_aliases(ats, ar, xa_sb_put(nm, [nm, None, ar], nth(3, st))),
                map_put(nth(4, st), nm, f),
                (map_put(nth(5, st), nm, True) if al_truthy(mark_ovr) else nth(5, st))
            ], mark_ovr)
        else:
            return xa_be_wasm_overlay_forms(tail(forms), st, mark_ovr)

# Collect exact Wasm32 runtime roots from user AIR operands `ops` (`const-p` true only for `h.const`).
# local
def xa_be_wasm_root_ops(ops, dm, const_p, acc):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        a1 = xa_air_v_op_arg1(op)
        acc1 = (cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", acc)) if (al_truthy(const_p) and
            al_eq(tg, sym("imm-sym")) and
            (not al_equal(string_downcase(str(a1)), "t"))) else (cons("rt_init_bigs_wasm", cons("rt_cstr_to_num", acc)) if (al_truthy(const_p) and
            al_eq(tg, sym("imm-i")) and
            numberp(a1) and
            (not f64p(a1)) and
            (not al_truthy(xa_be_a64_fixnum_fits(a1)))) else ((
            lambda e:
                (
                    lambda kd:
                        (cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", acc)) if al_equal(kd, "symbol") else (cons("rt_init_bigs_wasm", cons("rt_cstr_to_num", acc)) if al_equal(kd, "bigint") else (cons(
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
                        ) if (al_equal(kd, "pair") or al_equal(kd, "vec") or al_equal(kd, "map")) else acc)))
                )(("" if (e is None) else nth(0, e)))
        )((None if (dm is None) else dm.get(a1))) if al_eq(tg, sym("imm-data")) else acc)))
        return xa_be_wasm_root_ops(tail(ops), dm, const_p, acc1)

# Collect exact Wasm32 runtime roots from user AIR instructions `i..n-1` onto `acc`.
# local
def xa_be_wasm_root_insts(insts, i, n, dm, acc):
    if (i >= n):
        return acc
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        a0 = xa_be_wasm_root_ops(args, dm, al_equal(op, "h.const"), acc)
        a1 = ((
            lambda cn:
                (cons(cn, a0) if (stringp(cn) and al_truthy(string_eq_at(cn, 0, "rt_"))) else a0)
        )(xa_air_v_callee_name(args)) if (al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.rt")) else ((
            lambda sn:
                (cons(sn, a0) if al_truthy(string_eq_at(sn, 0, "rt_")) else a0)
        )(str(xa_air_v_op_arg1(head(args)))) if al_equal(op, "l.sym.addr") else (cons("rt_cons_slow", cons("rt_alloc_slow", cons("rt_alloc", cons("rt_gc_run", a0)))) if al_equal(op, "l.alloc") else (cons(
            "rt_alloc_slow",
            cons("rt_alloc", cons("rt_gc_run", cons("rt_wasm_alloc_fill", cons("rt_rem_slot", a0))))
        ) if al_equal(op, "l.alloc.fill") else (cons("rt_rem_slot", a0) if al_equal(op, "l.store.wb") else ((
            cons(
                "rt_alloc_clo",
                cons("rt_rem_slot", cons("rt_alloc_slow", cons("rt_gc_run", cons("rt_err_arity_clo", a0))))
            )
            if (xa_list_len(args) > 1)
            else cons("rt_err_arity_clo", a0)
        ) if al_equal(op, "h.clo.new") else (cons("rt_err_notfn", cons("rt_err_arity_clo", a0)) if (al_equal(op, "call.clo") or al_equal(op, "h.mv.call")) else (cons("rt_div_zero", a0) if (al_equal(op, "l.sdiv") or
            al_equal(op, "l.udiv") or
            al_equal(op, "l.srem") or
            al_equal(op, "l.urem")) else (cons(
            "rt_arena_enter",
            cons(
                "rt_arena_exit",
                cons("rt_arena_exit_mv", cons("rt_arena_unwind_to_depth", cons("rt_w2p_wasm_arena_unwind", a0)))
            )
        ) if (al_equal(op, "h.arena.enter") or al_equal(op, "h.arena.exit")) else (cons("rt_wasm_bswap64", a0) if al_equal(op, "l.bswap") else (cons("rt_wasm_mulh", a0) if al_equal(op, "l.mulh") else (cons("rt_wasm_umulh", a0) if al_equal(op, "l.umulh") else (cons(("rt_wasm_sys_" + str(xa_air_v_op_arg1(head(args)))), a0) if al_equal(op, "l.sys") else (cons("rt_fma_soft_f64", cons("rt_fma_soft_f32", a0)) if (al_equal(op, "l.fma") or al_equal(op, "v.fma")) else (cons("rt_fmsub_soft_f64", cons("rt_fmsub_soft_f32", a0)) if (al_equal(op, "l.fmsub") or al_equal(op, "v.fmsub")) else (cons("rt_f16_to_f32", a0) if (al_equal(op, "l.f16.widen") or al_equal(op, "v.f16.widen")) else (cons("rt_f32_to_f16", a0) if (al_equal(op, "l.f16.narrow") or al_equal(op, "v.f16.narrow")) else a0)))))))))))))))))
        return xa_be_wasm_root_insts(insts, al_wrap((i + 1)), n, dm, a1)

# Collect exact Wasm32 runtime roots across blocks `bi..nb-1` of a user function (including `unreachable` -> `rt_err_type`).
# local
def xa_be_wasm_root_blks(blks, bi, nb, dm, acc):
    if (bi >= nb):
        return acc
    else:
        b = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(b)
        a0 = xa_be_wasm_root_insts(insts, 0, xa_air_v_ninsts(insts), dm, acc)
        tm = xa_air_blk_term(b)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        targs = (None if (tm is None) else xa_air_term_args(tm))
        a1 = xa_be_wasm_root_ops(targs, dm, None, a0)
        rg = (
            cons(
                "rt_wasm_retguard",
                cons("rt_wasm_retguard_state", cons("rt_err_i64_val", cons("rt_err_type", a1)))
            )
            if ((not (tm is None)) and (not (xa_be_wasm_retguard(xa_air_term_attrs(tm)) is None)))
            else a1
        )
        a2 = ((
            lambda cn:
                (cons(cn, rg) if (stringp(cn) and al_truthy(string_eq_at(cn, 0, "rt_"))) else rg)
        )(xa_air_v_callee_name(targs)) if (al_equal(top, "tailcall") or al_equal(top, "tailcall.u") or al_equal(top, "tailcall.rt")) else (cons("rt_err_notfn", cons("rt_err_arity_clo", rg)) if al_equal(top, "tailcall.clo") else ((
            lambda k:
                cons(
                    ("rt_b_error" if al_equal(k, "user") else ("rt_wasm_error_str" if al_equal(k, "user_str") else xa_air_rt_trap_label(k))),
                    rg
                )
        )(str(xa_air_v_op_arg1(head(targs)))) if al_equal(top, "trap") else (cons("rt_err_type", rg) if al_equal(top, "unreachable") else rg))))
        return xa_be_wasm_root_blks(blks, al_wrap((bi + 1)), nb, dm, a2)

# Collect exact Wasm32 runtime roots across all user functions `fns`.
# local
def xa_be_wasm_root_fns(fns, dm, acc):
    if (fns is None):
        return acc
    else:
        blks = xa_air_fn_blocks(head(fns))
        return xa_be_wasm_root_fns(tail(fns), dm, xa_be_wasm_root_blks(blks, 0, xa_air_v_nblks(blks), dm, acc))

# True when `s` is a built-in Wasm32 backend intrinsic or unconditionally emitted Wasm static data cell (safe on the
# zero-portable fast path without overlaying `xa-be-wasm-rt-diet-overrides-for`).
# local
def xa_be_wasm_fast_builtin_p(s):
    return (
        al_equal(s, "rt_wasm_memory_size") or
        (
            al_equal(s, "rt_wasm_memory_grow") or
            (
                al_equal(s, "rt_wasm_host_write") or
                (
                    al_equal(s, "rt_wasm_host_read") or
                    (
                        al_equal(s, "rt_wasm_host_exit") or
                        (
                            al_equal(s, "rt_wasm_clock_ns") or
                            (
                                al_equal(s, "rt_wasm_wall_ns") or
                                (
                                    al_equal(s, "rt_wasm_stack_trap") or
                                    (
                                        al_equal(s, "rt_wasm_oob_trap") or
                                        (
                                            al_equal(s, "rt_wasm_sync_memlim") or
                                            (
                                                al_equal(s, "rt_wasm_host_return") or
                                                (
                                                    al_equal(s, "rt_wasm_reset_state") or
                                                    (
                                                        al_equal(s, "rt_wasm_leaf_cold") or
                                                        (
                                                            al_equal(s, "rt_wasm_msg_i64ovf") or
                                                            (
                                                                al_equal(s, "rt_wasm_restore_state") or
                                                                (
                                                                    al_equal(s, "rt_wasm_image_end") or
                                                                    (
                                                                        al_equal(s, "rt_wasm_mmap_base") or
                                                                        (
                                                                            al_equal(s, "rt_wasm_mm_brk") or
                                                                            (
                                                                                al_equal(s, "rt_wasm_mm_free") or
                                                                                (
                                                                                    al_equal(s, "rt_wasm_ffi_base") or
                                                                                    (
                                                                                        al_equal(s, "rt_wasm_ffi_extent") or
                                                                                        (
                                                                                            al_equal(s, "rt_wasm_ffi_free_head") or
                                                                                            (
                                                                                                al_equal(s, "rt_wasm_ffi_limit") or
                                                                                                (
                                                                                                    al_equal(s, "rt_wasm_msg_oob") or
                                                                                                    (
                                                                                                        al_equal(s, "rt_wasm_msg_stk") or
                                                                                                        (
                                                                                                            al_equal(s, "rt_wasm_sp_nl") or
                                                                                                            (
                                                                                                                al_equal(s, "rt_wasm_tail_argv") or
                                                                                                                (
                                                                                                                    al_equal(s, "rt_wasm_scratch_cells") or
                                                                                                                    (
                                                                                                                        al_equal(s, "rt_wasm_static_str_t") or
                                                                                                                        (
                                                                                                                            al_equal(s, "rt_wasm_static_sym_t") or
                                                                                                                            (
                                                                                                                                al_equal(s, "rt_semi_size") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "rt_hash_seed") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "rt_val_empty_str") or
                                                                                                                                        (al_equal(s, "rt_str_empty") or (al_equal(s, "rt_val_t") or al_equal(s, "rt_main_stk_limit")))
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

# True when every symbol in `ks` is either in `own-alias` or a built-in Wasm32 intrinsic/static data cell.
# local
def xa_be_wasm_all_fast_ok_p(ks, own_alias):
    if (ks is None):
        return True
    else:
        s = head(ks)
        if (al_truthy(xa_sb_has_p(s, own_alias)) or al_truthy(xa_be_wasm_fast_builtin_p(s))):
            return xa_be_wasm_all_fast_ok_p(tail(ks), own_alias)
        else:
            return None

# Filter routine forms in `forms` to those visited in `vis` and matching `want-ovr` membership in `ovr-set`.
# local
def xa_be_wasm_pick_forms(forms, vis, ovr_set, want_ovr, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and al_equal(xa_air_rt_kw_str(head(f)), "routine")):
            nm = xa_air_rt_routine_name(f)
            keep = (
                al_bool((not (vis.get(nm) is None))) and
                al_eq(al_bool((not (ovr_set.get(nm) is None))), want_ovr)
            )
            return xa_be_wasm_pick_forms(tail(forms), vis, ovr_set, want_ovr, (cons(f, acc) if al_truthy(keep) else acc))
        else:
            return xa_be_wasm_pick_forms(tail(forms), vis, ovr_set, want_ovr, acc)

# Collect visited own/override forms from `form-m` in deterministic order `names` (deduplicated via `seen`).
# local
def xa_be_wasm_pick_own(names, vis, form_m, seen, acc):
    if (names is None):
        return reverse(acc)
    else:
        nm = head(names)
        if ((vis.get(nm) is None) or (not (seen.get(nm) is None))):
            return xa_be_wasm_pick_own(tail(names), vis, form_m, seen, acc)
        else:
            f = form_m.get(nm)
            return xa_be_wasm_pick_own(tail(names), vis, form_m, map_put(seen, nm, True), (acc if (f is None) else cons(f, acc)))

# True when maps `m1` and `m2` contain the exact same key set (used for monotonic fixpoint convergence).
# local
def xa_be_wasm_map_eq_p(m1, m2):
    return (xa_be_wasm_nf_all_in_p(map_keys(m1), m2) if al_num_eq(al_len(m1), al_len(m2)) else None)

# Compute exact raw-shaking roots for one fixpoint iteration given base `roots`, current `caps`, and previous `vis`.
# local
def xa_be_wasm_rt_iter_roots(roots, caps, vis):
    w0 = (
        xa_append_fast(["rt_gc_run", "rt_alloc_slow", "rt_rem_slot", "rt_wasm_alloc_fill"], roots)
        if al_truthy(caps.get("uses-heap"))
        else roots
    )
    w1 = (
        xa_append_fast(["rt_arena_unwind_to_depth", "rt_w2p_wasm_arena_unwind"], w0)
        if al_truthy(caps.get("uses-arena"))
        else w0
    )
    w2 = (
        cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", w1))
        if al_truthy(caps.get("uses-syms"))
        else w1
    )
    w3 = (
        cons("rt_init_bigs_wasm", cons("rt_cstr_to_num", w2))
        if al_truthy(caps.get("has-big"))
        else w2
    )
    w4 = (
        cons("rt_err_notfn", w3)
        if ((not (vis is None)) and al_truthy(vis.get("rt_call_clo")))
        else w3
    )
    if ((not (vis is None)) and al_truthy(vis.get("rt_call_clo_vec"))):
        return cons("rt_err_notfn", cons("rt_err_not_vec", cons("rt_prim_oob", w4)))
    else:
        return w4

# True when S-expr `x` is a strippable ext-bytes (`sub`/`kind` 64, `code` 22) or mut-bytes (`sub`/`kind` 96, `code` 23)
# atomic equality test under `(strip-eb strip-mb)`.
# local
def xa_be_wasm_eb_atom_test_p(x, strip_eb, strip_mb):
    return (
        (
            (
                (
                    (
                        al_or(
                            (
                                (
                                    ((al_eq(nth(1, x), sym("sub")) or al_eq(nth(1, x), sym("kind"))) and al_equal(nth(2, x), 64)) or
                                    (al_eq(nth(1, x), sym("code")) and al_equal(nth(2, x), 22))
                                )
                                if al_truthy(strip_eb)
                                else None
                            ),
                            lambda: (
                                (
                                    ((al_eq(nth(1, x), sym("sub")) or al_eq(nth(1, x), sym("kind"))) and al_equal(nth(2, x), 96)) or
                                    (al_eq(nth(1, x), sym("code")) and al_equal(nth(2, x), 23))
                                )
                                if al_truthy(strip_mb)
                                else None
                            )
                        )
                        if (tail(tail(tail(x))) is None)
                        else None
                    )
                    if pairp(tail(tail(x)))
                    else None
                )
                if pairp(tail(x))
                else None
            )
            if al_eq(head(x), sym("=="))
            else None
        )
        if pairp(x)
        else None
    )

# True when every element of `xs` satisfies `xa-be-wasm-eb-atom-test-p`.
# local
def xa_be_wasm_eb_all_atoms_p(xs, strip_eb, strip_mb):
    if (xs is None):
        return True
    elif (not al_truthy(xa_be_wasm_eb_atom_test_p(head(xs), strip_eb, strip_mb))):
        return None
    else:
        return xa_be_wasm_eb_all_atoms_p(tail(xs), strip_eb, strip_mb)

# True when S-expr `x` is a strippable test (single equality or `(or ...)` whose arms are all strippable).
# local
def xa_be_wasm_eb_test_p(x, strip_eb, strip_mb):
    return al_or(
        xa_be_wasm_eb_atom_test_p(x, strip_eb, strip_mb),
        lambda: (
            (
                (xa_be_wasm_eb_all_atoms_p(tail(x), strip_eb, strip_mb) if pairp(tail(x)) else None)
                if al_eq(head(x), sym("or"))
                else None
            )
            if pairp(x)
            else None
        )
    )

# Strip unreachable ext-bytes/mut-bytes arms and revert ext-bytes GC bitmasks in one Alien-S expression.
# Uses explicit continuation stack so Stage-0 compliance holds (zero non-tail direct self-recursion).
# local
def xa_be_wasm_strip_eb_expr(expr, strip_eb, strip_mb):
    return xa_be_wasm_strip_eb_step(expr, strip_eb, strip_mb, None)

# Continuation trampoline for `xa-be-wasm-strip-eb-expr`.
# local
def xa_be_wasm_strip_eb_step(x, strip_eb, strip_mb, k):
    if (al_truthy(strip_eb) and al_equal(x, 38306088)):
        return xa_be_wasm_strip_eb_cont(38305832, strip_eb, strip_mb, k)
    elif (al_truthy(strip_eb) and al_equal(x, 577282360)):
        return xa_be_wasm_strip_eb_cont(577282104, strip_eb, strip_mb, k)
    elif (al_truthy(strip_eb) and al_equal(x, 577282362)):
        return xa_be_wasm_strip_eb_cont(577282106, strip_eb, strip_mb, k)
    elif (not pairp(x)):
        return xa_be_wasm_strip_eb_cont(x, strip_eb, strip_mb, k)
    elif (al_eq(head(x), sym("if")) and
        pairp(tail(x)) and
        al_truthy(xa_be_wasm_eb_test_p(nth(1, x), strip_eb, strip_mb)) and
        (tail(tail(tail(x))) is None)):
        return xa_be_wasm_strip_eb_cont([sym("progn")], strip_eb, strip_mb, k)
    else:
        return xa_be_wasm_strip_eb_list(x, None, al_eq(head(x), sym("or")), strip_eb, strip_mb, k)

# Strip elements of list `xs`, dropping strippable tests from `(or ...)` forms and unwrapping 1-arm `(or a)`.
# local
def xa_be_wasm_strip_eb_list(xs, acc, or_p, strip_eb, strip_mb, k):
    if (xs is None):
        res = reverse(acc)
        v = (
            head(tail(res))
            if (al_truthy(or_p) and pairp(res) and pairp(tail(res)) and (tail(tail(res)) is None))
            else res
        )
        return xa_be_wasm_strip_eb_cont(v, strip_eb, strip_mb, k)
    elif (al_truthy(or_p) and al_truthy(xa_be_wasm_eb_test_p(head(xs), strip_eb, strip_mb))):
        return xa_be_wasm_strip_eb_list(tail(xs), acc, or_p, strip_eb, strip_mb, k)
    else:
        return xa_be_wasm_strip_eb_step(head(xs), strip_eb, strip_mb, cons([acc, tail(xs), or_p], k))

# Apply one continuation frame of `xa-be-wasm-strip-eb-step`.
# local
def xa_be_wasm_strip_eb_cont(v, strip_eb, strip_mb, k):
    if (k is None):
        return v
    else:
        fr = head(k)
        return xa_be_wasm_strip_eb_list(nth(1, fr), cons(v, nth(0, fr)), nth(2, fr), strip_eb, strip_mb, tail(k))

# Shared routine names stripped of ext-bytes/mut-bytes arms when those types are absent.
# local
def xa_be_wasm_eb_names():
    return [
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

# Collect routine forms matching `xa-be-wasm-eb-names` into a name -> form map for zero-bloat Wasm32 pruning.
# local
def xa_be_wasm_eb_collect_forms(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        return xa_be_wasm_eb_collect_forms(tail(forms), (
            map_put(acc, nth(1, f), f)
            if (pairp(f) and
                al_equal(xa_air_rt_kw_str(head(f)), "routine") and
                pairp(tail(f)) and
                stringp(nth(1, f)) and
                al_truthy(xa_tgt_impl_has_p(xa_be_wasm_eb_names(), nth(1, f))))
            else acc
        ))

# Produce stripped Wasm32 overrides for shared routines containing kind-64/96 / code-22/23 arms when absent.
# local
def xa_be_wasm_eb_zero_bloat_overrides(caps, eb_fmap, st_base):
    strip_eb = al_bool((not al_truthy(caps.get("has-ext-bytes"))))
    strip_mb = al_bool((not al_truthy(caps.get("has-mut-bytes"))))
    if ((not al_truthy(strip_eb)) and (not al_truthy(strip_mb))):
        return None
    else:
        return xa_be_wasm_eb_zb_loop(xa_be_wasm_eb_names(), eb_fmap, nth(4, st_base), strip_eb, strip_mb, None)

# Lookup and strip each named routine in `nms` from `ovrmap` (preferred) or `base-fmap`, prepending to `acc`.
# local
def xa_be_wasm_eb_zb_loop(nms, base_fmap, ovrmap, strip_eb, strip_mb, acc):
    if (nms is None):
        return acc
    else:
        nm = head(nms)
        f0 = ovrmap.get(nm)
        f = (base_fmap.get(nm) if (f0 is None) else f0)
        return xa_be_wasm_eb_zb_loop(tail(nms), base_fmap, ovrmap, strip_eb, strip_mb, (acc if (f is None) else cons(xa_be_wasm_strip_eb_expr(f, strip_eb, strip_mb), acc)))

# Run monotonic capability-refinement and raw runtime shaking to a genuine fixpoint (fails closed if `rem` exhausts).
# local
def xa_be_wasm_rt_fixpoint(rem, caps, vis, st0, rt_full_set, own_base, base_roots, td, bclo_tbl, compact_p, eb_fmap, ffi_fix_p, mcu_p):
    ovrs0 = xa_append_fast(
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
    )
    st_pre = xa_be_wasm_overlay_forms(ovrs0, st0, True)
    zb = xa_be_wasm_eb_zero_bloat_overrides(caps, eb_fmap, st_pre)
    st = (st_pre if (zb is None) else xa_be_wasm_overlay_forms(zb, st_pre, True))
    w = xa_be_wasm_rt_iter_roots(base_roots, caps, vis)
    vis_next = xa_air_rt_raw_worklist_indexed(w, {}, nth(1, st), nth(0, st), td, bclo_tbl, None)
    caps_next = xa_be_wasm_refine_caps_raw(caps, vis_next, nth(0, st), td, bclo_tbl)
    if ((not (vis is None)) and
        al_truthy(xa_be_wasm_map_eq_p(caps, caps_next)) and
        al_truthy(xa_be_wasm_map_eq_p(vis, vis_next))):
        return [caps_next, vis_next, st]
    elif (rem <= 1):
        raise RuntimeError("xa-be-wasm: runtime capability/shaking fixpoint did not converge")
    else:
        return xa_be_wasm_rt_fixpoint(al_wrap((rem - 1)), caps_next, vis_next, st0, rt_full_set, own_base, base_roots, td, bclo_tbl, compact_p, eb_fmap, ffi_fix_p, mcu_p)

# Collect exact `rt_ffi_*` param marshalers for export-c parameter list `ps`.
# local
def xa_be_wasm_exp_proots(ps, acc):
    if (ps is None):
        return acc
    else:
        return xa_be_wasm_exp_proots(tail(ps), xa_be_wasm_str_case(
            str(tail(head(ps))),
            ("i64"("int", "i32"))(cons("rt_ffi_i64_to_val", acc)),
            ("u64"("u32", "c-ptr"))(cons("rt_ffi_u64_to_val", acc)),
            "bool"(cons("rt_ffi_bool_to_val", acc)),
            "f64"("f32")(cons("rt_ffi_box_f64", acc)),
            "c-str"(cons("rt_ffi_cstr_to_val", acc)),
            "c-bytes"(cons("rt_ffi_cbytes_to_val", acc)),
            "c-mut-bytes"(cons("rt_ffi_cmutbytes_to_val", acc)),
            else_(acc)
        ))

# Collect exact `rt_ffi_*` param and return marshalers required across all export-c descriptors `exps`.
# local
def xa_be_wasm_exp_roots(exps, acc):
    if (exps is None):
        return acc
    else:
        d = head(exps)
        a0 = xa_be_wasm_exp_proots(xa_ffi_exp_params(d), acc)
        return xa_be_wasm_exp_roots(tail(exps), xa_be_wasm_str_case(
            str(xa_ffi_exp_ret(d)),
            "i64"("int")(cons("rt_ffi_val_to_i64", a0)),
            "u64"(cons("rt_ffi_val_to_u64", a0)),
            "i32"(cons("rt_ffi_val_to_i32", a0)),
            "u32"("c-ptr")(cons("rt_ffi_val_to_u32", a0)),
            "bool"(cons("rt_ffi_val_to_bool", a0)),
            "f64"(cons("rt_ffi_val_to_f64", a0)),
            "f32"(cons("rt_ffi_val_to_f32", a0)),
            else_(a0)
        ))

# Scan instructions `i..n-1` of an entry guard block, recording `rt_wasm_chk_i64` vars until the first non-guard op.
# local
def xa_be_wasm_fn_fix_insts(insts, i, n, ok):
    if (i >= n):
        return cons(True, ok)
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if (al_equal(op, "call.rt") and
            al_equal(xa_air_v_callee_name(args), "rt_wasm_chk_i64") and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))):
            return xa_be_wasm_fn_fix_insts(insts, al_wrap((i + 1)), n, map_put(ok, xa_air_v_op_arg1(nth(1, args)), True))
        elif (al_equal(op, "l.val.bits") or
            al_equal(op, "l.and") or
            al_equal(op, "l.eq") or
            al_equal(op, "l.ne") or
            al_equal(op, "h.const") or
            al_equal(op, "h.refine")):
            return xa_be_wasm_fn_fix_insts(insts, al_wrap((i + 1)), n, ok)
        else:
            return cons(None, ok)

# Walk entry fixnum-guard blocks of `fn` (supporting both outlined `rt_wasm_chk_i64` and raw `br` -> `trap i64` diamonds).
# local
def xa_be_wasm_fn_fix_walk(blks, bidx, bi, rem, ok):
    if ((bi is None) or (rem <= 0)):
        return ok
    else:
        b = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(b)
        ni = xa_air_v_ninsts(insts)
        sr = xa_be_wasm_fn_fix_insts(insts, 0, ni, ok)
        ok1 = tail(sr)
        tm = xa_air_blk_term(b)
        if ((head(sr) is None) or (tm is None)):
            return ok1
        else:
            top = str(xa_air_term_op(tm))
            ta = xa_air_term_args(tm)
            if (al_equal(top, "jump") and
                pairp(ta) and
                al_eq(head(head(ta)), sym("blk-ref")) and
                (nth(2, head(ta)) is None)):
                return xa_be_wasm_fn_fix_walk(blks, bidx, bidx.get(nth(1, head(ta))), al_wrap((rem - 1)), ok1)
            elif (al_equal(top, "br") and
                (xa_list_len(ta) >= 3) and
                al_eq(xa_air_v_op_tag(head(ta)), sym("var")) and
                al_eq(head(nth(1, ta)), sym("blk-ref")) and
                (nth(2, nth(1, ta)) is None) and
                al_eq(head(nth(2, ta)), sym("blk-ref")) and
                (nth(2, nth(2, ta)) is None)):
                gv = xa_be_wasm_blk_tag0_var(insts, 0, ni, xa_air_v_op_arg1(head(ta)), {}, {}, {})
                if (gv is None):
                    return ok1
                else:
                    ok_bn = nth(1, (nth(1, ta) if al_truthy(tail(gv)) else nth(2, ta)))
                    tr_bi = bidx.get(nth(1, (nth(2, ta) if al_truthy(tail(gv)) else nth(1, ta))))
                    tb = (None if (tr_bi is None) else xa_air_v_blk_at(blks, tr_bi))
                    ttm = (None if (tb is None) else xa_air_blk_term(tb))
                    tta = (None if (ttm is None) else xa_air_term_args(ttm))
                    if ((not (tb is None)) and
                        al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(tb)), 0) and
                        (not (ttm is None)) and
                        al_equal(str(xa_air_term_op(ttm)), "trap") and
                        al_num_eq(xa_list_len(tta), 2) and
                        al_equal(str(xa_air_v_op_arg1(head(tta))), "i64") and
                        al_eq(xa_air_v_op_tag(nth(1, tta)), sym("var")) and
                        al_equal(xa_air_v_op_arg1(nth(1, tta)), head(gv))):
                        return xa_be_wasm_fn_fix_walk(blks, bidx, bidx.get(ok_bn), al_wrap((rem - 1)), map_put(ok1, head(gv), True))
                    else:
                        return ok1
            else:
                return ok1

# Verify every export-c parameter in `eps` fits in fixnum/imm or is entry-guarded as `i64` in `ok`.
# local
def xa_be_wasm_exp_pfix_p(eps, fps, ok):
    if (eps is None):
        return True
    elif (fps is None):
        return None
    else:
        ty = str(tail(head(eps)))
        pn = xa_air_v_param_name(head(fps))
        if (al_equal(ty, "i32") or al_equal(ty, "u32") or al_equal(ty, "c-ptr") or al_equal(ty, "bool")):
            return xa_be_wasm_exp_pfix_p(tail(eps), tail(fps), ok)
        elif ((al_equal(ty, "i64") or al_equal(ty, "int") or al_equal(ty, "u64")) and
            (not (ok.get(pn) is None))):
            return xa_be_wasm_exp_pfix_p(tail(eps), tail(fps), ok)
        else:
            return None

# True when every export in `exps` has zero heap-allocating params and entry-guards all 64-bit integer params as `i64`.
# local
def xa_be_wasm_exps_fix_p(exps, fns):
    if (exps is None):
        return True
    else:
        d = head(exps)
        fn = xa_be_wasm_find_fn(str(xa_ffi_exp_alien_fn(d)), fns)
        if ((fn is None) or (xa_air_v_nblks(xa_air_fn_blocks(fn)) <= 0)):
            return None
        else:
            blks = xa_air_fn_blocks(fn)
            ep = xa_air_blk_params(xa_air_v_blk_at(blks, 0))
            fps = (xa_air_fn_params(fn) if (ep is None) else ep)
            ok = xa_be_wasm_fn_fix_walk(blks, xa_air_fn_blkidx(fn), 0, 32, {})
            if al_truthy(xa_be_wasm_exp_pfix_p(xa_ffi_exp_params(d), fps, ok)):
                return xa_be_wasm_exps_fix_p(tail(exps), fns)
            else:
                return None

# Find AIR-L function named `nm` in list `fns`, or nil.
def xa_be_wasm_find_fn(nm, fns):
    if (fns is None):
        return None
    elif al_equal(str(xa_air_fn_name(head(fns))), nm):
        return head(fns)
    else:
        return xa_be_wasm_find_fn(nm, tail(fns))

# Build and tree-shake the Wasm runtime with optional MCU zero-pointer-FFI shaking (`allow-mcu`).
def xa_be_wasm_build_rt_mode(td, lmod, cmod, dm, bclo_flbls, bclo_refs0, exps, exts, caps0, lib_p, allow_mcu):
    bclo_tbl = xa_air_rt_bclo_table()
    ufns = xa_air_mod_funcs(lmod)
    ffi_fix_p = (xa_be_wasm_exps_fix_p(exps, ufns) if pairp(exps) else None)
    caps_in = (xa_be_wasm_analyze_caps(lmod, dm, None, exts, bclo_flbls) if al_truthy(ffi_fix_p) else caps0)
    mcu_p = (
        xa_be_wasm_mcu_cand_p(td, lib_p, caps_in, exps, exts, bclo_flbls, ufns)
        if al_truthy(allow_mcu)
        else None
    )
    seed_rt = (
        ["rt_init_main_tc"]
        if al_truthy(mcu_p)
        else ["rt_init_main_tc", "rt_wasm_ffi_alloc", "rt_wasm_ffi_free"]
    )
    r0 = xa_be_wasm_root_fns(ufns, dm, xa_append_fast(bclo_flbls, seed_rt))
    r1 = (cons("rt_err_arity_clo", r0) if pairp(bclo_flbls) else r0)
    r2 = (xa_be_wasm_exp_roots(exps, r1) if pairp(exps) else r1)
    r3a = (
        cons("rt_ffi_cleanup_unwind", r2)
        if (pairp(exts) or al_truthy(caps_in.get("uses-ffi-cleanup")))
        else r2
    )
    r3 = (
        cons("rt_ffi_handle_poison_busy", r3a)
        if (al_truthy(xa_tgt_impl_has_p(r0, "rt_ffi_handle_take")) or
            al_truthy(xa_tgt_impl_has_p(r0, "rt_ffi_handle_new")))
        else r3a
    )
    r4 = (
        xa_append_fast(
            [
                "rt_arena_unwind_to_depth",
                "rt_w2p_wasm_arena_unwind",
                "rt_arena_enter",
                "rt_arena_exit",
                "rt_arena_exit_mv"
            ],
            r3
        )
        if al_truthy(caps_in.get("uses-arena"))
        else r3
    )
    r5 = (
        cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", r4))
        if al_truthy(caps_in.get("uses-syms"))
        else r4
    )
    r6 = (
        cons("rt_init_bigs_wasm", cons("rt_cstr_to_num", r5))
        if al_truthy(caps_in.get("has-big"))
        else r5
    )
    own_base = xa_append_fast(
        xa_be_wasm_rt_sys_routines(),
        xa_append_fast(xa_be_wasm_rt_helper_routines(), xa_be_wasm_rt_ffi_routines())
    )
    fast_try = (
        al_bool((caps_in.get("uses-heap") is None)) and
        (
            al_bool((caps_in.get("uses-syms") is None)) and
            (
                al_bool((caps_in.get("uses-arena") is None)) and
                (
                    al_bool((caps_in.get("uses-ffi-cleanup") is None)) and
                    (al_bool((exps is None)) and (al_bool((exts is None)) and al_bool((bclo_flbls is None))))
                )
            )
        )
    )
    fast_forms = (
        cons(
            xa_be_wasm_diet_init_tc_routine(None, None, None),
            cons(
                [
                    sym("routine"),
                    "rt_restore_heap_regs",
                    None,
                    sym("->"),
                    None,
                    [sym("attrs"), sym("noguard")],
                    [sym("ret")]
                ],
                cons(
                    [
                        sym("routine"),
                        "rt_sb_stack_err",
                        None,
                        sym("->"),
                        None,
                        [sym("attrs"), sym("noguard"), sym("noreturn")],
                        [sym("call-void"), "rt_wasm_stack_trap"],
                        [sym("ret")]
                    ],
                    own_base
                )
            )
        )
        if al_truthy(fast_try)
        else None
    )
    fst = (
        xa_be_wasm_overlay_forms(fast_forms, [{}, {}, xa_be_wasm_intrinsic_sigs(xa_air_rt_default_sigs()), {}, {}, {}], True)
        if al_truthy(fast_try)
        else None
    )
    fvis = (
        xa_air_rt_raw_worklist_indexed(r6, {}, nth(1, fst), nth(0, fst), td, bclo_tbl, None)
        if al_truthy(fast_try)
        else None
    )
    if (al_truthy(fast_try) and al_truthy(xa_be_wasm_all_fast_ok_p(map_keys(fvis), nth(1, fst)))):
        ofrms = xa_be_wasm_pick_own(map_keys(nth(5, fst)), fvis, nth(4, fst), {}, None)
        ofns = xa_air_rt_lower_routines(ofrms, td, nth(2, fst))
        return [None, ofns, {}, {}, None, caps_in, bclo_refs0, None]
    else:
        return xa_be_wasm_build_rt_general(td, cmod, r6, own_base, bclo_refs0, bclo_tbl, caps_in, ffi_fix_p, mcu_p)

# General single-pass Wasm32 runtime builder when at least one portable runtime routine is reachable.
# local
def xa_be_wasm_build_rt_general(td, cmod, roots, own_base, bclo_refs0, bclo_tbl, caps0, ffi_fix_p, mcu_p):
    wo = nth(8, td)
    compact_p = (al_bool((not (wo is None))) and al_bool((not (wo.get("compact") is None))))
    forms = xa_air_rt_full_merged_forms_for(td)
    maps = xa_air_rt_raw_build_maps_and_lbls(
        forms,
        {},
        {},
        xa_be_wasm_intrinsic_sigs(xa_air_rt_default_sigs()),
        None,
        {}
    )
    st0 = [nth(0, maps), nth(1, maps), nth(2, maps), nth(4, maps), {}, {}]
    rt_full_set = nth(0, maps)
    sys_roots = [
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
    ]
    base_roots = xa_append_fast(sys_roots, roots)
    eb_fmap = xa_be_wasm_eb_collect_forms(forms, {})
    fp = xa_be_wasm_rt_fixpoint(16, caps0, None, st0, rt_full_set, own_base, base_roots, td, bclo_tbl, compact_p, eb_fmap, ffi_fix_p, mcu_p)
    caps = nth(0, fp)
    vis = nth(1, fp)
    st = nth(2, fp)
    dr = xa_air_rt_split_mod_items(forms, None, None)
    rt_mod_data = xa_air_rt_raw_live_data(head(dr), vis, None)
    rfns_raw = xa_be_wasm_pick_forms(tail(dr), vis, nth(5, st), None, None)
    own_raw = xa_be_wasm_pick_own(map_keys(nth(5, st)), vis, nth(4, st), {}, None)
    rfns = xa_air_rt_lower_routines(rfns_raw, td, nth(2, st))
    own_fns = xa_air_rt_lower_routines(own_raw, td, nth(2, st))
    rt_mod = xa_air_mk_mod("xa_rt_full", rt_mod_data, xa_append_fast(rfns, own_fns), ["privileged"])
    bclo_refs1 = xa_air_m4b_merge_bclos(bclo_refs0, xa_air_rt_collect_bclo_refs(rt_mod, cmod))
    rt_dm = xa_air_build_data_map_loop(rt_mod_data, {})
    rt_lbl_map = xa_air_rt_add_tramp_lbls(nth(3, st))
    return [rfns, own_fns, rt_dm, rt_lbl_map, rt_mod_data, caps, bclo_refs1, mcu_p]

# Return the first missing runtime dependency name for stub `nm` in `mc`, or nil when all required helpers exist.
def xa_be_wasm_stub_missing_dep(nm, mc):
    return xa_be_wasm_str_case(
        nm,
        "rt_gc_entry"(("rt_gc_run" if (xa_be_wasm_fn_info("rt_gc_run", mc) is None) else None)),
        "rt_call_clo"(("rt_err_notfn" if (xa_be_wasm_fn_info("rt_err_notfn", mc) is None) else None)),
        "rt_call_clo_vec"(("rt_err_notfn" if (xa_be_wasm_fn_info("rt_err_notfn", mc) is None) else ("rt_err_not_vec" if (xa_be_wasm_fn_info("rt_err_not_vec", mc) is None) else ("rt_prim_oob" if (xa_be_wasm_fn_info("rt_prim_oob", mc) is None) else None)))),
        "__wasm_alloc_hdr"(("rt_alloc_slow" if (xa_be_wasm_fn_info("rt_alloc_slow", mc) is None) else None)),
        ("__wasm_sdiv"("__wasm_udiv", "__wasm_srem", "__wasm_urem"))(("rt_div_zero" if (xa_be_wasm_fn_info("rt_div_zero", mc) is None) else None)),
        else_(None)
    )

# Fail closed at build time if any reachable stub in `live-seen` is missing a required runtime dependency.
def xa_be_wasm_verify_live_stubs(specs, live_seen, mc):
    if (specs is None):
        return True
    else:
        nm = nth(0, head(specs))
        idx = xa_be_wasm_fidx(nm, mc)
        dep = (None if (live_seen.get(idx) is None) else xa_be_wasm_stub_missing_dep(nm, mc))
        if (not (dep is None)):
            raise RuntimeError(("xa-be-wasm: reachable stub " + nm + " missing required runtime helper " + dep))
        else:
            return xa_be_wasm_verify_live_stubs(tail(specs), live_seen, mc)

# True when runtime builtin `nm` always returns a tagged string (tag 2).
# local
def xa_be_wasm_str_rt_p(nm):
    return xa_be_wasm_str_case(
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
        ))(True),
        else_(None)
    )

# True when `fn` mentions any `rt_b_print`, `rt_b_print_err`, `rt_b_str`, or single-arg `trap user`.
# local
def xa_be_wasm_fn_has_ps_p(blks, bi, nb):
    if (bi >= nb):
        return None
    else:
        b = xa_air_v_blk_at(blks, bi)
        tm = xa_air_blk_term(b)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        targs = (None if (tm is None) else xa_air_term_args(tm))
        tn = (xa_air_v_callee_name(targs) if al_equal(top, "tailcall.rt") else None)
        is_uerr = (
            al_equal(top, "trap") and
            (
                al_bool(al_num_eq(xa_list_len(targs), 2)) and
                al_equal(str(xa_air_v_op_arg1(head(targs))), "user")
            )
        )
        if (al_equal(tn, "rt_b_print") or
            al_equal(tn, "rt_b_print_err") or
            al_equal(tn, "rt_b_str") or
            al_truthy(is_uerr) or
            al_truthy(xa_be_wasm_insts_has_ps_p(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b))))):
            return True
        else:
            return xa_be_wasm_fn_has_ps_p(blks, al_wrap((bi + 1)), nb)

# Helper for `xa-be-wasm-fn-has-ps-p` over block instructions `i..n-1`.
# local
def xa_be_wasm_insts_has_ps_p(insts, i, n):
    if (i >= n):
        return None
    else:
        ins = xa_air_v_inst_at(insts, i)
        cn = (
            xa_air_v_callee_name(xa_air_inst_args(ins))
            if al_equal(str(xa_air_inst_op(ins)), "call.rt")
            else None
        )
        if (al_equal(cn, "rt_b_print") or al_equal(cn, "rt_b_print_err") or al_equal(cn, "rt_b_str")):
            return True
        else:
            return xa_be_wasm_insts_has_ps_p(insts, al_wrap((i + 1)), n)

# Collect direct string-typed and fixnum-typed SSA defs across instructions `i..n-1` into `(cons sm fm)`.
# local
def xa_be_wasm_sf_insts(insts, i, n, dm, sm, fm):
    if (i >= n):
        return cons(sm, fm)
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        if ((ds is None) or pairp(tail(ds))):
            return xa_be_wasm_sf_insts(insts, al_wrap((i + 1)), n, dm, sm, fm)
        else:
            dn = xa_air_v_dst_name(head(ds))
            op = str(xa_air_inst_op(ins))
            args = xa_air_inst_args(ins)
            fk = xa_air_h2l_extract_fact_kind(xa_air_inst_facts(ins))
            is_s = (
                True
                if al_equal(fk, "string")
                else al_or(
                    (
                        (
                            (
                                True
                                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-str"))
                                else (
                                    (
                                        lambda e:
                                            (pairp(e) and al_equal(nth(0, e), "string"))
                                    )((None if (dm is None) else dm.get(xa_air_v_op_arg1(head(args)))))
                                    if al_eq(xa_air_v_op_tag(head(args)), sym("imm-data"))
                                    else None
                                )
                            )
                            if pairp(args)
                            else None
                        )
                        if al_equal(op, "h.const")
                        else None
                    ),
                    lambda: (
                        True
                        if (al_equal(op, "l.tag") and
                            pairp(tail(args)) and
                            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                            al_equal(xa_air_v_op_arg1(nth(1, args)), 2))
                        else (xa_be_wasm_str_rt_p(xa_air_v_callee_name(args)) if al_equal(op, "call.rt") else None)
                    )
                )
            )
            is_f = (
                True
                if al_equal(fk, "fix")
                else (
                    True
                    if al_equal(op, "l.fix.word")
                    else (
                        (
                            (
                                (
                                    (
                                        xa_be_a64_fixnum_fits(xa_air_v_op_arg1(head(args)))
                                        if (not f64p(xa_air_v_op_arg1(head(args))))
                                        else None
                                    )
                                    if numberp(xa_air_v_op_arg1(head(args)))
                                    else None
                                )
                                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-i"))
                                else None
                            )
                            if pairp(args)
                            else None
                        )
                        if al_equal(op, "h.const")
                        else None
                    )
                )
            )
            return xa_be_wasm_sf_insts(insts, al_wrap((i + 1)), n, dm, (map_put(sm, dn, True) if al_truthy(is_s) else sm), (map_put(fm, dn, True) if al_truthy(is_f) else fm))

# Collect `(blk-ref name args)` nodes from an operand worklist `stk` onto `acc` (100% tail-recursive).
# local
def xa_be_wasm_collect_brefs(stk, acc):
    if (not pairp(stk)):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if (not pairp(x)):
            return xa_be_wasm_collect_brefs(rem, acc)
        elif al_eq(head(x), sym("blk-ref")):
            return xa_be_wasm_collect_brefs(rem, cons(x, acc))
        elif al_eq(head(x), sym("var")):
            return xa_be_wasm_collect_brefs(rem, acc)
        elif symbolp(head(x)):
            return xa_be_wasm_collect_brefs(cons(tail(x), rem), acc)
        else:
            return xa_be_wasm_collect_brefs(cons(head(x), cons(tail(x), rem)), acc)

# Collect `(blk-ref ...)` nodes from block instructions `i..n-1` (covers `h.catch.enter` handler edges).
# local
def xa_be_wasm_inst_brefs(insts, i, n, acc):
    if (i >= n):
        return acc
    else:
        ins = xa_air_v_inst_at(insts, i)
        return xa_be_wasm_inst_brefs(insts, al_wrap((i + 1)), n, xa_be_wasm_collect_brefs(xa_air_inst_args(ins), acc))

# Collect direct `(sm fm)` facts and per-block outgoing `(blk-ref ...)` edges (instructions + terminators).
# local
def xa_be_wasm_sf_blks(blks, bi, nb, dm, sm, fm, bmap, raw_edges):
    if (bi >= nb):
        return [sm, fm, bmap, raw_edges]
    else:
        b = xa_air_v_blk_at(blks, bi)
        bn = xa_air_blk_name(b)
        insts = xa_air_blk_insts(b)
        ni = xa_air_v_ninsts(insts)
        sf = xa_be_wasm_sf_insts(insts, 0, ni, dm, sm, fm)
        tm = xa_air_blk_term(b)
        eb0 = xa_be_wasm_inst_brefs(insts, 0, ni, None)
        ebs = (eb0 if (tm is None) else xa_be_wasm_collect_brefs(xa_air_term_args(tm), eb0))
        return xa_be_wasm_sf_blks(blks, al_wrap((bi + 1)), nb, dm, head(sf), tail(sf), map_put(bmap, bn, b), map_put(raw_edges, bn, ebs))

# Compute the exact set of block names reachable from entry worklist `wl` over `raw-edges`.
# local
def xa_be_wasm_cfg_reach(wl, reach, raw_edges):
    if (wl is None):
        return reach
    elif (not (reach.get(head(wl)) is None)):
        return xa_be_wasm_cfg_reach(tail(wl), reach, raw_edges)
    else:
        bn = head(wl)
        return xa_be_wasm_cfg_reach(xa_air_ipa_fwd_names(raw_edges.get(bn), tail(wl)), map_put(reach, bn, True), raw_edges)

# Record reachable outgoing edges `brs` from `src-bn` into `(list in-cnt rpreds rincs)` (counting multiplicity).
# local
def xa_be_wasm_add_reach_edges(brs, src_bn, in_cnt, rpreds, rincs):
    if (brs is None):
        return [in_cnt, rpreds, rincs]
    else:
        br = head(brs)
        tn = nth(1, br)
        as_ = nth(2, br)
        c = in_cnt.get(tn)
        return xa_be_wasm_add_reach_edges(tail(brs), src_bn, map_put(in_cnt, tn, (1 if (c is None) else al_wrap((c + 1)))), map_put(rpreds, tn, cons(src_bn, rpreds.get(tn))), (rincs if (as_ is None) else map_put(rincs, tn, cons(cons(src_bn, as_), rincs.get(tn)))))

# Build `(list in-cnt rpreds rincs)` restricted to edges leaving reachable blocks in `reach`.
# local
def xa_be_wasm_build_reach_cfg(blks, bi, nb, reach, raw_edges, in_cnt, rpreds, rincs):
    if (bi >= nb):
        return [in_cnt, rpreds, rincs]
    else:
        bn = xa_air_blk_name(xa_air_v_blk_at(blks, bi))
        if (reach.get(bn) is None):
            return xa_be_wasm_build_reach_cfg(blks, al_wrap((bi + 1)), nb, reach, raw_edges, in_cnt, rpreds, rincs)
        else:
            st = xa_be_wasm_add_reach_edges(raw_edges.get(bn), bn, in_cnt, rpreds, rincs)
            return xa_be_wasm_build_reach_cfg(blks, al_wrap((bi + 1)), nb, reach, raw_edges, nth(0, st), nth(1, st), nth(2, st))

# Scan block instructions for `(l.eq (l.and (l.val.bits v) 7) 2)` tag-2 guard on `cond-nm`; return `v` or nil.
# local
def xa_be_wasm_blk_tag2_var(insts, i, n, cond_nm, bm, am, em):
    if (i >= n):
        return em.get(cond_nm)
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        bm1 = (
            map_put(bm, dn, xa_air_v_op_arg1(head(args)))
            if (al_truthy(dn) and
                al_equal(op, "l.val.bits") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")))
            else bm
        )
        am1 = (
            map_put(am, dn, bm1.get(xa_air_v_op_arg1(head(args))))
            if (al_truthy(dn) and
                al_equal(op, "l.and") and
                pairp(tail(args)) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, args)), 7) and
                al_truthy(bm1.get(xa_air_v_op_arg1(head(args)))))
            else am
        )
        em1 = (
            map_put(em, dn, am1.get(xa_air_v_op_arg1(head(args))))
            if (al_truthy(dn) and
                al_equal(op, "l.eq") and
                pairp(tail(args)) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, args)), 2) and
                al_truthy(am1.get(xa_air_v_op_arg1(head(args)))))
            else em
        )
        return xa_be_wasm_blk_tag2_var(insts, al_wrap((i + 1)), n, cond_nm, bm1, am1, em1)

# Attach tag-2 guard var `gv` strictly to single-predecessor true-branch targets (`in-cnt[tn] == 1`, `tn != entry`,
# `tn != g`, `tn != fn-blk`), never to the guard block `g` itself or any block before it.
# local
def xa_be_wasm_seed_guards(blks, bi, nb, entry, reach, in_cnt, sg):
    if (bi >= nb):
        return sg
    else:
        b = xa_air_v_blk_at(blks, bi)
        bn = xa_air_blk_name(b)
        if (reach.get(bn) is None):
            return xa_be_wasm_seed_guards(blks, al_wrap((bi + 1)), nb, entry, reach, in_cnt, sg)
        else:
            tm = xa_air_blk_term(b)
            top = ("" if (tm is None) else str(xa_air_term_op(tm)))
            targs = (None if (tm is None) else xa_air_term_args(tm))
            sg1 = (
                (
                    lambda tn:
                        (
                            lambda fn:
                                (
                                    lambda ic:
                                        (
                                            (
                                                lambda gv:
                                                    (sg if (gv is None) else map_put(sg, tn, gv))
                                            )(xa_be_wasm_blk_tag2_var(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), xa_air_v_op_arg1(head(targs)), {}, {}, {}))
                                            if ((not al_equal(tn, entry)) and
                                                (not al_equal(tn, bn)) and
                                                (not al_equal(tn, fn)) and
                                                al_num_eq(ic, 1))
                                            else sg
                                        )
                                )((lambda v: (0 if (v is None) else v))(in_cnt.get(tn)))
                        )(nth(1, nth(2, targs)))
                )(nth(1, nth(1, targs)))
                if (al_equal(top, "br") and
                    (xa_list_len(targs) >= 3) and
                    al_eq(xa_air_v_op_tag(head(targs)), sym("var")) and
                    al_eq(head(nth(1, targs)), sym("blk-ref")) and
                    al_eq(head(nth(2, targs)), sym("blk-ref")))
                else sg
            )
            return xa_be_wasm_seed_guards(blks, al_wrap((bi + 1)), nb, entry, reach, in_cnt, sg1)

# Intersect key sets of map `m1` (keys `ks`) and map `m2` into `acc`.
def xa_be_wasm_map_inter(ks, m2, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xa_be_wasm_map_inter(tail(ks), m2, (acc if (m2.get(k) is None) else map_put(acc, k, True)))

# Intersect predecessor guard maps across `preds` in `eff` (missing entry = `'top`).
# local
def xa_be_wasm_pred_inter(preds, eff, acc):
    if (preds is None):
        return acc
    else:
        pv = eff.get(head(preds))
        if (pv is None):
            return xa_be_wasm_pred_inter(tail(preds), eff, acc)
        elif al_eq(acc, sym("top")):
            return xa_be_wasm_pred_inter(tail(preds), eff, pv)
        else:
            return xa_be_wasm_pred_inter(tail(preds), eff, xa_be_wasm_map_inter(map_keys(acc), pv, {}))

# One forward must-analysis pass computing per-block guard-proven string vars `eff` (intersection of preds union seed).
# local
def xa_be_wasm_eff_pass(blks, bi, nb, entry, reach, rpreds, sg, eff, changed):
    if (bi >= nb):
        return cons(eff, changed)
    else:
        bn = xa_air_blk_name(xa_air_v_blk_at(blks, bi))
        if (al_equal(bn, entry) or (reach.get(bn) is None)):
            return xa_be_wasm_eff_pass(blks, al_wrap((bi + 1)), nb, entry, reach, rpreds, sg, eff, changed)
        else:
            inter = xa_be_wasm_pred_inter(rpreds.get(bn), eff, sym("top"))
            if al_eq(inter, sym("top")):
                return xa_be_wasm_eff_pass(blks, al_wrap((bi + 1)), nb, entry, reach, rpreds, sg, eff, changed)
            else:
                gv = sg.get(bn)
                nxt = (inter if (gv is None) else map_put(inter, gv, True))
                old = eff.get(bn)
                diff = (al_bool((old is None)) or al_bool((not al_truthy(xa_be_wasm_map_eq_p(old, nxt)))))
                return xa_be_wasm_eff_pass(blks, al_wrap((bi + 1)), nb, entry, reach, rpreds, sg, (map_put(eff, bn, nxt) if al_truthy(diff) else eff), (changed if al_truthy(changed) else diff))

# Iterate forward must-analysis to fixed point, returning `eff` mapping each reachable block to its guarded string vars.
# local
def xa_be_wasm_eff_loop(blks, nb, entry, reach, rpreds, sg, eff):
    pr = xa_be_wasm_eff_pass(blks, 0, nb, entry, reach, rpreds, sg, eff, None)
    if al_truthy(tail(pr)):
        return xa_be_wasm_eff_loop(blks, nb, entry, reach, rpreds, sg, head(pr))
    else:
        return head(pr)

# Compute flow-sensitive per-block guarded string-var maps `eff` (empty map when no tag-2 guards exist).
# local
def xa_be_wasm_compute_eff(blks, nb, entry, reach, rpreds, sg):
    if al_num_eq(al_len(sg), 0):
        return {}
    else:
        return xa_be_wasm_eff_loop(blks, nb, entry, reach, rpreds, sg, map_put({}, entry, {}))

# Look up guard-proven string map for block `bn` (nil when absent or unreachable).
# local
def xa_be_wasm_blk_gm(bn, eff):
    v = eff.get(bn)
    if mapp(v):
        return v
    else:
        return None

# True when SSA var `v` is proven a string either unconditionally (`sm`) or on entry to the current block (`gm`).
# local
def xa_be_wasm_is_str_var_p(v, sm, gm):
    return (
        al_bool((not (sm.get(v) is None))) or
        (al_bool((not (gm is None))) and al_bool((not (gm.get(v) is None))))
    )

# True when every reachable incoming `(pred . args)` edge in `iedges` passes a string-proven var at index `k`.
# local
def xa_be_wasm_all_inc_str_p(iedges, k, sm, eff):
    if (iedges is None):
        return True
    elif al_truthy((
        lambda ie:
            (
                lambda op:
                    (
                        (
                            xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(op), sm, xa_be_wasm_blk_gm(head(ie), eff))
                            if al_eq(xa_air_v_op_tag(op), sym("var"))
                            else None
                        )
                        if pairp(op)
                        else None
                    )
            )(nth(k, tail(ie)))
    )(head(iedges))):
        return xa_be_wasm_all_inc_str_p(tail(iedges), k, sm, eff)
    else:
        return None

# Check block parameters `ps` from index `k` against reachable incoming `iedges` and add all-string params to `sm`.
# local
def xa_be_wasm_bparam_loop(ps, k, iedges, sm, eff):
    if (ps is None):
        return sm
    else:
        pn = xa_air_v_param_name(head(ps))
        return xa_be_wasm_bparam_loop(tail(ps), al_wrap((k + 1)), iedges, (
            map_put(sm, pn, True)
            if ((sm.get(pn) is None) and al_truthy(xa_be_wasm_all_inc_str_p(iedges, k, sm, eff)))
            else sm
        ), eff)

# One pass marking block parameters of reachable non-entry, non-handler blocks whose every incoming edge carries a proven string.
# local
def xa_be_wasm_bparam_pass(blks, bi, nb, reach, in_cnt, rincs, eff, sm):
    if (bi >= nb):
        return sm
    else:
        b = xa_air_v_blk_at(blks, bi)
        bn = xa_air_blk_name(b)
        ps = xa_air_blk_params(b)
        ic = in_cnt.get(bn)
        iedges = (
            None
            if (al_num_eq(bi, 0) or
                (ps is None) or
                (reach.get(bn) is None) or
                (ic is None) or
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "handler")))
            else (
                lambda es:
                    (es if ((not (es is None)) and al_num_eq(xa_list_len(es), ic)) else None)
            )(rincs.get(bn))
        )
        return xa_be_wasm_bparam_pass(blks, al_wrap((bi + 1)), nb, reach, in_cnt, rincs, eff, (sm if (iedges is None) else xa_be_wasm_bparam_loop(ps, 0, iedges, sm, eff)))

# Propagate string-proven block parameters across reachable blocks to fixed point.
# local
def xa_be_wasm_bparam_strs(blks, nb, reach, in_cnt, rincs, eff, sm):
    sm1 = xa_be_wasm_bparam_pass(blks, 0, nb, reach, in_cnt, rincs, eff, sm)
    if (al_len(sm1) > al_len(sm)):
        return xa_be_wasm_bparam_strs(blks, nb, reach, in_cnt, rincs, eff, sm1)
    else:
        return sm1

# True when every operand in `ops` is a var proven string in `(sm, gm)`.
# local
def xa_be_wasm_all_str_ops_p(ops, sm, gm):
    if (ops is None):
        return True
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and
        al_truthy(xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(head(ops)), sm, gm))):
        return xa_be_wasm_all_str_ops_p(tail(ops), sm, gm)
    else:
        return None

# Emit prefix `rt_wasm_print_str_sp` calls for `ops[0..len-2]` onto reversed `acc`, returning `(cons last-op acc)`.
# local
def xa_be_wasm_emit_print_sp_pfx(fd, ops, src, attrs, acc):
    if (tail(ops) is None):
        return cons(head(ops), acc)
    else:
        return xa_be_wasm_emit_print_sp_pfx(fd, tail(ops), src, attrs, cons(
            xa_air_mk_inst(
                None,
                "call.rt",
                [[sym("imm-sym"), "rt_wasm_print_str_sp"], [sym("imm-i"), fd], head(ops)],
                None,
                src,
                attrs
            ),
            acc
        ))

# Detect a tag-0 fixnum guard `((l.and (l.val.bits x) 7) == 0)` or `(!= 0)` in block `insts` for `cond-nm`.
# Returns `(cons var eq-p)` (`eq-p` true when `cond-nm` true implies fixnum, false when `cond-nm` false implies fixnum).
# local
def xa_be_wasm_blk_tag0_var(insts, i, n, cond_nm, bm, am, em):
    if (i >= n):
        return em.get(cond_nm)
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        bm1 = (
            map_put(bm, dn, xa_air_v_op_arg1(head(args)))
            if (al_truthy(dn) and
                al_equal(op, "l.val.bits") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")))
            else bm
        )
        am1 = (
            map_put(am, dn, bm1.get(xa_air_v_op_arg1(head(args))))
            if (al_truthy(dn) and
                al_equal(op, "l.and") and
                pairp(tail(args)) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, args)), 7) and
                al_truthy(bm1.get(xa_air_v_op_arg1(head(args)))))
            else am
        )
        em1 = (
            map_put(em, dn, cons(am1.get(xa_air_v_op_arg1(head(args))), al_equal(op, "l.eq")))
            if (al_truthy(dn) and
                (al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
                pairp(tail(args)) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, args)), 0) and
                al_truthy(am1.get(xa_air_v_op_arg1(head(args)))))
            else em
        )
        return xa_be_wasm_blk_tag0_var(insts, al_wrap((i + 1)), n, cond_nm, bm1, am1, em1)

# Attach tag-0 fixnum guard vars strictly to single-predecessor guarded targets (`in-cnt[t] == 1`).
# local
def xa_be_wasm_seed_fix_guards(blks, bi, nb, entry, reach, in_cnt, fg):
    if (bi >= nb):
        return fg
    else:
        b = xa_air_v_blk_at(blks, bi)
        bn = xa_air_blk_name(b)
        if (reach.get(bn) is None):
            return xa_be_wasm_seed_fix_guards(blks, al_wrap((bi + 1)), nb, entry, reach, in_cnt, fg)
        else:
            tm = xa_air_blk_term(b)
            top = ("" if (tm is None) else str(xa_air_term_op(tm)))
            targs = (None if (tm is None) else xa_air_term_args(tm))
            fg1 = (
                (
                    lambda gv:
                        (
                            fg
                            if (gv is None)
                            else (
                                lambda tgt:
                                    (
                                        lambda oth:
                                            (
                                                lambda ic:
                                                    (
                                                        map_put(fg, tgt, head(gv))
                                                        if ((not al_equal(tgt, entry)) and
                                                            (not al_equal(tgt, bn)) and
                                                            (not al_equal(tgt, oth)) and
                                                            al_num_eq(ic, 1))
                                                        else fg
                                                    )
                                            )((lambda v: (0 if (v is None) else v))(in_cnt.get(tgt)))
                                    )(nth(1, (nth(2, targs) if al_truthy(tail(gv)) else nth(1, targs))))
                            )(nth(1, (nth(1, targs) if al_truthy(tail(gv)) else nth(2, targs))))
                        )
                )(xa_be_wasm_blk_tag0_var(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), xa_air_v_op_arg1(head(targs)), {}, {}, {}))
                if (al_equal(top, "br") and
                    (xa_list_len(targs) >= 3) and
                    al_eq(xa_air_v_op_tag(head(targs)), sym("var")) and
                    al_eq(head(nth(1, targs)), sym("blk-ref")) and
                    al_eq(head(nth(2, targs)), sym("blk-ref")))
                else fg
            )
            return xa_be_wasm_seed_fix_guards(blks, al_wrap((bi + 1)), nb, entry, reach, in_cnt, fg1)

# Rewrite string-proven `rt_b_print`/`rt_b_print_err` and string/fixnum `rt_b_str` calls in block instructions `i..n-1`.
# local
def xa_be_wasm_spec_insts(insts, i, n, sm, gm, fm, fgm, acc):
    if (i >= n):
        return acc
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        nm = (xa_air_v_callee_name(args) if al_equal(op, "call.rt") else None)
        cargs = (None if (nm is None) else tail(args))
        src = xa_air_inst_src(ins)
        at = xa_air_inst_attrs(ins)
        if (al_equal(nm, "rt_b_str") and
            al_num_eq(xa_list_len(cargs), 1) and
            al_truthy(xa_be_wasm_all_str_ops_p(cargs, sm, gm))):
            return xa_be_wasm_spec_insts(insts, al_wrap((i + 1)), n, sm, gm, fm, fgm, cons(xa_air_mk_inst(xa_air_inst_dsts(ins), "h.refine", cargs, xa_air_inst_facts(ins), src, at), acc))
        elif (al_equal(nm, "rt_b_str") and
            al_num_eq(xa_list_len(cargs), 1) and
            al_eq(xa_air_v_op_tag(head(cargs)), sym("var")) and
            (al_truthy(fm.get(xa_air_v_op_arg1(head(cargs)))) or
                ((not (fgm is None)) and al_truthy(fgm.get(xa_air_v_op_arg1(head(cargs))))))):
            return xa_be_wasm_spec_insts(insts, al_wrap((i + 1)), n, sm, gm, fm, fgm, cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "call.rt",
                    cons([sym("imm-sym"), "rt_b_number_to_string"], cargs),
                    xa_air_inst_facts(ins),
                    src,
                    at
                ),
                acc
            ))
        elif ((al_equal(nm, "rt_b_print") or al_equal(nm, "rt_b_print_err")) and
            al_truthy(xa_be_wasm_all_str_ops_p(cargs, sm, gm))):
            fd = (1 if al_equal(nm, "rt_b_print") else 2)
            if (cargs is None):
                return xa_be_wasm_spec_insts(insts, al_wrap((i + 1)), n, sm, gm, fm, fgm, cons(
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        "call.rt",
                        [[sym("imm-sym"), "rt_wasm_print_nl_fd"], [sym("imm-i"), fd]],
                        xa_air_inst_facts(ins),
                        src,
                        at
                    ),
                    acc
                ))
            else:
                pr = xa_be_wasm_emit_print_sp_pfx(fd, cargs, src, at, acc)
                return xa_be_wasm_spec_insts(insts, al_wrap((i + 1)), n, sm, gm, fm, fgm, cons(
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        "call.rt",
                        [[sym("imm-sym"), "rt_wasm_print_str_fd"], [sym("imm-i"), fd], head(pr)],
                        xa_air_inst_facts(ins),
                        src,
                        at
                    ),
                    tail(pr)
                ))
        else:
            return xa_be_wasm_spec_insts(insts, al_wrap((i + 1)), n, sm, gm, fm, fgm, cons(ins, acc))

# Rewrite all blocks of one function for flow-sensitive string-print and string/fixnum-`str` specialization.
# local
def xa_be_wasm_spec_blks(blks, bi, nb, reach, eff, feff, sm, fm, acc):
    if (bi >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b = xa_air_v_blk_at(blks, bi)
        bn = xa_air_blk_name(b)
        gm = (None if (reach.get(bn) is None) else xa_be_wasm_blk_gm(bn, eff))
        fgm = (None if (reach.get(bn) is None) else xa_be_wasm_blk_gm(bn, feff))
        insts = xa_air_blk_insts(b)
        irev = xa_be_wasm_spec_insts(insts, 0, xa_air_v_ninsts(insts), sm, gm, fm, fgm, None)
        tm = xa_air_blk_term(b)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        targs = (None if (tm is None) else xa_air_term_args(tm))
        tnm = (xa_air_v_callee_name(targs) if al_equal(top, "tailcall.rt") else None)
        tcargs = (None if (tnm is None) else tail(targs))
        tat = (None if (tm is None) else xa_air_term_attrs(tm))
        tsrc = (None if (tm is None) else xa_air_term_src(tm))
        pair = (cons(irev, xa_air_mk_term("trap", [[sym("imm-sym"), "user_str"], nth(1, targs)], tsrc, tat)) if (al_equal(top, "trap") and
            al_num_eq(xa_list_len(targs), 2) and
            al_equal(str(xa_air_v_op_arg1(head(targs))), "user") and
            al_truthy(xa_be_wasm_all_str_ops_p(tail(targs), sm, gm))) else (cons(
            irev,
            xa_air_mk_term("tailcall.rt", cons([sym("imm-sym"), "rt_b_number_to_string"], tcargs), tsrc, tat)
        ) if (al_equal(tnm, "rt_b_str") and
            al_num_eq(xa_list_len(tcargs), 1) and
            al_eq(xa_air_v_op_tag(head(tcargs)), sym("var")) and
            (al_truthy(fm.get(xa_air_v_op_arg1(head(tcargs)))) or
                ((not (fgm is None)) and al_truthy(fgm.get(xa_air_v_op_arg1(head(tcargs))))))) else ((
            lambda fd:
                (
                    cons(
                        irev,
                        xa_air_mk_term(
                            "tailcall.rt",
                            [[sym("imm-sym"), "rt_wasm_print_nl_fd"], [sym("imm-i"), fd]],
                            tsrc,
                            tat
                        )
                    )
                    if (tcargs is None)
                    else (
                        lambda pr:
                            cons(
                                tail(pr),
                                xa_air_mk_term(
                                    "tailcall.rt",
                                    [[sym("imm-sym"), "rt_wasm_print_str_fd"], [sym("imm-i"), fd], head(pr)],
                                    tsrc,
                                    tat
                                )
                            )
                    )(xa_be_wasm_emit_print_sp_pfx(fd, tcargs, tsrc, None, irev))
                )
        )((1 if al_equal(tnm, "rt_b_print") else 2)) if ((al_equal(tnm, "rt_b_print") or al_equal(tnm, "rt_b_print_err")) and
            al_truthy(xa_be_wasm_all_str_ops_p(tcargs, sm, gm))) else cons(irev, tm))))
        return xa_be_wasm_spec_blks(blks, al_wrap((bi + 1)), nb, reach, eff, feff, sm, fm, cons(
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

# Seed `sm` and `fm` from proven closed-world parameter facts (`(kind string)` and `"fix"`) on `ps`.
# local
def xa_be_wasm_sf_seed_params(ps, sm, fm):
    if (ps is None):
        return cons(sm, fm)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        fs = xa_air_v_param_facts(p)
        kf = xa_air_v_get_fact(fs, "kind")
        is_s = (pairp(kf) and al_equal(str(tail(kf)), "string"))
        is_f = xa_air_v_has_fact_p(fs, "fix")
        return xa_be_wasm_sf_seed_params(tail(ps), (map_put(sm, pn, True) if al_truthy(is_s) else sm), (map_put(fm, pn, True) if al_truthy(is_f) else fm))

# Apply flow-sensitive string-print and string/fixnum-`str` specialization across function list `fns`.
# local
def xa_be_wasm_spec_print_fns(fns, dm, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        nb = xa_air_v_nblks(blks)
        return xa_be_wasm_spec_print_fns(tail(fns), dm, cons(
            (
                fn
                if ((nb <= 0) or (not al_truthy(xa_be_wasm_fn_has_ps_p(blks, 0, nb))))
                else (
                    lambda entry:
                        (
                            lambda p0:
                                (
                                    lambda p1:
                                        (
                                            lambda st:
                                                (
                                                    lambda reach:
                                                        (
                                                            lambda rcfg:
                                                                (
                                                                    lambda sg:
                                                                        (
                                                                            lambda eff:
                                                                                (
                                                                                    lambda fg:
                                                                                        (
                                                                                            lambda feff:
                                                                                                (
                                                                                                    lambda sm:
                                                                                                        xa_air_mk_fn(
                                                                                                            xa_air_fn_name(fn),
                                                                                                            xa_air_fn_params(fn),
                                                                                                            xa_air_fn_rets(fn),
                                                                                                            xa_air_fn_effects(fn),
                                                                                                            xa_air_fn_caps(fn),
                                                                                                            xa_be_wasm_spec_blks(blks, 0, nb, reach, eff, feff, sm, nth(1, st), None),
                                                                                                            xa_air_fn_valtbl(fn),
                                                                                                            xa_air_fn_valord(fn),
                                                                                                            xa_air_fn_blkidx(fn),
                                                                                                            xa_air_fn_attrs(fn)
                                                                                                        )
                                                                                                )(xa_be_wasm_bparam_strs(blks, nb, reach, nth(0, rcfg), nth(2, rcfg), eff, nth(0, st)))
                                                                                        )(xa_be_wasm_compute_eff(blks, nb, entry, reach, nth(1, rcfg), fg))
                                                                                )(xa_be_wasm_seed_fix_guards(blks, 0, nb, entry, reach, nth(0, rcfg), {}))
                                                                        )(xa_be_wasm_compute_eff(blks, nb, entry, reach, nth(1, rcfg), sg))
                                                                )(xa_be_wasm_seed_guards(blks, 0, nb, entry, reach, nth(0, rcfg), {}))
                                                        )(xa_be_wasm_build_reach_cfg(blks, 0, nb, reach, nth(3, st), {}, {}, {}))
                                                )(xa_be_wasm_cfg_reach([entry], {}, nth(3, st)))
                                        )(xa_be_wasm_sf_blks(blks, 0, nb, dm, head(p1), tail(p1), {}, {}))
                                )(xa_be_wasm_sf_seed_params(xa_air_blk_params(xa_air_v_blk_at(blks, 0)), head(p0), tail(p0)))
                        )(xa_be_wasm_sf_seed_params(xa_air_fn_params(fn), {}, {}))
                )(xa_air_blk_name(xa_air_v_blk_at(blks, 0)))
            ),
            acc
        ))

# Specialize statically-proven all-string `rt_b_print`/`rt_b_print_err` and fixnum `rt_b_str` calls in user `lmod`.
def xa_be_wasm_spec_print_mod(lmod, dm):
    return xa_air_mk_mod(
        xa_air_mod_name(lmod),
        xa_air_mod_data(lmod),
        xa_be_wasm_spec_print_fns(xa_air_mod_funcs(lmod), dm, None),
        xa_air_mod_attrs(lmod)
    )

# True when `fn` mentions any `rt_b_f64` direct call or tail call.
# local
def xa_be_wasm_fn_has_f64_p(blks, bi, nb):
    if (bi >= nb):
        return None
    else:
        b = xa_air_v_blk_at(blks, bi)
        tm = xa_air_blk_term(b)
        tn = (
            xa_air_v_callee_name(xa_air_term_args(tm))
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "tailcall.rt"))
            else None
        )
        if (al_equal(tn, "rt_b_f64") or
            al_truthy(xa_be_wasm_insts_has_f64_p(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b))))):
            return True
        else:
            return xa_be_wasm_fn_has_f64_p(blks, al_wrap((bi + 1)), nb)

# Helper for `xa-be-wasm-fn-has-f64-p` over block instructions `i..n-1`.
# local
def xa_be_wasm_insts_has_f64_p(insts, i, n):
    if (i >= n):
        return None
    else:
        ins = xa_air_v_inst_at(insts, i)
        cn = (
            xa_air_v_callee_name(xa_air_inst_args(ins))
            if al_equal(str(xa_air_inst_op(ins)), "call.rt")
            else None
        )
        if al_equal(cn, "rt_b_f64"):
            return True
        else:
            return xa_be_wasm_insts_has_f64_p(insts, al_wrap((i + 1)), n)

# Scan block instructions for a tag-0 fixnum guard (`(l.eq (l.and (l.val.bits v) 7) 0)`), returning `v` or nil.
# local
def xa_be_wasm_blk_num_guard(insts, i, n, cond_nm, bm, am, em):
    if (i >= n):
        return em.get(cond_nm)
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        bm1 = (
            map_put(bm, dn, xa_air_v_op_arg1(head(args)))
            if (al_truthy(dn) and
                al_equal(op, "l.val.bits") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")))
            else bm
        )
        am1 = (
            map_put(am, dn, bm1.get(xa_air_v_op_arg1(head(args))))
            if (al_truthy(dn) and
                al_equal(op, "l.and") and
                pairp(tail(args)) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, args)), 7) and
                al_truthy(bm1.get(xa_air_v_op_arg1(head(args)))))
            else am
        )
        em1 = (
            map_put(em, dn, am1.get(xa_air_v_op_arg1(head(args))))
            if (al_truthy(dn) and
                al_equal(op, "l.eq") and
                pairp(tail(args)) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, args)), 0) and
                al_truthy(am1.get(xa_air_v_op_arg1(head(args)))))
            else em
        )
        return xa_be_wasm_blk_num_guard(insts, al_wrap((i + 1)), n, cond_nm, bm1, am1, em1)

# True when a runtime callee name is one of the trapping fixnum comparison helpers (`rt_b_fx_eq/lt/gt/le/ge`).
# local
def xa_be_wasm_fx_cmp_rt_p(cn):
    return (
        al_equal(cn, "rt_b_fx_eq") or
        (
            al_equal(cn, "rt_b_fx_lt") or
            (al_equal(cn, "rt_b_fx_gt") or (al_equal(cn, "rt_b_fx_le") or al_equal(cn, "rt_b_fx_ge")))
        )
    )

# Scan block instructions for a `call.rt rt_b_fx_eq/lt/gt/le/ge` whose argument `v` is proven fixnum on normal return.
# local
def xa_be_wasm_blk_fxcall_var(insts, i, n):
    if (i >= n):
        return None
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        cn = (xa_air_v_callee_name(args) if al_equal(op, "call.rt") else None)
        if ((not (cn is None)) and
            al_truthy(xa_be_wasm_fx_cmp_rt_p(cn)) and
            (xa_list_len(args) >= 2) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))):
            return xa_air_v_op_arg1(nth(1, args))
        else:
            return xa_be_wasm_blk_fxcall_var(insts, al_wrap((i + 1)), n)

# Seed single-predecessor successor `sn` with fixnum var `fxv` if not entry/self and not already guarded.
# local
def xa_be_wasm_seed_succ_fx(fg, sn, entry, bn, in_cnt, fxv):
    if ((fxv is None) or al_equal(sn, entry) or al_equal(sn, bn) or (not (fg.get(sn) is None))):
        return fg
    else:
        ic = (lambda v: (0 if (v is None) else v))(in_cnt.get(sn))
        if al_num_eq(ic, 1):
            return map_put(fg, sn, fxv)
        else:
            return fg

# Seed single-predecessor true-branch targets with tag-0 fixnum guards (`fg`), plus single-predecessor
# successors of blocks calling trapping `rt_b_fx_*` comparisons (never the block entry itself).
# local
def xa_be_wasm_seed_num_guards(blks, bi, nb, entry, reach, in_cnt, fg):
    if (bi >= nb):
        return fg
    else:
        b = xa_air_v_blk_at(blks, bi)
        bn = xa_air_blk_name(b)
        if (reach.get(bn) is None):
            return xa_be_wasm_seed_num_guards(blks, al_wrap((bi + 1)), nb, entry, reach, in_cnt, fg)
        else:
            insts = xa_air_blk_insts(b)
            ni = xa_air_v_ninsts(insts)
            fxv = xa_be_wasm_blk_fxcall_var(insts, 0, ni)
            tm = xa_air_blk_term(b)
            top = ("" if (tm is None) else str(xa_air_term_op(tm)))
            targs = (None if (tm is None) else xa_air_term_args(tm))
            fg_next = ((
                lambda tn:
                    (
                        lambda fn:
                            (
                                lambda ic:
                                    (
                                        lambda fg0:
                                            (
                                                lambda fg1:
                                                    xa_be_wasm_seed_succ_fx(fg1, fn, entry, bn, in_cnt, fxv)
                                            )(xa_be_wasm_seed_succ_fx(fg0, tn, entry, bn, in_cnt, fxv))
                                    )((
                                            (
                                                lambda g:
                                                    (fg if (g is None) else map_put(fg, tn, g))
                                            )(xa_be_wasm_blk_num_guard(insts, 0, ni, xa_air_v_op_arg1(head(targs)), {}, {}, {}))
                                            if ((not al_equal(tn, entry)) and
                                                (not al_equal(tn, bn)) and
                                                (not al_equal(tn, fn)) and
                                                al_num_eq(ic, 1))
                                            else fg
                                        ))
                            )((lambda v: (0 if (v is None) else v))(in_cnt.get(tn)))
                    )(nth(1, nth(2, targs)))
            )(nth(1, nth(1, targs))) if (al_equal(top, "br") and
                (xa_list_len(targs) >= 3) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("var")) and
                al_eq(head(nth(1, targs)), sym("blk-ref")) and
                al_eq(head(nth(2, targs)), sym("blk-ref"))) else (xa_be_wasm_seed_succ_fx(fg, nth(1, head(targs)), entry, bn, in_cnt, fxv) if (al_equal(top, "jump") and pairp(targs) and al_eq(head(head(targs)), sym("blk-ref"))) else fg))
            return xa_be_wasm_seed_num_guards(blks, al_wrap((bi + 1)), nb, entry, reach, in_cnt, fg_next)

# Collect runtime-proven numeric SSA defs (`fix`/`bigint`/`f64` facts and `l.fix.word`) in block instructions into `nm`.
# local
def xa_be_wasm_nm_insts(insts, i, n, nm):
    if (i >= n):
        return nm
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        if ((ds is None) or pairp(tail(ds))):
            return xa_be_wasm_nm_insts(insts, al_wrap((i + 1)), n, nm)
        else:
            dn = xa_air_v_dst_name(head(ds))
            op = str(xa_air_inst_op(ins))
            fk = xa_air_h2l_extract_fact_kind(xa_air_inst_facts(ins))
            is_n = (
                al_equal(fk, "fix") or
                (al_equal(fk, "bigint") or (al_equal(fk, "f64") or al_equal(op, "l.fix.word")))
            )
            return xa_be_wasm_nm_insts(insts, al_wrap((i + 1)), n, (map_put(nm, dn, True) if al_truthy(is_n) else nm))

# Collect runtime-proven numeric SSA defs across all reachable blocks into `nm`.
# local
def xa_be_wasm_nm_blks(blks, bi, nb, reach, nm):
    if (bi >= nb):
        return nm
    else:
        b = xa_air_v_blk_at(blks, bi)
        bn = xa_air_blk_name(b)
        nm1 = (
            nm
            if (reach.get(bn) is None)
            else xa_be_wasm_nm_insts(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), nm)
        )
        return xa_be_wasm_nm_blks(blks, al_wrap((bi + 1)), nb, reach, nm1)

# Rewrite `call.rt rt_b_f64 v` -> `call.rt rt_wasm_f64_from_num v` in instructions `i..n-1` when `v` is proven numeric.
# Adds trapping `rt_b_fx_*` fixnum facts to `fgm` strictly AFTER visiting the call so earlier `(f64 x)` never sees them.
# Returns `(cons rev-insts fgm-out)`.
# local
def xa_be_wasm_spec_f64_insts(insts, i, n, nm, fgm, acc):
    if (i >= n):
        return cons(acc, fgm)
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        cn = (xa_air_v_callee_name(args) if al_equal(op, "call.rt") else None)
        cargs = (None if (cn is None) else tail(args))
        fgm1 = (
            map_put(({} if (fgm is None) else fgm), xa_air_v_op_arg1(head(cargs)), True)
            if ((not (cn is None)) and
                al_truthy(xa_be_wasm_fx_cmp_rt_p(cn)) and
                pairp(cargs) and
                al_eq(xa_air_v_op_tag(head(cargs)), sym("var")))
            else fgm
        )
        if (al_equal(cn, "rt_b_f64") and
            al_num_eq(xa_list_len(cargs), 1) and
            al_eq(xa_air_v_op_tag(head(cargs)), sym("var")) and
            al_truthy(xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(head(cargs)), nm, fgm))):
            return xa_be_wasm_spec_f64_insts(insts, al_wrap((i + 1)), n, nm, fgm1, cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "call.rt",
                    cons([sym("imm-sym"), "rt_wasm_f64_from_num"], cargs),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ))
        else:
            return xa_be_wasm_spec_f64_insts(insts, al_wrap((i + 1)), n, nm, fgm1, cons(ins, acc))

# Rewrite all blocks of one function for numeric `(f64 x)` specialization.
# local
def xa_be_wasm_spec_f64_blks(blks, bi, nb, reach, fg_eff, nm, acc):
    if (bi >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b = xa_air_v_blk_at(blks, bi)
        bn = xa_air_blk_name(b)
        fgm = (None if (reach.get(bn) is None) else xa_be_wasm_blk_gm(bn, fg_eff))
        insts = xa_air_blk_insts(b)
        pr = xa_be_wasm_spec_f64_insts(insts, 0, xa_air_v_ninsts(insts), nm, fgm, None)
        irev = head(pr)
        fgm_out = tail(pr)
        tm = xa_air_blk_term(b)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        targs = (None if (tm is None) else xa_air_term_args(tm))
        tnm = (xa_air_v_callee_name(targs) if al_equal(top, "tailcall.rt") else None)
        tcargs = (None if (tnm is None) else tail(targs))
        tm1 = (
            xa_air_mk_term(
                "tailcall.rt",
                cons([sym("imm-sym"), "rt_wasm_f64_from_num"], tcargs),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
            if (al_equal(tnm, "rt_b_f64") and
                al_num_eq(xa_list_len(tcargs), 1) and
                al_eq(xa_air_v_op_tag(head(tcargs)), sym("var")) and
                al_truthy(xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(head(tcargs)), nm, fgm_out)))
            else tm
        )
        return xa_be_wasm_spec_f64_blks(blks, al_wrap((bi + 1)), nb, reach, fg_eff, nm, cons(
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

# Apply flow-sensitive runtime-proven numeric `(f64 x)` specialization across function list `fns`.
# local
def xa_be_wasm_spec_f64_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        nb = xa_air_v_nblks(blks)
        return xa_be_wasm_spec_f64_fns(tail(fns), cons(
            (
                fn
                if ((nb <= 0) or (not al_truthy(xa_be_wasm_fn_has_f64_p(blks, 0, nb))))
                else (
                    lambda entry:
                        (
                            lambda st:
                                (
                                    lambda reach:
                                        (
                                            lambda rcfg:
                                                (
                                                    lambda fg:
                                                        (
                                                            lambda fg_eff:
                                                                (
                                                                    lambda nm0:
                                                                        (
                                                                            lambda nm:
                                                                                xa_air_mk_fn(
                                                                                    xa_air_fn_name(fn),
                                                                                    xa_air_fn_params(fn),
                                                                                    xa_air_fn_rets(fn),
                                                                                    xa_air_fn_effects(fn),
                                                                                    xa_air_fn_caps(fn),
                                                                                    xa_be_wasm_spec_f64_blks(blks, 0, nb, reach, fg_eff, nm, None),
                                                                                    xa_air_fn_valtbl(fn),
                                                                                    xa_air_fn_valord(fn),
                                                                                    xa_air_fn_blkidx(fn),
                                                                                    xa_air_fn_attrs(fn)
                                                                                )
                                                                        )(xa_be_wasm_bparam_strs(blks, nb, reach, nth(0, rcfg), nth(2, rcfg), fg_eff, nm0))
                                                                )(xa_be_wasm_nm_blks(blks, 0, nb, reach, nth(1, st)))
                                                        )(xa_be_wasm_compute_eff(blks, nb, entry, reach, nth(1, rcfg), fg))
                                                )(xa_be_wasm_seed_num_guards(blks, 0, nb, entry, reach, nth(0, rcfg), {}))
                                        )(xa_be_wasm_build_reach_cfg(blks, 0, nb, reach, nth(3, st), {}, {}, {}))
                                )(xa_be_wasm_cfg_reach([entry], {}, nth(3, st)))
                        )(xa_be_wasm_sf_blks(blks, 0, nb, None, {}, {}, {}, {}))
                )(xa_air_blk_name(xa_air_v_blk_at(blks, 0)))
            ),
            acc
        ))

# Apply flow-sensitive numeric `(f64 x)` specialization (and `--wasm-compact` diamond/guard/alloc outlining) across `lmod`.
def xa_be_wasm_spec_f64_mod(lmod, cmod, td):
    m1 = xa_air_mk_mod(
        xa_air_mod_name(lmod),
        xa_air_mod_data(lmod),
        xa_be_wasm_spec_f64_fns(xa_air_mod_funcs(lmod), None),
        xa_air_mod_attrs(lmod)
    )
    wo = (None if (td is None) else nth(8, td))
    dbg_p = (al_bool((not (wo is None))) and al_bool((not (wo.get("dbg") is None))))
    if ((not (wo is None)) and (not (wo.get("compact") is None))):
        m2 = xa_air_mk_mod(
            xa_air_mod_name(m1),
            xa_air_mod_data(m1),
            xa_be_wasm_diet_diamonds_fns(xa_air_mod_funcs(m1), None),
            xa_air_mod_attrs(m1)
        )
        return xa_be_wasm_diet_guards_mod(m2, xa_air_build_data_map_loop(xa_air_mod_data(m2), {}), dbg_p)
    else:
        return m1

