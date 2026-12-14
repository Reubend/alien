# [Alien pure view (python) | 43 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Helper for AIR negative MIR cases carrying explicit 6th-element jump-table target metadata.
# macro
def xav_amir_neg_jtbl(name, fn_lbl, meta_ngc, noguard, jtbls, *insts):
    return [sym("cons"), name, [sym("list"), [sym("quote"), sym("xa-air-mir-dump")], "neg", None, None, [sym("list"), [sym("list"), fn_lbl, meta_ngc, 80, noguard, [sym("list"), *insts], jtbls]]]]

# Helper for AIR negative MIR cases assembled from instruction segments (lists of instructions, such as
# xav-amir-catch-enter-seq), concatenated in order into one function like xav-amir-neg.
# macro
def xav_amir_neg_segs(name, fn_lbl, meta_ngc, noguard, *segs):
    return [sym("cons"), name, [sym("list"), [sym("quote"), sym("xa-air-mir-dump")], "neg", None, None, [sym("list"), [sym("list"), fn_lbl, meta_ngc, 80, noguard, [sym("xav-amir-cat-segs"), [sym("list"), *segs], None]]]]]

# Concatenate the instruction lists `segs` in order (onto the reversed prefix `acc`).
def xav_amir_cat_segs(segs: list[Any], acc: list[Any]) -> list[Any]:
    if (segs is None):
        return reverse(acc)
    else:
        return xav_amir_cat_segs(tail(segs), xav_rev_append(head(segs), acc))

# The compiled h.catch.enter sequence through rax/rcx/rdx: test gs:[208], take `ctop + 32` on a non-empty chain
# (depth-checked against gs:[0] + 63392) or gs:[0] + 8704 on an empty one, fill the record with the handler local
# label `h` and install it; `l1` and `l2` name its two internal local labels.
def xav_amir_catch_enter_seq(h, l1, l2) -> list[Any]:
    return [
        [70, 1, 208],
        [10, 1, 0],
        [5, "e", l1],
        [14, 2, 1, 32],
        [70, 0, 0],
        [11, 0, 63392],
        [22, 2, 0],
        [5, "ae", "rt_err_catch_depth"],
        [7, l2],
        [0, l1],
        [70, 2, 0],
        [11, 2, 8704],
        [0, l2],
        [3, 2, 0, 1],
        [3, 2, 8, 5],
        [3, 2, 16, 4],
        [15, 0, h],
        [3, 2, 24, 0],
        [71, 208, 2]
    ]

# The compiled h.catch.exit sequence: gs:[208] := the innermost record's prev link.
def xav_amir_catch_exit_seq() -> list[Any]:
    return [[70, 11, 208], [2, 11, 11, 0], [71, 208, 11]]

# The compiled multi-value h.catch-ret unwind tail delivering `k` values (xav-amir-catch-ret-tail-p).
def xav_amir_catch_ret_tail_seq(k) -> list[Any]:
    return [
        [4, 11, k],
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
    ]

# The compiled multi-value h.catch-ret arena-unwind block (xav-amir-catch-arena-unwind-p).
def xav_amir_catch_arena_seq() -> list[Any]:
    return [
        [18, 7],
        [18, 2],
        [18, 1],
        [18, 8],
        [18, 9],
        [1, 10, 4],
        [31, 4, -16],
        [18, 10],
        [12, 4, 8],
        [2, 7, 9, 8],
        [1, 6, 9],
        [9, "rt_arena_unwind_to"],
        [11, 4, 8],
        [19, 10],
        [1, 4, 10],
        [19, 9],
        [19, 8],
        [19, 1],
        [19, 2],
        [19, 7]
    ]

# Negative suite group 01, suite entries 1-13 (section A: AIR-H/AIR-L CFG, SSA dominance and Rule P1 fault injections), in original order.
# local
def xav_air_neg_group_01() -> list[Any]:
    return [
        cons(
            "air-neg-missing-term",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("v0"), sym("i64")], [sym("l.val.bits"), sym("x")]]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-mid-block-term",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("ret"), sym("x")],
                        [sym("="), [sym("v0"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-bad-jump-target",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("jump"), sym("nonexistent_blk")]]
                ]
            ]
        ),
        cons(
            "air-neg-bad-br-target",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("c"), sym("b1")], [sym("l.eq"), [sym("i"), 1], [sym("i"), 1]]],
                        [sym("br"), sym("c"), sym("ok_blk"), sym("missing_else")]
                    ],
                    [sym("block"), sym("ok_blk"), None, [sym("ret"), sym("x")]]
                ]
            ]
        ),
        cons(
            "air-neg-bad-block-arity",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("jump"), sym("join"), sym("x"), sym("x")]
                    ],
                    [sym("block"), sym("join"), [[sym("y"), sym("val")]], [sym("ret"), sym("y")]]
                ]
            ]
        ),
        cons(
            "air-neg-dup-ssa-def",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("v0"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [sym("="), [sym("v0"), sym("i64")], [sym("l.add"), sym("v0"), [sym("i"), 1]]],
                        [sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-undef-ssa-use",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("v0"), sym("i64")], [sym("l.add"), sym("ghost_var"), [sym("i"), 1]]],
                        [sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-non-dom-use",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("c"), sym("b1")], [sym("l.eq"), [sym("i"), 1], [sym("i"), 1]]],
                        [sym("br"), sym("c"), sym("left"), sym("right")]
                    ],
                    [
                        sym("block"),
                        sym("left"),
                        None,
                        [sym("="), [sym("lv"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [sym("jump"), sym("merge")]
                    ],
                    [sym("block"), sym("right"), None, [sym("jump"), sym("merge")]],
                    [
                        sym("block"),
                        sym("merge"),
                        None,
                        [sym("="), [sym("bad"), sym("i64")], [sym("l.add"), sym("lv"), [sym("i"), 1]]],
                        [sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-p1-ptr-across-safepoint",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-p1-untagged-alloc",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.alloc"), [sym("i"), 24], [sym("i"), 0]]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-p1-ptr-passed-to-call",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("="), [sym("r"), sym("val")], [sym("call.rt"), [sym("sym"), sym("rt_b_print")], sym("p")]],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-p1-ptr-tailcall",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("tailcall.rt"), [sym("sym"), sym("rt_b_print")], sym("p")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-p1-lying-callee-attrs",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("g"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("c"), sym("val")], [sym("h.cons"), sym("x"), sym("x")]],
                        [sym("ret"), sym("c")]
                    ]
                ],
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("="), [sym("r"), sym("val")], [sym("call"), [sym("sym"), sym("g")], sym("x")]],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        )
    ]

# Negative suite group 02, suite entries 14-34 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
# local
def xav_air_neg_group_02() -> list[Any]:
    return [
        xav_amir_neg("air-mir-neg-fallthrough-eof", "xfn_aneg12", 0, True, [0, "xfn_aneg12"], [4, 0, 8]),
        xav_amir_neg(
            "air-mir-neg-bad-jmp-target",
            "xfn_aneg13",
            0,
            True,
            [0, "xfn_aneg13"],
            [7, 9999],
            [21]
        ),
        xav_amir_neg("air-mir-neg-missing-guard", "xfn_aneg14", 0, None, [0, "xfn_aneg14"], [4, 0, 8], [21]),
        xav_amir_neg(
            "air-mir-neg-stack-merge",
            "xfn_aneg15",
            0,
            True,
            [0, "xfn_aneg15"],
            [10, 7, 0],
            [5, "e", 1],
            [18, 0],
            [0, 1],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r1-raw-gc-slot",
            "xfn_aneg16",
            2,
            True,
            [0, "xfn_aneg16"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [92, 0, 7],
            [93, 0, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r1-raw-root-reg",
            "xfn_aneg17",
            1,
            True,
            [0, "xfn_aneg17"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [18, 3],
            [12, 4, 64],
            [140, "e", 3],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r2-float-in-gc",
            "xfn_aneg18",
            2,
            True,
            [0, "xfn_aneg18"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [92, 0, 7],
            [96, 5, -24, 0],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r3-dirty-rbx",
            "xfn_aneg19",
            1,
            True,
            [0, "xfn_aneg19"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [18, 3],
            [12, 4, 64],
            [4, 3, 16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r3-write-retaddr",
            "xfn_aneg20",
            1,
            True,
            [0, "xfn_aneg20"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [18, 3],
            [12, 4, 64],
            [4, 0, 0],
            [3, 5, 8, 0],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r4-unframed-gc",
            "xfn_aneg21",
            0,
            True,
            [0, "xfn_aneg21"],
            [12, 4, 8],
            [9, "rt_b_cons"],
            [11, 4, 8],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r4-nslots-oob",
            "xfn_aneg22",
            40,
            True,
            [0, "xfn_aneg22"],
            [18, 5],
            [1, 5, 4],
            [20, 40],
            [18, 3],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-launder-shr8-sub8",
            "xfn_aneg23",
            2,
            True,
            [0, "xfn_aneg23"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [2, 0, 7, 0],
            [35, 0, 8],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-launder-nil-imul",
            "xfn_aneg24",
            2,
            True,
            [0, "xfn_aneg24"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 7],
            [4, 11, 2],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-launder-or-fx-nil",
            "xfn_aneg24b",
            2,
            True,
            [0, "xfn_aneg24b"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 8],
            [4, 1, 7],
            [25, 0, 1],
            [4, 11, 1],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-launder-lea-fx-disp",
            "xfn_aneg24c",
            2,
            True,
            [0, "xfn_aneg24c"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 8],
            [14, 0, 0, 3],
            [4, 11, 1],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-clobber-spoof", "xfn_aneg25", 1, True, [["xjtbl_0", "xjta_0"]], [0, "xfn_aneg25"], [18, 5], [1, 5, 4], [20, 1], [18, 3], [12, 4, 64], [4, 0, 0], [15, 11, "xjtbl_0"], [44, 11, 11, 0], [4, 11, 12345], [60, 11], [0, "xjta_0"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg(
            "air-mir-neg-fx-guard-self-fallthrough",
            "xfn_aneg26",
            2,
            True,
            [0, "xfn_aneg26"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 7],
            [1, 11, 0],
            [31, 11, 7],
            [28, 11, 11],
            [5, "ne", 1],
            [0, 1],
            [4, 11, 2],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r1-atomic-gc-slot",
            "xfn_aneg27",
            2,
            True,
            [0, "xfn_aneg27"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 1],
            [72, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-hdr-mask-rbp-launder",
            "xfn_aneg28",
            2,
            True,
            [0, "xfn_aneg28"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [2, 0, 5, -1],
            [35, 0, 8],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-nongc-call-clobbers-r12b",
            "xfn_aneg29",
            2,
            True,
            [0, "xfn_aneg29"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [14, 10, 12, 16],
            [9, "rt_b_equal"],
            [1, 12, 10],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-nongc-call-clobbers-amask",
            "xfn_aneg30",
            2,
            True,
            [0, "xfn_aneg30"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 10, 12],
            [9, "rt_b_equal"],
            [11, 10, 1],
            [3, 5, -24, 10],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        )
    ]

# Negative suite group 03, suite entries 35-53 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
# local
def xav_air_neg_group_03() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-call-clobbered-rcx-gc-slot",
            "xfn_aneg31",
            2,
            True,
            [0, "xfn_aneg31"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [9, "rt_b_cons"],
            [3, 5, -24, 1],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-lea-neg-r12-rewind",
            "xfn_aneg32",
            2,
            True,
            [0, "xfn_aneg32"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [14, 10, 12, -4096],
            [14, 12, 10, 8],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r5-8-add-rsp-smash",
            "xfn_aneg33",
            2,
            True,
            [0, "xfn_aneg33"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [11, 4, 88],
            [20, 999999],
            [12, 4, 80],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r5-9-corrupt-gc-ptr",
            "xfn_aneg34",
            2,
            True,
            [0, "xfn_aneg34"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 0],
            [11, 0, 1],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r5-9-codeptr-gc",
            "xfn_aneg35",
            2,
            True,
            [0, "xfn_aneg35"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [15, 0, "xfn_aneg35"],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-h1-epilogue-add-rsp-rbp",
            "xfn_aneg36",
            1,
            True,
            [0, "xfn_aneg36"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [18, 3],
            [12, 4, 64],
            [2, 3, 5, -16],
            [1, 4, 5],
            [11, 4, 8],
            [18, 0],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-h1-preframe-pop-rbp",
            "xfn_aneg37",
            0,
            True,
            [0, "xfn_aneg37"],
            [18, 5],
            [19, 0],
            [18, 0],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-h3-and-ri-tag-forge",
            "xfn_aneg38",
            2,
            True,
            [0, "xfn_aneg38"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 7],
            [31, 0, 1],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-h3-not-r-tag-forge",
            "xfn_aneg39",
            2,
            True,
            [0, "xfn_aneg39"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 8],
            [62, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-h3-neg-nil-tag-forge",
            "xfn_aneg40",
            2,
            True,
            [0, "xfn_aneg40"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 7],
            [61, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-h3-lea-sib-nil-forge",
            "xfn_aneg41",
            2,
            True,
            [0, "xfn_aneg41"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 7],
            [148, 0, 0, 0, 0, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-m2-xstr-code-lbl",
            "xfn_aneg42",
            2,
            True,
            [0, "xfn_aneg42"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [0, "xstr_mir_code"],
            [15, 0, "xstr_mir_code"],
            [11, 0, 2],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-count-covers-uninit",
            "xfn_aneg43",
            4,
            True,
            [0, "xfn_aneg43"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 16],
            [142, 5, -8, 4],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-count-covers-stale",
            "xfn_aneg44",
            4,
            True,
            [0, "xfn_aneg44"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 16],
            [4, 0, 8],
            [3, 5, -40, 0],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [142, 5, -8, 4],
            [9, "rt_b_cons"],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-count-below-roots",
            "xfn_aneg45",
            4,
            True,
            [0, "xfn_aneg45"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 16],
            [142, 5, -8, 2],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-live-slot-uncounted",
            "xfn_aneg46",
            4,
            True,
            [0, "xfn_aneg46"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 16],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [3, 5, -40, 0],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [2, 0, 5, -40],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-read-never-written",
            "xfn_aneg47",
            4,
            True,
            [0, "xfn_aneg47"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 16],
            [2, 0, 5, -40],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-merge-raw-in-scanned-slot",
            "xfn_aneg48",
            4,
            True,
            [0, "xfn_aneg48"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 16],
            [142, 5, -40, 7],
            [10, 7, 0],
            [5, "e", 1],
            [142, 5, -8, 4],
            [0, 1],
            [4, 0, 1],
            [3, 5, -40, 0],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-staged-outside-window",
            "xfn_aneg49",
            4,
            True,
            [0, "xfn_aneg49"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 16],
            [142, 5, -40, 7],
            [14, 6, 5, -40],
            [4, 7, 1],
            [9, "rt_b_list"],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        )
    ]

# Negative suite group 04, suite entries 54-68 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
# local
def xav_air_neg_group_04() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-gcd-count-above-limit",
            "xfn_aneg50",
            60,
            True,
            [0, "xfn_aneg50"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 512],
            [142, 5, -8, 55],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-stale-movss-launder",
            "xfn_aneg51",
            4,
            True,
            [0, "xfn_aneg51"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 16],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [3, 5, -40, 0],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [92, 0, 0],
            [115, 5, -40, 0],
            [2, 0, 5, -40],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-unaligned-movsd-stale",
            "xfn_aneg52",
            5,
            True,
            [0, "xfn_aneg52"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 16],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [3, 5, -48, 0],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [92, 0, 0],
            [96, 5, -44, 0],
            [2, 0, 5, -48],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-partial-gpr-below-window",
            "xfn_aneg53",
            5,
            True,
            [0, "xfn_aneg53"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 16],
            [4, 0, 8],
            [3, 5, -40, 0],
            [3, 5, -48, 0],
            [142, 5, -8, 4],
            [4, 1, 12345],
            [136, 5, -48, 1],
            [142, 5, -8, 5],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [4, 0, 7],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        cons(
            "air-neg-catch-nonhandler",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("h.catch.enter"), [sym("blk"), sym("hnd")]],
                        [sym("h.catch.exit")],
                        [sym("ret"), sym("x")]
                    ],
                    [sym("block"), sym("hnd"), [[sym("y"), sym("val")]], [sym("ret"), sym("y")]]
                ]
            ]
        ),
        cons(
            "air-neg-catch-ptr-param",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("h.catch.enter"), [sym("blk"), sym("hnd")]],
                        [sym("h.catch.exit")],
                        [sym("ret"), sym("x")]
                    ],
                    [
                        sym("block"),
                        sym("hnd"),
                        [[sym("p"), sym("ptr")]],
                        [sym("attrs"), sym("handler")],
                        [sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-untag-rbp-launder",
            "xfn_aneg55",
            2,
            True,
            [0, "xfn_aneg55"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [14, 11, 5, -1],
            [2, 0, 11, 0],
            [35, 0, 8],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-untag-raw-launder",
            "xfn_aneg56",
            2,
            True,
            [0, "xfn_aneg56"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 11, 12345],
            [11, 11, -5],
            [2, 0, 11, 0],
            [35, 0, 8],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-untag-fx-launder",
            "xfn_aneg57",
            2,
            True,
            [0, "xfn_aneg57"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 11, 16],
            [11, 11, -5],
            [2, 0, 11, 0],
            [35, 0, 8],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-untag-rbp-copy",
            "xfn_aneg58",
            2,
            True,
            [0, "xfn_aneg58"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 11, 5],
            [14, 11, 11, -1],
            [2, 0, 11, 0],
            [35, 0, 8],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-untag-r13-copy",
            "xfn_aneg59",
            2,
            True,
            [0, "xfn_aneg59"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 11, 13],
            [11, 11, -5],
            [2, 0, 11, 0],
            [35, 0, 8],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-rbp-write-fallthrough",
            "xfn_aneg60",
            3,
            True,
            [0, "xfn_aneg60"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [70, 9, 208],
            [10, 9, 0],
            [5, "e", "rt_unwind_return"],
            [2, 5, 9, 8],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-rbp-write-no-catch-prov",
            "xfn_aneg61",
            3,
            True,
            [0, "xfn_aneg61"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [4, 9, 0],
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
        ),
        xav_amir_neg(
            "air-mir-neg-n22-rbp-write-r9-clobbered",
            "xfn_aneg62",
            3,
            True,
            [0, "xfn_aneg62"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [70, 9, 208],
            [10, 9, 0],
            [5, "e", "rt_unwind_return"],
            [4, 9, 123],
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
        ),
        xav_amir_neg(
            "air-mir-neg-n22-rbp-write-bad-merge",
            "xfn_aneg63",
            3,
            True,
            [0, "xfn_aneg63"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [10, 7, 0],
            [5, "e", ".Ln22_bad"],
            [70, 9, 208],
            [10, 9, 0],
            [5, "e", "rt_unwind_return"],
            [7, ".Ln22_join"],
            [0, ".Ln22_bad"],
            [4, 9, 0],
            [0, ".Ln22_join"],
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
        )
    ]

# Negative suite group 05, suite entries 69-80 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
# local
def xav_air_neg_group_05() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-n22-tail-missing-jmp",
            "xfn_aneg64",
            3,
            True,
            [0, "xfn_aneg64"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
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
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-arena-and-rsp-no-prov",
            "xfn_aneg65",
            3,
            True,
            [0, "xfn_aneg65"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [4, 9, 0],
            [18, 7],
            [18, 2],
            [18, 1],
            [18, 8],
            [18, 9],
            [1, 10, 4],
            [31, 4, -16],
            [18, 10],
            [12, 4, 8],
            [2, 7, 9, 8],
            [1, 6, 9],
            [9, "rt_arena_unwind_to"],
            [11, 4, 8],
            [19, 10],
            [1, 4, 10],
            [19, 9],
            [19, 8],
            [19, 1],
            [19, 2],
            [19, 7],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-arena-wrong-callee",
            "xfn_aneg66",
            3,
            True,
            [0, "xfn_aneg66"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [70, 9, 208],
            [10, 9, 0],
            [5, "e", "rt_unwind_return"],
            [18, 7],
            [18, 2],
            [18, 1],
            [18, 8],
            [18, 9],
            [1, 10, 4],
            [31, 4, -16],
            [18, 10],
            [12, 4, 8],
            [2, 7, 9, 8],
            [1, 6, 9],
            [9, "rt_b_cons"],
            [11, 4, 8],
            [19, 10],
            [1, 4, 10],
            [19, 9],
            [19, 8],
            [19, 1],
            [19, 2],
            [19, 7],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-mv-recv-unguarded-rdx",
            "xfn_aneg67",
            3,
            True,
            [0, "xfn_aneg67"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [70, 1, 208],
            [10, 1, 0],
            [5, "e", ".Lc58"],
            [14, 2, 1, 32],
            [70, 0, 0],
            [11, 0, 63392],
            [22, 2, 0],
            [5, "ae", "rt_err_catch_depth"],
            [7, ".Ld58"],
            [0, ".Lc58"],
            [70, 2, 0],
            [11, 2, 8704],
            [0, ".Ld58"],
            [3, 2, 0, 1],
            [3, 2, 8, 5],
            [3, 2, 16, 4],
            [15, 0, ".Lh58"],
            [3, 2, 24, 0],
            [71, 208, 2],
            [9, "rt_b_cons"],
            [70, 11, 208],
            [2, 11, 11, 0],
            [71, 208, 11],
            [7, ".Lend58"],
            [0, ".Lh58"],
            [1, 3, 2],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [0, ".Lend58"],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-mv-cmov-raw-launder",
            "xfn_aneg68",
            3,
            True,
            [0, "xfn_aneg68"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [70, 1, 208],
            [10, 1, 0],
            [5, "e", ".Lc59"],
            [14, 2, 1, 32],
            [70, 0, 0],
            [11, 0, 63392],
            [22, 2, 0],
            [5, "ae", "rt_err_catch_depth"],
            [7, ".Ld59"],
            [0, ".Lc59"],
            [70, 2, 0],
            [11, 2, 8704],
            [0, ".Ld59"],
            [3, 2, 0, 1],
            [3, 2, 8, 5],
            [3, 2, 16, 4],
            [15, 0, ".Lh59"],
            [3, 2, 24, 0],
            [71, 208, 2],
            [9, "rt_b_cons"],
            [70, 11, 208],
            [2, 11, 11, 0],
            [71, 208, 11],
            [7, ".Lend59"],
            [0, ".Lh59"],
            [70, 11, 224],
            [22, 11, 4],
            [5, "ne", ".Lend59"],
            [70, 11, 216],
            [4, 2, 1],
            [4, 0, 7],
            [10, 11, 1],
            [76, "le", 2, 0],
            [1, 3, 2],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [0, ".Lend59"],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-own-arm-raw", "xfn_aneg69", 2, True, [["xjtbl_3", "xjtd_1", "xjta_2"], ["xjtbl_6", "xjtd_4", "xjta_5"]], [0, "xfn_aneg69"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 0], [15, 11, "xjtbl_3"], [44, 11, 11, 0], [60, 11], [0, "xjtd_1"], [7, ".Lj69"], [0, "xjta_2"], [7, ".Lj69"], [0, ".Lj69"], [4, 0, 13], [4, 1, 0], [15, 11, "xjtbl_6"], [44, 11, 11, 1], [60, 11], [0, "xjtd_4"], [7, ".Le69"], [0, "xjta_5"], [3, 5, -24, 0], [9, "rt_b_cons"], [7, ".Le69"], [0, ".Le69"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-alias-raw", "xfn_aneg70", 2, True, [["xjtbl_4", "xjtd_2", "xjta_3", "xjta_b_1"]], [0, "xfn_aneg70"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 0], [15, 11, "xjtbl_4"], [44, 11, 11, 0], [4, 0, 13], [60, 11], [0, "xjtd_2"], [7, ".Le70"], [0, "xjta_3"], [7, ".Le70"], [0, "xjta_b_1"], [3, 5, -24, 0], [9, "rt_b_cons"], [7, ".Le70"], [0, ".Le70"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        cons(
            "air-mir-neg-cond-tail-framed",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    ["xfn_actgt71", 0, 80, True, [[0, "xfn_actgt71"], [4, 0, 8], [21]]],
                    [
                        "xfn_aneg71",
                        3,
                        80,
                        True,
                        [
                            [0, "xfn_aneg71"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 3],
                            [18, 3],
                            [18, 14],
                            [18, 15],
                            [13, 7, 7],
                            [5, "e", "xfn_actgt71"],
                            [2, 15, 5, -32],
                            [2, 14, 5, -24],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-neg-cond-tail-rbp-saved",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    ["xfn_actgt72", 0, 80, True, [[0, "xfn_actgt72"], [4, 0, 8], [21]]],
                    [
                        "xfn_aneg72",
                        0,
                        80,
                        True,
                        [[0, "xfn_aneg72"], [18, 5], [13, 7, 7], [5, "e", "xfn_actgt72"], [19, 5], [4, 0, 8], [21]]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-neg-cond-tail-dirty-rbx",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    ["xfn_actgt73", 0, 80, True, [[0, "xfn_actgt73"], [4, 0, 8], [21]]],
                    [
                        "xfn_aneg73",
                        1,
                        80,
                        True,
                        [
                            [0, "xfn_aneg73"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [18, 3],
                            [12, 4, 64],
                            [4, 3, 16],
                            [1, 4, 5],
                            [19, 5],
                            [13, 7, 7],
                            [5, "e", "xfn_actgt73"],
                            [4, 0, 8],
                            [21]
                        ]
                    ]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-cond-tail-not-entry",
            "xfn_aneg74",
            0,
            True,
            [0, "xfn_aneg74"],
            [13, 7, 7],
            [5, "e", "xfn_nowhere74"],
            [4, 0, 8],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-funcall-mv-unclamped-rdx",
            "xfn_aneg75",
            4,
            True,
            [0, "xfn_aneg75"],
            [18, 5],
            [1, 5, 4],
            [20, 4],
            [18, 3],
            [18, 14],
            [18, 15],
            [20, 7],
            [4, 7, 1],
            [14, 6, 5, -40],
            [9, "rt_b_funcall"],
            [3, 5, -40, 2],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        )
    ]

# Negative suite group 06, suite entries 81-97 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
# local
def xav_air_neg_group_06() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-r203-rbp0-launder",
            "xfn_aneg76",
            2,
            True,
            [0, "xfn_aneg76"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [2, 11, 5, 0],
            [14, 11, 11, -1],
            [2, 0, 11, 0],
            [35, 0, 8],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-tls16-launder",
            "xfn_aneg77",
            2,
            True,
            [0, "xfn_aneg77"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [70, 11, 16],
            [14, 11, 11, -1],
            [2, 0, 11, 0],
            [35, 0, 8],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-uninit-launder",
            "xfn_aneg78",
            2,
            True,
            [0, "xfn_aneg78"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [2, 11, 5, -40],
            [14, 11, 11, -1],
            [2, 0, 11, 0],
            [35, 0, 8],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-hdr-word-launder",
            "xfn_aneg79",
            2,
            True,
            [0, "xfn_aneg79"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [2, 0, 7, -5],
            [14, 11, 0, -1],
            [2, 0, 11, 0],
            [35, 0, 8],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-retaddr-gc-slot",
            "xfn_aneg80",
            2,
            True,
            [0, "xfn_aneg80"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [2, 0, 5, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-sib-frame-retaddr",
            "xfn_aneg81",
            2,
            True,
            [0, "xfn_aneg81"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 1, 1],
            [44, 0, 5, 1],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-hdr-gc-slot",
            "xfn_aneg82",
            2,
            True,
            [0, "xfn_aneg82"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [2, 0, 7, -5],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-pop-uninit",
            "xfn_aneg83",
            2,
            True,
            [0, "xfn_aneg83"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [19, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-shape-bigint-opcode",
            "xfn_aneg84",
            0,
            True,
            [0, "xfn_aneg84"],
            [99999999999999999999999999999999, 1],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-shape-bigint-meta-ngc",
            "xfn_aneg85",
            99999999999999999999999999999999,
            True,
            [0, "xfn_aneg85"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 7, 8],
            [4, 6, 7],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-jtbl-nometa-unnumbered-arm",
            "xfn_aneg86",
            2,
            True,
            [0, "xfn_aneg86"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 13],
            [15, 11, "xjtbl_3"],
            [44, 11, 11, 0],
            [60, 11],
            [0, "xjta_2"],
            [7, ".Le86"],
            [0, "xjta_5"],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [7, ".Le86"],
            [0, ".Le86"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-jtbl-nometa-cross-table",
            "xfn_aneg87",
            2,
            True,
            [0, "xfn_aneg87"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 13],
            [15, 11, "xjtbl_3"],
            [44, 11, 11, 0],
            [60, 11],
            [0, "xjta_2"],
            [7, ".Lj87"],
            [0, ".Lj87"],
            [4, 0, 8],
            [15, 11, "xjtbl_6"],
            [44, 11, 11, 0],
            [60, 11],
            [0, "xjta_5"],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [7, ".Le87"],
            [0, ".Le87"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-meta-unaccounted-arm", "xfn_aneg88", 2, True, [["xjtbl_3", "xjta_2"]], [0, "xfn_aneg88"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 13], [15, 11, "xjtbl_3"], [44, 11, 11, 0], [60, 11], [0, "xjta_2"], [7, ".Le88"], [0, "xjta_5"], [3, 5, -24, 0], [9, "rt_b_cons"], [7, ".Le88"], [0, ".Le88"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-meta-missing-table", "xfn_aneg89", 2, True, None, [0, "xfn_aneg89"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 8], [15, 11, "xjtbl_3"], [44, 11, 11, 0], [60, 11], [0, "xjta_2"], [7, ".Le89"], [0, ".Le89"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-meta-unreached-table", "xfn_aneg90", 2, True, [["xjtbl_3", "xjta_2"], ["xjtbl_99", "xjta_5"]], [0, "xfn_aneg90"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 13], [15, 11, "xjtbl_3"], [44, 11, 11, 0], [60, 11], [0, "xjta_2"], [7, ".Le90"], [0, "xjta_5"], [3, 5, -24, 0], [9, "rt_b_cons"], [7, ".Le90"], [0, ".Le90"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-meta-unknown-target", "xfn_aneg91", 2, True, [["xjtbl_3", "xjta_2", "xjta_999"]], [0, "xfn_aneg91"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 8], [15, 11, "xjtbl_3"], [44, 11, 11, 0], [60, 11], [0, "xjta_2"], [7, ".Le91"], [0, ".Le91"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg(
            "air-mir-neg-imul-mov-imm-param",
            "xfn_aneg92",
            2,
            True,
            [0, "xfn_aneg92"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 1, 3],
            [37, 7, 1],
            [3, 5, -24, 7],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        )
    ]

# Negative suite group 07, suite entries 98-116 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
# local
def xav_air_neg_group_07() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-imul-mov-imm-any",
            "xfn_aneg93b",
            2,
            True,
            [0, "xfn_aneg93b"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [2, 7, 6, 0],
            [4, 1, 3],
            [37, 7, 1],
            [3, 5, -24, 7],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-imul-mov-imm-bigint-odd",
            "xfn_aneg93",
            2,
            True,
            [0, "xfn_aneg93"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 1, 4611686018427387905],
            [37, 7, 1],
            [3, 5, -24, 7],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-tc-unaligned-233",
            "xfn_aneg94",
            2,
            True,
            [0, "xfn_aneg94"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [70, 0, 233],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-tc-unaligned-260-launder",
            "xfn_aneg95",
            2,
            True,
            [0, "xfn_aneg95"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [70, 11, 260],
            [14, 11, 11, -1],
            [2, 0, 11, 0],
            [35, 0, 8],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-unframed-rsp-overlap-launder",
            "xfn_aneg96",
            2,
            True,
            [0, "xfn_aneg96"],
            [18, 0],
            [2, 11, 4, 1],
            [14, 11, 11, -1],
            [2, 0, 11, 0],
            [35, 0, 8],
            [12, 0, 8],
            [19, 1],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-unframed-rsp-overlap-direct",
            "xfn_aneg97",
            2,
            True,
            [0, "xfn_aneg97"],
            [18, 0],
            [2, 0, 4, 1],
            [19, 1],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-copy-retaddr",
            "xfn_aneg98",
            2,
            True,
            [0, "xfn_aneg98"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 5],
            [2, 0, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-lea-retaddr",
            "xfn_aneg99",
            2,
            True,
            [0, "xfn_aneg99"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [14, 0, 5, 8],
            [2, 0, 0, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-add-retaddr",
            "xfn_aneg100",
            2,
            True,
            [0, "xfn_aneg100"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 5],
            [11, 0, 8],
            [2, 0, 0, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-sub-retaddr",
            "xfn_aneg101",
            2,
            True,
            [0, "xfn_aneg101"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 5],
            [12, 0, -8],
            [2, 0, 0, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-unframed-rsp-copy",
            "xfn_aneg102",
            2,
            True,
            [0, "xfn_aneg102"],
            [1, 0, 4],
            [2, 0, 0, 0],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-copy-launder",
            "xfn_aneg103",
            2,
            True,
            [0, "xfn_aneg103"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 11, 5],
            [2, 11, 11, 8],
            [14, 11, 11, -1],
            [2, 0, 11, 0],
            [35, 0, 8],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rsp-copy-across-frame",
            "xfn_aneg104",
            2,
            True,
            [0, "xfn_aneg104"],
            [1, 0, 4],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [2, 0, 0, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-chain-saved-rbp",
            "xfn_aneg105",
            2,
            True,
            [0, "xfn_aneg105"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 5],
            [1, 1, 0],
            [2, 0, 1, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-cmov-copy",
            "xfn_aneg106",
            2,
            True,
            [0, "xfn_aneg106"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [13, 7, 7],
            [76, "e", 0, 5],
            [2, 0, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-add-rr",
            "xfn_aneg107",
            2,
            True,
            [0, "xfn_aneg107"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 5],
            [23, 0, 7],
            [2, 0, 0, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-and-raw",
            "xfn_aneg108",
            2,
            True,
            [0, "xfn_aneg108"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 5],
            [31, 0, -8],
            [2, 0, 0, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-lea-sib",
            "xfn_aneg109",
            2,
            True,
            [0, "xfn_aneg109"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [148, 0, 5, 7, 3, 0],
            [2, 0, 0, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-unframed-rsp-unaligned",
            "xfn_aneg110",
            2,
            True,
            [0, "xfn_aneg110"],
            [18, 0],
            [18, 0],
            [2, 0, 4, 1],
            [19, 1],
            [19, 1],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        )
    ]

# Negative suite group 08, suite entries 117-134 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
# local
def xav_air_neg_group_08() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-deep-movsd-reload",
            "xfn_aneg112",
            2,
            True,
            [0, "xfn_aneg112"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 512],
            [4, 0, 8],
            [3, 5, -424, 0],
            [92, 0, 0],
            [96, 5, -424, 0],
            [2, 0, 5, -424],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-deep-partial-reload",
            "xfn_aneg113",
            2,
            True,
            [0, "xfn_aneg113"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 512],
            [4, 0, 8],
            [3, 5, -424, 0],
            [4, 1, 12345],
            [136, 5, -424, 1],
            [2, 0, 5, -424],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-misaligned-load-launder",
            "xfn_aneg114",
            2,
            True,
            [0, "xfn_aneg114"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 1, 12345],
            [3, 5, -56, 1],
            [3, 5, -64, 1],
            [2, 0, 5, -60],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-xchg-dest-launder",
            "xfn_aneg115",
            2,
            True,
            [0, "xfn_aneg115"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 1, 12345],
            [3, 5, -56, 1],
            [4, 2, 8],
            [73, 5, -56, 2],
            [3, 5, -24, 2],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-xadd-dest-launder",
            "xfn_aneg116",
            2,
            True,
            [0, "xfn_aneg116"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 1, 12345],
            [3, 5, -56, 1],
            [4, 2, 8],
            [72, 5, -56, 2],
            [3, 5, -24, 2],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-cmpxchg-dest-launder",
            "xfn_aneg117",
            2,
            True,
            [0, "xfn_aneg117"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 1, 12345],
            [3, 5, -56, 1],
            [4, 0, 8],
            [4, 2, 16],
            [74, 5, -56, 2],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-xchg-read-never-written",
            "xfn_aneg118",
            4,
            True,
            [0, "xfn_aneg118"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 16],
            [4, 1, 8],
            [73, 5, -40, 1],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-xchg-read-partial-uninit",
            "xfn_aneg119",
            4,
            True,
            [0, "xfn_aneg119"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 16],
            [4, 1, 12345],
            [136, 5, -40, 1],
            [4, 1, 8],
            [73, 5, -40, 1],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-count-word-launder",
            "xfn_aneg120",
            2,
            True,
            [0, "xfn_aneg120"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [2, 2, 5, -8],
            [3, 5, -24, 2],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-uninit-gc-load-launder",
            "xfn_aneg121",
            3,
            True,
            [0, "xfn_aneg121"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [2, 2, 5, -32],
            [4, 0, 7],
            [3, 5, -32, 0],
            [3, 5, -24, 2],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-uninit-gc-xchg-launder",
            "xfn_aneg122",
            3,
            True,
            [0, "xfn_aneg122"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 1, 8],
            [73, 5, -32, 1],
            [4, 0, 7],
            [3, 5, -32, 0],
            [3, 5, -24, 1],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-unframed-saved-rbp-launder",
            "xfn_aneg126",
            2,
            True,
            [0, "xfn_aneg126"],
            [18, 5],
            [2, 10, 4, 0],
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
        ),
        xav_amir_neg(
            "air-mir-neg-unframed-stack-launder",
            "xfn_aneg127",
            2,
            True,
            [0, "xfn_aneg127"],
            [12, 4, 16],
            [4, 1, 12345],
            [3, 4, 0, 1],
            [2, 10, 4, 0],
            [11, 4, 16],
            [18, 5],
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
        ),
        xav_amir_neg(
            "air-mir-neg-unframed-push-pop-raw",
            "xfn_aneg128",
            2,
            True,
            [0, "xfn_aneg128"],
            [4, 1, 12345],
            [18, 1],
            [19, 2],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [3, 5, -24, 2],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-pop-uninit",
            "xfn_aneg129",
            4,
            True,
            [0, "xfn_aneg129"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 8],
            [19, 2],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-lea-rsp-outside-window",
            "xfn_aneg130",
            4,
            True,
            [0, "xfn_aneg130"],
            [18, 5],
            [1, 5, 4],
            [20, 3],
            [18, 3],
            [18, 14],
            [18, 15],
            [12, 4, 16],
            [4, 0, 7],
            [3, 5, -40, 0],
            [14, 7, 4, 8],
            [2, 15, 5, -32],
            [2, 14, 5, -24],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-xgetbv-launder",
            "xfn_aneg131",
            2,
            True,
            [0, "xfn_aneg131"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [104],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-cpuid-launder",
            "xfn_aneg132",
            2,
            True,
            [0, "xfn_aneg132"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 0],
            [103],
            [3, 5, -24, 2],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        )
    ]

# Negative suite group 09, suite entries 135-152 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
# local
def xav_air_neg_group_09() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-rdtsc-launder",
            "xfn_aneg133",
            2,
            True,
            [0, "xfn_aneg133"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [68],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-pop-rbp-launder",
            "xfn_aneg134",
            2,
            True,
            [0, "xfn_aneg134"],
            [18, 5],
            [1, 5, 4],
            [1, 4, 5],
            [19, 5],
            [1, 10, 5],
            [18, 5],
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
        ),
        xav_amir_neg(
            "air-mir-neg-unframed-caller-arg-launder",
            "xfn_aneg135",
            2,
            True,
            [0, "xfn_aneg135"],
            [2, 10, 4, 8],
            [18, 5],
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
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-vk-other-reg",
            "xfn_aneg123",
            2,
            True,
            [0, "xfn_aneg123"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 7],
            [4, 11, 3],
            [37, 0, 11],
            [13, 1, 7],
            [5, "ne", 9],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-lea-rip-base-overwritten",
            "xfn_aneg124",
            2,
            True,
            [0, "xfn_aneg124"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [15, 1, "xstr_pos2"],
            [4, 1, 328],
            [14, 6, 1, 2],
            [3, 5, -24, 6],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-copy-eq-one-pred",
            "xfn_aneg125",
            2,
            True,
            [0, "xfn_aneg125"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 2, 7],
            [4, 11, 3],
            [37, 2, 11],
            [10, 6, 0],
            [5, "e", 1],
            [1, 0, 2],
            [7, 2],
            [0, 1],
            [1, 0, 1],
            [0, 2],
            [13, 2, 7],
            [5, "ne", 9],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-slot-overwritten-raw",
            "xfn_aneg136",
            2,
            True,
            [0, "xfn_aneg136"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 2, 7],
            [4, 11, 3],
            [37, 2, 11],
            [13, 2, 7],
            [5, "ne", 9],
            [3, 5, -56, 2],
            [1, 1, 7],
            [4, 11, 3],
            [37, 1, 11],
            [3, 5, -56, 1],
            [9, "rt_b_cons"],
            [2, 0, 5, -56],
            [4, 11, 4],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-slot-merge-tagged",
            "xfn_aneg137",
            2,
            True,
            [0, "xfn_aneg137"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 2, 7],
            [4, 11, 3],
            [37, 2, 11],
            [13, 2, 7],
            [5, "ne", 9],
            [10, 6, 0],
            [5, "e", 1],
            [3, 5, -56, 2],
            [7, 2],
            [0, 1],
            [3, 5, -56, 7],
            [0, 2],
            [2, 0, 5, -56],
            [4, 11, 4],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-slot-other-slot",
            "xfn_aneg138",
            2,
            True,
            [0, "xfn_aneg138"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [3, 5, -56, 7],
            [2, 1, 5, -64],
            [13, 1, 7],
            [5, "ne", 9],
            [2, 0, 5, -56],
            [4, 11, 4],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-flag-polarity",
            "xfn_aneg139",
            2,
            True,
            [0, "xfn_aneg139"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [10, 6, 0],
            [5, "e", 1],
            [4, 1, 5],
            [7, 2],
            [0, 1],
            [4, 8, 9],
            [0, 2],
            [28, 2, 2],
            [5, "ne", 9],
            [4, 11, 3],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-flag-witness-killed",
            "xfn_aneg140",
            2,
            True,
            [0, "xfn_aneg140"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [10, 6, 0],
            [5, "e", 1],
            [4, 1, 5],
            [7, 2],
            [0, 1],
            [1, 0, 6],
            [0, 2],
            [28, 2, 2],
            [5, "e", 9],
            [4, 11, 3],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-flag-sete-ne",
            "xfn_aneg141",
            2,
            True,
            [0, "xfn_aneg141"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "ne", 2],
            [141, 2],
            [10, 6, 0],
            [5, "e", 1],
            [4, 1, 5],
            [7, 2],
            [0, 1],
            [4, 8, 9],
            [0, 2],
            [28, 2, 2],
            [5, "e", 9],
            [4, 11, 3],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-flag-redefined",
            "xfn_aneg142",
            2,
            True,
            [0, "xfn_aneg142"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [10, 6, 0],
            [5, "e", 1],
            [4, 1, 5],
            [7, 2],
            [0, 1],
            [4, 2, 1],
            [0, 2],
            [28, 2, 2],
            [5, "e", 9],
            [4, 11, 3],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        cons(
            "air-mir-neg-empty-air-with-mir",
            [
                sym("xa-air-mir-dump"),
                "neg",
                [sym("air-module"), sym("m")],
                None,
                [
                    [
                        "xfn_aneg143",
                        2,
                        80,
                        True,
                        [
                            [0, "xfn_aneg143"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 2],
                            [18, 3],
                            [20, 7],
                            [12, 4, 64],
                            [9, "rt_b_cons"],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-rbp-copy",
            "xfn_aneg144",
            2,
            True,
            [0, "xfn_aneg144"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 5],
            [13, 0, 7],
            [5, "ne", 9],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [4, 0, 7],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-alloc-copy",
            "xfn_aneg145",
            2,
            True,
            [0, "xfn_aneg145"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 12],
            [13, 0, 7],
            [5, "ne", 9],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-slot-rbp-copy",
            "xfn_aneg146",
            2,
            True,
            [0, "xfn_aneg146"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 5],
            [13, 0, 7],
            [5, "ne", 9],
            [3, 5, -56, 0],
            [2, 1, 5, -56],
            [3, 5, -24, 1],
            [9, "rt_b_cons"],
            [0, 9],
            [4, 0, 7],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-slot-raw-slot",
            "xfn_aneg147",
            2,
            True,
            [0, "xfn_aneg147"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 1, 7],
            [4, 11, 3],
            [37, 1, 11],
            [3, 5, -56, 1],
            [2, 1, 5, -56],
            [13, 1, 7],
            [5, "ne", 9],
            [2, 0, 5, -56],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        )
    ]

# Negative suite group 10, suite entries 153-167 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
# local
def xav_air_neg_group_10() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-copy-eq-handler-path",
            "xfn_aneg148",
            2,
            True,
            [0, "xfn_aneg148"],
            [18, 5],
            [1, 5, 4],
            [20, 4],
            [18, 3],
            [18, 14],
            [18, 15],
            [20, 7],
            [12, 4, 48],
            [1, 2, 7],
            [4, 11, 3],
            [37, 2, 11],
            [70, 8, 208],
            [10, 8, 0],
            [5, "e", 9001],
            [14, 9, 8, 32],
            [70, 10, 0],
            [11, 10, 63392],
            [22, 9, 10],
            [5, "ae", "rt_err_catch_depth"],
            [7, 9002],
            [0, 9001],
            [70, 9, 0],
            [11, 9, 8704],
            [0, 9002],
            [3, 9, 0, 8],
            [3, 9, 8, 5],
            [3, 9, 16, 4],
            [15, 10, 77],
            [3, 9, 24, 10],
            [71, 208, 9],
            [5, "o", "rt_fx_ovf"],
            [70, 11, 208],
            [2, 11, 11, 0],
            [71, 208, 11],
            [1, 0, 2],
            [7, 2],
            [0, 77],
            [4, 11, 3],
            [37, 0, 11],
            [7, 2],
            [0, 2],
            [13, 2, 7],
            [5, "ne", 9],
            [3, 5, -40, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [2, 14, 5, -24],
            [2, 15, 5, -32],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-flag-handler-path",
            "xfn_aneg149",
            2,
            True,
            [0, "xfn_aneg149"],
            [18, 5],
            [1, 5, 4],
            [20, 4],
            [18, 3],
            [18, 14],
            [18, 15],
            [20, 7],
            [12, 4, 48],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [70, 8, 208],
            [10, 8, 0],
            [5, "e", 9001],
            [14, 9, 8, 32],
            [70, 10, 0],
            [11, 10, 63392],
            [22, 9, 10],
            [5, "ae", "rt_err_catch_depth"],
            [7, 9002],
            [0, 9001],
            [70, 9, 0],
            [11, 9, 8704],
            [0, 9002],
            [3, 9, 0, 8],
            [3, 9, 8, 5],
            [3, 9, 16, 4],
            [15, 10, 77],
            [3, 9, 24, 10],
            [71, 208, 9],
            [5, "o", "rt_fx_ovf"],
            [70, 11, 208],
            [2, 11, 11, 0],
            [71, 208, 11],
            [7, 2],
            [0, 77],
            [4, 11, 3],
            [37, 0, 11],
            [7, 2],
            [0, 2],
            [28, 2, 2],
            [5, "e", 9],
            [4, 11, 3],
            [37, 0, 11],
            [3, 5, -40, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [2, 14, 5, -24],
            [2, 15, 5, -32],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-slot-stale-at-handler",
            "xfn_aneg150",
            2,
            True,
            [0, "xfn_aneg150"],
            [18, 5],
            [1, 5, 4],
            [20, 4],
            [18, 3],
            [18, 14],
            [18, 15],
            [20, 7],
            [12, 4, 48],
            [1, 2, 7],
            [4, 11, 3],
            [37, 2, 11],
            [13, 2, 7],
            [5, "ne", 9],
            [3, 5, -56, 2],
            [70, 8, 208],
            [10, 8, 0],
            [5, "e", 9001],
            [14, 9, 8, 32],
            [70, 10, 0],
            [11, 10, 63392],
            [22, 9, 10],
            [5, "ae", "rt_err_catch_depth"],
            [7, 9002],
            [0, 9001],
            [70, 9, 0],
            [11, 9, 8704],
            [0, 9002],
            [3, 9, 0, 8],
            [3, 9, 8, 5],
            [3, 9, 16, 4],
            [15, 10, 77],
            [3, 9, 24, 10],
            [71, 208, 9],
            [3, 5, -56, 7],
            [9, "rt_b_cons"],
            [70, 11, 208],
            [2, 11, 11, 0],
            [71, 208, 11],
            [7, 9],
            [0, 77],
            [2, 0, 5, -56],
            [4, 11, 4],
            [37, 0, 11],
            [3, 5, -40, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [2, 14, 5, -24],
            [2, 15, 5, -32],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-rbp-imul-launder",
            "xfn_aneg151",
            2,
            True,
            [0, "xfn_aneg151"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 5],
            [13, 0, 7],
            [5, "ne", 9],
            [4, 11, 1],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [4, 0, 7],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-alloc-imul-launder",
            "xfn_aneg152",
            2,
            True,
            [0, "xfn_aneg152"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 12],
            [13, 0, 7],
            [5, "ne", 9],
            [4, 11, 1],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-slot-rbp-imul-launder",
            "xfn_aneg153",
            2,
            True,
            [0, "xfn_aneg153"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 5],
            [13, 0, 7],
            [5, "ne", 9],
            [4, 11, 1],
            [37, 0, 11],
            [3, 5, -56, 0],
            [2, 1, 5, -56],
            [3, 5, -24, 1],
            [9, "rt_b_cons"],
            [0, 9],
            [4, 0, 7],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-zero-guard-polarity",
            "xfn_aneg154",
            2,
            True,
            [0, "xfn_aneg154"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [10, 7, 7],
            [140, "e", 0],
            [141, 0],
            [28, 0, 0],
            [5, "e", 9],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-zero-guard-rbp-copy",
            "xfn_aneg155",
            2,
            True,
            [0, "xfn_aneg155"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 5],
            [28, 0, 0],
            [5, "ne", 9],
            [4, 11, 1],
            [37, 0, 11],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [4, 0, 7],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fixconst-guard-nontag0",
            "xfn_aneg146",
            2,
            True,
            [0, "xfn_aneg146"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 7],
            [10, 0, 7],
            [5, "ne", 9],
            [148, 1, 0, 0, 0, 0],
            [3, 5, -24, 1],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fixconst-guard-polarity",
            "xfn_aneg147",
            2,
            True,
            [0, "xfn_aneg147"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 7],
            [10, 0, 64],
            [5, "e", 9],
            [148, 1, 0, 0, 0, 0],
            [3, 5, -24, 1],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-zero-guard-copy-clobbered",
            "xfn_aneg148",
            2,
            True,
            [0, "xfn_aneg148"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 0, 7],
            [4, 0, 7],
            [28, 7, 7],
            [5, "ne", 9],
            [148, 1, 0, 7, 0, 0],
            [3, 5, -24, 1],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-untag-ptr",
            "xfn_aneg149",
            2,
            True,
            [0, "xfn_aneg149"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [2, 0, 5, -24],
            [14, 1, 0, -1],
            [13, 1, 7],
            [5, "ne", 9],
            [3, 5, -24, 1],
            [9, "rt_b_cons"],
            [2, 1, 5, -24],
            [2, 2, 1, 8],
            [3, 5, -24, 2],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-untag-imul-launder",
            "xfn_aneg150",
            2,
            True,
            [0, "xfn_aneg150"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [2, 0, 5, -24],
            [14, 1, 0, -1],
            [13, 1, 7],
            [5, "ne", 9],
            [4, 11, 1],
            [37, 1, 11],
            [3, 5, -24, 1],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-rdgsbase-launder",
            "xfn_aneg151",
            2,
            True,
            [0, "xfn_aneg151"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 0, 0],
            [177, 0],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-wrgsbase-bad-reg",
            "xfn_aneg152",
            2,
            True,
            [0, "xfn_aneg152"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [178, 99],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        )
    ]

# Negative suite group 11, suite entries 168-182 (section C: AIR type discipline behind Rule P1), in original order.
# local
def xav_air_neg_group_11() -> list[Any]:
    return [
        cons(
            "air-neg-r16-addr-dst-i64",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("i64")], [sym("l.addr"), sym("x")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-addr-dst-val",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("val")], [sym("l.addr"), sym("x")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-unknown-op",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("="), [sym("r"), sym("val")], [sym("h.bogus.alloc"), sym("x"), sym("x")]],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-priv-ptr-launder",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.ptr.to.i64"), sym("p")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("="), [sym("p2"), sym("ptr")], [sym("l.i64.to.ptr"), sym("q")]],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-priv-val-from-bits",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("="), [sym("x2"), sym("val")], [sym("l.val.from.i64"), sym("q")]],
                        [sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-edge-ptr-to-i64",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("jump"), sym("nxt"), sym("p")]
                    ],
                    [
                        sym("block"),
                        sym("nxt"),
                        [[sym("p2"), sym("i64")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-ret-raw-bits",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("ret"), sym("q")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-call-arg-type",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("g"),
                    [[sym("y"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("block"), sym("entry"), [[sym("y"), sym("val")]], [sym("ret"), sym("y")]]
                ],
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [sym("="), [sym("r"), sym("val")], [sym("call"), [sym("sym"), sym("g")], sym("q")]],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-br-val-cond",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("br"), sym("x"), sym("yes"), sym("no")]],
                    [sym("block"), sym("yes"), None, [sym("ret"), sym("x")]],
                    [sym("block"), sym("no"), None, [sym("ret"), sym("x")]]
                ]
            ]
        ),
        cons(
            "air-neg-r16-entry-extra-param",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                        [sym("ret"), sym("y")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-tag-non-ptr",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("q"), [sym("i"), 1]]],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-const-ptr-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("h.const"), [sym("i"), 8]]],
                        [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("p"), [sym("i"), 1]]],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-op-arity",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("s"), sym("val")], [sym("h.add"), sym("x"), sym("x"), sym("x")]],
                        [sym("ret"), sym("s")]
                    ]
                ]
            ]
        ),
        cons("air-neg-r16-empty-dump", [sym("xa-air-mir-dump"), "neg", None, None, None]),
        cons(
            "air-neg-r16-unknown-item",
            [
                sym("air-module"),
                sym("m"),
                [sym("junk"), 1],
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("ret"), sym("x")]]
                ]
            ]
        )
    ]

# Negative suite group 12, suite entries 183-184 (section C: AIR type discipline behind Rule P1), in original order.
# local
def xav_air_neg_group_12() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-r16-bigint-imm64",
            "xfn_aneg171",
            0,
            True,
            [0, "xfn_aneg171"],
            [4, 11, -9223372036854775808],
            [18, 3],
            [4, 0, 8],
            [4, 0, 8],
            [4, 0, 8],
            [4, 0, 8],
            [4, 0, 8],
            [4, 0, 8],
            [4, 0, 8],
            [4, 0, 8],
            [21]
        ),
        cons(
            "air-neg-r16-ptr-through-memory",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("l.store"), [sym("type"), sym("ptr")], sym("x"), [sym("i"), 8], sym("p")],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [
                            sym("="),
                            [sym("p2"), sym("ptr")],
                            [sym("l.load"), [sym("type"), sym("ptr")], sym("x"), [sym("i"), 8]]
                        ],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        )
    ]

# Negative suite group 13, suite entries 185-197 (section D: rev-1 R26 and follow-up type-discipline holes), in original order.
# local
def xav_air_neg_group_13() -> list[Any]:
    return [
        cons(
            "air-neg-r26-h1-ptr-via-i64-memory",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("l.store"), [sym("type"), sym("i64")], sym("x"), [sym("i"), 8], sym("p")],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [
                            sym("="),
                            [sym("p2"), sym("ptr")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("x"), [sym("i"), 8]]
                        ],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h1-load-ptr-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [
                            sym("="),
                            [sym("p2"), sym("ptr")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("x"), [sym("i"), 8]]
                        ],
                        [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("p2"), [sym("i"), 1]]],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h1-xchg-ptr",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [
                            sym("="),
                            [sym("o"), sym("i64")],
                            [sym("l.xchg"), [sym("type"), sym("i64")], sym("x"), [sym("i"), 8], sym("p")],
                            [sym("ord"), sym("sc")]
                        ],
                        [sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h2-tc-ptr-launder",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("l.tc.store"), [sym("i"), 0], sym("p")],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("="), [sym("p2"), sym("ptr")], [sym("l.tc.load"), [sym("i"), 0]]],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h2-tc-public-slot-ptr",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("l.tc.store"), [sym("sym"), sym("mv-count")], sym("p")],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("="), [sym("p2"), sym("ptr")], [sym("l.tc.load"), [sym("sym"), sym("mv-count")]]],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h2-tc-ptr-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p2"), sym("ptr")], [sym("l.tc.load"), [sym("sym"), sym("mv-count")]]],
                        [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("p2"), [sym("i"), 1]]],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h2-tc-scanned-raw",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("l.tc.store"), [sym("sym"), sym("extra-args")], [sym("i"), 0], sym("q")],
                        [
                            sym("="),
                            [sym("x2"), sym("val")],
                            [sym("l.tc.load"), [sym("sym"), sym("extra-args")], [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h2-tc-privileged-slot",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("h"), sym("i64")], [sym("l.tc.load"), [sym("sym"), sym("nursery-start")]]],
                        [sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h3-bitcast-val",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("="), [sym("x2"), sym("val")], [sym("l.bitcast"), sym("q")]],
                        [sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h3-raw-int-ptr",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.add"), sym("p"), [sym("i"), 0]]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("="), [sym("x2"), sym("val")], [sym("l.add"), sym("q"), [sym("i"), 0]]],
                        [sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h3-raw-int-val-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("="), [sym("x2"), sym("val")], [sym("l.add"), sym("q"), [sym("i"), 0]]],
                        [sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h3-select-val",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [sym("="), [sym("c"), sym("b1")], [sym("l.eq"), sym("q"), sym("q")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("="), [sym("x2"), sym("val")], [sym("l.select"), sym("c"), sym("q"), sym("q")]],
                        [sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-m1-tailcall-ret-type",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("g"),
                    [[sym("y"), sym("val")]],
                    sym("->"),
                    [sym("i64")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("y"), sym("val")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("y")]],
                        [sym("ret"), sym("q")]
                    ]
                ],
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("tailcall"), [sym("sym"), sym("g")], sym("x")]
                    ]
                ]
            ]
        )
    ]

# Negative suite group 14, suite entries 198-211 (section D: rev-1 R26 and follow-up type-discipline holes), in original order.
# local
def xav_air_neg_group_14() -> list[Any]:
    return [
        cons(
            "air-neg-r26-l1-call-rt-ptr-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("call.rt"), [sym("sym"), sym("rt_b_car")], sym("x")]],
                        [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("p"), [sym("i"), 1]]],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-l1-call-clo-ptr-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("call.clo"), sym("x"), sym("x")]],
                        [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("p"), [sym("i"), 1]]],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-nogc-call-rt",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")],
                            [sym("attr"), sym("nogc"), True]
                        ],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-nogc-tailcall-rt",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [
                            sym("tailcall.rt"),
                            [sym("sym"), sym("rt_b_cons")],
                            sym("x"),
                            sym("p"),
                            [sym("attr"), sym("nogc"), True]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-privileged-module",
            [
                sym("air-module"),
                sym("m"),
                [sym("attrs"), sym("privileged")],
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.ptr.to.i64"), sym("p")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("="), [sym("p2"), sym("ptr")], [sym("l.i64.to.ptr"), sym("q")]],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-catch-ret-ptr",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("h.catch-ret"), sym("p")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-switch-ptr",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("switch"), sym("p"), [[1, sym("a")]], [sym("default"), sym("b")]]
                    ],
                    [sym("block"), sym("a"), None, [sym("ret"), sym("x")]],
                    [sym("block"), sym("b"), None, [sym("ret"), sym("x")]]
                ]
            ]
        ),
        cons(
            "air-neg-r26-zext-val-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("="), [sym("x2"), sym("val")], [sym("l.zext"), sym("q")]],
                        [sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-fadd-val-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [sym("="), [sym("d"), sym("f64")], [sym("l.bitcast"), sym("q")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("="), [sym("x2"), sym("val")], [sym("l.fadd"), sym("d"), sym("d")]],
                        [sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-closure-capture-ptr",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("g"),
                    [[sym("y"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("block"), sym("entry"), [[sym("y"), sym("val")]], [sym("ret"), sym("y")]]
                ],
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("="), [sym("c"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("g")], sym("p")]],
                        [sym("ret"), sym("c")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-closure-raw-sig",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("g"),
                    [[sym("y"), sym("val")]],
                    sym("->"),
                    [sym("i64")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("y"), sym("val")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("y")]],
                        [sym("ret"), sym("q")]
                    ]
                ],
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("c"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("g")]]],
                        [sym("="), [sym("r"), sym("val")], [sym("call.clo"), sym("c"), sym("x")]],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-ptr-result-sig",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("ptr")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("ret"), sym("p")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-call-unknown-fn",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("call"), [sym("sym"), sym("ext_fn")], sym("x")]],
                        [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("p"), [sym("i"), 1]]],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-tailcall-unknown-fn",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("tailcall"), [sym("sym"), sym("ext_fn")], sym("x")]
                    ]
                ]
            ]
        )
    ]

# Negative suite group 15, suite entries 212-221 (section D: rev-1 R26 and follow-up type-discipline holes), in original order.
# local
def xav_air_neg_group_15() -> list[Any]:
    return [
        cons(
            "air-neg-r26-cycles-val-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("v"), sym("val")], [sym("l.cycles")]],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-term-as-inst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("v"), sym("val")], [sym("unreachable")]],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-invalid-dst-type",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("pointer")], [sym("call.rt"), [sym("sym"), sym("rt_b_car")], sym("x")]],
                        [sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-var-results-raw",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("i64")],
                    [sym("attrs"), sym("var-results")],
                    [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("ret")]]
                ]
            ]
        ),
        cons(
            "air-neg-r26-ret-guard-raw-target",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [
                            sym("tailcall.rt"),
                            [sym("sym"), sym("rt_raw_word")],
                            sym("x"),
                            [sym("attr"), sym("ret-guard"), "any"]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-catch-enter-non-blk",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("h.catch.enter"), sym("x")],
                        [sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-cas-ptr",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [
                            sym("="),
                            [sym("o"), sym("i64")],
                            [sym("l.cas"), [sym("type"), sym("i64")], sym("x"), [sym("i"), 8], [sym("i"), 0], sym("p")],
                            [sym("ord"), sym("sc")]
                        ],
                        [sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-store-wb-raw",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [sym("l.store.wb"), sym("x"), [sym("i"), 8], sym("q")],
                        [sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h-op-ptr-arg",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("="), [sym("c"), sym("val")], [sym("h.cons"), sym("p"), sym("x")]],
                        [sym("ret"), sym("c")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-handler-ptr-param",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                        [sym("h.catch.enter"), [sym("blk"), sym("hnd"), sym("p")]],
                        [
                            sym("="),
                            [sym("r"), sym("val")],
                            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        [sym("h.catch.exit")],
                        [sym("ret"), sym("r")]
                    ],
                    [
                        sym("block"),
                        sym("hnd"),
                        [[sym("q"), sym("ptr")]],
                        [sym("attrs"), sym("handler")],
                        [
                            sym("="),
                            [sym("w"), sym("i64")],
                            [sym("l.load"), [sym("type"), sym("i64")], sym("q"), [sym("i"), 0]]
                        ],
                        [sym("ret"), sym("x")]
                    ]
                ]
            ]
        )
    ]

# Negative suite group 16, suite entries 222-237 (section E: rev-1 R29 unreachable-block, closure, arena-exit and struct/case typing findings), in original order.
# local
def xav_air_neg_group_16() -> list[Any]:
    return [
        cons(
            "air-neg-r29-h1-dead-priv-op",
            [
                sym("air-module"),
                sym("test"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("i64")]],
                    sym("->"),
                    [sym("i64")],
                    [sym("attrs"), [sym("effects"), 127]],
                    [sym("block"), sym("entry"), [[sym("x"), sym("i64")]], [sym("ret"), sym("x")]],
                    [sym("block"), sym("dead"), None, [sym("l.hp.set"), sym("x")], [sym("ret"), sym("x")]]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h1-dead-type-err",
            [
                sym("air-module"),
                sym("test"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("i64")]],
                    sym("->"),
                    [sym("i64")],
                    [sym("block"), sym("entry"), [[sym("x"), sym("i64")]], [sym("ret"), sym("x")]],
                    [
                        sym("block"),
                        sym("dead"),
                        None,
                        [sym("="), [sym("v"), sym("val")], [sym("l.add"), sym("x"), [sym("i"), 1]]],
                        [sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h1-dead-unknown-op",
            [
                sym("air-module"),
                sym("test"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("i64")]],
                    sym("->"),
                    [sym("i64")],
                    [sym("block"), sym("entry"), [[sym("x"), sym("i64")]], [sym("ret"), sym("x")]],
                    [
                        sym("block"),
                        sym("dead"),
                        None,
                        [sym("="), [sym("y"), sym("i64")], [sym("l.bogus.dead"), sym("x")]],
                        [sym("ret"), sym("y")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-clo-new-raw-cap",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("target"),
                    [[sym("y"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("block"), sym("entry"), [[sym("y"), sym("val")]], [sym("ret"), sym("y")]]
                ],
                [
                    sym("func"),
                    sym("f"),
                    [[sym("raw"), sym("i64")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("raw"), sym("i64")]],
                        [sym("="), [sym("c"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("target")], sym("raw")]],
                        [sym("ret"), sym("c")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-clo-new-unknown-fn",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    None,
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        None,
                        [sym("="), [sym("c"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("nonexistent_rt_fn")]]],
                        [sym("ret"), sym("c")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-clo-new-builtin-cap",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("c"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("car")], sym("x")]],
                        [sym("ret"), sym("c")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-call-clo-raw-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("c"), sym("val")]],
                    sym("->"),
                    [sym("i64")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("c"), sym("val")]],
                        [sym("="), [sym("r"), sym("i64")], [sym("call.clo"), sym("c")]],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-call-clo-raw-arg",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("c"), sym("val")], [sym("x"), sym("i64")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("c"), sym("val")], [sym("x"), sym("i64")]],
                        [sym("="), [sym("r"), sym("val")], [sym("call.clo"), sym("c"), sym("x")]],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-call-clo-raw-callee",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("c"), sym("i64")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("c"), sym("i64")]],
                        [sym("="), [sym("r"), sym("val")], [sym("call.clo"), sym("c")]],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-tailcall-clo-raw-ret",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("c"), sym("val")]],
                    sym("->"),
                    [sym("i64")],
                    [sym("block"), sym("entry"), [[sym("c"), sym("val")]], [sym("tailcall.clo"), sym("c")]]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-tailcall-clo-raw-arg",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("c"), sym("val")], [sym("x"), sym("i64")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("c"), sym("val")], [sym("x"), sym("i64")]],
                        [sym("tailcall.clo"), sym("c"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-mv-call-raw-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("c"), sym("val")]],
                    sym("->"),
                    [sym("i64")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("c"), sym("val")]],
                        [sym("="), [sym("r"), sym("i64")], [sym("h.mv.call"), sym("c")]],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-mv-call-raw-arg",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("c"), sym("val")], [sym("x"), sym("i64")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("c"), sym("val")], [sym("x"), sym("i64")]],
                        [sym("="), [sym("r"), sym("val")], [sym("h.mv.call"), sym("c"), sym("x")]],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-arena-exit-raw-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("v"), sym("val")]],
                    sym("->"),
                    [sym("i64")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("v"), sym("val")]],
                        [sym("="), [sym("r"), sym("i64")], [sym("h.arena.exit"), sym("v")]],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-l1-struct-get-raw-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("i64")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("="), [sym("r"), sym("i64")], [sym("h.struct.get"), sym("x"), [sym("i"), 0]]],
                        [sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-l1-case-raw-scrut",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")], [sym("q"), sym("i64")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")], [sym("q"), sym("i64")]],
                        [sym("h.case"), sym("q"), [[1, [sym("b1")]]], [sym("default"), [sym("b2")]]],
                        [sym("ret"), sym("x")]
                    ],
                    [sym("block"), sym("b1"), None, [sym("ret"), sym("x")]],
                    [sym("block"), sym("b2"), None, [sym("ret"), sym("x")]]
                ]
            ]
        )
    ]

# Negative suite group 17, suite entry 238 (section E: rev-1 R29 unreachable-block, closure, arena-exit and struct/case typing findings), in original order.
# local
def xav_air_neg_group_17() -> list[Any]:
    return [
        cons(
            "air-neg-r29-l1-case-raw-dst",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [
                            sym("="),
                            [sym("r"), sym("i64")],
                            [sym("h.case"), sym("x"), [[1, [sym("b1")]]], [sym("default"), [sym("b2")]]]
                        ],
                        [sym("ret"), sym("x")]
                    ],
                    [sym("block"), sym("b1"), None, [sym("ret"), sym("x")]],
                    [sym("block"), sym("b2"), None, [sym("ret"), sym("x")]]
                ]
            ]
        )
    ]

# Negative suite group 18, suite entries 239-260 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
# local
def xav_air_neg_group_18() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-frame-copy-sib-base",
            "xfn_frame_sib_base",
            0,
            True,
            [0, "xfn_frame_sib_base"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 56],
            [1, 1, 5],
            [45, 1, 2, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-sib-index",
            "xfn_frame_sib_index",
            0,
            True,
            [0, "xfn_frame_sib_index"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 56],
            [1, 2, 5],
            [41, 1, 2, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-address-spill",
            "xfn_frame_addr_spill",
            0,
            True,
            [0, "xfn_frame_addr_spill"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 56],
            [14, 1, 5, -56],
            [3, 5, -64, 1],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-address-push",
            "xfn_frame_addr_push",
            0,
            True,
            [0, "xfn_frame_addr_push"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [14, 1, 4, 0],
            [18, 1],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-ambiguous-base",
            "xfn_frame_ambiguous",
            0,
            True,
            [0, "xfn_frame_ambiguous"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 56],
            [28, 7, 7],
            [5, "e", ".Lalt"],
            [14, 1, 5, -56],
            [7, ".Ljoin"],
            [0, ".Lalt"],
            [14, 1, 5, -64],
            [0, ".Ljoin"],
            [3, 1, 0, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-retaddr",
            "xfn_frame_retaddr_copy",
            0,
            True,
            [0, "xfn_frame_retaddr_copy"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [1, 1, 5],
            [3, 1, 8, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-saved-cs",
            "xfn_frame_saved_cs_copy",
            0,
            True,
            [0, "xfn_frame_saved_cs_copy"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [1, 1, 5],
            [3, 1, -16, 7],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-r2-float",
            "xfn_frame_r2_float_copy",
            0,
            True,
            [0, "xfn_frame_r2_float_copy"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [1, 1, 5],
            [96, 1, -16, 0],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-unframed-retaddr",
            "xfn_frame_unframed_retaddr",
            0,
            True,
            [0, "xfn_frame_unframed_retaddr"],
            [1, 1, 4],
            [3, 1, 0, 7],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-count-hdr",
            "xfn_frame_count_hdr_copy",
            2,
            True,
            [0, "xfn_frame_count_hdr_copy"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 16],
            [1, 1, 5],
            [142, 1, -8, 9999],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-heap",
            "xfn_frame_spill_heap",
            2,
            True,
            [0, "xfn_frame_spill_heap"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [14, 1, 5, -16],
            [3, 7, 0, 1],
            [2, 2, 7, 0],
            [4, 11, 1],
            [3, 2, 0, 11],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-gs",
            "xfn_frame_spill_gs",
            2,
            True,
            [0, "xfn_frame_spill_gs"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [14, 1, 5, -16],
            [71, 0, 1],
            [70, 2, 0],
            [4, 11, 1],
            [3, 2, 0, 11],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-partial",
            "xfn_frame_spill_partial",
            2,
            True,
            [0, "xfn_frame_spill_partial"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [12, 4, 16],
            [14, 1, 5, -16],
            [136, 5, -32, 1],
            [35, 1, 32],
            [136, 5, -28, 1],
            [2, 2, 5, -32],
            [4, 11, 1],
            [3, 2, 0, 11],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-xmm-cvt",
            "xfn_frame_xmm_cvt",
            2,
            True,
            [0, "xfn_frame_xmm_cvt"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [14, 1, 5, -16],
            [92, 0, 1],
            [93, 2, 0],
            [4, 11, 1],
            [3, 2, 0, 11],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-xmm-movq",
            "xfn_frame_xmm_movq",
            2,
            True,
            [0, "xfn_frame_xmm_movq"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [14, 1, 5, -16],
            [79, 0, 1],
            [80, 2, 0],
            [4, 11, 1],
            [3, 2, 0, 11],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-xor-sib",
            "xfn_frame_xor_sib",
            0,
            True,
            [0, "xfn_frame_xor_sib"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [27, 1, 1],
            [27, 1, 5],
            [45, 1, 2, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-xor-gc",
            "xfn_frame_xor_gc",
            2,
            True,
            [0, "xfn_frame_xor_gc"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [27, 1, 1],
            [27, 1, 5],
            [4, 11, 1],
            [3, 1, -16, 11],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-or-sib",
            "xfn_frame_or_sib",
            0,
            True,
            [0, "xfn_frame_or_sib"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [27, 1, 1],
            [25, 1, 5],
            [45, 1, 2, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-imul-gc",
            "xfn_frame_imul_gc",
            2,
            True,
            [0, "xfn_frame_imul_gc"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [1, 1, 5],
            [4, 11, 1],
            [37, 1, 11],
            [3, 1, -16, 11],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-shift-sib",
            "xfn_frame_shift_sib",
            0,
            True,
            [0, "xfn_frame_shift_sib"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [1, 1, 5],
            [34, 1, 0],
            [45, 1, 2, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-halves-sib",
            "xfn_frame_halves_sib",
            0,
            True,
            [0, "xfn_frame_halves_sib"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [1, 2, 5],
            [35, 2, 32],
            [34, 2, 32],
            [56, 1, 5],
            [25, 1, 2],
            [45, 1, 0, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-neg-sib",
            "xfn_frame_neg_sib",
            0,
            True,
            [0, "xfn_frame_neg_sib"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [1, 1, 5],
            [61, 1],
            [61, 1],
            [45, 1, 2, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        )
    ]

# Negative suite group 19, suite entries 261-283 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
# local
def xav_air_neg_group_19() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-frame-lea-raw-base",
            "xfn_frame_lea_raw_base",
            0,
            True,
            [0, "xfn_frame_lea_raw_base"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [27, 1, 1],
            [27, 1, 5],
            [14, 2, 1, 0],
            [3, 2, 0, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-rip",
            "xfn_frame_spill_rip",
            0,
            True,
            [0, "xfn_frame_spill_rip"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [14, 1, 5, -16],
            [17, "xpc_frame_spill", 1],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-word",
            "xfn_frame_spill_word",
            0,
            True,
            [0, "xfn_frame_spill_word"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [14, 1, 5, -16],
            [144, 7, 0, 1],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-byte",
            "xfn_frame_spill_byte",
            0,
            True,
            [0, "xfn_frame_spill_byte"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [14, 1, 5, -16],
            [39, 7, 0, 1],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-sib-data",
            "xfn_frame_spill_sib_data",
            0,
            True,
            [0, "xfn_frame_spill_sib_data"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [14, 1, 5, -16],
            [45, 7, 2, 1],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-xchg",
            "xfn_frame_spill_xchg",
            0,
            True,
            [0, "xfn_frame_spill_xchg"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [14, 1, 5, -16],
            [73, 7, 0, 1],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-push-rsp",
            "xfn_frame_push_rsp",
            0,
            True,
            [0, "xfn_frame_push_rsp"],
            [18, 4],
            [19, 1],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-catch-save-other-base",
            "xfn_frame_catch_other",
            0,
            True,
            [0, "xfn_frame_catch_other"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [3, 7, 8, 5],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-catch-save-wrong-off",
            "xfn_frame_catch_wrong_off",
            0,
            True,
            [0, "xfn_frame_catch_wrong_off"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [70, 2, 0],
            [11, 2, 8704],
            [3, 2, 24, 5],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-catch-save-copy",
            "xfn_frame_catch_copy",
            0,
            True,
            [0, "xfn_frame_catch_copy"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [70, 2, 0],
            [11, 2, 8704],
            [1, 1, 5],
            [3, 2, 8, 1],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-catch-save-fake-slot",
            "xfn_frame_catch_fake",
            0,
            True,
            [0, "xfn_frame_catch_fake"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [70, 2, 8],
            [11, 2, 8704],
            [3, 2, 8, 5],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-mv-marker-wrong-off",
            "xfn_frame_mv_wrong_off",
            0,
            True,
            [0, "xfn_frame_mv_wrong_off"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [14, 11, 5, 8],
            [71, 224, 11],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-mv-marker-wrong-slot",
            "xfn_frame_mv_wrong_slot",
            0,
            True,
            [0, "xfn_frame_mv_wrong_slot"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [14, 11, 5, 16],
            [71, 216, 11],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-rep-movs",
            "xfn_frame_rep_movs",
            0,
            True,
            [0, "xfn_frame_rep_movs"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [14, 7, 5, -16],
            [4, 1, 2],
            [55],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-syscall-arg",
            "xfn_frame_syscall_arg",
            0,
            True,
            [0, "xfn_frame_syscall_arg"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [4, 0, 0],
            [4, 7, 0],
            [14, 6, 5, -16],
            [4, 2, 8],
            [53],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-tc-stack-word",
            "xfn_frame_tc_stack_word",
            0,
            True,
            [0, "xfn_frame_tc_stack_word"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [70, 1, 224],
            [3, 1, 0, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-stale-copy",
            "xfn_frame_stale_copy",
            0,
            True,
            [0, "xfn_frame_stale_copy"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [1, 1, 5],
            [1, 4, 5],
            [19, 5],
            [3, 1, 8, 7],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-pop-rbp-rbx",
            "xfn_frame_pop_rbp_rbx",
            2,
            True,
            [0, "xfn_frame_pop_rbp_rbx"],
            [18, 5],
            [1, 5, 4],
            [1, 4, 5],
            [19, 5],
            [1, 10, 5],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 3, 10],
            [9, "rt_b_cons"],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-guard-rbx",
            "xfn_frame_guard_rbx",
            2,
            True,
            [0, "xfn_frame_guard_rbx"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 3, 5],
            [13, 3, 7],
            [5, "ne", 9],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-guard-imul-rbx",
            "xfn_frame_guard_imul_rbx",
            2,
            True,
            [0, "xfn_frame_guard_imul_rbx"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 3, 5],
            [13, 3, 7],
            [5, "ne", 9],
            [4, 11, 1],
            [37, 3, 11],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-zero-guard-rbx",
            "xfn_frame_zero_guard_rbx",
            2,
            True,
            [0, "xfn_frame_zero_guard_rbx"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 3, 5],
            [28, 3, 3],
            [5, "ne", 9],
            [4, 11, 1],
            [37, 3, 11],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-catch-chain-forged",
            "xfn_frame_chain_forged",
            0,
            True,
            [0, "xfn_frame_chain_forged"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [71, 208, 7],
            [70, 1, 208],
            [14, 2, 1, 32],
            [3, 2, 8, 5],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-catch-chain-imm",
            "xfn_frame_chain_imm",
            0,
            True,
            [0, "xfn_frame_chain_imm"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [20, 7],
            [20, 7],
            [150, 208, 64],
            [1, 4, 5],
            [19, 5],
            [21]
        )
    ]

# Negative MIR tests 966..977 (W8-7): a static closure record (`xclo_*`, 40 bytes, no captured slot) never reaches a
# closure body that reads its captured values from r10: not through its own code word, a closure dispatcher or another
# function, not as the environment of a direct, rt_tail_guard or back-edge transfer (spilled to the frame or merged by
# cmov included), and a same-unit static record names a function the dump defines (xav-sclo-err).
# local
def xav_air_neg_group_46() -> list[Any]:
    return [
        cons(
            "air-mir-neg-w87-sclo-codeword-call",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_w87c_1",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87c_1"],
                            [15, 7, "xclo_lam_t_8701"],
                            [11, 7, 4],
                            [14, 11, 7, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87x"],
                            [1, 10, 7],
                            [2, 11, 10, 4],
                            [60, 11],
                            [0, ".Lw87x"],
                            [21]
                        ]
                    ],
                    ["xfn_lam_8701", 0, 80, True, [[0, "xfn_lam_8701"], [2, 0, 10, 36], [21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-callclo",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_w87c_2",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87c_2"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [15, 7, "xclo_lam_f3_8702"],
                            [11, 7, 4],
                            [4, 6, 0],
                            [4, 2, 0],
                            [9, "rt_call_clo"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    ["xfn_lam_8702", 0, 80, True, [[0, "xfn_lam_8702"], [2, 0, 10, 36], [21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-pass-value",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_w87c_3",
                        0,
                        80,
                        True,
                        [[0, "xfn_w87c_3"], [15, 7, "xclo_lam_t_8703"], [11, 7, 4], [7, "xfn_w87c_3b"]]
                    ],
                    [
                        "xfn_w87c_3b",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87c_3b"],
                            [14, 11, 7, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87x"],
                            [1, 10, 7],
                            [2, 11, 10, 4],
                            [60, 11],
                            [0, ".Lw87x"],
                            [21]
                        ]
                    ],
                    ["xfn_lam_8703", 0, 80, True, [[0, "xfn_lam_8703"], [2, 0, 10, 36], [21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-direct-env",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_w87c_4",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87c_4"],
                            [15, 10, "xclo_w87c_4"],
                            [11, 10, 4],
                            [14, 11, 10, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87x"],
                            [7, "xfn_lam_8704"],
                            [0, ".Lw87x"],
                            [21]
                        ]
                    ],
                    ["xfn_lam_8704", 0, 80, True, [[0, "xfn_lam_8704"], [2, 0, 10, 36], [21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-back-edge",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_w87c_5",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87c_5"],
                            [14, 11, 7, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87x"],
                            [1, 10, 7],
                            [2, 11, 10, 4],
                            [60, 11],
                            [0, ".Lw87x"],
                            [21]
                        ]
                    ],
                    [
                        "xfn_lam_8705",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_lam_8705"],
                            [2, 0, 10, 36],
                            [10, 0, 0],
                            [5, "e", ".Lw87q"],
                            [15, 10, "xclo_w87c_5"],
                            [11, 10, 4],
                            [14, 11, 10, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87q"],
                            [7, "xfn_lam_8705"],
                            [0, ".Lw87q"],
                            [21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-tailguard-entry",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_w87c_6",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87c_6"],
                            [15, 10, "xclo_w87c_6"],
                            [11, 10, 4],
                            [14, 11, 10, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87x"],
                            [15, 11, "xfn_lam_8706"],
                            [4, 0, 1],
                            [7, "rt_tail_guard"],
                            [0, ".Lw87x"],
                            [21]
                        ]
                    ],
                    ["xfn_lam_8706", 0, 80, True, [[0, "xfn_lam_8706"], [2, 0, 10, 36], [21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-spill-env",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_w87c_7",
                        1,
                        80,
                        True,
                        [
                            [0, "xfn_w87c_7"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [12, 4, 8],
                            [15, 7, "xclo_w87c_7"],
                            [11, 7, 4],
                            [3, 5, -16, 7],
                            [2, 10, 5, -16],
                            [14, 11, 10, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87x"],
                            [9, "xfn_lam_8707"],
                            [0, ".Lw87x"],
                            [142, 5, -16, 7],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    ["xfn_lam_8707", 0, 80, True, [[0, "xfn_lam_8707"], [2, 0, 10, 36], [21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-cmov-env",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_w87c_8",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87c_8"],
                            [15, 6, "xclo_w87c_8"],
                            [11, 6, 4],
                            [10, 1, 0],
                            [76, "e", 7, 6],
                            [14, 11, 7, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87x"],
                            [1, 10, 7],
                            [7, "xfn_lam_8708"],
                            [0, ".Lw87x"],
                            [21]
                        ]
                    ],
                    ["xfn_lam_8708", 0, 80, True, [[0, "xfn_lam_8708"], [2, 0, 10, 36], [21]]]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-w87-sclo-undefined",
            "xfn_w87c_9",
            0,
            True,
            [0, "xfn_w87c_9"],
            [15, 7, "xclo_lam_t_8709"],
            [11, 7, 4],
            [14, 11, 7, -4],
            [13, 11, 7],
            [5, "ne", ".Lw87x"],
            [1, 10, 7],
            [2, 11, 10, 4],
            [60, 11],
            [0, ".Lw87x"],
            [21]
        ),
        cons(
            "air-mir-neg-w87-sclo-toplevel-reader",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_w87c_10",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87c_10"],
                            [15, 7, "xclo_w87c_10r"],
                            [11, 7, 4],
                            [14, 11, 7, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87x"],
                            [1, 10, 7],
                            [2, 11, 10, 4],
                            [60, 11],
                            [0, ".Lw87x"],
                            [21]
                        ]
                    ],
                    ["xfn_w87c_10r", 0, 80, True, [[0, "xfn_w87c_10r"], [2, 0, 10, 36], [21]]],
                    [
                        "xfn_w87c_10p",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87c_10p"],
                            [14, 11, 7, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87y"],
                            [1, 10, 7],
                            [7, "xfn_w87c_10r"],
                            [0, ".Lw87y"],
                            [21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-objpfx-lambda",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_w87c_11",
                        0,
                        80,
                        True,
                        [[0, "xfn_w87c_11"], [15, 7, "o5a1_xclo_lam_f2_8711"], [11, 7, 4], [7, "xfn_w87c_3b"]]
                    ],
                    [
                        "xfn_w87c_3b",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87c_3b"],
                            [14, 11, 7, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87x"],
                            [1, 10, 7],
                            [2, 11, 10, 4],
                            [60, 11],
                            [0, ".Lw87x"],
                            [21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-forwarding-reader",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_w87c_12",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87c_12"],
                            [15, 7, "xclo_lam_t_8712"],
                            [11, 7, 4],
                            [14, 11, 7, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87x"],
                            [1, 10, 7],
                            [2, 11, 10, 4],
                            [60, 11],
                            [0, ".Lw87x"],
                            [21]
                        ]
                    ],
                    ["xfn_lam_8712", 0, 80, True, [[0, "xfn_lam_8712"], [7, "xfn_lam_8713"]]],
                    ["xfn_lam_8713", 0, 80, True, [[0, "xfn_lam_8713"], [2, 0, 10, 36], [21]]]
                ]
            ]
        )
    ]

# Negative MIR tests 986..997 (R85 / R85b / R85c / R85d): cross-unit exported entries (`xfn:*`), XAO top-level entries
# (`xfn_xa_top_*`), and bare whole-program top-level functions (`xfn_*` outside `xfn_lam_*`) may never read r10 on
# entry even when grounded locally; mid-function `xfn_*`/`xfn:*` label definitions are forbidden; Tier A `lea-rip`
# refuses undefined non-exported code labels; and every `<pfx>xclo_lam_*` static closure record is unit-private.
# local
def xav_air_neg_group_47() -> list[Any]:
    return [
        cons(
            "air-mir-neg-r85-ext-xfn-colon-reader",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    ["xfn:r85g1", 0, 80, True, [[0, "xfn:r85g1"], [15, 11, "xfn:r85e1"], [21]]],
                    ["xfn:r85e1", 0, 80, True, [[0, "xfn:r85e1"], [2, 0, 10, 36], [21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-r85-ext-xfn-colon-fwd",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    ["xfn:r85g2", 0, 80, True, [[0, "xfn:r85g2"], [15, 11, "xfn:r85e2"], [21]]],
                    ["xfn:r85e2", 0, 80, True, [[0, "xfn:r85e2"], [7, "xfn_lam_8502"]]],
                    ["xfn_lam_8502", 0, 80, True, [[0, "xfn_lam_8502"], [2, 0, 10, 36], [21]]]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-lrip-bare-xfn",
            "xfn_r85b1",
            0,
            True,
            [0, "xfn_r85b1"],
            [4, 10, 42],
            [15, 11, "xfn_evil"],
            [60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-lrip-lam",
            "xfn_r85b2",
            0,
            True,
            [0, "xfn_r85b2"],
            [4, 10, 42],
            [15, 11, "xfn_lam_77"],
            [60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-lrip-pfxlam",
            "xfn_r85b3",
            0,
            True,
            [0, "xfn_r85b3"],
            [4, 10, 42],
            [15, 11, "o5a1_xfn_lam_77"],
            [60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-lrip-dash-pfx",
            "xfn_r85b4",
            0,
            True,
            [0, "xfn_r85b4"],
            [4, 10, 42],
            [15, 11, "o-5_xfn:evil"],
            [60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-sclo-pfxlam-noncanon",
            "xfn_r85b5",
            0,
            True,
            [0, "xfn_r85b5"],
            [15, 0, "o5a1_xclo_lam_foo"],
            [11, 0, 4],
            [21]
        ),
        cons(
            "air-mir-neg-r85c-mid-xfn-colon-lbl",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn:r85cg",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn:r85cg"],
                            [14, 11, 7, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lr85x"],
                            [1, 10, 7],
                            [0, "xfn:mid"],
                            [2, 0, 10, 36],
                            [0, ".Lr85x"],
                            [21]
                        ]
                    ]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-r85c-mid-xfn-pfx-lbl",
            "xfn_r85c2",
            0,
            True,
            [0, "xfn_r85c2"],
            [0, "o5a1_xfn_mid"],
            [21]
        ),
        cons(
            "air-mir-neg-r85c-xaotop-reader",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    ["xfn_r85c3", 0, 80, True, [[0, "xfn_r85c3"], [15, 11, "xfn_xa_top_o9c3_"], [21]]],
                    ["xfn_xa_top_o9c3_", 0, 80, True, [[0, "xfn_xa_top_o9c3_"], [2, 0, 10, 36], [21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-r85d-wp-top-reader",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    ["xfn_r85d1", 0, 80, True, [[0, "xfn_r85d1"], [15, 11, "xfn_r85d1e"], [21]]],
                    ["xfn_r85d1e", 0, 80, True, [[0, "xfn_r85d1e"], [2, 0, 10, 36], [21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-r85d-wp-top-fwd",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    ["xfn_r85d2", 0, 80, True, [[0, "xfn_r85d2"], [15, 11, "xfn_r85d2e"], [21]]],
                    ["xfn_r85d2e", 0, 80, True, [[0, "xfn_r85d2e"], [7, "xfn_lam_85d2"]]],
                    ["xfn_lam_85d2", 0, 80, True, [[0, "xfn_lam_85d2"], [2, 0, 10, 36], [21]]]
                ]
            ]
        )
    ]

# W9-3 negative case `name`: a framed function `fname` that allocates a heap closure for `code` with `nenv` captured
# slots (rt_alloc_clo), guards it, makes it the environment r10 (rdi no longer the code address) and then runs
# `tail` (the transfer under test, from instruction 15), plus the extra function entries `more`.
# local
def xav_w93_heap(name: str, fname: str, code: str, nenv: int, tail_2: list[Any], more: list[Any]) -> list[Any]:
    return cons(
        name,
        [
            sym("xa-air-mir-dump"),
            "neg",
            None,
            None,
            cons(
                [
                    fname,
                    0,
                    80,
                    True,
                    append(
                        [
                            [0, fname],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [15, 7, code],
                            [4, 6, 8],
                            [4, 2, nenv],
                            [4, 1, 7],
                            [9, "rt_alloc_clo"],
                            [14, 11, 0, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw93x"],
                            [1, 10, 0],
                            [4, 7, 8]
                        ],
                        append(tail_2, [[0, ".Lw93x"], [1, 4, 5], [19, 5], [21]])
                    )
                ],
                more
            )
        ]
    )

# W9-3 fixture: the unframed function entry `fname` whose body is `insts` after its entry label.
# local
def xav_w93_fn(fname: str, insts: list[Any]) -> list[Any]:
    return [fname, 0, 80, True, cons([0, fname], insts)]

# W9-3 closure body `fname` that copies its environment r10 into rsi (as compiled lambdas do), loads its first
# captured slot as a closure, calls it after an arity-`k` guard and dereferences the call result: rsi is an argument
# of that call (and the result may be the environment) only when `k` is at least 2 (xav-amir-clo-arity-mask).
# local
def xav_w93_clo_reader(fname: str, k: int) -> list[Any]:
    return xav_w93_fn(fname, [
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [1, 6, 10],
        [2, 0, 10, 36],
        [14, 11, 0, -4],
        [13, 11, 7],
        [5, "ne", ".Lw93q"],
        [2, 11, 0, 12],
        [10, 11, k],
        [5, "ne", ".Lw93q"],
        [1, 10, 0],
        [1, 7, 0],
        [2, 11, 0, 4],
        [59, 11],
        [2, 1, 0, 7],
        [0, ".Lw93q"],
        [1, 4, 5],
        [19, 5],
        [21]
    ])

# Negative suite group 48 (W9-3): a closure body that reads r10 on entry is entered only through the code word of its
# own closure (or by itself with its unmodified entry r10): another function's guarded heap closure, a static record
# laundered through a call return or the heap, and a jump back with another closure are refused.
# local
def xav_air_neg_group_48() -> list[Any]:
    return [
        xav_w93_heap("air-mir-neg-w93-heap-other-direct-jmp", "xfn_w93c_1", "xfn_lam_9301o", 0, [[1, 4, 5], [19, 5], [7, "xfn_lam_9301"]], [xav_w93_fn("xfn_lam_9301o", [[4, 0, 7], [21]]), xav_w93_fn("xfn_lam_9301", [[2, 0, 10, 36], [21]])]),
        xav_w93_heap("air-mir-neg-w93-heap-other-direct-call", "xfn_w93c_2", "xfn_lam_9302o", 0, [[9, "xfn_lam_9302"]], [xav_w93_fn("xfn_lam_9302o", [[4, 0, 7], [21]]), xav_w93_fn("xfn_lam_9302", [[2, 0, 10, 36], [21]])]),
        xav_w93_heap("air-mir-neg-w93-heap-other-tailguard-entry", "xfn_w93c_3", "xfn_lam_9303o", 0, [[1, 4, 5], [19, 5], [15, 11, "xfn_lam_9303"], [4, 0, 1], [7, "rt_tail_guard"]], [xav_w93_fn("xfn_lam_9303o", [[4, 0, 7], [21]]), xav_w93_fn("xfn_lam_9303", [[2, 0, 10, 36], [21]])]),
        xav_w93_heap("air-mir-neg-w93-heap-other-callr-entry", "xfn_w93c_4", "xfn_lam_9304o", 0, [[15, 11, "xfn_lam_9304"], [59, 11]], [xav_w93_fn("xfn_lam_9304o", [[4, 0, 7], [21]]), xav_w93_fn("xfn_lam_9304", [[2, 0, 10, 36], [21]])]),
        xav_w93_heap("air-mir-neg-w93-heap-other-jcc", "xfn_w93c_5", "xfn_lam_9305o", 0, [[1, 4, 5], [19, 5], [10, 7, 0], [5, "e", "xfn_lam_9305"], [21]], [xav_w93_fn("xfn_lam_9305o", [[4, 0, 7], [21]]), xav_w93_fn("xfn_lam_9305", [[2, 0, 10, 36], [21]])]),
        cons(
            "air-mir-neg-w93-param-direct-jmp",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    xav_w93_fn("xfn_w93c_6", [
                        [14, 11, 7, -4],
                        [13, 11, 7],
                        [5, "ne", ".Lw93x"],
                        [1, 10, 7],
                        [7, "xfn_lam_9306"],
                        [0, ".Lw93x"],
                        [21]
                    ]),
                    xav_w93_fn("xfn_lam_9306", [[2, 0, 10, 36], [21]])
                ]
            ]
        ),
        cons(
            "air-mir-neg-w93-launder-call-return",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    xav_w93_fn("xfn_w93c_7", [
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 8],
                        [9, "xfn_w93c_7r"],
                        [14, 11, 0, -4],
                        [13, 11, 7],
                        [5, "ne", ".Lw93x"],
                        [1, 10, 0],
                        [9, "xfn_lam_9307"],
                        [0, ".Lw93x"],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]),
                    xav_w93_fn("xfn_w93c_7r", [[15, 0, "xclo_w93c_7r"], [11, 0, 4], [21]]),
                    xav_w93_fn("xfn_lam_9307", [[2, 0, 10, 36], [21]])
                ]
            ]
        ),
        cons(
            "air-mir-neg-w93-launder-heap-store",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    xav_w93_fn("xfn_w93c_8", [
                        [15, 0, "xclo_w93c_8"],
                        [11, 0, 4],
                        [3, 7, 7, 0],
                        [2, 1, 7, 7],
                        [14, 11, 1, -4],
                        [13, 11, 7],
                        [5, "ne", ".Lw93x"],
                        [1, 10, 1],
                        [7, "xfn_lam_9308"],
                        [0, ".Lw93x"],
                        [21]
                    ]),
                    xav_w93_fn("xfn_lam_9308", [[2, 0, 10, 36], [21]])
                ]
            ]
        ),
        cons(
            "air-mir-neg-w93-back-edge-other-closure",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    xav_w93_fn("xfn_lam_9309", [
                        [2, 0, 10, 36],
                        [14, 11, 6, -4],
                        [13, 11, 7],
                        [5, "ne", ".Lw93q"],
                        [1, 10, 6],
                        [7, "xfn_lam_9309"],
                        [0, ".Lw93q"],
                        [21]
                    ])
                ]
            ]
        ),
        cons(
            "air-mir-neg-w93-self-call-other-closure",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    xav_w93_fn("xfn_lam_9310", [
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 8],
                        [2, 0, 10, 36],
                        [14, 11, 6, -4],
                        [13, 11, 7],
                        [5, "ne", ".Lw93q"],
                        [1, 10, 6],
                        [9, "xfn_lam_9310"],
                        [0, ".Lw93q"],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ])
                ]
            ]
        ),
        cons(
            "air-mir-neg-w93-self-tailguard-other-closure",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    xav_w93_fn("xfn_lam_9311", [
                        [2, 0, 10, 36],
                        [14, 11, 6, -4],
                        [13, 11, 7],
                        [5, "ne", ".Lw93q"],
                        [1, 10, 6],
                        [15, 11, "xfn_lam_9311"],
                        [4, 0, 1],
                        [7, "rt_tail_guard"],
                        [0, ".Lw93q"],
                        [21]
                    ])
                ]
            ]
        ),
        xav_w93_heap("air-mir-neg-w93-alloc-short", "xfn_w93c_12", "xfn_lam_9312", 1, [[2, 11, 10, 4], [59, 11]], [xav_w93_fn("xfn_lam_9312", [[2, 0, 10, 44], [21]])]),
        xav_w93_heap("air-mir-neg-w93-alloc-zero", "xfn_w93c_13", "xfn_lam_9313", 0, [[2, 11, 10, 4], [59, 11]], [xav_w93_fn("xfn_lam_9313", [[2, 0, 10, 36], [21]])]),
        cons(
            "air-mir-neg-w93-alloc-nonconst-nenv",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    xav_w93_fn("xfn_w93c_14", [
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 8],
                        [15, 7, "xfn_lam_9314"],
                        [1, 2, 6],
                        [4, 6, 8],
                        [4, 1, 7],
                        [9, "rt_alloc_clo"],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]),
                    xav_w93_fn("xfn_lam_9314", [[2, 0, 10, 36], [21]])
                ]
            ]
        ),
        xav_w93_heap("air-mir-neg-w93-alloc-indexed-env", "xfn_w93c_15", "xfn_lam_9315", 8, [[2, 11, 10, 4], [59, 11]], [xav_w93_fn("xfn_lam_9315", [[4, 1, 0], [44, 0, 10, 1], [21]])]),
        xav_w93_heap("air-mir-neg-w93-alloc-env-escape", "xfn_w93c_16", "xfn_lam_9316", 8, [[2, 11, 10, 4], [59, 11]], [xav_w93_fn("xfn_lam_9316", [[3, 7, 7, 10], [2, 0, 10, 36], [21]])]),
        xav_w93_heap("air-mir-neg-w93-alloc-env-launder-call", "xfn_w93c_17", "xfn_lam_9317", 8, [[2, 11, 10, 4], [59, 11]], [
            xav_w93_fn("xfn_lam_9317", [
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 8],
                [1, 7, 10],
                [9, "xfn_w93c_17i"],
                [2, 0, 0, 44],
                [1, 4, 5],
                [19, 5],
                [21]
            ]),
            xav_w93_fn("xfn_w93c_17i", [[1, 0, 7], [21]])
        ]),
        xav_w93_heap("air-mir-neg-w93-alloc-derived-offset", "xfn_w93c_18", "xfn_lam_9318", 1, [[2, 11, 10, 4], [59, 11]], [xav_w93_fn("xfn_lam_9318", [[14, 0, 10, 8], [2, 1, 0, 36], [21]])]),
        xav_w93_heap("air-mir-neg-w93-alloc-copy-read", "xfn_w93c_19", "xfn_lam_9319", 2, [[2, 11, 10, 4], [59, 11]], [xav_w93_fn("xfn_lam_9319", [[1, 1, 10], [2, 0, 1, 52], [21]])]),
        xav_w93_heap("air-mir-neg-w93-alloc-loop-pointer", "xfn_w93c_20", "xfn_lam_9320", 8, [[2, 11, 10, 4], [59, 11]], [xav_w93_fn("xfn_lam_9320", [[14, 0, 10, 36], [0, ".Lw93l"], [2, 1, 0, 0], [11, 0, 8], [10, 1, 7], [5, "ne", ".Lw93l"], [21]])]),
        xav_w93_heap("air-mir-neg-w93-alloc-undefined", "xfn_w93c_21", "xfn_lam_9321", 8, [[2, 11, 10, 4], [59, 11]], None),
        cons(
            "air-mir-neg-w93-alloc-tail-short",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    xav_w93_fn("xfn_w93c_22", [[15, 7, "xfn_lam_9322"], [4, 6, 8], [4, 2, 0], [4, 1, 7], [7, "rt_alloc_clo"]]),
                    xav_w93_fn("xfn_lam_9322", [[2, 0, 10, 36], [21]])
                ]
            ]
        ),
        xav_w93_heap("air-mir-neg-w93-alloc-env-closure-arg", "xfn_w93c_23", "xfn_lam_9323", 8, [[2, 11, 10, 4], [59, 11]], [xav_w93_clo_reader("xfn_lam_9323", 2)]),
        xav_w93_heap("air-mir-neg-w93-alloc-env-self-store", "xfn_w93c_24", "xfn_lam_9324", 1, [[2, 11, 10, 4], [59, 11]], [xav_w93_fn("xfn_lam_9324", [[3, 10, 36, 10], [2, 1, 10, 36], [2, 0, 1, 44], [21]])]),
        xav_w93_heap("air-mir-neg-w93-alloc-env-copy-self-store", "xfn_w93c_25", "xfn_lam_9325", 1, [[2, 11, 10, 4], [59, 11]], [xav_w93_fn("xfn_lam_9325", [[1, 0, 10], [3, 0, 36, 0], [2, 1, 10, 36], [2, 0, 1, 44], [21]])]),
        cons(
            "air-mir-neg-w93-alloc-arity-short",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    xav_w93_fn("xfn_w93c_26", [
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 8],
                        [15, 7, "xfn_lam_9326"],
                        [4, 6, 1],
                        [4, 2, 0],
                        [4, 1, 7],
                        [9, "rt_alloc_clo"],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]),
                    xav_w93_fn("xfn_lam_9326", [[1, 0, 6], [21]])
                ]
            ]
        ),
        cons(
            "air-mir-neg-w93-alloc-arity-nonconst",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    xav_w93_fn("xfn_w93c_27", [
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 8],
                        [15, 7, "xfn_lam_9327"],
                        [1, 6, 2],
                        [4, 2, 0],
                        [4, 1, 7],
                        [9, "rt_alloc_clo"],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]),
                    xav_w93_fn("xfn_lam_9327", [[1, 0, 7], [21]])
                ]
            ]
        ),
        xav_w93_heap("air-mir-neg-w93-head-only-reader-callr-entry", "xfn_w93c_28", "xfn_lam_9328o", 0, [[15, 11, "xfn_lam_9328"], [59, 11]], [xav_w93_fn("xfn_lam_9328o", [[4, 0, 7], [21]]), xav_w93_fn("xfn_lam_9328", [[2, 0, 10, 4], [21]])])
    ]

# Negative suite group 49 (R86), cases 1014..1020: a fixnum guard right after spilling the tested register,
# `(3 5 off tr) (13 tr 7) (5|6 ..)`, proves only that spill slot (xav-fx-guard-slot) and only on the ZF=1 edge; a
# spilled nil (`'nfx`) left unproven reloads as a pointer, so `sub 8` forges a raw word, and a raw spill stays raw.
# A zero-extended setcc, `(140 cc r) (141 r) (5|6 ..)`, proves r = 0 only on the edge where cc is false
# (xav-zero-guard-shape).
# local
def xav_air_neg_group_49() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-r86-fx-guard-spill-other-reg",
            "xfn_r86n1",
            2,
            True,
            [0, "xfn_r86n1"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 1, 7],
            [1, 2, 7],
            [3, 5, -56, 1],
            [13, 2, 7],
            [5, "ne", 9],
            [2, 0, 5, -56],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r86-fx-guard-spill-other-slot",
            "xfn_r86n2",
            2,
            True,
            [0, "xfn_r86n2"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 1, 7],
            [3, 5, -64, 1],
            [1, 2, 7],
            [3, 5, -56, 2],
            [13, 2, 7],
            [5, "ne", 9],
            [2, 0, 5, -64],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r86-fx-guard-spill-raw-slot",
            "xfn_r86n3",
            2,
            True,
            [0, "xfn_r86n3"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [1, 1, 7],
            [4, 11, 3],
            [37, 1, 11],
            [3, 5, -56, 1],
            [13, 1, 7],
            [5, "ne", 9],
            [2, 0, 5, -56],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r86-fx-guard-spill-polarity",
            "xfn_r86n4",
            2,
            True,
            [0, "xfn_r86n4"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [4, 1, 7],
            [3, 5, -56, 1],
            [13, 1, 7],
            [5, "ne", 1],
            [7, 9],
            [0, 1],
            [2, 0, 5, -56],
            [12, 0, 8],
            [3, 5, -24, 0],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r86-setcc-zero-polarity",
            "xfn_r86n5",
            2,
            True,
            [0, "xfn_r86n5"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [10, 7, 7],
            [140, "e", 6],
            [141, 6],
            [5, "e", 1],
            [7, 9],
            [0, 1],
            [3, 5, -24, 6],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r86-setcc-zero-other-reg",
            "xfn_r86n6",
            2,
            True,
            [0, "xfn_r86n6"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [10, 7, 7],
            [140, "e", 6],
            [141, 2],
            [5, "e", 9],
            [3, 5, -24, 6],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r86-setcc-zero-no-movzx",
            "xfn_r86n7",
            2,
            True,
            [0, "xfn_r86n7"],
            [18, 5],
            [1, 5, 4],
            [20, 2],
            [18, 3],
            [20, 7],
            [12, 4, 64],
            [10, 7, 7],
            [140, "e", 6],
            [5, "e", 9],
            [3, 5, -24, 6],
            [9, "rt_b_cons"],
            [0, 9],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        )
    ]

# Group 50 of fault-injected MIR negative tests: the SIB vector moves 210 (load) / 211 (store) keep the shape, index,
# scale and kind rules of the scalar SIB forms, never move a frame, thread-context, code-label or jump-table word into
# an XMM register, and never store through a frame or thread-context base or index.
# local
def xav_air_neg_group_50() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-sibvec-rsp-index",
            "xfn_sibvec_1021",
            0,
            True,
            [0, "xfn_sibvec_1021"],
            [1, 0, 7],
            [210, 0, 7, 4, 0, 0, 0],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-st-rsp-index",
            "xfn_sibvec_1022",
            0,
            True,
            [0, "xfn_sibvec_1022"],
            [1, 0, 7],
            [211, 7, 4, 0, 0, 0, 1],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-kind",
            "xfn_sibvec_1023",
            0,
            True,
            [0, "xfn_sibvec_1023"],
            [1, 0, 7],
            [210, 0, 7, 6, 0, 0, 4],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-scale",
            "xfn_sibvec_1024",
            0,
            True,
            [0, "xfn_sibvec_1024"],
            [1, 0, 7],
            [211, 7, 6, 0, 0, 4, 0],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-arity",
            "xfn_sibvec_1025",
            0,
            True,
            [0, "xfn_sibvec_1025"],
            [1, 0, 7],
            [210, 0, 7, 6, 0, 0],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-float-kind",
            "xfn_sibvec_1026",
            0,
            True,
            [0, "xfn_sibvec_1026"],
            [1, 0, 7],
            [211, 7, 6, 0, 0, 0, 1.5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-handler-xmm",
            "xfn_sibvec_1027",
            0,
            True,
            [0, "xfn_sibvec_1027"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [70, 1, 208],
            [10, 1, 0],
            [5, "e", 9],
            [14, 2, 1, 32],
            [70, 0, 0],
            [11, 0, 63392],
            [22, 2, 0],
            [5, "ae", "rt_err_catch_depth"],
            [7, 11],
            [0, 9],
            [70, 2, 0],
            [11, 2, 8704],
            [0, 11],
            [3, 2, 0, 1],
            [3, 2, 8, 5],
            [3, 2, 16, 4],
            [15, 0, 12],
            [3, 2, 24, 0],
            [71, 208, 2],
            [70, 1, 208],
            [4, 6, 0],
            [210, 15, 1, 6, 24, 0, 0],
            [80, 11, 15],
            [4, 2, 7],
            [4, 1, 7],
            [1, 0, 5],
            [59, 11],
            [70, 11, 208],
            [2, 11, 11, 0],
            [71, 208, 11],
            [1, 4, 5],
            [19, 5],
            [21],
            [0, 12],
            [4, 6, 7],
            [3, 0, 8, 6],
            [9, "rt_type_err"]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-frame-xmm",
            "xfn_sibvec_1028",
            0,
            True,
            [0, "xfn_sibvec_1028"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [70, 1, 208],
            [10, 1, 0],
            [5, "e", 9],
            [14, 2, 1, 32],
            [70, 0, 0],
            [11, 0, 63392],
            [22, 2, 0],
            [5, "ae", "rt_err_catch_depth"],
            [7, 11],
            [0, 9],
            [70, 2, 0],
            [11, 2, 8704],
            [0, 11],
            [3, 2, 0, 1],
            [3, 2, 8, 5],
            [3, 2, 16, 4],
            [15, 0, 12],
            [3, 2, 24, 0],
            [71, 208, 2],
            [70, 1, 208],
            [4, 6, 0],
            [210, 15, 1, 6, 8, 0, 1],
            [80, 10, 15],
            [3, 10, 8, 6],
            [70, 11, 208],
            [2, 11, 11, 0],
            [71, 208, 11],
            [4, 0, 7],
            [1, 4, 5],
            [19, 5],
            [21],
            [0, 12],
            [9, "rt_type_err"]
        ),
        xav_amir_neg_jtbl("air-mir-neg-sibvec-jtbl-xmm", "xfn_sibvec_1029", 0, True, [["xjtbl_1029", "xjta_1029"]], [0, "xfn_sibvec_1029"], [18, 5], [1, 5, 4], [20, 0], [4, 1, 0], [15, 10, "xjtbl_1029"], [210, 0, 10, 1, 0, 0, 0], [80, 11, 0], [4, 10, 7], [1, 0, 5], [59, 11], [4, 1, 0], [10, 1, 1], [5, "ae", "rt_type_err"], [15, 10, "xjtbl_1029"], [44, 11, 10, 1], [60, 11], [0, "xjta_1029"], [4, 0, 7], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg(
            "air-mir-neg-sibvec-frame-base-store",
            "xfn_sibvec_1030",
            0,
            True,
            [0, "xfn_sibvec_1030"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 56],
            [1, 1, 5],
            [211, 1, 2, 7, 0, 0, 0],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-frame-index-store",
            "xfn_sibvec_1031",
            0,
            True,
            [0, "xfn_sibvec_1031"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 56],
            [1, 2, 5],
            [211, 1, 2, 7, 16, 0, 1],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-tc-store",
            "xfn_sibvec_1032",
            0,
            True,
            [0, "xfn_sibvec_1032"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [70, 2, 0],
            [4, 1, 0],
            [211, 2, 1, 7, 0, 3, 3],
            [1, 4, 5],
            [19, 5],
            [21]
        )
    ]

# Group 51 of fault-injected MIR negative tests: closure stack-slot spill/reload guards (`st-p`, pre-spill must-equality,
# and guarded-register spill) never accept forged, aliased, partial-path, post-call, modified-reg, or unscanned slots.
# local
def xav_air_neg_group_51() -> list[Any]:
    return [
        xav_amir_neg(
            "air-mir-neg-r142-spill-and-guard-forged",
            "xfn_r142_1",
            1,
            True,
            [0, "xfn_r142_1"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [12, 4, 8],
            [11, 7, 8],
            [3, 5, -16, 7],
            [31, 7, 7],
            [10, 7, 4],
            [5, "ne", ".Lr142x"],
            [2, 10, 5, -16],
            [2, 11, 10, 4],
            [59, 11],
            [0, ".Lr142x"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r142-spill-and-guard-overwrite",
            "xfn_r142_2",
            1,
            True,
            [0, "xfn_r142_2"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [12, 4, 8],
            [3, 5, -16, 7],
            [31, 7, 7],
            [10, 7, 4],
            [5, "ne", ".Lr142x"],
            [11, 6, 8],
            [3, 5, -16, 6],
            [2, 10, 5, -16],
            [2, 11, 10, 4],
            [59, 11],
            [0, ".Lr142x"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r142-prespill-alias-clobber",
            "xfn_r142_3",
            1,
            True,
            [0, "xfn_r142_3"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [12, 4, 8],
            [3, 5, -16, 7],
            [14, 0, 5, -16],
            [3, 0, 0, 6],
            [4, 0, 7],
            [14, 11, 7, -4],
            [13, 11, 7],
            [5, "ne", ".Lr142x"],
            [1, 7, 6],
            [2, 10, 5, -16],
            [2, 11, 10, 4],
            [59, 11],
            [0, ".Lr142x"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r142-prespill-one-branch",
            "xfn_r142_4",
            1,
            True,
            [0, "xfn_r142_4"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [20, 7],
            [10, 6, 0],
            [5, "e", ".Lr142j"],
            [3, 5, -16, 7],
            [0, ".Lr142j"],
            [14, 11, 7, -4],
            [13, 11, 7],
            [5, "ne", ".Lr142x"],
            [1, 7, 6],
            [2, 10, 5, -16],
            [2, 11, 10, 4],
            [59, 11],
            [0, ".Lr142x"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r142-prespill-after-call",
            "xfn_r142_5",
            1,
            True,
            [0, "xfn_r142_5"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [12, 4, 8],
            [3, 5, -16, 7],
            [9, "rt_b_car"],
            [1, 7, 0],
            [14, 11, 7, -4],
            [13, 11, 7],
            [5, "ne", ".Lr142x"],
            [2, 10, 5, -16],
            [2, 11, 10, 4],
            [59, 11],
            [0, ".Lr142x"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r142-prespill-reg-modified",
            "xfn_r142_6",
            1,
            True,
            [0, "xfn_r142_6"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [12, 4, 8],
            [3, 5, -16, 7],
            [1, 7, 6],
            [14, 11, 7, -4],
            [13, 11, 7],
            [5, "ne", ".Lr142x"],
            [2, 10, 5, -16],
            [2, 11, 10, 4],
            [59, 11],
            [0, ".Lr142x"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r142-guard-spill-unscanned-gc",
            "xfn_r142_7",
            1,
            True,
            [0, "xfn_r142_7"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [20, 7],
            [12, 4, 16],
            [14, 11, 7, -4],
            [13, 11, 7],
            [5, "ne", ".Lr142x"],
            [3, 5, -24, 7],
            [9, "rt_b_cons"],
            [2, 10, 5, -24],
            [2, 11, 10, 4],
            [59, 11],
            [0, ".Lr142x"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-d4a-in8-raw-root",
            "xfn_d4a_1",
            1,
            True,
            [0, "xfn_d4a_1"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [12, 4, 8],
            [142, 5, -16, 7],
            [4, 0, 8],
            [227],
            [3, 5, -16, 0],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-d4a-rdmsr-raw-root",
            "xfn_d4a_2",
            1,
            True,
            [0, "xfn_d4a_2"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [12, 4, 8],
            [142, 5, -16, 7],
            [4, 2, 8],
            [233],
            [3, 5, -16, 2],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-d4a-rdrand-raw-root",
            "xfn_d4a_3",
            1,
            True,
            [0, "xfn_d4a_3"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [12, 4, 8],
            [142, 5, -16, 7],
            [4, 0, 8],
            [235, 0],
            [3, 5, -16, 0],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-div32-raw-root",
            "xfn_div32_1",
            1,
            True,
            [0, "xfn_div32_1"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [12, 4, 8],
            [142, 5, -16, 7],
            [4, 0, 8],
            [163, 2, 2],
            [238, 11],
            [3, 5, -16, 0],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-vinserti128-imm2",
            "xfn_avx2_1",
            0,
            True,
            [0, "xfn_avx2_1"],
            [257, 0, 1, 2, 2],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-vextracti128-imm2",
            "xfn_avx2_2",
            0,
            True,
            [0, "xfn_avx2_2"],
            [258, 0, 1, 2],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-vpsrlq-imm256",
            "xfn_avx2_3",
            0,
            True,
            [0, "xfn_avx2_3"],
            [253, 0, 1, 256],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-vmovq-frame-escape",
            "xfn_avx2_4",
            0,
            True,
            [0, "xfn_avx2_4"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [259, 0, 5],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-vmovq-raw-root",
            "xfn_avx2_5",
            1,
            True,
            [0, "xfn_avx2_5"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [12, 4, 8],
            [142, 5, -16, 7],
            [4, 0, 8],
            [260, 0, 1],
            [3, 5, -16, 0],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-op264-oob",
            "xfn_avx2_6",
            0,
            True,
            [0, "xfn_avx2_6"],
            [273, 0, 1],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-roundsd-imm256",
            "xfn_rnd_imm",
            0,
            True,
            [0, "xfn_rnd_imm"],
            [262, 0, 1, 256],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-vprolq-imm256",
            "xfn_vprol_imm",
            0,
            True,
            [0, "xfn_vprol_imm"],
            [265, 0, 1, 256],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r16-op261-r12",
            "xfn_r16_op261",
            0,
            True,
            [0, "xfn_r16_op261"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 16],
            [261, 12, 5, -16],
            [4, 0, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-wr-slow-r10-fp",
            "xfn_wr_slow_fp",
            0,
            True,
            [0, "xfn_wr_slow_fp"],
            [1, 10, 5],
            [9, "rt_x64_wr_slow"],
            [4, 0, 7],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-wr-slow-r10-raw-ret",
            "xfn_wr_slow_raw",
            0,
            True,
            [0, "xfn_wr_slow_raw"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [12, 4, 16],
            [1, 10, 7],
            [9, "rt_x64_wr_slow"],
            [3, 5, -24, 10],
            [4, 7, 16],
            [9, "rt_alloc"],
            [4, 0, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-wr-slow-r11-dead",
            "xfn_wr_slow_r11",
            0,
            True,
            [0, "xfn_wr_slow_r11"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [12, 4, 16],
            [1, 11, 7],
            [1, 10, 7],
            [9, "rt_x64_wr_slow"],
            [3, 5, -24, 11],
            [4, 7, 16],
            [9, "rt_alloc"],
            [4, 0, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-wr-slow-r10-uninit",
            "xfn_wr_slow_u",
            0,
            True,
            [0, "xfn_wr_slow_u"],
            [9, "rt_x64_wr_slow"],
            [4, 0, 7],
            [21]
        ),
        cons(
            "air-neg-vpack-bad-ty",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("a"), sym("f64")], [sym("b"), sym("f64")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("a"), sym("f64")], [sym("b"), sym("f64")]],
                        [
                            sym("="),
                            [sym("v"), [sym("v"), sym("i64"), 2]],
                            [sym("v.pack"), [sym("type"), [sym("v"), sym("i64"), 2]], sym("a"), sym("b")]
                        ],
                        [sym("ret"), [sym("i"), 7]]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-vpackh-scalar",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("a"), sym("f64")], [sym("b"), sym("f64")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("a"), sym("f64")], [sym("b"), sym("f64")]],
                        [
                            sym("="),
                            [sym("v"), [sym("v"), sym("f64"), 2]],
                            [sym("v.packh"), [sym("type"), [sym("v"), sym("f64"), 2]], sym("a"), sym("b")]
                        ],
                        [sym("ret"), [sym("i"), 7]]
                    ]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-r17-bt-je",
            "xfn_r17_bt1",
            0,
            True,
            [0, "xfn_r17_bt1"],
            [263, 7, 6],
            [5, "e", ".Lb"],
            [4, 0, 7],
            [21],
            [0, ".Lb"],
            [4, 0, 15],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r17-bt-jne",
            "xfn_r17_bt2",
            0,
            True,
            [0, "xfn_r17_bt2"],
            [263, 7, 6],
            [5, "ne", ".Lb"],
            [4, 0, 7],
            [21],
            [0, ".Lb"],
            [4, 0, 15],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r17-bt-jl",
            "xfn_r17_bt3",
            0,
            True,
            [0, "xfn_r17_bt3"],
            [263, 7, 6],
            [5, "l", ".Lb"],
            [4, 0, 7],
            [21],
            [0, ".Lb"],
            [4, 0, 15],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r17-bt-cmove",
            "xfn_r17_bt4",
            0,
            True,
            [0, "xfn_r17_bt4"],
            [263, 7, 6],
            [76, "e", 0, 7],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r17-bt-self-undef",
            "xfn_r17_bt5",
            0,
            True,
            [0, "xfn_r17_bt5"],
            [263, 10, 10],
            [5, "b", ".Lb"],
            [4, 0, 7],
            [21],
            [0, ".Lb"],
            [4, 0, 15],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r17-bt-merge",
            "xfn_r17_bt6",
            0,
            True,
            [0, "xfn_r17_bt6"],
            [263, 7, 6],
            [5, "b", ".La"],
            [0, ".La"],
            [5, "e", ".Lx"],
            [4, 0, 7],
            [21],
            [0, ".Lx"],
            [4, 0, 15],
            [21]
        )
    ]

# A two-function AArch64 MIR dump of the function entries of single-function dumps `d1` and `d2` (xav-a64-dump,
# xav-a64-w6-catch-fn), verified in that order.
# local
def xav_a64_r159b_dump2(d1: list[Any], d2: list[Any]) -> list[Any]:
    return [sym("xa-air-a64-mir-dump"), "a64-test", None, None, [head(nth(4, d1)), head(nth(4, d2))]]

# A thrower `tn` that runs `pre`, then delivers nil to rt_unwind_return, and a catcher `kn` (xav-a64-w6-catch-fn) that
# calls it and runs `hnd` in its handler: whatever the thrower leaves in a caller-saved register reaches the handler.
# local
def xav_a64_r159b_throw(tn: str, pre: list[Any], kn: str, hnd: list[Any]) -> list[Any]:
    return xav_a64_r159b_dump2(xav_a64_dump(
        tn,
        append(
            [[sym("lbl"), tn], [sym("stp-pre"), 29, 30, 31, -2], [sym("mov-rr"), 29, 31]],
            append(pre, [[sym("movz"), 0, 7, 0], [sym("b"), "rt_unwind_return"]])
        )
    ), xav_a64_w6_catch_fn(kn, [[sym("bl"), tn]], hnd))

# A framed function that calls rt_b_car and then runs `body` before its epilogue.
# local
def xav_a64_r159b_call_fn(fname: str, body: list[Any]) -> list[Any]:
    return xav_a64_dump(
        fname,
        append(
            [
                [sym("lbl"), fname],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("bl"), "rt_b_car"]
            ],
            append(body, [[sym("mov-rr"), 31, 29], [sym("ldp-post"), 29, 30, 31, 2], [sym("ret")]])
        )
    )

# Negatives (R159b) on dead scratch: every x1..x25 is an unknown-offset pointer at a handler (rt_arena_unwind_to leaves
# x28 + 61440 in x17, a thrower may leave x28 or its catcher's x29 in x8 and x11..x17), and x16/x17 are after a call (a
# runtime routine may leave a TC pointer there). A dead x8 or x11..x17 may only be spilled whole to an own stack word,
# whose reloads (whole, partial, pair or FP/SIMD) and copies stay dead.
# local
def xav_a64_neg_r159b_cases() -> list[Any]:
    un = "store through unknown-offset frame/TC pointer x"
    es = "forbidden store escaping TC/frame/stack pointer to memory"
    return [
        [
            "a64-neg-r159b-x17-arena-tc",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159b01",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("sub-i12"), 17, 17, 15],
                    [sym("movz"), 0, 0, 0],
                    [sym("str-x"), 0, 17, 320],
                    [sym("str-x"), 0, 17, 496]
                ]
            ),
            ("xfn_r159b01@38: " + un + "17")
        ],
        [
            "a64-neg-r159b-twofn-tc-x8",
            True,
            xav_a64_r159b_throw("xfn_r159bt08", [[sym("mov-rr"), 8, 28]], "xfn_r159bk08", [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 8, 496]]),
            ("xfn_r159bk08@37: " + un + "8")
        ],
        [
            "a64-neg-r159b-twofn-tc-x11",
            True,
            xav_a64_r159b_throw("xfn_r159bt11", [[sym("mov-rr"), 11, 28]], "xfn_r159bk11", [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 11, 320]]),
            ("xfn_r159bk11@37: " + un + "11")
        ],
        [
            "a64-neg-r159b-twofn-tc-x12",
            True,
            xav_a64_r159b_throw("xfn_r159bt12", [[sym("mov-rr"), 12, 28]], "xfn_r159bk12", [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 12, 496]]),
            ("xfn_r159bk12@37: " + un + "12")
        ],
        [
            "a64-neg-r159b-twofn-tc-x13",
            True,
            xav_a64_r159b_throw("xfn_r159bt13", [[sym("mov-rr"), 13, 28]], "xfn_r159bk13", [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 13, 496]]),
            ("xfn_r159bk13@37: " + un + "13")
        ],
        [
            "a64-neg-r159b-twofn-tc-x14",
            True,
            xav_a64_r159b_throw("xfn_r159bt14", [[sym("mov-rr"), 14, 28]], "xfn_r159bk14", [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 14, 496]]),
            ("xfn_r159bk14@37: " + un + "14")
        ],
        [
            "a64-neg-r159b-twofn-tc-x15",
            True,
            xav_a64_r159b_throw("xfn_r159bt15", [[sym("mov-rr"), 15, 28]], "xfn_r159bk15", [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 15, 496]]),
            ("xfn_r159bk15@37: " + un + "15")
        ],
        [
            "a64-neg-r159b-twofn-tc-x17",
            True,
            xav_a64_r159b_throw("xfn_r159bt17", [[sym("mov-rr"), 17, 28]], "xfn_r159bk17", [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 17, 496]]),
            ("xfn_r159bk17@37: " + un + "17")
        ],
        [
            "a64-neg-r159b-twofn-fp-x11",
            True,
            xav_a64_r159b_throw("xfn_r159bt20", [[sym("ldr-x"), 11, 29, 0]], "xfn_r159bk20", [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 11, 8]]),
            ("xfn_r159bk20@37: " + un + "11")
        ],
        [
            "a64-neg-r159b-spill-reload-use",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159b02",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("stur-x"), 17, 29, -144],
                    [sym("ldur-x"), 17, 29, -144],
                    [sym("sub-i12"), 17, 17, 15],
                    [sym("movz"), 0, 0, 0],
                    [sym("str-x"), 0, 17, 320]
                ]
            ),
            ("xfn_r159b02@40: " + un + "17")
        ],
        [
            "a64-neg-r159b-spill-partial-overwrite",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159b03",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("stur-x"), 17, 29, -144],
                    [sym("movz"), 0, 0, 0],
                    [sym("stur-w"), 0, 29, -144],
                    [sym("ldur-x"), 17, 29, -144],
                    [sym("str-x"), 0, 17, 0]
                ]
            ),
            ("xfn_r159b03@40: " + un + "17")
        ],
        [
            "a64-neg-r159b-spill-merge-reload",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159b17",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("stur-x"), 17, 29, -144],
                    [sym("cbz"), 0, ".Lm"],
                    [sym("movz"), 1, 0, 0],
                    [sym("lbl"), ".Lm"],
                    [sym("ldur-x"), 17, 29, -144],
                    [sym("movz"), 0, 0, 0],
                    [sym("str-x"), 0, 17, 320]
                ]
            ),
            ("xfn_r159b17@42: " + un + "17")
        ],
        [
            "a64-neg-r159b-dead-overwritten-link",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159b18",
                [[sym("bl"), "rt_b_car"]],
                [[sym("ldr-x"), 11, 29, 0], [sym("stur-x"), 11, 29, -144]]
            ),
            ("xfn_r159b18@37: " + es)
        ],
        [
            "a64-neg-r159b-spill-fp-reload",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159b04",
                [[sym("bl"), "rt_b_car"]],
                [[sym("stur-x"), 17, 29, -144], [sym("ldur-d"), 0, 29, -144]]
            ),
            "xfn_r159b04@37: saved frame link escapes into an FP/SIMD register"
        ],
        [
            "a64-neg-r159b-spill-reload-other",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159b05",
                [[sym("bl"), "rt_b_car"]],
                [[sym("stur-x"), 11, 29, -144], [sym("ldur-x"), 12, 29, -144], [sym("str-x"), 0, 12, 0]]
            ),
            ("xfn_r159b05@38: " + un + "12")
        ],
        [
            "a64-neg-r159b-dead-heap-store",
            True,
            xav_a64_w6_catch_fn("xfn_r159b06", [[sym("bl"), "rt_b_car"]], [[sym("str-x"), 11, 0, 0]]),
            ("xfn_r159b06@36: " + es)
        ],
        [
            "a64-neg-r159b-dead-copy-callee-saved",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159b07",
                [[sym("bl"), "rt_b_car"]],
                [[sym("mov-rr"), 20, 11], [sym("stur-x"), 20, 29, -144]]
            ),
            ("xfn_r159b07@37: " + es)
        ],
        [
            "a64-neg-r159b-dead-merge-tc",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159b08",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("cbz"), 0, ".Lm"],
                    [sym("mov-rr"), 11, 28],
                    [sym("lbl"), ".Lm"],
                    [sym("stur-x"), 11, 29, -144]
                ]
            ),
            ("xfn_r159b08@39: " + es)
        ],
        [
            "a64-neg-r159b-postcall-x17-tc",
            True,
            xav_a64_dump(
                "xfn_r159b09",
                [
                    [sym("lbl"), "xfn_r159b09"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("bl"), "rt_b_car"],
                    [sym("sub-i12"), 17, 17, 15],
                    [sym("movz"), 0, 0, 0],
                    [sym("str-x"), 0, 17, 320],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            ("xfn_r159b09@6: " + un + "17")
        ],
        [
            "a64-neg-r159b-postcall-x16-tc",
            True,
            xav_a64_dump(
                "xfn_r159b10",
                [
                    [sym("lbl"), "xfn_r159b10"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("bl"), "rt_b_car"],
                    [sym("movz"), 0, 0, 0],
                    [sym("str-x"), 0, 16, 496],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            ("xfn_r159b10@5: " + un + "16")
        ],
        [
            "a64-neg-r159b-postcall-x17-escape",
            True,
            xav_a64_r159b_call_fn("xfn_r159b11", [[sym("str-x"), 17, 0, 0]]),
            ("xfn_r159b11@5: " + es)
        ],
        [
            "a64-neg-r159b-postcall-pair-spill",
            True,
            xav_a64_r159b_call_fn("xfn_r159b12", [[sym("stp-off"), 16, 17, 31, 0]]),
            ("xfn_r159b12@5: " + es)
        ]
    ]

# Negatives (R159b) on the receive and deliveries: a handler that tears down its frame and sets up another at a new x29
# revives no lane (the entry marker names the handler's own frame), and an exact tag-4 constant (a closure no
# allocation made) may not be delivered to a handler in x0 (rt_unwind_return by branch, conditional branch or call) or
# in a multi-value lane of an inline catch unwind tail.
# local
def xav_a64_neg_r159b_cases_b() -> list[Any]:
    fc = "is a forged closure (an exact tag-4 constant)"
    return [
        [
            "a64-neg-r159b-recv-frame-reset",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159b13",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("ldp-off"), 17, 16, 28, 27],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("cmp-r"), 16, 29],
                    [sym("movz"), 16, 7, 0],
                    [sym("ccmp-i"), 17, 1, 4, "eq"],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("str-x"), 1, 0, 0],
                    [sym("bl"), "rt_err_catch_depth"],
                    [sym("brk"), 0]
                ]
            ),
            "xfn_r159b13@46: forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-r159b-twofn-throw-forged-clo-x0",
            True,
            xav_a64_r159b_dump2(xav_a64_w6_catch_fn(
                "xfn_r159bk21",
                [[sym("bl"), "xfn_r159bt21"]],
                [[sym("movz"), 1, 0, 0], [sym("bl"), "rt_call_clo"]]
            ), xav_a64_dump(
                "xfn_r159bt21",
                [
                    [sym("lbl"), "xfn_r159bt21"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 4, 0],
                    [sym("movk"), 0, 4096, 1],
                    [sym("b"), "rt_unwind_return"]
                ]
            )),
            ("xfn_r159bt21@5: catch-return value x0 " + fc)
        ],
        [
            "a64-neg-r159b-tail-forged-clo-x1",
            True,
            xav_a64_dump(
                "xfn_r159b14",
                [
                    [sym("lbl"), "xfn_r159b14"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 1, 0],
                    [sym("movz"), 1, 4, 0],
                    [sym("movk"), 1, 4096, 1],
                    [sym("ldr-x"), 9, 28, 208],
                    [sym("cbz"), 9, "rt_unwind_return"],
                    [sym("movz"), 16, 2, 0],
                    [sym("str-x"), 16, 28, 216],
                    [sym("ldr-x"), 16, 9, 8],
                    [sym("str-x"), 16, 28, 224],
                    [sym("ldr-x"), 16, 9, 0],
                    [sym("str-x"), 16, 28, 208],
                    [sym("ldp-off"), 29, 16, 9, 1],
                    [sym("mov-rr"), 31, 16],
                    [sym("ldr-x"), 16, 9, 24],
                    [sym("br"), 16]
                ]
            ),
            "xfn_r159b14@14: catch unwind tail delivers a forged closure (an exact tag-4 constant) in x1"
        ],
        [
            "a64-neg-r159b-deliver-cbz-forged-clo",
            True,
            xav_a64_dump(
                "xfn_r159b15",
                [
                    [sym("lbl"), "xfn_r159b15"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 4, 0],
                    [sym("movk"), 0, 4096, 1],
                    [sym("cbz"), 4, "rt_unwind_return"],
                    [sym("movz"), 0, 0, 0],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            ("xfn_r159b15@5: catch-return value x0 " + fc)
        ],
        [
            "a64-neg-r159b-deliver-bl-forged-clo",
            True,
            xav_a64_dump(
                "xfn_r159b16",
                [
                    [sym("lbl"), "xfn_r159b16"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 4, 0],
                    [sym("movk"), 0, 4096, 1],
                    [sym("bl"), "rt_unwind_return"],
                    [sym("brk"), 0]
                ]
            ),
            ("xfn_r159b16@5: catch-return value x0 " + fc)
        ]
    ]

# Positives (R159b): the compiled call staging that saves and restores a dead x11 around a TC extra-argument store after
# a handler joins (through x29 and through a computed stack pointer), the save and restore of a dead x16 around a
# large-offset frame store after a call, and a copy of a dead scratch register spilled and reloaded.
# local
def xav_a64_r159b_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-r159b-staging-save-x11",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159bp1",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("stur-x"), 11, 29, -144],
                    [sym("ldur-x"), 11, 29, -16],
                    [sym("str-x"), 11, 28, 512],
                    [sym("ldur-x"), 11, 29, -144]
                ]
            )
        ],
        [
            "a64-pos-r159b-staging-save-x11-sp",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159bp2",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("sub-i"), 17, 29, 144],
                    [sym("str-x"), 11, 17, 0],
                    [sym("str-x"), 0, 28, 512],
                    [sym("sub-i"), 11, 29, 144],
                    [sym("ldr-x"), 11, 11, 0]
                ]
            )
        ],
        [
            "a64-pos-r159b-large-off-save-x16",
            True,
            xav_a64_r159b_call_fn("xfn_r159bp3", [
                [sym("stur-x"), 0, 29, -8],
                [sym("ldur-x"), 17, 29, -8],
                [sym("sub-i"), 31, 31, 16],
                [sym("str-x"), 16, 31, 0],
                [sym("sub-i"), 16, 29, 24],
                [sym("str-x"), 17, 16, 0],
                [sym("ldr-x"), 16, 31, 0],
                [sym("add-i"), 31, 31, 16],
                [sym("sub-i"), 31, 31, 16],
                [sym("str-x"), 16, 31, 0],
                [sym("sub-i"), 16, 29, 32],
                [sym("str-x"), 17, 16, 0],
                [sym("ldr-x"), 16, 31, 0],
                [sym("add-i"), 31, 31, 16]
            ])
        ],
        [
            "a64-pos-r159b-dead-copy-spill",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159bp4",
                [[sym("bl"), "rt_b_car"]],
                [[sym("mov-rr"), 12, 11], [sym("stur-x"), 12, 29, -144], [sym("ldur-x"), 12, 29, -144]]
            )
        ]
    ]

# A framed function with 32 bytes of locals that runs `body` before its epilogue (no call).
# local
def xav_a64_r159c_fn(fname: str, body: list[Any]) -> list[Any]:
    return xav_a64_dump(
        fname,
        append(
            [
                [sym("lbl"), fname],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32]
            ],
            append(body, [[sym("mov-rr"), 31, 29], [sym("ldp-post"), 29, 30, 31, 2], [sym("ret")]])
        )
    )

# Negatives (R159c) on sp bounces: a dead scratch spill (stack-word bit 4) or a static label address spill (bit 2)
# keeps its mark when sp rises over it and falls back (add-i / add-i12 / add-ext / ldp-post / mov sp, x29 / a call /
# the unwinder), so the reload is still an unknown-offset pointer, a refused FP/SIMD reload or a static address, and a
# stale reload below sp never regains the dead-spill permission.
# local
def xav_a64_neg_r159c_cases() -> list[Any]:
    uw = "read of unwritten stack bytes"
    bnc = [[sym("add-i"), 31, 31, 16], [sym("sub-i"), 31, 31, 16]]
    esc = [
        [sym("sub-i12"), 17, 17, 15],
        [sym("movz"), 0, 0, 0],
        [sym("str-x"), 0, 17, 320],
        [sym("str-x"), 0, 17, 496]
    ]
    return [
        [
            "a64-neg-r159c-postcall-x17-bounce",
            None,
            xav_a64_r159b_call_fn("xfn_r159c01", append([[sym("str-x"), 17, 31, 0]], append(bnc, cons([sym("ldr-x"), 17, 31, 0], esc)))),
            ("xfn_r159c01@8: " + uw)
        ],
        [
            "a64-neg-r159c-handler-x17-bounce",
            None,
            xav_a64_w6_catch_fn(
                "xfn_r159c02",
                [[sym("bl"), "rt_b_car"]],
                append([[sym("str-x"), 17, 31, 0]], append(bnc, cons([sym("ldr-x"), 17, 31, 0], esc)))
            ),
            ("xfn_r159c02@39: " + uw)
        ],
        [
            "a64-neg-r159c-twofn-fp-x11-bounce",
            None,
            xav_a64_r159b_throw("xfn_r159ct03", [[sym("ldr-x"), 11, 29, 0]], "xfn_r159bk03", append(
                [[sym("str-x"), 11, 31, 0]],
                append(bnc, [[sym("ldr-x"), 11, 31, 0], [sym("movz"), 0, 0, 0], [sym("str-x"), 0, 11, 8]])
            )),
            ("xfn_r159bk03@39: " + uw)
        ],
        [
            "a64-neg-r159c-bounce-fp-reload",
            None,
            xav_a64_r159b_call_fn("xfn_r159c04", append(
                [[sym("str-x"), 17, 31, 0]],
                append(
                    bnc,
                    [
                        [sym("ldr-d"), 0, 31, 0],
                        [sym("fmov-xd"), 1, 0],
                        [sym("sub-i12"), 1, 1, 15],
                        [sym("movz"), 0, 0, 0],
                        [sym("str-x"), 0, 1, 320]
                    ]
                )
            )),
            ("xfn_r159c04@8: " + uw)
        ],
        [
            "a64-neg-r159c-label-spill-bounce",
            None,
            xav_a64_r159c_fn("xfn_r159c05", append(
                [[sym("adr-lbl"), 1, "xfn_r159c05"], [sym("str-x"), 1, 31, 0]],
                append(bnc, [[sym("ldr-x"), 1, 31, 0], [sym("movz"), 0, 0, 0], [sym("str-x"), 0, 1, 0]])
            )),
            ("xfn_r159c05@8: " + uw)
        ],
        [
            "a64-neg-r159c-ldp-post-bounce",
            None,
            xav_a64_r159b_call_fn("xfn_r159c06", append(
                [
                    [sym("str-x"), 17, 31, 0],
                    [sym("ldp-post"), 1, 2, 31, 2],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("ldr-x"), 17, 31, 0]
                ],
                esc
            )),
            ("xfn_r159c06@6: " + uw)
        ],
        [
            "a64-neg-r159c-mov-sp-fp-bounce",
            None,
            xav_a64_r159b_call_fn("xfn_r159c07", append(
                [
                    [sym("str-x"), 17, 31, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("ldr-x"), 17, 31, 0]
                ],
                esc
            )),
            ("xfn_r159c07@8: " + uw)
        ],
        [
            "a64-neg-r159c-bounce-return-x0",
            None,
            xav_a64_r159b_call_fn("xfn_r159c08", append([[sym("str-x"), 17, 31, 0]], append(bnc, [[sym("ldr-x"), 0, 31, 0]]))),
            ("xfn_r159c08@8: " + uw)
        ],
        [
            "a64-neg-r159c-add-i12-bounce",
            None,
            xav_a64_dump(
                "xfn_r159c09",
                append(
                    [
                        [sym("lbl"), "xfn_r159c09"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("sub-i12"), 31, 31, 1],
                        [sym("bl"), "rt_b_car"],
                        [sym("str-x"), 17, 31, 0],
                        [sym("add-i12"), 31, 31, 1],
                        [sym("sub-i12"), 31, 31, 1],
                        [sym("ldr-x"), 17, 31, 0]
                    ],
                    append(esc, [[sym("mov-rr"), 31, 29], [sym("ldp-post"), 29, 30, 31, 2], [sym("ret")]])
                )
            ),
            ("xfn_r159c09@8: " + uw)
        ],
        [
            "a64-neg-r159c-add-ext-bounce",
            None,
            xav_a64_r159b_call_fn("xfn_r159c10", append(
                [
                    [sym("str-x"), 17, 31, 0],
                    [sym("movz"), 9, 16, 0],
                    [sym("add-ext"), 31, 31, 9],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("ldr-x"), 17, 31, 0]
                ],
                esc
            )),
            ("xfn_r159c10@9: " + uw)
        ],
        [
            "a64-neg-r159c-below-sp-reload-respill",
            None,
            xav_a64_r159b_call_fn("xfn_r159c11", [
                [sym("str-x"), 17, 31, 0],
                [sym("add-i"), 31, 31, 16],
                [sym("ldur-x"), 17, 31, -16],
                [sym("str-x"), 17, 31, 0]
            ]),
            "xfn_r159c11@8: forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-r159c-call-between-bounce",
            None,
            xav_a64_r159b_call_fn("xfn_r159c12", append(
                [
                    [sym("str-x"), 17, 31, 0],
                    [sym("add-i"), 31, 31, 16],
                    [sym("bl"), "rt_b_car"],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("ldr-x"), 17, 31, 0]
                ],
                esc
            )),
            ("xfn_r159c12@9: " + uw)
        ],
        [
            "a64-neg-r159c-label-pair-bounce",
            None,
            xav_a64_r159c_fn("xfn_r159c13", append(
                [[sym("adr-lbl"), 1, "xfn_r159c13"], [sym("stp-off"), 1, 1, 31, 0]],
                append(bnc, [[sym("ldp-off"), 2, 3, 31, 0], [sym("movz"), 0, 0, 0], [sym("str-x"), 0, 3, 0]])
            )),
            ("xfn_r159c13@8: " + uw)
        ],
        [
            "a64-neg-r159c-unwind-releases-label",
            None,
            xav_a64_w6_catch_fn(
                "xfn_r159c14",
                [
                    [sym("sub-i"), 31, 31, 16],
                    [sym("adr-lbl"), 3, "xfn_r159c14"],
                    [sym("str-x"), 3, 31, 0],
                    [sym("bl"), "rt_b_car"],
                    [sym("add-i"), 31, 31, 16]
                ],
                [
                    [sym("sub-i"), 31, 31, 16],
                    [sym("ldr-x"), 3, 31, 0],
                    [sym("movz"), 0, 0, 0],
                    [sym("str-x"), 0, 3, 0],
                    [sym("add-i"), 31, 31, 16]
                ]
            ),
            ("xfn_r159c14@41: " + uw)
        ],
        [
            "a64-neg-r159c-released-word-not-eligible",
            None,
            xav_a64_r159c_fn("xfn_r159c18", append(
                [[sym("str-x"), 0, 31, 0]],
                append(bnc, [[sym("ldr-x"), 0, 31, 0], [sym("movz"), 1, 0, 0], [sym("bl"), "rt_call_clo"]])
            )),
            ("xfn_r159c18@7: " + uw)
        ]
    ]

# Negatives (R159c) on forged closure constants: `movn` and a `movk` at halfword 3 or on a `movn` word keep an exact
# 48-bit sign-extended constant, so a tag-4 word built without ALU ops is no deliverable caught value.
# local
def xav_a64_neg_r159c_cases_b() -> list[Any]:
    fc = "catch-return value x0 is a forged closure (an exact tag-4 constant)"
    return [
        [
            "a64-neg-r159c-forged-movk-hw3",
            None,
            xav_a64_dump(
                "xfn_r159c15",
                [
                    [sym("lbl"), "xfn_r159c15"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 4, 0],
                    [sym("movk"), 0, 4096, 1],
                    [sym("movk"), 0, 0, 3],
                    [sym("b"), "rt_unwind_return"]
                ]
            ),
            ("xfn_r159c15@6: " + fc)
        ],
        [
            "a64-neg-r159c-forged-movn",
            None,
            xav_a64_dump(
                "xfn_r159c16",
                [
                    [sym("lbl"), "xfn_r159c16"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movn"), 0, 3, 0],
                    [sym("b"), "rt_unwind_return"]
                ]
            ),
            ("xfn_r159c16@4: " + fc)
        ],
        [
            "a64-neg-r159c-forged-movn-movk",
            None,
            xav_a64_dump(
                "xfn_r159c17",
                [
                    [sym("lbl"), "xfn_r159c17"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movn"), 0, 0, 0],
                    [sym("movk"), 0, 65532, 0],
                    [sym("b"), "rt_unwind_return"]
                ]
            ),
            ("xfn_r159c17@5: " + fc)
        ],
        [
            "a64-neg-r159c-movn-movk-sp-sign",
            None,
            xav_a64_r159c_fn("xfn_r159c19", [[sym("movn"), 9, 0, 0], [sym("movk"), 9, 65520, 0], [sym("sub-ext"), 31, 31, 9]]),
            "xfn_r159c19@6: unaligned or out-of-range sp ext adjustment"
        ]
    ]

# Positives (R159c): exact non-tag-4 `movn` / halfword-3 constants are deliverable, and a dead x16 save slot that sp
# released and re-exposed is clean again once rewritten whole.
# local
def xav_a64_r159c_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-r159c-deliver-movn",
            True,
            xav_a64_dump(
                "xfn_r159cp1",
                [
                    [sym("lbl"), "xfn_r159cp1"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movn"), 0, 0, 0],
                    [sym("b"), "rt_unwind_return"]
                ]
            )
        ],
        [
            "a64-pos-r159c-deliver-movk-hw3",
            True,
            xav_a64_dump(
                "xfn_r159cp2",
                [
                    [sym("lbl"), "xfn_r159cp2"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 8, 0],
                    [sym("movk"), 0, 0, 3],
                    [sym("b"), "rt_unwind_return"]
                ]
            )
        ],
        [
            "a64-pos-r159c-released-dead-slot-rewritten",
            True,
            xav_a64_r159b_call_fn("xfn_r159cp3", [
                [sym("stur-x"), 0, 29, -8],
                [sym("ldur-x"), 17, 29, -8],
                [sym("sub-i"), 31, 31, 16],
                [sym("str-x"), 16, 31, 0],
                [sym("sub-i"), 16, 29, 24],
                [sym("str-x"), 17, 16, 0],
                [sym("ldr-x"), 16, 31, 0],
                [sym("add-i"), 31, 31, 16],
                [sym("sub-i"), 31, 31, 16],
                [sym("movz"), 1, 5, 0],
                [sym("str-x"), 1, 31, 0],
                [sym("ldr-x"), 2, 31, 0],
                [sym("str-x"), 2, 28, 512],
                [sym("add-i"), 31, 31, 16]
            ])
        ]
    ]

