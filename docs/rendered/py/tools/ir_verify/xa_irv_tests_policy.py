# [Alien pure view (python) | 84 fns, 0 structs | 0 effectful]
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Build a 6-element MIR dump fixture with explicit jump-table metadata `jtbls`.
# local
def xav_pol_jtbl_dump(fname: str, ngc: int, insts: list[Any], jtbls: list[Any]) -> list[Any]:
    return [sym("xa-air-mir-dump"), "v1pol", None, None, [[fname, ngc, 80, True, insts, jtbls]]]

# Build a 5-element MIR dump fixture (no jump-table metadata).
# local
def xav_pol_dump(fname: str, ngc: int, insts: list[Any]) -> list[Any]:
    return [sym("xa-air-mir-dump"), "v1pol", None, None, [[fname, ngc, 80, True, insts]]]

# Pin representative public ACR labels and their argument counts for both MIR backends.
# local
def xav_pol_acr_public() -> list[tuple[str, int]]:
    return [
        cons("rt_acr_io_fd_flock", 2),
        cons("rt_acr_io_fd_fdatasync", 1),
        cons("rt_acr_io_fd_fsync_dir", 1),
        cons("rt_acr_udp_send_gso", 6),
        cons("rt_acr_udp_recv_gro", 3),
        cons("rt_acr_unix_read_line", 1),
        cons("rt_acr_recv_deadline", 1),
        cons("rt_acr_sys_time_ns", 0),
        cons("rt_acr_sys_wall_seconds", 0)
    ]

# Cover the former wildcard families as well as other internal ACR namespaces.
# local
def xav_pol_acr_internal() -> list[str]:
    return [
        "rt_acr_udp_cqe",
        "rt_acr_udp_ring_dispose",
        "rt_acr_udp_reclaim",
        "rt_acr_udp_gro_split",
        "rt_acr_io_fake",
        "rt_acr_unix_fake",
        "rt_acr_zc_cqe",
        "rt_acr_upb_recycle_locked",
        "rt_acr_dio_flock_wait",
        "rt_acr_epoll_wait_fd"
    ]

# Initialize the fixture's declared argument registers. The direct table assertion below pins arity.
# local
def xav_pol_acr_args(regs: list[int], n: int, acc: list[Any]) -> list[Any]:
    if al_num_eq(n, 0):
        return reverse(acc)
    else:
        return xav_pol_acr_args(tail(regs), al_wrap((n - 1)), cons([4, head(regs), 0], acc))

# Build a framed x86-64 call fixture after a call that clobbers the argument registers.
# local
def xav_pol_acr_call(tgt: str, arity: int) -> list[Any]:
    return xav_pol_dump("xfn_acr_policy", 0, append(
        [[0, "xfn_acr_policy"], [18, 5], [1, 5, 4], [20, 0], [9, "rt_acr_self"]],
        append(xav_pol_acr_args([7, 6, 2, 1, 8, 9], arity, None), [[9, tgt], [1, 4, 5], [19, 5], [21]])
    ))

# Check public call admission and assert the arity table separately.
# local
def xav_pol_acr_pos(specs: list[tuple[str, int]], acc: list[Any]) -> list[Any]:
    if (specs is None):
        return acc
    else:
        spec = head(specs)
        tgt = head(spec)
        arity = tail(spec)
        if (not al_num_eq(xav_amir_rt_arity_acr(tgt), arity)):
            raise RuntimeError(("wrong public ACR arity: " + tgt))
        else:
            return xav_pol_acr_pos(tail(specs), cons([("acr-public-" + tgt), None, xav_pol_acr_call(tgt, arity)], acc))

# Reject every internal callee at the target policy, not due to malformed instructions.
# local
def xav_pol_acr_neg(targets: list[str], acc: list[Any]) -> list[Any]:
    if (targets is None):
        return acc
    else:
        tgt = head(targets)
        return xav_pol_acr_neg(tail(targets), cons(
            [
                ("acr-internal-" + tgt),
                None,
                xav_pol_acr_call(tgt, 6),
                ("non-user-callable runtime routine: " + tgt)
            ],
            acc
        ))

# Positive Phase V1 policy fixtures: every case MUST pass Tier A (and those marked strict MUST pass Tier B too).
# local
def xav_pol_pos_cases() -> list[Any]:
    return [
        [
            "v1-pos-jtbl-cmp-jae",
            True,
            xav_pol_jtbl_dump("xfn_v1p1", 0, [
                [0, "xfn_v1p1"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [10, 0, 2],
                [5, "ae", "xjtd_v1p1"],
                [15, 11, "xjtbl_v1p1"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v1p1"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v1p1"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v1p1", "xjta_v1p1", "xjtd_v1p1"]])
        ],
        [
            "v1-pos-jtbl-and-mask",
            True,
            xav_pol_jtbl_dump("xfn_v1p2", 0, [
                [0, "xfn_v1p2"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [31, 0, 3],
                [15, 11, "xjtbl_v1p2"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v1p2"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v1p2"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v1p2", "xjta_v1p2", "xjtd_v1p2", "xjtd_v1p2", "xjtd_v1p2"]])
        ],
        [
            "v1-pos-jtbl-shr-63",
            True,
            xav_pol_jtbl_dump("xfn_v1p3", 0, [
                [0, "xfn_v1p3"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [35, 0, 63],
                [15, 11, "xjtbl_v1p3"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v1p3"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v1p3"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v1p3", "xjta_v1p3", "xjtd_v1p3"]])
        ],
        [
            "v1-pos-staged-vec-window",
            True,
            xav_pol_dump("xfn_v1p4", 2, [
                [0, "xfn_v1p4"],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [12, 4, 16],
                [142, 5, -16, 7],
                [142, 5, -24, 7],
                [4, 7, 2],
                [14, 6, 5, -24],
                [9, "rt_b_vec"],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "v1-pos-strict-pure-clo",
            True,
            xav_pol_dump("xfn_v1p5", 0, [
                [0, "xfn_v1p5"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [15, 0, "rt_clo_car"],
                [11, 0, 4],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "v1-pos-tierA-ffi",
            None,
            xav_pol_dump("xfn_v1p6", 0, [
                [0, "xfn_v1p6"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 0],
                [4, 6, 0],
                [9, "rt_ffi_read_u8"],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "v1-pos-strict-u64-helpers",
            True,
            xav_pol_dump("xfn_v1p7", 0, [
                [0, "xfn_v1p7"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [9, "rt_w1d_val_to_low_u64"],
                [1, 7, 0],
                [9, "rt_w1d_u64_to_val"],
                [15, 0, "rt_clo_u64_add"],
                [11, 0, 4],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ]
    ]

# Jump-table fixture (Opus R107): `pre` leaves the index in rax, then `cmp r11, 2; jae` bounds r11 and the table load
# indexes with rax. The x86-64 peephole leaves this shape after forwarding a spilled switch scrutinee into
# `mov rax, r11` (mat_hyper -O2): rax is bounded only while it is a same-block copy of r11.
# local
def xav_pol_jtbl_copy_dump(p: str, pre: list[Any]) -> list[Any]:
    f = ("xfn_" + p)
    jt = ("xjtbl_" + p)
    ja = ("xjta_" + p)
    jd = ("xjtd_" + p)
    return xav_pol_jtbl_dump(f, 0, append(
        [[0, f], [18, 5], [1, 5, 4], [20, 0]],
        append(
            pre,
            [
                [10, 11, 2],
                [5, "ae", jd],
                [15, 11, jt],
                [44, 11, 11, 0],
                [60, 11],
                [0, ja],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, jd],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        )
    ), [[jt, ja, jd]])

# Jump-table index copies (Opus R107): the bound of a compared register also covers its same-block copy.
# local
def xav_pol_pos_jtbl_copy_cases() -> list[Any]:
    return [
        [
            "v1-pos-jtbl-copy-of-compared",
            True,
            xav_pol_jtbl_copy_dump("v1cp1", [[1, 11, 0], [36, 11, 3], [1, 0, 11]])
        ],
        ["v1-pos-jtbl-compared-is-copy", True, xav_pol_jtbl_copy_dump("v1cp2", [[36, 0, 3], [1, 11, 0]])]
    ]

# Negative Phase V1.1 jump-table bounds fixtures: `(name strict-only-p dump expected-substr)`.
# local
def xav_pol_neg_jtbl_cases() -> list[Any]:
    return [
        [
            "v1-neg-jtbl-copy-index-rewritten",
            None,
            xav_pol_jtbl_copy_dump("v1cn1", [[1, 11, 0], [36, 11, 3], [1, 0, 11], [36, 0, 1]]),
            "not proven in [0, 2)"
        ],
        [
            "v1-neg-jtbl-copy-source-rewritten",
            None,
            xav_pol_jtbl_copy_dump("v1cn2", [[1, 11, 0], [36, 11, 3], [1, 0, 11], [11, 11, 1]]),
            "not proven in [0, 2)"
        ],
        [
            "v1-neg-jtbl-copy-before-join",
            None,
            xav_pol_jtbl_copy_dump("v1cn3", [[1, 11, 0], [36, 11, 3], [10, 0, 0], [5, "ne", 7201], [1, 0, 11], [0, 7201]]),
            "not proven in [0, 2)"
        ],
        [
            "v1-neg-jtbl-test-ri",
            None,
            xav_pol_jtbl_dump("xfn_v1n1", 0, [
                [0, "xfn_v1n1"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [13, 0, 1],
                [15, 11, "xjtbl_v1n1"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v1n1"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v1n1"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v1n1", "xjta_v1n1", "xjtd_v1n1"]]),
            "not proven in [0, 2)"
        ],
        [
            "v1-neg-jtbl-sar-ri",
            None,
            xav_pol_jtbl_dump("xfn_v1n2", 0, [
                [0, "xfn_v1n2"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [36, 0, 63],
                [15, 11, "xjtbl_v1n2"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v1n2"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v1n2"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v1n2", "xjta_v1n2", "xjtd_v1n2"]]),
            "not proven in [0, 2)"
        ],
        [
            "v1-neg-jtbl-signed-jge",
            None,
            xav_pol_jtbl_dump("xfn_v1n3", 0, [
                [0, "xfn_v1n3"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [10, 0, 2],
                [5, "ge", "xjtd_v1n3"],
                [15, 11, "xjtbl_v1n3"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v1n3"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v1n3"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v1n3", "xjta_v1n3", "xjtd_v1n3"]]),
            "not proven in [0, 2)"
        ],
        [
            "v1-neg-jtbl-oob-span",
            None,
            xav_pol_jtbl_dump("xfn_v1n4", 0, [
                [0, "xfn_v1n4"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [10, 0, 3],
                [5, "ae", "xjtd_v1n4"],
                [15, 11, "xjtbl_v1n4"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v1n4"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v1n4"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v1n4", "xjta_v1n4", "xjtd_v1n4"]]),
            "exceeds table span 2"
        ],
        [
            "v1-neg-jtbl-nonadj-cmp",
            None,
            xav_pol_jtbl_dump("xfn_v1n5", 0, [
                [0, "xfn_v1n5"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [10, 0, 2],
                [1, 0, 3],
                [5, "ae", "xjtd_v1n5"],
                [15, 11, "xjtbl_v1n5"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v1n5"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v1n5"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v1n5", "xjta_v1n5", "xjtd_v1n5"]]),
            "not proven in [0, 2)"
        ],
        [
            "v1-neg-jtbl-and-too-wide",
            None,
            xav_pol_jtbl_dump("xfn_v1n6", 0, [
                [0, "xfn_v1n6"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [31, 0, 3],
                [15, 11, "xjtbl_v1n6"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v1n6"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v1n6"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v1n6", "xjta_v1n6", "xjtd_v1n6"]]),
            "exceeds table span 2"
        ],
        [
            "v1-neg-jtbl-nometa-failclosed",
            None,
            xav_pol_dump("xfn_v1n7", 0, [
                [0, "xfn_v1n7"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 0, 0],
                [15, 11, "xjtbl_v1n7"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v1n7"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "missing jump-table metadata"
        ]
    ]

# Negative Phase V1.2 call.rt allowlist, --strict-unpriv, and argument provenance fixtures.
# local
def xav_pol_neg_call_cases() -> list[Any]:
    return [
        [
            "v1-neg-call-rt-pal-mprotect",
            None,
            xav_pol_dump("xfn_v1n8", 0, [
                [0, "xfn_v1n8"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 0],
                [4, 6, 4096],
                [4, 2, 7],
                [9, "rt_pal_mprotect"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "non-user-callable runtime routine: rt_pal_mprotect"
        ],
        [
            "v1-neg-call-rt-gc-run",
            None,
            xav_pol_dump("xfn_v1n9", 0, [[0, "xfn_v1n9"], [18, 5], [1, 5, 4], [20, 0], [9, "rt_gc_run"], [1, 4, 5], [19, 5], [21]]),
            "non-user-callable runtime routine: rt_gc_run"
        ],
        [
            "v1-neg-call-rt-acr-reactor",
            None,
            xav_pol_dump("xfn_v1n10", 0, [
                [0, "xfn_v1n10"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [9, "rt_acr_reactor_poll"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "non-user-callable runtime routine: rt_acr_reactor_poll"
        ],
        [
            "v1-neg-strict-ffi",
            True,
            xav_pol_dump("xfn_v1n11", 0, [
                [0, "xfn_v1n11"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 0],
                [4, 6, 0],
                [9, "rt_ffi_read_u8"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_read_u8"
        ],
        [
            "v1-neg-strict-write-file",
            True,
            xav_pol_dump("xfn_v1n12", 0, [
                [0, "xfn_v1n12"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 7],
                [4, 6, 7],
                [9, "rt_b_write_file"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_b_write_file"
        ],
        [
            "v1-neg-strict-clo-write-file",
            True,
            xav_pol_dump("xfn_v1n13", 0, [
                [0, "xfn_v1n13"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [15, 0, "rt_clo_write_file"],
                [11, 0, 4],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "forbidden lea-rip of effectful builtin closure under --strict-unpriv: rt_clo_write_file"
        ],
        [
            "v1-neg-prov-tc-to-cons",
            None,
            xav_pol_dump("xfn_v1n14", 0, [
                [0, "xfn_v1n14"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [70, 7, 0],
                [4, 6, 7],
                [9, "rt_b_cons"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "thread-context pointer passed in rdi to rt_b_cons"
        ],
        [
            "v1-neg-prov-frame-to-cons",
            None,
            xav_pol_dump("xfn_v1n15", 1, [
                [0, "xfn_v1n15"],
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [12, 4, 8],
                [142, 5, -16, 7],
                [14, 7, 5, -16],
                [4, 6, 7],
                [9, "rt_b_cons"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "frame pointer passed in rdi to rt_b_cons"
        ],
        [
            "v1-neg-prov-staged-overrun",
            None,
            xav_pol_dump("xfn_v1n16", 1, [
                [0, "xfn_v1n16"],
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [12, 4, 8],
                [142, 5, -16, 7],
                [4, 7, 2],
                [14, 6, 5, -16],
                [9, "rt_b_vec"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "overlaps protected frame header for rt_b_vec"
        ],
        [
            "v1-neg-prov-tc-callr",
            None,
            xav_pol_dump("xfn_v1n17", 0, [[0, "xfn_v1n17"], [18, 5], [1, 5, 4], [20, 0], [70, 11, 0], [59, 11], [1, 4, 5], [19, 5], [21]]),
            "forbidden indirect transfer to thread-context pointer in r11"
        ],
        [
            "v1-neg-prov-frame-callr",
            None,
            xav_pol_dump("xfn_v1n17b", 0, [
                [0, "xfn_v1n17b"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [14, 11, 5, -16],
                [59, 11],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "forbidden indirect transfer to frame pointer in r11"
        ],
        [
            "v1-neg-prov-llbl-r10-callclo",
            None,
            xav_pol_dump("xfn_v1n18", 0, [
                [0, "xfn_v1n18"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 7],
                [4, 6, 0],
                [4, 2, 0],
                [15, 10, 12],
                [9, "rt_call_clo"],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 12],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "local code label passed in r10 to rt_call_clo"
        ],
        [
            "v1-neg-prov-staged-unbounded-cnt",
            None,
            xav_pol_dump("xfn_v1n19", 1, [
                [0, "xfn_v1n19"],
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [12, 4, 8],
                [142, 5, -16, 7],
                [4, 7, 2147483647],
                [14, 6, 5, -16],
                [9, "rt_b_vec"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "has no proven upper bound for rt_b_vec"
        ],
        [
            "v1-neg-prov-staged-forged-base",
            None,
            xav_pol_dump("xfn_v1n20", 1, [
                [0, "xfn_v1n20"],
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [12, 4, 8],
                [142, 5, -16, 7],
                [4, 7, 4],
                [4, 6, 4096],
                [9, "rt_b_vec"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "is not a counted frame pointer for rt_b_vec"
        ],
        [
            "v1-neg-call-rt-arena-unwind",
            None,
            xav_pol_dump("xfn_v1n21", 0, [
                [0, "xfn_v1n21"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [1, 7, 5],
                [70, 6, 0],
                [9, "rt_arena_unwind_to"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "forbidden standalone call to rt_arena_unwind_to"
        ],
        [
            "v1-neg-strict-par-run",
            True,
            xav_pol_dump("xfn_v1n22", 0, [
                [0, "xfn_v1n22"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 7],
                [9, "rt_b_par_run"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_b_par_run"
        ],
        [
            "v1-neg-strict-cross-unit",
            True,
            xav_pol_dump("xfn_v1n23", 0, [[0, "xfn_v1n23"], [18, 5], [1, 5, 4], [20, 0], [9, "std_xfn:print_line"], [1, 4, 5], [19, 5], [21]]),
            "forbidden cross-unit call/jump under --strict-unpriv: std_xfn:print_line"
        ],
        [
            "v1-neg-strict-cross-unit-quad",
            True,
            xav_pol_dump("xfn_v1n24", 0, [[0, "xfn_v1n24"], [18, 5], [1, 5, 4], [20, 0], [1, 4, 5], [19, 5], [21], [47, "xfn_other_unit"]]),
            "quad-label data word names a non-entry code label or forbidden runtime label: xfn_other_unit"
        ],
        [
            "v1-neg-ubnd-post-call",
            None,
            xav_pol_jtbl_dump("xfn_v1n25", 0, [
                [0, "xfn_v1n25"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 0, 0],
                [4, 7, 7],
                [9, "rt_b_car"],
                [15, 11, "xjtbl_v1n25"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v1n25"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v1n25"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v1n25", "xjta_v1n25", "xjtd_v1n25"]]),
            "not proven in [0, 2)"
        ],
        [
            "v1-neg-escape-xchg-rbp",
            None,
            xav_pol_dump("xfn_v1n26", 0, [[0, "xfn_v1n26"], [18, 5], [1, 5, 4], [20, 0], [73, 7, 0, 5], [1, 4, 5], [19, 5], [21]]),
            "frame-derived address escapes through a memory store"
        ]
    ]

# Unit checks for 19-lane bit-packed rslots (slots 18, 19, 37, 38, 39, unknown tag overflow, ov-merge)
# and standalone `xav-amir-step-inst` call ubnd clearing.
# local
def xav_run_rslots_ubnd_unit_tests(rt_a: list[Any]):
    a18 = xav_rs_put(0, -160, sym("alloc"))
    a19 = xav_rs_put(0, -168, sym("alloc"))
    f19 = xav_rs_put(0, -168, sym("fx"))
    a37 = xav_rs_put(0, -312, sym("alloc"))
    a38 = xav_rs_put(0, -320, sym("alloc"))
    a39 = xav_rs_put(0, -328, sym("alloc"))
    f39 = xav_rs_put(0, -328, sym("fx"))
    c0 = xav_rs_put(0, -16, sym("custom"))
    c39 = xav_rs_put(0, -328, sym("custom"))
    d0 = xav_rs_put(0, -16, sym("adr"))
    d19 = xav_rs_put(0, -168, sym("adr"))
    d39 = xav_rs_put(0, -328, sym("adr"))
    cl0 = xav_rs_put(0, -16, sym("clob"))
    cl19 = xav_rs_put(0, -168, sym("clob"))
    n0 = xav_rs_put(0, -16, sym("nfx-nil"))
    n19 = xav_rs_put(0, -168, sym("nfx-nil"))
    n39 = xav_rs_put(0, -328, sym("nfx-nil"))
    t0 = xav_rs_put(0, -16, True)
    t19 = xav_rs_put(0, -168, True)
    st_pre = xav_amir_mk_st(-16, 0, 3, 4096, 0, 1515543125, 0, None, 0, 0, {}, map_put({}, 0, 2), 1, 0)
    okc, st_post, _errc = xav_amir_step_inst(
    [9, "rt_b_car"],
    None,
    1515543125,
    0,
    0,
    st_pre,
    "u_call",
    0,
    0,
    None,
    {},
    rt_a,
    {},
    0
)
    if (not (al_eq(xav_rs_get(xav_rslots_merge(a18, 0), -160), True) and
        al_eq(xav_rs_get(xav_rslots_merge(a19, 0), -168), True) and
        al_eq(xav_rs_get(xav_rslots_merge(a19, f19), -168), True) and
        al_eq(xav_rs_get(xav_rslots_merge(a19, a19), -168), sym("alloc")) and
        al_eq(xav_rs_get(xav_rslots_merge(a37, 0), -312), True) and
        al_eq(xav_rs_get(xav_rslots_merge(a38, 0), -320), True) and
        al_eq(xav_rs_get(xav_rslots_merge(a39, 0), -328), True) and
        al_eq(xav_rs_get(xav_rslots_merge(a39, f39), -328), True) and
        al_eq(xav_rs_get(xav_rslots_merge(a39, a39), -328), sym("alloc")))):
        return (None, "rslots unit failed: slot 18/19/39 'alloc merge mismatch")
    elif (not (numberp(d0) and
        numberp(n0) and
        numberp(cl0) and
        al_eq(xav_rs_get(d0, -16), sym("adr")) and
        al_eq(xav_rs_get(n0, -16), sym("nfx-nil")) and
        al_eq(xav_rs_get(xav_rslots_merge(d0, t0), -16), sym("adr")) and
        al_eq(xav_rs_get(xav_rslots_merge(d19, t19), -168), sym("adr")) and
        al_eq(xav_rs_get(xav_rslots_merge(d0, cl0), -16), sym("clob")) and
        al_eq(xav_rs_get(xav_rslots_merge(cl19, d19), -168), sym("clob")) and
        al_eq(xav_rs_get(xav_rslots_merge(a19, d19), -168), sym("adr")) and
        al_eq(xav_rs_get(xav_rslots_merge(d39, f39), -328), sym("adr")) and
        al_eq(xav_rs_get(xav_rslots_merge(n0, 0), -16), sym("nfx-nil")) and
        al_eq(xav_rs_get(xav_rslots_merge(n19, f19), -168), sym("nfx-nil")) and
        al_eq(xav_rs_get(xav_rslots_merge(n39, f39), -328), sym("nfx-nil")) and
        al_truthy(xav_amir_rslots_has_gc_p(d0, True, True, 1)) and
        al_truthy(xav_amir_rslots_has_gc_p(cl0, True, True, 1)) and
        (not al_truthy(xav_amir_rslots_has_gc_p(n0, True, True, 1))))):
        return (None, "rslots unit failed: packed 'clob/'adr/'nfx-nil lattice or GC-slot check mismatch")
    elif (not (al_eq(xav_rs_get(c0, -16), sym("custom")) and
        al_truthy(xav_amir_rslots_has_gc_p(c0, True, True, 1)) and
        (xav_rs_get(xav_rslots_merge(f39, c39), -328) is None) and
        (xav_rs_get(xav_rslots_drop_fx(f19), -168) is None))):
        return (None, "rslots unit failed: unknown tag overflow or drop-fx mismatch")
    elif (not (al_truthy(okc) and
        al_num_eq(al_at(st_post, 12), 0) and
        al_num_eq(al_len(al_at(st_post, 11)), 0))):
        return (None, "ubnd unit failed: standalone xav-amir-step-inst did not clear rax ubnd on call")
    else:
        return (True, None)

# Run all positive Phase V1 policy checks against Tier A and (where marked) Tier B tables.
# local
def xav_run_pol_pos_loop(cases: list[Any], rt_a: list[Any], rt_b: list[Any], cnt: int):
    if (cases is None):
        return (True, cnt, None)
    else:
        c = head(cases)
        nm = nth(0, c)
        also_b = nth(1, c)
        dump = nth(2, c)
        ok1, m1, _a1, _f1, _i1 = xav_verify_air_form_rt(dump, rt_a)
        if (ok1 is None):
            return (None, cnt, ("V1 policy positive failed (Tier A): " + nm + " -> " + m1))
        elif al_truthy(also_b):
            ok2, m2, _a2, _f2, _i2 = xav_verify_air_form_rt(dump, rt_b)
            if (ok2 is None):
                return (None, cnt, ("V1 policy positive failed (Tier B): " + nm + " -> " + m2))
            else:
                return xav_run_pol_pos_loop(tail(cases), rt_a, rt_b, al_wrap((cnt + 1)))
        else:
            return xav_run_pol_pos_loop(tail(cases), rt_a, rt_b, al_wrap((cnt + 1)))

# Run all negative Phase V1 policy checks, verifying every PoC fails with its pinned diagnostic substring.
# local
def xav_run_pol_neg_loop(cases: list[Any], rt_a: list[Any], rt_b: list[Any], cnt: int):
    if (cases is None):
        return (True, cnt, None)
    else:
        c = head(cases)
        nm = nth(0, c)
        strict_only = nth(1, c)
        dump = nth(2, c)
        want = nth(3, c)
        tbls = (rt_b if al_truthy(strict_only) else rt_a)
        ok, msg, _a, _f, _i = xav_verify_air_form_rt(dump, tbls)
        if al_truthy(ok):
            return (None, cnt, ("V1 policy negative unexpectedly passed: " + nm))
        elif (not al_truthy(xav_str_contains_p(msg, want))):
            return (None, cnt, ("V1 policy negative wrong reason: " + nm + " (want \"" + want + "\", got \"" + msg + "\")"))
        else:
            return xav_run_pol_neg_loop(tail(cases), rt_a, rt_b, al_wrap((cnt + 1)))

# Build a multi-function MIR dump fixture from an explicit list of function entries.
# local
def xav_pol_fns_dump(fents: list[Any]) -> list[Any]:
    return [sym("xa-air-mir-dump"), "v1pol", None, None, fents]

# Positive V2 hardening regression fixtures (must pass both Tier A and Tier B --strict-unpriv).
# local
def xav_pol_pos_v2_cases() -> list[Any]:
    return [
        [
            "v2-pos-setcc-movzx-clears-llbl",
            True,
            xav_pol_dump("xfn_v2p7", 0, [
                [0, "xfn_v2p7"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 16],
                [15, 11, "xstr_v2p7"],
                [10, 7, 7],
                [140, "e", 11],
                [141, 11],
                [3, 5, -16, 11],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "v2-pos-f64-to-str-raw-dead-rdi",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_v2p8a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v2p8a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [9, "xfn_v2p8b"],
                        [9, "rt_f64_to_str_raw"],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_v2p8b", 0, 80, True, [[0, "xfn_v2p8b"], [4, 0, 7], [21]]]
            ])
        ],
        [
            "v2-pos-multi-jtbl-rebounded",
            True,
            xav_pol_jtbl_dump("xfn_v2p9", 0, [
                [0, "xfn_v2p9"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [31, 0, 3],
                [15, 11, "xjtbl_v2p9a"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v2p9a"],
                [10, 0, 2],
                [5, "ae", "xjtd_v2p9b"],
                [15, 11, "xjtbl_v2p9b"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v2p9b"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v2p9b"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [
                ["xjtbl_v2p9a", "xjta_v2p9a", "xjta_v2p9a", "xjtd_v2p9b", "xjtd_v2p9b"],
                ["xjtbl_v2p9b", "xjta_v2p9b", "xjtd_v2p9b"]
            ])
        ],
        [
            "v2-pos-mv2-caller-reads-rdx",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_v2p10a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v2p10a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [9, "xfn_v2p10b"],
                        [1, 0, 2],
                        [150, 224, 0],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_v2p10b",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v2p10b"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 0, 8],
                        [4, 2, 16],
                        [4, 11, 2],
                        [71, 216, 11],
                        [14, 11, 5, 16],
                        [71, 224, 11],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ])
        ]
    ]

# Negative V2 jump-table & bounds hardening regressions.
# local
def xav_pol_neg_v2_jtbl_cases() -> list[Any]:
    return [
        [
            "v2-neg-jtbl-clobber-ror64",
            None,
            xav_pol_jtbl_dump("xfn_v2n1", 0, [
                [0, "xfn_v2n1"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [10, 0, 2],
                [5, "ae", "xjtd_v2n1"],
                [183, 0, 1],
                [15, 11, "xjtbl_v2n1"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v2n1"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v2n1"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v2n1", "xjta_v2n1", "xjtd_v2n1"]]),
            "not proven in [0, 2)"
        ],
        [
            "v2-neg-jtbl-clobber-movsx",
            None,
            xav_pol_jtbl_dump("xfn_v2n2", 0, [
                [0, "xfn_v2n2"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [31, 0, 1],
                [145, 8, 0, 0],
                [15, 11, "xjtbl_v2n2"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v2n2"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v2n2"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v2n2", "xjta_v2n2", "xjtd_v2n2"]]),
            "not proven in [0, 2)"
        ],
        [
            "v2-neg-jtbl-cmp-rr",
            None,
            xav_pol_jtbl_dump("xfn_v2n3", 0, [
                [0, "xfn_v2n3"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 1, 2],
                [22, 0, 1],
                [5, "ae", "xjtd_v2n3"],
                [15, 11, "xjtbl_v2n3"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v2n3"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v2n3"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v2n3", "xjta_v2n3", "xjtd_v2n3"]]),
            "not proven in [0, 2)"
        ],
        [
            "v2-neg-jtbl-neg-cmp-imm",
            None,
            xav_pol_jtbl_dump("xfn_v2n4", 0, [
                [0, "xfn_v2n4"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [10, 0, -1],
                [5, "ae", "xjtd_v2n4"],
                [15, 11, "xjtbl_v2n4"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v2n4"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v2n4"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v2n4", "xjta_v2n4", "xjtd_v2n4"]]),
            "not proven in [0, 2)"
        ],
        [
            "v2-neg-jtbl-loop-widen",
            None,
            xav_pol_jtbl_dump("xfn_v2n5", 0, [
                [0, "xfn_v2n5"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 0, 0],
                [0, 10],
                [15, 11, "xjtbl_v2n5"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v2n5"],
                [11, 0, 1],
                [7, 10],
                [0, "xjtd_v2n5"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [["xjtbl_v2n5", "xjta_v2n5", "xjtd_v2n5"]]),
            "not proven in [0, 2)"
        ],
        [
            "v2-neg-jtbl-multi-stale",
            None,
            xav_pol_jtbl_dump("xfn_v2n6", 0, [
                [0, "xfn_v2n6"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [31, 0, 3],
                [15, 11, "xjtbl_v2n6a"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v2n6a"],
                [15, 11, "xjtbl_v2n6b"],
                [44, 11, 11, 0],
                [60, 11],
                [0, "xjta_v2n6b"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, "xjtd_v2n6b"],
                [4, 0, 15],
                [1, 4, 5],
                [19, 5],
                [21]
            ], [
                ["xjtbl_v2n6a", "xjta_v2n6a", "xjta_v2n6a", "xjtd_v2n6b", "xjtd_v2n6b"],
                ["xjtbl_v2n6b", "xjta_v2n6b", "xjtd_v2n6b"]
            ]),
            "exceeds table span 2"
        ],
        [
            "v2-neg-jtbl-oob-load-no-jmp",
            None,
            xav_pol_dump("xfn_v2n7", 0, [
                [0, "xfn_v2n7"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [15, 11, "xjtbl_v2n7"],
                [44, 0, 11, 7],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "missing jump-table metadata"
        ],
        [
            "v2-neg-jtbl-quad-label",
            None,
            xav_pol_dump("xfn_v2n8", 0, [
                [0, "xfn_v2n8"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [47, "xjtbl_v2n8"]
            ]),
            "quad-label data word names a non-entry code label or forbidden runtime label"
        ],
        [
            "v2-neg-float-imm-mov",
            None,
            xav_pol_dump("xfn_v2n9", 0, [[0, "xfn_v2n9"], [18, 5], [1, 5, 4], [20, 0], [4, 0, 1.5], [1, 4, 5], [19, 5], [21]]),
            "invalid mov-ri operand/imm64"
        ]
    ]

# Negative V2 Tier A/B allowlist, staged-array, NHR unwind, and inter-procedural provenance regressions.
# local
def xav_pol_neg_v2_policy_cases() -> list[Any]:
    return [
        [
            "v2-neg-strict-syscall",
            True,
            xav_pol_dump("xfn_v2n10", 0, [
                [0, "xfn_v2n10"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 0, 39],
                [53],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "forbidden raw syscall under --strict-unpriv"
        ],
        [
            "v2-neg-strict-cross-xclo-lrip",
            True,
            xav_pol_dump("xfn_v2n11", 0, [
                [0, "xfn_v2n11"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [15, 0, "std_xclo:write_file"],
                [11, 0, 4],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "forbidden cross-unit lea-rip under --strict-unpriv: std_xclo:write_file"
        ],
        [
            "v2-neg-strict-bare-xclo-lrip",
            True,
            xav_pol_dump("xfn_v2n12", 0, [
                [0, "xfn_v2n12"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [15, 0, "xclo:write_file"],
                [11, 0, 4],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "forbidden cross-unit lea-rip under --strict-unpriv: xclo:write_file"
        ],
        [
            "v2-neg-strict-cross-xclo-quad",
            True,
            xav_pol_dump("xfn_v2n13", 0, [
                [0, "xfn_v2n13"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [47, "std_xclo:write_file"]
            ]),
            "quad-label data word names a non-entry code label or forbidden runtime label: std_xclo:write_file"
        ],
        [
            "v2-neg-strict-cross-rrip",
            True,
            xav_pol_dump("xfn_v2n14", 0, [[0, "xfn_v2n14"], [18, 5], [1, 5, 4], [20, 0], [16, 0, "std_xq_1"], [1, 4, 5], [19, 5], [21]]),
            "forbidden cross-unit mov-rrip under --strict-unpriv: std_xq_1"
        ],
        [
            "v2-neg-tierA-sha256-shani",
            None,
            xav_pol_dump("xfn_v2n15", 0, [
                [0, "xfn_v2n15"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 4096],
                [4, 6, 8192],
                [4, 2, 1],
                [9, "rt_sha256_blocks_shani"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "non-user-callable runtime routine: rt_sha256_blocks_shani"
        ],
        [
            "v2-neg-tierA-acr-tcp-read-core",
            None,
            xav_pol_dump("xfn_v2n16", 0, [
                [0, "xfn_v2n16"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 4096],
                [9, "rt_acr_tcp_read_core"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "non-user-callable runtime routine: rt_acr_tcp_read_core"
        ],
        [
            "v2-neg-tierA-ffi-memcpy-raw",
            None,
            xav_pol_dump("xfn_v2n17", 0, [
                [0, "xfn_v2n17"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 4096],
                [4, 6, 8192],
                [4, 2, 8],
                [9, "rt_ffi_memcpy_raw"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "non-user-callable runtime routine: rt_ffi_memcpy_raw"
        ],
        [
            "v2-neg-rt-b-error-staged",
            None,
            xav_pol_dump("xfn_v2n18", 0, [
                [0, "xfn_v2n18"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 999999],
                [70, 6, 0],
                [9, "rt_b_error"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "is not a counted frame pointer for rt_b_error"
        ],
        [
            "v2-neg-staged-below-rsp",
            None,
            xav_pol_dump("xfn_v2n19", 0, [
                [0, "xfn_v2n19"],
                [18, 5],
                [1, 5, 4],
                [20, 1000],
                [4, 7, 100],
                [14, 6, 5, -8000],
                [9, "rt_b_fx_sub_v"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "below allocated stack rsp for rt_b_fx_sub_v"
        ],
        [
            "v2-neg-staged-raw-slot",
            None,
            xav_pol_dump("xfn_v2n20", 1, [
                [0, "xfn_v2n20"],
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [12, 4, 8],
                [4, 0, 1],
                [3, 5, -16, 0],
                [4, 7, 1],
                [14, 6, 5, -16],
                [9, "rt_b_fx_sub_v"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "contains raw/uninit slot for rt_b_fx_sub_v"
        ],
        [
            "v2-neg-staged-zero-cnt-frame",
            None,
            xav_pol_dump("xfn_v2n21", 1, [
                [0, "xfn_v2n21"],
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [12, 4, 8],
                [142, 5, -16, 7],
                [4, 7, 0],
                [14, 6, 5, 8],
                [9, "rt_b_vec"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "frame pointer passed in rsi to rt_b_vec"
        ],
        [
            "v2-neg-nhr-catch-ret-r12",
            None,
            xav_pol_dump("xfn_v2n22", 0, [
                [0, "xfn_v2n22"],
                [18, 5],
                [1, 5, 4],
                [20, 1515870755],
                [12, 4, 32],
                [3, 5, -16, 12],
                [3, 5, -24, 13],
                [4, 12, 4096],
                [4, 13, 8192],
                [4, 7, 7],
                [4, 2, 7],
                [70, 9, 208],
                [10, 9, 0],
                [5, "e", "rt_unwind_return"],
                [4, 11, 2],
                [71, 216, 11],
                [2, 10, 9, 16],
                [71, 224, 10],
                [2, 10, 9, 0],
                [71, 208, 10],
                [2, 5, 9, 8],
                [2, 4, 9, 16],
                [2, 11, 9, 24],
                [1, 0, 7],
                [60, 11]
            ]),
            "xfn_v2n22@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
        ],
        [
            "v2-neg-user-call-tc-launder",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v2n23a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v2n23a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [70, 7, 0],
                        [9, "xfn_v2n23b"],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_v2n23b", 0, 80, True, [[0, "xfn_v2n23b"], [4, 0, 0], [3, 7, 320, 0], [4, 0, 7], [21]]]
            ]),
            "thread-context pointer passed in rdi to xfn_v2n23b"
        ],
        [
            "v2-neg-user-call-frame-launder",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v2n24a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v2n24a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [14, 7, 5, 8],
                        [9, "xfn_v2n24b"],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_v2n24b", 0, 80, True, [[0, "xfn_v2n24b"], [4, 0, 0], [3, 7, 0, 0], [4, 0, 7], [21]]]
            ]),
            "frame pointer passed in rdi to xfn_v2n24b"
        ],
        [
            "v2-neg-ret-tc-launder",
            None,
            xav_pol_fns_dump([
                ["xfn_v2n25a", 0, 80, True, [[0, "xfn_v2n25a"], [70, 0, 0], [21]]],
                [
                    "xfn_v2n25b",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v2n25b"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [9, "xfn_v2n25a"],
                        [4, 6, 0],
                        [3, 0, 320, 6],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ]),
            "thread-context pointer passed in rax to <return>"
        ],
        [
            "v2-neg-ret-mv-tc-launder",
            None,
            xav_pol_dump("xfn_v2n26", 0, [
                [0, "xfn_v2n26"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 0, 7],
                [70, 2, 0],
                [4, 11, 2],
                [71, 216, 11],
                [14, 11, 5, 16],
                [71, 224, 11],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "thread-context pointer passed in rdx to <mv-return>"
        ],
        [
            "v2-neg-clob-dead-rdx-deref",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v2n27a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v2n27a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [9, "xfn_v2n27b"],
                        [4, 6, 0],
                        [3, 2, 320, 6],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_v2n27b", 0, 80, True, [[0, "xfn_v2n27b"], [70, 2, 0], [4, 0, 7], [21]]]
            ]),
            "memory access through call-clobbered register rdx"
        ],
        [
            "v2-neg-clob-dead-spill-reload",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v2n28a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v2n28a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 16],
                        [9, "xfn_v2n28b"],
                        [3, 5, -16, 6],
                        [2, 10, 5, -16],
                        [4, 7, 0],
                        [3, 10, 320, 7],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_v2n28b", 0, 80, True, [[0, "xfn_v2n28b"], [70, 6, 0], [4, 0, 7], [21]]]
            ]),
            "memory access through call-clobbered register r10"
        ]
    ]

# Build a chain of `n` functions `xfn_v3c<i>` (i = 0..n-1, caller first) where each calls the next and the last
# reads rsi on entry, so rsi is live into `xfn_v3c0` only through n - 1 inter-procedural propagation steps.
# local
def xav_pol_v3_chain(i: int, n: int, acc: list[Any]) -> list[Any]:
    if (i < 0):
        return acc
    else:
        nm = ("xfn_v3c" + str(i))
        return xav_pol_v3_chain(al_wrap((i - 1)), n, cons(
            [
                nm,
                0,
                80,
                True,
                (
                    [[0, nm], [1, 0, 6], [21]]
                    if al_num_eq(i, al_wrap((n - 1)))
                    else [
                        [0, nm],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [9, ("xfn_v3c" + str(al_wrap((i + 1))))],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                )
            ],
            acc
        ))

# Positive Opus review regressions: dead call-clobbered registers a tail callee never reads may be forwarded.
# local
def xav_pol_pos_v3_cases() -> list[Any]:
    return [
        [
            "v3-pos-tg-dead-unread",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_v3p1a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3p1a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [9, "xfn_v3p1h"],
                        [1, 4, 5],
                        [19, 5],
                        [4, 7, 7],
                        [15, 11, "xfn_v3p1g"],
                        [7, "rt_tail_guard"]
                    ]
                ],
                ["xfn_v3p1h", 0, 80, True, [[0, "xfn_v3p1h"], [70, 6, 0], [4, 0, 7], [21]]],
                ["xfn_v3p1g", 0, 80, True, [[0, "xfn_v3p1g"], [1, 0, 7], [21]]]
            ])
        ],
        [
            "v3-pos-tailjmp-dead-unread",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_v3p2a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3p2a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [9, "xfn_v3p2h"],
                        [1, 4, 5],
                        [19, 5],
                        [4, 7, 7],
                        [7, "xfn_v3p2g"]
                    ]
                ],
                ["xfn_v3p2h", 0, 80, True, [[0, "xfn_v3p2h"], [70, 6, 0], [70, 1, 0], [4, 0, 7], [21]]],
                ["xfn_v3p2g", 0, 80, True, [[0, "xfn_v3p2g"], [1, 0, 7], [21]]]
            ])
        ],
        [
            "v3-pos-clo-arity-guarded",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_v3p3a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3p3a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [9, "xfn_v3p3h"],
                        [4, 7, 7],
                        [9, "xfn_v3p3f"],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_v3p3h", 0, 80, True, [[0, "xfn_v3p3h"], [70, 6, 0], [4, 0, 7], [21]]],
                [
                    "xfn_v3p3f",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3p3f"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [14, 10, 7, -4],
                        [13, 10, 7],
                        [5, "ne", "rt_type_err"],
                        [2, 10, 7, 12],
                        [10, 10, 0],
                        [5, "ne", "rt_type_err"],
                        [1, 10, 7],
                        [2, 0, 10, 4],
                        [59, 0],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ])
        ],
        [
            "v3-pos-ffi-allowlisted",
            None,
            xav_pol_dump("xfn_v3p4", 0, [[0, "xfn_v3p4"], [18, 5], [1, 5, 4], [20, 0], [9, "rt_ffi_null_ptr"], [1, 4, 5], [19, 5], [21]])
        ],
        [
            "v3-pos-ffi-exact-arity-dead-unused",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3p5",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3p5"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [9, "xfn_v3p5h"],
                        [4, 7, 0],
                        [4, 6, 0],
                        [9, "rt_ffi_read_u8"],
                        [4, 7, 0],
                        [4, 6, 0],
                        [4, 2, 0],
                        [9, "rt_ffi_write_u8"],
                        [4, 0, 0],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_v3p5h",
                    0,
                    80,
                    True,
                    [[0, "xfn_v3p5h"], [70, 6, 0], [70, 2, 0], [70, 1, 0], [70, 8, 0], [4, 0, 7], [21]]
                ]
            ])
        ],
        [
            "v3-pos-bitcast-exact-arity-dead-unused",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3p6",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3p6"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [9, "xfn_v3p6h"],
                        [4, 7, 0],
                        [9, "rt_b_f64_to_bits"],
                        [4, 7, 0],
                        [9, "rt_b_bits_to_f64"],
                        [4, 0, 0],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_v3p6h",
                    0,
                    80,
                    True,
                    [[0, "xfn_v3p6h"], [70, 6, 0], [70, 2, 0], [70, 1, 0], [70, 8, 0], [70, 9, 0], [4, 0, 7], [21]]
                ]
            ])
        ]
    ]

# Negative Opus review regressions over the ported V2 soundness fixes (holes left open by the original port).
# local
def xav_pol_neg_v3_cases() -> list[Any]:
    return [
        [
            "v3-neg-arity-xxh64-rcx",
            None,
            xav_pol_dump("xfn_v3n1", 0, [
                [0, "xfn_v3n1"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 7],
                [4, 6, 7],
                [4, 2, 7],
                [70, 1, 0],
                [9, "rt_b_bytes_xxh64"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "thread-context pointer passed in rcx to rt_b_bytes_xxh64"
        ],
        [
            "v3-neg-trap-leaf-rsp-reload",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3n2a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n2a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [70, 7, 0],
                        [9, "xfn_v3n2b"],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_v3n2b",
                    1,
                    80,
                    True,
                    [
                        [0, "xfn_v3n2b"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1],
                        [12, 4, 8],
                        [3, 5, -16, 7],
                        [7, ".Lv3n2"],
                        [0, ".Lv3n2"],
                        [2, 0, 4, 0],
                        [3, 0, 0, 0],
                        [9, "rt_type_err"]
                    ]
                ]
            ]),
            "thread-context pointer passed in rdi to xfn_v3n2b"
        ],
        [
            "v3-neg-long-chain-liveness",
            None,
            xav_pol_fns_dump(cons(
                [
                    "xfn_v3n3",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n3"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [70, 6, 0],
                        [9, "xfn_v3c0"],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                xav_pol_v3_chain(19, 20, None)
            )),
            "thread-context pointer passed in rsi to xfn_v3c0"
        ],
        [
            "v3-neg-mvmin-indirect-tail",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3n4a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n4a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 0],
                        [9, "xfn_v3n4b"],
                        [1, 0, 2],
                        [150, 224, 0],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_v3n4b",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n4b"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [10, 7, 0],
                        [5, "e", ".Lv3n4"],
                        [4, 0, 8],
                        [4, 2, 16],
                        [4, 11, 2],
                        [71, 216, 11],
                        [14, 11, 5, 16],
                        [71, 224, 11],
                        [1, 4, 5],
                        [19, 5],
                        [21],
                        [0, ".Lv3n4"],
                        [1, 4, 5],
                        [19, 5],
                        [2, 11, 7, 8],
                        [4, 10, 7],
                        [60, 11]
                    ]
                ]
            ]),
            "call-clobbered register passed in rax to <return>"
        ],
        [
            "v3-neg-mv-publish-then-call",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3n5a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n5a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 0, 8],
                        [4, 2, 16],
                        [4, 11, 2],
                        [71, 216, 11],
                        [14, 11, 5, 16],
                        [71, 224, 11],
                        [9, "xfn_v3n5b"],
                        [4, 0, 8],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_v3n5b", 0, 80, True, [[0, "xfn_v3n5b"], [4, 0, 7], [21]]]
            ]),
            "call-clobbered register returned via published MV return"
        ],
        [
            "v3-neg-unwind-deliver-dead-rdi",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3n6a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n6a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [9, "xfn_v3n6b"],
                        [1, 4, 5],
                        [19, 5],
                        [7, "rt_unwind_return"]
                    ]
                ],
                ["xfn_v3n6b", 0, 80, True, [[0, "xfn_v3n6b"], [70, 7, 0], [4, 0, 7], [21]]]
            ]),
            "catch-return value rdi is a call-clobbered dead register"
        ],
        [
            "v3-neg-handler-dead-rsi",
            None,
            xav_pol_dump("xfn_v3n7", 0, append(
                [[0, "xfn_v3n7"], [18, 5], [1, 5, 4], [20, 0]],
                append(
                    xav_amir_catch_enter_seq(12, 9, 11),
                    [[4, 7, 7], [4, 6, 7], [9, "rt_type_err"], [0, 12], [2, 0, 6, 0], [9, "rt_type_err"]]
                )
            )),
            "memory access through call-clobbered register rsi"
        ],
        [
            "v3-neg-tg-forward-dead",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3n8a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n8a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [9, "xfn_v3n8h"],
                        [1, 4, 5],
                        [19, 5],
                        [4, 7, 7],
                        [15, 11, "xfn_v3n8g"],
                        [7, "rt_tail_guard"]
                    ]
                ],
                ["xfn_v3n8h", 0, 80, True, [[0, "xfn_v3n8h"], [70, 6, 0], [4, 0, 7], [21]]],
                ["xfn_v3n8g", 0, 80, True, [[0, "xfn_v3n8g"], [1, 0, 6], [21]]]
            ]),
            "call-clobbered register rsi forwarded through rt_tail_guard to xfn_v3n8g"
        ],
        [
            "v3-neg-rep-movs-dead-rcx",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3n9a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n9a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [9, "xfn_v3n9b"],
                        [4, 6, 4096],
                        [4, 7, 8192],
                        [54],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_v3n9b", 0, 80, True, [[0, "xfn_v3n9b"], [4, 0, 7], [21]]]
            ]),
            "rep movs through call-clobbered rcx/rsi/rdi"
        ],
        [
            "v3-neg-clob-partial-reload",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3n10a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n10a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 16],
                        [9, "xfn_v3n10b"],
                        [3, 5, -16, 6],
                        [38, 0, 5, -16],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_v3n10b", 0, 80, True, [[0, "xfn_v3n10b"], [70, 6, 0], [4, 0, 7], [21]]]
            ]),
            "partial, vector or atomic access to a call-clobbered spill slot"
        ],
        [
            "v3-neg-clob-xchg-reload",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3n11a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n11a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 16],
                        [9, "xfn_v3n11b"],
                        [3, 5, -16, 6],
                        [4, 0, 7],
                        [73, 5, -16, 0],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_v3n11b", 0, 80, True, [[0, "xfn_v3n11b"], [70, 6, 0], [4, 0, 7], [21]]]
            ]),
            "partial, vector or atomic access to a call-clobbered spill slot"
        ],
        [
            "v3-neg-clo-arity-unguarded",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3n12a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n12a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [70, 6, 0],
                        [9, "xfn_v3n12f"],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_v3n12f",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n12f"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [2, 10, 7, 12],
                        [10, 10, 0],
                        [2, 0, 7, 4],
                        [59, 0],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ]),
            "thread-context pointer passed in rsi to xfn_v3n12f"
        ],
        [
            "v3-neg-mv-count-overwritten",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3n13a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n13a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [9, "xfn_v3n13b"],
                        [4, 6, 0],
                        [3, 2, 320, 6],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_v3n13b",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n13b"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 0, 8],
                        [70, 2, 0],
                        [4, 1, 16],
                        [4, 8, 16],
                        [150, 216, 4],
                        [14, 11, 5, 16],
                        [71, 224, 11],
                        [150, 216, 1],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ]),
            "memory access through call-clobbered register rdx"
        ],
        [
            "v3-neg-ffi-not-allowlisted",
            None,
            xav_pol_dump("xfn_v3n14", 0, [[0, "xfn_v3n14"], [18, 5], [1, 5, 4], [20, 0], [9, "rt_ffi_trap_msg"], [1, 4, 5], [19, 5], [21]]),
            "non-user-callable runtime routine: rt_ffi_trap_msg"
        ],
        [
            "v3-neg-ffi-dead-live-arg",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3n15",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n15"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [9, "xfn_v3n15h"],
                        [4, 7, 0],
                        [9, "rt_ffi_read_u8"],
                        [4, 0, 0],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_v3n15h", 0, 80, True, [[0, "xfn_v3n15h"], [70, 6, 0], [4, 0, 7], [21]]]
            ]),
            "call-clobbered register passed in rsi to rt_ffi_read_u8"
        ],
        [
            "v3-neg-arity-dot-sel-dead-rdx",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_v3n16",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_v3n16"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [9, "xfn_v3n16h"],
                        [4, 7, 0],
                        [4, 6, 0],
                        [9, "rt_b_f64_vec_dot_sel"],
                        [4, 0, 0],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_v3n16h", 0, 80, True, [[0, "xfn_v3n16h"], [70, 2, 0], [4, 0, 7], [21]]]
            ]),
            "call-clobbered register passed in rdx to rt_b_f64_vec_dot_sel"
        ]
    ]

# Advance deterministic 31-bit LCG state for reproducible adversarial MIR fuzz generation.
# local
def xav_fuzz_next(s: int) -> int:
    return (al_wrap((al_wrap((s * 1103515245)) + 12345)) & 2147483647)

# Pick an element from non-empty list `xs` indexed by `s mod (len xs)`.
# local
def xav_fuzz_pick(xs: list[Any], s: int):
    return nth((s % xav_list_len(xs)), xs)

# Family A generator: craft an unsound jump-table dispatch with randomized index reg, clobber op, or bad guard.
# local
def xav_fuzz_gen_jtbl_neg(i: int, s: int) -> list[Any]:
    s1 = xav_fuzz_next(s)
    s2 = xav_fuzz_next(s1)
    ireg = xav_fuzz_pick([0, 1, 2, 6, 7, 8, 9, 10], s)
    mode = (s1 % 5)
    fname = ("xfn_fza_" + str(i))
    tlbl = ("xjtbl_fza_" + str(i))
    albl = ("xjta_fza_" + str(i))
    dlbl = ("xjtd_fza_" + str(i))
    span = al_wrap((2 + (s2 % 4)))
    clob_ins = xav_fuzz_pick([
        [183, ireg, 1],
        [145, 8, ireg, ireg],
        [145, 32, ireg, ireg],
        [140, "e", ireg],
        [36, ireg, 1],
        [34, ireg, 1],
        [11, ireg, 1],
        [12, ireg, 1],
        [56, ireg, ireg],
        [137, ireg, 3],
        [138, ireg],
        [61, ireg],
        [62, ireg]
    ], s2)
    bad_cc = xav_fuzz_pick(["g", "ge", "l", "le", "ne", "s", "ns", "o", "no"], s2)
    guard_seq = (lambda __xar_k: ([[10, ireg, span], [5, "ae", dlbl], clob_ins] if al_equal(__xar_k, 0) else ([[10, ireg, span], [5, bad_cc, dlbl]] if al_equal(__xar_k, 1) else ([[10, ireg, al_wrap((span + 1))], [5, "ae", dlbl]] if al_equal(__xar_k, 2) else ([[10, ireg, -1], [5, "ae", dlbl]] if al_equal(__xar_k, 3) else [[13, ireg, al_wrap((span - 1))]])))))(mode)
    slots = xav_fuzz_mk_slots(span, albl, dlbl, None)
    return xav_pol_jtbl_dump(fname, 0, append(
        [[0, fname], [18, 5], [1, 5, 4], [20, 0]],
        guard_seq,
        [
            [15, 11, tlbl],
            [44, 11, 11, ireg],
            [60, 11],
            [0, albl],
            [4, 0, 7],
            [1, 4, 5],
            [19, 5],
            [21],
            [0, dlbl],
            [4, 0, 15],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ), [cons(tlbl, slots)])

# Build a jump-table target list of length `span` alternating `albl` and `dlbl`.
# local
def xav_fuzz_mk_slots(span: int, albl: str, dlbl: str, acc: list[Any]) -> list[Any]:
    if (span <= 0):
        return acc
    else:
        return xav_fuzz_mk_slots(al_wrap((span - 1)), albl, dlbl, cons((dlbl if al_num_eq(span, 1) else albl), acc))

# Family B generator: craft a forbidden Tier A internal or Tier B --strict-unpriv transfer/data-word bypass.
# local
def xav_fuzz_gen_sym_neg(i: int, s: int) -> tuple[bool, list[Any]]:
    s1 = xav_fuzz_next(s)
    strict_only = al_bool(al_num_eq((s % 2), 1))
    fname = ("xfn_fzb_" + str(i))
    tier_a_bad = [
        "rt_pal_mprotect",
        "rt_gc_run",
        "rt_sha256_blocks_shani",
        "rt_sha1_blocks_shani",
        "rt_crc32c_hw",
        "rt_cstr_to_num",
        "rt_acr_tcp_read_core",
        "rt_acr_node_write_frame",
        "rt_acr_recv_mbox_impl",
        "rt_ffi_memcpy_raw",
        "rt_ffi_cleanup_free_node",
        "rt_w1s_mmap_anon",
        "rt_w2s_install_jit"
    ]
    tier_b_bad = [
        "rt_ffi_read_u8",
        "rt_b_write_file",
        "rt_b_sys_exec",
        "rt_b_par_run",
        "rt_acr_spawn",
        "std_xfn:print_line",
        "o9a_xfn_evil"
    ]
    tier_b_lrip = [
        "rt_clo_write_file",
        "rt_clo_sys_exec",
        "std_xclo:write_file",
        "xclo:ext_io",
        "std_xfn:print_line",
        "std_xjtbl_1"
    ]
    op_mode = (s1 % 4)
    if al_truthy(strict_only):
        return cons(
            True,
            xav_pol_dump(fname, 0, (lambda __xar_k: ([[0, fname], [18, 5], [1, 5, 4], [20, 0], [4, 0, 39], [53], [4, 0, 7], [1, 4, 5], [19, 5], [21]] if al_equal(__xar_k, 0) else ([
                [0, fname],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [9, xav_fuzz_pick(tier_b_bad, s1)],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ] if al_equal(__xar_k, 1) else ([
                [0, fname],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [15, 0, xav_fuzz_pick(tier_b_lrip, s1)],
                [11, 0, 4],
                [1, 4, 5],
                [19, 5],
                [21]
            ] if al_equal(__xar_k, 2) else [
                [0, fname],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [47, xav_fuzz_pick(tier_b_lrip, s1)]
            ]))))(op_mode))
        )
    else:
        return cons(
            None,
            xav_pol_dump(fname, 0, [
                [0, fname],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [9, xav_fuzz_pick(tier_a_bad, s1)],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        )

# Family C generator: craft an unsound staged-array call violating count, alignment, rsp, header, or raw-slot bounds.
# local
def xav_fuzz_gen_staged_neg(i: int, s: int) -> list[Any]:
    s1 = xav_fuzz_next(s)
    fname = ("xfn_fzc_" + str(i))
    tgt = xav_fuzz_pick([
        "rt_b_vec",
        "rt_b_list",
        "rt_b_add",
        "rt_b_apply",
        "rt_b_funcall",
        "rt_b_fx_sub_v",
        "rt_b_error",
        "rt_call_clo"
    ], s)
    is_clo = al_equal(tgt, "rt_call_clo")
    creg = (6 if al_truthy(is_clo) else 7)
    breg = (2 if al_truthy(is_clo) else 6)
    mode = (s1 % 6)
    setup = (lambda __xar_k: ([[20, 1], [12, 4, 8], [142, 5, -16, 7], [4, creg, 2], [14, breg, 5, -16]] if al_equal(__xar_k, 0) else ([[20, 1], [12, 4, 8], [142, 5, -16, 7], [4, creg, -1], [14, breg, 5, -16]] if al_equal(__xar_k, 1) else ([[20, 1], [12, 4, 8], [142, 5, -16, 7], [4, creg, 2147483647], [14, breg, 5, -16]] if al_equal(__xar_k, 2) else ([[20, 2], [12, 4, 16], [142, 5, -16, 7], [142, 5, -24, 7], [4, creg, 1], [14, breg, 5, -20]] if al_equal(__xar_k, 3) else ([[20, 1], [12, 4, 8], [142, 5, -16, 7], [4, creg, 1], [4, breg, 4096]] if al_equal(__xar_k, 4) else [[20, 1], [12, 4, 8], [142, 5, -16, 1], [4, creg, 1], [14, breg, 5, -16]]))))))(mode)
    return xav_pol_dump(fname, 1, append([[0, fname], [18, 5], [1, 5, 4]], setup, [[9, tgt], [4, 0, 7], [1, 4, 5], [19, 5], [21]]))

# Family D generator: craft a 2-function provenance or call-clobber smuggling attack.
# local
def xav_fuzz_gen_prov_neg(i: int, s: int) -> list[Any]:
    s1 = xav_fuzz_next(s)
    fa = ("xfn_fzd_a_" + str(i))
    fb = ("xfn_fzd_b_" + str(i))
    areg = xav_fuzz_pick([7, 6, 2, 1, 8, 9], s)
    mode = (s1 % 4)
    __xar_case_k = mode
    if al_equal(__xar_case_k, 0):
        return xav_pol_fns_dump([
            [
                fa,
                0,
                80,
                True,
                [[0, fa], [18, 5], [1, 5, 4], [20, 0], [70, areg, 0], [9, fb], [4, 0, 7], [1, 4, 5], [19, 5], [21]]
            ],
            [fb, 0, 80, True, [[0, fb], [4, 0, 0], [3, areg, 320, 0], [4, 0, 7], [21]]]
        ])
    elif al_equal(__xar_case_k, 1):
        return xav_pol_fns_dump([
            [
                fa,
                0,
                80,
                True,
                [
                    [0, fa],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [14, areg, 5, 8],
                    [9, fb],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ],
            [fb, 0, 80, True, [[0, fb], [4, 0, 0], [3, areg, 0, 0], [4, 0, 7], [21]]]
        ])
    elif al_equal(__xar_case_k, 2):
        return xav_pol_fns_dump([
            [fa, 0, 80, True, [[0, fa], [70, 0, 0], [21]]],
            [
                fb,
                0,
                80,
                True,
                [
                    [0, fb],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [9, fa],
                    [4, 6, 0],
                    [3, 0, 320, 6],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ]
        ])
    else:
        return xav_pol_fns_dump([
            [
                fa,
                0,
                80,
                True,
                [
                    [0, fa],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [9, fb],
                    [4, 11, 0],
                    [3, areg, 320, 11],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ],
            [fb, 0, 80, True, [[0, fb], [70, areg, 0], [4, 0, 7], [21]]]
        ])

# Family E generator: craft a randomized VALID pure MIR function (must pass both Tier A and Tier B --strict-unpriv);
# its input register is never r10, which a root entrypoint may not read (xav-env-ungrounded).
# local
def xav_fuzz_gen_valid_pos(i: int, s: int) -> list[Any]:
    s1 = xav_fuzz_next(s)
    fname = ("xfn_fze_" + str(i))
    tlbl = ("xjtbl_fze_" + str(i))
    albl = ("xjta_fze_" + str(i))
    dlbl = ("xjtd_fze_" + str(i))
    ireg = xav_fuzz_pick([0, 1, 2, 6, 7, 8, 9], s)
    mode = (s1 % 4)
    __xar_case_k = mode
    if al_equal(__xar_case_k, 0):
        span = al_wrap((2 + (s % 5)))
        return xav_pol_jtbl_dump(fname, 0, [
            [0, fname],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [10, ireg, span],
            [5, "ae", dlbl],
            [15, 11, tlbl],
            [44, 11, 11, ireg],
            [60, 11],
            [0, albl],
            [4, 0, 7],
            [1, 4, 5],
            [19, 5],
            [21],
            [0, dlbl],
            [4, 0, 15],
            [1, 4, 5],
            [19, 5],
            [21]
        ], [cons(tlbl, xav_fuzz_mk_slots(span, albl, dlbl, None))])
    elif al_equal(__xar_case_k, 1):
        return xav_pol_jtbl_dump(fname, 0, [
            [0, fname],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [31, ireg, 3],
            [15, 11, tlbl],
            [44, 11, 11, ireg],
            [60, 11],
            [0, albl],
            [4, 0, 7],
            [1, 4, 5],
            [19, 5],
            [21],
            [0, dlbl],
            [4, 0, 15],
            [1, 4, 5],
            [19, 5],
            [21]
        ], [cons(tlbl, xav_fuzz_mk_slots(4, albl, dlbl, None))])
    elif al_equal(__xar_case_k, 2):
        return xav_pol_dump(fname, 2, [
            [0, fname],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [12, 4, 16],
            [142, 5, -16, 7],
            [142, 5, -24, 8],
            [4, 7, 2],
            [14, 6, 5, -24],
            [9, "rt_b_vec"],
            [1, 4, 5],
            [19, 5],
            [21]
        ])
    else:
        return xav_pol_dump(fname, 0, [
            [0, fname],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 16],
            [15, 11, "xstr_fze"],
            [10, ireg, 7],
            [140, "e", 11],
            [141, 11],
            [3, 5, -16, 11],
            [4, 0, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ])

# Execute `n` deterministic fuzz seeds across Families A-E, failing closed on any unsound accept or false reject.
# local
def xav_pol_fuzz_loop(i: int, s: int, rt_a: list[Any], rt_b: list[Any]) -> tuple[bool, int, str | None]:
    if (i >= 160):
        return (True, i, None)
    else:
        s1 = xav_fuzz_next(s)
        if (i < 40):
            ok, _m, _a, _f, _i = xav_verify_air_form_rt(xav_fuzz_gen_jtbl_neg(i, s), rt_a)
            if al_truthy(ok):
                return (None, i, ("V2 fuzz Family A unexpectedly passed seed=" + str(i)))
            else:
                return xav_pol_fuzz_loop(al_wrap((i + 1)), s1, rt_a, rt_b)
        elif (i < 80):
            c = xav_fuzz_gen_sym_neg(i, s)
            ok, _m, _a, _f, _i = xav_verify_air_form_rt(tail(c), (rt_b if al_truthy(head(c)) else rt_a))
            if al_truthy(ok):
                return (None, i, ("V2 fuzz Family B unexpectedly passed seed=" + str(i)))
            else:
                return xav_pol_fuzz_loop(al_wrap((i + 1)), s1, rt_a, rt_b)
        elif (i < 110):
            ok, _m, _a, _f, _i = xav_verify_air_form_rt(xav_fuzz_gen_staged_neg(i, s), rt_a)
            if al_truthy(ok):
                return (None, i, ("V2 fuzz Family C unexpectedly passed seed=" + str(i)))
            else:
                return xav_pol_fuzz_loop(al_wrap((i + 1)), s1, rt_a, rt_b)
        elif (i < 140):
            ok, _m, _a, _f, _i = xav_verify_air_form_rt(xav_fuzz_gen_prov_neg(i, s), rt_a)
            if al_truthy(ok):
                return (None, i, ("V2 fuzz Family D unexpectedly passed seed=" + str(i)))
            else:
                return xav_pol_fuzz_loop(al_wrap((i + 1)), s1, rt_a, rt_b)
        else:
            d = xav_fuzz_gen_valid_pos(i, s)
            ok1, m1, _a1, _f1, _i1 = xav_verify_air_form_rt(d, rt_a)
            if (ok1 is None):
                return (None, i, ("V2 fuzz Family E failed Tier A seed=" + str(i) + " -> " + m1))
            else:
                ok2, m2, _a2, _f2, _i2 = xav_verify_air_form_rt(d, rt_b)
                if (ok2 is None):
                    return (None, i, ("V2 fuzz Family E failed Tier B seed=" + str(i) + " -> " + m2))
                else:
                    return xav_pol_fuzz_loop(al_wrap((i + 1)), s1, rt_a, rt_b)

# Positive regressions for exact arity-1 runtime routines previously over-checked (f64_to_bits, bits_to_f64,
# sys_random_bytes).
# local
def xav_pol_pos_arity_cases() -> list[Any]:
    return [
        [
            "arity-pos-f64-to-bits-1",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_artp1",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_artp1"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [9, "xfn_artp1h"],
                        [4, 7, 7],
                        [9, "rt_b_f64_to_bits"],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_artp1h", 0, 80, True, [[0, "xfn_artp1h"], [70, 6, 0], [4, 0, 7], [21]]]
            ])
        ],
        [
            "arity-pos-bits-to-f64-1",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_artp2",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_artp2"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [9, "xfn_artp2h"],
                        [4, 7, 7],
                        [9, "rt_b_bits_to_f64"],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_artp2h", 0, 80, True, [[0, "xfn_artp2h"], [70, 6, 0], [70, 8, 0], [4, 0, 7], [21]]]
            ])
        ],
        [
            "arity-pos-sys-random-bytes-1",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_artp3",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_artp3"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [9, "xfn_artp3h"],
                        [4, 7, 7],
                        [9, "rt_b_sys_random_bytes"],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_artp3h", 0, 80, True, [[0, "xfn_artp3h"], [70, 1, 0], [4, 0, 7], [21]]]
            ])
        ]
    ]

# Negative regressions for multi-arg runtime routines previously under-checked at arity 2 by broad prefix wildcards.
# local
def xav_pol_neg_arity_cases() -> list[Any]:
    return [
        [
            "arity-neg-strbuf-push-slice-arg4-frame",
            True,
            xav_pol_dump("xfn_artn1", 0, [
                [0, "xfn_artn1"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [14, 1, 5, -16],
                [4, 7, 7],
                [4, 6, 7],
                [4, 2, 7],
                [9, "rt_b_strbuf_push_slice"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "frame pointer passed in rcx to rt_b_strbuf_push_slice"
        ],
        [
            "arity-neg-f64-vec-dot-sel-arg3-dead",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_artn2",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_artn2"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [9, "xfn_artn2h"],
                        [4, 7, 7],
                        [4, 6, 7],
                        [9, "rt_b_f64_vec_dot_sel"],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_artn2h", 0, 80, True, [[0, "xfn_artn2h"], [70, 2, 0], [4, 0, 7], [21]]]
            ]),
            "call-clobbered register passed in rdx to rt_b_f64_vec_dot_sel"
        ],
        [
            "arity-neg-i64-vec-hash-sum-arg4-dead",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_artn3",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_artn3"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [9, "xfn_artn3h"],
                        [4, 7, 7],
                        [4, 6, 7],
                        [4, 2, 7],
                        [9, "rt_b_i64_vec_hash_sum"],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_artn3h", 0, 80, True, [[0, "xfn_artn3h"], [70, 1, 0], [4, 0, 7], [21]]]
            ]),
            "call-clobbered register passed in rcx to rt_b_i64_vec_hash_sum"
        ]
    ]

# Closure-arity fixture: `<p>a` calls helper `<p>h`, sets the argument registers with `args`, then calls `<p>f`, so
# every caller-saved argument register `args` does not set stays dead from the helper call and the dump passes
# exactly when `<p>f`'s closure dispatch is proven to read only its arguments.
# local
def xav_pol_clo_fixture_args(p: str, ngc: int, args: list[Any], body: list[Any]) -> list[Any]:
    return xav_pol_fns_dump([
        [
            (p + "a"),
            0,
            80,
            True,
            append(
                [[0, (p + "a")], [18, 5], [1, 5, 4], [20, 0], [4, 7, 7], [9, (p + "h")]],
                append(args, [[9, (p + "f")], [4, 0, 7], [1, 4, 5], [19, 5], [21]])
            )
        ],
        [(p + "h"), 0, 80, True, [[0, (p + "h")], [70, 6, 0], [4, 0, 7], [21]]],
        [(p + "f"), ngc, 80, True, cons([0, (p + "f")], body)]
    ])

# xav-pol-clo-fixture-args with every caller-saved argument register but rdi left dead.
# local
def xav_pol_clo_fixture(p: str, ngc: int, body: list[Any]) -> list[Any]:
    return xav_pol_clo_fixture_args(p, ngc, [[4, 7, 7]], body)

# Opus-2 R83 CRIT-1 fixture: `<p>f` spills its closure rdi to the frame slot `[rbp + off]` (`spill`), proves arity 0
# on a reload of that slot, then `clob` puts another word (rsi, its second argument, which may be any closure) in
# the slot before the dispatch reloads it. The caller passes valid rdi and rsi and leaves rdx, rcx, r8 and r9 dead.
# local
def xav_pol_clo_slot_clob(p: str, ngc: int, spill: list[Any], off: int, clob: list[Any]) -> list[Any]:
    return xav_pol_clo_fixture_args(p, ngc, [[4, 7, 7], [4, 6, 7]], append(
        spill,
        append(
            [[2, 11, 5, off], [2, 11, 11, 12], [10, 11, 0], [5, "ne", "rt_type_err"]],
            append(
                clob,
                [
                    [2, 10, 5, off],
                    [1, 11, 10],
                    [31, 11, 7],
                    [10, 11, 4],
                    [5, "ne", "rt_type_err"],
                    [2, 0, 10, 4],
                    [59, 0],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        )
    ))

# `push rdi` spills the closure to [rbp-16]; `pop r11; push rsi` rewrites that slot.
# local
def xav_pol_clo_pop_push(p: str) -> list[Any]:
    return xav_pol_clo_slot_clob(p, 0, [[18, 5], [1, 5, 4], [20, 0], [18, 7]], -16, [[19, 11], [18, 6]])

# A spill slot [rbp-32] below the GC slot [rbp-16]: `add rsp, 8; push rsi` rewrites it.
# local
def xav_pol_clo_add_rsp_push(p: str) -> list[Any]:
    return xav_pol_clo_slot_clob(p, 1, [[18, 5], [1, 5, 4], [20, 1], [12, 4, 24], [3, 5, -16, 7], [3, 5, -32, 7]], -32, [[11, 4, 8], [18, 6]])

# Label-crossing closure fixture (Opus R107): `<p>f` copies its closure rdi to r8, runs `pre` (whose paths reach the
# numeric label `lbl`), then at `lbl` guards rdi (closure tag, exact arity 0) and dispatches through the copy r8. It
# passes exactly when every path into `lbl` is the scanned one, so r8 still holds the guarded closure (-O2 untyped
# higher-order calls copy the closure in the entry block, before the label of the call block).
# local
def xav_pol_clo_cross(p: str, pre: list[Any], lbl: int) -> list[Any]:
    return xav_pol_clo_fixture(p, 0, append(
        [[18, 5], [1, 5, 4], [20, 0], [1, 8, 7]],
        append(
            pre,
            [
                [0, lbl],
                [14, 10, 7, -4],
                [13, 10, 7],
                [5, "ne", "rt_type_err"],
                [2, 10, 7, 12],
                [10, 10, 0],
                [5, "ne", "rt_type_err"],
                [1, 10, 8],
                [2, 0, 8, 4],
                [59, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        )
    ))

# Tag check of r8 as a closure (tag 4), so the forward closure CFI accepts a later dispatch through it.
# local
def xav_pol_clo_tag_r8() -> list[Any]:
    return [[14, 11, 8, -4], [13, 11, 7], [5, "ne", "rt_type_err"]]

# r8 := another closure (a word loaded through rdi), tag-checked.
# local
def xav_pol_clo_other_r8() -> list[Any]:
    return cons([2, 8, 7, 7], xav_pol_clo_tag_r8())

# xav-pol-clo-cross with the jump-table metadata `jtbls` on `<p>f`.
# local
def xav_pol_clo_cross_jt(p: str, pre: list[Any], lbl: int, jtbls: list[Any]) -> list[Any]:
    d = xav_pol_clo_cross(p, pre, lbl)
    fs = nth(4, d)
    return [nth(0, d), nth(1, d), nth(2, d), nth(3, d), [nth(0, fs), nth(1, fs), append(nth(2, fs), [jtbls])]]

# Positive closure-arity regressions (Opus-2 R82): compiled dispatches whose arity guard tests a copy of the closure
# register, or a reload of the frame slot the dispatch reloads, take only their proven arguments.
# local
def xav_pol_pos_clo_cases() -> list[Any]:
    return [
        [
            "clo-pos-guard-before-copy-source",
            True,
            xav_pol_clo_fixture("xfn_clop1", 0, [
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [1, 8, 7],
                [14, 10, 7, -4],
                [13, 10, 7],
                [5, "ne", "rt_type_err"],
                [2, 10, 7, 12],
                [10, 10, 0],
                [5, "ne", "rt_type_err"],
                [2, 7, 8, 7],
                [1, 10, 8],
                [2, 0, 8, 4],
                [59, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "clo-pos-guard-on-copy-target",
            True,
            xav_pol_clo_fixture("xfn_clop2", 0, [
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [14, 10, 7, -4],
                [13, 10, 7],
                [5, "ne", "rt_type_err"],
                [1, 9, 7],
                [2, 10, 9, 12],
                [10, 10, 0],
                [5, "ne", "rt_type_err"],
                [2, 9, 7, 7],
                [1, 10, 7],
                [2, 0, 7, 4],
                [59, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "clo-pos-slot-reload-guard",
            True,
            xav_pol_clo_fixture("xfn_clop3", 1, [
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [12, 4, 8],
                [3, 5, -16, 7],
                [2, 11, 5, -16],
                [31, 11, 7],
                [10, 11, 4],
                [5, "ne", "rt_type_err"],
                [2, 11, 5, -16],
                [2, 11, 11, 12],
                [10, 11, 1],
                [5, "ne", "rt_type_err"],
                [4, 7, 8],
                [2, 10, 5, -16],
                [2, 0, 10, 4],
                [59, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "clo-pos-label-single-jcc-pred",
            True,
            xav_pol_clo_cross("xfn_clop4", [[10, 7, 7], [5, "ne", 7101], [4, 0, 7], [1, 4, 5], [19, 5], [21]], 7101)
        ],
        ["clo-pos-label-fallthrough-only", True, xav_pol_clo_cross("xfn_clop5", None, 7102)],
        [
            "clo-pos-slot-prespill-reg-guard",
            True,
            xav_pol_clo_fixture_args("xfn_clop6", 1, [[4, 7, 7], [4, 6, 7]], [
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [12, 4, 8],
                [3, 5, -16, 7],
                [14, 11, 7, -4],
                [13, 11, 7],
                [5, "ne", "rt_type_err"],
                [2, 11, 7, 12],
                [10, 11, 1],
                [5, "ne", "rt_type_err"],
                [1, 7, 6],
                [2, 10, 5, -16],
                [2, 0, 10, 4],
                [59, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ]
    ]

# Negative closure-arity regressions (Opus-2 R82): a guard that may test another object proves nothing, so the
# dispatch may read all six argument registers.
# local
def xav_pol_neg_clo_cases() -> list[Any]:
    return [
        [
            "clo-neg-guard-source-rewritten",
            None,
            xav_pol_clo_fixture("xfn_clon1", 0, [
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [14, 10, 7, -4],
                [13, 10, 7],
                [5, "ne", "rt_type_err"],
                [1, 8, 7],
                [2, 7, 8, 7],
                [2, 10, 7, 12],
                [10, 10, 0],
                [5, "ne", "rt_type_err"],
                [1, 10, 8],
                [2, 0, 8, 4],
                [59, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "call-clobbered register passed in rcx to xfn_clon1f"
        ],
        [
            "clo-neg-slot-overwritten",
            None,
            xav_pol_clo_fixture("xfn_clon2", 1, [
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [12, 4, 8],
                [3, 5, -16, 7],
                [2, 11, 5, -16],
                [2, 11, 11, 12],
                [10, 11, 1],
                [5, "ne", "rt_type_err"],
                [2, 9, 7, 7],
                [3, 5, -16, 9],
                [4, 7, 8],
                [2, 10, 5, -16],
                [2, 0, 10, 4],
                [59, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "call-clobbered register passed in rcx to xfn_clon2f"
        ],
        [
            "clo-neg-slot-escaped-store",
            None,
            xav_pol_clo_fixture("xfn_clon3", 1, [
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [12, 4, 8],
                [3, 5, -16, 7],
                [2, 11, 5, -16],
                [2, 11, 11, 12],
                [10, 11, 1],
                [5, "ne", "rt_type_err"],
                [14, 2, 5, -16],
                [2, 9, 7, 7],
                [3, 2, 0, 9],
                [4, 7, 8],
                [2, 10, 5, -16],
                [2, 0, 10, 4],
                [59, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "call-clobbered register passed in rcx to xfn_clon3f"
        ],
        [
            "clo-neg-slot-pop-push",
            None,
            xav_pol_clo_pop_push("xfn_clon4"),
            "call-clobbered register passed in rcx to xfn_clon4f"
        ],
        [
            "clo-neg-slot-pop-push-strict",
            True,
            xav_pol_clo_pop_push("xfn_clon5"),
            "call-clobbered register passed in rcx to xfn_clon5f"
        ],
        [
            "clo-neg-slot-add-rsp-push",
            None,
            xav_pol_clo_add_rsp_push("xfn_clon6"),
            "call-clobbered register passed in rcx to xfn_clon6f"
        ],
        [
            "clo-neg-slot-add-rsp-push-strict",
            True,
            xav_pol_clo_add_rsp_push("xfn_clon7"),
            "call-clobbered register passed in rcx to xfn_clon7f"
        ],
        [
            "clo-neg-slot-pop-push-imm",
            None,
            xav_pol_clo_slot_clob("xfn_clon8", 0, [[18, 5], [1, 5, 4], [20, 0], [18, 7]], -16, [[19, 11], [20, 4]]),
            "call-clobbered register passed in rcx to xfn_clon8f"
        ],
        [
            "clo-neg-slot-rbp-write",
            True,
            xav_pol_clo_slot_clob("xfn_clon9", 0, [[18, 5], [1, 5, 4], [20, 0], [18, 7]], -16, [[11, 5, 0]]),
            "call-clobbered register passed in rcx to xfn_clon9f"
        ],
        [
            "clo-neg-label-second-branch",
            None,
            xav_pol_clo_cross("xfn_clon10", append(
                [[10, 7, 7], [5, "ne", 7110]],
                append(
                    xav_pol_clo_other_r8(),
                    cons([7, 7103], cons([0, 7110], append(xav_pol_clo_tag_r8(), [[7, 7103]])))
                )
            ), 7103),
            "call-clobbered register passed in rcx to xfn_clon10f"
        ],
        [
            "clo-neg-label-branch-and-fallthrough",
            None,
            xav_pol_clo_cross("xfn_clon11", append(xav_pol_clo_tag_r8(), append([[10, 7, 7], [5, "ne", 7104]], xav_pol_clo_other_r8())), 7104),
            "call-clobbered register passed in rcx to xfn_clon11f"
        ],
        [
            "clo-neg-label-jtbl-arm",
            None,
            xav_pol_clo_cross_jt("xfn_clon13", append(
                xav_pol_clo_tag_r8(),
                append(
                    [[10, 7, 7], [5, "ne", 7106]],
                    append(xav_pol_clo_other_r8(), [[4, 0, 1], [15, 11, "xjtbl_clon13"], [44, 11, 11, 0], [60, 11]])
                )
            ), 7106, [["xjtbl_clon13", ".L#7106", ".L#7106"]]),
            "call-clobbered register passed in rcx to xfn_clon13f"
        ],
        [
            "clo-neg-label-key-alias-branch",
            None,
            xav_pol_clo_cross("xfn_clon15", append(
                xav_pol_clo_tag_r8(),
                append([[10, 7, 7], [5, "ne", 7108]], append(xav_pol_clo_other_r8(), [[7, ".L#7108"]]))
            ), 7108),
            "call-clobbered register passed in rcx to xfn_clon15f"
        ],
        [
            "clo-neg-label-lea-rip",
            None,
            xav_pol_clo_cross("xfn_clon14", append(
                xav_pol_clo_tag_r8(),
                append(
                    [[10, 7, 7], [5, "ne", 7107]],
                    append(xav_pol_clo_other_r8(), [[15, 11, 7107], [4, 0, 7], [1, 4, 5], [19, 5], [21]])
                )
            ), 7107),
            "call-clobbered register passed in rcx to xfn_clon14f"
        ],
        [
            "clo-neg-label-guard-taken-edge",
            None,
            xav_pol_clo_fixture("xfn_clon12", 0, [
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [1, 8, 7],
                [14, 10, 7, -4],
                [13, 10, 7],
                [5, "ne", "rt_type_err"],
                [2, 10, 7, 12],
                [10, 10, 0],
                [5, "ne", 7105],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 7105],
                [1, 10, 8],
                [2, 0, 8, 4],
                [59, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "call-clobbered register passed in rcx to xfn_clon12f"
        ],
        [
            "clo-neg-slot-prespill-reg-clobber",
            None,
            xav_pol_clo_fixture_args("xfn_clon16", 1, [[4, 7, 7], [4, 6, 7]], [
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [12, 4, 8],
                [14, 11, 7, -4],
                [13, 11, 7],
                [5, "ne", "rt_type_err"],
                [3, 5, -16, 7],
                [1, 7, 6],
                [2, 11, 7, 12],
                [10, 11, 1],
                [5, "ne", "rt_type_err"],
                [2, 10, 5, -16],
                [2, 0, 10, 4],
                [59, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "call-clobbered register passed in rcx to xfn_clon16f"
        ],
        [
            "clo-neg-slot-prespill-slot-overwrite",
            None,
            xav_pol_clo_fixture_args("xfn_clon17", 1, [[4, 7, 7], [4, 6, 7]], [
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [12, 4, 8],
                [3, 5, -16, 7],
                [14, 11, 6, -4],
                [13, 11, 6],
                [5, "ne", "rt_type_err"],
                [2, 11, 7, 12],
                [10, 11, 1],
                [5, "ne", "rt_type_err"],
                [3, 5, -16, 6],
                [1, 7, 6],
                [2, 10, 5, -16],
                [2, 0, 10, 4],
                [59, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "call-clobbered register passed in rcx to xfn_clon17f"
        ]
    ]

# Positive regressions for x86-64 compact callee-save frames, module-local no-alloc calls, and verifier IPRA.
# Every fixture runs under both Tier A and Tier B (`--strict-unpriv`) via `xav-run-pol-pos-loop`.
# local
def xav_pol_pos_s1_cases() -> list[Any]:
    leaf_ok = ["xfn_s1p_leaf", 0, 80, True, [[0, "xfn_s1p_leaf"], [1, 0, 7], [11, 0, 1], [21]]]
    return [
        [
            "s1-pos-compact-cs-local-ipra-sib",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1p1",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_s1p1"],
                        [1, 10, 7],
                        [28, 6, 6],
                        [5, "e", 90],
                        [18, 3],
                        [1, 3, 2],
                        [9, "xfn_s1p_leaf"],
                        [188, 10, 3, 0],
                        [19, 3],
                        [21],
                        [0, 90],
                        [4, 0, -1],
                        [21]
                    ]
                ],
                leaf_ok
            ])
        ],
        [
            "s1-pos-compact-4cs-r12-sub8",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1p2",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_s1p2"],
                        [18, 3],
                        [18, 14],
                        [18, 15],
                        [18, 12],
                        [12, 4, 8],
                        [1, 3, 7],
                        [1, 14, 6],
                        [1, 15, 2],
                        [1, 12, 1],
                        [9, "xfn_s1p_leaf"],
                        [23, 0, 12],
                        [23, 0, 3],
                        [23, 0, 14],
                        [23, 0, 15],
                        [11, 4, 8],
                        [19, 12],
                        [19, 15],
                        [19, 14],
                        [19, 3],
                        [21]
                    ]
                ],
                leaf_ok
            ])
        ],
        [
            "s1-pos-unframed-sub8-local-call",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1p3",
                    0,
                    80,
                    True,
                    [[0, "xfn_s1p3"], [12, 4, 8], [1, 9, 6], [9, "xfn_s1p_leaf"], [23, 0, 9], [11, 4, 8], [21]]
                ],
                leaf_ok
            ])
        ],
        [
            "s1-pos-framed-nhr-calls-compact-r12",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1p4",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_s1p4"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1515870755],
                        [12, 4, 24],
                        [3, 5, -16, 12],
                        [3, 5, -24, 13],
                        [4, 12, 40],
                        [4, 13, 8],
                        [9, "xfn_s1p4_sub"],
                        [23, 0, 12],
                        [23, 0, 13],
                        [2, 12, 5, -16],
                        [2, 13, 5, -24],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_s1p4_sub",
                    0,
                    80,
                    True,
                    [[0, "xfn_s1p4_sub"], [18, 12], [1, 12, 7], [1, 0, 12], [19, 12], [21]]
                ]
            ])
        ],
        [
            "s1-pos-guarded-framed-nhr-calls-guarded-framed-nhr",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1p4b",
                    0,
                    112,
                    None,
                    [
                        [0, "xfn_s1p4b"],
                        [70, 11, 504],
                        [22, 4, 11],
                        [5, "be", "rt_sb_stack_err"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1515870752],
                        [12, 4, 24],
                        [3, 5, -16, 12],
                        [4, 12, 40],
                        [9, "xfn_s1p4b_sub"],
                        [23, 0, 12],
                        [2, 12, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_s1p4b_sub",
                    0,
                    112,
                    None,
                    [
                        [0, "xfn_s1p4b_sub"],
                        [70, 11, 504],
                        [22, 4, 11],
                        [5, "be", "rt_sb_stack_err"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1515870755],
                        [12, 4, 24],
                        [3, 5, -16, 12],
                        [3, 5, -24, 13],
                        [4, 12, 1],
                        [4, 13, 2],
                        [1, 0, 12],
                        [23, 0, 13],
                        [2, 12, 5, -16],
                        [2, 13, 5, -24],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ])
        ],
        [
            "s1-pos-guarded-framed-nhr-setcc-zext",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1p4c",
                    0,
                    112,
                    None,
                    [
                        [0, "xfn_s1p4c"],
                        [70, 11, 504],
                        [22, 4, 11],
                        [5, "be", "rt_sb_stack_err"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1515870755],
                        [12, 4, 24],
                        [3, 5, -16, 12],
                        [3, 5, -24, 13],
                        [28, 7, 7],
                        [140, "e", 13],
                        [141, 13],
                        [1, 0, 13],
                        [2, 12, 5, -16],
                        [2, 13, 5, -24],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ])
        ],
        [
            "s1-pos-guarded-framed-nhr-join-both-write",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1p4d",
                    0,
                    112,
                    None,
                    [
                        [0, "xfn_s1p4d"],
                        [70, 11, 504],
                        [22, 4, 11],
                        [5, "be", "rt_sb_stack_err"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1515870755],
                        [12, 4, 24],
                        [3, 5, -16, 12],
                        [3, 5, -24, 13],
                        [28, 7, 7],
                        [5, "e", 91],
                        [140, "ne", 13],
                        [141, 13],
                        [7, 92],
                        [0, 91],
                        [4, 13, 2],
                        [7, 92],
                        [0, 92],
                        [1, 0, 13],
                        [2, 12, 5, -16],
                        [2, 13, 5, -24],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ])
        ],
        [
            "s1-pos-ipra-clean-preserves-r8-load",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1p5",
                    0,
                    80,
                    True,
                    [[0, "xfn_s1p5"], [12, 4, 8], [1, 8, 7], [9, "xfn_s1p5_clean"], [2, 0, 8, 0], [11, 4, 8], [21]]
                ],
                ["xfn_s1p5_clean", 0, 80, True, [[0, "xfn_s1p5_clean"], [4, 0, 2], [21]]]
            ])
        ],
        [
            "s1-pos-ipra-no-tc-leaf-preserves-r8",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1p6",
                    0,
                    80,
                    True,
                    [[0, "xfn_s1p6"], [12, 4, 8], [1, 8, 7], [9, "xfn_s1p6_leaf"], [2, 0, 8, 0], [11, 4, 8], [21]]
                ],
                ["xfn_s1p6_leaf", 0, 80, True, [[0, "xfn_s1p6_leaf"], [4, 0, 7], [21]]]
            ])
        ],
        [
            "s1-pos-jtbl-ubnd-without-ipra-call",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1p7",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_s1p7"],
                        [12, 4, 8],
                        [1, 8, 7],
                        [31, 8, 1],
                        [15, 11, "xjtbl_s1p7"],
                        [44, 11, 11, 8],
                        [60, 11],
                        [0, "xjta_s1p7"],
                        [11, 4, 8],
                        [4, 0, 1],
                        [21],
                        [0, "xjtd_s1p7"],
                        [11, 4, 8],
                        [4, 0, 2],
                        [21]
                    ],
                    [["xjtbl_s1p7", "xjta_s1p7", "xjtd_s1p7"]]
                ]
            ])
        ]
    ]

# Negative security regressions attacking compact callee-save frames and unframed local-call rules.
# Field 2 (`t`) runs each case in Tier B (`--strict-unpriv`) to match the S1 positive controls (`S1-P1..S1-P7`).
# local
def xav_pol_neg_s1_frame_cases() -> list[Any]:
    leaf_ok = ["xfn_s1nf_leaf", 0, 80, True, [[0, "xfn_s1nf_leaf"], [4, 0, 1], [21]]]
    return [
        [
            "s1-neg-compact-mismatched-pop-order",
            True,
            xav_pol_dump("xfn_s1n1", 0, [[0, "xfn_s1n1"], [18, 3], [18, 14], [4, 3, 1], [4, 14, 2], [19, 3], [19, 14], [21]]),
            "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
        ],
        [
            "s1-neg-compact-pop-wrong-reg",
            True,
            xav_pol_dump("xfn_s1n2", 0, [[0, "xfn_s1n2"], [18, 3], [4, 3, 1], [19, 0], [21]]),
            "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
        ],
        [
            "s1-neg-compact-overwrite-save-slot",
            True,
            xav_pol_dump("xfn_s1n3", 0, [[0, "xfn_s1n3"], [18, 3], [3, 4, 0, 7], [4, 3, 1], [19, 3], [21]]),
            "R3/R4 write overwrites saved callee-saved register slot"
        ],
        [
            "s1-neg-compact-add-rsp-skip-save",
            True,
            xav_pol_dump("xfn_s1n4", 0, [[0, "xfn_s1n4"], [18, 3], [4, 3, 1], [11, 4, 8], [21]]),
            "invalid add rsp, 8"
        ],
        [
            "s1-neg-compact-stack-underflow",
            True,
            xav_pol_dump("xfn_s1n5", 0, [[0, "xfn_s1n5"], [18, 3], [19, 3], [19, 0], [21]]),
            "pop underflow (rsp > 0)"
        ],
        [
            "s1-neg-compact-unpopped-ret",
            True,
            xav_pol_dump("xfn_s1n6", 0, [[0, "xfn_s1n6"], [18, 3], [4, 3, 1], [21]]),
            "R3 violation: ret with non-zero rsp=-8"
        ],
        [
            "s1-neg-compact-write-after-pop",
            True,
            xav_pol_dump("xfn_s1n7", 0, [[0, "xfn_s1n7"], [18, 3], [19, 3], [4, 3, 1], [21]]),
            "R3/R4 violation: write to unsaved callee-saved reg rbx"
        ],
        [
            "s1-neg-compact-merge-mismatch",
            True,
            xav_pol_dump("xfn_s1n8", 0, [
                [0, "xfn_s1n8"],
                [28, 7, 7],
                [5, "e", 80],
                [18, 3],
                [7, 81],
                [0, 80],
                [18, 0],
                [0, 81],
                [19, 0],
                [21]
            ]),
            "MIR frame state mismatch at merge"
        ],
        [
            "s1-neg-compact-push-rbp-after-cs",
            True,
            xav_pol_dump("xfn_s1n9", 0, [[0, "xfn_s1n9"], [18, 3], [18, 5], [1, 5, 4], [20, 1515870755], [1, 4, 5], [19, 5], [19, 3], [21]]),
            "non-canonical push rbp"
        ],
        [
            "s1-neg-compact-r12-alloc-before-dirty",
            True,
            xav_pol_dump("xfn_s1n10", 0, [[0, "xfn_s1n10"], [18, 12], [4, 12, 9], [4, 7, 16], [9, "rt_alloc"], [19, 12], [21]]),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        [
            "s1-neg-framed-nhr-alloc-before-dirty",
            True,
            xav_pol_dump("xfn_s1n10b", 0, [
                [0, "xfn_s1n10b"],
                [18, 5],
                [1, 5, 4],
                [20, 1515870755],
                [12, 4, 24],
                [3, 5, -16, 12],
                [3, 5, -24, 13],
                [4, 7, 16],
                [9, "rt_alloc"],
                [2, 12, 5, -16],
                [2, 13, 5, -24],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "xfn_s1n10b@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
        ],
        [
            "s1-neg-compact-r12-nursery-bump-before-save",
            True,
            xav_pol_fns_dump([["xfn_s1n11", 0, 80, True, [[0, "xfn_s1n11"], [11, 12, 16], [18, 12], [19, 12], [21]]]]),
            "unauthorized write to nursery pointer r12"
        ],
        [
            "s1-neg-unframed-unaligned-call-0",
            True,
            xav_pol_fns_dump([["xfn_s1n12", 0, 80, True, [[0, "xfn_s1n12"], [9, "xfn_s1nf_leaf"], [21]]], leaf_ok]),
            "unaligned rsp=0 at unframed call"
        ],
        [
            "s1-neg-unframed-unaligned-call-16",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1n13",
                    0,
                    80,
                    True,
                    [[0, "xfn_s1n13"], [18, 3], [18, 14], [9, "xfn_s1nf_leaf"], [19, 14], [19, 3], [21]]
                ],
                leaf_ok
            ]),
            "unaligned rsp=-16 at unframed call"
        ],
        [
            "s1-neg-unframed-external-call-strict",
            True,
            xav_pol_dump("xfn_s1n14", 0, [[0, "xfn_s1n14"], [12, 4, 8], [9, "xfn_s1n14_ext"], [11, 4, 8], [21]]),
            "forbidden cross-unit call/jump under --strict-unpriv: xfn_s1n14_ext"
        ],
        [
            "s1-neg-unframed-alloc-local-call",
            True,
            xav_pol_fns_dump([
                ["xfn_s1n15", 0, 80, True, [[0, "xfn_s1n15"], [12, 4, 8], [9, "xfn_s1n15_alloc"], [11, 4, 8], [21]]],
                [
                    "xfn_s1n15_alloc",
                    1,
                    80,
                    True,
                    [
                        [0, "xfn_s1n15_alloc"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1],
                        [20, 7],
                        [4, 7, 24],
                        [9, "rt_alloc"],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ]),
            "R4 violation: GC-capable call xfn_s1n15_alloc without counted frame header"
        ]
    ]

# Negative security regressions attacking IPRA clobber summaries, SIB provenance, and call-clobber soundness.
# local
def xav_pol_neg_s1_ipra_cases() -> list[Any]:
    return [
        [
            "s1-neg-ipra-clobbered-ptr-deref",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1n16",
                    0,
                    80,
                    True,
                    [[0, "xfn_s1n16"], [12, 4, 8], [1, 8, 7], [9, "xfn_s1n16_leaf"], [2, 0, 8, 0], [11, 4, 8], [21]]
                ],
                ["xfn_s1n16_leaf", 0, 80, True, [[0, "xfn_s1n16_leaf"], [4, 8, 0], [4, 0, 1], [21]]]
            ]),
            "memory access through call-clobbered register r8"
        ],
        [
            "s1-neg-ipra-transitive-clobber-sib",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1n17",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_s1n17"],
                        [12, 4, 8],
                        [1, 10, 7],
                        [1, 8, 6],
                        [9, "xfn_s1n17_a"],
                        [188, 10, 8, 0],
                        [11, 4, 8],
                        [21]
                    ]
                ],
                ["xfn_s1n17_a", 0, 80, True, [[0, "xfn_s1n17_a"], [7, "xfn_s1n17_b"]]],
                ["xfn_s1n17_b", 0, 80, True, [[0, "xfn_s1n17_b"], [4, 8, 99], [4, 0, 1], [21]]]
            ]),
            "SIB store through call-clobbered register"
        ],
        [
            "s1-neg-ipra-implicit-rdx-clobber-sib",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1n18",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_s1n18"],
                        [12, 4, 8],
                        [1, 10, 7],
                        [1, 2, 6],
                        [9, "xfn_s1n18_mul"],
                        [187, 0, 10, 2],
                        [11, 4, 8],
                        [21]
                    ]
                ],
                ["xfn_s1n18_mul", 0, 80, True, [[0, "xfn_s1n18_mul"], [1, 0, 7], [63, 7], [21]]]
            ]),
            "SIB load through call-clobbered register"
        ],
        [
            "s1-neg-ipra-frame-ptr-sib-launder",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1n19",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_s1n19"],
                        [18, 3],
                        [1, 3, 7],
                        [1, 10, 4],
                        [9, "xfn_s1n19_leaf"],
                        [188, 3, 10, 0],
                        [19, 3],
                        [21]
                    ]
                ],
                ["xfn_s1n19_leaf", 0, 80, True, [[0, "xfn_s1n19_leaf"], [4, 0, 1], [21]]]
            ]),
            "forbidden SIB store with frame-derived index"
        ],
        [
            "s1-neg-ipra-dead-not-revived-by-leaf",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1n20",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_s1n20"],
                        [12, 4, 8],
                        [1, 8, 7],
                        [9, "xfn_s1n20_clob"],
                        [9, "xfn_s1n20_clean"],
                        [2, 0, 8, 0],
                        [11, 4, 8],
                        [21]
                    ]
                ],
                ["xfn_s1n20_clob", 0, 80, True, [[0, "xfn_s1n20_clob"], [4, 8, 1], [4, 0, 1], [21]]],
                ["xfn_s1n20_clean", 0, 80, True, [[0, "xfn_s1n20_clean"], [4, 0, 2], [21]]]
            ]),
            "memory access through call-clobbered register r8"
        ],
        [
            "s1-neg-ipra-noop-leaf-rax-frame-launder",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1n21",
                    0,
                    80,
                    True,
                    [[0, "xfn_s1n21"], [12, 4, 8], [1, 0, 4], [9, "xfn_s1n21_noop"], [11, 4, 8], [21]]
                ],
                ["xfn_s1n21_noop", 0, 80, True, [[0, "xfn_s1n21_noop"], [21]]]
            ]),
            "frame pointer passed in rax to xfn_s1n21_noop"
        ],
        [
            "s1-neg-ipra-tc-callee-no-narrow",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1n22",
                    0,
                    80,
                    True,
                    [[0, "xfn_s1n22"], [12, 4, 8], [1, 8, 7], [9, "xfn_s1n22_tc"], [2, 0, 8, 0], [11, 4, 8], [21]]
                ],
                ["xfn_s1n22_tc", 0, 80, True, [[0, "xfn_s1n22_tc"], [70, 11, 0], [4, 0, 7], [21]]]
            ]),
            "memory access through call-clobbered register r8"
        ],
        [
            "s1-neg-ipra-vzeroupper-no-narrow",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1n39",
                    0,
                    80,
                    True,
                    [[0, "xfn_s1n39"], [12, 4, 8], [1, 8, 7], [9, "xfn_s1n39_vz"], [2, 0, 8, 0], [11, 4, 8], [21]]
                ],
                ["xfn_s1n39_vz", 0, 80, True, [[0, "xfn_s1n39_vz"], [105], [4, 0, 7], [21]]]
            ]),
            "memory access through call-clobbered register r8"
        ],
        [
            "s1-neg-ipra-cross-block-jtbl",
            True,
            xav_pol_jtbl_dump("xfn_s1n40", 0, [
                [0, "xfn_s1n40"],
                [31, 7, 1],
                [15, 11, "xjtbl_s1n40"],
                [44, 11, 11, 7],
                [0, 90],
                [60, 11],
                [0, "xjta_s1n40"],
                [4, 0, 1],
                [21],
                [0, "xjtd_s1n40"],
                [4, 0, 2],
                [21]
            ], [["xjtbl_s1n40", "xjta_s1n40", "xjtd_s1n40"]]),
            "forbidden indirect jmp-r to local code label"
        ],
        [
            "s1-neg-ipra-ubnds-cleared-across-call",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1n41",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_s1n41"],
                        [12, 4, 8],
                        [1, 8, 7],
                        [31, 8, 1],
                        [9, "xfn_s1n41_leaf"],
                        [15, 11, "xjtbl_s1n41"],
                        [44, 11, 11, 8],
                        [60, 11],
                        [0, "xjta_s1n41"],
                        [11, 4, 8],
                        [4, 0, 1],
                        [21],
                        [0, "xjtd_s1n41"],
                        [11, 4, 8],
                        [4, 0, 2],
                        [21]
                    ],
                    [["xjtbl_s1n41", "xjta_s1n41", "xjtd_s1n41"]]
                ],
                ["xfn_s1n41_leaf", 0, 80, True, [[0, "xfn_s1n41_leaf"], [4, 0, 7], [21]]]
            ]),
            "not proven in [0, 2)"
        ]
    ]

# R2 adversarial hardening negatives covering H-new-1 (compact tk=2 traps), C1 (push/pop/push and dead-block pop),
# R2-H1 (compact calling rt-nhr-safe helpers directly/transitively), and R2-M1 (arbitrary framed spill & compact read).
# local
def xav_pol_neg_s1_r2_cases() -> list[Any]:
    return [
        [
            "s1-neg-r2-compact-direct-tk2-trap",
            True,
            xav_pol_dump("xfn_s1n42", 0, [[0, "xfn_s1n42"], [18, 12], [4, 12, 9], [9, "rt_type_err"], [19, 12], [21]]),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        [
            "s1-neg-r2-compact-calls-tk2-sibling",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1n42b",
                    0,
                    80,
                    True,
                    [[0, "xfn_s1n42b"], [18, 12], [4, 12, 9], [9, "xfn_s1n42b_te"], [19, 12], [21]]
                ],
                ["xfn_s1n42b_te", 0, 80, True, [[0, "xfn_s1n42b_te"], [7, "rt_type_err"]]]
            ]),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        [
            "s1-neg-r3-b1-framed-calls-compact-tk2-pruned",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1n42c_top",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_s1n42c_top"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1515870755],
                        [12, 4, 24],
                        [3, 5, -16, 12],
                        [3, 5, -24, 13],
                        [4, 12, 1],
                        [9, "xfn_s1n42c_mid"],
                        [2, 12, 5, -16],
                        [2, 13, 5, -24],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_s1n42c_mid",
                    0,
                    80,
                    True,
                    [[0, "xfn_s1n42c_mid"], [18, 12], [4, 12, 2], [9, "xfn_s1n42c_bot"], [19, 12], [21]]
                ],
                [
                    "xfn_s1n42c_bot",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_s1n42c_bot"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1515870752],
                        [12, 4, 24],
                        [3, 5, -16, 12],
                        [7, "rt_type_err"]
                    ]
                ]
            ]),
            "xfn_s1n42c_top@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
        ],
        [
            "s1-neg-r2-compact-push-pop-push-r12",
            True,
            xav_pol_dump("xfn_s1n43", 0, [[0, "xfn_s1n43"], [18, 12], [19, 12], [18, 12], [4, 12, 1], [19, 0], [21]]),
            "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
        ],
        [
            "s1-neg-r2-compact-dead-block-pop-r12",
            True,
            xav_pol_dump("xfn_s1n44", 0, [[0, "xfn_s1n44"], [18, 12], [4, 12, 1], [19, 0], [21], [0, 90], [19, 12], [21]]),
            "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
        ],
        [
            "s1-neg-r2-compact-calls-rt-nhr-safe-sibling",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_s1n45",
                    0,
                    80,
                    True,
                    [[0, "xfn_s1n45"], [18, 12], [4, 12, 9], [9, "xfn_s1n45_car"], [19, 12], [21]]
                ],
                [
                    "xfn_s1n45_car",
                    0,
                    80,
                    True,
                    [[0, "xfn_s1n45_car"], [12, 4, 8], [9, "rt_b_car"], [11, 4, 8], [21]]
                ]
            ]),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        [
            "s1-neg-r2-compact-direct-rt-nhr-safe",
            True,
            xav_pol_dump("xfn_s1n45b", 0, [[0, "xfn_s1n45b"], [18, 12], [4, 12, 9], [9, "rt_b_car"], [19, 12], [21]]),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        [
            "s1-neg-r2-framed-arbitrary-r12-spill",
            True,
            xav_pol_dump("xfn_s1n46", 0, [
                [0, "xfn_s1n46"],
                [18, 5],
                [1, 5, 4],
                [20, 1515870752],
                [12, 4, 40],
                [3, 5, -32, 12],
                [2, 0, 5, -32],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "R4 violation: read of unsaved/uninitialized heap reg r12 in no-heap-regs function"
        ],
        [
            "s1-neg-r2-compact-read-saved-r12-slot",
            True,
            xav_pol_dump("xfn_s1n47", 0, [[0, "xfn_s1n47"], [18, 12], [2, 0, 4, 0], [19, 12], [21]]),
            "R4 violation: unframed read of saved heap-register slot"
        ],
        [
            "s1-neg-r3-compact-read-saved-r13-slot-off8",
            True,
            xav_pol_dump("xfn_s1n47b", 0, [[0, "xfn_s1n47b"], [18, 13], [18, 3], [2, 0, 4, 8], [19, 3], [19, 13], [21]]),
            "R4 violation: unframed read of saved heap-register slot"
        ],
        [
            "s1-neg-r2-unframed-push-r12-pop-rax-leak",
            True,
            xav_pol_dump("xfn_s1n48", 0, [[0, "xfn_s1n48"], [18, 12], [19, 0], [21]]),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ]
    ]

# Positive ISR callee-save exemption regressions: saving/reloading caller-saved GPRs (never rax, zero gs: ops) in
# entry block / epilogue tail does not mark those registers live-on-entry for callers.
# local
def xav_pol_pos_isr_cases() -> list[Any]:
    return [
        [
            "isr-pos-save-reload-caller-saved",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_isrp1a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_isrp1a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [4, 7, 7],
                        [4, 6, 7],
                        [9, "rt_b_cons"],
                        [4, 7, 8],
                        [9, "xfn_isrp1b"],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_isrp1b",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_isrp1b"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 24],
                        [3, 5, -16, 1],
                        [3, 5, -24, 2],
                        [3, 5, -32, 10],
                        [1, 0, 7],
                        [2, 1, 5, -16],
                        [2, 2, 5, -24],
                        [2, 10, 5, -32],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ])
        ]
    ]

# Build one x86-64 negative case where caller passes `rsp` in exempt GPR `(reg . rname)` and callee tries to launder
# the saved slot via `pop rcx` before epilogue reload.
# local
def xav_pol_neg_isr_pop_fp_cases(regs: list[Any]) -> list[Any]:
    if (regs is None):
        return None
    else:
        r = head(head(regs))
        rn = tail(head(regs))
        fa = ("xfn_isrfpa_" + rn)
        fb = ("xfn_isrfpb_" + rn)
        pop_r = (2 if al_num_eq(r, 1) else 1)
        return cons(
            [
                ("isr-neg-pop-fp-" + rn),
                True,
                xav_pol_fns_dump([
                    [
                        fa,
                        0,
                        80,
                        True,
                        [
                            [0, fa],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [1, r, 4],
                            [9, fb],
                            [4, 0, 7],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    [
                        fb,
                        0,
                        80,
                        True,
                        [
                            [0, fb],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 16],
                            [3, 5, -16, r],
                            [19, pop_r],
                            [4, 6, 4919],
                            [3, pop_r, 16, 6],
                            [4, 0, 7],
                            [2, r, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]),
                (
                    ("function " + fb + " reads r10 as its closure environment")
                    if al_num_eq(r, 10)
                    else ("frame pointer passed in " + rn + " to " + fb)
                )
            ],
            xav_pol_neg_isr_pop_fp_cases(tail(regs))
        )

# Negative ISR callee-save exemption regressions: rax, multi-value (gs:[216]), and pop laundering of r10 and frame
# pointers across all 8 exempt GPRs must never bypass liveness checks.
# local
def xav_pol_neg_isr_cases() -> list[Any]:
    return append(
        [
            [
                "isr-neg-save-reload-rax",
                True,
                xav_pol_fns_dump([
                    [
                        "xfn_isrn1a",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_isrn1a"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [1, 0, 4],
                            [9, "xfn_isrn1b"],
                            [1, 7, 0],
                            [1, 6, 0],
                            [9, "rt_b_cons"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    [
                        "xfn_isrn1b",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_isrn1b"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [3, 5, -16, 0],
                            [2, 0, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]),
                "frame pointer passed in rax to xfn_isrn1b"
            ],
            [
                "isr-neg-save-reload-mv-rdx",
                True,
                xav_pol_fns_dump([
                    [
                        "xfn_isrn2a",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_isrn2a"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [1, 2, 4],
                            [9, "xfn_isrn2b"],
                            [1, 7, 0],
                            [1, 6, 2],
                            [9, "rt_b_cons"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    [
                        "xfn_isrn2b",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_isrn2b"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [3, 5, -16, 2],
                            [4, 2, 8],
                            [4, 0, 8],
                            [4, 11, 2],
                            [71, 216, 11],
                            [14, 11, 5, 16],
                            [71, 224, 11],
                            [2, 2, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]),
                "frame pointer passed in rdx to xfn_isrn2b"
            ],
            [
                "isr-neg-pop-r10-clo",
                True,
                xav_pol_fns_dump([
                    [
                        "xfn_isrn3a",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_isrn3a"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [4, 10, 4096],
                            [9, "xfn_isrn3b"],
                            [4, 0, 7],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    [
                        "xfn_isrn3b",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_isrn3b"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 16],
                            [3, 5, -16, 10],
                            [19, 1],
                            [2, 2, 1, 36],
                            [4, 0, 7],
                            [2, 10, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]),
                "reads r10"
            ]
        ],
        xav_pol_neg_isr_pop_fp_cases([
            cons(1, "rcx"),
            cons(2, "rdx"),
            cons(6, "rsi"),
            cons(7, "rdi"),
            cons(8, "r8"),
            cons(9, "r9"),
            cons(10, "r10"),
            cons(11, "r11")
        ])
    )

# Positive regressions for the three sound IR-verifier refinements: (a) `and r, imm; je` zero-equality refinement,
# (b) aligned 8-byte `movsd` store overwriting a `'clob` spill slot, and (c) signed `cmp r, imm; jcc` proving `r != 7`
# clearing nil-only `nfx` (when `cd.ptr60` is clear).
# local
def xav_pol_pos_fp3_cases() -> list[Any]:
    return [
        [
            "fp3-pos-and-ri-je-zero",
            True,
            xav_pol_dump("xfn_fp3p1", 2, [
                [0, "xfn_fp3p1"],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [1, 6, 7],
                [31, 6, 7],
                [5, "e", 9],
                [4, 0, 7],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 9],
                [3, 5, -24, 6],
                [9, "rt_b_cons"],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "fp3-pos-movsd-overwrite-clob",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_fp3p2a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_fp3p2a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 32],
                        [9, "xfn_fp3p2b"],
                        [3, 5, -16, 6],
                        [96, 5, -16, 0],
                        [95, 1, 5, -16],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_fp3p2b", 0, 80, True, [[0, "xfn_fp3p2b"], [70, 6, 0], [4, 0, 7], [21]]]
            ])
        ],
        [
            "fp3-pos-nonnil-cmp-lea-extra-arg",
            True,
            xav_pol_dump("xfn_fp3p3", 0, [
                [0, "xfn_fp3p3"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 16],
                [4, 1, 16],
                [10, 7, 0],
                [5, "e", 8],
                [4, 1, 7],
                [0, 8],
                [10, 1, 8],
                [5, "l", 9],
                [14, 0, 1, -8],
                [71, 512, 0],
                [150, 200, 1],
                [0, 9],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "fp3-pos-nonnil-je7-fall",
            True,
            xav_pol_dump("xfn_fp3p4", 0, [
                [0, "xfn_fp3p4"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 16],
                [4, 1, 16],
                [10, 7, 0],
                [5, "e", 8],
                [4, 1, 7],
                [0, 8],
                [10, 1, 7],
                [5, "e", 10],
                [14, 0, 1, -8],
                [71, 512, 0],
                [150, 200, 1],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 10],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "fp3-pos-nonnil-jg6-fall",
            True,
            xav_pol_dump("xfn_fp3p5", 0, [
                [0, "xfn_fp3p5"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 16],
                [4, 1, 16],
                [10, 7, 0],
                [5, "e", 8],
                [4, 1, 7],
                [0, 8],
                [10, 1, 6],
                [5, "g", 10],
                [14, 0, 1, -8],
                [71, 512, 0],
                [150, 200, 1],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 10],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "fp3-pos-nonnil-je7-trap-target",
            True,
            xav_pol_dump("xfn_fp3p6", 0, [
                [0, "xfn_fp3p6"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 16],
                [4, 1, 16],
                [10, 7, 0],
                [5, "e", 8],
                [4, 1, 7],
                [0, 8],
                [10, 1, 7],
                [5, "e", "rt_fx_ovf"],
                [14, 0, 1, -8],
                [71, 512, 0],
                [150, 200, 1],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "fp3-pos-and-ri-jne-fall",
            True,
            xav_pol_dump("xfn_fp3p7", 2, [
                [0, "xfn_fp3p7"],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [1, 6, 7],
                [31, 6, 7],
                [5, "ne", 9],
                [3, 5, -24, 6],
                [9, "rt_b_cons"],
                [4, 0, 7],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 9],
                [4, 0, 7],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "fp3-pos-and-ri-copy-fx7",
            True,
            xav_pol_dump("xfn_fp3p8", 2, [
                [0, "xfn_fp3p8"],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [1, 1, 7],
                [1, 2, 1],
                [31, 2, 7],
                [5, "e", 9],
                [4, 0, 7],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 9],
                [23, 1, 1],
                [3, 5, -24, 1],
                [9, "rt_b_cons"],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "fp3-pos-and-ri-setcc-movzx-jne",
            True,
            xav_pol_dump("xfn_fp3p9", 2, [
                [0, "xfn_fp3p9"],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [1, 1, 7],
                [1, 2, 1],
                [31, 2, 7],
                [140, "e", 6],
                [141, 6],
                [5, "ne", 9],
                [23, 1, 1],
                [3, 5, -24, 1],
                [4, 6, 7],
                [9, "rt_b_cons"],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 9],
                [3, 5, -24, 6],
                [9, "rt_b_cons"],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "fp3-pos-fx-guard-slot-intervening-load",
            True,
            xav_pol_dump("xfn_fp3p10", 2, [
                [0, "xfn_fp3p10"],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [3, 5, -48, 6],
                [3, 5, -56, 7],
                [2, 1, 5, -56],
                [2, 2, 5, -48],
                [13, 1, 7],
                [5, "ne", 9],
                [9, "rt_b_cons"],
                [2, 0, 5, -56],
                [12, 0, 8],
                [3, 5, -24, 0],
                [4, 7, 7],
                [4, 6, 7],
                [9, "rt_b_cons"],
                [0, 9],
                [4, 0, 7],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ]
    ]

# Companion negative cases for `and r, 7; setcc; movzx; jcc` copy-clobber and `xav-fx-guard-slot` intervening
# store / register-clobber boundaries.
# local
def xav_pol_neg_fp3b_cases() -> list[Any]:
    return [
        [
            "fp3-neg-and-ri-setcc-clobbers-copy",
            True,
            xav_pol_dump("xfn_fp3n3b", 2, [
                [0, "xfn_fp3n3b"],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [1, 1, 7],
                [1, 2, 1],
                [31, 2, 7],
                [140, "e", 1],
                [141, 1],
                [5, "ne", 9],
                [3, 5, -24, 1],
                [9, "rt_b_cons"],
                [0, 9],
                [4, 0, 7],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "R1 violation"
        ],
        [
            "fp3-neg-fx-guard-slot-intervening-store",
            True,
            xav_pol_dump("xfn_fp3n3c", 2, [
                [0, "xfn_fp3n3c"],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [4, 6, 7],
                [3, 5, -56, 7],
                [2, 1, 5, -56],
                [3, 5, -56, 6],
                [13, 1, 7],
                [5, "ne", 9],
                [2, 0, 5, -56],
                [12, 0, 8],
                [3, 5, -24, 0],
                [9, "rt_b_cons"],
                [0, 9],
                [4, 0, 7],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "R1 violation"
        ],
        [
            "fp3-neg-fx-guard-slot-intervening-clobber-tr",
            True,
            xav_pol_dump("xfn_fp3n3d", 2, [
                [0, "xfn_fp3n3d"],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [4, 6, 7],
                [3, 5, -56, 6],
                [3, 5, -64, 7],
                [2, 1, 5, -56],
                [2, 1, 5, -64],
                [13, 1, 7],
                [5, "ne", 9],
                [2, 0, 5, -56],
                [12, 0, 8],
                [3, 5, -24, 0],
                [9, "rt_b_cons"],
                [0, 9],
                [4, 0, 7],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "R1 violation"
        ]
    ]

# Crafted adversarial negatives ensuring none of the three IR-verifier refinements (a/b/c) can be bypassed.
# local
def xav_pol_neg_fp3_cases() -> list[Any]:
    return [
        [
            "fp3-neg-and-ri-wrong-polarity",
            True,
            xav_pol_dump("xfn_fp3n1", 2, [
                [0, "xfn_fp3n1"],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [1, 6, 7],
                [31, 6, 7],
                [5, "e", 9],
                [3, 5, -24, 6],
                [9, "rt_b_cons"],
                [0, 9],
                [4, 0, 7],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "R1 violation"
        ],
        [
            "fp3-neg-and-ri-copy-not-refined",
            True,
            xav_pol_dump("xfn_fp3n2", 2, [
                [0, "xfn_fp3n2"],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [4, 2, 8],
                [31, 2, 1],
                [1, 6, 2],
                [31, 6, 8],
                [5, "e", 9],
                [4, 0, 7],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 9],
                [3, 5, -24, 2],
                [9, "rt_b_cons"],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "R1 violation"
        ],
        [
            "fp3-neg-and-ri-retaddr-adr",
            True,
            xav_pol_dump("xfn_fp3n3", 2, [
                [0, "xfn_fp3n3"],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [2, 0, 5, 8],
                [31, 0, -8],
                [5, "e", 9],
                [4, 0, 7],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 9],
                [3, 5, -24, 0],
                [9, "rt_b_cons"],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "R1 violation"
        ],
        [
            "fp3-neg-clob-movsd-load",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_fp3n4a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_fp3n4a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 32],
                        [9, "xfn_fp3n4b"],
                        [3, 5, -16, 6],
                        [95, 0, 5, -16],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_fp3n4b", 0, 80, True, [[0, "xfn_fp3n4b"], [70, 6, 0], [4, 0, 7], [21]]]
            ]),
            "partial, vector or atomic access to a call-clobbered spill slot"
        ],
        [
            "fp3-neg-clob-movsd-unaligned",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_fp3n5a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_fp3n5a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 32],
                        [9, "xfn_fp3n5b"],
                        [3, 5, -24, 6],
                        [96, 5, -20, 0],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_fp3n5b", 0, 80, True, [[0, "xfn_fp3n5b"], [70, 6, 0], [4, 0, 7], [21]]]
            ]),
            "partial, vector or atomic access to a call-clobbered spill slot"
        ],
        [
            "fp3-neg-clob-movsd-reload-gpr-root",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_fp3n6a",
                    2,
                    80,
                    True,
                    [
                        [0, "xfn_fp3n6a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 2],
                        [18, 3],
                        [20, 7],
                        [12, 4, 64],
                        [9, "xfn_fp3n6b"],
                        [3, 5, -40, 6],
                        [96, 5, -40, 0],
                        [2, 0, 5, -40],
                        [3, 5, -24, 0],
                        [9, "rt_b_cons"],
                        [2, 3, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_fp3n6b", 0, 80, True, [[0, "xfn_fp3n6b"], [70, 6, 0], [4, 0, 7], [21]]]
            ]),
            "R1 violation"
        ],
        [
            "fp3-neg-clob-movsd-k57-adr",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_fp3n7a",
                    2,
                    80,
                    True,
                    [
                        [0, "xfn_fp3n7a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 2],
                        [18, 3],
                        [20, 7],
                        [12, 4, 64],
                        [9, "xfn_fp3n7b"],
                        [3, 5, -40, 6],
                        [2, 1, 5, 8],
                        [79, 0, 1],
                        [96, 5, -40, 0],
                        [2, 0, 5, -40],
                        [35, 0, 3],
                        [34, 0, 3],
                        [3, 5, -24, 0],
                        [9, "rt_b_cons"],
                        [2, 3, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                ["xfn_fp3n7b", 0, 80, True, [[0, "xfn_fp3n7b"], [70, 6, 0], [4, 0, 7], [21]]]
            ]),
            "R1 violation"
        ],
        [
            "fp3-neg-nonnil-heap-ptr-cmp8",
            True,
            xav_pol_dump("xfn_fp3n8", 0, [
                [0, "xfn_fp3n8"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 16],
                [9, "rt_b_cons"],
                [10, 0, 8],
                [5, "l", 9],
                [14, 1, 0, -8],
                [71, 512, 1],
                [150, 200, 1],
                [0, 9],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        [
            "fp3-neg-nonnil-sym-ptr-cmp8",
            True,
            xav_pol_dump("xfn_fp3n9", 0, [
                [0, "xfn_fp3n9"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 16],
                [16, 0, "xsym_1"],
                [10, 0, 8],
                [5, "l", 9],
                [14, 1, 0, -8],
                [71, 512, 1],
                [150, 200, 1],
                [0, 9],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        [
            "fp3-neg-nonnil-wrong-bound-cmp7",
            True,
            xav_pol_dump("xfn_fp3n10", 0, [
                [0, "xfn_fp3n10"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 16],
                [4, 0, 7],
                [10, 0, 7],
                [5, "l", 9],
                [14, 1, 0, -8],
                [71, 512, 1],
                [150, 200, 1],
                [0, 9],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        [
            "fp3-neg-nonnil-wrong-polarity-jge",
            True,
            xav_pol_dump("xfn_fp3n11", 0, [
                [0, "xfn_fp3n11"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 16],
                [4, 0, 7],
                [10, 0, 8],
                [5, "ge", 9],
                [14, 1, 0, -8],
                [71, 512, 1],
                [150, 200, 1],
                [0, 9],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        [
            "fp3-neg-nonnil-je7-target",
            True,
            xav_pol_dump("xfn_fp3n12", 0, [
                [0, "xfn_fp3n12"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 16],
                [4, 1, 16],
                [10, 7, 0],
                [5, "e", 8],
                [4, 1, 7],
                [0, 8],
                [10, 1, 7],
                [5, "e", 10],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 10],
                [14, 0, 1, -8],
                [71, 512, 0],
                [150, 200, 1],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        [
            "fp3-neg-nonnil-jle7-target",
            True,
            xav_pol_dump("xfn_fp3n13", 0, [
                [0, "xfn_fp3n13"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 16],
                [4, 1, 16],
                [10, 7, 0],
                [5, "e", 8],
                [4, 1, 7],
                [0, 8],
                [10, 1, 7],
                [5, "le", 10],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 10],
                [14, 0, 1, -8],
                [71, 512, 0],
                [150, 200, 1],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        [
            "fp3-neg-nonnil-jg7-fall",
            True,
            xav_pol_dump("xfn_fp3n14", 0, [
                [0, "xfn_fp3n14"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 16],
                [4, 1, 16],
                [10, 7, 0],
                [5, "e", 8],
                [4, 1, 7],
                [0, 8],
                [10, 1, 7],
                [5, "g", 10],
                [14, 0, 1, -8],
                [71, 512, 0],
                [150, 200, 1],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 10],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        [
            "fp3-neg-nonnil-jge7-target",
            True,
            xav_pol_dump("xfn_fp3n15", 0, [
                [0, "xfn_fp3n15"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 16],
                [4, 1, 16],
                [10, 7, 0],
                [5, "e", 8],
                [4, 1, 7],
                [0, 8],
                [10, 1, 7],
                [5, "ge", 10],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 10],
                [14, 0, 1, -8],
                [71, 512, 0],
                [150, 200, 1],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        [
            "fp3-neg-and-ri-jne-target",
            True,
            xav_pol_dump("xfn_fp3n16", 2, [
                [0, "xfn_fp3n16"],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [1, 6, 7],
                [31, 6, 7],
                [5, "ne", 9],
                [4, 0, 7],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 9],
                [3, 5, -24, 6],
                [9, "rt_b_cons"],
                [4, 0, 7],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "R1 violation"
        ]
    ]

# A caller passing `rdi` = fixnum 1 (and `pre`, extra setup before it) and directly calling `callee`, whose leaf body
# `pair` computes a clz-style value into `d` from rdi (r11 = 127) and returns it tagged.
# local
def xav_pol_bsx_dump(caller: str, callee: str, pre: list[Any], pair: list[Any], d: int) -> list[Any]:
    return xav_pol_fns_dump([
        [
            caller,
            0,
            80,
            True,
            append(
                [[0, caller], [18, 5], [1, 5, 4], [20, 0], [12, 4, 16]],
                append(pre, [[4, 7, 8], [9, callee], [1, 4, 5], [19, 5], [21]])
            )
        ],
        [
            callee,
            0,
            80,
            True,
            append([[0, callee], [4, 11, 127]], append(pair, [[33, d, 63], [1, 0, d], [35, 0, 3], [21]]))
        ]
    ])

# Positives: `bsf`/`bsr d, s` + `cmove d, t` (the x86-64 clz/ctz lowering) fully defines `d`, so a destination r10 does
# not make its function a closure-environment reader and a destination argument register is not passed by its callers.
# local
def xav_pol_pos_bsx_cases() -> list[Any]:
    return [
        [
            "bsx-pos-bsr-cmove-r10-direct-call",
            True,
            xav_pol_bsx_dump("xfn_bsxp1a", "xfn_bsxp1b", None, [[139, 10, 7], [76, "e", 10, 11]], 10)
        ],
        [
            "bsx-pos-bsf-cmove-r10-direct-call",
            True,
            xav_pol_bsx_dump("xfn_bsxp2a", "xfn_bsxp2b", None, [[78, 10, 7], [76, "e", 10, 11]], 10)
        ],
        [
            "bsx-pos-bsr-cmove-rsi-frame-ptr-not-passed",
            True,
            xav_pol_bsx_dump("xfn_bsxp3a", "xfn_bsxp3b", [[1, 6, 5]], [[139, 6, 7], [76, "e", 6, 11]], 6)
        ]
    ]

# Negatives: every variant of the pair that lets the old destination survive (or reads it) still reads it on entry.
# local
def xav_pol_neg_bsx_cases() -> list[Any]:
    return [
        [
            "bsx-neg-cmovne-keeps-r10",
            True,
            xav_pol_bsx_dump("xfn_bsxn1a", "xfn_bsxn1b", None, [[139, 10, 7], [76, "ne", 10, 11]], 10),
            "xfn_bsxn1a@6: function xfn_bsxn1b reads r10 as its closure environment"
        ],
        [
            "bsx-neg-src-is-dst",
            True,
            xav_pol_bsx_dump("xfn_bsxn2a", "xfn_bsxn2b", None, [[139, 10, 10], [76, "e", 10, 11]], 10),
            "xfn_bsxn2a@6: function xfn_bsxn2b reads r10 as its closure environment"
        ],
        [
            "bsx-neg-cmove-src-is-dst",
            True,
            xav_pol_bsx_dump("xfn_bsxn3a", "xfn_bsxn3b", None, [[78, 10, 7], [76, "e", 10, 10]], 10),
            "xfn_bsxn3a@6: function xfn_bsxn3b reads r10 as its closure environment"
        ],
        [
            "bsx-neg-flags-rewritten-between",
            True,
            xav_pol_bsx_dump("xfn_bsxn4a", "xfn_bsxn4b", None, [[139, 10, 7], [10, 6, 0], [76, "e", 10, 11]], 10),
            "xfn_bsxn4a@6: function xfn_bsxn4b reads r10 as its closure environment"
        ],
        [
            "bsx-neg-cmove-first",
            True,
            xav_pol_bsx_dump("xfn_bsxn5a", "xfn_bsxn5b", None, [[76, "e", 10, 11], [139, 10, 7]], 10),
            "xfn_bsxn5a@6: function xfn_bsxn5b reads r10 as its closure environment"
        ],
        [
            "bsx-neg-cmove-other-dst",
            True,
            xav_pol_bsx_dump("xfn_bsxn6a", "xfn_bsxn6b", None, [[78, 10, 7], [76, "e", 6, 11]], 10),
            "xfn_bsxn6a@6: function xfn_bsxn6b reads r10 as its closure environment"
        ],
        [
            "bsx-neg-cmovne-frame-ptr-passed",
            True,
            xav_pol_bsx_dump("xfn_bsxn7a", "xfn_bsxn7b", [[1, 6, 5]], [[139, 6, 7], [76, "ne", 6, 11]], 6),
            "xfn_bsxn7a@7: frame pointer passed in rsi to xfn_bsxn7b"
        ],
        [
            "bsx-neg-src-reads-frame-ptr",
            True,
            xav_pol_bsx_dump("xfn_bsxn8a", "xfn_bsxn8b", [[1, 6, 5]], [[139, 0, 6], [76, "e", 0, 11]], 0),
            "xfn_bsxn8a@7: frame pointer passed in rsi to xfn_bsxn8b"
        ],
        [
            "bsx-neg-cmove-src-reads-frame-ptr",
            True,
            xav_pol_bsx_dump("xfn_bsxn9a", "xfn_bsxn9b", [[1, 6, 5]], [[78, 0, 7], [76, "e", 0, 6]], 0),
            "xfn_bsxn9a@7: frame pointer passed in rsi to xfn_bsxn9b"
        ]
    ]

# Caller passing a dead rcx, clobbered by its call to the TC-reading (so not IPRA-clean) `xfn_tsv_clob`, to callee
# `cb`, whose body `insts` runs inside a `push rbp; mov rbp, rsp; push 0; sub rsp, 24` frame after it parks rcx in
# [rbp-16]; `xfn_tsv_leaf` reads no argument.
# local
def xav_pol_tsv_pair(ca: str, cb: str, insts: list[Any]) -> list[Any]:
    return xav_pol_fns_dump([
        [
            ca,
            0,
            80,
            True,
            [
                [0, ca],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 8],
                [4, 7, 7],
                [9, "xfn_tsv_clob"],
                [4, 7, 7],
                [4, 6, 7],
                [4, 2, 7],
                [9, cb],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        ],
        [
            cb,
            0,
            80,
            True,
            append(
                [[0, cb], [18, 5], [1, 5, 4], [20, 0], [12, 4, 24], [3, 5, -16, 1]],
                append(insts, [[4, 0, 7], [1, 4, 5], [19, 5], [21]])
            )
        ],
        ["xfn_tsv_clob", 0, 80, True, [[0, "xfn_tsv_clob"], [70, 6, 0], [4, 0, 7], [21]]],
        ["xfn_tsv_leaf", 0, 80, True, [[0, "xfn_tsv_leaf"], [4, 0, 7], [21]]]
    ])

# Positive temporary-save regressions (xav-amir-tsv-save-p): a spill of a caller-saved register whose every reload
# leaves it dead reads no argument, so a caller may pass that register dead, clobbered, or holding a frame pointer.
# local
def xav_pol_pos_tsv_cases() -> list[Any]:
    return [
        [
            "tsv-pos-park-around-temp",
            True,
            xav_pol_tsv_pair("xfn_tsvp1a", "xfn_tsvp1b", [[1, 1, 7], [37, 1, 7], [3, 5, -24, 1], [2, 1, 5, -16]])
        ],
        [
            "tsv-pos-guarded-loop-preheader",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_tsvp2a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_tsvp2a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 8],
                        [4, 7, 7],
                        [9, "xfn_tsv_clob"],
                        [4, 7, 7],
                        [4, 6, 8],
                        [4, 2, 16],
                        [1, 4, 5],
                        [19, 5],
                        [7, "xfn_tsvp2b"]
                    ]
                ],
                ["xfn_tsv_clob", 0, 80, True, [[0, "xfn_tsv_clob"], [70, 6, 0], [4, 0, 7], [21]]],
                [
                    "xfn_tsvp2b",
                    1,
                    80,
                    None,
                    [
                        [0, "xfn_tsvp2b"],
                        [70, 11, 504],
                        [22, 4, 11],
                        [5, "be", "rt_sb_stack_err"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1],
                        [12, 4, 40],
                        [3, 5, -16, 7],
                        [3, 5, -48, 1],
                        [1, 1, 6],
                        [37, 1, 6],
                        [3, 5, -40, 1],
                        [2, 1, 5, -48],
                        [4, 2, 16],
                        [7, 9201],
                        [0, 9200],
                        [2, 1, 5, -40],
                        [11, 1, 8],
                        [3, 5, -40, 1],
                        [11, 2, -8],
                        [0, 9201],
                        [10, 2, 8],
                        [5, "g", 9200],
                        [4, 7, 7],
                        [4, 6, 7],
                        [9, "rt_b_cons"],
                        [2, 0, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ])
        ],
        [
            "tsv-pos-post-save-sub-rsp",
            True,
            xav_pol_fns_dump([
                [
                    "xfn_isrn4a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_isrn4a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 8],
                        [1, 2, 4],
                        [9, "xfn_isrn4b"],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_isrn4b",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_isrn4b"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 16],
                        [3, 5, -16, 2],
                        [12, 4, 8],
                        [4, 0, 7],
                        [2, 2, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ])
        ],
        ["nhr-pos-calls-guarded-framed-nhr", None, xav_pol_nhr_guard_pair("xfn_nhrgp", None, None)],
        ["nhr-pos-calls-shrink-wrapped-nhr", None, xav_pol_nhr_shrink_pair("xfn_nhrsp", [[22, 6, 2]])],
        ["nhr-pos-guard-not-before-frame", None, xav_pol_nhr_guard_pair("xfn_nhrgp2", [[4, 0, 7]], None)],
        [
            "nhr-pos-shrink-prefix-moves-rsp",
            None,
            xav_pol_nhr_shrink_pair("xfn_nhrsp2", [[12, 4, 8], [11, 4, 8], [22, 6, 2]])
        ]
    ]

# Framed no-heap-regs caller borrowing r12 across a call to a callee that runs `pre`, then `jge` to a frameless
# return, then the sunk stack guard and the frame of xav-pol-nhr-guard-pair's callee.
# local
def xav_pol_nhr_shrink_pair(nm: str, pre: list[Any]) -> list[Any]:
    ca = (nm + "_a")
    cb = (nm + "_b")
    return xav_pol_fns_dump([
        [
            ca,
            0,
            80,
            True,
            [
                [0, ca],
                [18, 5],
                [1, 5, 4],
                [20, 1515870752],
                [12, 4, 24],
                [3, 5, -16, 12],
                [4, 12, 40],
                [4, 7, 8],
                [4, 6, 16],
                [9, cb],
                [23, 0, 12],
                [2, 12, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        ],
        [
            cb,
            0,
            80,
            None,
            append(
                cons([0, cb], pre),
                [
                    [5, "ge", 9400],
                    [70, 11, 504],
                    [22, 4, 11],
                    [5, "be", "rt_sb_stack_err"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1515870752],
                    [12, 4, 24],
                    [3, 5, -16, 12],
                    [22, 7, 6],
                    [140, "l", 12],
                    [141, 12],
                    [4, 0, 7],
                    [2, 12, 5, -16],
                    [1, 4, 5],
                    [19, 5],
                    [21],
                    [0, 9400],
                    [4, 0, 7],
                    [21]
                ]
            )
        ]
    ])

# Framed no-heap-regs caller borrowing r12 across a call to a guarded framed no-heap-regs callee that parks r12 in
# [rbp-16] (header 0x5A5A5A20) and computes `rdi < rsi` into r12; the instructions `pre` go between the guard and the
# frame push, and `nozx` replaces the zero-extension with a full read of r12.
# local
def xav_pol_nhr_guard_pair(nm: str, pre: list[Any], nozx: bool) -> list[Any]:
    ca = (nm + "_a")
    cb = (nm + "_b")
    return xav_pol_fns_dump([
        [
            ca,
            0,
            80,
            True,
            [
                [0, ca],
                [18, 5],
                [1, 5, 4],
                [20, 1515870752],
                [12, 4, 24],
                [3, 5, -16, 12],
                [4, 12, 40],
                [4, 7, 8],
                [4, 6, 16],
                [9, cb],
                [23, 0, 12],
                [2, 12, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        ],
        [
            cb,
            0,
            80,
            None,
            append(
                [[0, cb], [70, 11, 504], [22, 4, 11], [5, "be", "rt_sb_stack_err"]],
                append(
                    pre,
                    [
                        [18, 5],
                        [1, 5, 4],
                        [20, 1515870752],
                        [12, 4, 24],
                        [3, 5, -16, 12],
                        [22, 7, 6],
                        [140, "l", 12],
                        ([1, 0, 12] if al_truthy(nozx) else [141, 12]),
                        [4, 0, 7],
                        [2, 12, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                )
            )
        ]
    ])

# Negative temporary-save regressions: each lets the parked rcx reach a use or the slot reach another reader, so the
# spill reads rcx and the caller's clobbered rcx is rejected; plus guarded no-heap-regs prologue bypasses.
# local
def xav_pol_neg_tsv_cases() -> list[Any]:
    want = "call-clobbered register passed in rcx to xfn_tsvn"
    return [
        [
            "tsv-neg-reload-read",
            None,
            xav_pol_tsv_pair("xfn_tsvn1a", "xfn_tsvn1b", [[4, 1, 7], [2, 1, 5, -16], [1, 0, 1]]),
            (want + "1b")
        ],
        [
            "tsv-neg-slot-other-reg",
            None,
            xav_pol_tsv_pair("xfn_tsvn2a", "xfn_tsvn2b", [[4, 1, 7], [2, 1, 5, -16], [2, 0, 5, -16]]),
            (want + "2b")
        ],
        [
            "tsv-neg-slot-lea-escape",
            None,
            xav_pol_tsv_pair("xfn_tsvn3a", "xfn_tsvn3b", [[4, 1, 7], [2, 1, 5, -16], [14, 6, 5, -16], [4, 6, 7]]),
            (want + "3b")
        ],
        [
            "tsv-neg-pop-in-body",
            None,
            xav_pol_tsv_pair("xfn_tsvn4a", "xfn_tsvn4b", [[4, 1, 7], [18, 2], [19, 2], [2, 1, 5, -16]]),
            (want + "4b")
        ],
        [
            "tsv-neg-rsp-based-load",
            None,
            xav_pol_tsv_pair("xfn_tsvn5a", "xfn_tsvn5b", [[4, 1, 7], [3, 4, 0, 7], [2, 6, 4, 0], [2, 1, 5, -16]]),
            (want + "5b")
        ],
        [
            "tsv-neg-mv-count-reads-rcx",
            None,
            xav_pol_tsv_pair("xfn_tsvn6a", "xfn_tsvn6b", [[4, 1, 7], [2, 1, 5, -16], [150, 216, 3]]),
            (want + "6b")
        ],
        [
            "tsv-neg-user-call-after-reload",
            None,
            xav_pol_tsv_pair("xfn_tsvn7a", "xfn_tsvn7b", [[4, 1, 7], [2, 1, 5, -16], [9, "xfn_tsv_leaf"]]),
            (want + "7b")
        ],
        [
            "tsv-neg-loop-reads-after-reload",
            None,
            xav_pol_tsv_pair("xfn_tsvn8a", "xfn_tsvn8b", [
                [4, 1, 7],
                [2, 1, 5, -16],
                [4, 2, 0],
                [7, 9301],
                [0, 9300],
                [1, 0, 1],
                [11, 2, 8],
                [0, 9301],
                [10, 2, 24],
                [5, "l", 9300]
            ]),
            (want + "8b")
        ],
        [
            "tsv-neg-second-store",
            None,
            xav_pol_tsv_pair("xfn_tsvn9a", "xfn_tsvn9b", [[4, 1, 7], [2, 1, 5, -16], [3, 5, -16, 2]]),
            (want + "9b")
        ],
        [
            "nhr-neg-setcc-without-zext",
            None,
            xav_pol_nhr_guard_pair("xfn_nhrgn2", None, True),
            "xfn_nhrgn2_b@11: R4 violation: read of unsaved/uninitialized heap reg r12"
        ],
        [
            "nhr-neg-shrink-prefix-reads-r12",
            None,
            xav_pol_nhr_shrink_pair("xfn_nhrsn1", [[22, 6, 12]]),
            "xfn_nhrsn1_b@1: R4 violation: read of unsaved/uninitialized heap reg r12"
        ],
        [
            "nhr-neg-guard-pre-reads-r12",
            None,
            xav_pol_nhr_guard_pair("xfn_nhrgn3", [[22, 6, 12]], None),
            "xfn_nhrgn3_b@4: R4 violation: read of unsaved/uninitialized heap reg r12"
        ]
    ]

# Caller passing the thread-context base in rcx to callee `cb`, whose frame (`ngc` declared GC slots, push-i `hdr`,
# `sub rsp, 40`) parks rcx in `[rbp + off]` and then runs `insts` and `tail` (nil: return nil).
# local
def xav_pol_tsv_tc_pair(nm: str, ngc: int, hdr: int, off: int, insts: list[Any], tail_2: list[Any]) -> list[Any]:
    return xav_pol_tsv_tc_pro(nm, ngc, [[20, hdr], [12, 4, 40]], off, insts, tail_2)

# xav-pol-tsv-tc-pair with the callee prologue after `push rbp; mov rbp, rsp` given as `pro`.
# local
def xav_pol_tsv_tc_pro(nm: str, ngc: int, pro: list[Any], off: int, insts: list[Any], tail_2: list[Any]) -> list[Any]:
    ca = (nm + "a")
    cb = (nm + "b")
    return xav_pol_fns_dump([
        [
            ca,
            0,
            80,
            True,
            [
                [0, ca],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 8],
                [70, 1, 0],
                [4, 7, 7],
                [4, 6, 7],
                [4, 2, 7],
                [9, cb],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        ],
        [
            cb,
            ngc,
            80,
            True,
            append(
                append([[0, cb], [18, 5], [1, 5, 4]], pro),
                cons(
                    [3, 5, off, 1],
                    append(insts, ([[4, 0, 7], [1, 4, 5], [19, 5], [21]] if (tail_2 is None) else tail_2))
                )
            )
        ]
    ])

# Caller passing its frame pointer in r10 to callee `cb`, which parks r10 in [rbp-16], reloads it and tail-calls
# itself through rt_tail_guard (guard code 1) with the reloaded r10 as the closure environment.
# local
def xav_pol_tsv_tg_pair(nm: str) -> list[Any]:
    ca = (nm + "a")
    cb = (nm + "b")
    return xav_pol_fns_dump([
        [
            ca,
            0,
            80,
            True,
            [
                [0, ca],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 8],
                [1, 10, 4],
                [4, 7, 7],
                [4, 6, 7],
                [4, 2, 7],
                [9, cb],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        ],
        [
            cb,
            0,
            80,
            True,
            [
                [0, cb],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 8],
                [3, 5, -16, 10],
                [4, 10, 7],
                [2, 10, 5, -16],
                [15, 11, cb],
                [4, 0, 1],
                [1, 4, 5],
                [19, 5],
                [7, "rt_tail_guard"]
            ]
        ]
    ])

# Positive temporary-save bounds: a park in the first frame word below the GC slots a collection scans, across that
# collection, and a multi-value return whose count store follows a rewrite of the parked register.
# local
def xav_pol_pos_tsv_r2_cases() -> list[Any]:
    return [
        [
            "tsv-pos-slot-below-gc-window",
            True,
            xav_pol_tsv_tc_pair("xfn_tsvq1", 1, 1, -24, [[142, 5, -16, 7], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [2, 1, 5, -24]], None)
        ],
        [
            "tsv-pos-mv-count-after-rewrite",
            True,
            xav_pol_tsv_tc_pair("xfn_tsvq2", 0, 0, -16, [[4, 1, 7], [2, 1, 5, -16], [4, 1, 7], [4, 2, 7], [150, 216, 3]], None)
        ],
        [
            "tsv-pos-nil-init-push-no-header",
            True,
            xav_pol_tsv_tc_pro("xfn_tsvq3", 1, [[20, 1], [20, 7], [12, 4, 24]], -24, [[4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [2, 1, 5, -24]], None)
        ]
    ]

# Negative temporary-save regressions found by the R131 review, each passing before the fix: a park in a GC root slot
# across a collection (reloaded, never reloaded, or covered by a later running-count store), a park with no reload, a
# reload a multi-value `ret` or rt_unwind_return delivers to the caller, and an r10 park rt_tail_guard forwards.
# local
def xav_pol_neg_tsv_r2_cases() -> list[Any]:
    want = "thread-context pointer passed in rcx to xfn_tsvg"
    return [
        [
            "tsv-neg-gc-root-slot",
            None,
            xav_pol_tsv_tc_pair("xfn_tsvg1", 1, 1, -16, [[4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [2, 1, 5, -16]], None),
            ("xfn_tsvg1a@9: " + want + "1b")
        ],
        [
            "tsv-neg-gc-root-slot-no-reload",
            None,
            xav_pol_tsv_tc_pair("xfn_tsvg2", 1, 1, -16, [[4, 7, 7], [4, 6, 7], [9, "rt_b_cons"]], None),
            ("xfn_tsvg2a@9: " + want + "2b")
        ],
        [
            "tsv-neg-running-count-window",
            None,
            xav_pol_tsv_tc_pair("xfn_tsvg3", 1, 0, -32, [
                [142, 5, -16, 7],
                [142, 5, -24, 7],
                [142, 5, -8, 3],
                [4, 7, 7],
                [4, 6, 7],
                [9, "rt_b_cons"],
                [2, 1, 5, -32]
            ], None),
            ("xfn_tsvg3a@9: " + want + "3b")
        ],
        [
            "tsv-neg-no-reload",
            None,
            xav_pol_tsv_tc_pair("xfn_tsvg4", 0, 0, -16, [[4, 1, 7]], None),
            ("xfn_tsvg4a@9: " + want + "4b")
        ],
        [
            "tsv-neg-mv-ret-after-reload",
            None,
            xav_pol_tsv_tc_pair("xfn_tsvg5", 0, 0, -16, [[4, 1, 7], [4, 2, 7], [150, 216, 3], [2, 1, 5, -16]], None),
            ("xfn_tsvg5a@9: " + want + "5b")
        ],
        [
            "tsv-neg-mv-unwind-return",
            None,
            xav_pol_tsv_tc_pair("xfn_tsvg6", 0, 0, -16, [[4, 1, 7], [4, 2, 7], [150, 216, 3], [2, 1, 5, -16], [4, 7, 7]], [[1, 4, 5], [19, 5], [7, "rt_unwind_return"]]),
            ("xfn_tsvg6a@9: " + want + "6b")
        ],
        [
            "tsv-neg-late-header-window",
            None,
            xav_pol_tsv_tc_pro("xfn_tsvg8", 0, [[4, 0, 0], [20, 3], [12, 4, 40]], -32, [[142, 5, -16, 7], [142, 5, -24, 7], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [2, 1, 5, -32]], None),
            ("xfn_tsvg8a@9: " + want + "8b")
        ],
        [
            "tsv-neg-tail-guard-r10",
            None,
            xav_pol_tsv_tg_pair("xfn_tsvg7"),
            "xfn_tsvg7a@9: function xfn_tsvg7b reads r10 as its closure environment but is entered with an r10 that is not a guarded closure"
        ]
    ]

# Caller passing the thread-context base in `reg` to callee `cb`, whose `push 0; sub rsp, 40` frame parks `reg` in
# [rbp-16] and then runs `insts` and `tail` (nil: return nil).
# local
def xav_pol_tsv_tcr_pair(nm: str, reg: int, insts: list[Any], tail_2: list[Any]) -> list[Any]:
    ca = (nm + "a")
    cb = (nm + "b")
    return xav_pol_fns_dump([
        [
            ca,
            0,
            80,
            True,
            [
                [0, ca],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 8],
                [70, reg, 0],
                [4, 7, 7],
                [4, 6, 7],
                [4, 2, 7],
                [9, cb],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        ],
        [
            cb,
            0,
            80,
            True,
            append(
                [[0, cb], [18, 5], [1, 5, 4], [20, 0], [12, 4, 40], [3, 5, -16, reg]],
                append(insts, ([[4, 0, 7], [1, 4, 5], [19, 5], [21]] if (tail_2 is None) else tail_2))
            )
        ]
    ])

# The R174 end-to-end launder: caller `a` calls 2-value callee `c` (count 2, marker = a's rsp), passes the TC base in
# rcx to `b`, which parks rcx, raises the count to 3 through `[tcb+216]` and reloads rcx, then reads rcx through the
# standard multi-value clamp (`cmp r11, 2; cmovle rcx, r9`) and returns it as a value.
# local
def xav_pol_tsv_launder(nm: str) -> list[Any]:
    ca = (nm + "a")
    cb = (nm + "b")
    cc = (nm + "c")
    return xav_pol_fns_dump([
        [
            ca,
            0,
            80,
            True,
            [
                [0, ca],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 8],
                [9, cc],
                [70, 1, 0],
                [4, 7, 7],
                [4, 6, 7],
                [4, 2, 7],
                [9, cb],
                [4, 0, 7],
                [70, 10, 224],
                [22, 10, 4],
                [5, "ne", 9600],
                [70, 11, 216],
                [4, 9, 7],
                [10, 11, 2],
                [76, "le", 1, 9],
                [1, 0, 1],
                [0, 9600],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        ],
        [
            cc,
            0,
            80,
            True,
            [
                [0, cc],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 8],
                [4, 0, 7],
                [4, 2, 7],
                [4, 11, 2],
                [71, 216, 11],
                [14, 11, 5, 16],
                [71, 224, 11],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        ],
        [
            cb,
            0,
            80,
            True,
            [
                [0, cb],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 40],
                [3, 5, -16, 1],
                [70, 9, 0],
                [142, 9, 216, 3],
                [2, 1, 5, -16],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        ]
    ])

# Negative temporary-save regressions found by the R174 review, each passing before the fix: a multi-value count or
# marker store through the TC base gs:[0] (immediate, register, XMM, offset-folded base or a base copy; before or after
# the reload; rcx or r8) or at an unaligned direct gs:[220], the end-to-end launder through a stale multi-value
# marker, and a reload that reads the caller's frame after the epilogue (directly or through a local jump) or on a path
# that skips the frame setup.
# local
def xav_pol_neg_tsv_r3_cases() -> list[Any]:
    want = "thread-context pointer passed in rcx to xfn_tsvh"
    return [
        [
            "tsv-neg-tcb-count-before-reload",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh1", 1, [[70, 9, 0], [142, 9, 216, 3], [2, 1, 5, -16]], None),
            (want + "1b")
        ],
        [
            "tsv-neg-tcb-count-after-reload",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh2", 1, [[2, 1, 5, -16], [70, 9, 0], [142, 9, 216, 3]], None),
            (want + "2b")
        ],
        [
            "tsv-neg-tcb-count-before-rt-tail",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh12", 1, [[2, 1, 5, -16], [70, 9, 0], [142, 9, 216, 3], [4, 7, 7], [4, 6, 7]], [[1, 4, 5], [19, 5], [7, "rt_b_cons"]]),
            (want + "12b")
        ],
        [
            "tsv-neg-tcb-count-reg-store",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh3", 1, [[70, 9, 0], [4, 11, 3], [3, 9, 216, 11], [2, 1, 5, -16]], None),
            (want + "3b")
        ],
        [
            "tsv-neg-tcb-count-xmm-store",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh4", 1, [[70, 9, 0], [96, 9, 216, 0], [2, 1, 5, -16]], None),
            (want + "4b")
        ],
        [
            "tsv-neg-tcb-offset-folded-store",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh5", 1, [[70, 9, 0], [11, 9, 216], [142, 9, 0, 3], [2, 1, 5, -16]], None),
            (want + "5b")
        ],
        [
            "tsv-neg-tcb-r8-marker-via-copy",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh6", 8, [[2, 8, 5, -16], [70, 9, 0], [1, 10, 9], [142, 10, 224, 0]], None),
            "xfn_tsvh6a@9: thread-context pointer passed in r8 to xfn_tsvh6b"
        ],
        [
            "tsv-neg-tcb-launder-e2e",
            None,
            xav_pol_tsv_launder("xfn_tsvh7"),
            "xfn_tsvh7a@10: thread-context pointer passed in rcx to xfn_tsvh7b"
        ],
        [
            "tsv-neg-gs-unaligned-count",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh8", 1, [[2, 1, 5, -16], [4, 11, 1], [71, 220, 11]], None),
            (want + "8b")
        ],
        [
            "tsv-neg-post-epilogue-reload",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh9", 1, [[4, 1, 7]], [[1, 4, 5], [19, 5], [2, 1, 5, -16], [4, 0, 7], [21]]),
            (want + "9b")
        ],
        [
            "tsv-neg-epilogue-local-jump",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh10", 1, [[4, 1, 7]], [[1, 4, 5], [19, 5], [7, 9601], [0, 9601], [2, 1, 5, -16], [4, 0, 7], [21]]),
            (want + "10b")
        ],
        [
            "tsv-neg-unframed-path-reload",
            None,
            xav_pol_fns_dump([
                [
                    "xfn_tsvh11a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_tsvh11a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 8],
                        [70, 1, 0],
                        [4, 7, 7],
                        [4, 6, 7],
                        [4, 2, 7],
                        [9, "xfn_tsvh11b"],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_tsvh11b",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_tsvh11b"],
                        [28, 7, 7],
                        [5, "e", 9602],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 40],
                        [3, 5, -16, 1],
                        [4, 1, 7],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21],
                        [0, 9602],
                        [2, 1, 5, -16],
                        [4, 1, 7],
                        [4, 0, 7],
                        [21]
                    ]
                ]
            ]),
            (want + "11b")
        ]
    ]

# Positive R174 temporary-save bounds: a function that loads the TC base keeps the exemption when the parked register
# is rewritten before every exit, and an epilogue may end in a runtime tail transfer that ignores the register.
# local
def xav_pol_pos_tsv_r3_cases() -> list[Any]:
    return [
        [
            "tsv-pos-tcb-load-reg-rewritten",
            True,
            xav_pol_tsv_tcr_pair("xfn_tsvq4", 1, [[70, 9, 0], [2, 1, 5, -16], [4, 1, 7]], None)
        ],
        [
            "tsv-pos-epilogue-rt-tail",
            True,
            xav_pol_tsv_tcr_pair("xfn_tsvq5", 1, [[2, 1, 5, -16], [4, 7, 7], [4, 6, 7]], [[1, 4, 5], [19, 5], [7, "rt_b_cons"]])
        ]
    ]

# Every positive temporary-save fixture group: the R131 shapes, the R154 bounds and the R174 bounds.
# local
def xav_pol_pos_tsv_all() -> list[Any]:
    return append(xav_pol_pos_tsv_cases(), append(xav_pol_pos_tsv_r2_cases(), xav_pol_pos_tsv_r3_cases()))

# Every negative temporary-save fixture group: the R131 shapes, the R154 bypasses and the R174 bypasses.
# local
def xav_pol_neg_tsv_all() -> list[Any]:
    return append(xav_pol_neg_tsv_cases(), append(xav_pol_neg_tsv_r2_cases(), xav_pol_neg_tsv_r3_cases()))

# Framed GC-capable fixture of the frame-link cases: `push rbp; mov rbp, rsp; push-i 1; push-i nil` (one counted GC slot,
# rsp = -24, `body` from index 5), then a `rt_b_cons` safepoint and the epilogue.
# local
def xav_pol_link_gc_dump(fname: str, body: list[Any]) -> list[Any]:
    return xav_pol_dump(fname, 1, append(
        [[0, fname], [18, 5], [1, 5, 4], [20, 1], [20, 7]],
        append(body, [[4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [1, 4, 5], [19, 5], [21]])
    ))

# Frame-link taint, first half: a load that may read the saved rbp (through rbp, its rsp alias, any width, partial or
# misaligned), a SIB frame base or index, or a caller-frame word through XMM is a frame address of unknown offset, so the
# store through it into the caller's frame (its return address included) is refused, and its XMM load is refused outright.
# local
def xav_pol_neg_link_cases_a() -> list[Any]:
    st = "store through frame-derived address of unknown offset"
    xm = "saved frame link escapes into an XMM register"
    return [
        [
            "link-neg-saved-rbp-store-retaddr",
            True,
            xav_pol_link_gc_dump("xfn_lnk01", [[2, 9, 5, 0], [4, 0, 4096], [3, 9, 8, 0]]),
            ("xfn_lnk01@7: " + st)
        ],
        [
            "link-neg-saved-rbp-store-caller-slot",
            True,
            xav_pol_link_gc_dump("xfn_lnk02", [[2, 9, 5, 0], [3, 9, -16, 7]]),
            ("xfn_lnk02@6: " + st)
        ],
        [
            "link-neg-saved-rbp-rsp-alias",
            True,
            xav_pol_link_gc_dump("xfn_lnk03", [[12, 4, 16], [2, 9, 4, 32], [3, 9, 8, 7], [11, 4, 16]]),
            ("xfn_lnk03@7: " + st)
        ],
        [
            "link-neg-saved-rbp-partial-halves",
            True,
            xav_pol_link_gc_dump("xfn_lnk04", [[135, 9, 5, 0], [135, 10, 5, 4], [34, 10, 32], [25, 10, 9], [3, 10, 8, 7]]),
            ("xfn_lnk04@9: " + st)
        ],
        [
            "link-neg-saved-rbp-movzx8",
            True,
            xav_pol_link_gc_dump("xfn_lnk05", [[38, 9, 5, 0], [3, 9, 8, 7]]),
            ("xfn_lnk05@6: " + st)
        ],
        [
            "link-neg-saved-rbp-movsx16",
            True,
            xav_pol_link_gc_dump("xfn_lnk06", [[143, 9, 5, 0], [3, 9, 8, 7]]),
            ("xfn_lnk06@6: " + st)
        ],
        [
            "link-neg-saved-rbp-misaligned",
            True,
            xav_pol_link_gc_dump("xfn_lnk07", [[2, 9, 5, -4], [3, 9, 8, 7]]),
            ("xfn_lnk07@6: " + st)
        ],
        [
            "link-neg-sib-frame-base",
            True,
            xav_pol_link_gc_dump("xfn_lnk08", [[4, 10, 0], [44, 9, 5, 10], [3, 9, 8, 7]]),
            ("xfn_lnk08@7: " + st)
        ],
        [
            "link-neg-sib-frame-index",
            True,
            xav_pol_link_gc_dump("xfn_lnk09", [[14, 11, 5, 0], [4, 10, 0], [44, 9, 10, 11], [3, 9, 8, 7]]),
            ("xfn_lnk09@8: " + st)
        ],
        [
            "link-neg-sib32-frame-base",
            True,
            xav_pol_link_gc_dump("xfn_lnk10", [[4, 10, 0], [42, 9, 5, 10], [3, 9, 8, 7]]),
            ("xfn_lnk10@7: " + st)
        ],
        [
            "link-neg-xmm-saved-rbp",
            True,
            xav_pol_link_gc_dump("xfn_lnk11", [[95, 0, 5, 0], [80, 9, 0], [3, 9, 8, 7]]),
            ("xfn_lnk11@5: " + xm)
        ],
        [
            "link-neg-ymm-span-saved-rbp",
            True,
            xav_pol_link_gc_dump("xfn_lnk12", [[106, 0, 5, -8]]),
            ("xfn_lnk12@5: " + xm)
        ],
        [
            "link-neg-xmm16-retaddr-caller-word",
            True,
            xav_pol_link_gc_dump("xfn_lnk13", [[97, 0, 5, 8]]),
            ("xfn_lnk13@5: " + xm)
        ],
        [
            "link-neg-xmm-caller-word",
            True,
            xav_pol_link_gc_dump("xfn_lnk14", [[95, 0, 5, 16]]),
            ("xfn_lnk14@5: " + xm)
        ]
    ]

# Frame-link taint, second half: caller-frame words read by an unframed function (through rsp or the caller's rbp,
# directly or through a copy) or deep in the frame, two-hop, copy, lea and cmov chains stay frame addresses of unknown
# offset, and the loaded link can be neither stored (xchg), returned, passed, pushed, moved into an XMM register nor used
# by rep movs. The unframed cases tail-call rt_b_cons, so none is a no-heap-regs leaf with stack-read rules of its own.
# local
def xav_pol_neg_link_cases_b() -> list[Any]:
    st = "store through frame-derived address of unknown offset"
    return [
        [
            "link-neg-unframed-caller-word",
            True,
            xav_pol_dump("xfn_lnk15", 0, [[0, "xfn_lnk15"], [2, 9, 4, 8], [3, 9, 8, 7], [4, 7, 7], [4, 6, 7], [7, "rt_b_cons"]]),
            ("xfn_lnk15@2: " + st)
        ],
        [
            "link-neg-unframed-caller-rbp",
            True,
            xav_pol_dump("xfn_lnk16", 0, [[0, "xfn_lnk16"], [2, 9, 5, 0], [3, 9, 8, 7], [4, 7, 7], [4, 6, 7], [7, "rt_b_cons"]]),
            ("xfn_lnk16@2: " + st)
        ],
        [
            "link-neg-unframed-rbp-copy",
            True,
            xav_pol_dump("xfn_lnk17", 0, [[0, "xfn_lnk17"], [1, 9, 5], [2, 10, 9, 16], [3, 10, 0, 7], [4, 7, 7], [4, 6, 7], [7, "rt_b_cons"]]),
            ("xfn_lnk17@3: " + st)
        ],
        [
            "link-neg-caller-frame-deep",
            True,
            xav_pol_link_gc_dump("xfn_lnk18", [[2, 9, 5, 64], [3, 9, 0, 7]]),
            ("xfn_lnk18@6: " + st)
        ],
        [
            "link-neg-two-hop",
            True,
            xav_pol_link_gc_dump("xfn_lnk19", [[2, 9, 5, 0], [2, 10, 9, 0], [3, 10, 8, 7]]),
            ("xfn_lnk19@7: " + st)
        ],
        [
            "link-neg-copy-add",
            True,
            xav_pol_link_gc_dump("xfn_lnk20", [[2, 9, 5, 0], [1, 10, 9], [11, 10, 8], [3, 10, 0, 7]]),
            ("xfn_lnk20@8: " + st)
        ],
        [
            "link-neg-lea-copy",
            True,
            xav_pol_link_gc_dump("xfn_lnk21", [[14, 11, 5, 8], [2, 9, 11, -8], [3, 9, 8, 7]]),
            ("xfn_lnk21@7: " + st)
        ],
        [
            "link-neg-cmov-join",
            True,
            xav_pol_link_gc_dump("xfn_lnk22", [[2, 9, 5, 0], [4, 10, 0], [76, "e", 10, 9], [3, 10, 8, 7]]),
            ("xfn_lnk22@8: " + st)
        ],
        [
            "link-neg-xchg-escape",
            True,
            xav_pol_link_gc_dump("xfn_lnk23", [[2, 9, 5, 0], [2, 10, 7, 0], [73, 7, 0, 9]]),
            "xfn_lnk23@7: frame-derived address escapes through a memory store"
        ],
        [
            "link-neg-return-saved-rbp",
            True,
            xav_pol_dump("xfn_lnk24", 1, [
                [0, "xfn_lnk24"],
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [20, 7],
                [4, 7, 7],
                [4, 6, 7],
                [9, "rt_b_cons"],
                [2, 0, 5, 0],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "xfn_lnk24@11: frame pointer passed in rax to <return>"
        ],
        [
            "link-neg-arg-saved-rbp",
            True,
            xav_pol_link_gc_dump("xfn_lnk25", [[2, 7, 5, 0], [4, 6, 7], [9, "rt_b_cons"]]),
            "xfn_lnk25@7: frame pointer passed in rdi to rt_b_cons"
        ],
        [
            "link-neg-push-saved-rbp",
            True,
            xav_pol_link_gc_dump("xfn_lnk26", [[2, 9, 5, 0], [18, 9], [19, 9]]),
            "xfn_lnk26@6: frame-derived address escapes through push"
        ],
        [
            "link-neg-movq-saved-rbp",
            True,
            xav_pol_link_gc_dump("xfn_lnk27", [[2, 9, 5, 0], [79, 0, 9]]),
            "xfn_lnk27@6: frame-derived address escapes into an XMM register"
        ],
        [
            "link-neg-rep-movs-saved-rbp",
            True,
            xav_pol_link_gc_dump("xfn_lnk28", [[2, 6, 5, 0], [1, 7, 12], [4, 1, 1], [54]]),
            "xfn_lnk28@8: rep movs through a frame-derived rsi/rdi"
        ]
    ]

# R2-03 fixture of the frame-link companions (the rbx-saving frame of the R2-03 negatives: push-i 2, push rbx, push-i nil,
# sub rsp 64; `body` from index 7), then a `rt_b_cons` safepoint (followed by the label 9 for the register-root cases,
# `reg-p`) and the epilogue reloading rbx.
# local
def xav_pol_link_r2_dump(fname: str, reg_p: bool, body: list[Any]) -> list[Any]:
    return xav_pol_dump(fname, 2, append(
        [[0, fname], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64]],
        append(
            body,
            append(
                ([[9, "rt_b_cons"], [0, 9]] if al_truthy(reg_p) else [[9, "rt_b_cons"]]),
                [[2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
            )
        )
    ))

# R2-03 twins of the 20 address-provenance negatives that the frame-link taint now refuses before their R1 check (the
# saved rbp, a caller word, a SIB frame load and any load through a frame address of unknown offset are frame links):
# each repeats its laundering route from a raw frame word that is no link (the return address, own frame bytes or the
# push-i header), so the R1 slot and register-root rules stay covered.
# local
def xav_pol_neg_link_adr_cases() -> list[Any]:
    sl = "R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
    rg = "R1 violation: raw unboxed value in callee-saved GC root reg at call rt_b_cons"
    return [
        [
            "link-adr-hdr-mask-frame-bytes",
            True,
            xav_pol_link_r2_dump("xfn_lnac28", None, [[2, 0, 5, -17], [35, 0, 8], [12, 0, 8], [3, 5, -24, 0]]),
            ("xfn_lnac28@11: " + sl)
        ],
        [
            "link-adr-untag-frame-bytes",
            True,
            xav_pol_link_r2_dump("xfn_lnac55", None, [[14, 11, 5, -17], [2, 0, 11, 0], [35, 0, 8], [12, 0, 8], [3, 5, -24, 0]]),
            ("xfn_lnac55@12: " + sl)
        ],
        [
            "link-adr-untag-frame-copy",
            True,
            xav_pol_link_r2_dump("xfn_lnac58", None, [[1, 11, 5], [14, 11, 11, -17], [2, 0, 11, 0], [35, 0, 8], [12, 0, 8], [3, 5, -24, 0]]),
            ("xfn_lnac58@13: " + sl)
        ],
        [
            "link-adr-retaddr-header-launder",
            True,
            xav_pol_link_r2_dump("xfn_lnac76", None, [[2, 11, 5, 8], [14, 11, 11, -1], [2, 0, 11, 0], [35, 0, 8], [12, 0, 8], [3, 5, -24, 0]]),
            ("xfn_lnac76@13: " + sl)
        ],
        [
            "link-adr-chain-retaddr",
            True,
            xav_pol_link_r2_dump("xfn_lnac105", None, [[1, 0, 5], [1, 1, 0], [2, 0, 1, 8], [3, 5, -24, 0]]),
            ("xfn_lnac105@11: " + sl)
        ],
        [
            "link-adr-sib-frame-retaddr-reg",
            True,
            xav_pol_link_r2_dump("xfn_lnac81", True, [[4, 1, 1], [44, 0, 5, 1], [1, 3, 0]]),
            ("xfn_lnac81@10: " + rg)
        ],
        [
            "link-adr-cmov-copy-reg",
            True,
            xav_pol_link_r2_dump("xfn_lnac106", True, [[13, 7, 7], [76, "e", 0, 5], [2, 0, 0, 8], [1, 3, 0]]),
            ("xfn_lnac106@11: " + rg)
        ],
        [
            "link-adr-add-rr-reg",
            True,
            xav_pol_link_r2_dump("xfn_lnac107", True, [[1, 0, 5], [23, 0, 7], [2, 0, 0, 0], [1, 3, 0]]),
            ("xfn_lnac107@11: " + rg)
        ],
        [
            "link-adr-and-raw-reg",
            True,
            xav_pol_link_r2_dump("xfn_lnac108", True, [[1, 0, 5], [31, 0, -8], [2, 0, 0, 0], [1, 3, 0]]),
            ("xfn_lnac108@11: " + rg)
        ],
        [
            "link-adr-lea-sib-reg",
            True,
            xav_pol_link_r2_dump("xfn_lnac109", True, [[148, 0, 5, 7, 3, 0], [2, 0, 0, 0], [1, 3, 0]]),
            ("xfn_lnac109@10: " + rg)
        ],
        [
            "link-adr-sib-fp-idx-reg",
            True,
            xav_pol_link_r2_dump("xfn_lnac440", True, [[4, 1, 0], [1, 2, 5], [44, 0, 1, 2], [1, 3, 0]]),
            ("xfn_lnac440@11: " + rg)
        ],
        [
            "link-adr-unframed-retaddr-launder",
            True,
            xav_pol_dump("xfn_lnac126", 2, [
                [0, "xfn_lnac126"],
                [18, 5],
                [2, 10, 4, 8],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [3, 5, -24, 10],
                [9, "rt_b_cons"],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            ("xfn_lnac126@9: " + sl)
        ],
        [
            "link-adr-unframed-caller-word-reg",
            True,
            xav_pol_dump("xfn_lnac135", 2, [
                [0, "xfn_lnac135"],
                [2, 10, 4, 8],
                [18, 5],
                [1, 5, 4],
                [20, 2],
                [18, 3],
                [20, 7],
                [12, 4, 64],
                [1, 3, 10],
                [9, "rt_b_cons"],
                [0, 9],
                [2, 3, 5, -16],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            ("xfn_lnac135@9: " + rg)
        ],
        [
            "link-adr-xmm95-retaddr-andrr",
            True,
            xav_pol_link_r2_dump("xfn_lnac698", True, [[95, 0, 5, 8], [80, 0, 0], [4, 2, -8], [26, 0, 2], [1, 3, 0]]),
            ("xfn_lnac698@12: " + rg)
        ],
        [
            "link-adr-xmm97-header-andrr",
            True,
            xav_pol_link_r2_dump("xfn_lnac709", True, [[97, 0, 5, -16], [80, 0, 0], [4, 2, -8], [26, 0, 2], [1, 3, 0]]),
            ("xfn_lnac709@12: " + rg)
        ],
        [
            "link-adr-xmm114-retaddr-shl3",
            True,
            xav_pol_link_r2_dump("xfn_lnac710", True, [[114, 0, 5, 8], [80, 0, 0], [34, 0, 3], [1, 3, 0]]),
            ("xfn_lnac710@11: " + rg)
        ],
        [
            "link-adr-cvt92-93-retaddr-andri",
            True,
            xav_pol_link_r2_dump("xfn_lnac715", True, [[2, 0, 5, 8], [92, 1, 0], [93, 0, 1], [31, 0, -8], [1, 3, 0]]),
            ("xfn_lnac715@12: " + rg)
        ],
        [
            "link-adr-ymm127-header-span-hi",
            True,
            xav_pol_link_r2_dump("xfn_lnac721", True, [[127, 0, 5, -32], [112, 1, 0, 1], [80, 2, 1], [35, 2, 3], [34, 2, 3], [1, 3, 2]]),
            ("xfn_lnac721@13: " + rg)
        ],
        [
            "link-adr-ymm106-header-lane3",
            True,
            xav_pol_link_r2_dump("xfn_lnac722", True, [[106, 0, 5, -32], [112, 1, 0, 1], [153, 1, 1], [80, 2, 1], [35, 2, 3], [34, 2, 3], [1, 3, 2]]),
            ("xfn_lnac722@14: " + rg)
        ]
    ]

# Positive twins of the frame-link negatives: the own return address word and push-i header, own slots (GPR and XMM),
# heap loads (plain and SIB) and a saved rbp only compared with rbp (no store, pass, return or escape) still verify.
# local
def xav_pol_pos_link_cases() -> list[Any]:
    return [
        ["link-pos-own-retaddr-load", True, xav_pol_link_gc_dump("xfn_lnkp1", [[2, 9, 5, 8], [10, 9, 0]])],
        [
            "link-pos-own-slot-reload",
            True,
            xav_pol_link_gc_dump("xfn_lnkp2", [[3, 5, -16, 7], [2, 9, 5, -16], [1, 7, 9]])
        ],
        ["link-pos-heap-load-store", True, xav_pol_link_gc_dump("xfn_lnkp3", [[2, 9, 7, 0], [3, 9, 8, 7]])],
        [
            "link-pos-saved-rbp-compare-only",
            True,
            xav_pol_link_gc_dump("xfn_lnkp4", [[2, 9, 5, 0], [22, 9, 5], [4, 9, 0]])
        ],
        ["link-pos-header-word-load", True, xav_pol_link_gc_dump("xfn_lnkp5", [[2, 9, 5, -8], [10, 9, 0]])],
        [
            "link-pos-unframed-retaddr-load",
            True,
            xav_pol_dump("xfn_lnkp6", 0, [[0, "xfn_lnkp6"], [2, 9, 4, 0], [10, 9, 0], [4, 0, 7], [21]])
        ],
        [
            "link-pos-sib-heap-load",
            True,
            xav_pol_link_gc_dump("xfn_lnkp7", [[4, 10, 2], [44, 9, 7, 10], [1, 7, 9]])
        ],
        [
            "link-pos-xmm-own-slot",
            True,
            xav_pol_link_gc_dump("xfn_lnkp8", [[3, 5, -16, 7], [95, 0, 5, -16]])
        ]
    ]

# Positive cases for raw-pointer vector software helpers (`rt_fma_soft_v2f64`, `rt_fma_soft_v4f32`, `rt_f16_narrow_v`,
# `rt_f16_widen_v`) and exact boxed FMA/FP16 arities (`rt_b_f32_to_f16_bits`, `rt_b_f16_bits_to_f32`).
# local
def xav_pol_pos_vscr_cases() -> list[Any]:
    return [
        [
            "vscr-pos-fma-v2f64",
            True,
            xav_pol_dump("xfn_vscrp1", 0, [
                [0, "xfn_vscrp1"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 64],
                [14, 7, 5, -64],
                [98, 7, 0, 0],
                [98, 7, 16, 0],
                [98, 7, 32, 0],
                [9, "rt_fma_soft_v2f64"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "vscr-pos-fma-v4f32",
            True,
            xav_pol_dump("xfn_vscrp2", 0, [
                [0, "xfn_vscrp2"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 64],
                [14, 7, 5, -64],
                [98, 7, 0, 0],
                [98, 7, 16, 0],
                [98, 7, 32, 0],
                [9, "rt_fma_soft_v4f32"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "vscr-pos-f16-narrow",
            True,
            xav_pol_dump("xfn_vscrp3", 0, [
                [0, "xfn_vscrp3"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 48],
                [14, 7, 5, -48],
                [98, 7, 0, 0],
                [98, 7, 16, 0],
                [9, "rt_f16_narrow_v"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "vscr-pos-f16-widen-01",
            True,
            xav_pol_dump("xfn_vscrp4", 0, [
                [0, "xfn_vscrp4"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 32],
                [14, 7, 5, -32],
                [98, 7, 0, 0],
                [163, 6, 6],
                [9, "rt_f16_widen_v"],
                [14, 7, 5, -32],
                [98, 7, 0, 0],
                [4, 8, 1],
                [1, 6, 8],
                [9, "rt_f16_widen_v"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "vscr-pos-rsp-base-fma",
            True,
            xav_pol_dump("xfn_vscrp5", 0, [
                [0, "xfn_vscrp5"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 48],
                [14, 7, 4, 0],
                [98, 7, 0, 0],
                [98, 7, 16, 0],
                [98, 7, 32, 0],
                [9, "rt_fma_soft_v2f64"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ],
        [
            "vscr-pos-f32-to-f16-dead-rsi",
            True,
            xav_pol_dump("xfn_vscrp6", 0, [
                [0, "xfn_vscrp6"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 7],
                [14, 6, 5, -16],
                [9, "rt_b_f32_to_f16_bits"],
                [1, 4, 5],
                [19, 5],
                [21]
            ])
        ]
    ]

# Negative cases for raw-pointer vector helpers (forged ptr, retaddr/GC/soffs/rsp overlap, uninit/fx output, OOB/TC
# half selector, unframed CFI taint), returning pseudo-trap `rt_err_i64_msg`, and 3-arg `rt_b_f64_fma`/`rt_b_f32_fma`.
# local
def xav_pol_neg_vscr_cases() -> list[Any]:
    return [
        [
            "vscr-neg-fma-forged-int",
            True,
            xav_pol_dump("xfn_vscrn1", 0, [
                [0, "xfn_vscrn1"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 4096],
                [9, "rt_fma_soft_v2f64"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "is not a known-offset frame pointer for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-fma-retaddr",
            True,
            xav_pol_dump("xfn_vscrn2", 0, [
                [0, "xfn_vscrn2"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [14, 7, 5, 8],
                [9, "rt_fma_soft_v4f32"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "overlaps protected frame header for rt_fma_soft_v4f32"
        ],
        [
            "vscr-neg-f16n-tc",
            True,
            xav_pol_dump("xfn_vscrn3", 0, [
                [0, "xfn_vscrn3"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [70, 7, 0],
                [9, "rt_f16_narrow_v"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "thread-context pointer passed in rdi to rt_f16_narrow_v"
        ],
        [
            "vscr-neg-f16w-half-oob",
            True,
            xav_pol_dump("xfn_vscrn4", 0, [
                [0, "xfn_vscrn4"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 32],
                [14, 7, 5, -32],
                [98, 7, 0, 0],
                [4, 6, 2],
                [9, "rt_f16_widen_v"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
        ],
        [
            "vscr-neg-f16w-half-neg",
            True,
            xav_pol_dump("xfn_vscrn5", 0, [
                [0, "xfn_vscrn5"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 32],
                [14, 7, 5, -32],
                [98, 7, 0, 0],
                [4, 6, -1],
                [9, "rt_f16_widen_v"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
        ],
        [
            "vscr-neg-f16w-half-tc",
            True,
            xav_pol_dump("xfn_vscrn6", 0, [
                [0, "xfn_vscrn6"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 32],
                [14, 7, 5, -32],
                [98, 7, 0, 0],
                [70, 6, 0],
                [9, "rt_f16_widen_v"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
        ],
        [
            "vscr-neg-fma-below-rsp",
            True,
            xav_pol_dump("xfn_vscrn7", 0, [
                [0, "xfn_vscrn7"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 32],
                [14, 7, 5, -64],
                [9, "rt_fma_soft_v2f64"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "below allocated stack rsp for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-fma-gc-overlap",
            True,
            xav_pol_dump("xfn_vscrn8", 1, [
                [0, "xfn_vscrn8"],
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [20, 7],
                [12, 4, 48],
                [14, 7, 5, -56],
                [98, 7, 0, 0],
                [9, "rt_fma_soft_v2f64"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "overlaps GC-root slots for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-fma-soffs-overlap",
            True,
            xav_pol_dump("xfn_vscrn9", 0, [
                [0, "xfn_vscrn9"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 56],
                [3, 5, -16, 3],
                [14, 7, 5, -56],
                [98, 7, 0, 0],
                [9, "rt_fma_soft_v2f64"],
                [2, 3, 5, -16],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "overlaps saved callee-saved register slot for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-fma-uninit-out",
            True,
            xav_pol_dump("xfn_vscrn10", 0, [
                [0, "xfn_vscrn10"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 64],
                [14, 7, 5, -64],
                [9, "rt_fma_soft_v2f64"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "is not pre-initialized raw scratch for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-fma-fx-out",
            True,
            xav_pol_dump("xfn_vscrn11", 0, [
                [0, "xfn_vscrn11"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 64],
                [142, 5, -64, 8],
                [142, 5, -56, 8],
                [14, 7, 5, -64],
                [9, "rt_fma_soft_v2f64"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "is not pre-initialized raw scratch for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-fma-cfi-reload",
            True,
            xav_pol_dump("xfn_vscrn12", 0, [
                [0, "xfn_vscrn12"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 64],
                [14, 7, 5, -64],
                [98, 7, 0, 0],
                [98, 7, 16, 0],
                [98, 7, 32, 0],
                [9, "rt_fma_soft_v2f64"],
                [2, 10, 5, -64],
                [14, 11, 10, -4],
                [13, 11, 7],
                [5, "ne", "rt_err_notfn"],
                [2, 11, 10, 4],
                [59, 11],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "unverified call-r target r11"
        ],
        [
            "vscr-neg-err-i64-msg",
            True,
            xav_pol_dump("xfn_vscrn13", 0, [
                [0, "xfn_vscrn13"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 0],
                [9, "rt_err_i64_msg"],
                [70, 11, 0],
                [4, 0, 999999999],
                [3, 11, 328, 0],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "non-user-callable runtime routine: rt_err_i64_msg"
        ],
        [
            "vscr-neg-f64-fma-rdx-tc",
            True,
            xav_pol_dump("xfn_vscrn14", 0, [
                [0, "xfn_vscrn14"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 7],
                [4, 6, 7],
                [70, 2, 0],
                [9, "rt_b_f64_fma"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "thread-context pointer passed in rdx to rt_b_f64_fma"
        ],
        [
            "vscr-neg-f32-fma-rdx-fp",
            True,
            xav_pol_dump("xfn_vscrn15", 0, [
                [0, "xfn_vscrn15"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 7],
                [4, 6, 7],
                [14, 2, 5, -16],
                [9, "rt_b_f32_fma"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "frame pointer passed in rdx to rt_b_f32_fma"
        ]
    ]

# Negative soundness regressions for raw-return GC-root forgery, Tier A pal/lib wildcards, strict-unpriv
# capability bypasses (`secret_slot_random`, `make_pid`, `rt_clo_pal_*`), and raw pointers into `rt_b_map_*_raw`.
# local
def xav_pol_neg_r360_cases() -> list[Any]:
    return [
        [
            "r360-neg-i64-bit-raw-gc-forge",
            None,
            xav_pol_dump("xfn_r360n1", 1, [
                [0, "xfn_r360n1"],
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [20, 7],
                [4, 7, 16],
                [9, "rt_b_i64_bit_raw"],
                [3, 5, -16, 0],
                [4, 7, 7],
                [9, "rt_b_str"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "r360-neg-cmp-gc-forge",
            None,
            xav_pol_dump("xfn_r360n2", 1, [
                [0, "xfn_r360n2"],
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [20, 7],
                [4, 7, 8],
                [4, 6, 16],
                [9, "rt_cmp"],
                [3, 5, -16, 0],
                [4, 7, 7],
                [9, "rt_b_str"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "r360-neg-f64-unbox-gc-forge",
            None,
            xav_pol_dump("xfn_r360n3", 1, [
                [0, "xfn_r360n3"],
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [20, 7],
                [4, 7, 8],
                [9, "rt_f64_unbox"],
                [3, 5, -16, 0],
                [4, 7, 7],
                [9, "rt_b_str"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "r360-neg-arena-enter-gc-forge",
            None,
            xav_pol_dump("xfn_r360n4", 1, [
                [0, "xfn_r360n4"],
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [20, 7],
                [9, "rt_arena_enter"],
                [3, 5, -16, 0],
                [4, 7, 7],
                [9, "rt_b_str"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "r360-neg-strict-secret-slot-random",
            True,
            xav_pol_dump("xfn_r360n5", 0, [
                [0, "xfn_r360n5"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 256],
                [9, "rt_b_secret_slot_random"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_b_secret_slot_random"
        ],
        [
            "r360-neg-strict-make-pid",
            True,
            xav_pol_dump("xfn_r360n6", 0, [
                [0, "xfn_r360n6"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 8],
                [9, "rt_b_make_pid"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_b_make_pid"
        ],
        [
            "r360-neg-strict-clo-pal-mmap",
            True,
            xav_pol_dump("xfn_r360n7", 0, [
                [0, "xfn_r360n7"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [15, 0, "rt_clo_pal_mmap"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "forbidden lea-rip of effectful builtin closure under --strict-unpriv: rt_clo_pal_mmap"
        ],
        [
            "r360-neg-tiera-fbip-lib",
            None,
            xav_pol_dump("xfn_r360n8", 0, [
                [0, "xfn_r360n8"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 0],
                [9, "rt_fbip_lib_init"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "non-user-callable runtime routine: rt_fbip_lib_init"
        ],
        [
            "r360-neg-raw-map-get-raw",
            None,
            xav_pol_dump("xfn_r360n9", 0, [
                [0, "xfn_r360n9"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [4, 7, 4098],
                [4, 6, 7],
                [9, "rt_b_map_get_raw"],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            "raw/unboxed value passed in rdi to rt_b_map_get_raw"
        ],
        [
            "r956-neg-bt-clob-dead-je",
            None,
            xav_pol_fns_dump([
                ["xfn_r956c", 0, 0, True, [[0, "xfn_r956c"], [4, 2, 99], [4, 0, 7], [21]]],
                [
                    "xfn_r956a",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_r956a"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 8],
                        [9, "xfn_r956c"],
                        [4, 7, 15],
                        [4, 6, 3],
                        [263, 7, 6],
                        [4, 2, 0],
                        [5, "e", ".Lb"],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21],
                        [0, ".Lb"],
                        [4, 0, 15],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ]),
            "condition code 'e' reads non-CF flag after bt-rr (op 263)"
        ],
        [
            "r956-neg-bt-clob-dead-cmove",
            None,
            xav_pol_fns_dump([
                ["xfn_r956c2", 0, 0, True, [[0, "xfn_r956c2"], [4, 2, 99], [4, 0, 7], [21]]],
                [
                    "xfn_r956b",
                    0,
                    80,
                    True,
                    [
                        [0, "xfn_r956b"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 8],
                        [9, "xfn_r956c2"],
                        [4, 7, 15],
                        [4, 6, 3],
                        [263, 7, 6],
                        [4, 2, 0],
                        [76, "e", 0, 7],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ]),
            "condition code 'e' reads non-CF flag after bt-rr (op 263)"
        ]
    ]

# Execute the complete Phase V1/V2 MIR soundness policy self-test suite (rslots/ubnd units, positives, negatives and
# the 160-seed adversarial fuzzer). Positive ACR cases use public entries; negative ACR cases use internal entries.
def xav_run_v1_policy_tests(rt_a: list[Any]):
    rt_b = xav_make_rt_tables_opts(True)
    poss = xav_pol_acr_pos(xav_pol_acr_public(), append(
        xav_pol_pos_cases(),
        append(
            xav_pol_pos_v2_cases(),
            append(
                xav_pol_pos_v3_cases(),
                append(
                    xav_pol_pos_arity_cases(),
                    append(
                        xav_pol_pos_clo_cases(),
                        append(
                            append(
                                xav_pol_pos_s1_cases(),
                                append(
                                    xav_pol_pos_s1_nhr_slot_cases(),
                                    append(
                                        xav_pol_pos_s1_nhr_dead_cases(),
                                        append(xav_pol_pos_s1_nhr_scope_cases(), xav_pol_pos_s1_nhr_fphdr_cases())
                                    )
                                )
                            ),
                            append(
                                xav_pol_pos_jtbl_copy_cases(),
                                append(
                                    xav_pol_pos_isr_cases(),
                                    append(
                                        append(xav_pol_pos_tsv_all(), xav_pol_pos_fp3_cases()),
                                        append(
                                            append(xav_pol_pos_bsx_cases(), xav_pol_pos_link_cases()),
                                            append(xav_pol_pos_vscr_cases(), xav_pol_pos_vscr_ext_cases())
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    ))
    negs = xav_pol_acr_neg(xav_pol_acr_internal(), append(
        xav_pol_neg_jtbl_cases(),
        append(
            xav_pol_neg_call_cases(),
            append(
                xav_pol_neg_v2_jtbl_cases(),
                append(
                    xav_pol_neg_v2_policy_cases(),
                    append(
                        xav_pol_neg_v3_cases(),
                        append(
                            xav_pol_neg_arity_cases(),
                            append(
                                xav_pol_neg_clo_cases(),
                                append(
                                    xav_pol_neg_s1_frame_cases(),
                                    append(
                                        append(
                                            xav_pol_neg_s1_nhr_cases(),
                                            append(
                                                xav_pol_neg_s1_nhr_join_cases(),
                                                append(
                                                    xav_pol_neg_s1_nhr_slot_cases(),
                                                    append(
                                                        xav_pol_neg_s1_nhr_slot2_cases(),
                                                        append(
                                                            xav_pol_neg_s1_nhr_dead_cases(),
                                                            append(
                                                                xav_pol_neg_s1_nhr_dead2_cases(),
                                                                append(
                                                                    xav_pol_neg_s1_nhr_scope_cases(),
                                                                    append(
                                                                        xav_pol_neg_s1_nhr_lane_slot_cases(),
                                                                        append(xav_pol_neg_s1_nhr_fphdr_cases(), xav_pol_neg_s1_nhr_cmp_cases())
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        ),
                                        append(
                                            xav_pol_neg_s1_ipra_cases(),
                                            append(
                                                xav_pol_neg_s1_r2_cases(),
                                                append(
                                                    xav_pol_neg_isr_cases(),
                                                    append(
                                                        append(xav_pol_neg_tsv_all(), append(xav_pol_neg_fp3_cases(), xav_pol_neg_fp3b_cases())),
                                                        append(
                                                            xav_pol_neg_bsx_cases(),
                                                            append(
                                                                append(xav_pol_neg_link_cases_a(), xav_pol_neg_link_cases_b()),
                                                                append(
                                                                    xav_pol_neg_link_adr_cases(),
                                                                    append(
                                                                        xav_pol_neg_vscr_cases(),
                                                                        append(
                                                                            xav_pol_neg_vscr_ext_cases(),
                                                                            append(xav_pol_neg_r191_low4_cases(), xav_pol_neg_r360_cases())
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
    ))
    oku, erru = xav_run_rslots_ubnd_unit_tests(rt_a)
    if (oku is None):
        return (None, 0, 0, erru)
    else:
        okv, errv = xav_run_vscr_unit_tests()
        if (okv is None):
            return (None, 0, 0, errv)
        else:
            okp, np, errp = xav_run_pol_pos_loop(poss, rt_a, rt_b, 0)
            if (okp is None):
                return (None, 0, 0, errp)
            else:
                okn, nn, errn = xav_run_pol_neg_loop(negs, rt_a, rt_b, 0)
                if (okn is None):
                    return (None, np, nn, errn)
                else:
                    okf, nf, errf = xav_pol_fuzz_loop(0, 20261206, rt_a, rt_b)
                    if (okf is None):
                        return (None, np, al_wrap((nn + nf)), errf)
                    else:
                        return (True, np, al_wrap((nn + nf)), None)

